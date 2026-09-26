#ifndef _GAME_COLLISIONTREE
#define _GAME_COLLISIONTREE

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/CollisionNode.h"

void ClearCollisionTreeFlags(CollisionNode *node, u32 flags, BOOL withSiblings);
void SetCollisionTreeFlags(CollisionNode *node, u32 flags, BOOL withSiblings);
void RotateCollisionTree(CollisionNode *node, Mtx rot, BOOL withSiblings);
void TranslateCollisionTree(CollisionNode *node, Vec *offset, BOOL withSiblings);

#endif
