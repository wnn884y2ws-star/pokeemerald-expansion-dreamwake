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

DOUBLE_BATTLE_TEST("First Responder cures its partner's status condition when it switches in")
{
    u32 status;
    PARAMETRIZE { status = STATUS1_SLEEP_TURN(3); }
    PARAMETRIZE { status = STATUS1_BURN; }
    PARAMETRIZE { status = STATUS1_POISON; }
    PARAMETRIZE { status = STATUS1_TOXIC_POISON; }
    PARAMETRIZE { status = STATUS1_PARALYSIS; }
    PARAMETRIZE { status = STATUS1_FREEZE; }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WOBBUFFET) { Status1(status); }
        PLAYER(SPECIES_AIDLING) { Ability(ABILITY_FIRST_RESPONDER); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { SWITCH(playerLeft, 2); }
    } SCENE {
        ABILITY_POPUP(playerLeft, ABILITY_FIRST_RESPONDER);
        MESSAGE("First aid cured Wobbuffet's status!");
    } THEN {
        EXPECT_EQ(playerRight->status1, 0);
    }
}

SINGLE_BATTLE_TEST("First Responder cures its own status condition when it switches in during singles")
{
    u32 status;
    PARAMETRIZE { status = STATUS1_SLEEP_TURN(3); }
    PARAMETRIZE { status = STATUS1_BURN; }
    PARAMETRIZE { status = STATUS1_POISON; }
    PARAMETRIZE { status = STATUS1_TOXIC_POISON; }
    PARAMETRIZE { status = STATUS1_PARALYSIS; }
    PARAMETRIZE { status = STATUS1_FREEZE; }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_AIDLING) { Ability(ABILITY_FIRST_RESPONDER); Status1(status); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { SWITCH(player, 1); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_FIRST_RESPONDER);
        MESSAGE("First aid cured Aidling's status!");
    } THEN {
        EXPECT_EQ(player->status1, 0);
    }
}

DOUBLE_BATTLE_TEST("First Responder cures itself on switch-in in doubles when its partner is healthy")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_AIDLING) { Ability(ABILITY_FIRST_RESPONDER); Status1(STATUS1_BURN); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { SWITCH(playerLeft, 2); }
    } SCENE {
        ABILITY_POPUP(playerLeft, ABILITY_FIRST_RESPONDER);
        MESSAGE("First aid cured Aidling's status!");
    } THEN {
        EXPECT_EQ(playerLeft->status1, 0);
    }
}

DOUBLE_BATTLE_TEST("First Responder prioritizes its partner's status over its own on switch-in")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WOBBUFFET) { Status1(STATUS1_PARALYSIS); }
        PLAYER(SPECIES_AIDLING) { Ability(ABILITY_FIRST_RESPONDER); Status1(STATUS1_BURN); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { SWITCH(playerLeft, 2); }
    } SCENE {
        ABILITY_POPUP(playerLeft, ABILITY_FIRST_RESPONDER);
        MESSAGE("First aid cured Wobbuffet's status!");
    } THEN {
        EXPECT_EQ(playerRight->status1, 0);
        EXPECT_NE(playerLeft->status1 & STATUS1_BURN, 0);
    }
}

DOUBLE_BATTLE_TEST("First Responder cures itself on switch-in when its partner has fainted")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { HP(1); }
        PLAYER(SPECIES_WOBBUFFET) { HP(1); }
        PLAYER(SPECIES_AIDLING) { Ability(ABILITY_FIRST_RESPONDER); Status1(STATUS1_PARALYSIS); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {
            MOVE(opponentLeft, MOVE_TACKLE, target: playerLeft);
            MOVE(opponentRight, MOVE_TACKLE, target: playerRight);
            SEND_OUT(playerLeft, 2);
        }
    } SCENE {
        HP_BAR(playerLeft, hp: 0);
        HP_BAR(playerRight, hp: 0);
        ABILITY_POPUP(playerLeft, ABILITY_FIRST_RESPONDER);
        MESSAGE("First aid cured Aidling's status!");
    } THEN {
        EXPECT_EQ(playerLeft->status1, 0);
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

SINGLE_BATTLE_TEST("Lifeline Flare cures the user's burn and restores 1/4 of its max HP when below half HP in singles")
{
    u32 hp;
    PARAMETRIZE { hp = 100; }
    PARAMETRIZE { hp = 199; }

    GIVEN {
        PLAYER(SPECIES_TURTFLARE) { Ability(ABILITY_FLASH_FIRE); Status1(STATUS1_BURN); HP(hp); MaxHP(400); } // First Responder would cure burn on entry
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

SINGLE_BATTLE_TEST("Lifeline Flare does not heal or cure status when the user is at or above half HP")
{
    u32 hp;
    PARAMETRIZE { hp = 200; }
    PARAMETRIZE { hp = 300; }

    GIVEN {
        PLAYER(SPECIES_TURTFLARE) { Ability(ABILITY_FLASH_FIRE); Status1(STATUS1_BURN); HP(hp); MaxHP(400); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_LIFELINE_FLARE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_LIFELINE_FLARE, player);
        HP_BAR(opponent);
        NONE_OF {
            MESSAGE("The warm flare tended to its team's ailments!");
            MESSAGE("Turtflare's wounds were mended!");
        }
    } THEN {
        EXPECT_NE(player->status1 & STATUS1_BURN, 0);
        // Burn deals 1/16 max HP (25) at end of turn, and no healing occurred.
        EXPECT_EQ(player->hp, hp - 25);
    }
}

DOUBLE_BATTLE_TEST("Lifeline Flare wakes and mends the user's partner when below half HP in doubles")
{
    GIVEN {
        PLAYER(SPECIES_TURTFLARE) { Ability(ABILITY_FLASH_FIRE); } // First Responder would cure the partner on entry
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

DOUBLE_BATTLE_TEST("Lifeline Flare does not heal or cure a partner at or above half HP in doubles")
{
    GIVEN {
        PLAYER(SPECIES_TURTFLARE) { Ability(ABILITY_FLASH_FIRE); }
        PLAYER(SPECIES_WOBBUFFET) { Status1(STATUS1_SLEEP_TURN(3)); HP(200); MaxHP(400); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_LIFELINE_FLARE, target: opponentLeft); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_LIFELINE_FLARE, playerLeft);
        HP_BAR(opponentLeft);
        NONE_OF {
            MESSAGE("The warm flare tended to its team's ailments!");
            HP_BAR(playerRight);
        }
    } THEN {
        EXPECT_NE(playerRight->status1 & STATUS1_SLEEP, 0);
        EXPECT_EQ(playerRight->hp, 200);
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

// Beau's Mewzette line, its Sweet Dreams ability and Blanket Snuggle.

TEST("Mewzette line has its designed types, ability and evolution")
{
    u32 i, j = 0;
    for (i = 0; i < 2; i++)
        PARAMETRIZE_LABEL("%S", GetSpeciesName(i == 0 ? SPECIES_MEWZETTE : SPECIES_BLANKOPAWS)) { j = i; }

    enum Species species = j == 0 ? SPECIES_MEWZETTE : SPECIES_BLANKOPAWS;
    const struct SpeciesInfo *info = &gSpeciesInfo[species];
    EXPECT_EQ(info->types[0], TYPE_ICE);
    EXPECT_EQ(info->types[1], TYPE_FAIRY);
    EXPECT_EQ(info->abilities[0], ABILITY_SWEET_DREAMS);
    EXPECT_EQ(info->abilities[1], ABILITY_NONE);
    EXPECT_EQ(info->abilities[2], ABILITY_NONE);
    EXPECT_EQ(info->baseHP + info->baseAttack + info->baseDefense
            + info->baseSpAttack + info->baseSpDefense + info->baseSpeed, j == 0 ? 340 : 505);
    enum NationalDexOrder natDexNum = SpeciesToNationalPokedexNum(species);
    EXPECT_NE(natDexNum, NATIONAL_DEX_NONE);
    EXPECT_NE(NationalToHoennOrder(natDexNum), HOENN_DEX_NONE);
    EXPECT_NE(info->teachableLearnset[0], MOVE_UNAVAILABLE);

    const struct Evolution *evos = GetSpeciesEvolutions(species);
    if (j == 1)
    {
        EXPECT(evos == NULL || evos[0].method == EVOLUTIONS_END);
    }
    else
    {
        EXPECT_EQ(evos[0].method, EVO_LEVEL);
        EXPECT_EQ(evos[0].param, 30);
        EXPECT_EQ(evos[0].targetSpecies, SPECIES_BLANKOPAWS);
    }
}

TEST("Mewzette and Blankopaws learn Blanket Snuggle at level 1")
{
    u32 i;
    bool32 mewzette = FALSE, blankopaws = FALSE;
    for (i = 0; gSpeciesInfo[SPECIES_MEWZETTE].levelUpLearnset[i].move != LEVEL_UP_MOVE_END; i++)
        if (gSpeciesInfo[SPECIES_MEWZETTE].levelUpLearnset[i].move == MOVE_BLANKET_SNUGGLE)
            mewzette = gSpeciesInfo[SPECIES_MEWZETTE].levelUpLearnset[i].level == 1;
    for (i = 0; gSpeciesInfo[SPECIES_BLANKOPAWS].levelUpLearnset[i].move != LEVEL_UP_MOVE_END; i++)
        if (gSpeciesInfo[SPECIES_BLANKOPAWS].levelUpLearnset[i].move == MOVE_BLANKET_SNUGGLE)
            blankopaws = TRUE;
    EXPECT(mewzette);
    EXPECT(blankopaws);
}

SINGLE_BATTLE_TEST("Sweet Dreams restores 1/16 of max HP at the end of each turn while asleep")
{
    GIVEN {
        PLAYER(SPECIES_MEWZETTE) { Ability(ABILITY_SWEET_DREAMS); Status1(STATUS1_SLEEP_TURN(3)); HP(100); MaxHP(400); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_SWEET_DREAMS);
        HP_BAR(player, damage: -25);
    }
}

SINGLE_BATTLE_TEST("Sweet Dreams doesn't heal while awake")
{
    GIVEN {
        PLAYER(SPECIES_MEWZETTE) { Ability(ABILITY_SWEET_DREAMS); HP(100); MaxHP(400); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { }
    } SCENE {
        NOT ABILITY_POPUP(player, ABILITY_SWEET_DREAMS);
    } THEN {
        EXPECT_EQ(player->hp, 100);
    }
}

SINGLE_BATTLE_TEST("Sweet Dreams stops other Pokémon from lowering its stats while asleep")
{
    GIVEN {
        PLAYER(SPECIES_MEWZETTE) { Ability(ABILITY_SWEET_DREAMS); Status1(STATUS1_SLEEP_TURN(3)); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_GROWL); }
    } SCENE {
        NOT ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STATS_CHANGE, player);
        ABILITY_POPUP(player, ABILITY_SWEET_DREAMS);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Sweet Dreams doesn't stop stat drops while awake")
{
    GIVEN {
        PLAYER(SPECIES_MEWZETTE) { Ability(ABILITY_SWEET_DREAMS); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_GROWL); }
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE - 1);
    }
}

SINGLE_BATTLE_TEST("Blanket Snuggle protects the user for the turn")
{
    GIVEN {
        PLAYER(SPECIES_MEWZETTE);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_BLANKET_SNUGGLE, target: player); MOVE(opponent, MOVE_TACKLE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_BLANKET_SNUGGLE, player);
        MESSAGE("Mewzette snuggled\ninto a warm blanket!");
        NOT HP_BAR(player);
    } THEN {
        EXPECT_EQ(player->hp, player->maxHP);
    }
}

SINGLE_BATTLE_TEST("Blanket Snuggle cures the user's status")
{
    GIVEN {
        PLAYER(SPECIES_MEWZETTE) { Status1(STATUS1_BURN); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_BLANKET_SNUGGLE, target: player); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_BLANKET_SNUGGLE, player);
        MESSAGE("Mewzette got\nsnuggly and felt better!");
    } THEN {
        EXPECT_EQ(player->status1, 0);
    }
}

DOUBLE_BATTLE_TEST("Blanket Snuggle can wrap an ally: cures its status and protects it")
{
    GIVEN {
        PLAYER(SPECIES_MEWZETTE);
        PLAYER(SPECIES_WOBBUFFET) { Status1(STATUS1_POISON); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_BLANKET_SNUGGLE, target: playerRight); MOVE(opponentLeft, MOVE_TACKLE, target: playerRight); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_BLANKET_SNUGGLE, playerLeft);
        NOT HP_BAR(playerRight);
    } THEN {
        EXPECT_EQ(playerRight->status1, 0);
        EXPECT_EQ(playerRight->hp, playerRight->maxHP);
    }
}

SINGLE_BATTLE_TEST("Blanket Snuggle can fail when used twice in a row, like Protect")
{
    PASSES_RANDOMLY(1, 3, RNG_PROTECT_FAIL);
    GIVEN {
        ASSUME(B_PROTECT_FAILURE_RATE >= GEN_5);
        PLAYER(SPECIES_MEWZETTE);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_BLANKET_SNUGGLE, target: player); }
        TURN { MOVE(player, MOVE_BLANKET_SNUGGLE, target: player); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_BLANKET_SNUGGLE, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_BLANKET_SNUGGLE, player);
    }
}

AI_SINGLE_BATTLE_TEST("AI uses Blanket Snuggle to cure its own status")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_TRY_TO_FAINT);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_MEWZETTE) { Moves(MOVE_SPLASH, MOVE_BLANKET_SNUGGLE); Status1(STATUS1_BURN); }
    } WHEN {
        TURN { EXPECT_MOVE(opponent, MOVE_BLANKET_SNUGGLE, target: opponent); }
    }
}

AI_DOUBLE_BATTLE_TEST("AI uses Blanket Snuggle to cure its partner's status")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_TRY_TO_FAINT);
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_MEWZETTE) { Moves(MOVE_SPLASH, MOVE_BLANKET_SNUGGLE); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_SPLASH); Status1(STATUS1_BURN); }
    } WHEN {
        TURN { EXPECT_MOVE(opponentLeft, MOVE_BLANKET_SNUGGLE, target: opponentRight); }
    }
}

TEST("Mewzette learns Freeze Ray at level 15 and Blankopaws learns Ice Shatter on evolving")
{
    u32 i;
    bool32 mewzetteFreezeRay = FALSE, blankopawsFreezeRay = FALSE, blankopawsIceShatter = FALSE;
    for (i = 0; gSpeciesInfo[SPECIES_MEWZETTE].levelUpLearnset[i].move != LEVEL_UP_MOVE_END; i++)
        if (gSpeciesInfo[SPECIES_MEWZETTE].levelUpLearnset[i].move == MOVE_FREEZE_RAY)
            mewzetteFreezeRay = gSpeciesInfo[SPECIES_MEWZETTE].levelUpLearnset[i].level == 15;
    for (i = 0; gSpeciesInfo[SPECIES_BLANKOPAWS].levelUpLearnset[i].move != LEVEL_UP_MOVE_END; i++)
    {
        if (gSpeciesInfo[SPECIES_BLANKOPAWS].levelUpLearnset[i].move == MOVE_FREEZE_RAY)
            blankopawsFreezeRay = TRUE;
        if (gSpeciesInfo[SPECIES_BLANKOPAWS].levelUpLearnset[i].move == MOVE_ICE_SHATTER
         && gSpeciesInfo[SPECIES_BLANKOPAWS].levelUpLearnset[i].level == 0)
            blankopawsIceShatter = TRUE;
    }
    EXPECT(mewzetteFreezeRay);
    EXPECT(blankopawsFreezeRay);
    EXPECT(blankopawsIceShatter);
}

SINGLE_BATTLE_TEST("Freeze Ray has +1 priority and freezes the target")
{
    GIVEN {
        ASSUME(GetMovePriority(MOVE_FREEZE_RAY) == 1);
        ASSUME(GetMoveAccuracy(MOVE_FREEZE_RAY) == 60);
        PLAYER(SPECIES_MEWZETTE) { Speed(10); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(300); }
    } WHEN {
        TURN { MOVE(player, MOVE_FREEZE_RAY); MOVE(opponent, MOVE_CELEBRATE, WITH_RNG(RNG_FROZEN, FALSE)); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_FREEZE_RAY, player);
        STATUS_ICON(opponent, freeze: TRUE);
        NOT ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
    } THEN {
        EXPECT_EQ(opponent->status1, STATUS1_FREEZE);
    }
}

SINGLE_BATTLE_TEST("Ice Shatter doubles power against a frozen target and thaws it", s16 damage)
{
    u32 status1;
    PARAMETRIZE { status1 = STATUS1_NONE; }
    PARAMETRIZE { status1 = STATUS1_FREEZE; }

    GIVEN {
        ASSUME(GetMovePower(MOVE_ICE_SHATTER) == 70);
        PLAYER(SPECIES_BLANKOPAWS);
        OPPONENT(SPECIES_WOBBUFFET) { Status1(status1); }
    } WHEN {
        TURN { MOVE(player, MOVE_ICE_SHATTER); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_ICE_SHATTER, player);
        HP_BAR(opponent, captureDamage: &results[i].damage);
        if (status1 == STATUS1_FREEZE)
            STATUS_ICON(opponent, freeze: FALSE);
    } THEN {
        EXPECT_EQ(opponent->status1, STATUS1_NONE);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(2.0), results[1].damage);
    }
}
