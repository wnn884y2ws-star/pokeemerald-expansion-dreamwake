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
- `0x4E`-`0x4F`: Dreamwake difficulty toggles (`FLAG_LEVEL_CAP_ON`, `FLAG_BOSS_ITEM_LIMIT_ON`).
- `0x68`: Dreamwake Nuzlocke Mode (`FLAG_NUZLOCKE_MODE`).
- `0xE9`: `FLAG_RECEIVED_MEGA_RING` (Mega Ring + first Mega Stone, Wally's house after Badge 5).
- `0x1AA`-`0x1AB`, `0x1DE`-`0x1DF`: Mega Stone item balls (`FLAG_ITEM_ROUTE_111_GARCHOMPITE`,
  `FLAG_ITEM_ROUTE_119_LUCARIONITE`, `FLAG_ITEM_ROUTE_121_BANETTITE`, `FLAG_ITEM_ROUTE_123_HOUNDOOMINITE`).
- `0x1E0`: `FLAG_NOCTARA_DOUBLES_EXPLAINED` (Gym 1 explained the Doubles rule).
- `0x1E1`: `FLAG_RECEIVED_BLANKIT_EGG` (Dewford Shrine Caretaker 5-stage Blankit Egg gift).
- `0x1E2`: `FLAG_RECEIVED_MOM_SAIL_CALL` (one-time PokeNav call on the first sail).
- `0x1E3`: `FLAG_NORMAN_AWAKENED` (MOM's call after CIRCADRA; NORMAN is home).
- `0x1E4`-`0x1F3` are Mystery Gift flags, **not** free.
- `0x288`-`0x28F`: `FLAG_DREAM_GAUNTLET_GYM1_CLEARED` through `FLAG_DREAM_GAUNTLET_GYM8_CLEARED` (Badge 1-8 Dream Gym Gauntlet clear flags).
- `0x290`: `FLAG_CLASSIC_E4_GAUNTLET_CLEARED` (Ever Grande League lobby Classic E4 Dream Gauntlet gate).
- `0x291`: `FLAG_VISITED_AWAKENED_NORMAN` (homecoming reunion done, NORMAN's Lucky Egg received).
- `0xEA` onward is vanilla TM/item flags, **not** free. Check `flags.h` for `FLAG_UNUSED_` before claiming.
- `0x292`-`0x297`: v2 held item and TM gifts (`FLAG_RECEIVED_SCHOOL_ANTI_SLEEP_KIT`,
  `FLAG_RECEIVED_GROTTO_BLANKET_KIT`, `FLAG_RECEIVED_TM_RUDE_AWAKENING`,
  `FLAG_RECEIVED_INSTITUTE_SUNDIAL_KIT`, `FLAG_RECEIVED_TM_REM_CYCLE`, `FLAG_RECEIVED_TM_MIDNIGHT_TOLL`).
- `0x298`: `FLAG_RECEIVED_SECOND_RELIC` (Dusk Memorial gives the other legendary's relic).
- **Next free normal flags: `0x299` onward** (`FLAG_UNUSED_0x299`, ...). Rename the
  `FLAG_UNUSED_...` line; don't add a new number.
- Hidden item flags: used up to `0x287` (`FLAG_HIDDEN_ITEMS_START + ...`).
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

- Hideout puzzles claim no flags. They use temp vars only: `VAR_TEMP_2`-`VAR_TEMP_4` on
  `AquaHideout_1F` (lanterns) and `MagmaHideout_4F` (breakers).

## Trainers

- Vanilla trainer flag slots `0`–`863` are all used (`MAX_TRAINERS_COUNT_EMERALD` stays `864` so
  `TRAINER_FLAGS_END` (`0x85F`) and `SYSTEM_FLAGS` (`0x860`) never shift). Three vanilla slots are still
  free: Cindy_2 `117`, Amy&Liv_3 `485`, Gina&Mia_2 `486`. Already reused: `568`, `173`, `581`, `462`
  (dreamers); RED, LEAF, BRENDAN_PLACEHOLDER, MAY_PLACEHOLDER, LUCAS_2, MIKE_1 (faction rematches).
- **Extended trainer slots `864`–`1001` (`MAX_EXT_TRAINERS_COUNT_EMERALD` = `1002`, 138 total extended
  slots)** are mapped transparently by `GetTrainerFlagId()` in `src/battle_setup.c` and
  `GetFlagPointer()` in `src/event_data.c` (100% transparent to scripts, `trainerbattle`,
  `HasTrainerBeenFought()`, `SetTrainerFlag()`, and `ClearTrainerFlag()`):
  - **Legacy extended range `864`–`873` (10 slots, in use):** maps to `FLAG_EXT_TRAINER_FLAGS_START`–
    `FLAG_EXT_TRAINER_0x8EE` (`0x8E5`–`0x8EE`) so v1 saves stay compatible:
    - First Sundial: `TRAINER_DREAMER_SOLEN` (`864`), `TRAINER_DREAMER_AMARA` (`865`)
    - Lantern Ward: `TRAINER_DREAMER_MARA` (`866`), `TRAINER_DREAMER_THEO` (`867`)
    - Saint's Dream: `TRAINER_DREAMER_ALDEN` (`868`), `TRAINER_DREAMER_IRENE` (`869`)
    - Fields of Rest: `TRAINER_DREAMER_LINDA` (`870`), `TRAINER_DREAMER_ELIAS` (`871`)
    - Matron's Daughter: `TRAINER_DREAMER_SELENE` (`872`), `TRAINER_DREAMER_GARETH` (`873`)
  - **Expanded bitset range `874`–`1001` (128 slots for Wave 4+):** maps to virtual flag IDs
    `EXT_TRAINER_BITSET_FLAGS_START`–`EXT_TRAINER_BITSET_FLAGS_END` (`0x4800`–`0x487F`), backed by
    `SaveBlock1.extTrainerFlags[16]` (carved from `SaveBlock1` `filler1`, keeping
    `sizeof(struct SaveBlock1)` unchanged at `15576` bytes). Bump `TRAINERS_COUNT_EMERALD` as new
    entries are added to `gTrainers` (currently `929`, max `1002`; next free slot: `929`):
    - Badge 1-8 Dream Gym Gauntlets (`874`–`897`, 24 slots):
      `TRAINER_DREAM_GAUNTLET_BROCK` (`874`), `TRAINER_DREAM_GAUNTLET_FALKNER` (`875`),
      `TRAINER_DREAM_GAUNTLET_ROXANNE` (`876`), `TRAINER_DREAM_GAUNTLET_MISTY` (`877`),
      `TRAINER_DREAM_GAUNTLET_BUGSY` (`878`), `TRAINER_DREAM_GAUNTLET_BRAWLY` (`879`),
      `TRAINER_DREAM_GAUNTLET_LT_SURGE` (`880`), `TRAINER_DREAM_GAUNTLET_WHITNEY` (`881`),
      `TRAINER_DREAM_GAUNTLET_WATTSON` (`882`), `TRAINER_DREAM_GAUNTLET_ERIKA` (`883`),
      `TRAINER_DREAM_GAUNTLET_MORTY` (`884`), `TRAINER_DREAM_GAUNTLET_FLANNERY` (`885`),
      `TRAINER_DREAM_GAUNTLET_KOGA` (`886`), `TRAINER_DREAM_GAUNTLET_CHUCK` (`887`),
      `TRAINER_DREAM_GAUNTLET_NORMAN` (`888`), `TRAINER_DREAM_GAUNTLET_SABRINA` (`889`),
      `TRAINER_DREAM_GAUNTLET_JASMINE` (`890`), `TRAINER_DREAM_GAUNTLET_WINONA` (`891`),
      `TRAINER_DREAM_GAUNTLET_BLAINE` (`892`), `TRAINER_DREAM_GAUNTLET_PRYCE` (`893`),
      `TRAINER_DREAM_GAUNTLET_TATE_AND_LIZA` (`894`), `TRAINER_DREAM_GAUNTLET_GIOVANNI` (`895`),
      `TRAINER_DREAM_GAUNTLET_CLAIR` (`896`), `TRAINER_DREAM_GAUNTLET_WALLACE` (`897`).
    - Classic E4 Dream Gauntlet echoes (`898`–`905`, 8 slots):
      `TRAINER_DREAM_E4_LORELEI`..`TRAINER_DREAM_E4_DRAKE`.
    - Twilight Tower maxed-strength Dream Gym Leader rematches (`906`–`921`, 16 slots):
      `TRAINER_REMATCH_DREAM_BROCK`..`TRAINER_REMATCH_NOCTARA_DRAGON`.
    - Lullaby Sanctuary Slumber Ward night watch (`922`-`924`): `TRAINER_SANCTUARY_WATCH_1`..`_3`.
    - Twilight Tower rematches for the other NOCTARA Gym Leaders (`925`-`928`):
      `TRAINER_REMATCH_NOCTARA_STEEL` (`925`), `_GROUND` (`926`), `_FAIRY` (`927`), `_GRASS` (`928`).
  - Unused system flags `0x8EF`–`0x91F` remain completely free.
- Battle Frontier trainers are a separate list (`src/data/battle_frontier/`), not limited by this.

## Moves, abilities, items (v2 mechanics pack)

- Moves `MOVE_CAFFEINATE`-`MOVE_DROWSY_MIST` sit after `MOVE_ICE_SHATTER`. TM51-TM57 are taken.
- Gym Leader signature moves `MOVE_SILK_SNARE`-`MOVE_EQUINOX_ROAR` sit after `MOVE_GENESIS_CHORUS`
  (last before `MOVES_COUNT_DREAMWAKE`), taught by TM58-TM65 in Gym order:
  TM58 Silk Snare, TM59 Eclipse Feint, TM60 Arc Weld, TM61 Thermal Tremor, TM62 Lucid Ribbon,
  TM63 Briar Tonic, TM64 Astral Lantern, TM65 Equinox Roar. **Next free TM: TM66.**
- Move effects `MOVE_EFFECT_ARC_WELD`, `MOVE_EFFECT_LUCID_RIBBON`, `MOVE_EFFECT_EQUINOX_ROAR`.
- TM pocket: 73 TMs + HMs, `BAG_TMHM_CAPACITY` = 80 (64 in `struct Bag` plus `SaveBlock1.tmOverflow[16]`,
  appended at the very end of SaveBlock1, now 15652 bytes, so older saves still load).
- Abilities `ABILITY_WAKE_STREAK`-`ABILITY_SHIFT_HANDOFF` sit after `ABILITY_IRONCLAD`.
- `ABILITY_HEAVY_EYELIDS` (Dozecub) and `ABILITY_GROGGY` (Lumbruin) sit after `ABILITY_EQUINOX_SOUL`, last before
  `ABILITIES_COUNT`.
- Items `881`-`882`: Noctara fossils (`ITEM_DUSK_FOSSIL`, `ITEM_DAWN_FOSSIL`).
- Items `883`-`886` (`ITEM_ESPRESSO_SHOT` to `ITEM_ALARM_CHARM`). Next block:
- Items `887`-`896`: custom Dreamwake Mega Stones (`ITEM_KYUURIONITE`, `ITEM_BUSHIDOAKITE`, `ITEM_DREADNAUTITE`,
  `ITEM_BEHEMOSSITE`, `ITEM_TURTFLARITE`, `ITEM_BLANKOPAWSITE`, `ITEM_CHERRIHOGITE`, `ITEM_VOLTEILLITE`,
  `ITEM_KILNFORGITE`, `ITEM_SUNDIALITHITE`). **Next free item: `897`.**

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
Matron's dream, Wake sleepers test, Sleepers warp, Sleepers finale test, Bed sleep test, Frontier Brains,
Frontier BP shop, Frontier twists, EXP All test, Opening intro test, HM unlock test, PC & overflow test,
Dream network test, Difficulty & Nuzlocke, Mega Evolution test, Doubles engine test, Mechanics kit,
5-stage line test, Dream Gym Gauntlets. Add one entry per new
Sub-Station Zero, 5-stage line test, Noctara E4 & Rematch, Lullaby Sanctuary, Dawnwatch Vault. Add one entry per new
feature so it can be tested without replaying the game.
