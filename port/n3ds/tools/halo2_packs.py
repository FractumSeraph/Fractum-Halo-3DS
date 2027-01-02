#!/usr/bin/env python3
"""halo2_packs.py <folder of h2_* files> <output folder> [--list-only]: each Halo 2 level as the pack the game downloads.

Writes <output folder>/h2_<level>.fhp (data_pack.py) for every level of the folder, and port/n3ds/include/halo2_levels.inl:
each pack's size and SHA-256, which the game compares what it downloads with (engine_level_download.c). The packs then go
where LEVEL_ADDRESS there says; levels made anew go in a folder of their own, as older games still ask for the older.
Python 3, no packages. GPL-3.0-or-later."""
import hashlib
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))


def main():
    source, output = sys.argv[1:3]
    os.makedirs(output, exist_ok=True)
    levels = sorted(name[:-4] for name in os.listdir(source) if name.startswith('h2_') and name.endswith('.map'))
    if '--list-only' not in sys.argv:
        running = []
        for level in levels:
            files = [os.path.join(source, name) for name in sorted(os.listdir(source))
                     if name.startswith(level + '.') or name.startswith(level + '-bsp')]
            running.append(subprocess.Popen([sys.executable, os.path.join(HERE, 'data_pack.py'),
                                             os.path.join(output, level + '.fhp'), *files], stdout=subprocess.DEVNULL))
            if len(running) >= 3:
                if any(one.wait() for one in running):
                    raise SystemExit('a pack failed')
                running = []
        if any(one.wait() for one in running):
            raise SystemExit('a pack failed')
    lines = ['/* made by port/n3ds/tools/halo2_packs.py: the Halo 2 levels to download: name, bytes, SHA-256 */']
    total = 0
    for level in levels:
        with open(os.path.join(output, level + '.fhp'), 'rb') as pack:
            data = pack.read()
        total += len(data)
        lines.append('{"%s", %d, "%s"},' % (level, len(data), hashlib.sha256(data).hexdigest()))
    with open(os.path.join(HERE, '..', 'include', 'halo2_levels.inl'), 'w', newline='\n') as out:
        out.write('\n'.join(lines) + '\n')
    print('%d levels, %d MB' % (len(levels), total // 1000000))


if __name__ == '__main__':
    if len(sys.argv) < 3:
        raise SystemExit(__doc__)
    main()
