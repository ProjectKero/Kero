#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/fn_800AFFB4.h"
#include "game/ActorManager.h"
#include "game/CollisionNode.h"
#include "game/BuildNodeWorldToLocalMtx.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/TransformPoint.h"
#include "game/AlignedMtx44.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern f32 lbl_8029ED38; /* +FLT_MAX - "no ceiling found yet" sentinel */
extern f32 lbl_8029ED3C; /* 0.0f - edge cross-product sign threshold */
extern f32 lbl_8029ED40; /* -FLT_MAX - "no floor found yet" sentinel */

/* Conservative upper bound on a single convex face's own vertex count -
 * retail reserves this as a fixed-size stack scratch array (real size not
 * independently re-derived from the 0x250-byte frame), sized generously
 * since every real level face is a small polygon (<=12 verts observed). */
#define kMaxFaceVerts 29

/**
 * @note Address: 0x800AFFB4
 * @note Size: 0x3D0
 * @note Match: 66.75% (fuzzy)
 *
 * Real confirmed signature: only `out` is read - the incoming `x` (r4) is
 * overwritten with `g_actorManager` before ever being read, confirmed via
 * this function's own ground-truth disasm (the entry block's `mr r30,r3`
 * happens BEFORE `lwz r4, g_actorManager@sda21`, but r4's incoming value
 * is never otherwise touched). Re-verified independently (2026-09-18) by
 * disassembling real call sites in build/orig_main.dol: e.g.
 * UpdateSwingCorridorMovementState.c's own 0x80019368 call genuinely loads
 * BOTH r4 and r5 right before the `bl` from a dedicated 3-word copy (a
 * real, deliberate 3-arg call), while UpdateYBlendMovementState.c's own
 * 0x8001b998 call only deliberately sets r3/r4 - r5 there is leftover
 * residue from an unrelated preceding store, not a genuine 3rd argument.
 * Since the callee ignores r4 unconditionally, both shapes are harmless.
 *
 * Every real caller across this cluster (game/UpdateCorridorFollowMovementState.c,
 * game/UpdateYWindowMovementState.c, game/fn_80018320.c - all 3 already
 * matching this file's own real 2-arg `(void *out, s32 x)` signature -
 * plus game/UpdateYBlendMovementState.c [2 args, dead 2nd], and
 * game/UpdateSwingRotationMovementState.c/game/UpdateSwingCorridorMovementState.c/
 * game/UpdateCorridorFallbackSearchMovementState.c [each a real, deliberate
 * 3-arg call at that call site]) declares its own extern with a
 * genuinely-K&R-mismatched arg count/type - each caller's own real
 * 2nd/3rd-arg expression is left as-is per this project's established
 * practice for a benign K&R-unchecked-prototype mismatch. This can't be
 * collapsed into one shared ANSI-prototyped header: a real prototype
 * would hard-reject the 3-arg call sites, and trimming their genuinely
 * retail-present 3rd-argument register setup down to 2 args purely to fit
 * one header would regress those NonMatching files away from retail's own
 * real compiled bytes for no functional gain. game/DispatchActorMovementState.c
 * previously also declared this extern (3-arg, wrong `f32` return type)
 * but never actually called it - confirmed dead/unused and removed
 * entirely rather than reconciled.
 *
 * Walks the real `CollisionNode *` list rooted at `g_actorManager->field0x14`
 * (a THIRD, distinct list from `poolNodeListHead`/`field0x18` - see
 * include/game/ActorManager.h's own updated comment; every one of this
 * list's own node fields - `next`/`flags`/`shapeIndex`/`extentMin`/
 * `extentMax`/`pos` - matches the already-confirmed `CollisionNode` shape
 * exactly, cross-checked instruction-by-instruction). For each node,
 * transforms `out+4` (a caller-owned Vec3 input position - the SAME
 * scratch-record aliasing already documented by
 * game/UpdateCorridorFollowMovementState.c's own top comment) into the
 * node's local space (or a plain delta when the node has no rotation),
 * and tests the local X/Z against the node's own footprint AABB
 * (`extentMin.x/extentMax.x`, `extentMin.z/extentMax.z` - Y is NOT
 * tested here, unlike game/TestVerticalProbeVsCollisionNode.c's own AABB test).
 *
 * On an AABB hit, looks up the node's own shape-table entry (SAME
 * `g_actorManager->shapeTable[shapeIndex+1]`-derived pointer as
 * game/TestPointInsideConvexFaceRegion.c's own `entry`) and, if its `+0xc` byte has
 * bit 0 set, walks its `+0x30`-based vertex/plane-normal/polygon-index
 * arrays (same 3-sub-array layout as that file: `arrBase` at `entry+0x30`,
 * a per-FACE plane-normal array at `arrBase + entry->0x20*0xc`, then a
 * variable-length per-face polygon-index-list blob at
 * `normalArray + entry->0x22*0xc`, `entry->0x24` faces total). For each
 * face, tests the local (x,z) point against every edge of that face's own
 * polygon via a 2D cross product (same half-plane convention as
 * game/TestPointInsideConvexFaceRegion.c's own dot-product test: the point
 * must stay on the "inside" side of every edge) while also tracking the
 * nearest vertex (squared XZ distance) as a fallback anchor. The first
 * face where every edge passes computes a ground height via that face's
 * own plane equation (`height = anchor.y - (normal.x*(x-anchor.x) +
 * normal.z*(z-anchor.z)) / normal.y`, anchor = the nearest vertex found),
 * copies the face's own plane-normal Vec3 VERBATIM into `out+0x34/0x38/
 * 0x3c` (confirmed via full instruction cross-check - NOT the computed
 * world-space hit point, which is a separate stack-local temporary the
 * caller never receives; a likely-unread field, but reproduced exactly as
 * retail does it since no landed caller currently touches these bytes),
 * transforms the local (x,height,z) point back to world space (or adds
 * the node's own `pos` directly when unrotated), stores the matching
 * `CollisionNode *` into `out+0x30`, and - critically - RETURNS
 * IMMEDIATELY on this very first (node, face) match found across the
 * WHOLE list (confirmed via the unconditional `b` right after the
 * `out->0x30` store) - so `out+0x1c` (ceiling) and `out+0x24` (floor)
 * can NEVER both be populated by one real call (any caller's own
 * "band == 3" switch case is therefore unreachable dead code from this
 * callee's side, not something to "fix" in those caller files).
 *
 * Whichever of the two the found match's own world height falls into -
 * `<=` the input position's own Y (`out+8`, floor) or `>` it (ceiling) -
 * gets written into `out+0x24`/`out+0x1c` respectively (both against a
 * FLT_MAX/-FLT_MAX "not found" sentinel comparison that's essentially
 * always true for a real height - kept faithfully anyway). If NO node in
 * the whole list produces a match, both fields keep their sentinel
 * values and the function returns 0. Return value is a bitmask: bit 0x1
 * if the floor field was populated, bit 0x2 if the ceiling field was.
 *
 * All 3 Gekko paired-single islands (the initial local-delta subtract,
 * the per-edge cross-product/distance test, and the final world-space
 * reconstruction add) are real SIMD retail code m2c can't decode; the
 * edge/distance one is re-expressed here as plain scalar C fed by a
 * faithful register-level asm extraction of the 2 paired subtracts
 * (mathematically identical, not yet re-verified against a byte-exact
 * retail schedule) rather than a full instruction-for-instruction asm
 * transcription, and the plane-height calc (originally 2 paired loads
 * + ps_mul/ps_madd/ps_sum0) is written as plain scalar loads/arithmetic -
 * both are "right shape first" NonMatching choices, not confirmed-exact
 * codegen. `kMaxFaceVerts` (29) was reverse-derived by shrinking the
 * scratch array until the emitted `subfic r11,r11,-N` prologue constant
 * matched retail's real -0x250 exactly (confirmed 8-byte-alignment
 * dynamic-realignment prologue, same technique as
 * game/TestPointInsideConvexFaceRegion.c's own `mtx` alignment fix) -
 * frame layout is now byte-identical, real fixed count still unconfirmed.
 * 66.75% fuzzy (per `ninja build/GKREB2/report.json`): control flow,
 * field offsets and struct reuse are confirmed correct end-to-end (nearly
 * every real branch/call appears in the SAME order as retail per a full
 * objdiff-cli instruction diff) - the residual is almost entirely
 * register choice, plus one real structural gap: retail keeps the
 * interpolated height alive in a 3rd callee-saved FPR (f29, alongside
 * floor/ceil's f30/f31) across the `BuildNodeLocalToWorldMtx`/
 * `TransformPoint` pair, where this version round-trips it through a
 * stack local instead - promoting it to a genuinely call-spanning local
 * (rather than storing into `hitLocal` before the call) is the likely
 * next lever, not yet tried.
 */
s32 fn_800AFFB4(void *out, s32 unused, s32 x) {
    u8 *o = (u8 *) out;
    CollisionNode *node = g_actorManager->field0x14;
    f32 floorHeight = lbl_8029ED40;
    f32 ceilHeight = lbl_8029ED38;
    s32 result;

    for (; node != NULL; node = node->next) {
        f32 pt[3]; /* pt[0]=local/delta X, pt[2]=local/delta Z; pt[1] never read */

        if (node->flags & COLLISION_NODE_FLAG_ROTATED) {
            AlignedMtx44 mtx;
            BuildNodeWorldToLocalMtx(mtx.m, node);
            TransformPoint(pt, o + 4, mtx.m);
        } else {
            register f32 *a = (f32 *) (o + 4);
            register f32 *b = &node->pos.x;
            register f32 *dst = pt;
            ASM {
                psq_l f3, 0x0(a), 0, 0
                psq_l f1, 0x0(b), 0, 0
                psq_l f2, 0x8(a), 1, 0
                psq_l f0, 0x8(b), 1, 0
                ps_sub f3, f3, f1
                ps_sub f2, f2, f0
                psq_st f3, 0x0(dst), 0, 0
                psq_st f2, 0x8(dst), 1, 0
            }
        }

        if (node->extentMin.x <= pt[0] && node->extentMax.x >= pt[0] &&
            node->extentMin.z <= pt[2] && node->extentMax.z >= pt[2]) {
            u8 *entry = (u8 *) (void *) (s32) *(s32 *) ((u8 *) g_actorManager->shapeTable + (node->shapeIndex + 1) * 8);

            if (*(u8 *) (entry + 0xc) & 1) {
                u8 *arrBase = entry + 0x30;
                u8 *faceNormal = arrBase + *(u16 *) (entry + 0x20) * 0xc;
                u8 *poly = faceNormal + *(u16 *) (entry + 0x22) * 0xc;
                s32 numFaces = *(u16 *) (entry + 0x24);
                s32 faceIdx;

                for (faceIdx = 0; faceIdx < numFaces; faceIdx++) {
                    u16 count = *(u16 *) poly;
                    u16 *idxList = (u16 *) (poly + 2);
                    f32 scratch[kMaxFaceVerts][3];
                    s32 bestIdx = 0;
                    f32 bestDistSq = lbl_8029ED38;
                    s32 aborted = 0;

                    if ((s32) count > 0) {
                        u16 lastIdx = idxList[count - 1];
                        s32 k;

                        *(u32 *) &scratch[count - 1][0] = *(u32 *) (arrBase + lastIdx * 0xc + 0);
                        *(u32 *) &scratch[count - 1][1] = *(u32 *) (arrBase + lastIdx * 0xc + 4);
                        *(u32 *) &scratch[count - 1][2] = *(u32 *) (arrBase + lastIdx * 0xc + 8);

                        for (k = 0; k < (s32) count; k++) {
                            f32 *prev = scratch[(k == 0) ? (count - 1) : (k - 1)];
                            f32 *cur = scratch[k];
                            f32 dPX, dPZ, edgeX, edgeZ, cross, distSq;
                            u16 curIdx = idxList[k];

                            *(u32 *) &cur[0] = *(u32 *) (arrBase + curIdx * 0xc + 0);
                            *(u32 *) &cur[1] = *(u32 *) (arrBase + curIdx * 0xc + 4);
                            *(u32 *) &cur[2] = *(u32 *) (arrBase + curIdx * 0xc + 8);

                            {
                                register f32 *pTest = pt;
                                register f32 *pPrev = prev;
                                register f32 *pCur = cur;
                                register f32 rDPX, rDPZ, rEdgeX, rEdgeZ;
                                ASM {
                                    psq_l f6, 0x8(pTest), 1, 0
                                    psq_l f7, 0x0(pTest), 1, 0
                                    psq_l f1, 0x0(pPrev), 1, 0
                                    psq_l f2, 0x0(pCur), 1, 0
                                    psq_l f0, 0x8(pPrev), 1, 0
                                    ps_sub f7, f7, f1
                                    psq_l f3, 0x8(pCur), 1, 0
                                    ps_sub f2, f2, f1
                                    ps_sub f6, f6, f0
                                    ps_sub f3, f3, f0
                                    fmr rDPX, f7
                                    fmr rEdgeX, f2
                                    fmr rDPZ, f6
                                    fmr rEdgeZ, f3
                                }
                                dPX = rDPX;
                                dPZ = rDPZ;
                                edgeX = rEdgeX;
                                edgeZ = rEdgeZ;
                            }

                            cross = edgeX * dPZ - edgeZ * dPX;
                            if (cross > lbl_8029ED3C) {
                                aborted = 1;
                                break;
                            }

                            distSq = dPX * dPX + dPZ * dPZ;
                            if (distSq < bestDistSq) {
                                bestDistSq = distSq;
                                bestIdx = k;
                            }
                        }
                    }

                    if (!aborted) {
                        f32 *anchor = scratch[bestIdx];
                        f32 nx = *(f32 *) (faceNormal + 0);
                        f32 ny = *(f32 *) (faceNormal + 4);
                        f32 nz = *(f32 *) (faceNormal + 8);
                        f32 h = anchor[1] - (nx * (pt[0] - anchor[0]) + nz * (pt[2] - anchor[2])) / ny;
                        f32 hitLocal[3];
                        f32 worldY;

                        /* Confirmed verbatim: the face's own plane-normal
                         * Vec3, NOT a hit position - see this file's own
                         * top comment. */
                        *(u32 *) (o + 0x34) = *(u32 *) (faceNormal + 0);
                        *(u32 *) (o + 0x38) = *(u32 *) (faceNormal + 4);
                        *(u32 *) (o + 0x3c) = *(u32 *) (faceNormal + 8);

                        hitLocal[0] = pt[0];
                        hitLocal[1] = h;
                        hitLocal[2] = pt[2];

                        if (node->flags & COLLISION_NODE_FLAG_ROTATED) {
                            AlignedMtx44 mtx2;
                            BuildNodeLocalToWorldMtx(mtx2.m, node);
                            TransformPoint(hitLocal, hitLocal, mtx2.m);
                        } else {
                            register f32 *a = hitLocal;
                            register f32 *b = &node->pos.x;
                            register f32 *dst = hitLocal;
                            ASM {
                                psq_l f3, 0x0(a), 0, 0
                                psq_l f1, 0x0(b), 0, 0
                                psq_l f2, 0x8(a), 1, 0
                                psq_l f0, 0x8(b), 1, 0
                                ps_add f3, f3, f1
                                ps_add f2, f2, f0
                                psq_st f3, 0x0(dst), 0, 0
                                psq_st f2, 0x8(dst), 1, 0
                            }
                        }

                        worldY = hitLocal[1];
                        if (worldY <= *(f32 *) (o + 8)) {
                            if (worldY > lbl_8029ED40) {
                                floorHeight = worldY;
                            }
                        } else {
                            if (worldY < lbl_8029ED38) {
                                ceilHeight = worldY;
                            }
                        }

                        *(void **) (o + 0x30) = node;
                        goto found;
                    }

                    poly += (count + 1) * 2;
                    faceNormal += 0xc;
                }
            }
        }
    }

found:
    result = 0;
    *(f32 *) (o + 0x24) = floorHeight;
    if (floorHeight > lbl_8029ED40) {
        result |= 1;
    }
    *(f32 *) (o + 0x1c) = ceilHeight;
    if (ceilHeight < lbl_8029ED38) {
        result |= 2;
    }
    return result;
}
