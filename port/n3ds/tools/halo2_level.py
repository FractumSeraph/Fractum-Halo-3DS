#!/usr/bin/env python3
"""halo2_level.py <made level> <output folder>: a Halo 2 level the fork's own level maker wrote, made the 3DS's.

The level maker (ChupathingyCE's Halo 2 mode, in the Windows build) writes an Xbox cache file of Halo's format with
HALO_H2_LEVEL_EXPORT (docs/HALO2-LEVELS.md). This writes <output folder>/h2_<level>.map from it: inflated, named
h2_<level>, its bitmaps' runtime words as an Xbox map's file has them, its default light dimmed (the PC lights an
object that stands over no lightmap by Halo 2's own baked light, the 3DS by this default alone), its players' starts
given their games and teams, and its battle rifle firing its burst's three rounds as one shot (a burst is the Halo 2
mode's own code, which the 3DS has not). Its relocations and textures are then the setup tool's work (HaloSetup.Tests map). Python 3, no packages. GPL-3.0-or-later."""
import os, struct, sys, zlib

BASE = 0x803a6000
HEADER = 2048
# struct structure_bsp's default lighting: the ambient colour, and the first distant light's
AMBIENT, DISTANT = 0x2c, 0x3c
# struct weapon_definition's triggers, and a trigger's fields
TRIGGERS, RATE_OF_FIRE, ROUNDS_PER_SHOT, PROJECTILES_PER_SHOT = 0x4fc, 0x04, 0x22, 0x6e
# struct scenario's starting locations and netgame flags, and the game type that is every game
STARTS, FLAGS, ALL_GAMES = (0x354, 52), (0x378, 148), 12
CAPTURE_GAMES = (1, 12, 14)  # a start of these is one in Capture the Flag
# the battle rifle's burst, and how many it fires a second
BURST, BURSTS_A_SECOND = 3, (2.3, 2.3)


def starts(data, tags, word, scenario):
    """Players' starts, so that both teams have some in Capture the Flag: of every game where the level gives them none
    or Slayer alone, and each of the team whose flag is nearer where a team has none (Halo 2 chooses a start by other
    rules)."""
    def block(offset, size):
        return [tags + word(scenario + offset + 4) - BASE + size * index for index in range(word(scenario + offset))]

    def teams():
        return {struct.unpack_from('<h', data, place + 16)[0] for place in places
                if any(kind in CAPTURE_GAMES for kind in struct.unpack_from('<4h', data, place + 20))}

    places = block(*STARTS)
    if not teams():
        for place in places:
            struct.pack_into('<h', data, place + 20, ALL_GAMES)
    flags = {}
    for flag in block(*FLAGS):
        kind, team = struct.unpack_from('<2h', data, flag + 16)
        if kind == 0 and team in (0, 1):
            flags[team] = struct.unpack_from('<3f', data, flag)
    if len(flags) == 2 and not teams() >= {0, 1}:
        for place in places:
            at = struct.unpack_from('<3f', data, place)
            away = [sum((a - b) ** 2 for a, b in zip(at, flags[team])) for team in (0, 1)]
            struct.pack_into('<h', data, place + 16, 0 if away[0] <= away[1] else 1)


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
        if word(entry) == 0x77656170 and text(word(entry + 16) - BASE) == 'h2\\weapons\\battle_rifle':   # weap
            trigger = tags + word(word(entry + 20) - BASE + TRIGGERS + 4) - BASE
            struct.pack_into('<2f', data, trigger + RATE_OF_FIRE, *BURSTS_A_SECOND)
            struct.pack_into('<H', data, trigger + ROUNDS_PER_SHOT, BURST)
            struct.pack_into('<H', data, trigger + PROJECTILES_PER_SHOT, BURST)
        if word(entry) != 0x6269746d:   # bitm
            continue
        group = word(entry + 20) - BASE
        for bitmap in range(word(group + 96)):
            struct.pack_into('<3I', data, tags + word(group + 100) - BASE + 48 * bitmap + 36, 0xffffffff, 0, 0)
    scenario = word(directory + 32 * (word(4) & 0xffff) + 20) - BASE
    starts(data, tags, word, scenario)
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
    print('%s: %d tags, %d KB of tags, %d KB' % (path, count, size // 1024, length // 1024))


if __name__ == '__main__':
    if len(sys.argv) != 3:
        raise SystemExit(__doc__)
    level(sys.argv[1], sys.argv[2])
