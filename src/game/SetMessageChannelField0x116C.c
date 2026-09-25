#include <dolphin/types.h>
#include "game/SetMessageChannelField0x116C.h"
#include "game/RenderPipelineState.h"


/**
 * @note Address: 0x8013248C
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Setter for g_renderState's own +0x116C s32 field - the shared message/UI
 * GX-state blob (see [[kero_message_channel_params]] memory). Sole bl caller
 * at 0x800AD9E8, not yet identified. The real field is now named/modeled:
 * RenderState.texCacheBase (include/game/RenderPipelineState.h) - a SEPARATE
 * void* base pointer (0x40-byte-stride array, see game/GetTexCacheEntryPtr.c)
 * from messageTexCacheBase (+0x1168, this file's sibling
 * MaybeSetMessageChannelField0x1168), read by game/DrawEngineFlush.c's
 * fn_80130614 and game/DrawItemListSetup.c's fn_8013148C. Kept as a raw
 * offset cast here (not a RenderState* cast) - retyping it gains no new
 * understanding, only regression risk (see game/LayoutTextLine.c's own
 * comment for a real precedent of a struct retype regressing a close match).
 */
void MaybeSetMessageChannelField0x116C(s32 value) {
    *(s32 *) (((u8 *) &g_renderState) + 0x116C) = value;
}
