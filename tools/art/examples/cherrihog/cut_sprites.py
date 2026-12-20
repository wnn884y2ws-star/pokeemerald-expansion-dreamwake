"""Cut the Cherrihog art (rows: front, back, icon) into GBA sprites.
The shiny palette is sampled from the shiny sheet: each palette slot takes the
average colour of the same pixels on the (pixel-aligned) shiny sheet.
usage: python3 -I cut_sprites.py ART_DIR OUTDIR ICON_PAL_DIR HELPERS_DIR
(HELPERS_DIR = the aidling-line folder, which holds helpers.py)
"""
import sys, os, json
import numpy as np
from PIL import Image
ART, OUT, ICONPALS, HELP = sys.argv[1:5]
sys.path.insert(0, HELP)
from helpers import *  # noqa

FFIT = (52, 52)
BFIT = (60, 60)


def cut_box(src, y0, y1, x0, x1):
    """like helpers.cut but also returns the crop box so the shiny sheet can be cut identically"""
    cy0, cx0 = max(0, y0 - 6), max(0, x0 - 6)
    rgb, a = cut(src, y0, y1, x0, x1)
    # locate the cropped region inside the cell
    cell = src[cy0:y1 + 6, cx0:x1 + 6]
    h, w = a.shape
    for oy in range(cell.shape[0] - h + 1):
        for ox in range(cell.shape[1] - w + 1):
            if np.array_equal(cell[oy:oy + h, ox:ox + w], rgb):
                return rgb, a, (cy0 + oy, cx0 + ox, h, w)
    raise RuntimeError('box not found')


src = np.asarray(Image.open(os.path.join(ART, 'cherrihog.jpeg')).convert('RGB')).astype(int)
shn = np.asarray(Image.open(os.path.join(ART, 'cherrihog-shiny.jpeg')).convert('RGB')).astype(int)
fg = ~bgmask_of(src)
rows = bands(fg, 1, 8, 20)
assert len(rows) == 3, rows
colsx = [bands(fg[y0:y1], 0, 25, 8) for y0, y1 in rows]
colsx = [(c[0][0], c[-1][1]) for c in colsx]
(fy0, fy1), (by0, by1), (iy0, iy1) = rows

frgb, fa, fbox = cut_box(src, fy0, fy1, *colsx[0])
brgb, ba, bbox = cut_box(src, by0, by1, *colsx[1])
fr, fm = downscale(frgb, fa, FFIT)
br, bm = downscale(brgb, ba, BFIT)


def fill_gaps(rgb, m, r=1):
    # close small gaps in the outline, then fill enclosed holes white
    # (the back sprite's far wing is white inside a broken grey outline)
    h, w = m.shape
    dil = m.copy()
    for _ in range(r):
        p = np.pad(dil, 1)
        dil = p[1:-1, 1:-1] | p[:-2, 1:-1] | p[2:, 1:-1] | p[1:-1, :-2] | p[1:-1, 2:]
    outside = np.zeros((h, w), bool)
    stack = [(y, x) for y in range(h) for x in (0, w - 1) if not dil[y, x]]
    stack += [(y, x) for x in range(w) for y in (0, h - 1) if not dil[y, x]]
    for y, x in stack:
        outside[y, x] = True
    while stack:
        y, x = stack.pop()
        for ny, nx in ((y + 1, x), (y - 1, x), (y, x + 1), (y, x - 1)):
            if 0 <= ny < h and 0 <= nx < w and not outside[ny, nx] and not dil[ny, nx]:
                outside[ny, nx] = True
                stack.append((ny, nx))
    # grow 'outside' back by r so the closing does not fatten the silhouette
    for _ in range(r):
        p = np.pad(outside, 1)
        outside = (p[1:-1, 1:-1] | p[:-2, 1:-1] | p[2:, 1:-1] | p[1:-1, :-2] | p[1:-1, 2:]) & ~m
    new = ~m & ~outside
    rgb = rgb.copy()
    rgb[new] = (248, 248, 248)
    return rgb, m | new


bm_orig = bm
br, bm = fill_gaps(br, bm)
cols, (fi, bi) = quantize([(fr, fm), (br, bm)])
fi, bi = darken_outline(fi, cols), darken_outline(bi, cols)

# shiny: same boxes on the shiny sheet
def shiny_part(box, alpha, fit):
    y, x, h, w = box
    return downscale(shn[y:y + h, x:x + w], alpha, fit)[0]

sf, sb = shiny_part(fbox, fa, FFIT), shiny_part(bbox, ba, BFIT)
scols = [cols[0]]
for k in range(1, 16):
    pix = np.concatenate([sf[fi == k], sb[(bi == k) & bm_orig]])
    scols.append(gba(pix.mean(0)) if len(pix) else cols[k])

d = os.path.join(OUT, 'cherrihog')
os.makedirs(d, exist_ok=True)
fh, fw = fi.shape
bh, bw = bi.shape
front = np.zeros((64, 64), np.uint8)
fx, fy = (64 - fw) // 2, 64 - fh - 2
front[fy:fy + fh, fx:fx + fw] = fi
# second frame: hop up 2px
front2 = np.zeros((64, 64), np.uint8)
front2[fy - 2:fy - 2 + fh, fx:fx + fw] = fi
save_indexed(np.vstack([front, front2]), cols, os.path.join(d, 'anim_front.png'))
back = np.zeros((64, 64), np.uint8)
back[64 - bh:64, (64 - bw) // 2:(64 - bw) // 2 + bw] = bi
save_indexed(back, cols, os.path.join(d, 'back.png'))
write_pal(cols, os.path.join(d, 'normal.pal'))
write_pal(scols, os.path.join(d, 'shiny.pal'))

icon_pals = [read_pal(os.path.join(ICONPALS, 'pal%d.pal' % i)) for i in range(6)]
irgb, ia = cut(src, iy0, iy1, *colsx[2])
ir, im_ = downscale(irgb, ia, (30, 26))
best = min(range(6), key=lambda p: ((ir[im_][:, None, :] - np.array(icon_pals[p][1:], float)[None]) ** 2).sum(-1).min(-1).sum())
parr = np.array(icon_pals[best][1:], float)
idx = ((ir[..., None, :] - parr[None, None]) ** 2).sum(-1).argmin(-1) + 1
idx[~im_] = 0
idx = darken_outline(idx.astype(np.uint8), icon_pals[best])
ih, iw = idx.shape
icon = np.zeros((64, 32), np.uint8)
ix = (32 - iw) // 2
icon[31 - ih:31, ix:ix + iw] = idx
icon[64 - ih:64, ix:ix + iw] = idx
save_indexed(icon, icon_pals[best], os.path.join(d, 'icon.png'))
info = dict(front=(fw, fh), back=(bw, bh), icon_pal=best, front_y=fy)
json.dump(info, open(os.path.join(OUT, 'info.json'), 'w'), indent=1)
print(info)
