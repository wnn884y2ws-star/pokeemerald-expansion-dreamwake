# Pokémon Dreamwake: starters, pseudo and legendaries

_Snapshot copied from the project's design docs on 2026-12-20. See docs/design/README.md._

## Overview

The game is called Pokémon Dreamwake. The starters carry the **Myth & Forge** theme: Fairy is myth, Steel is forge, and Fighting is the discipline between them. The legendary story is its own conflict, **Dream vs Waking**. Two factions fight over whether the region should sleep forever or never sleep again, and a third legendary brings back the day-night cycle. Together they take the places of Team Magma, Team Aqua, Groudon, Kyogre and Rayquaza, so Emerald’s story structure still works.

All names below are placeholders that fit Gen 3’s 10-character name limit.

## Starter trio

Each starter is pure Fairy, Fighting or Steel at stage 1 and picks up its secondary type at stage 2. That gives a clean triangle at every stage: Fairy beats Fighting, Fighting beats Steel, Steel beats Fairy, and once the secondaries arrive Fire beats Grass, Grass beats Water, Water beats Fire, so the triangle still holds. Fairy/Fire has never been an official type combo, which makes the fox line feel new.

| Line (stage 1 → 2 → 3) | Types | Evolves | Role | Final stats (HP/Atk/Def/SpA/SpD/Spe, total) | Signature idea |
| --- | --- | --- | --- | --- | --- |
| Embrit → Faexen → Kyuurion (fox) | Fairy → Fairy/Fire | Lv 16, Lv 36 | Fast special attacker | 75/65/65/115/95/115, 530 | **Foxfire Veil**: Fire special, 80 power, 30% chance to burn and lowers target’s accuracy |
| Twiggit → Bokkenbark → Bushidoak (sapling samurai) | Fighting → Fighting/Grass | Lv 16, Lv 36 | Physical attacker | 80/120/90/60/70/110, 530 | **Iai Slash**: Grass physical, 75 power, +1 priority on the first turn out, high crit |
| Rivetter → Torquotter → Dreadnaut (otter) | Steel → Steel/Water | Lv 16, Lv 36 | Bulky tank | 95/100/120/85/90/40, 530 | **Rivet Cannon**: Steel physical, 90 power, hits twice if the user is below half HP |

**Abilities:** Each starter line has its own custom primary ability so its stage-1 typing isn’t spoiled, plus a distinct hidden ability for the rescued starters:

- **Embrit line:** **Wisp Veil** (the first attack that hits the user after switching in deals 33% less damage) / Hidden: **Magic Guard** (mythic illusion).
- **Twiggit line:** **First Stance** (boosts the user’s attacks by 30% on its first turn after switching in) / Hidden: **Sharpness** (blade moves).
- **Rivetter line:** **Ironclad** (raises Defense by 1 stage when an attack drops the user below half HP, like Berserk for Defense, supporting Rivet Cannon’s <50% HP double-hit threshold) / Hidden: **Analytic** (boosts attacks by 30% when moving last).

Weak points to know: Bushidoak takes 4x from Flying, Kyuurion is weak to Water, Ground, Rock and Poison, and Dreadnaut is weak only to Fighting, Electric and Ground.

### Getting the other two starters

You get all three starters in every playthrough. The two you don’t pick are stolen by the factions, and you win them back during the story.

**The setup.** Professor Birch keeps a research incubator with a spare egg of each starter line. On your first night, the Lullaby and the Dawnwatch raid the lab and each take one of the eggs you didn’t choose. Your rival still picks the starter strong against yours, as in Emerald. Grunts hatch and raise the stolen Pokémon, and when you beat that grunt, the Pokémon refuses to go back and comes with you.

| Event | When | Where (Emerald equivalent) | Who has it | What you get |
| --- | --- | --- | --- | --- |
| Rescue 1 | Between badges 2 and 3 | Slateport Oceanic Museum raid | A Lullaby grunt | The Lullaby’s starter as a level 18 stage 2 |
| Rescue 2 | After badge 5, before Fortree | Sleep Research Institute raid (Weather Institute), now carried out by the Dawnwatch | A Dawnwatch grunt | The Dawnwatch’s starter as a level 30 stage 2 |

**Which faction takes which egg.** The Lullaby take the more mythic of the two, and the Dawnwatch take the more forge-like one.

| You pick | Lullaby steal (rescue 1) | Dawnwatch steal (rescue 2) |
| --- | --- | --- |
| Fox (Embrit) | Samurai (Twiggit) | Otter (Rivetter) |
| Samurai (Twiggit) | Fox (Embrit) | Otter (Rivetter) |
| Otter (Rivetter) | Fox (Embrit) | Samurai (Twiggit) |

**Reward for rescuing them.** Each rescued starter comes with its hidden ability (Magic Guard, Sharpness or Analytic), so it plays differently from the one you picked. It’s at the level curve, so you can add it to your team right away.

## Pseudo legendary: the sleeping mountain

A moss-covered bear that sleeps so long the land grows over it, until it wakes as a walking hillside. It keeps Snorlax’s huge HP and slow, heavy feel, and the Ground typing explains the moss and stone in the sketches.

| Stage | Name | Types | Evolves | Concept |
| --- | --- | --- | --- | --- |
| 1 | Dozecub | Normal | Lv 38 | Curled up asleep on a leaf pillow, moss starting to grow on it |
| 2 | Lumbruin | Normal/Ground | Lv 55 | Upright, sleepy-eyed bear with a sod collar and a sprout on its head |
| 3 | Behemoss | Normal/Ground | final | Horned, stone-plated kaiju bear; ferns and boulders on its back |

**Behemoss stats:** 150 HP / 125 Atk / 110 Def / 55 SpA / 100 SpD / 60 Spe, total 600 (the standard pseudo total).

**Abilities:** the line goes from frustratingly sleepy, to groggy, to master of sleep. **Heavy Eyelids** on Dozecub (grows drowsy on entering battle and falls asleep at the end of the next turn, like Yawn; anything that stops or cures Yawn counters it); **Groggy** on Lumbruin (for its first turn Attack and Speed are halved and sleep moves can’t miss it); **Titan’s Slumber** on Behemoss (while asleep, takes 30% less damage from attacks; when it wakes up, raises Attack by 1 stage — no passive sleep heal). Hidden ability on the line: **Earth Eater** (heals from Ground moves).

**Signature move, Landslide Slumber:** Ground physical, 85 power. If the user is asleep it can still use it, and it heals the user by half the damage dealt. That makes the Rest plus Sleep Talk playstyle from Snorlax its identity.

**Typing:** immune to Ghost and Electric; weak to Water, Grass, Ice and Fighting.

**How you find it:** a Dozecub has been napping across Route 120, east of Fortree City, for as long as anyone remembers. Locals gave up on getting through ever since Dozecub decided that was his spot, so Fortree folk take the long way round by boat. Over the years he has become a kind of local deity: people leave berries and flowers at his feet, kids are told not to wake him, and the Lullaby call him a saint. He replaces the Kecleon roadblock after the sixth badge. Steven gives you the Dawn Chime key item, you wake him, and he’s a catchable level 28 Dozecub that opens the road to Lilycove.

## Legendary trio: Dream vs Waking

Two rival legendaries fight over sleep itself, and a new third legendary settles it. The two rivals counter each other evenly: Vigilion’s Electric moves hit Somnyx for double damage, Somnyx’s Water moves hit Vigilion for double damage, and each resists the other’s secondary type. Somnyx changed from Psychic/Fairy to Water/Fairy to make that work, and it still fits a whale.

|  | The Lullaby | The Dawnwatch | Mediator |
| --- | --- | --- | --- |
| Belief | Suffering ends if everyone sleeps forever and lives in dreams | Sleep is wasted life; a region that never rests never falls behind | The day-night cycle keeps both halves of life in balance |
| Origin | Began as a hospice order caring for victims of a sleeping sickness | Began as the region’s power company, with round-the-clock shift culture | Sealed at the top of the Sundial Spire, an old observatory tower |
| Legendary | **Somnyx**, Water/Fairy: a dream whale that swims through a sea of clouds, with stars in its skin | **Vigilion**, Electric/Fire: a lion with sunrise eyes and a mane like a solar flare | **Circadra**, Dragon/Normal: a serpent coiled into a ring, one half sunlit and one half moonlit |
| Stats (HP/Atk/Def/SpA/SpD/Spe, total) | 110/80/100/140/120/120, 670 | 95/140/90/120/85/140, 670 | 105/150/90/150/90/95, 680 |
| Field ability | **Dream Fog**: on entry, makes every opponent drowsy (they fall asleep next turn), and sleeping Pokémon heal 1/16 HP each turn | **Dawnbreak**: sets Electric Terrain on entry (so grounded Pokémon can’t fall asleep) and boosts Vigilion’s Attack by 30% while Electric Terrain is active | **Cycle Lock**: cancels Dream Fog and every terrain while it’s on the field |
| Signature move | **Lullaby Tide**: Water special, 95 power, 20% chance to put the target to sleep | **Reveille**: Electric physical, 100 power, wakes every sleeping Pokémon and has a 30% chance to burn the target | **Twilight Coil**: Dragon physical, 120 power, clears all terrains and field effects |
| Grunt teams | Spoink, Jigglypuff, Ralts, Shuppet, Chimecho, Lotad | Electrike, Magnemite, Numel, Slugma, Plusle, Minun | none |
| Replaces | Team Aqua and Kyogre | Team Magma and Groudon | Rayquaza |

The two field abilities clash naturally. Electric Terrain blocks sleep, so Vigilion arriving shuts down Somnyx’s Dream Fog, and Somnyx arriving overwrites the terrain.

**Story beats**

- **Behemoss is at the heart of the conflict.** The Lullaby worship the sleeping Dozecub as a saint and proof that eternal sleep is possible. The Dawnwatch want to wake it to prove that even the oldest sleeper can be roused.
- **Both legendaries wake.** Somnyx sinks the coast into an endless twilight where towns fall asleep on their feet. Vigilion locks the inland in permanent daylight where nobody can rest. The overworld palette can show this by tinting areas dark blue or bleached gold.
- **Circadra tests you.** The player climbs the Sundial Spire and battles Circadra in its fused Equinox Form, which can’t be caught. Winning earns its trust, and it coils around the two rivals and restores night and day.
- **Each faction has a point.** The Lullaby’s founder lost family to the sleeping sickness, and the Dawnwatch’s leader built the power grid that keeps hospitals running. Neither is evil at the start; each goes too far.
- **Your starter changes the dialogue.** The Fairy fox’s dreamy, mythic side draws the Lullaby, and the Steel otter’s forge side draws the Dawnwatch. The Fighting samurai is trusted by neither.

### Catching the legendaries

The player chooses which rival legendary to catch before the Elite Four, and that choice shapes the rest of the story until Circadra restores balance.

**The choice.** During the Sootopolis crisis, Somnyx and Vigilion are locked in battle inside the Dreaming Hollow (Cave of Origin). The player picks one to battle and catch at level 55. The other breaks away, and its power spreads across Hoenn unchecked.

|  | You catch Somnyx | You catch Vigilion |
| --- | --- | --- |
| What runs wild | Vigilion: endless daylight over Hoenn | Somnyx: endless twilight over Hoenn |
| Overworld | Bleached-gold palette; NPCs are exhausted and can’t sleep | Dark-blue palette; some NPCs doze off mid-sentence and towns go quiet |
| Wild battles | Electric Terrain on every battle, so nothing can fall asleep | Dream Fog on every battle, so your Pokémon may get drowsy |
| Faction that turns desperate | The Dawnwatch hold the Sundial Spire and you fight through them | The Lullaby hold the Sundial Spire and you fight through them |
| Faction that helps you | The Lullaby’s leader joins you for a tag battle on the Spire | The Dawnwatch’s leader joins you for a tag battle on the Spire |
| Circadra story battle | Circadra calms Vigilion, which retreats to the Dawnwatch Vault (Magma Hideout) | Circadra calms Somnyx, which retreats to the Seafloor Cavern |
| After the Elite Four | Catch Vigilion at level 70 in the Dawnwatch Vault | Catch Somnyx at level 70 in the Seafloor Cavern |

Circadra’s Equinox Form is battled at level 50 before the Elite Four and can never be caught; the story battle uses a no-catching battle flag. After the Elite Four its Day or Night Form waits at the Sundial Spire summit (Sky Pillar) at level 70. A single story flag set at the choice drives every branch above.

## Story key items

Six new items carry the story: two relics that call the legendaries, a key to the Sundial Spire and the shards it is made from, a Devon lens for exploring and a gift from Wally’s family. Bag icons are 24×24 pixels with up to 15 colours plus a transparent background, the same as every Emerald item icon.

| Item | Replaces | Story role | What it does in game | Bag icon (24×24) |
| --- | --- | --- | --- | --- |
| **Dream Pearl** | Blue Orb | Kept at the Mt. Pyre summit. Brother Hush steals it for the Lullaby, and Lethe uses it at the Seafloor Cavern to wake Somnyx. If you catch Somnyx at the Dreaming Hollow, the old couple of Mt. Pyre give it to you as thanks. | Key item in the story. Held by Somnyx, it boosts Water and Fairy moves by 20% (like the Lustrous Orb). Other Pokémon get nothing from holding it. | A pale lavender pearl, slightly pear-shaped, with a swirl of misty blue inside, a crescent-moon highlight on the upper left and one tiny white star glint. |
| **Dawn Ember** | Red Orb | Kept at the Mt. Pyre summit beside the pearl. The Dawnwatch take it, and Dawson feeds it into the Daybreak Engine in the Dawnwatch Vault to wake Vigilion. If you catch Vigilion, the old couple give it to you. | Key item in the story. Held by Vigilion, it boosts Electric and Fire moves by 20%. | A glowing coal shaped like a teardrop, deep orange at the edges and pale gold in the middle, with a thin rising-sun line across it and two small yellow sparks above. |
| **Gnomon Shard** (×3) | none | Pieces of carved sandstone that wild Gnomon shed in the Route 111 desert. One is in the Desert Ruins and two lie in the sand, so you need the Go-Goggles. | Key item that counts up to 3. Each shard shows a carved line of the Circadra legend when you read it. | A small wedge of sandstone with worn carvings and one glowing gold line along its edge. |
| **Sundial Key** | none (Sky Pillar opening) | Professor Cozmo in Fallarbor studies the sundial legend. Bring him all three Gnomon Shards and he fits them into a key. After the legendary choice, Wallace tells you the Sundial Spire is sealed and only the key opens it. | Key item. The Spire door checks for it. The shards leave your bag when you get it. | A sandstone key whose bow is a small round sundial with a triangular pointer and hour notches, a gold glint on the pointer, and a short stone shaft with two teeth. |
| **Lucid Lens** | none | A Devon prototype that sees the dreams left behind by the Long Sleep. Mr. Stone gives it to you after you bring back the stolen sound emitter, since Devon built both. Dr. Sorrel later asks you to bring her what it finds. | Registered key item (use it with SELECT). Like the Itemfinder, it points to hidden “dream echoes” nearby. There are 20 echoes across Hoenn. Each one gives a line of a Long Sleep patient’s dream and a hidden item. Finding all 20 earns a reward from Dr. Sorrel. | A brass monocle on a short handle, with violet-tinted glass, a faint white spiral inside the glass and a tiny blue Devon plate on the rim. |
| **Waking Bell** | none | After badge 5, Wally’s parents explain his illness is a mild case of the Long Sleep and that this bell woke him each morning. They give it to you so it can help someone else. | Held item. When the holder falls asleep, the bell rings and wakes it at once. It works once per battle and comes back after battle, like other used-up held items in this version. | A small brass handbell with a wooden handle, a green ribbon tied in a bow around the handle (Wally’s colour), a sun engraved on the bell and two short ring lines beside it. |

The Dawn Chime that wakes Dozecub on Route 120 stays a separate item.

## Circadra’s Equinox, Day and Night forms

Circadra has three forms. Its original Equinox Form holds sleep and waking fused in balance, and it is the form you battle at the Sundial Spire before the Elite Four: the peak of the story between the Lullaby and the Dawnwatch. It can’t be caught. Winning restores the cycle, and from then on Circadra splits into a Day Form and a Night Form that switch by the game’s real-time clock, the same way Shaymin changes form in this version. Those are the forms you catch after the Elite Four.

All three stay Dragon/Normal with Cycle Lock. The Day and Night forms total 680; the Equinox Form is stronger at 720 because it is never owned by the player.

**Equinox Form.** Stats 120/135/115/135/115/100 (720), strong on both sides like the two halves together. Twilight Coil uses whichever of Attack or Special Attack is higher, so it threatens both kinds of wall. Look: coiled into a perfect ring, head meeting its tail, one half warm gold with a sun-disc crest and short ray fins, the other half deep indigo with star dots, a crescent-moon crest and long ribbon fins. One amber eye and one pale blue eye. A thin white line where the halves meet glows like the horizon at dawn. No shiny form, since it can’t be caught.

|  | Day Form | Night Form |
| --- | --- | --- |
| When | Morning, day and evening (6:00 to 19:59 on the in-game clock) | Night (20:00 to 5:59) |
| Stats (HP/Atk/Def/SpA/SpD/Spe, total) | 105/165/95/120/85/110, 680 | 105/120/85/165/95/110, 680 |
| Role | Physical attacker | Special attacker |
| Twilight Coil | Hits as a physical move | Hits as a special move, because it uses whichever of Attack or Special Attack is higher (like Photon Geyser) |
| Look | Uncoiled and rising, head held high. Scales are warm gold fading to cream on the belly, with a burnt-orange stripe down the back. A round sun-disc crest glows behind its head like a halo, and its fins are short and spiky like sun rays. Eyes are amber. | Coiled low into a tight ring, head resting on its tail. Scales are deep indigo fading to silver on the belly, with small white star dots along the back. A thin crescent-moon crest curves over its head, and its fins are long and trail like ribbons. Eyes are pale blue. |
| Shiny | Rose gold with a white crest | Teal with a gold crest |

The Equinox Form is the one you battle at the Sundial Spire before the Elite Four. After the Elite Four, whichever of Day or Night matches the clock is the one waiting at the summit, and once caught it keeps switching in your party as the clock changes. The current half-sun, half-moon ring sprite is a rough stand-in for the Equinox Form and for both other forms until the new art is in.

**Sprites needed:** Day and Night: front and back (64×64), a shiny palette and a party icon (32×32, two frames) for each. Equinox: a front sprite only (64×64), plus a larger overworld sprite for the Spire summit. It needs no back sprite, icon or shiny because you never own it.

## The ghost nurse of the Long Sleep ward

Bandwisp and Nocturse are a ghost line made from the dreams of Long Sleep patients, who all dream of the same nurse checking on them at night. Finding it is a short side quest that shows the Long Sleep up close before the climax.

**The side quest.** After you rescue your second starter at the Sleep Research Institute (after badge 5), Dr. Sorrel shows you the Long Sleep ward on the second floor. The patients there have slept for ten years, and every chart notes the same dream: a nurse with a lantern who tucks them in. Come back at night with the Lucid Lens and three dream echoes show up beside the beds. Read all three and Bandwisp drifts out of the last patient’s dream. You battle it at level 30 and can catch it. If it faints, it comes back after you leave and return at night. After the quest, wild Bandwisp also appear rarely (5%) in Route 119’s tall grass at night.

**Evolution.** Bandwisp evolves into Nocturse when it levels up at night with high friendship, because it has learned to care for its trainer.

|  | Bandwisp | Nocturse |
| --- | --- | --- |
| Type | Ghost | Ghost/Normal |
| Stats (HP/Atk/Def/SpA/SpD/Spe, total) | 60/35/50/50/65/40, 300 | 100/55/80/85/115/60, 495 |
| Abilities (hidden last) | Healer / Insomnia / Regenerator | Healer / Insomnia / Regenerator |
| Evolves | Level up at night with high friendship | final |
| Level-up moves | 1 Astonish, 1 Growl, 4 Disarming Voice, 8 Yawn, 12 Night Shade, 16 Life Dew, 20 Hex, 24 Wish, 28 Heal Bell, 32 Shadow Ball, 36 Heal Pulse | Evo: Hyper Voice, 1 Astonish, 1 Growl, 1 Disarming Voice, 1 Yawn, 12 Night Shade, 16 Life Dew, 20 Hex, 24 Wish, 28 Heal Bell, 32 Shadow Ball, 36 Heal Pulse, 42 Calm Mind, 48 Healing Wish, 54 Lunar Blessing |
| Catch rate | 120 | 45 |
| Look | A floating roll of white bandage, about the size of a teacup, slowly unwinding into a wispy tail. Two big, sleepy pale-blue eyes peek out from a gap in the wraps. On top sits a tiny nurse cap with a pale blue crescent moon on it. A small blue flame flickers inside the roll, glowing through the gaps. | A tall, slender ghost nurse in a pale lavender dress that fades into mist below the waist. Its face is a soft white veil with two closed, smiling eyes. A nurse cap with a blue crescent moon sits on its head. Long bandage ribbons hang from its shoulders like sleeves and end in hands. It holds an old candle lantern with a blue flame, and the light falls in star shapes. |
| Shiny | Cream bandage, gold flame | Mint dress, gold lantern flame |

Ghost/Normal makes Nocturse immune to Normal, Fighting and Ghost moves, and weak only to Dark. It is a support Pokémon that heals its team and wears foes down, the opposite of the Lullaby’s sleep-forever approach.

**Sprites needed:** front and back for both (64×64), a shiny palette for each, and a party icon for each (32×32, two frames).

## The Dream Realm

The Dream Realm is six short, optional dream versions of real Hoenn places, opened with the Lucid Lens at night. Each dream takes 5 to 10 minutes, has its own wild Pokémon, holds a few dream echoes, and ends with a small story scene about someone caught in the Long Sleep. Everything in this section is a proposal waiting for your OK; points that are pure guesses are marked \[Guess\].

**Recommendation: mostly dream-only Pokémon, plus five Dream forms.** Dream-only Pokémon (Bandwisp, Munna, Snorlax and others) give each dream a reason to visit. A small set of Dream forms makes the Realm feel like its own place, the way Alolan forms make Alola feel different. Dream forms are cheap here: each one reuses the normal sprite with a new colour palette and a new typing, so they need no new drawings. More than five would start to crowd out the new Pokémon you already designed.

The fork already supports what this needs: species forms (like Alolan Rattata), time-of-day checks in scripts, time-of-day wild tables (turned off right now), night tinting (on), fog weather, and new maps that reuse an existing layout.

### Entering and leaving

You enter a dream by using the Lucid Lens at night while standing on a dream rift. The Lens already works like the Itemfinder, so it also points you toward a rift when one is close.

1. **Find the rift.** Each dream location has one rift: an invisible spot near something tied to the dreamer, such as a bed, a grave or Dozecub’s shrine. The first rift, in Petalburg Woods, is shown to you by Mr. Stone’s assistant when you get the Lens.
2. **Use the Lens at night.** Between evening and morning, the screen ripples and you warp into the dream. By day the Lens says “Only daylight here” and still points to echoes as normal.
3. **Leave.** Walk back to the dream’s exit, or use the Lens again anywhere inside to “wake up” back at the rift.
4. **Blacking out.** You wake up at the rift instead of a Pokémon Center, with your team at 1 HP. \[Guess\]

The game’s clock keeps running inside a dream. If morning comes while you’re inside, nothing changes until you leave. \[Guess\]

### The six dreams

Each dream opens at a point in the story and stays open for good, so nothing can be missed. Levels follow the wild levels around it.

| Dream | Real place it copies | Opens | Wild levels | Whose dream it is |
| --- | --- | --- | --- | --- |
| **Whispering Woods** | Petalburg Woods | After you get the Lucid Lens (after badge 1) | 12–16 | A girl who fell asleep picking berries ten years ago. The tutorial dream. \[Guess\] |
| **The First Sundial** | Desert Ruins (Route 111) | After the Go-Goggles (badge 4) | 30–34 | An ancient sleeper. The dream shows Circadra being sealed in the Sundial Spire. |
| **The Lantern Ward** | Sleep Research Institute, 2F | After the second starter rescue (badge 5) | 32–36 | The ten-year ward patients. Home of the Bandwisp side quest. |
| **The Saint’s Dream** | Route 120, Dozecub’s shrine | After badge 6, before or after you wake Dozecub | 36–40 | Dozecub’s own dream, which lingers in the moss even after it wakes. \[Guess\] |
| **Fields of Rest** | Mt. Pyre summit | After the Dream Pearl and Dawn Ember are stolen | 42–46 | The departed of Mt. Pyre and the families who still visit them. |
| **The Matron’s Daughter** | Lullaby Sanctuary, now Lethe’s sleep clinic | Postgame, after Circadra | 62–66 | Lethe’s daughter. The finale of waking the sleepers. |

### Rules inside a dream

Dreams look like the real place but feel wrong, mostly through colour and small changes rather than new art.

- **Look.** A dream palette (violet and teal, like the Lens glass) on the same tiles, fog weather, and a few paths moved or blocked so the map isn’t a straight copy.
- **Always night.** Night tinting stays on inside, whatever the clock says.
- **No shortcuts.** No Fly, Dig, Teleport or Escape Rope; the Lens is your way out.
- **Dream echoes.** Two or three of the 20 dream echoes sit in each dream, so the Lens quest and the Realm feed each other.
- **Dream trainers.** Each dream has two or three “dreamers”: hazy versions of people from the real place, using Pokémon from that dream.
- **Dream Haze in battle.** Every battle in a dream starts with Psychic Terrain. This needs a small code change, so it is the first thing to cut if it causes trouble. \[Guess\]
- **No Pokémon Center.** A sleeping Chimecho at each entrance heals your team once per visit. \[Guess\]

### Encounters

Each dream mixes three kinds of wild Pokémon: new Dreamwake Pokémon that fit the dream, a few Pokémon from other regions that only appear in dreams, and one Dream form line.

| Dream | Dream-only Pokémon | Dreamwake Pokémon, more common here | Dream form |
| --- | --- | --- | --- |
| Whispering Woods | Munna (5%) | Lullarva, Cocoonap, Somnimoth | Dream Slakoth |
| The First Sundial | Sigilyph (10%) | Gnomon | Dream Baltoy |
| The Lantern Ward | Bandwisp (static Lv 30, then 10% wild), Drowzee | Pillowisp | Dream Whismur |
| The Saint’s Dream | Munchlax (10%) | Dozecub (5%), Snowsy | Dream Munchlax (10%), Dream Snorlax (5%) |
| Fields of Rest | Musharna (5%) | Pillowisp, Dreamveil | Dream Chingling, Dream Chimecho |
| The Matron’s Daughter | Hypno, Musharna, Snorlax | Dreamveil, Somnimoth | All five Dream lines at full evolution |

The Lantern Ward moves the Bandwisp battle into the dream: you still read the three echoes in the real ward, then the last one opens the rift. The 5% wild Bandwisp on Route 119 at night stays. \[Guess\]

**Dream forms.** Each keeps the normal form’s stats and sprite, with a dream palette, a new typing and a few new moves. They stay in their Dream form after you leave the Realm, like Alolan forms. \[Guess\]

| Dream form line | Normal typing | Dream typing | Concept | Signature touch |
| --- | --- | --- | --- | --- |
| Dream Slakoth → Dream Vigoroth → Dream Slaking | Normal | Normal/Psychic | Dreams of finally having energy, so it moves in its sleep | Learns Sleep Talk and Zen Headbutt early |
| Dream Whismur → Dream Loudred → Dream Exploud | Normal | Fairy | A voice that only whispers lullabies | Learns Sing at level 1 and Disarming Voice early |
| Dream Baltoy → Dream Claydol | Ground/Psychic | Ghost/Psychic | Clay dolls buried with ancient sleepers to guard their dreams | Keeps Levitate; learns Hex and Future Sight |
| Dream Chingling → Dream Chimecho | Psychic | Psychic/Fairy | A wind chime that rings sleepers safely to rest | Learns Sing and Moonblast; evolves with friendship at night, as Chingling already does |
| Dream Munchlax → Dream Snorlax | Normal | Normal/Fairy | A sleeping giant whose fluffy belly is a cloud other Pokémon nap on. It wandered into Dozecub’s dream long ago and never left | Ability Comatose: it always counts as asleep, so it can’t get other status problems and can use Snore and Sleep Talk every turn. Learns Moonblast and Body Slam |

Eggs hatch the Dream form if the mother is one, as with regional forms. \[Guess\]

### Rewards

Each dream pays out in three ways: what you catch, what you find, and a story scene at the end.

| Dream | End-of-dream gift \[Guess\] |
| --- | --- |
| Whispering Woods | TM Dream Eater |
| The First Sundial | A Gnomon Shard (one of the three for the Sundial Key) |
| The Lantern Ward | Bandwisp, plus a Soothe Bell from the dream nurse |
| The Saint’s Dream | Leftovers, Snorlax’s favourite |
| Fields of Rest | TM Hypnosis and a Spell Tag |
| The Matron’s Daughter | Lethe’s thanks and a Shiny Charm |

The dream echoes inside each dream count toward the 20 echoes and Dr. Sorrel’s reward, which already exists in the Lucid Lens design.

### Story tie to the Long Sleep

The Dream Realm is where the Long Sleep’s patients have been all along. Their minds drifted into the dream side of Hoenn when the day-night cycle broke, and the Lucid Lens lets you visit them.

- **What you learn.** Each dream adds one piece: a patient who wants to wake (Woods), how Circadra was sealed (Sundial), who cares for the sleepers (Ward), why Dozecub sleeps (Saint’s Dream), and that some dreamers would rather stay with lost family (Fields of Rest). That last one is why the Lullaby’s promise is tempting.
- **Both factions see it differently.** Lullaby acolytes appear in two dreams as dreamers who chose to stay. Dawnwatch linemen appear once, trying to measure the dream with instruments that keep breaking. \[Guess\]
- **Dozecub’s dream.** It shows Dozecub curled around a small sundial, keeping time in its sleep. That’s why Hoenn’s people feel it is holy, and why waking it matters. \[Guess\]
- **The payoff.** Once Circadra restores the cycle, the dreamers can find their way out. The Matron’s Daughter is the last dream: you guide Lethe’s daughter to the exit, and she wakes in the real clinic with Lethe beside her. This is the finale of the “waking the sleepers” postgame idea, so the two can be built together.

### Art needed

The Dream Realm can be built and played with no new drawings. Everything below the first table is optional polish.

| Works now, no new art | How |
| --- | --- |
| Dream maps | Copies of the real maps’ layouts with a recoloured palette, fog weather and night tint |
| Dream forms | The normal sprites with a new palette, which is a list of 16 colours, not a drawing |
| Dream-only Pokémon | Munna, Musharna, Snorlax, Munchlax, Drowzee, Hypno, Sigilyph and Chingling already have sprites in the base game |
| Bandwisp | You already supplied its sprites |
| Dreamers and the rift | Existing trainer sprites in fog; the rift uses the existing sparkle effect |

**Optional art, later:** a sprite for Lethe’s daughter, a few dream-only tiles (floating stairs, clock faces, pillows) to make each dream look less like a copy, and hand-tuned Dream form colours if the automatic palettes look off.

### Build plan

The build goes in seven steps, each its own pull request, so you can play-test after each one. Step 3 gives you one complete, playable dream.

1. **Night-only wild Pokémon (small).** Turn on the fork’s time-of-day wild tables, then make Snitchet, Glowmote and Bandwisp appear only at night, as the outline already says. This also starts the “day and night Hoenn” idea.
2. **Lucid Lens rifts (medium).** Give the Lens its own use: at night on a rift it warps you into the dream; inside a dream it wakes you up; anywhere else it keeps working like the Itemfinder for echoes.
3. **Whispering Woods, end to end (medium).** The first dream map, dream palette, fog, wild table, two dreamers, two echoes, the Chimecho healer, the end scene and its gift. This becomes the template for the rest.
4. **Dream forms (medium).** The five Dream form lines: about twelve species entries, palettes, learnsets and tests.
5. **The other four story dreams (large).** The First Sundial, The Lantern Ward (with the Bandwisp battle moved inside), The Saint’s Dream and Fields of Rest.
6. **Dream Haze (small, optional).** Psychic Terrain at the start of dream battles.
7. **The Matron’s Daughter (medium).** Built together with the “waking the sleepers” postgame, since it is that quest’s finale.

### Dream Realm guesses to confirm

- [x] Five Dream forms (Slakoth, Whismur, Baltoy, Chingling and Munchlax lines; Dream Snorlax added at your request), with dream-only Pokémon from other regions such as Munna and Snorlax
- [x] Dream forms keep their normal stats and stay Dream forms outside the Realm
- [x] The Bandwisp battle moves into the Lantern Ward dream
- [x] The Desert Ruins Gnomon Shard moves into The First Sundial dream
- [x] Dozecub’s dream shows it keeping time in its sleep
- [x] Blacking out in a dream wakes you at the rift with 1 HP
- [x] Dream Haze (Psychic Terrain in dream battles)
- [x] The end-of-dream gifts in the Rewards table

## Keeping Hoenn

The region, towns, routes and gym order all stay. Only the places tied to the teams and the weather legendaries change, and most of those are renames with new dialogue.

| Emerald | Becomes | What changes |
| --- | --- | --- |
| Team Magma | The Dawnwatch | Same events and grunt fights, new sprites and dialogue |
| Team Aqua | The Lullaby | Same events and grunt fights, new sprites and dialogue |
| Mt. Chimney meteorite machine | Daybreak Engine | The Dawnwatch still steal the meteorite, now to power a geothermal sun lamp |
| Weather Institute | Sleep Research Institute | Raided for data on the sleeping sickness instead of Castform; Castform is still the reward |
| Mt. Pyre Red and Blue Orbs | Dawn Ember and Dream Pearl | Rename only |
| Lilycove Aqua Hideout | Lullaby Sanctuary, a dream hospice | Interior retheme |
| Seafloor Cavern | Where the Lullaby wake Somnyx, and where it retreats if you didn’t catch it | Rename and dialogue |
| Sootopolis crisis | Twilight vs daylight | Weather effects swapped for palette tints and sleep or insomnia status on wild battles |
| Cave of Origin | Dreaming Hollow | The two legendaries clash here, and the player picks one to catch |
| Sky Pillar | Sundial Spire | Circadra story battle, then the catch after the Elite Four |
| Magma Hideout | Dawnwatch Vault | Vigilion retreats here if you didn’t catch it, and is caught post-game |
| Route 120 Kecleon blocking the path | Sleeping Dozecub blocking the path | Steven gives a Dawn Chime instead of the Devon Scope to wake it |

Groudon, Kyogre and Rayquaza are removed, and their dex slots go to the new legendaries.

## Faction people

Each faction gets a leader, two admins and a grunt look, mirroring Emerald’s Maxie, Archie and their admins so every existing battle slot has a new face. Both factions grew out of one event: the Long Sleep, a sleeping sickness that swept Hoenn ten years ago and left hundreds of people unable to wake.

### The Lullaby (replaces Team Aqua)

A hospice order that cared for Long Sleep patients. They came to believe their patients were happier asleep than the waking world ever let them be, and now want the whole region to dream.

| Role (Emerald slot) | Name | Who they are | Signature team |
| --- | --- | --- | --- |
| Leader (Archie) | Matron Lethe | Founded the hospice after her husband and daughter fell into the Long Sleep and never woke. Warm, patient, and completely sure she is saving everyone. | Hypno, Musharna, Sylveon, Lanturn, Wailord, Gardevoir |
| Admin (Shelly) | Sister Morpha | Lethe’s first nurse. Kind to the player, tries to recruit them, and starts doubting the plan once towns fall asleep on their feet. | Azumarill, Hypno, Mismagius |
| Admin (Matt) | Brother Hush | A huge, silent orderly who guards the Sanctuary and never raises his voice. Sees the sleeping Dozecub as a saint. | Snorlax, Drowzee, Sharpedo |
| Grunts | Lullaby Acolytes | Pale blue nurse robes, sleep masks pushed up on their foreheads, speak in whispers. | Spoink, Jigglypuff, Ralts, Shuppet, Chimecho, Lotad |

### The Dawnwatch (replaces Team Magma)

Hoenn’s power company, which kept hospitals running around the clock during the Long Sleep. It turned that emergency into a creed: rest is wasted life, and a region that never sleeps never falls behind.

| Role (Emerald slot) | Name | Who they are | Signature team |
| --- | --- | --- | --- |
| Leader (Maxie) | Director Dawson | Built Hoenn’s power grid and worked through the Long Sleep without stopping. Proud, tireless, and convinced sleep is a weakness that can be engineered away. | Magnezone, Arcanine, Electivire, Magmortar, Heliolisk, Rotom (Heat) |
| Admin (Tabitha) | Foreman Bram | Runs the night shifts and the Mt. Chimney dig. Loud, cheerful, and running on coffee. | Torkoal, Magneton, Camerupt |
| Admin (Courtney) | Analyst Lux | The company’s data lead. Cold and precise, and leads the Sleep Research Institute raid to bury the data that sleep matters. | Klang, Rotom (Wash), Magcargo |
| Grunts | Dawnwatch Linemen | Hi-vis jackets, headlamps and thermoses, always mid-shift. | Electrike, Magnemite, Numel, Slugma, Plusle, Minun |

### Allies and neutral people

| Person | Role in the faction story |
| --- | --- |
| Professor Birch | Keeps the spare starter eggs the factions steal on your first night. |
| Steven | Hands you the Dawn Chime to wake Dozecub, and shows up at the Dreaming Hollow as in Emerald. |
| Wallace | Leads the Sootopolis defense and opens the way into the Dreaming Hollow. |
| Dr. Sorrel (new) | The Sleep Research Institute’s head researcher, studying a cure for the Long Sleep. Lux’s raid targets her work, and she explains the lore after you rescue the second starter. |
| Your rival | Stays out of the factions, but argues with you about which side has a point. |

Your starter colours the dialogue, as the Story beats section above says. With the fox, Sister Morpha tries hard to recruit you. With the otter, Analyst Lux makes you a job offer. With the samurai, both admins treat you as a threat from the start.

## Faction story beats across Hoenn

Every faction scene sits where a Magma or Aqua scene already sits in Emerald, so the maps, triggers and gym order stay as they are. The factions start as small nuisances and escalate until both legendaries are awake.

| # | When | Where (Emerald event) | Faction | What happens | Boss |
| --- | --- | --- | --- | --- | --- |
| 1 | First night | Birch’s lab, Littleroot | Both | Both factions raid the lab and take the two spare starter eggs. | none |
| 2 | Before badge 1 | Petalburg Woods (Aqua grunt) | Lullaby | An acolyte tries to take a researcher to the Sanctuary “to rest”. You stop them. | Acolyte |
| 3 | After badge 1 | Rustboro, Devon Goods theft | Lullaby | Acolytes steal a Devon prototype sound emitter they want for a region-wide lullaby. You chase them through Rusturf Tunnel. | Acolyte |
| 4 | Between badges 2 and 3 | Slateport Oceanic Museum | Lullaby | Rescue 1. Sister Morpha leads the raid for deep-sea dream research, and Matron Lethe makes her first appearance. | Morpha |
| 5 | After badge 3 | Mt. Chimney | Dawnwatch vs Lullaby | The Dawnwatch power the Daybreak Engine with the meteorite while acolytes try to stop them. You beat Foreman Bram and Director Dawson, and Dawson takes the meteorite anyway. | Bram, Dawson |
| 6 | After badge 5 | Sleep Research Institute (Weather Institute) | Dawnwatch | Rescue 2. Analyst Lux raids Dr. Sorrel’s Long Sleep data. Sorrel explains how both factions began. | Lux |
| 7 | After badge 6 | Route 120, the sleeping Dozecub | Both | Acolytes keep a shrine at Dozecub’s feet and linemen are rigging a giant alarm to wake him. You wake him with the Dawn Chime and catch him. The Lullaby call it sacrilege, and the Dawnwatch call it proof. | Linemen and acolytes |
| 8 | After Route 120 | Mt. Pyre summit, the relics | Both | The Lullaby take the Dream Pearl and the Dawnwatch take the Dawn Ember. The old couple ask you to stop both. | Hush |
| 9 | After Mt. Pyre | Dawnwatch Vault (Magma Hideout) | Dawnwatch | Dawson uses the Daybreak Engine and the Dawn Ember to wake Vigilion, which bolts. Daylight starts to spread inland. | Bram, Lux, Dawson |
| 10 | Before badge 7 | Lullaby Sanctuary (Aqua Hideout) | Lullaby | You fight through the dream hospice. Morpha stays behind and admits she isn’t sure any more, while Lethe leaves by submarine. | Hush, Morpha |
| 11 | After badge 7 | Seafloor Cavern | Lullaby | Lethe uses the Dream Pearl to wake Somnyx, which rises toward Sootopolis. Twilight starts to spread over the coast. | Hush, Lethe |
| 12 | Sootopolis crisis | Dreaming Hollow (Cave of Origin) | Both | Somnyx and Vigilion clash. You choose one and catch it at level 55, and the other breaks loose. | Chosen legendary |
| 13 | After the choice | Sundial Spire (Sky Pillar) | The losing side | The desperate faction holds the Spire. You climb it with the other faction’s leader as your tag partner, then battle Circadra, which restores night and day. | Faction leader, then Circadra |
| 14 | After badge 8 | Ever Grande | none | The factions stand down. Lethe reopens the hospice as a real sleep clinic, and Dawson brings back night shifts. | none |
| 15 | After the Elite Four | Vault or Seafloor Cavern, then Sundial Spire | none | You catch the other legendary at level 70, then Circadra at level 70. | Legendaries |

The Spire tag battle is the payoff of your choice: the leader whose legendary you caught fights beside you. So both leaders need a short scene before it where they see their faction has gone too far.

### Guesses to confirm

These are my calls, not yours yet. Tell me which to change.

- The Long Sleep backstory, a sickness ten years ago that both factions grew out of.
- Every name: Matron Lethe, Sister Morpha, Brother Hush, Director Dawson, Foreman Bram, Analyst Lux and Dr. Sorrel.
- Brother Hush carrying a Snorlax, as a nod to your favourite and to Dozecub.
- Sister Morpha doubting the Lullaby, without a matching defector on the Dawnwatch side.
- Both factions taking their own relic at Mt. Pyre, instead of Emerald’s one-team theft.
- A peaceful ending for both factions after badge 8, rather than arrests.

## Harder gyms

Every leader keeps their type but now has at least one answer to each of that type’s weaknesses. That can be a teammate that resists the weakness, a coverage move that hits back, or a field effect that blunts it, so no single Pokémon can sweep the gym. Each team is one or two Pokémon bigger than in Emerald, and the levels are about the same.

| Leader (type) | Weak to | Team and levels | How it covers its weaknesses |
| --- | --- | --- | --- |
| Roxanne (Rock) | Water, Grass, Fighting, Ground, Steel | Geodude 12, Lileep 13, Baltoy 13, Nosepass 15 | Lileep takes only normal damage from Water and Grass instead of double, and uses Mega Drain on them. Baltoy’s Confusion hits Fighting types and its Mud-Slap hits Steel. Lileep’s Acid hits the Fairy fox. |
| Brawly (Fighting) | Flying, Psychic, Fairy | Machop 16, Meditite 17, Croagunk 17, Makuhita 19 | Croagunk’s Poison Jab hits Fairy. Machop carries Rock Tomb for Flying types. Makuhita has Knock Off for Psychic types. |
| Wattson (Electric) | Ground | Voltorb 20, Chinchou 22, Magnemite 22, Manectric 24 | Chinchou’s Bubble Beam and Manectric’s Ice Fang hit Ground types hard. Magnemite’s Mirror Shot handles the Fairy fox. |
| Flannery (Fire) | Water, Ground, Rock | Torkoal 26 (Drought), Numel 25, Slugma 26, Camerupt 29 | Torkoal leads and sets harsh sun, which halves Water damage. Torkoal’s Solar Beam fires in one turn in the sun and hits Water, Ground and Rock. Numel’s Bulldoze hits Rock types. |
| Norman (Normal) | Fighting | Linoone 28, Girafarig 28, Vigoroth 29, Swellow 29, Slaking 31 | Girafarig’s Psybeam and Swellow’s Aerial Ace both hit Fighting types for double. Swellow does 4x to the Grass samurai. |
| Winona (Flying) | Electric, Ice, Rock | Swablu 29, Tropius 30, Pelipper 30, Skarmory 31, Altaria 33 | Tropius and Altaria take only normal damage from Electric instead of double. Skarmory does the same against Rock and Ice and hits back with Steel Wing. Altaria’s Earthquake punishes Electric and Rock types. |
| Tate & Liza (Psychic, double battle) | Bug, Ghost, Dark | Solrock 41, Lunatone 41, Claydol 42, Gardevoir 42 | Gardevoir’s and Lunatone’s Moonblast hit Dark types. Solrock’s Rock Slide and Flamethrower hit Bug types. Claydol sets up Reflect and Light Screen. |
| Juan (Water) | Electric, Grass | Whiscash 41, Ludicolo 43, Crawdaunt 43, Walrein 44, Kingdra 46 | Whiscash is immune to Electric. Ludicolo and Kingdra resist Grass. Walrein’s and Kingdra’s Ice Beam punish Grass types. |

I checked each gym against all three starters, and none of them can carry a gym alone.

## Harder Elite Four

The Elite Four and Champion follow the same rule. Each has six Pokémon, levels run about 3 higher than in Emerald, and every team also has answers to both Somnyx (Water/Fairy) and Vigilion (Electric/Fire), since the player could bring either one.

| Member (type) | Weak to | Team and levels | How it covers its weaknesses and the legendaries |
| --- | --- | --- | --- |
| Sidney (Dark) | Fighting, Bug, Fairy | Mightyena 48, Shiftry 49, Crawdaunt 49, Drapion 49, Honchkrow 50, Absol 51 | Drapion (Poison/Dark) is weak only to Ground and hits Fairy types with Poison Jab. Mightyena’s Intimidate softens physical Fighting attackers. Honchkrow’s Brave Bird hits the Grass samurai 4x. Shiftry’s Leaf Blade hits Somnyx, and Crawdaunt’s Crabhammer hits Vigilion. |
| Phoebe (Ghost) | Ghost, Dark | Sableye 50, Banette 50, Mimikyu 51, Golurk 51, Chandelure 52, Dusknoir 53 | Sableye and Mimikyu take only normal damage from Dark. Banette’s Gunk Shot hits Fairy types. Golurk’s Earthquake hits Vigilion and the Steel otter. Dusknoir’s Thunder Punch hits Somnyx. |
| Glacia (Ice) | Fire, Fighting, Rock, Steel | Froslass 52, Glalie 52, Jynx 53, Lapras 53, Mamoswine 54, Walrein 55 | Froslass is immune to Fighting, and Jynx’s Psychic moves hit Fighting types. Lapras’s Surf and Mamoswine’s Earthquake answer Fire, Rock, Steel and Vigilion. Walrein’s Thick Fat halves Fire damage. Lapras’s Thunderbolt hits Somnyx. |
| Drake (Dragon) | Ice, Dragon, Fairy | Altaria 54, Flygon 55, Dragalge 55, Goodra 55, Duraludon 56, Salamence 57 | Dragalge and Duraludon take only normal damage from Fairy, and Dragalge’s Sludge Bomb and Duraludon’s Flash Cannon hit Fairy types hard. Flygon’s Earthquake hits Vigilion. Goodra’s Thunderbolt hits Somnyx. |
| Wallace, Champion (Water) | Electric, Grass | Tentacruel 57, Starmie 58, Swampert 58, Ludicolo 58, Gyarados 58, Milotic 60 | Swampert is immune to Electric. Ludicolo resists Grass. Tentacruel’s Sludge Bomb hits both Grass and Fairy. Gyarados’s Earthquake hits Vigilion. Starmie’s Thunderbolt hits Somnyx and its Psychic hits the samurai. Milotic leads with Recover and Ice Beam. |

Many of these Pokémon come from later generations, which pokeemerald-expansion supports.

## Postgame plans (proposed)

Three postgame features are planned here for review, none built yet: waking the sleepers, day and night events, and the Dreamwake Frontier. Each plan fits what the game already has and ends with open questions. Faction rematches are planned separately.

### Waking the sleepers

Once Circadra is caught, the day and night cycle is whole again and the Long Sleep starts to lift, but people who slept ten years cannot find their own way out. You return to each dreamer you met and walk them home, then Dr. Sorrel counts the wakings. Willa, Lethe’s daughter, stays the last and biggest wake-up.

**How it starts.** Catching Circadra at the Sundial Spire triggers a call from Dr. Sorrel. Every dream you finished now has a faint glowing exit, and its dreamer waits beside their rift. Talking to them at night with the Lucid Lens starts a short “wake-up walk”: you lead them through their dream to the exit, the way Willa’s dream already works. They then appear awake in the real world.

| Sleeper | Where they wake | The wake-up walk | Thank-you gift |
| --- | --- | --- | --- |
| Fern (Whispering Woods) | Her sister in Petalburg Woods | Lead Fern out past the sleeping Chimecho | Dream Ball x5 + a Lum Berry bush she planted in her dream |
| Wren and two ward patients (Lantern Ward) | Sleep Research Institute 1F, the three beds | Bandwisp lights the path; three patients follow you in a line | Max Revive x3 (the Soothe Bell was already given in the dream) |
| Mira (Fields of Rest) | Mt. Pyre summit, beside her husband’s grave | She asks to stay with him; you choose to wake her or let her rest (see questions) | A Cleanse Tag, plus an egg of her husband’s old partner Pokémon |
| The Sundial Keeper (First Sundial) | Does not wake; he is an ancient spirit | He thanks you and fades into the sundial | Lore about Circadra’s first sealing + the last Gnomon Shard turns into a Sun or Moon Stone |
| Wally (mild case) | Already awake; this ends his arc | A short visit: he is fully cured and asks for a battle | Unlocks his strong rematch at Petalburg |
| Willa (Matron’s Daughter) | Lethe’s clinic, already built | Unchanged | Shiny Charm from Lethe, already built |

**The count.** Dr. Sorrel at the Sleep Research Institute tracks how many sleepers are awake. All of them earns a closing scene where the patients gather at the institute and the ward reopens as a normal hospital wing, plus a final reward (proposal: a Dream form egg of your choice).

**What already exists.** All six dream maps and rifts, Fern’s sister’s lines in Petalburg Woods, the ward beds and their night-only echoes, Mira’s dream, Lethe’s postgame clinic and Willa’s dream with its follow-the-dreamer walk. The new work is mostly scripts: a follower walk in each dream (copying Willa’s), awake NPCs in the real world, and Sorrel’s counter.

**Technical notes.** About 8 new flags and no new trainers, which matters because every trainer slot is now used. If any sleeper gives a battle, it has to reuse one of the spare vanilla trainer slots. Sleepers appear awake only when FLAG\_DEFEATED\_RAYQUAZA (Circadra caught) is set. The debug menu gets a “Wake the sleepers test” entry like the other dreams.

**Open questions**

- [ ] Should Willa’s dream stay open as soon as Circadra is caught (as built now), or only after the other sleepers are awake, so it is truly the finale?
- [ ] Mira: should you be able to let her keep dreaming with her husband? That is a real choice that echoes the Lullaby’s promise, but it means one sleeper never wakes. Or should she always wake?
- [ ] Is the gift list right? In particular, is a Dream form egg a good final reward, or should it be something else?
- [ ] Do you want more sleepers than these six? Ten years of Long Sleep could mean a few extra patients in towns (for example Fallarbor or Pacifidlog) woken without a dream, just with the Lucid Lens.

### Day and night events

Hoenn should feel different at dawn, by day, at dusk and at night, since the whole story is about the cycle. The plan adds time-based wild Pokémon on more routes, about eight small daily events, and an optional way to sleep until a chosen time. It works from the start of the game and grows in the postgame, once Circadra fixes the clock.

**What the game already has.** The real-time clock with four times of day (morning, day, evening, night) and the tinted overworld. Night-only wild tables on Routes 110, 114, 117, 119 and 123. Dreams, the ward quest and Bandwisp’s evolution need night. Circadra’s caught form follows the clock. While the cycle is broken (between catching Somnyx or Vigilion and the Sundial Spire), the clock is locked to day or night, so time events pause then. That pause is a nice story beat to keep.

**Wild Pokémon by time.** Add morning, evening or night tables to about ten more routes, mostly using the new lines where their theme fits:

- Crowlark: mornings only (a lark that sings at dawn), Routes 104, 116 and 119.
- Glowmote and Snitchet: night only, as the wild lines notes already planned. Glowmote on Route 110, Snitchet around New Mauville.
- Lullarva and Pillowisp: evening and night, Petalburg Woods and Route 123.
- Gnomon: day only, since a sundial needs the sun; Route 111 desert.
- Classic night Pokémon added where Emerald lacks them: Hoothoot, Murkrow, Misdreavus, Sableye on Mt. Pyre, Houndour on Route 112.

| Event | Where | When | What happens |
| --- | --- | --- | --- |
| Dawn chorus | Route 119 and Fortree | Morning | A Reveillark flock sings; a birdwatcher gives one random Wing or berry a day |
| Slateport night market | Slateport market | Evening | A stall with rotating stock: Moon, Dusk and Dream Balls, sleep-themed held items |
| Dozecub shrine | Route 120 | Morning and night | Acolytes pray at dawn and leave one offering berry a day; at night the shrine lanterns glow and Dream Munchlax rumours start |
| Stargazing | Mossdeep Space Center roof | Night | One Stardust a night, a Moon Stone on a lucky night |
| Night shift nurse | Every Pokémon Center | Night | A Nocturse helps the nurse; flavour only, with a line about the Long Sleep ward |
| Sundial Spire light | Sundial Spire top (postgame) | Noon and midnight | The sundial shines; at noon Circadra’s Day echo, at midnight its Night echo, gives a Sun or Moon Stone once a day |
| Faction patrols | Towns near each base | Lullaby at night, Dawnwatch in the morning | Reformed members with new lines after the Elite Four; coordinate with the faction rematch thread so no one battles twice |
| Evening tide | Pacifidlog and Route 132 | 6–10 PM | Better fishing odds and a rare evening-only Feebas tile |

**Sleep until a time.** Built: your bed at home, the Lullaby clinic bed postgame, and every Pokémon Center nurse ("Rest until…") offer “Sleep until morning / day / evening / night”. It moves an in-game clock offset rather than the Mac’s clock, so players on mGBA can reach night events without waiting. This fits the sleep theme, but it also makes night events easy to farm.

**Technical notes.** Time tables use the expansion’s encounter tables per time of day, already switched on. Daily events use Emerald’s daily flags, which reset each real day. No new trainers are needed. A debug entry to jump to each time of day already exists for noon and 10 PM; morning and evening entries would be added.

**Open questions**

- [ ] Should these events run all game, or only in the postgame once the cycle is restored?
- [ ] Do you want the “sleep until” bed option? If yes, only at home, or at every Pokémon Center too?
- [ ] Which events would you cut or add? The Sundial Spire light and faction patrols are the two biggest.
- [ ] Are you happy for classic night Pokémon (Hoothoot, Murkrow and others) to be added to Hoenn, or should night slots use only Hoenn and Dreamwake Pokémon?

### Dreamwake Frontier

The fork still has Emerald’s full Battle Frontier, all seven facilities, untouched. The plan keeps every facility and its rules, renames it the Dreamwake Frontier, fills its teams with the new Pokémon, gives it new Frontier Brains from the story, and adds one sleep or waking twist to four facilities. This is far less work than a brand-new facility and still feels like part of Dreamwake.

| Emerald facility | Dreamwake name | Twist | Frontier Brain (proposal) |
| --- | --- | --- | --- |
| Battle Tower | Twilight Tower | Battles alternate day and night: day battles start in Electric Terrain, night battles in Psychic Terrain, reusing the broken-cycle code | Wally, fully cured |
| Battle Dome | Sundial Dome | None, same tournament | Prof. Cozmo |
| Battle Palace | Dream Palace | Every battle is under Dream Haze, so sleep moves never miss; Pokémon still act on their own | Willa, Lethe’s daughter |
| Battle Arena | Waking Arena | None, same three-turn judging | Foreman Bram or Brother Hush (see questions) |
| Battle Factory | Research Factory | None; rentals include the new Pokémon | Dr. Sorrel |
| Battle Pike | Lantern Pike | Ghost nurse rooms: a Nocturse heals you instead of the usual nurse | Sister Morpha |
| Battle Pyramid | Dream Pyramid | Dark floors are lit by the Lucid Lens instead of a lamp; wild Dream forms live inside | The Sundial Keeper |

**Teams.** Emerald’s Frontier picks opponents from a pool of 882 set teams. The plan adds about 100 sets for the new Pokémon: the starter lines, the Dozecub line, the ten wild lines, the Bandwisp line and the guest designs. Somnyx, Vigilion and Circadra stay banned, as box legendaries are in Emerald. Each Brain gets a silver and a gold team built around their story Pokémon.

**Battle Points shop.** Keep Emerald’s prizes and add Ability Patches, Bottle Caps, mints, Dream Balls, and eggs of any Dream form line you have already caught.

**How you get there.** Unchanged from Emerald: Scott gives you the S.S. Tidal ticket after the Elite Four. Scott’s lines, signs and map names change to Dreamwake Frontier.

**Build order.** Each step is its own pull request and playable on its own.

1. Rename the Frontier and add the new Pokémon to its team pools and rentals.
2. Battle Points shop additions.
3. The seven new Frontier Brains and their teams, using stand-in sprites until art exists.
4. The four twists: Twilight Tower, Dream Palace, Lantern Pike, Dream Pyramid.

**Technical notes.** Frontier teams live in their own data files, separate from the main trainer list, so the full trainer slots are not a problem here. Brains need overworld and battle sprites: Wally has them, the others would use stand-ins and join the art list.

**Open questions**

- [ ] Is a re-themed Battle Frontier what you want, or do you want a brand-new facility instead (much more work)?
- [ ] Are the Brain picks right? Faction members as Brains could clash with the faction rematches, so the Arena and Pike Brains could be new characters instead.
- [ ] Should the Battle Tents in Slateport, Verdanturf and Fallarbor also get the new Pokémon, so you meet them there before the postgame?
- [ ] Which twists do you like? Any of the four can be dropped.

## Technical notes for Emerald

This design needs a modern engine base, because vanilla Emerald can’t do several parts of it:

- **No Fairy type.** Gen 3 has no Fairy at all, and the whole starter triangle depends on it.
- **Physical/special is set by type.** In Gen 3 every Grass and Fire move is special, so Iai Slash (Grass physical) and Bushidoak’s role wouldn’t work.
- **No terrains or hidden abilities**, which the legendary field abilities use.

The usual fix is building on the [pokeemerald-expansion](https://github.com/rh-hideout/pokeemerald-expansion) decompilation, which adds the Fairy type, the per-move physical/special split, terrains, hidden abilities and later-gen Pokémon. This project is built on pokeemerald-expansion.

## Open questions

- [x] Keep Hoenn’s map with a new story, or rename and rework the region?
- [x] Hidden abilities in or out?
- [x] Is Circadra caught during the story like Rayquaza, or after the Elite Four?
- [x] Do the placeholder names stick, or do you want a naming pass?
