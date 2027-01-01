# Pokémon Dreamwake v2 — Master Game Vision & Roadmap

> **Status:** Living master plan for Dreamwake Version 2 (region renamed to **Noctara**). Tracks everything already built, in progress, and planned so we can coordinate worktree agents and art batches cleanly.

---

## 1. Core Identity of Dreamwake v2

Dreamwake v1 proved the story (**the Long Sleep**, **The Lullaby vs. The Dawnwatch**, **Somnyx / Vigilion / Circadra**, and the **Dream Realm**). Version 2 transforms the game from "Emerald with a new story" into a **distinct, Doubles-focused tactical RPG set in Noctara**:

1. **Region: Noctara** — Renamed across all player-facing text, maps, Pokédex, and dialogue.
2. **Doubles-First Tactical Combat**
   - Pre-Gym 1 trainers take it easy on new trainers with Single Battles.
   - At **Gym 1**, the Gym introduces Noctara's official rule: **Double Battles are the standard** across Noctara (starting with the Badge 1 Dream Gym Gauntlet). Every trainer with 2+ Pokémon fights in Doubles!
   - **Wild Encounters after Badge 1:** Mixed **Single and Double wild encounters** (e.g., ~25–30% chance of a Wild Double Battle in tall grass/caves/water once `FLAG_BADGE01_GET` is set).
   - Every custom ability, move, TM, and held item is tuned to shine in Doubles (e.g., `First Responder`, `Lifeline Flare`, `Slumber Siphon`, `Nightmare Tether`, `Shared Dream`, `Wake-Up Call`, `Drowsy Mist`).
3. **Optional-Grass Route Design (Battle-Focused Pacing)**
   - Routes feature clean bypass trails around tall grass so players don't get bogged down fleeing constant wild encounters when traveling between battles.
   - Grass patches sit right alongside the trail for hunting new Fakemon; caves, dungeons, and intentional choke points still require surviving wild encounters between Pokémon Centers.
4. **Accessible Difficulty & Replayability (Never Locked In)**
   - **Level Cap (Next Gym Ace + 1):** Toggleable **at any time mid-game** via Options menu (`LEVEL CAP`). Prevents accidental overleveling from Dreams or Exp. All without removing Dream rewards.
   - **Boss Item Limit:** Toggleable **at any time mid-game** via Options menu (`BOSS ITEMS`, max 2 healing items in Gym/Faction/E4/Champion fights).
   - **Nuzlocke Mode:** Optional toggle at New Game start (first encounter per map section with Dupes Clause, fallen Pokémon cannot be revived, Trainer Card badge).
5. **Mega Evolution**
   - Unlocked mid-game (e.g., after Badge 4–5). Includes standard obtainable Megas **plus** custom Dreamwake Megas (3 Starters, Behemoss, Beau/Miles/Cherrihog guest lines, 3 Sleep-faction Megas, 3 Awake-faction Megas, and Gym/E4 ace Megas). Every Mega species & Mega Stone is obtainable in-game.
6. **60 Non-Starter / Non-Legendary Fakemon + Separate 5-Stage Dragon/Fairy Apex**
   - See [v2-pokedex.md](v2-pokedex.md) for the full 20 Sleep / 20 Awake / 20 Independent breakdown, 2 unique Noctara Fossils, and the `Lv 20 → 40 → 60 → 80` type-shifting 5-stage line.

---

## 2. Noctara Gyms, Dream Gym Gauntlets & New Elite Four

### Story Reason for Dream Gym Gauntlets
When the Long Sleep fractured Noctara's waking/dreaming boundary, **echoes of famous Gym Leaders and Elite Four members from other regions (Kanto, Johto, Hoenn)** pooled around Noctara's Gyms and Victory Road. Before any Noctara Gym Leader grants an official badge battle, challengers must enter the gym's **Dream Gym Gauntlet** (via the Lucid Lens) and defeat the badge-matched echoes of past leaders—calming the dream disturbance and proving their Doubles mastery.

*Dream Gauntlet teams can pull from the entire National Dex (they are dream echoes, not native wildlife) and use their own signature types—independent of Noctara's Gym type!*

### The 8 Brand-New Noctara Gyms & Badge-Numbered Gauntlets
*(Emerald's original 8 leaders move into the Dream Gym Gauntlets alongside Kanto & Johto!)*

| Badge | Location | Dream Gym Gauntlet (Past Leaders) | New Noctara Gym Type | Proposed Noctara Leader Theme |
|---:|---|---|---|---|
| **1** | Rustboro | Brock, Falkner, Roxanne | **Bug** | Noctara's silk/lantern entomologist (introduces Noctara Doubles!) |
| **2** | Dewford | Misty, Bugsy, Brawly | **Dark** | Moonlit cave sentinel (twilight tactics) |
| **3** | Mauville | Lt. Surge, Whitney, Wattson | **Steel** | Clockwork grid engineer (power-station Doubles) |
| **4** | Lavaridge | Erika, Morty, Flannery | **Ground** | Geothermal canyon warden (sand/hot-spring terrain) |
| **5** | Petalburg | Koga, Chuck, Norman | **Fairy** | Dream-weaver leader (ties directly into Wally & the Long Sleep) |
| **6** | Fortree | Sabrina, Jasmine, Winona | **Grass** | Canopy herbalist (sleep/healing flora & Tailwind) |
| **7** | Mossdeep | Blaine, Pryce, Tate & Liza | **Ghost** | Twilight observatory keeper (Double-battle Nightmare/Trick Room) |
| **8** | Sootopolis | Giovanni/Blue, Clair, Juan/Wallace | **Dragon** | Ancient Sundial guardian (high-stakes Dragon Doubles + Mega!) |

### Classic Elite Four Dream Gauntlet + Brand-New Noctara Elite Four & Champion
Before entering the Noctara League Hall, challengers pass through the **Classic Elite Four Dream Gauntlet** (echoes of iconic Kanto/Johto/Hoenn E4 members—e.g., Lorelei/Bruno/Agatha/Lance, Will/Karen, Sidney/Phoebe/Glacia/Drake).

Then challenge **Noctara's brand-new Elite Four & Champion** (all Doubles, each with a Mega Evolution):
1. **Elite Four #1 — Poison** (toxic/status-control Doubles specialist)
2. **Elite Four #2 — Ice** (Freeze/Snow/Blizzard Doubles specialist)
3. **Elite Four #3 — Psychic** (Psychic Terrain / Dream Swap / Trick Room specialist)
4. **Elite Four #4 — Fighting** (Rude Awakening / hyper-offense Doubles specialist)
5. **Champion — Noctara Time-of-Day Champion** (team & field strategy reflect Noctara's restored 4-phase Day/Night Cycle—Morning, Day, Evening, Night—showcasing Dawn, Dusk, and Equinox synergy!)

### Postgame: Twilight Tower (Battle Tower) Max-Strength Rematches
- Dedicated rematch arena in the Battle Tower / Twilight Tower lobby allowing the player to refight **all Dream Gym Leaders** (Kanto, Johto, Hoenn) and **Noctara Gym Leaders** at maxed-out strength (Lv 80–100, competitive Doubles sets, Mega Evolutions).

---

## 3. World, Sundial Map, Hideout & Visual Overhauls

### The Sundial Region Map of Noctara
Instead of keeping vanilla Hoenn's map geography, v2 reimagines **Noctara** as a cohesive **giant sundial**:
- **Central Peak — Mount Gnomon (The Sundial's Pointer):** A colossal mountain at the heart of the region whose shadow sweeps across the surrounding towns as the day-night cycle turns.
  - **Mount Gnomon Summit** houses the **Noctara Pokémon League (Elite Four & Time-of-Day Champion)**, the **Sundial Spire** (Circadra's sanctum), and the **Twilight Tower** (postgame Battle Tower & Dream Gym Leader rematch hub).
- **The Outer Ring of Towns (The Hours of the Sundial):** Noctara's towns sit in a grand circle around Mount Gnomon, connected by **both land routes** (western/northern highlands & forests, with optional-grass bypass trails) and **water routes** (eastern/southern moonlit seas & archipelagos), plus radial mountain passes and the **Dream Network** fast-travel rifts so travel across the ring is smooth.
- **Living With the Long Sleep:** Every town's map layout, props, lighting, and NPCs reflect how its people adapted to 10 years of the Long Sleep (e.g., Dawnwatch floodlight towers in industrial towns, quiet lantern-lit hospice gardens in Lullaby-leaning towns, shuttered sleep wards, and communal rest houses).

### Proposed Noctara Town Names *(All Placeholder — Easy to Rename)*
*(Mapping cleanly to Emerald's town slots keeps warps/metadata structured while a full text audit updates signs, map pop-ups, Fly destinations, and NPC directions.)*

| Sundial Position | Emerald Slot | Proposed Noctara Town Name | Story / World Identity |
|---|---|---|---|
| **6:00 (South)** | Littleroot | **Dawnbreak Village** | Quiet lakeside starting hamlet where Prof. Birch studies the Long Sleep |
| **7:00** | Oldale | **Firstlight Town** | Crossroads rest-stop with nocturnal lantern posts |
| **7:30** | Petalburg | **Stillbrook City** *(Gym 5: Fairy)* | Dream-weaver sanctuary & Wally's hometown |
| **8:30** | Rustboro | **Loomspire City** *(Gym 1: Bug)* | Silk-lantern guild & Devon Corp (fossil revival + Lucid Lens) |
| **9:30** | Dewford | **Tidehush Cove** *(Gym 2: Dark)* | Moonlit fishing cove on the twilight reef |
| **10:30** | Slateport | **Equinox Harbor** | Bustling port with the Evening Night Market & Oceanic Museum |
| **11:30** | Mauville | **Voltworks City** *(Gym 3: Steel)* | Dawnwatch power-grid hub, clockwork plazas & floodlights |
| **12:30** | Verdanturf | **Hushmeadow Town** | Calm valley retreat where sleepers rest peacefully |
| **1:00** | Fallarbor | **Ashclock Town** | Prof. Cozmo's sundial workshop near the desert ruins |
| **2:00** | Lavaridge | **Emberspring Town** *(Gym 4: Ground)* | Geothermal hot springs used for Long Sleep therapy |
| **3:00** | Fortree | **Canopy Rest** *(Gym 6: Grass)* | Treetop herbalist settlement above Dozecub's mossy shrine |
| **4:00** | Lilycove | **Moonwell City** | Coastal hospice city overlooking Lullaby Sanctuary |
| **4:30** | Mossdeep | **Stargaze City** *(Gym 7: Ghost)* | Island observatory & Space Center under twilight skies |
| **5:00** | Sootopolis | **Caldera Mirror** *(Gym 8: Dragon)* | Ancient crater lake where Somnyx & Vigilion clash |
| **5:30** | Pacifidlog | **Driftwake Float** | Floating wooden town riding the evening tide |
| **Center Summit** | Ever Grande / Frontier | **Mount Gnomon Summit** | Noctara Elite Four, Time-of-Day Champion & Twilight Tower! |

### Hideouts, Cutscenes & Animations
1. **Custom Dawnwatch & Lullaby Hideouts**
   - **Dawnwatch Vault** (replacing volcanic Magma Hideout): Custom industrial power station / turbine hall / blinding floodlit catwalks and shift terminals.
   - **Lullaby Sanctuary** (replacing watery Aqua Hideout): Custom serene, eerie moonlit dream-hospice / abbey with slumber wards, soft lavender/indigo lighting, and mist halls.
2. **Sootopolis (Caldera Mirror) Legendary Cutscene Overhaul**
   - Replace Kyogre, Groudon, and Rayquaza overworld/cutscene sprites with **Somnyx**, **Vigilion**, and **Circadra**.
   - Replace Rain vs. Harsh Sun visuals with **Night/Twilight vs. Blinding Day** lighting/palette clashes.
3. **Custom Signature Move Battle Animations**
   - Starters: `Foxfire Veil`, `Iai Slash`, `Rivet Cannon`
   - Legendaries: `Lullaby Tide`, `Reveille`, `Twilight Coil`
   - Guests: `Freeze Ray` *(done!)*, `Ice Shatter`, `Lifeline Flare`
4. **Optional-Grass Route Redesigns**
   - Clear bypass trails around tall grass on routes so players focus on Doubles battles and exploration without tedious wild-encounter spam, while keeping intentional survival choke points in caves, mountain passes, and spires.

---

## 4. Implementation Status & Phased Roadmap

### Completed & Opened as PRs
- [x] **PR #59** (`t3/v2-phase1-quick-fixes`) — Petalburg Center starter dialogue + vanilla audit, Waking Bell holdable fix, rescued starter evolution moves, Behemoss `18.0 m / 999.9 kg`, Lullaby Electrodes → Pillowisp/Dreamveil, Sky Pillar → Sundial Spire rename, Route 111 Gnomon Shard hints.
- [x] **PR #60** (`t3/v2-first-responder-lifeline-flare`) — First Responder buffed (Singles + Doubles, all statuses + Yawn); Lifeline Flare nerfed (<50% HP threshold).
- [x] **PR #61** (`t3/v2-portable-pc-and-item-overflow`) — Start Menu Portable PC (Pokémon + Item Storage, blocked in restricted areas) + auto-send overflow items to PC Storage.
- [x] **PR #62** (`feature/v2-dream-network-travel`) — Dream Network fast-travel between cleared Dream rifts.

### Completed Locally (Ready to Open PRs)
- [x] `feature/v2-beau-freeze-ray-early-guests` — Beau's Mewzette/Blankopaws Ice/Fairy rework, `Freeze Ray` (+1 prio, custom animation, Lv 15), `Ice Shatter` (evo move), early Route 102/104/116/Petalburg Woods availability for Beau & Miles.
- [x] `feature/v2-difficulty-and-nuzlocke` — Mid-game toggleable `LEVEL CAP` (Gym Ace + 1) & `BOSS ITEMS` (max 2) in Options menu; New-Game `NUZLOCKE` mode with Dupes Clause, fallen tracking, and Trainer Card badge.
- [x] `feature/v2-region-rename-noctara` — Region rename from Hoenn to Noctara (53 files, 5,795 tests passing).

### Next Up — Wave 2 (Engine & Mechanics Foundations)
1. **Doubles-First Engine Switch & Post-Badge-1 Wild Singles/Doubles:** Auto-double any trainer battle with 2+ Pokémon after Gym 1 (plus Gym 1 intro dialogue explaining Noctara's Doubles rule) and ~25–30% wild Double Battle rate after Badge 1.
2. **Custom Moves, TMs, Abilities & Held Items Pack:** Implement `Caffeinate`, `REM Cycle`, `Lullaby Pulse`, `Rude Awakening`, `Nightmare Tether`, `Dream Swap`, `Midnight Toll`, `Solar Surge`, `Wake-Up Call`, `Drowsy Mist`; `Wake Streak`, `Slumber Siphon`, `Lucid Dreamer (75%)`, `Snooze Button`, `Overclocked`, `Circadian Rhythm`, `Shared Dream`, `Shift Handoff`; and `Espresso Shot`, `Weighted Blanket`, `Pocket Sundial`, `Alarm Charm`.
3. **Mega Evolution Unlock & Obtainability Framework:** Wire Mega Ring mid-game + ensure standard Mega Pokémon & Stones are obtainable in-game.
4. **Custom Signature Battle Animations:** `Foxfire Veil`, `Iai Slash`, `Rivet Cannon`, `Lullaby Tide`, `Reveille`, `Twilight Coil`.

### Wave 3 — Roster, Art & Fossils
1. **Existing 32 Species v2 Audit Pass:** Update learnsets, abilities, and Noctara Pokédex entries.
2. **28 New Fakemon + 2 Unique Noctara Fossils + 5-Stage Dragon/Fairy Line:** Generate art sheets in batches via Gemini/Antigravity → cut in via `tools/art/` → wire species, learnsets, wild tables, and Devon Fossil revival.
3. **Custom Dreamwake Mega Evolutions:** Art + species entries + Mega Stones for Starters (3), Behemoss, Guests (3), Sleep Faction (3), Awake Faction (3).

### Wave 4 — World, Gyms, Hideouts & Cutscenes
1. **Sootopolis Night-vs-Day Legendary Cutscene** (Somnyx, Vigilion, Circadra sprites + Night/Day weather visuals).
2. **8 New Noctara Gyms + Badge-Numbered Dream Gym Gauntlets** (expand trainer table cleanly, build gauntlet maps/scripts, design new Noctara Gym Leaders).
3. **New Noctara Elite Four (Poison → Ice → Psychic → Fighting) + Time-of-Day Champion + Classic E4 Dream Gauntlet**.
4. **Twilight Tower Max-Strength Dream Gym Leader Rematches**.
5. **Sundial World Map, Renamed Noctara Towns, Custom Dawnwatch Vault & Lullaby Sanctuary Maps** + **Optional-Grass Route Redesigns** (plus full town-name text audit across signs, Fly map, and NPCs).

---

## 5. Further Areas of Improvement to Keep on Our Radar
- **Save-file / Branch Integration:** Once PRs #59–#62 and Wave 1 branches are merged into `master` (or a `v2` branch), all future Wave 2–4 worktrees will inherit them cleanly with zero merge conflicts.
- **Trainer Table Expansion:** With 8 Dream Gym Gauntlets (~24 classic leaders) + Classic E4 Gauntlet + new Noctara leaders + postgame rematches, we should cleanly expand the extended trainer table early in Wave 4.
- **In-Game Pokédex / Encounter Hints:** With 60 Fakemon + 5-stage + 2 fossils + obtainable Megas, adding a DexNav or simple "Area / Time of Day" Pokédex hint makes hunting much more fun.
- **Doubles AI Polish:** Enable `pokeemerald-expansion`'s smart Doubles AI flags on Gym Leaders, Dream Gauntlet Leaders, Faction Bosses, and Elite Four so opponents actually use Protect, spread moves, and sleep/awake combos intelligently!
