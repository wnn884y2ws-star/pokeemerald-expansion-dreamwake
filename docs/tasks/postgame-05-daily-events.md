# Task 05: Daily day and night events

**Design:** "Day and night events" event table. **Decisions:** D5, D7.

## Build

One small event per row of the design table. Each gives its reward once per real day using a free
**daily flag** from `docs/design/ids.md` (`FLAG_UNUSED_0x93D` and up). Check the time with the existing
time-of-day script helpers (grep `gettime` / `TIME_NIGHT` in `data/scripts`).

- Dawn chorus (Route 119 + Fortree, morning): birdwatcher gives a random Wing or berry.
- Slateport night market (evening): a mart NPC with Moon, Dusk and Dream Balls and sleep items.
- Dozecub shrine (Route 120, morning and night): acolyte offering berry; night line about Dream Munchlax.
- Stargazing (Mossdeep Space Center 2F, night): Stardust, 1 in 10 chance of a Moon Stone.
- Night shift nurse: a Nocturse beside the nurse at night in Pokémon Centers; flavour text only. If adding
  an object to every center is too much, do Petalburg, Mauville and Lilycove and note it.
- Sundial Spire light (postgame only, noon and midnight): Sun Stone at noon, Moon Stone at midnight, once a day.
- Faction patrols: reformed members in Slateport (Lullaby, night) and Lavaridge (Dawnwatch, morning) after
  the Elite Four. Talk only, no battles (rematches already exist at the Sanctuary and the Vault).
- Evening tide (Pacifidlog / Route 132): skip the fishing-odds change; just an NPC with an evening tip.
- D5 default: events run all game, but each checks the broken-cycle lock and says nothing new while the
  cycle is broken (grep how the clock lock is stored).

## Done when

`make` and `make check` pass; a debug entry jumps to each time of day (add "Clock to morning" and
"Clock to evening" next to "Clock to noon"); each event gives its reward once per day.
