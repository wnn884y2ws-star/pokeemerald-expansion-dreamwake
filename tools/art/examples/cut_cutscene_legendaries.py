"""Somnyx / Vigilion / Circadra for the Sootopolis confrontation.
Sheet: 3 rows x 4 columns (Somnyx, Vigilion, Circadra), all facing left.
Writes the 32x32 overworld strips that replace Kyogre's and Groudon's, Circadra's 64x64
overworld frames (Rayquaza's slots) and the 64x64 frames used by src/rayquaza_scene.c.
Run from the repo root: python3 tools/art/examples/cut_cutscene_legendaries.py [SHEET]"""
import os, sys
import numpy as np
from PIL import Image
sys.path.insert(0, 'tools/art')
from helpers import cut, downscale, quantize, darken_outline, save_indexed, write_pal, gba

SHEET = sys.argv[1] if len(sys.argv) > 1 else 'art-inbox/v2_legendaries_cutscene_overworld.png'
OW = 'graphics/object_events/pics/pokemon_old/'
PAL = 'graphics/object_events/palettes/'
SCENE = 'graphics/rayquaza_scene/dreamwake/'

src = np.asarray(Image.open(SHEET).convert('RGB')).astype(np.int32)
H, W = src.shape[:2]
cells = [[cut(src, H * r // 3 + 6, H * (r + 1) // 3 - 6, W * c // 4 + 6, W * (c + 1) // 4 - 6)
          for c in range(4)] for r in range(3)]


def punch_holes(rgb, alpha):
    """Clear the white background trapped inside Circadra's coils (the outer flood fill can't reach it)."""
    white = (rgb.min(2) >= 244) & alpha
    seen = np.zeros_like(white)
    for y, x in zip(*np.where(white)):
        if seen[y, x]:
            continue
        comp = [(y, x)]; seen[y, x] = True
        for cy, cx in comp:  # grows as we walk it
            for ny, nx in ((cy + 1, cx), (cy - 1, cx), (cy, cx + 1), (cy, cx - 1)):
                if 0 <= ny < white.shape[0] and 0 <= nx < white.shape[1] and white[ny, nx] and not seen[ny, nx]:
                    seen[ny, nx] = True; comp.append((ny, nx))
        if len(comp) > 80:
            for c in comp:
                alpha[c] = False
    return rgb, alpha


cells[2] = [punch_holes(*c) for c in cells[2]]


def shrink(row, cols, size):
    """The chosen cells at one shared scale, so the frames don't pulse in size."""
    frames = [cells[row][c] for c in cols]
    s = min(size / max(a.shape) for _, a in frames)
    return [downscale(rgb, a, (max(1, round(a.shape[1] * s)), max(1, round(a.shape[0] * s)))) for rgb, a in frames]


def place(idx, size, lift):
    """Centre horizontally; sit `lift` pixels above the bottom (None = centre vertically)."""
    h, w = idx.shape
    out = np.zeros((size, size), np.uint8)
    y = (size - h) // 2 if lift is None else max(0, size - h - lift)
    x = (size - w) // 2
    out[y:y + h, x:x + w] = idx
    return out


def build(row, ow_cols, ow_size, lifts, scene_cols):
    ow = shrink(row, ow_cols, ow_size)
    scene = shrink(row, scene_cols, 64)
    cols, idxs = quantize(ow + scene)  # one palette for overworld and cutscene
    idxs = [darken_outline(i, cols) for i in idxs]
    ow_frames = [place(i, ow_size, l) for i, l in zip(idxs[:len(ow)], lifts)]
    scene_frames = [place(i, 64, None) for i in idxs[len(ow):]]
    return cols, ow_frames, scene_frames


def reflection(cols):
    return [cols[0]] + [gba((c[0] * 0.55, c[1] * 0.6, min(248, c[2] * 0.8 + 30))) for c in cols[1:]]


os.makedirs(SCENE, exist_ok=True)

# Overworld frames 0-1 are the calm bob, 2-3 the attack pose (frame 1 is lifted a pixel).
for row, name, slot, scene_cols in ((0, 'somnyx', 'kyogre', (0, 2, 3)), (1, 'vigilion', 'groudon', (0, 2, 3))):
    cols, ow, scene = build(row, (0, 1, 2, 3), 32, (0, 1, 0, 0), scene_cols)
    save_indexed(np.hstack(ow), cols, OW + slot + '.png')
    write_pal(cols, PAL + slot + '.pal')
    write_pal(reflection(cols), PAL + slot + '_reflection.pal')
    save_indexed(np.vstack(scene), cols, SCENE + name + '.png')

# Rayquaza's frame order: coiled asleep, coiled awake, mouth open, awake, flying up.
cols, ow, scene = build(2, (0, 1, 2, 1, 0), 60, (2, 2, 2, 2, 8), (0, 1, 2, 3))
ow = [np.pad(f, 2) for f in ow]
save_indexed(np.hstack(ow), cols, OW + 'rayquaza_cutscene.png')
save_indexed(ow[0], cols, OW + 'rayquaza_still.png')
write_pal(cols, PAL + 'circadra_equinox.pal')
save_indexed(np.vstack(scene), cols, SCENE + 'circadra.png')
