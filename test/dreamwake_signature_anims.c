#include "global.h"
#include "test/battle.h"

// Animation leak checks for Pokémon Dreamwake's bespoke signature move animations:
// Landslide Slumber, Genesis Chorus, Lifeline Flare and Ice Shatter.
// Each one is played from both sides, in singles and in doubles.

static void ExpectNoAnimLeaks(void)
{
    FORCE_MOVE_ANIM(FALSE);
    EXPECT_EQ(gLoadFail, FALSE);
    EXPECT_EQ(gSpriteAllocs, 0);
}

SINGLE_BATTLE_TEST("Dreamwake signature animations don't leak in singles")
{
    enum Move move = MOVE_NONE;
    bool32 fromPlayer = FALSE;

    PARAMETRIZE { move = MOVE_LANDSLIDE_SLUMBER; fromPlayer = TRUE; }
    PARAMETRIZE { move = MOVE_LANDSLIDE_SLUMBER; fromPlayer = FALSE; }
    PARAMETRIZE { move = MOVE_GENESIS_CHORUS; fromPlayer = TRUE; }
    PARAMETRIZE { move = MOVE_GENESIS_CHORUS; fromPlayer = FALSE; }
    PARAMETRIZE { move = MOVE_LIFELINE_FLARE; fromPlayer = TRUE; }
    PARAMETRIZE { move = MOVE_LIFELINE_FLARE; fromPlayer = FALSE; }
    PARAMETRIZE { move = MOVE_ICE_SHATTER; fromPlayer = TRUE; }
    PARAMETRIZE { move = MOVE_ICE_SHATTER; fromPlayer = FALSE; }

    FORCE_MOVE_ANIM(TRUE);
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { HP(400); MaxHP(999); Defense(999); SpDefense(999); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(400); MaxHP(999); Defense(999); SpDefense(999); }
    } WHEN {
        if (fromPlayer)
            TURN { MOVE(player, move); }
        else
            TURN { MOVE(opponent, move); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, fromPlayer ? player : opponent);
    } THEN {
        ExpectNoAnimLeaks();
    }
}

DOUBLE_BATTLE_TEST("Dreamwake signature animations don't leak in doubles")
{
    enum Move move = MOVE_NONE;
    u32 attackerId = 0;
    u32 j;
    static const enum Move sMoves[] = {
        MOVE_LANDSLIDE_SLUMBER, MOVE_GENESIS_CHORUS, MOVE_LIFELINE_FLARE, MOVE_ICE_SHATTER,
    };

    for (j = 0; j < ARRAY_COUNT(sMoves); j++)
    {
        for (u32 battler = 0; battler < MAX_BATTLERS_COUNT; battler++)
            PARAMETRIZE { move = sMoves[j]; attackerId = battler; }
    }

    FORCE_MOVE_ANIM(TRUE);
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { HP(400); MaxHP(999); Defense(999); SpDefense(999); }
        PLAYER(SPECIES_WOBBUFFET) { HP(400); MaxHP(999); Defense(999); SpDefense(999); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(400); MaxHP(999); Defense(999); SpDefense(999); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(400); MaxHP(999); Defense(999); SpDefense(999); }
    } WHEN {
        struct BattlePokemon *battlers[] = { playerLeft, opponentLeft, playerRight, opponentRight };
        struct BattlePokemon *user = battlers[attackerId];
        struct BattlePokemon *target = (attackerId & BIT_SIDE) ? playerLeft : opponentLeft;

        if (GetMoveTarget(move) == TARGET_BOTH)
            TURN { MOVE(user, move); }
        else
            TURN { MOVE(user, move, target: target); }
    } SCENE {
        struct BattlePokemon *battlers[] = { playerLeft, opponentLeft, playerRight, opponentRight };
        ANIMATION(ANIM_TYPE_MOVE, move, battlers[attackerId]);
    } THEN {
        ExpectNoAnimLeaks();
    }
}
