# Task 10: Dreamwake Frontier, facility twists

**Needs:** task 09 merged. **Design:** "Dreamwake Frontier" Twist column. **Decision:** D12.

## Build (each twist can be its own PR)

- **Twilight Tower:** battles alternate day and night. Day battles start in Electric Terrain, night battles
  in Psychic Terrain. Reuse the broken-cycle terrain code (grep `IsInDreamRealm` / Dream Haze in `src/`).
- **Dream Palace:** every battle under Dream Haze (Psychic Terrain, sleep moves never miss).
- **Lantern Pike:** the healing room's nurse is replaced by a Nocturse scene.
- **Dream Pyramid:** dark floors lit by the Lucid Lens text instead of the lamp; add Dream form Pokémon to
  the Pyramid wild tables (`battle_pyramid_*_wild_mons.h`).

This changes battle C code, so a Claude thread or careful review is recommended.

## Done when

`make` and `make check` pass, and a short test note for each twist is in the PR.
