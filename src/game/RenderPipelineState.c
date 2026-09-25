#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <dolphin/vi.h>
#include <dolphin/gx.h>
#include <dolphin/gx.h>
#include <dolphin/gx.h>
#include <dolphin/gx.h>
#include <string.h>
#include "game/game.h"
#include "game/MaybeSetSlotOption.h"
#include "game/RenderPipelineState.h"
#include "game/MessageChannelParams.h"
#include "game/SetChannelMtx.h"
#include "game/AlignedMtx44.h"

/* RenderState/BoxDims struct definitions moved to
 * include/game/RenderPipelineState.h (they're referenced by name from several
 * other files - game/DrawEngineFlush.c, game/RenderEngine.c,
 * game/LanguageSelectMenuDraw.c, etc. - so belong in the shared header,
 * not a local typedef here). */

/* g_renderState IS lbl_8029A810 - confirmed via ground-truth disasm
 * (build/GKREB2/asm/game/RenderPipelineState.s: SetRenderOption loads its
 * base pointer via `lis r5, lbl_8029A810@ha` / `addi r31, r5,
 * lbl_8029A810@l`), the SAME 0x1420-byte shared render/message-channel
 * state blob that SetChannelParams (game/MessageChannelParams.c),
 * RenderEngine_init (game/RenderEngine.c), and MaybeDrawLanguageSelectMenu
 * (game/LanguageSelectMenuDraw.c) all reach into via raw offsets from their
 * own `extern u8 lbl_8029A810[0x1420]`. This RenderState struct only models
 * the low ~0x1164 bytes of that same blob (fields further out, like the
 * per-channel param records at +0x4D8 and the dirty mask at +0x6B0, are
 * accessed by those other files instead) - was previously a private static
 * that happened to compile and run but referenced the WRONG object; fixed
 * to alias the real global instead of duplicating it. */
extern u8 lbl_8029A810[0x1420];
#define g_renderState (*(RenderState *) lbl_8029A810)
extern f32 lbl_8029FDF4; /* was wrongly modeled as a private `static` local (silently 0.0f) - same class of bug as lbl_8029FDC0/lbl_8029FDF0 above */
/* C_MTXOrtho's near/far-clip values (0.0f/10000.0f, confirmed via the
 * retail DOL's own .sdata2 constant pool) - was previously modeled as
 * private `static f32` locals (silently defaulting to 0.0f/0.0f, wrong
 * for the far value and only "working" for near by accident), when
 * retail actually references the same real shared 0.0f constant
 * (lbl_8029FDC0, already used this way by DrawEngineFlush.c/
 * DrawItemListSetup.c/RenderEngine.c) and a lbl_8029FDF0 far-clip
 * constant. Fixing this, combined with `__attribute__((aligned(16)))` on
 * SetTextRenderState's own `Mtx44 box` local (matches retail's real
 * dynamic stack-realignment prologue, same fix as fn_8013148C's/
 * OpForwardAxisAngleToActorManagerRotation's `Mtx44`/`color[16]`
 * locals elsewhere in this project), closed SetTextRenderState from
 * 53 raw diffs to TRUE 100%. */
extern f32 lbl_8029FDC0;
extern f32 lbl_8029FDF0;
static u8 lbl_8029C881;
/* one-shot "screen un-black is pending" flag - real setter is
 * RenderEngine_init (src/game/RenderEngine.c), which sets it to 1 at boot
 * alongside g_videoInitialized (a separate, permanent init-done guard byte).
 * Consumed (read-and-cleared) below. Can't be `static` since the real
 * setter lives in a different TU. */
extern u8 g_pendingUnblack; /* sign never observable: only ever set to 1 (RenderEngine_init), cleared to 0, and compared != 0 - u8/s8 are codegen-identical here, u8 kept */
extern Mtx44 lbl_8025EC40;

/* real body at 0x80132290 - see game/SetChannelMtx.c: `colorPtr` is
 * actually a full Mtx44, not a color. Declared in game/SetChannelMtx.h. */

/**
 * @note Address: 0x8013375C
 * @note Size: 0x6B8
 * @note Match: 48.71% (fuzzy)
 *
 * Retail's real source IS a plain `switch (arg0)` over every value in the
 * RenderOptionCode enum below (found 2026-09-05: the full set of case
 * values this function actually distinguishes is EXACTLY the enum, no
 * more no less) - MWCC -O4 lowers this specific sparse switch to a full
 * cmpwi/beq/bge binary-search branch chain, not a jump table, confirmed
 * instruction-by-instruction against ground-truth disasm
 * (build/GKREB2/asm/game/RenderPipelineState.s / the real retail DOL). An
 * earlier draft of this function hand-wrote that exact branch chain as
 * nested if/else (claiming a real switch caused MWCC to jump-table
 * instead) - that claim was never actually re-tested after other bugs
 * were fixed and turned out to be backwards: writing this as a genuine
 * switch is what makes MWCC place case bodies out-of-line after the
 * comparison run, matching retail's real STRUCTURE (comparisons bunched
 * up front, every case body deferred to later in the function) - the
 * nested-if/else version placed the `==` branch's body INLINE right after
 * its own compare instead, a structurally different (and wrong) shape.
 *
 * KNOWN REMAINING GAP, not yet closed: MWCC's specific choice of binary-
 * search PIVOT VALUES for this switch (which case value it tests first,
 * second, etc.) does not yet match retail's real pivot sequence (retail's
 * root test is `arg0==0x3C`; this file's compile currently roots on
 * `arg0==0x30`) even though the exact SET of 43 case values is confirmed
 * identical (cross-checked against a from-scratch enumeration of the real
 * RenderOptionCode enum, twice). Empirically isolated via 2 standalone
 * test switches (same 43 case values, compiled with the same real
 * mwcceppc flags, outside this file): an isolated switch with uniform
 * dummy bodies (`g = N;` per case) picks yet a THIRD different root pivot
 * (0x88) regardless of whether the switch expression is typed as plain
 * `s32` or the real `RenderOptionCode` enum - proving MWCC's pivot choice
 * for a sparse switch is sensitive to the actual CASE BODIES' relative
 * compiled size/weight, not purely to the sorted case-value list. Closing
 * this fully would require this function's per-case C bodies to already
 * individually compile to the exact same size retail's real bodies did -
 * a chicken-and-egg problem, since case body correctness was verified
 * field-by-field against ground truth (dirty-bit values, struct offsets)
 * but each case's own remaining register-allocation residuals still
 * shift its compiled size slightly. Left as an open lead for whoever next
 * pushes on this function - each case's own OWN diff should be inspected
 * individually now that the overall dispatch shape is finally correct.
 *
 * THREE REAL STRUCTURAL BUGS fixed here (found 2026-09-05 by comparing
 * against real ground-truth disasm word-for-word - this function was
 * previously at ~47% fuzzy match, by far the worst in the file):
 *
 * 1. `depthBiasFloat` (RENDER_OPTION_DEPTH_BIAS's (f32)(u8)arg1 term) was
 *    computed UNCONDITIONALLY at function entry - real disasm has NO
 *    float instructions anywhere near the prologue; the u8->f32 magic-
 *    double conversion only appears once, inline, inside the
 *    RENDER_OPTION_DEPTH_BIAS case itself (0x80133c68 in retail). The
 *    unconditional top-of-function computation fabricated an entire extra
 *    lfd/lis/stw sequence before the very first branch, corrupting every
 *    single instruction address/scheduling decision for the rest of the
 *    function - the single largest contributor to this function's low
 *    match. An earlier comment claimed this was permuter-confirmed to
 *    help scheduling; that claim was never re-checked against real disasm
 *    and was simply wrong.
 *
 * 2. RENDER_OPTION_FOG_START_Z/FOG_END_Z/FOG_NEAR_Z/FOG_FAR_Z's arg1 is
 *    NOT a plain integer that needs numeric int->float conversion - the
 *    caller already packs the float's raw bits into arg1 (confirmed both
 *    by retail's disasm, which does a plain `lfs` load directly from
 *    arg1's stack copy with no conversion instructions at all, AND by
 *    game/SetupActorFogCurveParams.c's own real call sites,
 *    `SetRenderOption(RENDER_OPTION_FOG_NEAR_Z, M2C_FIELD(actor, u32*,
 *    0x168))` - reading a u32 through a pointer, not converting a float).
 *    `(f32) sp8` (numeric conversion) was wrong; the fix is a bit
 *    reinterpretation of sp8's own stack slot, `*(f32*)&sp8` - which also
 *    requires `sp8` to have a real, address-taken stack slot (matching
 *    retail's own `stw r4,8(r1)` then `lfs ...,8(r1)` shape) rather than
 *    living only in a register.
 *
 * 3. The whole dispatch was hand-written as nested if/else instead of the
 *    real `switch` - see this comment's own opening paragraph. */
s32 SetRenderOption(RenderOptionCode code, u32 value) {
    /* base materializes lbl_8029A810's address exactly once, matching
     * retail's own codegen (ground-truth disasm loads it into r31 at
     * function entry via `lis/addi ... lbl_8029A810@ha/@l` and keeps it
     * live across every branch) - re-deriving `&g_renderState` at each
     * access site instead caused MWCC to re-emit the lis/addi pair
     * redundantly at every case block. */
    u8 *base = (u8 *) &g_renderState;
    /* sp8 is arg1's mutable working copy - only RENDER_OPTION_CULL_MODE
     * (which swaps it) and RENDER_OPTION_SCISSOR_OFFSET's high-16-bits store (see
     * that case's own comment) ever read a different value from arg1
     * itself; every other case's compare/store uses whichever of the two
     * retail's own real disasm reads at that exact point (this matters
     * for byte-match, not just readability). Also reinterpreted as
     * raw float bits (`*(f32*)&sp8`) by the 4 fog-Z cases - see this
     * function's own top comment, bug #2. */
    u32 sp8;
    s32 colorAlphaChanged; /* RENDER_OPTION_COLOR_ALPHA_UPDATE's old^new changed-bits mask */
    s32 tevColorIndex;     /* RENDER_OPTION_TEV_COLOR0..3's (arg0 - 0x104) */
    s32 tevKColorIndex;    /* RENDER_OPTION_TEV_KCOLOR0..3's (arg0 - 0x10B) */

    sp8 = value;

    switch (code) {
    case RENDER_OPTION_Z_COMPARE_ENABLE:
        if (((RenderState*)base)->zCompareEnable != (u8) value) {
            ((RenderState*)base)->zCompareEnable = (u8) value;
            ((RenderState*)base)->pendingRenderFlags |= RENDER_DIRTY_Z_MODE;
        }
        break;
    case RENDER_OPTION_Z_UPDATE_ENABLE:
        if (((RenderState*)base)->zUpdateEnable != (u8) value) {
            ((RenderState*)base)->zUpdateEnable = (u8) value;
            ((RenderState*)base)->pendingRenderFlags |= RENDER_DIRTY_Z_MODE;
        }
        break;
    case RENDER_OPTION_ALPHA_COMPARE_ENABLE:
        if (((RenderState*)base)->alphaCompareEnable != (u8) value) {
            ((RenderState*)base)->alphaCompareEnable = (u8) value;
            ((RenderState*)base)->pendingRenderFlags |= RENDER_DIRTY_ALPHA_COMPARE;
        }
        break;
    case RENDER_OPTION_BLEND_SRC_FACTOR:
        if (((RenderState*)base)->blendSrcFactor != (u8) value) {
            ((RenderState*)base)->blendSrcFactor = (u8) value;
            ((RenderState*)base)->pendingRenderFlags |= RENDER_DIRTY_BLEND_MODE;
        }
        break;
    case RENDER_OPTION_BLEND_DST_FACTOR:
        if (((RenderState*)base)->blendDstFactor != (u8) value) {
            ((RenderState*)base)->blendDstFactor = (u8) value;
            ((RenderState*)base)->pendingRenderFlags |= RENDER_DIRTY_BLEND_MODE;
        }
        break;
    case RENDER_OPTION_0x15:
        /* real, empty RenderOptionCode - no-op */
        break;
    case RENDER_OPTION_CULL_MODE:
        /* byte read via cast: the field itself is a real s32 (MaybeResetTextWindows
         * reads/clears the full word at +0x1164 - see RenderPipelineState.h's own
         * comment), only this check looks at the low byte. A flipped winding
         * swaps which GXCullMode literal means front vs back. */
        if (*(u8*)&((RenderState*)base)->windingFlipped == 1) {
            switch ((s32) value) {
            case GX_CULL_FRONT:
                sp8 = GX_CULL_BACK;
                break;
            case GX_CULL_BACK:
                sp8 = GX_CULL_FRONT;
                break;
            }
        }
        if (((RenderState*)base)->cullModeValue != (u8) sp8) {
            ((RenderState*)base)->cullModeValue = (u8) sp8;
            ((RenderState*)base)->pendingRenderFlags |= RENDER_DIRTY_CULL_MODE;
        }
        break;
    case RENDER_OPTION_Z_COMPARE_FUNC:
        if (((RenderState*)base)->zCompareFunc != (u8) value) {
            ((RenderState*)base)->zCompareFunc = (u8) value;
            ((RenderState*)base)->pendingRenderFlags |= RENDER_DIRTY_Z_MODE;
        }
        break;
    case RENDER_OPTION_ALPHA_COMPARE_REF0:
        if (((RenderState*)base)->alphaCompareRef0 != (u8) value) {
            ((RenderState*)base)->alphaCompareRef0 = (u8) value;
            ((RenderState*)base)->pendingRenderFlags |= RENDER_DIRTY_ALPHA_COMPARE;
        }
        break;
    case RENDER_OPTION_ALPHA_COMPARE_COMP0:
        if (((RenderState*)base)->alphaCompareComp0 != (u8) value) {
            ((RenderState*)base)->alphaCompareComp0 = (u8) value;
            ((RenderState*)base)->pendingRenderFlags |= RENDER_DIRTY_ALPHA_COMPARE;
        }
        break;
    case RENDER_OPTION_DITHER_ENABLE:
        if (((RenderState*)base)->ditherEnable != (u8) value) {
            GXSetDither((u8) value);
            ((RenderState*)base)->ditherEnable = (u8) sp8;
        }
        break;
    case RENDER_OPTION_BLEND_ENABLE:
        if (((RenderState*)base)->blendEnable != (u8) value) {
            ((RenderState*)base)->blendEnable = (u8) value;
            ((RenderState*)base)->pendingRenderFlags |= RENDER_DIRTY_BLEND_MODE;
        }
        break;
    case RENDER_OPTION_FOG_ENABLE_ALIAS:
        if (((RenderState*)base)->fogEnable != (u8) sp8) {
            ((RenderState*)base)->fogEnable = (u8) sp8;
            ((RenderState*)base)->pendingRenderFlags |= RENDER_DIRTY_FOG;
        }
        break;
    case RENDER_OPTION_0x1D:
        ((RenderState*)base)->unk6B7 = (s8) value;
        break;
    case RENDER_OPTION_FOG_COLOR:
        if (((RenderState*)base)->fogColor != value) {
            ((RenderState*)base)->fogColor = value;
            ((RenderState*)base)->pendingRenderFlags |= RENDER_DIRTY_FOG;
        }
        break;
    case RENDER_OPTION_FOG_TYPE:
        if (((RenderState*)base)->fogType != (u8) sp8) {
            ((RenderState*)base)->fogType = (u8) sp8;
            ((RenderState*)base)->pendingRenderFlags |= RENDER_DIRTY_FOG;
        }
        break;
    case RENDER_OPTION_FOG_START_Z: {
        f32 float0x24 = *(f32*)&sp8;
        if (((RenderState*)base)->fogStartZ != float0x24) {
            ((RenderState*)base)->fogStartZ = float0x24;
            ((RenderState*)base)->pendingRenderFlags |= RENDER_DIRTY_FOG;
        }
        break;
    }
    case RENDER_OPTION_FOG_END_Z: {
        f32 float0x25 = *(f32*)&sp8;
        if (((RenderState*)base)->fogEndZ != float0x25) {
            ((RenderState*)base)->fogEndZ = float0x25;
            ((RenderState*)base)->pendingRenderFlags |= RENDER_DIRTY_FOG;
        }
        break;
    }
    case RENDER_OPTION_DEPTH_BIAS:
        if (((RenderState*)base)->depthBiasRaw != (u8) value) {
            f32 depthBiasFloat = (f32) (u8) value;
            ((RenderState*)base)->depthBiasRaw = (u8) value;
            ((RenderState*)base)->dirtyChannelMask |= 4;
            *(f32*)(base + 0xE8) = ((RenderState*)base)->unk1C4 + depthBiasFloat;
        }
        break;
    case RENDER_OPTION_FOG_ENABLE:
        if (((RenderState*)base)->fogEnable != (u8) sp8) {
            ((RenderState*)base)->fogEnable = (u8) sp8;
            ((RenderState*)base)->pendingRenderFlags |= RENDER_DIRTY_FOG;
        }
        break;
    case RENDER_OPTION_TEV_COLOR0_ALIAS:
        if (((RenderState*)base)->tevColorCache[0] != value) {
            ((RenderState*)base)->tevColorCache[0] = value;
            ((RenderState*)base)->pendingRenderFlags |= RENDER_DIRTY_TEV_COLOR0;
        }
        break;
    case RENDER_OPTION_CLIP_MODE:
        if (((RenderState*)base)->clipModeValue != (u8) value) {
            ((RenderState*)base)->clipModeValue = (u8) value;
            ((RenderState*)base)->pendingRenderFlags |= RENDER_DIRTY_CLIP_MODE;
        }
        break;
    case RENDER_OPTION_LIGHTING_ENABLED:
        if (((RenderState*)base)->lightingEnabled != (u8) value) {
            ((RenderState*)base)->lightingEnabled = (u8) value;
            ((RenderState*)base)->lightMaskDirty = ((RenderState*)base)->lightRequestMask;
        }
        break;
    case RENDER_OPTION_0x8B:
        if (((RenderState*)base)->unk6AC != value) {
            ((RenderState*)base)->unk6AC = value;
        }
        break;
    case RENDER_OPTION_FOG_TYPE_ALIAS:
        if (((RenderState*)base)->fogType != (u8) sp8) {
            ((RenderState*)base)->fogType = (u8) sp8;
            ((RenderState*)base)->pendingRenderFlags |= RENDER_DIRTY_FOG;
        }
        break;
    case RENDER_OPTION_NOP:
        /* real, empty RenderOptionCode - no-op */
        break;
    case RENDER_OPTION_COLOR_ALPHA_UPDATE:
        if (((RenderState*)base)->colorAlphaUpdate != (u8) value) {
            colorAlphaChanged = ((RenderState*)base)->colorAlphaUpdate ^ (u8) value;
            if (colorAlphaChanged & 7) {
                GXSetColorUpdate((value & 7) != 0);
            }
            if (colorAlphaChanged & 8) {
                GXSetAlphaUpdate((sp8 >> 3) & 1);
            }
            ((RenderState*)base)->colorAlphaUpdate = (u8) sp8;
        }
        break;
    case RENDER_OPTION_BLEND_TYPE:
        if (((RenderState*)base)->blendType != (u8) value) {
            if ((u8) value == 2) {
                ((RenderState*)base)->blendType = 2;
                ((RenderState*)base)->blendLogicOp = (u8) (value >> 8);
            } else {
                ((RenderState*)base)->blendType = (u8) value;
            }
            ((RenderState*)base)->pendingRenderFlags |= RENDER_DIRTY_BLEND_MODE;
        }
        break;
    case RENDER_OPTION_ALPHA_COMPARE_OP:
        if (((RenderState*)base)->alphaCompareOp != (u8) value) {
            ((RenderState*)base)->alphaCompareOp = (u8) value;
            ((RenderState*)base)->pendingRenderFlags |= RENDER_DIRTY_ALPHA_COMPARE;
        }
        break;
    case RENDER_OPTION_ALPHA_COMPARE_REF1:
        if (((RenderState*)base)->alphaCompareRef1 != (u8) value) {
            ((RenderState*)base)->alphaCompareRef1 = (u8) value;
            ((RenderState*)base)->pendingRenderFlags |= RENDER_DIRTY_ALPHA_COMPARE;
        }
        break;
    case RENDER_OPTION_ALPHA_COMPARE_COMP1:
        if (((RenderState*)base)->alphaCompareComp1 != (u8) value) {
            ((RenderState*)base)->alphaCompareComp1 = (u8) value;
            ((RenderState*)base)->pendingRenderFlags |= RENDER_DIRTY_ALPHA_COMPARE;
        }
        break;
    case RENDER_OPTION_Z_COMP_LOC:
        if (((RenderState*)base)->zCompLoc != (u8) value) {
            ((RenderState*)base)->zCompLoc = (u8) value;
            ((RenderState*)base)->pendingRenderFlags |= RENDER_DIRTY_Z_COMP_LOC;
        }
        break;
    case RENDER_OPTION_TEV_COLOR0:
    case RENDER_OPTION_TEV_COLOR1:
    case RENDER_OPTION_TEV_COLOR2:
    case RENDER_OPTION_TEV_COLOR3:
        tevColorIndex = code - 0x104;
        if (((RenderState*)base)->tevColorCache[tevColorIndex] != value) {
            ((RenderState*)base)->tevColorCache[tevColorIndex] = value;
            ((RenderState*)base)->pendingRenderFlags |= (RENDER_DIRTY_TEV_COLOR0 << tevColorIndex);
        }
        break;
    case RENDER_OPTION_FOG_NEAR_Z: {
        f32 float0x108 = *(f32*)&sp8;
        if (((RenderState*)base)->fogNearZ != float0x108) {
            ((RenderState*)base)->fogNearZ = float0x108;
            ((RenderState*)base)->pendingRenderFlags |= RENDER_DIRTY_FOG;
        }
        break;
    }
    case RENDER_OPTION_FOG_FAR_Z: {
        f32 fogFarZ = *(f32*)&sp8;
        if (((RenderState*)base)->fogFarZ != fogFarZ) {
            ((RenderState*)base)->fogFarZ = fogFarZ;
            ((RenderState*)base)->pendingRenderFlags |= RENDER_DIRTY_FOG;
        }
        break;
    }
    case RENDER_OPTION_SCISSOR_OFFSET:
        if (((RenderState*)base)->scissorOffsetX != (s16) value || ((RenderState*)base)->scissorOffsetY != (s16) ((s32) value >> 0x10)) {
            ((RenderState*)base)->scissorOffsetX = (s16) value;
            ((RenderState*)base)->scissorOffsetY = (s16) ((s32) sp8 >> 0x10);
            ((RenderState*)base)->pendingRenderFlags |= RENDER_DIRTY_SCISSOR_OFFSET;
        }
        break;
    case RENDER_OPTION_TEV_KCOLOR0:
    case RENDER_OPTION_TEV_KCOLOR1:
    case RENDER_OPTION_TEV_KCOLOR2:
    case RENDER_OPTION_TEV_KCOLOR3:
        tevKColorIndex = code - 0x10B;
        if (((RenderState*)base)->tevKColorCache[tevKColorIndex] != value) {
            ((RenderState*)base)->tevKColorCache[tevKColorIndex] = value;
            ((RenderState*)base)->pendingRenderFlags |= (RENDER_DIRTY_TEV_KCOLOR0 << tevKColorIndex);
        }
        break;
    }
    return 0;
}

/**
 * @note Address: 0x8013443C
 * @note Size: 0x84
 * @note Match: 69.70% (fuzzy)
 *
 * Updates g_renderState's clearMode/clearColor/clearZValue fields
 * (clearMode gets bit 0x80 OR'd in) if any of the 3 computed values
 * differ from what's already cached - `clearZValue` is `lbl_8029FDF4 * b`
 * truncated to u32.
 */
void SetCopyClearParams(u32 clearMode, f32 b, s32 c) {
    u32 scaled = (u32) (lbl_8029FDF4 * b);
    if (g_renderState.clearMode != clearMode || g_renderState.clearColor != (u32) c || g_renderState.clearZValue != scaled) {
        g_renderState.clearMode = (u8) (clearMode | CLEAR_PARAM_DIRTY);
        g_renderState.clearColor = (u32) c;
        g_renderState.clearZValue = scaled;
    }
}

/**
 * @note Address: 0x80134124
 * @note Size: 0x318
 * @note Match: 90.87% (fuzzy)
 *
 * Resets the shared render state's text-window-related fields to their
 * default values (dirty mask, light mask, cached texture ID, draw-item
 * list, several raw offset flags) and reapplies a fixed set of default
 * render options (Z compare/update, cull mode, blend/alpha-compare
 * disable) and per-channel params via SetRenderOption/
 * SetChannelParams. Also zero-fills 16 TEV-stage slots' color/alpha
 * presets and K-color/K-alpha selectors via MaybeSetSlotOption, and
 * resets each slot's own indirect-stage byte pair if set. If the winding
 * was flipped, restores the real cull mode and clears the flip flag.
 * Finally, if any indirect-channel-matrix bits are pending, reapplies
 * the identity channel matrix to those channels via SetChannelMtx.
 */
void MaybeResetTextWindows(void) { // FIXME: is this actually related to text windows, or just UI/2D interface?
    u8* base = (u8*) &g_renderState;
    s32 i;

    if ((s8) lbl_8029C881 != 0) {
        GXSetDrawSync(0xFEEB);
        GXClearGPMetric();
    }
    g_renderState.dirtyChannelMask |= 0x20;
    g_renderState.lightMaskDirty = 0;
    g_renderState.appliedLightMask = 0xFF;
    g_renderState.orthoNear = lbl_8029FDC0;
    *(u8*) (base + 0x6BB) = 0;
    *(u8*) (base + 0x6E3) = 0;
    *(u8*) (base + 0x6E6) = 0xFF;
    *(u8*) (base + 0x6E5) = 0xFF;
    g_renderState.cachedTextureId = 0xFFFF;
    g_renderState.drawItemList = 0;
    if (((RenderState*) base)->windingFlipped != 0) {
        SetRenderOption(RENDER_OPTION_CULL_MODE, ((RenderState*) base)->cullModeValue);
        ((RenderState*) base)->windingFlipped = 0;
    }
    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_Z_COMPARE_FUNC, 3);
    SetRenderOption(RENDER_OPTION_CULL_MODE, 2);
    SetRenderOption(RENDER_OPTION_BLEND_ENABLE, 0);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_ENABLE, 0);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_OP, 0);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_COMP1, 7);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF1, 0);
    SetRenderOption(RENDER_OPTION_Z_COMP_LOC, 1);
    SetChannelParams(0, 0x7F, 0, 0, 0, 0, 0, 0);
    SetChannelParams(1, 0x7F, 0, 0, 0, 0, 0, 0);
    SetChannelParams(2, 0x7F, 0, 0, 0, 0, 0, 0);
    SetChannelParams(3, 0x7F, 0, 0, 0, 0, 0, 0);

    for (i = 0; i < 0x10; i++) {
        u8* slot = base + i * 0x40;
        u8 flag;

        MaybeSetSlotOption(i, SLOT_OPTION_COLOR_PRESET, 1);
        MaybeSetSlotOption(i, SLOT_OPTION_ALPHA_PRESET, 1);
        MaybeSetSlotOption(i, SLOT_OPTION_K_COLOR_SEL, 0xC);
        MaybeSetSlotOption(i, SLOT_OPTION_K_ALPHA_SEL, 0x1C);

        flag = *(u8*) (slot + 0x70D);
        if (flag != 0) {
            *(u8*) (slot + 0x6F4 + 0x18) = flag;
            *(u8*) (slot + 0x6F4 + 0x19) = 0;
        }
    }

    *(u8*) (base + 0x1140) = 0xFF;
    *(u8*) (base + 0x1144) = 0xFF;
    *(u8*) (base + 0x1148) = 0xFF;
    *(u8*) (base + 0x114C) = 0xFF;
    *(u8*) (base + 0x1041) = 0;
    *(u8*) (base + 0x1042) = 0;
    memset(base + 0x1044, 0, 0xFC);

    if (*(u8*) (base + 0x6EB) != 0) {
        for (i = 0; i < 0x10; i++) {
            if (*(u8*) (base + 0x6EB) & (1 << i)) {
                SetChannelMtx(i + 6, lbl_8025EC40);
                SetChannelMtx(i + 0x10, lbl_8025EC40);
            }
        }
        *(u8*) (base + 0x6EB) = 0;
    }
    *(s32*) (base + 0x6EC) = 0;
    GXSetNumChans(0);
}

/**
 * @note Address: 0x80133EDC
 * @note Size: 0xE8
 * @note Match: 100% (fuzzy)
 *
 * Pure render-state setup (lighting channels, blend/Z render options, and
 * the orthographic projection matrix for the message box's viewport)
 * called right before the real per-line drawing (DrawTextLine) in
 * main.c - issues zero GX draw calls itself (no GXBegin/End, no vertex
 * writes).
 */
void SetTextRenderState(void) {
    AlignedMtx44 box;

    SetChannelMtx(0, lbl_8025EC40);
    SetChannelMtx(1, lbl_8025EC40);
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 0);
    SetChannelParams(0, 0x1F, 0, 0, 0, 0, 0);
    SetChannelParams(2, 0x1F, 0, 0, 0, 0, 0);
    C_MTXOrtho(box.m, g_renderState.viewportY, g_renderState.viewportY + g_renderState.viewportHeight,
               g_renderState.viewportX, g_renderState.viewportX + g_renderState.viewportWidth, lbl_8029FDC0, lbl_8029FDF0);
    SetChannelMtx(2, box.m);
}

/**
 * @note Address: 0x80133E14
 * @note Size: 0x94
 * @note Match: 100% (fuzzy)
 *
 * A generic frame-buffer swap + vsync wait, not message-box specific.
 * Called once per real frame from MainLoop/RunBootSequence, cycling
 * xfbList[]/xfbCount/xfbIndex/curXfb (see their own struct comments).
 */
void SwapFrameBuffer(void) {
    VISetNextFrameBuffer((void*) g_renderState.curXfb);
    if ((s8) g_pendingUnblack != 0) {
        VISetBlack(FALSE);
        g_pendingUnblack = 0;
    }
    VIFlush();
    VIWaitForRetrace();

    {
        s32 *xfbList;
        s32 next = g_renderState.xfbIndex + 1;
        if (next >= (s32) g_renderState.xfbCount) {
            next = 0;
        }
        xfbList = g_renderState.xfbList;
        g_renderState.curXfb = xfbList[next];
        g_renderState.xfbIndex = (u8) next;
    }
}

/**
 * @note Address: 0x80133EA8
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Re-enables Z compare and lighting via SetRenderOption.
 */
void RestoreRenderState(void) {
    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 1);
}

/**
 * @note Address: 0x80133FC4
 * @note Size: 0x160
 * @note Match: 100% (fuzzy)
 *
 * Finishes a frame's copy-to-XFB: if the pending "clear" bit is set,
 * clears it and applies the cached clear color/depth via
 * GXSetCopyClear. Re-applies Z compare/update render options, and if the
 * render-flags dirty bit for Z state is set, sets the real GX Z mode
 * (GXSetZMode) accordingly. Sets the disp-copy Y-scale factor from the
 * EFB/XFB height ratio. If a texture-copy box (texCopyBox) is set, copies
 * to that texture via GXSetTexCopySrc/GXSetTexCopyDst/GXCopyTex instead
 * of the framebuffer; otherwise copies to the display framebuffer via
 * GXCopyDisp and calls GXDrawDone.
 */
void FinishFrameCopy(void) {
    BoxDims* box;

    if ((s8) lbl_8029C881 != 0) {
        return;
    }

    if (g_renderState.clearMode & 0x80) {
        g_renderState.clearMode &= 0x7F;
        GXSetCopyClear(*(GXColor*)&g_renderState.clearColor, g_renderState.clearZValue);
    }
    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_Z_UPDATE_ENABLE, (g_renderState.clearMode >> 1) & 1);

    if (g_renderState.pendingRenderFlags & RENDER_DIRTY_Z_MODE) {
        if (g_renderState.zCompareEnable == 0) {
            GXSetZMode(GX_FALSE, GX_ALWAYS, g_renderState.zUpdateEnable);
        } else {
            GXSetZMode(GX_TRUE, g_renderState.zCompareFunc, g_renderState.zUpdateEnable);
        }
        g_renderState.pendingRenderFlags &= ~RENDER_DIRTY_Z_MODE;
    }

    GXSetDispCopyYScale(GXGetYScaleFactor(g_renderState.efbHeight, g_renderState.xfbHeight));

    box = (BoxDims*) g_renderState.texCopyBox;
    if (box != NULL) {
        GXSetTexCopySrc(0, 0, box->width, box->height);
        GXSetTexCopyDst(box->width, box->height, box->format, 0);
        GXCopyTex((void *)box->texturePtr, g_renderState.clearMode != 0);
        return;
    }
    GXCopyDisp((void *)g_renderState.curXfb, g_renderState.clearMode != 0);
    GXDrawDone();
}
