#ifndef GUARD_DREAMWAKE_CYCLE_H
#define GUARD_DREAMWAKE_CYCLE_H

// Pokémon Dreamwake: the broken day-night cycle.
// After the player catches Somnyx or Vigilion in the Dreaming Hollow, the
// other one runs wild until Circadra passes its test on the Sundial Spire.
enum BrokenCycle
{
    BROKEN_CYCLE_NONE,
    BROKEN_CYCLE_DAYLIGHT, // Vigilion runs wild (you caught Somnyx): endless day
    BROKEN_CYCLE_TWILIGHT, // Somnyx runs wild (you caught Vigilion): endless night
};

enum BrokenCycle GetBrokenCycle(void);
bool32 IsOnSundialSpire(void);
extern const struct BlendSettings gEndlessDaylightBlend;
extern const struct BlendSettings gEndlessTwilightBlend;

#endif // GUARD_DREAMWAKE_CYCLE_H
