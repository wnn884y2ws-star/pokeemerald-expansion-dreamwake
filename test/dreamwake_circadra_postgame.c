#include "global.h"
#include "dreamwake_cycle.h"
#include "event_data.h"
#include "pokemon.h"
#include "test/overworld_script.h"
#include "test/test.h"
#include "constants/event_objects.h"
#include "constants/maps.h"
#include "constants/moves.h"
#include "constants/vars.h"

// Pokémon Dreamwake: the postgame Circadra on top of the Sundial Spire
// (data/maps/SkyPillar_Top/scripts.inc).

static void SetCycleState(u32 choice, u32 skyPillarState)
{
    VarSet(VAR_DREAMWAKE_LEGEND_CHOICE, choice);
    VarSet(VAR_SKY_PILLAR_STATE, skyPillarState);
}

TEST("Postgame Circadra shows its Day or Night Form on the overworld")
{
    u32 choice = 0, expected = 0;
    // The broken cycle forces the clock, which makes the time of day testable.
    PARAMETRIZE { choice = DREAMWAKE_CHOICE_SOMNYX;   expected = OBJ_EVENT_GFX_CIRCADRA_DAY; }
    PARAMETRIZE { choice = DREAMWAKE_CHOICE_VIGILION; expected = OBJ_EVENT_GFX_CIRCADRA_NIGHT; }

    SetCycleState(choice, 0);
    VarSet(VAR_OBJ_GFX_ID_0, 0);
    RUN_OVERWORLD_SCRIPT(
        call SkyPillar_Top_EventScript_SetCircadraFormGfx;
    );
    EXPECT_EQ(VarGet(VAR_OBJ_GFX_ID_0), expected);
    SetCycleState(DREAMWAKE_CHOICE_NONE, 0);
}

TEST("Wild Lv70 Circadra doesn't know Moonlight")
{
    u32 species = 0, i;
    struct Pokemon mon;
    PARAMETRIZE { species = SPECIES_CIRCADRA_DAY; }
    PARAMETRIZE { species = SPECIES_CIRCADRA_NIGHT; }

    CreateMon(&mon, species, 70, 0, OTID_STRUCT_PLAYER_ID);
    for (i = 0; i < MAX_MON_MOVES; i++)
        EXPECT_NE(GetMonData(&mon, MON_DATA_MOVE1 + i), MOVE_MOONLIGHT);
}

// Battle tests run as recorded battles, which never take the overworld's
// weather, so this checks the rule that battle_util.c uses to skip it.
TEST("Only the Sundial Spire's outside and top ignore the clash weather")
{
    u32 map = 0, expected = 0;
    PARAMETRIZE { map = MAP_SKY_PILLAR_OUTSIDE; expected = TRUE; }
    PARAMETRIZE { map = MAP_SKY_PILLAR_TOP;     expected = TRUE; }
    PARAMETRIZE { map = MAP_SKY_PILLAR_1F;      expected = FALSE; }
    PARAMETRIZE { map = MAP_SOOTOPOLIS_CITY;    expected = FALSE; }

    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(map);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(map);
    EXPECT_EQ(IsOnSundialSpire(), expected);
}
