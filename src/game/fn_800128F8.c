#include <dolphin/types.h>
#include "game/fn_800128F8.h"
#include "game/fn_800224DC.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/PSMathAsm.h"

extern void *g_levelData;
extern f32 lbl_8029CAD4; /* 0.0f - the usual "reset direction" sentinel elsewhere in this cluster */
extern f32 lbl_8029CAE8;
extern f32 lbl_8029CB08;
extern f32 lbl_8029CB10;
extern f32 lbl_8029CB14;
extern const f32 lbl_8029CB0C; /* 100.0f - marker callback radius/scale */
extern u8 lbl_80166450[]; /* shared identity-matrix-shaped constant table - see game/UpdateSwingCorridorMovementState.c's own extern comment */

/* fn_8004F678 takes no real argument at this call site - real disasm
 * never sets up r3 before the `bl` (r3 still holds this function's own
 * `actor` param, unused by the callee); matches the plain
 * `void fn_8004F678(void)` seen at 2 other already-landed call sites
 * (game/DispatchAttractModeAimReaction.c/game/UpdateChampionSwingPhase.c), not the
 * `fn_8004F678(void *levelData)` guess used elsewhere. */
extern void fn_8004F678(void);

/**
 * @note Address: 0x800128F8
 * @note Size: 0x2DC
 * @note Match: 100% (fuzzy)
 *
 * One of the ground/ledge-probe cluster's shared "abandon current
 * movement, dispatch a fallback state-transition event" helpers - called
 * whenever a sibling movement-state handler (game/UpdateGroundLedgeProbeMovementState.c,
 * game/UpdateCorridorGroundNormalMovementState.c, game/UpdateGroundProbeMovementState.c,
 * game/UpdateHoleCompletionMovementState.c, game/UpdateSwingCorridorMovementState.c) decides the
 * actor needs to fall back to a "no ground"/state-transition path instead
 * of continuing its own update.
 *
 * Clears g_levelData's own 0x04000000 dispatch-in-progress bit and calls
 * fn_8004F678, then re-tests 2 more g_levelData flag bits. If bit 0x20 is
 * already set, unconditionally fires event 6 and returns. Otherwise,
 * inspects `obj`'s own cached hit-node chain (`obj+0x1C` - the same
 * "hitTrack" pointer game/UpdateCorridorGroundNormalMovementState.c's own
 * `fn_80012BD4` caches there): if present and its own `+0x74` sub-node's
 * kind byte (`+0x16`) is 8, forwards event 0x18 only when that sub-node's
 * own further `+0x74` chain byte is also 0x18 (otherwise does nothing);
 * if the hit-node chain is absent/mismatched, falls back to firing a
 * plain event 6.
 *
 * If `obj+0x1C` is NULL entirely, instead dispatches on `obj->0x8`
 * (nonzero -> event 6) and then on `obj->0x114`'s own high byte (the
 * same `sel2`-style dispatch byte game/UpdateCorridorGroundNormalMovementState.c/
 * game/UpdateGroundProbeMovementState.c switch on): values 0x700/0x400/0x300 map to
 * events 0x1D/0x1C/0x1A respectively, but only actually reachable when
 * `obj->0x7A`'s own state byte does NOT already equal that mapped index
 * (when it DOES match, fires a plain event 6 instead); the mapped path
 * then gates on a real 3-float dot product (`actor->rot[2] . obj(0xAC,
 * 0xB0,0xB4)`, the shared `PS_DOT_FOLD3` idiom) against `lbl_8029CB08`
 * - below threshold fires event 6, otherwise re-derives `obj`'s own
 * lean vector from `actor`'s own basis and resets its own velocity
 * fields (`+0x6C/+0x70/+0x74`) to 0.0f before firing the mapped event.
 * `sel2 == 0x8000` ("no ground found") is a separate special case:
 * fires a UI marker callback once (guarded by g_levelData's own 0x20
 * bit) and always fires event 6. The true default case (no recognized
 * `sel2` value) runs a 2nd dot-product gate (`actor->rot[1] .
 * lbl_80166450[0xC,0x10,0x14]`) against `lbl_8029CB10` and, if it
 * passes, re-derives `obj`'s own lean fields (`+0x2C..+0x38`,
 * `+0x6C..+0x78`) from `actor`'s own basis via a hand-scheduled
 * paired-single blend before firing event 0x19.
 *
 * `actor`'s own field reads (`+0x38`/`+0x50`/`+0x5C`/`+0x64`) confirm
 * it's a real `Actor*` (`Actor.posX`/`Actor.rot[1]`/`Actor.rot[2]`,
 * see include/game/Actor.h) - retyped 2026-09-19, byte-identical to
 * the pre-retype baseline. `obj+0x1C`'s own hit-node chain fields
 * (`+0x74`/`+0x16`/`+0x74`/`+0x4`) are left as raw offset casts - no
 * confirmed struct exists yet for that chain (it is NOT
 * game/CollisionNode.h's own `CollisionNode`, whose own layout has no
 * `+0x74` field).
 */
void fn_800128F8(Actor *actor, void *obj) {
    u8 *objb = (u8 *) obj;

    *(u32 *) ((u8 *) g_levelData + 4) &= ~0x04000000;
    fn_8004F678();

    if (*(u32 *) ((u8 *) g_levelData + 4) & 0x400) {
        *(u32 *) ((u8 *) g_levelData + 4) &= ~0x400;
    }

    if (*(u32 *) ((u8 *) g_levelData + 4) & 0x20) {
        fn_800224DC((s32) actor, 6);
        return;
    }

    {
        u8 *hitTrack = *(u8 **) (objb + 0x1C);

        if (hitTrack != NULL) {
            u8 *node = *(u8 **) (hitTrack + 0x74);

            if (node != NULL && *(u8 *) (node + 0x16) == 8) {
                u8 *node2 = *(u8 **) (node + 0x74);

                if (*(u8 *) (node2 + 0x4) == 0x18) {
                    fn_800224DC((s32) actor, 0x18);
                }
            } else {
                fn_800224DC((s32) actor, 6);
            }
            return;
        }

        if (*(u32 *) (objb + 0x8) != 0) {
            fn_800224DC((s32) actor, 6);
            return;
        }

        {
            u16 sel2 = *(u16 *) (objb + 0x114) & 0xFF00;
            s32 idx;

            switch (sel2) {
            case 0x400:
                idx = 0x1C;
                break;
            case 0x700:
                idx = 0x1D;
                break;
            case 0x300:
                idx = 0x1A;
                break;
            case 0x8000:
                goto sel2_no_ground;
            default:
                goto sel2_unrecognized;
            }

            if (idx == *(u8 *) (objb + 0x7A)) {
                fn_800224DC((s32) actor, 6);
                return;
            }

            {
                register f32 *p1 = (f32 *) actor->rot[2];
                register f32 *p2 = (f32 *) (objb + 0xAC);
                register f32 *p3 = (f32 *) &actor->rot[2][2];
                register f32 *p4 = (f32 *) (objb + 0xB4);
                register f32 ps_0, ps_1, ps_2, ps_3;
                f32 dot1, dot1abs;

#ifdef __MWERKS__ // clang-format off
                asm {
                    psq_l    ps_3, 0x0(p1), 0, 0
                    psq_l    ps_0, 0x0(p2), 0, 0
                    psq_l    ps_2, 0x0(p3), 1, 0
                    ps_mul   ps_3, ps_3, ps_0
                    psq_l    ps_1, 0x0(p4), 1, 0
                    PS_DOT_MADD_SUM0(ps_3, ps_2, ps_3, ps_2, ps_1)
                    ps_abs   ps_1, ps_3
                }
#endif // clang-format on
                dot1 = ps_3;
                dot1abs = ps_1;

                if (dot1abs < lbl_8029CB08) {
                    fn_800224DC((s32) actor, 6);
                    return;
                }

                {
                    f32 scale = dot1 * lbl_8029CAE8;
                    register f32 *pa3 = (f32 *) actor->rot[2];
                    register f32 *pa4 = (f32 *) &actor->rot[2][2];
                    register f32 *dst2C = (f32 *) (objb + 0x2C);
                    register f32 *dst34 = (f32 *) (objb + 0x34);
                    register f32 sc = scale;
                    register f32 zero;

#ifdef __MWERKS__ // clang-format off
                    asm {
                        psq_l    ps_2, 0x0(pa3), 0, 0
                        psq_l    ps_1, 0x0(pa4), 1, 0
                        lfs      zero, lbl_8029CAD4
                        ps_muls0 ps_2, ps_2, sc
                        ps_muls0 ps_1, ps_1, sc
                        psq_st   ps_2, 0x0(dst2C), 0, 0
                        psq_st   ps_1, 0x0(dst34), 1, 0
                    }
#endif // clang-format on

                    *(f32 *) (objb + 0x6C) = zero;
                    *(f32 *) (objb + 0x70) = zero;
                    *(f32 *) (objb + 0x74) = zero;
                }

                fn_800224DC((s32) actor, idx);
            }
            return;

sel2_no_ground:
            if (!(*(u32 *) ((u8 *) g_levelData + 4) & 0x20)) {
                MaybeInvokeMarkerCallbackB(0x118, &actor->posX, lbl_8029CB0C);
                *(u32 *) ((u8 *) g_levelData + 4) |= 0x20;
            }
            fn_800224DC((s32) actor, 6);
            return;

sel2_unrecognized: {
                /* True default: no recognized sel2 value. */
                register f32 *pa = (f32 *) actor->rot[1];
                register f32 *ptable = (f32 *) (lbl_80166450 + 0xC);
                register f32 ps_0, ps_1, ps_2, ps_3;
                f32 dot2;
                register f32 zero;

#ifdef __MWERKS__ // clang-format off
                asm {
                    psq_l    ps_3, 0x0(pa), 0, 0
                    psq_l    ps_2, 0x8(pa), 1, 0
                    psq_l    ps_0, 0x0(ptable), 0, 0
                    psq_l    ps_1, 0x8(ptable), 1, 0
                    PS_DOT_FOLD3(ps_3, ps_2, ps_3, ps_2, ps_1, ps_3, ps_0)
                }
#endif // clang-format on
                dot2 = ps_3;

                if (dot2 > lbl_8029CB10) {
                    fn_800224DC((s32) actor, 6);
                    return;
                }

                {
                    f32 weight = lbl_8029CB14 * *(f32 *) (objb + 0x18);
                    register f32 *pa2 = (f32 *) actor->rot[1];
                    register f32 *dst6C = (f32 *) (objb + 0x6C);
                    register f32 *dst74 = (f32 *) (objb + 0x74);
                    register f32 wr = weight;
                    /* sp+0x08/sp+0x0C: (0.0f, weight). sp+0x10/sp+0x14:
                     * (0.0f, real retail garbage here - never initialized;
                     * its lane is multiplied against a 0.0f term
                     * everywhere it is used, so any value here is
                     * equivalent). sp+0x14/sp+0x18 and sp+0x1C: genuine
                     * dead register-pressure spill targets the asm block
                     * below writes and never reads again (retail's own
                     * -O4 allocator spills ps_3/ps_0 back to the stack
                     * right after each is consumed by its ps_sub, even
                     * though nothing downstream reads the spill). */
                    f32 spScratch[6];
                    register f32 *pTmp = spScratch;
                    register f32 *pTmp2 = spScratch + 2;
                    register f32 *pDead1 = spScratch + 3;
                    register f32 *pDead2 = spScratch + 5;
                    register f32 ps_0, ps_1, ps_3, ps_4, ps_5, ps_6, ps_7;

                    zero = lbl_8029CAD4;
                    spScratch[2] = zero;
                    spScratch[0] = zero;
                    spScratch[1] = wr;

#ifdef __MWERKS__ // clang-format off
                    asm {
                        psq_l    ps_3, 0x0(pa2), 0, 0
                        psq_l    ps_1, 0x8(pa2), 1, 0
                        psq_l    ps_4, 0x0(pTmp2), 1, 0
                        ps_mr    ps_5, ps_4
                        psq_l    ps_0, 0x0(pTmp), 0, 0
                        ps_mr    ps_6, ps_0
                        ps_mul   ps_0, ps_0, ps_3
                        ps_madd  ps_4, ps_4, ps_1, ps_0
                        ps_sum0  ps_0, ps_4, ps_0, ps_0
                        fneg     ps_7, ps_0
                        ps_muls0 ps_3, ps_3, ps_7
                        ps_muls0 ps_0, ps_1, ps_7
                        ps_sub   ps_6, ps_6, ps_3
                        psq_st   ps_3, 0x0(pDead1), 0, 0
                        ps_sub   ps_5, ps_5, ps_0
                        psq_st   ps_0, 0x0(pDead2), 1, 0
                        psq_st   ps_6, 0x0(dst6C), 0, 0
                        psq_st   ps_5, 0x0(dst74), 1, 0
                    }
#endif // clang-format on
                }

                *(f32 *) (objb + 0x2C) = zero;
                *(f32 *) (objb + 0x30) = zero;
                *(f32 *) (objb + 0x34) = zero;
                fn_800224DC((s32) actor, 0x19);
                return;
            }
        }
    }
}
