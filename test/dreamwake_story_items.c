#include "global.h"
#include "event_data.h"
#include "test/battle.h"

// Checks for Pokémon Dreamwake's story items (Dream Pearl, Dawn Ember, Waking Bell),
// Circadra's Day and Night forms, and the Bandwisp line.

TEST("NORMAN's awakening flags are distinct saved flags")
{
    EXPECT_EQ(FLAG_NORMAN_AWAKENED, 0x1E3);
    EXPECT_EQ(FLAG_VISITED_AWAKENED_NORMAN, 0x291);
    EXPECT_NE(FLAG_NORMAN_AWAKENED, FLAG_VISITED_AWAKENED_NORMAN);

    FlagClear(FLAG_NORMAN_AWAKENED);
    FlagClear(FLAG_VISITED_AWAKENED_NORMAN);
    FlagSet(FLAG_NORMAN_AWAKENED);
    EXPECT(!FlagGet(FLAG_VISITED_AWAKENED_NORMAN));
    FlagClear(FLAG_NORMAN_AWAKENED);
    FlagSet(FLAG_VISITED_AWAKENED_NORMAN);
    EXPECT(!FlagGet(FLAG_NORMAN_AWAKENED));
    FlagClear(FLAG_VISITED_AWAKENED_NORMAN);
}

TEST("Dreamwake story items are set up as designed")
{
    EXPECT_EQ(GetItemHoldEffect(ITEM_DREAM_PEARL), HOLD_EFFECT_DREAMWAKE_RELIC);
    EXPECT_EQ(GetItemSecondaryId(ITEM_DREAM_PEARL), SPECIES_SOMNYX);
    EXPECT_EQ(GetItemHoldEffect(ITEM_DAWN_EMBER), HOLD_EFFECT_DREAMWAKE_RELIC);
    EXPECT_EQ(GetItemSecondaryId(ITEM_DAWN_EMBER), SPECIES_VIGILION);
    EXPECT_EQ(GetItemPocket(ITEM_GNOMON_SHARD), POCKET_KEY_ITEMS);
    EXPECT_EQ(GetItemPocket(ITEM_SUNDIAL_KEY), POCKET_KEY_ITEMS);
    EXPECT_EQ(GetItemPocket(ITEM_LUCID_LENS), POCKET_KEY_ITEMS);
    EXPECT_EQ(GetItemHoldEffect(ITEM_WAKING_BELL), HOLD_EFFECT_CURE_SLP);
    EXPECT_EQ(GetItemImportance(ITEM_WAKING_BELL), 0);
    EXPECT_NE(GetItemPocket(ITEM_WAKING_BELL), POCKET_BERRIES);
}

SINGLE_BATTLE_TEST("Dream Pearl boosts Somnyx's Water and Fairy moves by 20%", s16 damage)
{
    enum Item item;
    enum Move move;

    PARAMETRIZE { item = ITEM_NONE;        move = MOVE_WATER_GUN; }
    PARAMETRIZE { item = ITEM_DREAM_PEARL; move = MOVE_WATER_GUN; }
    PARAMETRIZE { item = ITEM_NONE;        move = MOVE_FAIRY_WIND; }
    PARAMETRIZE { item = ITEM_DREAM_PEARL; move = MOVE_FAIRY_WIND; }

    GIVEN {
        PLAYER(SPECIES_SOMNYX) { Item(item); Moves(move); Ability(ABILITY_DREAM_FOG); }
        OPPONENT(SPECIES_WOBBUFFET) { Ability(ABILITY_INSOMNIA); }
    } WHEN {
        TURN { MOVE(player, move); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(1.2), results[1].damage);
        EXPECT_MUL_EQ(results[2].damage, Q_4_12(1.2), results[3].damage);
    }
}

SINGLE_BATTLE_TEST("Dawn Ember does nothing for a Pokémon other than Vigilion", s16 damage)
{
    enum Item item;

    PARAMETRIZE { item = ITEM_NONE; }
    PARAMETRIZE { item = ITEM_DAWN_EMBER; }

    GIVEN {
        PLAYER(SPECIES_WOBBUFFET) { Item(item); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_EMBER); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_EMBER, player);
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Waking Bell wakes its holder up as soon as it falls asleep")
{
    GIVEN {
        PLAYER(SPECIES_WOBBUFFET);
        OPPONENT(SPECIES_WOBBUFFET) { Item(ITEM_WAKING_BELL); }
    } WHEN {
        TURN { MOVE(player, MOVE_SPORE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_SPORE, player);
        STATUS_ICON(opponent, sleep: TRUE);
        MESSAGE("The opposing Wobbuffet's Waking Bell woke it up!");
        STATUS_ICON(opponent, sleep: FALSE);
    } THEN {
        EXPECT_EQ(opponent->status1 & STATUS1_SLEEP, 0);
        EXPECT_EQ(opponent->item, ITEM_NONE);
    }
}

TEST("Circadra's Day and Night forms keep its types and total but swap Attack and Sp. Atk")
{
    const struct SpeciesInfo *day = &gSpeciesInfo[SPECIES_CIRCADRA_DAY];
    const struct SpeciesInfo *night = &gSpeciesInfo[SPECIES_CIRCADRA_NIGHT];
    EXPECT_EQ(day->types[0], TYPE_DRAGON);
    EXPECT_EQ(day->types[1], TYPE_NORMAL);
    EXPECT_EQ(night->types[0], TYPE_DRAGON);
    EXPECT_EQ(night->types[1], TYPE_NORMAL);
    EXPECT_EQ(day->baseAttack, 165);
    EXPECT_EQ(day->baseSpAttack, 120);
    EXPECT_EQ(night->baseAttack, 120);
    EXPECT_EQ(night->baseSpAttack, 165);
    EXPECT_EQ(night->baseHP + night->baseAttack + night->baseDefense
            + night->baseSpAttack + night->baseSpDefense + night->baseSpeed, 680);
    EXPECT_EQ(day->baseHP + day->baseAttack + day->baseDefense
            + day->baseSpAttack + day->baseSpDefense + day->baseSpeed, 680);
    EXPECT_EQ(GetFormSpeciesId(SPECIES_CIRCADRA_DAY, 1), SPECIES_CIRCADRA_NIGHT);
    EXPECT_EQ(GetFormSpeciesId(SPECIES_CIRCADRA_NIGHT, 0), SPECIES_CIRCADRA_DAY);
    EXPECT_EQ(SpeciesToNationalPokedexNum(SPECIES_CIRCADRA_NIGHT), NATIONAL_DEX_CIRCADRA);
}

TEST("Circadra's Equinox Form is a stronger, uncatchable form that never follows the clock")
{
    const struct SpeciesInfo *eqx = &gSpeciesInfo[SPECIES_CIRCADRA_EQUINOX];
    EXPECT_EQ(eqx->types[0], TYPE_DRAGON);
    EXPECT_EQ(eqx->types[1], TYPE_NORMAL);
    EXPECT_EQ(eqx->abilities[0], ABILITY_CYCLE_LOCK);
    EXPECT_EQ(eqx->baseHP + eqx->baseAttack + eqx->baseDefense
            + eqx->baseSpAttack + eqx->baseSpDefense + eqx->baseSpeed, 720);
    EXPECT_EQ(eqx->baseAttack, eqx->baseSpAttack);
    EXPECT(eqx->formChangeTable == NULL);
    EXPECT_EQ(GetFormSpeciesId(SPECIES_CIRCADRA_DAY, 2), SPECIES_CIRCADRA_EQUINOX);
    EXPECT_EQ(SpeciesToNationalPokedexNum(SPECIES_CIRCADRA_EQUINOX), NATIONAL_DEX_CIRCADRA);
}

SINGLE_BATTLE_TEST("Twilight Coil is physical for Day Form Circadra and special for Night Form", s16 damage)
{
    enum Species species;
    u32 status;

    PARAMETRIZE { species = SPECIES_CIRCADRA_DAY;   status = STATUS1_NONE; }
    PARAMETRIZE { species = SPECIES_CIRCADRA_DAY;   status = STATUS1_BURN; }
    PARAMETRIZE { species = SPECIES_CIRCADRA_NIGHT; status = STATUS1_NONE; }
    PARAMETRIZE { species = SPECIES_CIRCADRA_NIGHT; status = STATUS1_BURN; }

    GIVEN {
        PLAYER(species) { Status1(status); Moves(MOVE_TWILIGHT_COIL); }
        OPPONENT(SPECIES_WOBBUFFET);
    } WHEN {
        TURN { MOVE(player, MOVE_TWILIGHT_COIL); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_TWILIGHT_COIL, player);
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        // A burn halves physical damage only.
        EXPECT_MUL_EQ(results[1].damage, Q_4_12(2.0), results[0].damage);
        EXPECT_EQ(results[2].damage, results[3].damage);
    }
}

TEST("Bandwisp and Nocturse have their designed types, stats and evolution")
{
    const struct SpeciesInfo *bandwisp = &gSpeciesInfo[SPECIES_BANDWISP];
    const struct SpeciesInfo *nocturse = &gSpeciesInfo[SPECIES_NOCTURSE];
    EXPECT_EQ(bandwisp->types[0], TYPE_GHOST);
    EXPECT_EQ(bandwisp->types[1], TYPE_GHOST);
    EXPECT_EQ(nocturse->types[0], TYPE_GHOST);
    EXPECT_EQ(nocturse->types[1], TYPE_NORMAL);
    EXPECT_EQ(bandwisp->baseHP + bandwisp->baseAttack + bandwisp->baseDefense
            + bandwisp->baseSpAttack + bandwisp->baseSpDefense + bandwisp->baseSpeed, 300);
    EXPECT_EQ(nocturse->baseHP + nocturse->baseAttack + nocturse->baseDefense
            + nocturse->baseSpAttack + nocturse->baseSpDefense + nocturse->baseSpeed, 495);
    EXPECT_EQ(bandwisp->abilities[0], ABILITY_HEALER);
    EXPECT_EQ(bandwisp->abilities[2], ABILITY_REGENERATOR);
    EXPECT_EQ(bandwisp->evolutions[0].targetSpecies, SPECIES_NOCTURSE);
    EXPECT_NE(NationalToHoennOrder(SpeciesToNationalPokedexNum(SPECIES_BANDWISP)), HOENN_DEX_NONE);
    EXPECT_NE(NationalToHoennOrder(SpeciesToNationalPokedexNum(SPECIES_NOCTURSE)), HOENN_DEX_NONE);
    EXPECT_NE(bandwisp->teachableLearnset[0], MOVE_UNAVAILABLE);
    EXPECT_NE(nocturse->teachableLearnset[0], MOVE_UNAVAILABLE);
}

TEST("Dreamwake custom held items can be bought and do something")
{
    static const enum Item items[] = { ITEM_ESPRESSO_SHOT, ITEM_WEIGHTED_BLANKET, ITEM_POCKET_SUNDIAL, ITEM_ALARM_CHARM };
    u32 i;

    for (i = 0; i < ARRAY_COUNT(items); i++)
    {
        EXPECT_GT(GetItemPrice(items[i]), 0);
        EXPECT_NE(GetItemHoldEffect(items[i]), HOLD_EFFECT_NONE);
        EXPECT_EQ(GetItemPocket(items[i]), POCKET_ITEMS);
    }
}

TEST("Dreamwake custom TMs are priced TMs that teach their move")
{
    static const struct { enum Item item; enum Move move; } tms[] =
    {
        { ITEM_TM_CAFFEINATE,     MOVE_CAFFEINATE },
        { ITEM_TM_REM_CYCLE,      MOVE_REM_CYCLE },
        { ITEM_TM_LULLABY_PULSE,  MOVE_LULLABY_PULSE },
        { ITEM_TM_RUDE_AWAKENING, MOVE_RUDE_AWAKENING },
        { ITEM_TM_MIDNIGHT_TOLL,  MOVE_MIDNIGHT_TOLL },
        { ITEM_TM_SOLAR_SURGE,    MOVE_SOLAR_SURGE },
        { ITEM_TM_WAKE_UP_CALL,   MOVE_WAKE_UP_CALL },
    };
    u32 i;

    for (i = 0; i < ARRAY_COUNT(tms); i++)
    {
        EXPECT_GT(GetItemPrice(tms[i].item), 0);
        EXPECT_EQ(GetItemPocket(tms[i].item), POCKET_TM_HM);
        EXPECT_EQ(GetItemTMHMMoveId(tms[i].item), tms[i].move);
    }
}
