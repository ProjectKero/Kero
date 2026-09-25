#include <dolphin/types.h>
#include "game/FindNearestOctreeNode.h"
#include "game/FindNearestNodeAndStoreResult.h"

/* Real signature confirmed via ground-truth disasm - only reads r3/r4/r5
 * (ctx/point/outDist); no float-register reads at all beyond the
 * pre-set lbl_8029F13C sda21 constant. This project's standing policy
 * is exactly one canonical signature per function - every caller now
 * uses this real 3-arg shape via the shared header (fixed 2026-09-24;
 * several previously used their own wider local externs with dead
 * trailing float args, matching the header's own former WRONG 4-arg
 * declaration - both the header and those callers were bugs). */

extern f32 lbl_8029F13C; /* in/out search-distance sentinel, see game/FindNearestNodeAndCacheResult.c's own extern comment */

/**
 * @note Address: 0x800CB8D8
 * @note Size: 0x98
 * @note Match: 94.74% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap. A sibling
 * of the already-landed game/FindNearestNodeAndCacheResult.c: runs FindNearestOctreeNode's own
 * node search against `point`, pre-loading the out-record's distance
 * field with the `lbl_8029F13C` sentinel first. On success, copies the
 * found node's own leading 4 floats into `ctx`'s own +0x360 sub-record
 * (instead of FindNearestNodeAndCacheResult's shared lbl_80269940 cache), its own kind
 * byte into `ctx+0x370`, and the found distance into `*outDist`,
 * returning 1; returns 0 on failure (`*outDist` left untouched).
 *
 * NonMatching, 7/38 raw_bytes_match word-diffs, same length as retail
 * (0x98/0x98) - the exact same class of sda21-load scheduling tie
 * game/FindNearestNodeAndCacheResult.c's own comment already documents: retail hoists
 * the `lbl_8029F13C` load 6 instructions earlier (right after the
 * prologue's `mflr`, before any of the register-save stores), a plain
 * -O4 scheduling choice. Tried an explicit `sentinel` local to force
 * an earlier load - no effect. Not chased further.
 */
s32 FindNearestNodeAndStoreResult(void *ctx, void *point, f32 *outDist) {
    FoundNodeResult out;

    out.dist = lbl_8029F13C;

    if (FindNearestOctreeNode(ctx, point, &out) != 0) {
        u8 *rec = (u8 *) ctx + 0x360;

        *outDist = out.dist;
        *(f32 *) (rec + 0x0) = *(f32 *) ((u8 *) out.found + 0x0);
        *(f32 *) (rec + 0x4) = *(f32 *) ((u8 *) out.found + 0x4);
        *(f32 *) (rec + 0x8) = *(f32 *) ((u8 *) out.found + 0x8);
        *(f32 *) (rec + 0xC) = *(f32 *) ((u8 *) out.found + 0xC);
        *(u16 *) (rec + 0x10) = out.kind;
        return 1;
    }
    return 0;
}
