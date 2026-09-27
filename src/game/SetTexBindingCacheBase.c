#include <dolphin/types.h>
#include "game/SetTexBindingCacheBase.h"
#include "game/RenderPipelineState.h"

/**
 * @note Address: 0x8013249C
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Sets g_renderState.texBindingCache, the base of the message-texture cache
 * (0x24-byte entries, see GetTextureCacheSlot).
 */
void SetTexBindingCacheBase(void *base) {
    g_renderState.texBindingCache = base;
}
