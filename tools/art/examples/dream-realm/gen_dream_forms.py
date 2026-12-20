#!/usr/bin/env python3
"""Pokémon Dreamwake: generates the Dream forms.

Each Dream form copies its base species' entry (stats, sprites) and changes the
typing, palette, description, learnset and evolution targets. Run from the repo root.
"""
import colorsys, re, os, sys

FORMS = [
    # base,      Name in code, types,                              abilities or None, extra moves (level, MOVE),                      description
    ("SLAKOTH",  "Slakoth",  "TYPE_NORMAL, TYPE_PSYCHIC", None, [(1,"MOVE_SLEEP_TALK"),(10,"MOVE_CONFUSION"),(20,"MOVE_ZEN_HEADBUTT")],
     ["It dreams of finally having energy, so it", "moves in its sleep. Only seen in the", "Dream Realm, where it naps on clouds", "that drift between the trees."]),
    ("VIGOROTH", "Vigoroth", "TYPE_NORMAL, TYPE_PSYCHIC", None, [(1,"MOVE_SLEEP_TALK"),(1,"MOVE_ZEN_HEADBUTT"),(30,"MOVE_PSYCHIC_FANGS")],
     ["It sleepwalks at full speed and never", "wakes up. Its restless dreams bend the", "air around it, sending foes flying", "without a single touch."]),
    ("SLAKING",  "Slaking",  "TYPE_NORMAL, TYPE_PSYCHIC", None, [(1,"MOVE_SLEEP_TALK"),(1,"MOVE_ZEN_HEADBUTT"),(1,"MOVE_PSYCHIC_FANGS")],
     ["It lies still and lets its dreams do the", "work. Those who wander near it dream", "of being lazy for days.", ""]),
    ("WHISMUR",  "Whismur",  "TYPE_FAIRY", None, [(1,"MOVE_SING"),(4,"MOVE_DISARMING_VOICE")],
     ["Its voice can only whisper lullabies.", "When it is frightened, it hums so", "softly that everything nearby", "drifts off to sleep."]),
    ("LOUDRED",  "Loudred",  "TYPE_FAIRY", None, [(1,"MOVE_SING"),(1,"MOVE_DISARMING_VOICE"),(29,"MOVE_DRAINING_KISS")],
     ["The speakers on its head play a gentle", "melody instead of a roar. Sleepers who", "hear it have sweet dreams for a week.", ""]),
    ("EXPLOUD",  "Exploud",  "TYPE_FAIRY", None, [(1,"MOVE_SING"),(1,"MOVE_DISARMING_VOICE"),(1,"MOVE_MOONBLAST")],
     ["Its lullaby carries for miles. The", "Lullaby say one note from it can put a", "whole town to sleep, so they treat it", "with great respect."]),
    ("BALTOY",   "Baltoy",   "TYPE_GHOST, TYPE_PSYCHIC", None, [(1,"MOVE_ASTONISH"),(10,"MOVE_HEX")],
     ["A clay doll buried with ancient", "sleepers to guard their dreams. It spins", "through the Dream Realm looking for", "its sleeper."]),
    ("CLAYDOL",  "Claydol",  "TYPE_GHOST, TYPE_PSYCHIC", None, [(1,"MOVE_ASTONISH"),(1,"MOVE_HEX"),(1,"MOVE_SHADOW_BALL"),(1,"MOVE_FUTURE_SIGHT")],
     ["It still guards a dream that ended", "thousands of years ago. Its many eyes", "see the dreams of everyone asleep", "nearby."]),
    ("CHINGLING","Chingling","TYPE_PSYCHIC, TYPE_FAIRY", None, [(1,"MOVE_SING"),(1,"MOVE_FAIRY_WIND")],
     ["The orb in its mouth rings so softly that", "only sleepers can hear it. It guides", "them safely through bad dreams.", ""]),
    ("CHIMECHO", "Chimecho", "TYPE_PSYCHIC, TYPE_FAIRY", None, [(1,"MOVE_SING"),(1,"MOVE_FAIRY_WIND"),(1,"MOVE_MOONBLAST")],
     ["A wind chime that rings sleepers safely", "to rest. In the Dream Realm it heals", "weary travelers with a single note.", ""]),
    ("MUNCHLAX", "Munchlax", "TYPE_NORMAL, TYPE_FAIRY", "ABILITY_COMATOSE, ABILITY_THICK_FAT, ABILITY_GLUTTONY", [(1,"MOVE_SLEEP_TALK"),(1,"MOVE_SNORE"),(1,"MOVE_DRAINING_KISS")],
     ["It snacks in its sleep and never wakes", "up. It wandered into a sleeping Dozecub's", "dream and decided to stay forever.", ""]),
    ("SNORLAX",  "Snorlax",  "TYPE_NORMAL, TYPE_FAIRY", "ABILITY_COMATOSE, ABILITY_THICK_FAT, ABILITY_GLUTTONY", [(1,"MOVE_SLEEP_TALK"),(1,"MOVE_SNORE"),(1,"MOVE_DRAINING_KISS"),(1,"MOVE_MOONBLAST")],
     ["A sleeping giant whose fluffy belly is a", "cloud other Pokémon nap on. It is always", "asleep, yet it battles in its dreams", "as if wide awake."]),
]

SPECIES_INFO_DIR = "src/data/pokemon/species_info"
LEARNSET_FILE = "src/data/pokemon/level_up_learnsets/gen_9.h"

def find_entry(base):
    for f in sorted(os.listdir(SPECIES_INFO_DIR)):
        text = open(os.path.join(SPECIES_INFO_DIR, f)).read()
        m = re.search(r"\n    \[SPECIES_%s\] =\n    \{\n" % base, text)
        if m:
            end = text.index("\n    },\n", m.end())
            return text[m.start()+1:end+len("\n    },\n")]
    sys.exit("no entry for " + base)

def find_learnset(name):
    text = open(LEARNSET_FILE).read()
    m = re.search(r"static const struct LevelUpMove s%sLevelUpLearnset\[\] = \{\n(.*?)    LEVEL_UP_END\n\};" % name, text, re.S)
    moves = re.findall(r"LEVEL_UP_MOVE\(\s*(\d+), (MOVE_\w+)\)", m.group(1))
    return [(int(l), mv) for l, mv in moves]

def dream_palette(src, dst, target_hue, sat):
    lines = open(src).read().split("\n")
    out = lines[:3]
    for i, line in enumerate(lines[3:19]):
        r, g, b = [int(x) for x in line.split()]
        if i == 0:
            out.append(line)  # transparent colour stays
            continue
        h, l, s = colorsys.rgb_to_hls(r/255, g/255, b/255)
        # Pull every colour toward the dream hue and lift it slightly, keeping light and dark.
        h = (h * 0.25 + target_hue * 0.75)
        s = min(1.0, s * 0.6 + sat)
        l = min(0.95, l * 0.9 + 0.08)
        r2, g2, b2 = colorsys.hls_to_rgb(h, l, s)
        out.append("%d %d %d" % (round(r2*255), round(g2*255), round(b2*255)))
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    open(dst, "w").write("\r\n".join(out) + "\r\n")

species_out = ["// Pokémon Dreamwake: Dream forms. Generated by gen_dream_forms.py (project files, dream-realm/).",
               "// Each copies its base species (stats and sprites) with a dream palette, new typing and new moves.", ""]
learn_out = ["", "// Pokémon Dreamwake: Dream forms (base learnset plus dream moves).", ""]
gfx_out = ["", "// Pokémon Dreamwake Dream forms: dream palettes over the base sprites"]
const_out = []
bases = [f[0] for f in FORMS]

for base, name, types, abilities, extra, desc in FORMS:
    entry = find_entry(base)
    e = entry.replace("[SPECIES_%s] =" % base, "[SPECIES_%s_DREAM] =" % base, 1)
    e = re.sub(r"\.types = MON_TYPES\([^)]*\),", ".types = MON_TYPES(%s)," % types, e, count=1)
    if abilities:
        e = re.sub(r"\.abilities = \{[^}]*\},", ".abilities = { %s }," % abilities, e, count=1)
    e = e.replace(".palette = gMonPalette_%s," % name, ".palette = gMonPalette_%sDream," % name)
    e = e.replace(".shinyPalette = gMonShinyPalette_%s," % name, ".shinyPalette = gMonShinyPalette_%sDream," % name)
    e = e.replace(".levelUpLearnset = s%sLevelUpLearnset," % name, ".levelUpLearnset = s%sDreamLevelUpLearnset," % name)
    e = re.sub(r"\n\s*\.(eggMoveLearnset|formSpeciesIdTable|formChangeTable) = [^\n]*", "", e)
    e = re.sub(r"\.description = COMPOUND_STRING\((.*?)\),\n", lambda m: ".description = COMPOUND_STRING(\n" +
               "\n".join('            "%s%s"' % (d, "\\n" if i < len([x for x in desc if x]) - 1 else "") for i, d in enumerate([x for x in desc if x])) + "),\n", e, count=1, flags=re.S)
    for b in bases:
        e = re.sub(r"(EVO_\w+, [^,]+, )SPECIES_%s\b" % b, r"\1SPECIES_%s_DREAM" % b, e)
    # Dream forms have no overworld follower sprite of their own: drop the OVERWORLD(...) block.
    e = re.sub(r"\n        OVERWORLD\(\n.*?\n        \)", "", e, flags=re.S)
    species_out.append(e)

    moves = find_learnset(name)
    have = {mv for _, mv in moves}
    for lv, mv in extra:
        if mv not in have:
            moves.append((lv, mv))
    moves.sort(key=lambda x: x[0])
    learn_out.append("static const struct LevelUpMove s%sDreamLevelUpLearnset[] = {" % name)
    learn_out += ["    LEVEL_UP_MOVE(%2d, %s)," % (lv, mv) for lv, mv in moves]
    learn_out += ["    LEVEL_UP_END", "};", ""]

    folder = base.lower()
    dream_palette("graphics/pokemon/%s/normal.pal" % folder, "graphics/pokemon/%s/dream/normal.pal" % folder, 0.75, 0.25)
    dream_palette("graphics/pokemon/%s/normal.pal" % folder, "graphics/pokemon/%s/dream/shiny.pal" % folder, 0.50, 0.30)
    gfx_out.append('    const u16 gMonPalette_%sDream[] = INCGFX_U16("graphics/pokemon/%s/dream/normal.pal", ".gbapal");' % (name, folder))
    gfx_out.append('    const u16 gMonShinyPalette_%sDream[] = INCGFX_U16("graphics/pokemon/%s/dream/shiny.pal", ".gbapal");' % (name, folder))
    const_out.append("    SPECIES_%s_DREAM," % base)

open(os.path.join(SPECIES_INFO_DIR, "dreamwake_dream_forms.h"), "w").write("\n".join(species_out))
open("src/data/pokemon/level_up_learnsets/dreamwake_dream_forms.h", "w").write("\n".join(learn_out).lstrip("\n"))
open("/tmp/dream_gfx.txt", "w").write("\n".join(gfx_out) + "\n")
open("/tmp/dream_consts.txt", "w").write("\n".join(const_out) + "\n")
print("ok")
