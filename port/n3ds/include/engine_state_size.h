/* The bytes of the engine's game state (source/saved games/game_state.c), which the
 * checkpoint in memory and the campaign save on the SD card hold whole. Of the
 * fork's pools, not the Xbox's 0x345000: engine_checkpoint_storage.inl holds it
 * to halo_port_capacity.h's HALO_PORT_GAME_STATE_SIZE at compile time. */
#ifndef ENGINE_STATE_SIZE_H
#define ENGINE_STATE_SIZE_H
#define N3DS_GAME_STATE_BYTES 0x400000
#endif
