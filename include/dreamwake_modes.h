#ifndef GUARD_DREAMWAKE_MODES_H
#define GUARD_DREAMWAKE_MODES_H

#include "global.h"

// Boss battle healing item limit (when FLAG_BOSS_ITEM_LIMIT_ON is set)
#define DREAMWAKE_BOSS_ITEM_LIMIT 2

// Nuzlocke catch-blocking reasons stored in gBattleStruct->nuzlockeBlockReason (2 bits)
#define NUZLOCKE_CATCH_ALLOWED            0
#define NUZLOCKE_CATCH_BLOCKED_AREA_USED  1
#define NUZLOCKE_CATCH_BLOCKED_DUPES      2

// 1. Mid-Game Toggleable Level Cap (Next Gym Ace + 1)
bool32 IsDreamwakeLevelCapActive(void);
u32 GetDreamwakeLevelCap(void);

// 2. Mid-Game Toggleable Boss Item Limit
bool32 IsDreamwakeBossTrainerClass(u8 trainerClass);
bool32 IsDreamwakeBossBattle(void);
bool32 IsDreamwakeHealingBattleItem(enum Item itemId);
bool32 IsDreamwakeBossItemLimitReached(enum Item itemId);
void RecordDreamwakeBossItemUsed(enum Item itemId);

// 3. New-Game Nuzlocke Mode
void Dreamwake_SetPendingNuzlockeMode(bool8 enabled);
bool8 Dreamwake_ConsumePendingNuzlockeMode(void);

bool32 IsDreamwakeNuzlockeActive(void);
bool32 Nuzlocke_IsMapSecEncountered(u8 mapSec);
void Nuzlocke_SetMapSecEncountered(u8 mapSec);
void Nuzlocke_ClearAllEncountered(void);
bool32 Nuzlocke_IsSpeciesLineOwned(enum Species species);
void Nuzlocke_OnWildBattleStart(void);
void Nuzlocke_MarkMonFallen(struct Pokemon *mon);
void Nuzlocke_MarkFaintedPartyMonsFallen(void);
bool32 Nuzlocke_IsMonFallen(struct Pokemon *mon);
bool32 Nuzlocke_IsBoxMonFallen(struct BoxPokemon *boxMon);

// Script specials (debug / utility)
u16 Special_DreamwakeGetLevelCap(void);
void Special_DreamwakeResetNuzlockeData(void);

#endif // GUARD_DREAMWAKE_MODES_H
