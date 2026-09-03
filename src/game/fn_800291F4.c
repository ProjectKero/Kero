#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_80142CB4(void *a, void *b);
extern void fn_80143340(void *dest, f32 *src);
extern f32 lbl_8029CF98; /* 0.0f, see e.g. ActorEventHandlerCluster_8002772C.c */

typedef struct {
    s32 a, b;
} Pair8;

/**
 * @note Address: 0x800291F4
 * @note Size: 0xB4
 *
 * Entry 36 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. `base = list[-6]`, `hdr =
 * base->unk0`, `inner = base->unk74`. If `hdr` is non-NULL: calls
 * `fn_80142CB4(inner+0x30, hdr+0x44)`, copies `inner+0x30..0x3c` to
 * `inner+0x60..0x6c`, forwards `{list[-4],list[-3],list[-2]}` as a Vec3
 * to `fn_80143340(inner+0x40, vec)`, then writes `list[-5]` into
 * `inner->unkc` and zeroes `inner->unk8`.
 *
 * NonMatching, extremely close (2 instructions / 8 bytes out of 0xB4):
 * the final 2 `stfs` stores use f0/f1 swapped versus retail (same
 * values, same destinations) - a register tie-break not resolved by
 * any local variant tried (declaration order, store order, explicit
 * `register`), not chased further.
 */
void fn_800291F4(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    void *base = (void *) args[-6];
    void *hdr = *(void **) ((u8 *) base + 0x0);
    u8 *inner = (u8 *) *(void **) ((u8 *) base + 0x74);

    if (hdr != NULL) {
        f32 vec[3] __attribute__((aligned(16)));

        fn_80142CB4(inner + 0x30, (u8 *) hdr + 0x44);

        *(Pair8 *) (inner + 0x60) = *(Pair8 *) (inner + 0x30);
        *(Pair8 *) (inner + 0x68) = *(Pair8 *) (inner + 0x38);

        vec[0] = *(f32 *) &args[-4];
        vec[1] = *(f32 *) &args[-3];
        vec[2] = *(f32 *) &args[-2];
        fn_80143340(inner + 0x40, vec);

        {
            f32 v5 = *(f32 *) &args[-5];
            f32 zero = lbl_8029CF98;

            *(f32 *) (inner + 0x8) = zero;
            *(f32 *) (inner + 0xc) = v5;
        }
    }
}
