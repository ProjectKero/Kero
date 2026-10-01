#ifndef _GAME_COLLISIONTREE
#define _GAME_COLLISIONTREE

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"

void ClearCollisionTreeFlags(Actor *node, u32 flags, BOOL withSiblings);
void SetCollisionTreeFlags(Actor *node, u32 flags, BOOL withSiblings);
void RotateCollisionTree(Actor *node, Mtx rot, BOOL withSiblings);
void TranslateCollisionTree(Actor *node, Vec *offset, BOOL withSiblings);

/* The `n`th (from 0) child of `parent` whose treeState is `treeState`, or NULL. */
Actor *FindNthChildByTreeState(Actor *parent, s32 treeState, s32 n);

#endif
