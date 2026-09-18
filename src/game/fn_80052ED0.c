#include <dolphin/types.h>
#include "game/fn_80052ED0.h"

extern const f32 lbl_8029D960; /* CONFIRMED via direct DOL byte read: 0.0f - a pooled zero constant, named (not a bare 0.0f literal) to route the relocation at the real .sdata2 symbol instead of a fresh anonymous one, same technique as kDegToRadAngle0x6C elsewhere in this cluster. */

/**
 * @note Address: 0x80052ED0
 * @note Size: 0x44
 * @note Match: 100%
 *
 * Real logic confirmed via ground-truth disasm (found via a cold m2c
 * sweep). Writes actor's extra-data buffer (ctx->0x74)'s own +0x0/+0x2/
 * +0x4/+0x8 fields (mode byte, a zeroed byte, and 2 verbatim floats).
 * When mode == 1, additionally resets ctx's own +0x68/+0x6C/+0x70 and
 * the extra-data buffer's own +0xC field to 0.0f (a pooled zero
 * constant, same .sdata2 address other confirmed zero-reset sites in
 * this project use) and sets bit 0x10000000 in ctx's own +0x10 flags
 * word. Part of the SpawnParamsN family (see game/ForwardSpawnParams1-
 * 6.c) - sole caller: game/ActorEventHandlerCluster_8002B608.c's
 * OpForwardSpawnParams6. Real field/parameter meaning beyond the
 * offsets/shape unconfirmed.
 */
void fn_80052ED0(s32 a, s32 b, f32 c, f32 d) {
    void *ctx = (void *) a;
    void *extraData = *(void **) ((u8 *) ctx + 0x74);

    *(u8 *) extraData = (u8) b;
    *(f32 *) ((u8 *) extraData + 4) = c;
    *(f32 *) ((u8 *) extraData + 8) = d;
    *(u8 *) ((u8 *) extraData + 2) = 0;

    if (b == 1) {
        *(f32 *) ((u8 *) ctx + 0x70) = lbl_8029D960;
        *(f32 *) ((u8 *) ctx + 0x6C) = lbl_8029D960;
        *(f32 *) ((u8 *) ctx + 0x68) = lbl_8029D960;
        *(f32 *) ((u8 *) extraData + 0xC) = lbl_8029D960;
        *(u32 *) ((u8 *) ctx + 0x10) |= 0x10000000;
    }
}
