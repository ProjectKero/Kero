#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include <dolphin/vi.h>
#include <dolphin/gx/GXInit.h>
#include <dolphin/gx/GXFrameBuf.h>
#include <dolphin/gx/GXLight.h>
#include <dolphin/gx/GXPerf.h>
#include <dolphin/gx/GXPixel.h>
#include <string.h>
#include "game/game.h"
#include "game/UIMessageUpdate.h"
#include "game/MessageChannelParams.h"
#include "game/SetChannelMtx.h"

/* All field names/comments below that cite a MaybeSetRenderOption code are
 * confirmed via that function's own real disasm (the offset it writes for
 * that RenderOptionCode value) - not guessed. Fields with only an `unkXXXX`
 * name are ones MaybeSetRenderOption also touches but whose real GX purpose
 * isn't independently confirmed (no matching direct SDK call site found
 * yet, unlike e.g. cullModeValue/ditherEnable/colorAlphaUpdate below, each
 * confirmed via a real adjacent GXSetCullMode-shaped swap / GXSetDither /
 * GXSetColorUpdate+GXSetAlphaUpdate call in that same function). */
typedef struct RenderState {
    u8 pad000[0x14E];
    /* GXGetYScaleFactor(efbHeight, xfbHeight)'s own 2 params exactly -
     * CONFIRMED via MaybeUpdateTextDisplay's own
     * GXSetDispCopyYScale(GXGetYScaleFactor(efbHeight, xfbHeight)) call. */
    u16 efbHeight;
    u16 xfbHeight;
    u8 pad152[0x184 - 0x152];
    /* Small XFB address table (4 entries) MaybeSwapFrameBuffer cycles
     * through via xfbIndex/xfbCount below - table living inside this
     * struct is itself unconfirmed to be message-box-owned data vs. just
     * reusing free space in an existing global blob. */
    s32 xfbList[4];
    s32 curXfb; /* the active XFB address - VISetNextFrameBuffer's/GXCopyDisp's own arg, cycled from xfbList[] */
    void* texCopyBox; /* NULL = full-screen GXCopyDisp path; non-NULL = a BoxDims* for the partial GXCopyTex path, both in MaybeUpdateTextDisplay */
    u32 clearColor; /* packed GXColor, read via *(GXColor*)&sp8 by MaybeUpdateTextDisplay's GXSetCopyClear call */
    u32 clearZValue; /* GXSetCopyClear's 2nd arg */
    u8 xfbCount; /* real element count of xfbList[] above */
    u8 xfbIndex; /* current index into xfbList[], wraps at xfbCount */
    u8 pad1A6[0x1A8 - 0x1A6];
    /* Real GXSetViewport argument order (xOrig, yOrig, wd, ht, nearZ, farZ) -
     * confirmed via RenderEngine_init's own real call, which passes these 6
     * fields (in this exact order) directly as GXSetViewport's 6 params.
     * Also fed to C_MTXOrtho as (top, top+height, left, left+width) for the
     * first 4 - see MaybeSetTextRenderState. */
    f32 viewportX;
    f32 viewportY;
    f32 viewportWidth;
    f32 viewportHeight;
    f32 viewportNear;
    f32 viewportFar;
    /* RenderOptionCode 0x10A packs these 2 as one u32 arg1 (low 16 bits ->
     * scissorOffsetX, high 16 bits -> scissorOffsetY). CONFIRMED via
     * MaybeFlushChannelState's own GXSetScissorBoxOffset(scissorOffsetX,
     * scissorOffsetY) call, gated by pendingRenderFlags bit 0x20000. */
    s16 scissorOffsetX;
    s16 scissorOffsetY;
    /* Base value for RenderOptionCode 0x2F's derived field: unk00E8 (way
     * earlier in this struct, offset unconfirmed beyond "0xE8") is computed
     * as `unk1C4 + (f32) depthBiasRaw` each time code 0x2F fires. */
    f32 unk1C4;
    s32 dirtyChannelMask;
    u8 pad1CC[0x1CD - 0x1CC];
    /* Packed clear-mode byte set by MaybeSetTextTarget: bit7 = a one-shot
     * "GXSetCopyClear needs reapplying" flag (cleared once consumed by
     * MaybeUpdateTextDisplay), bit1 = the value RenderOptionCode 0xE
     * (zUpdateEnable) is set to, and the whole byte (masked to bit7) is
     * also passed directly as GXCopyTex's/GXCopyDisp's own "clear" GXBool
     * argument - CONFIRMED via both real call sites. */
    u8 clearMode;
    u16 unk1CE;
    s32 drawItemList; /* really a DrawItemList* (game/DrawItemListSetup.c) per fn_8013069C's own real usage (game/DrawEngineFlush.c) - kept s32 here since this file only ever clears it to 0/NULL, never dereferences it */
    /* Lighting-flush cluster (mechanism CONFIRMED via
     * MaybeFlushChannelState/game/DrawEngineFlush.c): when lightingEnabled
     * is set, MaybeFlushChannelState computes
     * `lightEnableMask & lightRequestMask` and, only if that differs from
     * appliedLightMask, GXLoadLightObjImm-flushes each changed light bit
     * and updates appliedLightMask. Neither lightEnableMask nor
     * lightRequestMask is written anywhere in this file - their real
     * writer (presumably game-object/scene logic, not a RenderOptionCode)
     * is still unconfirmed. */
    u8 lightEnableMask;
    /* Read (never written here) by RenderOptionCode 0x89, which copies
     * this byte into lightMaskDirty whenever lightingEnabled changes. */
    u8 lightRequestMask;
    u8 lightMaskDirty; /* nonzero = "re-check lights this flush", cleared once MaybeFlushChannelState processes it */
    u8 appliedLightMask; /* last mask actually GXLoadLightObjImm-flushed; reset to 0xFF in MaybeResetTextWindows to force a mismatch on the next flush */
    u8 pad1D8[0x6AC - 0x1D8];
    u32 unk6AC; /* RenderOptionCode 0x8B - written directly, no dirty-flag bit set (unlike most other codes) */
    /* dirty-flags word for MaybeUpdateTextDisplay's pending GX state
     * changes - bit 0 gates the Z-mode fields below (0x6B9/0x6BA/0x6BC), set
     * by MaybeSetRenderOption codes 7/14/23. Other bits (0x2/0x4/0x100/
     * 0x80000/...) gate other raw-cast fields further into this same
     * struct. */
    s32 pendingRenderFlags;
    /* RenderOptionCode 0x16 - the ONLY code with extra logic before the
     * store: if windingFlipped (below) is set, arg1 values 1/2 are swapped
     * first. Matches GXSetCullMode's real GX_CULL_FRONT=1/GX_CULL_BACK=2
     * convention - a flipped winding needs to swap which literal means
     * front vs back. This is the actual value MaybeSetRenderOption writes
     * and dirties; windingFlipped itself lives further into
     * this struct, at +0x1164. */
    u8 cullModeValue;
    /* RenderOptionCode 0x88 - CONFIRMED via MaybeFlushChannelState (real
     * address 0x8012F710, game's per-frame "apply pending GX state" pass -
     * see its own file's top comment): pendingRenderFlags bit 0x40000
     * triggers `GXSetClipMode(clipModeValue)`. */
    u8 clipModeValue;
    /* RenderOptionCode 0x89 - CONFIRMED via MaybeFlushChannelState: gates
     * a light-mask flush (GXLoadLightObjImm per active light) - see
     * lightEnableMask/lightRequestMask/lightMaskDirty/appliedLightMask's
     * own comments for the full mechanism. */
    u8 lightingEnabled;
    u8 unk6B7;   /* RenderOptionCode 0x1D - the only code that always writes with no "if changed" dedup check */
    u8 pad6B8[0x6B9 - 0x6B8];
    u8 zCompareEnable; /* RenderOptionCode 7 */
    u8 zUpdateEnable;  /* RenderOptionCode 14 (0xE) */
    u8 depthBiasRaw;   /* RenderOptionCode 0x2F - see unk1C4's own comment. Also sets dirtyChannelMask bit 4, the SAME bit MaybeFlushChannelState reads to decide whether GXSetProjection needs reprogramming - depth bias is implemented as part of the projection setup, not a separate GX call. */
    u8 zCompareFunc;   /* GXCompare value, stored as a byte - RenderOptionCode 23 (0x17) */
    /* RenderOptionCode 0x103 - CONFIRMED via MaybeFlushChannelState:
     * pendingRenderFlags bit 8 triggers `GXSetZCompLoc(zCompLoc)`. */
    u8 zCompLoc;
    /* GXSetAlphaCompare's 5 params, all CONFIRMED via MaybeFlushChannelState
     * (pendingRenderFlags bit 2): when alphaCompareEnable is 0, the real
     * call is the SDK default `GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND,
     * GX_ALWAYS, 0)` instead of these fields. */
    u8 alphaCompareEnable; /* RenderOptionCode 15 (0xF) */
    u8 alphaCompareOp;     /* RenderOptionCode 0x100 */
    u8 alphaCompareComp0;  /* RenderOptionCode 25 (0x19) */
    u8 alphaCompareComp1;  /* RenderOptionCode 0x102 */
    u8 alphaCompareRef0;   /* RenderOptionCode 24 (0x18) */
    u8 alphaCompareRef1;   /* RenderOptionCode 0x101 */
    /* GXSetBlendMode's 4 params, all CONFIRMED via MaybeFlushChannelState
     * (pendingRenderFlags bit 4): when blendEnable is 0, the real call is
     * the SDK default `GXSetBlendMode(GX_BM_NONE, GX_BL_ZERO, GX_BL_ZERO,
     * GX_LO_CLEAR)` instead of these fields. */
    u8 blendEnable;    /* RenderOptionCode 27 (0x1B) */
    u8 blendType;      /* RenderOptionCode 0xAB (primary byte) */
    u8 blendLogicOp;   /* RenderOptionCode 0xAB (secondary byte, only written when arg1==2) */
    u8 blendSrcFactor; /* RenderOptionCode 19 (0x13), masked to 3 bits before use */
    u8 blendDstFactor; /* RenderOptionCode 20 (0x14), masked to 3 bits before use */
    u8 pad6C9[0x6CB - 0x6C9];
    /* GXSetFog's params, all CONFIRMED via MaybeFlushChannelState
     * (pendingRenderFlags bit 0x100): when fogEnable is 0, the real call
     * uses SDK-default constants (lbl_8029FDC0/lbl_8029FDC8, "no fog")
     * instead of these fields. */
    u8 fogEnable;    /* RenderOptionCode 48 (0x30), shared with case 0x1C */
    f32 fogStartZ;   /* RenderOptionCode 36 (0x24) */
    f32 fogEndZ;      /* RenderOptionCode 37 (0x25) */
    f32 fogNearZ;    /* RenderOptionCode 0x108 */
    f32 fogFarZ;     /* RenderOptionCode 0x109 */
    u32 fogColor;    /* RenderOptionCode 34 (0x22) - packed GXColor */
    u8 fogType;      /* RenderOptionCode 0x8C / 35 (0x23) - shared by both case labels, GXFogType value */
    /* RenderOptionCode 0xA8 - the only other code (besides ditherEnable)
     * that issues a real GX call directly instead of only setting a dirty
     * bit: bits 0-2 changing calls GXSetColorUpdate, bit 3 changing calls
     * GXSetAlphaUpdate. */
    u8 colorAlphaUpdate;
    u8 ditherEnable; /* RenderOptionCode 26 (0x1A) - confirmed real via its own direct GXSetDither call */
    u8 pad6E3[0x6EB - 0x6E3];
    /* per-slot pending 0x8025EC40-color-copy bitmask, consumed once by
     * MaybeResetTextWindows then cleared - not itself a MaybeSetRenderOption
     * target. */
    u8 unk6EB;
    u8 pad6EC[0xAF4 - 0x6EC];
    /* RenderOptionCode range [0x104,0x108) indexes this by (arg0-0x104);
     * RenderOptionCode 0x3C is a direct alias for index 0. CONFIRMED real
     * TEV color-register cache via MaybeFlushChannelState's own
     * GXSetTevColor calls (pendingRenderFlags bits 0x200/0x400/0x800/
     * 0x1000 for indices 0/1/2/3 respectively) - note the register ID
     * passed is NOT the same as the array index: index 0->GXSetTevColor
     * reg 1 (GX_TEVREG0), 1->reg 2 (GX_TEVREG1), 2->reg 3 (GX_TEVREG2),
     * 3->reg 0 (GX_TEVPREV) - a rotated mapping, confirmed from the real
     * call sites, not guessed. */
    u32 tevColorCache[4];
    /* RenderOptionCode range [0x10B,0x10F) indexes this by (arg0-0x10B).
     * CONFIRMED real TEV KColor cache via MaybeFlushChannelState's own
     * GXSetTevKColor calls (pendingRenderFlags bits 0x2000/0x4000/0x8000/
     * 0x10000) - here index DOES match the GX_KCOLOR0-3 register id
     * directly, no rotation. */
    u32 tevKColorCache[4];
    /* Still-opaque padding - MaybeFlushChannelState proves real structured
     * data lives in here too (per-TEV-stage records at +0x6F4 stride
     * 0x40 x16, a vertex-descriptor table at +0x50C stride 0x34 x8, an
     * indirect-tex-order table around +0x1140, a TevSwapModeTable table
     * around +0x1150, and a TexCoordGen table at +0xB14 stride 4) - none
     * of that is modeled here yet since MaybeSetRenderOption itself never
     * touches those ranges; see kero_maybeflushchannelstate memory for
     * the full field-by-field breakdown before modeling them. */
    u8 pad_B14[0x1160 - 0xB14];
    f32 orthoNear; /* copy of g_orthoNear, refreshed by MaybeResetTextWindows */
    /* Cull winding-flip flag - gates RenderOptionCode 0x16's swap of
     * arg1's 1/2 (GX_CULL_FRONT/BACK) before it reaches cullModeValue.
     * MaybeSetRenderOption only ever reads its low byte (a plain `lbz`
     * in the real disasm); MaybeResetTextWindows reads/clears the full
     * word, so it's declared s32 (the wider, real access) and read as a
     * byte via a pointer cast where only the low byte matters. */
    s32 windingFlipped;
} RenderState;

/* Field shapes CONFIRMED via MaybeUpdateTextDisplay's own real
 * GXSetTexCopySrc(0, 0, width, height) / GXSetTexCopyDst(width, height,
 * format, 0) / GXCopyTex(texturePtr, clear) calls. */
typedef struct BoxDims {
    u16 width;
    u16 height;
    u8 format; /* GXTexFmt */
    u8 pad5[0xC - 0x5];
    s32 texturePtr;
} BoxDims;

/* g_renderState IS lbl_8029A810 - confirmed via ground-truth disasm
 * (build/GKREB2/asm/game/UIMessageUpdate.s: MaybeSetRenderOption loads its
 * base pointer via `lis r5, lbl_8029A810@ha` / `addi r31, r5,
 * lbl_8029A810@l`), the SAME 0x1420-byte shared render/message-channel
 * state blob that MaybeSetChannelParams (game/MessageChannelParams.c),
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
static f32 lbl_8029FDF4;
static f32 g_orthoNear; /* C_MTXOrtho's near-clip value; also copied into g_renderState.orthoNear by MaybeResetTextWindows */
static f32 g_orthoFar;
static u8 lbl_8029C881;
/* one-shot "screen un-black is pending" flag - real setter is
 * RenderEngine_init (src/game/RenderEngine.c), which sets it to 1 at boot
 * alongside g_videoInitialized (a separate, permanent init-done guard byte).
 * Consumed (read-and-cleared) below. Can't be `static` since the real
 * setter lives in a different TU. */
extern u8 g_pendingUnblack;
extern Mtx44 lbl_8025EC40;

/* real body at 0x80132290 - see game/SetChannelMtx.c: `colorPtr` is
 * actually a full Mtx44, not a color. Declared in game/SetChannelMtx.h. */

/* Retail dispatches every RenderOptionCode via a full cmpwi/beq/bge branch
 * chain, not a jump table - confirmed instruction-by-instruction against
 * ground-truth disasm (build/GKREB2/asm/game/UIMessageUpdate.s). Each
 * comparison pivot below (0x3C, 0xA8, 0x103, 0x10A, 0x108, 0x1A, 0x24,
 * 0x2F, 0x31, 0x1D, 0x22, 0x1C, 0x13, 0x17, 0x19, 0x15, 0xE, 0x10, 0x8C,
 * 0xA1, 0x98, 0x89, 0x8B, 0x88) is a real value taken directly from that
 * disasm, in the exact nesting order retail tests them - this is NOT a
 * switch statement MWCC happened to lower differently; writing it as a
 * flat switch (even split into several smaller switches) causes MWCC to
 * jump-table any sufficiently dense case cluster, which retail's own
 * compile never does here. A few pivot values (0x10, 0x26, 0x31, 0x8A,
 * 0xA1) are NOT real RenderOptionCode values - they only exist as
 * binary-search partition points and fall through to the same no-op
 * default as every other unhandled value; RENDER_OPTION_0x15 and
 * RENDER_OPTION_0x98 are the exceptions - real, but genuinely empty
 * cases retail still distinguishes from default via their own beq. */
s32 MaybeSetRenderOption(RenderOptionCode arg0, u32 arg1) {
    /* base materializes lbl_8029A810's address exactly once, matching
     * retail's own codegen (ground-truth disasm loads it into r31 at
     * function entry via `lis/addi ... lbl_8029A810@ha/@l` and keeps it
     * live across every branch) - re-deriving `&g_renderState` at each
     * access site instead caused MWCC to re-emit the lis/addi pair
     * redundantly at every case block. The exact register MWCC picks as
     * scratch for that load (r4 vs retail's r5) still doesn't match ours
     * as of this writing - a real -O4 register-allocation residual, not
     * fully closed. Declaring `base` as u8* and initializing `sp8` as a
     * separate statement both matter for getting close to retail's shape
     * here; don't assume either is sufficient on its own. */
    u8 *base = (u8 *) &g_renderState;
    /* sp8 is arg1's mutable working copy - only RENDER_OPTION_CULL_MODE
     * (which swaps it) and RENDER_OPTION_0x10A's high-16-bits store (see
     * that case's own comment) ever read a different value from arg1
     * itself; every other case's compare/store uses whichever of the two
     * retail's own real disasm reads at that exact point (this matters
     * for byte-match, not just readability - see this function's own top
     * comment on the base/sp8 declaration shape). */
    u32 sp8;
    f32 float0x24;         /* RENDER_OPTION_0x24's (f32) sp8 */
    f32 float0x25;         /* RENDER_OPTION_0x25's (f32) sp8 */
    f32 float0x109;        /* RENDER_OPTION_0x109's (f32) sp8 */
    f32 float0x108;        /* RENDER_OPTION_0x108's (f32) sp8 */
    s32 colorAlphaChanged; /* RENDER_OPTION_COLOR_ALPHA_UPDATE's old^new changed-bits mask */
    s32 tevColorIndex;     /* RENDER_OPTION_TEV_COLOR0..3's (arg0 - 0x104) */
    s32 tevKColorIndex;    /* RENDER_OPTION_TEV_KCOLOR0..3's (arg0 - 0x10B) */
    /* RENDER_OPTION_DEPTH_BIAS's (f32)(u8)arg1 term - computed unconditionally
     * up front rather than inline at that one case, matching retail's own
     * scheduling (confirmed via permuter: recomputing it inline costs an
     * extra register-alloc round trip that retail's real code doesn't
     * have). */
    f32 depthBiasFloat;

    sp8 = arg1;
    depthBiasFloat = (f32) (u8) arg1;

    if (arg0 == RENDER_OPTION_TEV_COLOR0_ALIAS) {
        if (((RenderState*)base)->tevColorCache[0] != arg1) {
            ((RenderState*)base)->tevColorCache[0] = arg1;
            ((RenderState*)base)->pendingRenderFlags |= 0x200;
        }
    } else if (arg0 >= 0x3C) {
        if (arg0 == RENDER_OPTION_COLOR_ALPHA_UPDATE) {
            if (((RenderState*)base)->colorAlphaUpdate != (u8) arg1) {
                colorAlphaChanged = ((RenderState*)base)->colorAlphaUpdate ^ (u8) arg1;
                if (colorAlphaChanged & 7) {
                    GXSetColorUpdate((arg1 & 7) != 0);
                }
                if (colorAlphaChanged & 8) {
                    GXSetAlphaUpdate((sp8 >> 3) & 1);
                }
                ((RenderState*)base)->colorAlphaUpdate = (u8) sp8;
            }
        } else if (arg0 >= 0xA8) {
            if (arg0 == RENDER_OPTION_0x103) {
                if (((RenderState*)base)->zCompLoc != (u8) arg1) {
                    ((RenderState*)base)->zCompLoc = (u8) arg1;
                    ((RenderState*)base)->pendingRenderFlags |= 8;
                }
            } else if (arg0 >= 0x103) {
                if (arg0 == RENDER_OPTION_0x10A) {
                    if (((RenderState*)base)->scissorOffsetX != (s16) arg1 || ((RenderState*)base)->scissorOffsetY != (s16) ((s32) arg1 >> 0x10)) {
                        ((RenderState*)base)->scissorOffsetX = (s16) arg1;
                        ((RenderState*)base)->scissorOffsetY = (s16) ((s32) sp8 >> 0x10);
                        ((RenderState*)base)->pendingRenderFlags |= 0x20000;
                    }
                } else if (arg0 >= 0x10A) {
                    if (arg0 < 0x10F) {
                        tevKColorIndex = arg0 - 0x10B;
                        if (((RenderState*)base)->tevKColorCache[tevKColorIndex] != arg1) {
                            ((RenderState*)base)->tevKColorCache[tevKColorIndex] = arg1;
                            ((RenderState*)base)->pendingRenderFlags |= (0x2000 << tevKColorIndex);
                        }
                    }
                } else if (arg0 == RENDER_OPTION_0x108) {
                    float0x108 = (f32) sp8;
                    if (((RenderState*)base)->fogNearZ != float0x108) {
                        ((RenderState*)base)->fogNearZ = float0x108;
                        ((RenderState*)base)->pendingRenderFlags |= 0x100;
                    }
                } else if (arg0 >= 0x108) {
                    float0x109 = (f32) sp8;
                    if (((RenderState*)base)->fogFarZ != float0x109) {
                        ((RenderState*)base)->fogFarZ = float0x109;
                        ((RenderState*)base)->pendingRenderFlags |= 0x100;
                    }
                } else {
                    tevColorIndex = arg0 - 0x104;
                    if (((RenderState*)base)->tevColorCache[tevColorIndex] != arg1) {
                        ((RenderState*)base)->tevColorCache[tevColorIndex] = arg1;
                        ((RenderState*)base)->pendingRenderFlags |= (0x200 << tevColorIndex);
                    }
                }
            } else if (arg0 == RENDER_OPTION_0x100) {
                if (((RenderState*)base)->alphaCompareOp != (u8) arg1) {
                    ((RenderState*)base)->alphaCompareOp = (u8) arg1;
                    ((RenderState*)base)->pendingRenderFlags |= 2;
                }
            } else if (arg0 >= 0x100) {
                if (arg0 == RENDER_OPTION_0x102) {
                    if (((RenderState*)base)->alphaCompareComp1 != (u8) arg1) {
                        ((RenderState*)base)->alphaCompareComp1 = (u8) arg1;
                        ((RenderState*)base)->pendingRenderFlags |= 2;
                    }
                } else if (((RenderState*)base)->alphaCompareRef1 != (u8) arg1) {
                    ((RenderState*)base)->alphaCompareRef1 = (u8) arg1;
                    ((RenderState*)base)->pendingRenderFlags |= 2;
                }
            } else if (arg0 == RENDER_OPTION_0xAB) {
                if (((RenderState*)base)->blendType != (u8) arg1) {
                    if ((u8) arg1 == 2) {
                        ((RenderState*)base)->blendType = 2;
                        ((RenderState*)base)->blendLogicOp = (u8) (arg1 >> 8);
                    } else {
                        ((RenderState*)base)->blendType = (u8) arg1;
                    }
                    ((RenderState*)base)->pendingRenderFlags |= 4;
                }
            }
        } else if (arg0 == RENDER_OPTION_0x8C) {
            if (((RenderState*)base)->fogType != (u8) sp8) {
                ((RenderState*)base)->fogType = (u8) sp8;
                ((RenderState*)base)->pendingRenderFlags |= 0x100;
            }
        } else if (arg0 >= 0x8C) {
            if (arg0 < 0xA1) {
                switch (arg0) {
                case 0x98:
                    break;
                }
            }
        } else if (arg0 == RENDER_OPTION_0x89) {
            if (((RenderState*)base)->lightingEnabled != (u8) arg1) {
                ((RenderState*)base)->lightingEnabled = (u8) arg1;
                ((RenderState*)base)->lightMaskDirty = ((RenderState*)base)->lightRequestMask;
            }
        } else if (arg0 >= 0x89) {
            if (arg0 >= 0x8B) {
                if (((RenderState*)base)->unk6AC != arg1) {
                    ((RenderState*)base)->unk6AC = arg1;
                }
            }
        } else if (arg0 >= 0x88) {
            if (((RenderState*)base)->clipModeValue != (u8) arg1) {
                ((RenderState*)base)->clipModeValue = (u8) arg1;
                ((RenderState*)base)->pendingRenderFlags |= 0x40000;
            }
        }
    } else if (arg0 == RENDER_OPTION_DITHER_ENABLE) {
        if (((RenderState*)base)->ditherEnable != (u8) arg1) {
            GXSetDither((u8) arg1);
            ((RenderState*)base)->ditherEnable = (u8) sp8;
        }
    } else if (arg0 >= 0x1A) {
        if (arg0 == RENDER_OPTION_0x24) {
            float0x24 = (f32) sp8;
            if (((RenderState*)base)->fogStartZ != float0x24) {
                ((RenderState*)base)->fogStartZ = float0x24;
                ((RenderState*)base)->pendingRenderFlags |= 0x100;
            }
        } else if (arg0 >= 0x24) {
            if (arg0 == RENDER_OPTION_DEPTH_BIAS) {
                if (((RenderState*)base)->depthBiasRaw != (u8) arg1) {
                    ((RenderState*)base)->depthBiasRaw = (u8) arg1;
                    ((RenderState*)base)->dirtyChannelMask |= 4;
                    *(f32*)(base + 0xE8) = ((RenderState*)base)->unk1C4 + depthBiasFloat;
                }
            } else if (arg0 >= 0x2F) {
                if (arg0 < 0x31) {
                    if (((RenderState*)base)->fogEnable != (u8) sp8) {
                        ((RenderState*)base)->fogEnable = (u8) sp8;
                        ((RenderState*)base)->pendingRenderFlags |= 0x100;
                    }
                }
            } else if (arg0 < 0x26) {
                float0x25 = (f32) sp8;
                if (((RenderState*)base)->fogEndZ != float0x25) {
                    ((RenderState*)base)->fogEndZ = float0x25;
                    ((RenderState*)base)->pendingRenderFlags |= 0x100;
                }
            }
        } else if (arg0 == RENDER_OPTION_0x1D) {
            ((RenderState*)base)->unk6B7 = (s8) arg1;
        } else if (arg0 >= 0x1D) {
            if (arg0 == RENDER_OPTION_0x22) {
                if (((RenderState*)base)->fogColor != arg1) {
                    ((RenderState*)base)->fogColor = arg1;
                    ((RenderState*)base)->pendingRenderFlags |= 0x100;
                }
            } else if (arg0 >= 0x22) {
                if (arg0 == RENDER_OPTION_0x23) {
                    if (((RenderState*)base)->fogType != (u8) sp8) {
                        ((RenderState*)base)->fogType = (u8) sp8;
                        ((RenderState*)base)->pendingRenderFlags |= 0x100;
                    }
                }
            }
        } else if (arg0 >= 0x1C) {
            if (((RenderState*)base)->fogEnable != (u8) sp8) {
                ((RenderState*)base)->fogEnable = (u8) sp8;
                ((RenderState*)base)->pendingRenderFlags |= 0x100;
            }
        } else {
            if (((RenderState*)base)->blendEnable != (u8) arg1) {
                ((RenderState*)base)->blendEnable = (u8) arg1;
                ((RenderState*)base)->pendingRenderFlags |= 4;
            }
        }
    } else if (arg0 == RENDER_OPTION_0x13) {
        if (((RenderState*)base)->blendSrcFactor != (u8) arg1) {
            ((RenderState*)base)->blendSrcFactor = (u8) arg1;
            ((RenderState*)base)->pendingRenderFlags |= 4;
        }
    } else if (arg0 >= 0x13) {
        if (arg0 == RENDER_OPTION_Z_COMPARE_FUNC) {
            if (((RenderState*)base)->zCompareFunc != (u8) arg1) {
                ((RenderState*)base)->zCompareFunc = (u8) arg1;
                ((RenderState*)base)->pendingRenderFlags |= 1;
            }
        } else if (arg0 >= 0x17) {
            if (arg0 >= 0x19) {
                if (((RenderState*)base)->alphaCompareComp0 != (u8) arg1) {
                    ((RenderState*)base)->alphaCompareComp0 = (u8) arg1;
                    ((RenderState*)base)->pendingRenderFlags |= 2;
                }
            } else if (((RenderState*)base)->alphaCompareRef0 != (u8) arg1) {
                ((RenderState*)base)->alphaCompareRef0 = (u8) arg1;
                ((RenderState*)base)->pendingRenderFlags |= 2;
            }
        } else if (arg0 == RENDER_OPTION_0x15) {
            /* real, empty RenderOptionCode - no-op */
        } else if (arg0 >= 0x15) {
            if (*(u8*)&((RenderState*)base)->windingFlipped == 1) {
                switch ((s32) arg1) {
                case 1:
                    sp8 = 2;
                    break;
                case 2:
                    sp8 = 1;
                    break;
                }
            }
            if (((RenderState*)base)->cullModeValue != (u8) sp8) {
                ((RenderState*)base)->cullModeValue = (u8) sp8;
                ((RenderState*)base)->pendingRenderFlags |= 0x80000;
            }
        } else if (((RenderState*)base)->blendDstFactor != (u8) arg1) {
            ((RenderState*)base)->blendDstFactor = (u8) arg1;
            ((RenderState*)base)->pendingRenderFlags |= 4;
        }
    } else if (arg0 == RENDER_OPTION_Z_UPDATE_ENABLE) {
        if (((RenderState*)base)->zUpdateEnable != (u8) arg1) {
            ((RenderState*)base)->zUpdateEnable = (u8) arg1;
            ((RenderState*)base)->pendingRenderFlags |= 1;
        }
    } else if (arg0 >= 0xE) {
        if (arg0 < 0x10) {
            if (((RenderState*)base)->alphaCompareEnable != (u8) arg1) {
                ((RenderState*)base)->alphaCompareEnable = (u8) arg1;
                ((RenderState*)base)->pendingRenderFlags |= 2;
            }
        }
    } else if (arg0 == RENDER_OPTION_Z_COMPARE_ENABLE) {
        if (((RenderState*)base)->zCompareEnable != (u8) arg1) {
            ((RenderState*)base)->zCompareEnable = (u8) arg1;
            ((RenderState*)base)->pendingRenderFlags |= 1;
        }
    }
    return 0;
}

void MaybeSetTextTarget(u32 clearMode, f32 b, s32 c) {
    u32 scaled = (u32) (lbl_8029FDF4 * b);
    if (g_renderState.clearMode != clearMode || g_renderState.clearColor != (u32) c || g_renderState.clearZValue != scaled) {
        g_renderState.clearMode = (u8) (clearMode | 0x80);
        g_renderState.clearColor = (u32) c;
        g_renderState.clearZValue = scaled;
    }
}

void MaybeResetTextWindows(void) {
    u8* base = (u8*) &g_renderState;
    s32 i;

    if ((s8) lbl_8029C881 != 0) {
        GXSetDrawSync(0xFEEB);
        GXClearGPMetric();
    }
    g_renderState.dirtyChannelMask |= 0x20;
    g_renderState.lightMaskDirty = 0;
    g_renderState.appliedLightMask = 0xFF;
    g_renderState.orthoNear = g_orthoNear;
    *(u8*) (base + 0x6BB) = 0;
    *(u8*) (base + 0x6E3) = 0;
    *(u8*) (base + 0x6E6) = 0xFF;
    *(u8*) (base + 0x6E5) = 0xFF;
    g_renderState.unk1CE = 0xFFFF;
    g_renderState.drawItemList = 0;
    if (((RenderState*) base)->windingFlipped != 0) {
        MaybeSetRenderOption(0x16, ((RenderState*) base)->cullModeValue);
        ((RenderState*) base)->windingFlipped = 0;
    }
    MaybeSetRenderOption(7, 1);
    MaybeSetRenderOption(0xE, 1);
    MaybeSetRenderOption(0x17, 3);
    MaybeSetRenderOption(0x16, 2);
    MaybeSetRenderOption(0x1B, 0);
    MaybeSetRenderOption(0xF, 0);
    MaybeSetRenderOption(0x100, 0);
    MaybeSetRenderOption(0x102, 7);
    MaybeSetRenderOption(0x101, 0);
    MaybeSetRenderOption(0x103, 1);
    MaybeSetChannelParams(0, 0x7F, 0, 0, 0, 0, 0, 0);
    MaybeSetChannelParams(1, 0x7F, 0, 0, 0, 0, 0, 0);
    MaybeSetChannelParams(2, 0x7F, 0, 0, 0, 0, 0, 0);
    MaybeSetChannelParams(3, 0x7F, 0, 0, 0, 0, 0, 0);

    for (i = 0; i < 0x10; i++) {
        u8* slot = base + i * 0x40;
        u8 flag;

        MaybeSetSlotOption(i, 1, 1);
        MaybeSetSlotOption(i, 4, 1);
        MaybeSetSlotOption(i, 0x1D, 0xC);
        MaybeSetSlotOption(i, 0x1E, 0x1C);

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

/* Renamed from MaybeDrawMessageBoxBackground - this issues zero GX draw
 * calls (no GXBegin/End, no vertex writes). It's pure render-state setup
 * (lighting channels, blend/Z render options, and the orthographic
 * projection matrix for the message box's viewport) called right before
 * the real per-line drawing (DrawTextLine) in main.c. */
void MaybeSetTextRenderState(void) {
    Mtx44 box;

    SetChannelMtx(0, lbl_8025EC40);
    SetChannelMtx(1, lbl_8025EC40);
    MaybeSetRenderOption(0x89, 0);
    MaybeSetRenderOption(7, 0);
    MaybeSetChannelParams(0, 0x1F, 0, 0, 0, 0, 0);
    MaybeSetChannelParams(2, 0x1F, 0, 0, 0, 0, 0);
    C_MTXOrtho(box, g_renderState.viewportY, g_renderState.viewportY + g_renderState.viewportHeight,
               g_renderState.viewportX, g_renderState.viewportX + g_renderState.viewportWidth, g_orthoNear, g_orthoFar);
    SetChannelMtx(2, box);
}

/* real body is a generic frame-buffer swap + vsync wait, not message-box
 * specific at all (renamed from MaybeAdvanceMessageBoxFrame) - confirmed via
 * fn_800DD48C being the real VISetNextFrameBuffer (exact 0x6C-byte size
 * match to pikmin2's own, same SDK build). Called once per real frame from
 * MainLoop/fn_800059C0, cycling xfbList[]/xfbCount/xfbIndex/curXfb (see
 * their own struct comments). */
void MaybeSwapFrameBuffer(void) {
    s32 next;

    VISetNextFrameBuffer((void*) g_renderState.curXfb);
    if ((s8) g_pendingUnblack != 0) {
        VISetBlack(FALSE);
        g_pendingUnblack = 0;
    }
    VIFlush();
    VIWaitForRetrace();

    next = g_renderState.xfbIndex + 1;
    if (next >= (s32) g_renderState.xfbCount) {
        next = 0;
    }
    g_renderState.curXfb = g_renderState.xfbList[next];
    g_renderState.xfbIndex = (u8) next;
}

void MaybeRestoreRenderState(void) {
    MaybeSetRenderOption(7, 1);
    MaybeSetRenderOption(0x89, 1);
}

void MaybeUpdateTextDisplay(void) {
    s32 sp8;
    BoxDims* box;

    if ((s8) lbl_8029C881 != 0) {
        return;
    }

    if (g_renderState.clearMode & 0x80) {
        g_renderState.clearMode &= 0x7F;
        sp8 = g_renderState.clearColor;
        GXSetCopyClear(*(GXColor*)&sp8, g_renderState.clearZValue);
    }
    MaybeSetRenderOption(7, 1);
    MaybeSetRenderOption(0xE, (g_renderState.clearMode >> 1) & 1);

    if (g_renderState.pendingRenderFlags & 1) {
        if (g_renderState.zCompareEnable == 0) {
            GXSetZMode(GX_FALSE, GX_ALWAYS, g_renderState.zUpdateEnable);
        } else {
            GXSetZMode(GX_TRUE, g_renderState.zCompareFunc, g_renderState.zUpdateEnable);
        }
        g_renderState.pendingRenderFlags &= ~1;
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
