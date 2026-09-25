#include <dolphin/types.h>
#include "game/SetMessageTexCacheBase.h"
#include "game/RenderPipelineState.h"

/**
 * @note Address: 0x8013249C
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Sets g_renderState.messageTexCacheBase, the base of the message-texture cache
 * (0x24-byte entries, see GetTextureCacheSlot).
 */
void SetMessageTexCacheBase(void *base) {
    g_renderState.messageTexCacheBase = base;
}
