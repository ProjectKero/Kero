#ifndef GAME_ACTORTREEOPS_H
#define GAME_ACTORTREEOPS_H

#include <dolphin/types.h>
#include "game/Actor.h"
#include <dolphin/mtx.h>
#include "game/ParseResourceBlobAndComputeBounds.h"
#include "game/ActorPool.h"

void MergeAabbTreeRecursive(Actor *parent, Actor *node);

struct Actor;

struct ActorPool;

/* Fills `dst` with a level basis around `actor`: row 1 is the world up axis,
 * row 2 the actor's horizontal heading and row 0 their cross product. */
void BuildFacingBasisMtx44(Mtx44 dst, Actor *actor);

void FlagParentGroup(Actor *actor);
void FlagAncestorGroups(Actor *actor, u32 mask);
void ClearCollisionTreeFlags(Actor *node, u32 flags, BOOL withSiblings);
void SetCollisionTreeFlags(Actor *node, u32 flags, BOOL withSiblings);
void RotateCollisionTree(Actor *node, Mtx rot, BOOL withSiblings);
void TranslateCollisionTree(Actor *node, Vec *offset, BOOL withSiblings);
Actor *AllocActor(s32 type, Actor *owner, s32 shapeIndex);
BOOL SnapActorToGroundHeight(struct Actor *actor);
void PoolNodeReleaseHook(Actor *actor);

/* Makes `actor` a render slot (type 4) showing the model `link`. */
void InitActorFromTemplate(Actor *actor, ParsedBlobHeader *link);

Actor *AllocActorFromKey(char **msfPath, char *key);
void RecomputePoolBounds(struct ActorPool *base);

#endif
