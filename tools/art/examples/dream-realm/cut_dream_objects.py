#!/usr/bin/env python3
"""Cuts the Dream Realm object sprites from the user's dream-tiles sheet.

Usage: cut_dream_objects.py <sheet.jpg> <repo root>
Writes 4bpp-ready indexed PNGs to graphics/object_events/pics/dream_realm/ and one
shared 16-colour palette to graphics/object_events/palettes/dream_realm.pal.
"""
import sys, os
from PIL import Image

sheet, root = sys.argv[1], sys.argv[2]
im = Image.open(sheet).convert("RGB")
# name: (crop box in the full-size sheet, sprite canvas w, h)
SPRITES = {
    "pillow": ((180, 980, 600, 1270), 32, 32),
    "stone_block": ((650, 535, 950, 760), 32, 32),
    "clock": ((1490, 170, 2500, 770), 64, 64),
    "rift": ((1830, 930, 2350, 1310), 32, 32),
}
KEY = (255, 0, 255)

def cut(box, w, h, thicken=False):
    c = im.crop(box).convert("RGBA")
    px = c.load()
    for y in range(c.height):
        for x in range(c.width):
            r, g, b, a = px[x, y]
            if r > 232 and g > 232 and b > 232:
                px[x, y] = (0, 0, 0, 0)
    c = c.crop(c.getbbox())
    if thicken:
        from PIL import ImageFilter
        a = c.split()[3].filter(ImageFilter.MaxFilter(9))
        # Thin crack lines vanish at 32 px: widen the shape and fill the new edge with a
        # soft violet glow so the rift reads as a glowing tear.
        glow = Image.new("RGB", c.size, (190, 150, 235))
        glow.paste(c, mask=c.split()[3])
        rgb = glow
        c = Image.merge("RGBA", (*rgb.split(), a))
    scale = min(w / c.width, h / c.height)
    nw, nh = max(1, round(c.width * scale)), max(1, round(c.height * scale))
    c = c.resize((nw, nh), Image.LANCZOS)
    out = Image.new("RGBA", (w, h), (0, 0, 0, 0))
    out.paste(c, ((w - nw) // 2, h - nh))  # sit on the bottom edge, like overworld objects
    return out

cuts = {k: cut(*v, thicken=(k == "rift")) for k, v in SPRITES.items()}
# One shared palette: each sprite gets its own share of the 15 colours, so small
# sprites (the rift) keep their colours next to the big clock.
SHARE = {"pillow": 3, "stone_block": 3, "clock": 5, "rift": 4}
colors = [KEY]
for name, c in cuts.items():
    px = [p[:3] for p in c.getdata() if p[3] >= 128]
    sample = Image.new("RGB", (len(px), 1)); sample.putdata(px)
    q = sample.quantize(colors=SHARE[name], method=Image.MEDIANCUT)
    pal = q.getpalette()[:SHARE[name] * 3]
    colors += [tuple(pal[i:i+3]) for i in range(0, len(pal), 3)]
palimg = Image.new("P", (1, 1)); palimg.putpalette(sum((list(c) for c in colors), []) + [0] * (768 - 48))

os.makedirs(os.path.join(root, "graphics/object_events/pics/dream_realm"), exist_ok=True)
for name, c in cuts.items():
    rgb = Image.new("RGB", c.size, KEY)
    alpha = c.split()[3].point(lambda a: 255 if a >= 128 else 0)
    rgb.paste(c, mask=alpha)
    p = rgb.quantize(palette=palimg, dither=Image.Dither.NONE)
    data = list(p.getdata()); a = list(alpha.getdata())
    p.putdata([0 if a[i] == 0 else (d if d != 0 else 1) for i, d in enumerate(data)])
    p.save(os.path.join(root, "graphics/object_events/pics/dream_realm/%s.png" % name))
with open(os.path.join(root, "graphics/object_events/palettes/dream_realm.pal"), "w") as f:
    f.write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % c for c in colors))
print("ok")
