"""Cut the Somnyx overworld strip (4 frames, left to right) into the 128x32 sheet that
replaces Kyogre's Emerald overworld sprite (frames 0-1 front bob, 2-3 side/attack).
usage: python3 -I cut_overworld.py STRIP OUT.png OUT.pal OUT_REFLECTION.pal [ORDER e.g. 0,2,3,1,2,3]"""
import sys, colorsys
from collections import deque
import numpy as np
from PIL import Image
BG = (152, 208, 160)


def load(p):
    return np.asarray(Image.open(p).convert('RGB')).astype(np.int32)


def fg_mask(img):
    bgmask = (img.min(axis=2) >= 228) & ((img.max(axis=2) - img.min(axis=2)) < 26)
    h, w = bgmask.shape
    outside = np.zeros((h, w), bool)
    dq = deque()
    for x in range(w):
        for y in (0, h - 1):
            if bgmask[y, x] and not outside[y, x]:
                outside[y, x] = True; dq.append((y, x))
    for y in range(h):
        for x in (0, w - 1):
            if bgmask[y, x] and not outside[y, x]:
                outside[y, x] = True; dq.append((y, x))
    while dq:
        y, x = dq.popleft()
        for dy, dx in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            ny, nx = y + dy, x + dx
            if 0 <= ny < h and 0 <= nx < w and not outside[ny, nx] and bgmask[ny, nx]:
                outside[ny, nx] = True; dq.append((ny, nx))
    seen = outside.copy()
    for sy, sx in zip(*np.where(bgmask & ~seen)):
        if seen[sy, sx]:
            continue
        comp = [(sy, sx)]; seen[sy, sx] = True; k = 0
        while k < len(comp):
            y, x = comp[k]; k += 1
            for dy, dx in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                ny, nx = y + dy, x + dx
                if 0 <= ny < h and 0 <= nx < w and not seen[ny, nx] and bgmask[ny, nx]:
                    seen[ny, nx] = True; comp.append((ny, nx))
        if len(comp) > 400:  # enclosed holes (inside the coils / ring) are see-through
            for y, x in comp:
                outside[y, x] = True
    return ~outside


def downscale(rgb, alpha, fit):
    h, w = alpha.shape
    s = min(fit[0] / w, fit[1] / h)
    nw, nh = max(1, round(w * s)), max(1, round(h * s))
    a = Image.fromarray((alpha * 255).astype(np.uint8))
    pre = rgb * alpha[..., None]
    pre_img = Image.fromarray(pre.astype(np.uint8))
    pre_s = np.asarray(pre_img.resize((nw, nh), Image.BOX)).astype(np.float64)
    a_s = np.asarray(a.resize((nw, nh), Image.BOX)).astype(np.float64) / 255
    with np.errstate(invalid='ignore', divide='ignore'):
        col = np.where(a_s[..., None] > 0, pre_s / a_s[..., None], 0)
    return np.clip(col, 0, 255), a_s > 0.45


def gba(c):
    return tuple(int(v) // 8 * 8 for v in c)


def quantize(parts, n=15):
    """parts: list of (rgb, mask). returns palette (16 colours, 0 = BG) and index arrays."""
    pix = np.concatenate([rgb[m] for rgb, m in parts]).astype(np.uint8)
    strip = Image.fromarray(pix.reshape(1, -1, 3))
    q = strip.quantize(colors=n, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.NONE)
    pal = q.getpalette()[:n * 3]
    cent = np.array([pal[i * 3:i * 3 + 3] for i in range(n)], np.float64)
    data = pix.astype(np.float64)
    for _ in range(25):  # k-means refine so small accents (eyes, rocks) keep a colour
        lab = ((data[:, None, :] - cent[None]) ** 2).sum(-1).argmin(-1)
        for k in range(n):
            sel = data[lab == k]
            if len(sel):
                cent[k] = sel.mean(0)
    cols = [gba(c) for c in cent]
    # sort light -> dark so the pal file reads nicely
    cols.sort(key=lambda c: -(c[0] * 299 + c[1] * 587 + c[2] * 114))
    cols = [gba(BG)] + cols
    carr = np.array(cols[1:], np.float64)
    out = []
    for rgb, m in parts:
        d = ((rgb[..., None, :] - carr[None, None]) ** 2).sum(-1)
        idx = d.argmin(-1) + 1
        idx[~m] = 0
        out.append(idx.astype(np.uint8))
    return cols, out


def darken_outline(idx, cols):
    """Make silhouette edge pixels use the darkest colour, like hand-drawn outlines."""
    lum = [c[0] * 299 + c[1] * 587 + c[2] * 114 for c in cols]
    darkest = int(np.argmin(lum[1:]) + 1)
    m = idx > 0
    pad = np.pad(m, 1)
    edge = m & ~(pad[:-2, 1:-1] & pad[2:, 1:-1] & pad[1:-1, :-2] & pad[1:-1, 2:])
    idx = idx.copy()
    # only darken edge pixels that are fairly dark already or mid-tone; keeps it from looking heavy
    for y, x in zip(*np.where(edge)):
        if lum[idx[y, x]] < 150000:
            idx[y, x] = darkest
    return idx


def save_indexed(arr, cols, path):
    im = Image.fromarray(arr, 'P')
    flat = []
    for c in cols:
        flat += list(c)
    flat += [0] * (768 - len(flat))
    im.putpalette(flat)
    im.save(path, bits=4, optimize=False)


def write_pal(cols, path):
    with open(path, 'w', newline='\r\n') as f:
        f.write('JASC-PAL\n0100\n16\n')
        for c in cols:
            f.write('%d %d %d\n' % c)


def hue_shift(cols, deg, sat=1.0):
    out = [cols[0]]
    for c in cols[1:]:
        h, l, s = colorsys.rgb_to_hls(*(v / 255 for v in c))
        r, g, b = colorsys.hls_to_rgb((h + deg / 360) % 1, l, min(1, s * sat))
        out.append(gba((r * 255, g * 255, b * 255)))
    return out


def read_pal(path):
    lines = open(path).read().split()
    vals = list(map(int, lines[3:3 + 48]))
    return [tuple(vals[i:i + 3]) for i in range(0, 48, 3)]



def shiny_palette(cols, pairs):
    """pairs: list of (index array, shiny rgb resized to the same shape, shiny mask)."""
    out = [cols[0]]
    for k in range(1, len(cols)):
        samples = [srgb[(idx == k) & sm] for idx, srgb, sm in pairs]
        samples = np.concatenate(samples) if samples else np.zeros((0, 3))
        if len(samples) < 3:
            out.append(cols[k]); continue
        # take hue and saturation from the shiny sheet but keep the normal sprite's lightness,
        # so outlines stay dark even where the two sheets don't line up exactly
        sh, sl, ss = colorsys.rgb_to_hls(*(np.median(samples, 0) / 255))
        nh, nl, ns = colorsys.rgb_to_hls(*(np.array(cols[k]) / 255))
        # hue and saturation from the shiny sheet, lightness mostly from the normal sprite
        # so outlines and highlights stay put even where the two sheets don't line up
        r, g, b = colorsys.hls_to_rgb(sh, 0.75 * nl + 0.25 * sl, ss)
        out.append(gba((r * 255, g * 255, b * 255)))
    return out


def fit_to(rgb, alpha, shape):
    h, w = shape
    a = Image.fromarray((alpha * 255).astype(np.uint8)).resize((w, h), Image.BOX)
    pre = Image.fromarray((rgb * alpha[..., None]).astype(np.uint8)).resize((w, h), Image.BOX)
    a_s = np.asarray(a).astype(np.float64) / 255
    with np.errstate(invalid='ignore', divide='ignore'):
        col = np.where(a_s[..., None] > 0, np.asarray(pre).astype(np.float64) / a_s[..., None], 0)
    return col, a_s > 0.45




img = np.asarray(Image.open(sys.argv[1]).convert('RGB')).astype(np.int32)
m = fg_mask(img)
prof = m.sum(axis=0) > 3
segs, x = [], 0
while x < len(prof):
    if prof[x]:
        x0 = x
        while x < len(prof) and prof[x]: x += 1
        if x - x0 > 60: segs.append((x0, x))
    x += 1
assert len(segs) == 4, segs
parts = []
for x0, x1 in segs:
    mm = m[:, x0:x1]; ys = np.where(mm.any(axis=1))[0]
    parts.append((img[ys.min():ys.max()+1, x0:x1], mm[ys.min():ys.max()+1]))
# one scale for all frames so the bob reads
s_ = min(min(32 / p[1].shape[1], 32 / p[1].shape[0]) for p in parts)
small = []
for rgb, a in parts:
    h, w = a.shape
    small.append(downscale(rgb, a, (max(1, round(w * s_)), max(1, round(h * s_)))))
cols, idxs = quantize(small)
order = [int(v) for v in sys.argv[5].split(',')] if len(sys.argv) > 5 else [0, 1, 2, 3]
sheet = np.zeros((32, 32 * len(order)), np.uint8)
for i, k in enumerate(order):
    idx = darken_outline(idxs[k], cols)
    h, w = idx.shape
    sheet[32 - h:32, i * 32 + (32 - w) // 2:i * 32 + (32 - w) // 2 + w] = idx
save_indexed(sheet, cols, sys.argv[2])
write_pal(cols, sys.argv[3])
refl = [cols[0]] + [gba((c[0] * 0.55, c[1] * 0.6, min(248, c[2] * 0.8 + 30))) for c in cols[1:]]
write_pal(refl, sys.argv[4])
print('frames', [i.shape for i in idxs])
