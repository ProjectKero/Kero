#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/Scene.h"
#include "m2c_macros.h"
#include "game/UpdateBottleCapGallery.h"
#include "game/RenderPipelineState.h"
#include "game/DrawQuad.h"
#include "game/SetTevPresetA.h"
#include "game/Mtx44Identity.h"
#include "game/Mtx44ToMtx33.h"
#include "game/MtxRowConcat.h"
#include "game/DrawChampionSceneFrame.h"
#include "game/SetVec3.h"
#include "game/DrawModelNodes.h"
#include "game/ScreenFadeOverlay.h"
#include "game/FadeState.h"
#include "game/DrawMultilineText.h"
#include "game/DrawBottleCapGalleryPanel.h"
#include "game/LanguageStringTables.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif


/* The Bottle Cap gallery screen's own private 0x7C0-byte TexturedRect
 * layout table - see game/DrawBottleCapGalleryPanel.c's own comment (confirmed size,
 * confirmed private to these 2 files). */
extern TexturedRect lbl_8016DA20[0x7C];

/* Pointer to the currently-selected-language Bottle Cap gallery table -
 * see game/DrawBottleCapGalleryPanel.c's own comment for the full identification. */



/* game/DrawBottleCapGalleryPanel.c, the gallery's background/chrome draw pass */

#include "game/fn_80140174.h"
#include "game/DolphinRuntimeState.h"
#include "game/SceneCamera.h"
#include "game/DrawOffsetQuad.h"
#include "game/Message.h"
void ClearStreamBuffer(void *buffer); /* game/ClearStreamBuffer.c */
void fn_8012DD0C(void *arg0, u32 *arg1); /* game/fn_8012DD0C.c */


/* Real values confirmed via direct retail .sdata2 byte reads (see this
 * file's own landing notes) - left as anonymous pooled constants, same
 * convention as every other undedicated float literal in this project. */
extern const f32 lbl_8029E760; /* -5.0f: ctx->0x38 must exceed this for the hover-rotation loop below to run at all */
extern f32 kBottleCapActorNegZ; /* -1.4f: SetVec3's z arg */
extern const f32 lbl_8029E768; /* -3.5f: per-slot lower depth gate */
extern f32 kBottleCapActorHalf; /*  0.5f: SetVec3's y arg */
extern f32 kBottleCapActorOne; /*  1.0f */
extern f32 kBottleCapActorZero; /*  0.0f: SetVec3's x arg, also the "already at zero distance" rsqrt skip constant */
extern const f32 lbl_8029E73C; /*  3.5f: per-slot upper depth gate */
extern const f32 lbl_8029E76C; /*  2.5f: fixed vertical offset combined with the focus actor's own +0x8 field */
extern const f32 lbl_8029E770; /*  480.0f: ctx->0x3c reveal-progress gate for the sparkle-event loop */
extern const f32 lbl_8029E774; /* -640.0f: per-slot growth lower gate for the sparkle-event loop */
extern const f32 lbl_8029E778; /*  640.0f: per-slot growth upper gate */
extern const f32 lbl_8029E77C; /*  85.0f */
extern const f32 lbl_8029E780; /*  426.0f */
extern const f32 lbl_8029E784; /*  80.0f */
extern const f32 lbl_8029E788; /*  380.0f */

/*
 * 3-iteration Newton-Raphson refined reciprocal square root - the same
 * classic Gekko paired-single idiom as game/Vec3NormalizeH.c's
 * NormalizeVec3 (y1 = y0 * 0.5*(3 - x*y0^2)), but chained 3 times instead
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
 * @note Match: 77.61% (fuzzy)
 *
 * The Bottle Cap gallery screen's (game state 15, see game/BottleCapState.c)
 * top-level per-frame update+draw routine - called from
 * UpdateBottleCapState (game/BottleCapState_2.c) whenever frame
 * updates aren't suspended. Ground-truth disasm confirmed
 * (build/GKREB2/asm/auto_01_8008AF9C_text.s):
 *
 *  1. Resets text-window/render state, then calls DrawBottleCapGalleryPanel (game/
 *     DrawBottleCapGalleryPanel.c) to draw the screen's background/chrome (backdrop,
 *     selection highlight, name/tagline label, optional detail panel).
 *  2. If `ctx->0x1E` (a byte-range value) is nonzero, flashes the whole
 *     screen with a translucent olive tint (`0x28780A00 | (u8)ctx->0x1E`)
 *     - a transition/reveal flash.
 *  3. If `ctx->0x38 > -5.0f`, loops all 50 grid slots (`ctx+0x50`, stride
 *     0xA0): for every slot whose own +0x8 field lands within
 *     (-3.5, 3.5) of the camera's own dolly position, computes a 2D
 *     offset between the focus actor (`g_scene->0xC`) and the
 *     slot, normalizes it with a 3x-refined reciprocal-sqrt (see
 *     `RsqrtNewtonRaphson3` above), builds a small orientation matrix
 *     from it (`Mtx44Identity`/ConcatMtx44/fn_80140174/`Mtx44ToMtx33`),
 *     and applies it to both the slot's own actor (if spawned, `slot->0`)
 *     and a fixed "spotlight" actor (`g_renderSlotHandleTable[0x13]`) via
 *     DrawShapeNode - reads as "tilt the hovered/nearby icons and a
 *     spotlight to face the camera". Real semantic meaning of
 *     ConcatMtx44/fn_80140174/DrawShapeNode themselves is NOT independently
 *     confirmed; only their call shape here is.
 *  4. Restores render state, then if `ctx->0x20` (a byte-range value) is
 *     nonzero, draws a cursor/selection-pulse highlight (3 quads tinted
 *     `0xFFFFFF | (u8)ctx->0x20` as alpha) around the message-channel-
 *     bound icon at render-slot indices 5/6/7.
 *  5. If `0 <= ctx->0x3c < 480.0f` and `ctx->0x20 != 0`, loops the 50
 *     grid slots again and, for every slot whose own +0xC "growth"
 *     field lands within (-640, 640), fires 2 `DrawMultilineText`
 *     "reveal sparkle" events at screen-space positions derived from
 *     that growth value plus fixed offsets - matches a 640x480 render
 *     target.
 *  6. Runs 2 independent one-shot widget-flush hooks
 *     (`DrawScreenFadeOverlay`/`DrawFadeState`) gated by their own flag bytes
 *     (`g_screenFadeOverlay`/`g_fadeState`), then finishes the frame.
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
void UpdateBottleCapGallery(void *a) {
    void *ctx = a;
    TexturedRect *base = lbl_8016DA20; /* kept live the whole function - real disasm holds this in one register (r31) from entry to return, same convention as game/DrawBottleCapGalleryPanel.c */
    s32 i;

    ResetRenderState();
    SetTextRenderState();
    DrawBottleCapGalleryPanel(ctx);

    if ((s16) M2C_FIELD(ctx, s16 *, 0x1E) != 0) {
        u32 flashColor = 0x28780A00U | (u8) M2C_FIELD(ctx, s16 *, 0x1E);

        SetTexturedBlendState();
        SetRenderOption(RENDER_OPTION_BLEND_SRC_FACTOR, 4U);
        SetRenderOption(RENDER_OPTION_BLEND_DST_FACTOR, 5U);
        SetTevPresetA(1);
        DrawColoredQuad(&base[1], 1, flashColor);
    }

    RestoreRenderState();
    DrawChampionSceneFrame(g_scene);
    SetRenderOption(RENDER_OPTION_0x8B, g_scene->field0x08);

    if (M2C_FIELD(ctx, f32 *, 0x38) > lbl_8029E760) {
        SceneView *view = g_scene->activeView;
        Mtx44 identA; /* built once, never mutated - passed as every DrawShapeNode call's constant 4th arg below */

        SetVec3(&view->camera.eye.x, kBottleCapActorZero, kBottleCapActorHalf, kBottleCapActorNegZ);
        UpdateSceneViewPlanes(view);
        ClearStreamBuffer(g_scene->streamBuffer);
        Mtx44Identity(identA);

        for (i = 0; i < 0x32; i++) {
            void *slot = (u8 *) ctx + 0x50 + i * 0xA0;
            f32 slotZ = M2C_FIELD(slot, f32 *, 0x8);

            if ((slotZ > lbl_8029E768) && (slotZ < lbl_8029E73C)) {
                Mtx44 identB;
                Mtx44 rowMtx;
                f32 axisVec[3];
                f32 dx = view->camera.eye.x - slotZ;
                f32 dy = view->camera.eye.z - lbl_8029E76C;
                f32 distSq = (dx * dx) + (dy * dy);
                void *targetActor;

                Mtx44Identity(identB);

                if (distSq != kBottleCapActorZero) {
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
                axisVec[2] = kBottleCapActorOne;

                ConcatMtx44(rowMtx, (u8 *) slot + 0x60, identB);
                ConcatMtx44(identB, rowMtx, (u8 *) slot + 0x20);
                fn_80140174(identB, axisVec);

                targetActor = M2C_FIELD(slot, void **, 0x0);
                if (targetActor != NULL) {
                    M2C_FIELD(targetActor, f32 *, 0x38) = slotZ;
                    M2C_FIELD(targetActor, f32 *, 0x40) = lbl_8029E76C;
                    M2C_FIELD(targetActor, f32 *, 0x3C) = M2C_FIELD(ctx, f32 *, 0x38);
                    Mtx44ToMtx33(identB, (u8 *) targetActor + 0x44);
                    DrawShapeNode(view, targetActor, g_scene->shapeTable, identA);
                }

                {
                    void *spotlightActor = M2C_FIELD(g_renderSlotHandleTable, void **, 0x4C);

                    M2C_FIELD(spotlightActor, f32 *, 0x38) = slotZ;
                    M2C_FIELD(spotlightActor, f32 *, 0x40) = lbl_8029E76C;
                    M2C_FIELD(spotlightActor, f32 *, 0x3C) = M2C_FIELD(ctx, f32 *, 0x38);
                    Mtx44ToMtx33(identB, (u8 *) spotlightActor + 0x44);
                    DrawShapeNode(g_scene->activeView, spotlightActor, g_scene->shapeTable, identA);
                }
            }
        }

        fn_8012DD0C(g_scene->activeView, (u32 *) g_scene->streamBuffer);
    }

    SetTextRenderState();

    if ((s16) M2C_FIELD(ctx, s16 *, 0x20) != 0) {
        u32 cursorColor = 0xFFFFFF00U | (u8) M2C_FIELD(ctx, s16 *, 0x20);
        void *countHolder;
        u16 count;
        void *item;

        countHolder = (void *) g_renderSlotHandleTable[5];
        count = M2C_FIELD(countHolder, u16 *, 0x14);
        item = (u8 *) g_scene->shapeTable + count * 8;
        EnableBlendingB();
        BindTextTexture(M2C_FIELD(item, ShapeRecord **, 8)->firstPrimitive.textureId);
        SetTevPresetA(1);
        DrawColoredQuadOffset(&base[0x67], 1, cursorColor, 0x1E0, 0x120);

        countHolder = (void *) g_renderSlotHandleTable[6];
        count = M2C_FIELD(countHolder, u16 *, 0x14);
        item = (u8 *) g_scene->shapeTable + count * 8;
        EnableBlendingB();
        BindTextTexture(M2C_FIELD(item, ShapeRecord **, 8)->firstPrimitive.textureId);
        SetTevPresetA(1);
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
                BottleCapEntry *entry = &g_activeBottleCapTable[i];
                s32 x = (s32) (lbl_8029E780 + M2C_FIELD(ctx, f32 *, 0x3C) - lbl_8029E784);

                DrawMultilineText((s32) (lbl_8029E77C + growth), x, 0x12, 0x15, 2,
                                          entry->name, (u32) -1);

                x = (s32) (lbl_8029E788 + M2C_FIELD(ctx, f32 *, 0x3C));
                DrawMultilineText((s32) (lbl_8029E77C + growth), x, 0x12, 0x15, 2,
                                          entry->desc, (u32) -1);
            }
        }
    }

    if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
        DrawScreenFadeOverlay(&g_screenFadeOverlay);
    }
    if (g_fadeState.phase != 0) {
        DrawFadeState(&g_fadeState);
    }

    RestoreRenderState();
    FinishFrameCopy();
}
