#include "global.h"
#include "test/battle.h"

// Checks for Pokémon Dreamwake's starter and Behemoss signature moves:
// Foxfire Veil (Kyuurion), Iai Slash (Bushidoak), Rivet Cannon (Dreadnaut)
// and Landslide Slumber (Behemoss).

static bool32 LearnsOnEvolution(enum Species species, enum Move move)
{
    const struct LevelUpMove *learnset = GetSpeciesLevelUpLearnset(species);
    for (u32 i = 0; learnset[i].move != LEVEL_UP_MOVE_END; i++)
    {
        if (learnset[i].move == move && learnset[i].level == 0)
            return TRUE;
    }
    return FALSE;
}

TEST("Dreamwake signature moves have their designed type, category and power")
{
    EXPECT_EQ(GetMoveType(MOVE_FOXFIRE_VEIL), TYPE_FIRE);
    EXPECT_EQ(GetMoveCategory(MOVE_FOXFIRE_VEIL), DAMAGE_CATEGORY_SPECIAL);
    EXPECT_EQ(GetMovePower(MOVE_FOXFIRE_VEIL), 80);

    EXPECT_EQ(GetMoveType(MOVE_IAI_SLASH), TYPE_GRASS);
    EXPECT_EQ(GetMoveCategory(MOVE_IAI_SLASH), DAMAGE_CATEGORY_PHYSICAL);
    EXPECT_EQ(GetMovePower(MOVE_IAI_SLASH), 75);
    EXPECT_EQ(GetMoveCriticalHitStage(MOVE_IAI_SLASH), 1);
    EXPECT(IsSlicingMove(MOVE_IAI_SLASH));

    EXPECT_EQ(GetMoveType(MOVE_RIVET_CANNON), TYPE_STEEL);
    EXPECT_EQ(GetMoveCategory(MOVE_RIVET_CANNON), DAMAGE_CATEGORY_PHYSICAL);
    EXPECT_EQ(GetMovePower(MOVE_RIVET_CANNON), 90);

    EXPECT_EQ(GetMoveType(MOVE_LANDSLIDE_SLUMBER), TYPE_GROUND);
    EXPECT_EQ(GetMoveCategory(MOVE_LANDSLIDE_SLUMBER), DAMAGE_CATEGORY_PHYSICAL);
    EXPECT_EQ(GetMovePower(MOVE_LANDSLIDE_SLUMBER), 100);
}

TEST("Dreamwake final evolutions learn their signature move on evolving")
{
    EXPECT(LearnsOnEvolution(SPECIES_KYUURION, MOVE_FOXFIRE_VEIL));
    EXPECT(LearnsOnEvolution(SPECIES_BUSHIDOAK, MOVE_IAI_SLASH));
    EXPECT(LearnsOnEvolution(SPECIES_DREADNAUT, MOVE_RIVET_CANNON));
    EXPECT(LearnsOnEvolution(SPECIES_BEHEMOSS, MOVE_LANDSLIDE_SLUMBER));
}

SINGLE_BATTLE_TEST("Foxfire Veil can burn the target and lower its accuracy")
{
    GIVEN {
        ASSUME(MoveHasAdditionalEffect(MOVE_FOXFIRE_VEIL, MOVE_EFFECT_BURN));
        ASSUME(MoveHasAdditionalEffect(MOVE_FOXFIRE_VEIL, MOVE_EFFECT_STAT_MINUS));
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_FOXFIRE_VEIL); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FOXFIRE_VEIL, player);
        HP_BAR(opponent);
        ANIMATION(ANIM_TYPE_STATUS, B_ANIM_STATUS_BRN, opponent);
        STATUS_ICON(opponent, burn: TRUE);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STATS_CHANGE, opponent);
        MESSAGE("The opposing Wobbuffet's accuracy fell!");
    } THEN {
        EXPECT_EQ(opponent->statStages[STAT_ACC], DEFAULT_STAT_STAGE - 1);
    }
}

SINGLE_BATTLE_TEST("Iai Slash goes first on the user's first turn out, but not after")
{
    GIVEN {
        ASSUME(GetMovePriority(MOVE_IAI_SLASH) == 0);
        PLAYER(SPECIES_WOBBUFFET) { Speed(1); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(100); }
    } WHEN {
        TURN { MOVE(player, MOVE_IAI_SLASH); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_IAI_SLASH); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        // Turn 1: the slower user strikes first.
        ANIMATION(ANIM_TYPE_MOVE, MOVE_IAI_SLASH, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
        // Turn 2: normal speed order.
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_IAI_SLASH, player);
    }
}

SINGLE_BATTLE_TEST("Iai Slash goes first again after the user switches back in")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Speed(1); }
        PLAYER(SPECIES_WYNAUT) { Speed(1); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(100); }
    } WHEN {
        TURN { SWITCH(player, 1); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { SWITCH(player, 0); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_IAI_SLASH); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_IAI_SLASH, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
    }
}

SINGLE_BATTLE_TEST("Rivet Cannon hits once at half HP or more and twice below half HP")
{
    u16 hp;
    PARAMETRIZE { hp = 100; }
    PARAMETRIZE { hp = 50; }
    PARAMETRIZE { hp = 49; }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { MaxHP(100); HP(hp); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_RIVET_CANNON); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_RIVET_CANNON, player);
        HP_BAR(opponent);
        if (hp < 50)
        {
            ANIMATION(ANIM_TYPE_MOVE, MOVE_RIVET_CANNON, player);
            HP_BAR(opponent);
            MESSAGE("The Pokémon was hit 2 times!");
        }
        else
        {
            NONE_OF { MESSAGE("The Pokémon was hit 2 times!"); }
        }
    }
}

SINGLE_BATTLE_TEST("Landslide Slumber can be used while asleep and heals half the damage dealt")
{
    s16 damage;
    s16 healed;
    GIVEN {
        ASSUME(MoveHasAdditionalEffect(MOVE_LANDSLIDE_SLUMBER, MOVE_EFFECT_ABSORB));
        PLAYER(SPECIES_WOBBUFFET) { HP(1); Status1(STATUS1_SLEEP_TURN(3)); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_LANDSLIDE_SLUMBER); }
    } SCENE {
        MESSAGE("Wobbuffet is fast asleep.");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_LANDSLIDE_SLUMBER, player);
        HP_BAR(opponent, captureDamage: &damage);
        HP_BAR(player, captureDamage: &healed);
    } THEN {
        EXPECT_MUL_EQ(damage, Q_4_12(-0.5), healed);
        EXPECT(player->status1 & STATUS1_SLEEP);
    }
}

SINGLE_BATTLE_TEST("Other attacks still fail while asleep")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Status1(STATUS1_SLEEP_TURN(3)); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_EARTHQUAKE); }
    } SCENE {
        MESSAGE("Wobbuffet is fast asleep.");
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_EARTHQUAKE, player);
    }
}

SINGLE_BATTLE_TEST("Landslide Slumber works normally while awake")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { HP(1); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_LANDSLIDE_SLUMBER); }
    } SCENE {
        NOT MESSAGE("Wobbuffet is fast asleep.");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_LANDSLIDE_SLUMBER, player);
        HP_BAR(opponent);
        HP_BAR(player);
    }
}
