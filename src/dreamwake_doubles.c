#include "global.h"
#include "battle.h"
#include "data.h"
#include "dreamwake_doubles.h"
#include "event_data.h"
#include "pokemon.h"
#include "random.h"
#include "safari_zone.h"
#include "constants/battle_ai.h"
#include "constants/trainers.h"

// Battle types that already choose their own format, which we must not change.
#define KEEP_FORMAT_BATTLE_TYPES (BATTLE_TYPE_DOUBLE | BATTLE_TYPE_MULTI | BATTLE_TYPE_TWO_OPPONENTS          \
                                | BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED | BATTLE_TYPE_RECORDED_LINK        \
                                | BATTLE_TYPE_FIRST_BATTLE | BATTLE_TYPE_FRONTIER | BATTLE_TYPE_PYRAMID      \
                                | BATTLE_TYPE_TRAINER_HILL | BATTLE_TYPE_SECRET_BASE | BATTLE_TYPE_EREADER_TRAINER)

bool32 IsDreamwakeDoublesRuleActive(void)
{
    // The badge check covers saves that beat Gym 1 before this rule existed.
    return FlagGet(FLAG_NOCTARA_DOUBLES_EXPLAINED) || FlagGet(FLAG_BADGE01_GET);
}

static u32 GetTrainerTeamSize(u16 trainerId)
{
    const struct Trainer *trainer = GetTrainerStructFromId(trainerId);

    if (trainer->partySize == 0 && trainer->overrideTrainer != 0)
        return GetTrainerStructFromId(trainer->overrideTrainer)->partySize;
    return trainer->partySize;
}

// Call after gBattleTypeFlags is set for a trainer battle and before the opponent's party is created.
void TryApplyDreamwakeTrainerDoubles(void)
{
    u16 trainerId = TRAINER_BATTLE_PARAM.opponentA;

    if (!IsDreamwakeDoublesRuleActive())
        return;
    if (!(gBattleTypeFlags & BATTLE_TYPE_TRAINER) || (gBattleTypeFlags & KEEP_FORMAT_BATTLE_TYPES))
        return;
    if (trainerId == TRAINER_SECRET_BASE)
        return;
    if (B_FLAG_SKY_BATTLE != 0 && FlagGet(B_FLAG_SKY_BATTLE))
        return;
    if (GetTrainerTeamSize(trainerId) < 2 || GetMonsStateToDoubles_2() != PLAYER_HAS_TWO_USABLE_MONS)
        return;

    gBattleTypeFlags |= BATTLE_TYPE_DOUBLE;
}

// Extra AI flags for bosses in Double Battles. AI_FLAG_DOUBLE_BATTLE itself is added by GetAiFlags.
u64 GetDreamwakeBossDoublesAiFlags(u16 trainerId)
{
    switch (GetTrainerClassFromId(trainerId))
    {
    case TRAINER_CLASS_LEADER:
    case TRAINER_CLASS_ELITE_FOUR:
    case TRAINER_CLASS_CHAMPION:
    case TRAINER_CLASS_RIVAL:
    case TRAINER_CLASS_AQUA_ADMIN:
    case TRAINER_CLASS_AQUA_LEADER:
    case TRAINER_CLASS_MAGMA_ADMIN:
    case TRAINER_CLASS_MAGMA_LEADER:
        return AI_FLAG_SMART_TRAINER;
    default:
        return 0;
    }
}

bool32 IsDreamwakeWildDoubleAllowed(void)
{
    return FlagGet(FLAG_BADGE01_GET)
        && !GetSafariZoneFlag()
        && GetMonsStateToDoubles() == PLAYER_HAS_TWO_USABLE_MONS;
}

// Rolls for a Wild Double Battle on a standard grass, cave or water encounter.
bool32 TryDoDreamwakeWildDouble(void)
{
    return IsDreamwakeWildDoubleAllowed() && RandomPercentage(RNG_NONE, DREAMWAKE_WILD_DOUBLE_CHANCE);
}
