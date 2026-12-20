# Pokémon Dreamwake: builds the four later dreams of the Dream Realm (step 5).
# Run from the repo root once. Writes maps, scripts, encounters, trainers, flags and rifts.
import json, re, os
R = lambda p: open(p).read()
def W(p, s):
    os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'w').write(s)
def sub1(p, old, new):
    s = R(p); assert s.count(old) == 1, (p, old[:60]); W(p, s.replace(old, new))

# ---------- dreams ----------
D = [
 dict(key='SUNDIAL', name='DreamFirstSundial', id='MAP_DREAM_FIRST_SUNDIAL', src='Route111',
      rift=('MAP_ROUTE111', 29, 88), riftc='DREAM_RIFT_DESERT_RUINS', music='MUS_SEALED_CHAMBER',
      flag='FLAG_DREAM_SUNDIAL_COMPLETE', flagv='0x23', hidden=('FLAG_HIDDEN_ITEM_DREAM_SUNDIAL_STAR_PIECE', 0x8F, 'ITEM_STAR_PIECE', 33, 93, 3),
      gate='goto_if_unset FLAG_BADGE04_GET, DreamRealm_EventScript_RiftTooDeep'),
 dict(key='WARD', name='DreamLanternWard', id='MAP_DREAM_LANTERN_WARD', src='Route119_WeatherInstitute_2F',
      rift=('MAP_ROUTE119_WEATHER_INSTITUTE_2F', 7, 6), riftc='DREAM_RIFT_SLEEP_INSTITUTE', music='MUS_ABANDONED_SHIP',
      flag='FLAG_DREAM_WARD_COMPLETE', flagv='0x24', hidden=('FLAG_HIDDEN_ITEM_DREAM_WARD_DREAM_BALL', 0x90, 'ITEM_DREAM_BALL', 18, 10, 3),
      gate='goto_if_unset FLAG_BADGE05_GET, DreamRealm_EventScript_RiftTooDeep'),
 dict(key='SAINT', name='DreamSaintsDream', id='MAP_DREAM_SAINTS_DREAM', src='Route120',
      rift=('MAP_ROUTE120', 36, 90), riftc='DREAM_RIFT_DOZECUB_SHRINE', music='MUS_SOOTOPOLIS',
      flag='FLAG_DREAM_SAINT_COMPLETE', flagv='0x25', hidden=('FLAG_HIDDEN_ITEM_DREAM_SAINT_BIG_MUSHROOM', 0x91, 'ITEM_BIG_MUSHROOM', 20, 93, 5),
      gate='goto_if_unset FLAG_BADGE06_GET, DreamRealm_EventScript_RiftTooDeep'),
 dict(key='FIELDS', name='DreamFieldsOfRest', id='MAP_DREAM_FIELDS_OF_REST', src='MtPyre_Summit',
      rift=('MAP_MT_PYRE_SUMMIT', 23, 9), riftc='DREAM_RIFT_MT_PYRE_SUMMIT', music='MUS_MT_PYRE',
      flag='FLAG_DREAM_FIELDS_COMPLETE', flagv='0x26', hidden=('FLAG_HIDDEN_ITEM_DREAM_FIELDS_REVIVE', 0x92, 'ITEM_REVIVE', 30, 18, 3),
      gate='goto_if_lt VAR_MT_PYRE_STATE, 1, DreamRealm_EventScript_RiftTooDeep'),
]

def obj(gfx, x, y, elev, script, move='MOVEMENT_TYPE_FACE_DOWN', ttype='TRAINER_TYPE_NONE', sight='0', flag='0', lid=None):
    o = {}
    if lid: o['local_id'] = lid
    o.update({'graphics_id': gfx, 'x': x, 'y': y, 'elevation': elev, 'movement_type': move,
              'movement_range_x': 0, 'movement_range_y': 0, 'trainer_type': ttype,
              'trainer_sight_or_berry_tree_id': sight, 'script': script, 'flag': flag})
    return o
RIFT = 'OBJ_EVENT_GFX_DREAM_RIFT'; PILLOW = 'OBJ_EVENT_GFX_DREAM_PILLOW'; STONE = 'OBJ_EVENT_GFX_DREAM_STONE_BLOCK'; CLOCK = 'OBJ_EVENT_GFX_DREAM_CLOCK'
RS = 'DreamRealm_EventScript_RiftObject'; NOP = 'DreamRealm_EventScript_DreamObject'
OBJS = {
 'SUNDIAL': [obj(RIFT, 28, 89, 3, RS), obj(CLOCK, 29, 86, 3, NOP),
             obj(STONE, 27, 91, 3, NOP), obj(STONE, 31, 91, 3, NOP), obj(PILLOW, 22, 83, 3, NOP),
             obj('OBJ_EVENT_GFX_HIKER', 24, 88, 3, 'DreamFirstSundial_EventScript_Dustin', 'MOVEMENT_TYPE_FACE_RIGHT', 'TRAINER_TYPE_NORMAL', '4'),
             obj('OBJ_EVENT_GFX_EXPERT_M', 31, 94, 3, 'DreamFirstSundial_EventScript_Keeper', 'MOVEMENT_TYPE_FACE_UP', lid='LOCALID_DREAM_SUNDIAL_KEEPER')],
 'WARD':    [obj(RIFT, 7, 5, 3, RS), obj(CLOCK, 9, 2, 3, NOP), obj(PILLOW, 3, 3, 3, NOP), obj(PILLOW, 16, 3, 3, NOP),
             obj('OBJ_EVENT_GFX_PSYCHIC_M', 16, 8, 3, 'DreamLanternWard_EventScript_Noel', 'MOVEMENT_TYPE_FACE_LEFT', 'TRAINER_TYPE_NORMAL', '3'),
             obj('OBJ_EVENT_GFX_NURSE', 2, 9, 3, 'DreamLanternWard_EventScript_Bandwisp', 'MOVEMENT_TYPE_FACE_RIGHT', flag='FLAG_DREAM_WARD_BANDWISP', lid='LOCALID_DREAM_WARD_BANDWISP'),
             obj('OBJ_EVENT_GFX_GIRL_2', 11, 3, 3, 'DreamLanternWard_EventScript_Wren', 'MOVEMENT_TYPE_LOOK_AROUND', lid='LOCALID_DREAM_WARD_WREN')],
 'SAINT':   [obj(RIFT, 35, 91, 3, RS), obj(CLOCK, 37, 90, 3, NOP), obj(PILLOW, 21, 88, 5, NOP), obj(PILLOW, 23, 88, 5, NOP),
             obj('OBJ_EVENT_GFX_HIKER', 28, 91, 5, 'DreamSaintsDream_EventScript_Oren', 'MOVEMENT_TYPE_FACE_LEFT', 'TRAINER_TYPE_NORMAL', '4'),
             obj('OBJ_EVENT_GFX_SPECIES(DOZECUB)', 22, 89, 5, 'DreamSaintsDream_EventScript_Saint', 'MOVEMENT_TYPE_FACE_DOWN', lid='LOCALID_DREAM_SAINT_DOZECUB')],
 'FIELDS':  [obj(RIFT, 22, 9, 3, RS), obj(STONE, 21, 15, 3, NOP), obj(STONE, 25, 15, 3, NOP), obj(PILLOW, 20, 3, 3, NOP), obj(PILLOW, 26, 3, 3, NOP),
             obj('OBJ_EVENT_GFX_HEX_MANIAC', 20, 11, 3, 'DreamFieldsOfRest_EventScript_Vesna', 'MOVEMENT_TYPE_FACE_RIGHT', 'TRAINER_TYPE_NORMAL', '3'),
             obj('OBJ_EVENT_GFX_OLD_WOMAN', 23, 5, 3, 'DreamFieldsOfRest_EventScript_Mira', 'MOVEMENT_TYPE_FACE_DOWN', lid='LOCALID_DREAM_FIELDS_MIRA')],
}

for d in D:
    src = json.load(open(f"data/maps/{d['src']}/map.json"))
    m = {'id': d['id'], 'name': d['name'], 'layout': src['layout'], 'music': d['music'],
         'region': src.get('region', 'REGION_HOENN'), 'region_map_section': src['region_map_section'],
         'requires_flash': False, 'weather': 'WEATHER_FOG_HORIZONTAL', 'map_type': 'MAP_TYPE_ROUTE',
         'allow_cycling': False, 'allow_escaping': False, 'allow_running': True, 'show_map_name': False,
         'battle_scene': 'MAP_BATTLE_SCENE_NORMAL', 'connections': None, 'object_events': OBJS[d['key']],
         'warp_events': [], 'coord_events': [],
         'bg_events': [{'type': 'hidden_item', 'x': d['hidden'][3], 'y': d['hidden'][4], 'elevation': d['hidden'][5],
                        'item': d['hidden'][2], 'flag': d['hidden'][0]}]}
    if 'region' not in src: del m['region']
    W(f"data/maps/{d['name']}/map.json", json.dumps(m, indent=2, ensure_ascii=False) + '\n')

# Whispering Woods gets a rift to wake at and a couple of the user's dream objects too
p = 'data/maps/DreamWhisperingWoods/map.json'; m = json.load(open(p))
if not any(o['graphics_id'] == RIFT for o in m['object_events']):
    m['object_events'] += [obj(RIFT, 33, 8, 3, RS), obj(PILLOW, 32, 5, 3, NOP), obj(STONE, 42, 9, 3, NOP)]
    W(p, json.dumps(m, indent=2, ensure_ascii=False) + '\n')

# map groups + script includes
p = 'data/maps/map_groups.json'; s = R(p)
if 'DreamFirstSundial' not in s:
    s = s.replace('    "DreamWhisperingWoods"\n', '    "DreamWhisperingWoods",\n' + ',\n'.join(f'    "{d["name"]}"' for d in D) + '\n', 1)
    W(p, s)
p = 'data/event_scripts.s'; s = R(p)
if 'DreamFirstSundial' not in s:
    i = s.index('\t.include "data/maps/DreamWhisperingWoods/scripts.inc"'); j = s.index('\n', i) + 1
    s = s[:j] + ''.join(f'\t.include "data/maps/{d["name"]}/scripts.inc"\n' for d in D) + s[j:]
    W(p, s)

# ---------- constants ----------
W('include/constants/dream_realm.h', '''#ifndef GUARD_CONSTANTS_DREAM_REALM_H
#define GUARD_CONSTANTS_DREAM_REALM_H

// Pokémon Dreamwake: the Dream Realm.
// A rift is a spot in the real world where the Lucid Lens opens a dream at night.
// VAR_DREAM_RIFT remembers which rift you came through, so waking up puts you back there.
#define DREAM_RIFT_NONE             0
#define DREAM_RIFT_PETALBURG_WOODS  1 // Whispering Woods (after badge 1)
#define DREAM_RIFT_DESERT_RUINS     2 // The First Sundial (badge 4)
#define DREAM_RIFT_SLEEP_INSTITUTE  3 // The Lantern Ward (badge 5)
#define DREAM_RIFT_DOZECUB_SHRINE   4 // The Saint's Dream (badge 6)
#define DREAM_RIFT_MT_PYRE_SUMMIT   5 // Fields of Rest (after the orbs are stolen)
#define DREAM_RIFT_COUNT            6

#endif // GUARD_CONSTANTS_DREAM_REALM_H
''')

p = 'include/constants/flags.h'; s = R(p)
newf = {'0x023': ('FLAG_DREAM_SUNDIAL_COMPLETE', "Dreamwake: you met the Sundial Keeper in The First Sundial dream"),
        '0x024': ('FLAG_DREAM_WARD_COMPLETE', "Dreamwake: you met Wren in The Lantern Ward dream"),
        '0x025': ('FLAG_DREAM_SAINT_COMPLETE', "Dreamwake: Dozecub's dream self gave you Leftovers"),
        '0x026': ('FLAG_DREAM_FIELDS_COMPLETE', "Dreamwake: you met Mira in the Fields of Rest dream"),
        '0x027': ('FLAG_DREAM_WARD_BANDWISP', "Dreamwake: the dream Bandwisp in The Lantern Ward is gone")}
for k, (n, c) in newf.items():
    old = re.search(rf'#define FLAG_UNUSED_{k}\s+0x{int(k,16):X}\b[^\n]*\n', s, re.I)
    assert old, k
    s = s.replace(old.group(0), f'#define {n:<28} 0x{int(k,16):X} // {c}\n')
for d in D:
    n, off = d['hidden'][0], d['hidden'][1]; num = 0x1F4 + off
    old = re.search(rf'#define FLAG_UNUSED_0x{num:03X}\s+0x{num:03X}\b[^\n]*\n', s)
    assert old, hex(num)
    s = s.replace(old.group(0), f'#define {n:<40} (FLAG_HIDDEN_ITEMS_START + 0x{off:X}) // Dreamwake: dream item (0x{num:03X})\n')
W(p, s)

# trainers
p = 'include/constants/opponents.h'
sub1(p, '#define TRAINER_DREAMER_JAMES               858\n',
     '#define TRAINER_DREAMER_JAMES               858\n'
     '#define TRAINER_DREAMER_DUSTIN              859 // The First Sundial\n'
     '#define TRAINER_DREAMER_NOEL                860 // The Lantern Ward\n'
     '#define TRAINER_DREAMER_OREN                861 // The Saint\'s Dream\n'
     '#define TRAINER_DREAMER_VESNA               862 // Fields of Rest\n')
sub1(p, '#define TRAINERS_COUNT_EMERALD     859', '#define TRAINERS_COUNT_EMERALD     863')
sub1(p, 'there is only space for 5 additional trainers', 'there is only space for 1 additional trainer')
IV = 'IVs: 12 HP / 12 Atk / 12 Def / 12 SpA / 12 SpD / 12 Spe'
def tr(const, name, cls, pic, gender, music, mons):
    out = f'\n=== {const} ===\nName: {name}\nClass: {cls}\nPic: {pic}\nGender: {gender}\nMusic: {music}\nDouble Battle: No\nAI: Check Bad Move / Try To Faint / Check Viability\n'
    for sp, lv in mons: out += f'\n{sp}\nLevel: {lv}\n{IV}\n'
    return out
p = 'src/data/trainers.party'; s = R(p)
if 'TRAINER_DREAMER_DUSTIN' not in s:
    s = s.rstrip('\n') + '\n' + tr('TRAINER_DREAMER_DUSTIN', 'DUSTIN', 'Ruin Maniac', 'Ruin Maniac', 'Male', 'Hiker',
            [('Baltoy-Dream', 31), ('Gnomon', 32), ('Sigilyph', 33)]) \
        + tr('TRAINER_DREAMER_NOEL', 'NOEL', 'Psychic', 'Psychic M', 'Male', 'Intense',
            [('Drowzee', 33), ('Pillowisp', 34), ('Whismur-Dream', 34), ('Hypno', 36)]) \
        + tr('TRAINER_DREAMER_OREN', 'OREN', 'Hiker', 'Hiker', 'Male', 'Hiker',
            [('Munchlax-Dream', 37), ('Vigoroth-Dream', 38), ('Snorlax-Dream', 40)]) \
        + tr('TRAINER_DREAMER_VESNA', 'VESNA', 'Hex Maniac', 'Hex Maniac', 'Female', 'Suspicious',
            [('Pillowisp', 43), ('Chimecho-Dream', 44), ('Dreamveil', 45), ('Musharna', 46)])
    W(p, s)

# ---------- C: rifts, dream maps, ward encounters ----------
p = 'src/dream_realm.c'; s = R(p)
s = s.replace('''    [DREAM_RIFT_PETALBURG_WOODS] = {MAP_PETALBURG_WOODS, 34, 9},
};''', '''    [DREAM_RIFT_PETALBURG_WOODS] = {MAP_PETALBURG_WOODS, 34, 9},
    // Just outside the sealed door of the Desert Ruins.
    [DREAM_RIFT_DESERT_RUINS]    = {MAP_ROUTE111, 29, 88},
    // Between the beds of the old ward, Sleep Research Institute 2F.
    [DREAM_RIFT_SLEEP_INSTITUTE] = {MAP_ROUTE119_WEATHER_INSTITUTE_2F, 7, 6},
    // Beside Dozecub's shrine on Route 120.
    [DREAM_RIFT_DOZECUB_SHRINE]  = {MAP_ROUTE120, 36, 90},
    // At the top of Mt. Pyre, below the old couple.
    [DREAM_RIFT_MT_PYRE_SUMMIT]  = {MAP_MT_PYRE_SUMMIT, 23, 9},
};''')
s = s.replace('''    MAP_DREAM_WHISPERING_WOODS,
};''', '''    MAP_DREAM_WHISPERING_WOODS,
    MAP_DREAM_FIRST_SUNDIAL,
    MAP_DREAM_LANTERN_WARD,
    MAP_DREAM_SAINTS_DREAM,
    MAP_DREAM_FIELDS_OF_REST,
};''')
if 'DreamRealm_IsWildTile' not in s:
    s = s.replace('#include "constants/maps.h"', '#include "constants/maps.h"\n#include "constants/metatile_behaviors.h"')
    s += '''
// The Lantern Ward copies an indoor floor with no grass, so in that dream
// every plain floor tile can hold a wild Pokémon.
bool32 DreamRealm_IsWildTile(u32 metatileBehavior)
{
    return GetCurrentMap() == MAP_DREAM_LANTERN_WARD && metatileBehavior == MB_NORMAL;
}
'''
W(p, s)
p = 'include/dream_realm.h'; s = R(p)
if 'DreamRealm_IsWildTile' not in s:
    s = s.replace('u32 GetDreamRiftAtPlayer(void);', 'u32 GetDreamRiftAtPlayer(void);\nbool32 DreamRealm_IsWildTile(u32 metatileBehavior);')
    W(p, s)
assert 'DreamRealm_IsWildTile' in R(p)
p = 'src/wild_encounter.c'; s = R(p)
if 'DreamRealm_IsWildTile' not in s:
    s = s.replace('        if (MetatileBehavior_IsLandWildEncounter(curMetatileBehavior) == TRUE)\n',
                  '        if (MetatileBehavior_IsLandWildEncounter(curMetatileBehavior) == TRUE || DreamRealm_IsWildTile(curMetatileBehavior))\n', 1)
    s = s.replace('        if (MetatileBehavior_IsLandWildEncounter(MapGridGetMetatileBehaviorAt(x, y)) == TRUE)\n',
                  '        if (MetatileBehavior_IsLandWildEncounter(MapGridGetMetatileBehaviorAt(x, y)) == TRUE || DreamRealm_IsWildTile(MapGridGetMetatileBehaviorAt(x, y)))\n', 1)
    s = s.replace('#include "global.h"\n', '#include "global.h"\n#include "dream_realm.h"\n', 1)
    assert s.count('DreamRealm_IsWildTile') == 2
    W(p, s)

# ---------- wild encounters ----------
p = 'src/data/wild_encounters.json'; s = R(p)
j = json.loads(s)
RATES = None
def mons(lst): return [{'min_level': a, 'max_level': b, 'species': 'SPECIES_' + sp} for sp, a, b in lst]
TAB = {
 'SUNDIAL': [('GNOMON',30,32),('BALTOY_DREAM',30,32),('SIGILYPH',31,33),('GNOMON',32,34),('BALTOY',31,33),('BALTOY_DREAM',32,34),
             ('SIGILYPH',33,34),('CLAYDOL_DREAM',34,34),('SUNDIALITH',34,34),('GNOMON',34,34),('CLAYDOL_DREAM',34,34),('SUNDIALITH',34,34)],
 'WARD':    [('PILLOWISP',32,34),('WHISMUR_DREAM',32,34),('DROWZEE',33,35),('BANDWISP',33,35),('PILLOWISP',34,36),('HYPNO',35,36),
             ('LOUDRED_DREAM',35,36),('DROWZEE',35,36),('MUNNA',34,36),('HYPNO',36,36),('EXPLOUD_DREAM',36,36),('DREAMVEIL',36,36)],
 'SAINT':   [('SNOWSY',36,38),('VIGOROTH_DREAM',36,38),('MUNCHLAX',37,39),('MUNCHLAX_DREAM',37,39),('SNOWSY',38,40),('LOUDRED_DREAM',38,40),
             ('SNORLAX_DREAM',38,40),('DOZECUB',36,38),('HIBERMOUSE',39,40),('SLAKING_DREAM',40,40),('SNORLAX_DREAM',40,40),('DOZECUB',38,38)],
 'FIELDS':  [('PILLOWISP',42,44),('CHIMECHO_DREAM',42,44),('MUNNA',43,45),('CHINGLING_DREAM',42,44),('DREAMVEIL',44,46),('HYPNO',44,46),
             ('MUSHARNA',45,46),('CLAYDOL_DREAM',45,46),('DREAMVEIL',45,46),('CHIMECHO_DREAM',46,46),('MUSHARNA',46,46),('SLAKING_DREAM',46,46)],
}
for g in j['wild_encounter_groups']:
    if g.get('label') != 'gWildMonHeaders': continue
    enc = g['encounters']
    labels = [e['base_label'] for e in enc]
    for e in enc:
        if e['base_label'] == 'gDreamWhisperingWoods':
            ms = e['land_mons']['mons']
            for i in (3, 9): assert ms[i]['species'] == 'SPECIES_SLAKOTH'; ms[i]['species'] = 'SPECIES_SLAKOTH_DREAM'
            assert ms[10]['species'] == 'SPECIES_VIGOROTH'; ms[10]['species'] = 'SPECIES_VIGOROTH_DREAM'
    k = labels.index('gDreamWhisperingWoods') + 1
    for d in D:
        lab = 'g' + d['name']
        if lab in labels: continue
        enc.insert(k, {'map': d['id'], 'base_label': lab, 'land_mons': {'encounter_rate': 15 if d['key'] == 'WARD' else 20, 'mons': mons(TAB[d['key']])}}); k += 1
W(p, json.dumps(j, indent=2, ensure_ascii=False) + '\n')
print('ok')
