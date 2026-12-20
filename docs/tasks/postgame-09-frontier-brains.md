# Task 09: Dreamwake Frontier, new Brains

**Needs:** task 07 merged. **Design:** "Dreamwake Frontier" Brain column. **Decision:** D10.

## Build

- Replace the seven Frontier Brains' names, lines and silver/gold teams:
  Twilight Tower Wally, Sundial Dome Prof. Cozmo, Dream Palace Willa, Research Factory Dr. Sorrel,
  Dream Pyramid the Sundial Keeper. With the D10 default, the Waking Arena and Lantern Pike Brains are two
  **new** characters (invent a name and short personality that fits the facility, and write it into the PR).
- Teams: built around each Brain's story Pokémon and the new Dreamwake lines; gold team stronger. No box
  legendaries.
- Sprites: Wally keeps his. Everyone else keeps the old Brain's sprites as stand-ins. Add each needed
  sprite to `docs/design/art-list.md` with a Gemini prompt in the same style as the others.

## Done when

`make` and `make check` pass; each Brain's silver and gold battle uses the new name, text and team.
