#ifndef GUARD_DREAMWAKE_FRONTIER_H
#define GUARD_DREAMWAKE_FRONTIER_H

// Pokémon Dreamwake: the Dreamwake Frontier's battle twists.
//  - Twilight Tower (Battle Tower): battles alternate day and night. Day battles
//    start in Electric Terrain, night battles in Psychic Terrain.
//  - Dream Palace (Battle Palace): every battle is under Dream Haze, like the
//    Dream Realm: Psychic Terrain, and sleep moves never miss.
enum FrontierTwist
{
    FRONTIER_TWIST_NONE,
    FRONTIER_TWIST_TWILIGHT_DAY,
    FRONTIER_TWIST_TWILIGHT_NIGHT,
    FRONTIER_TWIST_DREAM_PALACE,
};

enum FrontierTwist GetFrontierBattleTwist(void);
bool32 IsTwilightTowerNightBattle(void);
bool32 HasDreamHaze(void);

#endif // GUARD_DREAMWAKE_FRONTIER_H
