#include "global.h"
#include "battle_setup.h"
#include "dreamwake_doubles.h"
#include "dreamwake_modes.h"
#include "event_data.h"
#include "test/test.h"
#include "constants/battle_ai.h"
#include "constants/flags.h"
#include "constants/opponents.h"
#include "constants/trainers.h"

TEST("Noctara Gym ace level caps and boss Doubles AI align with all 8 gyms")
{
    static const struct {
        u16 badgeFlag;
        u8 expectedCap;
    } sGymCaps[] = {
        { FLAG_BADGE01_GET, 16 }, // Gym 1 (Bug, Silka) ace Lv 15
        { FLAG_BADGE02_GET, 20 }, // Gym 2 (Dark, Umbra) ace Lv 19
        { FLAG_BADGE03_GET, 25 }, // Gym 3 (Steel, Ferro) ace Lv 24
        { FLAG_BADGE04_GET, 30 }, // Gym 4 (Ground, Terra) ace Lv 29
        { FLAG_BADGE05_GET, 32 }, // Gym 5 (Fairy, Seraphina) ace Lv 31
        { FLAG_BADGE06_GET, 34 }, // Gym 6 (Grass, Sylvan) ace Lv 33
        { FLAG_BADGE07_GET, 43 }, // Gym 7 (Ghost, Vespera) ace Lv 42
        { FLAG_BADGE08_GET, 47 }, // Gym 8 (Dragon, Aurelius) ace Lv 46
    };

    FlagSet(FLAG_LEVEL_CAP_ON);
    FlagClear(FLAG_SYS_GAME_CLEAR);
    for (u32 i = 0; i < ARRAY_COUNT(sGymCaps); i++)
        FlagClear(sGymCaps[i].badgeFlag);

    for (u32 i = 0; i < ARRAY_COUNT(sGymCaps); i++)
    {
        EXPECT_EQ(GetDreamwakeLevelCap(), sGymCaps[i].expectedCap);
        FlagSet(sGymCaps[i].badgeFlag);
    }

    EXPECT(GetDreamwakeBossDoublesAiFlags(TRAINER_CLASS_LEADER) & AI_FLAG_SMART_TRAINER);
    EXPECT(IsDreamwakeBossTrainerClass(TRAINER_CLASS_LEADER));

    FlagClear(FLAG_LEVEL_CAP_ON);
    for (u32 i = 0; i < ARRAY_COUNT(sGymCaps); i++)
        FlagClear(sGymCaps[i].badgeFlag);
}

TEST("All 24 Dream Gym Gauntlet leaders occupy slots 874-897 with valid extended flags")
{
    EXPECT_EQ(TRAINER_DREAM_GAUNTLET_BROCK, 874);
    EXPECT_EQ(TRAINER_DREAM_GAUNTLET_WALLACE, 897);
    EXPECT_EQ(TRAINERS_COUNT_EMERALD, 898);
    EXPECT_LE(TRAINERS_COUNT_EMERALD, MAX_EXT_TRAINERS_COUNT_EMERALD);

    for (u16 trainerId = TRAINER_DREAM_GAUNTLET_BROCK; trainerId <= TRAINER_DREAM_GAUNTLET_WALLACE; trainerId++)
    {
        u16 flagId = GetTrainerFlagId(trainerId);

        EXPECT_GE(flagId, EXT_TRAINER_BITSET_FLAGS_START);
        EXPECT_LE(flagId, EXT_TRAINER_BITSET_FLAGS_END);

        ClearTrainerFlag(trainerId);
        EXPECT(!HasTrainerBeenFought(trainerId));
        SetTrainerFlag(trainerId);
        EXPECT(HasTrainerBeenFought(trainerId));
        ClearTrainerFlag(trainerId);
        EXPECT(!HasTrainerBeenFought(trainerId));
    }
}

TEST("Dream Gym Gauntlet clear flags are independent and contiguous")
{
    static const u16 sGauntletFlags[] = {
        FLAG_DREAM_GAUNTLET_GYM1_CLEARED,
        FLAG_DREAM_GAUNTLET_GYM2_CLEARED,
        FLAG_DREAM_GAUNTLET_GYM3_CLEARED,
        FLAG_DREAM_GAUNTLET_GYM4_CLEARED,
        FLAG_DREAM_GAUNTLET_GYM5_CLEARED,
        FLAG_DREAM_GAUNTLET_GYM6_CLEARED,
        FLAG_DREAM_GAUNTLET_GYM7_CLEARED,
        FLAG_DREAM_GAUNTLET_GYM8_CLEARED,
    };

    EXPECT_EQ(FLAG_DREAM_GAUNTLET_GYM1_CLEARED, 0x288);
    EXPECT_EQ(FLAG_DREAM_GAUNTLET_GYM8_CLEARED, 0x28F);

    for (u32 i = 0; i < ARRAY_COUNT(sGauntletFlags); i++)
        FlagClear(sGauntletFlags[i]);

    for (u32 i = 0; i < ARRAY_COUNT(sGauntletFlags); i++)
    {
        EXPECT(!FlagGet(sGauntletFlags[i]));
        FlagSet(sGauntletFlags[i]);
        EXPECT(FlagGet(sGauntletFlags[i]));
        for (u32 j = 0; j < ARRAY_COUNT(sGauntletFlags); j++)
        {
            if (j != i)
                EXPECT(!FlagGet(sGauntletFlags[j]));
        }
        FlagClear(sGauntletFlags[i]);
    }
}
