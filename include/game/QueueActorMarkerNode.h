#ifndef GAME_QUEUEACTORMARKERNODE_H
#define GAME_QUEUEACTORMARKERNODE_H

#include <dolphin/types.h>
#include "game/DrawItemListSetup.h"
#include "game/AppendTextureCacheEntryIndex.h"
#include "game/InitDrawItemRecord.h"
#include "game/RenderPipeline.h"
#include "game/TexBindingCacheAlloc.h"
#include "game/ActorMarkerQueue.h"
#include "game/AllocActorMarkerQueue.h"
#include "game/ClearActorMarkerQueue.h"

void QueueActorMarkerNode(ActorMarkerQueue *queue, void *node);

#endif
