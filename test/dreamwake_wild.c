#include "global.h"
#include "test/test.h"
#include "constants/pokemon.h"

// Checks for Pokémon Dreamwake's ten new wild lines (Crowlark to Hibermouse).

static const struct {
    enum Species species;
    enum Type type1;
    enum Type type2;
    u16 bst;
    enum Species evolvesInto;
    u8 evoLevel;
    enum Ability ability1;
    enum Ability hiddenAbility;
} sDreamwakeWild[] = {
    { SPECIES_CROWLARK,   TYPE_NORMAL,   TYPE_FLYING,   260, SPECIES_REVEILLARK, 22, ABILITY_INSOMNIA,      ABILITY_SCRAPPY       },
    { SPECIES_REVEILLARK, TYPE_NORMAL,   TYPE_FLYING,   480, SPECIES_NONE,        0, ABILITY_INSOMNIA,      ABILITY_SCRAPPY       },
    { SPECIES_LULLARVA,   TYPE_BUG,      TYPE_BUG,      195, SPECIES_COCOONAP,    7, ABILITY_SHIELD_DUST,   ABILITY_RUN_AWAY      },
    { SPECIES_COCOONAP,   TYPE_BUG,      TYPE_BUG,      220, SPECIES_SOMNIMOTH,  10, ABILITY_SHED_SKIN,     ABILITY_SHED_SKIN     },
    { SPECIES_SOMNIMOTH,  TYPE_BUG,      TYPE_PSYCHIC,  415, SPECIES_NONE,        0, ABILITY_COMPOUND_EYES, ABILITY_TINTED_LENS   },
    { SPECIES_GLEAMITE,   TYPE_ROCK,     TYPE_FAIRY,    330, SPECIES_PRISMALITH, 30, ABILITY_STURDY,        ABILITY_MAGIC_BOUNCE  },
    { SPECIES_PRISMALITH, TYPE_ROCK,     TYPE_FAIRY,    500, SPECIES_NONE,        0, ABILITY_STURDY,        ABILITY_MAGIC_BOUNCE  },
    { SPECIES_PUGSEAL,    TYPE_FIGHTING, TYPE_WATER,    305, SPECIES_BRAWLRUS,   28, ABILITY_IRON_FIST,     ABILITY_HYDRATION     },
    { SPECIES_BRAWLRUS,   TYPE_FIGHTING, TYPE_WATER,    485, SPECIES_NONE,        0, ABILITY_IRON_FIST,     ABILITY_HYDRATION     },
    { SPECIES_SNITCHET,   TYPE_ELECTRIC, TYPE_DARK,     300, SPECIES_BLACKOON,   26, ABILITY_PICKUP,        ABILITY_PICKPOCKET    },
    { SPECIES_BLACKOON,   TYPE_ELECTRIC, TYPE_DARK,     490, SPECIES_NONE,        0, ABILITY_PICKUP,        ABILITY_PICKPOCKET    },
    { SPECIES_GLOWMOTE,   TYPE_BUG,      TYPE_ELECTRIC, 260, SPECIES_LUMIVOLT,   32, ABILITY_LEVITATE,      ABILITY_INSOMNIA      },
    { SPECIES_LUMIVOLT,   TYPE_BUG,      TYPE_ELECTRIC, 485, SPECIES_NONE,        0, ABILITY_LEVITATE,      ABILITY_INSOMNIA      },
    { SPECIES_CAPYSTEAM,  TYPE_FIRE,     TYPE_WATER,    310, SPECIES_ONSENBARA,  25, ABILITY_WATER_VEIL,    ABILITY_REGENERATOR   },
    { SPECIES_ONSENBARA,  TYPE_FIRE,     TYPE_WATER,    490, SPECIES_NONE,        0, ABILITY_WATER_VEIL,    ABILITY_REGENERATOR   },
    { SPECIES_PILLOWISP,  TYPE_GHOST,    TYPE_FAIRY,    280, SPECIES_DREAMVEIL,  38, ABILITY_LEVITATE,      ABILITY_CURSED_BODY   },
    { SPECIES_DREAMVEIL,  TYPE_GHOST,    TYPE_FAIRY,    495, SPECIES_NONE,        0, ABILITY_LEVITATE,      ABILITY_CURSED_BODY   },
    { SPECIES_GNOMON,     TYPE_ROCK,     TYPE_PSYCHIC,  325, SPECIES_SUNDIALITH, 40, ABILITY_STURDY,        ABILITY_SAND_STREAM   },
    { SPECIES_SUNDIALITH, TYPE_ROCK,     TYPE_PSYCHIC,  510, SPECIES_NONE,        0, ABILITY_STURDY,        ABILITY_SAND_STREAM   },
    { SPECIES_SNOWSY,     TYPE_ICE,      TYPE_FAIRY,    275, SPECIES_HIBERMOUSE, 42, ABILITY_ICE_BODY,      ABILITY_COMATOSE      },
    { SPECIES_HIBERMOUSE, TYPE_ICE,      TYPE_FAIRY,    475, SPECIES_NONE,        0, ABILITY_ICE_BODY,      ABILITY_COMATOSE      },
};

TEST("Dreamwake wild lines have their designed types, stats, abilities and evolutions")
{
    u32 i, j = 0;
    for (i = 0; i < ARRAY_COUNT(sDreamwakeWild); i++)
        PARAMETRIZE_LABEL("%S", GetSpeciesName(sDreamwakeWild[i].species)) { j = i; }

    const struct SpeciesInfo *info = &gSpeciesInfo[sDreamwakeWild[j].species];
    EXPECT_EQ(info->types[0], sDreamwakeWild[j].type1);
    EXPECT_EQ(info->types[1], sDreamwakeWild[j].type2);
    EXPECT_EQ(info->baseHP + info->baseAttack + info->baseDefense
            + info->baseSpAttack + info->baseSpDefense + info->baseSpeed, sDreamwakeWild[j].bst);
    EXPECT_EQ(info->abilities[0], sDreamwakeWild[j].ability1);
    EXPECT_EQ(info->abilities[2], sDreamwakeWild[j].hiddenAbility);
    enum NationalDexOrder natDexNum = SpeciesToNationalPokedexNum(sDreamwakeWild[j].species);
    EXPECT_NE(natDexNum, NATIONAL_DEX_NONE);
    EXPECT_NE(NationalToHoennOrder(natDexNum), HOENN_DEX_NONE);
    EXPECT_NE(info->levelUpLearnset[0].move, MOVE_NONE);
    EXPECT_NE(info->teachableLearnset[0], MOVE_UNAVAILABLE);

    const struct Evolution *evos = GetSpeciesEvolutions(sDreamwakeWild[j].species);
    if (sDreamwakeWild[j].evolvesInto == SPECIES_NONE)
    {
        EXPECT(evos == NULL || evos[0].method == EVOLUTIONS_END);
    }
    else
    {
        EXPECT_EQ(evos[0].method, EVO_LEVEL);
        EXPECT_EQ(evos[0].param, sDreamwakeWild[j].evoLevel);
        EXPECT_EQ(evos[0].targetSpecies, sDreamwakeWild[j].evolvesInto);
    }
}
