# Halo 2's multiplayer levels on the 3DS

A **New 3DS** plays Halo 2's multiplayer levels, with Halo 2's weapons,
vehicles and Spartans, by this engine's rules. The map list shows them after
Halo's own maps, as `Lockout [HALO 2]`.

## How it works

ChupathingyCE's Halo 2 mode, which the FractumSeraph/OpenCE fork carries, makes
a level of Halo's own format from a level of the Master Chief Collection's
Halo 2. It is some 250,000 lines and needs a 64-bit computer. None of it runs
here: a computer makes each level once, and the 3DS reads the result as it
reads an Xbox map.

What the 3DS has not, because it is the mode's own code: Halo 2's HUD, dual
wielding, the sword's lunge, boarding, the lock-on, Halo 2's vehicle handling,
its game rules. The battle rifle fires its burst's three rounds at once. A
computer in Halo 2 mode and a 3DS cannot join each other.

The levels hold the games' data: they are made by whoever has the games, and
are not in this repository.

## Making them

Needed: the fork's 64-bit Windows build, from a commit with
`HALO_H2_LEVEL_EXPORT`; the Collection's `halo2\h2_maps_win64_dx11` files as
that build's Halo 2 mode wants them; the Xbox's `bloodgulch.map`; Python 3; and
.NET 10 (or its Docker image).

1. Let the fork's dedicated server start a game on the level, with

   | Setting | Why |
   | --- | --- |
   | `HALO_H2_LEVEL_EXPORT=<folder>` | writes the level made there, `<level>.map` |
   | `HALO_H2_DIRECT=0`, `HALO_H2_SIDECAR=0`, `HALO_H2_HEADLESS=0` | the whole level in one file, its pictures inside |
   | `HALO_H2_GLOBALS_ITEMS=0` | only the weapons and vehicles the level places (20 MB of tags for Lockout, not 31) |
   | `HALO_H2_MAXIMUM_TEXTURE=128` | no more than the 3DS draws |

2. `python port/n3ds/tools/halo2_level.py <level>.map <output>` writes
   `<output>/h2_<level>.map` (its own text says what it changes).
3. `dotnet HaloSetup.Tests.dll map <output>/h2_<level>.map <output> h2_<level>`
   (`port/n3ds/setup/Tests`) writes its relocations, `h2_<level>.nrl` and
   `h2_<level>-bsp0.nrl`, and its textures, `h2_<level>.ntx`. Do it again after
   any change to the map: the game refuses relocations that are not its map's.
4. Copy the four files to `halo-source/` on the SD card. A picture beside them,
   `h2_<level>.bmp`, is the map list's.

A level takes about 100 MB of the card.

## In the engine

- `engine_cache.c`: `n3ds_engine_halo2_levels` lists the card's `h2_*.map`, and
  `n3ds_engine_map_is_halo2` tells one is loaded. `N3DS_TAG_DATA_MAXIMUM`
  (`cache_reader.h`) is 26 MB, where the Xbox's own maps end at 22 MB.
- `ui_map_list.c` (`n3ds_halo2_rows`): their rows and names.
- `halo2_hooks.h`: `HALO2_FP_OWN_ARMS` by the weapon's flag alone (a Halo 2
  weapon's first-person model has its own arms).
- `engine_textures.c`: their lightmaps, a few pages of 1024 pixels, are kept at
  256 pixels, not 64, with twice the texture memory.
- `engine_gpu_renderer.c` (`environment_half_light`) and `object_lights.c`: the
  level maker writes lightmaps at half their light, as the mode's renderer
  doubles them; so does the 3DS, by a combiner stage's output scale.
- `engine_models.c` (`n3ds_gpu_texture_flat`): a cube map where the Xbox's
  shaders have a flat one is left out (it stopped Ivory Tower and Tombstone).
- `engine_transparent.c`: particle flags past the Xbox's three are left out.
- `hs_compile.c`, `hs.c`: the level's scripts load as a Halo PC map's do. One
  that asks for what Halo has not (rain that comes and goes) is left out alone.
- `game_engine.c`: the level's own vehicles are placed, unless the game type
  has none; its vehicle sets name Halo's.
- `objects.c`: scenery's "any" shader permutation is the shader's own (crates
  were white), and a vehicle part driven by a function past Halo's four is off.
- `ui_widget_game_data_input_functions.c`: the lobby's name and picture.

## Halo 3 and ODST

Not here. Halo 3's level maker writes no level file, and a Halo 3 level's tags
take about 55 MB, more than a New 3DS has room for.
