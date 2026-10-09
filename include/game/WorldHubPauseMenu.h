#ifndef GAME_WORLDHUBPAUSEMENU_H
#define GAME_WORLDHUBPAUSEMENU_H

#include <dolphin/types.h>
#include "game/TextWindow.h"
#include "game/Movie.h"
#include "game/GameSystem.h"
#include "game/GameSystem_2.h"
#include "game/TextureCacheEntry.h"
#include "game/TexObjCache.h"
#include "game/DrawItemListSetup.h"
#include "game/AppendTextureCacheEntryIndex.h"
#include "game/InitDrawItemRecord.h"
#include "game/RenderPipeline.h"
#include "game/TexBindingCacheAlloc.h"
#include "game/WidgetRecord.h"
#include "game/WidgetRecords.h"
#include <dolphin/mtx.h>
#include "game/PadTriggerPopup.h"
#include "game/WorldHubCourse.h"
#include "game/CompareLevelTransitionParamRecords.h"
#include "game/Actor.h"
#include "game/DrawQuad.h"
#include "game/WorldHubState.h"
#include "game/WorldHub.h"

void UpdateWorldHubPauseMenu(WorldHubState *state, PadSlot *pad, f32 dt);

#endif
