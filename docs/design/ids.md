# ID ledger

Several agents work in parallel, so take IDs from here and **write down what you took in your PR**.
Always double-check with `grep` before using one. Last checked against `master` on 2026-12-20.

## Flags (`include/constants/flags.h`)

- Dreamwake story flags so far: `0x22`-`0x2D` (dreams, Sanctuary clinic, Matron reward, Vault night shift,
  Dozecub woken, shrine Ultra Balls).
- **Next free normal flags: `0x2E` onward** (`FLAG_UNUSED_0x02E`, `0x02F`, `0x030`, ...). Rename the
  `FLAG_UNUSED_...` line; don't add a new number.
- Hidden item flags: used up to `0x287` (`FLAG_HIDDEN_ITEMS_START + ...`); next free `0x288`.
- **Daily flags** (reset each real day): `0x93D`-`0x940` used by Task 05 daily events
  (`FLAG_DAILY_DAWN_CHORUS_GIFT`, `FLAG_DAILY_DOZECUB_SHRINE_BERRY`,
  `FLAG_DAILY_SPACE_CENTER_STARGAZING`, `FLAG_DAILY_SUNDIAL_SPIRE_LIGHT`).
  `FLAG_UNUSED_0x941` to `FLAG_UNUSED_0x94B` (and up to `0x95F`) are free.
  Use these for once-a-day events.
- Key existing flags: `FLAG_SYS_GAME_CLEAR` (Elite Four beaten), `FLAG_DEFEATED_RAYQUAZA` (**Circadra
  caught** postgame), `FLAG_DEFEATED_KYOGRE` / `FLAG_DEFEATED_GROUDON` (Somnyx / Vigilion caught).

## Vars (`include/constants/vars.h`)

- `VAR_DREAM_RIFT` `0x404E` is taken. Vanilla "Unused Var" slots (e.g. `VAR_DEWFORD_TOWN_STATE` 0x4052,
  `VAR_VERDANTURF_TOWN_STATE` 0x4055, `VAR_PACIFIDLOG_TOWN_STATE` 0x4056) can be renamed for new counters;
  grep that they are really unused first.

## Trainers

- **Every trainer slot is used** (last new one: 863 CALLUM). A new battle must reuse a never-referenced
  vanilla slot. Still free: Cindy_2 117, Amy&Liv_3 485, Gina&Mia_2 486 (only three left).
  Already reused: 568, 173, 581, 462 (dreamers); RED, LEAF, BRENDAN_PLACEHOLDER, MAY_PLACEHOLDER,
  LUCAS_2, MIKE_1 (faction rematches). Grep `data/maps` and `src` before taking one, and list it here.
- Battle Frontier trainers are a separate list (`src/data/battle_frontier/`), not limited by this.

## Object event palette tags (`include/constants/event_objects.h`)

- Used up to `0x117C` (Circadra Day/Night). **Next free: `0x117D`.**

## Debug menu (Debug > Utilities > Scripts, `src/debug.c` + `data/scripts/debug.inc`)

Go to Dozecub, Legend choice, Circadra test, Spire door, Postgame legend, Postgame Circadra, Dream Realm
test, Clock to morning, Clock to noon, Clock to evening, Clock to midnight, Daily events reset, Later
dreams test, Matron's dream. Add one entry per new feature so it can be tested without replaying the game.
