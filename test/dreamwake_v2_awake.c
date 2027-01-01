#include "global.h"
#include "test/battle.h"
#include "constants/pokemon.h"

// Checks for Pokémon Dreamwake v2's 9 Awake-Aligned Fakemon:
// 1. Joltick (Lv 18) -> Roostark (Lv 36) -> Volteille (Electric / Fighting)
// 2. Cindercoil (Lv 32) -> Kilnforge (Fire / Steel)
// 3. Watchlet (Lv 28) -> Sentinowl (Steel / Flying)
// 4. Solispark (Lv 30) -> Helioray (Water / Electric)

static const struct {
    enum Species species;
    enum Type type1;
    enum Type type2;
    u16 bst;
    enum Species evolvesInto;
    u8 evoLevel;
    enum Ability ability0;
    enum Ability ability1;
} sDreamwakeV2Awake[] = {
    { SPECIES_JOLTICK,    TYPE_ELECTRIC, TYPE_FIGHTING, 310, SPECIES_ROOSTARK,  18, ABILITY_WAKE_STREAK,      ABILITY_OVERCLOCKED },
    { SPECIES_ROOSTARK,   TYPE_ELECTRIC, TYPE_FIGHTING, 420, SPECIES_VOLTEILLE, 36, ABILITY_WAKE_STREAK,      ABILITY_OVERCLOCKED },
    { SPECIES_VOLTEILLE,  TYPE_ELECTRIC, TYPE_FIGHTING, 530, SPECIES_NONE,       0, ABILITY_WAKE_STREAK,      ABILITY_OVERCLOCKED },
    { SPECIES_CINDERCOIL, TYPE_FIRE,     TYPE_STEEL,    340, SPECIES_KILNFORGE, 32, ABILITY_OVERCLOCKED,      ABILITY_FLASH_FIRE  },
    { SPECIES_KILNFORGE,  TYPE_FIRE,     TYPE_STEEL,    530, SPECIES_NONE,       0, ABILITY_OVERCLOCKED,      ABILITY_FLASH_FIRE  },
    { SPECIES_WATCHLET,   TYPE_STEEL,    TYPE_FLYING,   320, SPECIES_SENTINOWL, 28, ABILITY_SHIFT_HANDOFF,    ABILITY_INSOMNIA    },
    { SPECIES_SENTINOWL,  TYPE_STEEL,    TYPE_FLYING,   495, SPECIES_NONE,       0, ABILITY_SHIFT_HANDOFF,    ABILITY_INSOMNIA    },
    { SPECIES_SOLISPARK,  TYPE_WATER,    TYPE_ELECTRIC, 330, SPECIES_HELIORAY,  30, ABILITY_CIRCADIAN_RHYTHM, ABILITY_VOLT_ABSORB },
    { SPECIES_HELIORAY,   TYPE_WATER,    TYPE_ELECTRIC, 515, SPECIES_NONE,       0, ABILITY_CIRCADIAN_RHYTHM, ABILITY_VOLT_ABSORB },
};

static bool32 HasLevelUpMove(enum Species species, enum Move move)
{
    const struct LevelUpMove *learnset = gSpeciesInfo[species].levelUpLearnset;
    u32 i;
    for (i = 0; learnset[i].move != LEVEL_UP_MOVE_END; i++)
    {
        if (learnset[i].move == move)
            return TRUE;
    }
    return FALSE;
}

TEST("Dreamwake v2 Awake-Aligned species have designed types, BSTs, abilities, dex entries, and evolutions")
{
    u32 i, j = 0;
    for (i = 0; i < ARRAY_COUNT(sDreamwakeV2Awake); i++)
        PARAMETRIZE_LABEL("%S", GetSpeciesName(sDreamwakeV2Awake[i].species)) { j = i; }

    const struct SpeciesInfo *info = &gSpeciesInfo[sDreamwakeV2Awake[j].species];
    EXPECT_EQ(info->types[0], sDreamwakeV2Awake[j].type1);
    EXPECT_EQ(info->types[1], sDreamwakeV2Awake[j].type2);
    EXPECT_EQ(info->baseHP + info->baseAttack + info->baseDefense
            + info->baseSpAttack + info->baseSpDefense + info->baseSpeed,
              sDreamwakeV2Awake[j].bst);
    EXPECT_EQ(info->abilities[0], sDreamwakeV2Awake[j].ability0);
    EXPECT_EQ(info->abilities[1], sDreamwakeV2Awake[j].ability1);

    enum NationalDexOrder natDexNum = SpeciesToNationalPokedexNum(sDreamwakeV2Awake[j].species);
    EXPECT_NE(natDexNum, NATIONAL_DEX_NONE);
    EXPECT_NE(NationalToHoennOrder(natDexNum), HOENN_DEX_NONE);
    EXPECT_NE(info->levelUpLearnset[0].move, MOVE_NONE);
    EXPECT_NE(info->teachableLearnset[0], MOVE_UNAVAILABLE);

    const struct Evolution *evos = GetSpeciesEvolutions(sDreamwakeV2Awake[j].species);
    if (sDreamwakeV2Awake[j].evolvesInto == SPECIES_NONE)
    {
        EXPECT(evos == NULL || evos[0].method == EVOLUTIONS_END);
    }
    else
    {
        EXPECT_EQ(evos[0].method, EVO_LEVEL);
        EXPECT_EQ(evos[0].param, sDreamwakeV2Awake[j].evoLevel);
        EXPECT_EQ(evos[0].targetSpecies, sDreamwakeV2Awake[j].evolvesInto);
    }
}

TEST("Dreamwake v2 Awake-Aligned lines learn their signature and core moves")
{
    // Joltick -> Roostark -> Volteille
    EXPECT(HasLevelUpMove(SPECIES_VOLTEILLE, MOVE_CAFFEINATE));
    EXPECT(HasLevelUpMove(SPECIES_VOLTEILLE, MOVE_RUDE_AWAKENING));
    EXPECT(HasLevelUpMove(SPECIES_VOLTEILLE, MOVE_SOLAR_SURGE));
    EXPECT(HasLevelUpMove(SPECIES_VOLTEILLE, MOVE_CLOSE_COMBAT));

    // Cindercoil -> Kilnforge
    EXPECT(HasLevelUpMove(SPECIES_KILNFORGE, MOVE_SOLAR_SURGE));
    EXPECT(HasLevelUpMove(SPECIES_KILNFORGE, MOVE_FLARE_BLITZ));
    EXPECT(HasLevelUpMove(SPECIES_KILNFORGE, MOVE_IRON_HEAD));
    EXPECT(HasLevelUpMove(SPECIES_KILNFORGE, MOVE_HEAT_WAVE));

    // Watchlet -> Sentinowl
    EXPECT(HasLevelUpMove(SPECIES_SENTINOWL, MOVE_WAKE_UP_CALL));
    EXPECT(HasLevelUpMove(SPECIES_SENTINOWL, MOVE_TAILWIND));
    EXPECT(HasLevelUpMove(SPECIES_SENTINOWL, MOVE_STEEL_WING));
    EXPECT(HasLevelUpMove(SPECIES_SENTINOWL, MOVE_AIR_SLASH));

    // Solispark -> Helioray
    EXPECT(HasLevelUpMove(SPECIES_HELIORAY, MOVE_SOLAR_SURGE));
    EXPECT(HasLevelUpMove(SPECIES_HELIORAY, MOVE_SURF));
    EXPECT(HasLevelUpMove(SPECIES_HELIORAY, MOVE_DISCHARGE));
    EXPECT(HasLevelUpMove(SPECIES_HELIORAY, MOVE_CAFFEINATE));
}

SINGLE_BATTLE_TEST("Dreamwake v2 Awake: Volteille with Wake Streak gains Speed at end of turn while awake")
{
    GIVEN {
        PLAYER(SPECIES_VOLTEILLE) { Ability(ABILITY_WAKE_STREAK); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_WAKE_STREAK);
        ANIMATION(ANIM_TYPE_GENERAL, B_ANIM_STATS_CHANGE, player);
    } THEN {
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE + 1);
    }
}

SINGLE_BATTLE_TEST("Dreamwake v2 Awake: Kilnforge with Overclocked blocks Sleep and takes recoil on secondary-effect moves")
{
    GIVEN {
        PLAYER(SPECIES_KILNFORGE) { Ability(ABILITY_OVERCLOCKED); MaxHP(160); HP(160); Moves(MOVE_IRON_HEAD); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_SPORE); }
    } WHEN {
        TURN { MOVE(player, MOVE_IRON_HEAD, secondaryEffect: FALSE); MOVE(opponent, MOVE_SPORE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_IRON_HEAD, player);
        HP_BAR(opponent);
        HP_BAR(player);
        NOT STATUS_ICON(player, sleep: TRUE);
    } THEN {
        EXPECT_EQ(player->status1, STATUS1_NONE);
        EXPECT_EQ(player->hp, 150);
    }
}

SINGLE_BATTLE_TEST("Dreamwake v2 Awake: Sentinowl with Shift Handoff grants replacement +1 Speed on manual switch")
{
    GIVEN {
        PLAYER(SPECIES_SENTINOWL) { Ability(ABILITY_SHIFT_HANDOFF); Moves(MOVE_CELEBRATE); }
        PLAYER(SPECIES_VOLTEILLE) { Ability(ABILITY_OVERCLOCKED); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN { SWITCH(player, 1); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        MESSAGE("Volteille took over the shift!");
    } THEN {
        EXPECT_EQ(player->species, SPECIES_VOLTEILLE);
        EXPECT_EQ(player->statStages[STAT_SPEED], DEFAULT_STAT_STAGE + 1);
    }
}

SINGLE_BATTLE_TEST("Dreamwake v2 Awake: Helioray with Volt Absorb heals from Electric moves")
{
    GIVEN {
        PLAYER(SPECIES_HELIORAY) { Ability(ABILITY_VOLT_ABSORB); HP(100); MaxHP(200); Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_THUNDER_SHOCK); }
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE); MOVE(opponent, MOVE_THUNDER_SHOCK); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_VOLT_ABSORB);
        HP_BAR(player, damage: -50);
    } THEN {
        EXPECT_EQ(player->hp, 150);
    }
}
