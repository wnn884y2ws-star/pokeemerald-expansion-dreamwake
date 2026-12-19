#include "global.h"
#include "test/test.h"
#include "constants/pokemon.h"

// Checks for Pokémon Dreamwake's pseudo legendary line, Dozecub -> Lumbruin -> Behemoss.

static const struct {
    enum Species species;
    enum Type type1;
    enum Type type2;
    u16 bst;
    enum Species evolvesInto;
    u8 evoLevel;
} sDreamwakePseudo[] = {
    { SPECIES_DOZECUB,  TYPE_NORMAL, TYPE_NORMAL, 300, SPECIES_LUMBRUIN, 30 },
    { SPECIES_LUMBRUIN, TYPE_NORMAL, TYPE_GROUND, 420, SPECIES_BEHEMOSS, 55 },
    { SPECIES_BEHEMOSS, TYPE_NORMAL, TYPE_GROUND, 600, SPECIES_NONE,      0 },
};

TEST("Dreamwake pseudo legendary line has its designed types, stats and evolutions")
{
    u32 i, j = 0;
    for (i = 0; i < ARRAY_COUNT(sDreamwakePseudo); i++)
        PARAMETRIZE_LABEL("%S", GetSpeciesName(sDreamwakePseudo[i].species)) { j = i; }

    const struct SpeciesInfo *info = &gSpeciesInfo[sDreamwakePseudo[j].species];
    EXPECT_EQ(info->types[0], sDreamwakePseudo[j].type1);
    EXPECT_EQ(info->types[1], sDreamwakePseudo[j].type2);
    EXPECT_EQ(info->baseHP + info->baseAttack + info->baseDefense
            + info->baseSpAttack + info->baseSpDefense + info->baseSpeed, sDreamwakePseudo[j].bst);
    EXPECT_EQ(info->abilities[0], ABILITY_THICK_FAT);
    EXPECT_EQ(info->abilities[2], ABILITY_EARTH_EATER);
    enum NationalDexOrder natDexNum = SpeciesToNationalPokedexNum(sDreamwakePseudo[j].species);
    EXPECT_NE(natDexNum, NATIONAL_DEX_NONE);
    EXPECT_NE(NationalToHoennOrder(natDexNum), HOENN_DEX_NONE);
    EXPECT_NE(info->levelUpLearnset[0].move, MOVE_NONE);
    EXPECT_NE(info->teachableLearnset[0], MOVE_UNAVAILABLE);

    const struct Evolution *evos = GetSpeciesEvolutions(sDreamwakePseudo[j].species);
    if (sDreamwakePseudo[j].evolvesInto == SPECIES_NONE)
    {
        EXPECT(evos == NULL || evos[0].method == EVOLUTIONS_END);
    }
    else
    {
        EXPECT_EQ(evos[0].method, EVO_LEVEL);
        EXPECT_EQ(evos[0].param, sDreamwakePseudo[j].evoLevel);
        EXPECT_EQ(evos[0].targetSpecies, sDreamwakePseudo[j].evolvesInto);
    }
}
