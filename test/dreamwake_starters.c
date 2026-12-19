#include "global.h"
#include "test/test.h"
#include "constants/pokemon.h"

// Checks for Pokémon Dreamwake's Myth & Forge starter lines.

static const struct {
    enum Species species;
    enum Type type1;
    enum Type type2;
    u16 bst;
    enum Species evolvesInto;
    u8 evoLevel;
} sDreamwakeStarters[] = {
    { SPECIES_EMBRIT,     TYPE_FAIRY,    TYPE_FAIRY,    310, SPECIES_FAEXEN,     16 },
    { SPECIES_FAEXEN,     TYPE_FAIRY,    TYPE_FIRE,     405, SPECIES_KYUURION,   36 },
    { SPECIES_KYUURION,   TYPE_FAIRY,    TYPE_FIRE,     530, SPECIES_NONE,        0 },
    { SPECIES_TWIGGIT,    TYPE_FIGHTING, TYPE_FIGHTING, 310, SPECIES_BOKKENBARK, 16 },
    { SPECIES_BOKKENBARK, TYPE_FIGHTING, TYPE_GRASS,    405, SPECIES_BUSHIDOAK,  36 },
    { SPECIES_BUSHIDOAK,  TYPE_FIGHTING, TYPE_GRASS,    530, SPECIES_NONE,        0 },
    { SPECIES_RIVETTER,   TYPE_STEEL,    TYPE_STEEL,    310, SPECIES_TORQUOTTER, 16 },
    { SPECIES_TORQUOTTER, TYPE_STEEL,    TYPE_WATER,    405, SPECIES_DREADNAUT,  36 },
    { SPECIES_DREADNAUT,  TYPE_STEEL,    TYPE_WATER,    530, SPECIES_NONE,        0 },
};

TEST("Dreamwake starters have their designed types, stats and evolutions")
{
    u32 i, j = 0;
    for (i = 0; i < ARRAY_COUNT(sDreamwakeStarters); i++)
        PARAMETRIZE_LABEL("%S", GetSpeciesName(sDreamwakeStarters[i].species)) { j = i; }

    const struct SpeciesInfo *info = &gSpeciesInfo[sDreamwakeStarters[j].species];
    EXPECT_EQ(info->types[0], sDreamwakeStarters[j].type1);
    EXPECT_EQ(info->types[1], sDreamwakeStarters[j].type2);
    EXPECT_EQ(info->baseHP + info->baseAttack + info->baseDefense
            + info->baseSpAttack + info->baseSpDefense + info->baseSpeed, sDreamwakeStarters[j].bst);
    enum NationalDexOrder natDexNum = SpeciesToNationalPokedexNum(sDreamwakeStarters[j].species);
    EXPECT_NE(natDexNum, NATIONAL_DEX_NONE);
    EXPECT_NE(NationalToHoennOrder(natDexNum), HOENN_DEX_NONE);
    EXPECT_NE(info->levelUpLearnset[0].move, MOVE_NONE);

    const struct Evolution *evos = GetSpeciesEvolutions(sDreamwakeStarters[j].species);
    if (sDreamwakeStarters[j].evolvesInto == SPECIES_NONE)
    {
        EXPECT(evos == NULL || evos[0].method == EVOLUTIONS_END);
    }
    else
    {
        EXPECT_EQ(evos[0].method, EVO_LEVEL);
        EXPECT_EQ(evos[0].param, sDreamwakeStarters[j].evoLevel);
        EXPECT_EQ(evos[0].targetSpecies, sDreamwakeStarters[j].evolvesInto);
    }
}
