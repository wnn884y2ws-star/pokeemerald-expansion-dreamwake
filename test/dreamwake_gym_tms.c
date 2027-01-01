#include "global.h"
#include "test/battle.h"
#include "item.h"
#include "constants/items.h"

// Checks for Pokémon Dreamwake's eight Gym Leader signature moves (TM58-TM65).

TEST("Gym TMs: TM58-TM65 teach the eight signature moves in Gym order")
{
    EXPECT_EQ(ITEM_TM_SILK_SNARE, ITEM_TM58);
    EXPECT_EQ(ITEM_TM_EQUINOX_ROAR, ITEM_TM65);
    EXPECT_EQ(GetItemTMHMMoveId(ITEM_TM58), MOVE_SILK_SNARE);
    EXPECT_EQ(GetItemTMHMMoveId(ITEM_TM59), MOVE_ECLIPSE_FEINT);
    EXPECT_EQ(GetItemTMHMMoveId(ITEM_TM60), MOVE_ARC_WELD);
    EXPECT_EQ(GetItemTMHMMoveId(ITEM_TM61), MOVE_THERMAL_TREMOR);
    EXPECT_EQ(GetItemTMHMMoveId(ITEM_TM62), MOVE_LUCID_RIBBON);
    EXPECT_EQ(GetItemTMHMMoveId(ITEM_TM63), MOVE_BRIAR_TONIC);
    EXPECT_EQ(GetItemTMHMMoveId(ITEM_TM64), MOVE_ASTRAL_LANTERN);
    EXPECT_EQ(GetItemTMHMMoveId(ITEM_TM65), MOVE_EQUINOX_ROAR);
}

TEST("Gym TMs: the bag holds every TM and HM at once")
{
    u32 i;

    ASSUME((u32)NUM_ALL_MACHINES > (u32)BAG_TMHM_COUNT);
    ClearBag();
    for (i = 1; i <= NUM_ALL_MACHINES; i++)
        EXPECT(AddBagItem(GetTMHMItemId(i), 1));
    for (i = 1; i <= NUM_ALL_MACHINES; i++)
        EXPECT(CheckBagHasItem(GetTMHMItemId(i), 1));
    ClearBag();
    EXPECT(!IsBagPocketNonEmpty(POCKET_TM_HM));
}

TEST("Gym TMs: new move types, categories, power and targets")
{
    EXPECT_EQ(GetMoveType(MOVE_SILK_SNARE), TYPE_BUG);
    EXPECT_EQ(GetMovePower(MOVE_SILK_SNARE), 55);
    EXPECT_EQ(GetMoveTarget(MOVE_SILK_SNARE), TARGET_BOTH);
    EXPECT_EQ(GetMoveType(MOVE_ECLIPSE_FEINT), TYPE_DARK);
    EXPECT_EQ(GetMovePower(MOVE_ECLIPSE_FEINT), 65);
    EXPECT_EQ(GetMoveType(MOVE_ARC_WELD), TYPE_STEEL);
    EXPECT_EQ(GetMovePower(MOVE_ARC_WELD), 75);
    EXPECT(MoveMakesContact(MOVE_ARC_WELD));
    EXPECT_EQ(GetMoveType(MOVE_THERMAL_TREMOR), TYPE_GROUND);
    EXPECT_EQ(GetMoveTarget(MOVE_THERMAL_TREMOR), TARGET_BOTH);
    EXPECT_EQ(GetMoveType(MOVE_LUCID_RIBBON), TYPE_FAIRY);
    EXPECT_EQ(GetMoveType(MOVE_BRIAR_TONIC), TYPE_GRASS);
    EXPECT(IsHealingMove(MOVE_BRIAR_TONIC));
    EXPECT_EQ(GetMoveTarget(MOVE_ASTRAL_LANTERN), TARGET_BOTH);
    EXPECT_EQ(GetMoveType(MOVE_EQUINOX_ROAR), TYPE_DRAGON);
    EXPECT_EQ(GetMovePower(MOVE_EQUINOX_ROAR), 95);
    EXPECT(IsSoundMove(MOVE_EQUINOX_ROAR));
}

// --- Silk Snare

DOUBLE_BATTLE_TEST("Silk Snare hits both foes and lowers their Speed")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_SILK_SNARE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SILK_SNARE, playerLeft);
        HP_BAR(opponentLeft);
        HP_BAR(opponentRight);
    } THEN {
        EXPECT_EQ((s32)opponentLeft->statStages[STAT_SPEED], DEFAULT_STAT_STAGE - 1);
        EXPECT_EQ((s32)opponentRight->statStages[STAT_SPEED], DEFAULT_STAT_STAGE - 1);
        EXPECT_EQ((s32)playerRight->statStages[STAT_SPEED], DEFAULT_STAT_STAGE);
        EXPECT_EQ(playerRight->hp, playerRight->maxHP);
    }
}

SINGLE_BATTLE_TEST("Silk Snare doubles its power on a sleeping target without waking it", s16 damage)
{
    u32 status;
    PARAMETRIZE { status = STATUS1_NONE; }
    PARAMETRIZE { status = STATUS1_SLEEP_TURN(3); }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Status1(status); }
    } WHEN {
        TURN { MOVE(player, MOVE_SILK_SNARE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } THEN {
        EXPECT_EQ(opponent->status1 != 0, status != STATUS1_NONE);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(2.0), results[1].damage);
    }
}

// --- Eclipse Feint

DOUBLE_BATTLE_TEST("Eclipse Feint breaks Protect, raises Speed, and lets the ally through")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Speed(10); }
        PLAYER(SPECIES_WOBBUFFET) { Speed(9); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(5); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(4); }
    } WHEN {
        TURN {
            MOVE(opponentLeft, MOVE_PROTECT);
            MOVE(playerLeft, MOVE_ECLIPSE_FEINT, target: opponentLeft);
            MOVE(playerRight, MOVE_POUND, target: opponentLeft);
        }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_PROTECT, opponentLeft);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_ECLIPSE_FEINT, playerLeft);
        HP_BAR(opponentLeft);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_POUND, playerRight);
        HP_BAR(opponentLeft);
    } THEN {
        EXPECT_EQ((s32)playerLeft->statStages[STAT_SPEED], DEFAULT_STAT_STAGE + 1);
    }
}

SINGLE_BATTLE_TEST("Eclipse Feint gives no Speed when there is no guard to break")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_ECLIPSE_FEINT); }
    } THEN {
        EXPECT_EQ((s32)player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Eclipse Feint breaks a guard in Singles even if the hit knocks the target out")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Speed(1); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(100); HP(1); }
        OPPONENT(SPECIES_WYNAUT) { Speed(1); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_DETECT); MOVE(player, MOVE_ECLIPSE_FEINT); SEND_OUT(opponent, 1); }
    } THEN {
        EXPECT_EQ((s32)player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE + 1);
    }
}

// --- Arc Weld

DOUBLE_BATTLE_TEST("Arc Weld raises the ally's Defense")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_ARC_WELD, target: opponentLeft); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_ARC_WELD, playerLeft);
        HP_BAR(opponentLeft);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STATS_CHANGE, playerRight);
    } THEN {
        EXPECT_EQ((s32)playerRight->statStages[STAT_DEF], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ((s32)playerLeft->statStages[STAT_DEF], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Arc Weld can paralyze and boosts nobody in Singles")
{
    GIVEN {
        ASSUME(MoveHasAdditionalEffect(MOVE_ARC_WELD, MOVE_EFFECT_PARALYSIS));
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_ARC_WELD); }
    } SCENE {
        HP_BAR(opponent);
        STATUS_ICON(opponent, paralysis: TRUE);
    } THEN {
        EXPECT_EQ((s32)player->statStages[STAT_DEF], DEFAULT_STAT_STAGE);
    }
}

// --- Thermal Tremor

DOUBLE_BATTLE_TEST("Thermal Tremor burns both foes and never touches the ally")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_THERMAL_TREMOR); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_THERMAL_TREMOR, playerLeft);
        HP_BAR(opponentLeft);
        HP_BAR(opponentRight);
        STATUS_ICON(opponentLeft, burn: TRUE);
        STATUS_ICON(opponentRight, burn: TRUE);
    } THEN {
        EXPECT_EQ(playerRight->hp, playerRight->maxHP);
        EXPECT_EQ(playerRight->status1, STATUS1_NONE);
    }
}

// --- Lucid Ribbon

DOUBLE_BATTLE_TEST("Lucid Ribbon wakes a sleeping ally and heals a quarter of its HP")
{
    s16 healed;

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Speed(10); }
        PLAYER(SPECIES_WOBBUFFET) { Speed(1); MaxHP(400); HP(100); Status1(STATUS1_SLEEP_TURN(3)); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(5); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(4); }
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_LUCID_RIBBON, target: opponentLeft); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_LUCID_RIBBON, playerLeft);
        HP_BAR(opponentLeft);
        HP_BAR(playerRight, captureDamage: &healed);
    } THEN {
        EXPECT_EQ(healed, -100);
        EXPECT_EQ(playerRight->status1, STATUS1_NONE);
    }
}

DOUBLE_BATTLE_TEST("Lucid Ribbon clears an ally's drowsiness and heals it")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Speed(1); }
        PLAYER(SPECIES_WOBBUFFET) { Speed(2); MaxHP(400); HP(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(10); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(9); }
    } WHEN {
        TURN {
            MOVE(opponentLeft, MOVE_YAWN, target: playerRight);
            MOVE(playerLeft, MOVE_LUCID_RIBBON, target: opponentLeft);
        }
        TURN { }
    } THEN {
        EXPECT_EQ(playerRight->status1, STATUS1_NONE);
        EXPECT_EQ(playerRight->hp, 200);
    }
}

DOUBLE_BATTLE_TEST("Lucid Ribbon does not heal an ally that is wide awake")
{
    u32 status;
    PARAMETRIZE { status = STATUS1_NONE; }
    PARAMETRIZE { status = STATUS1_PARALYSIS; }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WOBBUFFET) { MaxHP(400); HP(100); Status1(status); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_LUCID_RIBBON, target: opponentLeft); }
    } THEN {
        EXPECT_EQ(playerRight->hp, 100);
        EXPECT_EQ(playerRight->status1, status);
    }
}

SINGLE_BATTLE_TEST("Lucid Ribbon does not heal anyone in Singles")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { MaxHP(400); HP(100); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_LUCID_RIBBON); }
    } THEN {
        EXPECT_EQ(player->hp, 100);
    }
}

// --- Briar Tonic

SINGLE_BATTLE_TEST("Briar Tonic drains half the damage in Singles")
{
    s16 damage, healed;

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { MaxHP(400); HP(100); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_BRIAR_TONIC); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_BRIAR_TONIC, player);
        HP_BAR(opponent, captureDamage: &damage);
        HP_BAR(player, captureDamage: &healed);
    } THEN {
        EXPECT_MUL_EQ(damage, Q_4_12(-0.5), healed);
    }
}

DOUBLE_BATTLE_TEST("Briar Tonic splits its drain with a hurt ally")
{
    s16 damage, healedUser, healedAlly;

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { MaxHP(400); HP(100); }
        PLAYER(SPECIES_WOBBUFFET) { MaxHP(400); HP(100); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_BRIAR_TONIC, target: opponentLeft); }
    } SCENE {
        HP_BAR(opponentLeft, captureDamage: &damage);
        HP_BAR(playerLeft, captureDamage: &healedUser);
        HP_BAR(playerRight, captureDamage: &healedAlly);
    } THEN {
        EXPECT_MUL_EQ(damage, Q_4_12(-0.25), healedUser);
        EXPECT_EQ(healedUser, healedAlly);
    }
}

DOUBLE_BATTLE_TEST("Briar Tonic gives the user the full drain when the ally needs none")
{
    s16 damage, healed;
    u32 allyHp;
    PARAMETRIZE { allyHp = 400; }
    PARAMETRIZE { allyHp = 0; }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { MaxHP(400); HP(100); }
        PLAYER(SPECIES_WOBBUFFET) { MaxHP(400); HP(allyHp); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_BRIAR_TONIC, target: opponentLeft); }
    } SCENE {
        HP_BAR(opponentLeft, captureDamage: &damage);
        HP_BAR(playerLeft, captureDamage: &healed);
    } THEN {
        EXPECT_MUL_EQ(damage, Q_4_12(-0.5), healed);
    }
}

DOUBLE_BATTLE_TEST("Briar Tonic still heals a hurt ally when the user is at full HP")
{
    s16 damage, healed;

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { MaxHP(400); HP(400); }
        PLAYER(SPECIES_WOBBUFFET) { MaxHP(400); HP(100); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_BRIAR_TONIC, target: opponentLeft); }
    } SCENE {
        HP_BAR(opponentLeft, captureDamage: &damage);
        HP_BAR(playerRight, captureDamage: &healed);
    } THEN {
        EXPECT_MUL_EQ(damage, Q_4_12(-0.25), healed);
    }
}

// --- Astral Lantern

DOUBLE_BATTLE_TEST("Astral Lantern shatters screens and hits both foes at full strength", s16 left, s16 right)
{
    u32 screen;
    PARAMETRIZE { screen = MOVE_CELEBRATE; }
    PARAMETRIZE { screen = MOVE_LIGHT_SCREEN; }
    PARAMETRIZE { screen = MOVE_REFLECT; }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Speed(1); }
        PLAYER(SPECIES_WOBBUFFET) { Speed(1); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(10); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(9); }
    } WHEN {
        TURN { MOVE(opponentLeft, screen); MOVE(playerLeft, MOVE_ASTRAL_LANTERN); }
    } SCENE {
        HP_BAR(opponentLeft, captureDamage: &results[i].left);
        HP_BAR(opponentRight, captureDamage: &results[i].right);
    } THEN {
        EXPECT_EQ(gSideStatuses[B_SIDE_OPPONENT] & SIDE_STATUS_SCREEN_ANY, 0);
    } FINALLY {
        EXPECT_EQ(results[0].left, results[1].left);
        EXPECT_EQ(results[0].right, results[1].right);
        EXPECT_EQ(results[0].left, results[2].left);
    }
}

// --- Equinox Roar

SINGLE_BATTLE_TEST("Equinox Roar uses the higher of Attack and Sp. Atk", s16 damage)
{
    u32 atk, spAtk, defense, spDef;
    PARAMETRIZE { atk = 200; spAtk = 100; defense = 100; spDef = 200; }
    PARAMETRIZE { atk = 100; spAtk = 200; defense = 200; spDef = 100; }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Attack(atk); SpAttack(spAtk); }
        OPPONENT(SPECIES_WOBBUFFET) { Defense(defense); SpDefense(spDef); }
    } WHEN {
        TURN { MOVE(player, MOVE_EQUINOX_ROAR); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Equinox Roar counts stat stages when choosing its attacking stat", s16 damage)
{
    u32 boost;
    PARAMETRIZE { boost = MOVE_CELEBRATE; }
    PARAMETRIZE { boost = MOVE_SWORDS_DANCE; }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Attack(100); SpAttack(110); }
        OPPONENT(SPECIES_WOBBUFFET) { Defense(100); SpDefense(100); }
    } WHEN {
        TURN { MOVE(player, boost); }
        TURN { MOVE(player, MOVE_EQUINOX_ROAR); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_GT(results[1].damage, results[0].damage);
    }
}

SINGLE_BATTLE_TEST("Equinox Roar is resisted, not ignored, by Fairy types", s16 damage)
{
    u32 species;
    PARAMETRIZE { species = SPECIES_WOBBUFFET; }
    PARAMETRIZE { species = SPECIES_CLEFAIRY; }

    GIVEN {
        ASSUME(GetSpeciesType(SPECIES_CLEFAIRY, 0) == TYPE_FAIRY);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(species) { Defense(100); SpDefense(100); }
    } WHEN {
        TURN { MOVE(player, MOVE_EQUINOX_ROAR); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(0.5), results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Equinox Roar clears weather and terrain")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_RAIN_DANCE); MOVE(opponent, MOVE_GRASSY_TERRAIN); }
        TURN { MOVE(player, MOVE_EQUINOX_ROAR); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_EQUINOX_ROAR, player);
        HP_BAR(opponent);
        MESSAGE("The rain stopped.");
    } THEN {
        EXPECT_EQ(gBattleWeather, B_WEATHER_NONE);
        EXPECT_EQ((u32)gFieldTimers.terrain, B_TERRAIN_NONE);
    }
}

SINGLE_BATTLE_TEST("Equinox Roar clears the field even when it knocks the target out")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { HP(1); Speed(1); }
        OPPONENT(SPECIES_WYNAUT) { Speed(1); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_SUNNY_DAY); MOVE(player, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_EQUINOX_ROAR); SEND_OUT(opponent, 1); }
    } THEN {
        EXPECT_EQ(gBattleWeather, B_WEATHER_NONE);
    }
}

// --- Animations: run each from both sides so leaks and mirroring bugs show up.

static const u16 sGymMoves[] =
{
    MOVE_SILK_SNARE, MOVE_ECLIPSE_FEINT, MOVE_ARC_WELD, MOVE_THERMAL_TREMOR,
    MOVE_LUCID_RIBBON, MOVE_BRIAR_TONIC, MOVE_ASTRAL_LANTERN, MOVE_EQUINOX_ROAR,
};

SINGLE_BATTLE_TEST("Gym move animations play cleanly from both sides in Singles")
{
    u32 move = 0, j;
    FORCE_MOVE_ANIM(TRUE);
    for (j = 0; j < ARRAY_COUNT(sGymMoves); j++)
        PARAMETRIZE { move = sGymMoves[j]; }

    GIVEN {
        // Limber, so Arc Weld's paralysis can't stop the reply.
        PLAYER(SPECIES_HITMONLEE) { Ability(ABILITY_LIMBER); }
        OPPONENT(SPECIES_HITMONLEE) { Ability(ABILITY_LIMBER); }
    } WHEN {
        TURN { MOVE(player, move); }
        TURN { MOVE(opponent, move); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        ANIMATION(ANIM_TYPE_MOVE, move, opponent);
    } THEN {
        FORCE_MOVE_ANIM(FALSE);
    }
}

DOUBLE_BATTLE_TEST("Gym move animations play cleanly from both sides in Doubles")
{
    u32 move = 0, j;
    FORCE_MOVE_ANIM(TRUE);
    for (j = 0; j < ARRAY_COUNT(sGymMoves); j++)
        PARAMETRIZE { move = sGymMoves[j]; }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(playerLeft, move, target: opponentLeft); }
        TURN { MOVE(opponentRight, move, target: playerRight); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, playerLeft);
        ANIMATION(ANIM_TYPE_MOVE, move, opponentRight);
    } THEN {
        FORCE_MOVE_ANIM(FALSE);
    }
}
