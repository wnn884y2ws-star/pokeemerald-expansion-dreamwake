#include "global.h"
#include "dreamwake_cycle.h"
#include "event_data.h"
#include "fpmath.h"
#include "palette.h"
#include "constants/vars.h"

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

// Bleached gold for endless daylight, deep blue for endless twilight.
#define TINT_ENDLESS_DAYLIGHT Q_8_8(0.99) | Q_8_8(0.92) << 8 | Q_8_8(0.62) << 16
#define TINT_ENDLESS_TWILIGHT Q_8_8(0.40) | Q_8_8(0.45) << 8 | Q_8_8(0.80) << 16

const struct BlendSettings gEndlessDaylightBlend = {.coeff = 6,  .blendColor = TINT_ENDLESS_DAYLIGHT, .isTint = TRUE};
const struct BlendSettings gEndlessTwilightBlend = {.coeff = 11, .blendColor = TINT_ENDLESS_TWILIGHT, .isTint = TRUE};
