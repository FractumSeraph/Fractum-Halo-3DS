/*
H2_LOAD_STATE.C

What a loaded Halo 2 level's readers take from the player's own map file - its
respawn zones and influences, its lifts' volumes, its bomb bases and
territories, its weapons' dual wielding, recoil and heat -, kept as a file
beside the level, for a console that plays levels made on a computer and has
not the map itself (this fork's 3DS port). The blocks are registered beside
their definitions (h2_make_state.h, H2_LOAD_STATE).

HALO_H2_STATE_EXPORT=<folder> on a computer: a level loaded writes
<folder>/<map>.nst. The console reads it back in the place of the readers
(h2_load_state_read).

The file: 'H2LS', the form's version, the map files' identity as a host sends
it (halo2_mode_map_identity), the blocks' number; then each block's name (64
bytes), its size and its bytes. All little endian, as both ends are.

SPDX-FileCopyrightText: 2027 FractumSeraph
SPDX-License-Identifier: GPL-3.0-or-later
*/

/* (plain stdio: a host file) */
#define HALO_LINUX_PLATFORM_LAYER 1

#include "cseries.h"
#include "h2_make_state.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#undef fopen

void platform_log(char const *format, ...);

enum
{
	LOAD_STATE_MOST = 32,
	LOAD_STATE_NAME = 64,
	LOAD_STATE_MARK = 0x534C3248, /* 'H2LS' */
	LOAD_STATE_VERSION = 1,
};

static struct
{
	void *block;
	unsigned long size;
	char const *name;
} load_state[LOAD_STATE_MOST];
static int load_state_count;

void h2_load_state_register(void *block, unsigned long size, char const *name)
{
	if (load_state_count >= LOAD_STATE_MOST || strlen(name) >= LOAD_STATE_NAME)
		return;
	load_state[load_state_count].block = block;
	load_state[load_state_count].size = size;
	load_state[load_state_count].name = name;
	load_state_count++;
}

/* (and once its game runs, <folder>/<map>.digest: the level's play digest,
h2_tag_map_digest - what a joiner compares with its host's) */
static char load_state_exported[64];

void h2_load_state_export_digest(unsigned long play_digest)
{
	char const *folder = getenv("HALO_H2_STATE_EXPORT");
	char path[1024];
	FILE *file;

	if (!folder || !folder[0] || !load_state_exported[0])
		return;
	snprintf(path, sizeof(path), "%s/%s.digest", folder, load_state_exported);
	if (!(file = fopen(path, "w")))
		return;
	fprintf(file, "%06lx\n", play_digest);
	fclose(file);
}

/* (halo2_mode_level_loaded, its readers done) */
void h2_load_state_export(char const *map_name, unsigned long identity)
{
	char const *folder = getenv("HALO_H2_STATE_EXPORT");
	unsigned int head[4] = { LOAD_STATE_MARK, LOAD_STATE_VERSION, (unsigned int)identity, (unsigned int)load_state_count };
	char path[1024], name[LOAD_STATE_NAME];
	boolean written;
	FILE *file;
	int k;

	if (!folder || !folder[0] || !map_name)
		return;
	snprintf(load_state_exported, sizeof(load_state_exported), "%s", map_name);
	snprintf(path, sizeof(path), "%s/%s.nst", folder, map_name);
	if (!(file = fopen(path, "wb")))
	{
		platform_log("halo2: %s could not be written", path);
		return;
	}
	written = fwrite(head, sizeof(head), 1, file) == 1;
	for (k = 0; k < load_state_count && written; k++)
	{
		unsigned int size = (unsigned int)load_state[k].size;

		memset(name, 0, sizeof(name));
		memcpy(name, load_state[k].name, strlen(load_state[k].name));
		written = fwrite(name, sizeof(name), 1, file) == 1 && fwrite(&size, sizeof(size), 1, file) == 1 &&
			fwrite(load_state[k].block, size, 1, file) == 1;
	}
	if (fclose(file))
		written = FALSE;
	platform_log("halo2: %s %s (%d blocks, files %08lx)", path, written ? "written" : "could not be written",
		load_state_count, identity);
}

/* the files' identity a level's state file says (0: none of this form) */
unsigned long h2_load_state_identity(char const *path)
{
	unsigned int head[4] = { 0, 0, 0, 0 };
	FILE *file = fopen(path, "rb");

	if (!file)
		return 0;
	if (fread(head, sizeof(head), 1, file) != 1 || head[0] != LOAD_STATE_MARK || head[1] != LOAD_STATE_VERSION)
		head[2] = 0;
	fclose(file);
	return head[2];
}

/* every block put back from the file; FALSE, and every block cleared, when
it is not this build's own form whole: another number of blocks, or one of
another size */
boolean h2_load_state_read(char const *path)
{
	unsigned int head[4] = { 0, 0, 0, 0 }, size;
	char name[LOAD_STATE_NAME];
	boolean read = FALSE;
	FILE *file = fopen(path, "rb");
	int k, n;

	for (k = 0; k < load_state_count; k++)
		memset(load_state[k].block, 0, load_state[k].size);
	if (!file)
		return FALSE;
	if (fread(head, sizeof(head), 1, file) == 1 && head[0] == LOAD_STATE_MARK && head[1] == LOAD_STATE_VERSION &&
		head[3] == (unsigned int)load_state_count)
	{
		read = TRUE;
		for (n = 0; n < load_state_count && read; n++)
		{
			read = fread(name, sizeof(name), 1, file) == 1 && fread(&size, sizeof(size), 1, file) == 1;
			name[sizeof(name) - 1] = 0;
			for (k = 0; read && k < load_state_count && strcmp(load_state[k].name, name); k++)
				;
			if (read && (k == load_state_count || load_state[k].size != size))
			{
				platform_log("halo2: %s: its %s is %u bytes, this build's %lu", path, name, size,
					k < load_state_count ? load_state[k].size : 0UL);
				read = FALSE;
			}
			read = read && fread(load_state[k].block, size, 1, file) == 1;
		}
	}
	fclose(file);
	for (k = 0; k < load_state_count && !read; k++)
		memset(load_state[k].block, 0, load_state[k].size);
	return read;
}
