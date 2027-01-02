# Halo 2's multiplayer levels on the 3DS

A **New 3DS** plays Halo 2's 25 multiplayer levels by Halo 2's own rules, and
plays them **with computers in Halo 2 mode**: it joins their games and they join
its games, on the same network or over the internet. The map list shows the
levels after Halo's own maps, as `Lockout [HALO 2]`.

## Getting the levels

- **The complete CIA** carries them, and Halo's own maps with them. Its first
  start puts them on the SD card (about 7 GB; 4 GB of it Halo's).
- **In the game**: join a game on a level you do not have and the game offers to
  download it (31 to 40 MB), then joins. It fetches the one level from the
  fork's site and checks its size and SHA-256.
- **Made by yourself**: below.

The map list's pictures of the levels (`h2_<level>.bmp`) are in the complete CIA
too, and come with a level's download. A card whose levels have none gets them
(1 MB) by itself, when the game looks for an update (`update.auto`).

To hold two weapons: with one that pairs in hand (the SMG, magnum, needler,
plasma pistol or plasma rifle), stand over another and hold **Y**. **ZR** fires
the right one, **ZL** the left one, **X** reloads both, and a short press of
**Y** drops the left one.

A level takes about 120 MB of the card: `h2_<level>.map`, `.nrl`, `-bsp0.nrl`,
`.ntx` and `.nst`, in `halo-source/`.

## What is not as on a computer

- The HUD is Halo's, not Halo 2's. While you hold two weapons, the touch screen
  shows the left one's ammunition in place of the grenades, which Halo 2 does not
  let you throw then.
- Halo 2's own menus, medals, announcer, emblems, shadows and particle styles
  are not here.
- Halo 2's campaign is not here, and neither are Halo 3 and ODST: a Halo 3
  level's tags take about 55 MB, more than a New 3DS has room for.
- An original 3DS does not have the memory for these levels.

## How it works

ChupathingyCE's Halo 2 mode, which the FractumSeraph/OpenCE fork carries, makes
a level of Halo's own format from a level of the Master Chief Collection's
Halo 2. That level maker needs a 64-bit computer and several hundred MB of
memory, so a computer makes each level once and the 3DS reads the result as it
reads an Xbox map.

The mode's **rules** do run here (`port/linux/game/halo2`, the files
`port/n3ds/sources.json` lists): weapons, damage, vehicles and their handling,
boarding, dual wielding, the sword's lunge, spawns, items, Assault and
Territories. On a computer they read many of their numbers from Halo 2's own map
file as the level loads. Those numbers, as they stand after loading, are the
level's **state file** (`.nst`).

Both machines must hold the same level. At the start of a game they compare the
level's *play digest* (collision, starting points, netgame flags, items, every
weapon's numbers) and leave if it differs. `halo-source-engine.log` says
`halo2: the host's level plays by …, as ours does`.

## Making them

Needed: the fork's 64-bit Windows build, from a commit with
`HALO_H2_STATE_EXPORT`; the Collection's `halo2\h2_maps_win64_dx11` files as
that build's Halo 2 mode wants them; the Xbox's `bloodgulch.map`; Python 3; and
.NET 10 (or its Docker image).

1. Let the fork's dedicated server start a game on the level, with

   | Setting | Why |
   | --- | --- |
   | `HALO_H2_LEVEL_EXPORT=<folder>` | writes the level made there, `<level>.map` |
   | `HALO_H2_DIRECT=0`, `HALO_H2_SIDECAR=0`, `HALO_H2_HEADLESS=0` | the whole level in one file, its pictures inside |
   | `HALO_H2_MAXIMUM_TEXTURE=128` | no more than the 3DS draws |

2. Host a Slayer game on the level with the same build in Halo 2 mode, with the
   `SIDECAR`, `HEADLESS` and `MAXIMUM_TEXTURE` settings above and
   `HALO_H2_STATE_EXPORT=<folder>`. It writes `<level>.nst` and
   `<level>.digest` once the game has started. Put both beside `<level>.map`.
3. `python port/n3ds/tools/halo2_level.py <level>.map <output>` writes
   `<output>/h2_<level>.map` and `.nst` (its own text says what it changes).
4. `dotnet HaloSetup.Tests.dll map <output>/h2_<level>.map <output> h2_<level>`
   (`port/n3ds/setup/Tests`) writes its relocations, `h2_<level>.nrl` and
   `h2_<level>-bsp0.nrl`, and its textures, `h2_<level>.ntx`. Do it again after
   any change to the map: the game refuses relocations that are not its map's.
5. Copy the five files to `halo-source/` on the SD card. A picture beside them,
   `h2_<level>.bmp`, is the map list's: run the Windows build once with
   `HALO_H2_DUMP_MAP_PICTURES=<folder>`, then `halo2_pictures.py` on the folder.

A level and its state file belong to one version of the mode's level maker
(`h2_net_stamp.c`, 7 here). When the fork's stamp changes, make them again.

### Packs

- `port/n3ds/tools/data_pack.py` puts files in one compressed pack (`.fhp`); its
  text has the format. Files that share data share it in the pack.
- `port/n3ds/tools/halo2_packs.py <levels> <output>` makes each level's pack and
  `port/n3ds/include/halo2_levels.inl`, the sizes and SHA-256 the game checks a
  download by. The packs go to the folder `engine_level_download.c` names. Levels
  made anew go in a new folder, as older games ask for the older ones.
- `build.py --makerom --data-pack <pack>` also writes `Halo3DS-complete.cia`,
  the CIA with that pack inside. `engine_data_pack.c` unpacks it at the first
  start. It goes on where it stopped if it is interrupted, and **START** closes
  it.

The levels and the complete CIA hold the games' data. They are not in this
repository or its releases.

## In the engine

- `engine_halo2.c`: which games are Halo 2's. On a computer Halo 2 is a mode of
  the whole program; here it is the map's. It also turns the levels' names into
  the computers' and back, and reads the state file.
- `engine_modes_off.c`: what the parts of the modes that are not here answer.
- `engine_level_download.c`, and `map_download.c` and `browser_screen.c`, which
  offer and show it.
- `engine_cache.c`: `n3ds_engine_halo2_levels` lists the card's `h2_*.map`, and
  `n3ds_engine_map_is_halo2` tells one is loaded. `N3DS_TAG_DATA_MAXIMUM`
  (`cache_reader.h`) is 34 MB, where the Xbox's own maps end at 22 MB.
- `engine_ce_cache.inl`: a level's tags (up to 33.3 MB) go in the 32 MiB kept
  for Halo PC maps, as the heap has no second piece that large. A campaign level
  gets that memory back.
- `ui_map_list.c` (`n3ds_halo2_rows`): their rows and names.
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
- `objects.c`: scenery's "any" shader permutation is the shader's own (crates
  were white), and a vehicle part driven by a function past Halo's four is off.
- `ui_widget_game_data_input_functions.c`: the lobby's name and picture.

## Tested

In the Azahar emulator as a New 3DS, not on a console: joining a computer's
Slayer game on all 25 levels; Capture the Flag, King of the Hill and Oddball on
some; hosting for a computer; joining by internet invite; driving a Ghost in a
computer's game; a level downloaded and joined.
