#include <dolphin/types.h>

/* fn_8012C5C4's real signature is the 3-arg (void *node, void *outMin,
 * void *outMax) form (game/fn_8012C5C4.c) - this file's own call below
 * passes a 4th `minSeed` value the same way game/QueryCollisionTreeRange.c's sibling
 * calls do (see that file's own comment); both are still NonMatching, so
 * not chased further. Kept local (4-arg) rather than switching to the
 * shared header. */
extern void fn_8012C5C4(void *node, f32 *outMin, f32 *outMax, f32 radius);

/* real signature/purpose unconfirmed - not independently landed. Computes
 * a node's world-space AABB (offset outward by `radius`) into
 * outMin/outMax. */

/* AABB-accumulation seed constants: fields destined to become a box min
 * default to lbl_8029ED5C, max fields default to lbl_8029ED58 - likely
 * +FLT_MAX/-FLT_MAX sentinels, but both are always overwritten by
 * fn_8012C5C4 before use here, so the real values don't affect behavior.
 * Same pair used the same way by game/QueryCollisionTreeRange.c. */
extern f32 lbl_8029ED58;
extern f32 lbl_8029ED5C;

/**
 * @note Address: 0x800B7B4C
 * @note Size: 0xC8
 *
 * Adjacent to the previously-unclaimed 33-function cluster (just past its
 * originally-scoped end at 0x800B7B3C) - direct dependency of
 * game/QueryCollisionTreeRange.c's recursive octree/spatial-node AABB query, called as
 * `TestCollisionNodeAabbOverlap(node, boxMin, boxMax)`. Resolves `node`'s own AABB via
 * fn_8012C5C4 (not independently landed) and returns whether it overlaps
 * the caller-supplied [boxMin, boxMax] range - a plain 6-comparison AABB
 * overlap test, same shape as game/TestSweepVsStaticMeshEntry.c's inline one.
 *
 * NonMatching (raw_bytes_match: retail 200 bytes vs our 204, 7/54
 * instructions differ - all from one issue): fn_8012C5C4 is not
 * independently landed, so no byte-match attempted regardless. Real logic
 * and control flow confirmed correct via full instruction cross-check
 * against ground-truth disasm - including the fact that `node` (this
 * function's own 1st parameter) is passed to fn_8012C5C4 only implicitly
 * (retail never re-touches r3 between entry and the call), a genuine m2c
 * mis-detection (it drops the argument entirely) fixed here from raw
 * disasm. Sole residual: retail loads both seed constants once, right
 * after the prologue, ahead of every other computation; this compile
 * loads them just before their first use - tried hoisting via explicit
 * `minSeed`/`maxSeed` locals with no effect, a real MWCC scheduling
 * tie-break. A decomp-permuter run (~5500 iterations, -j 8, GC/2.7 +
 * `-use_lmw_stmw on`) found an improved-but-nonzero score (120 vs base
 * 280) without reaching an exact match - a real, not-yet-closed
 * residual, not confirmed unfixable given the run length.
 */
s32 TestCollisionNodeAabbOverlap(void *node, void *boxMin, void *boxMax) {
    f32 minSeed = lbl_8029ED5C;
    f32 maxSeed = lbl_8029ED58;
    f32 min[3];
    f32 max[3];

    min[0] = minSeed;
    min[1] = minSeed;
    min[2] = minSeed;
    max[0] = maxSeed;
    max[1] = maxSeed;
    max[2] = maxSeed;

    fn_8012C5C4(node, min, max, minSeed);

    if (!(*(f32 *) ((u8 *) boxMax + 0) < min[0]) &&
        !(*(f32 *) ((u8 *) boxMin + 0) > max[0]) &&
        !(*(f32 *) ((u8 *) boxMax + 4) < min[1]) &&
        !(*(f32 *) ((u8 *) boxMin + 4) > max[1]) &&
        !(*(f32 *) ((u8 *) boxMax + 8) < min[2]) &&
        !(*(f32 *) ((u8 *) boxMin + 8) > max[2])) {
        return 1;
    }

    return 0;
}
