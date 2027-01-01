# Dreamwake art tools

Scripts that turn AI-generated art sheets (Gemini / Antigravity) into GBA graphics.
They need Python 3 with Pillow and NumPy (`python3 -m pip install --user pillow numpy`).
Run them from the repo root.

## The sheet rules

Every script expects the same kind of source image, so ask for it this way:

- a **plain white background**, nothing else on it (no shadows, text, grid lines or frames)
- a clear gap between each object
- one object per cell, drawn in a clean pixel-art style
- save new sheets into `art-inbox/` (git-ignored) so they don't end up in commits

Transparent pixels come out as the GBA "transparent" colour 152,208,160 in slot 0 of every palette.

## Which script to use

| You have | Script | Writes |
|---|---|---|
| A Pokémon sheet: rows front, back, menu icon | `cut_pokemon.py SHEET graphics/pokemon/NAME [--fit W H] [--shiny-hue DEG \| --shiny-sheet SHINY]` | `anim_front.png`, `back.png`, `icon.png`, `normal.pal`, `shiny.pal`, and prints sizes + icon palette for the species info |
| A trainer: portrait(s) on top, 3x3 walk grid below (rows down/up/left, cols stand/step/step) | `cut_trainer.py SHEET OUTDIR NAME [NAME2]` (`--walk-only` for grids only) | 64x64 battle pic per portrait, 144x32 overworld sheet + `.pal` |
| A Pokémon overworld strip (frames left to right) | `cut_overworld.py STRIP OUT.png OUT.pal OUT_REFLECTION.pal [ORDER]` | 128x32 sheet in the legendary overworld format |
| One object (item icon, emblem, prop) | `cut_single.py IMAGE OUT.png OUT.pal W H [COLOURS]` | one indexed W x H picture + its palette |

`helpers.py` holds the shared pieces (background removal, downscale, 15-colour quantize, outline darkening, JASC palette I/O).

`examples/` keeps the one-off scripts used for earlier art (starters, Dozecub, legendaries, Circadra forms,
Dream Realm, title screen, ...). They have hard-coded layouts and file names, so copy and adapt one rather
than running it as-is.

## After cutting

- Look at the result before wiring it in (open the PNGs, or make a 4x preview).
- New overworld people need their **own palette tag** in `include/constants/event_objects.h`; Emerald's NPC
  palettes are shared. Tags used so far run up to `0x1182`, so the next free one is `0x1183`.
- Build with `make -j$(sysctl -n hw.ncpu)` and check it in mGBA.

## Region map (Sundial)

The Town Map, Fly map and Pokedex area map are drawn by code, not cut from a sheet.
`gen_region_map.py` reads `src/data/region_map/region_map_layout.h` and draws every town
and route on its cursor cells. After moving a cell (and its x/y in
`region_map_sections.json`), run:

    /usr/bin/python3 tools/art/gen_region_map.py --preview /tmp/map.png
