#include "global.h"
#include "berry.h"
#include "item.h"
#include "test/battle.h"
#include "constants/berry.h"
#include "constants/rtc.h"

// Checks for Cherrihog, a Pokémon Dreamwake guest design: its data,
// Orchard Breeze, Calming Quills and the Cheri Berry tree encounter.

TEST("Cherrihog has its designed type, stats, abilities and learnset")
{
    const struct SpeciesInfo *info = &gSpeciesInfo[SPECIES_CHERRIHOG];
    EXPECT_EQ(info->types[0], TYPE_FLYING);
    EXPECT_EQ(info->types[1], TYPE_FLYING);
    EXPECT_EQ(info->baseHP, 95);
    EXPECT_EQ(info->baseSpDefense, 100);
    EXPECT_EQ(info->baseHP + info->baseAttack + info->baseDefense
            + info->baseSpAttack + info->baseSpDefense + info->baseSpeed, 485);
    EXPECT_EQ(info->abilities[0], ABILITY_ORCHARD_BREEZE);
    EXPECT_EQ(info->abilities[1], ABILITY_HEALER);
    EXPECT_EQ(info->abilities[2], ABILITY_NATURAL_CURE);
    EXPECT_EQ(info->catchRate, 75);
    EXPECT_EQ(info->expYield, 168);
    EXPECT(GetSpeciesEvolutions(SPECIES_CHERRIHOG) == NULL);
    enum NationalDexOrder natDexNum = SpeciesToNationalPokedexNum(SPECIES_CHERRIHOG);
    EXPECT_NE(natDexNum, NATIONAL_DEX_NONE);
    EXPECT_NE(NationalToHoennOrder(natDexNum), HOENN_DEX_NONE);
    EXPECT_NE(info->teachableLearnset[0], MOVE_UNAVAILABLE);
    EXPECT_EQ(info->levelUpLearnset[7].level, 27);
    EXPECT_EQ(info->levelUpLearnset[7].move, MOVE_CALMING_QUILLS);
}

TEST("Calming Quills is a 65 power special Flying move")
{
    EXPECT_EQ(GetMoveType(MOVE_CALMING_QUILLS), TYPE_FLYING);
    EXPECT_EQ(GetMovePower(MOVE_CALMING_QUILLS), 65);
    EXPECT_EQ(GetMoveAccuracy(MOVE_CALMING_QUILLS), 100);
    EXPECT_EQ(GetMovePP(MOVE_CALMING_QUILLS), 10);
    EXPECT_EQ(GetMoveCategory(MOVE_CALMING_QUILLS), DAMAGE_CATEGORY_SPECIAL);
}

SINGLE_BATTLE_TEST("Calming Quills makes the target drowsy 50% of the time")
{
    PASSES_RANDOMLY(50, 100, RNG_SECONDARY_EFFECT_2);
    GIVEN {
        PLAYER(SPECIES_CHERRIHOG);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CALMING_QUILLS); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CALMING_QUILLS, player);
        HP_BAR(opponent);
        MESSAGE("The opposing Wobbuffet grew drowsy!");
    }
}

SINGLE_BATTLE_TEST("Calming Quills doesn't fail loudly on a foe that is already asleep")
{
    GIVEN {
        PLAYER(SPECIES_CHERRIHOG);
        OPPONENT(SPECIES_WOBBUFFET) { Status1(STATUS1_SLEEP_TURN(3)); }
    } WHEN {
        TURN { MOVE(player, MOVE_CALMING_QUILLS, WITH_RNG(RNG_SECONDARY_EFFECT_2, 0)); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CALMING_QUILLS, player);
        HP_BAR(opponent);
        NONE_OF {
            MESSAGE("But it failed!");
            MESSAGE("The opposing Wobbuffet grew drowsy!");
        }
    }
}

DOUBLE_BATTLE_TEST("Calming Quills heals an ally by 1/3 and clears its stat drops instead of hitting it")
{
    GIVEN {
        PLAYER(SPECIES_CHERRIHOG);
        PLAYER(SPECIES_WOBBUFFET) { MaxHP(300); HP(100); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponentLeft, MOVE_GROWL); }
        TURN { MOVE(playerLeft, MOVE_CALMING_QUILLS, target: playerRight); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_GROWL, opponentLeft);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CALMING_QUILLS, playerLeft);
        MESSAGE("The sweet scent soothed Wobbuffet's lowered stats!");
        HP_BAR(playerRight, damage: -100);
        NOT MESSAGE("Wobbuffet grew drowsy!");
    } THEN {
        EXPECT_EQ(playerRight->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
        EXPECT_EQ((u32)playerRight->volatiles.yawn, 0);
    }
}

SINGLE_BATTLE_TEST("Orchard Breeze heals its side by 1/16 while a screen is up")
{
    GIVEN {
        PLAYER(SPECIES_CHERRIHOG) { Ability(ABILITY_ORCHARD_BREEZE); MaxHP(320); HP(100); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_REFLECT); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_REFLECT, player);
        ABILITY_POPUP(player, ABILITY_ORCHARD_BREEZE);
        HP_BAR(player, damage: -20);
    }
}

SINGLE_BATTLE_TEST("Orchard Breeze doesn't heal without a screen")
{
    GIVEN {
        PLAYER(SPECIES_CHERRIHOG) { Ability(ABILITY_ORCHARD_BREEZE); MaxHP(320); HP(100); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SWEET_SCENT); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SWEET_SCENT, player);
        NOT ABILITY_POPUP(player, ABILITY_ORCHARD_BREEZE);
    }
}

DOUBLE_BATTLE_TEST("Orchard Breeze also heals its partner while a screen is up")
{
    GIVEN {
        PLAYER(SPECIES_CHERRIHOG) { Ability(ABILITY_ORCHARD_BREEZE); }
        PLAYER(SPECIES_WOBBUFFET) { MaxHP(320); HP(100); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_LIGHT_SCREEN); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_LIGHT_SCREEN, playerLeft);
        ABILITY_POPUP(playerLeft, ABILITY_ORCHARD_BREEZE);
        HP_BAR(playerRight, damage: -20);
    }
}

SINGLE_BATTLE_TEST("Orchard Breeze restores a used Berry only once per battle")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_CHERRIHOG) { Ability(ABILITY_ORCHARD_BREEZE); MaxHP(500); HP(251); Item(ITEM_SITRUS_BERRY); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
        TURN { MOVE(player, MOVE_SCRATCH); }
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        ABILITY_POPUP(opponent, ABILITY_ORCHARD_BREEZE);
        MESSAGE("The opposing Cherrihog picked a fresh Sitrus Berry from its basket!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        NOT ABILITY_POPUP(opponent, ABILITY_ORCHARD_BREEZE);
    }
}

TEST("Cherrihog only comes down from blooming or fruiting Cheri trees by day")
{
    enum BerryId cheri = ItemIdToBerryType(ITEM_CHERI_BERRY);
    enum BerryId oran = ItemIdToBerryType(ITEM_ORAN_BERRY);
    EXPECT(CanCherrihogAppearAtBerryTree(cheri, BERRY_STAGE_FLOWERING, TIME_DAY));
    EXPECT(CanCherrihogAppearAtBerryTree(cheri, BERRY_STAGE_BERRIES, TIME_MORNING));
    EXPECT(CanCherrihogAppearAtBerryTree(cheri, BERRY_STAGE_BERRIES, TIME_EVENING));
    EXPECT(!CanCherrihogAppearAtBerryTree(cheri, BERRY_STAGE_BERRIES, TIME_NIGHT));
    EXPECT(!CanCherrihogAppearAtBerryTree(cheri, BERRY_STAGE_SPROUTED, TIME_DAY));
    EXPECT(!CanCherrihogAppearAtBerryTree(oran, BERRY_STAGE_BERRIES, TIME_DAY));
    EXPECT_EQ(GetCherrihogBerryTreeLevel(0), 8);
    EXPECT_EQ(GetCherrihogBerryTreeLevel(8), 48);
}
