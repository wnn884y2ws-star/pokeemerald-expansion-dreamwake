# Task 03: Wake the sleepers, Sorrel's finale

**Needs:** task 02 merged. **Design:** "The count" in "Waking the sleepers". **Decisions:** D1, D3.

## Build

1. **Willa last (D1 default):** in `data/scripts/dream_realm.inc` → `DreamRealm_EventScript_EnterMatronsDaughter`,
   also require every other sleeper to be settled (counter at its total). Otherwise show a line that the
   dream is still too deep. Update Lethe's clinic lines on `AquaHideout_1F` to hint at this.
2. **Finale scene** at the institute when the count is complete: the woken patients stand in the ward,
   Sorrel says the ward becomes a normal hospital wing, a flag `FLAG_SLEEPERS_FINALE_DONE`.
3. **Final reward (D3 default):** a Dream form egg of the player's choice. Offer a multichoice list of
   the Dream form lines (`SPECIES_*_DREAM` base forms; see `dreamwake_families.h`) and give the egg of the
   chosen one. Only once.
4. Debug: a "Sleepers all awake" entry that sets every sleeper flag and the counter, for testing the finale.

## Done when

`make` and `make check` pass; Willa's dream stays closed until the others are settled; the finale plays
once and gives one egg.
