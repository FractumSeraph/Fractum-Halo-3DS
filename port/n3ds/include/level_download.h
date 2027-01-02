/* level_download.h - a Halo 2 level's download (engine_level_download.c) */
#ifndef HALO_N3DS_LEVEL_DOWNLOAD_H
#define HALO_N3DS_LEVEL_DOWNLOAD_H

enum { LEVEL_DOWNLOAD_RECEIVING, LEVEL_DOWNLOAD_UNPACKING };
enum { LEVEL_DOWNLOAD_DONE, LEVEL_DOWNLOAD_FAILED, LEVEL_DOWNLOAD_MISSING, LEVEL_DOWNLOAD_CANCELLED };

/* called on the download's thread; finished is its last */
struct level_download_hooks
{
	int (*cancelled)(void);
	void (*phase)(int phase, unsigned int done, unsigned int total);
	void (*finished)(int result, const char *error);
};

unsigned int n3ds_level_download_bytes(const char *name);
void n3ds_level_pictures(int (*cancelled)(void));
int n3ds_level_download_start(const char *name, const struct level_download_hooks *hooks);

#endif
