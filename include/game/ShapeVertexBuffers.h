#ifndef GAME_SHAPEVERTEXBUFFERS_H
#define GAME_SHAPEVERTEXBUFFERS_H

#include <dolphin/types.h>
#include "game/ParseResourceBlobAndComputeBounds.h"
#include "game/Actor.h"
#include "game/ShapeRecord.h"
#include "game/ActorPool.h"
#include "game/PoolNodeList.h"

void *AllocShapeVertexBuffer(ParsedBlobHeader *model);

void FreeActorVertexBuffer(Actor *actor);

void RebaseShapeTextureIds(ShapeRecord *shape, u16 firstTexBindingIndex);

void SetActorPoolShapeTable(ActorPool *pool, struct ShapeTable *shapeTable);

ShapeRecord *SetAnimChannelNodeFlag(Actor *actor, s32 index, BOOL visible);

#endif
