/* data_pack.h - the game's files from a pack (engine_data_pack.c) */
#ifndef HALO_N3DS_DATA_PACK_H
#define HALO_N3DS_DATA_PACK_H
#include <3ds/types.h>

typedef unsigned char byte_t;

int n3ds_data_pack_start(int new_model);
int n3ds_data_pack_spent(void);
int n3ds_data_pack_unpack(const char *path, int (*step)(u32 bytes, void *context), void *context, u64 *bytes);
const char *n3ds_data_pack_error(void);
u64 n3ds_sd_free(void);

#endif
