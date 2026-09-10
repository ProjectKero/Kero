#include <dolphin/types.h>

/* fn_8012C5C4's real, confirmed signature (game/fn_8012C5C4.c, TRUE 100%
 * 2026-09-10): 3-arg (void *node, void *outMin, void *outMax). The prior
 * local extern here declared a spurious 4th `radius` parameter - the real
 * disasm never sets up a 4th argument register for this call at all
 * (confirmed via a fresh diff after fn_8012C5C4 landed). */
extern void fn_8012C5C4(void *node, f32 *outMin, f32 *outMax);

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
 * UPDATED 2026-09-10 (now that fn_8012C5C4 is independently TRUE 100%):
 * fixed 2 real bugs found via a fresh diff - (1) the local extern's 4th
 * `radius` parameter was spurious, the real disasm never sets up a 4th
 * argument register for this call at all (fn_8012C5C4's real signature is
 * the confirmed 3-arg form); (2) the early-return `if (...) return 1;
 * return 0;` shape didn't match retail's speculative-false structure -
 * retail sets r3=0 right after the fn_8012C5C4 call, before any of the 6
 * comparisons, and every failing comparison branches straight to the
 * epilogue reusing that r3=0, falling through to `li r3,1` only on full
 * success; rewritten as `s32 result = 0; if (...) result = 1; return
 * result;` to match. raw_bytes_match: 41 -> 15 real diffs (200 vs
 * retail's 200 bytes now, was 204). Sole remaining residual: retail loads
 * both seed constants (`lfs f1, lbl_8029ED5C@sda21` / `lfs f0,
 * lbl_8029ED58@sda21`) immediately after the prologue, ahead of every
 * other computation, with f1=minSeed/f0=maxSeed; this compile loads them
 * just before their first use with the opposite register assignment
 * (f0=minSeed/f1=maxSeed) - tried reordering both the `minSeed`/`maxSeed`
 * declarations and the `min[]`/`max[]` fill statements, neither changed
 * the generated code. Same class as the pre-existing decomp-permuter run
 * (~5500 iterations, best score 120 vs base 280, no exact match) - not
 * chased further this pass.
 */
s32 TestCollisionNodeAabbOverlap(void *node, void *boxMin, void *boxMax) {
    f32 minSeed = lbl_8029ED5C;
    f32 maxSeed = lbl_8029ED58;
    f32 min[3];
    f32 max[3];
    s32 result;

    min[0] = minSeed;
    min[1] = minSeed;
    min[2] = minSeed;
    max[0] = maxSeed;
    max[1] = maxSeed;
    max[2] = maxSeed;

    fn_8012C5C4(node, min, max);

    result = 0;
    if (!(*(f32 *) ((u8 *) boxMax + 0) < min[0]) &&
        !(*(f32 *) ((u8 *) boxMin + 0) > max[0]) &&
        !(*(f32 *) ((u8 *) boxMax + 4) < min[1]) &&
        !(*(f32 *) ((u8 *) boxMin + 4) > max[1]) &&
        !(*(f32 *) ((u8 *) boxMax + 8) < min[2]) &&
        !(*(f32 *) ((u8 *) boxMin + 8) > max[2])) {
        result = 1;
    }

    return result;
}
