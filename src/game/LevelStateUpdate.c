#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/RenderPipelineState.h"
#include "game/GetLanguage.h"
#include "game/SoundEngineState.h"
#include "game/AdvanceGrowState.h"
#include "game/GetEndingStateByte.h"
#include "game/RenderEngine.h"
#include "game/FloatSplitUtil.h"

/* real 1st param is f32* (game/AccumulateOptionalFloat.c) - kept local
 * s32 since matching the real header's type changes this already-
 * matched function's generated code. */
extern void MaybeAccumulateOptionalFloat(s32 a, f32 dt);
#include "game/SetProgressBarWidgetMode.h"
#include "game/fn_80007774.h"
#include "game/fn_8000D988.h"
#include "game/fn_8000DA6C.h"
#include "game/fn_8000E3A4.h"
#include "game/fn_8000FF20.h"
#include "game/fn_8003E8FC.h"
#include "game/fn_8004E574.h"
#include "game/fn_80062460.h"
#include "game/fn_80066AFC.h"
#include "game/fn_80066D40.h"
#include "game/fn_8006B074.h"
#include "game/fn_8006CB7C.h"
#include "game/fn_8006DEA4.h"
#include "game/fn_8006E1CC.h"
#include "game/fn_80088198.h"
#include "game/fn_8008A620.h"
#include "game/fn_8008A758.h"
#include "game/fn_800A0318.h"
#include "game/fn_800ACD78.h"
#include "game/fn_800AD144.h"
#include "game/fn_800BB32C.h"
#include "game/fn_800BC8B8.h"
#include "game/fn_800BC998.h"
#include "game/fn_80128568.h"
#include "game/fn_8012F588.h"
#include "game/fn_80131F4C.h"
#include "game/fn_8013F7B8.h"
#include "game/fn_8013F894.h"
#include "game/fn_80140FC4.h"

extern PadSlot *g_padStatus;
extern BOOL g_resetButtonPressed;
extern s32 g_actorManager;

extern void fn_801400A0(u8 *widget, s32 mode, void *rect0, void *rect1, f32 w, f32 h);
 /* game/AccumulateOptionalFloat.c (real 1st param is f32*) */
extern void fn_801404E0(f32 *out0, f32 *out1, f32 *rect6, f32 a, f32 b);
extern void fn_8013FD1C(u8 *widget);

extern u8 lbl_80164760[0x44]; /* real per-champion-state dispatch sub-table lives at +0x14, see below */
extern u8 lbl_80262520[0xA0]; /* the shared progress-bar widget - see game/LevelState.c's own use */
extern u8 lbl_80262AD8[0xA00]; /* elsewhere used as `s32[]` of render-slot handles (see game/Forward*.c); THIS function instead reads a fixed byte offset (+0x1C) from its base as a single pointer field - the 2 usages aren't reconciled, same open question as g_ambientSoundChannelState in game/AmbientSoundChannel_2.c */
extern s32 lbl_8029C048;
extern s32 lbl_8029C068;
/* CONFIRMED via direct DOL byte read (.sdata:0x8029BFF4, 2 big-endian f32
 * words): {255.0, 255.0}. This resolves the earlier "quantized-normal/
 * color pack" ambiguity in favor of COLOR: 255.0 is the standard 0.0-1.0
 * -> 0-255 UNORM8 scale factor for an RGBA color channel (a normal-vector
 * quantization would typically scale by a signed range like 127 or
 * 32767, not an unsigned 255). Matches the surrounding asm block, which
 * multiplies all 4 components of `out4` (itself built from a uniform
 * fade/alpha multiplier applied to a base RGBA color at ctx+0x440) by
 * this same {255.0, 255.0} pair before the quantized byte store. */
extern f32 g_colorQuantizeScale255[2];
extern f32 lbl_8029C8C0;
extern f32 lbl_8029C8C4;
extern f32 lbl_8029C8D8; /* 0.0f */
extern f32 lbl_8029C8DC; /* 1.0f */
extern f32 lbl_8029C8F0;
extern f32 lbl_8029C8F4;
extern f32 lbl_8029C8F8;
extern f32 lbl_8029C8FC;
extern f32 lbl_8029C90C;
extern f32 lbl_8029C9A0; /* fixed per-frame delta-time constant, re-read fresh at nearly every call below - matches retail's own repeated `lfs` reloads rather than a single cached local */
extern f32 lbl_8029C9A4;

/* Per-champion-state "tick" handler dispatched through lbl_80164760+0x14,
 * indexed by the current state byte (g_levelData[0]) - confirmed via the
 * `lwzx`+`mtctr`+`bctrl` sequence and its exact 4-argument shape (ctx, the
 * active player's PadSlot* or NULL, the table pointer ITSELF as a 3rd
 * argument - unusual but matches the raw disasm exactly, not an m2c
 * artifact -, and the shared per-frame dt). Real handler bodies not yet
 * ported (still all-`fn_` placeholders in the table). */
typedef s32 (*LevelSubStateFn)(void *ctx, PadSlot *pad, void *table, f32 dt);

/**
 * @note Address: 0x8000C508
 * @note Size: 0x8A0
 *
 * Game state 2 (Champion mode)'s `update`, called once per elapsed frame
 * from MainLoop with (elapsedFrames, stateEntry) - the 2nd argument is
 * never read here (retail leaves it dead), confirmed via m2c + direct
 * disasm cross-check.
 *
 * For each elapsed frame: refreshes all 4 pad slots into
 * `g_levelData+0x2BC..0x2C8` (slot 0 reuses the frame's already-polled
 * `g_padStatus` on the FIRST iteration only, matching MainLoop's own
 * poll - every subsequent catch-up iteration re-polls via
 * `UpdatePadSystem(0)`); if a "message pending" flag
 * (`g_levelData+0x8618`) is clear, also ticks 2 still-unnamed subsystems
 * (`fn_80066D40`/`fn_8006E1CC`, both called with `(0, 1, g_levelData)`).
 *
 * Reads the active player's slot (`g_levelData[g_levelData[0xE]*0xA0+0x91]`,
 * a per-player field not yet added to `PlayerRecord`) and, when no
 * message is pending, checks that player's pad for the reset combo
 * (`held & 0x1600 == 0x1600`, same mask MainLoop's own reset-button check
 * uses) or an already-terminal state (5/7/8/9/0xA) to decide whether to
 * skip the per-state dispatch this frame. Otherwise dispatches through
 * the `LevelSubStateFn` table above by the current state byte, applies
 * any returned state transition (`ctx[1]=oldState`, `ctx[0]=newState`,
 * `ctx[2]=0`, `ctx[0x70C]=0.0f`), and - for every state except 8/9 - runs
 * the "live gameplay tick": a still-unnamed per-level timer
 * (`ctx+0x384`, decremented by `lbl_8029C9A4` with a `>= 0` floor-then-
 * "add back a tick" idiom when a 0x40000000 flag is set), a "state 6"
 * countdown at `ctx+0x778`/`ctx+0x8604` capped by `lbl_8029C90C`,
 * `fn_800AD144`/`fn_8006CB7C`/`fn_8008A758` (actor-manager per-frame
 * ticks), a shadow-length-style computation via
 * `MaybeSplitFloatToInt` (real confirmed 2-arg signature - m2c's guessed
 * 3rd argument was a live-but-unused register from the preceding float
 * multiply, not a real parameter, the same "wrong call argument" class
 * this project has hit before) storing `-frac(actorManager[0]*ctx+0x2F4)`
 * into `ctx+0x860C`, and finally an OR of every active player's pad `trg`
 * bits (falling back to slot 0's own `trg` if every player's slot came up
 * empty) masked down to just bits 8/9 before being passed to the
 * still-unnamed `fn_800BC998(flags, dt)`.
 *
 * When a message IS pending (`ctx+0x8618 != 0`), runs a lighter variant
 * of that same flag-OR + `fn_800BC998` call, then calls `MaybeGetLanguage`
 * (return value unused - matches the identical "dead return, side effect
 * only" pattern documented on `src/game/DiscErrorMessage.c`) and, if the
 * active player's record has bit 0x1000 set in its own `+8` word and the
 * "message shown" flag (`ctx+0x8619`) is clear, clears the pending flag
 * and reconfigures the shared progress-bar widget (`lbl_80262520`) via
 * `fn_801400A0`/`fn_80140098` - the SAME widget `MaybeInitLevelState` sets
 * up and `game/GameBoot.c` also drives.
 *
 * After the elapsed-frame loop: ticks `fn_8013F7B8` with the sound
 * engine's own "sfx enabled" bit (`g_soundEngineState+0x3E` bit 2), sets
 * the actor manager's `+0x28` field to the active player's own `+0x24`
 * field once the state has advanced past 0 (else 0), and - unless a
 * still-unnamed global pause flag (`lbl_8029C048`) is set - runs the draw
 * path: `MaybeResetTextWindows`, then a 3-way dispatch on the state byte
 * (8 -> `fn_800A0318`; 9 -> `MaybeDrawBoundTextureQuad`; else -> the full
 * per-player draw loop plus an on-screen "trail" quantization block).
 *
 * That "else" draw path's trail block hand-transcribes retail's own
 * undecoded Gekko paired-single math (m2c cannot decode `ps_mul`, see
 * `kero_ps_math_asm_blocks` memory): `fn_80140FC4` fills a 4-float output
 * from a constant input (`lbl_8029C8DC` x4) and `ctx+0x440`, then 2
 * `psq_l`/`ps_mul`/`psq_st` pairs multiply that output elementwise by
 * `g_colorQuantizeScale255` (CONFIRMED = {255.0, 255.0}, the standard
 * UNORM8 color-channel scale - see this file's own extern comment) and
 * quantize-store it (GQR2, confirmed via the raw
 * `qr2` operand - the register's own real contents aren't set anywhere
 * in this function, presumably preconfigured elsewhere) into 4 packed
 * bytes read back as one `s32` and passed to `fn_8004E574` (else -1 is
 * passed when `ctx+0x450` isn't past 0). The 6-float viewport-rect glue
 * (`MaybeGetViewportRect`/`fn_80131F4C`/`fn_8014257C`/`fn_801404E0`/
 * `fn_80007774`/`fn_80128568`/`MaybeSetViewportRect`) is real-call-order
 * confirmed but its exact geometric purpose (a camera-relative UI
 * billboard rect, going by the actor-manager `+0xC`/`+0x4C` fields it
 * reads) is not. `lbl_80262AD8+0x1C` is read as a single cached pointer
 * field here, NOT the `s32[]` render-slot-handle array every other real
 * caller (`game/Forward*.c`) treats it as - flagged, not reconciled.
 *
 * Finishes by flushing the shared progress-bar widget if dirty
 * (`fn_8013FD1C`), and - if a "result pending" flag (`ctx+0x8618`) is
 * set - formatting the pending message via `fn_8000D988`/`fn_8000DA6C`
 * (both still-unnamed, real argument shapes confirmed via disasm) before
 * `MaybeRestoreRenderState`/`MaybeUpdateTextDisplay` close the frame.
 *
 * NonMatching - not independently byte-diffed to a percentage yet (this
 * is a large, real-time gameplay tick, landed for real structure/call
 * order rather than chasing an exact score). Several still-unnamed
 * callees remain as `fn_` extern placeholders (see the list above);
 * `PlayerRecord`'s `+0x91` field (a per-player pad-slot index, distinct
 * from the 3 already-confirmed fields in `include/game/GameState.h`) is
 * not yet added to that struct.
 */
void MaybeUpdateLevelState(s32 elapsedFrames, void *stateEntry) {
    u8 *ctx = (u8 *) g_levelData;
    LevelSubStateFn *table = (LevelSubStateFn *) (lbl_80164760 + 0x14);
    s32 i;

    for (i = 0; i < elapsedFrames; i++) {
        s8 activeSlot;
        s32 flags;

        if (i > 0) {
            *(PadSlot **) (ctx + 0x2BC) = UpdatePadSystem(0);
        } else {
            *(PadSlot **) (ctx + 0x2BC) = g_padStatus;
        }
        *(PadSlot **) (ctx + 0x2C0) = UpdatePadSystem(1);

        if (ctx[0x8618] == 0) {
            fn_80066D40(0, 1, ctx);
            fn_8006E1CC(0, 1, ctx);
        }

        *(PadSlot **) (ctx + 0x2C4) = UpdatePadSystem(2);
        *(PadSlot **) (ctx + 0x2C8) = UpdatePadSystem(3);

        activeSlot = (s8) ctx[(s32) ctx[0xE] * 0xA0 + 0x91];

        if (ctx[0x8618] == 0) {
            BOOL skipDispatch;

            if (activeSlot == -1) {
                skipDispatch = FALSE;
            } else if ((((*(PadSlot **) (ctx + (s32) activeSlot * 4 + 0x2BC))->held) & 0x1600) == 0x1600) {
                skipDispatch = FALSE;
                g_resetButtonPressed = TRUE;
            } else {
                u8 state = ctx[0];
                skipDispatch = (state == 9 || state == 0xA || state == 5 || state == 7 || state == 8);
            }

            if (!skipDispatch) {
                PadSlot *activePad = (activeSlot == -1) ? NULL
                    : *(PadSlot **) (ctx + (s32) activeSlot * 4 + 0x2BC);
                s32 newState = table[ctx[0]](ctx, activePad, table, lbl_8029C9A0);

                if (newState >= 0 && newState != ctx[0]) {
                    ctx[1] = ctx[0];
                    ctx[0] = (u8) newState;
                    *(s8 *) (ctx + 2) = 0;
                    *(f32 *) (ctx + 0x70C) = lbl_8029C8D8;
                }

                if (ctx[0] != 8 && ctx[0] != 9) {
                    s32 j;

                    fn_8000FF20(ctx + 0x460, lbl_8029C9A0);

                    if (*(u32 *) (ctx + 4) & 0x40000000) {
                        f32 t = *(f32 *) (ctx + 0x384) - lbl_8029C9A4;
                        *(f32 *) (ctx + 0x384) = t;
                        if (t < lbl_8029C8D8) {
                            *(f32 *) (ctx + 0x384) = t + lbl_8029C8DC;
                        }
                    }

                    if (ctx[0x778] == 6) {
                        *(f32 *) (ctx + 0x8604) = *(f32 *) (ctx + 0x8604) + lbl_8029C9A0;
                        if (*(f32 *) (ctx + 0x8604) >= lbl_8029C90C) {
                            ctx[0x778] = 0;
                        }
                    }

                    fn_800AD144(g_actorManager, lbl_8029C9A0);
                    fn_8006CB7C(ctx + 0x808, lbl_8029C9A0);
                    fn_8008A758(ctx, g_actorManager);

                    {
                        s32 intPart;
                        f32 shadow = *(f32 *) (u8 *) g_actorManager * *(f32 *) (ctx + 0x2F4);
                        *(f32 *) (ctx + 0x860C) = -MaybeSplitFloatToInt(&intPart, shadow);
                    }

                    flags = 0;
                    for (j = 0; j < (s32) ctx[0xC]; j++) {
                        u8 *player = ctx + j * 0xA0;
                        s8 slot = (s8) player[0x91];
                        if (slot >= 0) {
                            flags |= *(s32 *) ((u8 *) (*(void **) (ctx + (s32) slot * 4 + 0x2BC)) + 8);
                        }
                    }
                    if (flags == 0) {
                        flags = *(s32 *) ((u8 *) (*(void **) (ctx + 0x2BC)) + 8);
                    }

                    {
                        s32 masked = flags & 0xFFFFF9FF;
                        if (flags & 0x100) {
                            masked |= 0x100;
                        }
                        if (flags & 0x200) {
                            masked |= 0x200;
                        }
                        fn_800BC998(masked, lbl_8029C9A0);
                    }
                }
            }
        } else {
            s32 j;
            void *activeRecord;

            flags = 0;
            for (j = 0; j < (s32) ctx[0xC]; j++) {
                u8 *player = ctx + j * 0xA0;
                s8 slot = (s8) player[0x91];
                if (slot >= 0) {
                    flags |= *(s32 *) ((u8 *) (*(void **) (ctx + (s32) slot * 4 + 0x2BC)) + 8);
                }
            }
            if (flags == 0) {
                flags = *(s32 *) ((u8 *) (*(void **) (ctx + 0x2BC)) + 8);
            }

            {
                s32 masked = flags & 0xFFFFF9FF;
                if (flags & 0x100) {
                    masked |= 0x100;
                }
                if (flags & 0x200) {
                    masked |= 0x200;
                }
                fn_800BC998(masked, lbl_8029C9A0);
            }

            activeRecord = *(void **) (ctx + (s32) activeSlot * 4 + 0x2BC);
            /* Real disasm passes `activeSlot * 4` here, not `activeSlot`
             * itself (the same register holding the +0x2BC byte offset
             * computed just above) - functionally identical either way
             * since MaybeGetLanguage ignores its argument entirely
             * (see game/GetLanguage.c), kept faithful to the raw bytes. */
            MaybeGetLanguage((s32) activeSlot * 4);

            if (ctx[0x8619] == 0 && (*(s32 *) ((u8 *) activeRecord + 8) & 0x1000)) {
                extern void Nop_800CD024(s32 a);  /* real body (game/ForwardVoidCallToGetDebugStateFlagByte.c)
                           takes no args - this generic wrapper still forwards a value
                           the same way as its unnamed-target siblings */

                ctx[0x8618] = 0;
                Nop_800CD024(0);
                fn_801400A0(lbl_80262520, 2, lbl_80164760 + 0xF0, lbl_80164760 + 0x100,
                    lbl_8029C8C0, lbl_8029C8C4);
                fn_80140098(lbl_80262520, 2);
            }
        }

        MaybeAdvanceGrowState(lbl_80262520, lbl_8029C9A0);
        MaybeAccumulateOptionalFloat(*(s32 *) (ctx + 0x85F4), lbl_8029C9A0);
        fn_8013F894(lbl_8029C068, lbl_8029C9A0);
    }

    fn_8013F7B8(lbl_8029C068, (((*(u16 *) ((u8 *) g_soundEngineState + 0x3E)) >> 2) & 1));

    if (ctx[0] >= 1 && ctx[0] < 5) {
        u8 *player = ctx + (s32) ctx[0xE] * 0xA0;
        *(s32 *) ((u8 *) g_actorManager + 0x28) = *(s32 *) (player + 0x24);
    } else {
        *(s32 *) ((u8 *) g_actorManager + 0x28) = 0;
    }

    fn_80062460();

    if (lbl_8029C048 == 0) {
        MaybeResetTextWindows();

        if (ctx[0] == 8) {
            MaybeSetTextRenderState();
            fn_800A0318(ctx);
        } else if (ctx[0] == 9) {
            MaybeSetTextRenderState();
            MaybeDrawBoundTextureQuad(ctx);
        } else {
            u8 *player;
            s32 j;

            fn_800ACD78(g_actorManager);
            fn_8008A620(ctx, g_actorManager);

            player = ctx;
            for (j = 0; j < (s32) ctx[0xC]; j++) {
                if ((s32) ctx[0xE] != j && player[0x15] != 0 && player[0x16] == 0
                        && (*(s32 *) (*(u8 **) (player + 0x24) + 0x10) & 0x40)) {
                    fn_80088198(ctx, j);
                }
                player += 0xA0;
            }

            if (*(u32 *) (ctx + 4) & 0x40000000) {
                void *trail = *(void **) (ctx + 0x480);
                f32 t;

                if (trail == NULL) {
                    trail = fn_8012F588(4, 0x200, 0x100);
                    *(void **) (ctx + 0x480) = trail;
                } else {
                    *(s32 *) ((u8 *) trail + 8) = 0;
                }

                if (*(u32 *) (ctx + 4) & 3) {
                    t = *(f32 *) (ctx + 0x450);
                    if (t < lbl_8029C8DC) {
                        t = t + lbl_8029C9A0;
                        if (t > lbl_8029C8DC) {
                            t = lbl_8029C8DC;
                        }
                        *(f32 *) (ctx + 0x450) = t;
                    }

                    if (*(u32 *) (ctx + 4) & 2) {
                        *(f32 *) (ctx + 0x440) = lbl_8029C8DC;
                        *(f32 *) (ctx + 0x444) = lbl_8029C8D8;
                        *(f32 *) (ctx + 0x448) = lbl_8029C8D8;
                        *(f32 *) (ctx + 0x44C) = lbl_8029C8DC;
                    } else {
                        *(f32 *) (ctx + 0x440) = lbl_8029C8D8;
                        *(f32 *) (ctx + 0x444) = lbl_8029C8DC;
                        *(f32 *) (ctx + 0x448) = lbl_8029C8D8;
                        *(f32 *) (ctx + 0x44C) = lbl_8029C8DC;
                    }
                } else {
                    t = *(f32 *) (ctx + 0x450);
                    if (t > lbl_8029C8D8) {
                        t = t - lbl_8029C9A0;
                        if (t < lbl_8029C8D8) {
                            t = lbl_8029C8D8;
                        }
                        *(f32 *) (ctx + 0x450) = t;
                    }
                }

                {
                    s32 packed;

                    if (*(f32 *) (ctx + 0x450) > lbl_8029C8D8) {
                        f32 in4[4];
                        f32 out4[4];

                        in4[0] = lbl_8029C8DC;
                        in4[1] = lbl_8029C8DC;
                        in4[2] = lbl_8029C8DC;
                        in4[3] = lbl_8029C8DC;
                        fn_80140FC4(out4, in4, ctx + 0x440);

                        /* Real Gekko paired-single quantized-store, undecodable
                         * by m2c (see kero_ps_math_asm_blocks memory): multiply
                         * out4[0..1] and out4[2..3] elementwise by
                         * g_colorQuantizeScale255[0..1], then quantize-store both pairs
                         * (GQR2, real format not modeled here) into 4
                         * consecutive bytes, read back as one packed s32. */
                        {
                            register f32 ps0, ps1, ps2;
                            register f32 *outVec = out4;
                            register f32 *scale = g_colorQuantizeScale255;
                            register u8 *dst = (u8 *) &packed;
                            asm {
                                psq_l ps2, 0(outVec), 0, 0
                                psq_l ps0, 0(scale), 0, 0
                                psq_l ps1, 8(outVec), 0, 0
                                ps_mul ps2, ps2, ps0
                                ps_mul ps1, ps1, ps0
                                psq_st ps2, 0(dst), 0, 2
                                psq_st ps1, 2(dst), 0, 2
                            }
                        }
                    } else {
                        packed = -1;
                    }

                    fn_8004E574(trail, ctx + 0x318, ctx + 0x354, ctx + 0x360, packed, lbl_8029C8DC);
                }
                fn_8003E8FC(ctx + 0x300, (*(u32 *) (ctx + 4) >> 1) & 1);
            }

            {
                void *cameraTarget = *(void **) (lbl_80262AD8 + 0x1C);

                if (cameraTarget != NULL && *(f32 *) (ctx + 0x2F4) >= lbl_8029C8C4) {
                    /* real canonical fn_8014257C (game/AxisAngleToMtx44.c) is a
                     * 4x4-matrix transform (Mtx44 dst, Mtx44 src) that reads
                     * well past 6 floats - this call site's own 6-float
                     * `rect` buffers can't be the same call target/shape as
                     * written; already flagged "not reconciled" above
                     * (NonMatching, purpose unconfirmed). Kept local rather
                     * than binding to the shared Mtx44 header, which would
                     * misrepresent this still-open discrepancy as resolved. */
                    extern void fn_8014257C(f32 *outRect6, f32 *inRect6);
                    f32 rectA[6];
                    f32 rectB[6];
                    f32 rectC[6];
                    f32 outVec[3];
                    f32 outRect[6];
                    void *actorObj;

                    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
                    MaybeGetViewportRect(rectA);
                    fn_80131F4C(1, rectB);

                    fn_8014257C(rectC, rectB);

                    outVec[0] = lbl_8029C8D8;
                    outVec[1] = lbl_8029C8F0;
                    outVec[2] = lbl_8029C8F4;
                    fn_801404E0(outVec, outVec, rectC, lbl_8029C8F0, lbl_8029C8D8);
                    *(f32 *) ((u8 *) cameraTarget + 0x38) = outVec[0];
                    *(f32 *) ((u8 *) cameraTarget + 0x3C) = outVec[1];
                    *(f32 *) ((u8 *) cameraTarget + 0x40) = outVec[2];

                    outRect[0] = lbl_8029C8F8;
                    outRect[1] = lbl_8029C8D8;
                    outRect[2] = lbl_8029C8FC;
                    outRect[3] = lbl_8029C8FC;
                    outRect[4] = rectA[4];
                    outRect[5] = rectA[5];

                    actorObj = *(void **) ((u8 *) g_actorManager + 0xC);
                    fn_80007774(rectA, actorObj, rectA[3], rectA[2], lbl_8029C8F8, lbl_8029C8D8,
                        lbl_8029C8F8 + lbl_8029C8FC, lbl_8029C8D8 + lbl_8029C8FC,
                        *(f32 *) ((u8 *) actorObj + 0x16C));
                    MaybeSetViewportRect(outRect, 0);
                    fn_80128568(*(void **) ((u8 *) g_actorManager + 0xC), cameraTarget,
                        *(s32 *) ((u8 *) g_actorManager + 0x4C), 0);
                    MaybeSetViewportRect(rectA, 0);
                }
            }

            MaybeSetTextRenderState();
            fn_8000E3A4(ctx);
            fn_80066AFC();
            fn_8006DEA4();

            if (ctx[0] == 7) {
                fn_8006B074(ctx + 0x808);
            }

            SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 0);
            fn_800BB32C();

            if (ctx[0] == 5) {
                fn_800BC8B8();
            }
        }

        if (lbl_80262520[0] != 0) {
            fn_8013FD1C(lbl_80262520);
        }

        if (ctx[0x8618] != 0) {
            fn_8000D988(ctx[0x861B], (s8) ctx[0x861A]);

            {
                u8 v = ctx[0x8619];
                fn_8000DA6C((u32) ((v | ~3) - ((u32) (v - 3) >> 1)) >> 31, (s8) ctx[0x861A], v);
            }

            if (ctx[0] != 9 && ctx[0] != 8) {
                fn_800BC8B8();
            }
        }

        MaybeRestoreRenderState();
        MaybeUpdateTextDisplay();
    }
}
