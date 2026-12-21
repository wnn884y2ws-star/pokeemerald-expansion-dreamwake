#include "global.h"
#include "test/battle.h"

// Checks for Pokémon Dreamwake's legendaries: Somnyx, Vigilion and Circadra,
// their abilities (Dream Fog, Dawnbreak, Cycle Lock) and signature moves
// (Lullaby Tide, Reveille, Twilight Coil).

static const struct {
    enum Species species;
    enum Type type1;
    enum Type type2;
    u16 bst;
    enum Ability ability;
    enum Move signatureMove;
} sDreamwakeLegendaries[] = {
    { SPECIES_SOMNYX,   TYPE_WATER,    TYPE_FAIRY,  670, ABILITY_DREAM_FOG,  MOVE_LULLABY_TIDE },
    { SPECIES_VIGILION, TYPE_ELECTRIC, TYPE_FIRE,   670, ABILITY_DAWNBREAK,  MOVE_REVEILLE },
    { SPECIES_CIRCADRA, TYPE_DRAGON,   TYPE_NORMAL, 680, ABILITY_CYCLE_LOCK, MOVE_TWILIGHT_COIL },
};

TEST("Dreamwake legendaries have their designed types, stats, abilities and signature moves")
{
    u32 i, j = 0;
    for (i = 0; i < ARRAY_COUNT(sDreamwakeLegendaries); i++)
        PARAMETRIZE_LABEL("%S", GetSpeciesName(sDreamwakeLegendaries[i].species)) { j = i; }

    const struct SpeciesInfo *info = &gSpeciesInfo[sDreamwakeLegendaries[j].species];
    EXPECT_EQ(info->types[0], sDreamwakeLegendaries[j].type1);
    EXPECT_EQ(info->types[1], sDreamwakeLegendaries[j].type2);
    EXPECT_EQ(info->baseHP + info->baseAttack + info->baseDefense
            + info->baseSpAttack + info->baseSpDefense + info->baseSpeed, sDreamwakeLegendaries[j].bst);
    EXPECT_EQ(info->abilities[0], sDreamwakeLegendaries[j].ability);
    EXPECT(info->isRestrictedLegendary);
    EXPECT_EQ(info->genderRatio, MON_GENDERLESS);
    enum NationalDexOrder natDexNum = SpeciesToNationalPokedexNum(sDreamwakeLegendaries[j].species);
    EXPECT_NE(natDexNum, NATIONAL_DEX_NONE);
    EXPECT_NE(NationalToHoennOrder(natDexNum), HOENN_DEX_NONE);
    EXPECT_NE(info->teachableLearnset[0], MOVE_UNAVAILABLE);

    bool32 learnsSignature = FALSE;
    for (i = 0; info->levelUpLearnset[i].move != LEVEL_UP_MOVE_END; i++)
    {
        if (info->levelUpLearnset[i].move == sDreamwakeLegendaries[j].signatureMove)
            learnsSignature = TRUE;
    }
    EXPECT(learnsSignature);
}

TEST("Kyogre, Groudon and Rayquaza are out of the Hoenn dex")
{
    EXPECT_EQ(NationalToHoennOrder(NATIONAL_DEX_KYOGRE), HOENN_DEX_NONE);
    EXPECT_EQ(NationalToHoennOrder(NATIONAL_DEX_GROUDON), HOENN_DEX_NONE);
    EXPECT_EQ(NationalToHoennOrder(NATIONAL_DEX_RAYQUAZA), HOENN_DEX_NONE);
}

SINGLE_BATTLE_TEST("Dream Fog makes the opposing Pokémon drowsy, and it falls asleep a turn later")
{
    GIVEN {
        PLAYER(SPECIES_SOMNYX);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
        TURN {}
    } SCENE {
        ABILITY_POPUP(player, ABILITY_DREAM_FOG);
        MESSAGE("A dreamy fog made the opposing Pokémon drowsy!");
        MESSAGE("The opposing Wobbuffet fell asleep!");
    } THEN {
        EXPECT_NE(opponent->status1 & STATUS1_SLEEP, 0);
    }
}

SINGLE_BATTLE_TEST("Dream Fog doesn't affect Pokémon with Insomnia")
{
    GIVEN {
        PLAYER(SPECIES_SOMNYX);
        OPPONENT(SPECIES_DROWZEE) { Ability(ABILITY_INSOMNIA); }
    } WHEN {
        TURN {}
        TURN {}
    } SCENE {
        NOT ABILITY_POPUP(player, ABILITY_DREAM_FOG);
    } THEN {
        EXPECT_EQ(opponent->status1 & STATUS1_SLEEP, 0);
    }
}

SINGLE_BATTLE_TEST("Dream Fog heals its user by 1/16 of its max HP while it sleeps")
{
    GIVEN {
        PLAYER(SPECIES_SOMNYX) { Status1(STATUS1_SLEEP_TURN(3)); HP(1); MaxHP(160); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
    } SCENE {
        ABILITY_POPUP(player, ABILITY_DREAM_FOG);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_SIMPLE_HEAL, player);
        HP_BAR(player, damage: -(160 / 16));
    }
}

SINGLE_BATTLE_TEST("Dawnbreak sets Electric Terrain when Vigilion enters")
{
    GIVEN {
        PLAYER(SPECIES_VIGILION);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
    } SCENE {
        ABILITY_POPUP(player, ABILITY_DAWNBREAK);
        MESSAGE("An electric current ran across the battlefield!");
    } THEN {
        EXPECT(gFieldTimers.terrain == B_TERRAIN_ELECTRIC);
    }
}

SINGLE_BATTLE_TEST("Dawnbreak boosts physical Attack by 30% in Electric Terrain", s16 damage)
{
    enum Species opponentSpecies;
    PARAMETRIZE { opponentSpecies = SPECIES_CIRCADRA; } // Cycle Lock suppresses Electric Terrain
    PARAMETRIZE { opponentSpecies = SPECIES_WOBBUFFET; }
    GIVEN {
        PLAYER(SPECIES_VIGILION) { Ability(ABILITY_DAWNBREAK); }
        OPPONENT(opponentSpecies) { Defense(100); }
    } WHEN {
        TURN { MOVE(player, MOVE_TACKLE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, player);
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, UQ_4_12(1.3), results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Dawnbreak does not boost special attacks in Electric Terrain", s16 damage)
{
    enum Species opponentSpecies;
    PARAMETRIZE { opponentSpecies = SPECIES_CIRCADRA; }
    PARAMETRIZE { opponentSpecies = SPECIES_WOBBUFFET; }
    GIVEN {
        PLAYER(SPECIES_VIGILION) { Ability(ABILITY_DAWNBREAK); }
        OPPONENT(opponentSpecies) { SpDefense(100); }
    } WHEN {
        TURN { MOVE(player, MOVE_SWIFT); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SWIFT, player);
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Cycle Lock clears the terrain when Circadra switches in")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_CIRCADRA);
        OPPONENT(SPECIES_VIGILION);
    } WHEN {
        TURN { SWITCH(player, 1); }
    } SCENE {
        ABILITY_POPUP(opponent, ABILITY_DAWNBREAK);
        MESSAGE("An electric current ran across the battlefield!");
        ABILITY_POPUP(player, ABILITY_CYCLE_LOCK);
        MESSAGE("The electricity disappeared from the battlefield.");
    } THEN {
        EXPECT(gFieldTimers.terrain == B_TERRAIN_NONE);
    }
}

SINGLE_BATTLE_TEST("Cycle Lock stops Dawnbreak from setting a terrain")
{
    GIVEN {
        PLAYER(SPECIES_CIRCADRA);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_VIGILION);
    } WHEN {
        TURN { SWITCH(opponent, 1); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_CYCLE_LOCK);
        NOT ABILITY_POPUP(opponent, ABILITY_DAWNBREAK);
    } THEN {
        EXPECT(gFieldTimers.terrain == B_TERRAIN_NONE);
    }
}

SINGLE_BATTLE_TEST("Cycle Lock stops terrain moves while Circadra is on the field")
{
    GIVEN {
        ASSUME(GetMoveEffect(MOVE_ELECTRIC_TERRAIN) == EFFECT_TERRAIN);
        PLAYER(SPECIES_CIRCADRA);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_ELECTRIC_TERRAIN); }
    } SCENE {
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_ELECTRIC_TERRAIN, opponent);
    } THEN {
        EXPECT(gFieldTimers.terrain == B_TERRAIN_NONE);
    }
}

SINGLE_BATTLE_TEST("Cycle Lock cancels Dream Fog")
{
    GIVEN {
        PLAYER(SPECIES_CIRCADRA);
        OPPONENT(SPECIES_SOMNYX);
    } WHEN {
        TURN {}
        TURN {}
    } SCENE {
        NOT ABILITY_POPUP(opponent, ABILITY_DREAM_FOG);
    } THEN {
        EXPECT_EQ(player->status1 & STATUS1_SLEEP, 0);
    }
}

SINGLE_BATTLE_TEST("Lullaby Tide has a 20% chance to put the target to sleep")
{
    PASSES_RANDOMLY(20, 100, RNG_SECONDARY_EFFECT);
    GIVEN {
        ASSUME(MoveHasAdditionalEffect(MOVE_LULLABY_TIDE, MOVE_EFFECT_SLEEP));
        ASSUME(GetMoveType(MOVE_LULLABY_TIDE) == TYPE_WATER);
        ASSUME(GetMovePower(MOVE_LULLABY_TIDE) == 95);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_LULLABY_TIDE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_LULLABY_TIDE, player);
        HP_BAR(opponent);
        ANIMATION(ANIM_TYPE_STATUS, B_ANIM_STATUS_SLP, opponent);
        STATUS_ICON(opponent, sleep: TRUE);
    }
}

SINGLE_BATTLE_TEST("Reveille wakes a sleeping target without doubling damage", s16 damage)
{
    u32 status1;
    PARAMETRIZE { status1 = STATUS1_NONE; }
    PARAMETRIZE { status1 = STATUS1_SLEEP_TURN(3); }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Status1(status1); }
    } WHEN {
        TURN { MOVE(player, MOVE_REVEILLE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_REVEILLE, player);
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } THEN {
        EXPECT_EQ(opponent->status1 & STATUS1_SLEEP, 0);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Reveille has a 30% chance to burn the target")
{
    PASSES_RANDOMLY(30, 100, RNG_SECONDARY_EFFECT_2);
    GIVEN {
        ASSUME(MoveHasAdditionalEffect(MOVE_REVEILLE, MOVE_EFFECT_BURN));
        ASSUME(GetMoveType(MOVE_REVEILLE) == TYPE_ELECTRIC);
        ASSUME(GetMovePower(MOVE_REVEILLE) == 100);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_REVEILLE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_REVEILLE, player);
        HP_BAR(opponent);
        ANIMATION(ANIM_TYPE_STATUS, B_ANIM_STATUS_BRN, opponent);
        STATUS_ICON(opponent, burn: TRUE);
    }
}

SINGLE_BATTLE_TEST("Twilight Coil clears the terrain")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_ELECTRIC_TERRAIN); MOVE(player, MOVE_TWILIGHT_COIL); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_ELECTRIC_TERRAIN, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TWILIGHT_COIL, player);
        MESSAGE("The electricity disappeared from the battlefield.");
    } THEN {
        EXPECT(gFieldTimers.terrain == B_TERRAIN_NONE);
    }
}
