#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <game/ActorEventRecord.h>

extern f32 lbl_8029CFE8;
extern f32 lbl_8029CFEC;
extern void AxisAngleToMtx44(Mtx44 dst, f32 *src, f32 angle);
extern void fn_801402A8(void *dst, void *rowSrc, void *heldMtx);
extern void *fn_80142080(Mtx44 dst, f32 farg0);
extern void *fn_801420F8(Mtx44 dst, f32 farg0);
extern void *fn_80142170(Mtx44 dst, f32 farg0);

/**
 * @note Address: 0x8002D034
 * @note Size: 0x2F8
 *
 * Entry in the g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `iterBase` =
 * list[-6] is a pointer-array base (each 4-byte slot's own +0x68 is
 * itself a task pointer, same shape as game/fn_8002C630.c's `base`).
 * `axisBase` = list[-5] is a pointer whose +0x44/+0x50/+0x5C hold
 * per-axis Vec3s (used ONLY when list[-4]==-1 - retail dereferences
 * these offsets from `axisBase` unconditionally there, even when
 * `axisBase` is NULL, a real latent retail bug faithfully preserved).
 * If list[-6] is NULL, no-op.
 *
 * If list[-4]==-1: for each of 4 slots in iterBase's own +0x68 array,
 * if the task pointer is non-NULL, builds 3 successive axis-angle
 * rotation matrices (X/Y/Z, from axisBase's own +0x44/+0x50/+0x5C axes
 * and list[-3]/list[-2]/list[-1] angles in degrees, DEG2RAD-converted
 * via lbl_8029CFE8/lbl_8029CFEC) and concatenates each into the task's
 * own +0xA0 matrix (fn_801402A8, applied in-place 3 times), then sets
 * the task's own +0x18 bit 0x10. This whole loop is duplicated
 * byte-for-byte for list[-5]!=0 and list[-5]==0 (both branches use
 * list[-5] identically regardless) - retail's own real code shape, not
 * a simplification here.
 *
 * Otherwise (list[-4] is a plain index): looks up iterBase's own +0x68
 * array at that index; if non-NULL, builds a combined X*Y*Z rotation
 * (fn_80142170/fn_801420F8/fn_80142080, each a single-axis rotation
 * builder - see game/BuildRotationMatrices.c) from list[-3]/list[-2]/
 * list[-1] (DEG2RAD-converted the same way) and concatenates it into
 * the task's own +0xA0 matrix, then sets +0x18 bit 0x10. Again
 * duplicated byte-for-byte for the list[-5]!=0/==0 split, with no
 * actual behavioral difference between the two copies.
 *
 * Improved from 748/760 bytes to 46/191 words (huge function, logic
 * and instruction shape confirmed correct via m2c cross-check, which
 * independently derived the identical control flow/field offsets).
 * Two real fixes landed:
 * 1. Retail's prologue uses a dynamic 16-byte stack-realignment idiom
 *    (`clrlwi`/`subfic`/`stwux`) reserving 0x70 bytes for its local
 *    `Mtx44`. Adding `__attribute__((aligned(16)))` to the local `mtx`
 *    (the established project trick for a local matrix passed to a
 *    matrix-building helper - see kero_cluster_codegen_techniques
 *    memory) reproduces this exactly, instead of the plain 0x60-byte
 *    `stwu` frame this file previously had - this alone took the diff
 *    from "everything after the prologue differs" to "only a handful
 *    of real residuals remain."
 * 2. The `selector`-indexed lookup (`iterBase + selector*4 + 0x68`)
 *    hit the indexed-load-store plateau (OFFSET 0x68 >= STRIDE 4,
 *    remainder 0 since 0x68/4=0x1A exactly) - fixed via the documented
 *    recipe: cast `iterBase` to `u8 **` ONCE into a local, then index
 *    `tasks[selector + 0x1A]`, which restored retail's plain immediate
 *    `lwz ...,0x68(r3)` instead of the indexed `lwzx`.
 * Remaining gap is a register-rotation residual across `axisBase`/
 * `iter`/`task` (retail: r27=axisBase, r28/r29=task in the 2 branches;
 * several declaration-order variants tried, one improved 53->46 but
 * none closed it fully) plus a still-unexplained 4-byte length
 * difference - not chased further this pass.
 */
void fn_8002D034(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    u8 *iterBase = (u8 *) args[-6];
    u8 *axisBase = (u8 *) args[-5];
    s32 selector = args[-4];
    Mtx44 mtx __attribute__((aligned(16)));

    if (iterBase == NULL) {
        return;
    }

    if (selector == -1) {
        s32 i;
        u8 *iter = iterBase;

        if (axisBase != NULL) {
            for (i = 0; i < 4; i++) {
                u8 *task = *(u8 **) (iter + 0x68);

                if (task != NULL) {
                    AxisAngleToMtx44(mtx, (f32 *) (axisBase + 0x44), lbl_8029CFE8 * *(f32 *) &args[-3] / lbl_8029CFEC);
                    fn_801402A8(task + 0xA0, task + 0xA0, mtx);
                    AxisAngleToMtx44(mtx, (f32 *) (axisBase + 0x50), lbl_8029CFE8 * *(f32 *) &args[-2] / lbl_8029CFEC);
                    fn_801402A8(task + 0xA0, task + 0xA0, mtx);
                    AxisAngleToMtx44(mtx, (f32 *) (axisBase + 0x5C), lbl_8029CFE8 * *(f32 *) &args[-1] / lbl_8029CFEC);
                    fn_801402A8(task + 0xA0, task + 0xA0, mtx);
                    *(u16 *) (task + 0x18) |= 0x10;
                }
                iter += 4;
            }
        } else {
            iter = iterBase;
            for (i = 0; i < 4; i++) {
                u8 *task = *(u8 **) (iter + 0x68);

                if (task != NULL) {
                    AxisAngleToMtx44(mtx, (f32 *) (axisBase + 0x44), lbl_8029CFE8 * *(f32 *) &args[-3] / lbl_8029CFEC);
                    fn_801402A8(task + 0xA0, task + 0xA0, mtx);
                    AxisAngleToMtx44(mtx, (f32 *) (axisBase + 0x50), lbl_8029CFE8 * *(f32 *) &args[-2] / lbl_8029CFEC);
                    fn_801402A8(task + 0xA0, task + 0xA0, mtx);
                    AxisAngleToMtx44(mtx, (f32 *) (axisBase + 0x5C), lbl_8029CFE8 * *(f32 *) &args[-1] / lbl_8029CFEC);
                    fn_801402A8(task + 0xA0, task + 0xA0, mtx);
                    *(u16 *) (task + 0x18) |= 0x10;
                }
                iter += 4;
            }
        }
        return;
    }

    if (axisBase != NULL) {
        u8 **tasks = (u8 **) iterBase;
        u8 *task = tasks[selector + 0x1A];

        if (task != NULL) {
            fn_80142170(mtx, lbl_8029CFE8 * *(f32 *) &args[-3] / lbl_8029CFEC);
            fn_801420F8(mtx, lbl_8029CFE8 * *(f32 *) &args[-2] / lbl_8029CFEC);
            fn_80142080(mtx, lbl_8029CFE8 * *(f32 *) &args[-1] / lbl_8029CFEC);
            fn_801402A8(task + 0xA0, task + 0xA0, mtx);
            *(u16 *) (task + 0x18) |= 0x10;
        }
    } else {
        u8 **tasks = (u8 **) iterBase;
        u8 *task = tasks[selector + 0x1A];

        if (task != NULL) {
            fn_80142170(mtx, lbl_8029CFE8 * *(f32 *) &args[-3] / lbl_8029CFEC);
            fn_801420F8(mtx, lbl_8029CFE8 * *(f32 *) &args[-2] / lbl_8029CFEC);
            fn_80142080(mtx, lbl_8029CFE8 * *(f32 *) &args[-1] / lbl_8029CFEC);
            fn_801402A8(task + 0xA0, task + 0xA0, mtx);
            *(u16 *) (task + 0x18) |= 0x10;
        }
    }
}
