#!/usr/bin/env python3
"""Draw Noctara's Sundial region map from the region map layout.

Reads src/data/region_map/region_map_layout.h, so every town and route is drawn
exactly on the cells the cursor uses. Run it again after moving anything:

    /usr/bin/python3 tools/art/gen_region_map.py [--preview out.png]

Writes the PokeNav/Fly map (graphics/pokenav/region_map/map.{png,bin,pal}) and
the Pokedex area map (graphics/pokedex/region_map.{png,bin,pal}).
"""
import argparse
import math
import re
from pathlib import Path

import numpy as np
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
PAL_BASE = 112          # the game loads this palette at BG palette 7
MAX_TILES = 232         # tile limit of the Pokedex map (the PokeNav allows 233)
SHEET_W, SHEET_H = 16, 15

COLORS = {
    "none": (0, 0, 0),
    # sea
    "sea": (150, 190, 240), "sea2": (160, 176, 244), "foam": (205, 232, 255),
    "lane": (70, 140, 226), "lane2": (52, 118, 206),
    "dream": (78, 92, 190), "dream2": (62, 72, 164),
    # land
    "coast": (8, 100, 40), "grass": (60, 160, 40), "grass2": (100, 200, 44),
    "grass3": (168, 228, 76),
    "sand": (232, 196, 112), "sand2": (244, 220, 148),
    "road": (228, 164, 24), "road2": (246, 206, 84),
    # mountain
    "rock0": (86, 62, 84), "rock1": (126, 96, 104), "rock2": (166, 136, 122),
    "rock3": (206, 182, 156), "snow": (244, 244, 255),
    # markers
    "white": (255, 255, 255), "ink": (30, 30, 50),
    "red": (232, 32, 16), "red2": (152, 0, 0), "red3": (255, 150, 90),
    "blue": (24, 116, 190), "blue3": (150, 220, 255),
    "gold": (255, 214, 64),
}
IDX = {name: i for i, name in enumerate(COLORS)}

CITIES = {"LILYCOVE_CITY", "MOSSDEEP_CITY", "SOOTOPOLIS_CITY", "RUSTBORO_CITY",
          "SLATEPORT_CITY", "MAUVILLE_CITY", "PETALBURG_CITY", "FORTREE_CITY"}
TOWNS = {"LITTLEROOT_TOWN", "OLDALE_TOWN", "DEWFORD_TOWN", "LAVARIDGE_TOWN",
         "FALLARBOR_TOWN", "VERDANTURF_TOWN", "PACIFIDLOG_TOWN", "BATTLE_FRONTIER"}
DREAM_SEA = {f"ROUTE_{n}" for n in (124, 125, 126, 127, 128)}
SEA_LANES = {f"ROUTE_{n}" for n in (105, 106, 107, 108, 109, 122, 129, 130, 131,
                                    132, 133, 134)} | DREAM_SEA
MOUNTAIN = {"MT_CHIMNEY", "JAGGED_PASS", "VICTORY_ROAD", "SKY_PILLAR",
            "EVER_GRANDE_CITY"}
# Areas that sit on their own small island rather than on the mainland.
ISLANDS = {"DEWFORD_TOWN": 8, "MOSSDEEP_CITY": 9, "SOOTOPOLIS_CITY": 9,
           "BATTLE_FRONTIER": 8, "SOUTHERN_ISLAND": 7}


def load_layout():
    text = (ROOT / "src/data/region_map/region_map_layout.h").read_text()
    cells = {}
    for y, row in enumerate(re.findall(r"\{(MAPSEC[^}]*)\}", text)):
        for x, name in enumerate(filter(None, (c.strip() for c in row.split(",")))):
            if name != "MAPSEC_NONE":
                cells.setdefault(name[len("MAPSEC_"):], []).append((x, y))
    return cells


def px(cell):
    """Top-left pixel of a layout cell on screen."""
    return (cell[0] + 1) * 8, (cell[1] + 2) * 8


class Canvas:
    def __init__(self):
        self.a = np.zeros((512, 512), np.uint8)
        self.yy, self.xx = np.mgrid[0:512, 0:512]
        self.a[:] = np.where(self.yy % 4 < 2, IDX["sea"], IDX["sea2"])

    def fill(self, mask, color):
        self.a[mask] = IDX[color]

    def rect(self, x, y, w, h, color):
        self.a[y:y + h, x:x + w] = IDX[color]

    def art(self, x, y, rows, key):
        for dy, row in enumerate(rows):
            for dx, ch in enumerate(row):
                if ch != ".":
                    self.a[y + dy, x + dx] = IDX[key[ch]]

    def ellipse(self, cx, cy, rx, ry, wobble=0.0, phase=0.0):
        dx, dy = (self.xx + .5 - cx) / rx, (self.yy + .5 - cy) / ry
        ang = np.arctan2(dy, dx)
        edge = 1 + wobble * (np.sin(5 * ang + phase) + .6 * np.sin(11 * ang + 2 * phase))
        return np.hypot(dx, dy) <= edge


def draw_land(c, cells):
    land = np.zeros_like(c.a, bool)
    for name, group in cells.items():
        if name in SEA_LANES or name in MOUNTAIN:
            continue
        if name in ISLANDS:
            x0, y0 = px(group[0])
            x1, y1 = px(group[-1])
            cx, cy = (x0 + x1) / 2 + 4, (y0 + y1) / 2 + 4
            r = ISLANDS[name]
            land |= c.ellipse(cx, cy, r + (x1 - x0) / 2, r, .12, cx)
            continue
        if name == "PACIFIDLOG_TOWN":
            continue
        for cell in group:
            x, y = px(cell)
            land |= c.ellipse(x + 4, y + 4, 10, 9, .14, cell[0] * 1.7 + cell[1])
    # Join the mainland around the peak, north and west (the sundial's land half).
    for x, y, rx, ry, ph in ((72, 50, 44, 28, 1), (150, 38, 44, 22, 3),
                             (60, 84, 24, 24, 2), (96, 104, 26, 13, 5)):
        land |= c.ellipse(x, y, rx, ry, .09, ph)

    grown = land.copy()
    for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1), (2, 0), (-2, 0), (0, 2), (0, -2)):
        grown |= np.roll(land, (dy, dx), (0, 1))
    c.fill(grown & ~land, "foam")
    c.fill(land, "coast")
    inner = land.copy()
    for dx, dy in ((3, 0), (-3, 0), (0, 3), (0, -3)):
        inner &= np.roll(land, (dy, dx), (0, 1))
    c.fill(inner, "grass")
    # Soft hills, on a 4px step so tiles repeat well.
    bx, by = c.xx // 4 * 4, c.yy // 4 * 4
    hills = np.sin(bx / 13) + np.sin(by / 9) + np.sin((bx + by) / 17)
    c.fill(inner & (hills > .9), "grass2")
    c.fill(inner & (hills > 2.0), "grass3")
    # Ashclock's desert along Route 111.
    x, y = px(cells["ROUTE_111"][0])
    desert = c.ellipse(x + 4, y + 26, 17, 26, .1, 4) & inner
    c.fill(desert, "sand")
    c.fill(desert & ((c.xx + c.yy * 2) % 8 < 2), "sand2")


def draw_mountain(c, cells):
    sx, sy = px(cells["EVER_GRANDE_CITY"][0])
    cx, cy = sx + 4, sy + 10
    for rx, ry, color, ph in ((30, 31, "foam", 1), (28, 29, "rock0", 1),
                              (23, 24, "rock1", 2), (17, 18, "rock2", 3),
                              (11, 12, "rock3", 4), (7, 8, "snow", 5)):
        c.fill(c.ellipse(cx, cy, rx, ry, .07, ph), color)
    # North-east flank running out to Mt. Chimney and Jagged Pass.
    x, y = px(cells["MT_CHIMNEY"][0])
    c.fill(c.ellipse(x + 8, y + 11, 17, 15, .1, 2), "rock0")
    c.fill(c.ellipse(x + 8, y + 10, 13, 11, .1, 3), "rock1")
    c.fill(c.ellipse(x + 7, y + 7, 7, 6, .1, 4), "rock2")
    c.rect(x + 5, y + 4, 6, 3, "red")
    c.rect(x + 7, y + 3, 2, 2, "gold")


def draw_dial(c):
    """Twelve stone hour markers around the edge of the sundial."""
    cx, cy = 120, 75
    for hour in range(12):
        a = math.radians(hour * 30)
        x = int(round(cx + 110 * math.sin(a)))
        y = int(round(cy - 62 * math.cos(a)))
        x, y = min(max(x, 9), 229), min(max(y, 9), 133)
        big = hour % 3 == 0
        r = 3 if big else 2
        for dy in range(-r, r + 1):
            w = r - abs(dy)
            c.rect(x - w, y + dy, 2 * w + 1, 1, "gold" if big else "white")
        c.rect(x, y, 1, 1, "ink")


def draw_routes(c, cells):
    for name, group in cells.items():
        if not name.startswith("ROUTE_"):
            continue
        have = set(group)
        for cell in group:
            x, y = px(cell)
            if name in SEA_LANES:
                dark = name in DREAM_SEA
                c.rect(x, y, 8, 8, "dream" if dark else "lane")
                for row in (2, 6):
                    c.rect(x, y + row, 8, 1, "dream2" if dark else "lane2")
            else:
                c.rect(x, y, 8, 8, "road")
                c.rect(x + 2, y + 2, 4, 4, "road2")
                if (cell[0] + 1, cell[1]) in have:
                    c.rect(x + 6, y + 2, 4, 4, "road2")
                if (cell[0], cell[1] + 1) in have:
                    c.rect(x + 2, y + 6, 4, 4, "road2")


def pill(c, x, y, w, h, light, body, shade):
    c.rect(x + 1, y, w - 2, h, "white")
    c.rect(x, y + 1, w, h - 2, "white")
    c.rect(x + 1, y + 1, w - 2, h - 2, body)
    c.rect(x + 2, y + h - 2, w - 3, 1, shade)
    c.rect(x + w - 2, y + 2, 1, h - 3, shade)
    c.rect(x + 2, y + 2, 2, 2, light)


def draw_markers(c, cells):
    for name in CITIES | TOWNS:
        if name not in cells:
            continue
        x, y = px(cells[name][0])
        xs, ys = {p[0] for p in cells[name]}, {p[1] for p in cells[name]}
        if name in CITIES:
            pill(c, x, y, 8 * len(xs), 8 * len(ys), "red3", "red", "red2")
        else:
            pill(c, x, y, 8, 8, "blue3", "blue", "ink")

    key = {"o": "gold", "w": "white", "k": "ink", "r": "red", "g": "coast",
           "l": "grass3", "n": "rock0", "s": "rock3"}
    x, y = px(cells["EVER_GRANDE_CITY"][0])
    c.art(x, y, ["...kk...", "..koqk..".replace("q", "o"), "..kook..", ".koooqk.".replace("q", "o"),
                 ".koooook", "koowwook", "koowwook", "kkkkkkkk",
                 "kwwwwwwk", "kwkwwkwk", "kwwwwwwk", "kwkwwkwk",
                 "kwwkkwwk", "kwwkkwwk", "kkkkkkkk", "........"], key)
    x, y = px(cells["SKY_PILLAR"][0])
    c.art(x, y, ["...oo...", "..kookk.", "..kwsk..", "..kwsk..",
                 "..kwsk..", ".kwwssk.", ".kwwssk.", "kkkkkkkk"], key)
    x, y = px(cells["VICTORY_ROAD"][0])
    c.art(x, y, ["..oo....", "...oo...", "....oo..", "...oo...",
                 "..oo....", "...oo...", "....oo..", "...oo..."], key)
    x, y = px(cells["PETALBURG_WOODS"][0])
    c.art(x, y, ["..gg....", ".gllg.gg", "gllllgll", ".gllgllg",
                 "..ggglll", "..n.gllg", "..n..gg.", ".....n.."], key)
    for name in ("RUSTURF_TUNNEL", "JAGGED_PASS"):
        x, y = px(cells[name][0])
        c.art(x, y, ["........", "..ssss..", ".snnnns.", "snkkkkns",
                     "snkkkkns", "snkkkkns", "snkkkkns", "........"], key)
    x, y = px(cells["SAFARI_ZONE"][0])
    c.art(x, y, [".k.k.k..", ".oooooo.", ".k.k.k..", ".oooooo.",
                 ".k.k.k..", "........", "........", "........"], key)
    x, y = px(cells["PACIFIDLOG_TOWN"][0])
    for dx, dy in ((-5, 2), (9, 2), (-2, 8)):
        c.rect(x + dx, y + dy, 4, 3, "road")
        c.rect(x + dx, y + dy + 3, 4, 1, "ink")
    # Dream Sea Abyss: a whirlpool over the Seafloor Cavern (2nd cell of Route 128).
    x, y = px(cells["ROUTE_128"][1])
    c.art(x, y, [".wwwww..", "w.....w.", "w.www..w", "w.w..w.w",
                 "w.w.ww.w", "w..w...w", ".w..www.", "..www..."], {"w": "foam", ".": "dream"})


def render():
    cells = load_layout()
    c = Canvas()
    draw_land(c, cells)
    draw_mountain(c, cells)
    draw_dial(c)
    draw_routes(c, cells)
    draw_markers(c, cells)
    protected = set()
    for name, group in cells.items():
        if name not in SEA_LANES:
            for cell in group:
                x, y = px(cell)
                protected.add((x // 8, y // 8))
    return c.a, protected


def reduce_tiles(img, protected):
    """Merge the most alike tiles until the picture fits in MAX_TILES."""
    tiles = img.reshape(64, 8, 64, 8).swapaxes(1, 2).reshape(4096, 64)
    uniq, inverse = np.unique(tiles, axis=0, return_inverse=True)
    inverse = inverse.reshape(-1)
    count = np.bincount(inverse).astype(float)
    keep = np.zeros(len(uniq), bool)
    for tx, ty in protected:
        keep[inverse[ty * 64 + tx]] = True
    if len(uniq) > MAX_TILES:
        rgb = np.array(list(COLORS.values()), float)[uniq].reshape(len(uniq), -1)
        dist = np.array([((rgb - t) ** 2).sum(1) for t in rgb])
        cost = dist * count[None, :]      # cost[a, b]: redraw b's cells as a
        cost[:, keep] = np.inf            # never redraw a marker
        np.fill_diagonal(cost, np.inf)
        alive = np.ones(len(uniq), bool)
        while alive.sum() > MAX_TILES:
            a, b = np.unravel_index(np.argmin(cost), cost.shape)
            inverse[inverse == b] = a
            count[a] += count[b]
            alive[b] = False
            cost[b, :] = cost[:, b] = np.inf
            if not keep[a]:
                column = np.where(alive, dist[:, a] * count[a], np.inf)
                column[a] = np.inf
                cost[:, a] = column
        print(f"tiles: {len(uniq)} drawn, merged down to {alive.sum()}")
    used, tilemap = np.unique(inverse, return_inverse=True)
    return uniq[used], tilemap.reshape(64, 64)


def save_sheet(path, tiles):
    sheet = np.zeros((SHEET_H * 8, SHEET_W * 8), np.uint8)
    for i, tile in enumerate(tiles):
        y, x = divmod(i, SHEET_W)
        sheet[y * 8:y * 8 + 8, x * 8:x * 8 + 8] = tile.reshape(8, 8) + PAL_BASE
    image = Image.fromarray(sheet)
    palette = [0] * 768
    palette[PAL_BASE * 3:(PAL_BASE + len(COLORS)) * 3] = [v for rgb in COLORS.values() for v in rgb]
    image.putpalette(palette)
    image.save(path)


def save_pal(path, colors):
    lines = ["JASC-PAL", "0100", str(len(colors))]
    lines += ["%d %d %d" % tuple(rgb) for rgb in colors]
    path.write_bytes(("\r\n".join(lines) + "\r\n").encode())


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--preview", help="also save an enlarged PNG of the screen")
    args = parser.parse_args()

    img, protected = render()
    tiles, tilemap = reduce_tiles(img, protected)

    nav = ROOT / "graphics/pokenav/region_map"
    save_sheet(nav / "map.png", tiles)
    (nav / "map.bin").write_bytes(tilemap.astype(np.uint8).tobytes())
    pad = [(0, 0, 0)] * (32 - len(COLORS))
    save_pal(nav / "map.pal", list(COLORS.values()) + pad)

    dex = ROOT / "graphics/pokedex"
    save_sheet(dex / "region_map.png", tiles)
    (dex / "region_map.bin").write_bytes(tilemap[:32, :32].astype("<u2").tobytes())
    # The Pokedex palette has 48 entries; leave the last 16 as they were.
    old = (dex / "region_map.pal").read_text().split("\n")[3:51]
    tail = [tuple(map(int, line.split())) for line in old[32:48]]
    save_pal(dex / "region_map.pal", list(COLORS.values()) + pad + tail)

    if args.preview:
        shown = tiles[tilemap].reshape(64, 64, 8, 8).swapaxes(1, 2).reshape(512, 512)[:160, :240]
        rgb = np.array(list(COLORS.values()), np.uint8)[shown]
        Image.fromarray(rgb).resize((960, 640), Image.NEAREST).save(args.preview)


if __name__ == "__main__":
    main()
