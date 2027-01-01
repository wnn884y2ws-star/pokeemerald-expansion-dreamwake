#include "global.h"
#include "battle.h"
#include "battle_main.h"
#include "dreamwake_modes.h"
#include "event_data.h"
#include "item.h"
#include "overworld.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "constants/battle.h"
#include "constants/flags.h"
#include "constants/items.h"
#include "constants/pokemon.h"
#include "constants/trainers.h"

// ============================================================================
// 1. Mid-Game Toggleable Level Cap (Next Gym Ace + 1)
// ============================================================================

struct DreamwakeLevelCapEntry
{
    u16 flag;
    u8 aceLevel;
};

// Easily adjustable table of Gym / Champion ace levels.
// Active level cap is (aceLevel + 1) for the first undefeated milestone.
// Cap is removed once Hall of Fame (FLAG_SYS_GAME_CLEAR) is cleared.
static const struct DreamwakeLevelCapEntry sDreamwakeGymAceLevels[] =
{
    { FLAG_BADGE01_GET,    15 }, // Badge 1 ace 15 -> Cap 16
    { FLAG_BADGE02_GET,    19 }, // Badge 2 ace 19 -> Cap 20
    { FLAG_BADGE03_GET,    24 }, // Badge 3 ace 24 -> Cap 25
    { FLAG_BADGE04_GET,    29 }, // Badge 4 ace 29 -> Cap 30
    { FLAG_BADGE05_GET,    31 }, // Badge 5 ace 31 -> Cap 32
    { FLAG_BADGE06_GET,    33 }, // Badge 6 ace 33 -> Cap 34
    { FLAG_BADGE07_GET,    42 }, // Badge 7 ace 42 -> Cap 43
    { FLAG_BADGE08_GET,    46 }, // Badge 8 ace 46 -> Cap 47
    { FLAG_SYS_GAME_CLEAR, 59 }, // Champion ace 59 -> Cap 60
};

bool32 IsDreamwakeLevelCapActive(void)
{
    if (!FlagGet(FLAG_LEVEL_CAP_ON))
        return FALSE;
    if (FlagGet(FLAG_SYS_GAME_CLEAR))
        return FALSE;
    return TRUE;
}

u32 GetDreamwakeLevelCap(void)
{
    u32 i;

    if (!IsDreamwakeLevelCapActive())
        return MAX_LEVEL;

    for (i = 0; i < ARRAY_COUNT(sDreamwakeGymAceLevels); i++)
    {
        if (!FlagGet(sDreamwakeGymAceLevels[i].flag))
        {
            u32 cap = sDreamwakeGymAceLevels[i].aceLevel + 1;
            return cap > MAX_LEVEL ? MAX_LEVEL : cap;
        }
    }

    return MAX_LEVEL;
}

// ============================================================================
// 2. Mid-Game Toggleable Boss Item Limit
// ============================================================================

bool32 IsDreamwakeBossTrainerClass(u8 trainerClass)
{
    switch (trainerClass)
    {
    case TRAINER_CLASS_LEADER:
    case TRAINER_CLASS_LEADER_FRLG:
    case TRAINER_CLASS_ELITE_FOUR:
    case TRAINER_CLASS_ELITE_FOUR_FRLG:
    case TRAINER_CLASS_CHAMPION:
    case TRAINER_CLASS_CHAMPION_FRLG:
    case TRAINER_CLASS_AQUA_LEADER:
    case TRAINER_CLASS_MAGMA_LEADER:
    case TRAINER_CLASS_AQUA_ADMIN:
    case TRAINER_CLASS_MAGMA_ADMIN:
        return TRUE;
    default:
        return FALSE;
    }
}

bool32 IsDreamwakeBossBattle(void)
{
    if (!IsTrainerBattle())
        return FALSE;
    if (HasAnyBattleFlags(BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED | BATTLE_TYPE_FRONTIER | BATTLE_TYPE_TRAINER_HILL))
        return FALSE;

    if (IsDreamwakeBossTrainerClass(GetTrainerClassFromId(TRAINER_BATTLE_PARAM.opponentA)))
        return TRUE;

    if (HasAnyBattleFlags(BATTLE_TYPE_TWO_OPPONENTS)
        && IsDreamwakeBossTrainerClass(GetTrainerClassFromId(TRAINER_BATTLE_PARAM.opponentB)))
        return TRUE;

    return FALSE;
}

bool32 IsDreamwakeHealingBattleItem(enum Item itemId)
{
    switch (GetItemBattleUsage(itemId))
    {
    case EFFECT_ITEM_RESTORE_HP:
    case EFFECT_ITEM_CURE_STATUS:
    case EFFECT_ITEM_HEAL_AND_CURE_STATUS:
    case EFFECT_ITEM_REVIVE:
    case EFFECT_ITEM_RESTORE_PP:
        return TRUE;
    default:
        return FALSE;
    }
}

bool32 IsDreamwakeBossItemLimitReached(enum Item itemId)
{
    if (!FlagGet(FLAG_BOSS_ITEM_LIMIT_ON))
        return FALSE;
    if (gBattleStruct == NULL)
        return FALSE;
    if (!IsDreamwakeBossBattle())
        return FALSE;
    if (!IsDreamwakeHealingBattleItem(itemId))
        return FALSE;

    return gBattleStruct->playerBossItemsUsed >= DREAMWAKE_BOSS_ITEM_LIMIT;
}

void RecordDreamwakeBossItemUsed(enum Item itemId)
{
    if (gBattleStruct == NULL)
        return;
    if (!IsDreamwakeBossBattle())
        return;
    if (!IsDreamwakeHealingBattleItem(itemId))
        return;

    if (gBattleStruct->playerBossItemsUsed < 3)
        gBattleStruct->playerBossItemsUsed++;
}

// ============================================================================
// 3. New-Game Nuzlocke Mode
// ============================================================================

static EWRAM_DATA bool8 sPendingNuzlockeMode = FALSE;

void Dreamwake_SetPendingNuzlockeMode(bool8 enabled)
{
    sPendingNuzlockeMode = enabled ? TRUE : FALSE;
}

bool8 Dreamwake_ConsumePendingNuzlockeMode(void)
{
    bool8 enabled = sPendingNuzlockeMode;
    sPendingNuzlockeMode = FALSE;
    return enabled;
}

bool32 IsDreamwakeNuzlockeActive(void)
{
    return FlagGet(FLAG_NUZLOCKE_MODE);
}

bool32 Nuzlocke_IsMapSecEncountered(u8 mapSec)
{
    if (mapSec >= sizeof(gSaveBlock1Ptr->nuzlockeEncountered) * 8)
        return FALSE;
    return (gSaveBlock1Ptr->nuzlockeEncountered[mapSec >> 3] & (1u << (mapSec & 7))) != 0;
}

void Nuzlocke_SetMapSecEncountered(u8 mapSec)
{
    if (mapSec >= sizeof(gSaveBlock1Ptr->nuzlockeEncountered) * 8)
        return;
    gSaveBlock1Ptr->nuzlockeEncountered[mapSec >> 3] |= (1u << (mapSec & 7));
}

void Nuzlocke_ClearAllEncountered(void)
{
    memset(gSaveBlock1Ptr->nuzlockeEncountered, 0, sizeof(gSaveBlock1Ptr->nuzlockeEncountered));
}

static bool32 IsSpeciesOwnedInPartyOrPC(u16 nationalDexNum)
{
    u32 i, boxId, boxPos;

    if (nationalDexNum == 0)
        return FALSE;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        enum Species species = GetMonData(mon, MON_DATA_SPECIES_OR_EGG);
        if (species != SPECIES_NONE && species != SPECIES_EGG
            && SpeciesToNationalPokedexNum(species) == nationalDexNum)
            return TRUE;
    }

    if (gPokemonStoragePtr != NULL)
    {
        for (boxId = 0; boxId < TOTAL_BOXES_COUNT; boxId++)
        {
            for (boxPos = 0; boxPos < IN_BOX_COUNT; boxPos++)
            {
                struct BoxPokemon *boxMon = &gPokemonStoragePtr->boxes[boxId][boxPos];
                enum Species species = GetBoxMonData(boxMon, MON_DATA_SPECIES_OR_EGG);
                if (species != SPECIES_NONE && species != SPECIES_EGG
                    && SpeciesToNationalPokedexNum(species) == nationalDexNum)
                    return TRUE;
            }
        }
    }

    return FALSE;
}

bool32 Nuzlocke_IsSpeciesLineOwned(enum Species species)
{
    enum Species baseSpecies = SanitizeSpeciesId(species);
    enum Species queue[16];
    u32 head = 0, tail = 0;
    u32 steps;

    if (baseSpecies == SPECIES_NONE || baseSpecies == SPECIES_EGG)
        return FALSE;

    // Walk up to the base species of the evolution line (bounded to avoid any cycle).
    for (steps = 0; steps < 4; steps++)
    {
        enum Species preEvo = GetSpeciesPreEvolution(baseSpecies);
        if (preEvo == SPECIES_NONE || preEvo == baseSpecies)
            break;
        baseSpecies = preEvo;
    }

    queue[tail++] = baseSpecies;

    while (head < tail)
    {
        enum Species cur = queue[head++];
        u16 natDex = SpeciesToNationalPokedexNum(cur);
        const struct Evolution *evos;

        if (natDex != 0 && (GetSetPokedexFlag(natDex, FLAG_GET_CAUGHT) || IsSpeciesOwnedInPartyOrPC(natDex)))
            return TRUE;

        evos = GetSpeciesEvolutions(cur);
        if (evos != NULL)
        {
            u32 j;
            for (j = 0; evos[j].method != EVOLUTIONS_END; j++)
            {
                enum Species target = SanitizeSpeciesId(evos[j].targetSpecies);
                u32 k;
                bool32 seen = FALSE;

                if (target == SPECIES_NONE || !IsSpeciesEnabled(target))
                    continue;
                for (k = 0; k < tail; k++)
                {
                    if (queue[k] == target)
                    {
                        seen = TRUE;
                        break;
                    }
                }
                if (!seen && tail < ARRAY_COUNT(queue))
                    queue[tail++] = target;
            }
        }
    }

    return FALSE;
}

void Nuzlocke_OnWildBattleStart(void)
{
    u8 mapSec;
    enum Species wildSpeciesA;
    enum Species wildSpeciesB = SPECIES_NONE;
    bool32 isDupeA, isDupeB = TRUE;

    if (gBattleStruct == NULL)
        return;

    gBattleStruct->nuzlockeBlockReason = NUZLOCKE_CATCH_ALLOWED;

    if (!IsDreamwakeNuzlockeActive())
        return;

    // Only apply to standard wild encounters (skip trainers, link, frontier, safari, tutorial battles).
    if (IsTrainerBattle())
        return;
    if (HasAnyBattleFlags(BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED | BATTLE_TYPE_FRONTIER
                        | BATTLE_TYPE_SAFARI | BATTLE_TYPE_FIRST_BATTLE | BATTLE_TYPE_CATCH_TUTORIAL))
        return;

    mapSec = GetCurrentRegionMapSectionId();
    if (Nuzlocke_IsMapSecEncountered(mapSec))
    {
        gBattleStruct->nuzlockeBlockReason = NUZLOCKE_CATCH_BLOCKED_AREA_USED;
        return;
    }

    wildSpeciesA = GetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_SPECIES);
    isDupeA = Nuzlocke_IsSpeciesLineOwned(wildSpeciesA);

    if (HasAnyBattleFlags(BATTLE_TYPE_DOUBLE))
    {
        wildSpeciesB = GetMonData(&gParties[B_TRAINER_OPPONENT_A][1], MON_DATA_SPECIES);
        if (wildSpeciesB != SPECIES_NONE)
            isDupeB = Nuzlocke_IsSpeciesLineOwned(wildSpeciesB);
    }

    if (isDupeA && isDupeB)
    {
        // Dupes Clause: do NOT mark the area as used so the player can find a fresh species line.
        gBattleStruct->nuzlockeBlockReason = NUZLOCKE_CATCH_BLOCKED_DUPES;
        return;
    }

    // Valid first encounter in this area: mark the area as used and allow catching!
    Nuzlocke_SetMapSecEncountered(mapSec);
    gBattleStruct->nuzlockeBlockReason = NUZLOCKE_CATCH_ALLOWED;
}

void Nuzlocke_MarkMonFallen(struct Pokemon *mon)
{
    u8 fallen = TRUE;

    if (!IsDreamwakeNuzlockeActive() || mon == NULL)
        return;
    if (GetMonData(mon, MON_DATA_SPECIES) == SPECIES_NONE || GetMonData(mon, MON_DATA_IS_EGG))
        return;

    SetMonData(mon, MON_DATA_NUZLOCKE_FALLEN, &fallen);
}

void Nuzlocke_MarkFaintedPartyMonsFallen(void)
{
    u32 i;

    if (!IsDreamwakeNuzlockeActive())
        return;
    if (HasAnyBattleFlags(BATTLE_TYPE_LINK | BATTLE_TYPE_RECORDED | BATTLE_TYPE_FRONTIER
                        | BATTLE_TYPE_TRAINER_HILL | BATTLE_TYPE_CATCH_TUTORIAL))
        return;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        if (GetMonData(mon, MON_DATA_SPECIES) != SPECIES_NONE
            && !GetMonData(mon, MON_DATA_IS_EGG)
            && GetMonData(mon, MON_DATA_HP) == 0)
        {
            Nuzlocke_MarkMonFallen(mon);
        }
    }
}

bool32 Nuzlocke_IsMonFallen(struct Pokemon *mon)
{
    if (!IsDreamwakeNuzlockeActive() || mon == NULL)
        return FALSE;
    return GetMonData(mon, MON_DATA_NUZLOCKE_FALLEN) != 0;
}

bool32 Nuzlocke_IsBoxMonFallen(struct BoxPokemon *boxMon)
{
    if (!IsDreamwakeNuzlockeActive() || boxMon == NULL)
        return FALSE;
    return GetBoxMonData(boxMon, MON_DATA_NUZLOCKE_FALLEN) != 0;
}

// ============================================================================
// Script Specials (Debug / Utility)
// ============================================================================

u16 Special_DreamwakeGetLevelCap(void)
{
    return GetDreamwakeLevelCap();
}

void Special_DreamwakeResetNuzlockeData(void)
{
    u32 i, boxId, boxPos;
    u8 cleared = FALSE;

    Nuzlocke_ClearAllEncountered();

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES) != SPECIES_NONE)
            SetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_NUZLOCKE_FALLEN, &cleared);
    }

    if (gPokemonStoragePtr != NULL)
    {
        for (boxId = 0; boxId < TOTAL_BOXES_COUNT; boxId++)
        {
            for (boxPos = 0; boxPos < IN_BOX_COUNT; boxPos++)
            {
                struct BoxPokemon *boxMon = &gPokemonStoragePtr->boxes[boxId][boxPos];
                if (GetBoxMonData(boxMon, MON_DATA_SANITY_HAS_SPECIES))
                    SetBoxMonData(boxMon, MON_DATA_NUZLOCKE_FALLEN, &cleared);
            }
        }
    }
}
