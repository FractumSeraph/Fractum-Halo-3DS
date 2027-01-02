#!/usr/bin/env python3
"""data_pack.py <output.fhp> <folder or file> ...: the SD card's game files in one compressed pack.

What the complete CIA carries in its RomFS (data.fhp, build.py --data-pack) and what a Halo 2 level's download is
(docs/HALO2-LEVELS.md). The console puts the files on the SD card from it: port/n3ds/src/engine_data_pack.c, which
says the same format. A folder's files keep their paths below it; a file goes by its name.
data_pack.py --check <pack> reads one back whole, every file's CRC compared. --list <pack> names its files.

The levels share most of what they hold (sounds, textures, weapons), at other places: a run of 512-byte blocks that is
already in the pack is not put in again, if it is MINIMUM_RUN blocks or longer. Little endian:

  header, 64 bytes: 'FHDP', version 1, files, extents, blocks (u32 each), bytes of a block uncompressed (u32),
      the data's bytes uncompressed, the blocks' place in the pack, the pack's size (u64 each), the CRC-32 of all
      from the end of the header to the blocks (u32), 0
  files, 96 bytes each: name (64, '/' between folders), size (u64), CRC-32, flags (1: a Halo 2 level's, 2: for a New
      3DS alone), first extent, extents (u32 each), 0 (u64)
  extents, 8 bytes each: the first 512-byte block of the uncompressed data, how many (u32 each); a file is its
      extents in order, cut at its size
  blocks' compressed sizes (u32 each); one as large as it is uncompressed is stored as it is
  the blocks, each a zlib stream

Python 3, no packages. GPL-3.0-or-later."""
import multiprocessing
import os
import struct
import sys
import tempfile
import zlib

UNIT = 512
BLOCK = 256 * 1024
MINIMUM_RUN = 16
HEADER = '<4s5I3QII'
FILE = '<64sQIIIIQ'


def flags_of(name):
    leaf = name.rsplit('/', 1)[-1]
    if leaf.startswith('h2_'):
        return 3
    return 2 if name.startswith('custom_maps/') else 0


def compress(block):
    packed = zlib.compress(block, 9)
    return packed if len(packed) < len(block) else block


def blocks_of(path):
    with open(path, 'rb') as data:
        while True:
            block = data.read(BLOCK)
            if not block:
                return
            yield block


def inputs(arguments):
    found = []
    for argument in arguments:
        if os.path.isdir(argument):
            for folder, _, names in os.walk(argument):
                for name in names:
                    path = os.path.join(folder, name)
                    found.append((os.path.relpath(path, argument).replace(os.sep, '/'), path))
        else:
            found.append((os.path.basename(argument), argument))
    # (Halo's own first, so that a card short of room has those; a level's files together, its .map first)
    found.sort(key=lambda entry: (flags_of(entry[0]) != 0, flags_of(entry[0]) & 1,
                                  os.path.splitext(entry[0])[0].split('-bsp')[0], not entry[0].endswith('.map'), entry[0]))
    return found


def pack(output, arguments):
    files, extents, where, keys = [], [], {}, []
    with tempfile.TemporaryFile(dir=os.path.dirname(os.path.abspath(output))) as unique:
        for name, path in inputs(arguments):
            if len(name.encode()) > 63:
                raise SystemExit('%s: too long a name' % name)
            with open(path, 'rb') as source:
                data = source.read()
            first, size, crc = len(extents), len(data), zlib.crc32(data)
            data += bytes(-size % UNIT)
            hashes = [hash(data[at:at + UNIT]) for at in range(0, len(data), UNIT)]
            at, count = 0, len(hashes)
            pending = None      # (the run of new blocks being gathered: where it starts in this file)

            def put(end):
                start = len(keys)
                unique.write(data[pending * UNIT:end * UNIT])
                keys.extend(hashes[pending:end])
                for index in range(pending, end):
                    where.setdefault(hashes[index], start + index - pending)
                extents.append((start, end - pending))

            while at < count:
                there = where.get(hashes[at])
                run = 0
                if there is not None:
                    limit = min(count - at, len(keys) - there)
                    while run < limit and hashes[at + run] == keys[there + run]:
                        run += 1
                if run >= MINIMUM_RUN or (run and at + run == count):
                    if pending is not None:
                        put(at)
                        pending = None
                    extents.append((there, run))
                    at += run
                else:
                    if pending is None:
                        pending = at
                    at += 1
            if pending is not None:
                put(count)
            files.append((name.encode(), size, crc, flags_of(name), first, len(extents) - first, 0))
            print('%-32s %9d KB, %5d extents' % (name, size // 1024, len(extents) - first), flush=True)
        unique.flush()
        total = len(keys) * UNIT
        count = (total + BLOCK - 1) // BLOCK
        index = len(files) * struct.calcsize(FILE) + len(extents) * 8 + count * 4
        begin = 64 + index
        sizes = []
        unique.seek(0)
        with open(output, 'wb') as out, multiprocessing.Pool(min(12, os.cpu_count() or 1)) as pool:
            out.seek(begin)
            for packed in pool.imap(compress, iter(lambda: unique.read(BLOCK), b''), chunksize=8):
                sizes.append(len(packed))
                out.write(packed)
            end = out.tell()
            table = b''.join(struct.pack(FILE, *entry) for entry in files)
            table += b''.join(struct.pack('<II', *entry) for entry in extents)
            table += struct.pack('<%dI' % len(sizes), *sizes)
            assert len(table) == index
            out.seek(0)
            out.write(struct.pack(HEADER, b'FHDP', 1, len(files), len(extents), len(sizes), BLOCK, total, begin, end,
                                  zlib.crc32(table), 0).ljust(64, b'\0'))
            out.write(table)
    print('%s: %d files, %d MB, as %d MB (%d MB compressed), %d extents' % (output, len(files),
          sum(entry[1] for entry in files) // 1000000, total // 1000000, end // 1000000, len(extents)))


def check(path, names_only=False, cache_blocks=64):
    with open(path, 'rb') as data:
        magic, version, files, extents, blocks, block, total, begin, end, crc, _ = struct.unpack_from(HEADER, data.read(64))
        if magic != b'FHDP' or version != 1:
            raise SystemExit('%s: not a pack' % path)
        table = data.read(begin - 64)
        if zlib.crc32(table) != crc or os.path.getsize(path) != end:
            raise SystemExit('%s: damaged' % path)
        at = files * struct.calcsize(FILE)
        ranges = struct.unpack_from('<%dI' % (2 * extents), table, at)
        sizes = struct.unpack_from('<%dI' % blocks, table, at + 8 * extents)
        places = [begin]
        for size in sizes:
            places.append(places[-1] + size)
        cache, reads, bad = {}, 0, 0
        for number in range(files):
            name, size, crc, flags, first, count, _ = struct.unpack_from(FILE, table, number * struct.calcsize(FILE))
            name = name.split(b'\0')[0].decode()
            if names_only:
                print('%12d %08x %d %s' % (size, crc, flags, name))
                continue
            got, left = 0, size
            for index in range(first, first + count):
                place, length = ranges[2 * index] * UNIT, min(ranges[2 * index + 1] * UNIT, left)
                left -= length
                while length:
                    which = place // block
                    if which in cache:
                        raw = cache.pop(which)
                    else:
                        data.seek(places[which])
                        raw, reads = data.read(sizes[which]), reads + 1
                        if len(raw) != min(block, total - which * block):
                            raw = zlib.decompress(raw)
                        if len(cache) >= cache_blocks:
                            del cache[next(iter(cache))]
                    cache[which] = raw
                    part = raw[place % block:place % block + length]
                    got = zlib.crc32(part, got)
                    place, length = place + len(part), length - len(part)
            if got != crc or left:
                print('%s: WRONG' % name)
                bad += 1
        if not names_only:
            print('%s: %d files, %d wrong; %d MB of blocks unpacked with %d kept at once' %
                  (path, files, bad, reads * block // 1000000, cache_blocks))
        return bad


if __name__ == '__main__':
    if len(sys.argv) == 3 and sys.argv[1] in ('--check', '--list'):
        raise SystemExit(1 if check(sys.argv[2], sys.argv[1] == '--list') else 0)
    if len(sys.argv) < 3:
        raise SystemExit(__doc__)
    pack(sys.argv[1], sys.argv[2:])
