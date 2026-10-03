#ifndef _GAME_DRAWPLAYERMARKERBILLBOARD
#define _GAME_DRAWPLAYERMARKERBILLBOARD

#include <dolphin/types.h>

struct LevelData;
struct Actor;

void DrawPlayerMarkerBillboard(struct LevelData *level, struct Actor *actor, s32 playerIndex);

#endif
