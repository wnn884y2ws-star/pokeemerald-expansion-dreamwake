#include "global.h"
#include "test/test.h"
#include "constants/abilities.h"
#include "constants/moves.h"
#include "constants/pokemon.h"

// Checks for Pokémon Dreamwake v2's 9 new Sleep-Aligned Fakemon:
// 1. Bakuul -> Lv 32 Morpheleph (Psychic / Dark)
// 2. Tucktail -> Lv 30 Quiltoise (Ground / Fairy)
// 3. Hushroom -> Lv 26 Sporeveil (Grass / Poison)
// 4. Driftot -> Lv 20 Lullajel -> Lv 38 Abyssomn (Water / Psychic)

static const struct {
    enum Species species;
    enum Type type1;
    enum Type type2;
    u16 bst;
    enum Species evolvesInto;
    u8 evoLevel;
    enum Ability ability1;
    enum Ability ability2;
    enum Ability hiddenAbility;
} sSleepAlignedFakemon[] = {
    {
        SPECIES_BAKUUL,
        TYPE_PSYCHIC, TYPE_DARK, 335,
        SPECIES_MORPHELEPH, 32,
        ABILITY_SLUMBER_SIPHON, ABILITY_LUCID_DREAMER, ABILITY_BAD_DREAMS,
    },
    {
        SPECIES_MORPHELEPH,
        TYPE_PSYCHIC, TYPE_DARK, 525,
        SPECIES_NONE, 0,
        ABILITY_SLUMBER_SIPHON, ABILITY_LUCID_DREAMER, ABILITY_BAD_DREAMS,
    },
    {
        SPECIES_TUCKTAIL,
        TYPE_GROUND, TYPE_FAIRY, 330,
        SPECIES_QUILTOISE, 30,
        ABILITY_SNOOZE_BUTTON, ABILITY_SHARED_DREAM, ABILITY_SHELL_ARMOR,
    },
    {
        SPECIES_QUILTOISE,
        TYPE_GROUND, TYPE_FAIRY, 510,
        SPECIES_NONE, 0,
        ABILITY_SNOOZE_BUTTON, ABILITY_SHARED_DREAM, ABILITY_SHELL_ARMOR,
    },
    {
        SPECIES_HUSHROOM,
        TYPE_GRASS, TYPE_POISON, 305,
        SPECIES_SPOREVEIL, 26,
        ABILITY_SHARED_DREAM, ABILITY_EFFECT_SPORE, ABILITY_REGENERATOR,
    },
    {
        SPECIES_SPOREVEIL,
        TYPE_GRASS, TYPE_POISON, 485,
        SPECIES_NONE, 0,
        ABILITY_SHARED_DREAM, ABILITY_EFFECT_SPORE, ABILITY_REGENERATOR,
    },
    {
        SPECIES_DRIFTOT,
        TYPE_WATER, TYPE_PSYCHIC, 295,
        SPECIES_LULLAJEL, 20,
        ABILITY_LUCID_DREAMER, ABILITY_SHARED_DREAM, ABILITY_HYDRATION,
    },
    {
        SPECIES_LULLAJEL,
        TYPE_WATER, TYPE_PSYCHIC, 405,
        SPECIES_ABYSSOMN, 38,
        ABILITY_LUCID_DREAMER, ABILITY_SHARED_DREAM, ABILITY_HYDRATION,
    },
    {
        SPECIES_ABYSSOMN,
        TYPE_WATER, TYPE_PSYCHIC, 535,
        SPECIES_NONE, 0,
        ABILITY_LUCID_DREAMER, ABILITY_SHARED_DREAM, ABILITY_HYDRATION,
    },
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

TEST("Dreamwake v2 Sleep-Aligned species have designed types, stats, abilities, dex entries, and evolutions")
{
    u32 i, j = 0;
    for (i = 0; i < ARRAY_COUNT(sSleepAlignedFakemon); i++)
        PARAMETRIZE_LABEL("%S", GetSpeciesName(sSleepAlignedFakemon[i].species)) { j = i; }

    const struct SpeciesInfo *info = &gSpeciesInfo[sSleepAlignedFakemon[j].species];
    EXPECT_EQ(info->types[0], sSleepAlignedFakemon[j].type1);
    EXPECT_EQ(info->types[1], sSleepAlignedFakemon[j].type2);
    EXPECT_EQ(info->baseHP + info->baseAttack + info->baseDefense
            + info->baseSpAttack + info->baseSpDefense + info->baseSpeed,
            sSleepAlignedFakemon[j].bst);
    EXPECT_EQ(info->abilities[0], sSleepAlignedFakemon[j].ability1);
    EXPECT_EQ(info->abilities[1], sSleepAlignedFakemon[j].ability2);
    EXPECT_EQ(info->abilities[2], sSleepAlignedFakemon[j].hiddenAbility);

    enum NationalDexOrder natDexNum = SpeciesToNationalPokedexNum(sSleepAlignedFakemon[j].species);
    EXPECT_NE(natDexNum, NATIONAL_DEX_NONE);
    EXPECT_NE(NationalToHoennOrder(natDexNum), HOENN_DEX_NONE);
    EXPECT_NE(info->levelUpLearnset[0].move, MOVE_NONE);
    EXPECT_NE(info->teachableLearnset[0], MOVE_UNAVAILABLE);

    const struct Evolution *evos = GetSpeciesEvolutions(sSleepAlignedFakemon[j].species);
    if (sSleepAlignedFakemon[j].evolvesInto == SPECIES_NONE)
    {
        EXPECT(evos == NULL || evos[0].method == EVOLUTIONS_END);
    }
    else
    {
        EXPECT_EQ(evos[0].method, EVO_LEVEL);
        EXPECT_EQ(evos[0].param, sSleepAlignedFakemon[j].evoLevel);
        EXPECT_EQ(evos[0].targetSpecies, sSleepAlignedFakemon[j].evolvesInto);
    }
}

TEST("Dreamwake v2 Sleep-Aligned lines learn their signature moves")
{
    // Bakuul & Morpheleph
    EXPECT(HasLevelUpMove(SPECIES_BAKUUL, MOVE_DREAM_SWAP));
    EXPECT(HasLevelUpMove(SPECIES_BAKUUL, MOVE_NIGHTMARE_TETHER));
    EXPECT(HasLevelUpMove(SPECIES_BAKUUL, MOVE_REM_CYCLE));
    EXPECT(HasLevelUpMove(SPECIES_BAKUUL, MOVE_SLEEP_TALK));
    EXPECT(HasLevelUpMove(SPECIES_MORPHELEPH, MOVE_DREAM_SWAP));
    EXPECT(HasLevelUpMove(SPECIES_MORPHELEPH, MOVE_NIGHTMARE_TETHER));
    EXPECT(HasLevelUpMove(SPECIES_MORPHELEPH, MOVE_REM_CYCLE));
    EXPECT(HasLevelUpMove(SPECIES_MORPHELEPH, MOVE_SLEEP_TALK));

    // Tucktail & Quiltoise
    EXPECT(HasLevelUpMove(SPECIES_TUCKTAIL, MOVE_REM_CYCLE));
    EXPECT(HasLevelUpMove(SPECIES_TUCKTAIL, MOVE_YAWN));
    EXPECT(HasLevelUpMove(SPECIES_TUCKTAIL, MOVE_EARTH_POWER));
    EXPECT(HasLevelUpMove(SPECIES_TUCKTAIL, MOVE_MOONBLAST));
    EXPECT(HasLevelUpMove(SPECIES_QUILTOISE, MOVE_REM_CYCLE));
    EXPECT(HasLevelUpMove(SPECIES_QUILTOISE, MOVE_YAWN));
    EXPECT(HasLevelUpMove(SPECIES_QUILTOISE, MOVE_EARTH_POWER));
    EXPECT(HasLevelUpMove(SPECIES_QUILTOISE, MOVE_MOONBLAST));

    // Hushroom & Sporeveil
    EXPECT(HasLevelUpMove(SPECIES_HUSHROOM, MOVE_DROWSY_MIST));
    EXPECT(HasLevelUpMove(SPECIES_HUSHROOM, MOVE_LULLABY_PULSE));
    EXPECT(HasLevelUpMove(SPECIES_HUSHROOM, MOVE_SPORE));
    EXPECT(HasLevelUpMove(SPECIES_HUSHROOM, MOVE_SLUDGE_BOMB));
    EXPECT(HasLevelUpMove(SPECIES_SPOREVEIL, MOVE_DROWSY_MIST));
    EXPECT(HasLevelUpMove(SPECIES_SPOREVEIL, MOVE_LULLABY_PULSE));
    EXPECT(HasLevelUpMove(SPECIES_SPOREVEIL, MOVE_SPORE));
    EXPECT(HasLevelUpMove(SPECIES_SPOREVEIL, MOVE_SLUDGE_BOMB));

    // Driftot, Lullajel & Abyssomn
    EXPECT(HasLevelUpMove(SPECIES_DRIFTOT, MOVE_DROWSY_MIST));
    EXPECT(HasLevelUpMove(SPECIES_DRIFTOT, MOVE_LULLABY_PULSE));
    EXPECT(HasLevelUpMove(SPECIES_DRIFTOT, MOVE_MIDNIGHT_TOLL));
    EXPECT(HasLevelUpMove(SPECIES_DRIFTOT, MOVE_SURF));
    EXPECT(HasLevelUpMove(SPECIES_DRIFTOT, MOVE_PSYCHIC));
    EXPECT(HasLevelUpMove(SPECIES_LULLAJEL, MOVE_DROWSY_MIST));
    EXPECT(HasLevelUpMove(SPECIES_LULLAJEL, MOVE_LULLABY_PULSE));
    EXPECT(HasLevelUpMove(SPECIES_LULLAJEL, MOVE_MIDNIGHT_TOLL));
    EXPECT(HasLevelUpMove(SPECIES_LULLAJEL, MOVE_SURF));
    EXPECT(HasLevelUpMove(SPECIES_LULLAJEL, MOVE_PSYCHIC));
    EXPECT(HasLevelUpMove(SPECIES_ABYSSOMN, MOVE_DROWSY_MIST));
    EXPECT(HasLevelUpMove(SPECIES_ABYSSOMN, MOVE_LULLABY_PULSE));
    EXPECT(HasLevelUpMove(SPECIES_ABYSSOMN, MOVE_MIDNIGHT_TOLL));
    EXPECT(HasLevelUpMove(SPECIES_ABYSSOMN, MOVE_SURF));
    EXPECT(HasLevelUpMove(SPECIES_ABYSSOMN, MOVE_PSYCHIC));
}
