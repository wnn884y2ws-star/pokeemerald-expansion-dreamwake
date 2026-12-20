"""Make the Circadra Equinox overworld frames from its battle front sprite.
Writes rayquaza_cutscene.png (5 frames of 64x64) and rayquaza_still.png (64x64),
plus circadra_equinox.pal, using the battle sprite's palette."""
import sys
from PIL import Image
front_path, out_dir, pal_out = sys.argv[1], sys.argv[2], sys.argv[3]
src = Image.open(front_path)
pal = src.getpalette()[:48]
cols = [tuple(pal[i*3:i*3+3]) for i in range(16)]
f = src.crop((0, 0, 64, 64)).convert('RGBA')
# transparent = palette index 0
idx = src.crop((0, 0, 64, 64))
px = f.load(); ip = idx.load()
for y in range(64):
    for x in range(64):
        if ip[x, y] == 0:
            px[x, y] = (0, 0, 0, 0)
bbox = f.getbbox(); f = f.crop(bbox)

def shrink(size):
    w, h = f.size; s = size / max(w, h)
    im = f.resize((max(1, round(w*s)), max(1, round(h*s))), Image.BOX)
    return im

def to_index(im):
    out = Image.new('P', im.size, 0); out.putpalette(pal + [0]*(768-48))
    a = im.load(); o = out.load()
    for y in range(im.size[1]):
        for x in range(im.size[0]):
            r, g, b, al = a[x, y]
            if al < 110: continue
            best = min(range(1, 16), key=lambda i: (cols[i][0]-r)**2+(cols[i][1]-g)**2+(cols[i][2]-b)**2)
            o[x, y] = best
    return out

def frame(size, lift=0):
    ring = to_index(shrink(size))
    fr = Image.new('P', (64, 64), 0); fr.putpalette(pal + [0]*(768-48))
    w, h = ring.size
    fr.paste(ring, ((64-w)//2, 62-h-lift))
    return fr

frames = [frame(44), frame(44), frame(50), frame(52), frame(52, lift=8)]
sheet = Image.new('P', (320, 64), 0); sheet.putpalette(pal + [0]*(768-48))
for i, fr in enumerate(frames): sheet.paste(fr, (i*64, 0))
sheet.save(f'{out_dir}/rayquaza_cutscene.png', transparency=0)
frame(52).save(f'{out_dir}/rayquaza_still.png', transparency=0)
with open(pal_out, 'w') as fh:
    fh.write('JASC-PAL\r\n0100\r\n16\r\n')
    for c in cols: fh.write(f'{c[0]} {c[1]} {c[2]}\r\n')
