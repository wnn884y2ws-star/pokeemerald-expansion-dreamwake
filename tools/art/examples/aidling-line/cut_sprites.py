"""Cut Miles's Aidling-line art (one sheet per stage: rows front, back, icon)
into GBA sprites. The shiny palette swaps the red shell/shields and the green
foliage for the metallic gold sampled from the Aidling shiny sheet.
usage: python3 -I cut_sprites.py ART_DIR OUTDIR ICON_PAL_DIR HELPERS_DIR
(helpers.py sits next to this script; pass its folder as HELPERS_DIR)
"""
import sys, os, json, colorsys
import numpy as np
from PIL import Image
ART, OUT, ICONPALS, HELP = sys.argv[1:5]
sys.path.insert(0, HELP)
from helpers import *  # bgmask_of, bands, cut, downscale, gba, quantize, darken_outline, save_indexed, write_pal

STAGES = [('aidling', 'aidling.jpeg', (44, 44)),
          ('blazecross', 'blazecross.jpeg', (58, 56)),
          ('turtflare', 'turtflare.jpeg', (64, 62))]


def hls(c):
    return colorsys.rgb_to_hls(*(v / 255 for v in c))


# gold ramp from the shiny sheet
sh = np.asarray(Image.open(os.path.join(ART, 'aidling-shiny.jpeg')).convert('RGB')).astype(int)
px = sh.reshape(-1, 3)
sel = []
for c in px[::7]:
    h, l, s = hls(c)
    if 38 / 360 < h < 62 / 360 and s > 0.45 and 0.15 < l < 0.85:
        sel.append(c)
sel = np.array(sel, float)
order = np.argsort(sel @ [0.299, 0.587, 0.114])
sel = sel[order]
GOLD = [tuple(sel[int(i)].tolist()) for i in np.linspace(0, len(sel) - 1, 7)]
# average neighbourhoods for smoother tones
GOLD = [tuple(sel[max(0, int(i) - 200):int(i) + 200].mean(0)) for i in np.linspace(100, len(sel) - 100, 7)]


def lum(c):
    return c[0] * .299 + c[1] * .587 + c[2] * .114


def shiny_of(cols):
    out = [cols[0]]
    glum = [lum(g) for g in GOLD]
    for c in cols[1:]:
        h, l, s = hls(c)
        hd = h * 360
        red = (hd < 18 or hd > 340) and s > 0.35 and l < 0.8
        green = 75 < hd < 165 and s > 0.25
        if red or green:
            L = lum(c) * (1.45 if green else 1.4) + 12
            g = min(range(len(GOLD)), key=lambda i: abs(glum[i] - L))
            out.append(gba(GOLD[g]))
        else:
            out.append(c)
    return out


def read_pal(path):
    v = list(map(int, open(path).read().split()[3:3 + 48]))
    return [tuple(v[i:i + 3]) for i in range(0, 48, 3)]


icon_pals = [read_pal(os.path.join(ICONPALS, 'pal%d.pal' % i)) for i in range(6)]
info = {}
for name, sheet, ffit in STAGES:
    src = np.asarray(Image.open(os.path.join(ART, sheet)).convert('RGB')).astype(int)
    fg = ~bgmask_of(src)
    rows = bands(fg, 1, 8, 20)
    assert len(rows) == 3, (sheet, rows)
    colsx = [bands(fg[y0:y1], 0, 25, 8) for y0, y1 in rows]
    for c in colsx:
        assert len(c) == 1, (sheet, c)
    d = os.path.join(OUT, name)
    os.makedirs(d, exist_ok=True)
    bfit = (64, 64) if ffit[0] >= 58 else (min(64, int(ffit[0] * 1.25)),) * 2
    (fy0, fy1), (by0, by1), (iy0, iy1) = rows
    frgb, fa = cut(src, fy0, fy1, *colsx[0][0])
    brgb, ba = cut(src, by0, by1, *colsx[1][0])
    fr, fm = downscale(frgb, fa, ffit)
    br, bm = downscale(brgb, ba, bfit)
    cols, (fi, bi) = quantize([(fr, fm), (br, bm)])
    fi, bi = darken_outline(fi, cols), darken_outline(bi, cols)
    fh, fw = fi.shape
    bh, bw = bi.shape
    front = np.zeros((64, 64), np.uint8)
    fx, fy = (64 - fw) // 2, 64 - fh - 1
    front[fy:fy + fh, fx:fx + fw] = fi
    save_indexed(np.vstack([front, front]), cols, os.path.join(d, 'anim_front.png'))
    back = np.zeros((64, 64), np.uint8)
    back[64 - bh:64, (64 - bw) // 2:(64 - bw) // 2 + bw] = bi
    save_indexed(back, cols, os.path.join(d, 'back.png'))
    write_pal(cols, os.path.join(d, 'normal.pal'))
    write_pal(shiny_of(cols), os.path.join(d, 'shiny.pal'))
    irgb, ia = cut(src, iy0, iy1, *colsx[2][0])
    ir, im_ = downscale(irgb, ia, (30, 28))
    best = min(range(6), key=lambda p: ((ir[im_][:, None, :] - np.array(icon_pals[p][1:], float)[None]) ** 2).sum(-1).min(-1).sum())
    parr = np.array(icon_pals[best][1:], float)
    idx = ((ir[..., None, :] - parr[None, None]) ** 2).sum(-1).argmin(-1) + 1
    idx[~im_] = 0
    idx = darken_outline(idx.astype(np.uint8), icon_pals[best])
    ih, iw = idx.shape
    icon = np.zeros((64, 32), np.uint8)
    ix = (32 - iw) // 2
    icon[32 - ih:32, ix:ix + iw] = idx
    icon[63 - ih:63, ix:ix + iw] = idx
    save_indexed(icon, icon_pals[best], os.path.join(d, 'icon.png'))
    rup = lambda v: min(64, (v + 7) // 8 * 8)
    info[name] = dict(front=(rup(fw), rup(fh)), back=(rup(bw), rup(bh)), icon_pal=best, fpx=(fw, fh), bpx=(bw, bh))
json.dump(info, open(os.path.join(OUT, 'info.json'), 'w'), indent=1)
print(json.dumps(info))
