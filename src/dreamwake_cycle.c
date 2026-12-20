#include "global.h"
#include "dreamwake_cycle.h"
#include "event_data.h"
#include "fpmath.h"
#include "palette.h"
#include "clock.h"
#include "rtc.h"
#include "script.h"
#include "constants/rtc.h"
#include "constants/vars.h"
#include "constants/map_groups.h"

// Pokémon Dreamwake: the broken day-night cycle (see include/dreamwake_cycle.h).
// VAR_SKY_PILLAR_STATE leaves 0 once Circadra wins its test on the Sundial Spire.
enum BrokenCycle GetBrokenCycle(void)
{
    if (VarGet(VAR_SKY_PILLAR_STATE) != 0)
        return BROKEN_CYCLE_NONE;

    switch (VarGet(VAR_DREAMWAKE_LEGEND_CHOICE))
    {
    case DREAMWAKE_CHOICE_SOMNYX:
        return BROKEN_CYCLE_DAYLIGHT;
    case DREAMWAKE_CHOICE_VIGILION:
        return BROKEN_CYCLE_TWILIGHT;
    default:
        return BROKEN_CYCLE_NONE;
    }
}

// Bed scripts: VAR_RESULT = TRUE while the cycle is broken, so the bed can't be used.
void Dreamwake_CheckCycleBroken(struct ScriptContext *ctx)
{
    gSpecialVar_Result = (GetBrokenCycle() != BROKEN_CYCLE_NONE);
}

static const u8 sTimeOfDayStartHour[TIMES_OF_DAY_COUNT] =
{
    [TIME_MORNING] = MORNING_HOUR_BEGIN,
    [TIME_DAY]     = DAY_HOUR_BEGIN,
    [TIME_EVENING] = EVENING_HOUR_BEGIN,
    [TIME_NIGHT]   = NIGHT_HOUR_BEGIN,
};

// Bed scripts: "Sleep until morning / day / evening / night". VAR_0x8004 holds a TIME_* value.
// Moves the game's clock offset (saved in SaveBlock2, like the wall clock), never the real clock.
// Time only goes forward: if that hour has already passed today, the player sleeps until tomorrow,
// so berries grow and daily events reset just as if the time had really passed.
void Dreamwake_SleepUntilTimeOfDay(struct ScriptContext *ctx)
{
    u32 timeOfDay = gSpecialVar_0x8004;
    s32 days, hour;

    if (timeOfDay >= TIMES_OF_DAY_COUNT)
        return;

    hour = sTimeOfDayStartHour[timeOfDay];
    RtcCalcLocalTime();
    days = gLocalTime.days;
    if (gLocalTime.hours >= hour)
        days++;

    RtcCalcLocalTimeOffset(days, hour, 0, 0);
    RtcCalcLocalTime();
    DoTimeBasedEvents();
}

// The Sundial Spire's outside and top. The leftover clash weather from the
// Dreaming Hollow keeps cycling between rain and harsh sun here, but the
// story battles on the Spire should start on neutral ground.
bool32 IsOnSundialSpire(void)
{
    if (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_SKY_PILLAR_OUTSIDE)
     && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_SKY_PILLAR_OUTSIDE))
        return TRUE;
    if (gSaveBlock1Ptr->location.mapGroup == MAP_GROUP(MAP_SKY_PILLAR_TOP)
     && gSaveBlock1Ptr->location.mapNum == MAP_NUM(MAP_SKY_PILLAR_TOP))
        return TRUE;
    return FALSE;
}

// Bleached gold for endless daylight, deep blue for endless twilight.
#define TINT_ENDLESS_DAYLIGHT Q_8_8(0.99) | Q_8_8(0.92) << 8 | Q_8_8(0.62) << 16
#define TINT_ENDLESS_TWILIGHT Q_8_8(0.40) | Q_8_8(0.45) << 8 | Q_8_8(0.80) << 16

const struct BlendSettings gEndlessDaylightBlend = {.coeff = 6,  .blendColor = TINT_ENDLESS_DAYLIGHT, .isTint = TRUE};
const struct BlendSettings gEndlessTwilightBlend = {.coeff = 11, .blendColor = TINT_ENDLESS_TWILIGHT, .isTint = TRUE};

void Script_GetBrokenCycle(struct ScriptContext *ctx)
{
    gSpecialVar_Result = GetBrokenCycle();
}

void Script_GetClockHour(struct ScriptContext *ctx)
{
    RtcCalcLocalTime();
    gSpecialVar_Result = gLocalTime.hours;
}

void Script_GetClockDayParity(struct ScriptContext *ctx)
{
    RtcCalcLocalTime();
    gSpecialVar_Result = gLocalTime.days & 1;
}
