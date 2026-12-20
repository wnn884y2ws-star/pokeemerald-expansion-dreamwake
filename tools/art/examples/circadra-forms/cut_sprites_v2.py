"""Cut the second (Gemini) Circadra sheets into GBA-ready sprites.
Each form sheet is one column with three rows: front, back, icon (found automatically).
Shiny palettes are sampled from the matching shiny sheet. The Equinox sheet is a single
front view. drop_halo() is kept for sheets where only one of the pair has the sun halo.

usage: python3 -I cut_sprites_v2.py DAY DAY_SHINY NIGHT NIGHT_SHINY EQUINOX OUTDIR graphics/pokemon/icon_palettes
"""
import sys, os, colorsys
from collections import deque
import numpy as np
from PIL import Image

DAY, DAY_S, NIGHT, NIGHT_S, EQX, OUT, REPO_ICON_PALS = sys.argv[1:8]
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


def rows_of(img, mask):
    """split a one-column sheet into its row blobs (top to bottom)"""
    prof = mask.sum(axis=1) > 2
    rows, y = [], 0
    H = len(prof)
    while y < H:
        if prof[y]:
            y0 = y
            while y < H and prof[y]:
                y += 1
            if y - y0 > 12:
                rows.append((y0, y))
        y += 1
    out = []
    for y0, y1 in rows:
        m = mask[y0:y1]
        xs = np.where(m.any(axis=0))[0]
        x0, x1 = xs.min(), xs.max() + 1
        out.append((img[y0:y1, x0:x1], m[:, x0:x1]))
    return out


def drop_halo(rgb, alpha):
    r, g, b = [rgb[..., i] / 255 for i in range(3)]
    mx, mn = np.maximum(np.maximum(r, g), b), np.minimum(np.minimum(r, g), b)
    sat = np.where(mx > 0, (mx - mn) / np.maximum(mx, 1e-6), 0)
    hue = np.zeros_like(mx)
    d = np.maximum(mx - mn, 1e-6)
    hue = np.where(mx == r, ((g - b) / d) % 6, np.where(mx == g, (b - r) / d + 2, (r - g) / d + 4)) * 60
    halo = alpha & (hue > 36) & (hue < 62) & (sat > 0.3)
    a = alpha & ~halo
    ys, xs = np.where(a)
    # keep only the biggest body: bbox of what is left
    return rgb[ys.min():ys.max() + 1, xs.min():xs.max() + 1], a[ys.min():ys.max() + 1, xs.min():xs.max() + 1]


def place_front(fi, h=64):
    fh, fw = fi.shape
    front = np.zeros((64, 64), np.uint8)
    fx = (64 - fw) // 2
    fy = 64 - fh - 1 if fh < 64 else 0
    front[fy:fy + fh, fx:fx + fw] = fi
    return front, fx, fy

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



icon_pals = [read_pal(os.path.join(REPO_ICON_PALS, 'pal%d.pal' % i)) for i in range(6)]


def make_icon(irgb, ia, fit=(28, 30)):
    ir, im_ = downscale(irgb, ia, fit)
    best = None
    for pi, pal in enumerate(icon_pals):
        parr = np.array(pal[1:], np.float64)
        dd = ((ir[im_][:, None, :] - parr[None]) ** 2).sum(-1).min(-1).sum()
        if best is None or dd < best[0]:
            best = (dd, pi)
    pi = best[1]
    parr = np.array(icon_pals[pi][1:], np.float64)
    idx = ((ir[..., None, :] - parr[None, None]) ** 2).sum(-1).argmin(-1) + 1
    idx[~im_] = 0
    idx = darken_outline(idx.astype(np.uint8), icon_pals[pi])
    ih, iw = idx.shape
    icon = np.zeros((64, 32), np.uint8)
    ix = (32 - iw) // 2
    icon[32 - ih:32, ix:ix + iw] = idx
    icon[32 + 32 - ih - 1:64 - 1, ix:ix + iw] = idx
    return icon, pi


info = {}
for name, sheet, shiny_sheet, fit in (('circadra', DAY, DAY_S, (60, 63)), ('circadra_night', NIGHT, NIGHT_S, (64, 46))):
    d = os.path.join(OUT, name); os.makedirs(d, exist_ok=True)
    img = load(sheet); parts = rows_of(img, fg_mask(img))
    assert len(parts) == 3, (name, len(parts))
    (frgb, fa), (brgb, ba), (irgb, ia) = parts
    fr, fm = downscale(frgb, fa, fit)
    br, bm = downscale(brgb, ba, (64, 64))
    cols, (fi, bi) = quantize([(fr, fm), (br, bm)])
    fi = darken_outline(fi, cols); bi = darken_outline(bi, cols)
    front, fx, fy = place_front(fi)
    bh, bw = bi.shape
    back = np.zeros((64, 64), np.uint8)
    back[64 - bh:64, (64 - bw) // 2:(64 - bw) // 2 + bw] = bi
    save_indexed(np.vstack([front, front]), cols, os.path.join(d, 'anim_front.png'))
    save_indexed(back, cols, os.path.join(d, 'back.png'))
    write_pal(cols, os.path.join(d, 'normal.pal'))
    simg = load(shiny_sheet); sparts = rows_of(simg, fg_mask(simg))
    pairs = []
    for (srgb, sa), ia_ in zip(sparts[:2], (fi, bi)):
        sr, sm = fit_to(srgb, sa, ia_.shape)
        pairs.append((ia_, sr, sm))
    write_pal(shiny_palette(cols, pairs), os.path.join(d, 'shiny.pal'))
    icon, pi = make_icon(irgb, ia)
    save_indexed(icon, icon_pals[pi], os.path.join(d, 'icon.png'))
    rup = lambda v: min(64, (v + 7) // 8 * 8)
    info[name] = dict(front=(rup(fi.shape[1]), rup(fi.shape[0])), yoff=64 - (fy + fi.shape[0]), back=(rup(bw), rup(bh)), icon_pal=pi)
    print(name, info[name])

# Equinox: front only; the back slot reuses the front, the icon reuses the Day icon
d = os.path.join(OUT, 'circadra_equinox'); os.makedirs(d, exist_ok=True)
img = load(EQX); parts = rows_of(img, fg_mask(img))
frgb, fa = max(parts, key=lambda p: p[1].sum())
fr, fm = downscale(frgb, fa, (64, 64))
cols, (fi,) = quantize([(fr, fm)])
fi = darken_outline(fi, cols)
front, fx, fy = place_front(fi)
save_indexed(np.vstack([front, front]), cols, os.path.join(d, 'anim_front.png'))
save_indexed(front, cols, os.path.join(d, 'back.png'))
write_pal(cols, os.path.join(d, 'normal.pal'))
write_pal(cols, os.path.join(d, 'shiny.pal'))
# overworld still for the Spire summit: 64x64, 15 colours of its own
ov = np.zeros((64, 64), np.uint8)
orr, om = downscale(frgb, fa, (60, 60))
ocols, (oi,) = quantize([(orr, om)])
oi = darken_outline(oi, ocols)
oh, ow = oi.shape
ov[(64 - oh) // 2:(64 - oh) // 2 + oh, (64 - ow) // 2:(64 - ow) // 2 + ow] = oi
save_indexed(ov, ocols, os.path.join(d, 'overworld.png'))
write_pal(ocols, os.path.join(d, 'overworld.pal'))
print('equinox', fi.shape, 'yoff', 64 - (fy + fi.shape[0]))
