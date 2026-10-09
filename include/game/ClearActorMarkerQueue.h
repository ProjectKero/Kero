#ifndef GAME_CLEARACTORMARKERQUEUE_H
#define GAME_CLEARACTORMARKERQUEUE_H

#include <dolphin/types.h>
#include "game/DrawItemListSetup.h"
#include "game/AppendTextureCacheEntryIndex.h"
#include "game/InitDrawItemRecord.h"
#include "game/RenderPipeline.h"
#include "game/TexBindingCacheAlloc.h"
#include "game/ActorMarkerQueue.h"

ActorMarkerQueue *ClearActorMarkerQueue(ActorMarkerQueue *queue);

#endif
