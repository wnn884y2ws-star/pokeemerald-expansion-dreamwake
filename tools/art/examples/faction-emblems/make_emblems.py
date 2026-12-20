"""Draw the Lullaby (Aqua slot) and Dawnwatch (Magma slot) battle-transition emblems.
Writes graphics/battle_transitions/team_{aqua,magma}.png/.bin and evil_team.pal in the repo.
Usage: python3 make_emblems.py <repo> [preview_dir]"""
import sys, math, struct, os
import numpy as np
from PIL import Image, ImageDraw

REPO = sys.argv[1]
PREV = sys.argv[2] if len(sys.argv) > 2 else None
S = 4                       # supersample
W, H = 240, 160

PAL = [(0,0,0),
       (24,20,56),     # 1 Lullaby outline
       (56,48,128),    # 2 indigo
       (128,112,208),  # 3 lavender
       (216,208,248),  # 4 pale moon
       (248,240,176),  # 5 star
       (112,32,8),     # 6 Dawnwatch outline
       (232,104,24),   # 7 orange
       (248,176,40),   # 8 gold
       (255,240,160),  # 9 pale sun
       (64,20,8),      # 10 eye dark
       (0,0,0),(0,0,0),(0,0,0),(0,0,0),
       (255,255,255)]  # 15 white

def canvas():
    im = Image.new('L', (W*S, H*S), 0)
    return im, ImageDraw.Draw(im)

def ell(d, cx, cy, rx, ry, v):
    d.ellipse([(cx-rx)*S, (cy-ry)*S, (cx+rx)*S, (cy+ry)*S], fill=v)

def poly(d, pts, v):
    d.polygon([(x*S, y*S) for x, y in pts], fill=v)

def star(d, cx, cy, r, v, inner=0.3):
    pts = []
    for i in range(8):
        a = math.pi/2*i/2 - math.pi/2
        rr = r if i % 2 == 0 else r*inner
        pts.append((cx+rr*math.cos(a), cy+rr*math.sin(a)))
    poly(d, pts, v)

def arc(d, cx, cy, rx, ry, a0, a1, width, v):
    d.arc([(cx-rx)*S, (cy-ry)*S, (cx+rx)*S, (cy+ry)*S], a0, a1, fill=v, width=int(width*S))

def downsample(im):
    a = np.array(im).reshape(H, S, W, S).transpose(0, 2, 1, 3).reshape(H, W, S*S)
    out = np.zeros((H, W), np.uint8)
    for y in range(H):
        for x in range(W):
            vals, cnt = np.unique(a[y, x], return_counts=True)
            out[y, x] = vals[cnt.argmax()]
    return out

def outline(a, idx):
    nz = a != 0
    grow = np.zeros_like(nz)
    grow[1:] |= nz[:-1]; grow[:-1] |= nz[1:]; grow[:, 1:] |= nz[:, :-1]; grow[:, :-1] |= nz[:, 1:]
    a = a.copy(); a[grow & ~nz] = idx
    return a

def lullaby():
    im, d = canvas()
    cx, cy, r = 108, 82, 70
    # crescent moon (body) with a lighter rim
    ell(d, cx, cy, r, r, 3)
    ell(d, cx-6, cy+4, r-12, r-12, 4)
    ell(d, cx+34, cy-20, r-6, r-6, 0)   # bite out of the moon
    # closed sleeping eye resting in the crescent's curve
    arc(d, cx-30, cy+4, 22, 16, 20, 160, 4, 2)
    for ang in (50, 80, 110, 140):
        a = math.radians(ang)
        x0, y0 = cx-30 + 22*math.cos(a), cy+4 + 16*math.sin(a)
        x1, y1 = cx-30 + 30*math.cos(a), cy+4 + 24*math.sin(a)
        d.line([(x0*S, y0*S), (x1*S, y1*S)], fill=2, width=3*S)
    # stars drifting off the moon's tips
    star(d, 168, 34, 15, 5)
    star(d, 196, 70, 10, 5)
    star(d, 160, 104, 8, 5)
    star(d, 186, 124, 5, 5, 0.4)
    a = downsample(im)
    return outline(a, 1)

def dawnwatch():
    im, d = canvas()
    cx, hy = 120, 116
    # rays
    n = 9
    for i in range(n):
        a = math.pi + math.pi*(i+0.5)/n
        half = math.pi/n*0.38
        tip = 104 if i % 2 == 0 else 86
        pts = [(cx+50*math.cos(a-half*1.6), hy+50*math.sin(a-half*1.6)),
               (cx+tip*math.cos(a), hy+tip*math.sin(a)),
               (cx+50*math.cos(a+half*1.6), hy+50*math.sin(a+half*1.6))]
        poly(d, pts, 7)
    # sun disc above the horizon
    ell(d, cx, hy, 58, 58, 8)
    ell(d, cx, hy, 46, 46, 9)
    d.rectangle([0, (hy+1)*S, W*S, H*S], fill=0)
    # watchful eye
    poly(d, [(cx-34, hy-30)] + [(cx+34*math.cos(t), hy-30-18*math.sin(t)) for t in np.linspace(math.pi, 0, 24)][1:]
            + [(cx+34*math.cos(t), hy-30+16*math.sin(t)) for t in np.linspace(0, math.pi, 24)][1:], 10)
    poly(d, [(cx-28, hy-30)] + [(cx+28*math.cos(t), hy-30-13*math.sin(t)) for t in np.linspace(math.pi, 0, 24)][1:]
            + [(cx+28*math.cos(t), hy-30+11*math.sin(t)) for t in np.linspace(0, math.pi, 24)][1:], 15)
    ell(d, cx, hy-30, 12, 12, 7)
    ell(d, cx, hy-30, 6, 6, 10)
    ell(d, cx+4, hy-34, 3, 3, 15)
    # horizon bars
    d.rectangle([(cx-96)*S, (hy+6)*S, (cx+96)*S, (hy+12)*S], fill=8)
    d.rectangle([(cx-74)*S, (hy+20)*S, (cx+74)*S, (hy+25)*S], fill=7)
    d.rectangle([(cx-50)*S, (hy+33)*S, (cx+50)*S, (hy+37)*S], fill=7)
    a = downsample(im)
    return outline(a, 6)

def write(a, name):
    """Cut a 240x160 index image into unique 8x8 tiles + a 32x32 tilemap (palette 15)."""
    tiles = [bytes(64)]
    lookup = {tiles[0]: 0}
    tmap = [0]*1024
    for r in range(20):
        for c in range(30):
            t = a[r*8:(r+1)*8, c*8:(c+1)*8]
            key = t.tobytes()
            if key not in lookup:
                lookup[key] = len(tiles); tiles.append(key)
            n = lookup[key]
            tmap[r*32+c] = n | (15 << 12) if n else 0
    rows = (len(tiles)+7)//8
    sheet = np.zeros((rows*8, 64), np.uint8)
    for i, t in enumerate(tiles):
        sheet[(i//8)*8:(i//8)*8+8, (i % 8)*8:(i % 8)*8+8] = np.frombuffer(t, np.uint8).reshape(8, 8)
    img = Image.fromarray(sheet, 'P')
    img.putpalette([v for c in PAL for v in c])
    base = os.path.join(REPO, 'graphics/battle_transitions', name)
    img.save(base + '.png')
    open(base + '.bin', 'wb').write(struct.pack('<1024H', *tmap))
    print(name, len(tiles), 'tiles')
    return img

def preview(a, path):
    img = Image.fromarray(a, 'P'); img.putpalette([v for c in PAL for v in c])
    bg = Image.new('RGB', (W, H), (40, 88, 40))
    m = Image.fromarray(((a != 0)*255).astype(np.uint8), 'L')
    bg.paste(img.convert('RGB'), (0, 0), m)
    return bg

L, D = lullaby(), dawnwatch()
write(L, 'team_aqua'); write(D, 'team_magma')
with open(os.path.join(REPO, 'graphics/battle_transitions/evil_team.pal'), 'w', newline='\r\n') as f:
    f.write('JASC-PAL\n0100\n16\n' + ''.join('%d %d %d\n' % c for c in PAL))
if PREV:
    out = Image.new('RGB', (W*2+8, H), (255, 255, 255))
    out.paste(preview(L, None), (0, 0)); out.paste(preview(D, None), (W+8, 0))
    out.resize((out.width*2, out.height*2), Image.NEAREST).save(os.path.join(PREV, 'emblems-preview.png'))
