# Task 04: Time-of-day wild Pokémon

**Design:** "Day and night events" → "Wild Pokémon by time". **Decision:** D6.

## Build

Edit `src/data/wild_encounters.json` only. Time tables are already on (`OW_TIME_OF_DAY_ENCOUNTERS TRUE`).
Copy how `gRoute110_Night` is written: same `map`, `base_label` ending `_Morning`, `_Evening` or `_Night`.

- Crowlark: mornings, Routes 104, 116, 119.
- Glowmote: night, Route 110. Snitchet: night, New Mauville.
- Lullarva and Pillowisp: evening and night, Petalburg Woods and Route 123.
- Gnomon: day only, Route 111 desert (put it in the day table and leave it out of the others).
- D6 default: Hoothoot (night, Routes 104/116), Murkrow (night, Route 120), Misdreavus (night, Mt. Pyre
  inside), Houndour (night, Route 112). 5-10% slots.
- Keep each table's other slots the same as the base table so the route still feels like Hoenn.
- Grep the species constants for the exact names (`SPECIES_CROWLARK`, etc.) and use the level range of
  the base table.

## Done when

`make` and `make check` pass; a PR table lists every route and time changed; with "Clock to noon" and
the night clock debug entry, the new Pokémon show up only at their time.
