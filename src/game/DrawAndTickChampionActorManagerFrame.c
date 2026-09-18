#include <dolphin/types.h>
#include "game/DrawChampionActorManagerFrame.h"
#include "game/ClearStreamBuffer.h"
#include "game/MaybeFlushActorMarkerQueue.h"
#include "game/fn_8012DD0C.h"
#include "game/SetChannelMtx.h"
#include "game/ActorManagerViewportWidgetHelpers.h"
#include "game/BuildNodeWorldAabbCorners.h"
#include "game/fn_8012C874.h"
#include "game/RenderPipelineState.h"
#include "game/fn_80063760.h"
#include "game/fn_800A61D8.h"
#include "game/fn_8013A5B8.h"
#include "game/ResolvedCourseHandle.h"
#include "game/ZeroField0x50AndReturn.h"
#include "game/fn_800AC740.h"
#include "game/DispatchNodeListByKind.h"
#include "game/TickChampionActorManagerFrame.h"
#include "game/UpdateActorEventRecords.h"
#include "game/fn_800CBD58.h"
#include "game/fn_800A6118.h"
#include "game/RunPerPlayerTypeDispatchLoop.h"
#include "game/fn_80022718.h"


extern f32 lbl_8029ECE4; /* accumulator seed constant (0.0f, leading guess) */
extern f32 lbl_8029ECE8; /* 1/8 scale constant for the 8-corner centroid average */
extern f32 lbl_8029ECEC; /* scale used in the final radius-like scalar below: (lbl_8029ECEC+1) * dot(result,result) */

extern void fn_80140E6C(void *dir); /* real canonical body: game/Vec3NormalizeH.c - normalizes a 3-float vector in place (no-op if magnitude < kNormalizeEpsilon), single pointer arg confirmed via that file's own real definition */

/**
 * @note Address: 0x800ACD78
 * @note Size: 0x3CC
 * @note Match: 74.09% (fuzzy)
 *
 * Champion mode's actor-manager per-frame DRAW helper (paired with the
 * "tick" sibling TickChampionActorManagerFrame - see LevelStateUpdate.c's own top comment).
 * Sets up 2 channel matrices (viewport widget helpers, slot 2 at
 * actorManager->0xC+0x270 and slot 1 at +0x90), then - if actorManager->
 * 0x28 (a real node/scratch flag) is set - computes the 8-corner world
 * AABB of `actorManager->0x28`'s own node (`BuildNodeWorldAabbCorners`),
 * looks up a representative corner via the still-undecompiled
 * `fn_8012C874`, and if found, computes that AABB's CENTROID (sum of all
 * 8 corners' x/y/z scaled by 1/8, a real Gekko paired-single SIMD
 * reduction - hand-transcribed as inline asm per this project's own
 * `ps_*` convention, m2c cannot decode it) and stores the raw
 * position-relative-to-centroid delta (+0x1F0/+0x1F4/+0x1F8), a position
 * copy (+0x200/+0x204/+0x208), that same delta NORMALIZED in place via
 * the already-landed `fn_80140E6C` (game/Vec3NormalizeH.c - a real 1-arg
 * call, not the 4-paired-register-arg shape an earlier pass here
 * mistakenly inferred from leftover-register liveness) and negated
 * (+0x210/+0x214/+0x218), and a final `(lbl_8029ECEC+1) *
 * dot(delta,delta)` scalar (+0x21C, re-derived algebraically from
 * retail's real `ps_madds0`/`ps_mul`/`ps_madd`/`ps_sum0` chain) into
 * `actorManager->0xC`'s own fields.
 *
 * The rest of the function (post-AABB-block) ticks a DVD stream buffer
 * pointer, clears a stream buffer, flushes a marker-queue slot, applies a
 * fixed render option, conditionally calls `fn_8013A5B8`, applies a global
 * fog zone's render options from `g_resolvedCourseHandle` (gated on its own
 * `fogEndZ` field exceeding the same accumulator-seed constant), conditionally calls
 * `fn_800AC740` (a `static` sibling in the same auto-blob, not decompiled
 * here), then walks 2 SEPARATE singly-linked node lists (+0x24 and +0x20)
 * calling `fn_80063760` for each node whose own +0x16 byte is 3 and +0x10
 * bit mask 0xC0 is clear, and finally flushes the actor-marker queue,
 * calls `fn_8012DD0C`, and conditionally dispatches
 * `DispatchNodeListByKind` if +0x3C is set.
 *
 * Real 3rd argument to `BuildNodeWorldAabbCorners` (`actorManager->0x28`)
 * and the real corner-array-pointer 1st argument to `fn_8012C874` were
 * both dropped by m2c's own first-cut translation - both are a "value
 * already in the right register" reuse from an earlier load, confirmed
 * via ground-truth disasm (same bug class as fn_80088198/
 * MaybeDrawScrollingNameBannerPair elsewhere in this session).
 *
 * Confirmed via m2c + full ground-truth disasm cross-check
 * (build/GKREB2/asm/auto_01_800AC1A8_text.s). NonMatching - the paired-
 * single centroid/radius block is hand-transcribed asm (logic verified
 * instruction-by-instruction against retail, not proven byte-identical
 * given the surrounding C loop's own register allocation), the rest is
 * plain C confirmed field-for-field.
 */
void DrawChampionActorManagerFrame(s32 actorManager) {
    u8 *am = (u8 *) actorManager;
    u8 *widget = *(u8 **) (am + 0xC);
    u8 *node28 = *(u8 **) (am + 0x28);
    u8 *n;

    SetChannelMtx(2, (f32 (*)[4]) (widget + 0x270));
    fn_8012D1A0(widget, widget + 0x90);
    SetChannelMtx(1, (f32 (*)[4]) (widget + 0x90));
    fn_8012D0D8(widget);

    if (node28 != NULL) {
        f32 corners[24]; /* 8 AABB corners x 3 floats (sp60) */
        f32 scratch[16]; /* 2nd BuildNodeWorldAabbCorners output (sp20), unused further here */

        BuildNodeWorldAabbCorners(corners, node28, scratch);
        if (fn_8012C874((s32) corners, 6, widget + 0x30) != -1) {
            f32 accum[4]; /* accum[0]=sumX, accum[1]=sumY, accum[2]=sumZ */
            f32 result[4]; /* result[0]=avgX-posX, result[1]=avgY-posY, result[2]=avgZ-posZ */
            f32 *corner = corners;
            s32 i;

            accum[0] = lbl_8029ECE4;
            accum[1] = lbl_8029ECE4;
            accum[2] = lbl_8029ECE4;

            /* Real Gekko paired-single sum-of-8-corners reduction - each
             * of the 12 floats per 4-corner group (offsets 0x0,0x8,0xC,
             * 0x14,0x18,0x20,0x24,0x2C relative to `corner`) is added into
             * `accum` exactly once via a staggered pairing that exploits
             * 2-wide SIMD (retail runs this as one `mtctr 2`/`bdnz` loop
             * over both 4-corner groups; expressed here as a real C loop
             * around one transcribed iteration - the loop CONTROL itself
             * is not expected to byte-match, only the arithmetic). */
            for (i = 0; i < 2; i++) {
                register f32 *acc = accum;
                register f32 *cp = corner;
                register f32 p0, p1, p2, p3;
                asm {
                    psq_l p3, 0(acc), 0, 0
                    psq_l p1, 0(cp), 0, 0
                    psq_l p2, 8(acc), 1, 0
                    ps_add p3, p3, p1
                    psq_l p0, 8(cp), 1, 0
                    psq_l p1, 0xc(cp), 0, 0
                    ps_add p2, p2, p0
                    psq_l p0, 0x14(cp), 1, 0
                    psq_st p3, 0(acc), 0, 0
                    ps_add p3, p3, p1
                    psq_l p1, 0x18(cp), 0, 0
                    psq_st p2, 8(acc), 1, 0
                    ps_add p2, p2, p0
                    psq_l p0, 0x20(cp), 1, 0
                    psq_st p3, 0(acc), 0, 0
                    ps_add p3, p3, p1
                    psq_l p1, 0x24(cp), 0, 0
                    psq_st p2, 8(acc), 1, 0
                    ps_add p2, p2, p0
                    psq_l p0, 0x2c(cp), 1, 0
                    psq_st p3, 0(acc), 0, 0
                    ps_add p3, p3, p1
                    psq_st p2, 8(acc), 1, 0
                    ps_add p2, p2, p0
                    psq_st p3, 0(acc), 0, 0
                    psq_st p2, 8(acc), 1, 0
                }
                corner += 12;
            }

            /* centroid = accum * (1/8); result = centroid - position */
            {
                register f32 *acc = accum;
                register f32 *outp = result;
                register f32 *wp = (f32 *) widget;
                register f32 k8 = lbl_8029ECE8;
                register f32 p0, p1, p2, p3, p4;
                asm {
                    psq_l p4, 0(wp), 0, 0
                    psq_l p3, 0(acc), 0, 0
                    ps_muls0 p1, p3, k8
                    psq_l p3, 8(wp), 1, 0
                    psq_l p2, 8(acc), 1, 0
                    ps_muls0 p0, p2, k8
                    ps_sub p2, p1, p4
                    ps_sub p1, p0, p3
                    psq_st p2, 0(outp), 0, 0
                    psq_st p1, 8(outp), 1, 0
                }
            }

            *(f32 *) (widget + 0x1F0) = result[0];
            *(f32 *) (widget + 0x1F4) = result[1];
            *(f32 *) (widget + 0x1F8) = result[2];
            *(f32 *) (widget + 0x200) = *(f32 *) (widget + 0);
            *(f32 *) (widget + 0x204) = *(f32 *) (widget + 4);
            *(f32 *) (widget + 0x208) = *(f32 *) (widget + 8);
            *(s32 *) (widget + 0x1E0) = 1;

            /* fn_80140E6C's real, canonical signature is a single pointer
             * arg (game/Vec3NormalizeH.c) - normalizes `result` IN PLACE
             * (unless its magnitude is below kNormalizeEpsilon, in which
             * case it's left untouched). The several other live registers
             * visible at this call site in the disasm (posXY/posZ/the
             * pre-negation delta) are genuine "value already in a
             * register" leftovers, NOT real extra arguments - confirmed
             * by cross-referencing this project's own already-landed
             * fn_80140E6C body, which only ever reads r3. */
            fn_80140E6C(result);

            *(f32 *) (widget + 0x210) = -result[0];
            *(f32 *) (widget + 0x214) = -result[1];
            *(f32 *) (widget + 0x218) = -result[2];

            /* Final radius-like scalar: (lbl_8029ECEC + 1) * dot(result,
             * result), where `result` is whatever fn_80140E6C left it as
             * (the normalized unit vector in the common case, or the raw
             * delta if the magnitude was below epsilon). Re-derived from
             * retail's real ps_madds0/ps_mul/ps_madd/ps_sum0 chain by hand
             * (each ps_madds0 broadcasts its own operand's ps0 lane, i.e.
             * `result[i] * lbl_8029ECEC + result[i]` per component,
             * confirmed algebraically equal to this plain dot-product
             * form) - the real +0x21C field meaning is not independently
             * confirmed beyond the math itself. */
            *(f32 *) (widget + 0x21C) = (lbl_8029ECEC + 1.0f) *
                (result[0] * result[0] + result[1] * result[1] + result[2] * result[2]);
        }
    }

    fn_800A61D8(*(s32 *) (am + 0x58), widget);
    *(void **) (widget + 0x154) = *(void **) (am + 0x5C);
    ClearStreamBuffer(*(void **) (am + 0x5C));
    ZeroField0x50AndReturn(*(s32 *) (am + 0x64));
    *(u32 *) (am + 0x3C) = 0U;
    SetRenderOption(RENDER_OPTION_0x8B, *(u32 *) (am + 8));

    if (*(u32 *) (am + 0x40) != 0U) {
        fn_8013A5B8(widget);
    }

    if (g_resolvedCourseHandle.fogEndZ > lbl_8029ECE4) {
        SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 1U);
        SetRenderOption(RENDER_OPTION_FOG_START_Z, *(u32 *) &g_resolvedCourseHandle.fogStartZ);
        SetRenderOption(RENDER_OPTION_FOG_END_Z, *(u32 *) &g_resolvedCourseHandle.fogEndZ);
        SetRenderOption(RENDER_OPTION_FOG_COLOR, g_resolvedCourseHandle.fogColor);
        SetRenderOption(RENDER_OPTION_FOG_TYPE, 2U);
    } else {
        SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0U);
    }

    if (*(u32 *) (am + 0x10) != 0U) {
        fn_800AC740(actorManager);
    }

    n = *(u8 **) (am + 0x24);
    if (n != NULL) {
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1U);
        do {
            if (n[0x16] == 3 && (*(u32 *) (n + 0x10) & 0xC0) == 0) {
                fn_80063760(widget, n, *(s32 *) (am + 0x4C), *(f32 *) (am + 0));
            }
            n = *(u8 **) (n + 4);
        } while (n != NULL);
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1U);
    }

    MaybeFlushActorMarkerQueue(*(void **) (am + 0x64));
    fn_8012DD0C(widget, *(u32 **) (am + 0x5C));

    n = *(u8 **) (am + 0x20);
    if (n != NULL) {
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1U);
        do {
            if (n[0x16] == 3 && (*(u32 *) (n + 0x10) & 0xC0) == 0) {
                fn_80063760(widget, n, *(s32 *) (am + 0x4C), *(f32 *) (am + 0));
            }
            n = *(u8 **) (n + 4);
        } while (n != NULL);
        SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1U);
    }

    {
        void *nodeList = *(void **) (am + 0x3C);

        if (nodeList != NULL) {
            DispatchNodeListByKind((void *) actorManager, nodeList);
        }
    }

    SetRenderOption(RENDER_OPTION_FOG_ENABLE_ALIAS, 0U);
}

/**
 * @note Address: 0x800AD144
 * @note Size: 0x80
 * @note Match: 99.69% (fuzzy)
 *
 * Champion mode's actor-manager per-frame TICK helper (paired with the
 * "draw" sibling DrawChampionActorManagerFrame - both called back-to-back from
 * LevelStateUpdate.c's own per-frame update). Stores `dt` into
 * `actorManager+0x4`, accumulates it into a running total at
 * `actorManager+0x0`, clears `actorManager+0x28` (the same "node/scratch"
 * flag DrawChampionActorManagerFrame's own draw half reads), then - if `actorManager+0x44`
 * is set - forwards that field's own VALUE (not the actorManager pointer
 * itself) to the already-landed `UpdateActorEventRecords` as its real
 * `owner` argument (confirmed via ground-truth disasm: r3 is never
 * reloaded between the null check and the call, so the value already in
 * r3 - `actorManager->0x44` - is what gets passed). Always ticks
 * `fn_800CBD58` (real signature already landed, game/
 * ActorInitValueSecondHopTargets.c), conditionally `fn_80022718` if
 * `actorManager+0x10` is set, always `RunPerPlayerTypeDispatchLoop`, and finally
 * `fn_800A6118(actorManager->0x58, dt)`.
 *
 * Confirmed via m2c + full ground-truth disasm cross-check
 * (build/GKREB2/asm/auto_01_800AD144_text.s) - every field offset/call arg
 * matches exactly. NonMatching, 99.69% fuzzy match (report.json) after
 * fixing 2 real gaps found via rawdiff: the `owner != 0` check needs to be
 * an unsigned compare (retail's `cmplwi`, not a signed `cmpwi` - fixed by
 * typing `owner` as `u32`) and the earlier `s32 actorManager` param type
 * for `owner`'s source field. Sole remaining residual (2 raw words, offsets
 * +0x44/+0x48) is a pure register tie-break: retail loads the
 * `actorManager+0x10` flag into r4 (`lwz r4, 0x10(r31)` / `cmplwi r4, 0`),
 * our build loads it into r0 - every other instruction in the function is
 * byte-identical. Re-attempted 2026-09-10 with a real isolated permuter
 * scaffold (tools/permuter_new.py + tools/permuter_run.py, genetic/
 * population mode, -j 16): two separate ~8-9 minute runs (~118k combined
 * iterations) never produced a candidate below the base score of 10 (the
 * unmodified source's own score). Also manually tried the
 * register-tiebreak playbook's declaration-order/block-scoping levers
 * (naming the flag load as its own local, swapping its declaration order
 * against `owner`) - neither moved the allocator's choice. Confirmed
 * plateau; not chased further.
 */
void TickChampionActorManagerFrame(s32 actorManager, f32 dt) {
    u8 *am = (u8 *) actorManager;
    u32 owner;

    *(f32 *) (am + 4) = dt;
    *(f32 *) (am + 0) = *(f32 *) (am + 0) + dt;
    *(s32 *) (am + 0x28) = 0;

    owner = *(u32 *) (am + 0x44);
    if (owner != 0U) {
        UpdateActorEventRecords((void *) owner);
    }

    fn_800CBD58((void *) am);

    if (*(u32 *) (am + 0x10) != 0U) {
        fn_80022718(actorManager);
    }

    RunPerPlayerTypeDispatchLoop(actorManager);
    fn_800A6118(*(s32 *) (am + 0x58), *(f32 *) (am + 4));
}
