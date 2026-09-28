#include <dolphin/types.h>
#include "game/fn_80012E04.h"
#include "game/TestVerticalProbeVsCollisionNode.h"
#include "game/fn_800B0384.h"
#include "game/Scene.h"
#include "game/SharedConstants.h"

extern const f32 lbl_8029CAE0;
extern const f32 lbl_8029CAE8;

#include "game/OctreeCollision.h"

/**
 * @note Address: 0x80012E04
 * @note Size: 0x220
 * @note Match: 100% (fuzzy)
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
 * the gap exceeds `lbl_8029CAE8` in either direction, and returns 8. On
 * a miss, it clears `obj->0x8` and falls through into the same re-search
 * block used when no cached node exists at all.
 *
 * The re-search block calls FindNearestNodeAndStoreResult against
 * `g_scene->field0x1C`'s own collision tree, defaulting the found
 * distance to `lbl_8029CAE0` on a miss and OR-ing flag bit 0x10 in on a
 * hit. It copies `pos`'s own 3 words into a local scratch struct and
 * runs fn_800B0384 against it, OR-ing its own low 2 result bits into the
 * same flag word as a 2-bit "which refinement rule" code. Codes 0/1/2
 * each independently nudge the search distance (weighted toward either
 * a fixed constant, the probe's floor height, or a
 * per-actor `+0x24`/`+0x30`-derived threshold vs the probe's ceiling
 * height), caching an intermediate word into `obj->0x1C` (the same
 * "hitTrack" slot game/fn_800128F8.c's own doc comment also reads) on 2
 * of those 3 paths; code 3 is not a 4th independent rule - it branches
 * into code 2's or code 1's own shared code, picked by which of the 2
 * output fields is closer to `pos[1]`. A final bias check (identical
 * shape to the `obj->0x8` path above) then adjusts `pos[1]` toward the
 * resulting distance and returns a masked combination of the
 * search-found flag and fn_800B0384's own status bits.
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
        GroundProbe probe;
        s32 code;
        s32 found;

        found = FindNearestNodeAndStoreResult(g_scene->field0x1C, pos, &outDist);
        if (found == 0) {
            outDist = lbl_8029CAE0;
        }
        if (found != 0) {
            flags = 0x10;
        }

        probe.pos = *(Vec *) pos;
        flags |= fn_800B0384(&probe);

        code = flags & 3;

        switch (code) {
        case 0:
            if (outDist > lbl_8029CAE0) {
                outDist += weight;
            }
            break;
        case 1:
        doCode1:
            if (probe.floorY > outDist) {
                outDist = probe.floorY + weight;
                *(CollisionNode **) (objb + 0x1C) = probe.floorNode;
            } else {
                outDist += weight;
                flags &= ~3;
            }
            break;
        case 2:
        doThreshold:
            {
                f32 threshold = pos[1] + *(f32 *) (a + 0x30) - *(f32 *) (a + 0x24);

                if (probe.ceilY <= threshold) {
                    outDist = probe.ceilY + weight;
                    *(CollisionNode **) (objb + 0x1C) = probe.ceilNode;
                }
            }
            break;
        case 3:
            if ((probe.ceilY - pos[1]) < (pos[1] - probe.floorY)) {
                goto doThreshold;
            }
            goto doCode1;
        }
        if (lbl_8029CAE8 + pos[1] > outDist && outDist > pos[1] - lbl_8029CAE8) {
            pos[1] = outDist;
            return flags;
        }

        return flags & 0x14;
    }
}
