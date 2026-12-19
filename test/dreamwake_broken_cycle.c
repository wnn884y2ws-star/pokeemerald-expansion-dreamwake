#include "global.h"
#include "dreamwake_cycle.h"
#include "event_data.h"
#include "rtc.h"
#include "test/battle.h"

// Pokémon Dreamwake: the broken day-night cycle between the legendary choice
// and Circadra's test (src/dreamwake_cycle.c).

static void SetCycleState(u32 choice, u32 skyPillarState)
{
    VarSet(VAR_DREAMWAKE_LEGEND_CHOICE, choice);
    VarSet(VAR_SKY_PILLAR_STATE, skyPillarState);
}

WILD_BATTLE_TEST("Endless daylight: wild battles start in Electric Terrain")
{
    GIVEN {
        SetCycleState(DREAMWAKE_CHOICE_SOMNYX, 0);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { }
    } SCENE {
        MESSAGE("An electric current is running across the battlefield!");
    } THEN {
        SetCycleState(DREAMWAKE_CHOICE_NONE, 0);
    }
}

WILD_BATTLE_TEST("Endless twilight: wild battles make your team drowsy")
{
    GIVEN {
        SetCycleState(DREAMWAKE_CHOICE_VIGILION, 0);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { }
        TURN { }
    } SCENE {
        MESSAGE("The endless twilight made your team drowsy!");
        STATUS_ICON(player, sleep: TRUE);
    } THEN {
        SetCycleState(DREAMWAKE_CHOICE_NONE, 0);
    }
}

SINGLE_BATTLE_TEST("Endless twilight doesn't affect trainer battles")
{
    GIVEN {
        SetCycleState(DREAMWAKE_CHOICE_VIGILION, 0);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { }
    } SCENE {
        NOT MESSAGE("The endless twilight made your team drowsy!");
    } THEN {
        SetCycleState(DREAMWAKE_CHOICE_NONE, 0);
    }
}

WILD_BATTLE_TEST("Wild battles are normal once Circadra restores the cycle")
{
    GIVEN {
        SetCycleState(DREAMWAKE_CHOICE_SOMNYX, 1);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { }
    } SCENE {
        NOT MESSAGE("An electric current is running across the battlefield!");
    } THEN {
        SetCycleState(DREAMWAKE_CHOICE_NONE, 0);
    }
}
