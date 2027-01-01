"""The HOME menu banner of the installable build (Fractum Halo's CIA): the logo and the name over a few stars, and a
short chord of this script's own.
    python port/n3ds/art/make_banner.py
Writes banner.png (256 x 128) and puts its picture and the sound into banner.bnr beside it, whose model (a flat
plane) is bannertool's (MIT licence). Needs Pillow and NumPy; only for changing the art, the build uses banner.bnr.
"""
from pathlib import Path
import struct

import numpy as np
from PIL import Image, ImageDraw, ImageFilter, ImageFont

HERE = Path(__file__).resolve().parent
WIDTH, HEIGHT, RATE = 256, 128, 32000


def picture():
    banner = Image.new('RGB', (WIDTH, HEIGHT), (4, 8, 18))
    rng = np.random.default_rng(7)
    sky = ImageDraw.Draw(banner)
    for x, y, v in zip(rng.integers(0, WIDTH, 70), rng.integers(0, HEIGHT, 70), rng.integers(40, 150, 70)):
        sky.point((int(x), int(y)), fill=(int(v), int(v), min(255, int(v*1.2))))
    logo = Image.open(HERE/'logo-512.png').convert('RGB').resize((112, 112), Image.LANCZOS)
    mask = Image.new('L', (112, 112), 0)
    ImageDraw.Draw(mask).ellipse((2, 2, 110, 110), fill=255)
    banner.paste(logo, (6, 8), mask.filter(ImageFilter.GaussianBlur(3)))
    draw = ImageDraw.Draw(banner)
    names = ['C:/Windows/Fonts/segoeuib.ttf', '/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf']
    name = next((n for n in names if Path(n).is_file()), None)
    big, small = (ImageFont.truetype(name, size) for size in (28, 11))
    for text, y, font, colour in (('Fractum', 26, big, (120, 226, 214)), ('Halo', 54, big, (232, 240, 244)),
                                  ('campaign and online', 92, small, (150, 180, 190))):
        draw.text((127, y+1), text, font=font, fill=(0, 0, 0))
        draw.text((126, y), text, font=font, fill=colour)
    return banner


def tiled(image):
    """The picture as the console's RGBA4444 texture: 8 x 8 tiles, each in Morton order."""
    pixels = np.asarray(image.convert('RGBA'), np.uint16) >> 4
    words = pixels[..., 0] << 12 | pixels[..., 1] << 8 | pixels[..., 2] << 4 | pixels[..., 3]
    order = sorted(range(64), key=lambda i: sum((i >> b & 1) << 2*b | (i >> b+3 & 1) << 2*b+1 for b in range(3)))
    out = [words[y:y+8, x:x+8].reshape(64)[order] for y in range(0, HEIGHT, 8) for x in range(0, WIDTH, 8)]
    return np.concatenate(out).astype('<u2').tobytes()


def chord():
    """2.6 seconds: four low voices swelling and fading, a little apart in each ear."""
    t = np.arange(int(RATE*2.6))/RATE
    shape = np.minimum(1, t/.35)*np.clip((2.6-t)/1.2, 0, 1)**1.5
    ears = []
    for detune in (.9985, 1.0015):
        wave = sum(level*np.sin(2*np.pi*f*detune*k*t)/k**1.6 for f, level in ((110, 1), (164.81, .7), (220, .6), (277.18, .5))
                   for k in (1, 2, 3))
        ears.append(wave*shape)
    peak = max(np.abs(e).max() for e in ears)
    return [(e/peak*.55*32767).astype('<i2').tobytes() for e in ears]


def cwav(channels):
    """A BCWAV (3dbrew): PCM16, no loop, each channel's samples in a block."""
    align = lambda v: (v+31)//32*32
    count, samples = len(channels), len(channels[0])//2
    table = 0x1C+4+8*count
    info_size, span = align(table+0x14*count), align(samples*2)
    data_size = 0x20+span*count
    info = bytearray(info_size)
    struct.pack_into('<4sIBBHIIII', info, 0, b'INFO', info_size, 1, 0, 0, RATE, 0, samples, 0)
    struct.pack_into('<I', info, 0x1C, count)
    data = bytearray(data_size)
    struct.pack_into('<4sI', data, 0, b'DATA', data_size)
    for c, raw in enumerate(channels):
        struct.pack_into('<HHI', info, 0x20+8*c, 0x7100, 0, 4+8*count+0x14*c)
        struct.pack_into('<HHIHHiI', info, table+0x14*c, 0x1F00, 0, 0x18+span*c, 0, 0, -1, 0)
        data[0x20+span*c:0x20+span*c+len(raw)] = raw
    head = bytearray(0x40)
    struct.pack_into('<4sHHIIHHHHIIHHII', head, 0, b'CWAV', 0xFEFF, 0x40, 0x02010000, 0x40+info_size+data_size,
                     2, 0, 0x7000, 0, 0x40, info_size, 0x7001, 0, 0x40+info_size, data_size)
    return bytes(head+info+data)


def lz11_read(source):
    size, out, at = int.from_bytes(source[1:4], 'little'), bytearray(), 4
    while len(out) < size:
        flags, at = source[at], at+1
        for bit in range(7, -1, -1):
            if len(out) >= size:
                break
            if not flags >> bit & 1:
                out.append(source[at]); at += 1
                continue
            kind = source[at] >> 4
            extra = {0: 1, 1: 2}.get(kind, 0)
            value = int.from_bytes(source[at:at+2+extra], 'big'); at += 2+extra
            length = (value >> 12 & (0xFF if extra == 1 else 0xFFFF))+(0x11 if extra == 1 else 0x111) if extra else kind+1
            for _ in range(length):
                out.append(out[-(value & 0xFFF)-1])
    return out


def lz11_write(data):
    """Literals and runs of the last two bytes' pair (the sky): small enough, and simple."""
    out, at = bytearray(b'\x11'+len(data).to_bytes(3, 'little')), 0
    while at < len(data):
        flags, body = 0, bytearray()
        for bit in range(7, -1, -1):
            if at >= len(data):
                break
            run = 0
            while at >= 2 and run < 16 and at+run < len(data) and data[at+run] == data[at+run-2]:
                run += 1
            if run >= 3:
                flags |= 1 << bit
                body += ((run-1) << 12 | 1).to_bytes(2, 'big'); at += run
            else:
                body.append(data[at]); at += 1
        out.append(flags); out += body
    return out


def main():
    image = picture()
    image.save(HERE/'banner.png')
    path = HERE/'banner.bnr'
    old = path.read_bytes()
    model = lz11_read(old[struct.unpack_from('<I', old, 8)[0]:])
    texture = tiled(image)
    model[-len(texture):] = texture             # (the model file's last block is its one texture)
    packed = lz11_write(bytes(model))
    assert lz11_read(packed) == model
    packed += bytes(-(0x88+len(packed)) % 32)
    head = bytearray(old[:0x88])
    struct.pack_into('<I', head, 0x84, 0x88+len(packed))
    path.write_bytes(bytes(head+packed)+cwav(chord()))
    print(path, path.stat().st_size)


if __name__ == '__main__':
    main()
