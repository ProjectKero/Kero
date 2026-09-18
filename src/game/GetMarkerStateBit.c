#include <dolphin/types.h>
#include "game/DebugMarkerState.h"

/**
 * @note Address: 0x801196F8
 * @note Size: 0x20
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Returns bit 16 of ctx+0x10 if g_debugMarkerEnabled is set, else 0 -
 * the same debug/marker-enable flag gating InvokeDebugMarkerWrapper (called from
 * MaybeInvokeMarker, game/InvokeMarker.c). Only one direct `bl` caller:
 * 0x800CD538, inside the now-identified ForwardToMaybeGetMarkerStateBit
 * (game/ForwardVoidCallToGetMarkerStateBit.c) - a real historical
 * arg-count mismatch (that thunk passes zero args; see its own comment).
 * Real struct/field names unconfirmed.
 */
s32 MaybeGetMarkerStateBit(void *ctx) {
    if (g_debugMarkerEnabled != 0) {
        return (*(u32 *) ((u8 *) ctx + 0x10) >> 0x10) & 1;
    }
    return 0;
}
