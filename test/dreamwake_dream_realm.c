#include "global.h"
#include "test/battle.h"
#include "constants/maps.h"
#include "constants/metatile_behaviors.h"
#include "dream_realm.h"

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

TEST("Dream Realm: every dream map counts as the Dream Realm")
{
    u32 j;
    static const u16 dreams[] = {
        MAP_DREAM_WHISPERING_WOODS, MAP_DREAM_FIRST_SUNDIAL, MAP_DREAM_LANTERN_WARD,
        MAP_DREAM_SAINTS_DREAM, MAP_DREAM_FIELDS_OF_REST, MAP_DREAM_MATRONS_DAUGHTER,
    };
    for (j = 0; j < ARRAY_COUNT(dreams); j++)
    {
        SetPlayerMap(dreams[j]);
        EXPECT(IsInDreamRealm());
    }
    SetPlayerMap(MAP_ROUTE120);
    EXPECT(!IsInDreamRealm());
    SetPlayerMap(MAP_LITTLEROOT_TOWN);
}

TEST("Dream Realm: the Lantern Ward has wild Pokémon on its plain floor")
{
    SetPlayerMap(MAP_DREAM_LANTERN_WARD);
    EXPECT(DreamRealm_IsWildTile(MB_NORMAL));
    EXPECT(!DreamRealm_IsWildTile(MB_NON_ANIMATED_DOOR));
    SetPlayerMap(MAP_ROUTE119_WEATHER_INSTITUTE_2F);
    EXPECT(!DreamRealm_IsWildTile(MB_NORMAL));
    SetPlayerMap(MAP_LITTLEROOT_TOWN);
}

SINGLE_BATTLE_TEST("Dream forms: Dream Snorlax is Normal/Fairy with Comatose")
{
    GIVEN {
        ASSUME(GetSpeciesType(SPECIES_SNORLAX_DREAM, 0) == TYPE_NORMAL);
        ASSUME(GetSpeciesType(SPECIES_SNORLAX_DREAM, 1) == TYPE_FAIRY);
        PLAYER(SPECIES_SNORLAX_DREAM) { Ability(ABILITY_COMATOSE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_SPORE); }
    } SCENE {
        NOT STATUS_ICON(player, sleep: TRUE);
    }
}

TEST("Dream Realm: The Matron's Daughter has wild Pokémon on its plain floor")
{
    SetPlayerMap(MAP_DREAM_MATRONS_DAUGHTER);
    EXPECT(DreamRealm_IsWildTile(MB_NORMAL));
    SetPlayerMap(MAP_AQUA_HIDEOUT_1F);
    EXPECT(!DreamRealm_IsWildTile(MB_NORMAL));
    SetPlayerMap(MAP_LITTLEROOT_TOWN);
}
