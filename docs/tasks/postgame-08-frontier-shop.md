# Task 08: Dreamwake Frontier, Battle Points shop

**Design:** "Battle Points shop".

## Build

Keep Emerald's prizes. Add to the Frontier exchange corner (`src/data/battle_frontier/battle_frontier_exchange_corner.h`):
Ability Patch, Bottle Cap, Gold Bottle Cap, the 21 mints (or the most useful 8 if the menu gets too long),
and Dream Balls. Price them like comparable Frontier prizes (note the prices in the PR).

The "eggs of Dream form lines you have caught" prize is **not** in this task (it needs scripting); note it
for a later task.

## Done when

`make` and `make check` pass; every new item can be bought and shows the right name, icon and description.
