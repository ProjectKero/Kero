#include <dolphin/types.h>
#include "game/SetTexCacheBase.h"
#include "game/RenderPipelineState.h"

/**
 * @note Address: 0x8013248C
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Sets g_renderState.texCacheBase, the base of the texture cache
 * (0x40-byte entries, see GetTexCacheEntryPtr).
 */
void SetTexCacheBase(void *base) {
    g_renderState.texCacheBase = base;
}
