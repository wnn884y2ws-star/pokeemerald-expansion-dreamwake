#include "global.h"
#include "battle.h"
#include "dreamwake_modes.h"
#include "event_data.h"
#include "new_game.h"
#include "pokedex.h"
#include "pokemon.h"
#include "test/test.h"
#include "constants/battle.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/opponents.h"
#include "constants/region_map_sections.h"
#include "constants/species.h"

static void ClearAllBadgeAndModeFlags(void)
{
    FlagClear(FLAG_LEVEL_CAP_ON);
    FlagClear(FLAG_BOSS_ITEM_LIMIT_ON);
    FlagClear(FLAG_NUZLOCKE_MODE);
    FlagClear(FLAG_BADGE01_GET);
    FlagClear(FLAG_BADGE02_GET);
    FlagClear(FLAG_BADGE03_GET);
    FlagClear(FLAG_BADGE04_GET);
    FlagClear(FLAG_BADGE05_GET);
    FlagClear(FLAG_BADGE06_GET);
    FlagClear(FLAG_BADGE07_GET);
    FlagClear(FLAG_BADGE08_GET);
    FlagClear(FLAG_SYS_GAME_CLEAR);
}

TEST("Dreamwake Level Cap tracks next Gym Ace + 1 and clears after Hall of Fame")
{
    ClearAllBadgeAndModeFlags();

    EXPECT(!IsDreamwakeLevelCapActive());
    EXPECT_EQ(GetDreamwakeLevelCap(), MAX_LEVEL);

    FlagSet(FLAG_LEVEL_CAP_ON);
    EXPECT(IsDreamwakeLevelCapActive());
    EXPECT_EQ(GetDreamwakeLevelCap(), 16); // Badge 1 ace 15 + 1

    FlagSet(FLAG_BADGE01_GET);
    EXPECT_EQ(GetDreamwakeLevelCap(), 20); // Badge 2 ace 19 + 1

    FlagSet(FLAG_BADGE02_GET);
    EXPECT_EQ(GetDreamwakeLevelCap(), 25); // Badge 3 ace 24 + 1

    FlagSet(FLAG_BADGE03_GET);
    EXPECT_EQ(GetDreamwakeLevelCap(), 30); // Badge 4 ace 29 + 1

    FlagSet(FLAG_BADGE04_GET);
    EXPECT_EQ(GetDreamwakeLevelCap(), 32); // Badge 5 ace 31 + 1

    FlagSet(FLAG_BADGE05_GET);
    EXPECT_EQ(GetDreamwakeLevelCap(), 34); // Badge 6 ace 33 + 1

    FlagSet(FLAG_BADGE06_GET);
    EXPECT_EQ(GetDreamwakeLevelCap(), 43); // Badge 7 ace 42 + 1

    FlagSet(FLAG_BADGE07_GET);
    EXPECT_EQ(GetDreamwakeLevelCap(), 47); // Badge 8 ace 46 + 1

    FlagSet(FLAG_BADGE08_GET);
    EXPECT_EQ(GetDreamwakeLevelCap(), 60); // Champion ace 59 + 1

    FlagSet(FLAG_SYS_GAME_CLEAR);
    EXPECT(!IsDreamwakeLevelCapActive());
    EXPECT_EQ(GetDreamwakeLevelCap(), MAX_LEVEL);

    ClearAllBadgeAndModeFlags();
}

TEST("Dreamwake New Game starts with the Level Cap on")
{
    ClearAllBadgeAndModeFlags();

    NewGameInitData();
    EXPECT(FlagGet(FLAG_LEVEL_CAP_ON));
    EXPECT(IsDreamwakeLevelCapActive());
    EXPECT_EQ(GetDreamwakeLevelCap(), 16);

    ClearAllBadgeAndModeFlags();
}

TEST("Dreamwake Boss Item Limit restricts healing items to 2 in boss battles")
{
    struct BattleStruct battleStruct = {0};
    struct BattleStruct *savedBattleStruct = gBattleStruct;
    u32 savedBattleTypeFlags = gBattleTypeFlags;
    u16 savedOpponentA = TRAINER_BATTLE_PARAM.opponentA;

    ClearAllBadgeAndModeFlags();
    gBattleStruct = &battleStruct;

    // Classification of healing vs non-healing items
    EXPECT(IsDreamwakeHealingBattleItem(ITEM_POTION));
    EXPECT(IsDreamwakeHealingBattleItem(ITEM_FULL_RESTORE));
    EXPECT(IsDreamwakeHealingBattleItem(ITEM_ANTIDOTE));
    EXPECT(IsDreamwakeHealingBattleItem(ITEM_REVIVE));
    EXPECT(IsDreamwakeHealingBattleItem(ITEM_ETHER));
    EXPECT(!IsDreamwakeHealingBattleItem(ITEM_POKE_BALL));
    EXPECT(!IsDreamwakeHealingBattleItem(ITEM_X_ATTACK));
    EXPECT(!IsDreamwakeHealingBattleItem(ITEM_POKE_DOLL));

    // Boss trainer class classification (Gym Leaders, Faction Bosses/Admins, E4, Champion)
    EXPECT(IsDreamwakeBossTrainerClass(TRAINER_CLASS_LEADER));
    EXPECT(IsDreamwakeBossTrainerClass(TRAINER_CLASS_ELITE_FOUR));
    EXPECT(IsDreamwakeBossTrainerClass(TRAINER_CLASS_CHAMPION));
    EXPECT(IsDreamwakeBossTrainerClass(TRAINER_CLASS_AQUA_LEADER));
    EXPECT(IsDreamwakeBossTrainerClass(TRAINER_CLASS_MAGMA_LEADER));
    EXPECT(IsDreamwakeBossTrainerClass(TRAINER_CLASS_AQUA_ADMIN));
    EXPECT(IsDreamwakeBossTrainerClass(TRAINER_CLASS_MAGMA_ADMIN));
    EXPECT(!IsDreamwakeBossTrainerClass(TRAINER_CLASS_YOUNGSTER));
    EXPECT(!IsDreamwakeBossTrainerClass(TRAINER_CLASS_TEAM_AQUA));
    EXPECT(!IsDreamwakeBossTrainerClass(TRAINER_CLASS_TEAM_MAGMA));

    // Wild battle is not a boss battle and never hits the limit
    gBattleTypeFlags = 0;
    FlagSet(FLAG_BOSS_ITEM_LIMIT_ON);
    EXPECT(!IsDreamwakeBossBattle());
    EXPECT(!IsDreamwakeBossItemLimitReached(ITEM_POTION));

    // Non-boss trainer battle (test trainer 1 = Rival) is not a boss battle
    gBattleTypeFlags = BATTLE_TYPE_TRAINER;
    TRAINER_BATTLE_PARAM.opponentA = 1;
    EXPECT(!IsDreamwakeBossBattle());
    EXPECT(!IsDreamwakeBossItemLimitReached(ITEM_POTION));

    gBattleStruct = savedBattleStruct;
    gBattleTypeFlags = savedBattleTypeFlags;
    TRAINER_BATTLE_PARAM.opponentA = savedOpponentA;
    ClearAllBadgeAndModeFlags();
}

TEST("Dreamwake Nuzlocke Mode tracks encounters, Dupes Clause, and permanent fainting")
{
    struct Pokemon mon;
    u32 zeroHp = 0;

    ClearAllBadgeAndModeFlags();
    Special_DreamwakeResetNuzlockeData();

    // Pending New-Game toggle round-trip
    Dreamwake_SetPendingNuzlockeMode(TRUE);
    EXPECT(Dreamwake_ConsumePendingNuzlockeMode());
    EXPECT(!Dreamwake_ConsumePendingNuzlockeMode());

    // Area encounter bitset
    EXPECT(!Nuzlocke_IsMapSecEncountered(MAPSEC_ROUTE_101));
    Nuzlocke_SetMapSecEncountered(MAPSEC_ROUTE_101);
    EXPECT(Nuzlocke_IsMapSecEncountered(MAPSEC_ROUTE_101));
    EXPECT(!Nuzlocke_IsMapSecEncountered(MAPSEC_ROUTE_102));
    Nuzlocke_ClearAllEncountered();
    EXPECT(!Nuzlocke_IsMapSecEncountered(MAPSEC_ROUTE_101));

    // Dupes Clause checks evolution line
    FlagSet(FLAG_NUZLOCKE_MODE);
    ZeroPlayerPartyMons();
    memset(&gSaveBlock1Ptr->dexCaught, 0, sizeof(gSaveBlock1Ptr->dexCaught));
    EXPECT(!Nuzlocke_IsSpeciesLineOwned(SPECIES_TORCHIC));
    EXPECT(!Nuzlocke_IsSpeciesLineOwned(SPECIES_COMBUSKEN));
    EXPECT(!Nuzlocke_IsSpeciesLineOwned(SPECIES_BLAZIKEN));

    GetSetPokedexFlag(SpeciesToNationalPokedexNum(SPECIES_TORCHIC), FLAG_SET_CAUGHT);
    EXPECT(Nuzlocke_IsSpeciesLineOwned(SPECIES_TORCHIC));
    EXPECT(Nuzlocke_IsSpeciesLineOwned(SPECIES_COMBUSKEN));
    EXPECT(Nuzlocke_IsSpeciesLineOwned(SPECIES_BLAZIKEN));
    EXPECT(!Nuzlocke_IsSpeciesLineOwned(SPECIES_MUDKIP));

    // Permanent fainting blocks HealPokemon and Revive
    CreateMon(&mon, SPECIES_PIKACHU, 15, 0, OTID_STRUCT_PLAYER_ID);
    SetMonData(&mon, MON_DATA_HP, &zeroHp);
    Nuzlocke_MarkMonFallen(&mon);
    EXPECT(Nuzlocke_IsMonFallen(&mon));

    HealPokemon(&mon);
    EXPECT_EQ(GetMonData(&mon, MON_DATA_HP), 0);

    // PokemonUseItemEffects returns TRUE when item has no effect
    EXPECT(PokemonUseItemEffects(&mon, ITEM_REVIVE, 0, 0, FALSE));
    EXPECT_EQ(GetMonData(&mon, MON_DATA_HP), 0);

    // Clean up
    memset(&gSaveBlock1Ptr->dexCaught, 0, sizeof(gSaveBlock1Ptr->dexCaught));
    Special_DreamwakeResetNuzlockeData();
    ClearAllBadgeAndModeFlags();
}
