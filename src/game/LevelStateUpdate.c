#include <dolphin/types.h>
#include "game/ActorManager.h"
#include <dolphin/pad.h>
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/RenderPipelineState.h"
#include "game/GetLanguage.h"
#include "game/SaveSlotState.h"
#include "game/ScreenFadeOverlay.h"
#include "game/GetEndingStateByte.h"
#include "game/RenderEngine.h"
#include "game/FloatSplitUtil.h"

/* real 1st param is f32* (game/AccumulateOptionalFloat.c) - kept local
 * s32 since matching the real header's type changes this already-
 * matched function's generated code. */
extern void MaybeAccumulateOptionalFloat(s32 a, f32 dt);
#include "game/SetScreenFadeOverlayEasingType.h"
#include "game/DrawDebugHighlightRect.h"
#include "game/DrawFormattedLevelMessage.h"
#include "game/DrawIndexedLevelBox.h"
#include "game/fn_8000E3A4.h"
#include "game/UpdateSlotModeIntegrator.h"
#include "game/DrawChampionAimRibbon.h"
#include "game/DrawChampionTrailMarkerDecal.h"
#include "game/fn_80062460.h"
#include "game/DrawLevelTickQuad.h"
#include "game/MaybeTickChannelApproachValues.h"
#include "game/AccumulateLevelTickAndCStickDelta.h"
#include "game/DrawAttractModeThrowMarkerBoard.h"
#include "game/fn_8006CB7C.h"
#include "game/fn_8006DEA4.h"
#include "game/fn_8006E1CC.h"
#include "game/fn_80088198.h"
#include "game/DispatchPlayerSubObjectsByKind.h"
#include "game/CallPerEligiblePlayerSlot.h"
#include "game/MaybeDrawScrollingNameBannerPair.h"
#include "game/DrawChampionActorManagerFrame.h"
#include "game/TickChampionActorManagerFrame.h"
#include "game/fn_800BB32C.h"
#include "game/fn_800BC8B8.h"
#include "game/UpdateActivePadTriggerPopupRecords.h"
#include "game/fn_80128568.h"
#include "game/fn_8012F588.h"
#include "game/fn_80131F4C.h"
#include "game/DriveRumbleMotor.h"
#include "game/fn_8013F894.h"
#include "game/LerpScreenFadeOverlay.h"
#include "game/BuildRotationMatrices.h"
#include "game/TransformPoint.h"

extern PadSlot *g_padStatus;
extern BOOL g_resetButtonPressed;

/* real body has no args (game/ForwardVoidCallToGetSoundModeByte.c) -
 * this call site's own local extern below (with its own comment) declares
 * the real s32-arg signature it actually forwards; kept function-local
 * rather than mismatching the shared header. */
/* SetScreenFadeOverlayThresholds's real signature is the 10-arg shape in game/
 * SetScreenFadeOverlayThresholds.h (confirmed by 3 other call sites), but THIS call site's
 * own compiled bytes genuinely only set up 6 registers (r3/r4/r5/r6/
 * f1/f2, no r7/r8/f3/f4 at all - confirmed via ground-truth disasm),
 * even though its `mode`=2 matches one of the 10-arg callers' own mode
 * value. Real historical prototype mismatch from separate compilation,
 * not a bug - kept local. */
extern void SetScreenFadeOverlayThresholds(ScreenFadeOverlay *overlay, s32 mode, void *rect0, void *rect1, f32 w, f32 h);
 /* game/AccumulateOptionalFloat.c (real 1st param is f32*) */

extern u8 lbl_80164760[0x44]; /* real per-champion-state dispatch sub-table lives at +0x14, see below */
extern s32 lbl_80262AD8[]; /* .bss render-slot-handle array (640 s32 entries, 0xA00 bytes), the SAME array ActorEventHandlerCluster_*.c/game/ShopMenuGrid.c already established. RECONCILED 2026-09-04: direct disasm at this function's own real call site (0x8000cba4: `lis r3,lbl_80262AD8@ha; addi r3,r3,lbl_80262AD8@l; lwz r25,0x1c(r3)`) confirms it's a plain word load at a fixed +0x1C byte offset from the array base, no different from ShopMenuGrid.c's own `lbl_80262AD8[itemId+10]` pattern - since 0x1C/4 = 7, this is just `lbl_80262AD8[7]`'s bit pattern read back as a cached pointer. Not a separate struct/global; the "2 usages not reconciled" flag is resolved in favor of the single array type (still an open question for the superficially-similar g_ambientSoundChannelState in game/AmbientSoundChannel_2.c, not checked here). */
extern s32 g_frameUpdateSuspended;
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
 * @note Match: 76.84%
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
 * (`AccumulateLevelTickAndCStickDelta`/`fn_8006E1CC`, both called with `(0, 1, g_levelData)`).
 *
 * Reads the active player's slot (`g_levelData[g_levelData[0xE]*0xA0+0x91]`,
 * a per-player field not yet added to `PlayerRecord`) and, when no
 * message is pending, checks that player's pad for the reset combo
 * (`held & 0x1600 == 0x1600`, i.e. PAD_BUTTON_START | PAD_BUTTON_X |
 * PAD_BUTTON_B - same mask MainLoop's own reset-button check uses) or an
 * already-terminal state (5/7/8/9/0xA) to decide whether to
 * skip the per-state dispatch this frame. Otherwise dispatches through
 * the `LevelSubStateFn` table above by the current state byte, applies
 * any returned state transition (`ctx[1]=oldState`, `ctx[0]=newState`,
 * `ctx[2]=0`, `ctx[0x70C]=0.0f`), and - for every state except 8/9 - runs
 * the "live gameplay tick": a still-unnamed per-level timer
 * (`ctx+0x384`, decremented by `lbl_8029C9A4` with a `>= 0` floor-then-
 * "add back a tick" idiom when a 0x40000000 flag is set), a "state 6"
 * countdown at `ctx+0x778`/`ctx+0x8604` capped by `lbl_8029C90C`,
 * `TickChampionActorManagerFrame`/`MaybeTickChannelApproachValues`/`CallPerEligiblePlayerSlot` (actor-manager per-frame
 * ticks), a shadow-length-style computation via
 * `MaybeSplitFloatToInt` (real confirmed 2-arg signature - m2c's guessed
 * 3rd argument was a live-but-unused register from the preceding float
 * multiply, not a real parameter, the same "wrong call argument" class
 * this project has hit before) storing `-frac(actorManager[0]*ctx+0x2F4)`
 * into `ctx+0x860C`, and finally an OR of every active player's pad `trg`
 * bits (falling back to slot 0's own `trg` if every player's slot came up
 * empty) masked down to just bits 8/9 before being passed to the
 * still-unnamed `UpdateActivePadTriggerPopupRecords(flags, dt)`.
 *
 * When a message IS pending (`ctx+0x8618 != 0`), runs a lighter variant
 * of that same flag-OR + `UpdateActivePadTriggerPopupRecords` call, then calls `MaybeGetLanguage`
 * (return value unused - matches the identical "dead return, side effect
 * only" pattern documented on `src/game/DiscErrorMessage.c`) and, if the
 * active player's record has bit 0x1000 set in its own `+8` word and the
 * "message shown" flag (`ctx+0x8619`) is clear, clears the pending flag
 * and reconfigures the shared screen-fade overlay (`g_screenFadeOverlay`) via
 * `SetScreenFadeOverlayThresholds`/`SetScreenFadeOverlayEasingType` - the SAME overlay `InitLevelState` sets
 * up and `game/GameBoot.c` also drives.
 *
 * After the elapsed-frame loop: ticks `DriveRumbleMotor` with the sound
 * engine's own "sfx enabled" bit (`g_currentSaveSlot+0x3E` bit 2), sets
 * the actor manager's `+0x28` field to the active player's own `+0x24`
 * field once the state has advanced past 0 (else 0), and - unless the
 * project-wide frame-update-suspend flag (`g_frameUpdateSuspended`, see
 * game/MainLoop.c's own comment) is set - runs the draw
 * path: `MaybeResetTextWindows`, then a 3-way dispatch on the state byte
 * (8 -> `MaybeDrawScrollingNameBannerPair`; 9 -> `MaybeDrawBoundTextureQuad`; else -> the full
 * per-player draw loop plus an on-screen "trail" quantization block).
 *
 * `MaybeDrawScrollingNameBannerPair` itself (investigated 2026-09-05, still raw asm) is a
 * Champion-mode name-banner drawer: it calls MaybeGetLanguage() and indexes
 * the real NPC/rival roster table `lbl_80169974[lang][idx]` (see
 * game/sweep_data/sweep_data_801696EC.c's own comment there for the full
 * roster-content writeup) TWICE per call at 2 different struct-relative
 * indices, feeding each localized name string into a scrolling-text draw
 * call (0x8009a59c) with its own independent float scroll-offset animation
 * - i.e. it draws 2 simultaneous animated name banners (a tournament-bracket
 * "vs" style display). Not ported to C in this pass (~1092 bytes/273
 * instructions of scroll-animation float math plus 2 draw-call sites - a
 * real future decompile target).
 *
 * That "else" draw path's trail block hand-transcribes retail's own
 * undecoded Gekko paired-single math (m2c cannot decode `ps_mul`, see
 * `kero_ps_math_asm_blocks` memory): `LerpScreenFadeOverlay` fills a 4-float output
 * from a constant input (`lbl_8029C8DC` x4) and `ctx+0x440`, then 2
 * `psq_l`/`ps_mul`/`psq_st` pairs multiply that output elementwise by
 * `g_colorQuantizeScale255` (CONFIRMED = {255.0, 255.0}, the standard
 * UNORM8 color-channel scale - see this file's own extern comment) and
 * quantize-store it (GQR2, confirmed via the raw
 * `qr2` operand - the register's own real contents aren't set anywhere
 * in this function, presumably preconfigured elsewhere) into 4 packed
 * bytes read back as one `s32` and passed to `DrawChampionTrailMarkerDecal` (else -1 is
 * passed when `ctx+0x450` isn't past 0). The viewport/camera-billboard
 * glue (`MaybeGetViewportRect`/`fn_80131F4C`/`fn_8014257C`/`TransformPoint`/
 * `DrawDebugHighlightRect`/`fn_80128568`/`MaybeSetViewportRect`) is real-call-order
 * confirmed but its exact geometric purpose (a camera-relative UI
 * billboard rect, going by the actor-manager `+0xC`/`+0x4C` fields it
 * reads) is not. Of that group, `fn_8014257C` is now confirmed (via real
 * retail disasm at this exact call site, not just the name) to be the
 * SAME already-landed Mtx44 affine-invert from `game/AxisAngleToMtx44.c`
 * - `fn_80131F4C` writes a camera Mtx44 (not a 6-float rect, see the
 * call site's own comment below), which this inverts before the result
 * feeds `TransformPoint`. `lbl_80262AD8[7]` is read here and reinterpreted
 * as a cached pointer (RECONCILED 2026-09-04: same `s32[]` render-slot-handle
 * array every other real caller treats it as, confirmed via direct disasm
 * at this call site - see the extern's own comment above).
 *
 * Finishes by flushing the shared screen-fade overlay if dirty
 * (`DrawScreenFadeOverlay`), and - if a "result pending" flag (`ctx+0x8618`) is
 * set - formatting the pending message via `DrawFormattedLevelMessage`/`DrawIndexedLevelBox`
 * (both still-unnamed, real argument shapes confirmed via disasm) before
 * `MaybeRestoreRenderState`/`MaybeFinishFrameCopy` close the frame.
 *
 * NonMatching, verified via `tools/elfutil.py rawdiff` (obj/ retail vs
 * src/ ours): 549 real word-level differences (re-measured 2026-09-05 -
 * the "2248 bytes"/"0xd0 frame" numbers this comment used to cite are
 * stale; current real numbers are below) - essentially the entire body,
 * not a handful of register tie-breaks. Root cause confirmed via direct
 * disasm of both prologues, still real and still unfixed: retail
 * allocates a LARGER stack frame (`stwu r1,-0x110(r1)`, saving only
 * r25-r31) while this compile allocates an even BIGGER one
 * (`stwu r1,-0x120(r1)`, saving MORE registers still, r23-r31) - i.e.
 * this compile pushes MORE live state through callee-saved registers
 * than retail does, needing more stack space for their own save slots
 * despite retail keeping more state resident on the stack across this
 * function's many nested blocks. Tried and confirmed NOT the fix this
 * comment used to suggest: hoisting the viewport-rect block's locals
 * (`savedViewport`/`cameraMtx`/`invCameraMtx`/`cameraOffset`/
 * `billboardViewport`/`actorObj`) from their current block scope to
 * function scope has ZERO effect on the compiled prologue or diff count
 * (549 before and after, byte-identical rebuild) - their live range
 * inside that one already-tight block was already the deciding factor,
 * not their declaration scope. Every real call/global reference is still
 * confirmed present in the correct order (per the relocation-aware diff,
 * re-verified via a target/base relocation-set comparison - every
 * symbol retail references also appears somewhere in this compile's own
 * relocations, and vice versa), so this remains a structural register/
 * stack-allocation gap, not a logic error - a genuine future permuter/
 * structural-rewrite candidate, not a quick win. Several still-unnamed
 * callees remain as `fn_` extern placeholders (see the list above).
 * `PlayerRecord`'s `+0x91`/`+0x15`/`+0x16`/`+0x24` fields used above are
 * now added to that struct in `include/game/GameState.h`.
 */
void UpdateLevelState(s32 elapsedFrames, void *stateEntry) {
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
            AccumulateLevelTickAndCStickDelta(0, 1, ctx);
            fn_8006E1CC(0, 1, ctx);
        }

        *(PadSlot **) (ctx + 0x2C4) = UpdatePadSystem(2);
        *(PadSlot **) (ctx + 0x2C8) = UpdatePadSystem(3);

        activeSlot = ((PlayerRecord *) ctx)[ctx[0xE]].padSlotIndex;

        if (ctx[0x8618] == 0) {
            BOOL skipDispatch;

            if (activeSlot == -1) {
                skipDispatch = FALSE;
            } else if ((((*(PadSlot **) (ctx + (s32) activeSlot * 4 + 0x2BC))->held)
                        & (PAD_BUTTON_START | PAD_BUTTON_X | PAD_BUTTON_B))
                       == (PAD_BUTTON_START | PAD_BUTTON_X | PAD_BUTTON_B)) {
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

                    UpdateSlotModeIntegrator(ctx + 0x460, lbl_8029C9A0);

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

                    TickChampionActorManagerFrame((s32) g_actorManager, lbl_8029C9A0);
                    MaybeTickChannelApproachValues(ctx + 0x808, lbl_8029C9A0);
                    CallPerEligiblePlayerSlot(ctx, (s32) g_actorManager);

                    {
                        s32 intPart;
                        f32 shadow = g_actorManager->field0x00 * *(f32 *) (ctx + 0x2F4);
                        *(f32 *) (ctx + 0x860C) = -MaybeSplitFloatToInt(&intPart, shadow);
                    }

                    flags = 0;
                    for (j = 0; j < (s32) ctx[0xC]; j++) {
                        PlayerRecord *player = (PlayerRecord *) (ctx + j * 0xA0);
                        s8 slot = player->padSlotIndex;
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
                        UpdateActivePadTriggerPopupRecords(masked, lbl_8029C9A0);
                    }
                }
            }
        } else {
            s32 j;
            void *activeRecord;

            flags = 0;
            for (j = 0; j < (s32) ctx[0xC]; j++) {
                PlayerRecord *player = (PlayerRecord *) (ctx + j * 0xA0);
                s8 slot = player->padSlotIndex;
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
                UpdateActivePadTriggerPopupRecords(masked, lbl_8029C9A0);
            }

            activeRecord = *(void **) (ctx + (s32) activeSlot * 4 + 0x2BC);
            /* Real disasm passes `activeSlot * 4` here, not `activeSlot`
             * itself (the same register holding the +0x2BC byte offset
             * computed just above) - functionally identical either way
             * since MaybeGetLanguage ignores its argument entirely
             * (see game/GetLanguage.c), kept faithful to the raw bytes. */
            MaybeGetLanguage((s32) activeSlot * 4);

            if (ctx[0x8619] == 0 && (*(s32 *) ((u8 *) activeRecord + 8) & 0x1000)) {
                extern void Nop_800CD024(s32 a);  /* real body (game/ForwardVoidCallToGetSoundModeByte.c)
                           takes no args - this generic wrapper still forwards a value
                           the same way as its unnamed-target siblings */

                ctx[0x8618] = 0;
                Nop_800CD024(0);
                SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 2, lbl_80164760 + 0xF0, lbl_80164760 + 0x100,
                    lbl_8029C8C0, lbl_8029C8C4);
                SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 2);
            }
        }

        AdvanceScreenFadeOverlay(&g_screenFadeOverlay, lbl_8029C9A0);
        MaybeAccumulateOptionalFloat(*(s32 *) (ctx + 0x85F4), lbl_8029C9A0);
        fn_8013F894((void *) lbl_8029C068, lbl_8029C9A0);
    }

    DriveRumbleMotor((void *) lbl_8029C068, (((((SaveSlotData *) g_currentSaveSlot)->flags) >> 2) & 1));

    if (ctx[0] >= 1 && ctx[0] < 5) {
        PlayerRecord *player = (PlayerRecord *) (ctx + (s32) ctx[0xE] * 0xA0);
        g_actorManager->field0x28 = (s32) player->field0x24;
    } else {
        g_actorManager->field0x28 = 0;
    }

    fn_80062460();

    if (g_frameUpdateSuspended == 0) {
        MaybeResetTextWindows();

        if (ctx[0] == 8) {
            MaybeSetTextRenderState();
            MaybeDrawScrollingNameBannerPair(ctx);
        } else if (ctx[0] == 9) {
            MaybeSetTextRenderState();
            MaybeDrawBoundTextureQuad(ctx);
        } else {
            PlayerRecord *player;
            s32 j;

            DrawChampionActorManagerFrame((s32) g_actorManager);
            DispatchPlayerSubObjectsByKind(ctx, (s32) g_actorManager);

            player = (PlayerRecord *) ctx;
            for (j = 0; j < (s32) ctx[0xC]; j++) {
                if ((s32) ctx[0xE] != j && player->field0x15 != 0 && player->field0x16 == 0
                        && (*(s32 *) ((u8 *) player->field0x24 + 0x10) & 0x40)) {
                    fn_80088198(ctx, player->field0x24, j);
                }
                player++;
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
                        LerpScreenFadeOverlay(out4, in4, (f32 *) (ctx + 0x440), t);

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

                    DrawChampionTrailMarkerDecal(trail, ctx + 0x318, ctx + 0x354, ctx + 0x360, packed, lbl_8029C8DC);
                }
                DrawChampionAimRibbon(ctx + 0x300, (*(u32 *) (ctx + 4) >> 1) & 1);
            }

            {
                void *cameraTarget = (void *) lbl_80262AD8[7];

                if (cameraTarget != NULL && *(f32 *) (ctx + 0x2F4) >= lbl_8029C8C4) {
                    /* savedViewport/billboardViewport are real 6-float rects
                     * {x, y, width, height, nearZ, farZ} - the same field
                     * order MaybeGetViewportRect/MaybeSetViewportRect
                     * themselves use (confirmed in game/RenderEngine.c: they
                     * mirror a RenderState's own viewportX/Y/Width/Height/
                     * Near/Far fields 1:1 and pass them straight through to
                     * GXSetViewport in that same order).
                     *
                     * cameraMtx/invCameraMtx are NOT rects, despite an
                     * earlier pass here assuming the whole cluster was
                     * rect-shaped: the real retail `bl` at this exact call
                     * site (confirmed directly against orig/GKREB2's DOL
                     * bytes, independent of any symbol name) targets
                     * 0x8014257C - the SAME address as the already-landed,
                     * byte-identical (TRUE 100%) Mtx44 affine-invert in
                     * game/AxisAngleToMtx44.c. This is genuinely the same
                     * function, not a name collision - that file's "sole
                     * real caller" note was simply incomplete. Two more
                     * facts confirm it: the stack gap between fn_80131F4C's
                     * output buffer and this call's dst buffer is exactly
                     * 0x40 bytes (sizeof(Mtx44), not a 6-float/0x18-byte
                     * rect), and the very next call (TransformPoint, see
                     * that file's own comment - this file's stale 5-arg
                     * extern for the same symbol was never independently
                     * re-verified until now) reads this dst buffer as its
                     * `mtx` argument. So: fn_80131F4C writes some kind of
                     * camera Mtx44 (mode 1, itself still unnamed/unclaimed),
                     * fn_8014257C inverts it, and TransformPoint uses the
                     * inverse to move cameraOffset into camera space. */
                    f32 savedViewport[6];      /* full-screen viewport, saved here and restored at the end */
                    Mtx44 cameraMtx;            /* fn_80131F4C's raw output camera matrix */
                    Mtx44 invCameraMtx;         /* cameraMtx after fn_8014257C's affine invert */
                    f32 cameraOffset[3];        /* billboard position offset applied to cameraTarget's +0x38/+0x3C/+0x40 (x/y/z) */
                    f32 billboardViewport[6];   /* a small corner sub-viewport for the billboard, reusing savedViewport's own near/far */
                    void *actorObj;

                    SetRenderOption(RENDER_OPTION_LIGHTING_ENABLED, 0);
                    MaybeGetViewportRect(savedViewport);
                    fn_80131F4C(1, cameraMtx);
                    fn_8014257C(invCameraMtx, cameraMtx);

                    cameraOffset[0] = lbl_8029C8D8;
                    cameraOffset[1] = lbl_8029C8F0;
                    cameraOffset[2] = lbl_8029C8F4;
                    TransformPoint(cameraOffset, cameraOffset, invCameraMtx);
                    *(f32 *) ((u8 *) cameraTarget + 0x38) = cameraOffset[0];
                    *(f32 *) ((u8 *) cameraTarget + 0x3C) = cameraOffset[1];
                    *(f32 *) ((u8 *) cameraTarget + 0x40) = cameraOffset[2];

                    billboardViewport[0] = lbl_8029C8F8;
                    billboardViewport[1] = lbl_8029C8D8;
                    billboardViewport[2] = lbl_8029C8FC;
                    billboardViewport[3] = lbl_8029C8FC;
                    billboardViewport[4] = savedViewport[4];
                    billboardViewport[5] = savedViewport[5];

                    actorObj = g_actorManager->primaryWidget;
                    DrawDebugHighlightRect(savedViewport, actorObj, savedViewport[3], savedViewport[2], lbl_8029C8F8, lbl_8029C8D8,
                        lbl_8029C8F8 + lbl_8029C8FC, lbl_8029C8D8 + lbl_8029C8FC,
                        *(f32 *) ((u8 *) actorObj + 0x16C));
                    MaybeSetViewportRect(billboardViewport, 0);
                    fn_80128568(g_actorManager->primaryWidget, cameraTarget,
                        (s32) g_actorManager->shapeTable, 0);
                    MaybeSetViewportRect(savedViewport, 0);
                }
            }

            MaybeSetTextRenderState();
            fn_8000E3A4(ctx);
            DrawLevelTickQuad();
            fn_8006DEA4();

            if (ctx[0] == 7) {
                DrawAttractModeThrowMarkerBoard(ctx + 0x808);
            }

            SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 0);
            fn_800BB32C();

            if (ctx[0] == 5) {
                fn_800BC8B8();
            }
        }

        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            DrawScreenFadeOverlay(&g_screenFadeOverlay);
        }

        if (ctx[0x8618] != 0) {
            DrawFormattedLevelMessage(ctx[0x861B], (s8) ctx[0x861A]);

            {
                u8 v = ctx[0x8619];
                DrawIndexedLevelBox((u32) ((v | ~3) - ((u32) (v - 3) >> 1)) >> 31, (s8) ctx[0x861A], v);
            }

            if (ctx[0] != 9 && ctx[0] != 8) {
                fn_800BC8B8();
            }
        }

        MaybeRestoreRenderState();
        MaybeFinishFrameCopy();
    }
}
