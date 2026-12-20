"""Cut the 5 new-Pokemon art sheets into GBA-ready indexed sprites.
Each sheet: row 1 front, row 2 back, row 3 icon; one column per species.
usage: python3 -I cut_sprites.py UPLOAD_DIR OUTDIR ICON_PAL_DIR
"""
import sys, os, colorsys, json
from collections import deque
import numpy as np
from PIL import Image

UP, OUT, ICONPALS = sys.argv[1:4]
SHEETS = [
    ('3bc5950d-image.jpg', ['crowlark', 'reveillark', 'lullarva', 'cocoonap', 'somnimoth']),
    ('aceb14cc-image.jpg', ['gleamite', 'prismalith', 'pugseal', 'brawlrus']),
    ('72f8f84a-image.jpg', ['snitchet', 'blackoon', 'glowmote', 'lumivolt']),
    ('3b40014b-image.jpg', ['capysteam', 'onsenbara', 'pillowisp', 'dreamveil']),
    ('b2757f8f-image.jpg', ['gnomon', 'sundialith', 'snowsy', 'hibermouse']),
]
# front box each sprite is scaled to fit (w, h); unlisted = evolved size
SMALL = {'crowlark': 40, 'lullarva': 36, 'cocoonap': 36, 'gleamite': 36, 'pugseal': 44,
         'snitchet': 40, 'glowmote': 38, 'capysteam': 40, 'pillowisp': 40, 'gnomon': 36, 'snowsy': 34}
BG = (152, 208, 160)
SHINY = {}


def bgmask_of(a):
    return (a.min(2) >= 196) & ((a.max(2) - a.min(2)) < 40)


def bands(mask, axis, gap, minlen):
    prof = mask.sum(axis) > 1
    out, s, last = [], None, -999
    for i, v in enumerate(prof):
        if v:
            if s is None:
                s = i
            elif i - last > gap:
                out.append((s, last + 1)); s = i
            last = i
    if s is not None:
        out.append((s, last + 1))
    return [b for b in out if b[1] - b[0] >= minlen]


def cut(src, y0, y1, x0, x1):
    cell = src[max(0, y0 - 6):y1 + 6, max(0, x0 - 6):x1 + 6]
    h, w, _ = cell.shape
    bg = bgmask_of(cell)
    outside = np.zeros((h, w), bool)
    dq = deque()
    for x in range(w):
        for y in (0, h - 1):
            if bg[y, x]:
                outside[y, x] = True; dq.append((y, x))
    for y in range(h):
        for x in (0, w - 1):
            if bg[y, x]:
                outside[y, x] = True; dq.append((y, x))
    while dq:
        y, x = dq.popleft()
        for dy, dx in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            ny, nx = y + dy, x + dx
            if 0 <= ny < h and 0 <= nx < w and not outside[ny, nx] and bg[ny, nx]:
                outside[ny, nx] = True; dq.append((ny, nx))
    alpha = ~outside
    ys, xs = np.where(alpha)
    return cell[ys.min():ys.max() + 1, xs.min():xs.max() + 1], alpha[ys.min():ys.max() + 1, xs.min():xs.max() + 1]


def downscale(rgb, alpha, fit):
    h, w = alpha.shape
    s = min(fit[0] / w, fit[1] / h)
    nw, nh = max(1, round(w * s)), max(1, round(h * s))
    pre = Image.fromarray((rgb * alpha[..., None]).astype(np.uint8)).resize((nw, nh), Image.BOX)
    a_s = np.asarray(Image.fromarray((alpha * 255).astype(np.uint8)).resize((nw, nh), Image.BOX)).astype(float) / 255
    pre_s = np.asarray(pre).astype(float)
    with np.errstate(invalid='ignore', divide='ignore'):
        col = np.where(a_s[..., None] > 0, pre_s / a_s[..., None], 0)
    return np.clip(col, 0, 255), a_s > 0.45


def gba(c):
    return tuple(int(v) // 8 * 8 for v in c)


def quantize(parts, n=15):
    pix = np.concatenate([rgb[m] for rgb, m in parts]).astype(np.uint8)
    q = Image.fromarray(pix.reshape(1, -1, 3)).quantize(colors=n, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.NONE)
    pal = q.getpalette()[:n * 3]
    cent = np.array([pal[i * 3:i * 3 + 3] for i in range(n)], float)
    data = pix.astype(float)
    for _ in range(25):
        lab = ((data[:, None, :] - cent[None]) ** 2).sum(-1).argmin(-1)
        for k in range(n):
            sel = data[lab == k]
            if len(sel):
                cent[k] = sel.mean(0)
    cols = sorted({gba(c) for c in cent}, key=lambda c: -(c[0] * 299 + c[1] * 587 + c[2] * 114))
    while len(cols) < n:
        cols.append((0, 0, 0))
    cols = [gba(BG)] + cols
    carr = np.array(cols[1:], float)
    out = []
    for rgb, m in parts:
        idx = ((rgb[..., None, :] - carr[None, None]) ** 2).sum(-1).argmin(-1) + 1
        idx[~m] = 0
        out.append(idx.astype(np.uint8))
    return cols, out


def darken_outline(idx, cols):
    lum = [c[0] * 299 + c[1] * 587 + c[2] * 114 for c in cols]
    darkest = int(np.argmin(lum[1:]) + 1)
    m = idx > 0
    pad = np.pad(m, 1)
    edge = m & ~(pad[:-2, 1:-1] & pad[2:, 1:-1] & pad[1:-1, :-2] & pad[1:-1, 2:])
    idx = idx.copy()
    for y, x in zip(*np.where(edge)):
        if lum[idx[y, x]] < 150000:
            idx[y, x] = darkest
    return idx


def save_indexed(arr, cols, path):
    im = Image.fromarray(arr, 'P')
    flat = [v for c in cols for v in c]
    im.putpalette(flat + [0] * (768 - len(flat)))
    im.save(path, bits=4, optimize=False)


def write_pal(cols, path):
    with open(path, 'w', newline='\r\n') as f:
        f.write('JASC-PAL\n0100\n16\n')
        for c in cols:
            f.write('%d %d %d\n' % c)


def hue_shift(cols, deg):
    out = [cols[0]]
    for c in cols[1:]:
        h, l, s = colorsys.rgb_to_hls(*(v / 255 for v in c))
        r, g, b = colorsys.hls_to_rgb((h + deg / 360) % 1, l, s)
        out.append(gba((r * 255, g * 255, b * 255)))
    return out


def read_pal(path):
    v = list(map(int, open(path).read().split()[3:3 + 48]))
    return [tuple(v[i:i + 3]) for i in range(0, 48, 3)]


icon_pals = [read_pal(os.path.join(ICONPALS, 'pal%d.pal' % i)) for i in range(6)]
info = {}
for sheet, names in SHEETS:
    src = np.asarray(Image.open(os.path.join(UP, sheet)).convert('RGB')).astype(int)
    fg = ~bgmask_of(src)
    rows = bands(fg, 1, 8, 20)
    assert len(rows) == 3, (sheet, rows)
    cols_per_row = []
    for (y0, y1) in rows:
        c = bands(fg[y0:y1], 0, 25, 8)
        assert len(c) == len(names), (sheet, y0, c)
        cols_per_row.append(c)
    for i, name in enumerate(names):
        d = os.path.join(OUT, name)
        os.makedirs(d, exist_ok=True)
        s = SMALL.get(name)
        ffit = (s, s) if s else (64, 62)
        bfit = (min(64, int(s * 1.2)), min(64, int(s * 1.2))) if s else (64, 64)
        (fy0, fy1), (by0, by1), (iy0, iy1) = rows
        frgb, fa = cut(src, fy0, fy1, *cols_per_row[0][i])
        brgb, ba = cut(src, by0, by1, *cols_per_row[1][i])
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
        write_pal(hue_shift(cols, 40), os.path.join(d, 'shiny.pal'))
        irgb, ia = cut(src, iy0, iy1, *cols_per_row[2][i])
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
        info[name] = dict(front=(rup(fw), rup(fh)), front_yoff=64 - (fy + fh) + (64 - rup(fh)) // 1 * 0,
                          back=(rup(bw), rup(bh)), icon_pal=best, fpx=(fw, fh), bpx=(bw, bh))
json.dump(info, open(os.path.join(OUT, 'info.json'), 'w'), indent=1)
for k, v in info.items():
    print(k, v)
