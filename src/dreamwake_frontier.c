#include "global.h"
#include "battle.h"
#include "dream_realm.h"
#include "dreamwake_frontier.h"
#include "event_data.h"
#include "recorded_battle.h"
#include "constants/battle_frontier.h"

// Pokémon Dreamwake: the Dreamwake Frontier's battle twists (see include/dreamwake_frontier.h).

// The Twilight Tower's first battle of each challenge is a day battle,
// the second a night battle, and so on.
bool32 IsTwilightTowerNightBattle(void)
{
    return gSaveBlock2Ptr->frontier.curChallengeBattleNum % 2 == 1;
}

// Which twist applies to the battle in progress. Only call this during a battle.
// A recorded battle being replayed uses what was saved with the record,
// so the replay plays out exactly as the real battle did.
enum FrontierTwist GetFrontierBattleTwist(void)
{
    u32 facility;
    bool32 night;

    if (!(gBattleTypeFlags & BATTLE_TYPE_TRAINER))
        return FRONTIER_TWIST_NONE;
    // The Verdanturf Battle Tent uses the Palace's rules but has no twist.
    if (gSaveBlock2Ptr->frontier.lvlMode == FRONTIER_LVL_TENT)
        return FRONTIER_TWIST_NONE;

    if (gBattleTypeFlags & BATTLE_TYPE_RECORDED)
    {
        facility = GetRecordedBattleFrontierFacility();
        night = GetRecordedBattleTwilightNight();
    }
    else
    {
        facility = VarGet(VAR_FRONTIER_FACILITY);
        night = IsTwilightTowerNightBattle();
    }

    // The Battle Pike also uses BATTLE_TYPE_BATTLE_TOWER, so check the facility too.
    if ((gBattleTypeFlags & BATTLE_TYPE_BATTLE_TOWER) && facility == FRONTIER_FACILITY_TOWER)
        return night ? FRONTIER_TWIST_TWILIGHT_NIGHT : FRONTIER_TWIST_TWILIGHT_DAY;
    if ((gBattleTypeFlags & BATTLE_TYPE_PALACE) && facility == FRONTIER_FACILITY_PALACE)
        return FRONTIER_TWIST_DREAM_PALACE;
    return FRONTIER_TWIST_NONE;
}

// Dream Haze: battles in the Dream Realm and in the Dream Palace start in
// Psychic Terrain, and sleep moves never miss there.
bool32 HasDreamHaze(void)
{
    return IsInDreamRealm() || GetFrontierBattleTwist() == FRONTIER_TWIST_DREAM_PALACE;
}
