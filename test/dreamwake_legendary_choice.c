#include "global.h"
#include "battle_setup.h"
#include "event_data.h"
#include "test/overworld_script.h"
#include "test/test.h"
#include "constants/flags.h"
#include "constants/vars.h"
#include "config/wild_encounter.h"
#include "constants/battle_partner.h"
#include "constants/opponents.h"

// Checks for Pokémon Dreamwake's legendary choice and captures:
// - Dreaming Hollow (data/maps/CaveOfOrigin_B1F/scripts.inc): catch Somnyx or Vigilion at Lv45.
// - Sundial Spire top (data/maps/SkyPillar_Top/scripts.inc): Circadra's no-catch test, then the Lv70 catch.
// - The other legendary after the Elite Four: Somnyx in Seafloor Cavern Room 9 or
//   Vigilion in the Dawnwatch Vault (Magma Hideout 4F).

TEST("Circadra's story battle uses the Dreamwake no-catching flag")
{
    EXPECT_EQ(WE_FLAG_NO_CATCHING, FLAG_DREAMWAKE_NO_CATCHING);
    EXPECT_NE(FLAG_DREAMWAKE_NO_CATCHING, 0);
}

TEST("The legendary choice values are distinct and NONE is the new-game default")
{
    EXPECT_EQ(DREAMWAKE_CHOICE_NONE, 0);
    EXPECT_NE(DREAMWAKE_CHOICE_SOMNYX, DREAMWAKE_CHOICE_VIGILION);
    EXPECT_NE(DREAMWAKE_CHOICE_SOMNYX, DREAMWAKE_CHOICE_NONE);
    EXPECT_NE(DREAMWAKE_CHOICE_VIGILION, DREAMWAKE_CHOICE_NONE);
}

static void SetPostgameState(bool32 gameClear, u32 choice, bool32 caught)
{
    if (gameClear)
        FlagSet(FLAG_SYS_GAME_CLEAR);
    else
        FlagClear(FLAG_SYS_GAME_CLEAR);
    VarSet(VAR_DREAMWAKE_LEGEND_CHOICE, choice);
    if (caught)
        FlagSet(FLAG_CAUGHT_OTHER_LEGENDARY);
    else
        FlagClear(FLAG_CAUGHT_OTHER_LEGENDARY);
    VarSet(VAR_TEMP_1, 0);
}

TEST("Somnyx waits in the Seafloor Cavern after the Elite Four only if you caught Vigilion")
{
    u32 gameClear = 0, choice = 0, caught = 0;
    PARAMETRIZE { gameClear = FALSE; choice = DREAMWAKE_CHOICE_VIGILION; caught = FALSE; }
    PARAMETRIZE { gameClear = TRUE;  choice = DREAMWAKE_CHOICE_VIGILION; caught = FALSE; }
    PARAMETRIZE { gameClear = TRUE;  choice = DREAMWAKE_CHOICE_VIGILION; caught = TRUE; }
    PARAMETRIZE { gameClear = TRUE;  choice = DREAMWAKE_CHOICE_SOMNYX;   caught = FALSE; }
    PARAMETRIZE { gameClear = TRUE;  choice = DREAMWAKE_CHOICE_NONE;     caught = FALSE; }

    SetPostgameState(gameClear, choice, caught);
    FlagSet(FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_KYOGRE);

    RUN_OVERWORLD_SCRIPT(
        call SeafloorCavern_Room9_EventScript_TryShowSomnyx;
    );

    bool32 shown = gameClear && choice == DREAMWAKE_CHOICE_VIGILION && !caught;
    EXPECT_EQ(FlagGet(FLAG_HIDE_SEAFLOOR_CAVERN_ROOM_9_KYOGRE), !shown);
    EXPECT_EQ(VarGet(VAR_TEMP_1), shown ? 1 : 0);
}

TEST("Vigilion waits in the Dawnwatch Vault after the Elite Four only if you caught Somnyx")
{
    u32 gameClear = 0, choice = 0, caught = 0;
    PARAMETRIZE { gameClear = FALSE; choice = DREAMWAKE_CHOICE_SOMNYX;   caught = FALSE; }
    PARAMETRIZE { gameClear = TRUE;  choice = DREAMWAKE_CHOICE_SOMNYX;   caught = FALSE; }
    PARAMETRIZE { gameClear = TRUE;  choice = DREAMWAKE_CHOICE_SOMNYX;   caught = TRUE; }
    PARAMETRIZE { gameClear = TRUE;  choice = DREAMWAKE_CHOICE_VIGILION; caught = FALSE; }
    PARAMETRIZE { gameClear = TRUE;  choice = DREAMWAKE_CHOICE_NONE;     caught = FALSE; }

    SetPostgameState(gameClear, choice, caught);
    FlagSet(FLAG_HIDE_MAGMA_HIDEOUT_4F_GROUDON);

    RUN_OVERWORLD_SCRIPT(
        call MagmaHideout_4F_EventScript_TryShowVigilion;
    );

    bool32 shown = gameClear && choice == DREAMWAKE_CHOICE_SOMNYX && !caught;
    EXPECT_EQ(FlagGet(FLAG_HIDE_MAGMA_HIDEOUT_4F_GROUDON), !shown);
    EXPECT_EQ(VarGet(VAR_TEMP_1), shown ? 1 : 0);
}

TEST("Circadra only returns to the Sundial Spire top after the Elite Four, until it's caught")
{
    u32 gameClear = 0, caught = 0;
    PARAMETRIZE { gameClear = FALSE; caught = FALSE; }
    PARAMETRIZE { gameClear = TRUE;  caught = FALSE; }
    PARAMETRIZE { gameClear = TRUE;  caught = TRUE; }

    if (gameClear)
        FlagSet(FLAG_SYS_GAME_CLEAR);
    else
        FlagClear(FLAG_SYS_GAME_CLEAR);
    if (caught)
        FlagSet(FLAG_DEFEATED_RAYQUAZA);
    else
        FlagClear(FLAG_DEFEATED_RAYQUAZA);
    FlagSet(FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA_STILL);

    RUN_OVERWORLD_SCRIPT(
        call SkyPillar_Top_EventScript_TryShowRayquaza;
    );

    EXPECT_EQ(FlagGet(FLAG_HIDE_SKY_PILLAR_TOP_RAYQUAZA_STILL), !(gameClear && !caught));
}

TEST("Catching your chosen legendary hides its stand-in sprite from the Sootopolis crisis")
{
    u32 choice = 0;
    PARAMETRIZE { choice = DREAMWAKE_CHOICE_SOMNYX; }
    PARAMETRIZE { choice = DREAMWAKE_CHOICE_VIGILION; }

    FlagClear(FLAG_HIDE_SOOTOPOLIS_CITY_KYOGRE);
    FlagClear(FLAG_HIDE_SOOTOPOLIS_CITY_GROUDON);
    if (choice == DREAMWAKE_CHOICE_SOMNYX)
        RUN_OVERWORLD_SCRIPT(call CaveOfOrigin_B1F_EventScript_HideSomnyxInSootopolis;);
    else
        RUN_OVERWORLD_SCRIPT(call CaveOfOrigin_B1F_EventScript_HideVigilionInSootopolis;);

    // Somnyx stands in for Kyogre, Vigilion for Groudon.
    EXPECT_EQ(FlagGet(FLAG_HIDE_SOOTOPOLIS_CITY_KYOGRE), choice == DREAMWAKE_CHOICE_SOMNYX);
    EXPECT_EQ(FlagGet(FLAG_HIDE_SOOTOPOLIS_CITY_GROUDON), choice == DREAMWAKE_CHOICE_VIGILION);
}

// The Sundial Spire door (data/maps/SkyPillar_Outside/scripts.inc): the faction
// whose legendary runs wild holds the door, and the other leader is your partner.
TEST("The Spire trainers fit in trainer flag space")
{
    EXPECT_LT(TRAINER_BRAM_SPIRE, MAX_TRAINERS_COUNT);
    EXPECT_EQ(GetTrainerFlagId(TRAINER_BRAM_SPIRE), TRAINER_FLAGS_START + TRAINER_BRAM_SPIRE);
    EXPECT_EQ(GetTrainerFlagId(MAX_TRAINERS_COUNT), FLAG_EXT_TRAINER_FLAGS_START);
    EXPECT_EQ(GetTrainerFlagId(TRAINER_DREAMER_GARETH), FLAG_EXT_TRAINER_0x8EE);
    EXPECT_LE(GetTrainerFlagId(TRAINERS_COUNT - 1), EXT_TRAINER_BITSET_FLAGS_END);
}

TEST("The Spire's faction leaders stay hidden until the door scene adds them")
{
    FlagClear(FLAG_TEMP_12);
    FlagClear(FLAG_TEMP_13);
    FlagClear(FLAG_TEMP_14);
    FlagClear(FLAG_TEMP_15);

    RUN_OVERWORLD_SCRIPT(
        call SkyPillar_Outside_EventScript_HideFactionLeaders;
    );

    EXPECT(FlagGet(FLAG_TEMP_12));
    EXPECT(FlagGet(FLAG_TEMP_13));
    EXPECT(FlagGet(FLAG_TEMP_14));
    EXPECT(FlagGet(FLAG_TEMP_15));
}
