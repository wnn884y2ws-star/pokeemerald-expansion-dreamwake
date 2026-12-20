# Dreamwake remaining art and Gemini prompts

_Snapshot copied from the project's design docs on 2026-12-20. See docs/design/README.md._

## How to use these prompts

Pokémon Dreamwake still needs 21 pieces of art, and the 15 marked High block the story from looking finished. Every Pokémon, item icon and the ghost nurse already have your art in the game; what is left is people, overworld sprites, the title screen and a few fixes.

Gemini will not give you pixel-perfect Game Boy Advance sprites, and it doesn’t need to. Ask for a clean, large sheet, send it to me, and I cut it down to size and reduce the colours, the same way I did with your starter and Pokémon sheets.

1. Paste the **style block** below into Gemini first, in the same chat.
2. Then paste one asset prompt at a time. Keep each Gemini chat to one character so it stays consistent between views.
3. If a result is close but off, reply in the same chat with one fix at a time, such as “same image, but make the robe paler blue”.
4. Upload the finished sheet in this project and tell me which asset it is.

**Style block (paste first):**

> You are drawing sprite art for a fan-made Pokémon game in the style of Pokémon Ruby, Sapphire and Emerald on the Game Boy Advance. Use crisp pixel art with a dark outline, flat cel shading with at most 3 shades per colour, at most 15 colours per character, and no gradients, glow effects, blur, text, watermark or drop shadows. Put every view on a plain flat pure-white background with clear space between views, all at the same scale, facing the directions I ask for. Draw each view large and clean, about 512 pixels tall, so it can be shrunk later.

**Sizes the game uses** (you don’t need to hit these, they’re for reference):

| Art | Size in game | Colours |
| --- | --- | --- |
| Trainer battle picture | 64×64 | 15 + transparent |
| Person walking around (overworld) | 16×32 per frame, 9 frames | 15, shared palette |
| Big Pokémon in the overworld | 32×32 or 64×64 per frame | 15 |
| Pokémon front and back | 64×64 | 15 |
| Party icon | 32×32, 2 frames | shared icon palettes |
| Bag icon | 24×24 | 15 |

## Remaining art at a glance

This is everything still drawn with a stand-in, checked against the game’s code on 19 December. Tick an item once you’ve uploaded it.

| Done | Asset | What it replaces now | Priority |
| --- | --- | --- | --- |
| Yes | Circadra Equinox Form front sprite (the uncatchable fused form) | The half-sun, half-moon ring | High |
| Yes | Circadra Day Form redo (front, back, icon) | Your first ChatGPT sheet | High |
| Yes | Circadra Night Form redo (front, back, icon) | Your first ChatGPT sheet | High |
| Yes | Matron Lethe (battle picture + overworld) | Archie | High |
| Yes | Sister Morpha (battle picture + overworld) | Shelly | High |
| Yes | Brother Hush (battle picture + overworld) | Matt | High |
| Yes, one walking sprite for both | Lullaby Acolytes, male and female | Aqua grunts | High |
| Yes | Director Dawson (battle picture + overworld) | Maxie | High |
| Yes | Foreman Bram (battle picture + overworld) | Tabitha | High |
| Yes | Analyst Lux (battle picture + overworld) | A Magma grunt | High |
| Yes, one walking sprite for both | Dawnwatch Linemen, male and female | Magma grunts | High |
| Yes | Somnyx overworld | Kyogre | High |
| Yes | Vigilion overworld | Groudon | High |
| Yes | Sleeping Dozecub overworld | A shrunk copy of its battle sprite | High |
| Art in, being added to the game | Pokémon Dreamwake title logo | Pokémon Emerald logo | High |
| Yes, made from your Equinox art | Circadra Equinox overworld at the Sundial Spire | Rayquaza | Medium |
| Art in, being added to the game | Circadra on the title screen | Rayquaza | Medium |
| Yes | Dr. Sorrel overworld | A generic scientist | Medium |
| Yes | Dawn Chime bag icon | Soothe Bell icon | Medium |
| Yes, ready for the dream it appears in | Lethe’s daughter overworld | Not in the game yet | Low |
| Art in, being added to the game | Dream Realm tiles (floating stairs, clock faces, pillows, rift) | Plain recoloured maps | Low |
| Yes | Prof. Cozmo (Sundial Dome Brain: battle picture + overworld) | Dome Ace Tucker | Medium |
| Yes | Willa (Dream Palace Brain: battle picture only) | Palace Maven Spenser | Medium |
| Yes | Tessa (Waking Arena Brain: battle picture + overworld) | Arena Tycoon Greta | Medium |
| Yes | Dr. Sorrel (Research Factory Brain: battle picture only) | Factory Head Noland | Medium |
| Yes | Vesper (Lantern Pike Brain: battle picture + overworld) | Pike Queen Lucy | Medium |
| Yes | The Sundial Keeper (Dream Pyramid Brain: battle picture + overworld) | Pyramid King Brandon | Medium |

Two things on the old list don’t need Gemini: footprints are tiny 16×16 one-colour stamps I can draw myself, and cries are sound, not art. Shiny colours for the new Pokémon are an automatic hue shift right now; tell me any shiny colours you want and I’ll set them by hand.

## Pokémon art prompts

### Circadra Equinox Form (new)

> Draw a legendary Pokémon called Circadra, Equinox Form, a Dragon/Normal serpent dragon that holds day and night in perfect balance. It is coiled into a perfect ring with its head meeting its own tail. One half of its body is warm gold fading to cream with a round sun-disc crest and short spiky fins like sun rays; the other half is deep indigo fading to silver with small white star dots, a thin crescent-moon crest and long ribbon fins. One eye is amber and one is pale blue. A thin bright white line runs where the two halves meet, like the horizon at dawn. Majestic and calm, the strongest form of the creature. Draw only the front view, facing slightly left, on white.

Run this before the Day and Night prompts and keep all three in the same Gemini chat, then say “same creature and head shape as the Equinox Form” for the other two. The Equinox Form needs no back view, icon or shiny, because the player never owns it.

### Circadra Day Form (redo)

> Draw a legendary Pokémon called Circadra, Day Form, a Dragon/Normal serpent dragon. It is uncoiled and rising, head held high and proud. Scales are warm gold fading to cream on the belly, with one burnt-orange stripe down the back. A round sun-disc crest sits behind its head like a halo. Its fins are short and spiky like sun rays. Eyes are amber. Make one sheet with three rows on white: row 1 the front view facing slightly left, row 2 the back view (seen from behind, as the player’s Pokémon in battle), row 3 a tiny chibi party icon of the head and upper body. Then draw the same sheet again in shiny colours: rose gold scales with a white crest.

### Circadra Night Form (redo)

> Draw the same legendary Pokémon, Circadra, Night Form. It is coiled low into a tight ring with its head resting on its own tail, calm and sleepy. Scales are deep indigo fading to silver on the belly, with small white star dots along the back. A thin crescent-moon crest curves over its head. Its fins are long and trail like ribbons. Eyes are pale blue. Same three-row sheet on white: front, back, tiny party icon. Then the same sheet in shiny colours: teal scales with a gold crest.

Tip: run Night in the same Gemini chat as Day and say “same creature and head shape as the Day Form”, so they read as one Pokémon.

### Somnyx overworld

> Draw Somnyx, a legendary Water/Fairy dream whale, as a small top-down overworld sprite like Kyogre in Pokémon Emerald’s Cave of Origin. It floats in a sea of clouds, with stars in its skin and eyes half closed, using exactly the colours and markings of the Somnyx art I attached. Show 4 frames in a row on white: a slow floating bob, with the tail moving slightly each frame. Seen from above and a little to the front, the way the camera sees the map.

### Vigilion overworld

> Draw Vigilion, a legendary Electric/Fire lion, as a small top-down overworld sprite like Groudon in Pokémon Emerald’s Cave of Origin. A mane like a solar flare with small electric sparks and eyes glowing like a sunrise, using exactly the colours and markings of the Vigilion art I attached. Show 4 frames in a row on white: standing, head lifting, roaring, back to standing. Seen from above and a little to the front.

### Circadra Equinox overworld (Sundial Spire)

> Draw Circadra, Equinox Form, as a large overworld sprite resting at the top of a tower, like Rayquaza at the top of Sky Pillar in Pokémon Emerald. Show it coiled into a ring, half of its body sunlit gold and half moonlit indigo, sun crest and moon crest both visible, using the Equinox Form art I attached. One still frame, seen from above and a little to the front, on white.

### Sleeping Dozecub overworld

> Draw Dozecub, a small round bear cub Pokémon covered in soft green moss, asleep in the middle of a forest path. It is curled on its side with a leaf over its nose, belly rising, tiny “Z” bubble above its head. Use the same colours as my Dozecub art (I’ll attach it). Make it a top-down overworld sprite like the sleeping Snorlax in Pokémon games. Show 3 frames in a row on white: breathing in, breathing out, a small ear twitch. Then one more frame of it sitting up, awake and rubbing its eyes.

For every overworld prompt, attach your existing battle art for that Pokémon (the sheets you gave me before) so the colours match.

## Trainer and character prompts

Each trainer needs two things: a battle picture (waist up, facing slightly left, like Archie’s or Maxie’s in Emerald) and a walking sprite. Ask for both on one sheet so they match. Walking sprites are the hardest thing for Gemini, so if they come out messy, send me just the battle picture and I’ll build the walking sprite from it. The grunt outfits come from the design doc; the leaders’ and admins’ faces, hair and clothes are my suggestions, so change anything you picture differently.

**Character sheet template** (use it after each description below):

> Make one sheet on white with two parts. Top: a waist-up battle portrait facing slightly to the left, confident pose, like a villain team leader portrait in Pokémon Emerald. Bottom: a tiny full-body chibi walking sprite in the Pokémon Emerald overworld style, big head, short body, shown facing down, facing up and facing left, with a standing frame and two walking frames for each direction (9 frames in a 3 by 3 grid).

### The Lullaby (replaces Team Aqua)

Their look: a hospice order of sleep nurses in pale blue and white, with crescent moons and sleep masks.

- **Matron Lethe.** “Matron Lethe, the leader of a hospice order that wants the whole world to sleep. A warm, motherly woman in her fifties with long silver-grey hair in a loose braid. Flowing pale blue nurse’s robe with a deep navy cape, a silver crescent-moon brooch at her throat, and a sleep mask pushed up on her forehead like a tiara. Gentle smile, tired kind eyes, holding an old brass lantern.”
- **Sister Morpha.** “Sister Morpha, a young nurse in her twenties and the leader’s right hand. Short wavy lavender hair, pale blue nurse dress with a white apron and a small crescent-moon pin, a sleep mask around her neck, clipboard in hand. Kind but uncertain expression.”
- **Brother Hush.** “Brother Hush, a huge, silent orderly, very tall and broad. Shaved head, calm closed-mouth expression, a finger raised to his lips. Pale blue orderly scrubs with a navy sash, a sleep mask pushed up on his forehead, giant soft hands.”
- **Lullaby Acolytes.** “Two Lullaby Acolytes, one man and one woman, villain team grunts. Matching pale blue hooded nurse robes with a white crescent moon on the chest, sleep masks pushed up on their foreheads, soft slippers, sleepy half-closed eyes.”

### The Dawnwatch (replaces Team Magma)

Their look: a power company that never sleeps, in hi-vis orange and charcoal with gold sun logos.

- **Director Dawson.** “Director Dawson, the leader of a power company that wants to abolish sleep. A sharp, proud man in his fifties with slicked-back grey hair and a trimmed beard. Charcoal three-piece suit with an orange tie and a gold rising-sun pin, a small headset mic, tired red-rimmed eyes that refuse to blink, holding a steaming coffee cup.”
- **Foreman Bram.** “Foreman Bram, a loud, cheerful night-shift foreman. Big and stocky, bushy red beard, orange hard hat with a headlamp, hi-vis orange jacket with reflective stripes over a charcoal work shirt, a giant thermos in one hand, grinning.”
- **Analyst Lux.** “Analyst Lux, a cold, precise data analyst. A young woman with a sleek black bob and thin rectangular glasses that glow faintly. Fitted charcoal jacket with an orange collar and the gold rising-sun logo, holding a glowing tablet, unimpressed expression.”
- **Dawnwatch Linemen.** “Two Dawnwatch Linemen, one man and one woman, villain team grunts. Hi-vis orange jackets with reflective stripes and a gold rising-sun logo on the back, charcoal work trousers, hard hats with headlamps, a thermos clipped to the belt, coffee-fuelled grins.”

### Allies

- **Dr. Sorrel** (walking sprite only, use the walking half of the template). “Dr. Sorrel, head researcher of a sleep research institute. A woman in her forties with dark skin, curly black hair tied up with a pencil through it, round glasses, a white lab coat over a teal sweater, holding a sleep chart.”
- **Lethe’s daughter** (walking sprite only). “A girl of about ten in a white hospital nightgown, long silver-grey hair like her mother’s, barefoot, eyes half open as if just waking, holding a small plush whale.”

### Dreamwake Frontier Brains

Wally keeps his existing Emerald battle portrait and walking sprite. Willa and Dr. Sorrel already have walking sprites above and only need battle portraits (use the top half of the character sheet template).

- **Prof. Cozmo (Sundial Dome Brain).** “Professor Cozmo, a cheerful astronomer and sundial scholar in his forties. Messy light-brown hair, round wire-rimmed glasses, a crisp white lab coat over a navy starry waistcoat and gold tie, holding a small brass astrolabe or sandstone sundial disc, enthusiastic smile.”
- **Willa (Dream Palace Brain, battle portrait only).** “Willa, Lethe’s ten-year-old daughter, now wide awake and happy. Long silver-grey hair tied back with a pale blue ribbon, a cozy pale blue cardigan over a white dress, bright curious eyes, smiling warmly while cradling a small plush blue whale.”
- **Tessa (Waking Arena Brain).** “Tessa, a sharp, energetic sunrise martial artist in her twenties. Spiky dark hair tied in a high ponytail with a bright sunrise-orange headband, sleeveless charcoal and amber martial arts gi with wrapped forearms and a sun-ray belt sash, confident fighting stance and wide-awake grin.”
- **Dr. Sorrel (Research Factory Brain, battle portrait only).** “Dr. Sorrel, head researcher of the Sleep Research Institute, matching her walking sprite. A woman in her forties with dark skin, curly black hair tied up with a pencil through it, round glasses, a white lab coat over a teal sweater, holding a sleep research clipboard with a confident, witty smile.”
- **Vesper (Lantern Pike Brain).** “Vesper, a calm, enigmatic night watchwoman in her thirties. Long dark indigo hair swept over one shoulder, a sleek twilight-purple coat with silver crescent trim and dark scarf, cool composed eyes, holding a softly lit old brass lantern.”
- **The Sundial Keeper (Dream Pyramid Brain).** “The Sundial Keeper, a solemn ancient spirit of the First Sundial. A tall elderly sage with a long white beard and gentle glowing amber eyes, wearing weathered sandstone-and-gold ceremonial robes etched with sundial hour notches and a deep indigo mantle, holding a stone gnomon staff.”

## Title screen and smaller items

### Pokémon Dreamwake logo

> Design a video game title logo that reads “Pokémon” on top in the classic yellow Pokémon logo lettering with a blue outline, and “DREAMWAKE” underneath in bold chunky letters. The left half of “DREAMWAKE” is deep indigo with small stars, the right half is sunrise gold and orange, blending in the middle around the letter W. A thin crescent moon hooks over the D and a small sun rises behind the final E. Pixel art in the Game Boy Advance style, flat colours, dark outline, at most 15 colours, on a plain white background, wide and short like the Pokémon Emerald logo.

Check the spelling of every letter before you send it to me; image tools often garble words.

### Circadra on the title screen

> Draw Circadra flying across a night sky that turns to dawn from left to right, as a large dark silhouette with only its sun crest and moon crest glowing, like Rayquaza on the Pokémon Emerald title screen. Its long serpent body curves through the whole wide image. Use only 2 or 3 colours for the body, on a plain white background.

### Dawn Chime bag icon

> Draw a tiny bag item icon in Pokémon Emerald style: a small golden chime of three short tubes hanging from a wooden bar, with a sun engraved on the bar and two ring lines beside it. Flat colours, dark outline, on white, drawn large so it can be shrunk to 24 by 24 pixels.

### Dream Realm tiles (low priority)

> Draw a set of pixel-art map tiles in the Pokémon Emerald top-down style for a dream world: floating stone stairs with no supports, a large clock face lying in the grass, giant soft pillows as boulders, and a glowing violet rift in the air. Pastel violet and night-blue colours, each tile on its own on white, each drawn on a 16 by 16 grid scaled up.

These can wait until the other dreams are built; the first dream already works without them.
