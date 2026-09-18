#include <dolphin/types.h>
#include "game/ActorManager.h"
#include <string.h>
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/CharacterSelectState.h"
#include "game/PlayUISound.h"
#include "game/MTRandom.h"
#include "game/ScreenFadeOverlay.h"
#include "game/TickChampionActorManagerFrame.h"
#include "game/MaybeResetActorManager.h"
#include "game/Message.h"
#include "game/fn_800BB260.h"
#include "game/fn_800BC7EC.h"
#include "game/ReleasePadTriggerPopupRecord.h"
#include "game/SetupHubTransitionHintWidget.h"
#include "game/fn_800BB594.h"
#include "game/UpdateActivePadTriggerPopupRecords.h"
#include "game/fn_800BB32C.h"
#include "game/fn_800BC8B8.h"
#include "game/fn_8013F0F0.h"
#include "game/fn_80140A30.h"
#include "game/fn_800AD458.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/UpdateFadeState.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawQuad.h"
#include "game/game.h"
#include "game/MaybeSetSlotOption.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/GameHeap.h"
#include "game/RenderPipelineState.h"
#include "game/AmbientSoundChannel.h"
#include "game/GetLanguage.h"
#include "game/ToggleRecordFlagAndTeardown.h"
#include "game/SetScreenFadeOverlayEasingType.h"
#include "game/SaveSlotState.h"
#include "m2c_macros.h"
#include "game/StoreDualSlotValue.h"
#include "game/sweep/fn_800BA768.h"
#include "game/fn_800BAF34.h"
#include "game/fn_80043F9C.h"
#include "game/fn_8004588C.h"
#include "game/fn_80083E94.h"

/* still-unclaimed neighbor - real 5-arg signature confirmed via this call site only */
extern PadSlot *g_padStatus;
extern void *g_currentSaveSlot; /* see include/game/SaveSlotState.h */
extern f32 lbl_8029E540; /* 0.5 */
extern f32 lbl_8029E544; /* 8.0 */
extern f32 lbl_8029E548; /* 255.0 */
extern f32 lbl_8029E54C; /* 1.0 */
extern f32 lbl_8029E558; /* 0.1 */
extern f32 lbl_8029E55C; /* 0.0 - MaybeCharacterSelectPickPhase's own transitionBlend "idle" midpoint */
extern f32 lbl_8029E560; /* -1.0 */
extern f32 lbl_8029E564; /* 0.033333335, 1/30 */
extern f32 lbl_8029E568; /* 37.699112, 12*pi - highlightPulsePhase wrap bound */

typedef s32 (*CharacterSelectPhaseFn)(CharacterSelectState *state, s32 trgOr, s32 heldOr, f32 dt);

extern CharacterSelectPhaseFn lbl_8029BD58[2]; /* real 2-entry phase-handler table: [0]=MaybeCharacterSelectPickPhase (main selection screen, 0x80084370, size 0x620), [1]=MaybeCharacterSelectConfirmPhase (the shared ScreenFadeOverlay "confirm and transition to GAME_STATE_LOGO" completion gate, 0x80084260, size 0x110) - both landed 2026-09-05, confirmed via a direct .sdata relocation read against retail (orig/GKREB2/sys/main.dol @0x8029BD58) AND via decompiling both targets. NOTE: an earlier pass called phase 0 "the main carousel" based on the wrapping highlightPulsePhase angle below - that inference does NOT hold up (see that field's own comment); phase 0's real behavior (now confirmed by decompiling MaybeCharacterSelectPickPhase) is a flat 2D cursor that eases between up to 5 discrete selection indices, never a rotation/transform. */
/* still-unclaimed neighbor in the same auto blob (0x80083E94) - called unconditionally every Update; real 3-arg signature confirmed via this call site */
extern void *lbl_8029C0A8; /* the real CharacterSelectState blob pointer - see game/OSInternalStateGap1a.c's own placeholder reservation */
extern void *lbl_8029BC60; /* CharacterSelectState's own DVD asset table entry (distinct from game/ResultsState.c's lbl_8029BC64 and game/LoadSongBank.c's lbl_8029BC7C, same neighborhood) */
extern void *g_stateAssetTable[]; /* g_stateAssetTable, see game/LevelState.c's own extern comment */
extern s32 g_renderSlotHandleTable[]; /* the shared 640-entry render-slot-handle array, see game/LevelStateUpdate.c's own extern comment */
#include "game/FadeState.h"
extern TexturedRect lbl_8016D8E0[4]; /* highlight-pulse quad set for the selection screen (0x40 bytes / sizeof(TexturedRect) == 4) - a real 2D screen-space quad type, NOT evidence of a 3D rotating carousel */
extern TexturedRect lbl_8016D920;    /* single confirm-panel quad */
extern s8 g_frameTimeNeedsReset;
extern s32 lbl_8014A9A0[4]; /* real rodata source array for SetScreenFadeOverlayThresholds's own 2nd threshold-group argument */
extern s32 lbl_8014A9B0[4]; /* real rodata source array for SetScreenFadeOverlayThresholds's own 1st threshold-group argument */

/* Real per-call-site 4-arg shape of MaybeFlushMessageTextureCacheEntry, as
 * used by InitCharacterSelectState below - differs from
 * include/game/FlushMessageTextureCacheEntry.h's own established 3-arg
 * (entry, value, flags) signature used by every OTHER known caller; ground-
 * truth disasm here confirms a real 4th argument (a byte COUNT computed as
 * `nextOffset - offset`, inserted between `value` and `flags`) that the
 * existing header's other call sites don't pass. Declared locally rather
 * than changing the shared header (which would need re-verifying every
 * other already-landed caller). */
extern void MaybeFlushMessageTextureCacheEntry(void *entry, void *value, s32 count, s32 flags);

/* Real per-call-site 4-word rodata source pair for
 * MaybeCharacterSelectConfirmPhase's own SetScreenFadeOverlayThresholds setup call - CONFIRMED
 * via direct DOL byte read: lbl_8014A9C0 = {0,0,0,0}, lbl_8014A9D0 =
 * {0,0,0,0x3F800000(1.0f)} - the exact same shape as
 * game/HubTransitionAwaitSaveSlotSelectLoad.c's own lbl_801436A0/lbl_801436B0 pair
 * for the SAME SetScreenFadeOverlayThresholds(overlay, 2, ...) "kind 2 = non-visual completion
 * gate" call. */
extern s32 lbl_8014A9C0[4];
extern s32 lbl_8014A9D0[4];

/**
 * @note Address: 0x80084260
 * @note Size: 0x110
 *
 * lbl_8029BD58 phase-handler table entry 1 - runs once
 * MaybeCharacterSelectPickPhase (entry 0, below) confirms a pick and returns
 * 1. Real behavior: the exact same SetScreenFadeOverlayThresholds/SetScreenFadeOverlayEasingType
 * ScreenFadeOverlay non-visual completion gate (SCREEN_FADE_OVERLAY_KIND_TIMER)
 * idiom as game/HubTransitionAwaitSaveSlotSelectLoad.c's own
 * MaybeHubTransitionAwaitSaveSlotSelectLoad (identical g_screenFadeOverlay,
 * identical kind=2 call shape, identical `>=` elapsed/duration completion
 * test). On its own first tick (state->unk2==0, reset by the phase change
 * into here) it sets up the shared overlay once; every tick after that it
 * checks whether the elapsed/duration timer has completed, and once it has, queues the actual
 * game-state transition (`g_nextGameStateIndex = GAME_STATE_LOGO`,
 * `g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING`) and leaves this whole state entirely via
 * MainLoop's own pending-transition mechanism - NOT via this handler's own
 * return value, which always stays -1 (this phase never advances
 * lbl_8029BD58's own index again). This is the exact GAME_STATE_LOGO
 * transition site include/game/MaybeUpdateVsSetupWizard.h's own top comment
 * already found via an exhaustive scan and flagged as consistent-with but
 * not-yet-traced-to the 14->19 chain - CONFIRMED now to be this function.
 *
 * NonMatching, not yet byte-diffed against retail.
 */
s32 MaybeCharacterSelectConfirmPhase(CharacterSelectState *state, s32 trgOr, s32 heldOr, f32 dt) {
    if (state->unk2 == 0) {
        s32 colorStart[4];
        s32 colorEnd[4];

        colorStart[0] = lbl_8014A9C0[0];
        colorStart[1] = lbl_8014A9C0[1];
        colorStart[2] = lbl_8014A9C0[2];
        colorStart[3] = lbl_8014A9C0[3];
        colorEnd[0] = lbl_8014A9D0[0];
        colorEnd[1] = lbl_8014A9D0[1];
        colorEnd[2] = lbl_8014A9D0[2];
        colorEnd[3] = lbl_8014A9D0[3];
        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 2, colorStart, colorEnd,
            lbl_8014A9D0[2], lbl_8014A9D0[1], lbl_8014A9D0[0], lbl_8014A9D0,
            lbl_8029E54C, lbl_8029E558);
        SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
        state->unk2 = 1;
    }

    if (g_screenFadeOverlay.elapsed >= g_screenFadeOverlay.duration) {
        g_nextGameStateIndex = GAME_STATE_LOGO;
        g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
    }

    return -1;
}

extern void *fn_800BB0F4(s32 a, s32 b, s32 c, s32 d); /* real return type - see game/fn_8006F690.c's own identical local extern; include/game/fn_800BB0F4.h's shared header instead types it s32, a separate-compilation historical mismatch this project already tolerates rather than reconciling */
/* see game/DrawableQuadSetters.c's own real definition */
/* see game/sweep/sweep_800BA768.c - return type unconfirmed (M2C_UNK there), used here as void */
/* real 3-arg signature confirmed via this call site only - no other known caller yet */
/* see game/StoreDualSlotValue.c */
extern void *lbl_8016977C[6]; /* per-language table of per-index value arrays (`lbl_8016977C[lang][index]`), used by MaybeCharacterSelectPickPhase to fetch the selected index's own name/portrait-label payload - real element type/count beyond "at least 5 usable indices, 6 language slots (0x18/4)" unconfirmed */
extern u8 lbl_80169560[6][2]; /* CONFIRMED via direct DOL byte read: {{0,1},{0,2},{1,0},{1,2},{2,0},{2,1}} - a 6-row table of distinct-pair byte values, indexed by a RANDOM 0-5 roll (see MaybeCharacterSelectPickPhase's own confirm-branch comment); real meaning of the pair itself unconfirmed */
extern u8 lbl_802625C0[0xC]; /* see game/DolphinRuntimeState.c's own declaration - the SAME "who just leveled up an unlock" descriptor game/ResultsStateExit.c's own lbl_8029C040 reads back after the round (that file's own comment already documents +0/+3's real bitfield roles from the READ side; this function is the WRITE side) */
extern u8 *lbl_8029C040; /* see game/ResultsStateExit.c's own declaration */
extern s16 lbl_8029C070; /* see game/LogoState.c's own declaration - "pending state param", here set to the same per-opponent character value as g_levelTransitionParams[1] */

/**
 * @note Address: 0x80084370
 * @note Size: 0x620
 *
 * lbl_8029BD58 phase-handler table entry 0 - the real main character-select
 * screen: a flat 5-entry (0-4, wraps both directions) selection cursor, NOT
 * a rotating 3D carousel (the earlier "carousel" naming for this whole
 * state was based only on the unrelated highlightPulsePhase field - see
 * that field's own comment - and did not survive decompiling this
 * function's own real disasm).
 *
 * On phase 0's own first tick (state->unk2==0, reset by any phase change
 * into here) it one-time-allocates a UI widget (state->widget,
 * fn_800BB0F4), configures it via the same +0x1C/+0x1D/+0x20/+0x38 fields
 * game/DrawableQuadSetters.c/game/fn_8006F690.c's own identical widgets use,
 * fetches the current language via GetLanguage and stores index 0's own
 * per-language value (lbl_8016977C[lang][0]) into it via
 * MaybeStoreDualSlotValue, resets selectedIndex/targetIndex to 0, and seeds
 * slots[0].highlight to 1.0 (the other 4 slots stay 0.0 from the state's own
 * Init-time zero-fill).
 *
 * Every tick: `heldOr & PAD_BUTTON_X` requests the help overlay
 * (state->unk154 = 1, early return -1) - otherwise state->unk154 is cleared.
 * If selectedIndex != targetIndex, a move is already in progress: eases
 * transitionBlend by +=/-= dt away from 0.0 toward whichever of +-1.0
 * matches the move's own direction, calls fn_8004588C(selectedIndex,
 * targetIndex, transitionBlend) every tick (real purpose unconfirmed - no
 * other caller yet), and crossfades slots[selectedIndex].highlight down /
 * slots[targetIndex].highlight up by dt each tick. Once transitionBlend
 * reaches/passes +-1.0 the move COMMITS: both slots snap to their final
 * 0.0/1.0 values, selectedIndex := targetIndex, transitionBlend resets to
 * 0.0, and (unless the newly-committed index is a locked one - index 4
 * gated on `g_currentSaveSlot+0x4E`, index 2 gated on `g_currentSaveSlot+0x5C`
 * (both real u16 fields, not-yet-named save-slot unlock flags - see
 * include/game/SaveSlotState.h's own updated comment) the widget's
 * name/portrait label is refreshed the same way as the initial setup.
 *
 * If idle (selectedIndex == targetIndex) instead: `trgOr & PAD_BUTTON_A`
 * attempts to CONFIRM the current pick. If the pick is locked (same +0x4E/
 * +0x5C gate as above), plays an error sound (0x17C) and returns -1
 * (stays). Otherwise: frees state->widget, then builds a real "pending
 * round setup" descriptor at the shared `lbl_802625C0` blob (the exact same
 * one game/ResultsStateExit.c's own lbl_8029C040 alias reads back after the
 * round to grant rewards) - byte 3's top 3 bits latch selectedIndex itself
 * (the "unlock group" ResultsStateExit.c's comment already documents from
 * the read side), then 4 loop iterations assign each of up to 4
 * opponents/holes a DISTINCT randomly-shuffled course index in the range
 * `selectedIndex*4+8 .. +11` (bytes 4/6/8/0xA) plus an independent
 * MTRandomSmall()%6 byte (bytes 5/7/9/0xB) each - the SAME
 * `(courseIndex-8)/4` course-group-of-4 layout game/ResultsStateExit.c's own
 * comment already documents from the opposite (reward-time) side. This
 * CONFIRMS selectedIndex doubles as a course-group selector (0-4, one of
 * the 5 groups ResultsStateExit.c already names) alongside whatever
 * character/name identity lbl_8016977C's own per-index value represents -
 * this screen picks BOTH at once, not just a character portrait.
 * lbl_8029C040 is then pointed at this freshly-filled descriptor,
 * several `g_levelTransitionParams` byte/word fields are zeroed, `[1]` and
 * `lbl_8029C070` both get the first opponent's own assigned course index,
 * `[0x94]/[0x95]` get a RANDOM (not selection-derived) pair from
 * `lbl_80169560` (meaning beyond "a distinct byte pair" unconfirmed), a
 * save-slot byte (`+0x41`) is cleared, a confirm sound (0x179) plays, and
 * the function returns 1 - advancing lbl_8029BD58's own phase index to
 * MaybeCharacterSelectConfirmPhase.
 *
 * If NOT confirming: `heldOr & (PAD_SYNTH_STICK_LEFT | PAD_BUTTON_LEFT)`
 * starts a move to selectedIndex+1 (wrapping 5->0); `heldOr &
 * (PAD_SYNTH_STICK_RIGHT | PAD_BUTTON_RIGHT)` starts a move to
 * selectedIndex-1 (wrapping -1->4) - NOTE these 2 checks use `heldOr`
 * (held, not just-pressed), unlike every other bit test in this function -
 * either way only `targetIndex` changes this tick, so the "in progress"
 * branch above picks it up next tick. Then,
 * independently of any move: `trgOr & (PAD_SYNTH_STICK_UP|PAD_BUTTON_UP)`
 * clears bit 0 of `g_levelTransitionParams[0x96]`, `trgOr &
 * (PAD_SYNTH_STICK_DOWN|PAD_BUTTON_DOWN)` sets it - this is the SAME flag
 * bit game/CharacterSelectState.c's own MaybeUpdateCharacterSelectState
 * already reads to pick which of the 2 highlight-pulse quad pairs
 * (lbl_8016D8E0[0]/[3] vs [1]/[2]) to draw, i.e. an UP/DOWN tab toggle for
 * a second on-screen panel. Either the tab toggle OR a just-started move
 * plays UI sound 0x177 (fn_800BA768(state->widget) also runs on a
 * just-started move, real purpose unconfirmed).
 *
 * NonMatching, not yet byte-diffed against retail.
 */
s32 MaybeCharacterSelectPickPhase(CharacterSelectState *state, s32 trgOr, s32 heldOr, f32 dt) {
    if (state->unk2 == 0) {
        state->widget = fn_800BB0F4(0x4A, 0x13C, 0xE, 5);
        if (state->widget != NULL) {
            *(u16 *) ((u8 *) state->widget + 0x20) &= ~0x2000;
            *(u16 *) ((u8 *) state->widget + 0x20) |= 0x8C20;
            *(u8 *) ((u8 *) state->widget + 0x1C) = 8;
            *(u8 *) ((u8 *) state->widget + 0x1D) = 8;
            *(s32 *) ((u8 *) state->widget + 0x38) = -1;
            fn_800BAF34(state->widget, 0x12, 0x18);
        }

        {
            s32 lang = GetLanguage(0);
            MaybeStoreDualSlotValue(state->widget, ((u32 *) lbl_8016977C[lang])[state->selectedIndex]);
        }

        state->selectedIndex = 0;
        state->targetIndex = 0;
        state->slots[0].highlight = lbl_8029E54C;
        state->unk2 = 1;
    }

    if (heldOr & PAD_BUTTON_X) {
        state->unk154 = 1;
        return -1;
    }
    state->unk154 = 0;

    if (state->selectedIndex != state->targetIndex) {
        if (state->transitionBlend > lbl_8029E55C) {
            state->transitionBlend += dt;
            fn_8004588C((s8) state->selectedIndex, (s8) state->targetIndex, state->transitionBlend);
            if (state->transitionBlend >= lbl_8029E54C) {
                state->slots[state->selectedIndex].highlight = lbl_8029E55C;
                state->slots[state->targetIndex].highlight = lbl_8029E54C;
                state->selectedIndex = state->targetIndex;
                state->transitionBlend = lbl_8029E55C;

                if ((*(u16 *) ((u8 *) g_currentSaveSlot + 0x5C) != 0 || state->selectedIndex != 2) &&
                    (*(u16 *) ((u8 *) g_currentSaveSlot + 0x4E) != 0 || state->selectedIndex != 4)) {
                    s32 lang = GetLanguage(0);
                    MaybeStoreDualSlotValue(state->widget, ((u32 *) lbl_8016977C[lang])[state->selectedIndex]);
                }
            } else {
                state->slots[state->selectedIndex].highlight -= dt;
                state->slots[state->targetIndex].highlight += dt;
            }
        } else if (state->transitionBlend < lbl_8029E55C) {
            state->transitionBlend -= dt;
            fn_8004588C((s8) state->selectedIndex, (s8) state->targetIndex, state->transitionBlend);
            if (state->transitionBlend <= lbl_8029E560) {
                state->slots[state->selectedIndex].highlight = lbl_8029E55C;
                state->slots[state->targetIndex].highlight = lbl_8029E54C;
                state->selectedIndex = state->targetIndex;
                state->transitionBlend = lbl_8029E55C;

                if ((*(u16 *) ((u8 *) g_currentSaveSlot + 0x5C) != 0 || state->selectedIndex != 2) &&
                    (*(u16 *) ((u8 *) g_currentSaveSlot + 0x4E) != 0 || state->selectedIndex != 4)) {
                    s32 lang = GetLanguage(0);
                    MaybeStoreDualSlotValue(state->widget, ((u32 *) lbl_8016977C[lang])[state->selectedIndex]);
                }
            } else {
                state->slots[state->selectedIndex].highlight -= dt;
                state->slots[state->targetIndex].highlight += dt;
            }
        }
        return -1;
    }

    {
        s32 soundId = -1;
        u8 oldTarget = state->targetIndex;

        if (trgOr & PAD_BUTTON_A) {
            if ((*(u16 *) ((u8 *) g_currentSaveSlot + 0x5C) == 0 && (s8) oldTarget == 2) ||
                (*(u16 *) ((u8 *) g_currentSaveSlot + 0x4E) == 0 && (s8) oldTarget == 4)) {
                MaybePlayUISound(0x17C);
                return -1;
            }

            if (state->widget != NULL) {
                ToggleRecordFlagAndTeardown(state->widget);
                state->widget = NULL;
            }

            {
                s32 usedMask = 0;
                s32 i;

                lbl_802625C0[0] = g_levelTransitionParams.players[0].id;
                lbl_802625C0[1] = (u8) -1;
                lbl_802625C0[2] = 0;
                lbl_802625C0[3] = (u8) ((lbl_802625C0[3] & ~0xE0) | ((state->targetIndex << 5) & 0xE0));

                /* CONFIRMED via real disasm: `draw` is reused BOTH as the
                 * bit-exclusion test AND as the assigned course offset -
                 * a single-random-source reject-and-retry technique that
                 * collectively assigns a random PERMUTATION of {0,1,2,3}
                 * across the 4 iterations, not 2 independent draws. */
                for (i = 0; i < 4; i++) {
                    s32 draw;
                    s32 bit;
                    do {
                        draw = MTRandomSmall() & 3;
                        bit = 1 << draw;
                    } while (usedMask & bit);
                    usedMask |= bit;
                    lbl_802625C0[4 + i * 2] = (u8) (draw + ((s8) state->targetIndex * 4 + 8));
                    lbl_802625C0[5 + i * 2] = (u8) (MTRandomSmall() % 6);
                }

                lbl_8029C040 = lbl_802625C0;
                g_levelTransitionParams.players[0].score = 0;
                g_levelTransitionParams.players[0].unk9 = 0;
                g_levelTransitionParams.players[0].unk1 = 0;
                g_levelTransitionParams.players[1].score = 0;
                g_levelTransitionParams.players[1].unk9 = 0;
                g_levelTransitionParams.players[1].unk1 = 0;
                g_levelTransitionParams.players[2].score = 0;
                g_levelTransitionParams.players[2].unk9 = 0;
                g_levelTransitionParams.players[2].unk1 = 0;
                g_levelTransitionParams.players[3].score = 0;
                g_levelTransitionParams.players[3].unk9 = 0;
                g_levelTransitionParams.players[3].unk1 = 0;
                g_levelTransitionParams.courseIndex = lbl_802625C0[4];
                lbl_8029C070 = (s16) lbl_802625C0[4];
                g_levelTransitionParams.mode0 = lbl_80169560[lbl_802625C0[5]][0];
                g_levelTransitionParams.mode1 = lbl_80169560[lbl_802625C0[5]][1];
                ((u8 *) g_currentSaveSlot)[0x41] = 0;
            }

            MaybePlayUISound(0x179);
            return 1;
        }

        if (heldOr & (PAD_SYNTH_STICK_LEFT | PAD_BUTTON_LEFT)) {
            state->transitionBlend += dt;
            state->targetIndex = state->selectedIndex + 1;
            if ((s8) state->targetIndex >= 5) {
                state->targetIndex = 0;
            }
        } else if (heldOr & (PAD_SYNTH_STICK_RIGHT | PAD_BUTTON_RIGHT)) {
            state->transitionBlend -= dt;
            state->targetIndex = state->selectedIndex - 1;
            if ((s8) state->targetIndex < 0) {
                state->targetIndex = 4;
            }
        }

        if (g_levelTransitionParams.flags & 1) {
            if (trgOr & (PAD_SYNTH_STICK_UP | PAD_BUTTON_UP)) {
                soundId = 0x177;
                g_levelTransitionParams.flags &= ~1;
            }
        } else if (trgOr & (PAD_SYNTH_STICK_DOWN | PAD_BUTTON_DOWN)) {
            soundId = 0x177;
            g_levelTransitionParams.flags |= 1;
        }

        if (state->selectedIndex != state->targetIndex) {
            soundId = 0x177;
            fn_800BA768(state->widget);
        }

        if (soundId != -1) {
            MaybePlayUISound(soundId);
        }
    }

    return -1;
}

/**
 * @note Address: 0x80084E30
 * @note Size: 0x224
 * @note Match: 56.93%
 *
 * See game/CharacterSelectState.h for the real Init/Update/Exit writeup
 * and the CharacterSelectState struct's own field-by-field evidence.
 */
void InitCharacterSelectState(void *gameStates, s32 prevState, s32 initFlag, s32 stateIndex) {
    ActorManager *actorManager = g_actorManager;
    CharacterSelectState *state;
    s32 sizeOut;
    void *asset;

    state = (CharacterSelectState *) GameHeapAlloc(sizeof(CharacterSelectState));
    lbl_8029C0A8 = state;
    memset(state, 0, sizeof(CharacterSelectState));
    state->phase = 0;

    MaybeResetActorManager(actorManager);
    ResetFontAtlases();
    fn_800BB260();
    fn_800BC7EC();
    SetDvdReadMode(1);
    fn_800AD458(actorManager, g_stateAssetTable, 0, 0);

    asset = LoadDvdAssetEntry(&lbl_8029BC60, &sizeOut);
    if (asset != NULL) {
        u8 *base = (u8 *) asset;
        s32 off0 = *(s32 *) (base + 8);
        s32 off1 = *(s32 *) (base + 0xC);
        s32 off2 = *(s32 *) (base + 0x10);
        MaybeFlushMessageTextureCacheEntry(state->texCacheEntry16C, base + off0, off1 - off0, 0x530);
        MaybeFlushMessageTextureCacheEntry(state->texCacheEntry178, base + off1, off2 - off1, 0x530);
    }
    state->dvdAssetEntry = asset;

    /* Real shape of actorManager->+0xC and g_renderSlotHandleTable[0]/[2]'s own
     * pointed-to records NOT independently confirmed - raw offset casts
     * flagged honestly rather than guessed field names (same precedent as
     * game/LevelStateUpdateAttractMode.c's own analogous slotRec block). */
    *(u8 *) ((u8 *) actorManager->primaryWidget + 0x2F0) = 0;
    {
        u8 *slot0 = (u8 *) g_renderSlotHandleTable[0];
        u8 *slot2 = (u8 *) g_renderSlotHandleTable[2];
        *(s32 *) (slot0 + 0x10) |= (s32) (0x20000000 | 0x40);
        *(f32 *) (slot2 + 0x44) = lbl_8029E560;
        *(f32 *) (slot2 + 0x48) = lbl_8029E55C;
        *(f32 *) (slot2 + 0x4C) = lbl_8029E55C;
        *(f32 *) (slot2 + 0x50) = lbl_8029E55C;
        *(f32 *) (slot2 + 0x54) = lbl_8029E54C;
        *(f32 *) (slot2 + 0x58) = lbl_8029E55C;
        *(f32 *) (slot2 + 0x5C) = lbl_8029E55C;
        *(f32 *) (slot2 + 0x60) = lbl_8029E55C;
        *(f32 *) (slot2 + 0x64) = lbl_8029E560;
        fn_80043F9C(state, actorManager, slot2, lbl_8029E55C, lbl_8029E560);
    }

    SetSyncDvdRead();
    g_levelTransitionParams.mode0 = 0xFF; /* real store is a byte -1, not a word - see game/ActorEventHandlerCluster_8002A358.c's own +0x94/+0x95 field notes */
    g_levelTransitionParams.mode1 = 0xFF;
    g_levelTransitionParams.flags = 1; /* real store is a halfword, matches this field's already-documented "+0x96 flag bit" role */

    {
        s32 groupB[4]; /* real source: lbl_8014A9A0 */
        s32 groupA[4]; /* real source: lbl_8014A9B0 */
        groupB[0] = lbl_8014A9A0[0];
        groupB[1] = lbl_8014A9A0[1];
        groupB[2] = lbl_8014A9A0[2];
        groupB[3] = lbl_8014A9A0[3];
        groupA[0] = lbl_8014A9B0[0];
        groupA[1] = lbl_8014A9B0[1];
        groupA[2] = lbl_8014A9B0[2];
        groupA[3] = lbl_8014A9B0[3];
        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, groupB, groupA,
            lbl_8014A9B0[2], lbl_8014A9B0[1], lbl_8014A9B0[0], (void *) lbl_8014A9A0[3],
            lbl_8029E54C, lbl_8029E540);
    }

    g_frameTimeNeedsReset = 1;
    g_screenFadeOverlay.flags |= 1;
    g_fadeState.phase = 0;
}

/**
 * @note Address: 0x80084990
 * @note Size: 0x424
 * @note Match: 62.97%
 *
 * See game/CharacterSelectState.h for the full writeup.
 */
void UpdateCharacterSelectState(s32 elapsedFrames) {
    CharacterSelectState *state = (CharacterSelectState *) lbl_8029C0A8;
    s32 actorManager = (s32) g_actorManager;
    s32 tick;
    s32 newPhase;

    state->highlightPulsePhase += (f32) elapsedFrames * lbl_8029E564;
    if (state->highlightPulsePhase > lbl_8029E568) {
        state->highlightPulsePhase -= lbl_8029E568;
    }

    for (tick = 0; tick < elapsedFrames; tick++) {
        s32 input;
        s32 heldOr;
        s32 i;
        u8 *rec;

        if (tick > 0) {
            state->pads[0] = UpdatePadSystem(0);
        } else {
            state->pads[0] = g_padStatus;
        }
        state->pads[1] = UpdatePadSystem(1);
        state->pads[2] = UpdatePadSystem(2);
        state->pads[3] = UpdatePadSystem(3);

        /* OR together every active player's own `trg` (and, separately,
         * `held`) bits - real per-record shape of g_levelTransitionParams'
         * own stride-0x24 player array not independently confirmed, raw
         * offset casts flagged honestly (same as
         * game/UpdateVsArenaSetupState.c's own per-player record
         * accesses). */
        input = 0;
        heldOr = 0;
        rec = (u8 *) &g_levelTransitionParams;
        for (i = 0; i < (s8) g_levelTransitionParams.playerCount; i++) {
            s8 padSlot = (s8) rec[0xC];
            if (padSlot >= 0) {
                input |= state->pads[(u32) padSlot]->trg;
                heldOr |= state->pads[(u32) padSlot]->held;
            }
            rec += 0x24;
        }

        /* The 3rd argument here is `heldOr` - CONFIRMED (2026-09-05, after
         * decompiling both phase handlers) to be a real, meaningfully-
         * consumed argument, NOT a coincidentally-live register as this
         * comment originally speculated before either target was
         * decompiled: MaybeCharacterSelectPickPhase (phase 0) tests it
         * directly for PAD_BUTTON_X (help overlay) and the synthesized-
         * stick-or-dpad left/right move bits. MaybeCharacterSelectConfirmPhase
         * (phase 1) ignores both trg and held entirely. */
        newPhase = lbl_8029BD58[state->phase](state, input, heldOr, lbl_8029E564);
        if (newPhase >= 0 && newPhase != state->phase) {
            state->prevPhase = state->phase;
            state->phase = (u8) newPhase;
            state->unk2 = 0;
            state->unk154 = 0;
        }

        if (state->unk154 != 0) {
            if (state->helpOverlayHandle == 0) {
                state->helpOverlayHandle = (u32) SetupHubTransitionHintWidget(4, -1, (u32) state->texCacheEntry178);
            }
        } else if (state->helpOverlayHandle != 0) {
            ReleasePadTriggerPopupRecord((void *) state->helpOverlayHandle);
            state->helpOverlayHandle = 0;
        }

        TickChampionActorManagerFrame(actorManager, lbl_8029E564);
        fn_800BB594(input, lbl_8029E564);
        UpdateActivePadTriggerPopupRecords(input, lbl_8029E564);
        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            AdvanceScreenFadeOverlay(&g_screenFadeOverlay, lbl_8029E564);
        }
        if (g_fadeState.phase != 0) {
            MaybeUpdateFadeState(&g_fadeState, lbl_8029E564);
        }
    }

    MaybeResetTextWindows();
    fn_80083E94(state, actorManager, lbl_8029E564);
    SetTextRenderState();

    {
        f32 blend = (lbl_8029E540 * fn_80140A30(lbl_8029E544 * state->highlightPulsePhase, lbl_8029E564)) + lbl_8029E540;
        u32 tint = ((u32) (s32) (lbl_8029E548 * blend) & 0xFF) | 0xFFFF0000;

        BindTextTexture((s32) state->texId174);
        MaybeResetTevStage(0);
        MaybeSetTevStageParam(0, 9, 1, 1, 3, 0);
        MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
        MaybeSetTevStageParam(0, 0xB, 1, 1, 5, 0);
        MaybeSetSlotOption(0, SLOT_OPTION_ALPHA_PRESET, 4);
        MaybeSetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_TEXA, 2);
        MaybeSetSlotOption(0, SLOT_OPTION_REMAP_ALPHA_APREV, 0);
        MaybeFlushChannelState();

        if (!(g_levelTransitionParams.flags & 1)) {
            DrawColoredQuad(&lbl_8016D8E0[0], 1, (u32) -1);
            DrawColoredQuad(&lbl_8016D8E0[3], 1, tint);
        } else {
            DrawColoredQuad(&lbl_8016D8E0[1], 1, (u32) -1);
            DrawColoredQuad(&lbl_8016D8E0[2], 1, tint);
        }
    }

    BindTextTexture((s32) state->texId180);
    MaybeResetTevStage(0);
    MaybeSetTevStageParam(0, 9, 1, 1, 3, 0);
    MaybeSetTevStageParam(0, 0xD, 1, 1, 3, 0xE);
    MaybeFlushChannelState();
    DrawQuad(&lbl_8016D920, 1);

    fn_800BB32C();
    fn_800BC8B8();
    if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
        DrawScreenFadeOverlay(&g_screenFadeOverlay);
    }
    if (g_fadeState.phase != 0) {
        fn_8013F0F0();
    }
    RestoreRenderState();
    FinishFrameCopy();
}

/**
 * @note Address: 0x80084DB4
 * @note Size: 0x7C
 * @note Match: 76.39%
 *
 * See game/CharacterSelectState.h for the full writeup.
 */
void ExitCharacterSelectState(void) {
    CharacterSelectState *state = (CharacterSelectState *) lbl_8029C0A8;

    SetAmbientSoundChannel(0, 0);
    if (state->helpOverlayHandle != 0) {
        ReleasePadTriggerPopupRecord((void *) state->helpOverlayHandle);
    }
    if (state->dvdAssetEntry != NULL) {
        GameHeapFree(state->dvdAssetEntry);
        state->dvdAssetEntry = NULL;
    }
    fn_800BB260();
    fn_800BC7EC();
    MaybeResetActorManager(g_actorManager);
    GameHeapFree(state);
    lbl_8029C0A8 = NULL;
}
