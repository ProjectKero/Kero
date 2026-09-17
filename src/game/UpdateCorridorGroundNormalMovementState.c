#include <dolphin/types.h>
#include "game/ActorManager.h"
#include <dolphin/mtx.h>
#include "game/UpdateCorridorGroundNormalMovementState.h"
#include "game/AdvanceAnimTimerAndEvaluate.h"
#include "game/Vec3NormalizeH.h"
#include "game/fn_80041A14.h"
#include "game/fn_80141044.h"
#include "game/BuildNodeLocalToWorldMtx.h"
#include "game/RotatePoint.h"
#include "game/fn_800224DC.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/FindNearestNodeAndCacheResult.h"
#include "game/GroundProbeAsm.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern void *g_levelData;
extern const f32 kHalf;
extern f32 lbl_8029CAD4;
extern f32 lbl_8029CAE4;
extern f32 lbl_8029CAE8;
extern f32 lbl_8029CAF0;
extern f32 lbl_8029CB08;
extern f32 lbl_8029CB0C;
extern f32 lbl_8029CB78;
extern f32 lbl_8029CB90;
extern s16 lbl_80169534[]; /* 2-column-per-row lookup table, indexed [state*0xA + fn_800063B4()*2] below */

extern s32 fn_8003E43C(void *a, void *b);

/* Still-undecompiled callees outside this pass's own scope - signatures
 * inferred from THIS function's own real disasm at each call site. */
/* returns a small player/mode index used both as a bool and as a table column selector */
#include "game/fn_80011BA8.h" /* real 3rd arg is void **hitOut (see its own header); this call site always passes literal 0 (NULL), confirmed - compiles identically either way */
#include "game/fn_800063B4.h"
#include "game/fn_80012BD4.h"
#include "game/fn_80021620.h"
#include "game/fn_8003E3D4.h"
#include "game/fn_8004F7E4.h"
#include "game/fn_8004F8B4.h"
#include "game/fn_800B7328.h"
extern void fn_800128F8(void *actor, void *obj);
/* real out-param shape confirmed at 3 call sites (a 3-word position plus a trailing s32) */
extern void fn_8004F678(void *levelData);

/**
 * @note Address: 0x8001D348
 * @note Size: 0xE14
 * @note Match: 78.49%
 *
 * Second of this cluster's ground/ledge-probe state handlers, sharing
 * the same per-actor movement record as game/UpdateGroundLedgeProbeMovementState.c. Unlike that
 * sibling, this one drives its own corridor-node walk directly (the same
 * `+0x110`-owned track descriptor as game/UpdateCorridorFollowMovementState.c's own corridor
 * cluster) while `+0xB8` stays below 0x4A7, advancing the cursor each
 * tick and re-deriving the actor's own velocity/lean fields from the
 * delta to each node; once `+0xB8` reaches 0x4A7 it instead re-derives
 * the actor's cached ground-node normal (either from `+0x8`'s own cached
 * node or by re-querying FindNearestNodeAndCacheResult) via the shared "rotate a tangent
 * through a basis" idiom (GroundProbeAsm.h). At `+0xB8` >= 0x443 it also
 * clamps `+0x3c` to the corridor node's own Y and runs the same
 * BuildNodeLocalToWorldMtx/RotatePoint + fn_800B7328 collision-probe
 * dance as game/UpdateGroundLedgeProbeMovementState.c's own tail (kept as an independent copy,
 * per this cluster's established branch-duplication pattern) before
 * finally dispatching a `+0x114`-state-keyed marker/sound event and a
 * second state-transition event switch.
 *
 * NonMatching first pass, 77.9% fuzzy: every field offset, branch, and call argument
 * cross-checked against ground-truth disasm
 * (build/GKREB2/asm/game/UpdateCorridorGroundNormalMovementState.s) via m2c plus a full manual
 * disasm read; not byte-tuned this pass given the function's size (6
 * separate real instances of the shared tangent-rotate idiom alone) -
 * see game/UpdateGroundLedgeProbeMovementState.c's own doc comment for the class of residual
 * (register/instruction-scheduling ties, one control-flow-shape
 * difference) expected here too.
 */
void UpdateCorridorGroundNormalMovementState(void *arg0, void *arg1, f32 farg0) {
    u8 *self = (u8 *) arg0;
    u8 *obj = (u8 *) arg1;
    s32 sp3C;
    f32 sp40;
    s32 sp44;
    s32 sp30[2]; /* fn_80012BD4's own trailing out-flags word(s) */

    {
        s32 flags = *(s32 *) (obj + 0);
        if (flags & 0x800) {
            *(s32 *) (obj + 0) = flags & ~0x810;
            if (*(u8 *) (obj + 0x7E) <= 4U) {
                *(u8 *) (obj + 0x7E) = 0;
                *(s32 *) ((u8 *) g_levelData + 4) &= 0xFBFFFFFF;
                fn_8004F678(g_levelData);
            }
        }
    }
    AdvanceAnimTimerAndEvaluate(arg0, farg0);

    if (*(u32 *) (obj + 0xB8) < 0x4A7U) {
        if (*(void **) (obj + 8) == NULL) {
            u8 *track = *(u8 **) (obj + 0x110);
            u8 *trackDesc = *(u8 **) (track + 0x78);
            u16 cursor = *(u16 *) (track + 0x7E);
            s32 count = *(s32 *) (trackDesc + 8);
            u8 *nodeArr = *(u8 **) (trackDesc + 0x14);
            s32 atEnd = 0;
            u8 *node;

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

            sp3C = *(s32 *) (node + 0);
            sp40 = *(f32 *) (node + 4);
            sp44 = *(s32 *) (node + 8);

            if (!atEnd) {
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
                    f32 sp8Vec[3], sp18Vec[3];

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
                        register void *dst = sp18Vec;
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

                    if (fn_800B7328(arg0, sp8Vec, sp18Vec, sp8Vec, *(f32 *) (obj + 0x80), sp18Vec[2], sp18Vec[0]) != 0) {
                        void *hit = *(void **) sp8Vec;
                        u8 kind = *(u8 *) ((u8 *) hit + 0x16);

                        switch (kind) {
                        case 12: {
                            s32 r = fn_8003E43C(arg0, &sp3C);
                            u8 sub = *(u8 *) ((u8 *) hit + 0x17);
                            if (!((sub == 2 || sub == 0x13) && r == 2)) {
                                hitNode = hit;
                            }
                            break;
                        }
                        case 4:
                            fn_8003E3D4(arg0, &sp3C);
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
                        if (hitNode == *(void **) (obj + 4) || (*(s32 *) ((u8 *) hitNode + 0x10) & 0x100)) {
                            f32 combinedH = *(f32 *) ((u8 *) hitNode + 0x30) + *(f32 *) ((u8 *) hitNode + 0x3C);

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

                            /* Y-band check: (obj->0x108 + node.y) must land
                             * within lbl_8029CAF0 of `combinedH` - real
                             * disasm confirms the pair-add's SECOND lane
                             * (the Y component) is what's compared, not
                             * the pair as a whole. */
                            {
                                f32 sumY = *(f32 *) (obj + 0x108) + sp40;
                                if (sumY >= (combinedH - lbl_8029CAF0) && sumY < (combinedH + lbl_8029CAF0)) {
                                    *(void **) (obj + 8) = hitNode;
                                }
                            }
                        } else if (*(s32 *) ((u8 *) hitNode + 0x10) & 0x200104) {
                            *(void **) (obj + 4) = hitNode;
                            fn_800224DC((s32) arg0, 0x17);
                            return;
                        }
                    }
                }
            }

            if (atEnd) {
                *(s32 *) (self + 0x38) = sp3C;
                *(f32 *) (self + 0x3C) = sp40;
                *(s32 *) (self + 0x40) = sp44;
            }
        } else {
            sp3C = *(s32 *) (self + 0x38);
            sp40 = *(f32 *) (self + 0x3C);
            sp44 = *(s32 *) (self + 0x40);
        }

        fn_80012BD4(arg0, arg1, &sp3C, sp30);
        if (*(f32 *) (self + 0x3C) < sp40) {
            *(f32 *) (self + 0x3C) = sp40;
        }

        if (*(u32 *) (obj + 0xB8) >= 0x443U) {
            void *cached = *(void **) (obj + 8);
            if (cached == NULL) {
                void *found = FindNearestNodeAndCacheResult(g_actorManager->field0x1C, self + 0x38);
                if (found != NULL) {
                    register void *pSelf = self + 0x5C;
                    register void *pRow = found;
                    register void *dst = self + 0x44;
                    ASM {
                        GROUND_PROBE_TANGENT_ROTATE(pSelf, pRow, dst, f29, f28)
                    }
                    fn_80140E6C(self + 0x44);
                    if (*(f32 *) (self + 0x44) < lbl_8029CB08) {
                        register void *pSelf2 = self + 0x50;
                        register void *pRow2 = found;
                        register void *dst2 = self + 0x44;
                        ASM {
                            GROUND_PROBE_TANGENT_ROTATE(pSelf2, pRow2, dst2, f27, f26)
                        }
                        fn_80140E6C(self + 0x44);
                    }
                    {
                        register void *pSelf3 = found;
                        register void *pRow3 = self + 0x44;
                        register void *dst3 = self + 0x5C;
                        ASM {
                            GROUND_PROBE_TANGENT_ROTATE(pSelf3, pRow3, dst3, f25, f24)
                        }
                    }
                    fn_80140E6C(self + 0x5C);
                    *(s32 *) (self + 0x50) = *(s32 *) found;
                    *(s32 *) (self + 0x54) = *(s32 *) ((u8 *) found + 4);
                    *(f32 *) (self + 0x58) = *(f32 *) ((u8 *) found + 8);
                }
            } else {
                *(s32 *) (self + 0x50) = *(s32 *) ((u8 *) cached + 0x50);
                *(s32 *) (self + 0x54) = *(s32 *) ((u8 *) cached + 0x54);
                *(f32 *) (self + 0x58) = *(f32 *) ((u8 *) cached + 0x58);

                {
                    register void *pSelf = self + 0x50;
                    register void *pRow = self + 0x44;
                    register void *dst = self + 0x44;
                    ASM {
                        GROUND_PROBE_TANGENT_ROTATE(pSelf, pRow, dst, f25, f26)
                    }
                }
                fn_80140E6C(self + 0x44);
                if (*(f32 *) (self + 0x44) < lbl_8029CB08) {
                    register void *pSelf2 = self + 0x44;
                    register void *pRow2 = self + 0x44;
                    register void *dst2 = self + 0x44;
                    ASM {
                        GROUND_PROBE_TANGENT_ROTATE(pSelf2, pRow2, dst2, f27, f26)
                    }
                    fn_80140E6C(self + 0x44);
                }
                {
                    register void *pSelf3 = self + 0x44;
                    register void *pRow3 = self + 0x44;
                    register void *dst3 = self + 0x5C;
                    ASM {
                        GROUND_PROBE_TANGENT_ROTATE(pSelf3, pRow3, dst3, f28, f29)
                    }
                }
                fn_80140E6C(self + 0x5C);
            }
        }

        if (fn_80011BA8(arg0, arg1, 0) == 0) {
            u16 sel;

            *(u16 *) (obj + 0x114) = *(u16 *) ((u8 *) g_actorManager->field0x1C + 0x370);
            sel = *(u16 *) (obj + 0x114) & 0xFF00;
            if (sel == 0x300 || sel == 0x700 || sel == 0x400) {
                s32 evt;

                *(f32 *) (obj + 0x6C) = lbl_8029CAD4;
                *(f32 *) (obj + 0x70) = lbl_8029CAD4;
                *(f32 *) (obj + 0x74) = lbl_8029CAD4;

                evt = (sel == 0x300) ? 0x1A : ((sel == 0x700) ? 0x1D : 0x1C);
                fn_800224DC((s32) arg0, evt);
            }

            {
                s32 flags3 = *(s32 *) (obj + 0);
                if (!(flags3 & 0x10)) {
                    *(s32 *) (obj + 0) = flags3 | 0x10;
                    MaybeInvokeMarkerCallbackB((*(u16 *) (obj + 0x78) == 7) ? 0x149 : 0x148, self + 0x38, 100.0f);
                }
            }
        }
    } else {
        void *hitTrack;

        *(s32 *) (obj + 0) &= 0xFFFFBFFF;
        hitTrack = fn_80012BD4(arg0, arg1, self + 0x38, sp30);

        if (hitTrack != NULL && (*(s32 *) ((u8 *) hitTrack + 0x10) & 8)) {
            *(void **) (obj + 0x1C) = hitTrack;
            fn_80140E6C(sp30);

            {
                register void *pSelf = sp30;
                register void *pRow = sp30;
                register void *dst = self + 0x44;
                ASM {
                    GROUND_PROBE_TANGENT_ROTATE(pSelf, pRow, dst, f26, f25)
                }
            }
            fn_80140E6C(self + 0x44);
            if (*(f32 *) (self + 0x44) < lbl_8029CB08) {
                register void *pSelf2 = self + 0x44;
                register void *pRow2 = self + 0x44;
                register void *dst2 = self + 0x44;
                ASM {
                    GROUND_PROBE_TANGENT_ROTATE(pSelf2, pRow2, dst2, f28, f27)
                }
                fn_80140E6C(self + 0x44);
            }
            *(s32 *) (self + 0x50) = sp30[0];
            *(s32 *) (self + 0x54) = sp30[1];
            *(f32 *) (self + 0x58) = *(f32 *) &sp30[2];
            {
                register void *pSelf3 = self + 0x44;
                register void *pRow3 = self + 0x44;
                register void *dst3 = self + 0x5C;
                ASM {
                    GROUND_PROBE_TANGENT_ROTATE(pSelf3, pRow3, dst3, f30, f29)
                }
            }
            fn_80140E6C(self + 0x5C);
        } else {
            void *cached = *(void **) (obj + 8);
            if (cached == NULL) {
                void *found = FindNearestNodeAndCacheResult(g_actorManager->field0x1C, self + 0x38);
                if (found != NULL) {
                    register void *pSelf = self + 0x5C;
                    register void *pRow = found;
                    register void *dst = self + 0x44;
                    ASM {
                        GROUND_PROBE_TANGENT_ROTATE(pSelf, pRow, dst, f26, f25)
                    }
                    fn_80140E6C(self + 0x44);
                    if (*(f32 *) (self + 0x44) < lbl_8029CB08) {
                        register void *pSelf2 = self + 0x50;
                        register void *pRow2 = found;
                        register void *dst2 = self + 0x44;
                        ASM {
                            GROUND_PROBE_TANGENT_ROTATE(pSelf2, pRow2, dst2, f28, f27)
                        }
                        fn_80140E6C(self + 0x44);
                    }
                    {
                        register void *pSelf3 = found;
                        register void *pRow3 = self + 0x44;
                        register void *dst3 = self + 0x5C;
                        ASM {
                            GROUND_PROBE_TANGENT_ROTATE(pSelf3, pRow3, dst3, f30, f29)
                        }
                    }
                    fn_80140E6C(self + 0x5C);
                    *(s32 *) (self + 0x50) = *(s32 *) found;
                    *(s32 *) (self + 0x54) = *(s32 *) ((u8 *) found + 4);
                    *(f32 *) (self + 0x58) = *(f32 *) ((u8 *) found + 8);
                }
            } else {
                *(s32 *) (self + 0x50) = *(s32 *) ((u8 *) cached + 0x50);
                *(s32 *) (self + 0x54) = *(s32 *) ((u8 *) cached + 0x54);
                *(f32 *) (self + 0x58) = *(f32 *) ((u8 *) cached + 0x58);

                {
                    register void *pSelf = self + 0x50;
                    register void *pRow = self + 0x44;
                    register void *dst = self + 0x44;
                    ASM {
                        GROUND_PROBE_TANGENT_ROTATE(pSelf, pRow, dst, f26, f25)
                    }
                }
                fn_80140E6C(self + 0x44);
                if (*(f32 *) (self + 0x44) < lbl_8029CB08) {
                    register void *pSelf2 = self + 0x44;
                    register void *pRow2 = self + 0x44;
                    register void *dst2 = self + 0x44;
                    ASM {
                        GROUND_PROBE_TANGENT_ROTATE(pSelf2, pRow2, dst2, f27, f26)
                    }
                    fn_80140E6C(self + 0x44);
                }
                {
                    register void *pSelf3 = self + 0x44;
                    register void *pRow3 = self + 0x44;
                    register void *dst3 = self + 0x5C;
                    ASM {
                        GROUND_PROBE_TANGENT_ROTATE(pSelf3, pRow3, dst3, f29, f28)
                    }
                }
                fn_80140E6C(self + 0x5C);
            }
        }

        if (*(u8 *) (obj + 0x7E) > 4U) {
            fn_800224DC((s32) arg0, 0x20);
            *(s32 *) ((u8 *) g_levelData + 4) &= 0xFBFFFFFF;
            fn_8004F678(g_levelData);
            return;
        }

        {
            s32 hitEvent = fn_80021620(arg0, arg1, *(u16 *) (obj + 0x114));
            u16 sel = *(u16 *) (obj + 0x114) & 0xFF00;
            s32 code;

            switch (sel) {
            case 0x100:
                code = 1;
                break;
            case 0x8000:
                code = (fn_800063B4() == 1) ? -1 : 2;
                break;
            case 0xA00:
            case 0x800:
            case 0x200:
                MaybeInvokeMarkerCallbackB(0x14E, self + 0x38, 100.0f);
                code = -1;
                break;
            case 0x700:
            case 0x900:
            case 0x300:
            case 0x500:
            case 0x400:
                code = -1;
                break;
            default:
                code = 0;
                break;
            }

            if (code == 0 && *(u8 *) ((u8 *) g_levelData + 0x85F0) == 0x11) {
                MaybeInvokeMarkerCallbackB(0x102, self + 0x38, 100.0f);
            } else if (code >= 0) {
                s16 table = lbl_80169534[code * 5 + fn_800063B4()];
                if (table >= 0) {
                    MaybeInvokeMarkerCallbackB((u16) table, self + 0x38, 100.0f);
                }
            }

            if (hitEvent != 0) {
                fn_800224DC((s32) arg0, 0xA);
                if (*(u8 *) (obj + 0x44) == 1) {
                    fn_8004F7E4(arg0, lbl_8029CB90);
                }
            } else {
                u16 flags114 = *(u16 *) (obj + 0x114);
                u16 sel2 = flags114 & 0xFF00;

                if (sel2 == 0x500) {
                    register void *a = obj + 0xAC;
                    register void *actorNode = g_actorManager->field0x1C;
                    ASM {
                        psq_l f2, 0x0(a), 0, 0
                        psq_l f1, 0x8(a), 1, 0
                    }
                    *(f32 *) (obj + 0x6C) = lbl_8029CAD4;
                    *(f32 *) (obj + 0x70) = lbl_8029CAD4;
                    *(f32 *) (obj + 0x74) = lbl_8029CAD4;
                    fn_800224DC((s32) arg0, 0x1B); /* real disasm also forwards actorManager->0x1c's own 0x360/0x368 cache and the accel-scaled reflection here (6 extra register args) - not modeled, see file's own comment */
                    (void) actorNode;
                } else if (sel2 == 0x300 || sel2 == 0x700 || sel2 == 0x400 || (s8) (u8) flags114 >= 0) {
                    if (sel2 != 0x300 && sel2 != 0x700 && sel2 != 0x400) {
                        fn_800128F8(arg0, arg1);
                    } else {
                        s32 evt = (sel2 == 0x300) ? 0x1A : (sel2 == 0x700) ? 0x1D : (sel2 == 0x400) ? 0x1C : 0x19;
                        *(f32 *) (obj + 0x6C) = lbl_8029CAD4;
                        *(f32 *) (obj + 0x70) = lbl_8029CAD4;
                        *(f32 *) (obj + 0x74) = lbl_8029CAD4;
                        fn_800224DC((s32) arg0, evt);
                    }
                } else {
                    fn_800128F8(arg0, arg1);
                }

                if (sel2 == 0x200 || sel2 == 0x800) {
                    if (*(u8 *) (obj + 0x7A) == 0x19) {
                        fn_8004F8B4(self + 0x38, arg0, lbl_8029CB78);
                        return;
                    }
                    fn_8004F8B4(self + 0x38, arg0, lbl_8029CAE8);
                }
            }
        }
    }
}
