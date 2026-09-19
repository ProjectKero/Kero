#include <dolphin/types.h>
#include "game/fn_80012E04.h"
#include "game/TestVerticalProbeVsCollisionNode.h"
#include "game/fn_800B0384.h"
#include "game/ActorManager.h"

extern f32 lbl_8029CAE0;
extern f32 lbl_8029CAE4;
extern f32 lbl_8029CAE8;

/* Real 3-arg s32-return signature confirmed by src/game/FindNearestNodeAndStoreResult.c's
 * own definition - matches game/UpdateSwingCorridorMovementState.c's own extern, NOT
 * include/game/FindNearestNodeAndStoreResult.h's own stale 4-arg void guess
 * (unused even by that function's own .c file). */
extern s32 FindNearestNodeAndStoreResult(void *tree, void *pos, f32 *out);

/* Still-undecompiled callee, out of this pass's scope - real disasm at
 * this call site passes only 1 argument: a local 0x2C-byte scratch
 * struct whose own +0x4/+0x8/+0xC fields are pre-filled with `pos`'s
 * own 3 words before the call, and whose own +0x1C/+0x20/+0x24/+0x28
 * fields are read back immediately after (so the callee must fill
 * those in) - kept as an opaque raw-offset scratch buffer, same
 * approach as game/UpdateCorridorFollowVariantMovementState.c's own documented
 * fn_8012B7E4 out-struct. */

/**
 * @note Address: 0x80012E04
 * @note Size: 0x220
 * @note Match: 85.53% (fuzzy)
 *
 * Ground-probe "adopt/refine the actor's real Y position at `pos`"
 * helper shared by this whole ground/ledge-probe + swing-corridor
 * cluster (game/UpdateGroundLedgeProbeMovementState.c/game/DispatchActorMovementState.c/
 * game/UpdateHoleCompletionMovementState.c/game/UpdateSwingCorridorMovementState.c all call it as
 * `fn_80012E04(actor, obj, pos, weight)`).
 *
 * If `obj->0x8` (a cached collision-node pointer) is set, runs
 * TestVerticalProbeVsCollisionNode against `pos`; on a hit, blends
 * `pos[1]` (Y) toward the probe's own found height by `weight` whenever
 * the gap exceeds `lbl_8029CAE8` in either direction, and returns 8. On a
 * MISS (real disasm-confirmed structural fix - a prior pass wrongly
 * assumed this path also always returns 8), it only clears `obj->0x8` and
 * falls through into the very same re-search block used when no cached
 * node exists at all - it does NOT return early.
 *
 * The re-search block calls FindNearestNodeAndStoreResult against
 * `g_actorManager->field0x1C`'s own collision tree (another real
 * disasm-confirmed fix - a prior pass passed `g_actorManager` itself
 * instead of its `field0x1C` sub-pointer, the exact convention every
 * other caller of FindNearestNodeAndStoreResult project-wide already
 * uses), defaulting the found distance to `lbl_8029CAE0` on a miss and
 * OR-ing flag bit 0x10 in on a hit (compiled as two independent `if`s on
 * the same found/not-found result, not an if/else - matches retail's own
 * two separate `cmpwi`s). It then raw-word-copies `pos`'s own 3 words
 * into a local scratch struct (retail does this via `lwz`/`stw`, not
 * `lfs`/`stfs`) and runs fn_800B0384 against it, OR-ing its own low 2
 * result bits into the same flag word as a 2-bit "which refinement rule"
 * code. Codes 0/1/2 each independently nudge the search distance
 * (weighted toward either a fixed constant, fn_800B0384's own `+0x24`
 * output field, or a per-actor `+0x24`/`+0x30`-derived threshold vs its
 * own `+0x1C` output field), caching an intermediate word into
 * `obj->0x1C` (the same "hitTrack" slot game/fn_800128F8.c's own doc
 * comment also reads) on 2 of those 3 paths; code 3 is not a 4th
 * independent rule - it's a real retail `goto` into code 2's or code 1's
 * own already-emitted code (a genuine branch-target share, confirmed via
 * disasm: `blt`/`b` land exactly on code 2's/code 1's block addresses,
 * not a re-emitted duplicate), picked by which of the 2 output fields is
 * closer to `pos[1]`. A final bias check (identical shape to the
 * `obj->0x8` path above) then adjusts `pos[1]` toward the resulting
 * distance and returns a masked combination of the search-found flag and
 * fn_800B0384's own status bits.
 *
 * fn_800B0384's own out-struct is kept as a raw-offset scratch buffer -
 * its true field names/purpose are not independently confirmed.
 */
s32 fn_80012E04(void *actor, void *obj, f32 *pos, f32 weight) {
    u8 *a = (u8 *) actor;
    u8 *objb = (u8 *) obj;
    void *node = *(void **) (objb + 0x8);

    if (node != NULL) {
        f32 out[3];

        if (TestVerticalProbeVsCollisionNode(node, actor, pos, out, lbl_8029CAE4) != 0) {
            if (lbl_8029CAE8 + pos[1] > out[1] && out[1] > pos[1] - lbl_8029CAE8) {
                pos[1] = out[1] + weight;
            }
            return 8;
        }

        *(void **) (objb + 0x8) = NULL;
        /* falls through to the re-search below, same as node == NULL */
    }

    {
        s32 flags = 0;
        f32 outDist;
        u8 dst[0x2C]; /* opaque fn_800B0384 in/out scratch - see extern comment above */
        s32 code;
        s32 found;

        found = FindNearestNodeAndStoreResult(g_actorManager->field0x1C, pos, &outDist);
        if (found == 0) {
            outDist = lbl_8029CAE0;
        }
        if (found != 0) {
            flags = 0x10;
        }

        *(u32 *) (dst + 0x4) = *(u32 *) &pos[0];
        *(u32 *) (dst + 0x8) = *(u32 *) &pos[1];
        *(u32 *) (dst + 0xC) = *(u32 *) &pos[2];
        flags |= fn_800B0384(dst);

        code = flags & 3;

        if (code == 2) {
            goto doThreshold;
        } else if (code == 3) {
            if ((*(f32 *) (dst + 0x1C) - pos[1]) < (pos[1] - *(f32 *) (dst + 0x24))) {
                goto doThreshold;
            }
            goto doCode1;
        } else if (code == 0) {
            if (outDist > lbl_8029CAE0) {
                outDist += weight;
            }
        } else {
        doCode1:
            if (*(f32 *) (dst + 0x24) > outDist) {
                outDist = *(f32 *) (dst + 0x24) + weight;
                *(u32 *) (objb + 0x1C) = *(u32 *) (dst + 0x28);
            } else {
                outDist += weight;
                flags &= ~3;
            }
        }
        goto doTail;

    doThreshold:
        {
            f32 threshold = pos[1] + *(f32 *) (a + 0x30) - *(f32 *) (a + 0x24);

            if (*(f32 *) (dst + 0x1C) <= threshold) {
                outDist = *(f32 *) (dst + 0x1C) + weight;
                *(u32 *) (objb + 0x1C) = *(u32 *) (dst + 0x20);
            }
        }

    doTail:
        if (lbl_8029CAE8 + pos[1] > outDist && outDist > pos[1] - lbl_8029CAE8) {
            pos[1] = outDist;
            return flags;
        }

        return flags & 0x14;
    }
}
