/* SYS/MMAN.H: the names Halo 2 mode's units (port/linux/game/halo2) take from it, for the 3DS, which maps no
memory: what makes a level is not in this build (port/n3ds/tools/halo2_level.py makes it on a computer) */
#ifndef N3DS_HALO2_SYS_MMAN_H
#define N3DS_HALO2_SYS_MMAN_H

#define PROT_READ 1
#define PROT_WRITE 2
#define PROT_NONE 0
#define MAP_FIXED 16
#define MAP_SHARED 1
#define MAP_PRIVATE 2
#define MAP_FAILED ((void *)-1)

static __inline void *mmap(void *address, unsigned int size, int protection, int flags, int file, long offset)
{
	(void)address; (void)size; (void)protection; (void)flags; (void)file; (void)offset;
	return MAP_FAILED;
}

static __inline int munmap(void *address, unsigned int size)
{
	(void)address; (void)size;
	return -1;
}

#endif
