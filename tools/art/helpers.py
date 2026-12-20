import sys, os, colorsys, json
from collections import deque
import numpy as np
from PIL import Image
BG = (152, 208, 160)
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


