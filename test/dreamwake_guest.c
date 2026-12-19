#include "global.h"
#include "test/battle.h"

// Checks for Pokémon Dreamwake's guest designs: Miles's Aidling line,
// its First Responder ability and Lifeline Flare.

static const struct {
    enum Species species;
    u16 bst;
    enum Species evolvesInto;
    u8 evoLevel;
} sGuestLines[] = {
    { SPECIES_AIDLING,    315, SPECIES_BLAZECROSS, 20 },
    { SPECIES_BLAZECROSS, 415, SPECIES_TURTFLARE,  38 },
    { SPECIES_TURTFLARE,  530, SPECIES_NONE,        0 },
};

TEST("Aidling line has its designed types, stats, abilities and evolutions")
{
    u32 i, j = 0;
    for (i = 0; i < ARRAY_COUNT(sGuestLines); i++)
        PARAMETRIZE_LABEL("%S", GetSpeciesName(sGuestLines[i].species)) { j = i; }

    const struct SpeciesInfo *info = &gSpeciesInfo[sGuestLines[j].species];
    EXPECT_EQ(info->types[0], TYPE_NORMAL);
    EXPECT_EQ(info->types[1], TYPE_FIRE);
    EXPECT_EQ(info->baseHP + info->baseAttack + info->baseDefense
            + info->baseSpAttack + info->baseSpDefense + info->baseSpeed, sGuestLines[j].bst);
    EXPECT_EQ(info->abilities[0], ABILITY_FIRST_RESPONDER);
    EXPECT_EQ(info->abilities[1], ABILITY_NATURAL_CURE);
    EXPECT_EQ(info->abilities[2], ABILITY_FLASH_FIRE);
    EXPECT_EQ(info->catchRate, 45);
    enum NationalDexOrder natDexNum = SpeciesToNationalPokedexNum(sGuestLines[j].species);
    EXPECT_NE(natDexNum, NATIONAL_DEX_NONE);
    EXPECT_NE(NationalToHoennOrder(natDexNum), HOENN_DEX_NONE);
    EXPECT_NE(info->teachableLearnset[0], MOVE_UNAVAILABLE);

    const struct Evolution *evos = GetSpeciesEvolutions(sGuestLines[j].species);
    if (sGuestLines[j].evolvesInto == SPECIES_NONE)
    {
        EXPECT(evos == NULL || evos[0].method == EVOLUTIONS_END);
    }
    else
    {
        EXPECT_EQ(evos[0].method, EVO_LEVEL);
        EXPECT_EQ(evos[0].param, sGuestLines[j].evoLevel);
        EXPECT_EQ(evos[0].targetSpecies, sGuestLines[j].evolvesInto);
    }
}

TEST("Turtflare learns Lifeline Flare on evolving and Blazecross learns Protect")
{
    EXPECT_EQ(gSpeciesInfo[SPECIES_TURTFLARE].levelUpLearnset[0].level, 0);
    EXPECT_EQ(gSpeciesInfo[SPECIES_TURTFLARE].levelUpLearnset[0].move, MOVE_LIFELINE_FLARE);
    EXPECT_EQ(gSpeciesInfo[SPECIES_BLAZECROSS].levelUpLearnset[0].level, 0);
    EXPECT_EQ(gSpeciesInfo[SPECIES_BLAZECROSS].levelUpLearnset[0].move, MOVE_PROTECT);
}

DOUBLE_BATTLE_TEST("First Responder wakes its sleeping partner when it switches in")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WOBBUFFET) { Status1(STATUS1_SLEEP_TURN(3)); }
        PLAYER(SPECIES_AIDLING) { Ability(ABILITY_FIRST_RESPONDER); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { SWITCH(playerLeft, 2); }
    } SCENE {
        ABILITY_POPUP(playerLeft, ABILITY_FIRST_RESPONDER);
        MESSAGE("First aid woke Wobbuffet up!");
    } THEN {
        EXPECT_EQ(playerRight->status1 & STATUS1_SLEEP, 0);
    }
}

DOUBLE_BATTLE_TEST("First Responder keeps a drowsy partner from falling asleep")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_AIDLING) { Ability(ABILITY_FIRST_RESPONDER); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponentLeft, MOVE_YAWN, target: playerRight); }
        TURN { SWITCH(playerLeft, 2); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_YAWN, opponentLeft);
        ABILITY_POPUP(playerLeft, ABILITY_FIRST_RESPONDER);
        MESSAGE("First aid kept Wobbuffet from dozing off!");
    } THEN {
        EXPECT_EQ(playerRight->status1 & STATUS1_SLEEP, 0);
    }
}

DOUBLE_BATTLE_TEST("First Responder raises Attack when its partner takes a super-effective hit")
{
    GIVEN {
        PLAYER(SPECIES_AIDLING) { Ability(ABILITY_FIRST_RESPONDER); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponentLeft, MOVE_BITE, target: playerRight); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_BITE, opponentLeft);
        ABILITY_POPUP(playerLeft, ABILITY_FIRST_RESPONDER);
    } THEN {
        EXPECT_EQ(playerLeft->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 1);
    }
}

DOUBLE_BATTLE_TEST("First Responder doesn't react to neutral hits on its partner")
{
    GIVEN {
        PLAYER(SPECIES_AIDLING) { Ability(ABILITY_FIRST_RESPONDER); }
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponentLeft, MOVE_TACKLE, target: playerRight); }
    } SCENE {
        NOT ABILITY_POPUP(playerLeft, ABILITY_FIRST_RESPONDER);
    } THEN {
        EXPECT_EQ(playerLeft->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Lifeline Flare cures the user's burn and restores 1/4 of its max HP in singles")
{
    GIVEN {
        PLAYER(SPECIES_TURTFLARE) { Status1(STATUS1_BURN); HP(100); MaxHP(400); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_LIFELINE_FLARE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_LIFELINE_FLARE, player);
        HP_BAR(opponent);
        MESSAGE("The warm flare tended to its team's ailments!");
        HP_BAR(player, damage: -100);
    } THEN {
        EXPECT_EQ(player->status1 & STATUS1_BURN, 0);
    }
}

DOUBLE_BATTLE_TEST("Lifeline Flare wakes and mends the user's partner in doubles")
{
    GIVEN {
        PLAYER(SPECIES_TURTFLARE) { Ability(ABILITY_FLASH_FIRE); } // First Responder would wake the partner on entry
        PLAYER(SPECIES_WOBBUFFET) { Status1(STATUS1_SLEEP_TURN(3)); HP(100); MaxHP(400); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_LIFELINE_FLARE, target: opponentLeft); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_LIFELINE_FLARE, playerLeft);
        MESSAGE("The warm flare tended to its team's ailments!");
        HP_BAR(playerRight, damage: -100);
    } THEN {
        EXPECT_EQ(playerRight->status1 & STATUS1_SLEEP, 0);
    }
}

SINGLE_BATTLE_TEST("Lifeline Flare hits with the user's higher attacking stat")
{
    s16 physicalDamage, specialDamage;
    GIVEN {
        PLAYER(SPECIES_TURTFLARE) { Attack(200); SpAttack(50); }
        OPPONENT(SPECIES_WOBBUFFET) { Defense(50); SpDefense(400); }
    } WHEN {
        TURN { MOVE(player, MOVE_LIFELINE_FLARE, WITH_RNG(RNG_DAMAGE_MODIFIER, 0)); }
        TURN { MOVE(player, MOVE_EMBER, WITH_RNG(RNG_DAMAGE_MODIFIER, 0)); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &physicalDamage);
        HP_BAR(opponent, captureDamage: &specialDamage);
    } THEN {
        EXPECT_GT(physicalDamage, specialDamage * 4);
    }
}
