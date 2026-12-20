# Pokémon Dreamwake: The Matron's Daughter, the last (postgame) dream. Run once from the repo root.
import json, re, os
R=lambda p: open(p).read()
def W(p,s):
    os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w').write(s)
def sub1(p,old,new):
    s=R(p); assert s.count(old)==1,(p,old[:70]); W(p,s.replace(old,new))
def obj(gfx,x,y,elev,script,move='MOVEMENT_TYPE_FACE_DOWN',ttype='TRAINER_TYPE_NONE',sight='0',flag='0',lid=None):
    o={}
    if lid: o['local_id']=lid
    o.update({'graphics_id':gfx,'x':x,'y':y,'elevation':elev,'movement_type':move,'movement_range_x':0,'movement_range_y':0,
              'trainer_type':ttype,'trainer_sight_or_berry_tree_id':sight,'script':script,'flag':flag})
    return o

# constants
sub1('include/constants/dream_realm.h','#define DREAM_RIFT_COUNT            6',
     "#define DREAM_RIFT_LETHE_CLINIC     6 // The Matron's Daughter (postgame, after Circadra)\n#define DREAM_RIFT_COUNT            7")
s=R('include/constants/flags.h')
for k,(n,c) in {0x28:('FLAG_HIDE_SANCTUARY_CLINIC',"Dreamwake: Lethe and her daughter at the Lullaby Sanctuary clinic (shown after the game is cleared)"),
                0x29:('FLAG_DREAM_MATRON_COMPLETE',"Dreamwake: you led Lethe's daughter out of The Matron's Daughter dream"),
                0x2A:('FLAG_RECEIVED_MATRON_REWARD',"Dreamwake: Lethe gave you the Shiny Charm")}.items():
    m=re.search(rf'#define FLAG_UNUSED_0x{k:03X}\s+0x{k:X}\b[^\n]*\n',s); assert m,k
    s=s.replace(m.group(0),f'#define {n:<28} 0x{k:X} // {c}\n')
m=re.search(r'#define FLAG_UNUSED_0x287\s+0x287\b[^\n]*\n',s); assert m
s=s.replace(m.group(0),'#define FLAG_HIDDEN_ITEM_DREAM_MATRON_PP_MAX     (FLAG_HIDDEN_ITEMS_START + 0x93) // Dreamwake: dream item (0x287)\n')
W('include/constants/flags.h',s)

p='include/constants/opponents.h'
sub1(p,'#define TRAINER_BRAM_SPIRE                  862\n','#define TRAINER_BRAM_SPIRE                  862\n// Dreamwake: the dreamer in The Matron\'s Daughter (the last free trainer slot).\n#define TRAINER_DREAMER_CALLA               863\n')
sub1(p,'#define TRAINERS_COUNT_EMERALD     863','#define TRAINERS_COUNT_EMERALD     864')
sub1(p,'there is only space for 1 additional trainer before','there is no space for additional trainers before')
p='src/data/trainers.party'; s=R(p)
IV='IVs: 20 HP / 20 Atk / 20 Def / 20 SpA / 20 SpD / 20 Spe'
s=s.rstrip('\n')+'\n\n=== TRAINER_DREAMER_CALLA ===\nName: CALLA\nClass: Psychic\nPic: Psychic F\nGender: Female\nMusic: Intense\nDouble Battle: No\nAI: Check Bad Move / Try To Faint / Check Viability\n'
for sp,lv in [('Musharna',63),('Claydol-Dream',63),('Exploud-Dream',64),('Chimecho-Dream',64),('Slaking-Dream',65),('Snorlax-Dream',66)]:
    s+=f'\n{sp}\nLevel: {lv}\n{IV}\n'
W(p,s)

# C tables
p='src/dream_realm.c'; s=R(p)
sub1(p,'    [DREAM_RIFT_MT_PYRE_SUMMIT]  = {MAP_MT_PYRE_SUMMIT, 23, 9},\n',
     "    [DREAM_RIFT_MT_PYRE_SUMMIT]  = {MAP_MT_PYRE_SUMMIT, 23, 9},\n    // Beside the bed of Lethe's daughter, in the Lullaby Sanctuary's clinic.\n    [DREAM_RIFT_LETHE_CLINIC]    = {MAP_AQUA_HIDEOUT_1F, 11, 9},\n")
sub1(p,'    MAP_DREAM_FIELDS_OF_REST,\n};','    MAP_DREAM_FIELDS_OF_REST,\n    MAP_DREAM_MATRONS_DAUGHTER,\n};')
sub1(p,'''// The Lantern Ward copies an indoor floor with no grass, so in that dream
// every plain floor tile can hold a wild Pokémon.
bool32 DreamRealm_IsWildTile(u32 metatileBehavior)
{
    return GetCurrentMap() == MAP_DREAM_LANTERN_WARD && metatileBehavior == MB_NORMAL;
}''','''// The Lantern Ward and The Matron's Daughter copy indoor floors with no grass,
// so in those dreams every plain floor tile can hold a wild Pokémon.
bool32 DreamRealm_IsWildTile(u32 metatileBehavior)
{
    u16 map = GetCurrentMap();
    return (map == MAP_DREAM_LANTERN_WARD || map == MAP_DREAM_MATRONS_DAUGHTER) && metatileBehavior == MB_NORMAL;
}''')

# dream map
RIFT='OBJ_EVENT_GFX_DREAM_RIFT'; NOP='DreamRealm_EventScript_DreamObject'
m={'id':'MAP_DREAM_MATRONS_DAUGHTER','name':'DreamMatronsDaughter','layout':'LAYOUT_AQUA_HIDEOUT_1F','music':'MUS_SOOTOPOLIS',
   'region':'REGION_HOENN','region_map_section':'MAPSEC_AQUA_HIDEOUT','requires_flash':False,'weather':'WEATHER_FOG_HORIZONTAL',
   'map_type':'MAP_TYPE_ROUTE','allow_cycling':False,'allow_escaping':False,'allow_running':True,'show_map_name':False,
   'battle_scene':'MAP_BATTLE_SCENE_NORMAL','connections':None,
   'object_events':[
     obj(RIFT,10,9,3,'DreamMatronsDaughter_EventScript_Rift'),
     obj('OBJ_EVENT_GFX_DREAM_CLOCK',13,6,3,NOP),
     obj('OBJ_EVENT_GFX_DREAM_PILLOW',3,9,3,NOP),
     obj('OBJ_EVENT_GFX_DREAM_PILLOW',25,21,3,NOP),
     obj('OBJ_EVENT_GFX_DREAM_STONE_BLOCK',3,17,4,NOP),
     obj('OBJ_EVENT_GFX_PSYCHIC_M',24,14,3,'DreamMatronsDaughter_EventScript_Calla','MOVEMENT_TYPE_FACE_UP','TRAINER_TYPE_NORMAL','3'),
     obj('OBJ_EVENT_GFX_LETHE_DAUGHTER',24,26,3,'DreamMatronsDaughter_EventScript_Willa','MOVEMENT_TYPE_LOOK_AROUND',flag='FLAG_TEMP_11',lid='LOCALID_DREAM_MATRON_WILLA'),
     obj('OBJ_EVENT_GFX_LETHE_DAUGHTER',11,10,3,'DreamMatronsDaughter_EventScript_WillaFollowing','MOVEMENT_TYPE_FACE_UP',flag='FLAG_TEMP_12',lid='LOCALID_DREAM_MATRON_WILLA_AT_RIFT'),
   ],
   'warp_events':[],'coord_events':[],
   'bg_events':[{'type':'hidden_item','x':3,'y':21,'elevation':3,'item':'ITEM_PP_MAX','flag':'FLAG_HIDDEN_ITEM_DREAM_MATRON_PP_MAX'}]}
W('data/maps/DreamMatronsDaughter/map.json',json.dumps(m,indent=2,ensure_ascii=False)+'\n')
p='data/maps/map_groups.json'; s=R(p)
if 'DreamMatronsDaughter' not in s:
    sub1(p,'    "DreamFieldsOfRest"\n','    "DreamFieldsOfRest",\n    "DreamMatronsDaughter"\n')
p='data/event_scripts.s'; s=R(p)
if 'DreamMatronsDaughter' not in s:
    i=s.index('\t.include "data/maps/DreamFieldsOfRest/scripts.inc"'); j=s.index('\n',i)+1
    W(p,s[:j]+'\t.include "data/maps/DreamMatronsDaughter/scripts.inc"\n'+s[j:])

# the real clinic: Lethe and her sleeping daughter in the Lullaby Sanctuary (Aqua Hideout 1F), postgame
p='data/maps/AquaHideout_1F/map.json'; d=json.load(open(p))
if not any(o['graphics_id']=='OBJ_EVENT_GFX_LETHE_DAUGHTER' for o in d['object_events']):
    d['object_events']+= [obj('OBJ_EVENT_GFX_ARCHIE',12,9,3,'AquaHideout_1F_EventScript_Lethe','MOVEMENT_TYPE_FACE_LEFT',flag='FLAG_HIDE_SANCTUARY_CLINIC',lid='LOCALID_SANCTUARY_LETHE'),
                          obj('OBJ_EVENT_GFX_LETHE_DAUGHTER',11,9,3,'AquaHideout_1F_EventScript_Willa','MOVEMENT_TYPE_FACE_DOWN',flag='FLAG_HIDE_SANCTUARY_CLINIC',lid='LOCALID_SANCTUARY_WILLA')]
    W(p,json.dumps(d,indent=2,ensure_ascii=False)+'\n')

# wild table
p='src/data/wild_encounters.json'; j=json.load(open(p))
T=[('HYPNO',62,64),('MUSHARNA',62,64),('DREAMVEIL',62,64),('SOMNIMOTH',62,64),('SLAKING_DREAM',63,65),('EXPLOUD_DREAM',63,65),
   ('CLAYDOL_DREAM',64,66),('CHIMECHO_DREAM',64,66),('SNORLAX',64,66),('HYPNO',65,66),('SNORLAX_DREAM',66,66),('MUSHARNA',66,66)]
for g in j['wild_encounter_groups']:
    if g.get('label')!='gWildMonHeaders': continue
    labels=[e['base_label'] for e in g['encounters']]
    if 'gDreamMatronsDaughter' not in labels:
        k=labels.index('gDreamFieldsOfRest')+1
        g['encounters'].insert(k,{'map':'MAP_DREAM_MATRONS_DAUGHTER','base_label':'gDreamMatronsDaughter','land_mons':{'encounter_rate':15,
            'mons':[{'min_level':a,'max_level':b,'species':'SPECIES_'+sp} for sp,a,b in T]}})
W(p,json.dumps(j,indent=2,ensure_ascii=False)+'\n')
print('ok')
