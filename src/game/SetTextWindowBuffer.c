#include <dolphin/types.h>
#include "game/Message.h"
#include "game/RenderPipeline.h"
#include "game/SetTextWindowBuffer.h"

/**
 * @note Address: 0x800CEBF4
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Sets `window`'s font to font atlas `fontId`.
 */
void SetTextWindowBuffer(TextWindowState *window, s32 fontId) {
    window->atlas = SetFontAtlas(fontId);
}
