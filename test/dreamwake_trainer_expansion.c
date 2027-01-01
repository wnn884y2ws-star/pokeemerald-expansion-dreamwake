#include "global.h"
#include "battle_setup.h"
#include "event_data.h"
#include "test/overworld_script.h"
#include "test/test.h"
#include "constants/flags.h"
#include "constants/opponents.h"

static void ClearAllExtendedTrainerFlags(void)
{
    for (u16 trainerId = MAX_TRAINERS_COUNT; trainerId < MAX_EXT_TRAINERS_COUNT; trainerId++)
        ClearTrainerFlag(trainerId);
}

TEST("Extended trainer flag layout keeps SYSTEM_FLAGS unshifted and provides 128+ extra slots")
{
    EXPECT_EQ(MAX_TRAINERS_COUNT, 864);
    EXPECT_EQ(TRAINER_FLAGS_START, 0x500);
    EXPECT_EQ(TRAINER_FLAGS_END, 0x85F);
    EXPECT_EQ(SYSTEM_FLAGS, 0x860);

    EXPECT_EQ(NUM_LEGACY_EXT_TRAINER_FLAGS, 10);
    EXPECT_EQ(NUM_EXT_TRAINER_BITSET_FLAGS, 128);
    EXPECT_EQ(NUM_EXT_TRAINER_BITSET_FLAGS, sizeof(gSaveBlock1Ptr->extTrainerFlags) * 8);
    EXPECT_EQ(EXT_TRAINER_BITSET_FLAGS_START % 8, 0);
    EXPECT_EQ(MAX_EXT_TRAINERS_COUNT, MAX_TRAINERS_COUNT + NUM_EXT_TRAINER_FLAGS);
    EXPECT_EQ(MAX_EXT_TRAINERS_COUNT, 1002);

    // Vanilla boundary
    EXPECT_EQ(GetTrainerFlagId(0), TRAINER_FLAGS_START);
    EXPECT_EQ(GetTrainerFlagId(MAX_TRAINERS_COUNT - 1), TRAINER_FLAGS_END);

    // Legacy extended range (864..873 -> 0x8E5..0x8EE)
    EXPECT_EQ(GetTrainerFlagId(MAX_TRAINERS_COUNT), FLAG_EXT_TRAINER_FLAGS_START);
    EXPECT_EQ(GetTrainerFlagId(MAX_TRAINERS_COUNT + NUM_LEGACY_EXT_TRAINER_FLAGS - 1), FLAG_EXT_TRAINER_0x8EE);

    // Expanded bitset range (874..1001 -> 0x4800..0x487F)
    EXPECT_EQ(GetTrainerFlagId(MAX_TRAINERS_COUNT + NUM_LEGACY_EXT_TRAINER_FLAGS), EXT_TRAINER_BITSET_FLAGS_START);
    EXPECT_EQ(GetTrainerFlagId(MAX_EXT_TRAINERS_COUNT - 1), EXT_TRAINER_BITSET_FLAGS_END);
}

TEST("Extended trainer flags set, read, and clear cleanly across the full expanded range")
{
    ClearAllExtendedTrainerFlags();

    // Individual bit isolation across every extended slot (864..1001)
    for (u16 trainerId = MAX_TRAINERS_COUNT; trainerId < MAX_EXT_TRAINERS_COUNT; trainerId++)
    {
        EXPECT(!HasTrainerBeenFought(trainerId));

        SetTrainerFlag(trainerId);
        EXPECT(HasTrainerBeenFought(trainerId));
        if (trainerId > MAX_TRAINERS_COUNT)
            EXPECT(!HasTrainerBeenFought(trainerId - 1));
        if (trainerId + 1 < MAX_EXT_TRAINERS_COUNT)
            EXPECT(!HasTrainerBeenFought(trainerId + 1));

        ClearTrainerFlag(trainerId);
        EXPECT(!HasTrainerBeenFought(trainerId));
    }

    // Setting every extended slot sets all 16 bytes of extTrainerFlags
    for (u16 trainerId = MAX_TRAINERS_COUNT; trainerId < MAX_EXT_TRAINERS_COUNT; trainerId++)
        SetTrainerFlag(trainerId);

    for (u16 trainerId = MAX_TRAINERS_COUNT; trainerId < MAX_EXT_TRAINERS_COUNT; trainerId++)
        EXPECT(HasTrainerBeenFought(trainerId));
    for (u32 i = 0; i < sizeof(gSaveBlock1Ptr->extTrainerFlags); i++)
        EXPECT_EQ(gSaveBlock1Ptr->extTrainerFlags[i], 0xFF);

    ClearAllExtendedTrainerFlags();
    for (u16 trainerId = MAX_TRAINERS_COUNT; trainerId < MAX_EXT_TRAINERS_COUNT; trainerId++)
        EXPECT(!HasTrainerBeenFought(trainerId));
    for (u32 i = 0; i < sizeof(gSaveBlock1Ptr->extTrainerFlags); i++)
        EXPECT_EQ(gSaveBlock1Ptr->extTrainerFlags[i], 0x00);
}

TEST("Extended trainer flags never collide with system, daily, special flags, or adjacent SaveBlock1 fields")
{
    static const u16 sProtectedFlags[] = {
        FLAG_SYS_POKEMON_GET,
        FLAG_SYS_GAME_CLEAR,
        FLAG_BADGE01_GET,
        FLAG_BADGE08_GET,
        FLAG_RECEIVED_POKEDEX_FROM_BIRCH,
        FLAG_UNUSED_0x8EF,
        FLAG_UNUSED_0x91F,
        FLAG_DAILY_CONTEST_LOBBY_RECEIVED_BERRY,
        FLAG_HIDE_MAP_NAME_POPUP,
        FLAG_SAFE_FOLLOWER_MOVEMENT,
    };

    u8 savedNuzlockeLast = gSaveBlock1Ptr->nuzlockeEncountered[sizeof(gSaveBlock1Ptr->nuzlockeEncountered) - 1];
#if FREE_EXTRA_SEEN_FLAGS_SAVEBLOCK1 == FALSE
    u8 savedFillerFirst = gSaveBlock1Ptr->filler1[0];
#endif

    ClearAllExtendedTrainerFlags();
    for (u32 i = 0; i < ARRAY_COUNT(sProtectedFlags); i++)
        FlagClear(sProtectedFlags[i]);
    gSaveBlock1Ptr->nuzlockeEncountered[sizeof(gSaveBlock1Ptr->nuzlockeEncountered) - 1] = 0x5A;
#if FREE_EXTRA_SEEN_FLAGS_SAVEBLOCK1 == FALSE
    gSaveBlock1Ptr->filler1[0] = 0xA5;
#endif

    // Setting every extended trainer flag must not touch protected flags or neighbors
    for (u16 trainerId = MAX_TRAINERS_COUNT; trainerId < MAX_EXT_TRAINERS_COUNT; trainerId++)
        SetTrainerFlag(trainerId);

    for (u32 i = 0; i < ARRAY_COUNT(sProtectedFlags); i++)
        EXPECT(!FlagGet(sProtectedFlags[i]));
    EXPECT_EQ(gSaveBlock1Ptr->nuzlockeEncountered[sizeof(gSaveBlock1Ptr->nuzlockeEncountered) - 1], 0x5A);
#if FREE_EXTRA_SEEN_FLAGS_SAVEBLOCK1 == FALSE
    EXPECT_EQ(gSaveBlock1Ptr->filler1[0], 0xA5);
#endif

    // Clearing every extended trainer flag must not clear protected flags
    for (u32 i = 0; i < ARRAY_COUNT(sProtectedFlags); i++)
        FlagSet(sProtectedFlags[i]);

    ClearAllExtendedTrainerFlags();

    for (u32 i = 0; i < ARRAY_COUNT(sProtectedFlags); i++)
    {
        EXPECT(FlagGet(sProtectedFlags[i]));
        FlagClear(sProtectedFlags[i]);
    }

    gSaveBlock1Ptr->nuzlockeEncountered[sizeof(gSaveBlock1Ptr->nuzlockeEncountered) - 1] = savedNuzlockeLast;
#if FREE_EXTRA_SEEN_FLAGS_SAVEBLOCK1 == FALSE
    gSaveBlock1Ptr->filler1[0] = savedFillerFirst;
#endif
}

TEST("Overworld trainer flag script commands work transparently on extended trainer slots")
{
    ClearAllExtendedTrainerFlags();

    RUN_OVERWORLD_SCRIPT(
        settrainerflag 864;
        settrainerflag 874;
        settrainerflag 950;
        settrainerflag 1001;
    );

    EXPECT(HasTrainerBeenFought(864));
    EXPECT(HasTrainerBeenFought(874));
    EXPECT(HasTrainerBeenFought(950));
    EXPECT(HasTrainerBeenFought(1001));
    EXPECT(!HasTrainerBeenFought(875));
    EXPECT(!HasTrainerBeenFought(1000));

    RUN_OVERWORLD_SCRIPT(
        cleartrainerflag 864;
        cleartrainerflag 874;
        cleartrainerflag 950;
        cleartrainerflag 1001;
    );

    EXPECT(!HasTrainerBeenFought(864));
    EXPECT(!HasTrainerBeenFought(874));
    EXPECT(!HasTrainerBeenFought(950));
    EXPECT(!HasTrainerBeenFought(1001));
}
