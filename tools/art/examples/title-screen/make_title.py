# Builds the Dreamwake title screen graphics from the user's Gemini art.
# usage: python3 -I make_title.py <logo-sheet.jpg> <circadra-silhouette.jpg> <out_dir>
import sys, struct
import numpy as np
from PIL import Image

logo_src, sil_src, out = sys.argv[1:4]

def save_jasc(path, cols, n):
    cols = list(cols) + [(0, 0, 0)] * (n - len(cols))
    with open(path, 'w') as f:
        f.write('JASC-PAL\n0100\n%d\n' % n)
        for c in cols[:n]:
            f.write('%d %d %d\n' % tuple(int(v) for v in c))

def gba(c):  # snap to 5-bit colour
    return tuple((int(v) >> 3) << 3 for v in c)

def save_indexed(path, idx, pal, size, bits):
    im = Image.fromarray(idx.astype(np.uint8), 'P')
    flat = []
    for c in list(pal) + [(0, 0, 0)] * (size - len(pal)):
        flat += list(c)
    im.putpalette(flat)
    im.save(path, bits=bits)

def quantize(rgb, mask, ncol, first_index):
    """Quantize the masked pixels of rgb to ncol colours; returns index array (0 = transparent) and palette."""
    pts = rgb[mask]
    img = Image.fromarray(pts.reshape(1, -1, 3).astype(np.uint8))
    q = img.quantize(ncol, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.NONE)
    qp = q.getpalette()[:ncol * 3]
    pal = [gba(qp[i*3:i*3+3]) for i in range(ncol)]
    qi = np.array(q).reshape(-1)
    idx = np.zeros(mask.shape, int)
    idx[mask] = qi + first_index
    return idx, pal

# ---------------------------------------------------------------- logo
sheet = Image.open(logo_src).convert('RGB')
S = sheet.size[0] / 2000.0  # crop boxes were measured on a 2000px-wide view

def components(fg):
    lab = np.zeros(fg.shape, int); n = 0
    H, W = fg.shape
    for sy, sx in zip(*np.nonzero(fg)):
        if lab[sy, sx]: continue
        n += 1; lab[sy, sx] = n; stack = [(sy, sx)]
        while stack:
            y, x = stack.pop()
            for dy, dx in ((1,0),(-1,0),(0,1),(0,-1)):
                ny, nx = y+dy, x+dx
                if 0 <= ny < H and 0 <= nx < W and fg[ny, nx] and not lab[ny, nx]:
                    lab[ny, nx] = n; stack.append((ny, nx))
    return lab, n

def crop_fit(box, w, h, drop_top=False, drop_bottom_specks=False):
    c = sheet.crop(tuple(int(v * S) for v in box))
    a = np.array(c).astype(int)
    # alpha: anything clearly not white background
    bgmask = (a.min(axis=2) > 232)
    alpha = np.where(bgmask, 0, 255).astype(np.uint8)
    if drop_top:  # remove shapes cut off by the top edge (the bottom of the POKeMON letters)
        fg = ~bgmask
        seen = np.zeros_like(fg)
        stack = [(0, x) for x in range(fg.shape[1]) if fg[0, x]]
        for p in stack: seen[p] = True
        while stack:
            y, x = stack.pop()
            for dy, dx in ((1,0),(-1,0),(0,1),(0,-1)):
                ny, nx = y+dy, x+dx
                if 0 <= ny < fg.shape[0] and 0 <= nx < fg.shape[1] and fg[ny, nx] and not seen[ny, nx]:
                    seen[ny, nx] = True; stack.append((ny, nx))
        alpha[seen] = 0
    if drop_bottom_specks:  # remove small stray shapes (tops of the moon and sun rays)
        lab, n = components(~bgmask)
        sizes = np.bincount(lab.ravel())
        for l in range(1, n + 1):
            if sizes[l] < 0.03 * sizes[1:].sum():
                alpha[lab == l] = 0
    rgba = np.dstack([a.astype(np.uint8), alpha])
    im = Image.fromarray(rgba, 'RGBA')
    sc = min(w / im.size[0], h / im.size[1])
    nw, nh = max(1, round(im.size[0] * sc)), max(1, round(im.size[1] * sc))
    rgb = np.array(im.convert('RGB').resize((nw, nh), Image.BOX)).astype(int)
    al = np.array(im.getchannel('A').resize((nw, nh), Image.BOX))
    return rgb, al > 110

# POKéMON -> 8bpp BG2 logo, 256x64
rgb, m = crop_fit((340, 200, 1615, 672), 180, 60, drop_bottom_specks=True)
h, w = m.shape
canvas_rgb = np.zeros((64, 256, 3), int); canvas_m = np.zeros((64, 256), bool)
ox, oy = (180 - w) // 2 + 4, 2   # logo sits ~29px right of the BG origin on screen
canvas_rgb[oy:oy+h, ox:ox+w] = rgb; canvas_m[oy:oy+h, ox:ox+w] = m
idx, pal = quantize(canvas_rgb, canvas_m, 24, 1)
logo_pal = [gba((14, 12, 40))] + pal
save_indexed(f'{out}/pokemon_logo.png', idx, logo_pal, 256, 8)
save_jasc(f'{out}/pokemon_logo.pal', logo_pal, 256)
with open(f'{out}/pokemon_logo.bin', 'wb') as f:   # identity affine tilemap (32x32, 1 byte per entry)
    f.write(bytes((i if i < 256 else 0) for i in range(1024)) if False else bytes([i % 256 if i < 256 else 0 for i in range(1024)]))
logo_preview = (idx, logo_pal)

# DREAMWAKE + moon + sun -> 8bpp version banner sprite, 128x32 (two 64x32 halves)
rgb, m = crop_fit((222, 550, 1785, 905), 124, 28, drop_top=True)
h, w = m.shape
crgb = np.zeros((32, 128, 3), int); cm = np.zeros((32, 128), bool)
ox, oy = (128 - w) // 2, (32 - h) // 2 + 1
crgb[oy:oy+h, ox:ox+w] = rgb; cm[oy:oy+h, ox:ox+w] = m
# pale outline so the dark "DREAM" letters read on the night sky
outline = np.zeros_like(cm)
for dy in (-1, 0, 1):
    for dx in (-1, 0, 1):
        outline |= np.roll(np.roll(cm, dy, 0), dx, 1)
outline &= ~cm
idx, pal = quantize(crgb, cm, 30, 1)
OUTLINE = 31
idx[outline] = OUTLINE
ban_pal = [(255, 0, 255)] + pal + [gba((214, 206, 255))]
save_indexed(f'{out}/emerald_version.png', idx, ban_pal, 32, 8)
banner_preview = (idx, ban_pal)

# ---------------------------------------------------------------- Circadra + sky (BG0, 4bpp, palette 14)
P = {
    'white': 2, 'cloud': 12,
    'body': 10, 'coil': 11, 'moon': 13, 'goldrim': 14, 'glow': 15,
}
SKY = [(1, (14, 12, 40)), (3, (26, 20, 64)), (4, (42, 30, 90)), (5, (66, 42, 112)),
       (6, (104, 56, 124)), (7, (152, 76, 122)), (8, (206, 108, 104)), (9, (238, 154, 96))]
band_rows = [0]*5 + [1]*3 + [2]*2 + [3]*2 + [4]*2 + [5]*2 + [6]*2 + [7]*2   # 20 tile rows
pal14 = [(0, 0, 0)] * 16
for i, c in SKY: pal14[i] = gba(c)
pal14[2] = (248, 248, 248)
pal14[12] = gba((208, 192, 248))   # cloud tint (blended at 6/16)
pal14[10] = gba((16, 12, 40))
pal14[11] = gba((40, 30, 80))
pal14[13] = gba((200, 216, 248))
pal14[14] = gba((248, 200, 72))
pal14[15] = gba((248, 248, 96))    # animated by UpdateLegendaryMarkingColor
pal14[0] = gba((189, 106, 8))

sil = Image.open(sil_src).convert('RGB')
TW, TH = 248, 140
small = np.array(sil.resize((TW, TH), Image.BOX)).astype(int)
r, g, b = small[..., 0], small[..., 1], small[..., 2]
lum = 0.3*r + 0.59*g + 0.11*b
cls = np.full((TH, TW), -1)
dark = lum < 150
cls[dark & (lum < 40)] = P['body']
cls[dark & (lum >= 40)] = P['coil']
gold = (r > 150) & (r - b > 70)
cls[gold & (r - b > 120)] = P['glow']
cls[gold & (r - b <= 120)] = P['goldrim']
yy, xx = np.mgrid[0:TH, 0:TW]
moon = (xx > TW*0.76) & (xx < TW*0.88) & (yy < TH*0.4) & (b > 150) & (b >= r) & (lum < 245) & (b - r < 60) & ~gold & (lum > 120)
cls[moon] = P['moon']
# glow halo pixels that are near-white and adjacent to the moon/sun are dropped (background)

screen = np.zeros((160, 240), int)
for ty in range(20):
    screen[ty*8:ty*8+8, :] = SKY[band_rows[ty]][0]
OX, OY = -6, 32
for y in range(TH):
    sy = y + OY
    if not 0 <= sy < 160: continue
    for x in range(TW):
        sx = x + OX
        if 0 <= sx < 240 and cls[y, x] >= 0:
            screen[sy, sx] = cls[y, x]

# full 256x256 map: extend columns 30-31 and rows 20-31 with sky
full = np.zeros((256, 256), int)
full[:160, :240] = screen
full[:160, 240:] = screen[:, 239:240]
full[160:, :] = SKY[band_rows[19]][0]

tiles, lookup, tmap = [], {}, []
def key(t): return t.tobytes()
for ty in range(32):
    for tx in range(32):
        t = full[ty*8:ty*8+8, tx*8:tx*8+8]
        found = None
        for hf in (0, 1):
            for vf in (0, 1):
                tt = t[:, ::-1] if hf else t
                tt = tt[::-1] if vf else tt
                k = key(tt.astype(np.uint8))
                if k in lookup and found is None:
                    found = (lookup[k], hf, vf)
        if found is None:
            lookup[key(t.astype(np.uint8))] = len(tiles)
            tiles.append(t); found = (len(tiles) - 1, 0, 0)
        n, hf, vf = found
        tmap.append(n | (hf << 10) | (vf << 11) | (14 << 12))
assert len(tiles) <= 512, len(tiles)
print('bg0 tiles', len(tiles))
cols = 16
rows = (len(tiles) + cols - 1) // cols
sheet_idx = np.zeros((rows*8, cols*8), int)
for i, t in enumerate(tiles):
    y, x = divmod(i, cols); sheet_idx[y*8:y*8+8, x*8:x*8+8] = t
save_indexed(f'{out}/rayquaza.png', sheet_idx, pal14, 16, 4)
with open(f'{out}/rayquaza.bin', 'wb') as f:
    f.write(struct.pack('<1024H', *tmap))
save_jasc(f'{out}/rayquaza_and_clouds.pal', pal14, 16)
