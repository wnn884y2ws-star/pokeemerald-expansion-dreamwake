#include "global.h"
#include "test/battle.h"
#include "constants/pokemon.h"

// Checks for Pokémon Dreamwake's pseudo legendary line, Dozecub -> Lumbruin -> Behemoss.

static const struct {
    enum Species species;
    enum Type type1;
    enum Type type2;
    u16 bst;
    enum Species evolvesInto;
    u8 evoLevel;
    enum Ability ability;
} sDreamwakePseudo[] = {
    { SPECIES_DOZECUB,  TYPE_NORMAL, TYPE_NORMAL, 300, SPECIES_LUMBRUIN, 30, ABILITY_THICK_FAT },
    { SPECIES_LUMBRUIN, TYPE_NORMAL, TYPE_GROUND, 420, SPECIES_BEHEMOSS, 55, ABILITY_THICK_FAT },
    { SPECIES_BEHEMOSS, TYPE_NORMAL, TYPE_GROUND, 600, SPECIES_NONE,      0, ABILITY_TITANS_SLUMBER },
};

TEST("Dreamwake pseudo legendary line has its designed types, stats and evolutions")
{
    u32 i, j = 0;
    for (i = 0; i < ARRAY_COUNT(sDreamwakePseudo); i++)
        PARAMETRIZE_LABEL("%S", GetSpeciesName(sDreamwakePseudo[i].species)) { j = i; }

    const struct SpeciesInfo *info = &gSpeciesInfo[sDreamwakePseudo[j].species];
    EXPECT_EQ(info->types[0], sDreamwakePseudo[j].type1);
    EXPECT_EQ(info->types[1], sDreamwakePseudo[j].type2);
    EXPECT_EQ(info->baseHP + info->baseAttack + info->baseDefense
            + info->baseSpAttack + info->baseSpDefense + info->baseSpeed, sDreamwakePseudo[j].bst);
    EXPECT_EQ(info->abilities[0], sDreamwakePseudo[j].ability);
    EXPECT_EQ(info->abilities[2], ABILITY_EARTH_EATER);
    enum NationalDexOrder natDexNum = SpeciesToNationalPokedexNum(sDreamwakePseudo[j].species);
    EXPECT_NE(natDexNum, NATIONAL_DEX_NONE);
    EXPECT_NE(NationalToHoennOrder(natDexNum), HOENN_DEX_NONE);
    EXPECT_NE(info->levelUpLearnset[0].move, MOVE_NONE);
    EXPECT_NE(info->teachableLearnset[0], MOVE_UNAVAILABLE);

    const struct Evolution *evos = GetSpeciesEvolutions(sDreamwakePseudo[j].species);
    if (sDreamwakePseudo[j].evolvesInto == SPECIES_NONE)
    {
        EXPECT(evos == NULL || evos[0].method == EVOLUTIONS_END);
    }
    else
    {
        EXPECT_EQ(evos[0].method, EVO_LEVEL);
        EXPECT_EQ(evos[0].param, sDreamwakePseudo[j].evoLevel);
        EXPECT_EQ(evos[0].targetSpecies, sDreamwakePseudo[j].evolvesInto);
    }
}

// Titan's Slumber (Behemoss's signature ability): while asleep it takes half
// damage and heals 1/8 of its max HP each turn; when it wakes up it gets +1 Attack.

SINGLE_BATTLE_TEST("Titan's Slumber halves the damage Behemoss takes while it's asleep", s16 damage)
{
    u32 status;
    PARAMETRIZE { status = STATUS1_NONE; }
    PARAMETRIZE { status = STATUS1_SLEEP_TURN(3); }
    GIVEN {
        PLAYER(SPECIES_BEHEMOSS) { Ability(ABILITY_TITANS_SLUMBER); Status1(status); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_TACKLE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, opponent);
        HP_BAR(player, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, UQ_4_12(0.5), results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Titan's Slumber heals Behemoss by 1/8 of its max HP each turn while it sleeps")
{
    GIVEN {
        PLAYER(SPECIES_BEHEMOSS) { Ability(ABILITY_TITANS_SLUMBER); Status1(STATUS1_SLEEP_TURN(3)); HP(1); MaxHP(160); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
    } SCENE {
        ABILITY_POPUP(player, ABILITY_TITANS_SLUMBER);
        HP_BAR(player, damage: -(160 / 8));
    }
}

SINGLE_BATTLE_TEST("Titan's Slumber doesn't heal Behemoss while it's awake")
{
    GIVEN {
        PLAYER(SPECIES_BEHEMOSS) { Ability(ABILITY_TITANS_SLUMBER); HP(1); MaxHP(160); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
    } SCENE {
        NOT ABILITY_POPUP(player, ABILITY_TITANS_SLUMBER);
    }
}

SINGLE_BATTLE_TEST("Titan's Slumber raises Behemoss's Attack by 1 when it wakes up")
{
    GIVEN {
        PLAYER(SPECIES_BEHEMOSS) { Ability(ABILITY_TITANS_SLUMBER); Status1(STATUS1_SLEEP_TURN(1)); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_TACKLE); }
    } SCENE {
        MESSAGE("Behemoss woke up!");
        ABILITY_POPUP(player, ABILITY_TITANS_SLUMBER);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STATS_CHANGE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TACKLE, player);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 1);
    }
}

SINGLE_BATTLE_TEST("Titan's Slumber's damage cut is ignored by Mold Breaker", s16 damage)
{
    u32 status;
    PARAMETRIZE { status = STATUS1_NONE; }
    PARAMETRIZE { status = STATUS1_SLEEP_TURN(3); }
    GIVEN {
        PLAYER(SPECIES_BEHEMOSS) { Ability(ABILITY_TITANS_SLUMBER); Status1(status); }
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
