#include "global.h"
#include "dream_realm.h"
#include "event_data.h"
#include "field_player_avatar.h"
#include "fieldmap.h"
#include "fpmath.h"
#include "palette.h"
#include "constants/maps.h"

// Pokémon Dreamwake: the Dream Realm.
// The Lucid Lens opens a rift at night when you stand on (or next to) one of these spots.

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
};

// Every map that belongs to the Dream Realm.
static const u16 sDreamMaps[] =
{
    MAP_DREAM_WHISPERING_WOODS,
};

// Dream maps are always tinted violet, whatever the clock says.
#define TINT_DREAM Q_8_8(0.62) | Q_8_8(0.50) << 8 | Q_8_8(0.86) << 16
const struct BlendSettings gDreamRealmBlend = {.coeff = 10, .blendColor = TINT_DREAM, .isTint = TRUE};

static u16 GetCurrentMap(void)
{
    return (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
}

bool32 IsInDreamRealm(void)
{
    u32 i;
    u16 map = GetCurrentMap();

    for (i = 0; i < ARRAY_COUNT(sDreamMaps); i++)
    {
        if (sDreamMaps[i] == map)
            return TRUE;
    }
    return FALSE;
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
