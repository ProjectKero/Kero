#include <dolphin/types.h>
#include <stdarg.h>
#include "game/RenderPipelineState.h"

#define _var_arg_typeof(e) 1

/* real global, size 0x1420, confirmed via disasm (g_renderState) - shared by
 * BindTextTexture (0x801307D0) too, not yet independently landed */

/**
 * @note Address: 0x80131940
 * @note Size: 0x200
 * @note Match: 100% (fuzzy)
 *
 * Genuine MWCC varargs function (real __va_arg runtime call, va_list's
 * initial gpr=2 matches the 2 named params). Selectively updates the
 * per-channel record for `chan` (a 13-byte-stride entry at
 * g_renderState+0x4D8+chan*0xD: 5 packed bytes at offsets 0-4, then 2
 * unaligned u32 words at offsets 5 and 9) - `fieldMask` bit N (N=0..6)
 * gates whether the Nth optional vararg is read and, if it differs from
 * the record's current value, written and OR'd into a per-channel dirty
 * bit (0x10 << chan). Any channel that actually changed has its dirty bit
 * OR'd into the shared RenderState.pendingRenderFlags word (+0x6B0).
 */
void SetChannelParams(s32 chan, u32 fieldMask, ...) {
    ChannelCtrlRecord *record = &g_renderState.channelCtrl[chan];
    u32 changed = 0;
    u32 chanBit = 0x10 << chan;
    va_list args;

    va_start(args, fieldMask);

    if (fieldMask & 1) {
        u8 val = (u8) va_arg(args, s32);
        if (val != record->enable) {
            record->enable = val;
            changed |= chanBit;
        }
    }
    if (fieldMask & 2) {
        u8 val = (u8) va_arg(args, s32);
        if (val != record->ambSrc) {
            record->ambSrc = val;
            changed |= chanBit;
        }
    }
    if (fieldMask & 4) {
        u32 val = (u32) va_arg(args, s32);
        if (val != *(u32 *) &record->ambColor) {
            *(u32 *) &record->ambColor = val;
            changed |= chanBit;
        }
    }
    if (fieldMask & 8) {
        u8 val = (u8) va_arg(args, s32);
        if (val != record->matSrc) {
            record->matSrc = val;
            changed |= chanBit;
        }
    }
    if (fieldMask & 0x10) {
        u32 val = (u32) va_arg(args, s32);
        if (val != *(u32 *) &record->matColor) {
            *(u32 *) &record->matColor = val;
            changed |= chanBit;
        }
    }
    if (fieldMask & 0x20) {
        u8 val = (u8) va_arg(args, s32);
        if (val != record->diffFn) {
            record->diffFn = val;
            changed |= chanBit;
        }
    }
    if (fieldMask & 0x40) {
        u8 val = (u8) va_arg(args, s32);
        if (val != record->attnFn) {
            record->attnFn = val;
            changed |= chanBit;
        }
    }

    g_renderState.pendingRenderFlags |= changed;
}
