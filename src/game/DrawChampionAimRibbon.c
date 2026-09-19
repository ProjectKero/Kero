#include <dolphin/types.h>
#include <dolphin/vec.h>
#include <dolphin/mtx.h>
#include <dolphin/gx/GXEnum.h>
#include <dolphin/gx/GXGeometry.h>
#include <dolphin/gx/GXVert.h>
#include "game/DrawChampionAimRibbon.h"
#include "game/Mtx44Identity.h"
#include "game/SetChannelMtx.h"
#include "game/Message.h"
#include "game/game.h"
#include "game/MaybeSetSlotOption.h"
#include "game/MessageChannelParams.h"
#include "game/TevStageSetters.h"
#include "game/DrawEngineFlush.h"
#include "game/Vec3NormalizeH.h"
#include "game/fn_80141740.h"
#include "game/AlignedVec4.h"

extern f32 g_colorQuantizeScale255[2]; /* {255.0f, 255.0f} - see game/ActorEventHandlerCluster_8002866C.c's own copy of this same shared global */

/* This TU's own literal-pool copies of shared constant VALUES (each already
 * has an identically-VALUED sibling declared elsewhere under a different
 * name/address - e.g. kFloatOne in game/Mtx44Identity.c - but retail keeps a
 * SEPARATE per-translation-unit .sdata2 slot per real MWCC literal-pooling
 * behavior, confirmed by reading the raw bytes at each of these addresses
 * directly out of the retail DOL). */
extern f32 lbl_8029D278; /* 1.0f */
extern f32 lbl_8029D27C; /* 0.0f */
extern f32 lbl_8029D280; /* 0.25f - initial/per-vertex fade-fraction step numerator */
extern f32 lbl_8029D284; /* 255.0f - alpha-byte fade scale */
extern f32 lbl_8029D288; /* -0.125f - "outer" ribbon half-width scale */
extern f32 lbl_8029D28C; /* 0.125f - "inner" ribbon half-width scale (same magnitude, opposite sign) */
extern f32 lbl_8029D290; /* 0.005f - per-vertex scroll/phase decrement */

/* Real 3x3 identity matrix (confirmed via raw retail .data bytes: rows
 * (1,0,0)/(0,1,0)/(0,0,1), 1 trailing 0.0f pad float to round out the real
 * 0x28-byte object) - this function only ever reads row[1] (the Y axis) out
 * of it, for the cross(YAxis, delta) perpendicular calc below. */
extern Vec lbl_80166450[3];

/* Not yet decompiled elsewhere (real address 0x80141740, size 0x150) - real
 * 2-pointer-argument shape confirmed via direct disasm at its own entry
 * (dereferences params4[0]/[1]/[2]/[3], all 4 slots, not just 1): looks like
 * a gradient/HSV-style color sampler (params4 = {t, 1.0f, 1.0f, 0.0f} at
 * every call site here, only the first slot varies per vertex). */

/**
 * @note Address: 0x8003E8FC
 * @note Size: 0x468
 * @note Match: 87.72% (fuzzy)
 *
 * User-confirmed real visual identity (2026-09-06): this draws the rainbow
 * shot-AIMING preview ribbon - visible only while actively aiming a shot,
 * and no longer rendered once the frog/ball is launched. This matches the
 * call-site gate at `*(ctx+4) & 0x40000000` (LevelStateUpdate.c:438 and
 * its StrokePlay/AttractMode siblings), which builds up the underlying
 * `trail` IndexedElementArray (ctx+0x480) frame-by-frame while set and
 * resets it to empty the instant it clears - i.e. that bit is very likely
 * "IsAiming", not "shot in flight" as an earlier draft of this comment
 * assumed. Where that bit actually gets set/cleared (which per-state
 * handler enters/exits the aiming sub-state) is NOT yet located - grep
 * for `LevelSubStateFn` dispatch table entries touching `ctx + 4` for the
 * next lead. If confirmed, this function (and the ctx+4 field itself)
 * should be renamed accordingly instead of kept as DrawChampionAimRibbon.
 *
 * Champion mode's fading motion-trail RIBBON draw helper, called once per
 * frame from all 3 mode updates (LevelStateUpdate.c/LevelStateUpdateStrokePlay.c/
 * LevelStateUpdateAttractMode.c) as `DrawChampionAimRibbon(ctx + 0x300, ...)` - a
 * DIFFERENT sub-record than the `trail` IndexedElementArray passed to the
 * sibling DrawChampionTrailMarkerDecal right before it (this one reads its own point-history
 * array via `widget->0x78->0x14`, count via `widget->0x78->8`). `flag` (2nd
 * arg) is genuinely dead - confirmed via disasm, r4 is clobbered before ever
 * being read.
 *
 * If the point-history record exists and has count > 0 points: sets a
 * fixed additive-blend, no-cull, unlit render state (`Mtx44Identity`/
 * `SetChannelMtx(0, ...)`, `BindTextTexture(-1)`, a 1-stage TEV preset via
 * `MaybeSetTevStageParam`), then draws ONE `GX_TRIANGLESTRIP` of
 * `count * 2` vertices, walking the point array BACKWARD (from the newest
 * recorded point down to index 0). Per point: samples a gradient color via
 * the still-unnamed `fn_80141740` (real 4-float input `{t, 1.0f, 1.0f,
 * 0.0f}`, only `t` varies - a scrolling phase that decrements by 0.005f
 * every vertex and wraps +1.0f below 0), quantizes it to RGB bytes via the
 * same `g_colorQuantizeScale255`+GQR2 idiom as
 * game/ActorEventHandlerCluster_8002866C.c's `OpStoreQuantizedColorByFlag`,
 * then OVERWRITES the alpha byte with a separate fade value
 * (`255.0f * fadeFraction`, `fadeFraction` starting at 0.25f and stepping
 * by `0.25f/count` each vertex - a real precomputed-once-per-call step, not
 * a per-vertex division: an earlier m2c-only draft mistakenly recomputed
 * `0.25f/count` every iteration). For every point except the very last
 * (array index 0, i.e. when only 1 point remains to process) computes a
 * fresh perpendicular-to-travel-direction vector (`perp`) via
 * `cross(YAxis, delta)` where `delta = point[i-1] - point[i]` and `YAxis`
 * is row[1] of the shared `lbl_80166450` identity-matrix constant - the
 * SAME real Gekko paired-single cross-product shuffle idiom as
 * game/ComputeTriangleNormal.c (`ps_merge10`/`ps_msub`/`ps_merge11`/
 * `ps_merge01`/`ps_neg`, hand-transcribed directly from disasm, m2c cannot
 * decode it) - then normalizes it in place via the already-landed
 * `fn_80140E6C`. On the LAST point, `perp` is genuinely left as whatever
 * the PREVIOUS iteration computed (retail simply skips the block; the
 * stack slot is never re-cleared) - a real, confirmed retail quirk
 * reproduced here via a loop-scoped local rather than "fixed", and the
 * corresponding UNINITIALIZED-if-count==1 case is left as-is too (no real
 * caller is known to pass a 1-point trail). Each point then emits 2 strip
 * vertices (`point + perp*outerScale`, `point + perp*innerScale`, real
 * `-0.125f`/`0.125f` constants - i.e. a ribbon `0.25f` units wide centered
 * on the point) via 2 more small `ps_madds0` asm islands, each followed by
 * plain `GXPosition3f32`/`GXColor4u8` calls (the real retail FIFO writes,
 * confirmed identical shape via disasm) sharing the SAME quantized+faded
 * color for both vertices of a point.
 *
 * Confirmed via full ground-truth disasm (build/GKREB2/asm/auto_01_8003B620_text.s
 * covers this address) - m2c itself failed outright (the same
 * `clrlwi`/`subfic`/`stwux` dynamic stack-realignment prologue class
 * documented on game/fn_80088198.c, m2c's parser can't model it; MWCC
 * generates this automatically here too, purely from saving f22-f31 to the
 * stack - no manual prologue asm needed). NonMatching, first cut - real
 * control flow/field offsets/every asm island's instruction sequence
 * confirmed field-for-field via disasm; not yet raw_bytes_match-verified
 * given the size, and the register/stack-slot allocation around the
 * GXPosition3f32/GXColor4u8 FIFO-write tails is not expected to land exact
 * on a first pass (same class of residual as game/DrawOffsetQuad.c's own
 * documented siblings).
 */
void DrawChampionAimRibbon(void *ctx, s32 flag) {
    u8 *widget = (u8 *) ctx;
    u8 *rec = *(u8 **) (widget + 0x78);

    if (rec != NULL) {
        s32 count = *(s32 *) (rec + 8);

        if (count > 0) {
            Vec *points = *(Vec **) (rec + 0x14);
            Vec *cur = &points[count - 1];
            Mtx44 mtx;
            AlignedVec4 params; /* real 2nd arg to fn_80141740 - only params.v[0] varies per vertex */
            f32 fadeFrac;
            f32 fadeStep;
            Vec perp; /* deliberately left uninitialized across the LAST vertex - see top comment */
            s32 i;
            register f32 quantScale; /* g_colorQuantizeScale255, a real psq_l PAIR (both lanes 255.0f, but loaded as one instruction, not a broadcast) */
            register f32 alphaScale; /* 255.0f */
            register f32 tStep; /* 0.005f */
            register f32 zero; /* 0.0f */

            /* Real retail statement order (confirmed via disasm/objdiff):
             * the point-array pointer is computed FIRST, then this whole
             * render-state setup block runs, and ONLY AFTER IT RETURNS does
             * retail compute fadeStep/params.v/nverts - not before, as an
             * earlier draft of this file had it (that ordering compiled but
             * scheduled the whole fade-step float block ahead of the setup
             * calls instead of after, a real, avoidable statement-order
             * mismatch, not just a register tiebreak). */
            Mtx44Identity(mtx);
            SetChannelMtx(0, mtx);
            SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0U);
            SetRenderOption(RENDER_OPTION_CULL_MODE, 0U);
            BindTextTexture(-1);
            SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 1U);
            SetRenderOption(RENDER_OPTION_BLEND_TYPE, 1U);
            SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4U);
            SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5U);
            MaybeSetSlotOption(1, SLOT_OPTION_COLOR_PRESET, 1);
            MaybeSetSlotOption(0, SLOT_OPTION_COLOR_PRESET, 3);
            MaybeSetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 3);
            SetChannelParams(0, 0xF, 0, 0, 0, 1);
            SetChannelParams(2, 0xF, 0, 0, 0, 1);
            MaybeResetTevStage(0);
            MaybeSetTevStageParam(0, 9, 1, 1, 4, 0);
            MaybeSetTevStageParam(0, 0xB, 1, 1, 5, 0);
            SetTexCoordGenCount(0);
            SetTevOrder(0, 0xFF, 0xFF, 4);
            MaybeFlushChannelState();

            fadeStep = lbl_8029D280 / (f32) count; /* real single fdivs, computed once after the setup calls */
            fadeFrac = lbl_8029D280; /* 0.25f */
            params.v[0] = *(f32 *) (widget + 0x84);
            params.v[1] = lbl_8029D278; /* 1.0f */
            params.v[2] = lbl_8029D278; /* 1.0f */
            params.v[3] = lbl_8029D27C; /* 0.0f */
            alphaScale = lbl_8029D284; /* 255.0f */
            tStep = lbl_8029D290; /* 0.005f */
            zero = lbl_8029D27C; /* 0.0f */

            /* These 4 constants are read on EVERY vertex but never change -
             * retail loads each ONCE here (persisting in a callee-saved FPR
             * across the whole loop, safe across the fn_80141740/
             * fn_80140E6C calls inside it) rather than reloading every
             * iteration; matched here via `register` locals declared
             * outside the loop and referenced (not reloaded) inside it. */
            {
                register f32 *scalep = g_colorQuantizeScale255;
                asm {
                    psq_l quantScale, 0(scalep), 0, 0
                }
            }

            GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, (u16) (count * 2));

            for (i = count; i > 0; i--) {
                f32 color4[4];
                u8 rgba[4];
                u8 finalColor[4];

                fn_80141740(color4, params.v);

                /* Quantize color4*{255,255} to bytes via GQR2 - same
                 * established idiom as
                 * game/ActorEventHandlerCluster_8002866C.c's
                 * OpStoreQuantizedColorByFlag, just fed directly from a
                 * real 4-float array instead of 3 loose floats + a padded
                 * 4th. */
                {
                    register f32 ps0, ps1;
                    register f32 *outp = color4;
                    register u8 *dst = rgba;
                    asm {
                        psq_l ps0, 0(outp), 0, 0
                        psq_l ps1, 8(outp), 0, 0
                        ps_mul ps0, ps0, quantScale
                        ps_mul ps1, ps1, quantScale
                        psq_st ps0, 0(dst), 0, 2
                        psq_st ps1, 2(dst), 0, 2
                    }
                }

                *(u32 *) finalColor = *(u32 *) rgba;
                finalColor[3] = (u8) (s32) (alphaScale * fadeFrac); /* alpha = 255.0f * fadeFrac */

                if (i > 1) {
                    /* delta = point[i-2] - point[i-1] (prevVec - curVec in
                     * this backward walk), perp = cross(YAxis, delta),
                     * normalized in place below - real Gekko paired-single
                     * cross-product shuffle, SAME idiom as
                     * game/ComputeTriangleNormal.c's own (ps_merge10/
                     * ps_msub/ps_merge11/ps_merge01/ps_neg), m2c cannot
                     * decode it. */
                    Vec delta_scratch; /* real retail spill/reload-broadcast slot for delta.z */
                    register Vec *curv = cur;
                    register Vec *axisY = &lbl_80166450[1];
                    register Vec *scratch = &delta_scratch;
                    register Vec *perpOut = &perp;
                    register f32 ps0, ps1, ps2, ps3, ps4, ps5;
                    asm {
                        psq_l ps2, -4(curv), 1, 0
                        psq_l ps0, 8(curv), 1, 0
                        psq_l ps3, -0xc(curv), 0, 0
                        psq_l ps1, 0(curv), 0, 0
                        ps_sub ps2, ps2, ps0
                        lfs ps4, 0x14(axisY)
                        ps_sub ps3, ps3, ps1
                        psq_l ps5, 0xc(axisY), 0, 0
                        psq_st ps2, 8(scratch), 1, 0
                        ps_merge10 ps0, ps3, ps3
                        lfs ps2, 8(scratch)
                        ps_mul ps4, ps3, ps4
                        psq_st ps3, 0(scratch), 0, 0
                        ps_muls0 ps1, ps3, ps5
                        ps_msub ps4, ps5, ps2, ps4
                        ps_msub ps5, ps5, ps0, ps1
                        ps_merge11 ps1, ps4, ps4
                        ps_merge01 ps5, ps4, ps5
                        psq_st ps1, 0(perpOut), 1, 0
                        ps_neg ps5, ps5
                        psq_st ps5, 4(perpOut), 0, 0
                    }
                    fn_80140E6C(&perp);
                }

                {
                    /* outer strip vertex: point + perp*outerScale */
                    register Vec *curv = cur;
                    register Vec *perpv = &perp;
                    register f32 outerScale = lbl_8029D288; /* -0.125f */
                    register f32 ps0, ps1, ps2;
                    Vec outerPos;
                    register f32 *outp = (f32 *) &outerPos;
                    asm {
                        psq_l ps2, 0(perpv), 0, 0
                        psq_l ps0, 0(curv), 0, 0
                        psq_l ps1, 8(perpv), 1, 0
                        ps_madds0 ps2, ps2, outerScale, ps0
                        psq_l ps0, 8(curv), 1, 0
                        ps_madds0 ps1, ps1, outerScale, ps0
                        psq_st ps2, 0(outp), 0, 0
                        psq_st ps1, 8(outp), 1, 0
                    }
                    GXPosition3f32(outerPos.x, outerPos.y, outerPos.z);
                    GXColor4u8(finalColor[0], finalColor[1], finalColor[2], finalColor[3]);
                }

                {
                    /* inner strip vertex: point + perp*innerScale */
                    register Vec *curv = cur;
                    register Vec *perpv = &perp;
                    register f32 innerScale = lbl_8029D28C; /* 0.125f */
                    register f32 ps0, ps1, ps2;
                    Vec innerPos;
                    register f32 *innp = (f32 *) &innerPos;
                    asm {
                        psq_l ps2, 0(perpv), 0, 0
                        psq_l ps0, 0(curv), 0, 0
                        psq_l ps1, 8(perpv), 1, 0
                        ps_madds0 ps2, ps2, innerScale, ps0
                        psq_l ps0, 8(curv), 1, 0
                        ps_madds0 ps1, ps1, innerScale, ps0
                        psq_st ps2, 0(innp), 0, 0
                        psq_st ps1, 8(innp), 1, 0
                    }
                    GXPosition3f32(innerPos.x, innerPos.y, innerPos.z);
                    GXColor4u8(finalColor[0], finalColor[1], finalColor[2], finalColor[3]);
                }

                {
                    f32 t = params.v[0] - tStep;
                    if (t < zero) {
                        t += lbl_8029D278; /* 1.0f */
                    }
                    params.v[0] = t;
                }
                fadeFrac += fadeStep;
                cur--;
            }
            GXEnd();

            SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 1U);
            SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0U);
            SetRenderOption(RENDER_OPTION_CULL_MODE, 2U);
        }
    }
}
