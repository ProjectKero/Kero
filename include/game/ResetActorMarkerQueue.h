#ifndef GAME_RESETACTORMARKERQUEUE_H
#define GAME_RESETACTORMARKERQUEUE_H

#include <dolphin/types.h>
#include "game/DrawItemListSetup.h"
#include "game/AppendTextureCacheEntryIndex.h"
#include "game/InitDrawItemRecord.h"
#include "game/RenderPipeline.h"
#include "game/TexBindingCacheAlloc.h"
#include "game/ActorMarkerQueue.h"
#include "game/AllocActorMarkerQueue.h"
#include "game/ClearActorMarkerQueue.h"
#include "game/QueueActorMarkerNode.h"

void ResetActorMarkerQueue(ActorMarkerQueue *queue);

#endif
