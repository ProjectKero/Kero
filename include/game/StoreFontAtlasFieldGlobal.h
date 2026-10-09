#ifndef _GAME_STOREFONTATLASFIELDGLOBAL
#define _GAME_STOREFONTATLASFIELDGLOBAL

#include <dolphin/types.h>
#include "game/DrawItemListSetup.h"
#include "game/AppendTextureCacheEntryIndex.h"
#include "game/InitDrawItemRecord.h"
#include "game/RenderPipeline.h"
#include "game/TexBindingCacheAlloc.h"

/* Real canonical return type is void* (&g_fontBindingDesc), not void - see
 * game/StoreFontAtlasFieldGlobal.c's own doc comment; one real caller
 * (game/ShopState.c) uses the return value. TRUE 0 diff confirmed. */
DrawItemListDesc *StoreFontAtlasFieldGlobal(void);

#endif
