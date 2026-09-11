#include <dolphin/types.h>
#include "game/fn_80141044.h"

/**
 * @note Address: 0x80050F90
 * @note Size: 0xF4
 *
 * Fills `arg1`'s own 8 f32 fields (+0x40/+0x44/+0x48/+0x4C = 3 fade
 * thresholds + a fixed "hold" level, +0x50/+0x54/+0x58/+0x5C = 3 zeros +
 * a rate scaled by `farg0`) from 2 fixed presets, selected by whether
 * `arg0`'s own +0x74 substruct's +0x1F byte equals 1. Both presets
 * subtract a shared `0.2f * fn_80141044()` jitter term from the first 3
 * thresholds. Real struct/field names and function name unconfirmed; no
 * caller found yet.
 *
 * TRUE 100% - m2c's own first-cut guess was unmodified-correct. The 11
 * float literals are really retail's own dtk-recovered .sdata2 globals
 * (lbl_8029D8F8 through lbl_8029D920, a private per-function literal
 * pool referenced nowhere else yet); at the object level our own fresh
 * compile's pooled literals get anonymous relocation names instead of
 * those, but this is a standalone-compile artifact, not a real
 * difference - same accepted class as dolphin/pad/Pad_6.c's own
 * PADClamp. Independently confirmed via a direct raw-byte comparison of
 * `build/GKREB2/main.dol` against `orig/GKREB2/sys/main.dol` at this
 * function's own address: identical.
 */
void fn_80050F90(void *arg0, void *arg1, f32 farg0) {
    void *sub = *(void **) ((u8 *) arg0 + 0x74);
    f32 jitter = 0.2f * fn_80141044();

    if (*(u8 *) ((u8 *) sub + 0x1F) == 1) {
        *(f32 *) ((u8 *) arg1 + 0x40) = 1.0f - jitter;
        *(f32 *) ((u8 *) arg1 + 0x50) = 0.0f;
        *(f32 *) ((u8 *) arg1 + 0x44) = 0.95f - jitter;
        *(f32 *) ((u8 *) arg1 + 0x54) = 0.0f;
        *(f32 *) ((u8 *) arg1 + 0x48) = 0.85f - jitter;
        *(f32 *) ((u8 *) arg1 + 0x58) = 0.0f;
        *(f32 *) ((u8 *) arg1 + 0x4C) = 0.8f;
        *(f32 *) ((u8 *) arg1 + 0x5C) = -0.19999999f * farg0;
        return;
    }

    *(f32 *) ((u8 *) arg1 + 0x40) = 0.7f - jitter;
    *(f32 *) ((u8 *) arg1 + 0x50) = 0.0f;
    *(f32 *) ((u8 *) arg1 + 0x44) = 0.9f - jitter;
    *(f32 *) ((u8 *) arg1 + 0x54) = 0.0f;
    *(f32 *) ((u8 *) arg1 + 0x48) = 1.0f - jitter;
    *(f32 *) ((u8 *) arg1 + 0x58) = 0.0f;
    *(f32 *) ((u8 *) arg1 + 0x4C) = 0.6f;
    *(f32 *) ((u8 *) arg1 + 0x5C) = -0.20000002f * farg0;
}
