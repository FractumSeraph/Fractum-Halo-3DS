/* A Halo 2 level downloaded because a game to be joined is on it (docs/HALO2-LEVELS.md).
 *
 * The Online Games screen offers it as it does a Custom Edition map (port/linux/src/map_download.c, whose progress this
 * fills in), and the player says yes. The level is one pack (port/n3ds/tools/halo2_packs.py) on the fork's own site, over
 * HTTPS, its size and SHA-256 compared with what this build knows of it (halo2_levels.inl) before anything is made of
 * it, and its files then put on the card (engine_data_pack.c).
 *
 * The levels' pictures in the map list are one small pack more (port/n3ds/tools/halo2_pictures.py), fetched after a level
 * and, without a word, for a card whose levels have none (n3ds_level_pictures). */
#include <3ds.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>

#include "data_pack.h"
#include "fetch.h"
#include "level_download.h"
#include "psa/crypto.h"

const char *config_string(const char *name);
void n3ds_log(const char *message);
int n3ds_input_platform_original_model(void);

#define LEVEL_ADDRESS "https://halomaps.fractumseraph.net/fractum-halo-3ds/halo2-v1/"
#define LEVEL_USER_AGENT "FractumHalo-3DS"
#define CHUNK (64 * 1024)

static const struct level
{
	const char *name;
	unsigned int bytes;
	const char *sha256;
} levels[] =
{
#include "halo2_levels.inl"
};

static const struct level pictures =
#include "halo2_pictures.inl"
;

static struct
{
	Thread thread;
	const struct level *level;
	struct level_download_hooks hooks;
} download;

static const struct level *level_find(const char *name)
{
	for (size_t index = 0; name && index < sizeof(levels) / sizeof(*levels); index++)
		if (!strcasecmp(levels[index].name, name))
			return &levels[index];
	return NULL;
}

/* the bytes to download for a level (h2_<level>); 0: none, or a console that cannot play it */
unsigned int n3ds_level_download_bytes(const char *name)
{
	const struct level *level = level_find(name);

	return level && !n3ds_input_platform_original_model() ? level->bytes : 0;
}

struct level_writing
{
	FILE *file;
	psa_hash_operation_t hash;
	unsigned int received;
	void (*phase)(int phase, unsigned int done, unsigned int total);
	unsigned int bytes;
};

static int level_take(const void *bytes, unsigned int count, void *context)
{
	struct level_writing *writing = context;

	if (psa_hash_update(&writing->hash, bytes, count) != PSA_SUCCESS || fwrite(bytes, 1, count, writing->file) != count)
		return 0;
	writing->received += count;
	if (writing->phase)
		writing->phase(LEVEL_DOWNLOAD_RECEIVING, writing->received, writing->bytes);
	return 1;
}

/* 1 when the pack is at path, whole; -1 when the site has not got it */
static int level_receive(const struct level *level, const char *path, unsigned char *buffer, int (*cancelled)(void),
	void (*phase)(int phase, unsigned int done, unsigned int total), char *error, int error_size)
{
	struct level_writing writing = { NULL, PSA_HASH_OPERATION_INIT, 0, phase, level->bytes };
	struct n3ds_fetch_hooks hooks = { level_take, cancelled, &writing };
	const char *address = config_string("debug.level_download_address");
	char url[256], text[65];
	unsigned char digest[32];
	size_t digest_length = 0;
	int status = 0, good;

	snprintf(url, sizeof(url), "%s%s.fhp", address && address[0] ? address : LEVEL_ADDRESS, level->name);
	psa_crypto_init();
	writing.file = fopen(path, "wb");
	if (!writing.file || psa_hash_setup(&writing.hash, PSA_ALG_SHA_256) != PSA_SUCCESS)
	{
		if (writing.file)
			fclose(writing.file);
		snprintf(error, (size_t)error_size, "the SD card could not be written");
		return 0;
	}
	setvbuf(writing.file, NULL, _IONBF, 0);
	good = n3ds_fetch(url, LEVEL_USER_AGENT, level->bytes, buffer, CHUNK, &hooks, &status, error, error_size);
	if (fclose(writing.file) && good)
	{
		snprintf(error, (size_t)error_size, "the SD card could not be written (is it full?)");
		good = 0;
	}
	if (good)
	{
		if (psa_hash_finish(&writing.hash, digest, sizeof(digest), &digest_length) != PSA_SUCCESS || digest_length != 32)
		{
			snprintf(error, (size_t)error_size, "its SHA-256 could not be made");
			good = 0;
		}
		else
		{
			for (int index = 0; index < 32; index++)
				snprintf(text + 2 * index, 3, "%02x", digest[index]);
			good = !strcmp(text, level->sha256);
			if (!good)
				snprintf(error, (size_t)error_size, "it is not the file it should be (SHA-256 %.16s...)", text);
		}
	}
	psa_hash_abort(&writing.hash);
	return good ? 1 : status == 404 ? -1 : 0;
}

/* ---------- the pictures */

static int pictures_step(u32 bytes, void *context)
{
	int (*cancelled)(void) = *(int (**)(void))context;

	(void)bytes;
	return !cancelled();
}

/* the map list's pictures of Halo 2's levels, for a card that has a level without its own: fetched once a start at most,
   on the caller's thread (the update's check, or a level's download) */
void n3ds_level_pictures(int (*cancelled)(void))
{
	static LightLock lock = 1;   /* (LightLock_Init's: free) */
	static int asked;
	extern long n3ds_engine_halo2_levels(char (*names)[64], long maximum);
	char (*names)[64] = malloc(sizeof(*names) * 64);
	char path[96], error[160] = "", text[256];
	unsigned char *buffer = NULL;
	struct stat state;
	long count = names ? n3ds_engine_halo2_levels(names, 64) : 0;
	int missing = 0;

	for (long index = 0; index < count && !missing; index++)
	{
		snprintf(path, sizeof(path), "sdmc:/halo-source/%s.bmp", names[index]);
		/* (a level this does not know has no picture there) */
		missing = level_find(names[index]) && stat(path, &state);
	}
	free(names);
	if (!missing || LightLock_TryLock(&lock))
		return;
	if (!asked && (buffer = malloc(CHUNK)) != NULL)
	{
		asked = 1;
		snprintf(path, sizeof(path), "sdmc:/halo-source/%s.fhp.new", pictures.name);
		if (level_receive(&pictures, path, buffer, cancelled, NULL, error, (int)sizeof(error)) > 0 &&
			!n3ds_data_pack_unpack(path, pictures_step, &cancelled, NULL))
		{
			snprintf(error, sizeof(error), "%s", n3ds_data_pack_error());
		}
		remove(path);
		snprintf(text, sizeof(text), "level pictures: %s", error[0] ? error : "on the card");
		n3ds_log(text);
	}
	free(buffer);
	LightLock_Unlock(&lock);
}

/* ---------- a level */

static u64 unpack_done, unpack_all;

static int unpack_step(u32 bytes, void *context)
{
	(void)context;
	unpack_done += bytes;
	download.hooks.phase(LEVEL_DOWNLOAD_UNPACKING, (unsigned int)unpack_done, (unsigned int)unpack_all);
	return !download.hooks.cancelled();
}

static void level_thread(void *unused)
{
	const struct level *level = download.level;
	char path[96], error[160] = "", text[256];
	unsigned char *buffer = malloc(CHUNK);
	int result = LEVEL_DOWNLOAD_FAILED, received;

	(void)unused;
	snprintf(path, sizeof(path), "sdmc:/halo-source/%s.fhp.new", level->name);
	remove(path);
	if (!buffer)
		snprintf(error, sizeof(error), "no memory for the download");
	else if (n3ds_sd_free() < 220u * 1000 * 1000)
		snprintf(error, sizeof(error), "the SD card needs 220 MB free for it");
	else if ((received = level_receive(level, path, buffer, download.hooks.cancelled, download.hooks.phase,
		error, (int)sizeof(error))) < 0)
		result = LEVEL_DOWNLOAD_MISSING;
	else if (received)
	{
		unpack_done = 0;
		if (n3ds_data_pack_unpack(path, unpack_step, NULL, &unpack_all))
			result = LEVEL_DOWNLOAD_DONE;
		else if (!download.hooks.cancelled())
			snprintf(error, sizeof(error), "%s", n3ds_data_pack_error());
	}
	free(buffer);
	remove(path);
	if (result == LEVEL_DOWNLOAD_DONE)
		n3ds_level_pictures(download.hooks.cancelled);
	if (result != LEVEL_DOWNLOAD_DONE && download.hooks.cancelled())
		result = LEVEL_DOWNLOAD_CANCELLED;
	snprintf(text, sizeof(text), "level download: %s %s%s%s", level->name, result == LEVEL_DOWNLOAD_DONE ? "is on the card" :
		result == LEVEL_DOWNLOAD_CANCELLED ? "cancelled" : "failed", error[0] ? ": " : "", error);
	n3ds_log(text);
	download.hooks.finished(result, error);
}

/* (map_download_start) 1 when the download is under way, on a thread of its own */
int n3ds_level_download_start(const char *name, const struct level_download_hooks *hooks)
{
	s32 priority = 0x30;
	const struct level *level = level_find(name);
	char text[128];

	if (!level)
		return 0;
	if (download.thread)
	{
		/* (the last one's: it said it had finished, hence has ended or is about to) */
		threadJoin(download.thread, U64_MAX);
		threadFree(download.thread);
		download.thread = NULL;
	}
	download.level = level;
	download.hooks = *hooks;
	snprintf(text, sizeof(text), "level download: %s (%u bytes)", level->name, level->bytes);
	n3ds_log(text);
	svcGetThreadPriority(&priority, CUR_THREAD_HANDLE);
	/* (a TLS handshake's stack; on the core the drawing's helper has, below it: on the game's own the menus leave a
	download a tenth of the speed) */
	download.thread = threadCreate(level_thread, NULL, 64 * 1024, priority < 0x3d ? priority + 3 : priority, 2, false);
	if (!download.thread)
		download.thread = threadCreate(level_thread, NULL, 64 * 1024, priority < 0x3e ? priority + 2 : priority, -2, false);
	return download.thread != NULL;
}
