"""Cut the Bandwisp / Nocturse sprite sheets into GBA-ready indexed PNGs.
The shiny palette is sampled from the shiny sheet, index by index.

usage: python3 -I cut_sprites.py NORMAL_SHEET SHINY_SHEET OUTDIR graphics/pokemon/icon_palettes
"""
import sys, os, colorsys
from collections import deque
import numpy as np
from PIL import Image

SHEET, SHINY_SHEET, OUT = sys.argv[1], sys.argv[2], sys.argv[3]
REPO_ICON_PALS = sys.argv[4]  # graphics/pokemon/icon_palettes

src = np.asarray(Image.open(SHEET).convert('RGB')).astype(np.int32)
shiny_src = np.asarray(Image.open(SHINY_SHEET).convert('RGB')).astype(np.int32)
H, W, _ = src.shape
COLS = [(0, 620), (620, W)]
ROWS = {'front': (20, 320), 'back': (320, 612), 'icon': (612, H)}
NAMES = ['bandwisp', 'nocturse']

# target box (w, h) each sprite is scaled to fit inside
FRONT_FIT = {'bandwisp': (46, 46), 'nocturse': (62, 64)}
BACK_FIT = {'bandwisp': (52, 52), 'nocturse': (64, 64)}
ICON_FIT = {'bandwisp': (26, 24), 'nocturse': (28, 30)}
BG = (152, 208, 160)  # transparent colour, same as the starters


def is_bg(p):
    return p.min() >= 196 and (p.max() - p.min()) < 40


def cut(name_idx, row, sheet=None):
    sheet = src if sheet is None else sheet
    x0, x1 = COLS[name_idx]
    y0, y1 = ROWS[row]
    cell = sheet[y0:y1, x0:x1]
    h, w, _ = cell.shape
    bgmask = (cell.min(axis=2) >= 238) & ((cell.max(axis=2) - cell.min(axis=2)) < 20)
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
    # big enclosed background holes (the middle of Circadra's ring) are background too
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
        if len(comp) > 10**9:  # these sprites have no see-through holes
            for y, x in comp:
                outside[y, x] = True
    alpha = ~outside
    # drop tiny specks (jpeg noise): keep only rows/cols with enough pixels for bbox
    ys, xs = np.where(alpha)
    by0, by1, bx0, bx1 = ys.min(), ys.max() + 1, xs.min(), xs.max() + 1
    return cell[by0:by1, bx0:bx1], alpha[by0:by1, bx0:bx1]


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


icon_pals = [read_pal(os.path.join(REPO_ICON_PALS, 'pal%d.pal' % i)) for i in range(6)]
info = {}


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
        r, g, b = colorsys.hls_to_rgb(sh, nl, ss)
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


for i, name in enumerate(NAMES):
    d = os.path.join(OUT, name)
    os.makedirs(d, exist_ok=True)
    frgb, fa = cut(i, 'front')
    brgb, ba = cut(i, 'back')
    fr, fm = downscale(frgb, fa, FRONT_FIT[name])
    br, bm = downscale(brgb, ba, BACK_FIT[name])
    cols, (fi, bi) = quantize([(fr, fm), (br, bm)])
    fi = darken_outline(fi, cols)
    bi = darken_outline(bi, cols)
    fh, fw = fi.shape
    bh, bw = bi.shape
    # front: centred horizontally, bottom sits a few px above the frame bottom like vanilla sprites
    front = np.zeros((64, 64), np.uint8)
    fx = (64 - fw) // 2
    fy = 64 - fh - 1
    front[fy:fy + fh, fx:fx + fw] = fi
    anim = np.vstack([front, front])
    # back: bottom aligned (cropped back views), centred
    back = np.zeros((64, 64), np.uint8)
    bx = (64 - bw) // 2
    back[64 - bh:64, bx:bx + bw] = bi
    save_indexed(anim, cols, os.path.join(d, 'anim_front.png'))
    save_indexed(back, cols, os.path.join(d, 'back.png'))
    write_pal(cols, os.path.join(d, 'normal.pal'))
    pairs = []
    for row, ia_ in (('front', fi), ('back', bi)):
        srgb, sa = cut(i, row, shiny_src)
        sr, sm = fit_to(srgb, sa, ia_.shape)
        pairs.append((ia_, sr, sm))
    write_pal(shiny_palette(cols, pairs), os.path.join(d, 'shiny.pal'))

    # icon: pick best shared icon palette
    irgb, ia = cut(i, 'icon')
    ir, im_ = downscale(irgb, ia, ICON_FIT[name])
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
    icon[32 - ih:32, ix:ix + iw] = idx          # frame 1
    icon[32 + 32 - ih - 1:64 - 1, ix:ix + iw] = idx  # frame 2, bobbed up 1px
    save_indexed(icon, icon_pals[pi], os.path.join(d, 'icon.png'))

    # sizes for species info
    def rup(v):
        return min(64, (v + 7) // 8 * 8)
    info[name] = dict(front=(rup(fw), rup(fh)), front_yoff=64 - (fy + fh),
                      back=(rup(bw), rup(bh)), back_yoff=0, icon_pal=pi)
    print(name, info[name], 'front px', fw, fh, 'back px', bw, bh)
