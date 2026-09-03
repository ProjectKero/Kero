#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <game/ActorEventRecord.h>

extern void fn_80142CB4(void *a, void *b);
extern void AxisAngleToMtx44(Mtx44 dst, f32 *src, f32 angle);
extern void RotateVectors(Mtx44 a, void *b, void *c, s32 d); /* was fn_8014048C, now landed - see game/RotateVectors.c */
extern f32 lbl_8029CFAC; /* angle/scale ratio constant, see ForwardLevelDataParams.c */
extern f32 lbl_8029CFB0;
extern f32 lbl_8029CF98; /* 0.0f, see e.g. ActorEventHandlerCluster_8002772C.c */

typedef struct {
    f32 x, y, z;
} Vec3Table;
extern Vec3Table lbl_80166450[];

typedef struct {
    s32 a, b;
} Pair8;

/**
 * @note Address: 0x800292A8
 * @note Size: 0xE8
 *
 * Entry 35 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. `base = list[-4]`, `hdr =
 * base->unk0`, `inner = base->unk74`. If `hdr` is non-NULL: calls
 * `fn_80142CB4(inner+0x30, hdr+0x44)`, copies `inner+0x30/0x38` pairs
 * to `inner+0x60/0x68`, builds a rotation matrix via AxisAngleToMtx44
 * (axis table `lbl_80166450[list[-2]]`, angle `(lbl_8029CFAC *
 * list[-1]) / lbl_8029CFB0`), passes that matrix plus `hdr+0x44` and a
 * constant `3` into `RotateVectors` (writing a second Mtx44-sized
 * buffer), forwards that buffer to `fn_80142CB4(inner+0x40, buf)`, then
 * writes `list[-3]` into `inner->unkc` and zeroes `inner->unk8`.
 *
 * NonMatching: logic/field layout confirmed correct via disasm (every
 * instruction has a corresponding real-source counterpart - relocation
 * diffs only, no raw opcode divergence at the semantic level). Retail
 * recomputes `hdr+0x44` fresh for each of its 2 uses (2 separate
 * `addi`s, no shared register), while our compile hoists the
 * (textually identical) expression into one cached register across
 * the intervening calls - a real CSE difference this specific
 * source shape doesn't reproduce; not chased further.
 */
void fn_800292A8(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    void *base = (void *) args[-4];
    void *hdr = *(void **) ((u8 *) base + 0x0);
    u8 *inner = (u8 *) *(void **) ((u8 *) base + 0x74);

    if (hdr != NULL) {
        Mtx44 buf2 __attribute__((aligned(16)));
        Mtx44 mtx __attribute__((aligned(16)));
        f32 angle;

        fn_80142CB4(inner + 0x30, (u8 *) hdr + 0x44);

        *(Pair8 *) (inner + 0x60) = *(Pair8 *) (inner + 0x30);
        *(Pair8 *) (inner + 0x68) = *(Pair8 *) (inner + 0x38);

        angle = (lbl_8029CFAC * *(f32 *) &args[-1]) / lbl_8029CFB0;
        AxisAngleToMtx44(mtx, (f32 *) &lbl_80166450[args[-2]], angle);

        RotateVectors(mtx, buf2, (u8 *) hdr + 0x44, 3);
        fn_80142CB4(inner + 0x40, buf2);

        {
            f32 v3 = *(f32 *) &args[-3];
            f32 zero = lbl_8029CF98;

            *(f32 *) (inner + 0x8) = zero;
            *(f32 *) (inner + 0xc) = v3;
        }
    }
}
