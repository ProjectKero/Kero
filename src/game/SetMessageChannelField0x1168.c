#include <dolphin/types.h>
#include "game/SetMessageChannelField0x1168.h"
#include "game/RenderPipelineState.h"


/**
 * @note Address: 0x8013249C
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Byte-identical shape to MaybeSetMessageChannelField0x116C
 * (game/SetMessageChannelField0x116C.c), offset +0x1168 instead. Sole bl
 * caller at 0x800AD9E0, not yet identified. The real field is now
 * named/modeled: RenderState.messageTexCacheBase
 * (include/game/RenderPipelineState.h) - a void* base pointer for the
 * 0x24-byte-stride message-texture-cache array (see
 * game/GetTextureCacheSlot.c), read by
 * game/MessageTextureCache.c/BindTextRenderState.c/FlushMessageTextureCacheEntry.c.
 * Kept as a raw offset cast here (not a RenderState* cast) - retyping it
 * gains no new understanding, only regression risk (see
 * game/LayoutTextLine.c's own comment for a real precedent of a struct retype
 * regressing a close match).
 */
void MaybeSetMessageChannelField0x1168(s32 value) {
    *(s32 *) (((u8 *) &g_renderState) + 0x1168) = value;
}
