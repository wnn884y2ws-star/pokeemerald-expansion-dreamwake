#include "global.h"
#include "dream_realm.h"
#include "event_data.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "fpmath.h"
#include "palette.h"
#include "pokedex.h"
#include "constants/flags.h"
#include "constants/maps.h"
#include "constants/metatile_behaviors.h"
#include "constants/pokedex.h"

// Pokémon Dreamwake: the Dream Realm.
// The Lucid Lens opens a rift at night when you stand next to one of these spots.
// Each spot has a visible rift object in the real map (OBJ_EVENT_GFX_DREAM_RIFT).

struct DreamRift
{
    u16 map;  // MAP_* constant of the real place
    s16 x;
    s16 y;
};

static const struct DreamRift sDreamRifts[DREAM_RIFT_COUNT] =
{
    [DREAM_RIFT_NONE]            = {MAP_UNDEFINED, 0, 0},
    // The flower clearing where Fern fell asleep picking berries.
    [DREAM_RIFT_PETALBURG_WOODS] = {MAP_PETALBURG_WOODS, 34, 9},
    // Just outside the sealed door of the Desert Ruins.
    [DREAM_RIFT_DESERT_RUINS]    = {MAP_ROUTE111, 27, 88},
    // Between the beds of the old ward, Sleep Research Institute 2F.
    [DREAM_RIFT_SLEEP_INSTITUTE] = {MAP_ROUTE119_WEATHER_INSTITUTE_2F, 6, 4},
    // Beside Dozecub's shrine on Route 120.
    [DREAM_RIFT_DOZECUB_SHRINE]  = {MAP_ROUTE120, 35, 87},
    // At the top of Mt. Pyre, below the old couple.
    [DREAM_RIFT_MT_PYRE_SUMMIT]  = {MAP_MT_PYRE_SUMMIT, 26, 9},
    // Beside the bed of Lethe's daughter, in the Lullaby Sanctuary's clinic.
    [DREAM_RIFT_LETHE_CLINIC]    = {MAP_AQUA_HIDEOUT_1F, 10, 9},
};

// Every map that belongs to the Dream Realm, indexed by DREAM_RIFT_*.
static const u16 sDreamMaps[DREAM_RIFT_COUNT] =
{
    [DREAM_RIFT_NONE]            = MAP_UNDEFINED,
    [DREAM_RIFT_PETALBURG_WOODS] = MAP_DREAM_WHISPERING_WOODS,
    [DREAM_RIFT_DESERT_RUINS]    = MAP_DREAM_FIRST_SUNDIAL,
    [DREAM_RIFT_SLEEP_INSTITUTE] = MAP_DREAM_LANTERN_WARD,
    [DREAM_RIFT_DOZECUB_SHRINE]  = MAP_DREAM_SAINTS_DREAM,
    [DREAM_RIFT_MT_PYRE_SUMMIT]  = MAP_DREAM_FIELDS_OF_REST,
    [DREAM_RIFT_LETHE_CLINIC]    = MAP_DREAM_MATRONS_DAUGHTER,
};

// Completion flag for each Dream, indexed by DREAM_RIFT_*.
static const u16 sDreamCompleteFlags[DREAM_RIFT_COUNT] =
{
    [DREAM_RIFT_NONE]            = 0,
    [DREAM_RIFT_PETALBURG_WOODS] = FLAG_DREAM_WOODS_COMPLETE,
    [DREAM_RIFT_DESERT_RUINS]    = FLAG_DREAM_SUNDIAL_COMPLETE,
    [DREAM_RIFT_SLEEP_INSTITUTE] = FLAG_DREAM_WARD_COMPLETE,
    [DREAM_RIFT_DOZECUB_SHRINE]  = FLAG_DREAM_SAINT_COMPLETE,
    [DREAM_RIFT_MT_PYRE_SUMMIT]  = FLAG_DREAM_FIELDS_COMPLETE,
    [DREAM_RIFT_LETHE_CLINIC]    = FLAG_DREAM_MATRON_COMPLETE,
};

// Dream maps are always tinted violet, whatever the clock says.
#define TINT_DREAM Q_8_8(0.62) | Q_8_8(0.50) << 8 | Q_8_8(0.86) << 16
const struct BlendSettings gDreamRealmBlend = {.coeff = 10, .blendColor = TINT_DREAM, .isTint = TRUE};

static u16 GetCurrentMap(void)
{
    return (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
}

static u32 GetCurrentDreamRift(void)
{
    u32 i;
    u16 map = GetCurrentMap();

    for (i = DREAM_RIFT_NONE + 1; i < DREAM_RIFT_COUNT; i++)
    {
        if (sDreamMaps[i] == map)
            return i;
    }
    return DREAM_RIFT_NONE;
}

static bool32 IsDreamCleared(u32 rift)
{
    return rift > DREAM_RIFT_NONE
        && rift < DREAM_RIFT_COUNT
        && FlagGet(sDreamCompleteFlags[rift]);
}

static u32 CountClearedDreams(void)
{
    u32 i;
    u32 count = 0;

    for (i = DREAM_RIFT_NONE + 1; i < DREAM_RIFT_COUNT; i++)
    {
        if (IsDreamCleared(i))
            count++;
    }
    return count;
}

bool32 IsInDreamRealm(void)
{
    return GetCurrentDreamRift() != DREAM_RIFT_NONE;
}

u32 GetDreamRiftAtPlayer(void)
{
    u32 i;
    s16 x, y;
    u16 map = GetCurrentMap();

    PlayerGetDestCoords(&x, &y);
    x -= MAP_OFFSET;
    y -= MAP_OFFSET;

    for (i = DREAM_RIFT_NONE + 1; i < DREAM_RIFT_COUNT; i++)
    {
        if (sDreamRifts[i].map == map
         && abs(sDreamRifts[i].x - x) <= 1
         && abs(sDreamRifts[i].y - y) <= 1)
            return i;
    }
    return DREAM_RIFT_NONE;
}

// The Lantern Ward and The Matron's Daughter copy indoor floors with no grass,
// so in those dreams every plain floor tile can hold a wild Pokémon.
bool32 DreamRealm_IsWildTile(u32 metatileBehavior)
{
    u16 map = GetCurrentMap();
    return (map == MAP_DREAM_LANTERN_WARD || map == MAP_DREAM_MATRONS_DAUGHTER) && metatileBehavior == MB_NORMAL;
}

// For the rift objects in the real world: VAR_0x8004 = the rift next to the player.
void DreamRealm_GetRiftAtPlayer(void)
{
    gSpecialVar_0x8004 = GetDreamRiftAtPlayer();
}

// Dream Network Fast-Travel: TRUE if the rift in VAR_0x8004 is cleared and at least
// 2 dreams have been cleared in total.
void DreamRealm_CanFastTravelFromRift(void)
{
    gSpecialVar_Result = IsDreamCleared(gSpecialVar_0x8004) && CountClearedDreams() >= 2;
}

// Dream Network Fast-Travel from inside a Dream: sets VAR_0x8004 to the current dream's
// rift ID and VAR_RESULT to TRUE if this dream is cleared and at least 2 dreams are cleared.
void DreamRealm_CanFastTravelInDream(void)
{
    u32 rift = GetCurrentDreamRift();

    if (rift == DREAM_RIFT_NONE)
        rift = VarGet(VAR_DREAM_RIFT);
    gSpecialVar_0x8004 = rift;
    gSpecialVar_Result = IsDreamCleared(rift) && CountClearedDreams() >= 2;
}

// Sets VAR_RESULT to TRUE if the player has caught any stage of the Dream form
// evolutionary line given in VAR_0x8004 (DREAM_FORM_LINE_*).
void DreamRealm_HasCaughtDreamLine(void)
{
    static const u16 sDreamLineDexNums[DREAM_FORM_LINE_COUNT][3] =
    {
        [DREAM_FORM_LINE_SLAKOTH]   = {NATIONAL_DEX_SLAKOTH, NATIONAL_DEX_VIGOROTH, NATIONAL_DEX_SLAKING},
        [DREAM_FORM_LINE_WHISMUR]   = {NATIONAL_DEX_WHISMUR, NATIONAL_DEX_LOUDRED, NATIONAL_DEX_EXPLOUD},
        [DREAM_FORM_LINE_BALTOY]    = {NATIONAL_DEX_BALTOY, NATIONAL_DEX_CLAYDOL, NATIONAL_DEX_NONE},
        [DREAM_FORM_LINE_CHINGLING] = {NATIONAL_DEX_CHINGLING, NATIONAL_DEX_CHIMECHO, NATIONAL_DEX_NONE},
        [DREAM_FORM_LINE_MUNCHLAX]  = {NATIONAL_DEX_MUNCHLAX, NATIONAL_DEX_SNORLAX, NATIONAL_DEX_NONE},
    };
    u32 line = gSpecialVar_0x8004;
    u32 i;

    gSpecialVar_Result = FALSE;
    if (line >= DREAM_FORM_LINE_COUNT)
        return;

    for (i = 0; i < ARRAY_COUNT(sDreamLineDexNums[0]); i++)
    {
        u16 dexNum = sDreamLineDexNums[line][i];
        if (dexNum != NATIONAL_DEX_NONE && GetSetPokedexFlag(dexNum, FLAG_GET_CAUGHT))
        {
            gSpecialVar_Result = TRUE;
            return;
        }
    }
}
