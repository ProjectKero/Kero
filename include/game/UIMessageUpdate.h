#ifndef _GAME_UIMESSAGEUPDATE
#define _GAME_UIMESSAGEUPDATE

#include <dolphin/types.h>

/* Every known real RenderOptionCode value MaybeSetRenderOption dispatches
 * on, derived case-by-case from its own ground-truth disasm (see that
 * function's own top comment for the full pivot trace). Values with only
 * a hex-suffixed name write a RenderState field whose real GX purpose
 * isn't independently confirmed yet (no matching direct SDK call site
 * found); the others are confirmed via an adjacent real GXSetCullMode/
 * GXSetDither/GXSetColorUpdate+GXSetAlphaUpdate/GXSetTevColor-shaped call
 * or write pattern in that same function. Every value NOT listed here
 * (the vast majority of the 0-0x10E range) is genuinely unhandled -
 * MaybeSetRenderOption silently no-ops for it, confirmed via disasm, not
 * an omission in this enum. */
typedef enum RenderOptionCode {
    RENDER_OPTION_Z_COMPARE_ENABLE = 7,     /* GXSetZMode's compare-enable flag - see MaybeUpdateTextDisplay's own GXSetZMode call */
    RENDER_OPTION_Z_UPDATE_ENABLE = 0xE,    /* GXSetZMode's update-enable flag */
    RENDER_OPTION_0xF = 0xF,
    RENDER_OPTION_0x13 = 0x13,
    RENDER_OPTION_0x14 = 0x14,
    RENDER_OPTION_0x15 = 0x15,             /* real, but genuinely empty - same class as RENDER_OPTION_0x98 */
    RENDER_OPTION_CULL_MODE = 0x16,         /* swaps GX_CULL_FRONT/GX_CULL_BACK first if RenderState.cullMode (the flip flag, +0x1164) is set */
    RENDER_OPTION_Z_COMPARE_FUNC = 0x17,    /* GXSetZMode's GXCompare function */
    RENDER_OPTION_0x18 = 0x18,
    RENDER_OPTION_0x19 = 0x19,
    RENDER_OPTION_DITHER_ENABLE = 0x1A,     /* confirmed real via its own direct GXSetDither call */
    RENDER_OPTION_0x1B = 0x1B,
    RENDER_OPTION_0x1C = 0x1C,              /* shares its target field with RENDER_OPTION_0x30 */
    RENDER_OPTION_0x1D = 0x1D,              /* the only code that always writes, no "if changed" dedup check */
    RENDER_OPTION_0x22 = 0x22,
    RENDER_OPTION_0x23 = 0x23,              /* shares its target field with RENDER_OPTION_0x8C */
    RENDER_OPTION_0x24 = 0x24,
    RENDER_OPTION_0x25 = 0x25,
    RENDER_OPTION_DEPTH_BIAS = 0x2F,        /* also recomputes an early-struct derived f32 (base+0xE8) from unk1C4 + this value */
    RENDER_OPTION_0x30 = 0x30,              /* shares its target field with RENDER_OPTION_0x1C */
    RENDER_OPTION_0x88 = 0x88,
    RENDER_OPTION_0x89 = 0x89,
    RENDER_OPTION_0x8B = 0x8B,              /* the only code besides 0x1D that sets no pendingRenderFlags dirty bit */
    RENDER_OPTION_0x8C = 0x8C,              /* shares its target field with RENDER_OPTION_0x23 */
    RENDER_OPTION_0x98 = 0x98,              /* real, but genuinely empty - a no-op retail still distinguishes from default */
    RENDER_OPTION_COLOR_ALPHA_UPDATE = 0xA8, /* changed bits 0-2 call GXSetColorUpdate, bit 3 calls GXSetAlphaUpdate */
    RENDER_OPTION_0xAB = 0xAB,
    RENDER_OPTION_0x100 = 0x100,
    RENDER_OPTION_0x101 = 0x101,
    RENDER_OPTION_0x102 = 0x102,
    RENDER_OPTION_0x103 = 0x103,
    RENDER_OPTION_TEV_COLOR0 = 0x104,       /* tevColorCache[0] - RENDER_OPTION_TEV_COLOR0_ALIAS (0x3C) writes the same slot */
    RENDER_OPTION_TEV_COLOR1 = 0x105,
    RENDER_OPTION_TEV_COLOR2 = 0x106,
    RENDER_OPTION_TEV_COLOR3 = 0x107,
    RENDER_OPTION_0x108 = 0x108,
    RENDER_OPTION_0x109 = 0x109,
    RENDER_OPTION_0x10A = 0x10A,            /* packs 2 s16 halves into 1 u32 arg1 - see unk1C0/unk1C2 */
    RENDER_OPTION_TEV_KCOLOR0 = 0x10B,
    RENDER_OPTION_TEV_KCOLOR1 = 0x10C,
    RENDER_OPTION_TEV_KCOLOR2 = 0x10D,
    RENDER_OPTION_TEV_KCOLOR3 = 0x10E,
    RENDER_OPTION_TEV_COLOR0_ALIAS = 0x3C   /* direct shorthand for RENDER_OPTION_TEV_COLOR0 - writes tevColorCache[0] */
} RenderOptionCode;


s32 MaybeSetRenderOption(RenderOptionCode code, u32 value);
void MaybeSetTextTarget(u32 a, f32 b, s32 c);
void MaybeResetTextWindows(void);
void MaybeSetTextRenderState(void);
void MaybeSwapFrameBuffer(void);
void MaybeRestoreRenderState(void);
void MaybeUpdateTextDisplay(void);

#endif
