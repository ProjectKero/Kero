#include <dolphin/types.h>
#include "game/fn_80012E04.h"

extern f32 lbl_8029CAE0;
extern f32 lbl_8029CAE4;
extern f32 lbl_8029CAE8;
extern void *g_actorManager;

/* Real 5-arg signature confirmed by src/game/TestVerticalProbeVsCollisionNode.c's
 * own definition - matches game/UpdateSwingCorridorMovementState.c's own extern,
 * NOT the stale 7-arg guess in game/UpdateCorridorFallbackSearchMovementState.c/game/UpdateHitReactionMovementState.c. */
extern s32 TestVerticalProbeVsCollisionNode(void *node, void *self, f32 *pos, f32 *out, f32 threshold);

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
extern s32 fn_800B0384(void *dst);

/**
 * @note Address: 0x80012E04
 * @note Size: 0x220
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
 * the gap exceeds `lbl_8029CAE8` in either direction, and always returns
 * 8 (clearing `obj->0x8` first on a miss).
 *
 * Otherwise (no cached node), re-searches via FindNearestNodeAndStoreResult
 * against `g_actorManager`'s own collision tree (defaulting the found
 * distance to `lbl_8029CAE0` on a miss, and setting flag bit 0x10 on a
 * hit), copies `pos`'s own 3 words into a local scratch struct and runs
 * fn_800B0384 against it, OR-ing its own low 2 result bits into the same
 * flag word as a 2-bit "which refinement rule" code. Codes 0/1/2 each
 * independently nudge the search distance (weighted toward either a
 * fixed constant, fn_800B0384's own `+0x24` output field, or a per-actor
 * `+0x24`/`+0x30`-derived threshold vs its own `+0x1C` output field),
 * caching an intermediate word into `obj->0x1C` (the same "hitTrack"
 * slot game/fn_800128F8.c's own doc comment also reads) on 2 of those 3
 * paths; code 3 is not a 4th independent rule but a real retail branch
 * that picks between code 1's and code 2's own shared code depending on
 * which of the 2 output fields is closer to `pos[1]`. A final bias check
 * (identical shape to the `obj->0x8` path above) then adjusts `pos[1]`
 * toward the resulting distance and returns a masked combination of the
 * search-found flag and fn_800B0384's own status bits.
 *
 * NonMatching first pass: every branch/field offset/call argument
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/auto_01_800114F4_text.s), including re-deriving the
 * code-3 shared-branch shape (not a duplicated 4th case). fn_800B0384's
 * own out-struct is kept as a raw-offset scratch buffer - its true field
 * names/purpose are not independently confirmed. Not chased further
 * this pass.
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
        } else {
            *(void **) (objb + 0x8) = NULL;
        }

        return 8;
    }

    {
        s32 flags = 0;
        f32 outDist;
        u8 dst[0x2C]; /* opaque fn_800B0384 in/out scratch - see extern comment above */
        s32 code;

        if (FindNearestNodeAndStoreResult(g_actorManager, pos, &outDist) != 0) {
            flags = 0x10;
        } else {
            outDist = lbl_8029CAE0;
        }

        *(f32 *) (dst + 0x4) = pos[0];
        *(f32 *) (dst + 0x8) = pos[1];
        *(f32 *) (dst + 0xC) = pos[2];
        flags |= fn_800B0384(dst);

        code = flags & 3;

        if (code == 2 || (code == 3 && (*(f32 *) (dst + 0x1C) - pos[1]) < (pos[1] - *(f32 *) (dst + 0x24)))) {
            f32 threshold = pos[1] + *(f32 *) (a + 0x30) - *(f32 *) (a + 0x24);

            if (*(f32 *) (dst + 0x1C) <= threshold) {
                outDist = *(f32 *) (dst + 0x1C) + weight;
                *(u32 *) (objb + 0x1C) = *(u32 *) (dst + 0x20);
            }
        } else if (code == 0) {
            if (outDist > lbl_8029CAE0) {
                outDist += weight;
            }
        } else {
            /* code == 1, or code == 3 falling through to the same rule */
            if (*(f32 *) (dst + 0x24) > outDist) {
                outDist = *(f32 *) (dst + 0x24) + weight;
                *(u32 *) (objb + 0x1C) = *(u32 *) (dst + 0x28);
            } else {
                outDist += weight;
                flags &= ~3;
            }
        }

        if (lbl_8029CAE8 + pos[1] > outDist && outDist > pos[1] - lbl_8029CAE8) {
            pos[1] = outDist;
            return flags;
        }

        return flags & 0x14;
    }
}
