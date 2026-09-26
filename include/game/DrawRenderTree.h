#ifndef _GAME_DRAWRENDERTREE
#define _GAME_DRAWRENDERTREE

#include <dolphin/types.h>
#include "game/Scene.h"

void DrawDeferredNodes(Scene *mgr, CollisionNode *node);
void DrawTransformedSubtree(Scene *mgr, CollisionNode *parent, AlignedMtx44 *parentMtx);
void DrawRenderTree(Scene *mgr, CollisionNode *node);
void DrawReflectedSceneFrame(Scene *scene, f32 *plane);

#endif
