#include "global.h"
#include "overworld.h"
#include "test/test.h"
#include "constants/layouts.h"
#include "constants/maps.h"

// Checks for Mount Gnomon: every ladder on the Ascent leads back the way it
// came, and the extra stage layouts only change colours, never the map.

static const u16 sAscentMaps[] =
{
    MAP_VICTORY_ROAD_1F,
    MAP_VICTORY_ROAD_B1F,
    MAP_VICTORY_ROAD_B2F,
    MAP_EVER_GRANDE_CITY,
};

TEST("Dreamwake Mount Gnomon warps all lead back the way they came")
{
    u32 i, j;

    for (i = 0; i < ARRAY_COUNT(sAscentMaps); i++)
    {
        const struct MapHeader *map = Overworld_GetMapHeaderByGroupAndId(sAscentMaps[i] >> 8, sAscentMaps[i] & 0xFF);

        for (j = 0; j < map->events->warpCount; j++)
        {
            const struct WarpEvent *warp = &map->events->warps[j];
            const struct MapHeader *dest = Overworld_GetMapHeaderByGroupAndId(warp->mapGroup, warp->mapNum);
            const struct WarpEvent *back = &dest->events->warps[warp->warpId];

            EXPECT_EQ((back->mapGroup << 8) | back->mapNum, sAscentMaps[i]);
            EXPECT_EQ(back->warpId, j);
        }
    }
}

TEST("Dreamwake Mount Gnomon stage layouts share their map and change tileset")
{
    const struct MapLayout *base, *stage;
    u16 baseId, stageId;

    PARAMETRIZE { baseId = LAYOUT_VICTORY_ROAD_1F;  stageId = LAYOUT_VICTORY_ROAD_1F_SUMMIT; }
    PARAMETRIZE { baseId = LAYOUT_VICTORY_ROAD_B1F; stageId = LAYOUT_VICTORY_ROAD_B1F_SADDLE; }

    base = GetMapLayout(baseId);
    stage = GetMapLayout(stageId);
    EXPECT_EQ(stage->width, base->width);
    EXPECT_EQ(stage->height, base->height);
    EXPECT(stage->secondaryTileset != base->secondaryTileset);
    EXPECT(stage->secondaryTileset->metatiles == base->secondaryTileset->metatiles);
}
