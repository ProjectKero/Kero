#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/Scene.h"
#include "game/FindGroundHeight.h"
#include "game/OctreeCollision.h"
#include "game/fn_800B6FE0.h"
#include "game/FindSurfacesAboveAndBelow.h"
#include "game/TestVerticalProbeVsActor.h"
#include "game/SharedConstants.h"


/**
 * @note Address: 0x80011BA8
 * @note Size: 0x228
 * @note Match: 93.73% (fuzzy)
 *
 * Real signature derived from its own richest caller
 * (game/UpdateHoleCompletionMovementState.c) - see include/game/FindGroundHeight.h's own comment.
 *
 * A ground/ledge-probe classifier: tries a handful of already-existing
 * (still-unclaimed) search helpers against `g_scene->field0x1C`'s
 * collision context, then walks the `Actor` result list returned
 * by `fn_800B6FE0` looking for the highest-Y steppable node
 * (`TestVerticalProbeVsActor`'s own `out[1]`), then runs one more
 * search (`FindSurfacesAboveAndBelow`) whose 3-bit result mask can either return `1`
 * immediately (a hard "hazard" classification) or feed 2 more
 * best-so-far updates. The whole thing funnels into a single running
 * `best` (highest Y value seen) plus `code` (the classification to
 * return), gated at the very end by whether `actor`'s own Y sits in the
 * half-open `[best, best + lbl_8029CAF0)` band - i.e. `code` is only
 * actually returned when `best` is a close, slightly-above match for the
 * actor's current Y; otherwise the whole search reports "no match" (-1).
 *
 * NonMatching first pass - every field offset, branch, and call argument
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/game/FindGroundHeight.s / the retail DOL directly).
 */
s32 FindGroundHeight(void *actor, void *obj, void **hitOut) {
    Actor *self = actor;
    GroundProbe probe;
    f32 best = lbl_8029CAE0;
    s32 code = -1;
    void *candidate;
    Actor *node;
    s32 bits;
    void *ctx;

    probe.pos = self->pos;
    ctx = g_scene->field0x1C;

    candidate = CollectLeavesInBox(ctx, (Vec *) ((u8 *) obj + 0xec), &self->pos);
    if (candidate != NULL) {
        void *hit = FindNearestFaceInLeaves(ctx, candidate, &self->pos, NULL);
        if (hit != NULL && *(f32 *) ((u8 *) hit + 4) < lbl_8029CAD4) {
            code = 5;
        } else {
            /* Real 3-float buffer, not a single f32 - confirmed via this
             * file's own disasm (0x80011C50/0x80011C60: `addi r7,r1,0x18`
             * passes a 0xc-byte stack slot, and only `lfs f0,0x1c(r1)`
             * (offset+4, the Y component) is read back afterward):
             * FindSegmentFaceHitInLeaf (game/OctreeCollision.c) writes a segment hit
             * point (a Vec), not a distance, into this pointer. */
            Vec tmp;
            if (SegmentHitsLeafFaces(ctx, candidate, (Vec *) ((u8 *) obj + 0xec), &self->pos, &tmp) != 0) {
                best = tmp.y;
                code = 0;
            } else if (FindClosestGroundPlane(ctx, candidate, &self->pos, &best) != 0) {
                code = 0;
            }
        }
    }

    node = fn_800B6FE0(actor, &probe.pos, *(f32 *) ((u8 *) obj + 0x80));

    for (; node != NULL; node = node->resultNext) {
        if (node->flags & ACTOR_FLAG_STEPPABLE) {
            f32 out[3];
            if (TestVerticalProbeVsActor(node, actor, &probe.pos.x, out, lbl_8029CAE4) != 0) {
                if (best < out[1]) {
                    if (hitOut != NULL) {
                        *hitOut = node;
                    }
                    best = out[1];
                    code = 3;
                }
            }
        }
    }

    bits = FindSurfacesAboveAndBelow(&probe);

    if (bits & 1) {
        if (best < probe.floorY) {
            best = probe.floorY;
            code = 1;
        }
    }

    if (bits & 2) {
        if (*(f32 *) ((u8 *) obj + 0xf0) >= probe.ceilY) {
            return 1;
        }
    }

    if (bits & 4) {
        if (best < probe.platformY) {
            best = probe.platformY;
            if (probe.platformNode->flags & 0x1000) {
                code = 4;
            } else {
                code = 2;
            }
        }
    }

    if (self->pos.y <= best && self->pos.y + lbl_8029CAF0 > best) {
        return code;
    }

    return -1;
}
