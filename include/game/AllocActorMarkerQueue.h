#ifndef GAME_ALLOCACTORMARKERQUEUE_H
#define GAME_ALLOCACTORMARKERQUEUE_H

#include <dolphin/types.h>
#include "game/DrawItemListSetup.h"
#include "game/AppendTextureCacheEntryIndex.h"
#include "game/InitDrawItemRecord.h"
#include "game/RenderPipeline.h"
#include "game/TexBindingCacheAlloc.h"
#include "game/ActorMarkerQueue.h"
#include "game/ClearActorMarkerQueue.h"

ActorMarkerQueue *AllocActorMarkerQueue(s32 capacity);

#endif
