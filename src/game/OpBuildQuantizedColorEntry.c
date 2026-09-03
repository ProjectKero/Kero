#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/ResolveRelOffsetEntry.h"

extern void *g_actorManager;
extern void *fn_800A631C(s32 a);
extern f32 g_colorQuantizeScale255[2];
extern f32 lbl_8029CF98; /* 0.0f, see e.g. ActorEventHandlerCluster_8002772C.c */

/**
 * @note Address: 0x8002881C
 * @note Size: 0x238
 *
 * Entry 54 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm.
 *
 * `res = ResolveRelOffsetEntry(record->ownerPtr, list[-1])` resolves a
 * source record; `dest = fn_800A631C(g_actorManager->unk58)` allocates
 * (or fetches) the destination. If `dest` is non-NULL: copies
 * `res->unk4` (an integer "kind" selector) verbatim to `dest->unk0`,
 * then quantizes 3 separate float triples (`res+0x8`/`res+0x14`/
 * `res+0x20`, each padded with the shared 0.0f alpha constant) to bytes
 * via `g_colorQuantizeScale255` (same Gekko paired-single pack as
 * OpStoreQuantizedColorByFlag - undecodable by m2c, hand-transcribed per the
 * kero_ps_math_asm_blocks pattern) into `dest->unk4/unk8/unkc`. Then
 * switches on the (freshly re-read) `res->unk4` kind selector to copy a
 * kind-specific tail of fields from `res+0x2c..` into `dest`'s upper
 * fields (case 1/2/3 each copy a different field layout, case 2's
 * being the widest - 9 floats + 1 word). Finally stores `dest` itself
 * (possibly NULL) into `record->result`.
 *
 * NonMatching: logic/field layout confirmed correct via disasm.
 * Residual is a deep -O4 scheduling artifact: retail loads the
 * invariant scale pair and the 0.0f alpha constant ONCE before all 3
 * quantize blocks (kept live in f3/f4 the whole time) and additionally
 * hoists each block's "stage the alpha constant at sp+0x2c" store into
 * the TAIL of the PREVIOUS block (since it has no dependency blocking
 * an earlier schedule) rather than the head of its own block. Not
 * reproduced by 3 independently-scoped asm islands (each reloads the
 * constant/scale fresh); not chased further given batch size.
 */
void OpBuildQuantizedColorEntry(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    s32 res = ResolveRelOffsetEntry((s32) record->ownerPtr, args[-1]);
    u8 *dest = (u8 *) fn_800A631C(*(s32 *) ((u8 *) g_actorManager + 0x58));

    if (dest != NULL) {
        u8 *r = (u8 *) res;

        *(s32 *) (dest + 0x0) = *(s32 *) (r + 0x4);

        {
            f32 in4[4] __attribute__((aligned(16)));
            s32 packed;

            in4[0] = *(f32 *) (r + 0x8);
            in4[1] = *(f32 *) (r + 0xc);
            in4[2] = *(f32 *) (r + 0x10);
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
            *(s32 *) (dest + 0x4) = packed;
        }

        {
            f32 in4[4] __attribute__((aligned(16)));
            s32 packed;

            in4[0] = *(f32 *) (r + 0x14);
            in4[1] = *(f32 *) (r + 0x18);
            in4[2] = *(f32 *) (r + 0x1c);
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
            *(s32 *) (dest + 0x8) = packed;
        }

        {
            f32 in4[4] __attribute__((aligned(16)));
            s32 packed;

            in4[0] = *(f32 *) (r + 0x20);
            in4[1] = *(f32 *) (r + 0x24);
            in4[2] = *(f32 *) (r + 0x28);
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
            *(s32 *) (dest + 0xc) = packed;
        }

        switch (*(s32 *) (r + 0x4)) {
        case 1:
            *(f32 *) (dest + 0x10) = *(f32 *) (r + 0x2c);
            *(f32 *) (dest + 0x14) = *(f32 *) (r + 0x30);
            *(f32 *) (dest + 0x18) = *(f32 *) (r + 0x34);
            *(f32 *) (dest + 0x28) = *(f32 *) (r + 0x38);
            *(f32 *) (dest + 0x2c) = *(f32 *) (r + 0x3c);
            *(f32 *) (dest + 0x30) = *(f32 *) (r + 0x40);
            *(f32 *) (dest + 0x34) = *(f32 *) (r + 0x44);
            *(s32 *) (dest + 0x44) = *(s32 *) (r + 0x4c);
            break;
        case 2:
            *(f32 *) (dest + 0x10) = *(f32 *) (r + 0x2c);
            *(f32 *) (dest + 0x14) = *(f32 *) (r + 0x30);
            *(f32 *) (dest + 0x18) = *(f32 *) (r + 0x34);
            *(f32 *) (dest + 0x1c) = *(f32 *) (r + 0x38);
            *(f32 *) (dest + 0x20) = *(f32 *) (r + 0x3c);
            *(f32 *) (dest + 0x24) = *(f32 *) (r + 0x40);
            *(f32 *) (dest + 0x28) = *(f32 *) (r + 0x44);
            *(f32 *) (dest + 0x2c) = *(f32 *) (r + 0x48);
            *(f32 *) (dest + 0x30) = *(f32 *) (r + 0x4c);
            *(s32 *) (dest + 0x34) = *(s32 *) (r + 0x50);
            break;
        case 3:
            *(f32 *) (dest + 0x1c) = *(f32 *) (r + 0x2c);
            *(f32 *) (dest + 0x20) = *(f32 *) (r + 0x30);
            *(f32 *) (dest + 0x24) = *(f32 *) (r + 0x34);
            *(s32 *) (dest + 0x44) = *(s32 *) (r + 0x38);
            break;
        default:
            break;
        }
    }

    record->result = (s32) dest;
}
