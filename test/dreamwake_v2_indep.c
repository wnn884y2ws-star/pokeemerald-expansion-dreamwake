#include "global.h"
#include "test/test.h"
#include "constants/moves.h"
#include "constants/pokemon.h"

// Checks for Pokémon Dreamwake v2's 9 new Independent Fakemon:
// Venenid -> Ferrachnid (Poison / Steel)
// Wyrmlarva -> Wyrmsilk -> Dracocoon (Bug / Dragon)
// Sandwisp -> Duneshade (Ground / Psychic)
// Glacifang -> Cryolyx (Ice / Dark)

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
} sV2IndepFakemon[] = {
    {
        SPECIES_VENENID,
        TYPE_POISON, TYPE_STEEL, 320,
        SPECIES_FERRACHNID, 28,
        ABILITY_LEVITATE, ABILITY_CORROSION, ABILITY_CLEAR_BODY,
    },
    {
        SPECIES_FERRACHNID,
        TYPE_POISON, TYPE_STEEL, 505,
        SPECIES_NONE, 0,
        ABILITY_LEVITATE, ABILITY_CORROSION, ABILITY_CLEAR_BODY,
    },
    {
        SPECIES_WYRMLARVA,
        TYPE_BUG, TYPE_DRAGON, 260,
        SPECIES_WYRMSILK, 20,
        ABILITY_SHED_SKIN, ABILITY_SHIELD_DUST, ABILITY_SWARM,
    },
    {
        SPECIES_WYRMSILK,
        TYPE_BUG, TYPE_DRAGON, 370,
        SPECIES_DRACOCOON, 42,
        ABILITY_SHED_SKIN, ABILITY_SHED_SKIN, ABILITY_MARVEL_SCALE,
    },
    {
        SPECIES_DRACOCOON,
        TYPE_BUG, TYPE_DRAGON, 535,
        SPECIES_NONE, 0,
        ABILITY_TINTED_LENS, ABILITY_MULTISCALE, ABILITY_SWARM,
    },
    {
        SPECIES_SANDWISP,
        TYPE_GROUND, TYPE_PSYCHIC, 325,
        SPECIES_DUNESHADE, 32,
        ABILITY_SAND_VEIL, ABILITY_CIRCADIAN_RHYTHM, ABILITY_SAND_FORCE,
    },
    {
        SPECIES_DUNESHADE,
        TYPE_GROUND, TYPE_PSYCHIC, 515,
        SPECIES_NONE, 0,
        ABILITY_SAND_VEIL, ABILITY_CIRCADIAN_RHYTHM, ABILITY_SAND_FORCE,
    },
    {
        SPECIES_GLACIFANG,
        TYPE_ICE, TYPE_DARK, 330,
        SPECIES_CRYOLYX, 30,
        ABILITY_TOUGH_CLAWS, ABILITY_SLUSH_RUSH, ABILITY_PRESSURE,
    },
    {
        SPECIES_CRYOLYX,
        TYPE_ICE, TYPE_DARK, 515,
        SPECIES_NONE, 0,
        ABILITY_TOUGH_CLAWS, ABILITY_SLUSH_RUSH, ABILITY_PRESSURE,
    },
};

static bool32 LearnsMoveByLevelUp(enum Species species, enum Move move)
{
    const struct LevelUpMove *learnset = GetSpeciesLevelUpLearnset(species);
    for (u32 i = 0; learnset[i].move != LEVEL_UP_MOVE_END; i++)
    {
        if (learnset[i].move == move)
            return TRUE;
    }
    return FALSE;
}

TEST("v2 Independent Fakemon have their designed types, stats, abilities, and evolutions")
{
    u32 i, j = 0;
    for (i = 0; i < ARRAY_COUNT(sV2IndepFakemon); i++)
        PARAMETRIZE_LABEL("%S", GetSpeciesName(sV2IndepFakemon[i].species)) { j = i; }

    const struct SpeciesInfo *info = &gSpeciesInfo[sV2IndepFakemon[j].species];
    EXPECT_EQ(info->types[0], sV2IndepFakemon[j].type1);
    EXPECT_EQ(info->types[1], sV2IndepFakemon[j].type2);
    EXPECT_EQ(info->baseHP + info->baseAttack + info->baseDefense
            + info->baseSpAttack + info->baseSpDefense + info->baseSpeed,
            sV2IndepFakemon[j].bst);
    EXPECT_EQ(info->abilities[0], sV2IndepFakemon[j].ability1);
    EXPECT_EQ(info->abilities[1], sV2IndepFakemon[j].ability2);
    EXPECT_EQ(info->abilities[2], sV2IndepFakemon[j].hiddenAbility);

    enum NationalDexOrder natDexNum = SpeciesToNationalPokedexNum(sV2IndepFakemon[j].species);
    EXPECT_NE(natDexNum, NATIONAL_DEX_NONE);
    EXPECT_NE(NationalToHoennOrder(natDexNum), HOENN_DEX_NONE);
    EXPECT_NE(info->levelUpLearnset[0].move, MOVE_NONE);
    EXPECT_NE(info->teachableLearnset[0], MOVE_UNAVAILABLE);
    EXPECT_NE(info->frontPic, NULL);
    EXPECT_NE(info->backPic, NULL);
    EXPECT_NE(info->iconSprite, NULL);

    const struct Evolution *evos = GetSpeciesEvolutions(sV2IndepFakemon[j].species);
    if (sV2IndepFakemon[j].evolvesInto == SPECIES_NONE)
    {
        EXPECT(evos == NULL || evos[0].method == EVOLUTIONS_END);
    }
    else
    {
        EXPECT_EQ(evos[0].method, EVO_LEVEL);
        EXPECT_EQ(evos[0].param, sV2IndepFakemon[j].evoLevel);
        EXPECT_EQ(evos[0].targetSpecies, sV2IndepFakemon[j].evolvesInto);
    }
}

TEST("v2 Independent Fakemon learn their signature level-up moves")
{
    // Venenid / Ferrachnid
    EXPECT(LearnsMoveByLevelUp(SPECIES_VENENID, MOVE_TOXIC_SPIKES));
    EXPECT(LearnsMoveByLevelUp(SPECIES_FERRACHNID, MOVE_TOXIC_SPIKES));
    EXPECT(LearnsMoveByLevelUp(SPECIES_FERRACHNID, MOVE_SLUDGE_BOMB));
    EXPECT(LearnsMoveByLevelUp(SPECIES_FERRACHNID, MOVE_FLASH_CANNON));
    EXPECT(LearnsMoveByLevelUp(SPECIES_FERRACHNID, MOVE_WIDE_GUARD));

    // Wyrmlarva / Wyrmsilk / Dracocoon
    EXPECT(LearnsMoveByLevelUp(SPECIES_WYRMLARVA, MOVE_BREAKING_SWIPE));
    EXPECT(LearnsMoveByLevelUp(SPECIES_WYRMSILK, MOVE_BREAKING_SWIPE));
    EXPECT(LearnsMoveByLevelUp(SPECIES_DRACOCOON, MOVE_BREAKING_SWIPE));
    EXPECT(LearnsMoveByLevelUp(SPECIES_DRACOCOON, MOVE_BUG_BUZZ));
    EXPECT(LearnsMoveByLevelUp(SPECIES_DRACOCOON, MOVE_DRAGON_PULSE));
    EXPECT(LearnsMoveByLevelUp(SPECIES_DRACOCOON, MOVE_QUIVER_DANCE));

    // Sandwisp / Duneshade
    EXPECT(LearnsMoveByLevelUp(SPECIES_SANDWISP, MOVE_DREAM_SWAP));
    EXPECT(LearnsMoveByLevelUp(SPECIES_DUNESHADE, MOVE_DREAM_SWAP));
    EXPECT(LearnsMoveByLevelUp(SPECIES_DUNESHADE, MOVE_TRICK_ROOM));
    EXPECT(LearnsMoveByLevelUp(SPECIES_DUNESHADE, MOVE_EARTH_POWER));
    EXPECT(LearnsMoveByLevelUp(SPECIES_DUNESHADE, MOVE_PSYCHIC));

    // Glacifang / Cryolyx
    EXPECT(LearnsMoveByLevelUp(SPECIES_GLACIFANG, MOVE_ICE_SHARD));
    EXPECT(LearnsMoveByLevelUp(SPECIES_CRYOLYX, MOVE_ICICLE_CRASH));
    EXPECT(LearnsMoveByLevelUp(SPECIES_CRYOLYX, MOVE_NIGHT_SLASH));
    EXPECT(LearnsMoveByLevelUp(SPECIES_CRYOLYX, MOVE_ICE_SHARD));
    EXPECT(LearnsMoveByLevelUp(SPECIES_CRYOLYX, MOVE_RUDE_AWAKENING));
}
