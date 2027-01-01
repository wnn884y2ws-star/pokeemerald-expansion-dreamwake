#include "global.h"
#include "item.h"
#include "test/battle.h"

// Checks for Pokémon Dreamwake's Mega Evolution progression: the Lilycove stone
// dealer's stock and the four stones offered with the Mega Ring after Badge 5.

extern const u16 Dreamwake_Mega_StoneStock[];

TEST("Mega Dreamwake: every Mega Stone on sale has a price")
{
    u32 i, stones = 0;

    for (i = 0; Dreamwake_Mega_StoneStock[i] != ITEM_NONE; i++)
    {
        enum Item item = Dreamwake_Mega_StoneStock[i];

        EXPECT_GT(GetItemPrice(item), 0);
        if (GetItemHoldEffect(item) == HOLD_EFFECT_MEGA_STONE)
            stones++;
        else
            EXPECT(item == ITEM_LINKING_CORD || item == ITEM_METAL_COAT);
    }
    EXPECT_EQ(stones, i - 2);
}

SINGLE_BATTLE_TEST("Mega Dreamwake: the intro Mega Stones work")
{
    u32 species, item, mega;

    PARAMETRIZE { species = SPECIES_GARDEVOIR; item = ITEM_GARDEVOIRITE; mega = SPECIES_GARDEVOIR_MEGA; }
    PARAMETRIZE { species = SPECIES_MANECTRIC; item = ITEM_MANECTITE; mega = SPECIES_MANECTRIC_MEGA; }
    PARAMETRIZE { species = SPECIES_SHARPEDO; item = ITEM_SHARPEDONITE; mega = SPECIES_SHARPEDO_MEGA; }
    PARAMETRIZE { species = SPECIES_CAMERUPT; item = ITEM_CAMERUPTITE; mega = SPECIES_CAMERUPT_MEGA; }

    GIVEN {
        PLAYER(species) { Item(item); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_CELEBRATE, gimmick: GIMMICK_MEGA); }
    } THEN {
        EXPECT_EQ(player->species, mega);
    }
}
