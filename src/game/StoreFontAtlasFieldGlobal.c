#include <dolphin/types.h>
#include "game/Message.h"
#include "game/RenderPipeline.h"
#include "game/DrawItemListSetup.h"
#include "game/AppendTextureCacheEntryIndex.h"
#include "game/InitDrawItemRecord.h"
#include "game/TexBindingCacheAlloc.h"
#include "game/StoreFontAtlasFieldGlobal.h"

/**
 * @note Address: 0x8006E8FC
 * @note Size: 0x34
 * @note Match: 100.00% (fuzzy)
 *
 * Points the font binding's item at font atlas 0's texture and returns
 * the binding.
 */
DrawItemListDesc *StoreFontAtlasFieldGlobal(void) {
    FontAtlasContext *atlas = GetFontAtlas(0);

    g_fontBindingDesc.item.unk8 = atlas->fontTexIndex;
    return &g_fontBindingDesc;
}
