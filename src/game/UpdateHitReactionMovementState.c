#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/UpdateHitReactionMovementState.h"
#include "game/Vec3NormalizeH.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/RotatePoint.h"
#include "game/fn_800224DC.h"
#include "game/fn_80040FEC.h"
#include "game/fn_8003ED64.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/SwitchAnimChannel.h"
#include "game/fn_80026D7C.h"
#include "game/GroundProbeAsm.h"
#include "game/BuildRotationMatrices.h"
#include "game/TransformAndNormalizeVectors.h"
#include "game/MaybeFinishHitReaction.h"
#include "game/fn_8004D4B8.h"
#include "game/fn_8003E3D4.h"
#include "game/fn_800B7328.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/TestVerticalProbeVsCollisionNode.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern void *g_currentSaveSlot;
extern const f32 kHalf;
extern u8 lbl_8029BC4C;
extern f32 lbl_8029CAE4;
extern f32 lbl_8029CB08;
extern f32 lbl_8029CB0C;
extern f32 lbl_8029CB1C;
extern f32 lbl_8029CB20;
extern u8 lbl_80166450[0x28];

extern s32 fn_8003E43C(void *a, void *b);

/* Still-undecompiled callees outside this pass's own scope - signatures
 * inferred from THIS function's own real disasm at each call site. */
extern s32 TestPointVsCollisionNode(void *self, void *node, void *outPos, f32 threshold);
/* game/GetIndexedElementPtr.h's real u32 index param regresses this
 * file's own codegen elsewhere (a register-allocation ripple, not a
 * logic difference - 74.76% -> 74.46% fuzzy when tried) despite this
 * call site only ever passing a non-negative s32 loop index; kept
 * local rather than including the shared header. */
extern void *MaybeGetIndexedElementPtr(void *base, s32 index);
extern void fn_8012B7E4(void *actor, s32 kind, void *record, void *outA, s32 zero); /* real 5-arg call confirmed at both call sites - the extra 2 GPRs m2c saw at one site are leftover node-copy registers, not real args */
extern f32 fn_801405A4(void); /* see game/UpdateCorridorFallbackSearchMovementState.c's own doc comment for this implicit-argument gap */
/* real 3-arg signature (game/BuildRotationMatrices.c) - both call sites below were missing this real 3rd argument entirely */

/**
 * @note Address: 0x8001EF20
 * @note Size: 0xB4C
 * @note Match: 74.05%
 *
 * "Hit reaction" state handler for this cluster - unlike its siblings
 * (game/UpdateGroundLedgeProbeMovementState.c/UpdateCorridorGroundNormalMovementState.c/UpdateCorridorFallbackSearchMovementState.c), this one never
 * probes the ground/ledge search helpers directly; it instead dispatches
 * on the movement record's own `+0xBC` sub-state:
 * - 0: waits for `+0x10` (an accumulated timer) to reach `+0x14`, then
 *   ends the reaction (SwitchAnimChannel(0x17)), clears the corridor-follow
 *   flag bits, and spawns a fade-out trail marker from the corridor's
 *   own `+0x110` marker record (same fn_80040FEC/fn_8003ED64 shape as
 *   game/DrawChampionAimRibbon.c's own trail-ribbon spawn).
 * - 5 or 23: once `+0xB8` clears a threshold, advances the corridor
 *   cursor (same `+0x110` track descriptor as this cluster's other
 *   members) and either searches nearby track nodes for a hit reaction
 *   partner (`MaybeGetIndexedElementPtr` + `TestPointVsCollisionNode`/
 *   `TestVerticalProbeVsCollisionNode`, same shape as
 *   game/UpdateCorridorFallbackSearchMovementState.c's own fallback search) or, once no partner is
 *   found, ticks a marker record (fn_8012B7E4/ComputeNormalizedDelta) and - once
 *   `+0x3c` clears `+0xF0` - finishes the hit reaction on the cached
 *   `+4` hit node (MaybeInvokeMarkerCallbackB/MaybeFinishHitReaction),
 *   bumping the current save slot's own hit-reaction counter
 *   (`+0x8E`, capped at 0x32) and firing `fn_80026D7C(0x12)` once it
 *   saturates.
 * - default: re-derives the actor's own lean/normal fields via the
 *   shared "rotate a tangent through a basis" idiom (GroundProbeAsm.h),
 *   independent copy of the same computation game/UpdateCorridorGroundNormalMovementState.c/
 *   UpdateCorridorFallbackSearchMovementState.c already have.
 *
 * At the very end, unconditionally forwards the movement record's own
 * cached `+4` hit node to fn_8004D4B8 if it's still a live "kind 12,
 * sub 3" node and the `+0x10` "already forwarded" flag isn't set yet.
 *
 * NonMatching first pass, 74.8% fuzzy: every field offset, branch, and call argument
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/game/UpdateHitReactionMovementState.s) via m2c plus a full manual
 * disasm read; not byte-tuned given the function's size - see
 * game/UpdateGroundLedgeProbeMovementState.c's own doc comment for the class of residual
 * expected, and game/UpdateCorridorFallbackSearchMovementState.c's own for the fn_801405A4 implicit-
 * argument gap (2 independent instances here, `fn_801405A4()`'s own
 * return value still can't be forced register-resident through
 * portable C).
 *
 * 2026-09-10: fixed a real K&R-short-call bug (same as game/UpdateCorridorFallbackSearchMovementState.c,
 * see its own comment for the full account) at both of this file's own
 * `AxisAngleToMtx44` call sites - each was missing its real 3rd argument
 * (`angle`), silently relying on register-liveness for it; fixed to
 * capture `fn_801405A4()`'s own return value and forward it explicitly.
 *
 * 2026-09-18: fixed the same dropped-args bug as
 * game/UpdateCorridorFallbackSearchMovementState.c's own 2026-09-18 fix
 * (see its comment for the full ground-truth-disasm account): this
 * file's own `TestVerticalProbeVsCollisionNode(...)` call carried 2 dead
 * extra trailing float args the real 5-arg function never reads. Dropped
 * them.
 */
void UpdateHitReactionMovementState(void *arg0, void *arg1, f32 farg0) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;
    void *cachedHit = *(void **) (obj + 4);

    *(s32 *) (obj + 0x1C) = 0;
    *(s32 *) (obj + 8) = 0;
    {
        s32 flags = *(s32 *) (obj + 0);
        if (flags & 0x800) {
            *(s32 *) (obj + 0) = flags & ~0x810;
        }
    }

    switch (*(s32 *) (obj + 0xBC)) {
    case 0:
        AdvanceAnimTimerAndEvaluate(arg0, farg0);
        *(f32 *) (obj + 0x10) = *(f32 *) (obj + 0x10) + farg0;
        if (*(f32 *) (obj + 0x10) >= *(f32 *) (obj + 0x14)) {
            u8 *marker;

            SwitchAnimChannel(arg0, 0x17);
            *(s32 *) (obj + 0) &= ~3;

            marker = *(u8 **) (obj + 0x110);
            {
                s32 x = *(s32 *) (marker + 0x24);
                *(s32 *) (obj + 0xF8) = x;
                *(s32 *) (obj + 0xFC) = *(s32 *) (marker + 0x28);
                *(s32 *) (obj + 0x100) = *(s32 *) (marker + 0x2C);

                if (fn_80040FEC(marker, marker + 0x54, 0) == 0) {
                    SwitchAnimChannel(arg0, 4);
                } else {
                    fn_8003ED64(marker);
                }
            }
            *(u16 *) (marker + 0x7E) = 0;
            *(s32 *) (obj + 0) |= 0x40000004;
        }
        break;

    case 5:
    case 23:
        if (*(u32 *) (obj + 0xB8) >= 0xE9U) {
            u8 *track = *(u8 **) (obj + 0x110);
            u8 *trackDesc = *(u8 **) (track + 0x78);
            u16 cursor = *(u16 *) (track + 0x7E);
            s32 count = *(s32 *) (trackDesc + 8);
            u8 *nodeArr = *(u8 **) (trackDesc + 0x14);
            u8 *node;
            void *hitNode = NULL;

            if ((s32) cursor >= count) {
                node = nodeArr + (count - 1) * 0xC;
            } else {
                *(u16 *) (track + 0x7E) = (u16) (cursor + 8);
                node = nodeArr + cursor * 0xC;

                if (*(s32 *) (obj + 0) & 4) {
                    if (*(f32 *) (node + 4) == *(f32 *) (self + 0x3C)) {
                        *(s32 *) (obj + 0) = (*(s32 *) (obj + 0) & ~4) | 1;
                    }
                }
                {
                    f32 delta[3];
                    register void *a = node;
                    register void *b = obj + 0xEC;
                    register void *dst = delta;
                    ASM {
                        psq_l f3, 0x0(a), 1, 0
                        psq_l f1, 0x0(b), 1, 0
                        psq_l f2, 0x8(a), 1, 0
                        psq_l f0, 0x8(b), 1, 0
                        ps_sub f3, f3, f1
                        ps_sub f2, f2, f0
                        psq_st f3, 0x0(dst), 0, 0
                        psq_st f2, 0x8(dst), 1, 0
                    }
                    fn_80140E6C(delta);
                    if (delta[0] > lbl_8029CB08) {
                        *(s32 *) (obj + 0xF8) = *(s32 *) &delta[0];
                        *(s32 *) (obj + 0xFC) = *(s32 *) &delta[1];
                        *(s32 *) (obj + 0x100) = *(s32 *) &delta[2];
                    }
                }
                {
                    register void *a = node;
                    register void *b = obj + 0xEC;
                    register f32 scale = lbl_8029CAE4 / farg0;
                    register void *dst = obj + 0xAC;
                    ASM {
                        psq_l f3, 0x0(a), 0, 0
                        psq_l f1, 0x0(b), 0, 0
                        psq_l f2, 0x8(a), 1, 0
                        psq_l f0, 0x8(b), 1, 0
                        ps_sub f3, f3, f1
                        ps_sub f2, f2, f0
                        ps_muls0 f3, f3, scale
                        ps_muls0 f2, f2, scale
                        psq_st f3, 0x0(dst), 0, 0
                        psq_st f2, 0x8(dst), 1, 0
                    }
                }
            }

            *(s32 *) (self + 0x38) = *(s32 *) (node + 0);
            *(f32 *) (self + 0x3C) = *(f32 *) (node + 4);
            *(s32 *) (self + 0x40) = *(s32 *) (node + 8);

            {
                s32 flags2 = *(s32 *) (obj + 0);
                if (!(flags2 & 0x2000)) {
                    *(s32 *) (obj + 0) = flags2 | 0x2000;
                    {
                        void *P = *(void **) (obj + 0xD0);
                        void *Q = *(void **) ((u8 *) P + 4);
                        void *p = *(void **) Q;
                        register void *pp = p;
                        register void *out = obj + 0x104;
                        register const f32 *pHalf = &kHalf;
                        ASM {
                            psq_l f3, 0x0(pp), 0, 0
                            psq_l f1, 0x10(pp), 0, 0
                            psq_l f2, 0x8(pp), 1, 0
                            ps_add f3, f3, f1
                            psq_l f0, 0x18(pp), 1, 0
                            lfs f1, 0(pHalf)
                            ps_add f2, f2, f0
                            ps_mul f3, f3, f1
                            ps_mul f2, f2, f1
                            psq_st f3, 0x0(out), 0, 0
                            psq_st f2, 0x8(out), 1, 0
                        }
                    }
                    {
                        Mtx44 mtx;
                        BuildNodeLocalToWorldMtx(mtx, arg0);
                        RotatePoint(obj + 0x104, obj + 0x104, mtx);
                    }
                }
            }

            {
                f32 sp8Vec[3], sp48Vec[3];

                {
                    register void *a = obj + 0x104;
                    register void *b = self + 0x38;
                    register void *dst = sp8Vec;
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
                {
                    register void *a = obj + 0xEC;
                    register void *b = obj + 0x104;
                    register void *dst = sp48Vec;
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

                if (fn_800B7328(arg0, sp8Vec, sp48Vec, sp8Vec, *(f32 *) (obj + 0x80), sp48Vec[2], sp48Vec[0]) != 0) {
                    void *hit = *(void **) sp8Vec;
                    u8 kind = *(u8 *) ((u8 *) hit + 0x16);

                    switch (kind) {
                    case 12: {
                        s32 r = fn_8003E43C(arg0, node);
                        u8 sub = *(u8 *) ((u8 *) hit + 0x17);
                        if (!((sub == 2 || sub == 0x13) && r == 2)) {
                            hitNode = hit;
                        }
                        break;
                    }
                    case 4:
                        fn_8003E3D4(arg0, node);
                        hitNode = hit;
                        break;
                    default:
                        hitNode = hit;
                        break;
                    }
                }
            }

            if (hitNode != NULL) {
                u8 state = *(u8 *) (obj + 0x7A);
                s32 skip = (state == 8 || state == 7);

                if (!skip && hitNode == *(void **) (obj + 4)
                    && *(u8 *) ((u8 *) hitNode + 0x16) == 0xC
                    && *(u8 *) ((u8 *) hitNode + 0x17) == 3) {
                    goto finish_hit_reaction;
                }
            } else {
                u8 *track2 = *(u8 **) (obj + 0x110);
                u16 cursor2 = *(u16 *) (track2 + 0x7E);
                u16 count2 = *(u16 *) (track2 + 0x80);
                s32 last = cursor2 + 0x18;
                void *matched = NULL;

                if (last >= (s32) count2) {
                    last = count2 - 1;
                }

                for (; (s32) cursor2 <= last; cursor2++) {
                    void *candidate = MaybeGetIndexedElementPtr(*(void **) (track2 + 0x78), cursor2);

                    {
                        s32 flags2 = *(s32 *) (obj + 0);
                        if (!(flags2 & 0x2000)) {
                            *(s32 *) (obj + 0) = flags2 | 0x2000;
                            {
                                void *P = *(void **) (obj + 0xD0);
                                void *Q = *(void **) ((u8 *) P + 4);
                                void *p = *(void **) Q;
                                register void *pp = p;
                                register void *out = obj + 0x104;
                                register const f32 *pHalf = &kHalf;
                                ASM {
                                    psq_l f3, 0x0(pp), 0, 0
                                    psq_l f1, 0x10(pp), 0, 0
                                    psq_l f2, 0x8(pp), 1, 0
                                    ps_add f3, f3, f1
                                    psq_l f0, 0x18(pp), 1, 0
                                    lfs f1, 0(pHalf)
                                    ps_add f2, f2, f0
                                    ps_mul f3, f3, f1
                                    ps_mul f2, f2, f1
                                    psq_st f3, 0x0(out), 0, 0
                                    psq_st f2, 0x8(out), 1, 0
                                }
                            }
                            {
                                Mtx44 mtx2;
                                BuildNodeLocalToWorldMtx(mtx2, arg0);
                                RotatePoint(obj + 0x104, obj + 0x104, mtx2);
                            }
                        }
                    }
                    {
                        f32 sp30Vec[3];
                        register void *a = obj + 0x104;
                        register void *b = candidate;
                        register void *dst = sp30Vec;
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
                        {
                            void *n = *(void **) ((u8 *) candidate + 0x90);
                            for (; n != NULL; n = *(void **) ((u8 *) n + 0x1C)) {
                                if ((*(s32 *) ((u8 *) n + 0x10) & 4) &&
                                    TestPointVsCollisionNode(arg0, n, sp30Vec, *(f32 *) (obj + 0x80)) != 0) {
                                    matched = n;
                                    goto found_partner;
                                }
                            }
                        }
                    }
                }
            found_partner:
                hitNode = matched;

                if (hitNode != NULL) {
                    if (hitNode != *(void **) (obj + 4) && (*(s32 *) ((u8 *) hitNode + 0x10) & 0x100)) {
                        u8 *track3 = *(u8 **) (obj + 0x110);
                        u16 cursor3 = *(u16 *) (track3 + 0x7E);
                        u16 count3 = *(u16 *) (track3 + 0x80);
                        s32 idx = cursor3 + 0x18;
                        void *candidate2;
                        s32 probeResult;

                        if (idx >= (s32) count3) {
                            idx = count3 - 1;
                        }
                        candidate2 = MaybeGetIndexedElementPtr(*(void **) (track3 + 0x78), idx);

                        {
                            s32 flags2 = *(s32 *) (obj + 0);
                            if (!(flags2 & 0x2000)) {
                                *(s32 *) (obj + 0) = flags2 | 0x2000;
                                {
                                    void *P = *(void **) (obj + 0xD0);
                                    void *Q = *(void **) ((u8 *) P + 4);
                                    void *p = *(void **) Q;
                                    register void *pp = p;
                                    register void *out = obj + 0x104;
                                    register const f32 *pHalf = &kHalf;
                                    ASM {
                                        psq_l f3, 0x0(pp), 0, 0
                                        psq_l f1, 0x10(pp), 0, 0
                                        psq_l f2, 0x8(pp), 1, 0
                                        ps_add f3, f3, f1
                                        psq_l f0, 0x18(pp), 1, 0
                                        lfs f1, 0(pHalf)
                                        ps_add f2, f2, f0
                                        ps_mul f3, f3, f1
                                        ps_mul f2, f2, f1
                                        psq_st f3, 0x0(out), 0, 0
                                        psq_st f2, 0x8(out), 1, 0
                                    }
                                }
                                {
                                    Mtx44 mtx3;
                                    BuildNodeLocalToWorldMtx(mtx3, arg0);
                                    RotatePoint(obj + 0x104, obj + 0x104, mtx3);
                                }
                            }
                        }
                        {
                            f32 sp18Vec[3], sp24Vec[3];
                            {
                                register void *a = obj + 0x104;
                                register void *b = candidate2;
                                register void *dst = sp24Vec;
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
                            probeResult = TestVerticalProbeVsCollisionNode(hitNode, arg0, sp24Vec, sp18Vec, lbl_8029CAE4);
                        }

                        if (probeResult != 0) {
                            register f32 dot;
                            register void *a = lbl_80166450 + 0xC;
                            register void *b = self + 0x5C;
                            ASM {
                                psq_l f3, 0x0(a), 0, 0
                                psq_l f1, 0x0(b), 0, 0
                                psq_l f2, 0x8(a), 1, 0
                                ps_mul f3, f3, f1
                                psq_l f1, 0x8(b), 1, 0
                                ps_madd f2, f2, f1, f3
                                ps_sum0 dot, f2, f3, f3
                            }
                            if (dot > lbl_8029CB1C) {
                                *(f32 *) (self + 0x5C) = -*(f32 *) (self + 0x50);
                                *(f32 *) (self + 0x60) = -*(f32 *) (self + 0x54);
                                *(f32 *) (self + 0x64) = -*(f32 *) (self + 0x58);
                            } else if (dot < lbl_8029CB20) {
                                *(f32 *) (self + 0x5C) = *(f32 *) (self + 0x50);
                                *(f32 *) (self + 0x60) = *(f32 *) (self + 0x54);
                                *(f32 *) (self + 0x64) = *(f32 *) (self + 0x58);
                            }
                            *(s32 *) (self + 0x50) = *(s32 *) (lbl_80166450 + 0xC);
                            *(s32 *) (self + 0x54) = *(s32 *) (lbl_80166450 + 0x10);
                            *(s32 *) (self + 0x58) = *(s32 *) (lbl_80166450 + 0x14);
                            {
                                register void *pSelf = self + 0x5C;
                                register void *pRow = self + 0x50;
                                register void *dst = self + 0x44;
                                ASM {
                                    GROUND_PROBE_TANGENT_ROTATE(pSelf, pRow, dst, f29, f30)
                                }
                            }
                            fn_80140E6C(self + 0x44);
                            {
                                register void *pSelf = self + 0x50;
                                register void *pRow = self + 0x44;
                                register void *dst = self + 0x5C;
                                ASM {
                                    GROUND_PROBE_TANGENT_ROTATE(pSelf, pRow, dst, f27, f28)
                                }
                            }
                            fn_80140E6C(self + 0x5C);
                            fn_800224DC((s32) arg0, 0xE);
                        }
                    }
                } else {
                    f32 sp190[3];
                    f32 basis[3];
                    f32 delta[3];
                    f32 mag;

                    fn_8012B7E4(arg0, 2, &lbl_8029BC4C, sp190, 0);
                    ComputeNormalizedDelta(basis, sp190, delta);

                    {
                        register void *a = self + 0x38;
                        register void *b = obj + 0xEC;
                        register void *dst = delta;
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
                    mag = delta[0];
                    fn_80140E6C(delta);
                    if (!(mag < lbl_8029CB08)) {
                        Mtx44 mtx4;
                        {
                            register void *pSelf = delta;
                            register void *pRow = basis;
                            register void *dst = sp190;
                            ASM {
                                GROUND_PROBE_TANGENT_ROTATE(pSelf, pRow, dst, f28, f27)
                            }
                        }
                        fn_80140E6C(sp190);
                        {
                            /* see game/UpdateCorridorFallbackSearchMovementState.c's own doc comment -
                             * fn_801405A4's 2 float args are implicit
                             * register leftovers, not forceable through
                             * portable C, but its f32 RETURN value is the
                             * real 3rd (angle) argument to AxisAngleToMtx44
                             * below. */
                            f32 dot = basis[0] * delta[0] + basis[1] * delta[1] + basis[2] * delta[2];
                            f32 angle;
                            (void) dot;
                            angle = fn_801405A4();
                            AxisAngleToMtx44(mtx4, sp190, angle);
                        }
                        TransformAndNormalizeVectors(mtx4, self + 0x44, self + 0x44, 3);
                    }

                    if (*(f32 *) (self + 0x3C) < *(f32 *) (obj + 0xF0)) {
                        hitNode = *(void **) (obj + 4);
                        if (hitNode != NULL) {
                        finish_hit_reaction:
                            hitNode = *(void **) (obj + 4);
                            MaybeInvokeMarkerCallbackB(0x159, (u8 *) hitNode + 0x38, 100.0f);
                            MaybeFinishHitReaction(hitNode);
                            {
                                u16 count4 = *(u16 *) ((u8 *) g_currentSaveSlot + 0x8E);
                                if (count4 < 0x32U) {
                                    *(u16 *) ((u8 *) g_currentSaveSlot + 0x8E) = (u16) (count4 + 1);
                                    if (*(u16 *) ((u8 *) g_currentSaveSlot + 0x8E) >= 0x32U) {
                                        fn_80026D7C(0x12);
                                    }
                                }
                            }
                            *(void **) (obj + 4) = NULL;
                            if (*(f32 *) (self + 0x3C) > *(f32 *) (obj + 0xF0)) {
                                *(s32 *) (obj + 0) |= 4;
                                *(u8 *) (obj + 0x7A) = 0xC;
                            } else {
                                *(s32 *) (obj + 0) |= 1;
                                *(u8 *) (obj + 0x7A) = 0xD;
                            }
                            *(s32 *) (obj + 0) |= 0x10;
                            *(s32 *) (obj + 0xBC) = 5;
                        }
                    }
                }
            }
        }
        break;

    default:
        AdvanceAnimTimerAndEvaluate(arg0, farg0);
        if (*(u32 *) (obj + 0xB8) >= 0xD8U) {
            u8 *track = *(u8 **) (obj + 0x110);
            u8 *trackDesc = *(u8 **) (track + 0x78);
            u16 cursor = *(u16 *) (track + 0x7E);
            s32 count = *(s32 *) (trackDesc + 8);
            u8 *nodeArr = *(u8 **) (trackDesc + 0x14);
            u8 *node;

            *(s32 *) (obj + 0) |= 0x40000000;

            if ((s32) cursor >= count) {
                node = nodeArr + (count - 1) * 0xC;
            } else {
                *(u16 *) (track + 0x7E) = (u16) (cursor + 8);
                node = nodeArr + cursor * 0xC;

                if (*(s32 *) (obj + 0) & 4) {
                    if (*(f32 *) (node + 4) == *(f32 *) (self + 0x3C)) {
                        *(s32 *) (obj + 0) = (*(s32 *) (obj + 0) & ~4) | 1;
                    }
                }
                {
                    f32 delta[3];
                    register void *a = node;
                    register void *b = obj + 0xEC;
                    register void *dst = delta;
                    ASM {
                        psq_l f3, 0x0(a), 1, 0
                        psq_l f1, 0x0(b), 1, 0
                        psq_l f2, 0x8(a), 1, 0
                        psq_l f0, 0x8(b), 1, 0
                        ps_sub f3, f3, f1
                        ps_sub f2, f2, f0
                        psq_st f3, 0x0(dst), 0, 0
                        psq_st f2, 0x8(dst), 1, 0
                    }
                    fn_80140E6C(delta);
                    if (delta[0] > lbl_8029CB08) {
                        *(s32 *) (obj + 0xF8) = *(s32 *) &delta[0];
                        *(s32 *) (obj + 0xFC) = *(s32 *) &delta[1];
                        *(s32 *) (obj + 0x100) = *(s32 *) &delta[2];
                    }
                }
                {
                    register void *a = node;
                    register void *b = obj + 0xEC;
                    register f32 scale = lbl_8029CAE4 / farg0;
                    register void *dst = obj + 0xAC;
                    ASM {
                        psq_l f3, 0x0(a), 0, 0
                        psq_l f1, 0x0(b), 0, 0
                        psq_l f2, 0x8(a), 1, 0
                        psq_l f0, 0x8(b), 1, 0
                        ps_sub f3, f3, f1
                        ps_sub f2, f2, f0
                        ps_muls0 f3, f3, scale
                        ps_muls0 f2, f2, scale
                        psq_st f3, 0x0(dst), 0, 0
                        psq_st f2, 0x8(dst), 1, 0
                    }
                }
            }

            *(s32 *) (self + 0x38) = *(s32 *) (node + 0);
            *(f32 *) (self + 0x3C) = *(f32 *) (node + 4);
            *(s32 *) (self + 0x40) = *(s32 *) (node + 8);

            {
                f32 sp190b[3];
                f32 basis[3];
                f32 delta[3];
                f32 mag;

                fn_8012B7E4(arg0, 2, &lbl_8029BC4C, sp190b, 0);
                ComputeNormalizedDelta(basis, sp190b, delta);

                {
                    register void *a = self + 0x38;
                    register void *b = obj + 0xEC;
                    register void *dst = delta;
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
                mag = delta[0];
                fn_80140E6C(delta);
                if (!(mag < lbl_8029CB08)) {
                    Mtx44 mtx5;
                    {
                        register void *pSelf = delta;
                        register void *pRow = basis;
                        register void *dst = sp190b;
                        ASM {
                            GROUND_PROBE_TANGENT_ROTATE(pSelf, pRow, dst, f28, f27)
                        }
                    }
                    fn_80140E6C(sp190b);
                    {
                        f32 dot = basis[0] * delta[0] + basis[1] * delta[1] + basis[2] * delta[2];
                        f32 angle;
                        (void) dot;
                        angle = fn_801405A4();
                        AxisAngleToMtx44(mtx5, sp190b, angle);
                    }
                    TransformAndNormalizeVectors(mtx5, self + 0x44, self + 0x44, 3);
                }
            }
        }
        break;
    }

    if (*(u8 *) (obj + 0x7A) != 0x1F && !(*(s32 *) (obj + 0) & 0x10)
        && cachedHit != NULL
        && *(u8 *) ((u8 *) cachedHit + 0x16) == 0xC
        && *(u8 *) ((u8 *) cachedHit + 0x17) == 3) {
        fn_8004D4B8(cachedHit);
    }
}
