#ifndef GUARD_DREAMWAKE_DOUBLES_H
#define GUARD_DREAMWAKE_DOUBLES_H

// Dreamwake: Double Battles are the standard across Noctara from Gym 1 onward.

#define DREAMWAKE_WILD_DOUBLE_CHANCE 30 // percent, after Badge 1

bool32 IsDreamwakeDoublesRuleActive(void);
void TryApplyDreamwakeTrainerDoubles(void);
u64 GetDreamwakeBossDoublesAiFlags(enum TrainerClassID trainerClass);
bool32 IsDreamwakeWildDoubleAllowed(void);
bool32 TryDoDreamwakeWildDouble(void);

#endif // GUARD_DREAMWAKE_DOUBLES_H
