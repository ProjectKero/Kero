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
#include "game/RenderPipelineState.h"
#include "game/MessageChannelParams.h"
#include "game/SetChannelMtx.h"

/* RenderState/BoxDims struct definitions moved to
 * include/game/RenderPipelineState.h (they're referenced by name from several
 * other files - game/DrawEngineFlush.c, game/RenderEngine.c,
 * game/LanguageSelectMenuDraw.c, etc. - so belong in the shared header,
 * not a local typedef here). */

/* g_renderState IS lbl_8029A810 - confirmed via ground-truth disasm
 * (build/GKREB2/asm/game/RenderPipelineState.s: SetRenderOption loads its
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
extern f32 lbl_8029FDF4; /* was wrongly modeled as a private `static` local (silently 0.0f) - same class of bug as lbl_8029FDC0/lbl_8029FDF0 above */
/* C_MTXOrtho's near/far-clip values (0.0f/10000.0f, confirmed via the
 * retail DOL's own .sdata2 constant pool) - was previously modeled as
 * private `static f32` locals (silently defaulting to 0.0f/0.0f, wrong
 * for the far value and only "working" for near by accident), when
 * retail actually references the same real shared 0.0f constant
 * (lbl_8029FDC0, already used this way by DrawEngineFlush.c/
 * DrawItemListSetup.c/RenderEngine.c) and a lbl_8029FDF0 far-clip
 * constant. Fixing this, combined with `__attribute__((aligned(16)))` on
 * MaybeSetTextRenderState's own `Mtx44 box` local (matches retail's real
 * dynamic stack-realignment prologue, same fix as fn_8013148C's/
 * OpForwardAxisAngleToActorManagerRotation's `Mtx44`/`color[16]`
 * locals elsewhere in this project), closed MaybeSetTextRenderState from
 * 53 raw diffs to TRUE 100%. */
extern f32 lbl_8029FDC0;
extern f32 lbl_8029FDF0;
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
 * ground-truth disasm (build/GKREB2/asm/game/RenderPipelineState.s). Each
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
s32 SetRenderOption(RenderOptionCode arg0, u32 arg1) {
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
     * (which swaps it) and RENDER_OPTION_SCISSOR_OFFSET's high-16-bits store (see
     * that case's own comment) ever read a different value from arg1
     * itself; every other case's compare/store uses whichever of the two
     * retail's own real disasm reads at that exact point (this matters
     * for byte-match, not just readability - see this function's own top
     * comment on the base/sp8 declaration shape). */
    u32 sp8;
    f32 float0x24;         /* RENDER_OPTION_FOG_START_Z's (f32) sp8 */
    f32 float0x25;         /* RENDER_OPTION_FOG_END_Z's (f32) sp8 */
    f32 float0x109;        /* RENDER_OPTION_FOG_FAR_Z's (f32) sp8 */
    f32 float0x108;        /* RENDER_OPTION_FOG_NEAR_Z's (f32) sp8 */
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
            if (arg0 == RENDER_OPTION_Z_COMP_LOC) {
                if (((RenderState*)base)->zCompLoc != (u8) arg1) {
                    ((RenderState*)base)->zCompLoc = (u8) arg1;
                    ((RenderState*)base)->pendingRenderFlags |= 8;
                }
            } else if (arg0 >= 0x103) {
                if (arg0 == RENDER_OPTION_SCISSOR_OFFSET) {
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
                } else if (arg0 == RENDER_OPTION_FOG_NEAR_Z) {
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
            } else if (arg0 == RENDER_OPTION_ALPHA_COMPARE_OP) {
                if (((RenderState*)base)->alphaCompareOp != (u8) arg1) {
                    ((RenderState*)base)->alphaCompareOp = (u8) arg1;
                    ((RenderState*)base)->pendingRenderFlags |= 2;
                }
            } else if (arg0 >= 0x100) {
                if (arg0 == RENDER_OPTION_ALPHA_COMPARE_COMP1) {
                    if (((RenderState*)base)->alphaCompareComp1 != (u8) arg1) {
                        ((RenderState*)base)->alphaCompareComp1 = (u8) arg1;
                        ((RenderState*)base)->pendingRenderFlags |= 2;
                    }
                } else if (((RenderState*)base)->alphaCompareRef1 != (u8) arg1) {
                    ((RenderState*)base)->alphaCompareRef1 = (u8) arg1;
                    ((RenderState*)base)->pendingRenderFlags |= 2;
                }
            } else if (arg0 == RENDER_OPTION_BLEND_TYPE) {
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
        } else if (arg0 == RENDER_OPTION_FOG_TYPE_ALIAS) {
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
        } else if (arg0 == RENDER_OPTION_LIGHTING_ENABLED) {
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
        if (arg0 == RENDER_OPTION_FOG_START_Z) {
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
            if (arg0 == RENDER_OPTION_FOG_COLOR) {
                if (((RenderState*)base)->fogColor != arg1) {
                    ((RenderState*)base)->fogColor = arg1;
                    ((RenderState*)base)->pendingRenderFlags |= 0x100;
                }
            } else if (arg0 >= 0x22) {
                if (arg0 == RENDER_OPTION_FOG_TYPE) {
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
    } else if (arg0 == RENDER_OPTION_BLEND_SRC_FACTOR) {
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
    Mtx44 box __attribute__((aligned(16)));

    SetChannelMtx(0, lbl_8025EC40);
    SetChannelMtx(1, lbl_8025EC40);
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 0);
    MaybeSetChannelParams(0, 0x1F, 0, 0, 0, 0, 0);
    MaybeSetChannelParams(2, 0x1F, 0, 0, 0, 0, 0);
    C_MTXOrtho(box, g_renderState.viewportY, g_renderState.viewportY + g_renderState.viewportHeight,
               g_renderState.viewportX, g_renderState.viewportX + g_renderState.viewportWidth, lbl_8029FDC0, lbl_8029FDF0);
    SetChannelMtx(2, box);
}

/* real body is a generic frame-buffer swap + vsync wait, not message-box
 * specific at all (renamed from MaybeAdvanceMessageBoxFrame) - confirmed via
 * fn_800DD48C being the real VISetNextFrameBuffer (exact 0x6C-byte size
 * match to pikmin2's own, same SDK build). Called once per real frame from
 * MainLoop/MaybeRunBootSequence, cycling xfbList[]/xfbCount/xfbIndex/curXfb
 * (see their own struct comments). TRUE 100% (2026-09-04, permuter-found):
 * the tail's `g_renderState.curXfb = g_renderState.xfbList[next]` needed
 * `xfbList`'s own base pointer materialized into a separate named local
 * BEFORE the store, not folded inline - closes a pure register-number
 * (r4/r5 vs r5/r6) tie-break, raw_bytes_match confirmed identical. */
void MaybeSwapFrameBuffer(void) {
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

void MaybeRestoreRenderState(void) {
    SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 1);
    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 1);
}

void MaybeFinishFrameCopy(void) {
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
