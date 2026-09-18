#include <dolphin/types.h>
#include "game/ActorManager.h"
#include <dolphin/mtx.h>
#include "game/UpdateCorridorFallbackSearchMovementState.h"
#include "game/Vec3NormalizeH.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/RotatePoint.h"
#include "game/fn_800224DC.h"
#include "game/FindNearestNodeAndCacheResult.h"
#include "game/GroundProbeAsm.h"
#include "game/ComputeNormalizedDelta.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern const f32 kHalf;
extern u8 lbl_8029BC4C; /* opaque record forwarded to fn_8012B7E4, not independently decoded */
extern f32 lbl_8029CAE0;
extern f32 lbl_8029CAE4;
extern f32 lbl_8029CB08;
extern f32 lbl_8029CB1C;
extern f32 lbl_8029CB20;
extern f32 lbl_8029CB74;
extern u8 lbl_80166450[0x28];

extern s32 fn_8003E43C(void *a, void *b);
extern s32 fn_800CA24C(void *arg0, void *ptA, void *ptB);

/* Still-undecompiled callees outside this pass's own scope - signatures
 * inferred from THIS function's own real disasm at each call site. */
#include "game/fn_80011BA8.h" /* real 3rd arg is void **hitOut (see its own header); this call site always passes literal 0 (NULL), compiles identically to the previous local `s32 zero` typing */
#include "game/fn_8001267C.h" /* real 5th arg is void **hitOut (see its own header); this file's 3 call sites always pass literal 0 (NULL), compiles identically to the previous local `s32 zero` typing */
extern void fn_8012B7E4(void *actor, s32 kind, void *record, void *outA, s32 zero);
extern f32 fn_801405A4(void); /* real 0-arg landed signature (game/GetReflectionAngle.c) - this call site relies on the preceding dot-product expression leaving its 2 operands register-resident, an implicit-argument convention this port cannot force through portable C */
/* real 3-arg signature (game/BuildRotationMatrices.c) - this call site was missing its real 3rd argument entirely */
#include "game/GetIndexedElementPtr.h"
#include "game/BuildRotationMatrices.h"
#include "game/TransformAndNormalizeVectors.h"
#include "game/fn_800C98EC.h"
#include "game/fn_8003E3D4.h"
#include "game/fn_800B32D0.h"
#include "game/fn_800B7328.h"
#include "game/TestVerticalProbeVsCollisionNode.h"
extern s32 TestPointVsCollisionNode(void *self, void *node, void *outPos, f32 threshold);
extern s32 fn_800AFFB4(void *out, s32 y, s32 x); /* real 3-arg call confirmed at this file's own call site - UpdateCorridorFollowMovementState.c/UpdateYWindowMovementState.c's own sibling calls pass only (out, x), so this one genuinely differs */
extern s32 FindNearestNodeAndStoreResult(void *actorNode, s32 *pos, f32 *outDist);

/**
 * @note Address: 0x8001E15C
 * @note Size: 0xDC4
 * @note Match: 76.45%
 *
 * Third and largest of this cluster's ground/ledge-probe state
 * handlers. Shares the corridor-node walk with game/UpdateCorridorGroundNormalMovementState.c (same
 * `+0x110` track descriptor), but on reaching the LAST node instead
 * commits the position directly, re-derives the actor's own lean/normal
 * fields via the shared "rotate a tangent through a basis" idiom
 * (GroundProbeAsm.h) blended against `lbl_80166450`'s own row 1, and
 * returns a state-transition event (0xF). Otherwise ticks a marker
 * record (fn_8012B7E4/ComputeNormalizedDelta), optionally re-orients the actor via
 * AxisAngleToMtx44/TransformAndNormalizeVectors when the delta to the
 * marker exceeds a threshold, dispatches on fn_80011BA8's own result,
 * then runs the same BuildNodeLocalToWorldMtx/RotatePoint +
 * fn_800B7328/fn_800B32D0 collision-probe dance as this cluster's other
 * members (independent copy, per the established branch-duplication
 * pattern) before falling back to a `MaybeGetIndexedElementPtr` search
 * over nearby track nodes (via TestPointVsCollisionNode then
 * TestVerticalProbeVsCollisionNode) and finally the ground/ledge search
 * helpers (fn_800CA24C/fn_800C98EC) as a last resort.
 *
 * NonMatching first pass, 76.1% fuzzy: every field offset, branch, and call argument
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/game/UpdateCorridorFallbackSearchMovementState.s) via m2c plus a full manual
 * disasm read; given the function's size (the largest in this cluster)
 * this pass prioritizes verified structure over byte-tuning - see
 * game/UpdateGroundLedgeProbeMovementState.c's own doc comment for the class of residual
 * expected. The `fn_801405A4()` call site itself is a known, not fully
 * reproducible gap: retail feeds it 2 float operands purely by leaving
 * them register-resident from the immediately preceding dot-product
 * expression (fn_801405A4's own real, independently-verified signature
 * takes no C-visible parameters), an implicit calling convention this
 * port cannot force through portable C.
 *
 * 2026-09-10: fixed a real K&R-short-call bug found via the extern-
 * scanner (a caller passing fewer real args than the callee takes,
 * silently relying on register-liveness for the rest - see
 * kero_no_kr_functions memory): `AxisAngleToMtx44(mtx, sp170)` was
 * missing its real 3rd argument entirely (`angle`) - `fn_801405A4()`'s
 * own f32 RETURN value IS that argument, the same established pattern
 * already fixed in game/DrawItemListSetup.c's own fn_8013148C. Fixed
 * to capture and forward it explicitly. Real logic correctness fix, not
 * a byte-tuning improvement (this function isn't byte-tuned yet).
 *
 * 2026-09-10 (extern-cleanup sweep): MaybeGetIndexedElementPtr now via
 * the real game/GetIndexedElementPtr.h (u32 index, was locally s32) -
 * 76.1% -> 76.45% fuzzy (a register-allocation shift elsewhere in this
 * function, not a logic difference; game/UpdateHitReactionMovementState.c's own sibling
 * call site regressed slightly when tried the same way, so it was kept
 * on its own local extern instead - see that file's own comment).
 *
 * 2026-09-18: fixed a real dropped-args bug found via
 * tools/scan_scattered_externs.py's sibling-disagreement report: this
 * file's own `TestVerticalProbeVsCollisionNode(...)` call carried 2 extra
 * trailing float args (`sp1CVec[2], sp1CVec[0]`) that the real 5-arg
 * function (game/TestVerticalProbeVsCollisionNode.c) never reads -
 * confirmed dead-weight by ground-truth disasm at this exact call site
 * (retail only ever sets up r3-r6/f1 before the `bl`, never f2/f3) and by
 * game/fn_80011BA8.c's own already-correct 5-arg call/comment. Dropped
 * the 2 extra args, removing 2 real extra instructions (lfs f3/f2) this
 * port was generating that retail never had.
 */
f32 UpdateCorridorFallbackSearchMovementState(void *arg0, void *arg1, f32 farg0) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;
    s32 atEnd = 0;
    u8 *node;
    s32 sp64, sp6C;
    f32 sp68;

    *(s32 *) (obj + 0x1C) = 0;
    *(s32 *) (obj + 8) = 0;
    *(void **) (obj + 4) = NULL;

    {
        u8 *track = *(u8 **) (obj + 0x110);
        u8 *trackDesc = *(u8 **) (track + 0x78);
        u16 cursor = *(u16 *) (track + 0x7E);
        s32 count = *(s32 *) (trackDesc + 8);
        u8 *nodeArr = *(u8 **) (trackDesc + 0x14);

        if ((s32) cursor >= count) {
            atEnd = 1;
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
    }

    sp64 = *(s32 *) (node + 0);
    sp68 = *(f32 *) (node + 4);
    sp6C = *(s32 *) (node + 8);

    if (atEnd) {
        register f32 dot;

        *(s32 *) (self + 0x38) = sp64;
        *(f32 *) (self + 0x3C) = sp68;
        *(s32 *) (self + 0x40) = sp6C;

        {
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

        fn_800224DC((s32) arg0, 0xF); return 0.0f;
    }

    {
        s32 flags = *(s32 *) (obj + 0);
        if (flags & 4) {
            u8 *track = *(u8 **) (obj + 0x110);
            if (*(u16 *) (track + 0x7E) >= *(s16 *) (track + 0x7C)) {
                *(s32 *) (obj + 0) = (flags & ~4) | 1;
                *(u8 *) (obj + 0x7A) = 0xD;
            }
        }
    }

    *(s32 *) (self + 0x38) = sp64;
    *(f32 *) (self + 0x3C) = sp68;
    *(s32 *) (self + 0x40) = sp6C;

    {
        f32 sp170[3]; /* fn_8012B7E4's own out-record; reused below as the tangent-rotate's own dst and then as AxisAngleToMtx44's own axis-angle input - genuinely one persistent buffer in retail, not 3 separate locals */
        f32 basis[3]; /* sp188 */
        f32 delta[3]; /* sp17c */
        f32 mag;

        fn_8012B7E4(arg0, 2, &lbl_8029BC4C, sp170, 0);
        ComputeNormalizedDelta(basis, sp170, delta);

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
            Mtx44 mtx;

            {
                register void *pSelf = delta;
                register void *pRow = basis;
                register void *dst = sp170;
                ASM {
                    GROUND_PROBE_TANGENT_ROTATE(pSelf, pRow, dst, f28, f27)
                }
            }
            fn_80140E6C(sp170);
            {
                /* Real disasm feeds fn_801405A4 2 float args purely by
                 * leaving them register-resident from this dot-product
                 * expression - fn_801405A4's own landed signature takes
                 * no C-visible parameters (game/GetReflectionAngle.c),
                 * so this port cannot force the exact register state;
                 * the dot product itself is otherwise unused here. Its
                 * f32 RETURN value is the real 3rd (angle) argument to
                 * AxisAngleToMtx44 below - same established pattern as
                 * game/DrawItemListSetup.c's own fn_8013148C, which was
                 * missing this exact argument until fixed there. */
                f32 dot = basis[0] * delta[0] + basis[1] * delta[1] + basis[2] * delta[2];
                f32 angle;
                (void) dot;
                angle = fn_801405A4();
                AxisAngleToMtx44(mtx, sp170, angle);
            }
            TransformAndNormalizeVectors(mtx, self + 0x44, self + 0x44, 3);
        }
    }

    {
        s32 code = fn_80011BA8(arg0, arg1, 0);
        switch (code) {
        case 4:
            if (*(s32 *) (obj + 0xBC) == 0x14) {
                fn_800224DC((s32) arg0, 0x12); return 0.0f;
            }
            /* fallthrough */
        case 2:
            fn_800224DC((s32) arg0, 0x11); return 0.0f;
        case 3:
            fn_800224DC((s32) arg0, 0xF); return 0.0f;
        default:
        case -1: {
            void *hitNode = NULL;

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
                f32 spCVec[3], sp40Vec[3];

                {
                    register void *a = obj + 0x104;
                    register void *b = self + 0x38;
                    register void *dst = sp40Vec;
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
                    register void *dst = spCVec;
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

                if (fn_800B7328(arg0, spCVec, spCVec, sp40Vec, *(f32 *) (obj + 0x80), spCVec[2], spCVec[0]) != 0) {
                    void *hit = *(void **) spCVec;
                    u8 kind = *(u8 *) ((u8 *) hit + 0x16);

                    switch (kind) {
                    case 12: {
                        s32 r = fn_8003E43C(arg0, self + 0x38);
                        u8 sub = *(u8 *) ((u8 *) hit + 0x17);
                        if (!((sub == 2 || sub == 0x13) && r == 2)) {
                            hitNode = hit;
                        }
                        break;
                    }
                    case 4:
                        fn_8003E3D4(arg0, self + 0x38);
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

                if (!skip) {
                    if (*(s32 *) ((u8 *) hitNode + 0x10) & 0x104) {
                        *(void **) (obj + 4) = hitNode;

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
                            f32 sp58Vec[3], sp64Vec[3];

                            {
                                register void *a = obj + 0x104;
                                register void *b = self + 0x38;
                                register void *dst = sp64Vec;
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
                                register void *dst = sp58Vec;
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
                            if (fn_800B32D0(hitNode, arg0, sp58Vec, sp64Vec, *(f32 *) (obj + 0x80), sp58Vec[2], sp58Vec[0]) != 0) {
                                register void *a = sp58Vec;
                                register void *b = obj + 0x104;
                                register void *dst = self + 0x38;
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
                        }
                        fn_800224DC((s32) arg0, 0x17); return 0.0f;
                    }
                    goto search_nearby;
                }
                goto search_nearby;
            }

        search_nearby : {
                u8 *track = *(u8 **) (obj + 0x110);
                u16 cursor = *(u16 *) (track + 0x7E);
                u16 count = *(u16 *) (track + 0x80);
                s32 last = cursor + 0x18;
                void *matched = NULL;

                if (last >= (s32) count) {
                    last = count - 1;
                }

                for (; (s32) cursor <= last; cursor++) {
                    void *candidate = MaybeGetIndexedElementPtr(*(void **) (track + 0x78), cursor);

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
                        f32 sp28Vec[3];
                        register void *a = obj + 0x104;
                        register void *b = candidate;
                        register void *dst = sp28Vec;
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
                                    TestPointVsCollisionNode(arg0, n, sp28Vec, *(f32 *) (obj + 0x80)) != 0) {
                                    matched = n;
                                    goto found_match;
                                }
                            }
                        }
                    }
                }
            found_match:
                hitNode = matched;
            }

            if (hitNode != NULL) {
                *(void **) (obj + 4) = hitNode;

                if (*(s32 *) ((u8 *) hitNode + 0x10) & 0x400000) {
                    u8 *track = *(u8 **) (obj + 0x110);
                    u16 cursor = *(u16 *) (track + 0x7E);
                    u16 count = *(u16 *) (track + 0x80);
                    s32 idx = cursor + 0x18;
                    void *candidate;
                    s32 probeResult;

                    if (idx >= (s32) count) {
                        idx = count - 1;
                    }
                    candidate = MaybeGetIndexedElementPtr(*(void **) (track + 0x78), idx);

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
                                Mtx44 mtx4;
                                BuildNodeLocalToWorldMtx(mtx4, arg0);
                                RotatePoint(obj + 0x104, obj + 0x104, mtx4);
                            }
                        }
                    }

                    {
                        f32 sp10Vec[3], sp1CVec[3];

                        {
                            register void *a = obj + 0x104;
                            register void *b = candidate;
                            register void *dst = sp1CVec;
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
                        probeResult = TestVerticalProbeVsCollisionNode(hitNode, arg0, sp1CVec, sp10Vec, lbl_8029CAE4);
                    }

                    if (probeResult != 0) {
                        register f32 dot2;
                        register void *a = lbl_80166450 + 0xC;
                        register void *b = self + 0x5C;
                        ASM {
                            psq_l f3, 0x0(a), 0, 0
                            psq_l f1, 0x0(b), 0, 0
                            psq_l f2, 0x8(a), 1, 0
                            ps_mul f3, f3, f1
                            psq_l f1, 0x8(b), 1, 0
                            ps_madd f2, f2, f1, f3
                            ps_sum0 dot2, f2, f3, f3
                        }
                        if (dot2 > lbl_8029CB1C) {
                            *(f32 *) (self + 0x5C) = -*(f32 *) (self + 0x50);
                            *(f32 *) (self + 0x60) = -*(f32 *) (self + 0x54);
                            *(f32 *) (self + 0x64) = -*(f32 *) (self + 0x58);
                        } else if (dot2 < lbl_8029CB20) {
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
                                GROUND_PROBE_TANGENT_ROTATE(pSelf, pRow, dst, f25, f26)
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
                        fn_800224DC((s32) arg0, 0xE); return 0.0f;
                    }

                    {
                        s32 r = fn_8001267C(arg0, arg1, 0x18, &sp64, 0);
                        if (r != 2) {
                            return (f32) r;
                        }
                        fn_800224DC((s32) arg0, 0x10); return 0.0f;
                    }
                }

                if (*(s32 *) ((u8 *) hitNode + 0x10) & 0x200004) {
                    s32 r = fn_8001267C(arg0, arg1, 0x18, &sp64, 0);
                    if (r == 2) {
                        fn_800224DC((s32) arg0, 0x10); return 0.0f;
                    }
                    if (r >= 2) {
                        return (f32) r;
                    }
                    if (r >= 1) {
                        fn_800224DC((s32) arg0, 0xE); return 0.0f;
                    }
                    return (f32) r;
                }
                return 0.0f;
            }

            {
                s32 r = fn_8001267C(arg0, arg1, 0x18, &sp64, 0);

                if (r == 2) {
                    fn_800224DC((s32) arg0, 0x10); return 0.0f;
                }
                if (r < 2) {
                    if (r == 0) {
                        return (f32) r;
                    }
                    if (r < 0) {
                        return (f32) r;
                    }
                    /* r == 1: fall through to the ground-search fallback below */
                } else {
                    /* 2 < r < 4: fall through to the ground-search fallback below */
                }

                if (r >= 1 && r < 4) {
                    u8 st[0x30]; /* fn_800AFFB4's own caller-owned out-record - see game/UpdateCorridorFollowMovementState.c's own doc comment for this aliasing convention */
                    f32 threshold;
                    s32 band;

                    if (FindNearestNodeAndStoreResult(g_actorManager->field0x1C, &sp64, &threshold) == 0) {
                        threshold = lbl_8029CAE0;
                    }
                    *(s32 *) (st + 4) = sp64;
                    *(f32 *) (st + 8) = sp68;
                    *(s32 *) (st + 0xC) = sp6C;

                    band = fn_800AFFB4(st, sp68, sp64);
                    {
                        f32 best = 0.0f;
                        s32 haveBest = 0;

                        switch (band) {
                        case 1:
                            if (*(f32 *) (st + 0x24) > threshold) {
                                best = *(f32 *) (st + 0x24);
                                haveBest = 1;
                            }
                            break;
                        case 2:
                            if (*(f32 *) (st + 0x1C) > threshold) {
                                best = *(f32 *) (st + 0x1C);
                                haveBest = 1;
                            }
                            break;
                        case 3:
                            if (*(f32 *) (st + 0x24) > threshold) {
                                best = *(f32 *) (st + 0x24);
                                haveBest = 1;
                            } else if (*(f32 *) (st + 0x1C) > threshold) {
                                best = *(f32 *) (st + 0x1C);
                                haveBest = 1;
                            }
                            break;
                        default:
                            break;
                        }

                        if (!(haveBest && best < *(f32 *) (self + 0x3C))) {
                            void *actorNode = g_actorManager->field0x1C;
                            void *found = NULL;

                            if (fn_800CA24C(actorNode, self + 0x38, &sp64) != 0) {
                                found = fn_800C98EC(actorNode, &sp64, NULL, NULL);
                            }

                            if (found != NULL) {
                                if ((*(u16 *) ((u8 *) actorNode + 0x370) & 0xFF00) == 0xB00) {
                                    return 0.0f;
                                }
                                if (*(f32 *) ((u8 *) found + 4) < lbl_8029CB74) {
                                    s32 x = *(s32 *) found;
                                    s32 z = *(s32 *) ((u8 *) found + 8);
                                    *(s32 *) (obj + 0x60) = x;
                                    *(f32 *) (obj + 0x64) = *(f32 *) ((u8 *) found + 4);
                                    *(s32 *) (obj + 0x68) = z;
                                    *(void **) (obj + 4) = NULL;
                                    fn_800224DC((s32) arg0, 0x17); return 0.0f;
                                }
                            }

                            {
                                register f32 dot3;
                                register void *a = lbl_80166450 + 0xC;
                                register void *b = self + 0x5C;
                                ASM {
                                    psq_l f3, 0x0(a), 0, 0
                                    psq_l f1, 0x0(b), 0, 0
                                    psq_l f2, 0x8(a), 1, 0
                                    ps_mul f3, f3, f1
                                    psq_l f1, 0x8(b), 1, 0
                                    ps_madd f2, f2, f1, f3
                                    ps_sum0 dot3, f2, f3, f3
                                }
                                if (dot3 > lbl_8029CB1C) {
                                    *(f32 *) (self + 0x5C) = -*(f32 *) (self + 0x50);
                                    *(f32 *) (self + 0x60) = -*(f32 *) (self + 0x54);
                                    *(f32 *) (self + 0x64) = -*(f32 *) (self + 0x58);
                                } else if (dot3 < lbl_8029CB20) {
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
                                        GROUND_PROBE_TANGENT_ROTATE(pSelf, pRow, dst, f26, f25)
                                    }
                                }
                                fn_80140E6C(self + 0x44);
                                {
                                    register void *pSelf = self + 0x50;
                                    register void *pRow = self + 0x44;
                                    register void *dst = self + 0x5C;
                                    ASM {
                                        GROUND_PROBE_TANGENT_ROTATE(pSelf, pRow, dst, f30, f29)
                                    }
                                }
                                fn_80140E6C(self + 0x5C);
                                fn_800224DC((s32) arg0, 0xE); return 0.0f;
                            }
                        }
                    }
                }
                fn_800224DC((s32) arg0, 0x10); return 0.0f;
            }
        }
        }
    }
}
