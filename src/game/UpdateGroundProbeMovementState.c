#include <dolphin/types.h>
#include "game/Scene.h"
#include <dolphin/mtx.h>
#include "game/RenderSlotAnim.h"
#include "game/RotatePoint.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/NormalizeVec3Into.h"
#include "game/Vec3NormalizeH.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/CalcProjectileRange.h"
#include "game/fn_8003ED64.h"
#include "game/MTRandomFloat.h"
#include "game/QueryCollisionTreeRange.h"
#include "game/fn_8003E3D4.h"
#include "game/fn_800B32D0.h"
#include "game/fn_800B7328.h"
#include "game/OctreeCollision.h"
#include "game/fn_800224DC.h"
#include "game/StartSceneViewFollow.h"
#include "game/fn_8003E43C.h"
#include "game/fn_800128F8.h"
#include "game/fn_80040FEC.h"
#include "game/SharedConstants.h"
#include "game/PsVec.h"
#include "game/fabsf.h"

extern f32 lbl_8029BC48;
extern const f32 lbl_8029CAD0;
extern const f32 lbl_8029CAE8;
extern const f32 lbl_8029CB08;
extern const f32 lbl_8029CB14;
extern const f32 lbl_8029CB34;
extern const f32 lbl_8029CB38;
extern const f32 lbl_8029CB3C;

/* Still-undecompiled callees OUTSIDE this pass's own scope - signatures
 * inferred strictly from THIS function's own real disasm at each call
 * site (registers actually populated immediately before each `bl`), not
 * independently confirmed against their own bodies. */
#include "game/sweep_800B7C14.h"
/* Real definition (game/AccumulateSweepAgainstFaceRecordList.c) declares
 * its 3rd/4th params as generic void* - this file's own narrower f32*
 * pair here is the semantically correct match, not a disagreement:
 * the definition's own body immediately casts the 3rd param to f32* and
 * does f32*-scaled pointer arithmetic on it (c1+0/c1+1/c1+2), and the
 * 4th param is passed straight through as an opaque address to
 * AccumulateRecordOutput (raw asm byte offsets, works identically
 * either way). Kept the narrower, more accurate local type. */
extern s32 AccumulateSweepAgainstFaceRecordList(void *node, void *actor, f32 *pos, f32 *hitPosOut, f32 threshold);
#include "game/fn_80012E04.h"
extern void RotYToMtx44(Mtx44 mtx, f32 angle, f32 pivot);

/**
 * @note Address: 0x80013E44
 * @note Size: 0xAE4
 * @note Match: 64.07% (fuzzy)
 *
 * Sibling of UpdateCorridorFollowMovementState/UpdateCorridorFollowVariantMovementState/UpdateSwingRotationMovementState (same actor movement/
 * collision cluster filling this whole 0x800114F4-0x80021000 span) -
 * shares their exact collision-dispatch tail verbatim.
 *
 * On entry, if `obj->0x0` bit 0x800 is set, clears bits 0x4810 and
 * fires StartSceneViewFollow(g_scene->0xC, self, 0). Ticks the anim clock
 * (AdvanceAnimTimerAndEvaluate), then scales `obj->0x2C...` (a velocity-shaped vec3) by
 * `lbl_8029CAD0 * dt` into a scratch (`velAccum`, NOT written back to
 * `obj->0x2C` yet). If bit 0x2000 isn't set, computes the midpoint of
 * the current track node into `obj->0x104...` and rotates it to world
 * space. Pushes a sphere moving by `velAccum` from `posAccum =
 * obj->0x104... + self->0x38...` out of the ground octree twice
 * (PushSphereOutOfOctree, radius `obj->0x108`, then `obj->0x80`), each
 * hit adding the push to `velAccum` and subtracting the radius from its Y. Recomputes
 * `posAccum = self->0x38... + velAccum`, then updates
 * `obj->0x2C... += velAccum * ((lbl_8029CAD0*dt) / obj->0x18)` (against
 * `obj->0x2C`'s own ORIGINAL, still-unscaled value) - and if `obj->0x0`
 * bit 0x100 is set (left over from a prior frame's reflection below),
 * damps it by `lbl_8029BC48`.
 *
 * Resets a second accumulator to 0 and, if the pool-node list is
 * non-empty, sweeps the collision tree around `posAccum`
 * (fn_800B7C14/QueryCollisionTreeRange/AccumulateSweepAgainstFaceRecordList),
 * each hit accumulating `hitPos - posAccum` into that accumulator and
 * advancing `posAccum` to the hit position. Looks up the final ground
 * node via FindNearestNodeAndCacheResult: if found, adopts `posAccum` as `self`'s new
 * position, computes a plane-intersection duration from the node's own
 * plane equation, and (if it beats `self->0x3C`) adopts the node as
 * `self`'s new ground normal (`self->0x50...`) and dots
 * `{0,lbl_8029CB14*obj->0x18,0}` against the normal; a dot whose
 * magnitude clears `lbl_8029CB08` projects a purely-vertical
 * reference vector onto the ground plane into `obj->0x6C.../0x74`,
 * scaling `obj->0x70` by `lbl_8029CAE8` if still positive, and sets
 * `obj->0x0` bit 0x100. If `obj->0x114`'s high byte reads 0x400 (no
 * ground found) and the leftover velocity is tiny (or the terminal
 * value 0x7F), or bit 0x100 was set and the accumulated slide distance
 * (ComputeDistance3D) exceeds threshold, fires fn_800128F8 or spawns a
 * hit-reaction node (CalcProjectileSpeed duration, fn_80040FEC probe,
 * fn_8003ED64 spawn, fn_800224DC event 0xA) exactly like
 * UpdateCorridorFollowMovementState's own corridor-advance block.
 *
 * When a ground node is adopted, the tangent frame at self+0x44/+0x5c is
 * re-derived from the new normal (two cross products, each normalized), and
 * the slide result is offset by the sweep accumulator. The travel direction
 * across the ground (self position minus obj+0xec, Y flattened) is stored
 * at obj+0xf8, flipped when it runs against the tangent. The plane
 * intersection height is written into posAccum.y before fn_80012E04 sees it.
 *
 * NonMatching: control flow/field offsets/call arguments cross-checked
 * against ground-truth disasm; the remaining gap is register allocation and
 * the order of the sweep-accumulator vector math.
 *
 * REAL BUG found and fixed (scattered-extern disagreement audit): the
 * hit-reaction fn_80040FEC call had a spurious 4th argument
 * (`*(f32 *) (self + 0x38)`) that doesn't exist in retail - disasm at
 * this exact call site shows only r3/r4/r5 set immediately before the
 * `bl` (marker, marker+0x54, 0); the register a 4th arg would occupy
 * (r6) was already consumed by the preceding `marker->0x18 = self->0x38`
 * store and never reloaded for the call. Matches fn_80040FEC's real
 * 3-arg header (include/game/fn_80040FEC.h) and its other, already-
 * correct 3-arg call sites project-wide.
 */
void UpdateGroundProbeMovementState(void *arg0, void *arg1, f32 farg0) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;
    Vec velAccum;
    f32 scale;

    if (*(u32 *) (obj + 0) & 0x800) {
        *(u32 *) (obj + 0) &= ~0x4810;
        StartSceneViewFollow(g_scene->activeView, arg0, 0);
    }

    AdvanceAnimTimerAndEvaluate(arg0, farg0);
    scale = lbl_8029CAD0 * farg0;

    ScaleVec(&velAccum, (Vec *) (obj + 0x2c), scale);

    if (!(*(u32 *) (obj + 0) & 0x2000)) {
        u8 *node = *(u8 **) (*(u8 **) (obj + 0xd0) + 4);

        *(u32 *) (obj + 0) |= 0x2000;

        MidpointVec((Vec *) (obj + 0x104), (Vec *) node, (Vec *) (node + 0x10));
        {
            Mtx44 mtx;
            BuildNodeLocalToWorldMtx(mtx, arg0);
            RotatePoint(obj + 0x104, obj + 0x104, mtx);
        }
    }

    {
        Vec posAccum;
        Vec push;

        AddVec(&posAccum, (Vec *) (obj + 0x104), (Vec *) (self + 0x38));

        if (PushSphereOutOfOctree(g_scene->field0x1C, &posAccum, &velAccum, &push, *(f32 *) (obj + 0x108)) != 0) {
            AddVec(&velAccum, &velAccum, &push);
            velAccum.y -= *(f32 *) (obj + 0x108);
        }

        if (PushSphereOutOfOctree(g_scene->field0x1C, &posAccum, &velAccum, &push, *(f32 *) (obj + 0x80)) != 0) {
            AddVec(&velAccum, &velAccum, &push);
            velAccum.y -= *(f32 *) (obj + 0x80);
        }

        AddVec(&posAccum, (Vec *) (self + 0x38), &velAccum);

        ScaleAddVec((Vec *) (obj + 0x2c), (Vec *) (obj + 0x2c), scale / *(f32 *) (obj + 0x18), &velAccum);

        if (*(u32 *) (obj + 0) & 0x100) {
            ScaleVec((Vec *) (obj + 0x2c), (Vec *) (obj + 0x2c), lbl_8029BC48);
        }

        push.x = lbl_8029CAD4;
        push.y = lbl_8029CAD4;
        push.z = lbl_8029CAD4;

        {
            u8 *pool = (u8 *) g_scene->field0x2C[0];
            CollisionNode *face = NULL;

            if (pool != NULL && *(u32 *) (pool + 8) != 0) {
                f32 dvec[3];
                f32 rangeOut[3];
                /* fn_800B7C14's return (radius) is intentionally unused: its
                 * value is real (drives dvec/the query box via side effect),
                 * but ground-truth disasm at this call site confirms
                 * QueryCollisionTreeRange's real prototype takes only 4 args
                 * (see its own header/definition) - the compiled leftover in
                 * f1 just happens to still be there going into the next
                 * `bl` since nothing else touches a float register in
                 * between, not a genuine 5th parameter. Verified via
                 * rawdiff after removing the phantom arg: no regression. */
                fn_800B7C14((f32 *) arg0, dvec, lbl_8029CAE4);

                face = QueryCollisionTreeRange(*(void **) (pool + 8), dvec, rangeOut, 0);

                while (face != NULL) {
                    f32 hitPos[3];

                    if (AccumulateSweepAgainstFaceRecordList(face, arg0, &posAccum.x, hitPos, *(f32 *) (obj + 0x80)) != 0) {
                        push.x += hitPos[0] - posAccum.x;
                        push.y += hitPos[1] - posAccum.y;
                        push.z += hitPos[2] - posAccum.z;
                        posAccum.x = hitPos[0];
                        posAccum.y = hitPos[1];
                        posAccum.z = hitPos[2];
                    }
                    face = face->resultNext;
                }
            }
        }

        {
            u8 *hit = FindNearestNodeAndCacheResult(g_scene->field0x1C, &posAccum);

            *(u32 *) (obj + 0) &= ~0x100;
            *(f32 *) (obj + 0x6c) = lbl_8029CAD4;
            *(f32 *) (obj + 0x70) = lbl_8029CAD4;
            *(f32 *) (obj + 0x74) = lbl_8029CAD4;

            if (hit != NULL) {
                *(Vec *) (self + 0x38) = posAccum;

                posAccum.y = -(*(f32 *) (hit + 0xC) + ((*(f32 *) (hit + 0) * posAccum.x) + (*(f32 *) (hit + 8) * posAccum.z))) / *(f32 *) (hit + 4);

                if (fn_80012E04(arg0, arg1, &posAccum.x, *(f32 *) (obj + 0x9c)) == 0x10) {
                    *(u16 *) (obj + 0x114) = *(u16 *) ((u8 *) g_scene->field0x1C + 0x370);
                } else {
                    *(u16 *) (obj + 0x114) = 0;
                }

                if (posAccum.y > *(f32 *) (self + 0x3c)) {
                    Vec k;
                    f32 dot;

                    *(Vec *) (self + 0x38) = posAccum;
                    *(Vec *) (self + 0x50) = *(Vec *) (hit + 0);

                    /* Re-derive the tangent frame from the new ground normal. */
                    CrossVec((Vec *) (self + 0x50), (Vec *) (self + 0x5c), (Vec *) (self + 0x44));
                    NormalizeVec3(self + 0x44);
                    CrossVec((Vec *) (self + 0x44), (Vec *) (self + 0x50), (Vec *) (self + 0x5c));
                    NormalizeVec3(self + 0x5c);

                    k.x = lbl_8029CAD4;
                    k.y = lbl_8029CB14 * *(f32 *) (obj + 0x18);
                    k.z = lbl_8029CAD4;

                    dot = DotVec(&k, (Vec *) (self + 0x50));

                    if (fabsf(dot) > lbl_8029CB08) {
                        *(f32 *) (obj + 0x6c) = k.x - *(f32 *) (self + 0x50) * dot;
                        *(f32 *) (obj + 0x70) = k.y - *(f32 *) (self + 0x54) * dot;
                        *(f32 *) (obj + 0x74) = k.z - *(f32 *) (self + 0x58) * dot;

                        if (*(f32 *) (obj + 0x70) > lbl_8029CAD4) {
                            *(f32 *) (obj + 0x70) *= lbl_8029CAE8;
                        }
                        *(u32 *) (obj + 0) |= 0x100;
                    }
                } else {
                    *(f32 *) (obj + 0x6c) = lbl_8029CAD4;
                    *(f32 *) (obj + 0x70) = lbl_8029CB14 * *(f32 *) (obj + 0x18);
                    *(f32 *) (obj + 0x74) = lbl_8029CAD4;
                }

                AddVecInPlace((Vec *) (obj + 0x6c), &push);

                /* Travel direction across the ground, flipped when it runs against the tangent. */
                {
                    Vec dir;

                    SubVecXZ(&dir, (Vec *) (self + 0x38), (Vec *) (obj + 0xec));
                    if (NormalizeVec3(&dir) > lbl_8029CB08) {
                        if (DotVec(&dir, (Vec *) (self + 0x5c)) < lbl_8029CAD4 && *(f32 *) (obj + 0xa4) < lbl_8029CAD4) {
                            *(f32 *) (obj + 0xf8) = -dir.x;
                            *(f32 *) (obj + 0xfc) = -dir.y;
                            *(f32 *) (obj + 0x100) = -dir.z;
                        } else {
                            *(Vec *) (obj + 0xf8) = dir;
                        }
                    }
                }
            } else {
                *(u16 *) (obj + 0x114) = 0x8000;
            }
        }

        *(s32 *) (obj + 0xac) = *(s32 *) (obj + 0x2c);
        *(s32 *) (obj + 0xb0) = *(s32 *) (obj + 0x30);
        *(s32 *) (obj + 0xb4) = *(s32 *) (obj + 0x34);

        if ((*(u16 *) (obj + 0x114) & 0xff00) == 0x400) {
            f32 speedSq = *(f32 *) (obj + 0x2c) * *(f32 *) (obj + 0x2c) + *(f32 *) (obj + 0x34) * *(f32 *) (obj + 0x34);
            if ((speedSq < lbl_8029CB08) &&
                (*(f32 *) (obj + 0x2c) * *(f32 *) (obj + 0x2c) + *(f32 *) (obj + 0x30) * *(f32 *) (obj + 0x30) < lbl_8029CB3C)) {
                fn_800128F8(arg0, arg1);
            } else if ((s8) (u8) *(u16 *) (obj + 0x114) == 0x7F) {
                fn_800128F8(arg0, arg1);
            }
        } else if (*(u32 *) (obj + 0) & 0x100) {
            f32 dist3D = ComputeDistance3D((f32 *) (obj + 0x2c)) / lbl_8029CB34;
            if (dist3D > lbl_8029CAE4) {
                dist3D = lbl_8029CAE4;
            }
            /* Retail tests the absolute value of the 0.0 constant here (f25 is loaded from
             * lbl_8029CAD4), so this jitter never fires. */
            if (fabsf(lbl_8029CAD4) > lbl_8029CB08) {
                Mtx44 mtx;
                RotYToMtx44(mtx, lbl_8029CAD0 * (MTRandomFloat() - lbl_8029CAE8), lbl_8029CAE8);
                RotatePoint(obj + 0xf8, obj + 0xf8, mtx);
            }
            {
                u8 *marker = *(u8 **) (obj + 0x110);
                f32 dur = MTRandomFloat();

                *(f32 *) (marker + 0xc) = lbl_8029CB38;
                *(f32 *) (marker + 0) = CalcProjectileSpeed((lbl_8029CAD0 * dist3D * dur) + lbl_8029CAE4, lbl_8029CB38, *(f32 *) (obj + 0x18));
                *(f32 *) (marker + 0x24) = *(f32 *) (obj + 0xf8);
                *(f32 *) (marker + 0x28) = *(f32 *) (obj + 0xfc);
                *(f32 *) (marker + 0x2c) = *(f32 *) (obj + 0x100);
                *(f32 *) (marker + 0x18) = *(f32 *) (self + 0x38);
                *(f32 *) (marker + 0x1c) = *(f32 *) (self + 0x3c);
                *(f32 *) (marker + 0x20) = *(f32 *) (self + 0x40);
                *(f32 *) (marker + 0x8c) = lbl_8029CAD4;

                if (fn_80040FEC(marker, marker + 0x54, 0) != 0) {
                    fn_8003ED64((MotionSweep *) marker);
                    *(u16 *) (marker + 0x7e) = 0;
                    fn_800224DC(arg0, 0xA);
                } else {
                    fn_800128F8(arg0, arg1);
                }
            }
        }
    }

    if (!(*(u32 *) (obj + 0) & 0x2000)) {
        u8 *node = *(u8 **) (*(u8 **) (obj + 0xd0) + 4);

        *(u32 *) (obj + 0) |= 0x2000;

        MidpointVec((Vec *) (obj + 0x104), (Vec *) node, (Vec *) (node + 0x10));
        {
            Mtx44 mtx;
            BuildNodeLocalToWorldMtx(mtx, arg0);
            RotatePoint(obj + 0x104, obj + 0x104, mtx);
        }
    }

    {
        u8 *hitNode = NULL;
        f32 vecB[3];
        u8 st[0x30];

        AddVec((Vec *) (st + 0x10), (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
        AddVec((Vec *) (st + 0x1c), (Vec *) (obj + 0xec), (Vec *) (obj + 0x104));
        vecB[0] = *(f32 *) (st + 0x1c);
        vecB[1] = *(f32 *) (st + 0x20);
        vecB[2] = *(f32 *) (st + 0x24);

        if (fn_800B7328(arg0, st + 0x8, st + 0x1c, st + 0x10, *(f32 *) (obj + 0x80), vecB[2], vecB[0]) != 0) {
            u8 kind = *(u8 *) ((u8 *) *(void **) (st + 0x8) + 0x16);

            switch (kind) {
            case 12: {
                s32 r = fn_8003E43C(*(void **) (st + 0x8), self, self + 0x38);
                u8 sub = *(u8 *) ((u8 *) *(void **) (st + 0x8) + 0x17);
                if (!((sub == 2 || sub == 0x13) && r == 2)) {
                    hitNode = *(u8 **) (st + 0x8);
                }
                break;
            }
            case 4:
                fn_8003E3D4(*(void **) (st + 0x8), self, self + 0x38);
                hitNode = *(u8 **) (st + 0x8);
                break;
            default:
                hitNode = *(u8 **) (st + 0x8);
                break;
            }
        }

        if (hitNode != NULL) {
            u8 state = *(u8 *) (obj + 0x7a);
            s32 skip = (state == 8 || state == 7);

            if (!skip && ((*(s32 *) (hitNode + 0x10) & 0x200104) == 4)) {
                *(void **) (obj + 4) = hitNode;

                if (!(*(u32 *) (obj + 0) & 0x2000)) {
                    u8 *node2 = *(u8 **) (*(u8 **) (obj + 0xd0) + 4);

                    *(u32 *) (obj + 0) |= 0x2000;

                    MidpointVec((Vec *) (obj + 0x104), (Vec *) node2, (Vec *) (node2 + 0x10));
                    {
                        Mtx44 mtx2;
                        BuildNodeLocalToWorldMtx(mtx2, arg0);
                        RotatePoint(obj + 0x104, obj + 0x104, mtx2);
                    }
                }

                AddVec((Vec *) (st + 0x28), (Vec *) (obj + 0x104), (Vec *) (self + 0x38));
                {
                    Vec vecC;

                    AddVec(&vecC, (Vec *) (obj + 0xec), (Vec *) (obj + 0x104));
                    fn_800B32D0(hitNode, arg0, &vecC, st + 0x28, *(f32 *) (obj + 0x80), vecC.z, vecC.x);
                }

                fn_800224DC(arg0, 0x17);
            }
        }
    }
}
