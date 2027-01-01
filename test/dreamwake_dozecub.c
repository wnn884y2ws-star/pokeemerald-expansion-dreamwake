#include "global.h"
#include "test/battle.h"

// Checks for the ability arc of Pokémon Dreamwake's Dozecub -> Lumbruin -> Behemoss line.
// Types, stats, evolution levels and species abilities are in dreamwake_pseudo.c.

// Heavy Eyelids (Dozecub's ability): drowsy on entering battle, like Yawn.

SINGLE_BATTLE_TEST("Heavy Eyelids makes Dozecub drowsy on switch-in and it falls asleep at the end of the next turn")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_DOZECUB) { Ability(ABILITY_HEAVY_EYELIDS); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { SWITCH(player, 1); }
        TURN {}
    } SCENE {
        ABILITY_POPUP(player, ABILITY_HEAVY_EYELIDS);
        MESSAGE("Dozecub grew drowsy!");
        ANIMATION(ANIM_TYPE_STATUS, B_ANIM_STATUS_SLP, player);
        STATUS_ICON(player, sleep: TRUE);
    }
}

SINGLE_BATTLE_TEST("Heavy Eyelids leaves Dozecub awake until the turn after it enters")
{
    GIVEN {
        PLAYER(SPECIES_DOZECUB) { Ability(ABILITY_HEAVY_EYELIDS); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
    } SCENE {
        ABILITY_POPUP(player, ABILITY_HEAVY_EYELIDS);
        NOT STATUS_ICON(player, sleep: TRUE);
    } THEN {
        EXPECT_EQ(player->status1, STATUS1_NONE);
    }
}

SINGLE_BATTLE_TEST("Heavy Eyelids does not trigger if Dozecub already has a status condition")
{
    GIVEN {
        PLAYER(SPECIES_DOZECUB) { Ability(ABILITY_HEAVY_EYELIDS); Status1(STATUS1_PARALYSIS); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
        TURN {}
    } SCENE {
        NOT ABILITY_POPUP(player, ABILITY_HEAVY_EYELIDS);
    } THEN {
        EXPECT_EQ(player->status1, STATUS1_PARALYSIS);
    }
}

SINGLE_BATTLE_TEST("Heavy Eyelids does not trigger behind Safeguard")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_DOZECUB) { Ability(ABILITY_HEAVY_EYELIDS); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SAFEGUARD); }
        TURN { SWITCH(player, 1); }
        TURN {}
    } SCENE {
        NOT ABILITY_POPUP(player, ABILITY_HEAVY_EYELIDS);
    } THEN {
        EXPECT_EQ(player->status1, STATUS1_NONE);
    }
}

DOUBLE_BATTLE_TEST("Heavy Eyelids drowsiness can be cured by a First Responder partner")
{
    GIVEN {
        PLAYER(SPECIES_DOZECUB) { Ability(ABILITY_HEAVY_EYELIDS); }
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_WYNAUT) { Ability(ABILITY_FIRST_RESPONDER); }
        OPPONENT(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { SWITCH(playerRight, 2); }
        TURN {}
    } SCENE {
        ABILITY_POPUP(playerLeft, ABILITY_HEAVY_EYELIDS);
        ABILITY_POPUP(playerRight, ABILITY_FIRST_RESPONDER);
    } THEN {
        EXPECT_EQ(playerLeft->status1, STATUS1_NONE);
    }
}

// Groggy (Lumbruin's ability): a one-turn Slow Start that sleep moves can't miss.

SINGLE_BATTLE_TEST("Groggy halves Lumbruin's Attack on its first turn only", s16 turn1, s16 turn2)
{
    enum Ability ability;
    PARAMETRIZE { ability = ABILITY_EARTH_EATER; }
    PARAMETRIZE { ability = ABILITY_GROGGY; }
    GIVEN {
        ASSUME(GetMoveCategory(MOVE_SCRATCH) == DAMAGE_CATEGORY_PHYSICAL);
        PLAYER(SPECIES_LUMBRUIN) { Ability(ability); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); }
        TURN { MOVE(player, MOVE_SCRATCH); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        HP_BAR(opponent, captureDamage: &results[i].turn1);
        if (ability == ABILITY_GROGGY) {
            ABILITY_POPUP(player, ABILITY_GROGGY);
            MESSAGE("Lumbruin shook off its grogginess!");
        }
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        HP_BAR(opponent, captureDamage: &results[i].turn2);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].turn1, UQ_4_12(0.5), results[1].turn1);
        EXPECT_EQ(results[0].turn2, results[1].turn2);
    }
}

SINGLE_BATTLE_TEST("Groggy halves Lumbruin's Speed on its first turn only")
{
    GIVEN {
        PLAYER(SPECIES_LUMBRUIN) { Ability(ABILITY_GROGGY); Speed(100); }
        OPPONENT(SPECIES_WOBBUFFET) { Speed(99); }
    } WHEN {
        TURN { MOVE(player, MOVE_SCRATCH); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, MOVE_SCRATCH); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SCRATCH, player);
        ANIMATION(ANIM_TYPE_MOVE, MOVE_CELEBRATE, opponent);
    }
}

SINGLE_BATTLE_TEST("Sleep moves can't miss a Groggy Lumbruin on its first turn")
{
    PASSES_RANDOMLY(100, 100, RNG_ACCURACY);
    GIVEN {
        ASSUME(GetMoveAccuracy(MOVE_SING) < 100);
        PLAYER(SPECIES_LUMBRUIN) { Ability(ABILITY_GROGGY); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_SING); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SING, opponent);
        STATUS_ICON(player, sleep: TRUE);
    }
}

SINGLE_BATTLE_TEST("Sleep moves can miss Lumbruin again after its first turn")
{
    PASSES_RANDOMLY(55, 100, RNG_ACCURACY);
    GIVEN {
        ASSUME(GetMoveAccuracy(MOVE_SING) == 55);
        PLAYER(SPECIES_LUMBRUIN) { Ability(ABILITY_GROGGY); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN {}
        TURN { MOVE(opponent, MOVE_SING); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SING, opponent);
        STATUS_ICON(player, sleep: TRUE);
    }
}

SINGLE_BATTLE_TEST("Safeguard still protects a Groggy Lumbruin from sleep")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        PLAYER(SPECIES_LUMBRUIN) { Ability(ABILITY_GROGGY); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_SAFEGUARD); }
        TURN { SWITCH(player, 1); MOVE(opponent, MOVE_SING); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_GROGGY);
        NOT STATUS_ICON(player, sleep: TRUE);
    } THEN {
        EXPECT_EQ(player->status1, STATUS1_NONE);
    }
}

SINGLE_BATTLE_TEST("A Chesto Berry still wakes a Groggy Lumbruin")
{
    GIVEN {
        PLAYER(SPECIES_LUMBRUIN) { Ability(ABILITY_GROGGY); Item(ITEM_CHESTO_BERRY); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(opponent, MOVE_SING); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SING, opponent);
        STATUS_ICON(player, sleep: TRUE);
        STATUS_ICON(player, sleep: FALSE);
    } THEN {
        EXPECT_EQ(player->status1, STATUS1_NONE);
    }
}
