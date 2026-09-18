#include <dolphin/types.h>
#include "dsp/fn_80109854.h"

extern u8 g_debugMarkerEnabled; /* real backing storage: game/DebugMarker.c's own `u8 g_debugMarkerEnabled` - same debug-only gate used throughout this cluster (game/fn_80109248.c/game/InvokeDebugMarkerWrapper.c/etc). */
extern u8 lbl_8027DDC4[0x600]; /* real backing storage: game/PersistentGameState.c's own `u8 lbl_8027DDC4[0x600]` - the 0x20-slot, 0x30-byte-stride voice-fade table (see game/MaybeStartVoiceFade.c's own top comment for the confirmed per-slot field map). */

/**
 * @note Address: 0x80109854
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Debug-only: does nothing unless g_debugMarkerEnabled is set. Writes
 * `value` into voice-fade slot `index`'s own `+0x2D` "type" byte (see
 * game/MaybeStartVoiceFade.c's own top comment for that field's
 * meaning). 3rd argument is unused.
 */
void fn_80109854(u8 index, u8 value, s32 unused) {
    if (!g_debugMarkerEnabled) {
        return;
    }
    lbl_8027DDC4[index * 0x30 + 0x2D] = value;
}
