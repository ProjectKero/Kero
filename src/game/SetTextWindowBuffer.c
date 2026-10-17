#include <dolphin/types.h>

#include "game/Font.h"
#include "game/SetTextWindowBuffer.h"
#include "game/TextWindow.h"

/**
 * @note Address: 0x800CEBF4
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Sets `window`'s font to font atlas `fontId`.
 */
void SetTextWindowBuffer(TextWindowState *window, s32 fontId) {
    window->atlas = SetFontAtlas(fontId);
}
