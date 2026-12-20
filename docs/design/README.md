# Dreamwake design docs

These are copies of the project's design docs, so every agent working in the repo (Claude, Gemini /
Antigravity) can read them.

| File | What it covers |
|---|---|
| `design.md` | The main design doc: starters, Dozecub line, legendaries and Circadra's forms, story key items, ghost nurse, Dream Realm, factions, harder gyms and Elite Four, **postgame plans**, technical notes |
| `story-outline.md` | The full Hoenn story beat by beat, and the new Pokémon lines |
| `art-list.md` | The art list with Gemini prompts (all items done as of 2026-12-20) |
| `ids.md` | Which flags, vars, trainer slots, palette tags and debug entries are used or free. **Update it in every PR that takes an ID.** |

## Rules

- `design.md` says *what* the game should do. When it says "proposal" or has an unticked open question,
  check `docs/tasks/DECISIONS.md` for the owner's answer before building it.
- The code in `master` is the truth about what is built. If the doc and the code disagree, follow the code
  and mention it in your PR.
- When the owner changes a design decision, update the doc here in the same PR.
