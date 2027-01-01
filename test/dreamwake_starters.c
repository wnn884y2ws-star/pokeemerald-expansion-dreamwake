#include "global.h"
#include "event_data.h"
#include "pokemon.h"
#include "test/battle.h"
#include "test/overworld_script.h"
#include "test/test.h"
#include "constants/pokemon.h"

// Checks for Pokémon Dreamwake's Myth & Forge starter lines.

static const struct {
    enum Species species;
    enum Type type1;
    enum Type type2;
    u16 bst;
    enum Species evolvesInto;
    u8 evoLevel;
    enum Ability ability;
    enum Ability hiddenAbility;
} sDreamwakeStarters[] = {
    { SPECIES_EMBRIT,     TYPE_FAIRY,    TYPE_FAIRY,    310, SPECIES_FAEXEN,     16, ABILITY_WISP_VEIL,    ABILITY_MAGIC_GUARD },
    { SPECIES_FAEXEN,     TYPE_FAIRY,    TYPE_FIRE,     405, SPECIES_KYUURION,   36, ABILITY_WISP_VEIL,    ABILITY_MAGIC_GUARD },
    { SPECIES_KYUURION,   TYPE_FAIRY,    TYPE_FIRE,     530, SPECIES_NONE,        0, ABILITY_WISP_VEIL,    ABILITY_MAGIC_GUARD },
    { SPECIES_TWIGGIT,    TYPE_FIGHTING, TYPE_FIGHTING, 310, SPECIES_BOKKENBARK, 16, ABILITY_FIRST_STANCE, ABILITY_SHARPNESS },
    { SPECIES_BOKKENBARK, TYPE_FIGHTING, TYPE_GRASS,    405, SPECIES_BUSHIDOAK,  36, ABILITY_FIRST_STANCE, ABILITY_SHARPNESS },
    { SPECIES_BUSHIDOAK,  TYPE_FIGHTING, TYPE_GRASS,    530, SPECIES_NONE,        0, ABILITY_FIRST_STANCE, ABILITY_SHARPNESS },
    { SPECIES_RIVETTER,   TYPE_STEEL,    TYPE_STEEL,    310, SPECIES_TORQUOTTER, 16, ABILITY_IRONCLAD,     ABILITY_ANALYTIC },
    { SPECIES_TORQUOTTER, TYPE_STEEL,    TYPE_WATER,    405, SPECIES_DREADNAUT,  36, ABILITY_IRONCLAD,     ABILITY_ANALYTIC },
    { SPECIES_DREADNAUT,  TYPE_STEEL,    TYPE_WATER,    530, SPECIES_NONE,        0, ABILITY_IRONCLAD,     ABILITY_ANALYTIC },
};

TEST("Dreamwake starters have their designed types, stats, abilities and evolutions")
{
    u32 i, j = 0;
    for (i = 0; i < ARRAY_COUNT(sDreamwakeStarters); i++)
        PARAMETRIZE_LABEL("%S", GetSpeciesName(sDreamwakeStarters[i].species)) { j = i; }

    const struct SpeciesInfo *info = &gSpeciesInfo[sDreamwakeStarters[j].species];
    EXPECT_EQ(info->types[0], sDreamwakeStarters[j].type1);
    EXPECT_EQ(info->types[1], sDreamwakeStarters[j].type2);
    EXPECT_EQ(info->baseHP + info->baseAttack + info->baseDefense
            + info->baseSpAttack + info->baseSpDefense + info->baseSpeed, sDreamwakeStarters[j].bst);
    EXPECT_EQ(info->abilities[0], sDreamwakeStarters[j].ability);
    EXPECT_EQ(info->abilities[2], sDreamwakeStarters[j].hiddenAbility);
    enum NationalDexOrder natDexNum = SpeciesToNationalPokedexNum(sDreamwakeStarters[j].species);
    EXPECT_NE(natDexNum, NATIONAL_DEX_NONE);
    EXPECT_NE(NationalToHoennOrder(natDexNum), HOENN_DEX_NONE);
    EXPECT_NE(info->levelUpLearnset[0].move, MOVE_NONE);

    const struct Evolution *evos = GetSpeciesEvolutions(sDreamwakeStarters[j].species);
    if (sDreamwakeStarters[j].evolvesInto == SPECIES_NONE)
    {
        EXPECT(evos == NULL || evos[0].method == EVOLUTIONS_END);
    }
    else
    {
        EXPECT_EQ(evos[0].method, EVO_LEVEL);
        EXPECT_EQ(evos[0].param, sDreamwakeStarters[j].evoLevel);
        EXPECT_EQ(evos[0].targetSpecies, sDreamwakeStarters[j].evolvesInto);
    }
}

// The two starters the player didn't pick are rescued later in the story
// (data/scripts/dreamwake_rescued_starters.inc).
static const struct {
    u16 starterMon; // VAR_STARTER_MON: 0 = Embrit, 1 = Rivetter, 2 = Twiggit
    enum Species rescue1;
    enum Move rescue1EvoMove;
    enum Species rescue2;
    enum Move rescue2EvoMove;
} sDreamwakeRescues[] = {
    { 0, SPECIES_BOKKENBARK, MOVE_TROP_KICK,    SPECIES_TORQUOTTER, MOVE_RAZOR_SHELL },
    { 1, SPECIES_FAEXEN,     MOVE_MYSTICAL_FIRE, SPECIES_BOKKENBARK, MOVE_TROP_KICK   },
    { 2, SPECIES_FAEXEN,     MOVE_MYSTICAL_FIRE, SPECIES_TORQUOTTER, MOVE_RAZOR_SHELL },
};

TEST("Dreamwake rescued starters are the two the player didn't pick, with hidden abilities")
{
    u32 i, j = 0;
    for (i = 0; i < ARRAY_COUNT(sDreamwakeRescues); i++)
        PARAMETRIZE { j = i; }

    ZeroPlayerPartyMons();
    VarSet(VAR_STARTER_MON, sDreamwakeRescues[j].starterMon);

    RUN_OVERWORLD_SCRIPT(
        call Dreamwake_EventScript_SetRescue1SpeciesAndLevel;
        givemon VAR_TEMP_TRANSFERRED_SPECIES, VAR_0x8009, abilityNum=2, move1=VAR_0x800A;
        call Dreamwake_EventScript_SetRescue2SpeciesAndLevel;
        givemon VAR_TEMP_TRANSFERRED_SPECIES, VAR_0x8009, abilityNum=2, move1=VAR_0x800A;
    );

    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_SPECIES), sDreamwakeRescues[j].rescue1);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_LEVEL), 18);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_MOVE1), sDreamwakeRescues[j].rescue1EvoMove);
    EXPECT_NE(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_MOVE2), MOVE_NONE);
    EXPECT_NE(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_MOVE3), MOVE_NONE);
    EXPECT_NE(GetMonData(&gParties[B_TRAINER_PLAYER][0], MON_DATA_MOVE4), MOVE_NONE);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_SPECIES), sDreamwakeRescues[j].rescue2);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_LEVEL), 30);
    EXPECT_EQ(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_MOVE1), sDreamwakeRescues[j].rescue2EvoMove);
    EXPECT_NE(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_MOVE2), MOVE_NONE);
    EXPECT_NE(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_MOVE3), MOVE_NONE);
    EXPECT_NE(GetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_MOVE4), MOVE_NONE);
    EXPECT_EQ(GetMonAbility(&gParties[B_TRAINER_PLAYER][0]), gSpeciesInfo[sDreamwakeRescues[j].rescue1].abilities[2]);
    EXPECT_EQ(GetMonAbility(&gParties[B_TRAINER_PLAYER][1]), gSpeciesInfo[sDreamwakeRescues[j].rescue2].abilities[2]);
    EXPECT_NE(GetMonAbility(&gParties[B_TRAINER_PLAYER][0]), ABILITY_NONE);
}

// Starter custom abilities: Wisp Veil, First Stance, Ironclad.

SINGLE_BATTLE_TEST("Wisp Veil cuts the first direct hit taken by 33%, then breaks", s16 damage)
{
    s16 firstHit = 0, secondHit = 0;
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_MAGIC_GUARD; }
    PARAMETRIZE { ability = ABILITY_WISP_VEIL; }
    GIVEN {
        PLAYER(SPECIES_KYUURION) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_TACKLE); }
        TURN { MOVE(opponent, MOVE_TACKLE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, opponent);
        HP_BAR(player, captureDamage: &firstHit);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, opponent);
        HP_BAR(player, captureDamage: &secondHit);
    } THEN {
        results[i].damage = firstHit;
        if (ability == ABILITY_WISP_VEIL)
            EXPECT_MUL_EQ(secondHit, UQ_4_12(0.67), firstHit);
        else
            EXPECT_EQ(firstHit, secondHit);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, UQ_4_12(0.67), results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Wisp Veil refreshes when the user switches out and back in")
{
    s16 firstHit = 0, secondHit = 0, refreshedHit = 0;
    GIVEN {
        PLAYER(SPECIES_KYUURION) { Ability(ABILITY_WISP_VEIL); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_TACKLE); }
        TURN { MOVE(opponent, MOVE_TACKLE); }
        TURN { SWITCH(player, 1); }
        TURN { SWITCH(player, 0); }
        TURN { MOVE(opponent, MOVE_TACKLE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, opponent);
        HP_BAR(player, captureDamage: &firstHit);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, opponent);
        HP_BAR(player, captureDamage: &secondHit);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, opponent);
        HP_BAR(player, captureDamage: &refreshedHit);
    } THEN {
        EXPECT_MUL_EQ(secondHit, UQ_4_12(0.67), firstHit);
        EXPECT_EQ(firstHit, refreshedHit);
    }
}

SINGLE_BATTLE_TEST("Wisp Veil is ignored by Mold Breaker", s16 damage)
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_MAGIC_GUARD; }
    PARAMETRIZE { ability = ABILITY_WISP_VEIL; }
    GIVEN {
        PLAYER(SPECIES_KYUURION) { Ability(ability); }
        OPPONENT(SPECIES_PINSIR) { Ability(ABILITY_MOLD_BREAKER); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_TACKLE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, opponent);
        HP_BAR(player, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
    }
}

SINGLE_BATTLE_TEST("First Stance boosts attack power by 30% on the first turn out only")
{
    s16 turn1Damage = 0, turn2Damage = 0;
    GIVEN {
        PLAYER(SPECIES_BUSHIDOAK) { Ability(ABILITY_FIRST_STANCE); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_TACKLE); }
        TURN { MOVE(player, MOVE_TACKLE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, player);
        HP_BAR(opponent, captureDamage: &turn1Damage);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, player);
        HP_BAR(opponent, captureDamage: &turn2Damage);
    } THEN {
        EXPECT_MUL_EQ(turn2Damage, UQ_4_12(1.3), turn1Damage);
    }
}

SINGLE_BATTLE_TEST("First Stance reactivates after switching out and back in")
{
    s16 turn1Damage = 0, turn2Damage = 0, switchedInDamage = 0;
    GIVEN {
        PLAYER(SPECIES_BUSHIDOAK) { Ability(ABILITY_FIRST_STANCE); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_TACKLE); }
        TURN { MOVE(player, MOVE_TACKLE); }
        TURN { SWITCH(player, 1); }
        TURN { SWITCH(player, 0); }
        TURN { MOVE(player, MOVE_TACKLE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, player);
        HP_BAR(opponent, captureDamage: &turn1Damage);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, player);
        HP_BAR(opponent, captureDamage: &turn2Damage);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, player);
        HP_BAR(opponent, captureDamage: &switchedInDamage);
    } THEN {
        EXPECT_MUL_EQ(turn2Damage, UQ_4_12(1.3), turn1Damage);
        EXPECT_EQ(turn1Damage, switchedInDamage);
    }
}

SINGLE_BATTLE_TEST("Ironclad raises Defense by 1 when an attack drops HP below half")
{
    GIVEN {
        PLAYER(SPECIES_DREADNAUT) { Ability(ABILITY_IRONCLAD); MaxHP(100); HP(51); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_SONIC_BOOM); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SONIC_BOOM, opponent);
        HP_BAR(player, damage: 20);
        ABILITY_POPUP(player, ABILITY_IRONCLAD);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STATS_CHANGE, player);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE + 1);
    }
}

SINGLE_BATTLE_TEST("Ironclad doesn't trigger if HP stays above half")
{
    GIVEN {
        PLAYER(SPECIES_DREADNAUT) { Ability(ABILITY_IRONCLAD); MaxHP(100); HP(71); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_SONIC_BOOM); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SONIC_BOOM, opponent);
        HP_BAR(player, damage: 20);
        NOT ABILITY_POPUP(player, ABILITY_IRONCLAD);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Ironclad triggers again after healing above half HP")
{
    GIVEN {
        PLAYER(SPECIES_DREADNAUT) { Ability(ABILITY_IRONCLAD); MaxHP(100); HP(51); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_SONIC_BOOM); }
        TURN { MOVE(player, MOVE_RECOVER); }
        TURN { MOVE(opponent, MOVE_DRAGON_RAGE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SONIC_BOOM, opponent);
        ABILITY_POPUP(player, ABILITY_IRONCLAD);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_RECOVER, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DRAGON_RAGE, opponent);
        ABILITY_POPUP(player, ABILITY_IRONCLAD);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_DEF], DEFAULT_STAT_STAGE + 2);
    }
}
