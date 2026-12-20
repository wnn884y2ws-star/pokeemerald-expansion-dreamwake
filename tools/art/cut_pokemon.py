"""Cut one Pokemon art sheet into Dreamwake/pokeemerald-expansion battle graphics.

The sheet is the usual Gemini layout: plain white background, three rows from
top to bottom: front view, back view, small menu icon.

usage (from the repo root):
  python3 tools/art/cut_pokemon.py SHEET OUTDIR [--fit W H] [--shiny-hue DEG]
                                   [--shiny-sheet SHINY_SHEET]

  SHEET        the normal-colour sheet (png/jpeg)
  OUTDIR       e.g. graphics/pokemon/aidling (created if missing)
  --fit W H    largest size of the front sprite inside its 64x64 box
               (default 56 56; small first stages look right around 40-48)
  --shiny-hue  make shiny.pal by rotating every colour's hue by DEG (default 40)
  --shiny-sheet  instead take the shiny colours from a second sheet laid out
               the same way (its colours are matched slot by slot)

writes OUTDIR/anim_front.png (64x128, two identical frames), back.png (64x64),
icon.png (32x64, two frames), normal.pal, shiny.pal, and prints the sizes and
icon palette index to put in the species info.
"""
import argparse, json, os, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import numpy as np
from PIL import Image
from helpers import (bgmask_of, bands, cut, downscale, quantize, darken_outline,
                     save_indexed, write_pal, hue_shift, read_pal)

ICON_PALS = 'graphics/pokemon/icon_palettes'


def rows_and_boxes(src, path):
    fg = ~bgmask_of(src)
    rows = bands(fg, 1, 8, 20)
    if len(rows) != 3:
        sys.exit(f'{path}: expected 3 rows (front, back, icon), found {len(rows)}. '
                 'Check the sheet has a clean white background and space between rows.')
    boxes = []
    for y0, y1 in rows:
        cols = bands(fg[y0:y1], 0, 25, 8)
        if not cols:
            sys.exit(f'{path}: an empty row at y={y0}')
        # widest object in the row is the sprite; ignore stray specks
        x0, x1 = max(cols, key=lambda c: c[1] - c[0])
        boxes.append((y0, y1, x0, x1))
    return boxes


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('sheet')
    ap.add_argument('outdir')
    ap.add_argument('--fit', nargs=2, type=int, default=(56, 56))
    ap.add_argument('--shiny-hue', type=float, default=40)
    ap.add_argument('--shiny-sheet')
    a = ap.parse_args()

    src = np.asarray(Image.open(a.sheet).convert('RGB')).astype(int)
    (fy0, fy1, fx0, fx1), (by0, by1, bx0, bx1), (iy0, iy1, ix0, ix1) = rows_and_boxes(src, a.sheet)
    ffit = tuple(min(64, v) for v in a.fit)
    bfit = (64, 64) if ffit[0] >= 56 else (min(64, int(ffit[0] * 1.25)),) * 2

    fr, fm = downscale(*cut(src, fy0, fy1, fx0, fx1), ffit)
    br, bm = downscale(*cut(src, by0, by1, bx0, bx1), bfit)
    cols, (fi, bi) = quantize([(fr, fm), (br, bm)])
    fi, bi = darken_outline(fi, cols), darken_outline(bi, cols)

    os.makedirs(a.outdir, exist_ok=True)
    fh, fw = fi.shape
    front = np.zeros((64, 64), np.uint8)
    front[64 - fh - 1:63, (64 - fw) // 2:(64 - fw) // 2 + fw] = fi
    save_indexed(np.vstack([front, front]), cols, os.path.join(a.outdir, 'anim_front.png'))
    bh, bw = bi.shape
    back = np.zeros((64, 64), np.uint8)
    back[64 - bh:64, (64 - bw) // 2:(64 - bw) // 2 + bw] = bi
    save_indexed(back, cols, os.path.join(a.outdir, 'back.png'))
    write_pal(cols, os.path.join(a.outdir, 'normal.pal'))

    if a.shiny_sheet:
        ssrc = np.asarray(Image.open(a.shiny_sheet).convert('RGB')).astype(int)
        (sy0, sy1, sx0, sx1), _, _ = rows_and_boxes(ssrc, a.shiny_sheet)
        sr, sm = downscale(*cut(ssrc, sy0, sy1, sx0, sx1), ffit)
        # map each normal palette slot to the mean shiny colour at the same pixels
        h = min(sr.shape[0], fr.shape[0]); w = min(sr.shape[1], fr.shape[1])
        shiny = [cols[0]]
        for k in range(1, len(cols)):
            m = (fi[:h, :w] == k) & sm[:h, :w]
            shiny.append(tuple(int(v) // 8 * 8 for v in sr[:h, :w][m].mean(0)) if m.any() else cols[k])
    else:
        shiny = hue_shift(cols, a.shiny_hue)
    write_pal(shiny, os.path.join(a.outdir, 'shiny.pal'))

    icon_pals = [read_pal(os.path.join(ICON_PALS, f'pal{i}.pal')) for i in range(6)]
    ir, im = downscale(*cut(src, iy0, iy1, ix0, ix1), (30, 28))
    best = min(range(6), key=lambda p: ((ir[im][:, None, :] - np.array(icon_pals[p][1:], float)[None]) ** 2)
               .sum(-1).min(-1).sum())
    parr = np.array(icon_pals[best][1:], float)
    idx = ((ir[..., None, :] - parr[None, None]) ** 2).sum(-1).argmin(-1) + 1
    idx[~im] = 0
    idx = darken_outline(idx.astype(np.uint8), icon_pals[best])
    ih, iw = idx.shape
    icon = np.zeros((64, 32), np.uint8)
    x = (32 - iw) // 2
    icon[32 - ih:32, x:x + iw] = idx
    icon[63 - ih:63, x:x + iw] = idx
    save_indexed(icon, icon_pals[best], os.path.join(a.outdir, 'icon.png'))

    rup = lambda v: min(64, (v + 7) // 8 * 8)
    print(json.dumps(dict(outdir=a.outdir, front_size=(rup(fw), rup(fh)), back_size=(rup(bw), rup(bh)),
                          icon_palette=best, front_pixels=(fw, fh), back_pixels=(bw, bh))))


if __name__ == '__main__':
    main()
