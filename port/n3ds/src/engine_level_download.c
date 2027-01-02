/* A Halo 2 level downloaded because a game to be joined is on it (docs/HALO2-LEVELS.md).
 *
 * The Online Games screen offers it as it does a Custom Edition map (port/linux/src/map_download.c, whose progress this
 * fills in), and the player says yes. The level is one pack (port/n3ds/tools/halo2_packs.py) on the fork's own site, over
 * HTTPS, its size and SHA-256 compared with what this build knows of it (halo2_levels.inl) before anything is made of
 * it, and its files then put on the card (engine_data_pack.c). */
#include <3ds.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "data_pack.h"
#include "level_download.h"
#include "psa/crypto.h"

int posix_browser_download_open(const char *url, const char *user_agent, int *status, int *length, char *error,
	int error_size);
int posix_browser_download_read(int handle, void *buffer, int size);
void posix_browser_download_close(int handle);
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

static int level_receive(const struct level *level, const char *path, unsigned char *buffer, char *error, int error_size)
{
	psa_hash_operation_t hash = PSA_HASH_OPERATION_INIT;
	const char *address = config_string("debug.level_download_address");
	char url[256], text[65];
	unsigned char digest[32];
	size_t digest_length = 0;
	unsigned int received = 0;
	int status = 0, length = -1, handle, read, good = 0;
	FILE *file;

	snprintf(url, sizeof(url), "%s%s.fhp", address && address[0] ? address : LEVEL_ADDRESS, level->name);
	handle = posix_browser_download_open(url, LEVEL_USER_AGENT, &status, &length, error, error_size);
	if (!handle || status != 200)
	{
		if (handle)
			posix_browser_download_close(handle);
		if (!error[0])
			snprintf(error, (size_t)error_size, "the site answered %d", status);
		return status == 404 ? -1 : 0;
	}
	file = fopen(path, "wb");
	psa_crypto_init();
	if (!file || psa_hash_setup(&hash, PSA_ALG_SHA_256) != PSA_SUCCESS)
	{
		posix_browser_download_close(handle);
		if (file)
			fclose(file);
		snprintf(error, (size_t)error_size, "the SD card could not be written");
		return 0;
	}
	setvbuf(file, NULL, _IONBF, 0);
	while (!download.hooks.cancelled() && (read = posix_browser_download_read(handle, buffer, CHUNK)) > 0)
	{
		received += (unsigned int)read;
		if (received > level->bytes || psa_hash_update(&hash, buffer, (size_t)read) != PSA_SUCCESS)
			break;
		if (fwrite(buffer, 1, (size_t)read, file) != (size_t)read)
		{
			snprintf(error, (size_t)error_size, "the SD card could not be written (is it full?)");
			break;
		}
		download.hooks.phase(LEVEL_DOWNLOAD_RECEIVING, received, level->bytes);
	}
	posix_browser_download_close(handle);
	if (fclose(file) && !error[0])
		snprintf(error, (size_t)error_size, "the SD card could not be written (is it full?)");
	if (!error[0] && !download.hooks.cancelled())
	{
		if (received != level->bytes)
			snprintf(error, (size_t)error_size, "the download stopped after %u of %u bytes", received, level->bytes);
		else if (psa_hash_finish(&hash, digest, sizeof(digest), &digest_length) != PSA_SUCCESS || digest_length != 32)
			snprintf(error, (size_t)error_size, "its SHA-256 could not be made");
		else
		{
			for (int index = 0; index < 32; index++)
				snprintf(text + 2 * index, 3, "%02x", digest[index]);
			good = !strcmp(text, level->sha256);
			if (!good)
				snprintf(error, (size_t)error_size, "it is not the file it should be (SHA-256 %.16s...)", text);
		}
	}
	psa_hash_abort(&hash);
	return good;
}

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
	else if ((received = level_receive(level, path, buffer, error, (int)sizeof(error))) < 0)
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
