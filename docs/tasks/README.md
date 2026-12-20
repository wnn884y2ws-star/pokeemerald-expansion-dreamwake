# Dreamwake task board

Each file here is one task: one branch and one pull request. Any agent (Gemini / Antigravity or Claude)
can pick one up. Claude plans the tasks, reviews each PR, and updates this board.

## Board

| # | Task | Status | Needs decision? | Best suited to |
|---|---|---|---|---|
| 01 | [Wake the sleepers: framework + Fern](postgame-01-sleepers-framework.md) | Ready | D1, D3 | Gemini |
| 02 | [Wake the sleepers: the other dreamers](postgame-02-sleepers-rest.md) | Blocked on 01 | D2, D4 | Gemini |
| 03 | [Wake the sleepers: Sorrel's finale](postgame-03-sleepers-finale.md) | Blocked on 02 | D1, D3 | Gemini |
| 04 | [Time-of-day wild Pokémon](postgame-04-time-wild-tables.md) | Ready | D6 | Gemini |
| 05 | [Daily day and night events](postgame-05-daily-events.md) | Ready | D5, D7 | Gemini |
| 06 | [Sleep until a time (bed)](postgame-06-sleep-until.md) | In review | D8 (answered) | Claude (C code) |
| 07 | [Dreamwake Frontier: rename + new Pokémon sets](postgame-07-frontier-pools.md) | Ready | D9, D11 | Gemini |
| 08 | [Dreamwake Frontier: BP shop](postgame-08-frontier-shop.md) | Ready | — | Gemini |
| 09 | [Dreamwake Frontier: new Brains](postgame-09-frontier-brains.md) | Blocked on 07 | D10 | Gemini |
| 10 | [Dreamwake Frontier: facility twists](postgame-10-frontier-twists.md) | In review (PR #TBD) | D12 | Claude (C code) |

Tasks 01, 04, 05, 07 and 08 touch different files and can run at the same time, each in its own worktree.

## How to work a task

1. Read `CLAUDE.md`, `docs/design/README.md`, the task file, and the design doc section it names.
2. Check `docs/tasks/DECISIONS.md`. If a decision the task needs is still open, build the **default**
   written there and say so in the PR.
3. Start from the latest `master` in a **new worktree** on a branch named `task/NN-short-name`.
4. Take any new flag, var, trainer slot or palette tag from `docs/design/ids.md`, and update that file.
5. Build with `make -j$(sysctl -n hw.ncpu)`. Then run `make check`. Both must pass.
6. Add or extend a **debug menu entry** so the owner can test the feature in a minute (see `ids.md`).
7. Open a PR titled `Task NN: ...`. In the description list: what you built, IDs taken, how to test
   (debug entry + steps), and anything you skipped or guessed.
8. Change the task's Status here to "In review (PR #N)". Claude reviews before the owner merges.

## Ground rules

- Keep each PR to its task. If you find another problem, note it in the PR instead of fixing it.
- Don't edit maps' layouts (`.bin` files) unless the task says so. Scripts, `map.json` objects and text
  are fine.
- Never renumber or delete existing flags, vars, species or trainers. Save files depend on them.
- Text boxes: keep lines short enough for the GBA text box (about 36 characters, `\n` and `\p` breaks),
  and match the tone of nearby Dreamwake text.
