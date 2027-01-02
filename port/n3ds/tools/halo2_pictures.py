#!/usr/bin/env python3
"""halo2_pictures.py <folder of <level>.png> <folder for h2_<level>.bmp> <output.fhp>: the map list's pictures of Halo 2's levels.

The pictures are the levels' own, as the fork's Windows game writes them with HALO_H2_DUMP_MAP_PICTURES=<folder>
(docs/HALO2-LEVELS.md). Each is cut to the map list's shape and made a small .bmp; all of them are one pack
(data_pack.py), which the game downloads for a card that has levels without pictures (engine_level_download.c). Its size
and SHA-256 go in port/n3ds/include/halo2_pictures.inl. Python 3 with Pillow. GPL-3.0-or-later."""
import hashlib
import os
import subprocess
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
# (ui_map_list.c's PICTURE_SHAPE_WIDTH and _HEIGHT)
WIDTH, HEIGHT = 140, 114


def main():
    source, folder, output = sys.argv[1:4]
    os.makedirs(folder, exist_ok=True)
    made = []
    for name in sorted(os.listdir(source)):
        if not name.endswith('.png'):
            continue
        picture = Image.open(os.path.join(source, name)).convert('RGB')
        wide = min(picture.width, picture.height * WIDTH // HEIGHT)
        high = min(picture.height, picture.width * HEIGHT // WIDTH)
        left, top = (picture.width - wide) // 2, (picture.height - high) // 2
        path = os.path.join(folder, 'h2_%s.bmp' % name[:-4])
        if os.path.exists(path):
            os.remove(path)   # (it may be a hard link)
        picture.crop((left, top, left + wide, top + high)).resize((WIDTH, HEIGHT), Image.LANCZOS).save(path)
        made.append(path)
    subprocess.run([sys.executable, os.path.join(HERE, 'data_pack.py'), output, *made], check=True)
    with open(output, 'rb') as pack:
        data = pack.read()
    with open(os.path.join(HERE, '..', 'include', 'halo2_pictures.inl'), 'w', newline='\n') as out:
        out.write('/* made by port/n3ds/tools/halo2_pictures.py: the levels\' pictures to download: name, bytes, SHA-256 */\n')
        out.write('{"%s", %d, "%s"}\n' % (os.path.basename(output)[:-4], len(data), hashlib.sha256(data).hexdigest()))
    print('%d pictures, %d bytes' % (len(made), len(data)))


if __name__ == '__main__':
    main()
