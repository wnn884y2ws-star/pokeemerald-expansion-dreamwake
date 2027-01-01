#include "global.h"
#include "test/battle.h"
#include "constants/pokemon.h"

// Checks for Pokémon Dreamwake v2's 5-stage type-shifting pseudo/legendary:
// Blankit (Lv 20) -> Wondrift (Lv 40) -> Strivex (Lv 60) -> Aetheron (Lv 80) -> Eudaimos.

static const struct {
    enum Species species;
    enum Type type1;
    enum Type type2;
    u16 bst;
    enum Species evolvesInto;
    u8 evoLevel;
    enum Ability ability0;
} sDreamwakeFiveStage[] = {
    { SPECIES_BLANKIT,  TYPE_NORMAL,  TYPE_NORMAL,   280, SPECIES_WONDRIFT, 20, ABILITY_ADAPTABILITY },
    { SPECIES_WONDRIFT, TYPE_NORMAL,  TYPE_PSYCHIC,  370, SPECIES_STRIVEX,  40, ABILITY_SYNCHRONIZE },
    { SPECIES_STRIVEX,  TYPE_PSYCHIC, TYPE_FIGHTING, 470, SPECIES_AETHERON, 60, ABILITY_INNER_FOCUS },
    { SPECIES_AETHERON, TYPE_GHOST,   TYPE_DRAGON,   570, SPECIES_EUDAIMOS, 80, ABILITY_LEVITATE },
    { SPECIES_EUDAIMOS, TYPE_DRAGON,  TYPE_FAIRY,    660, SPECIES_NONE,      0, ABILITY_EQUINOX_SOUL },
};

TEST("Dreamwake 5-stage line has its designed types, BSTs, dex entries, and evolutions")
{
    u32 i, j = 0;
    for (i = 0; i < ARRAY_COUNT(sDreamwakeFiveStage); i++)
        PARAMETRIZE_LABEL("%S", GetSpeciesName(sDreamwakeFiveStage[i].species)) { j = i; }

    const struct SpeciesInfo *info = &gSpeciesInfo[sDreamwakeFiveStage[j].species];
    EXPECT_EQ(info->types[0], sDreamwakeFiveStage[j].type1);
    EXPECT_EQ(info->types[1], sDreamwakeFiveStage[j].type2);
    EXPECT_EQ(info->baseHP + info->baseAttack + info->baseDefense
            + info->baseSpAttack + info->baseSpDefense + info->baseSpeed,
              sDreamwakeFiveStage[j].bst);
    EXPECT_EQ(info->abilities[0], sDreamwakeFiveStage[j].ability0);

    enum NationalDexOrder natDexNum = SpeciesToNationalPokedexNum(sDreamwakeFiveStage[j].species);
    EXPECT_NE(natDexNum, NATIONAL_DEX_NONE);
    EXPECT_NE(NationalToHoennOrder(natDexNum), HOENN_DEX_NONE);
    EXPECT_NE(info->levelUpLearnset[0].move, MOVE_NONE);
    EXPECT_NE(info->teachableLearnset[0], MOVE_UNAVAILABLE);

    const struct Evolution *evos = GetSpeciesEvolutions(sDreamwakeFiveStage[j].species);
    if (sDreamwakeFiveStage[j].evolvesInto == SPECIES_NONE)
    {
        EXPECT(evos == NULL || evos[0].method == EVOLUTIONS_END);
        // Eudaimos learns Genesis Chorus on evolution (level 0 entry).
        EXPECT_EQ(info->levelUpLearnset[0].level, 0);
        EXPECT_EQ(info->levelUpLearnset[0].move, MOVE_GENESIS_CHORUS);
    }
    else
    {
        EXPECT_EQ(evos[0].method, EVO_LEVEL);
        EXPECT_EQ(evos[0].param, sDreamwakeFiveStage[j].evoLevel);
        EXPECT_EQ(evos[0].targetSpecies, sDreamwakeFiveStage[j].evolvesInto);
    }
}

TEST("Genesis Chorus has Fairy Special 95 BP 100 Acc 10 PP spread stats")
{
    EXPECT_EQ(GetMoveType(MOVE_GENESIS_CHORUS), TYPE_FAIRY);
    EXPECT_EQ(GetMoveCategory(MOVE_GENESIS_CHORUS), DAMAGE_CATEGORY_SPECIAL);
    EXPECT_EQ(GetMovePower(MOVE_GENESIS_CHORUS), 95);
    EXPECT_EQ(GetMoveAccuracy(MOVE_GENESIS_CHORUS), 100);
    EXPECT_EQ(GetMovePP(MOVE_GENESIS_CHORUS), 10);
    EXPECT_EQ(GetMoveTarget(MOVE_GENESIS_CHORUS), TARGET_BOTH);
}

SINGLE_BATTLE_TEST("Eviolite boosts defenses for stages 1-4 of the 5-stage line", s16 damage)
{
    enum Species species;
    enum Item item;

    PARAMETRIZE { species = SPECIES_BLANKIT;  item = ITEM_EVIOLITE; }
    PARAMETRIZE { species = SPECIES_BLANKIT;  item = ITEM_NONE; }
    PARAMETRIZE { species = SPECIES_WONDRIFT; item = ITEM_EVIOLITE; }
    PARAMETRIZE { species = SPECIES_WONDRIFT; item = ITEM_NONE; }
    PARAMETRIZE { species = SPECIES_STRIVEX;  item = ITEM_EVIOLITE; }
    PARAMETRIZE { species = SPECIES_STRIVEX;  item = ITEM_NONE; }
    PARAMETRIZE { species = SPECIES_AETHERON; item = ITEM_EVIOLITE; }
    PARAMETRIZE { species = SPECIES_AETHERON; item = ITEM_NONE; }

    GIVEN {
        PLAYER(species) { Level(50); Item(item); }
        OPPONENT(SPECIES_WOBBUFFET) { Level(50); Moves(MOVE_WATER_GUN); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_WATER_GUN); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_WATER_GUN, opponent);
        HP_BAR(player, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, Q_4_12(1.5), results[1].damage);
        EXPECT_MUL_EQ(results[2].damage, Q_4_12(1.5), results[3].damage);
        EXPECT_MUL_EQ(results[4].damage, Q_4_12(1.5), results[5].damage);
        EXPECT_MUL_EQ(results[6].damage, Q_4_12(1.5), results[7].damage);
    }
}

SINGLE_BATTLE_TEST("Eviolite does not boost defenses for final stage Eudaimos", s16 damage)
{
    enum Item item;

    PARAMETRIZE { item = ITEM_EVIOLITE; }
    PARAMETRIZE { item = ITEM_NONE; }

    GIVEN {
        PLAYER(SPECIES_EUDAIMOS) { Level(80); Item(item); }
        OPPONENT(SPECIES_WOBBUFFET) { Level(80); Moves(MOVE_WATER_GUN); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_WATER_GUN); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_WATER_GUN, opponent);
        HP_BAR(player, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_EQ(results[0].damage, results[1].damage);
    }
}

SINGLE_BATTLE_TEST("Equinox Soul prevents Sleep")
{
    GIVEN {
        PLAYER(SPECIES_EUDAIMOS) { Ability(ABILITY_EQUINOX_SOUL); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_SPORE, MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_SPORE); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_EQUINOX_SOUL);
        NONE_OF {
            ANIMATION(ANIM_TYPE_MOVE, MOVE_SPORE, opponent);
            STATUS_ICON(player, sleep: TRUE);
        }
    } THEN {
        EXPECT_EQ(player->status1, STATUS1_NONE);
    }
}

SINGLE_BATTLE_TEST("Equinox Soul prevents Confusion")
{
    GIVEN {
        PLAYER(SPECIES_EUDAIMOS) { Ability(ABILITY_EQUINOX_SOUL); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_CONFUSE_RAY, MOVE_CELEBRATE); }
    } WHEN {
        TURN { MOVE(opponent, MOVE_CONFUSE_RAY); }
    } SCENE {
        ABILITY_POPUP(player, ABILITY_EQUINOX_SOUL);
        NONE_OF {
            ANIMATION(ANIM_TYPE_MOVE, MOVE_CONFUSE_RAY, opponent);
            ANIMATION(ANIM_TYPE_STATUS, B_ANIM_STATUS_CONFUSION, player);
        }
    } THEN {
        EXPECT_EQ((u32)player->volatiles.confusionTimer, 0);
    }
}

SINGLE_BATTLE_TEST("Equinox Soul boosts Dragon and Fairy moves by 20% while any Terrain is active", s16 damage)
{
    enum Move move;
    bool32 useTerrain;

    PARAMETRIZE { move = MOVE_DRAGON_PULSE;   useTerrain = FALSE; }
    PARAMETRIZE { move = MOVE_DRAGON_PULSE;   useTerrain = TRUE; }
    PARAMETRIZE { move = MOVE_GENESIS_CHORUS; useTerrain = FALSE; }
    PARAMETRIZE { move = MOVE_GENESIS_CHORUS; useTerrain = TRUE; }
    PARAMETRIZE { move = MOVE_FLAMETHROWER;   useTerrain = FALSE; }
    PARAMETRIZE { move = MOVE_FLAMETHROWER;   useTerrain = TRUE; }

    GIVEN {
        PLAYER(SPECIES_EUDAIMOS) { Ability(ABILITY_EQUINOX_SOUL); Moves(MOVE_ELECTRIC_TERRAIN, MOVE_DRAGON_PULSE, MOVE_GENESIS_CHORUS, MOVE_FLAMETHROWER); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        if (useTerrain)
            TURN { MOVE(player, MOVE_ELECTRIC_TERRAIN); MOVE(opponent, MOVE_CELEBRATE); }
        TURN { MOVE(player, move); MOVE(opponent, MOVE_CELEBRATE); }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, move, player);
        HP_BAR(opponent, captureDamage: &results[i].damage);
    } FINALLY {
        EXPECT_MUL_EQ(results[0].damage, UQ_4_12(1.2), results[1].damage);
        EXPECT_MUL_EQ(results[2].damage, UQ_4_12(1.2), results[3].damage);
        EXPECT_EQ(results[4].damage, results[5].damage);
    }
}

DOUBLE_BATTLE_TEST("Genesis Chorus hits both opposing foes in Doubles")
{
    GIVEN {
        PLAYER(SPECIES_EUDAIMOS) { Ability(ABILITY_EQUINOX_SOUL); Moves(MOVE_GENESIS_CHORUS, MOVE_CELEBRATE); }
        PLAYER(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WOBBUFFET) { Moves(MOVE_CELEBRATE); }
        OPPONENT(SPECIES_WYNAUT) { Moves(MOVE_CELEBRATE); }
    } WHEN {
        TURN {
            MOVE(playerLeft, MOVE_GENESIS_CHORUS);
            MOVE(playerRight, MOVE_CELEBRATE);
            MOVE(opponentLeft, MOVE_CELEBRATE);
            MOVE(opponentRight, MOVE_CELEBRATE);
        }
    } SCENE {
        ANIMATION(ANIM_TYPE_MOVE, MOVE_GENESIS_CHORUS, playerLeft);
        HP_BAR(opponentLeft);
        HP_BAR(opponentRight);
    } THEN {
        EXPECT_LT(opponentLeft->hp, opponentLeft->maxHP);
        EXPECT_LT(opponentRight->hp, opponentRight->maxHP);
        EXPECT_EQ(playerRight->hp, playerRight->maxHP);
    }
}
