/* The font atlas binding descriptor (LayoutCatalogDisplay,
 * StoreFontAtlasFieldGlobal). */
#include <dolphin/types.h>
#include "game/DrawItemListSetup.h"
#include "game/AppendTextureCacheEntryIndex.h"
#include "game/InitDrawItemRecord.h"
#include "game/RenderPipeline.h"
#include "game/TexBindingCacheAlloc.h"

DrawItemListDesc g_fontBindingDesc = {
    {0xFFFFFFFF},
    {0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00},
    {0x00000000},
    {0x00, 0x00, 0x00, 0x00},
    0.0f,
    0xFFFFFFFF,
    0x0070,
    1,
    0,
    {4, 2, 3, 1, 4, 2, 3, 1, -1, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};
