#ifndef _GAME_DRAWRENDERTREE
#define _GAME_DRAWRENDERTREE

#include <dolphin/types.h>
#include "game/ActorManager.h"

void DrawDeferredNodes(ActorManager *mgr, CollisionNode *node);
void DrawTransformedSubtree(ActorManager *mgr, CollisionNode *parent, AlignedMtx44 *parentMtx);
void DrawRenderTree(ActorManager *mgr, CollisionNode *node);

#endif
