#ifndef _GAME_DOLPHINRUNTIMESTATE
#define _GAME_DOLPHINRUNTIMESTATE

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ConfigState.h"

/* The actor of each render slot, indexed by slot - 1 (LoadPoolNodeTree and the level loaders fill it in). */
extern Actor *g_actorTable[];
extern Vec g_polygonScratch[64]; /* the vertices of the face a collision test is working on */
extern ConfigState g_configState;

/* Argument scratch table the actor-event handlers fill before calling fn_800BA7E8. */
extern s32 lbl_80262678[16];

/* 1-indexed value table read by LookupAndStoreFieldPair. */
extern Actor *g_gimmickModelActors[18];

#endif
