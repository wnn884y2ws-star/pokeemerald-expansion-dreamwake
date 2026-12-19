#include "global.h"
#include "test/battle.h"
#include "constants/maps.h"

// Pokémon Dreamwake: Dream Haze, the battle rules inside the Dream Realm.

static void SetPlayerMap(u16 map)
{
    gSaveBlock1Ptr->location.mapGroup = MAP_GROUP(map);
    gSaveBlock1Ptr->location.mapNum = MAP_NUM(map);
}

SINGLE_BATTLE_TEST("Dream Haze: sleep moves never miss in the Dream Realm")
{
    PASSES_RANDOMLY(100, 100, RNG_ACCURACY);
    GIVEN {
        ASSUME(GetMoveAccuracy(MOVE_SLEEP_POWDER) < 100);
        SetPlayerMap(MAP_DREAM_WHISPERING_WOODS);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SLEEP_POWDER); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SLEEP_POWDER, player);
        STATUS_ICON(opponent, sleep: TRUE);
    } THEN {
        SetPlayerMap(MAP_LITTLEROOT_TOWN);
    }
}

SINGLE_BATTLE_TEST("Dream Haze: sleep moves can still miss outside the Dream Realm")
{
    PASSES_RANDOMLY(75, 100, RNG_ACCURACY);
    GIVEN {
        ASSUME(GetMoveAccuracy(MOVE_SLEEP_POWDER) == 75);
        SetPlayerMap(MAP_PETALBURG_WOODS);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SLEEP_POWDER); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SLEEP_POWDER, player);
        STATUS_ICON(opponent, sleep: TRUE);
    } THEN {
        SetPlayerMap(MAP_LITTLEROOT_TOWN);
    }
}
