#include "global.h"
#include "item.h"
#include "test/test.h"
#include "constants/items.h"
#include "constants/pokemon.h"

// Checks for Pokémon Dreamwake v2's two unique Noctara Fossil lines
// (Dusk Fossil: Noctilith -> Umbradon; Dawn Fossil: Heliodon -> Solaratops)
// and their fossil items.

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
} sNoctaraFossils[] = {
    {
        SPECIES_NOCTILITH,
        TYPE_ROCK, TYPE_GHOST, 355,
        SPECIES_UMBRADON, 40,
        ABILITY_CURSED_BODY, ABILITY_LEVITATE, ABILITY_INFILTRATOR,
    },
    {
        SPECIES_UMBRADON,
        TYPE_ROCK, TYPE_GHOST, 515,
        SPECIES_NONE, 0,
        ABILITY_CURSED_BODY, ABILITY_LEVITATE, ABILITY_INFILTRATOR,
    },
    {
        SPECIES_HELIODON,
        TYPE_ROCK, TYPE_GRASS, 355,
        SPECIES_SOLARATOPS, 40,
        ABILITY_CHLOROPHYLL, ABILITY_SOLID_ROCK, ABILITY_DROUGHT,
    },
    {
        SPECIES_SOLARATOPS,
        TYPE_ROCK, TYPE_GRASS, 515,
        SPECIES_NONE, 0,
        ABILITY_CHLOROPHYLL, ABILITY_SOLID_ROCK, ABILITY_DROUGHT,
    },
};

TEST("Noctara fossil species have their designed types, stats, abilities, and evolutions")
{
    u32 i, j = 0;
    for (i = 0; i < ARRAY_COUNT(sNoctaraFossils); i++)
        PARAMETRIZE_LABEL("%S", GetSpeciesName(sNoctaraFossils[i].species)) { j = i; }

    const struct SpeciesInfo *info = &gSpeciesInfo[sNoctaraFossils[j].species];
    EXPECT_EQ(info->types[0], sNoctaraFossils[j].type1);
    EXPECT_EQ(info->types[1], sNoctaraFossils[j].type2);
    EXPECT_EQ(info->baseHP + info->baseAttack + info->baseDefense
            + info->baseSpAttack + info->baseSpDefense + info->baseSpeed,
            sNoctaraFossils[j].bst);
    EXPECT_EQ(info->abilities[0], sNoctaraFossils[j].ability1);
    EXPECT_EQ(info->abilities[1], sNoctaraFossils[j].ability2);
    EXPECT_EQ(info->abilities[2], sNoctaraFossils[j].hiddenAbility);

    enum NationalDexOrder natDexNum = SpeciesToNationalPokedexNum(sNoctaraFossils[j].species);
    EXPECT_NE(natDexNum, NATIONAL_DEX_NONE);
    EXPECT_NE(NationalToHoennOrder(natDexNum), HOENN_DEX_NONE);
    EXPECT_NE(info->levelUpLearnset[0].move, MOVE_NONE);
    EXPECT_NE(info->teachableLearnset[0], MOVE_UNAVAILABLE);

    const struct Evolution *evos = GetSpeciesEvolutions(sNoctaraFossils[j].species);
    if (sNoctaraFossils[j].evolvesInto == SPECIES_NONE)
    {
        EXPECT(evos == NULL || evos[0].method == EVOLUTIONS_END);
    }
    else
    {
        EXPECT_EQ(evos[0].method, EVO_LEVEL);
        EXPECT_EQ(evos[0].param, sNoctaraFossils[j].evoLevel);
        EXPECT_EQ(evos[0].targetSpecies, sNoctaraFossils[j].evolvesInto);
    }
}

TEST("Dusk Fossil and Dawn Fossil items are configured as fossil items")
{
    EXPECT_EQ(GetItemPocket(ITEM_DUSK_FOSSIL), GetItemPocket(ITEM_ROOT_FOSSIL));
    EXPECT_EQ(GetItemPocket(ITEM_DAWN_FOSSIL), GetItemPocket(ITEM_CLAW_FOSSIL));
    EXPECT_EQ(GetItemFlingPower(ITEM_DUSK_FOSSIL), 100);
    EXPECT_EQ(GetItemFlingPower(ITEM_DAWN_FOSSIL), 100);
    EXPECT_EQ(GetItemType(ITEM_DUSK_FOSSIL), ITEM_USE_BAG_MENU);
    EXPECT_EQ(GetItemType(ITEM_DAWN_FOSSIL), ITEM_USE_BAG_MENU);
    EXPECT_NE(gItemsInfo[ITEM_DUSK_FOSSIL].iconPic, NULL);
    EXPECT_NE(gItemsInfo[ITEM_DAWN_FOSSIL].iconPic, NULL);
    EXPECT_NE(gItemsInfo[ITEM_DUSK_FOSSIL].iconPalette, NULL);
    EXPECT_NE(gItemsInfo[ITEM_DAWN_FOSSIL].iconPalette, NULL);
    EXPECT_NE(gItemsInfo[ITEM_DUSK_FOSSIL].iconPalette, gItemsInfo[ITEM_DAWN_FOSSIL].iconPalette);
}
