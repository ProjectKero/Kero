#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/MaybeUpdateBottleCapGallery.h"
#include "game/RenderPipelineState.h"
#include "game/DrawQuad.h"
#include "game/SetTevPresetA.h"
#include "game/Mtx44Identity.h"
#include "game/Mtx44ToMtx33.h"
#include "game/MtxRowConcat.h"
#include "game/fn_800ACD78.h"
#include "game/fn_800BDC50.h"
#include "game/fn_80129A10.h"
#include "game/fn_8013FD1C.h"
#include "game/fn_8013F0F0.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif

extern void *g_actorManager;
extern s32 lbl_80262AD8[]; /* the shared 640-entry render-slot-handle array */

/* The Bottle Cap gallery screen's own private 0x7C0-byte TexturedRect
 * layout table - see game/MaybeDrawBottleCapGalleryPanel.c's own comment (confirmed size,
 * confirmed private to these 2 files). */
extern TexturedRect lbl_8016DA20[0x7C];

/* Pointer to the currently-selected-language Bottle Cap gallery table -
 * see game/MaybeDrawBottleCapGalleryPanel.c's own comment for the full identification. */
extern void *lbl_8029BD70;

extern u8 lbl_80262520; /* a shared progress-bar widget flag byte, see game/LevelStateUpdate.c's own use */
extern u8 lbl_802624E0; /* sibling flag byte, same shape as lbl_80262520 */

extern void MaybeForwardSimpleEvent1(s32 eventId, s32 x, s32 y, s32 z, s32 flag, void *data, u32 color); /* real 7-arg signature - see game/ScorecardStateUpdate.c's own comment */

extern void MaybeDrawBottleCapGalleryPanel(void *ctx); /* game/MaybeDrawBottleCapGalleryPanel.c, the gallery's background/chrome draw pass */

M2C_UNK fn_8012D0D8(void *actor); /* still-undecompiled, called once per hovered grid slot right after fn_800BDC50 */
M2C_UNK fn_80140174(void *dstMtx, void *vec); /* still-undecompiled orientation helper, sibling of fn_801402A8 (MtxRowConcat.h) */
void MaybeClearStreamBuffer(void *buffer); /* game/ClearStreamBuffer.c */
void fn_8012DD0C(void *arg0, u32 *arg1); /* game/fn_8012DD0C.c */

extern const f32 kRsqrtNRCoeffs; /* real {3.0f, 0.5f} pair, see game/Vec3NormalizeH.c */

/* Real values confirmed via direct retail .sdata2 byte reads (see this
 * file's own landing notes) - left as anonymous pooled constants, same
 * convention as every other undedicated float literal in this project. */
extern f32 lbl_8029E760; /* -5.0f: ctx->0x38 must exceed this for the hover-rotation loop below to run at all */
extern f32 lbl_8029E764; /* -1.4f: fn_800BDC50's z arg */
extern f32 lbl_8029E768; /* -3.5f: per-slot lower depth gate */
extern f32 lbl_8029E72C; /*  0.5f: fn_800BDC50's y arg */
extern f32 lbl_8029E730; /*  1.0f */
extern f32 lbl_8029E734; /*  0.0f: fn_800BDC50's x arg, also the "already at zero distance" rsqrt skip constant */
extern f32 lbl_8029E73C; /*  3.5f: per-slot upper depth gate */
extern f32 lbl_8029E76C; /*  2.5f: fixed vertical offset combined with the focus actor's own +0x8 field */
extern f32 lbl_8029E770; /*  480.0f: ctx->0x3c reveal-progress gate for the sparkle-event loop */
extern f32 lbl_8029E774; /* -640.0f: per-slot growth lower gate for the sparkle-event loop */
extern f32 lbl_8029E778; /*  640.0f: per-slot growth upper gate */
extern f32 lbl_8029E77C; /*  85.0f */
extern f32 lbl_8029E780; /*  426.0f */
extern f32 lbl_8029E784; /*  80.0f */
extern f32 lbl_8029E788; /*  380.0f */

/*
 * 3-iteration Newton-Raphson refined reciprocal square root - the same
 * classic Gekko paired-single idiom as game/Vec3NormalizeH.c's
 * fn_80140E6C (y1 = y0 * 0.5*(3 - x*y0^2)), but chained 3 times instead
 * of once for extra precision. Hand-transcribed directly from disasm
 * (real `ps_rsqrte`/`ps_muls1` paired-single ops, m2c can't decode either
 * - see kero_ps_math_asm_blocks memory); `register f32` locals let
 * MWCC's own allocator pick the physical f-regs, matching this project's
 * established asm-block idiom.
 */
static f32 RsqrtNewtonRaphson3(register f32 x) {
    register f32 y0, y1, coef;
    register const f32 *pNRCoef = &kRsqrtNRCoeffs;

#ifdef __MWERKS__ // clang-format off
    ASM {
        ps_rsqrte y0, x
        psq_l     coef, 0(pNRCoef), 0, 0
        fmuls     y1, y0, y0
        ps_muls1  y0, y0, coef
        fnmsubs   y1, y1, x, coef
        fmuls     y0, y1, y0
        fmuls     y1, y0, y0
        ps_muls1  y0, y0, coef
        fnmsubs   y1, y1, x, coef
        fmuls     y0, y1, y0
        fmuls     y1, y0, y0
        ps_muls1  y0, y0, coef
        fnmsubs   y1, y1, x, coef
        fmuls     y1, y1, y0
    }
#endif // clang-format on
    return y1;
}

/**
 * @note Address: 0x8008BA30
 * @note Size: 0x4CC
 *
 * The Bottle Cap gallery screen's (game state 15, see game/BottleCapState.c)
 * top-level per-frame update+draw routine - called from
 * MaybeUpdateBottleCapState (game/BottleCapState_2.c) whenever frame
 * updates aren't suspended. Ground-truth disasm confirmed
 * (build/GKREB2/asm/auto_01_8008AF9C_text.s):
 *
 *  1. Resets text-window/render state, then calls MaybeDrawBottleCapGalleryPanel (game/
 *     MaybeDrawBottleCapGalleryPanel.c) to draw the screen's background/chrome (backdrop,
 *     selection highlight, name/tagline label, optional detail panel).
 *  2. If `ctx->0x1E` (a byte-range value) is nonzero, flashes the whole
 *     screen with a translucent olive tint (`0x28780A00 | (u8)ctx->0x1E`)
 *     - a transition/reveal flash.
 *  3. If `ctx->0x38 > -5.0f`, loops all 50 grid slots (`ctx+0x50`, stride
 *     0xA0): for every slot whose own +0x8 field lands within
 *     (-3.5, 3.5) of the camera's own dolly position, computes a 2D
 *     offset between the focus actor (`g_actorManager->0xC`) and the
 *     slot, normalizes it with a 3x-refined reciprocal-sqrt (see
 *     `RsqrtNewtonRaphson3` above), builds a small orientation matrix
 *     from it (`Mtx44Identity`/fn_801402A8/fn_80140174/`Mtx44ToMtx33`),
 *     and applies it to both the slot's own actor (if spawned, `slot->0`)
 *     and a fixed "spotlight" actor (`lbl_80262AD8[0x13]`) via
 *     fn_80129A10 - reads as "tilt the hovered/nearby icons and a
 *     spotlight to face the camera". Real semantic meaning of
 *     fn_801402A8/fn_80140174/fn_80129A10 themselves is NOT independently
 *     confirmed; only their call shape here is.
 *  4. Restores render state, then if `ctx->0x20` (a byte-range value) is
 *     nonzero, draws a cursor/selection-pulse highlight (3 quads tinted
 *     `0xFFFFFF | (u8)ctx->0x20` as alpha) around the message-channel-
 *     bound icon at render-slot indices 5/6/7.
 *  5. If `0 <= ctx->0x3c < 480.0f` and `ctx->0x20 != 0`, loops the 50
 *     grid slots again and, for every slot whose own +0xC "growth"
 *     field lands within (-640, 640), fires 2 `MaybeForwardSimpleEvent1`
 *     "reveal sparkle" events at screen-space positions derived from
 *     that growth value plus fixed offsets - matches a 640x480 render
 *     target.
 *  6. Runs 2 independent one-shot widget-flush hooks
 *     (`fn_8013FD1C`/`fn_8013F0F0`) gated by their own flag bytes
 *     (`lbl_80262520`/`lbl_802624E0`), then finishes the frame.
 *
 * NonMatching (74.4% fuzzy, ninja build/GKREB2/report.json 2026-09-05):
 * control flow, field offsets and call arguments cross-checked directly
 * against ground-truth disasm (not just m2c's guess, which can't decode
 * the paired-single rsqrt at all). Remaining gap is register-allocation/
 * stack-frame-shape residual (retail uses a dynamic-stack-alignment
 * prologue for its larger frame; our smaller frame doesn't need one) plus
 * a swapped f1/f2 register pair through the whole rsqrt refinement -
 * logic-identical, not chased further. Real struct/field names for the
 * gallery's own `ctx` context and its 0xA0-byte grid slot record are
 * still largely unconfirmed beyond the offsets named above.
 */
void MaybeUpdateBottleCapGallery(s32 a) {
    void *ctx = (void *) a;
    TexturedRect *base = lbl_8016DA20; /* kept live the whole function - real disasm holds this in one register (r31) from entry to return, same convention as game/MaybeDrawBottleCapGalleryPanel.c */
    s32 i;

    MaybeResetTextWindows();
    MaybeSetTextRenderState();
    MaybeDrawBottleCapGalleryPanel(ctx);

    if ((s16) M2C_FIELD(ctx, s16 *, 0x1E) != 0) {
        u32 flashColor = 0x28780A00U | (u8) M2C_FIELD(ctx, s16 *, 0x1E);

        MaybeSetTexturedBlendState();
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4U);
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5U);
        MaybeSetTevPresetA(1);
        DrawColoredQuad(&base[1], 1, flashColor);
    }

    MaybeRestoreRenderState();
    fn_800ACD78((s32) g_actorManager);
    SetRenderOption(RENDER_OPTION_0x8B, M2C_FIELD(g_actorManager, u32 *, 0x8));

    if (M2C_FIELD(ctx, f32 *, 0x38) > lbl_8029E760) {
        void *focusActor = M2C_FIELD(g_actorManager, void **, 0xC);
        Mtx44 identA; /* built once, never mutated - passed as every fn_80129A10 call's constant 4th arg below */

        fn_800BDC50(focusActor, lbl_8029E734, lbl_8029E72C, lbl_8029E764);
        fn_8012D0D8(focusActor);
        MaybeClearStreamBuffer(M2C_FIELD(g_actorManager, void **, 0x5C));
        Mtx44Identity(identA);

        for (i = 0; i < 0x32; i++) {
            void *slot = (u8 *) ctx + 0x50 + i * 0xA0;
            f32 slotZ = M2C_FIELD(slot, f32 *, 0x8);

            if ((slotZ > lbl_8029E768) && (slotZ < lbl_8029E73C)) {
                Mtx44 identB;
                Mtx44 rowMtx;
                f32 axisVec[3];
                f32 dx = M2C_FIELD(focusActor, f32 *, 0x0) - slotZ;
                f32 dy = M2C_FIELD(focusActor, f32 *, 0x8) - lbl_8029E76C;
                f32 distSq = (dx * dx) + (dy * dy);
                void *targetActor;

                Mtx44Identity(identB);

                if (distSq != lbl_8029E734) {
                    f32 rsqrt = RsqrtNewtonRaphson3(distSq);
                    dx *= rsqrt;
                    dy *= rsqrt;
                }

                /* Embed the normalized 2D (dx,dy) offset directly as the
                 * X/Z basis rows of a rotation matrix - no trig needed. */
                M2C_FIELD(identB, f32 *, 0x00) = -dy; /* row0.x */
                M2C_FIELD(identB, f32 *, 0x08) = dx;  /* row0.z */
                M2C_FIELD(identB, f32 *, 0x20) = -dx; /* row2.x */
                M2C_FIELD(identB, f32 *, 0x28) = -dy; /* row2.z */

                axisVec[0] = M2C_FIELD(slot, f32 *, 0x10);
                axisVec[1] = M2C_FIELD(slot, f32 *, 0x10);
                axisVec[2] = lbl_8029E730;

                fn_801402A8(rowMtx, (u8 *) slot + 0x60, identB);
                fn_801402A8(identB, rowMtx, (u8 *) slot + 0x20);
                fn_80140174(identB, axisVec);

                targetActor = M2C_FIELD(slot, void **, 0x0);
                if (targetActor != NULL) {
                    M2C_FIELD(targetActor, f32 *, 0x38) = slotZ;
                    M2C_FIELD(targetActor, f32 *, 0x40) = lbl_8029E76C;
                    M2C_FIELD(targetActor, f32 *, 0x3C) = M2C_FIELD(ctx, f32 *, 0x38);
                    Mtx44ToMtx33(identB, (u8 *) targetActor + 0x44);
                    fn_80129A10((s32) focusActor, targetActor,
                                (s32) M2C_FIELD(g_actorManager, s32 *, 0x4C), (s32) identA);
                }

                {
                    void *spotlightActor = M2C_FIELD(lbl_80262AD8, void **, 0x4C);

                    M2C_FIELD(spotlightActor, f32 *, 0x38) = slotZ;
                    M2C_FIELD(spotlightActor, f32 *, 0x40) = lbl_8029E76C;
                    M2C_FIELD(spotlightActor, f32 *, 0x3C) = M2C_FIELD(ctx, f32 *, 0x38);
                    Mtx44ToMtx33(identB, (u8 *) spotlightActor + 0x44);
                    fn_80129A10((s32) M2C_FIELD(g_actorManager, s32 *, 0xC), spotlightActor,
                                (s32) M2C_FIELD(g_actorManager, s32 *, 0x4C), (s32) identA);
                }
            }
        }

        fn_8012DD0C(M2C_FIELD(g_actorManager, void **, 0xC), M2C_FIELD(g_actorManager, u32 **, 0x5C));
    }

    MaybeSetTextRenderState();

    if ((s16) M2C_FIELD(ctx, s16 *, 0x20) != 0) {
        u32 cursorColor = 0xFFFFFF00U | (u8) M2C_FIELD(ctx, s16 *, 0x20);
        void *countHolder;
        u16 count;
        void *item;

        countHolder = (void *) lbl_80262AD8[5];
        count = M2C_FIELD(countHolder, u16 *, 0x14);
        item = (u8 *) M2C_FIELD(g_actorManager, u8 **, 0x4C) + count * 8;
        Thunk_800A52D8();
        BindTextTexture((s32) M2C_FIELD(M2C_FIELD(item, void **, 8), u16 *, 0x2E));
        MaybeSetTevPresetA(1);
        DrawColoredQuadOffset(&base[0x67], 1, cursorColor, 0x1E0, 0x120);

        countHolder = (void *) lbl_80262AD8[6];
        count = M2C_FIELD(countHolder, u16 *, 0x14);
        item = (u8 *) M2C_FIELD(g_actorManager, u8 **, 0x4C) + count * 8;
        Thunk_800A52D8();
        BindTextTexture((s32) M2C_FIELD(M2C_FIELD(item, void **, 8), u16 *, 0x2E));
        MaybeSetTevPresetA(1);
        DrawColoredQuadOffset(&base[0x68], 1, cursorColor, 0x20, 0x20);
        DrawColoredQuadOffset(&base[0x69], 1, cursorColor, 0x220, 0x20);
    }

    if ((M2C_FIELD(ctx, f32 *, 0x3C) < lbl_8029E770) &&
        ((s16) M2C_FIELD(ctx, s16 *, 0x20) != 0) &&
        !(M2C_FIELD(ctx, f32 *, 0x3C) > lbl_8029E770)) {
        SetFontAtlas(0);

        for (i = 0; i < 0x32; i++) {
            void *slot = (u8 *) ctx + 0x50 + i * 0xA0;
            f32 growth = M2C_FIELD(slot, f32 *, 0xC);

            if ((growth > lbl_8029E774) && (growth < lbl_8029E778)) {
                void *entry = (u8 *) lbl_8029BD70 + i * 0xC;
                s32 x = (s32) (lbl_8029E780 + M2C_FIELD(ctx, f32 *, 0x3C) - lbl_8029E784);

                MaybeForwardSimpleEvent1((s32) (lbl_8029E77C + growth), x, 0x12, 0x15, 2,
                                          M2C_FIELD(entry, void **, 0), (u32) -1);

                x = (s32) (lbl_8029E788 + M2C_FIELD(ctx, f32 *, 0x3C));
                MaybeForwardSimpleEvent1((s32) (lbl_8029E77C + growth), x, 0x12, 0x15, 2,
                                          M2C_FIELD(entry, void **, 8), (u32) -1);
            }
        }
    }

    if (lbl_80262520 != 0) {
        fn_8013FD1C(&lbl_80262520);
    }
    if (lbl_802624E0 != 0) {
        fn_8013F0F0();
    }

    MaybeRestoreRenderState();
    MaybeFinishFrameCopy();
}
