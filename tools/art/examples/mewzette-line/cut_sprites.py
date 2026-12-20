"""Cut Beau's Mewzette-line art (one sheet per stage: rows front, back, icon)
into GBA sprites. Floating bubbles are dropped. GBA shinies are palette swaps,
so the shiny palette recolours by part (body, dark markings, blanket) toward
the colours on Beau's shiny sheets; mane/tuft and eyes stay.
usage: python3 -I cut_sprites.py ART_DIR OUTDIR ICON_PAL_DIR HELPERS_DIR
(helpers.py lives in /mnt/project-files/aidling-line/)
"""
import sys, os, json, colorsys
import numpy as np
from PIL import Image
from scipy import ndimage
ART, OUT, ICONPALS, HELP = sys.argv[1:5]
sys.path.insert(0, HELP)
from helpers import *

STAGES = [('mewzette', 'mewzette.jpeg', (46, 46)),
          ('blankopaws', 'blankopaws.jpeg', (64, 60))]


def hls(c):
    return colorsys.rgb_to_hls(*(v / 255 for v in c))


def part(name, c):
    h, l, s = hls(c); hd = h * 360
    if l < 0.32 and s < 0.5:
        return 'dark'
    if name == 'mewzette':
        if (hd > 300 or hd < 20) and s > 0.2:
            return 'body'
        if 30 < hd < 70 and s < 0.6:
            return 'blanket'
    else:
        if (hd > 330 or hd < 18) and s > 0.2:
            return 'body'
        if 18 <= hd < 35 and l > 0.6:
            return 'belly'
        if 200 < hd < 250 and s > 0.2:
            return 'blanket'
    return None

# target (hue deg, sat, lightness gain) per part, sampled by eye from the shiny sheets
SHINY = {
    'mewzette': {'body': (150, 0.40, 1.04), 'dark': (270, 0.40, 2.6), 'blanket': (205, 0.65, 0.98)},
    'blankopaws': {'body': (180, 0.38, 1.25), 'dark': (245, 0.38, 2.4), 'belly': (150, 0.40, 1.05),
                   'blanket': (320, 0.45, 1.15)},
}


def shiny_of(name, cols):
    out = [cols[0]]
    outline = min(cols[1:], key=lambda c: c[0] * 299 + c[1] * 587 + c[2] * 114)
    for c in cols[1:]:
        p = part(name, c)
        if p is None or c == outline:
            out.append(c); continue
        th, ts, gain = SHINY[name][p]
        h, l, s = hls(c)
        r, g, b = colorsys.hls_to_rgb(th / 360, min(0.92, l * gain), ts)
        out.append(gba((r * 255, g * 255, b * 255)))
    return out


def main_blob(rgb, a):
    lab, n = ndimage.label(a)
    if n > 1:
        sizes = ndimage.sum(a, lab, range(1, n + 1))
        keep = [i + 1 for i, s in enumerate(sizes) if s >= sizes.max() * 0.08]
        a = np.isin(lab, keep)
    ys, xs = np.where(a)
    return rgb[ys.min():ys.max() + 1, xs.min():xs.max() + 1], a[ys.min():ys.max() + 1, xs.min():xs.max() + 1]


icon_pals = [read_pal(os.path.join(ICONPALS, 'pal%d.pal' % i)) for i in range(6)]
info = {}
for name, sheet, ffit in STAGES:
    src = np.asarray(Image.open(os.path.join(ART, sheet)).convert('RGB')).astype(int)
    fg = ~bgmask_of(src)
    rows = bands(fg, 1, 40, 20)
    assert len(rows) == 3, (sheet, rows)
    d = os.path.join(OUT, name); os.makedirs(d, exist_ok=True)
    parts = []
    for y0, y1 in rows:
        xs = bands(fg[y0:y1], 0, 120, 8)
        rgb, a = cut(src, y0, y1, xs[0][0], xs[-1][1])
        parts.append(main_blob(rgb, a))
    bfit = (64, 64)
    fr, fm = downscale(*parts[0], ffit)
    br, bm = downscale(*parts[1], bfit)
    cols, (fi, bi) = quantize([(fr, fm), (br, bm)])
    fi, bi = darken_outline(fi, cols), darken_outline(bi, cols)
    fh, fw = fi.shape; bh, bw = bi.shape
    front = np.zeros((64, 64), np.uint8)
    fx, fy = (64 - fw) // 2, 64 - fh - 1
    front[fy:fy + fh, fx:fx + fw] = fi
    save_indexed(np.vstack([front, front]), cols, os.path.join(d, 'anim_front.png'))
    back = np.zeros((64, 64), np.uint8)
    back[64 - bh:64, (64 - bw) // 2:(64 - bw) // 2 + bw] = bi
    save_indexed(back, cols, os.path.join(d, 'back.png'))
    write_pal(cols, os.path.join(d, 'normal.pal'))
    write_pal(shiny_of(name, cols), os.path.join(d, 'shiny.pal'))
    ir, im_ = downscale(*parts[2], (30, 28))
    best = min(range(6), key=lambda p: ((ir[im_][:, None, :] - np.array(icon_pals[p][1:], float)[None]) ** 2).sum(-1).min(-1).sum())
    parr = np.array(icon_pals[best][1:], float)
    idx = ((ir[..., None, :] - parr[None, None]) ** 2).sum(-1).argmin(-1) + 1
    idx[~im_] = 0
    idx = darken_outline(idx.astype(np.uint8), icon_pals[best])
    ih, iw = idx.shape
    icon = np.zeros((64, 32), np.uint8); ix = (32 - iw) // 2
    icon[32 - ih:32, ix:ix + iw] = idx; icon[63 - ih:63, ix:ix + iw] = idx
    save_indexed(icon, icon_pals[best], os.path.join(d, 'icon.png'))
    rup = lambda v: min(64, (v + 7) // 8 * 8)
    info[name] = dict(front=(rup(fw), rup(fh)), back=(rup(bw), rup(bh)), icon_pal=best, fpx=(fw, fh), bpx=(bw, bh),
                      parts={str(c): part(name, c) for c in cols[1:]})
json.dump(info, open(os.path.join(OUT, 'info.json'), 'w'), indent=1)
print(json.dumps(info, indent=0))
