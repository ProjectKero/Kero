#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/ActorManager.h"
#include "m2c_macros.h"
#include "game/GameHeap.h"
#include "game/CalcProjectileRange.h"
#include "game/SinCosPoly.h"
#include "game/GetMessageTexCacheSlot.h"
#include "game/fn_80006AA4.h"
#include "game/fn_800224DC.h"
#include "game/fn_80041A14.h"
#include "game/ScaleRecord.h"
#include "game/fn_800A2114.h"
#include "game/fn_800ABF8C.h"
#include "game/SetupVec3AddPairedSingle.h"
#include "game/SwitchAnimChannel.h"
#include "game/SetAnimChannelNodeFlag.h"
#include "game/fn_8012F588.h"
#include "game/fn_80134D70.h"
#include "game/fn_80141044.h"
#include "game/FreeIndexedElementArray.h"
#include "game/ComputeDistanceHelpers.h"
#include "game/ActorManagerViewportWidgetHelpers.h"
#include "game/fn_80008FAC.h"
#include "game/fn_80041610.h"
#include "game/fn_800BDAA8.h"
#include "game/RunTypeDispatchTableLoop.h"
#include "game/ResolvedCourseHandle.h"
#include "game/fn_800111F4.h"
#include "game/fn_8000B680.h"
#include "game/MaybeSetTargetIdAndFlag.h"

#if defined(__MWERKS__)
#define ASM asm
#else
#define ASM
#endif
#include <dolphin/pad.h>
#include "game/GameSystem.h"
#include "game/RenderPipelineState.h"
#include "game/GetLanguage.h"
#include "game/SaveSlotState.h"
#include "game/ScreenFadeOverlay.h"
#include "game/GetEndingStateByte.h"
#include "game/RenderEngine.h"
#include "game/FloatSplitUtil.h"

#include "game/AccumulateOptionalFloat.h"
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
#include "game/TickChannelApproachValues.h"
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
#include "game/DrawActiveWidgetRecords.h"
#include "game/fn_800BC8B8.h"
#include "game/UpdateActivePadTriggerPopupRecords.h"
#include "game/fn_80128568.h"
#include "game/fn_80131F4C.h"
#include "game/DriveRumbleMotor.h"
#include "game/fn_8013F894.h"
#include "game/LerpScreenFadeOverlay.h"
#include "game/BuildRotationMatrices.h"
#include "game/TransformPoint.h"
#include "game/ConditionalHeapFree2.h"
#include "game/MaybeReleaseObjectPoolNodes.h"
#include "game/LevelExitDebugFlagAndSoundThunks.h"
#include "game/ResetLevelExitGlobals.h"
#include "game/fn_800101E4.h"
#include "game/fn_8006D49C.h"
#include "game/fn_8008A5BC.h"
#include "game/MaybeResetActorManager.h"
#include "game/FreeAllWidgetRecords.h"
#include "game/fn_800BC7EC.h"
#include "game/fn_8013FC1C.h"
#include "game/StopAmbientTrack.h"


/* Real symbol found via ComputeDistanceHelpers.c/Vec3NormalizeH.c. */
/* Real 2-arg call shape confirmed via all 3 of this function's own call
 * sites (a field value + a constant 1 flag) - no other project-wide
 * caller exists yet to cross-check. */
/* Real 4th-GPR-arg call shape - the 2nd arg register genuinely holds a
 * dead/reused value at this call site (g_resolvedCourseHandle's own
 * hazardSoundSlot field, left over from the preceding `fn_80134D70` block
 * above), not a
 * freshly-computed real parameter; passed as 0 here (known non-byte-
 * exact residual). See game/MaybeUpdateWobbleSpring.c for this same
 * callee's other established 4-arg call shape. */
extern void fn_80134C74(s32 a, s32 b, s32 c, s32 d);



extern s32 g_gameStateFlags;


extern s16 g_nextGameStateIndex;


extern const f32 kRsqrtNRCoeffs;


extern u8 lbl_80164830[]; /* real array shape/size unconfirmed */
extern f32 lbl_8016900C[]; /* real array shape/size unconfirmed */
extern void *lbl_8029A810;


extern f32 lbl_8029C8C8;


extern f32 lbl_8029C8CC;


extern f32 lbl_8029C8D0;


extern f32 lbl_8029C8D8; /* 0.0f */
extern f32 lbl_8029C8DC; /* 1.0f */


extern f32 lbl_8029C900;


extern f32 lbl_8029C920;


extern f32 lbl_8029C924;


extern f32 lbl_8029C928;


extern f32 lbl_8029C950;


extern f32 lbl_8029C96C;


extern f32 lbl_8029C99C;


extern PadSlot *g_padStatus;


extern BOOL g_resetButtonPressed;



/* real body has no args (game/ForwardVoidCallToGetSoundModeByte.c) -
 * this call site's own local extern below (with its own comment) declares
 * the real s32-arg signature it actually forwards; kept function-local
 * rather than mismatching the shared header. */
/* This call site's own compiled bytes genuinely only set up 6 registers
 * (r3/r4/r5/r6/f1/f2, no r7/r8/f3/f4 at all - confirmed via ground-truth
 * disasm), the same real reduced call shape as game/StrokePlayLevelState.c's
 * own - uses the real, properly-named
 * game/SetScreenFadeOverlayThresholds_6arg.h header for it (a distinct
 * function name from the real 10-arg game/SetScreenFadeOverlayThresholds.h,
 * not a same-named local override with a different arity). */
#include "game/SetScreenFadeOverlayThresholds_6arg.h"

extern u8 lbl_80164760[0x44]; /* real per-champion-state dispatch sub-table lives at +0x14, see below */
extern ScreenFadeOverlayColor lbl_80164850; /* real neighbor .data object, == lbl_80164760+0xF0 - Champion's own fade-color-start RGBA color (real f32 r,g,b,a per game/ScreenFadeOverlay.h's own ScreenFadeOverlayColor; SetScreenFadeOverlayThresholds.c's local Quad{s32...} type is just a same-width bit-copy convenience, not the real semantic type) */
extern ScreenFadeOverlayColor lbl_80164860; /* == lbl_80164760+0x100, fade-color-end RGBA color */

/* g_renderSlotHandleTable (the .bss render-slot-handle array, 640 s32
 * entries, 0xA00 bytes, the SAME array ActorEventHandlerCluster_*.c/
 * game/ShopMenuGrid.c already established) has a genuine cross-TU type
 * disagreement between this file's 2 real TUs: UpdateLevelState's own real
 * TU views it as `s32[]` (RECONCILED 2026-09-04: direct disasm at its own
 * real call site, 0x8000cba4: `lis r3,g_renderSlotHandleTable@ha; addi
 * r3,r3,g_renderSlotHandleTable@l; lwz r25,0x1c(r3)`, confirms a plain word
 * load at a fixed +0x1C byte offset from the array base, no different from
 * ShopMenuGrid.c's own `g_renderSlotHandleTable[itemId+10]` pattern - since
 * 0x1C/4 = 7, this is just `g_renderSlotHandleTable[7]`'s bit pattern read
 * back as a cached pointer), while SetupLevelStateTurn's own real TU views
 * it as a raw `void *` base with a +0x18/+0x14 byte offset read instead.
 * MWCC hard-errors on a block-scope extern that redeclares a visible
 * file-scope one with a different type, so neither declaration is kept at
 * file scope here - each function below carries its own function-local
 * extern with its own real type. */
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



extern s32 g_textClearColor;

/**
 * @note Address: 0x8000BAFC
 * @note Size: 0xA0C
 * @note Match: 74.26% (fuzzy)
 *
 * Real level-state-machine helper - only runs its large body while
 * `arg0->2 == 0` (a "state just changed" gate); the trailing check
 * (`arg1 == NULL || arg0->1 != 1 || arg1->8 & 0x100`) always returns 1.
 * On entry: frees `arg0->0x7B0` if allocated, and if `arg0->0xD ==
 * arg0->0xC` (all "slots"/players finished?) transitions to game state 9
 * and returns early. Otherwise: if `arg0->4` has any of the
 * 0x10400000 bits set (a "round/hole just finished" condition), advances
 * to the next active slot (searching forward from `arg0->0xE + 1`,
 * wrapping via `arg0->0xC`, skipping slots whose own +0x16 byte is 0),
 * updates several per-slot timing/caption fields, and (if the new active
 * slot's own animation state was 6) starts a caption-hide-then-show
 * sequence via `fn_80006AA4`. Then re-flags every OTHER slot's own
 * render-state bits (`0xDFFFFFBF` clear on the active slot's 4 child
 * pointers, `0x20000040` set on every other slot's own 4 child pointers)
 * and, for the newly active slot, sets up a targeting reticle/marker
 * texture (`fn_8000B680`, `MaybeSetTargetIdAndFlag`, `fn_800224DC`,
 * `SetAnimChannelNodeFlag`/`SwitchAnimChannel`) and its own aim-preview trail render state
 * (`fn_80140E6C`/`fn_800ABF8C`/`fn_800BDA6C`/`SetupVec3AddPairedSingle`/
 * `fn_800BDAA8` - same aim-preview subsystem as game/DrawChampionAimRibbon.c).
 * Finally computes a ballistic "power" value (`arg0->0x300`): base range
 * via `CalcProjectileRange`, refined against the real target distance
 * (`ComputeXZDistance`) using `SinCosPoly` and a 3-iteration
 * high-precision paired-single rsqrt refine (same `kRsqrtNRCoeffs`
 * idiom as game/fn_8004ADBC.c) when the unadjusted range overshoots,
 * clamped against a stored max (`arg0->0x304`) unless a "free aim" flag
 * (`arg0->4 & 1`) is set, in which case an alternate power-search loop
 * (`fn_80041610`, capped by `arg0->0x37C`) nudges the aim angle down by
 * `lbl_8029C928` per iteration instead.
 *
 * Confirmed via m2c (build/GKREB2/asm/auto_01_8000B680_text.s) plus
 * ground-truth disasm of the 3 paired-single blocks m2c can't decode
 * (`fn_800ABF8C`'s dead 2-vector paired-single scale/store, the
 * `ComputeXZDistance` delta-vector subtraction, and the final rsqrt
 * refine). Several already-established headers project-wide had a
 * mismatched arity for this function's own real call sites
 * (`fn_800ABF8C`/`fn_80041A14`/`fn_80134D70`/`fn_800111F4`/
 * `SetAnimChannelNodeFlag`) - this file follows the REAL confirmed-shorter/longer
 * signature at each of those, not m2c's own per-call-site guess.
 * `fn_8000B680` (the function physically preceding this one in the same
 * dtk auto blob) is a separate, still-undecompiled function - not
 * touched by this pass. `arg1` is only used for the final always-1
 * return path; real struct shapes for `arg0`/the per-slot player record
 * kept as raw M2C_FIELD offset casts, not independently confirmed.
 * NonMatching first pass - not chased to byte parity given this
 * function's size. See game/MaybeUpdateCourseSelectHintSubmenu.c for
 * the `lbl_80262718` extern-type bug this file shares with several
 * siblings (a stray `void *` instead of the real `u8[0x3C0]` array).
 */
s32 SetupLevelStateTurn(void *arg0, void *arg1) {
    u16 sp1C;
    f32 sp10[4];
    f32 sp8, spC;
    s32 var_r4, var_r5, var_r6, var_r22, var_r28;
    u8 var_r5_2;
    void *var_r3, *var_r27;

    ActorManager *actorManager = g_actorManager;

    if ((u8) M2C_FIELD(arg0, u8 *, 2) == 0) {
        void *tmp = M2C_FIELD(arg0, void **, 0x7B0);
        if (tmp != NULL) {
            GameHeapFree(tmp);
            M2C_FIELD(arg0, void **, 0x7B0) = NULL;
        }
        if ((u8) M2C_FIELD(arg0, u8 *, 0xD) == (u8) M2C_FIELD(arg0, u8 *, 0xC)) {
            g_nextGameStateIndex = 9;
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            return -1;
        }
        M2C_FIELD(arg0, s32 *, 8) = 0;
        if (M2C_FIELD(arg0, s32 *, 4) & 0x10400000) {
            void *slotRec;

            fn_800A2114(M2C_FIELD(arg0, ScaleRecord **, 0x85F4), 0, 0);
            M2C_FIELD(arg0, s8 *, 0x778) = 6;
            M2C_FIELD(arg0, f32 *, 0x8604) = (f32) lbl_8029C8D8;
            if (M2C_FIELD(arg0, s32 *, 4) & 0x20) {
                void *dst = M2C_FIELD((u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 0xE) * 0xA0), void **, 0x24);
                M2C_FIELD(dst, s32 *, 0x38) = (s32) M2C_FIELD(arg0, s32 *, 0x780);
                M2C_FIELD(dst, s32 *, 0x3C) = (s32) M2C_FIELD(arg0, s32 *, 0x784);
                M2C_FIELD(dst, s32 *, 0x40) = (s32) M2C_FIELD(arg0, s32 *, 0x788);
                M2C_FIELD(dst, s32 *, 0x44) = (s32) M2C_FIELD(arg0, s32 *, 0x78C);
                M2C_FIELD(dst, s32 *, 0x48) = (s32) M2C_FIELD(arg0, s32 *, 0x790);
                M2C_FIELD(dst, s32 *, 0x4C) = (s32) M2C_FIELD(arg0, s32 *, 0x794);
                M2C_FIELD(dst, s32 *, 0x50) = (s32) M2C_FIELD(arg0, s32 *, 0x798);
                M2C_FIELD(dst, s32 *, 0x54) = (s32) M2C_FIELD(arg0, s32 *, 0x79C);
                M2C_FIELD(dst, s32 *, 0x58) = (s32) M2C_FIELD(arg0, s32 *, 0x7A0);
                M2C_FIELD(dst, s32 *, 0x5C) = (s32) M2C_FIELD(arg0, s32 *, 0x7A4);
                M2C_FIELD(dst, s32 *, 0x60) = (s32) M2C_FIELD(arg0, s32 *, 0x7A8);
                M2C_FIELD(dst, s32 *, 0x64) = (s32) M2C_FIELD(arg0, s32 *, 0x7AC);
            }
            fn_80008FAC(arg0, M2C_FIELD(arg0, u8 *, 0xE));
            if (!(M2C_FIELD(arg0, s32 *, 4) & 0x400000)) {
                M2C_FIELD(arg0, u8 *, 0xF) = (u8) (M2C_FIELD(arg0, u8 *, 0xF) + 1);
                if ((u8) M2C_FIELD(arg0, u8 *, 0xC) > 1U) {
                    var_r6 = 0;
                    var_r5 = M2C_FIELD(arg0, u8 *, 0xE) + 1;
                    M2C_FIELD(arg0, u8 *, 0x77A) = 0U;
                    for (;;) {
                        u8 count = M2C_FIELD(arg0, u8 *, 0xC);
                        if (var_r6 >= (s32) count) {
                            var_r5 = 0;
                            break;
                        }
                        if (var_r5 >= (s32) count) {
                            var_r5 -= count;
                            M2C_FIELD(arg0, u8 *, 0x77A) = 1U;
                        }
                        if ((u8) M2C_FIELD((u8 *) arg0 + (var_r5 * 0xA0), u8 *, 0x16) != 0) {
                            break;
                        }
                        var_r6 += 1;
                        var_r5 += 1;
                    }
                } else {
                    M2C_FIELD(arg0, u8 *, 0x77A) = 1U;
                    var_r5 = 0;
                }
                M2C_FIELD(arg0, u8 *, 0xE) = (u8) var_r5;
            }
            M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) & 0xED9FC11F);
            if ((u8) M2C_FIELD(arg0, u8 *, 0x77A) != 0) {
                if ((u8) M2C_FIELD(arg0, u8 *, 0xD) == 0) {
                    M2C_FIELD(arg0, u16 *, 0x2CC) = 0x3E8U;
                } else {
                    u16 t = M2C_FIELD(arg0, u16 *, 0x2CC);
                    if (t > 0x3E8U) {
                        M2C_FIELD(arg0, u16 *, 0x2CC) = 0x384U;
                    } else {
                        M2C_FIELD(arg0, u16 *, 0x2CC) = (u16) (t - 0x64);
                    }
                    M2C_FIELD(arg0, u8 *, 0x803) = (u8) (M2C_FIELD(arg0, u8 *, 0x803) + 1);
                }
            }
            M2C_FIELD(arg0, s8 *, 0x77B) = 0;
            slotRec = (u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 0xE) * 0xA0) + 0x14;
            {
                u8 anim = M2C_FIELD(slotRec, u8 *, 0x80);
                if ((s8) anim > 0) {
                    M2C_FIELD(slotRec, u8 *, 0x80) = 0U;
                    M2C_FIELD(slotRec, s8 *, 0x76) = (s8) anim;
                    M2C_FIELD(slotRec, s8 *, 0x77) = 6;
                    fn_80006AA4(0);
                }
            }
            if ((u8) M2C_FIELD(slotRec, u8 *, 0x7E) != 0) {
                M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) | 0x200000);
                M2C_FIELD(slotRec, u8 *, 0x7E) = 0U;
            }
            if (g_resolvedCourseHandle.hazardSoundSlot != 0) {
                fn_80134D70((s32) actorManager->eventRecords, g_resolvedCourseHandle.hazardSoundSlot, NULL, M2C_FIELD(arg0, u8 *, 0xF));
            }
            if (((s8) M2C_FIELD(slotRec, u8 *, 0x7D) == -1) && ((s32) M2C_FIELD(slotRec, s32 *, 0x88) != -1)) {
                fn_80134C74((s32) actorManager->eventRecords, 0, M2C_FIELD(arg0, u8 *, 0xE), M2C_FIELD(slotRec, u8 *, 3));
            }
            if ((u16) M2C_FIELD(M2C_FIELD(slotRec, void **, 0x10), void **, 0x74) != 0 &&
                (u16) M2C_FIELD(M2C_FIELD(M2C_FIELD(slotRec, void **, 0x10), void **, 0x74), u16 *, 0x78) == 0xC) {
                M2C_FIELD(slotRec, s8 *, 0x67) = 3;
            }
        } else {
            fn_80008FAC(arg0, M2C_FIELD(arg0, u8 *, 0xE));
        }

        var_r3 = (u8 *) arg0 + 0x14;
        var_r4 = 0;
        M2C_FIELD(arg0, f32 *, 0x710) = (f32) ((lbl_8029C950 * fn_80141044()) + lbl_8029C99C);
        while (var_r4 < (s32) M2C_FIELD(arg0, u8 *, 0xC)) {
            s32 mask = (var_r4 == (s32) M2C_FIELD(arg0, u8 *, 0xE)) ? 0xDFFFFFBF : (0x20000000 | 0x40);
            s32 apply = (var_r4 == (s32) M2C_FIELD(arg0, u8 *, 0xE)) ? 0 : 1;
            void *c1 = M2C_FIELD(var_r3, void **, 4);
            void *c2 = M2C_FIELD(var_r3, void **, 8);
            void *c3 = M2C_FIELD(var_r3, void **, 0xC);
            void *c4 = M2C_FIELD(var_r3, void **, 0x10);

            if (apply) {
                M2C_FIELD(c1, s32 *, 0x10) = (s32) (M2C_FIELD(c1, s32 *, 0x10) | mask);
                if (c2 != NULL) M2C_FIELD(c2, s32 *, 0x10) = (s32) (M2C_FIELD(c2, s32 *, 0x10) | mask);
                if (c3 != NULL) M2C_FIELD(c3, s32 *, 0x10) = (s32) (M2C_FIELD(c3, s32 *, 0x10) | mask);
                M2C_FIELD(c4, s32 *, 0x10) = (s32) (M2C_FIELD(c4, s32 *, 0x10) | mask);
            } else {
                M2C_FIELD(c1, s32 *, 0x10) = (s32) (M2C_FIELD(c1, s32 *, 0x10) & mask);
                if (c2 != NULL) M2C_FIELD(c2, s32 *, 0x10) = (s32) (M2C_FIELD(c2, s32 *, 0x10) & mask);
                if (c3 != NULL) M2C_FIELD(c3, s32 *, 0x10) = (s32) (M2C_FIELD(c3, s32 *, 0x10) & mask);
                M2C_FIELD(c4, s32 *, 0x10) = (s32) (M2C_FIELD(c4, s32 *, 0x10) & mask);
            }
            {
                void *c5 = M2C_FIELD(var_r3, void **, 0x14);
                if (apply) {
                    M2C_FIELD(c5, s32 *, 0x10) = (s32) (M2C_FIELD(c5, s32 *, 0x10) | mask);
                } else {
                    M2C_FIELD(c5, s32 *, 0x10) = (s32) (M2C_FIELD(c5, s32 *, 0x10) & mask);
                }
            }
            var_r4 += 1;
            var_r3 = (u8 *) var_r3 + 0xA0;
        }

        {
            /* Real cross-TU type mismatch (see this file's own top comment
             * on g_renderSlotHandleTable): this function's own retail TU
             * views the global as a raw void* base with a byte offset
             * read, not the s32[] array UpdateLevelState/ExitLevelState
             * use - kept function-local rather than mismatching them. */
            extern void *g_renderSlotHandleTable; /* real struct shape unconfirmed, +0x18/+0x14 read */
            void *rec = (u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 0xE) * 0xA0) + 0x14;
            void *anim;

            M2C_FIELD(rec, u8 *, 0) = (u8) M2C_FIELD(rec, u8 *, 1);
            anim = M2C_FIELD(rec, void **, 0x10);
            if ((u16) M2C_FIELD(M2C_FIELD(anim, void **, 0x74), u16 *, 0x78) == 0xB) {
                M2C_FIELD(rec, u8 *, 0x67) = (u8) M2C_FIELD(rec, u8 *, 0);
                M2C_FIELD(rec, u8 *, 0x70) = (u8) M2C_FIELD(rec, u8 *, 0x67);
            } else {
                M2C_FIELD(rec, u8 *, 0x70) = 3U;
            }
            M2C_FIELD(M2C_FIELD(anim, void **, 0x74), void **, 0x118) = (u8 *) rec + 0x40;

            var_r5_2 = M2C_FIELD(arg0, u8 *, 0x803);
            if (M2C_FIELD(g_renderSlotHandleTable, void **, 0x18) != NULL) {
                void *entry = M2C_FIELD(g_renderSlotHandleTable, void **, 0x18);
                void *base = M2C_FIELD((u8 *) actorManager->shapeTable + (M2C_FIELD(entry, u16 *, 0x14) * 8), void **, 8);
                s32 slot5 = var_r5_2;

                var_r27 = (u8 *) base + 0x20;
                if (slot5 > 7) {
                    slot5 = 7;
                }
                var_r28 = 0;
                {
                    u8 *src = lbl_80164830 + (slot5 * 4);
                    while (var_r28 < (s32) M2C_FIELD(base, u16 *, 0xE)) {
                        void *slotTex = GetMessageTexCacheSlot(M2C_FIELD(lbl_8029A810, void **, 0x1168), M2C_FIELD(var_r27, u16 *, 0xE));
                        var_r28 += 1;
                        M2C_FIELD(slotTex, u8 *, 0) = src[0];
                        M2C_FIELD(slotTex, u8 *, 1) = src[1];
                        M2C_FIELD(slotTex, u8 *, 2) = src[2];
                        var_r27 = (u8 *) var_r27 + M2C_FIELD(var_r27, s32 *, 0x20);
                    }
                }
            }

            {
                s32 flags = M2C_FIELD(arg0, s32 *, 4);
                M2C_FIELD(arg0, s32 *, 4) = (s32) (flags & 0xBFFFFFFC);
                fn_800111F4(M2C_FIELD(rec, s32 *, 4), 1);
                if ((u32) M2C_FIELD(rec, u32 *, 8) != 0U) {
                    fn_800111F4(M2C_FIELD(rec, s32 *, 8), 1);
                }
                if ((u32) M2C_FIELD(rec, u32 *, 0xC) != 0U) {
                    fn_800111F4(M2C_FIELD(rec, s32 *, 0xC), 1);
                }
            }

            {
                void *rec2 = (u8 *) arg0 + (M2C_FIELD(arg0, u8 *, 0xE) * 0xA0) + 0x14;
                Actor *childA = M2C_FIELD(rec2, Actor **, 0x10);
                void *childB = M2C_FIELD(rec2, void **, 0x14);
                void *actorLink;

                if (!(M2C_FIELD(arg0, s32 *, 4) & 1)) {
                    fn_8000B680(rec2, childA, childB);
                    M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) & 0xDFFFFFBF);
                    MaybeSetTargetIdAndFlag(childB, 0);
                    fn_800224DC(childA, 1);
                    if ((u8) M2C_FIELD(rec2, u8 *, 3) == 0xA) {
                        SetAnimChannelNodeFlag(M2C_FIELD(rec2, void **, 4), 5, 1);
                        SetAnimChannelNodeFlag(M2C_FIELD(rec2, void **, 8), 5, 0);
                    }
                } else {
                    fn_8000B680(rec2, childA, NULL);
                    M2C_FIELD(childB, s32 *, 0x10) = (s32) (M2C_FIELD(childB, s32 *, 0x10) | 0x20000000 | 0x40);
                    fn_800224DC(childA, 1);
                    SwitchAnimChannel(childA, 0);
                    if ((u8) M2C_FIELD(rec2, u8 *, 3) == 0xA) {
                        SetAnimChannelNodeFlag(M2C_FIELD(rec2, void **, 4), 5, 0);
                        SetAnimChannelNodeFlag(M2C_FIELD(rec2, void **, 8), 5, 1);
                    }
                }

                actorLink = M2C_FIELD(anim, void **, 0x74);
                M2C_FIELD(arg0, s32 *, 0x318) = M2C_FIELD(actorLink, s32 *, 0x38);
                M2C_FIELD(arg0, f32 *, 0x31C) = (f32) M2C_FIELD(actorLink, f32 *, 0x3C);
                M2C_FIELD(arg0, s32 *, 0x320) = (s32) M2C_FIELD(actorLink, s32 *, 0x40);
                M2C_FIELD(arg0, f32 *, 0x324) = M2C_FIELD(actorLink, f32 *, 0x5C);
                M2C_FIELD(arg0, f32 *, 0x328) = (f32) lbl_8029C8D8;
                M2C_FIELD(arg0, f32 *, 0x32C) = (f32) M2C_FIELD(actorLink, f32 *, 0x64);
                fn_80140E6C((u8 *) arg0 + 0x324, M2C_FIELD(actorLink, s32 *, 0x38), M2C_FIELD(actorLink, f32 *, 0x5C));

                /* Real Gekko paired-single scale of 2 Vec2-shaped fields
                 * (0x2E8/0x2EC, 0x2F0/0x2F4) by a scalar derived from
                 * `lbl_8029C8C8 * arg0->0x2F4`, storing to 0x330/0x338 -
                 * hand-transcribed from disasm (m2c cannot decode
                 * ps_muls0). Confirmed via fn_800ABF8C's own real 2-arg
                 * signature (game/fn_800ABF8C.h) that neither scaled
                 * value is actually passed as a call argument - this
                 * store is a genuine side effect the caller relies on
                 * elsewhere, not dead code. */
                {
                    register f32 ps_scale, ps_a, ps_b;
                    register f32 *pC8C8 = &lbl_8029C8C8;
                    register f32 *pF2F4 = (f32 *) ((u8 *) arg0 + 0x2F4);
                    register f32 *pPair1 = (f32 *) ((u8 *) arg0 + 0x2E8);
                    register f32 *pPair2 = (f32 *) ((u8 *) arg0 + 0x2F0);
                    register f32 *pOut1 = (f32 *) ((u8 *) arg0 + 0x330);
                    register f32 *pOut2 = (f32 *) ((u8 *) arg0 + 0x338);
#ifdef __MWERKS__ // clang-format off
                    ASM {
                        lfs      ps_scale, 0(pC8C8)
                        lfs      ps_a, 0(pF2F4)
                        fmuls    ps_scale, ps_scale, ps_a
                        psq_l    ps_a, 0(pPair1), 0, 0
                        psq_l    ps_b, 0(pPair2), 1, 0
                        ps_muls0 ps_a, ps_a, ps_scale
                        ps_muls0 ps_b, ps_b, ps_scale
                        psq_st   ps_a, 0(pOut1), 0, 0
                        psq_st   ps_b, 0(pOut2), 1, 0
                    }
#endif // clang-format on
                }
                {
                    void *newActor = fn_800ABF8C(actorManager, 0);
                    M2C_FIELD(newActor, s8 *, 0x2F0) = 1;
                    fn_800BDA6C(newActor);
                    SetupVec3AddPairedSingle(newActor, M2C_FIELD(rec2, void **, 0x10), lbl_8029C8D8, lbl_8029C8DC, lbl_8029C8D8);
                    fn_800BDAA8(newActor, (u8 *) arg0 + 0x324, 1);

                    {
                        void *animLink = M2C_FIELD(anim, void **, 0x74);
                        register f32 dist;

                        M2C_FIELD(arg0, f32 *, 0x310) = (f32) M2C_FIELD(animLink, f32 *, 0x18);
                        M2C_FIELD(arg0, f32 *, 0x30C) = (f32) lbl_8029C96C;
                        M2C_FIELD(arg0, f32 *, 0x300) = fn_80041A14(lbl_8029C8CC * M2C_FIELD(rec2, f32 *, 0x24), M2C_FIELD(arg0, f32 *, 0x30C), M2C_FIELD(arg0, f32 *, 0x310));
                        M2C_FIELD(arg0, f32 *, 0x300) = (f32) (M2C_FIELD(arg0, f32 *, 0x300) * lbl_8016900C[M2C_FIELD(rec2, u8 *, 0x67)]);
                        {
                            s32 mode = M2C_FIELD(arg0, s32 *, 0x29C);
                            if ((mode == 0xC) || (mode == 4) || (M2C_FIELD(arg0, s32 *, 4) & 0x200000)) {
                                M2C_FIELD(arg0, f32 *, 0x300) = (f32) (M2C_FIELD(arg0, f32 *, 0x300) * lbl_8029C8D0);
                            }
                        }
                        M2C_FIELD(arg0, f32 *, 0x304) = (f32) M2C_FIELD(arg0, f32 *, 0x300);
                        M2C_FIELD(arg0, f32 *, 0x388) = (f32) lbl_8029C8D8;
                        M2C_FIELD(arg0, f32 *, 0x38C) = (f32) lbl_8029C8D8;
                        M2C_FIELD(arg0, f32 *, 0x314) = (f32) M2C_FIELD(rec2, f32 *, 0x4C);

                        /* Real delta-vector subtraction feeding
                         * ComputeXZDistance (game/ComputeDistanceHelpers.c) -
                         * hand-transcribed paired-single subtract (m2c
                         * cannot decode ps_sub). */
                        sp10[0] = M2C_FIELD(arg0, f32 *, 0x318) - M2C_FIELD(arg0, f32 *, 0x2DC);
                        sp10[1] = M2C_FIELD(arg0, f32 *, 0x31C) - M2C_FIELD(arg0, f32 *, 0x2E0);
                        sp10[2] = M2C_FIELD(arg0, f32 *, 0x320) - M2C_FIELD(arg0, f32 *, 0x2E4);
                        sp10[3] = M2C_FIELD(arg0, f32 *, 0x324) - M2C_FIELD(arg0, f32 *, 0x2E8);
                        dist = ComputeXZDistance(sp10);

                        if (dist < lbl_8029C900) {
                            M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) | 1);
                        } else {
                            M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) & 0xFFFFFFFE);
                        }

                        for (;;) {
                            var_r22 = 1;
                            if (CalcProjectileRange(M2C_FIELD(arg0, f32 *, 0x300), M2C_FIELD(arg0, f32 *, 0x30C), M2C_FIELD(arg0, f32 *, 0x310)) > dist) {
                                f32 dz, cosVal, sinVal, gate;

                                SinCosPoly(&sp8, &spC, -M2C_FIELD(arg0, f32 *, 0x30C));
                                dz = M2C_FIELD(arg0, f32 *, 0x2E0) - M2C_FIELD(arg0, f32 *, 0x31C);
                                cosVal = spC;
                                sinVal = sp8;
                                gate = lbl_8029C900 * ((cosVal * (dist * sinVal)) - (cosVal * (dz * cosVal)));

                                if (gate > lbl_8029C8D8) {
                                    register f32 ps_dz, ps_coef, ps_inv, ps_tmp;
                                    register const f32 *pNRCoef = &kRsqrtNRCoeffs;
                                    register f32 num = (lbl_8029C920 * M2C_FIELD(arg0, f32 *, 0x310));
                                    register f32 divVal = num / gate;
                                    register f32 dz2;

#ifdef __MWERKS__ // clang-format off
                                    ASM {
                                        psq_l    ps_coef, 0(pNRCoef), 0, 0
                                        ps_rsqrte ps_inv, divVal
                                        fmuls    ps_tmp, ps_inv, ps_inv
                                        ps_muls1 ps_inv, ps_inv, ps_coef
                                        fnmsubs  ps_tmp, ps_tmp, divVal, ps_coef
                                        fmuls    ps_inv, ps_tmp, ps_inv
                                        fmuls    ps_tmp, ps_inv, ps_inv
                                        ps_muls1 ps_inv, ps_inv, ps_coef
                                        fnmsubs  ps_tmp, ps_tmp, divVal, ps_coef
                                        fmuls    ps_inv, ps_tmp, ps_inv
                                        fmuls    ps_tmp, ps_inv, ps_inv
                                        ps_muls1 ps_inv, ps_inv, ps_coef
                                        fnmsubs  ps_tmp, ps_tmp, divVal, ps_coef
                                        fmuls    ps_tmp, ps_tmp, ps_inv
                                        fmuls    ps_tmp, ps_tmp, divVal
                                        fmuls    ps_dz, dist, ps_tmp
                                        fmr      dz2, ps_dz
                                    }
#endif // clang-format on
                                    M2C_FIELD(arg0, f32 *, 0x300) = dz2;

                                    if (!(M2C_FIELD(arg0, s32 *, 4) & 1)) {
                                        if (M2C_FIELD(arg0, f32 *, 0x300) > M2C_FIELD(arg0, f32 *, 0x304)) {
                                            M2C_FIELD(arg0, f32 *, 0x300) = M2C_FIELD(arg0, f32 *, 0x304);
                                        } else {
                                            if (M2C_FIELD(arg0, f32 *, 0x30C) < lbl_8029C924) {
                                                if ((u32) M2C_FIELD(arg0, u32 *, 0x378) == 0U) {
                                                    M2C_FIELD(arg0, void **, 0x378) = fn_8012F588(0xC, 0x100, 0x40);
                                                }
                                                if ((fn_80041610((u8 *) arg0 + 0x300, (u8 *) arg0 + 0x354, &sp1C) > 0) && ((s32) sp1C < (s16) M2C_FIELD(arg0, s16 *, 0x37C))) {
                                                    var_r22 = 0;
                                                    M2C_FIELD(arg0, f32 *, 0x30C) = (f32) (M2C_FIELD(arg0, f32 *, 0x30C) - lbl_8029C928);
                                                }
                                            }
                                            if (var_r22 == 0) {
                                                continue;
                                            }
                                            break;
                                        }
                                    }
                                }
                            }
                            if (var_r22 == 0) {
                                continue;
                            }
                            break;
                        }

                        if ((u32) M2C_FIELD(arg0, u32 *, 0x378) != 0U) {
                            /* real 1-arg call - was called as MaybeFreeIndexedElementArray()
                             * with zero args, silently working only because the
                             * field just tested above was still register-resident
                             * (see kero_header_consolidation extern-cleanup sweep). */
                            MaybeFreeIndexedElementArray((void *) M2C_FIELD(arg0, u32 *, 0x378));
                            M2C_FIELD(arg0, u32 *, 0x378) = 0U;
                        }
                        M2C_FIELD(arg0, f32 *, 0x36C) = (f32) M2C_FIELD(arg0, f32 *, 0x2DC);
                        M2C_FIELD(arg0, f32 *, 0x370) = (f32) (M2C_FIELD(arg0, f32 *, 0x2E0) - lbl_8029C8DC);
                        M2C_FIELD(arg0, f32 *, 0x374) = (f32) M2C_FIELD(arg0, f32 *, 0x2E4);
                        M2C_FIELD(arg0, s32 *, 0x294) = 0;
                        M2C_FIELD(arg0, s8 *, 0x85F2) = 0;
                        RunTypeDispatchTableLoop(newActor, 0x3C, (u8 *) arg0 + 0x10000, M2C_FIELD(arg0, f32 *, 0x2E0));
                        M2C_FIELD(arg0, u8 *, 2) = (u8) (M2C_FIELD(arg0, u8 *, 2) + 1);
                    }
                }
            }
        }
    }

    if ((arg1 == NULL) || ((u8) M2C_FIELD(arg0, u8 *, 1) != 1) || (M2C_FIELD(arg1, s32 *, 8) & 0x100)) {
        return 1;
    }
    return 1;
}

/**
 * @note Address: 0x8000C508
 * @note Size: 0x8A0
 * @note Match: 76.84% (fuzzy)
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
 * `TickChampionActorManagerFrame`/`TickChannelApproachValues`/`CallPerEligiblePlayerSlot` (actor-manager per-frame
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
 * of that same flag-OR + `UpdateActivePadTriggerPopupRecords` call, then calls `GetLanguage`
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
 * Champion-mode name-banner drawer: it calls GetLanguage() and indexes
 * the real NPC/rival roster table `g_characterNameTable[lang][idx]` (see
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
 * glue (`GetViewportRect`/`fn_80131F4C`/`fn_8014257C`/`TransformPoint`/
 * `DrawDebugHighlightRect`/`fn_80128568`/`SetViewportRect`) is real-call-order
 * confirmed but its exact geometric purpose (a camera-relative UI
 * billboard rect, going by the actor-manager `+0xC`/`+0x4C` fields it
 * reads) is not. Of that group, `fn_8014257C` is now confirmed (via real
 * retail disasm at this exact call site, not just the name) to be the
 * SAME already-landed Mtx44 affine-invert from `game/AxisAngleToMtx44.c`
 * - `fn_80131F4C` writes a camera Mtx44 (not a 6-float rect, see the
 * call site's own comment below), which this inverts before the result
 * feeds `TransformPoint`. `g_renderSlotHandleTable[7]` is read here and reinterpreted
 * as a cached pointer (RECONCILED 2026-09-04: same `s32[]` render-slot-handle
 * array every other real caller treats it as, confirmed via direct disasm
 * at this call site - see the extern's own comment above).
 *
 * Finishes by flushing the shared screen-fade overlay if dirty
 * (`DrawScreenFadeOverlay`), and - if a "result pending" flag (`ctx+0x8618`) is
 * set - formatting the pending message via `DrawFormattedLevelMessage`/`DrawIndexedLevelBox`
 * (both still-unnamed, real argument shapes confirmed via disasm) before
 * `RestoreRenderState`/`FinishFrameCopy` close the frame.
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
 *
 * UPDATED 2026-09-19: the `SetScreenFadeOverlayThresholds_6arg` call's
 * `colorStart`/`colorEnd` args were raw `lbl_80164760 + 0xF0`/`+ 0x100`
 * byte-pointer casts reaching past that symbol's own declared 0x44-byte
 * bound; those addresses are real separate .data objects
 * (`lbl_80164850`/`lbl_80164860`, each a confirmed `ScreenFadeOverlayColor` -
 * same object game/StrokePlayLevelState.c's own `fn_8000623C` already
 * reaches). Referencing them by their real names closed 13 mismatches
 * (391->378 instruction mismatches via elfutil.py diff).
 */
void UpdateLevelState(s32 elapsedFrames, void *stateEntry) {
    /* Real cross-TU type mismatch (see this file's own top comment on
     * g_renderSlotHandleTable): this function's own retail TU views the
     * global as s32[], the same array ActorEventHandlerCluster_*.c/
     * game/ShopMenuGrid.c already established - kept function-local rather
     * than mismatching SetupLevelStateTurn's own void* view above. */
    extern s32 g_renderSlotHandleTable[];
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
                    TickChannelApproachValues(ctx + 0x808, lbl_8029C9A0);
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
             * since GetLanguage ignores its argument entirely
             * (see game/GetLanguage.c), kept faithful to the raw bytes. */
            GetLanguage((s32) activeSlot * 4);

            if (ctx[0x8619] == 0 && (*(s32 *) ((u8 *) activeRecord + 8) & 0x1000)) {
                extern void Nop_800CD024(s32 a);  /* real body (game/ForwardVoidCallToGetSoundModeByte.c)
                           takes no args - this generic wrapper still forwards a value
                           the same way as its unnamed-target siblings */

                ctx[0x8618] = 0;
                Nop_800CD024(0);
                SetScreenFadeOverlayThresholds_6arg(&g_screenFadeOverlay, 2, &lbl_80164850, &lbl_80164860,
                    lbl_8029C8C0, lbl_8029C8C4);
                SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 2);
            }
        }

        AdvanceScreenFadeOverlay(&g_screenFadeOverlay, lbl_8029C9A0);
        AccumulateOptionalFloat((f32 *) *(ScaleRecord **) (ctx + 0x85F4), lbl_8029C9A0);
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
            SetTextRenderState();
            MaybeDrawScrollingNameBannerPair(ctx);
        } else if (ctx[0] == 9) {
            SetTextRenderState();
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
                void *cameraTarget = (void *) g_renderSlotHandleTable[7];

                if (cameraTarget != NULL && *(f32 *) (ctx + 0x2F4) >= lbl_8029C8C4) {
                    /* savedViewport/billboardViewport are real 6-float rects
                     * {x, y, width, height, nearZ, farZ} - the same field
                     * order GetViewportRect/SetViewportRect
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
                    GetViewportRect(savedViewport);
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
                    SetViewportRect(billboardViewport, 0);
                    fn_80128568(g_actorManager->primaryWidget, cameraTarget,
                        (s32) g_actorManager->shapeTable, 0);
                    SetViewportRect(savedViewport, 0);
                }
            }

            SetTextRenderState();
            fn_8000E3A4(ctx);
            DrawLevelTickQuad();
            fn_8006DEA4();

            if (ctx[0] == 7) {
                DrawAttractModeThrowMarkerBoard(ctx + 0x808);
            }

            SetRenderOption(RENDER_OPTION_Z_COMPARE_ENABLE, 0);
            DrawActiveWidgetRecords();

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

        RestoreRenderState();
        FinishFrameCopy();
    }
}

/**
 * @note Address: 0x8000CDA8
 * @note Size: 0x2A8
 * @note Match: 91.13% (fuzzy)
 *
 * Game state 2 (Champion mode)'s `exit`, called with no live arguments
 * read (matches the sibling `InitLevelState`'s own `void` signature).
 *
 * First saves each player's final placement into the persistent
 * `g_levelTransitionParams` block (see `include/game/GameState.h`'s own
 * comment on that global) via 3 different copy shapes depending on WHY
 * the level ended:
 *  - Unconditionally (before the reason check): a per-player 0x24-byte
 *    record array starting at `g_levelTransitionParams+0`, copying each
 *    `PlayerRecord`'s own `+0x7C` (s32), `+0xA4`/`+0xA8` (f32 x2),
 *    `+0xAC`/`+0xAE`/`+0xB0` (s16 x3), and `+0x85..+0x89` (u8 x5) fields -
 *    real field offsets confirmed via disasm, not yet added to
 *    `PlayerRecord` itself.
 *  - If the exit-reason byte (`g_levelTransitionParams[0]`) is 7: walks
 *    players in slot order, writing each one's `+0x17`/`+0x7C` fields into
 *    a 2nd, smaller per-player array at `g_levelTransitionParams+0xA8`
 *    (u8) / `+0x98` (s32).
 *  - Otherwise: first walks an explicit index list at
 *    `g_levelData+0x10..` (one byte per finisher, indexing into the
 *    `PlayerRecord` array to pull `+3`/`+0x68`), THEN - for any players
 *    NOT covered by that list - an inner `ctr`-bounded loop that re-reads
 *    `g_levelData+0x16`/`+0x17`/`+0x7C` (the SAME address every retry, no
 *    per-player advance inside the inner loop) until it either finds a
 *    match or exhausts the counter - kept exactly as disassembled since
 *    this looks like a genuine retail quirk, not an m2c artifact
 *    (confirmed via direct disasm: the inner loop body never increments
 *    its own base pointer).
 *
 * Then tears the level down: `ForwardToMaybeSetDebugFlagByte0x4`, frees the resolved-course
 * handle (`g_levelData+0x85F4`) via `MaybeConditionalHeapFree2` (real
 * confirmed 1-arg signature - `include/... ConditionalHeapFree2.c`),
 * `fn_8006D49C(g_levelData+0x808)`, then conditionally frees 3 more
 * sub-allocations (`+0x7B0`, `+0x480`, `+0x378`) via `GameHeapFree`/
 * `MaybeFreeIndexedElementArray` (only when each pointer is non-NULL -
 * m2c mis-rendered these 3 calls as 0-arg due to the same "wrong call
 * argument" class this project has hit before: the pointer is loaded
 * once for the `cmplwi`/`beq` guard and stays live in r3 across the
 * branch, so it IS the real argument, not a dropped one - confirmed via
 * direct disasm), `fn_800101E4(g_levelData)`, one more conditional
 * `GameHeapFree` (`+0x5F0`), `fn_8013FC1C(lbl_8029C068)`,
 * `FreeAllWidgetRecords`/`fn_800BC7EC` (the same pair `InitLevelState` calls
 * at entry), `MaybeReleaseObjectPoolNodes(g_actorManager,
 * g_levelData+0x1164)`, `MaybeResetActorManager(g_actorManager)` (also mirrors
 * `InitLevelState`), a `StopAmbientTrack` sweep from channel 7 down to 2
 * (real 1-arg signature confirmed via direct disasm of `StopAmbientTrack`
 * itself - it indexes `g_ambientSoundChannelState` by that argument;
 * see game/StopAmbientTrack.h - game/AmbientSoundChannel_2.c's own verified-
 * matching 0-arg caller gets the real arg "for free" via register reuse
 * instead), and finally frees `g_levelData` itself and clears
 * `g_levelData`/`g_textClearColor`.
 *
 * NonMatching, verified via `tools/elfutil.py rawdiff` (obj/ retail vs
 * src/ ours): 148 real word-level differences out of 168 words (0x2A0
 * bytes compiled vs retail's real 0x2A8) as of 2026-09-03 - one genuine
 * bug found and fixed this pass (the `fn_8008A5BC` call was reusing the
 * cached `ctx` pointer for its 1st argument instead of re-reading
 * `g_levelData` fresh, the same "don't cache a pointer field" pattern
 * documented elsewhere in this project - fixing it closed the first 0x40
 * bytes to an exact match). The remaining gap starts at the per-player
 * copy loop (a `mr`-vs-direct-reuse register-allocation difference
 * between the loop's `dst`/`player` pointers and the values already live
 * from the preceding `-1`/`0` literal stores) and was not closed further
 * this pass - a real register-scheduling residual, not a logic error
 * (every call/global reference is still present in the same order).
 * `PlayerRecord`'s `+0x15`/`+0x16`/`+0x17`/`+0x24`/`+0x7C`/`+0x85..+0x89`/
 * `+0x91` fields are now added to the shared struct in
 * `include/game/GameState.h` (cross-confirmed against
 * `game/LevelStateUpdate.c`'s own use of several of the same offsets);
 * `+0xA4`/`+0xA8`/`+0xAC`/`+0xAE`/`+0xB0` are deliberately NOT added
 * (they read past the struct's own confirmed 0xA0-byte stride - see the
 * struct's own header comment). Several still-unnamed callees remain as
 * `fn_` extern placeholders.
 */
void ExitLevelState(void) {
    u8 *ctx = (u8 *) g_levelData;
    u8 *dst;
    s32 count;
    s32 j;

    fn_80042700();
    fn_8008A5BC((u8 *) g_levelData, (s32) g_actorManager);

    *(s8 *) ((u8 *) &g_levelTransitionParams + 0xAB) = -1;
    *(s8 *) ((u8 *) &g_levelTransitionParams + 0xAA) = -1;
    *(s8 *) ((u8 *) &g_levelTransitionParams + 0xA9) = -1;
    *(s8 *) ((u8 *) &g_levelTransitionParams + 0xA8) = -1;
    *(s32 *) ((u8 *) &g_levelTransitionParams + 0xA4) = 0;
    *(s32 *) ((u8 *) &g_levelTransitionParams + 0xA0) = 0;
    *(s32 *) ((u8 *) &g_levelTransitionParams + 0x9C) = 0;
    *(s32 *) ((u8 *) &g_levelTransitionParams + 0x98) = 0;

    dst = (u8 *) &g_levelTransitionParams;
    for (j = 0; j < (s32) ctx[0xC]; j++) {
        PlayerRecord *player = (PlayerRecord *) (ctx + j * 0xA0);

        /* +0xA4/+0xA8 (f32 x2) and +0xAC/+0xAE/+0xB0 (s16 x3) below are past
         * PlayerRecord's own confirmed 0xA0-byte stride - see the struct's
         * own header comment for why these stay raw offset casts off
         * `player` rather than struct member accesses. */
        *(s32 *) (dst + 0x10) = player->field0x7C;
        *(f32 *) (dst + 0x18) = *(f32 *) ((u8 *) player + 0xA4);
        *(f32 *) (dst + 0x1C) = *(f32 *) ((u8 *) player + 0xA8);
        *(s16 *) (dst + 0x20) = *(s16 *) ((u8 *) player + 0xAC);
        *(s16 *) (dst + 0x22) = *(s16 *) ((u8 *) player + 0xAE);
        *(s16 *) (dst + 0x24) = *(s16 *) ((u8 *) player + 0xB0);
        dst[7] = player->throwOutcomeCode[0];
        dst[8] = player->throwOutcomeCode[1];
        dst[9] = player->throwOutcomeCode[2];
        dst[0xA] = player->throwOutcomeCode[3];
        dst[0xB] = player->throwOutcomeCode[4];

        dst += 0x24;
    }

    if (g_levelTransitionParams.exitReason == 7) {
        u8 *rankOut = (u8 *) &g_levelTransitionParams;
        s32 *timeOut = (s32 *) &g_levelTransitionParams;

        for (j = 0; j < (s32) ctx[0xC]; j++) {
            PlayerRecord *player = (PlayerRecord *) (ctx + j * 0xA0);

            rankOut[0xA8] = player->field0x17;
            rankOut += 1;
            *(s32 *) ((u8 *) timeOut + 0x98) = player->field0x7C;
            timeOut = (s32 *) ((u8 *) timeOut + 4);
        }
    } else {
        u8 *rankOut;
        s32 *timeOut;

        count = 0;
        for (j = 0; j < (s32) ctx[0xD]; j++) {
            u8 finisherPlayerIndex = ctx[0x10 + j];
            PlayerRecord *player = (PlayerRecord *) (ctx + (s32) finisherPlayerIndex * 0xA0);

            ((u8 *) &g_levelTransitionParams)[0xA8 + count] = player->field0x17;
            *(s32 *) ((u8 *) &g_levelTransitionParams + 0x98 + count * 4) = player->field0x7C;
            count += 1;
        }

        rankOut = (u8 *) &g_levelTransitionParams + count;
        timeOut = (s32 *) ((u8 *) &g_levelTransitionParams + count * 4);
        for (; count < (s32) ctx[0xC]; count++) {
            /* Real disasm quirk (kept faithful, not an m2c artifact): this
             * inner loop re-reads PlayerRecord[0]'s own +0x16/+0x17/+0x7C
             * (`ctx` itself, i.e. `(PlayerRecord *) ctx`) on every retry
             * rather than advancing to the next player - see this
             * function's own top comment. */
            PlayerRecord *player0 = (PlayerRecord *) ctx;
            s32 remaining = ctx[0xC];
            if (remaining > 0) {
                for (;;) {
                    if (player0->field0x16 == 0) {
                        rankOut[0xA8] = player0->field0x17;
                        *(s32 *) ((u8 *) timeOut + 0x98) = player0->field0x7C;
                        break;
                    }
                    remaining -= 1;
                    if (remaining == 0) {
                        break;
                    }
                }
            }
            rankOut += 1;
            timeOut = (s32 *) ((u8 *) timeOut + 4);
        }
    }

    ForwardToMaybeSetDebugFlagByte0x4();
    MaybeConditionalHeapFree2(*(ScaleRecord **) (ctx + 0x85F4));
    fn_8006D49C(ctx + 0x808);

    if (*(void **) (ctx + 0x7B0) != NULL) {
        GameHeapFree(*(void **) (ctx + 0x7B0));
    }
    if (*(void **) (ctx + 0x480) != NULL) {
        MaybeFreeIndexedElementArray(*(void **) (ctx + 0x480));
    }
    if (*(void **) (ctx + 0x378) != NULL) {
        MaybeFreeIndexedElementArray(*(void **) (ctx + 0x378));
    }

    fn_800101E4(ctx);

    if (*(void **) (ctx + 0x5F0) != NULL) {
        GameHeapFree(*(void **) (ctx + 0x5F0));
    }

    fn_8013FC1C(lbl_8029C068);
    FreeAllWidgetRecords();
    fn_800BC7EC();
    MaybeReleaseObjectPoolNodes(g_actorManager, ctx + 0x1164);
    MaybeResetActorManager(g_actorManager);

    for (j = 7; j >= 2; j--) {
        StopAmbientTrack(j);
    }

    GameHeapFree(ctx);
    g_levelData = NULL;
    g_textClearColor = 0;
}
