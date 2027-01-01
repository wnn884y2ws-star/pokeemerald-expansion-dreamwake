#include "global.h"
#include "event_data.h"
#include "item.h"
#include "test/battle.h"

// Pokémon Dreamwake v2 mechanics pack: custom moves, abilities and held items.
// See docs/design/v2-pokedex.md, section 2.

// Day and night: the broken day-night cycle (set through VAR_DREAMWAKE_LEGEND_CHOICE) pins the clock.
TEST("Dreamwake v2: TMs teach the new moves")
{
    EXPECT_EQ(GetItemTMHMMoveId(ITEM_TM51), MOVE_CAFFEINATE);
    EXPECT_EQ(GetItemTMHMMoveId(ITEM_TM52), MOVE_REM_CYCLE);
    EXPECT_EQ(GetItemTMHMMoveId(ITEM_TM53), MOVE_LULLABY_PULSE);
    EXPECT_EQ(GetItemTMHMMoveId(ITEM_TM54), MOVE_RUDE_AWAKENING);
    EXPECT_EQ(GetItemTMHMMoveId(ITEM_TM55), MOVE_MIDNIGHT_TOLL);
    EXPECT_EQ(GetItemTMHMMoveId(ITEM_TM56), MOVE_SOLAR_SURGE);
    EXPECT_EQ(GetItemTMHMMoveId(ITEM_TM57), MOVE_WAKE_UP_CALL);
}

// --- Moves ---

SINGLE_BATTLE_TEST("Dreamwake v2: Caffeinate sharply raises Speed, cures drowsiness and blocks sleep")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Speed(1); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(100); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_YAWN); MOVE(player, MOVE_CAFFEINATE); }
        TURN { MOVE(opponent, MOVE_SPORE); MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CAFFEINATE, player);
        NOT STATUS_ICON(player, sleep: TRUE);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE + 2);
        EXPECT_EQ((u32)player->volatiles.yawn, 0);
        EXPECT_EQ(player->status1, STATUS1_NONE);
    }
}

SINGLE_BATTLE_TEST("Dreamwake v2: Caffeinate's sleep block wears off after 3 turns")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Speed(1); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(100); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_CELEBRATE); MOVE(player, MOVE_CAFFEINATE); }
        TURN { MOVE(opponent, MOVE_CELEBRATE); MOVE(player, MOVE_CELEBRATE); }
        TURN { MOVE(opponent, MOVE_CELEBRATE); MOVE(player, MOVE_CELEBRATE); }
        TURN { MOVE(opponent, MOVE_SPORE); MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
        STATUS_ICON(player, sleep: TRUE);
    }
}

SINGLE_BATTLE_TEST("Dreamwake v2: REM Cycle heals half HP and costs one turn of sleep")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { MaxHP(200); HP(10); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_REM_CYCLE); }
        TURN { MOVE(player, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_REM_CYCLE, player);
        STATUS_ICON(player, sleep: TRUE);
        HP_BAR(player, damage: -100);
        MESSAGE("Wobbuffet is fast asleep.");
        MESSAGE("Wobbuffet woke up!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
    }
}

SINGLE_BATTLE_TEST("Dreamwake v2: Lullaby Pulse doubles against sleeping or drowsy targets", s16 damage)
{
    u32 status;
    enum Move setup;
    PARAMETRIZE { status = STATUS1_NONE; setup = MOVE_CELEBRATE; }
    PARAMETRIZE { status = STATUS1_SLEEP_TURN(5); setup = MOVE_CELEBRATE; }
    PARAMETRIZE { status = STATUS1_NONE; setup = MOVE_YAWN; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Status1(status); Speed(1); }
    } WHEN {
        TURN { MOVE(player, setup); }
        TURN { MOVE(player, MOVE_LULLABY_PULSE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, UQ_4_12(2.0), results[1].damage);
        // Yawn resolves at the end of the next turn, so the hit lands on a drowsy target.
        EXPECT_MUL_EQ(results[0].damage, UQ_4_12(2.0), results[2].damage);
    }
}

SINGLE_BATTLE_TEST("Dreamwake v2: Rude Awakening hits sleepers 1.5x and wakes them", s16 damage)
{
    u32 status;
    PARAMETRIZE { status = STATUS1_NONE; }
    PARAMETRIZE { status = STATUS1_SLEEP_TURN(5); }
    GIVEN {
        ASSUME(GetMovePriority(MOVE_RUDE_AWAKENING) == 1);
        PLAYER(SPECIES_WOBBUFFET) { Speed(1); }
        OPPONENT(SPECIES_WOBBUFFET) { Status1(status); Speed(100); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_CELEBRATE); MOVE(player, MOVE_RUDE_AWAKENING); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } THEN {
        EXPECT_EQ(opponent->status1, STATUS1_NONE);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, UQ_4_12(1.5), results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Dreamwake v2: Rude Awakening hits 1.5x on the turn the user wakes up", s16 damage)
{
    u32 status;
    PARAMETRIZE { status = STATUS1_NONE; }
    PARAMETRIZE { status = STATUS1_SLEEP_TURN(1); }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Status1(status); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_RUDE_AWAKENING); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, UQ_4_12(1.5), results[1].damage);
    }
}

DOUBLE_BATTLE_TEST("Dreamwake v2: Nightmare Tether drains the target while any battler sleeps (Doubles)")
{
    u32 status;
    PARAMETRIZE { status = STATUS1_NONE; }
    PARAMETRIZE { status = STATUS1_SLEEP_TURN(5); }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT) { Status1(status); }
        OPPONENT(SPECIES_WOBBUFFET) { MaxHP(160); HP(160); }
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_NIGHTMARE_TETHER, target: opponentLeft); }
    } THEN {
        EXPECT_EQ((u32)opponentLeft->volatiles.escapePrevention, TRUE);
        EXPECT_EQ(opponentLeft->hp, status == STATUS1_NONE ? 160 : 140);
    }
}

SINGLE_BATTLE_TEST("Dreamwake v2: Dream Swap passes sleep to the foe and heals the user")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Status1(STATUS1_SLEEP_TURN(5)); MaxHP(200); HP(50); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_DREAM_SWAP); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_DREAM_SWAP, player);
        STATUS_ICON(opponent, sleep: TRUE);
        HP_BAR(player, damage: -50);
    } THEN {
        EXPECT_EQ(player->status1, STATUS1_NONE);
        EXPECT(opponent->status1 & STATUS1_SLEEP);
    }
}

SINGLE_BATTLE_TEST("Dreamwake v2: Dream Swap fails without a status to pass on")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { MaxHP(200); HP(50); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_DREAM_SWAP); }
    } SCENE {
        MESSAGE("But it failed!");
    } THEN {
        EXPECT_EQ(player->hp, 50);
    }
}

DOUBLE_BATTLE_TEST("Dreamwake v2: Midnight Toll hits both foes and only lowers Sp. Def at night")
{
    u32 night;
    PARAMETRIZE { night = FALSE; }
    PARAMETRIZE { night = TRUE; }
    GIVEN {
        VAR_SET(VAR_DREAMWAKE_LEGEND_CHOICE, night ? DREAMWAKE_CHOICE_VIGILION : DREAMWAKE_CHOICE_SOMNYX);
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_MIDNIGHT_TOLL, secondaryEffect: TRUE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_MIDNIGHT_TOLL, playerLeft);
    } THEN {
        EXPECT_LT(opponentLeft->hp, opponentLeft->maxHP);
        EXPECT_LT(opponentRight->hp, opponentRight->maxHP);
        EXPECT_EQ(opponentRight->statStages[STAT_SPDEF], night ? DEFAULT_STAT_STAGE - 1 : DEFAULT_STAT_STAGE);
        EXPECT_EQ(opponentLeft->statStages[STAT_SPDEF], night ? DEFAULT_STAT_STAGE - 1 : DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Dreamwake v2: Solar Surge is 20% stronger in daylight", s16 damage)
{
    u32 day;
    PARAMETRIZE { day = FALSE; }
    PARAMETRIZE { day = TRUE; }
    GIVEN {
        VAR_SET(VAR_DREAMWAKE_LEGEND_CHOICE, day ? DREAMWAKE_CHOICE_SOMNYX : DREAMWAKE_CHOICE_VIGILION);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SOLAR_SURGE, secondaryEffect: FALSE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, UQ_4_12(1.2), results[1].damage);
    }
}

DOUBLE_BATTLE_TEST("Dreamwake v2: Wake-Up Call wakes the ally and raises Attack and Sp. Atk")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Speed(100); }
        PLAYER(SPECIES_WYNAUT) { Status1(STATUS1_SLEEP_TURN(5)); Speed(1); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(50); }
        OPPONENT(SPECIES_WYNAUT) { Speed(40); }
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_WAKE_UP_CALL, target: playerRight); MOVE(playerRight, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_WAKE_UP_CALL, playerLeft);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, playerRight);
    } THEN {
        EXPECT_EQ(playerRight->status1, STATUS1_NONE);
        EXPECT_EQ(playerRight->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(playerRight->statStages[STAT_SPATK], DEFAULT_STAT_STAGE + 1);
    }
}

DOUBLE_BATTLE_TEST("Dreamwake v2: Wake-Up Call clears drowsiness without a boost")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Speed(10); }
        PLAYER(SPECIES_WYNAUT) { Speed(20); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(50); }
        OPPONENT(SPECIES_WYNAUT) { Speed(40); }
    } WHEN {
        TURN { MOVE(opponentLeft, MOVE_YAWN, target: playerRight); MOVE(playerLeft, MOVE_WAKE_UP_CALL, target: playerRight); }
        TURN {}
    } THEN {
        EXPECT_EQ(playerRight->status1, STATUS1_NONE);
        EXPECT_EQ((u32)playerRight->volatiles.yawn, 0);
        EXPECT_EQ(playerRight->statStages[STAT_ATK], DEFAULT_STAT_STAGE);
    }
}

DOUBLE_BATTLE_TEST("Dreamwake v2: Drowsy Mist makes both foes drowsy")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT);
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_DROWSY_MIST); }
        TURN {}
    } THEN {
        EXPECT(opponentLeft->status1 & STATUS1_SLEEP);
        EXPECT(opponentRight->status1 & STATUS1_SLEEP);
        EXPECT_EQ(playerRight->status1, STATUS1_NONE);
    }
}

// --- Abilities ---

SINGLE_BATTLE_TEST("Dreamwake v2: Wake Streak raises Speed each waking turn and resets on sleep")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_WAKE_STREAK); Speed(1); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(100); }
    } WHEN {
        TURN {}
        TURN {}
        TURN { MOVE(opponent, MOVE_SPORE); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_WAKE_STREAK);
        ABILITY_POPUP(player, ABILITY_WAKE_STREAK);
        STATUS_ICON(player, sleep: TRUE);
        ABILITY_POPUP(player, ABILITY_WAKE_STREAK);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE);
    }
}

DOUBLE_BATTLE_TEST("Dreamwake v2: Slumber Siphon draws a sleep move aimed at its partner and heals")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_SPORE; }
    PARAMETRIZE { move = MOVE_YAWN; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT) { Ability(ABILITY_SLUMBER_SIPHON); MaxHP(200); HP(100); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(opponentLeft, move, target: playerLeft); }
    } SCENE {
        ABILITY_POPUP(playerRight, ABILITY_SLUMBER_SIPHON);
        HP_BAR(playerRight, damage: -50);
    } THEN {
        EXPECT_EQ(playerLeft->status1, STATUS1_NONE);
        EXPECT_EQ((u32)playerLeft->volatiles.yawn, 0);
        EXPECT(playerRight->status1 & STATUS1_SLEEP);
    }
}

SINGLE_BATTLE_TEST("Dreamwake v2: Lucid Dreamer attacks while asleep at 75% power", s16 damage)
{
    u32 status;
    PARAMETRIZE { status = STATUS1_NONE; }
    PARAMETRIZE { status = STATUS1_SLEEP_TURN(5); }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_LUCID_DREAMER); Status1(status); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, UQ_4_12(0.75), results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Dreamwake v2: Snooze Button makes the attacker drowsy once")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_SNOOZE_BUTTON); MaxHP(400); HP(201); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_SCRATCH); }
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_SNOOZE_BUTTON);
        MESSAGE("The opposing Wobbuffet grew drowsy!");
        STATUS_ICON(opponent, sleep: TRUE);
        NOT ABILITY_POPUP(player, ABILITY_SNOOZE_BUTTON);
    }
}

SINGLE_BATTLE_TEST("Dreamwake v2: Overclocked can't be put to sleep")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_OVERCLOCKED); }
    } WHEN {
        TURN { MOVE(player, MOVE_SPORE); }
    } SCENE {
        NOT STATUS_ICON(opponent, sleep: TRUE);
    }
}

SINGLE_BATTLE_TEST("Dreamwake v2: Overclocked boosts secondary-effect moves and takes 1/16 recoil", s16 damage)
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_TELEPATHY; }
    PARAMETRIZE { ability = ABILITY_OVERCLOCKED; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ability); MaxHP(160); HP(160); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_EMBER, secondaryEffect: FALSE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } THEN {
        EXPECT_EQ(player->hp, ability == ABILITY_OVERCLOCKED ? 150 : 160);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, UQ_4_12(1.2), results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Dreamwake v2: Circadian Rhythm boosts Attack by day and Sp. Atk by night", s16 physical, s16 special)
{
    u32 day;
    enum Ability ability;
    PARAMETRIZE { day = TRUE;  ability = ABILITY_TELEPATHY; }
    PARAMETRIZE { day = TRUE;  ability = ABILITY_CIRCADIAN_RHYTHM; }
    PARAMETRIZE { day = FALSE; ability = ABILITY_TELEPATHY; }
    PARAMETRIZE { day = FALSE; ability = ABILITY_CIRCADIAN_RHYTHM; }
    GIVEN {
        VAR_SET(VAR_DREAMWAKE_LEGEND_CHOICE, day ? DREAMWAKE_CHOICE_SOMNYX : DREAMWAKE_CHOICE_VIGILION);
        PLAYER(SPECIES_WOBBUFFET) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
        TURN { MOVE(player, MOVE_SWIFT); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].physical);
        HP_BAR(opponent, captureDamage: &results[i].special);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].physical, UQ_4_12(1.2), results[1].physical);
        EXPECT_EQ(results[0].special, results[1].special);
        EXPECT_EQ(results[2].physical, results[3].physical);
        EXPECT_MUL_EQ(results[2].special, UQ_4_12(1.2), results[3].special);
    }
}

DOUBLE_BATTLE_TEST("Dreamwake v2: Shared Dream heals the partner when the user heals")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_RECOVER; }
    PARAMETRIZE { move = MOVE_REM_CYCLE; }
    PARAMETRIZE { move = MOVE_REST; }
    PARAMETRIZE { move = MOVE_GIGA_DRAIN; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_SHARED_DREAM); MaxHP(400); HP(100); }
        PLAYER(SPECIES_WYNAUT) { MaxHP(160); HP(100); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(playerLeft, move, target: move == MOVE_GIGA_DRAIN ? opponentLeft : playerLeft); }
    } SCENE {
        MESSAGE("Wynaut shared the dream and regained HP!");
    } THEN {
        EXPECT_EQ(playerRight->hp, 110);
    }
}

DOUBLE_BATTLE_TEST("Dreamwake v2: two Shared Dream partners don't heal each other forever")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_SHARED_DREAM); MaxHP(400); HP(100); }
        PLAYER(SPECIES_WYNAUT) { Ability(ABILITY_SHARED_DREAM); MaxHP(160); HP(100); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN { MOVE(playerLeft, MOVE_RECOVER); }
    } THEN {
        EXPECT_EQ(playerLeft->hp, 300);
        EXPECT_EQ(playerRight->hp, 110);
    }
}

DOUBLE_BATTLE_TEST("Dreamwake v2: Shift Handoff speeds up the replacement until the next turn ends")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_SHIFT_HANDOFF); }
        PLAYER(SPECIES_WYNAUT) { Ability(ABILITY_TELEPATHY); }
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_TELEPATHY); }
        OPPONENT(SPECIES_WYNAUT) { Ability(ABILITY_TELEPATHY); }
    } WHEN {
        TURN { SWITCH(playerLeft, 2); }
        TURN {}
    } SCENE {
        MESSAGE("Wobbuffet took over the shift!");
        MESSAGE("Wobbuffet's shift boost wore off!");
    } THEN {
        EXPECT_EQ(playerLeft->statStages[STAT_SPEED], DEFAULT_STAT_STAGE);
    }
}

SINGLE_BATTLE_TEST("Dreamwake v2: Shift Handoff works on U-turn but not when forced out")
{
    enum Move move;
    PARAMETRIZE { move = MOVE_U_TURN; }
    PARAMETRIZE { move = MOVE_ROAR; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Ability(ABILITY_SHIFT_HANDOFF); }
        PLAYER(SPECIES_WYNAUT) { Ability(ABILITY_TELEPATHY); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        if (move == MOVE_U_TURN)
            TURN { MOVE(player, MOVE_U_TURN); SEND_OUT(player, 1); }
        else
            TURN { MOVE(opponent, MOVE_ROAR); }
    } SCENE {
        if (move == MOVE_U_TURN)
            MESSAGE("Wynaut took over the shift!");
    } THEN {
        EXPECT_EQ(player->species, SPECIES_WYNAUT);
        EXPECT_EQ(player->statStages[STAT_SPEED], move == MOVE_U_TURN ? DEFAULT_STAT_STAGE + 1 : DEFAULT_STAT_STAGE);
    }
}

// --- Held items ---

SINGLE_BATTLE_TEST("Dreamwake v2: Espresso Shot cures sleep once and raises Speed")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Item(ITEM_ESPRESSO_SHOT); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_SPORE); }
        TURN { MOVE(opponent, MOVE_SPORE); }
    } SCENE {
        MESSAGE("Wobbuffet drank its Espresso Shot!");
        STATUS_ICON(player, sleep: TRUE);
    } THEN {
        EXPECT_EQ(player->item, ITEM_NONE);
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE + 1);
    }
}

SINGLE_BATTLE_TEST("Dreamwake v2: Espresso Shot undoes a Speed drop and raises Speed")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Item(ITEM_ESPRESSO_SHOT); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_SCARY_FACE); }
    } SCENE {
        MESSAGE("Wobbuffet drank its Espresso Shot!");
    } THEN {
        EXPECT_EQ(player->item, ITEM_NONE);
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE + 1);
    }
}

SINGLE_BATTLE_TEST("Dreamwake v2: Weighted Blanket cuts damage by 20% while asleep", s16 damage)
{
    enum Item item;
    PARAMETRIZE { item = ITEM_NONE; }
    PARAMETRIZE { item = ITEM_WEIGHTED_BLANKET; }
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Item(item); Status1(STATUS1_SLEEP_TURN(5)); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_SCRATCH); }
    } SCENE {
        HP_BAR(player, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, UQ_4_12(0.8), results[1].damage);
    }
}

DOUBLE_BATTLE_TEST("Dreamwake v2: Weighted Blanket heals only its sleeping holder each turn")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Item(ITEM_WEIGHTED_BLANKET); Status1(STATUS1_SLEEP_TURN(5)); MaxHP(160); HP(100); }
        PLAYER(SPECIES_WYNAUT) { Item(ITEM_WEIGHTED_BLANKET); MaxHP(160); HP(100); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WYNAUT);
    } WHEN {
        TURN {}
    } THEN {
        EXPECT_EQ(playerLeft->hp, 110);
        EXPECT_EQ(playerRight->hp, 100);
    }
}

SINGLE_BATTLE_TEST("Dreamwake v2: Pocket Sundial boosts the types that match the time of day", s16 damage)
{
    u32 day;
    enum Move move;
    enum Item item;
    PARAMETRIZE { day = TRUE;  move = MOVE_EMBER;       item = ITEM_NONE; }
    PARAMETRIZE { day = TRUE;  move = MOVE_EMBER;       item = ITEM_POCKET_SUNDIAL; }
    PARAMETRIZE { day = FALSE; move = MOVE_EMBER;       item = ITEM_NONE; }
    PARAMETRIZE { day = FALSE; move = MOVE_EMBER;       item = ITEM_POCKET_SUNDIAL; }
    PARAMETRIZE { day = FALSE; move = MOVE_FAIRY_WIND;  item = ITEM_NONE; }
    PARAMETRIZE { day = FALSE; move = MOVE_FAIRY_WIND;  item = ITEM_POCKET_SUNDIAL; }
    GIVEN {
        VAR_SET(VAR_DREAMWAKE_LEGEND_CHOICE, day ? DREAMWAKE_CHOICE_SOMNYX : DREAMWAKE_CHOICE_VIGILION);
        PLAYER(SPECIES_WOBBUFFET) { Item(item); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, move, secondaryEffect: FALSE); }
    } SCENE {
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, UQ_4_12(1.2), results[1].damage);
        EXPECT_EQ(results[2].damage, results[3].damage);
        EXPECT_MUL_EQ(results[4].damage, UQ_4_12(1.2), results[5].damage);
    }
}

SINGLE_BATTLE_TEST("Dreamwake v2: Alarm Charm wakes a turn early and raises Attack and Sp. Atk")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Item(ITEM_ALARM_CHARM); Status1(STATUS1_SLEEP_TURN(2)); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); }
    } SCENE {
        MESSAGE("Wobbuffet woke up!");
        MESSAGE("Wobbuffet's Alarm Charm rang!");
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, player);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_ATK], DEFAULT_STAT_STAGE + 1);
        EXPECT_EQ(player->statStages[STAT_SPATK], DEFAULT_STAT_STAGE + 1);
    }
}

AI_SINGLE_BATTLE_TEST("Dreamwake v2: AI prefers Caffeinate to doing nothing")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_TRY_TO_FAINT);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_SPLASH, MOVE_CAFFEINATE); }
    } WHEN {
        TURN { EXPECT_MOVE(opponent, MOVE_CAFFEINATE); }
    }
}

AI_DOUBLE_BATTLE_TEST("Dreamwake v2: AI uses Drowsy Mist on two awake, healthy foes")
{
    GIVEN {
        AI_FLAGS(AI_FLAG_CHECK_BAD_MOVE | AI_FLAG_CHECK_VIABILITY | AI_FLAG_TRY_TO_FAINT);
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_SPLASH, MOVE_DROWSY_MIST); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_SPLASH, MOVE_CELEBRATE); }
    } WHEN {
        TURN { EXPECT_MOVE(opponentLeft, MOVE_DROWSY_MIST); }
    }
}

TEST("Dreamwake TMs are reusable")
{
    EXPECT_EQ(I_REUSABLE_TMS, TRUE);
    // Every TM, including Dreamwake's custom ones, is kept after use and can't be sold.
    for (u32 i = 1; i <= NUM_TECHNICAL_MACHINES; i++)
        EXPECT(GetItemImportance(GetTMHMItemId(i)));
}
