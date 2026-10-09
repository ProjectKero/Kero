#include <dolphin/types.h>
#include <string.h>
#include "game/CopyTexBindingCacheEntry.h"
#include "game/InitDrawItemRecord.h"
#include "game/RenderPipelineState.h"
#include "game/GameStates.h"
#include "game/RenderPipeline.h"


/**
 * @note Address: 0x8005A364
 * @note Size: 0x4C
 * @note Match: 100% (fuzzy)
 *
 * Copies one 0x24-byte message-texture-cache slot (via
 * GetTextureCacheSlot) out into caller-provided `dest`.
 */
void CopyTexBindingCacheEntry(void *dest, s32 index) {
    void *slot = GetTextureCacheSlot(g_renderState.texBindingCache, index);
    memcpy(dest, slot, 0x24);
}
