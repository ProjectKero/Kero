#include <dolphin/types.h>

extern void *g_actorManager;
extern f32 lbl_8029ED5C; /* large "no hit yet" sentinel - see game/fn_800B504C.c */
extern f32 lbl_8029ED64; /* 0.0f */

extern s32 MaybeGetArrayElementField0xC(void *base, s32 index);
extern void fn_8012A03C(void *outMtx, void *node);
extern void TransformPoints(void *mtx, void *dst, void *src, s32 count);

/* not independently landed - shape test dispatched for face/polygon
 * candidates (flag bit 0x80, and each 0x20-flagged array-table entry),
 * matching this cluster's usual (record, node, entry) shape-test call
 * shape (entry may be NULL for the "whole node is one face" case). */
extern s32 fn_800B6A0C(void *record, void *node, void *entry);
/* not independently landed - shape test for type-3 (capsule) nodes. */
extern s32 fn_800B66E0(void *record, void *node);

/**
 * @note Address: 0x800B6D94
 * @note Size: 0x24C
 *
 * A point-vs-node shape test, same family as game/fn_800B3F90.c/
 * game/fn_800B5268.c (`node`'s own flags @0x10, shapeIndex @0x14,
 * extents min @0x20/0x24/0x28 and max @0x2c/0x30/0x34, position
 * @0x38/0x3c/0x40). `self` carries a Vec3 at @0x38/0x3c/0x40 (copied
 * into a small local "record" together with `pos` and `threshold`,
 * then passed by address to `fn_800B6A0C`/`fn_800B66E0` - same
 * (record, node[, entry]) call shape used throughout this cluster).
 *
 * - If `node` has flag bit 0x80 (face/polygon), dispatches straight to
 *   `fn_800B6A0C(record, node, NULL)`.
 * - Otherwise walks `node`'s array-table entries
 *   (`g_actorManager->0x4c[node->shapeIndex]`, each via its own `+0x2c`
 *   "next" field), dispatching every entry with flag bit 0x20 to
 *   `fn_800B6A0C(record, node, entry)` - returning 1 immediately on the
 *   first hit. If the table exists but no entry hits, returns 0
 *   outright (unlike game/fn_800B32D0.c's sibling dispatcher, which
 *   falls through to the type-based tests below even after an
 *   unsuccessful table walk).
 * - Only when `node` has no array table at all does it fall through to
 *   `node`'s own 2-bit type field: type 2 is a sphere test (`|node's
 *   position - pos|^2 < (shapeData->0x1c * node->0x68 + threshold)^2`,
 *   the same `shapeData->0x1c` radius lookup as game/fn_800B4A04.c,
 *   scaled by a node-local factor `node->0x68`); type 3 dispatches to
 *   `fn_800B66E0(record, node)`; types 0/1 build `node`'s local matrix
 *   (`fn_8012A03C`) and transform `pos` into it, testing the threshold-
 *   padded local point against `node`'s own local min/max extents
 *   directly (no polygon/footprint test, unlike game/fn_800B3F90.c's
 *   own types 0/1 - this is a plain padded-AABB containment check).
 *
 * Real struct/field names beyond the confirmed offsets are unconfirmed;
 * `node->0x68`'s exact meaning is best-effort ("scale factor" per its
 * multiplicative use against the shape radius). NonMatching: every
 * branch's real math and control flow (including the array-table
 * early-return asymmetry vs game/fn_800B32D0.c) confirmed via full
 * instruction cross-check against ground-truth disasm. Rewritten as
 * plain scalar C (retail's paired-single sphere-distance math folded
 * into named scalars) - no byte-match attempted given the unlanded
 * fn_800B6A0C/fn_800B66E0 dependencies.
 */
s32 fn_800B6D94(void *self, void *node, f32 *pos, f32 threshold) {
    u8 *n = (u8 *) node;
    u8 record[0x1c] __attribute__((aligned(4)));
    void *entry;

    *(void **) (record + 0x00) = self;
    *(f32 *) (record + 0x04) = threshold;
    *(s32 *) (record + 0x08) = 0;
    *(f32 *) (record + 0x0c) = lbl_8029ED5C;
    *(f32 *) (record + 0x10) = lbl_8029ED64;
    *(f32 *) (record + 0x14) = lbl_8029ED64;
    *(f32 *) (record + 0x18) = lbl_8029ED64;

    if (*(u32 *) (n + 0x10) & 0x80) {
        return fn_800B6A0C(record, node, NULL);
    }

    entry = (void *) (s32) MaybeGetArrayElementField0xC(
        *(void **) ((u8 *) g_actorManager + 0x4c), *(u16 *) (n + 0x14));
    if (entry != NULL) {
        for (; entry != NULL; entry = *(void **) ((u8 *) entry + 0x2c)) {
            if ((*(u8 *) ((u8 *) entry + 0xc) & 0x20) &&
                fn_800B6A0C(record, node, entry) != 0) {
                return 1;
            }
        }
        return 0;
    }

    switch (*(u32 *) (n + 0x10) & 3) {
    case 2: {
        u8 *shapeEntry = (u8 *) (*(u8 **) ((u8 *) g_actorManager + 0x4c)) +
                          (*(u16 *) (n + 0x14) * 8);
        void *shapeData = *(void **) (shapeEntry + 8);
        f32 radius = *(f32 *) ((u8 *) shapeData + 0x1c) * *(f32 *) (n + 0x68) + threshold;
        f32 dx = *(f32 *) (n + 0x38) - pos[0];
        f32 dy = *(f32 *) (n + 0x3c) - pos[1];
        f32 dz = *(f32 *) (n + 0x40) - pos[2];

        return (dx * dx + dy * dy + dz * dz) < (radius * radius);
    }
    case 3:
        return fn_800B66E0(record, node);
    default: {
        u8 mtx[0x40] __attribute__((aligned(16)));
        f32 local[3];

        fn_8012A03C(mtx, node);
        TransformPoints(mtx, local, pos, 1);

        if ((local[0] + threshold) < *(f32 *) (n + 0x20) ||
            (local[0] - threshold) > *(f32 *) (n + 0x2c) ||
            (local[1] + threshold) < *(f32 *) (n + 0x24) ||
            (local[1] - threshold) > *(f32 *) (n + 0x30) ||
            (local[2] + threshold) < *(f32 *) (n + 0x28) ||
            (local[2] - threshold) > *(f32 *) (n + 0x34)) {
            return 0;
        }
        return 1;
    }
    }
}
