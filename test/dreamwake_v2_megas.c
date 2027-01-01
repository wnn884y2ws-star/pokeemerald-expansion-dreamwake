#include "global.h"
#include "item.h"
#include "pokemon.h"
#include "test/battle.h"

// Checks for the 10 custom Dreamwake Mega Evolutions: the data, the Lilycove
// dealer's stock, and Mega Evolving in battle.

extern const u16 Dreamwake_Mega_StoneStock[];

static const struct
{
    u16 species;
    u16 mega;
    u16 item;
    u16 ability;
} sDreamwakeMegas[] =
{
    {SPECIES_KYUURION,   SPECIES_KYUURION_MEGA,   ITEM_KYUURIONITE,    ABILITY_MAGIC_BOUNCE},
    {SPECIES_BUSHIDOAK,  SPECIES_BUSHIDOAK_MEGA,  ITEM_BUSHIDOAKITE,   ABILITY_SHARPNESS},
    {SPECIES_DREADNAUT,  SPECIES_DREADNAUT_MEGA,  ITEM_DREADNAUTITE,   ABILITY_FILTER},
    {SPECIES_BEHEMOSS,   SPECIES_BEHEMOSS_MEGA,   ITEM_BEHEMOSSITE,    ABILITY_TITANS_SLUMBER},
    {SPECIES_TURTFLARE,  SPECIES_TURTFLARE_MEGA,  ITEM_TURTFLARITE,    ABILITY_FIRST_RESPONDER},
    {SPECIES_BLANKOPAWS, SPECIES_BLANKOPAWS_MEGA, ITEM_BLANKOPAWSITE,  ABILITY_SNOW_WARNING},
    {SPECIES_CHERRIHOG,  SPECIES_CHERRIHOG_MEGA,  ITEM_CHERRIHOGITE,   ABILITY_GALE_WINGS},
    {SPECIES_VOLTEILLE,  SPECIES_VOLTEILLE_MEGA,  ITEM_VOLTEILLITE,    ABILITY_WAKE_STREAK},
    {SPECIES_KILNFORGE,  SPECIES_KILNFORGE_MEGA,  ITEM_KILNFORGITE,    ABILITY_SHEER_FORCE},
    {SPECIES_SUNDIALITH, SPECIES_SUNDIALITH_MEGA, ITEM_SUNDIALITHITE,  ABILITY_CIRCADIAN_RHYTHM},
};

static u32 BaseStatTotal(u32 species)
{
    return GetSpeciesBaseHP(species) + GetSpeciesBaseAttack(species) + GetSpeciesBaseDefense(species)
         + GetSpeciesBaseSpeed(species) + GetSpeciesBaseSpAttack(species) + GetSpeciesBaseSpDefense(species);
}

TEST("Mega Dreamwake v2: custom Megas gain 100 base stats and keep their HP")
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sDreamwakeMegas); i++)
    {
        EXPECT_EQ(GetSpeciesBaseHP(sDreamwakeMegas[i].mega), GetSpeciesBaseHP(sDreamwakeMegas[i].species));
        EXPECT_EQ(BaseStatTotal(sDreamwakeMegas[i].mega), BaseStatTotal(sDreamwakeMegas[i].species) + 100);
        EXPECT_EQ(GetFormSpeciesId(sDreamwakeMegas[i].mega, 0), sDreamwakeMegas[i].species);
    }
}

TEST("Mega Dreamwake v2: every custom Mega Stone is on sale at Lilycove")
{
    u32 i, j;

    for (i = 0; i < ARRAY_COUNT(sDreamwakeMegas); i++)
    {
        EXPECT_EQ(GetItemHoldEffect(sDreamwakeMegas[i].item), HOLD_EFFECT_MEGA_STONE);
        for (j = 0; Dreamwake_Mega_StoneStock[j] != ITEM_NONE; j++)
        {
            if (Dreamwake_Mega_StoneStock[j] == sDreamwakeMegas[i].item)
                break;
        }
        EXPECT_EQ(Dreamwake_Mega_StoneStock[j], sDreamwakeMegas[i].item);
    }
}

SINGLE_BATTLE_TEST("Mega Dreamwake v2: custom Megas evolve in battle with their new Ability")
{
    u32 m = 0, j;

    for (j = 0; j < ARRAY_COUNT(sDreamwakeMegas); j++)
    {
        PARAMETRIZE { m = j; }
    }

    GIVEN {
        PLAYER(sDreamwakeMegas[m].species) { Item(sDreamwakeMegas[m].item); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); }
    } THEN {
        EXPECT_EQ(player->species, sDreamwakeMegas[m].mega);
        EXPECT_EQ(player->ability, sDreamwakeMegas[m].ability);
    }
}
