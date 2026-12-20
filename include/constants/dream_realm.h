#ifndef GUARD_CONSTANTS_DREAM_REALM_H
#define GUARD_CONSTANTS_DREAM_REALM_H

// Pokémon Dreamwake: the Dream Realm.
// A rift is a spot in the real world where the Lucid Lens opens a dream at night.
// VAR_DREAM_RIFT remembers which rift you came through, so waking up puts you back there.
#define DREAM_RIFT_NONE             0
#define DREAM_RIFT_PETALBURG_WOODS  1 // Whispering Woods (after badge 1)
#define DREAM_RIFT_DESERT_RUINS     2 // The First Sundial (badge 4)
#define DREAM_RIFT_SLEEP_INSTITUTE  3 // The Lantern Ward (badge 5)
#define DREAM_RIFT_DOZECUB_SHRINE   4 // The Saint's Dream (badge 6)
#define DREAM_RIFT_MT_PYRE_SUMMIT   5 // Fields of Rest (after the orbs are stolen)
#define DREAM_RIFT_LETHE_CLINIC     6 // The Matron's Daughter (postgame, after Circadra)
#define DREAM_RIFT_COUNT            7

// Total Long Sleep dreamers that count toward Dr. Sorrel's finale:
// Fern, Wren (+ ward patients), Mira (woken or resting), Sundial Keeper, Wally,
// Fallarbor, Pacifidlog, Lilycove, and Willa (last).
#define DREAM_SLEEPERS_TOTAL        9
#define DREAM_SLEEPERS_BEFORE_WILLA (DREAM_SLEEPERS_TOTAL - 1)

// Dream form evolutionary lines eligible for Dr. Sorrel's finale egg reward (D3 default).
#define DREAM_FORM_LINE_SLAKOTH     0
#define DREAM_FORM_LINE_WHISMUR     1
#define DREAM_FORM_LINE_BALTOY      2
#define DREAM_FORM_LINE_CHINGLING   3
#define DREAM_FORM_LINE_MUNCHLAX    4
#define DREAM_FORM_LINE_COUNT       5

#endif // GUARD_CONSTANTS_DREAM_REALM_H
