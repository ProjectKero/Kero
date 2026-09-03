#include <dolphin/types.h>

extern void *g_actorManager;
extern void fn_8012A03C(void *outMtx, void *a);
extern void fn_801404E0(void *dst, void *src1, void *src2); /* still undecompiled, real 3-arg signature confirmed in game/BuildAabbCorners.c/RenderSlotItems.c */
extern f32 lbl_8029ED64;

typedef struct {
    s32 field0;
    u8 pad[4];
} TableEntry8;

/**
 * @note Address: 0x800B76C8
 * @note Size: 0x148
 *
 * `b`'s own `+0x3c` field must fall strictly below `a->0x30 + a->0x3c`
 * and strictly below `a->0x24 + a->0x3c` (returns 0 immediately if
 * either bound is violated). Builds a matrix from `a` via fn_8012A03C,
 * transforms `b+0x38` through it via the confirmed 3-arg fn_801404E0
 * into a local point. `a`'s own `+0x14` u16 indexes g_actorManager's
 * `+0x4c` table (see fn_800B5B54.c) to find an entry whose own
 * `+0x20`/`+0x22` u16 pair selects a sub-range of a variable-length-
 * record list at entry+0x30 (same node/entry co-iteration idiom as
 * fn_800B2F74.c/fn_800B3C44.c). For each record, looks up a SECOND
 * record via the first record's own `+2` u16 sub-index (indexing the
 * same `entry+0x30` array), computes the delta between the transformed
 * point and that second record's position, dot-products it against the
 * first record's own direction vectors - if the result isn't strictly
 * negative for even one record, returns 0 immediately. Returns 1 only
 * if every record in the range passes - a convex-region point-
 * containment test (point must be on the "inside"/negative side of
 * every record's half-plane). Real struct/field names beyond the
 * confirmed offsets are unconfirmed. NonMatching, 66/328 bytes: control
 * flow and every field offset confirmed correct via full instruction
 * diff (2 real bugs found and fixed - the first threshold check's field
 * loads were in the wrong order, and `mtx` needed 16-byte alignment to
 * get retail's dynamic stack-realignment prologue, same as
 * fn_800B5FF0.c). Remaining residual: retail's per-record delta+dot
 * uses plain scalar fsubs/fmuls/fmadds and a mtctr/bdnz counted loop;
 * this rewrite's structurally-identical scalar C still gets auto-
 * vectorized into paired-single ops by -O4 (tried removing every
 * alignment hint on the source array, no effect) and keeps a plain
 * cmpw/blt loop even with the trip count hoisted out - not chased
 * further given the logic is otherwise fully confirmed correct.
 */
s32 fn_800B76C8(void *a, void *b) {
    u8 *a1 = (u8 *) a;
    u8 *b1 = (u8 *) b;
    TableEntry8 *table = *(TableEntry8 **) ((u8 *) g_actorManager + 0x4c);
    u16 idx = *(u16 *) (a1 + 0x14);
    u8 *entry = (u8 *) (void *) (s32) table[idx + 1].field0;
    f32 hiThresh = *(f32 *) (a1 + 0x30);
    f32 base = *(f32 *) (a1 + 0x3c);
    f32 val = *(f32 *) (b1 + 0x3c);
    u8 *arrBase, *node, *cur;
    f32 pt[3];
    f32 mtx[16] __attribute__((aligned(16)));
    s32 i, count;

    if (val > hiThresh + base) {
        return 0;
    }
    if (!(val < *(f32 *) (a1 + 0x24) + base)) {
        return 0;
    }

    fn_8012A03C(mtx, a1);
    fn_801404E0(pt, b1 + 0x38, mtx);

    arrBase = entry + 0x30;
    node = arrBase + *(u16 *) (entry + 0x20) * 0xc;
    cur = node + *(u16 *) (entry + 0x22) * 0xc;

    count = *(u16 *) (entry + 0x24);
    for (i = 0; i < count; i++) {
        u16 subIdx = *(u16 *) (cur + 2);
        u8 *rec = arrBase + subIdx * 0xc;
        f32 dy = pt[1] - *(f32 *) (rec + 4);
        f32 dx = pt[0] - *(f32 *) (rec + 0);
        f32 dz = pt[2] - *(f32 *) (rec + 8);
        f32 dot = dy * *(f32 *) (node + 4) + dx * *(f32 *) (node + 0) + dz * *(f32 *) (node + 8);

        if (!(dot < lbl_8029ED64)) {
            return 0;
        }

        {
            u16 len = *(u16 *) cur;
            node += 0xc;
            cur += (len + 1) * 2;
        }
    }

    return 1;
}
