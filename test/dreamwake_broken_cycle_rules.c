#include "global.h"
#include "dreamwake_cycle.h"
#include "event_data.h"
#include "rtc.h"
#include "test/test.h"

// Pokémon Dreamwake: rules for when the day-night cycle is broken (src/dreamwake_cycle.c).

static void SetCycleState(u32 choice, u32 skyPillarState)
{
    VarSet(VAR_DREAMWAKE_LEGEND_CHOICE, choice);
    VarSet(VAR_SKY_PILLAR_STATE, skyPillarState);
}

TEST("The cycle only breaks after the choice and before Circadra's test")
{
    u32 choice = 0, spire = 0, expected = 0;
    PARAMETRIZE { choice = DREAMWAKE_CHOICE_NONE;     spire = 0; expected = BROKEN_CYCLE_NONE; }
    PARAMETRIZE { choice = DREAMWAKE_CHOICE_SOMNYX;   spire = 0; expected = BROKEN_CYCLE_DAYLIGHT; }
    PARAMETRIZE { choice = DREAMWAKE_CHOICE_VIGILION; spire = 0; expected = BROKEN_CYCLE_TWILIGHT; }
    PARAMETRIZE { choice = DREAMWAKE_CHOICE_SOMNYX;   spire = 1; expected = BROKEN_CYCLE_NONE; }
    PARAMETRIZE { choice = DREAMWAKE_CHOICE_VIGILION; spire = 3; expected = BROKEN_CYCLE_NONE; }

    SetCycleState(choice, spire);
    EXPECT_EQ(GetBrokenCycle(), expected);
    SetCycleState(DREAMWAKE_CHOICE_NONE, 0);
}

TEST("Endless daylight and twilight override the clock")
{
    u32 choice = 0, expected = 0;
    PARAMETRIZE { choice = DREAMWAKE_CHOICE_SOMNYX;   expected = TIME_DAY; }
    PARAMETRIZE { choice = DREAMWAKE_CHOICE_VIGILION; expected = TIME_NIGHT; }

    SetCycleState(choice, 0);
    EXPECT_EQ(GetTimeOfDay(), expected);
    SetCycleState(DREAMWAKE_CHOICE_NONE, 0);
}
