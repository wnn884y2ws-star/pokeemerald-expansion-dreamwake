#include "global.h"
#include "event_data.h"
#include "item.h"
#include "test/overworld_script.h"
#include "test/test.h"
#include "constants/items.h"

// Checks for Pokémon Dreamwake's Route 120 roadblock: the sleeping Dozecub
// and the Dawn Chime that wakes it (data/maps/Route120/scripts.inc).

TEST("Dawn Chime is a key item")
{
    EXPECT_EQ(GetItemPocket(ITEM_DAWN_CHIME), POCKET_KEY_ITEMS);
    EXPECT_EQ(GetItemImportance(ITEM_DAWN_CHIME), 1);
    EXPECT_EQ(GetItemPrice(ITEM_DAWN_CHIME), 0);
}

#if OW_POKEMON_OBJECT_EVENTS
TEST("Dozecub has its own overworld sprite for the Route 120 blocker")
{
    EXPECT(gSpeciesInfo[SPECIES_DOZECUB].overworldData.images != NULL);
    EXPECT(gSpeciesInfo[SPECIES_DOZECUB].overworldData.images != gSpeciesInfo[SPECIES_NONE].overworldData.images);
}
#endif

TEST("Steven and the faction visitors only wait at Dozecub's shrine between badge 6 and waking it")
{
    u32 badge = 0, woken = 0;
    PARAMETRIZE { badge = FALSE; woken = FALSE; }
    PARAMETRIZE { badge = TRUE;  woken = FALSE; }
    PARAMETRIZE { badge = TRUE;  woken = TRUE; }

    if (badge)
        FlagSet(FLAG_BADGE06_GET);
    else
        FlagClear(FLAG_BADGE06_GET);
    if (woken)
    {
        FlagSet(FLAG_DOZECUB_WOKEN);
        // Waking Dozecub removes Steven and the visitors, which sets their flags.
        FlagSet(FLAG_HIDE_ROUTE_120_STEVEN);
        FlagSet(FLAG_HIDE_ROUTE_120_SHRINE_VISITORS);
    }
    else
    {
        FlagClear(FLAG_DOZECUB_WOKEN);
        FlagClear(FLAG_HIDE_ROUTE_120_STEVEN);
        FlagClear(FLAG_HIDE_ROUTE_120_SHRINE_VISITORS);
    }

    RUN_OVERWORLD_SCRIPT(
        call Route120_EventScript_SetShrineVisitors;
    );

    bool32 visible = badge && !woken;
    EXPECT_EQ(FlagGet(FLAG_HIDE_ROUTE_120_STEVEN), !visible);
    EXPECT_EQ(FlagGet(FLAG_HIDE_ROUTE_120_SHRINE_VISITORS), !visible);
}
