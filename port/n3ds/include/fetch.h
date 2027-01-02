/* engine_fetch.c */
#ifndef N3DS_FETCH_H
#define N3DS_FETCH_H

struct n3ds_fetch_hooks
{
	/* the file's next bytes; 0 when they could not be kept */
	int (*take)(const void *bytes, unsigned int count, void *context);
	/* NULL, or 1 when the download is not wanted any more */
	int (*cancelled)(void);
	void *context;
};

/* 1 when all of the file's size bytes were taken; else 0, with why in error and the site's last answer in status */
int n3ds_fetch(const char *url, const char *user_agent, unsigned int size, void *buffer, int buffer_size,
	const struct n3ds_fetch_hooks *hooks, int *status, char *error, int error_size);

#endif
