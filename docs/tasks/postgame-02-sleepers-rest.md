# Task 02: Wake the sleepers, the other dreamers

**Needs:** task 01 merged. **Design:** "Waking the sleepers" table. **Decisions:** D2, D4.

## Build (same pattern as Fern in task 01, one flag per sleeper, each calls the counter)

| Sleeper | Dream map | Awake in | Gift |
|---|---|---|---|
| Wren + 2 ward patients | `DreamLanternWard` (Bandwisp lights the path, all three follow) | Institute 1F beds become awake patients | Max Revive x3 |
| Mira | `DreamFieldsOfRest` | Mt. Pyre summit, by her husband's grave | Cleanse Tag + an egg (her husband's old partner, pick a fitting Hoenn Pokémon) |
| Sundial Keeper | `DreamFirstSundial` | Does not wake: thanks you and fades (hide him after) | Lore text + choice of Sun Stone or Moon Stone |
| Wally | none (mild case) | Wally's house, Petalburg | A battle; reuse his existing rematch if one exists, otherwise note it in the PR |

- **Mira (D2):** with the default, ask the player "Wake Mira?" Yes = she follows you out. No = she stays
  asleep peacefully and a flag `FLAG_SLEEPER_MIRA_RESTING` is set. Both count as settled.
- **Extra sleepers (D4):** with the default, add three simple sleepers in Fallarbor, Pacifidlog and
  Lilycove houses. At night with the Lucid Lens in the bag, talking to them wakes them in one short scene.
  Small gift each (a berry or a Dream Ball).
- Extend the "Wake sleepers test" debug entry to reset the new flags.

## Done when

`make` and `make check` pass; every sleeper can be woken once, in any order, and Sorrel's count goes up
each time; nothing changes before Circadra is caught.
