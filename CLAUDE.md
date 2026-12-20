# Pokémon Dreamwake

A ROM hack of Pokémon Emerald built on pokeemerald-expansion. New story (sleep vs waking), new
starters, new legendaries and factions, many new Pokémon lines. The owner is new to ROM hacking,
so explain steps plainly and keep changes small and reviewable.

## Where things are

- `docs/design/`: the design docs (what the game should do) and `ids.md` (free flags, vars, trainer slots,
  palette tags). Read these before building a feature.
- `docs/tasks/`: the task board. Each task is one PR; `DECISIONS.md` holds open design questions and their
  defaults. Follow `docs/tasks/README.md` when working a task.

## Working rules

- The owner's Mac account is a **standard (non-admin) user on purpose**. Never use `sudo`. Install apps
  into `~/Applications` (`brew install --cask --appdir=~/Applications ...`) and Python packages with `--user`.
- Work on a branch and open a pull request; don't push to `master`.
- Keep as much of Hoenn as possible. Change names, scripts and teams before changing maps.
- Follow fan designs (e.g. Miles's Aidling line) exactly as specified.

## Build and test

- Build: `make -j$(sysctl -n hw.ncpu)` (macOS) or `make -j$(nproc)` → `pokeemerald.gba`.
- Play in mGBA. Tests: `make check`.
- A fresh worktree has no build output, so its first build is a full one (several minutes).

## Story names (old → new)

- Team Aqua → **the Lullaby** (leader Lethe, admins Morpha and Hush, Acolytes), backed by **Somnyx** (Water/Fairy).
- Team Magma → **the Dawnwatch** (leader Dawson, admins Bram and Lux, Linemen), backed by **Vigilion** (Electric/Fire).
- Rayquaza → **Circadra** (Dragon/Normal), with Day, Night and Equinox forms.
- Starters: Fairy/Fire fox, Fighting/Grass samurai tree, Steel/Water otter. Pseudo: **Dozecub** line (Normal/Ground moss bear).

## Art

AI art arrives as large sheets on a white background. Turn it into GBA graphics with the scripts in
`tools/art/` (see `tools/art/README.md`). Put raw sheets in `art-inbox/`, which git ignores.
Every palette is 16 colours with slot 0 = transparent (152,208,160).
New overworld people need their own palette tag (next free: `0x1183`). Followers are off, so wild
Pokémon need no overworld sprites.

## Gemini / Antigravity

Gemini (through Antigravity) is best for generating art sheets. Claude is best for cutting them in,
wiring them into the code, and building. Either agent may hand work to the other.
