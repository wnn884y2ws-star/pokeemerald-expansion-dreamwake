# Task 01: Wake the sleepers, framework + Fern

**Design:** `docs/design/design.md` → "Postgame plans (proposed)" → "Waking the sleepers".
**Decisions:** D1, D3 in `DECISIONS.md`.

## Goal

After Circadra is caught, the player can lead dreamers out of their dreams. This task builds the shared
pieces and the first sleeper, Fern, so tasks 02 and 03 only repeat the pattern.

## Build

1. **Dr. Sorrel's call.** When `FLAG_DEFEATED_RAYQUAZA` gets set (Circadra caught at the Sundial Spire),
   show a short message from Dr. Sorrel: the Long Sleep is lifting, dreamers need help finding the way
   out, come to the Sleep Research Institute (`Route119_WeatherInstitute_1F`). Find where the flag is set
   (grep `FLAG_DEFEATED_RAYQUAZA` in `data/`) and add it right after the capture.
2. **Counter.** Rename one unused var for the number of sleepers settled (see `docs/design/ids.md`), e.g.
   `VAR_SLEEPERS_AWAKE`. Add a shared script `DreamRealm_EventScript_SleeperWoke` in
   `data/scripts/dream_realm.inc` that adds 1.
3. **Fern's wake-up walk.** In `data/maps/DreamWhisperingWoods/scripts.inc`: when `FLAG_DEFEATED_RAYQUAZA`
   is set and Fern is not yet awake, talking to her starts a follow walk back to the rift. Copy the pattern
   from `data/maps/DreamMatronsDaughter/scripts.inc` (Willa: `FLAG_TEMP_11`/`FLAG_TEMP_12`, a second
   object by the rift, the rift script checks she is following). On waking: set a new flag
   `FLAG_SLEEPER_FERN_AWAKE`, call the counter.
4. **Fern awake in the real world.** In `PetalburgWoods`, add Fern beside her sister, shown only when
   `FLAG_SLEEPER_FERN_AWAKE` is set (hide flag). Update the sister's lines. Fern gives 5 Dream Balls once
   (one more flag) and mentions the Lum Berry she planted (a berry tree object is optional).
5. **Sorrel's count.** At the institute, Sorrel says how many sleepers are awake (`buffernumberstring`).
6. **Debug entry** "Wake sleepers test": sets `FLAG_SYS_GAME_CLEAR`, `FLAG_DEFEATED_RAYQUAZA`, all
   `FLAG_DREAM_*_COMPLETE` flags, gives the Lucid Lens, sets the clock to 10 PM, clears the sleeper flags,
   and warps next to the Petalburg Woods rift. Model it on "Later dreams test".

## Done when

- `make` and `make check` pass.
- With the debug entry: enter the Woods dream at night, Fern follows you to the rift, you wake, she is
  beside her sister, gives Dream Balls once, and Sorrel's count says 1.
- Before Circadra is caught, Fern behaves exactly as now.
- `docs/design/ids.md` lists the new flags and var.
