/* The game's own files, put on the SD card from a pack.
 *
 * The complete CIA carries every file the game needs (the levels, their relocations and textures, Custom Edition's
 * shared files, the map list) as data.fhp in its RomFS (port/n3ds/build.py --data-pack). The game reads its files from
 * sdmc:/halo-source, as it always has, so the first start puts them there, asking first: n3ds_data_pack_start, before
 * anything of the engine runs. What is already on the card is never written over, but for the Halo 2 levels the port's
 * own tools made (h2_*), which must be this version's. A start that was stopped goes on with the next file the next
 * time. Once all is there, the updater offers to put the small CIA in the place of the complete one
 * (engine_update.c), which gives its room on the card back.
 *
 * One Halo 2 level is a pack of its own too, downloaded (n3ds_data_pack_unpack).
 *
 * The format is port/n3ds/tools/data_pack.py's: files as runs of 512-byte blocks of one uncompressed whole, which is
 * in zlib streams of 256 KB each, so that what levels share is there once. */
#include <3ds.h>
#include <errno.h>
#include <fcntl.h>
#include <malloc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#include "zlib.h"
#include "data_pack.h"

void n3ds_log(const char *message);

#define DATA_FOLDER "sdmc:/halo-source/"
#define DATA_PACK "romfs:/data.fhp"
#define DATA_NO_HALO2 DATA_FOLDER "state/no-halo2-levels.txt"
#define UNIT 512u
#define WRITES 4
#define WRITE_BYTES (512u * 1024)
/* (a file that small has its CRC compared as well as its size) */
#define CHECKED_BYTES (1024u * 1024)

enum { FILE_HALO2 = 1, FILE_NEW_MODEL = 2 };

struct pack_header
{
	char magic[4];
	u32 version, files, extents, blocks, block_bytes;
	u64 total, begin, end;
	u32 crc, unused;
};

struct pack_file
{
	char name[64];
	u64 size;
	u32 crc, flags, first, extents;
	u64 unused;
};

struct pack_extent
{
	u32 first, count;
};

struct pack
{
	int fd;
	struct pack_header header;
	byte_t *table;
	struct pack_file *files;
	struct pack_extent *extents;
	u32 *sizes;
	u64 *places;
	/* the last blocks unpacked */
	int slots;
	u32 *slot_block, *slot_used;
	byte_t **slot_data;
	u32 clock;
	byte_t *packed;
	z_stream stream;
};

/* the writes, on a thread of their own so that the card is written while the next block is unpacked */
struct pack_writer
{
	Thread thread;
	LightSemaphore full, empty;
	byte_t *data[WRITES];
	u32 bytes[WRITES];
	volatile int fd;        /* (-1: the thread ends) */
	volatile int failed;
	int next;
};

static char pack_error[128];

static void pack_say(const char *what, const char *name)
{
	char text[224];

	snprintf(pack_error, sizeof(pack_error), "%s%s%s", what, name ? ": " : "", name ? name : "");
	snprintf(text, sizeof(text), "DATA PACK: %s", pack_error);
	n3ds_log(text);
}

const char *n3ds_data_pack_error(void)
{
	return pack_error;
}

/* ---------- reading a pack */

static int read_all(int fd, void *data, u32 bytes)
{
	u32 done = 0;

	while (done < bytes)
	{
		int got = read(fd, (byte_t *)data + done, bytes - done);

		if (got <= 0)
			return 0;
		done += (u32)got;
	}
	return 1;
}

static void pack_close(struct pack *pack)
{
	for (int slot = 0; pack->slot_data && slot < pack->slots; slot++)
		free(pack->slot_data[slot]);
	free(pack->slot_data);
	free(pack->slot_block);
	free(pack->slot_used);
	free(pack->places);
	free(pack->packed);
	free(pack->table);
	inflateEnd(&pack->stream);
	if (pack->fd >= 0)
		close(pack->fd);
	memset(pack, 0, sizeof(*pack));
	pack->fd = -1;
}

/* a pack's table, checked whole: every extent inside the data, every name a file's below the data folder */
static int pack_open(struct pack *pack, const char *path, int slots)
{
	struct pack_header *header = &pack->header;
	u64 bytes;

	_Static_assert(sizeof(struct pack_header) == 56 && sizeof(struct pack_file) == 96, "data_pack.py's format");
	memset(pack, 0, sizeof(*pack));
	pack->fd = open(path, O_RDONLY);
	if (pack->fd < 0)
		return 0;
	if (!read_all(pack->fd, header, sizeof(*header)) || memcmp(header->magic, "FHDP", 4) || header->version != 1 ||
		header->block_bytes < 65536 || header->block_bytes > 1024 * 1024 || !header->files || header->files > 4096 ||
		header->extents > 1000000 || !header->blocks || header->blocks > 100000 || header->end > 0x7FFFFFFF)
		goto damaged;
	bytes = (u64)header->files * sizeof(struct pack_file) + (u64)header->extents * sizeof(struct pack_extent) +
		(u64)header->blocks * 4;
	if (header->begin != 64 + bytes || header->begin > header->end ||
		header->total > (u64)header->blocks * header->block_bytes)
		goto damaged;
	pack->table = malloc((size_t)bytes);
	pack->places = malloc((header->blocks + 1) * sizeof(u64));
	pack->packed = malloc(header->block_bytes);
	pack->slots = slots;
	pack->slot_data = calloc(slots, sizeof(*pack->slot_data));
	pack->slot_block = malloc(slots * sizeof(u32));
	pack->slot_used = calloc(slots, sizeof(u32));
	if (!pack->table || !pack->places || !pack->packed || !pack->slot_data || !pack->slot_block || !pack->slot_used ||
		inflateInit(&pack->stream) != Z_OK)
	{
		pack_say("no memory for the pack", NULL);
		goto fail;
	}
	memset(pack->slot_block, 0xFF, slots * sizeof(u32));
	if (lseek(pack->fd, 64, SEEK_SET) != 64 || !read_all(pack->fd, pack->table, (u32)bytes) ||
		crc32(0, pack->table, (uInt)bytes) != header->crc)
		goto damaged;
	pack->files = (struct pack_file *)pack->table;
	pack->extents = (struct pack_extent *)(pack->files + header->files);
	pack->sizes = (u32 *)(pack->extents + header->extents);
	pack->places[0] = header->begin;
	for (u32 block = 0; block < header->blocks; block++)
	{
		if (!pack->sizes[block] || pack->sizes[block] > header->block_bytes)
			goto damaged;
		pack->places[block + 1] = pack->places[block] + pack->sizes[block];
	}
	if (pack->places[header->blocks] != header->end)
		goto damaged;
	for (u32 index = 0; index < header->files; index++)
	{
		struct pack_file const *file = &pack->files[index];
		u64 held = 0;

		if (!file->name[0] || file->name[0] == '/' || file->name[63] || strstr(file->name, "..") ||
			strpbrk(file->name, "\\:") || file->first > header->extents || file->extents > header->extents - file->first)
			goto damaged;
		for (u32 extent = file->first; extent < file->first + file->extents; extent++)
		{
			if (((u64)pack->extents[extent].first + pack->extents[extent].count) * UNIT > header->total)
				goto damaged;
			held += (u64)pack->extents[extent].count * UNIT;
		}
		if (held < file->size)
			goto damaged;
	}
	return 1;
damaged:
	pack_say("the pack is damaged", path);
fail:
	pack_close(pack);
	return 0;
}

static byte_t const *pack_block(struct pack *pack, u32 block)
{
	u32 const want = pack->header.total - (u64)block * pack->header.block_bytes < pack->header.block_bytes ?
		(u32)(pack->header.total - (u64)block * pack->header.block_bytes) : pack->header.block_bytes;
	int slot, oldest = 0;
	byte_t *into;

	for (slot = 0; slot < pack->slots; slot++)
	{
		if (pack->slot_block[slot] == block)
		{
			pack->slot_used[slot] = ++pack->clock;
			return pack->slot_data[slot];
		}
		if (pack->slot_used[slot] < pack->slot_used[oldest])
			oldest = slot;
	}
	slot = oldest;
	pack->slot_block[slot] = 0xFFFFFFFF;
	if (!pack->slot_data[slot] && !(pack->slot_data[slot] = malloc(pack->header.block_bytes)))
		return NULL;
	into = pack->slot_data[slot];
	if (lseek(pack->fd, (off_t)pack->places[block], SEEK_SET) != (off_t)pack->places[block])
		return NULL;
	if (pack->sizes[block] == want)
	{
		if (!read_all(pack->fd, into, want))
			return NULL;
	}
	else
	{
		if (!read_all(pack->fd, pack->packed, pack->sizes[block]) || inflateReset(&pack->stream) != Z_OK)
			return NULL;
		pack->stream.next_in = pack->packed;
		pack->stream.avail_in = pack->sizes[block];
		pack->stream.next_out = into;
		pack->stream.avail_out = want;
		if (inflate(&pack->stream, Z_FINISH) != Z_STREAM_END || pack->stream.avail_out)
			return NULL;
	}
	pack->slot_block[slot] = block;
	pack->slot_used[slot] = ++pack->clock;
	return into;
}

/* ---------- writing */

static void writer_run(void *argument)
{
	struct pack_writer *writer = argument;
	int slot = 0;

	for (;;)
	{
		u32 done = 0;

		LightSemaphore_Acquire(&writer->full, 1);
		if (!writer->bytes[slot])
			break;
		while (!writer->failed && done < writer->bytes[slot])
		{
			int wrote = write(writer->fd, writer->data[slot] + done, writer->bytes[slot] - done);

			if (wrote <= 0)
				writer->failed = 1;
			else
				done += (u32)wrote;
		}
		slot = (slot + 1) % WRITES;
		LightSemaphore_Release(&writer->empty, 1);
	}
}

static int writer_start(struct pack_writer *writer)
{
	s32 priority = 0x30;

	memset(writer, 0, sizeof(*writer));
	LightSemaphore_Init(&writer->full, 0, WRITES);
	LightSemaphore_Init(&writer->empty, WRITES, WRITES);
	for (int slot = 0; slot < WRITES; slot++)
		if (!(writer->data[slot] = memalign(0x1000, WRITE_BYTES)))
			return 0;
	svcGetThreadPriority(&priority, CUR_THREAD_HANDLE);
	writer->thread = threadCreate(writer_run, writer, 16 * 1024, priority > 0x19 ? priority - 1 : priority, -2, false);
	return writer->thread != NULL;
}

/* every write handed over is done */
static void writer_drain(struct pack_writer *writer)
{
	LightSemaphore_Acquire(&writer->empty, WRITES);
	LightSemaphore_Release(&writer->empty, WRITES);
}

static void writer_stop(struct pack_writer *writer)
{
	if (writer->thread)
	{
		LightSemaphore_Acquire(&writer->empty, 1);
		writer->bytes[writer->next] = 0;
		LightSemaphore_Release(&writer->full, 1);
		threadJoin(writer->thread, U64_MAX);
		threadFree(writer->thread);
	}
	for (int slot = 0; slot < WRITES; slot++)
		free(writer->data[slot]);
	memset(writer, 0, sizeof(*writer));
}

/* ---------- files */

static void file_path(char *path, size_t size, struct pack_file const *file, const char *more)
{
	snprintf(path, size, DATA_FOLDER "%s%s", file->name, more);
}

/* whether the file is on the card: a Halo 2 level's as this pack has it, any other one whatever it is (the player's) */
static int file_there(struct pack_file const *file)
{
	char path[160];
	struct stat state;

	file_path(path, sizeof(path), file, "");
	if (stat(path, &state) || !state.st_size)
		return 0;
	if (!(file->flags & FILE_HALO2))
		return 1;
	if ((u64)state.st_size != file->size)
		return 0;
	if (file->size <= CHECKED_BYTES)
	{
		byte_t *data = malloc((size_t)file->size);
		int fd = data ? open(path, O_RDONLY) : -1;
		int same = fd >= 0 && read_all(fd, data, (u32)file->size) && crc32(0, data, (uInt)file->size) == file->crc;

		if (fd >= 0)
			close(fd);
		free(data);
		return same;
	}
	return 1;
}

static void folders_make(const char *path)
{
	char folder[160];

	for (const char *slash = strchr(path + 6, '/'); slash; slash = strchr(slash + 1, '/'))
	{
		snprintf(folder, sizeof(folder), "%.*s", (int)(slash - path), path);
		mkdir(folder, 0777);
	}
}

/* one file written beside its place, its CRC compared, then put there. 1 done, 0 not, -1 stopped (by step) */
static int file_unpack(struct pack *pack, struct pack_writer *writer, struct pack_file const *file,
	int (*step)(u32 bytes, void *context), void *context)
{
	char path[160], partial[168];
	struct stat state;
	u32 crc = 0, held = 0;
	u64 left = file->size;
	byte_t *out;
	int result = 1;

	file_path(path, sizeof(path), file, "");
	file_path(partial, sizeof(partial), file, ".part");
	folders_make(path);
	remove(partial);
	writer->fd = open(partial, O_WRONLY | O_CREAT | O_TRUNC, 0666);
	writer->failed = 0;
	if (writer->fd < 0)
	{
		pack_say("cannot write", file->name);
		return 0;
	}
	LightSemaphore_Acquire(&writer->empty, 1);
	out = writer->data[writer->next];
	for (u32 index = file->first; result > 0 && index < file->first + file->extents && left; index++)
	{
		u64 place = (u64)pack->extents[index].first * UNIT;
		u64 length = (u64)pack->extents[index].count * UNIT;

		if (length > left)
			length = left;
		left -= length;
		while (length)
		{
			u32 const within = (u32)(place % pack->header.block_bytes);
			u32 part = pack->header.block_bytes - within;
			byte_t const *data = pack_block(pack, (u32)(place / pack->header.block_bytes));

			if (!data)
			{
				pack_say("the pack cannot be read", file->name);
				result = 0;
				break;
			}
			if (part > length)
				part = (u32)length;
			if (part > WRITE_BYTES - held)
				part = WRITE_BYTES - held;
			memcpy(out + held, data + within, part);
			crc = crc32(crc, data + within, part);
			held += part;
			place += part;
			length -= part;
			if (held == WRITE_BYTES)
			{
				writer->bytes[writer->next] = held;
				writer->next = (writer->next + 1) % WRITES;
				LightSemaphore_Release(&writer->full, 1);
				LightSemaphore_Acquire(&writer->empty, 1);
				out = writer->data[writer->next];
				if (writer->failed)
				{
					result = 0;
					break;
				}
				if (step && !step(held, context))
				{
					result = -1;
					break;
				}
				held = 0;
			}
		}
	}
	if (result > 0 && held)
	{
		writer->bytes[writer->next] = held;
		writer->next = (writer->next + 1) % WRITES;
		LightSemaphore_Release(&writer->full, 1);
		if (step && !step(held, context))
			result = -1;
	}
	else
		LightSemaphore_Release(&writer->empty, 1);
	writer_drain(writer);
	if (close(writer->fd) || writer->failed)
	{
		pack_say("the SD card could not be written (is it full?)", file->name);
		result = 0;
	}
	if (result > 0 && (crc != file->crc || stat(partial, &state) || (u64)state.st_size != file->size))
	{
		pack_say("came out wrong", file->name);
		result = 0;
	}
	if (result > 0)
	{
		/* (only what file_there said is not there, or a Halo 2 level's of another version) */
		remove(path);
		if (rename(partial, path))
		{
			pack_say("cannot be put in its place", file->name);
			result = 0;
		}
	}
	if (result <= 0)
		remove(partial);
	return result;
}

/* a level's other files go with its .map: once that one is written, they are too */
static int same_level(const char *map, const char *name)
{
	size_t const length = strlen(map) - 4;

	return !strncmp(map, name, length) && (name[length] == '.' || name[length] == '-');
}

/* the pack's files that are not on the card, of the kinds wanted: their bytes, and each marked */
static u64 pack_missing(struct pack *pack, byte_t *wanted, u32 kinds, u32 not_kinds)
{
	u64 bytes = 0;

	for (u32 index = 0; index < pack->header.files; index++)
	{
		struct pack_file const *file = &pack->files[index];

		wanted[index] = 0;
		if ((file->flags & kinds) != kinds || (file->flags & not_kinds) || file_there(file))
			continue;
		wanted[index] = 1;
		if (strlen(file->name) > 4 && !strcmp(file->name + strlen(file->name) - 4, ".map"))
			for (u32 other = 0; other < pack->header.files; other++)
				if (same_level(file->name, pack->files[other].name))
					wanted[other] |= 2;
	}
	for (u32 index = 0; index < pack->header.files; index++)
		if (wanted[index] && (pack->files[index].flags & kinds) == kinds && !(pack->files[index].flags & not_kinds))
			bytes += pack->files[index].size;
		else
			wanted[index] = 0;
	return bytes;
}

static int pack_unpack(struct pack *pack, byte_t const *wanted, int (*step)(u32 bytes, void *context), void *context,
	const char **now)
{
	static struct pack_writer writer;
	int result = 1;

	if (!writer_start(&writer))
	{
		pack_say("no memory to unpack", NULL);
		writer_stop(&writer);
		return 0;
	}
	for (u32 index = 0; result > 0 && index < pack->header.files; index++)
	{
		if (!wanted[index])
			continue;
		if (now)
			*now = pack->files[index].name;
		result = file_unpack(pack, &writer, &pack->files[index], step, context);
	}
	writer_stop(&writer);
	return result;
}

/* a downloaded pack's files put on the card (a Halo 2 level's: n3ds_level_download.c). 1 when they are there */
int n3ds_data_pack_unpack(const char *path, int (*step)(u32 bytes, void *context), void *context, u64 *bytes)
{
	static LightLock lock = 1;   /* (LightLock_Init's: free. One at a time: a level's, or the levels' pictures') */
	struct pack pack;
	byte_t *wanted;
	int result = 0;

	LightLock_Lock(&lock);
	pack_error[0] = 0;
	if (!pack_open(&pack, path, 8))
	{
		if (!pack_error[0])
			pack_say("cannot be opened", path);
		LightLock_Unlock(&lock);
		return 0;
	}
	wanted = malloc(pack.header.files);
	if (wanted)
	{
		u64 const all = pack_missing(&pack, wanted, 0, 0);

		if (bytes)
			*bytes = all;
		result = pack_unpack(&pack, wanted, step, context, NULL) > 0;
	}
	free(wanted);
	pack_close(&pack);
	LightLock_Unlock(&lock);
	return result;
}

/* ---------- the first start */

static int pack_carried, pack_all_there;

/* (engine_update.c) whether this is the complete CIA, its files all on the card: the small one can take its place */
int n3ds_data_pack_spent(void)
{
	return pack_carried && pack_all_there;
}

u64 n3ds_sd_free(void)
{
	FS_ArchiveResource resource;

	if (R_FAILED(FSUSER_GetArchiveResource(&resource, SYSTEM_MEDIATYPE_SD)))
		return 0;
	return (u64)resource.freeClusters * resource.clusterSize;
}

struct start_progress
{
	u64 done, all;
	u64 began, shown;
	const char *name;
};

static int start_step(u32 bytes, void *context)
{
	struct start_progress *progress = context;
	u64 const now = osGetTime();

	progress->done += bytes;
	if (now - progress->shown >= 500)
	{
		u32 const seconds = (u32)((now - progress->began) / 1000) + 1;
		u32 const rate = (u32)(progress->done / seconds);
		u32 const left = rate ? (u32)((progress->all - progress->done) / rate) : 0;
		int const percent = (int)(progress->done * 100 / (progress->all ? progress->all : 1));
		char bar[29];

		memset(bar, '-', 28);
		memset(bar, '#', (size_t)(percent * 28 / 100));
		bar[28] = 0;
		printf("\x1b[10;1H  %-36.36s\n\n  [%s] %3d%%\n\n  %lu of %lu MB, %lu.%lu MB/s, %lu:%02lu left   \n",
			progress->name ? progress->name : "", bar, percent, (unsigned long)(progress->done / 1000000),
			(unsigned long)(progress->all / 1000000), (unsigned long)(rate / 1000000),
			(unsigned long)(rate / 100000 % 10), (unsigned long)(left / 60), (unsigned long)(left % 60));
		fflush(stdout);
		progress->shown = now;
		gfxFlushBuffers();
		gfxScreenSwapBuffers(GFX_BOTTOM, false);
		if (!aptMainLoop())
			return 0;
	}
	/* (every time: a short press would fall between two looks half a second apart) */
	hidScanInput();
	return !((hidKeysDown() | hidKeysHeld()) & KEY_START);
}

static u32 start_ask(u32 keys)
{
	while (aptMainLoop())
	{
		u32 down;

		hidScanInput();
		down = hidKeysDown() & keys;
		if (down)
			return down;
		gfxFlushBuffers();
		gfxScreenSwapBuffers(GFX_BOTTOM, false);
		gspWaitForVBlank();
	}
	return KEY_START;
}

/* before the engine (engine_main.c): 0 when the console wants the game closed */
int n3ds_data_pack_start(int new_model)
{
	struct pack pack;
	struct start_progress progress = { 0 };
	byte_t *wanted = NULL, *levels = NULL;
	u64 halo, halo2 = 0, room;
	char text[160];
	struct stat state;
	int result = 1, go_on = 1;
	u32 chosen;

	if (R_FAILED(romfsInit()))
		return 1;
	if (!pack_open(&pack, DATA_PACK, new_model ? 48 : 24))
	{
		romfsExit();
		return 1;
	}
	pack_carried = 1;
	wanted = malloc(pack.header.files);
	levels = malloc(pack.header.files);
	if (!wanted || !levels)
		goto done;
	halo = pack_missing(&pack, wanted, 0, new_model ? FILE_HALO2 : FILE_HALO2 | FILE_NEW_MODEL);
	if (new_model)
		halo2 = pack_missing(&pack, levels, FILE_HALO2, 0);
	snprintf(text, sizeof(text), "DATA PACK: carried; not on the card: %lu MB of Halo, %lu MB of Halo 2's levels",
		(unsigned long)(halo / 1000000), (unsigned long)(halo2 / 1000000));
	n3ds_log(text);
	if (!halo && (!halo2 || !stat(DATA_NO_HALO2, &state)))
	{
		pack_all_there = 1;
		goto done;
	}
	room = n3ds_sd_free();
	/* (no more than the levels' pictures, which a pack before this one had not: nothing to ask about) */
	if (!halo && halo2 < 4000000 && room > halo2 + 64000000)
	{
		pack_all_there = pack_unpack(&pack, levels, NULL, NULL, NULL) > 0;
		n3ds_log(pack_all_there ? "DATA PACK: the levels' pictures put on the card" : "DATA PACK: the levels' pictures FAILED");
		goto done;
	}
	printf("\x1b[2J\x1b[1;1H\n             Fractum Halo\n\n"
		"  The game's files go on the SD card\n  once, before the first game.\n\n");
	if (halo)
		printf("  Halo: %lu MB\n", (unsigned long)(halo / 1000000));
	if (halo2)
	{
		int count = 0;

		for (u32 index = 0; index < pack.header.files; index++)
			count += levels[index] && strstr(pack.files[index].name, ".map") != NULL;
		printf("  Halo 2's levels (%d): %lu MB\n", count, (unsigned long)(halo2 / 1000000));
	}
	printf("  Free on the card: %lu MB\n\n", (unsigned long)(room / 1000000));
	if (room < (halo ? halo : halo2) + 64000000)
	{
		printf("  There is not enough room.\n\n  A: go on without\n  START: close\n");
		chosen = start_ask(KEY_A | KEY_START);
		go_on = chosen != KEY_START;
		goto done;
	}
	if (halo && halo2 && room >= halo + halo2 + 64000000)
		printf("  A: all of them\n  X: without Halo 2's levels\n");
	else if (halo && halo2)
		printf("  (no room for Halo 2's levels too)\n\n  X: without Halo 2's levels\n");
	else if (halo2)
		printf("  A: put them there\n  X: no Halo 2 levels, don't ask again\n");
	else
		printf("  A: put them there\n");
	printf("  B: not now\n  START: close\n\n  Keep the console plugged in: it takes\n  a while. What is done stays done.\n");
	chosen = start_ask((room >= halo + halo2 + 64000000 ? KEY_A : 0) | (halo2 ? KEY_X : 0) | KEY_B | KEY_START);
	if (chosen == KEY_START)
		go_on = 0;
	if (chosen == KEY_X)
	{
		FILE *file;

		mkdir(DATA_FOLDER, 0777);
		mkdir(DATA_FOLDER "state", 0777);
		file = fopen(DATA_NO_HALO2, "w");
		if (file)
		{
			fprintf(file, "Delete this file to be asked about Halo 2's levels again.\n");
			fclose(file);
		}
		halo2 = 0;
	}
	if (chosen == KEY_A)
	{
		remove(DATA_NO_HALO2);
		for (u32 index = 0; new_model && index < pack.header.files; index++)
			wanted[index] |= levels[index];
	}
	if ((chosen == KEY_A || chosen == KEY_X) && halo + halo2)
	{
		progress.all = halo + halo2;
		progress.began = progress.shown = osGetTime();
		printf("\x1b[2J\x1b[1;1H\n             Fractum Halo\n\n"
			"  Putting the game's files on the SD\n  card. Keep the console plugged in.\n\n"
			"\x1b[20;1H  START: stop (it goes on from there\n  the next time)\n");
		aptSetSleepAllowed(false);
		result = pack_unpack(&pack, wanted, start_step, &progress, &progress.name);
		aptSetSleepAllowed(true);
		snprintf(text, sizeof(text), "DATA PACK: %s after %lu MB in %lu s", result > 0 ? "done" : result ? "stopped" : "FAILED",
			(unsigned long)(progress.done / 1000000), (unsigned long)((osGetTime() - progress.began) / 1000));
		n3ds_log(text);
		if (result < 0)
			go_on = 0;
		else if (!result)
		{
			printf("\x1b[2J\x1b[1;1H\n  The files could not all be put on the\n  SD card:\n\n  %s\n\n  START: close\n", pack_error);
			start_ask(KEY_START);
			go_on = 0;
		}
		else
			pack_all_there = 1;
	}
	if (go_on)
		printf("\x1b[2J\x1b[1;1H\n\n           Fractum Halo\n\n\n          Loading game data...\n\n"
			"    Initial loading may take a while.\n");
done:
	fflush(stdout);
	gfxFlushBuffers();
	gfxScreenSwapBuffers(GFX_BOTTOM, false);
	free(wanted);
	free(levels);
	pack_close(&pack);
	romfsExit();
	return go_on;
}
