#include <dolphin/types.h>
#include "game/game.h"
#include "game/MaybeSetSlotOption.h"
#include "game/GetTextureCacheSlot.h"
#include "game/RenderPipelineState.h"
#include "game/DrawItemListSetup.h"

/* Same shared 0x1420-byte blob as SetChannelParams, see
 * game/MessageChannelParams.c's own comment. This function's own 2 fields
 * (+0x1CE/+0x1D0) are now modeled as RenderState.cachedTextureId/
 * drawItemList (include/game/RenderPipelineState.h) - CONFIRMED to be that
 * same struct's fields (not a separate, unrelated pair) via game/
 * RenderPipelineState.c's own ResetRenderState and game/
 * DrawEngineFlush.c's own fn_8013069C, both of which invalidate this
 * function's `cachedId` (0xFFFF) whenever the active draw-item-list
 * pointer changes. +0x1168 is likewise RenderState.messageTexCacheBase,
 * now accessed via a RenderState* cast - re-verified byte-for-byte
 * identical via raw_bytes_match after the retype. +0x1CE/+0x1D0 are kept
 * as raw offset casts: this function genuinely stores/compares +0x1D0 as
 * a pointer (drawItemList is deliberately typed s32 in the struct, same
 * reasoning as game/DrawEngineFlush.c's fn_8013069C), and +0x1CE is
 * accessed through a locally cached `u16*` rather than a single
 * expression. Other confirmed-but-still-raw offsets in sibling files, for a
 * future consolidation pass: +0x4D8+chan*0xD (13-byte per-channel record,
 * see SetChannelParams), +0x6B0 (u32 "changed" flags), +0x1040 (u8
 * indirect-stage bitmask, also read by DrawEngineFlush.c), +0x116C
 * (RenderState.texCacheBase, a SEPARATE pointer from messageTexCacheBase -
 * see game/SetTexCacheBase.c), +0x70C/+0x70D (a byte pair
 * shuffled the same way here and in DrawEngineFlush.c/
 * DrawItemListSetup.c - NOW RESOLVED: 0x70C/0x70D are exactly
 * 0x6F4+0x18/0x6F4+0x19, i.e. this is TevStageRecord[0].indMaskA/indMaskB
 * (game/DrawEngineFlush.c's own TevStageRecord, already modeled in
 * include/game/DrawEngineFlush.h) - not a separate blob region, just
 * stage 0's indirect-mask fields addressed via a raw computed offset
 * instead of `((TevStageRecord*)(base+0x6F4))[0].indMaskA`. Kept as a raw
 * cast here since this function is a TRUE 100% match. */

/* real body at 0x8012D54C - see game/GetTextureCacheSlot.c (TRUE
 * 100% match): returns base + index*0x24 + 0x14. */

/**
 * @note Address: 0x801307D0
 * @note Size: 0x160
 * @note Match: 92.89% (fuzzy)
 *
 * Text-message texture-ID cache: no-ops if texId already matches the
 * cached ID (+0x1CE of the shared RenderState blob, g_renderState). A
 * negative texId unbinds - resets the cached ID/draw-item-list pointer
 * and 11 slot render options via MaybeSetSlotOption (color/alpha preset,
 * output-reg reset, tex-coord, and 2 indirect-stage fields), and also
 * clears the shared indMaskA/indMaskB byte pair (TevStageRecord[0]'s
 * indirect-mask fields at RenderState+0x6F4+0x18/0x19) and the indirect-
 * stage bitmask at +0x1040 if it's set. A non-negative texId instead looks
 * up the slot via GetTextureCacheSlot(RenderState.messageTexCacheBase,
 * texId), caches it, and if found, hands it to fn_80130930 (the real
 * DrawItemListSetup.c draw-item-list binder) along with the cache blob.
 */
void BindTextTexture(s32 texId) {
    if (g_renderState.cachedTextureId == texId) {
        return;
    }

    if (texId < 0) {
        g_renderState.cachedTextureId = (u16) -1;
        g_renderState.drawItemList = NULL;

        MaybeSetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 4);
        MaybeSetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 4);
        MaybeSetSlotOption(0, SLOT_OPTION_RESET_OUTPUT_REGS, 1);
        MaybeSetSlotOption(0, 0xD, 0);
        MaybeSetSlotOption(0, 0xE, 0);
        MaybeSetSlotOption(0, SLOT_OPTION_TEX_COORD, 0);
        MaybeSetSlotOption(0, 0x18, 0);
        MaybeSetSlotOption(0, 0x10, 1);
        MaybeSetSlotOption(0, 0x11, 1);
        MaybeSetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
        MaybeSetSlotOption(1, SLOT_OPTION_ALPHA_PRESET, 1);

        if (g_renderState.tevStages[0].indMaskB != 0) {
            g_renderState.tevStages[0].indMaskA = g_renderState.tevStages[0].indMaskB;
            g_renderState.tevStages[0].indMaskB = 0;
        }
        g_renderState.indStageMask = 0;
    } else {
        void *slot;

        g_renderState.cachedTextureId = (u16) texId;
        slot = GetTextureCacheSlot(g_renderState.messageTexCacheBase, texId);
        g_renderState.drawItemList = slot;
        if (slot != NULL) {
            fn_80130930(&g_renderState, slot);
        }
    }
}
