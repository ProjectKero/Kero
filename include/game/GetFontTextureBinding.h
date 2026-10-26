#ifndef _GAME_STOREFONTATLASFIELDGLOBAL
#define _GAME_STOREFONTATLASFIELDGLOBAL

#include <dolphin/types.h>
#include "game/DrawItemList.h"
#include "game/AppendTextureCacheEntryIndex.h"
#include "game/InitDrawItemRecord.h"
#include "game/RenderPipeline.h"
#include "game/TexBindingCacheAlloc.h"

/* Returns &g_fontBindingDesc; ShopState uses the return value. */
DrawItemListDesc *GetFontTextureBinding(void);

#endif
