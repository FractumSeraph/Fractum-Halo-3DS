#!/usr/bin/env python3
"""halo2_level.py <made level> <output folder>: a Halo 2 level the fork's own level maker wrote, made the 3DS's.

The level maker (ChupathingyCE's Halo 2 mode, in the Windows build) writes an Xbox cache file of Halo's format with
HALO_H2_LEVEL_EXPORT (docs/HALO2-LEVELS.md). This writes <output folder>/h2_<level>.map from it: inflated, named
h2_<level>, its bitmaps' runtime words as an Xbox map's file has them, its default light dimmed (the PC lights an
object that stands over no lightmap by Halo 2's own baked light, the 3DS by this default alone), and the netgame flags
put where the computers' game puts them as it loads the level. Nothing else a game
plays by is changed: a computer and a 3DS must hold the same level to play together. The level's state file, <level>.nst
beside <made level> (HALO_H2_STATE_EXPORT), goes with it, and the whole level's play digest, <level>.digest. Its relocations and textures are then the setup tool's work
(HaloSetup.Tests map). Python 3, no packages. GPL-3.0-or-later."""
import os, struct, sys, zlib

BASE = 0x803a6000
HEADER = 2048
# struct structure_bsp's default lighting: the ambient colour, and the first distant light's
AMBIENT, DISTANT = 0x2c, 0x3c
# the netgame flags the computers' game moves in a loaded level, the Xbox's places where the Collection's are others
# (port/linux/game/halo2/h2_rules.c, h2_rules_xbox_place_table): level, flag type, x, y, z, the z it gives
PLACES = (('dune', 6, 54.9392, -186.854, -1.44361, -1.34360909), ('dune', 6, 64.3922, -135.0, -2.25971, -2.15971088))


def level(source, folder):
    data = bytearray(open(source, 'rb').read())
    if data[:4] != b'daeh' or struct.unpack_from('<I', data, 4)[0] != 5:
        raise SystemExit('%s: not an Xbox map' % source)
    length = struct.unpack_from('<I', data, 8)[0]
    if len(data) != length:
        data = data[:HEADER] + bytearray(zlib.decompress(bytes(data[HEADER:])))
    if len(data) != length:
        raise SystemExit('%s: %d bytes, not %d' % (source, len(data), length))
    name = data[32:64].split(b'\0')[0].decode('ascii')
    if not name.startswith('h2_'):
        name = 'h2_' + name
    if len(name) > 31:
        raise SystemExit('%s: too long a name' % name)
    tags, size = struct.unpack_from('<II', data, 16)

    def word(at):
        if not 0 <= at <= size - 4:
            raise SystemExit('%s: an address past its tags' % source)
        return struct.unpack_from('<I', data, tags + at)[0]

    def text(at):
        return bytes(data[tags + at:data.index(0, tags + at)]).decode('latin1')

    directory, count = word(0) - BASE, word(12)
    for index in range(count):
        entry = directory + 32 * index
        if word(entry) != 0x6269746d:   # bitm
            continue
        group = word(entry + 20) - BASE
        for bitmap in range(word(group + 96)):
            struct.pack_into('<3I', data, tags + word(group + 100) - BASE + 48 * bitmap + 36, 0xffffffff, 0, 0)
    scenario = word(directory + 32 * (word(4) & 0xffff) + 20) - BASE
    flags, first = word(scenario + 0x378), word(scenario + 0x37c) - BASE
    for made, kind, *place, given in PLACES:
        if name != 'h2_' + made:
            continue
        for at in range(tags + first, tags + first + 148 * flags, 148):
            x, y, z, _, its = struct.unpack_from('<4fh', data, at)
            if its == kind and abs(x - place[0]) < 0.01 and abs(y - place[1]) < 0.01 and abs(z - place[2]) < 0.001:
                struct.pack_into('<f', data, at + 8, given)
                break
        else:
            raise SystemExit('%s: a netgame flag to move is not there' % source)
    # (struct scenario's structure BSPs: a file offset, a size, an address)
    for index in range(word(scenario + 0x5a4)):
        reference = word(scenario + 0x5a8) - BASE + 32 * index
        offset, address = word(reference), word(reference + 8)
        structure = offset + struct.unpack_from('<I', data, offset)[0] - address
        struct.pack_into('<3f', data, structure + AMBIENT, 0.30, 0.30, 0.32)
        struct.pack_into('<3f', data, structure + DISTANT, 0.50, 0.50, 0.53)
    data[32:64] = name.encode('ascii').ljust(32, b'\0')
    os.makedirs(folder, exist_ok=True)
    path = os.path.join(folder, name + '.map')
    with open(path, 'wb') as out:
        out.write(data)
    # (the state file, and the digest as its last block: titles/h2_load_state.c's form)
    beside = os.path.splitext(source)[0]
    for needed in (beside + '.nst', beside + '.digest'):
        if not os.path.exists(needed):
            raise SystemExit('%s: not there: the level needs it to play by Halo 2\'s rules' % needed)
    state = bytearray(open(beside + '.nst', 'rb').read())
    digest = int(open(beside + '.digest').read(), 16)
    struct.pack_into('<I', state, 12, struct.unpack_from('<I', state, 12)[0] + 1)
    state += struct.pack('<64sII', b'h2_play_digest', 4, digest)
    with open(os.path.join(folder, name + '.nst'), 'wb') as out:
        out.write(state)
    print('%s: %d tags, %d KB of tags, %d KB' % (path, count, size // 1024, length // 1024))


if __name__ == '__main__':
    if len(sys.argv) != 3:
        raise SystemExit(__doc__)
    level(sys.argv[1], sys.argv[2])
