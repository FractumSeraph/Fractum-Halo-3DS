/* Shared on-disk structures: cache_files.c's (the FractumSeraph/OpenCE
fork's, with its Custom Edition maps'), for the engine and the 3DS port's
cache reader (port/n3ds/include/cache_reader.h). */
#ifndef HALO_CACHE_FILE_FORMAT_H
#define HALO_CACHE_FILE_FORMAT_H

#include "tag_files/tag_groups.h" /* (struct cache_file_tag_instance) */

struct cache_file_tag_header
{
	/* read from the cache file: Xbox addresses */
	XPTR(struct cache_file_tag_instance) tag_instances;
	long scenario_tag_index;
	unsigned long checksum;
	long tag_count;
	long vertex_buffer_count;
	XPTR(void) vertex_buffers;
	long index_buffer_count;
	XPTR(void) index_buffers;
	unsigned long signature;
};

struct cache_file_structure_bsp_header
{
	/* read from the cache file: Xbox addresses */
	XPTR(void) base_address;
	long vertex_buffer_count;
	XPTR(void) vertex_buffers;
	long index_buffer_count;
	XPTR(void) index_buffers;
	unsigned long signature;
};

#ifdef HALO_CUSTOM_EDITION
/* (a Halo PC map's tag cache as Custom Edition has it, which the 3DS's loader
also goes by: port/n3ds/src/engine_ce_cache.inl) */
#include "../../port/linux/game/content_map_header.h"
#ifdef HALO_N3DS
#define CE_TAG_CACHE_BASE CONTENT_MAP_TAG_BASE_HALO_PC
#define CE_TAG_CACHE_SIZE 0x01700000U
#define CACHE_FILE_VERSION_IS_PC(version) content_map_version_is_halo_pc((uint32_t)(version))
#endif

/* port: a Custom Edition map's (Halo PC's) tag header, which has the models'
vertices and indices in one block of the file rather than Direct3D buffers */
struct cache_file_ce_tag_header
{
	XPTR(struct cache_file_tag_instance) tag_instances;
	long scenario_tag_index;
	unsigned long checksum;
	long tag_count;
	long model_part_count;
	long model_data_file_offset;
	long model_part_count_again;
	long vertex_data_size;
	long model_data_size;
	unsigned long signature;
};

#endif

struct cache_file_header
{
	unsigned long header_signature;
	long version;
	long file_length;
	byte reservedC[4];
	long tag_data_offset;
	long tag_data_size;
	byte reserved18[8];
	char name[0x20];
	char build[0x20];
	byte reserved60[4];
	unsigned long checksum;
	byte reserved68[0x794];
	unsigned long footer_signature;
};


#endif
