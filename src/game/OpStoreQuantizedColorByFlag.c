#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern f32 g_colorQuantizeScale255[2];
extern f32 lbl_8029CF98; /* 0.0f, see e.g. ActorEventHandlerCluster_8002772C.c */

/**
 * @note Address: 0x8002868C
 * @note Size: 0x190
 *
 * Entry 55 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via a raw
 * table-bytes scan of the retail DOL and ground-truth disasm.
 *
 * `record` (the dispatcher's first arg) is dead here; the real
 * destination is `dst = list[-5]`, a pointer stashed 5 slots back in
 * argSlots. `list[-4]` is a 3-bit flags word, re-read FRESH from
 * memory for each of the 3 independent bit tests below (not cached -
 * matches this cluster's other "re-read rather than cache" siblings).
 * The same 3 floats (list[-3]/list[-2]/list[-1], presumably an RGB
 * triple) are quantized to bytes (multiplied by g_colorQuantizeScale255
 * = {255,255}, alpha slot padded with the shared 0.0f constant, then
 * packed via GQR2 - real Gekko paired-single math m2c cannot decode,
 * hand-transcribed as an asm island per the kero_ps_math_asm_blocks
 * pattern already used in LevelStateUpdate.c) and conditionally stored
 * to one of 3 dst fields (+0xc/+0x4/+0x8) selected by which flag bit is
 * set; each store also updates bit 0/1/2 of dst->unk44 based on whether
 * the packed word came out zero (compared unsigned - real `cmplwi`).
 * True 100%. Needed `__attribute__((aligned(16)))` on each `in4` local
 * to reproduce retail's dynamic 8-byte stack-realignment prologue
 * (`clrlwi`/`subfic`/`stwux`) - without it MWCC emits a plain `stwu`
 * and the whole function's stack layout shifts.
 */
void OpStoreQuantizedColorByFlag(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    u8 *dst = (u8 *) args[-5];

    if (args[-4] & 1) {
        f32 in4[4] __attribute__((aligned(16)));
        s32 packed;

        in4[0] = *(f32 *) &args[-3];
        in4[1] = *(f32 *) &args[-2];
        in4[2] = *(f32 *) &args[-1];
        in4[3] = lbl_8029CF98;
        {
            register f32 ps0, ps1, ps2;
            register f32 *outVec = in4;
            register f32 *scale = g_colorQuantizeScale255;
            register u8 *dstBytes = (u8 *) &packed;
            asm {
                psq_l ps2, 0(outVec), 0, 0
                psq_l ps0, 0(scale), 0, 0
                psq_l ps1, 8(outVec), 0, 0
                ps_mul ps2, ps2, ps0
                ps_mul ps1, ps1, ps0
                psq_st ps2, 0(dstBytes), 0, 2
                psq_st ps1, 2(dstBytes), 0, 2
            }
        }
        *(s32 *) (dst + 0xc) = packed;
        if (*(u32 *) (dst + 0xc) == 0) {
            *(u32 *) (dst + 0x44) &= ~1;
        } else {
            *(u32 *) (dst + 0x44) |= 1;
        }
    }
    if (args[-4] & 2) {
        f32 in4[4] __attribute__((aligned(16)));
        s32 packed;

        in4[0] = *(f32 *) &args[-3];
        in4[1] = *(f32 *) &args[-2];
        in4[2] = *(f32 *) &args[-1];
        in4[3] = lbl_8029CF98;
        {
            register f32 ps0, ps1, ps2;
            register f32 *outVec = in4;
            register f32 *scale = g_colorQuantizeScale255;
            register u8 *dstBytes = (u8 *) &packed;
            asm {
                psq_l ps2, 0(outVec), 0, 0
                psq_l ps0, 0(scale), 0, 0
                psq_l ps1, 8(outVec), 0, 0
                ps_mul ps2, ps2, ps0
                ps_mul ps1, ps1, ps0
                psq_st ps2, 0(dstBytes), 0, 2
                psq_st ps1, 2(dstBytes), 0, 2
            }
        }
        *(s32 *) (dst + 0x4) = packed;
        if (*(u32 *) (dst + 0x4) == 0) {
            *(u32 *) (dst + 0x44) &= ~2;
        } else {
            *(u32 *) (dst + 0x44) |= 2;
        }
    }
    if (args[-4] & 4) {
        f32 in4[4] __attribute__((aligned(16)));
        s32 packed;

        in4[0] = *(f32 *) &args[-3];
        in4[1] = *(f32 *) &args[-2];
        in4[2] = *(f32 *) &args[-1];
        in4[3] = lbl_8029CF98;
        {
            register f32 ps0, ps1, ps2;
            register f32 *outVec = in4;
            register f32 *scale = g_colorQuantizeScale255;
            register u8 *dstBytes = (u8 *) &packed;
            asm {
                psq_l ps2, 0(outVec), 0, 0
                psq_l ps0, 0(scale), 0, 0
                psq_l ps1, 8(outVec), 0, 0
                ps_mul ps2, ps2, ps0
                ps_mul ps1, ps1, ps0
                psq_st ps2, 0(dstBytes), 0, 2
                psq_st ps1, 2(dstBytes), 0, 2
            }
        }
        *(s32 *) (dst + 0x8) = packed;
        if (*(u32 *) (dst + 0x8) == 0) {
            *(u32 *) (dst + 0x44) &= ~4;
        } else {
            *(u32 *) (dst + 0x44) |= 4;
        }
    }
}
