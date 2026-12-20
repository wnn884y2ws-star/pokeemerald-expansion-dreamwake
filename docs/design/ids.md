# ID ledger

Several agents work in parallel, so take IDs from here and **write down what you took in your PR**.
Always double-check with `grep` before using one. Last checked against `master` on 2026-12-20.

## Flags (`include/constants/flags.h`)

- Dreamwake story flags so far: `0x22`-`0x2D` (dreams, Sanctuary clinic, Matron reward, Vault night shift,
  Dozecub woken, shrine Ultra Balls), `0x2E`-`0x2F` (`FLAG_SLEEPER_FERN_AWAKE`,
  `FLAG_RECEIVED_FERN_DREAM_BALLS`), `0x30`-`0x3A` (other sleepers: `FLAG_SLEEPER_WREN_AWAKE`,
  `FLAG_RECEIVED_WREN_MAX_REVIVES`, `FLAG_SLEEPER_MIRA_AWAKE`, `FLAG_SLEEPER_MIRA_RESTING`,
  `FLAG_RECEIVED_MIRA_CLEANSE_TAG`, `FLAG_RECEIVED_MIRA_EGG`, `FLAG_SLEEPER_KEEPER_SETTLED`,
  `FLAG_SLEEPER_WALLY_SETTLED`, `FLAG_SLEEPER_FALLARBOR_AWAKE`, `FLAG_SLEEPER_PACIFIDLOG_AWAKE`,
  `FLAG_SLEEPER_LILYCOVE_AWAKE`), `0x3B`-`0x3C` (`FLAG_SLEEPERS_FINALE_DONE`,
  `FLAG_RECEIVED_DREAM_FORM_EGG`).
- `0x3D`-`0x3F`: dream item balls (`FLAG_ITEM_DREAM_WOODS_CHESTO_BERRY`,
  `FLAG_ITEM_DREAM_SUNDIAL_STARDUST`, `FLAG_ITEM_DREAM_WARD_REVIVE`).
- `0x40`: `FLAG_EXP_ALL_ON` (Gen 6+ EXP. ALL Key Item toggle).
- Dream entrance Dream Ball gifts: `0x41`-`0x45` (`FLAG_DREAM_BALLS_WOODS`, `_SUNDIAL`, `_WARD`, `_SAINT`,
  `_FIELDS`).
- `0x46`-`0x47`: dream item balls (`FLAG_ITEM_DREAM_SAINT_BIG_ROOT`,
  `FLAG_ITEM_DREAM_FIELDS_PURE_INCENSE`).
- `0x48`-`0x4C`: Dreamwake story flags (`FLAG_DREAMWAKE_NO_CATCHING` through `FLAG_SAW_CIRCADRA_SPLIT`).
- `0x4D`: dream item ball (`FLAG_ITEM_DREAM_MATRON_DREAM_BALLS`).
- **Next free normal flags: `0x4E` onward** (`FLAG_UNUSED_0x04E`, ...). Rename the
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

- `VAR_DREAM_RIFT` `0x404E` is taken.
- `VAR_SLEEPERS_AWAKE` `0x4052` is taken (renamed from unused `VAR_DEWFORD_TOWN_STATE`).
- Vanilla "Unused Var" slots (e.g. `VAR_VERDANTURF_TOWN_STATE` 0x4055, `VAR_PACIFIDLOG_TOWN_STATE` 0x4056)
  can be renamed for new counters; grep that they are really unused first.

## Trainers

- **Every trainer slot is used** (last new one: 863 CALLUM). A new battle must reuse a never-referenced
  vanilla slot. Still free: Cindy_2 117, Amy&Liv_3 485, Gina&Mia_2 486 (only three left).
  Already reused: 568, 173, 581, 462 (dreamers); RED, LEAF, BRENDAN_PLACEHOLDER, MAY_PLACEHOLDER,
  LUCAS_2, MIKE_1 (faction rematches). Grep `data/maps` and `src` before taking one, and list it here.
- Battle Frontier trainers are a separate list (`src/data/battle_frontier/`), not limited by this.

## Object event palette tags (`include/constants/event_objects.h`)

- Used up to `0x1182`. **Next free: `0x1183`.**
- `0x117D` Prof. Cozmo, `0x117E` Tessa, `0x117F` Vesper, `0x1180` Sundial Keeper, `0x1181` awake Willa,
  `0x1182` Nocturse (Frontier Brains and Nocturse art).

## Recorded battles (`include/recorded_battle.h`)

- `RecordedBattleSave.twilightNight` took the struct's last spare bit (`padding:1`). No spare bits are left
  in that bitfield.

## Debug menu (Debug > Utilities > Scripts, `src/debug.c` + `data/scripts/debug.inc`)

Go to Dozecub, Legend choice, Circadra test, Spire door, Postgame legend, Postgame Circadra, Dream Realm test,
Clock to morning, Clock to noon, Clock to evening, Clock to midnight, Daily events reset, Later dreams test,
Matron's dream, Wake sleepers test, Sleepers warp, Sleepers finale test, Bed sleep test, Frontier Brains, Frontier BP shop, Frontier
twists, EXP All test. Add one entry per new feature so it can be tested without replaying the game.
