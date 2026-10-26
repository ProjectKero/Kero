#include "game/Font.h"
#include "game/DrawItemList.h"
#include "game/GetFontTextureBinding.h"

/**
 * @note Address: 0x8006E8FC
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Points the font binding's item at font atlas 0's texture and returns
 * the binding.
 */
DrawItemListDesc *GetFontTextureBinding(void) {
    FontAtlasContext *atlas = GetFontAtlas(0);

    g_fontBindingDesc.item.texIndex = atlas->fontTexIndex;
    return &g_fontBindingDesc;
}
