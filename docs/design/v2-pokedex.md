# Pokémon Dreamwake v2 — Pokédex, Mechanics & Mega Evolution Plan

> **Status:** Draft for review (not yet committed). Edit freely as we finalize species names, types, abilities, and art priorities.

---

## 1. Roster Targets & Structure

Outside of the **Starters (9)**, **Box Legendaries (3 + 2 Circadra forms)**, **Behemoss Pseudo-Legendary Line (3, player-exclusive)**, **Dream Regional Forms (12)**, and the **5-Stage Self-Discovery Pseudo/Legendary (5)**, Dreamwake v2 targets **60 non-starter, non-legendary Fakemon**:

| Alignment Bucket | Target | Existing in v1 | Net New to Design |
|---|---:|---:|---:|
| **Sleep-Aligned** (Lullaby / Dream Realm / Slumber) | 20 | 11 | **+9** |
| **Awake-Aligned** (Dawnwatch / Solar / Shift / Alert) | 20 | 11 | **+9** |
| **Independent** (Noctara ecology, Guests, Fossils, Specialists) | 20 | 7 | **+13** (incl. 4 Fossils) |
| **Total Non-Starter / Non-Legendary** | **60** | **29** | **+31** |
| **Separate Pseudo-Legendary (Player-Exclusive)** (`Dozecub` line) | **3** | 3 | **0** |
| **Separate 5-Stage Pseudo/Legendary** (`Lv 20/40/60/80`) | **5** | 0 | **+5** |

*Note on strength spread:* Across all 60 species, we intentionally mix **early-route / quirky utility mons** (BST 420–475 with strong signature abilities like Wake Streak or Snooze Button), **core mid-to-late team staples** (BST 485–535), and **late-game powerhouses** (BST 540–600).

---

## 2. Custom v2 Mechanics Toolkit (Doubles-Aware!)

Because **Noctara defaults to Double Battles** (every trainer with 2+ Pokémon after Gym 1), every custom move, ability, TM, and held item is tuned for both Singles and **Doubles synergy**.

### Custom Moves & New TMs
| Move | Type / Cat | BP / Acc / PP | Effect & Doubles Synergy | TM? |
|---|---|---|---|---|
| **Caffeinate** | Electric / Status | — / — / 15 | Raises user's Speed **+2**, cures Drowsy/Yawn, and blocks Sleep for 3 turns. | Yes (TM) |
| **REM Cycle** | Psychic / Status | — / — / 10 | Heals **50% HP** and puts user to sleep for **1 turn** (fast Rest that activates Sleep abilities/moves without a 2-turn penalty). | Yes (TM) |
| **Lullaby Pulse** | Fairy / Special | 65 / 100 / 15 | **Doubles to 130 BP** if the target is Asleep or Drowsy. Hits single target; pairs cleanly with Yawn/Dream Fog in Doubles. | Yes (TM) |
| **Rude Awakening** | Fighting / Physical | 75 / 100 / 15 | **+1 priority**. Deals **1.5× damage** to sleeping targets (wakes them) OR **1.5× damage** if the user woke up this turn. | Yes (TM) |
| **Nightmare Tether** | Ghost / Status | — / 100 / 15 | Traps target and drains **1/8 HP** at end of every turn while **any** Pokémon on the field is asleep (shines in Doubles!). | No |
| **Dream Swap** | Psychic / Status | — / 100 / 10 | Transfers the user's status condition (including Sleep) to the target and heals the user for **25% HP**. | No |
| **Midnight Toll** | Ghost / Special | 80 / 100 / 10 | **Spread move (hits both foes in Doubles)**. During Night / Dream Fog / Psychic Terrain, 30% chance to lower Sp. Def by 1. | Yes (TM) |
| **Solar Surge** | Electric / Physical | 85 / 100 / 15 | **+20% power** in Daylight / Electric Terrain / Sun; 10% chance to paralyze. | Yes (TM) |
| **Wake-Up Call** *(Doubles)* | Normal / Status | — / — / 15 | Wakes **ally** (and cures Drowsy/Confusion), granting the ally **+1 Atk & +1 SpA** if it was actually woken. | Yes (TM) |
| **Drowsy Mist** *(Doubles)* | Fairy / Status | — / 90 / 10 | Spread status move that inflicts **Yawn** (drowsy) on both opponents — forces switches or sets up Lullaby Pulse / Nightmare Tether! | No |
| **Freeze Ray** *(Beau)* | Ice / Status | — / 60 / 10 | **+1 priority**, inflicts **Freeze** (`STATUS1_FREEZE`). *(Already built in `feature/v2-beau-freeze-ray-early-guests`)* | No |
| **Ice Shatter** *(Beau)* | Ice / Physical | 70 / 100 / 10 | **Doubles to 140 BP** on a frozen target and thaws it on hit. *(Already built)* | No |

### Custom Abilities
| Ability | Alignment | Effect & Doubles Synergy |
|---|---|---|
| **Wake Streak** | Awake | At the end of each turn the Pokémon stays awake in a row, its **Speed rises by +1** (resets if it falls asleep or switches out). Gives fragile/weaker mons snowball potential. |
| **Slumber Siphon** | Sleep | Redirects all single-target Sleep-inducing moves on the field to itself (**Doubles Follow-Me for Sleep!**). Instead of failing, it willingly falls asleep and **restores 25% HP**, powering up Sleep Talk / Snore / Lucid Dreamer. |
| **Lucid Dreamer** | Sleep | While asleep, the Pokémon can still choose and execute its moves normally at **75% power** (no random Sleep Talk roll needed). |
| **Snooze Button** | Sleep | The first time this Pokémon drops below 50% HP in battle, it automatically **inflicts Yawn** on the attacker (once per battle). |
| **Overclocked** | Awake | Immune to Sleep; moves with secondary effects gain **+20% power**, at the cost of **1/16 max HP recoil** per attack. |
| **Circadian Rhythm** | Cycle / Indep. | Boosts **Attack by 20%** during Morning/Day, and **Sp. Atk by 20%** during Evening/Night. |
| **Shared Dream** *(Doubles)* | Sleep | When this Pokémon heals HP (via Rest, REM Cycle, Dream Fog, or drain moves), its **Doubles partner** heals **1/16 max HP**. |
| **Shift Handoff** *(Doubles)* | Awake | When this Pokémon switches out, its replacement enters with **+1 Speed** for 1 turn (if it wasn't switched via forced phazing). |

### Custom Held Items
| Held Item | Effect |
|---|---|
| **Espresso Shot** | Single-use (restores after battle): if the holder's Speed is lowered or it would fall asleep, consumes itself to block/cure Sleep and raise **Speed +1**. |
| **Weighted Blanket** | While asleep, holder takes **20% less damage** (Def/SpD boost) and heals an extra **1/16 HP** at the end of each sleeping turn. |
| **Pocket Sundial** | Boosts moves matching the current time of day (**Fire/Electric/Grass** during Morning/Day; **Dark/Ghost/Fairy** during Evening/Night) by **20%**. |
| **Alarm Charm** | Wakes the holder **1 turn earlier** from Sleep and grants **+1 Attack & +1 Sp. Atk** upon waking. |

---

## 3. Audit of All Existing Species (Lore, Alignment & v2 Upgrades)

Every existing v1 species gets a v2 review so its abilities, moves, and Pokédex entry explicitly connect to **Noctara** and **Double Battles**:

### Separate Player-Exclusive Pseudo-Legendary (3 — Not Counted in the 60)
- **Dozecub → Lumbruin → Behemoss** (`Normal` → `Normal/Ground`, 3) — *Kept separate from the Sleep-aligned 20 because only the player obtains it and no trainer uses it.* Keep `Titan's Slumber` & `Landslide Slumber`; add **REM Cycle** & **Weighted Blanket** synergy; Behemoss gets **Mega Behemoss** (`18.0 m / 999.9 kg` already updated in PR #59).

### Existing Sleep-Aligned (11)
1. **Lullarva → Cocoonap → Somnimoth** (`Bug` → `Bug/Psychic`, 3) — *Upgrade:* Add **Lucid Dreamer** as secondary/hidden option on Somnimoth and teach **Lullaby Pulse** + **Drowsy Mist** so Noctara's early Bug isn't just a Butterfree clone.
2. **Capysteam → Onsenbara** (`Fire/Water`, 2) — *Upgrade:* Add **Snooze Button** or **Shared Dream** as an ability option and teach **REM Cycle**; lore ties them to Emberspring's calming hot springs where Long Sleep patients recovered.
3. **Pillowisp → Dreamveil** (`Ghost/Fairy`, 2) — *Upgrade:* Teach **Nightmare Tether**, **Dream Swap**, and **Midnight Toll**; add **Slumber Siphon** or **Shared Dream** as an option.
4. **Snowsy → Hibermouse** (**`Ice/Ground`**, 2) — *Retyped from Ice/Fairy to **Ice/Ground*** (hibernating snow-burrower) to keep it completely distinct from Beau's Ice/Fairy Mewzette/Blankopaws! Keep Comatose + add **Snooze Button** & **REM Cycle**.
5. **Bandwisp → Nocturse** (`Ghost` → `Ghost/Normal`, 2) — *Upgrade:* Add **Shared Dream** as an ability option and teach **Wake-Up Call** + **Midnight Toll**; reinforce Doubles triage-nurse identity alongside **Mega Nocturse**.

### Existing Awake-Aligned (11)
7. **Crowlark → Reveillark** (`Normal/Flying`, 2) — *Upgrade:* Add **Wake Streak** as a primary ability option and teach **Caffeinate** + **Wake-Up Call**! Lore: Dawnwatch train Reveillark as living alarm clocks.
8. **Gleamite → Prismalith** (`Rock/Fairy`, 2) — *Upgrade:* Lore ties Prismalith to Noctara's solar-mirror relays used by the Dawnwatch to keep cities lit at night; teach **Solar Surge** / **Dazzling Gleam** spread support.
9. **Glowmote → Lumivolt** (`Bug/Electric`, 2) — *Upgrade:* Give **Wake Streak** or **Overclocked** and **Caffeinate**; nocturnal lantern-bugs that refuse to dim even in Dream Fog.
10. **Gnomon → Sundialith** (`Rock/Psychic`, 2) — *Upgrade:* Give **Circadian Rhythm** as a signature ability option! Lore: ancient living sundials tied directly to Circadra and the Sundial Key.
11. **Aidling → Blazecross → Turtflare** (`Normal/Fire`, 3 — *Miles's line*) — *Already buffed in PR #60* (`First Responder` cures any status in Singles/Doubles; `Lifeline Flare` gated to <50% HP). Available early (Route 104 / 116); gets **Mega Turtflare**!

### Existing Independent (7)
12. **Pugseal → Brawlrus** (`Fighting/Water`, 2) — *Upgrade:* Teach **Rude Awakening** (priority fighter that punishes sleepers in Doubles) and **Shift Handoff** option. Lore: Noctara harbor dockworkers' partners.
13. **Snitchet → Blackoon** (`Electric/Dark`, 2) — *Upgrade:* Give **Overclocked** or **Shift Handoff** and **Solar Surge**; mischievous grid-tapping raccoons that siphon Dawnwatch power lines.
14. **Cherrihog** (`Flying`, 1 — *Guest*) — *Upgrade:* Add **Wake-Up Call** & Doubles berry/heal synergy with `Orchard Breeze`; gets **Mega Cherrihog**!
15. **Mewzette → Blankopaws** (`Ice/Fairy`, 2 — *Beau's line*) — *Already reworked* (`Freeze Ray` at Lv 15 + `Ice Shatter` on evo, available Route 102 / Petalburg Woods / Route 116). Gets **Mega Blankopaws**!

---

## 4. Proposed 31 New Species (Completing the 60-Species Dex)

### New Sleep-Aligned (+9 → 20 total)
| # | Line (Placeholder Names) | Types | Stages | Role, Ability & Signature Hook |
|---|---|---|---:|---|
| 1 | **Bakuul → Morpheleph** *(Dream-eating tapir)* | Psychic / Dark | 2 | **Bulky Slumber Siphon tank** (redirects sleep moves in Doubles, heals 25%, uses **Lucid Dreamer** / **Dream Swap** / **Nightmare Tether**). Lullaby boss staple. |
| 2 | **Tucktail → Quiltoise** *(Patchwork slumber armadillo/tortoise)* | Ground / Fairy | 2 | **Snooze Button** + **REM Cycle** defensive pivot; curls into a quilted dome that puts attackers to sleep when chipped. |
| 3 | **Hushroom → Sporeveil** *(Lullaby spore lantern mushroom)* | Grass / Poison | 2 | **Shared Dream** / Effect Spore; learns **Drowsy Mist** + **Lullaby Pulse**. Thrives in damp Noctara forests where Long Sleep spores lingered. |
| 4 | **Driftot → Lullajel → Abyssomn** *(Moonlit deep-sea dream jellyfish)* | Water / Psychic | 3 | **Lullaby 3-stage sea-dream line!** Graceful bioluminescent drifters that sing sailors to sleep along Noctara's eastern water routes; **Lucid Dreamer** / **Shared Dream** + **Drowsy Mist** + **Lullaby Pulse**. |

### New Awake-Aligned (+9 → 20 total)
| # | Line (Placeholder Names) | Types | Stages | Role, Ability & Signature Hook |
|---|---|---|---:|---|
| 4 | **Joltick → Roostark → Volteille** *(Espresso-fueled rooster/clockwork bird)* | Electric / Fighting | 3 | **Wake Streak** + **Caffeinate** + **Rude Awakening** sweeper! Starts frail and fast, snowballs Speed every turn it stays awake. Dawnwatch mascot line. |
| 5 | **Cindercoil → Kilnforge** *(24-hour blast-furnace badger)* | Fire / Steel | 2 | **Overclocked** powerhouse! Dawnwatch power-plant furnace keeper; boosts burn/flinch secondary moves +20% with 1/16 recoil. |
| 6 | **Watchlet → Sentinowl** *(Night-watch clockwork owl)* | Steel / Flying | 2 | **Shift Handoff** + Insomnia; Doubles speed-control pivot with Tailwind, **Wake-Up Call**, and Steel spread coverage. |
| 7 | **Solispark → Helioray** *(Sunbeam manta / solar panel ray)* | Water / Electric | 2 | **Circadian Rhythm** + **Solar Surge**; absorbs sunlight on Noctara's eastern sea routes to power coastal beacons. |

### New Independent (+13 → 20 total, including 2 Unique Fossils)
| # | Line (Placeholder Names) | Types | Stages | Role, Ability & Signature Hook |
|---|---|---|---:|---|
| 8 | **Fossil 1 (Dusk Fossil): Noctilith → Umbradon** | Rock / Ghost | 2 | **Noctara Fossil #1** — ancient nocturnal fossil revived at Devon Corp; **Midnight Toll** + **Lucid Dreamer** / Cursed Body. |
| 9 | **Fossil 2 (Dawn Fossil): Heliodon → Solaratops** | Rock / Grass | 2 | **Noctara Fossil #2** — ancient sunlit crest-dinosaur revived at Devon Corp; **Circadian Rhythm** + Solar Blade / Rock Slide Doubles threat. |
| 10 | **Venenid → Ferrachnid** *(Toxic clock-gear spider)* | Poison / Steel | 2 | Toxic-trap Doubles disruptor (Levitate / Corrosion); fills Poison/Steel niche for Noctara's Poison E4 & Steel Gym. |
| 11 | **Wyrmlarva → Wyrmsilk → Dracocoon** *(Silk-winged forest wyrm)* | Bug / Dragon | 3 | Unique early-to-late Bug/Dragon growth line; weak early, evolves into a fast mixed Doubles attacker with Breaking Swipe & Bug Buzz. |
| 12 | **Sandwisp → Duneshade** *(Mirage desert djinn)* | Ground / Psychic | 2 | Route 111 desert specialist; Trick Room / Sand synergy + **Dream Swap** to reflect status in Doubles. |
| 13 | **Glacifang → Cryolyx** *(Permafrost lynx)* | Ice / Dark | 2 | Fast physical Ice/Dark glass cannon; pairs with Blankopaws's **Freeze Ray** or acts as Noctara's Ice E4 threat. |

---

## 5. Separate 5-Stage Type-Shifting Pseudo/Legendary (`Lv 20 / 40 / 60 / 80`)

**Concept: The Formless Seeker** — A rare cosmic/dream-born entity discovered in Noctara (e.g., gifted as a mysterious Lv 5 Egg or found in a hidden shrine after Badge 2) that has no fixed identity and **changes typing at every evolution as it "finds itself"**, culminating at **Lv 80** in the mythic **Dragon / Fairy** apex!

| Stage | Level | Name (Placeholder) | Typing | BST | Identity & Progression |
|---:|---:|---|---|---:|---|
| **1** | Lv 1–19 | **Blankit** | **Normal** | 280 | Curious blank-slate wisp; learns Adaptability / Run Away; copies simple moves. |
| **2** | Lv 20 | **Wondrift** | **Normal / Psychic** | 370 | Awakens its mind; learns Psybeam, **Dream Swap**, Calm Mind. |
| **3** | Lv 40 | **Strivex** | **Psychic / Fighting** | 470 | Tests physical discipline; learns Aura Sphere, **Rude Awakening**, Swords Dance. |
| **4** | Lv 60 | **Aetheron** | **Ghost / Dragon** | 570 | Crosses the boundary between waking and Dream Realm; learns Dragon Pulse, **Midnight Toll**. |
| **5** | Lv 80 | **Eudaimos** *(or **Mythara**)* | **Dragon / Fairy** | **660** | Fully realized mythic apex! Ability: **Equinox Soul** (immune to Sleep & Confusion; Dragon & Fairy moves ignore stat drops / boost 20% in any Terrain). Signature move at Lv 80: **Genesis Chorus** (95 BP Fairy/Dragon-adaptive spread move in Doubles!). |

*Engine note:* `pokeemerald-expansion` supports 5-stage evolution chains natively, and Eviolite works cleanly on stages 1–4.

---

## 6. Mega Evolution Roster (v2)

**Rule:** Standard Mega Evolutions remain available, **and every Pokémon with a Mega Evolution in the game must be obtainable in-game** (wild encounter, in-game trade, gift event, or Dream Realm) along with its Mega Stone (found via exploration, Boss rewards, or the Frontier/Department Store shop).

### Mega Evolution coverage (framework pass)
- **Mega Ring:** Wally's house after Badge 5, with one of Gardevoirite / Manectite / Sharpedonite / Cameruptite.
- **Stones:** Lilycove Dept. Store rooftop dealer (¥10,000), plus item balls on Routes 111, 119, 121 and 123.
- **Added lines:** the rooftop breeder sells eggs of Bulbasaur, Charmander, Squirtle, Treecko, Torchic,
  Mudkip, Weedle, Gastly, Onix, Scyther, Snover, Larvitar, Dratini, Gible and Riolu.
- **Still unobtainable (Wave 3):**
  Aerodactyl, Audino, Barbaracle,
  Baxcalibur, Chandelure, Chesnaught, Clefable, Crabominable, Darkrai, Delphox, Diancie, Dragalge, Drampa,
  Eelektross, Emboar, Excadrill, Falinks, Floette (Eternal), Glimmora, Golisopod, Golurk, Greninja, Hawlucha,
  Heatran, Kangaskhan, Lopunny, Magearna, Malamar, Medicham, Meowstic, Mewtwo, Pidgeot, Pyroar, Scolipede,
  Scovillain, Scrafty, Slowbro, Staraptor, Tatsugiri, Victreebel, Zeraora, Zygarde. Rayquaza is replaced by
  Circadra.

### Custom Dreamwake Mega Evolutions
**Built (starters, pseudo, guests, Awake faction):** stones on the Lilycove rooftop; your starter's stone
also comes with the Mega Ring. Abilities used: Magic Bounce, Sharpness, Filter, Titan's Slumber, First
Responder, Snow Warning, Gale Wings, Wake Streak, Sheer Force, Circadian Rhythm (the extra twists in the
table below are not built). The Sleep faction Megas are still to do.

| Category | Mega Pokémon | Mega Typing / Role & Ability Idea |
|---|---|---|
| **Starters (3)** | **Mega Kyuurion** | Fairy / Fire — Magic Bounce or Drought-lite Foxfire booster (+SpA, +Spe) |
| | **Mega Bushidoak** | Fighting / Grass — Sharpness (+Atk, +Spe; Iai Slash becomes terrifying) |
| | **Mega Dreadnaut** | Steel / Water — Filter / Analytic (+Def, +SpD, +Atk; immovable fortress) |
| **Pseudo (1)** | **Mega Behemoss** | Normal / Ground — **Living Mountain** (Titan's Slumber + Sand/Grassy bulk; +HP-feel via huge Def/SpD/Atk) |
| **Guests (3)** | **Mega Turtflare** *(Miles)* | Normal / Fire — **Super Responder** (First Responder + 30% damage reduction to ally on entry) |
| | **Mega Blankopaws** *(Beau)* | Ice / Fairy — **Permafrost Cloak** (Snow Warning / boosts Ice Shatter & Freeze Ray accuracy!) |
| | **Mega Cherrihog** | Flying / Fairy — **Harvest Gust** (sets Tailwind on Mega Evolution for 3 turns!) |
| **Sleep Faction (3)** *(Lullaby bosses)* | **Mega Nocturse** | Ghost / Normal — **Lantern Sanctuary** (Shared Dream + Regenerator bulk; Matron Lethe's ace!) |
| | **Mega Morpheleph** | Psychic / Dark — **Slumber Siphon** upgraded (+Def/SpD; Brother Hush's ace!) |
| | **Mega Somnimoth** | Bug / Psychic — **Lucid Dreamer** at 100% power + high SpA (Sister Morpha's ace!) |
| **Awake Faction (3)** *(Dawnwatch bosses)* | **Mega Volteille** | Electric / Fighting — **Wake Streak** + huge Atk/Spe (Director Dawson's ace!) |
| | **Mega Kilnforge** | Fire / Steel — **Overclocked** with no recoil (Foreman Bram's ace!) |
| | **Mega Sundialith** | Rock / Psychic — **Circadian Rhythm** (both Atk & SpA boosted!; Analyst Lux's ace!) |
| **Gym & E4 Aces** | 1 Mega per Noctara Gym Leader (Mid-to-Late Gyms / Rematches) & every Elite Four + Champion | Mix of the custom Dreamwake Megas above + iconic obtainable standard Megas (e.g., Mega Scizor/Heracross, Mega Absol/Houndoom, Mega Metagross/Aggron, Mega Garchomp/Steelix, Mega Gardevoir/Mawile, Mega Sceptile/Venusaur, Mega Gengar/Banette, Mega Salamence/Altaria, Mega Beedrill, Mega Glalie/Abomasnow, Mega Alakazam, Mega Lucario). |

---

## 7. Open Questions on the Pokédex Plan
- **Placeholder Names:** Any names you want to change or invent right away (especially for the 5-stage Dragon/Fairy line, the 2 Fossils, and the new 3-stage `Driftot → Lullajel → Abyssomn` Sleep line)?
- **Art Pipeline:** Remember `CLAUDE.md` — Gemini/Antigravity can generate sprite sheets into `art-inbox/` in batches (e.g., 1–2 lines or 3 Megas per sheet) and agents can cut them in with `tools/art/`.
