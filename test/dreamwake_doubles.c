#include "global.h"
#include "battle.h"
#include "battle_setup.h"
#include "data.h"
#include "dreamwake_doubles.h"
#include "event_data.h"
#include "pokemon.h"
#include "random.h"
#include "safari_zone.h"
#include "test/test.h"
#include "constants/battle.h"
#include "constants/battle_ai.h"
#include "constants/flags.h"
#include "constants/trainers.h"
#include "constants/species.h"

// The test build swaps in the small trainer table from test/battle/trainer_control.party.
#define TEST_TRAINER_ONE_MON    1
#define TEST_TRAINER_THREE_MONS 3
#define TEST_TRAINER_DOUBLES    12 // "Double Battle: Yes"

static void SetUpPlayerParty(u32 count)
{
    u32 i;

    ZeroPlayerPartyMons();
    for (i = 0; i < count; i++)
        CreateRandomMon(&gParties[B_TRAINER_PLAYER][i], SPECIES_ZIGZAGOON, 10);
    CalculatePlayerPartyCount();
}

static void ClearDoublesFlags(void)
{
    FlagClear(FLAG_NOCTARA_DOUBLES_EXPLAINED);
    FlagClear(FLAG_BADGE01_GET);
}

static u32 ResolveTrainerBattle(u16 trainerId, u32 battleTypeFlags)
{
    u32 savedFlags = gBattleTypeFlags;
    u16 savedOpponent = TRAINER_BATTLE_PARAM.opponentA;
    u32 result;

    gBattleTypeFlags = battleTypeFlags;
    TRAINER_BATTLE_PARAM.opponentA = trainerId;
    TryApplyDreamwakeTrainerDoubles();
    result = gBattleTypeFlags;

    gBattleTypeFlags = savedFlags;
    TRAINER_BATTLE_PARAM.opponentA = savedOpponent;
    return result;
}

TEST("Dreamwake trainers stay Single until Gym 1 explains the Doubles rule")
{
    ClearDoublesFlags();
    SetUpPlayerParty(2);

    EXPECT_EQ((u32)GetTrainerStructFromId(TEST_TRAINER_THREE_MONS)->partySize, 3);
    EXPECT_EQ(ResolveTrainerBattle(TEST_TRAINER_THREE_MONS, BATTLE_TYPE_TRAINER), BATTLE_TYPE_TRAINER);

    FlagSet(FLAG_NOCTARA_DOUBLES_EXPLAINED);
    EXPECT_EQ(ResolveTrainerBattle(TEST_TRAINER_THREE_MONS, BATTLE_TYPE_TRAINER), BATTLE_TYPE_TRAINER | BATTLE_TYPE_DOUBLE);

    // Saves that already have Badge 1 follow the rule too.
    ClearDoublesFlags();
    FlagSet(FLAG_BADGE01_GET);
    EXPECT_EQ(ResolveTrainerBattle(TEST_TRAINER_THREE_MONS, BATTLE_TYPE_TRAINER), BATTLE_TYPE_TRAINER | BATTLE_TYPE_DOUBLE);

    ClearDoublesFlags();
}

TEST("Dreamwake auto-Doubles falls back to Single when either side has one usable mon")
{
    u32 hp = 0;

    ClearDoublesFlags();
    FlagSet(FLAG_NOCTARA_DOUBLES_EXPLAINED);

    SetUpPlayerParty(1);
    EXPECT_EQ(ResolveTrainerBattle(TEST_TRAINER_THREE_MONS, BATTLE_TYPE_TRAINER), BATTLE_TYPE_TRAINER);

    SetUpPlayerParty(2);
    SetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_HP, &hp);
    EXPECT_EQ(ResolveTrainerBattle(TEST_TRAINER_THREE_MONS, BATTLE_TYPE_TRAINER), BATTLE_TYPE_TRAINER);

    SetUpPlayerParty(2);
    EXPECT_EQ((u32)GetTrainerStructFromId(TEST_TRAINER_ONE_MON)->partySize, 1);
    EXPECT_EQ(ResolveTrainerBattle(TEST_TRAINER_ONE_MON, BATTLE_TYPE_TRAINER), BATTLE_TYPE_TRAINER);

    ClearDoublesFlags();
}

static u32 ResolveDataDoublesBattle(u32 battleTypeFlags)
{
    u32 savedFlags = gBattleTypeFlags;
    u16 savedOpponent = TRAINER_BATTLE_PARAM.opponentA;
    u32 result;

    gBattleTypeFlags = battleTypeFlags;
    TRAINER_BATTLE_PARAM.opponentA = TEST_TRAINER_DOUBLES;
    TryApplyTrainerDataDoubles();
    TryApplyDreamwakeTrainerDoubles();
    result = gBattleTypeFlags;

    gBattleTypeFlags = savedFlags;
    TRAINER_BATTLE_PARAM.opponentA = savedOpponent;
    return result;
}

TEST("Dreamwake Double Battle: Yes bosses fall back to Single with one usable mon")
{
    u32 hp = 0;

    ClearDoublesFlags();
    FlagSet(FLAG_NOCTARA_DOUBLES_EXPLAINED);
    EXPECT(GetTrainerBattleType(TEST_TRAINER_DOUBLES) == TRAINER_BATTLE_TYPE_DOUBLES);

    SetUpPlayerParty(2);
    EXPECT_EQ(ResolveDataDoublesBattle(BATTLE_TYPE_TRAINER), BATTLE_TYPE_TRAINER | BATTLE_TYPE_DOUBLE);

    SetUpPlayerParty(1);
    EXPECT_EQ(ResolveDataDoublesBattle(BATTLE_TYPE_TRAINER), BATTLE_TYPE_TRAINER);

    SetUpPlayerParty(2);
    SetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_HP, &hp);
    EXPECT_EQ(ResolveDataDoublesBattle(BATTLE_TYPE_TRAINER), BATTLE_TYPE_TRAINER);

    // Two-trainer battles are left as Doubles.
    SetUpPlayerParty(1);
    EXPECT_EQ(ResolveDataDoublesBattle(BATTLE_TYPE_TRAINER | BATTLE_TYPE_DOUBLE | BATTLE_TYPE_TWO_OPPONENTS),
              BATTLE_TYPE_TRAINER | BATTLE_TYPE_DOUBLE | BATTLE_TYPE_TWO_OPPONENTS);

    ClearDoublesFlags();
}

TEST("Dreamwake auto-Doubles leaves special battle formats alone")
{
    ClearDoublesFlags();
    FlagSet(FLAG_NOCTARA_DOUBLES_EXPLAINED);
    SetUpPlayerParty(2);

    EXPECT_EQ(ResolveTrainerBattle(TEST_TRAINER_THREE_MONS, BATTLE_TYPE_TRAINER | BATTLE_TYPE_FRONTIER), BATTLE_TYPE_TRAINER | BATTLE_TYPE_FRONTIER);
    EXPECT_EQ(ResolveTrainerBattle(TEST_TRAINER_THREE_MONS, BATTLE_TYPE_TRAINER | BATTLE_TYPE_FIRST_BATTLE), BATTLE_TYPE_TRAINER | BATTLE_TYPE_FIRST_BATTLE);
    EXPECT_EQ(ResolveTrainerBattle(TRAINER_SECRET_BASE, BATTLE_TYPE_TRAINER), BATTLE_TYPE_TRAINER);

    ClearDoublesFlags();
}

TEST("Dreamwake bosses get smart AI in Doubles, ordinary trainers do not")
{
    EXPECT(GetDreamwakeBossDoublesAiFlags(TRAINER_CLASS_LEADER) == AI_FLAG_SMART_TRAINER);
    EXPECT(GetDreamwakeBossDoublesAiFlags(TRAINER_CLASS_ELITE_FOUR) == AI_FLAG_SMART_TRAINER);
    EXPECT(GetDreamwakeBossDoublesAiFlags(TRAINER_CLASS_CHAMPION) == AI_FLAG_SMART_TRAINER);
    EXPECT(GetDreamwakeBossDoublesAiFlags(TRAINER_CLASS_RIVAL) == AI_FLAG_SMART_TRAINER);
    EXPECT(GetDreamwakeBossDoublesAiFlags(TRAINER_CLASS_AQUA_ADMIN) == AI_FLAG_SMART_TRAINER);
    EXPECT(GetDreamwakeBossDoublesAiFlags(TRAINER_CLASS_AQUA_LEADER) == AI_FLAG_SMART_TRAINER);
    EXPECT(GetDreamwakeBossDoublesAiFlags(TRAINER_CLASS_MAGMA_ADMIN) == AI_FLAG_SMART_TRAINER);
    EXPECT(GetDreamwakeBossDoublesAiFlags(TRAINER_CLASS_MAGMA_LEADER) == AI_FLAG_SMART_TRAINER);
    EXPECT(GetDreamwakeBossDoublesAiFlags(TRAINER_CLASS_YOUNGSTER) == 0);
}

TEST("Dreamwake wild Doubles need Badge 1 and two healthy mons")
{
    u32 hp = 0;

    ClearDoublesFlags();
    ResetSafariZoneFlag();
    SetUpPlayerParty(2);
    EXPECT(!IsDreamwakeWildDoubleAllowed());

    FlagSet(FLAG_BADGE01_GET);
    EXPECT(IsDreamwakeWildDoubleAllowed());

    SetMonData(&gParties[B_TRAINER_PLAYER][1], MON_DATA_HP, &hp);
    EXPECT(!IsDreamwakeWildDoubleAllowed());

    SetUpPlayerParty(1);
    EXPECT(!IsDreamwakeWildDoubleAllowed());

    SetUpPlayerParty(2);
    EnterSafariMode(SAFARI_EVENT_HOENN);
    EXPECT(!IsDreamwakeWildDoubleAllowed());
    ResetSafariZoneFlag();

    ClearDoublesFlags();
}

TEST("Dreamwake wild Doubles happen about 30 percent of the time after Badge 1")
{
    u32 i, doubles = 0;

    ClearDoublesFlags();
    ResetSafariZoneFlag();
    SetUpPlayerParty(2);
    FlagSet(FLAG_BADGE01_GET);
    SeedRng(1234);

    for (i = 0; i < 1000; i++)
    {
        if (TryDoDreamwakeWildDouble())
            doubles++;
    }
    EXPECT_GT(doubles, 250);
    EXPECT_LT(doubles, 350);

    ClearDoublesFlags();
}
