# Task 07: Dreamwake Frontier, rename + new Pokémon sets

**Design:** "Dreamwake Frontier". **Decisions:** D9, D11.

## Build

1. **Rename** the Battle Frontier to the Dreamwake Frontier and its facilities (Twilight Tower, Sundial
   Dome, Dream Palace, Waking Arena, Research Factory, Lantern Pike, Dream Pyramid) in player-facing text:
   map names (`src/data/region_map/`), signs, Scott's lines, the S.S. Tidal ticket text. Don't rename map
   folders or constants.
2. **About 100 new sets** in `src/data/battle_frontier/battle_frontier_mons.h` for the new lines: starters,
   Dozecub line, the ten wild lines, the Bandwisp line, the guest designs (Aidling, Mewzette, Cherrihog
   lines). Fully evolved forms get 3-4 sets each, middle stages 1-2. Follow the existing format (species,
   moves, item, nature, EVs). Never include Somnyx, Vigilion or Circadra.
3. Add the new set IDs to the trainers' pools in `battle_frontier_trainers.h` / `battle_frontier_trainer_mons.h`
   so they actually appear, spread across levels.
4. Factory rentals use the same list; check they show up.
5. **D11 default:** add a handful of the new Pokémon to the Battle Tents (`battle_tent.h`).

## Done when

`make` and `make check` pass; the PR lists the new set IDs; in-game the Frontier and facility names read
"Dreamwake Frontier" and so on.
