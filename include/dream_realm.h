#ifndef GUARD_DREAM_REALM_H
#define GUARD_DREAM_REALM_H

#include "constants/dream_realm.h"

bool32 IsInDreamRealm(void);
u32 GetDreamRiftAtPlayer(void);
bool32 DreamRealm_IsWildTile(u32 metatileBehavior);
void DreamRealm_GetRiftAtPlayer(void);
void DreamRealm_HasCaughtDreamLine(void);
void DreamRealm_CanFastTravelFromRift(void);
void DreamRealm_CanFastTravelInDream(void);
extern const struct BlendSettings gDreamRealmBlend;

#endif // GUARD_DREAM_REALM_H
