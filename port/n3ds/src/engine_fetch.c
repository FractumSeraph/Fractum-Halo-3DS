/* A file of a known size fetched over HTTPS, for the self-updater (engine_update.c) and Halo 2's levels
 * (engine_level_download.c). A site that says nothing for 10 s, or a connection lost, is asked again for what is left:
 * GitHub's file servers do stop so now and then, and so does a console's Wi-Fi.
 *
 * SPDX-License-Identifier: GPL-3.0-or-later */
#include <3ds.h>
#include <stdio.h>

#include "fetch.h"

int posix_browser_download_open_at(const char *url, const char *user_agent, unsigned int first, int *status, int *length,
	char *error, int error_size);
int posix_browser_download_read(int handle, void *buffer, int size);
void posix_browser_download_close(int handle);
void n3ds_log(const char *message);

/* tries in a row that bring nothing */
#define TRIES 5

int n3ds_fetch(const char *url, const char *user_agent, unsigned int size, void *buffer, int buffer_size,
	const struct n3ds_fetch_hooks *hooks, int *status, char *error, int error_size)
{
	unsigned int received = 0;
	int tries = 0;

	for (;;)
	{
		unsigned int before = received, skip;
		int length = -1, read = 0, handle;
		char text[256];

		error[0] = 0;
		handle = posix_browser_download_open_at(url, user_agent, received, status, &length, error, error_size);
		if (handle)
		{
			/* (a site that knows no ranges sends the whole file again) */
			skip = *status == 206 ? 0 : received;
			while (!(hooks->cancelled && hooks->cancelled()) &&
				(read = posix_browser_download_read(handle, buffer, buffer_size)) > 0)
			{
				unsigned int old = skip < (unsigned int)read ? skip : (unsigned int)read;
				unsigned int fresh = (unsigned int)read - old;

				skip -= old;
				if (!fresh)
					continue;
				if (fresh > size - received)
				{
					posix_browser_download_close(handle);
					snprintf(error, (size_t)error_size, "it is longer than it should be");
					return 0;
				}
				if (!hooks->take((unsigned char *)buffer + old, fresh, hooks->context))
				{
					posix_browser_download_close(handle);
					snprintf(error, (size_t)error_size, "the SD card could not be written (is it full?)");
					return 0;
				}
				received += fresh;
			}
			posix_browser_download_close(handle);
			if (received == size)
				return 1;
			snprintf(error, (size_t)error_size, "the download stopped after %u of %u bytes (%d)", received, size, read);
		}
		if (hooks->cancelled && hooks->cancelled())
			return 0;
		/* (not there, or not for us: asking again won't help) */
		if (!handle && *status >= 400 && *status < 500)
			return 0;
		if (received > before)
			tries = 0;
		if (++tries >= TRIES)
			return 0;
		snprintf(text, sizeof(text), "download: %.140s: asking again", error);
		n3ds_log(text);
		for (int wait = 0; wait < tries * 5 && !(hooks->cancelled && hooks->cancelled()); wait++)
			svcSleepThread(200000000LL);
	}
}
