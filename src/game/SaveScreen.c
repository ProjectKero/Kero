#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/TextLinePair.h"
#include "game/SaveSlotSelectState.h"
#include "game/GameSettings.h"
#include "game/Message.h"
#include "game/RenderPipelineState.h"
#include "game/DrawQuad.h"
#include "game/DrawEngineFlush.h"
#include "game/BindTextRenderState.h"
#include "game/DrawText.h"
#include "game/sweep_data/SaveScreenPhase14.h"
#include "game/GameState.h"
#include "game/GameSystem.h"
#include "game/ProbeCardStatus.h"
#include "game/PadTriggerPopup.h"
#include "game/ShowSaveScreenMessage.h"
#include "game/MemoryCardConfirmPopup.h"
#include "game/CardWorkerJobs.h"
#include "game/GetCardWorkerResult.h"
#include "game/sweep_data/SaveScreenPhase9.h"
#include <string.h>
#include "game/SaveSlotState.h"
#include "game/sweep_data/BuildOrRepairSaveRecord.h"
#include "game/Crc32.h"
#include "game/PrepareSaveCardFile.h"


#include "game/GetLanguage.h"
#include "main.h"
#include "game/sweep_data/SaveScreenPhase8.h"
#include "game/GetConfigFields0x38To0x64.h"
#include "game/GetConfigField0x44.h"
#include "game/sweep_data/ValidateSaveRecordMagicChecksum.h"
#include "game/sweep_data/UpdateSaveCardWritePhase.h"
#include "game/sweep_data/UpdateSaveCardMountPhase.h"
#include "game/PlayUISound.h"
#include "game/InitConfigDependentState.h"
#include "game/sweep_data/WaitAndFadeSaveScreenTransition.h"
#include "game/Scene.h"
#include "game/SetScreenFadeOverlayThresholds.h"
#include "game/StopCardWorkerThread.h"
#include "game/ScreenFadeOverlay.h"
#include "game/FadeColors.h"
#include "game/Color4f.h"


#include "game/SetScreenFadeOverlayEasingType.h"
#include "game/sweep_data/UpdateSaveScreenActorState.h"
#include <dolphin/pad.h>
#include "game/UnlockBottleCap.h"
#include "game/LanguageStringTables.h"
#include "game/FadeState.h"
#include "game/TickChampionSceneFrame.h"
#include "game/UpdateActiveWidgetRecords.h"
#include "game/DrawActiveWidgetRecords.h"
#include "game/Movie.h"
#include "game/TypewriterText.h"
#include "game/sweep/fn_800BA768.h"

#include "game/DrawSaveScreenTextCrawl.h"
#include "game/MathConstants.h"
#include "game/ExitSaveScreenState.h"
#include "game/ResetScene.h"
#include "doom/z_zone.h"
#include "game/FreeRecordHeapBuffers.h"
#include "game/AmbientSoundChannel.h"
#include "game/FreeAllWidgetRecords.h"
#include "game/DvdAssetPaths.h"
#include "game/StateAssetTable.h"
#include "game/MainLoop.h"
#include "game/DvdReadMode.h"
#include "game/LoadStateScene.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/AllocWidgetRecord.h"
#include "game/fn_800BAF34.h"
#include "game/game.h"
#include "game/CardWorkerThread.h"
#include "game/FlushMessageTextureCacheEntry.h"


extern u8 lbl_80172BFC[0xD0]; /* real .data object, size 0xD0 - a table of pre-built TexturedRect-shaped
                                * quad records (and other small fields) this function reads by raw offset;
                                * real struct not decoded, each offset used here confirmed via disasm only. */

/* Shared sda2 float-constant-pool entries (confirmed via direct DOL byte read: 1.0f/564.0f/349.0f/1.5f/
 * 384.0f respectively) - game/WaitAndFadeSaveScreenTransition.c's own extern comment already references 2 nearby siblings
 * (lbl_8029EB38/lbl_8029EB4C) for an unrelated purpose there; these are generic reused pool constants, not
 * given use-specific names. */
extern const f32 lbl_8029EB3C;


extern const f32 lbl_8029EB40;


extern const f32 lbl_8029EB44;


extern const f32 lbl_8029EB48;


extern char kRibbitKingSaveMagic[0xB]; /* "RibbitKing\0" - see game/ValidateSaveRecordMagicChecksum.c's own top comment for the
                                         * full identification of this save-record validation magic string. */


extern char kRibbitKingSaveMagic[0xB]; /* "RibbitKing\0" - see game/ValidateSaveRecordMagicChecksum.c's own top comment. */


extern void *lbl_801696EC[6]; /* real .data object, size 0x18 = 6 pointers - a per-language table indexed by
                                * GetLanguage()'s return value, same convention as the already-confirmed
                                * lbl_80169B4C[6] (game/UpdateSaveScreenState.c's own extern comment). */


extern u8 lbl_8016F3C0[0x3800]; /* real .data object, size 0x3800 EXACTLY matches this function's own memcpy
                                  * length below - the very start of the big already-claimed sweep_data blob
                                  * game/sweep_data/sweep_data_8016F3C0.c documents (that file's own
                                  * g_saveScreenStateHandlers table lives much further in, at 0x80172BC0, well
                                  * past this 0x3800-byte copy's end at 0x801727C0 - no overlap). Used here
                                  * purely as a bulk byte-array copy source, real record-shape not needed. */


extern char kRibbitKingSaveMagic[0xB]; /* "RibbitKing\0" - the game's own title, used here as a save-record
                                         * validation magic string (see this file's own top comment). */

extern const f32 lbl_8029EB4C;


/* 15-entry function-pointer dispatch table indexed by `state->phase`
 * (14 DISTINCT entries - slots 3/4 both point at WaitAndFadeSaveScreenTransition, a real
 * shared-handler duplication, not a mistake), shared by
 * WaitAndFadeSaveScreenTransition.c/UpdateSaveScreenActorState.c. All 14 distinct entries are now landed:
 * UpdateSaveScreenActorState (slot 0), InitConfigDependentState (slot 1), PollCardStatusOrCancel
 * (slot 2), WaitAndFadeSaveScreenTransition (slots 3/4), UpdateSaveCardMountPhase (slot 5), UpdateSaveCardWritePhase
 * (slot 6), ValidateSaveRecordMagicChecksum (slot 7), SaveScreenPhase8 (slot 8), SaveScreenPhase9
 * (slot 9), RunSaveConfirmPopup (slot 10), BuildOrRepairSaveRecord (slot 11), PollCardStatusChange
 * (slot 12), ReprobeCardAfterUnmount (slot 13), SaveScreenPhase14 (slot 14) - see
 * src/game/sweep_data/sweep_data_8016F3C0.c for the raw table
 * definition. */
extern void *g_saveScreenStateHandlers[15];


typedef s32 (*SaveScreenStateHandler)(SaveSlotSelectState *state, PadSlot *pad, f32 dt);

/* Real signature is the 4-register shape (entry/srcPtr/size/flags) - see
 * game/FlushMessageTextureCacheEntry.h's own comment and
 * game/FrontEndEntry.c's identical local shadow. */

#include "game/SetScreenFadeOverlayEasingType.h"
#include "main.h"
extern const f32 lbl_8029EB60;

/**
 * @note Address: 0x8009DBB0
 * @note Size: 0x2C4
 * @note Match: 90.51% (fuzzy)
 *
 * Save-screen state (GAME_STATE_SAVE_SCREEN)'s own per-frame UI/text-crawl draw helper -
 * called directly (NOT through the `g_saveScreenStateHandlers` dispatch table)
 * from UpdateSaveScreenState (game/UpdateSaveScreenState.c) once per elapsed
 * tick as `DrawSaveScreenTextCrawl(state)` - see that file's own extern comment.
 *
 * Sets up the text render state (SetFontAtlas/BindTextTexture/
 * SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0,1)/ClearVtxDesc/
 * 2x SetVtxAttr/FlushChannelState - the same Tev-stage prep
 * shape game/BindTextRenderState.c's own BindTextRenderState uses, just
 * different literal Tev values), then draws a fixed sequence of quads from
 * `lbl_80172BFC`'s own raw offsets. `BindTextTexture` here is bound from
 * `g_saveSlotSelectState->textures[0].boundIndex` (re-fetched directly from
 * the global rather than through this function's own `state` argument -
 * confirmed via disasm, not a mistake).
 *
 * `state->phase == 0` gates 6 extra quads, 2 of which are built from a local
 * copy of a `lbl_80172BFC` record with its own `x1` field shifted by
 * +0x1D0/+0x1E0 respectively (confirmed via disasm - NOT `x0` as first
 * guessed; a real horizontal-offset "second copy of the same template
 * quad" pattern - exact visual purpose unconfirmed).
 * `state->flags` bit 1 (0x2) gates 1 more quad; bit 0 (0x1) gates 2 more
 * quads, and (bit 0 again) gates the whole trailing text block: calls
 * `BindTextRenderState()` (confirmed via disasm to be the real 0-arg
 * function game/BindTextRenderState.c documents, NOT `g_gameSettings`-
 * argument as m2c's own raw guess mis-attributed), then draws 2 lines of
 * text from `lbl_8016A028[g_gameSettings.language]`'s own 2-pointer record,
 * with the draw scale (1.0f vs 1.5f) for each line SWAPPED depending on
 * `state->cursor` - a real "the currently-selected line draws larger" effect
 * for what is very likely a 2-option confirm/cancel prompt.
 *
 * NonMatching: real logic 100% confirmed instruction-for-instruction
 * (every quad offset, field write, and call argument cross-checked against
 * ground-truth disasm - the whole function matches byte-for-byte except
 * one small residual, see below). m2c's raw guess mis-attributed
 * `BindTextRenderState`'s call as taking a `&g_gameSettings` argument
 * (its real signature is 0-arg, confirmed via game/BindTextRenderState.c's
 * own header) and modeled 2 of the `DrawQuad` calls as taking 6 scalar
 * args instead of 1 `TexturedRect *` (DrawQuad's real 2-arg signature,
 * include/game/DrawQuad.h) built from a local struct copy - both re-derived
 * from ground-truth disasm. Remaining 44/183 real word diffs are ALL one
 * single confirmed register/instruction-selection tie repeated twice (once
 * per `state->cursor` branch): the FIRST of each branch's 2 `DrawText` calls
 * fetches `lbl_8016A028[language*8]` via a plain indexed `lwzx` in retail,
 * but ours materializes `lbl_8016A028+language*8` into its own register
 * first, then does an immediate-offset `lwz` - same class of tie already
 * documented in game/ValidateSaveRecordMagicChecksum.c/game/SaveScreenPhase9.c, resistant to the
 * same rephrasing techniques tried there; not chased further.
 */
void DrawSaveScreenTextCrawl(SaveSlotSelectState *state) {
    TexturedRect rect;

    SetFontAtlas(0);
    BindTextTexture(g_saveSlotSelectState->textures[0].boundIndex);
    SetRenderOption(RENDER_OPTION_ALPHA_COMPARE_REF0, 1);
    ClearVtxDesc(0);
    SetVtxAttr(0, 9, 1, 1, 3, 0);
    SetVtxAttr(0, 0xD, 1, 1, 3, 0xE);
    FlushChannelState();

    DrawQuad((TexturedRect *) (lbl_80172BFC + 0x00), 1);
    DrawQuad((TexturedRect *) (lbl_80172BFC + 0x10), 1);
    DrawQuad((TexturedRect *) (lbl_80172BFC + 0x20), 1);

    if (state->phase == 0) {
        DrawQuad((TexturedRect *) (lbl_80172BFC + 0x60), 1);

        rect = *(TexturedRect *) (lbl_80172BFC + 0x70);
        rect.x1 += 0x1D0;
        DrawQuad(&rect, 1);

        DrawQuad((TexturedRect *) (lbl_80172BFC + 0x80), 1);
        DrawQuad((TexturedRect *) (lbl_80172BFC + 0x30), 1);

        rect = *(TexturedRect *) (lbl_80172BFC + 0x40);
        rect.x1 += 0x1E0;
        DrawQuad(&rect, 1);

        DrawQuad((TexturedRect *) (lbl_80172BFC + 0x50), 1);
    }

    if (state->flags & 2) {
        DrawQuad((TexturedRect *) (lbl_80172BFC + 0x90), 1);
    }

    if (state->flags & 1) {
        DrawQuad((TexturedRect *) (lbl_80172BFC + 0xB0), 1);
        DrawQuad((TexturedRect *) (lbl_80172BFC + 0xA0), 1);
    }

    if (state->flags & 1) {
        s32 language = g_gameSettings.language;

        BindTextRenderState();

        if (state->cursor != 0) {
            DrawText(lbl_8016A028[language].line0, 0xFFFF,
                     lbl_8029EB38, lbl_8029EB3C, lbl_8029EB40);
            DrawText(lbl_8016A028[language].line1, 0xFFFF,
                     lbl_8029EB44, lbl_8029EB3C, lbl_8029EB48);
        } else {
            DrawText(lbl_8016A028[language].line0, 0xFFFF,
                     lbl_8029EB44, lbl_8029EB3C, lbl_8029EB40);
            DrawText(lbl_8016A028[language].line1, 0xFFFF,
                     lbl_8029EB38, lbl_8029EB3C, lbl_8029EB48);
        }
    }
}

/**
 * @note Address: 0x8009DE74
 * @note Size: 0x104
 * @note Match: 100% (fuzzy)
 *
 * Save-screen state (GAME_STATE_SAVE_SCREEN)'s own sub-state handler -
 * real caller: UpdateSaveScreenState (game/UpdateSaveScreenState.c),
 * entry 14 of its own 15-entry `g_saveScreenStateHandlers`
 * function-pointer dispatch table (indexed by `state->phase`, called
 * `(state, pad, dt)` - `pad`/`dt` unused here). One-time init calling
 * `ShowSaveScreenMessage(state, 0xF)` / `OpenMemoryCardConfirmPopupAt(0x1B3, 0x154, 0)`,
 * then polls `ProbeCardStatus(state, 0)` (case 3 additionally sets `messageKind`),
 * then `GetPadTriggerPopupResult` (translating its poll result to 0xB/0/-1), and on
 * completion hides `state->widget` (flags bit 4) and closes `state->popup`
 * via `ReleasePadTriggerPopupRecord`.
 */
s32 SaveScreenPhase14(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {
    s32 result;
    s32 pollResult;

    result = -1;

    if (state->subStep == 0) {
        ShowSaveScreenMessage(state, 0xF);
        state->popup = OpenMemoryCardConfirmPopupAt(0x1B3, 0x154, 0);
        state->subStep = 1;
    }

    switch (ProbeCardStatus(state, 0)) {
    case 0:
    case 1:
        break;

    case 3:
        state->messageKind = 1;
        /* fallthrough */
    default:
        result = 1;
        break;
    }

    if (result == -1 && GetPadTriggerPopupResult(state->popup, &pollResult) != 0) {
        if (pollResult == 0) {
            result = 0xB;
        } else {
            result = 0;
            state->saveResult = 0;
        }
    }

    if (result != -1) {
        state->widget->flags |= 4;
        ReleasePadTriggerPopupRecord(state->popup);
        state->popup = NULL;
    }

    return result;
}

/**
 * @note Address: 0x8009DF78
 * @note Size: 0xC4
 * @note Match: 100% (fuzzy)
 *
 * First-time-init of arg0's own `subStep` guard byte (calls
 * SubmitCardUnmountJob(0) if `cardMounted` is set), then a `cardMounted` flag
 * clear/re-arm gated by GetCardWorkerResult, then polls ProbeCardStatus(arg0,
 * 0) and updates the cached `cardStatus` byte, returning 1 only when the new
 * status is 1 or 2. Function name unconfirmed. The
 * 1/2 range check needs the explicit `case 3: default: goto fail;` switch arm
 * (not just `case 1: case 2: return 1;` alone) to reproduce retail's real
 * 2-instruction upper-bound check.
 */
s32 ReprobeCardAfterUnmount(SaveSlotSelectState *arg0) {
    s32 newState;

    if (arg0->subStep == 0) {
        if (arg0->cardMounted != 0) {
            SubmitCardUnmountJob(0);
        }
        arg0->subStep = 1;
    }
    if (arg0->cardMounted != 0) {
        if (GetCardWorkerResult() == 0) {
            arg0->cardMounted = 0;
            goto poll;
        }
        return -1;
    }
poll:
    newState = ProbeCardStatus(arg0, 0);
    if (newState == 0) {
        goto fail;
    }
    if (arg0->cardStatus == newState) {
        goto fail;
    }
    arg0->cardStatus = (u8) newState;
    switch (newState) {
    case 3:
    default:
        goto fail;
    case 1:
    case 2:
        return 1;
    }
fail:
    return -1;
}

/**
 * @note Address: 0x8009E03C
 * @note Size: 0x88
 * @note Match: 100% (fuzzy)
 *
 * If `arg1`'s own +0x8 flags word has either of bits 0x200/0x100 set,
 * clears `messageKind`, sets `saveResult` to 2, and
 * returns 0 early. Otherwise calls ProbeCardStatus(arg0, 0); if the result
 * differs from the cached `cardStatus` and is one of 1/2/3, sets
 * `messageKind` to 1 and returns 1 (does NOT update `cardStatus`). Returns
 * -1 otherwise. The 1/2/3 range check needs to be written as a `switch`
 * (matching retail's real 3-compare-then-explicit-branch shape) rather
 * than a logically equivalent if-chain, which MWCC instead collapses
 * into a shorter 2-compare form.
 */
s32 PollCardStatusChange(SaveSlotSelectState *arg0, void *arg1) {
    u8 *b = (u8 *) arg1;
    s32 newState;

    if (*(s32 *) (b + 8) & 0x300) {
        arg0->messageKind = 0;
        arg0->saveResult = 2;
        return 0;
    }
    newState = ProbeCardStatus(arg0, 0);
    if (arg0->cardStatus != newState) {
        switch (newState) {
        case 1:
        case 2:
        case 3:
            arg0->messageKind = 1;
            return 1;
        }
    }
    return -1;
}

/**
 * @note Address: 0x8009E0C4
 * @note Size: 0x224
 * @note Match: 100% (fuzzy)
 *
 * Save-screen state (GAME_STATE_SAVE_SCREEN)'s own sub-state handler - real caller:
 * UpdateSaveScreenState (game/UpdateSaveScreenState.c), entry 9 of its own
 * 15-entry `g_saveScreenStateHandlers` function-pointer dispatch table (indexed by
 * `state->phase`, called `(state, pad, dt)` - `pad`/`dt` unused here, kept for
 * signature consistency with sibling entries per
 * kero_dispatch_table_signature_consistency). Unlike its siblings,
 * `state->subStep` here is a genuine 4-value sub-phase index (0-3), not just a
 * one-time-init boolean flag:
 *  - phase 0: scans the first `state->recordCount` `state->records` for one
 *    whose file name equals `kRibbitKingSaveMagic`
 *    ("RibbitKing\0", see game/ValidateSaveRecordMagicChecksum.c's own top comment) - if none
 *    found, returns 1 immediately; on a match, opens/starts something via
 *    `ShowSaveScreenMessage(state, 3)`/`OpenMemoryCardConfirmPopupAt(0x1B3, 0x154, 1)` (the SAME
 *    "open" pair game/RunSaveConfirmPopup.c/game/SaveScreenPhase8.c already use, just
 *    different trailing constants), caches the handle into `state->popup`,
 *    and advances to phase 1.
 *  - phase 1: polls `ProbeCardStatus(state, 0)` (same family as
 *    game/PollCardStatusOrCancel.c/game/PollCardStatusChange.c/game/RunSaveConfirmPopup.c/
 *    game/SaveScreenPhase8.c); a result outside `[0,2)` sets the return value to
 *    1. If still unset, also polls `GetPadTriggerPopupResult(state->popup, &result)`: a
 *    nonzero poll result with a zero `result` advances `state->subStep` to the
 *    next phase, a nonzero `result` sets the return value to 0 and clears
 *    `state->saveResult`. Closes the handle (same widget-hide +
 *    `ReleasePadTriggerPopupRecord` + clear `popup` sequence as game/SaveScreenPhase8.c) unless
 *    the return value is still unset AND the phase just advanced to 1
 *    (i.e. keeps the handle open only while transitioning phase 0->1 with
 *    nothing else to report yet).
 *  - phase 2: the SAME magic-string scan loop as phase 0 (a real retail
 *    code duplication, not a shared helper - see
 *    kero_branch_duplication_pattern memory) - not found sets the return
 *    value to 1; found calls `SubmitCardDeleteJob(0, record->fileNo)` and
 *    advances `state->subStep` to the next phase.
 *  - phase 3: dispatches on `GetCardWorkerResult()`'s result - -1
 *    leaves the return value unset, -5 sets it to 0xC (`state->messageKind`=0xD),
 *    0 sets `state->messageKind` to 0 and the return value to 1, anything else
 *    just sets the return value to 1.
 *  - any other `state->subStep` value (4+): no-op, returns -1 (unset).
 */
s32 SaveScreenPhase9(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {
    s32 result;
    s32 pollResult;
    s32 pollResult2;
    s32 index;

    result = -1;

    switch (state->subStep) {
    case 0: {
        index = 0;
        while (index < state->recordCount) {
            if (strcmp(state->records[index].stat.fileName, kRibbitKingSaveMagic) == 0) {
                break;
            }
            index += 1;
        }

        if (index >= state->recordCount) {
            return 1;
        }

        ShowSaveScreenMessage(state, 3);
        state->popup = OpenMemoryCardConfirmPopupAt(0x1B3, 0x154, 1);
        state->subStep = 1;
        break;
    }

    case 1:
        pollResult = ProbeCardStatus(state, 0);
        if (pollResult >= 2 || pollResult < 0) {
            result = 1;
        }

        if (result == -1 && GetPadTriggerPopupResult(state->popup, &pollResult2) != 0) {
            if (pollResult2 == 0) {
                state->subStep += 1;
            } else {
                result = 0;
                state->saveResult = 0;
            }
        }

        if (result != -1 || state->subStep != 1) {
            state->widget->flags |= 4;
            ReleasePadTriggerPopupRecord(state->popup);
            state->popup = NULL;
        }
        break;

    case 2: {
        index = 0;
        while (index < state->recordCount) {
            if (strcmp(state->records[index].stat.fileName, kRibbitKingSaveMagic) == 0) {
                break;
            }
            index += 1;
        }

        if (index >= state->recordCount) {
            result = 1;
        } else {
            SubmitCardDeleteJob(0, state->records[index].fileNo);
            state->subStep += 1;
        }
        break;
    }

    case 3:
        switch (GetCardWorkerResult()) {
        case -1:
            break;

        case 0:
            state->messageKind = 0;
            /* fallthrough */
        default:
            result = 1;
            break;

        case -5:
            result = 0xC;
            state->messageKind = 0xD;
            break;
        }
        break;

    default:
        break;
    }

    return result;
}

/**
 * @note Address: 0x8009E2E8
 * @note Size: 0x184
 * @note Match: 100% (fuzzy)
 *
 * A 4-state (`subStep`) start/poll/finish state machine, run once
 * per tick:
 *  - state 0: calls ShowSaveScreenMessage(arg0, 2), opens the confirmation
 *    popup via OpenMemoryCardConfirmPopupAt(0x1B3, 0x154, 1) into `popup`, advances to state 1.
 *  - state 1: polls ProbeCardStatus(arg0, 0) (same family as the already-
 *    landed game/PollCardStatusOrCancel.c/game/PollCardStatusChange.c) - a result outside
 *    [0,2) requests an early return of 1. Also polls GetPadTriggerPopupResult(handle,
 *    &result): a 0 result advances the state byte, a nonzero result sets
 *    the return value to 0 and clears `saveResult`. Once either
 *    poll signals done (return value no longer -1) or the state byte has
 *    already advanced past 1, hides `widget` (flags bit 0x4), closes
 *    `popup` via ReleasePadTriggerPopupRecord, and clears it.
 *  - state 2: calls SubmitCardFormatJob(0), sets `messageKind` to
 *    8, advances the state byte.
 *  - state 3: reads GetCardWorkerResult() and returns 1 (clearing
 *    `messageKind`) for a result of 0 or -3, 0xC (setting it to 0xE) for any
 *    other result, or nothing (falls through, returns -1) for -1.
 * Returns -1 unless a terminal condition above set a different value.
 * Entry 10 of g_saveScreenStateHandlers; function name unconfirmed.
 */
s32 RunSaveConfirmPopup(SaveSlotSelectState *arg0) {
    s32 result;
    s32 configResult;

    result = -1;
    switch (arg0->subStep) {
    case 0:
        ShowSaveScreenMessage(arg0, 2);
        arg0->popup = OpenMemoryCardConfirmPopupAt(0x1B3, 0x154, 1);
        arg0->subStep = 1;
        break;
    case 1: {
        s32 outResult;
        s32 state = ProbeCardStatus(arg0, 0);

        if (state >= 2 || state < 0) {
            result = 1;
        }
        if (result == -1 && GetPadTriggerPopupResult(arg0->popup, &outResult) != 0) {
            if (outResult == 0) {
                arg0->subStep += 1;
            } else {
                result = 0;
                arg0->saveResult = 0;
            }
        }
        if (result != -1 || arg0->subStep != 1) {
            arg0->widget->flags |= 4;
            ReleasePadTriggerPopupRecord(arg0->popup);
            arg0->popup = NULL;
        }
        break;
    }
    case 2:
        SubmitCardFormatJob(0);
        arg0->messageKind = 8;
        arg0->subStep += 1;
        break;
    case 3:
        configResult = GetCardWorkerResult();
        switch (configResult) {
        case -1:
            break;
        case 0:
        case -3:
            result = 1;
            arg0->messageKind = 0;
            break;
        default:
            result = 0xC;
            arg0->messageKind = 0xE;
            break;
        }
        break;
    }
    return result;
}

/* Deferred code generation emits this file's functions in reverse
 * definition order: PrepareSaveCardFile is inlined into
 * BuildOrRepairSaveRecord and its out-of-line copy follows it. */
#pragma defer_codegen on
#pragma inline_depth(5)

/**
 * @note Address: 0x8009E6C8
 * @note Size: 0x1A0
 *
 * Builds the Memory Card save file: fills `state->cardStat` (file name
 * "RibbitKing", length, comment at file offset 0, RGB5A3 banner and a
 * 4-frame RGB5A3 icon looping at middle speed), stamps the active language
 * and a fresh CRC-32 into g_saveDataBuffer, then assembles the file image
 * in `state->cardFile`: this language's comment, the banner/icon images, and
 * the save data. Called by SaveSlotPhaseWriteSaveFile, and inlined into
 * BuildOrRepairSaveRecord, before each writes the file.
 */
void PrepareSaveCardFile(SaveSlotSelectState *state) {
    memset(&state->cardStat, 0, sizeof(CARDStat));
    strcpy(state->cardStat.fileName, kRibbitKingSaveMagic);
    state->cardStat.length = state->fileLength;
    CARDSetCommentAddress(&state->cardStat, 0);
    CARDSetIconAddress(&state->cardStat, SAVE_CARD_FILE_ICON_ADDR);
    CARDSetBannerFormat(&state->cardStat, CARD_STAT_BANNER_RGB5A3);
    CARDSetIconFormat(&state->cardStat, 0, CARD_STAT_ICON_RGB5A3);
    CARDSetIconFormat(&state->cardStat, 1, CARD_STAT_ICON_RGB5A3);
    CARDSetIconFormat(&state->cardStat, 2, CARD_STAT_ICON_RGB5A3);
    CARDSetIconFormat(&state->cardStat, 3, CARD_STAT_ICON_RGB5A3);
    CARDSetIconSpeed(&state->cardStat, 0, CARD_STAT_SPEED_MIDDLE);
    CARDSetIconSpeed(&state->cardStat, 1, CARD_STAT_SPEED_MIDDLE);
    CARDSetIconSpeed(&state->cardStat, 2, CARD_STAT_SPEED_MIDDLE);
    CARDSetIconSpeed(&state->cardStat, 3, CARD_STAT_SPEED_MIDDLE);
    CARDSetIconSpeed(&state->cardStat, 4, CARD_STAT_SPEED_END);
    CARDSetIconAnim(&state->cardStat, CARD_STAT_ANIM_LOOP);

    g_saveDataBuffer.language = g_gameSettings.language;
    g_saveDataBuffer.crc = Crc32(state->crcTable, 0, (u8 *) &g_saveDataBuffer.saveId, sizeof(SaveDataBuffer) - 4);

    memset(&state->cardFile, 0, state->fileLength);
    memcpy(state->cardFile.comment, lbl_801696EC[GetLanguage()], 0x40);
    memcpy((u8 *) &state->cardFile + offsetof(SaveCardFile, bannerIcons), lbl_8016F3C0, sizeof(state->cardFile.bannerIcons));
    memcpy(state->cardFile.saveData, &g_saveDataBuffer, sizeof(SaveDataBuffer));
}

/**
 * @note Address: 0x8009E46C
 * @note Size: 0x25C
 *
 * Save-screen state (GAME_STATE_SAVE_SCREEN)'s own sub-state handler - real caller:
 * UpdateSaveScreenState (game/UpdateSaveScreenState.c), entry 11 of its own
 * 15-entry `g_saveScreenStateHandlers` function-pointer dispatch table (indexed by
 * `state->phase`, called `(state, pad, dt)` - `pad`/`dt` unused here, kept for
 * signature consistency with sibling entries per
 * kero_dispatch_table_signature_consistency).
 *
 * One-time init (guarded by `subStep`): clears `prevMessageKind`, sets
 * `messageKind` to 0x10, builds the save file with PrepareSaveCardFile (inlined here; the
 * checksummed g_saveDataBuffer snapshot it writes into the file is what
 * game/ValidateSaveRecordMagicChecksum.c later verifies), sets
 * `g_resetHandled` and starts the card write with SubmitCardWriteByNameJob.
 *
 * Every tick: dispatches on `GetCardWorkerResult()`'s result. Result 0
 * clears `messageKind` and `g_resetHandled`, sets `saveResult` to 1 and
 * returns 0. Result -3 clears `g_resetHandled`, sets `messageKind` to 1,
 * returns 0xC. Result -1 returns -1 unchanged. Anything else clears
 * `g_resetHandled`, sets `saveResult` to 2 and `messageKind` to 0xB,
 * returns 0xC.
 */
s32 BuildOrRepairSaveRecord(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {
    s32 result;

    if (state->subStep == 0) {
        state->prevMessageKind = 0;
        state->messageKind = 0x10;
        PrepareSaveCardFile(state);

        g_resetHandled = TRUE;
        SubmitCardWriteByNameJob(0, &state->cardStat, &state->cardFile);
        state->subStep = 1;
    }

    result = GetCardWorkerResult();
    switch (result) {
    case 0:
        state->messageKind = 0;
        g_resetHandled = FALSE;
        state->saveResult = 1;
        return 0;

    case -3:
        g_resetHandled = FALSE;
        state->messageKind = 1;
        return 0xC;

    default:
        g_resetHandled = FALSE;
        state->saveResult = 2;
        state->messageKind = 0xB;
        return 0xC;

    case -1:
        return -1;
    }
}

/**
 * @note Address: 0x8009E868
 * @note Size: 0x104
 * @note Match: 100% (fuzzy)
 *
 * Save-screen state (GAME_STATE_SAVE_SCREEN)'s own sub-state handler -
 * real caller: UpdateSaveScreenState (game/UpdateSaveScreenState.c),
 * entry 8 of its own 15-entry `g_saveScreenStateHandlers`
 * function-pointer dispatch table (indexed by `state->phase`, called
 * `(state, pad, dt)` - `pad`/`dt` unused here).
 *
 * One-time init (guarded by the byte flag at `state->subStep`): calls
 * `ShowSaveScreenMessage(state, 0x11)`, opens/starts something via
 * `OpenMemoryCardConfirmPopupAt(0x1B3, 0x154, 0)` caching its handle into `state->popup`.
 *
 * Every tick: polls `ProbeCardStatus(state, 0)` - result 3 also sets
 * `state->messageKind` to 1; results 2/3/anything>=4/negative all set the
 * return value to 1, results 0/1 leave it at -1. If still -1,
 * additionally polls `GetPadTriggerPopupResult(state->popup, &result)`: a nonzero
 * poll result with a zero `result` sets the return value to 0xB, a
 * nonzero `result` sets it to 0 and clears `state->saveResult`. Once the
 * return value is no longer -1, sets bit 0x4 on `state->widget`'s
 * flags, closes the handle via `ReleasePadTriggerPopupRecord(state->popup)`,
 * and clears `state->popup`.
 */
s32 SaveScreenPhase8(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {
    s32 result;
    s32 pollResult;

    result = -1;

    if (state->subStep == 0) {
        ShowSaveScreenMessage(state, 0x11);
        state->popup = OpenMemoryCardConfirmPopupAt(0x1B3, 0x154, 0);
        state->subStep = 1;
    }

    switch (ProbeCardStatus(state, 0)) {
    case 0:
    case 1:
        break;

    case 3:
        state->messageKind = 1;
        /* fallthrough */
    default:
        result = 1;
        break;
    }

    if (result == -1 && GetPadTriggerPopupResult(state->popup, &pollResult) != 0) {
        if (pollResult == 0) {
            result = 0xB;
        } else {
            result = 0;
            state->saveResult = 0;
        }
    }

    if (result != -1) {
        state->widget->flags |= 4;
        ReleasePadTriggerPopupRecord(state->popup);
        state->popup = NULL;
    }

    return result;
}

/**
 * @note Address: 0x8009E96C
 * @note Size: 0x248
 * @note Match: 100.00% (fuzzy)
 *
 * Save-screen state (GAME_STATE_SAVE_SCREEN)'s own sub-state handler - real caller:
 * UpdateSaveScreenState (game/UpdateSaveScreenState.c), entry 7 of its own
 * 15-entry `g_saveScreenStateHandlers` function-pointer dispatch table (indexed by
 * `state->phase`, called `(state, pad, dt)` - `pad`/`dt` unused here, kept for
 * signature consistency with sibling entries per
 * kero_dispatch_table_signature_consistency).
 *
 * One-time init (guarded by the byte flag at `state->subStep`): scans up to
 * `state->recordCount` entries of `state->records` looking for one whose
 * file name equals `kRibbitKingSaveMagic` ("RibbitKing\0") via
 * strcmp; if none match (loop runs out), returns 8 immediately without
 * setting the init flag (so the NEXT tick retries the same scan - the flag
 * is only latched once a match is found). On a match, calls
 * `SubmitCardReadByIdJob(0, record->fileNo, &state->cardFile)` for the matched
 * record and latches `state->subStep`.
 *
 * Every tick: dispatches on `GetCardWorkerResult()`'s result to pick the
 * next sub-state (`state->messageKind`) and a return status code, the same table
 * shape every sibling handler in this cluster uses - EXCEPT case 0, which
 * here does real extra work instead of just falling through: compares
 * `state->fileLength` against `GetConfigField0x44()`, and if they match,
 * runs a checksum check (`Crc32(state->crcTable, 0, saveData + 4, 0x414)`
 * against the checksum word stored at the start of the read file's
 * `cardFile.saveData`) gated behind
 * `GetConfigField0x38()`/`GetConfigFieldRatio0x34Over0x3C()`
 * threshold checks, then cross-checks the read save data's +4 word and +8
 * u64 against `g_saveDataBuffer`'s same header fields (return 0xE on
 * mismatch, 8 on match). If `state->fileLength` does NOT match
 * `GetConfigField0x44()`, returns a real branchless
 * `(g_saveDataBuffer[0x13] != 0) ? 8 : 9` (the exact `neg|or,srawi,+9` bit
 * trick retail uses, reproduced verbatim to match its real codegen).
 *
 * The buffer's +8..+0xF header is one u64, compared whole. The save data
 * is raw bytes (g_saveDataBuffer's image), so its header words are read
 * through casts, as g_saveDataBuffer's are.
 */
s32 ValidateSaveRecordMagicChecksum(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {
    s32 result;
    s32 index;

    if (state->subStep == 0) {
        index = 0;
        while (index < state->recordCount) {
            if (strcmp(state->records[index].stat.fileName, kRibbitKingSaveMagic) == 0) {
                break;
            }
            index += 1;
        }

        if (index >= state->recordCount) {
            return 8;
        }

        SubmitCardReadByIdJob(0, state->records[index].fileNo, &state->cardFile);
        state->subStep = 1;
    }

    result = GetCardWorkerResult();
    switch (result) {
    case 0:
        if (state->fileLength == GetConfigField0x44()) {
            u8 *saveData = state->cardFile.saveData;

            if (*(u32 *) saveData == Crc32(state->crcTable, 0, saveData + 4, 0x414)) {
                if (GetConfigField0x38() < 1) {
                    state->messageKind = 6;
                    return 0xC;
                }
                if (GetConfigFieldRatio0x34Over0x3C() < 2) {
                    state->messageKind = 7;
                    return 0xC;
                }
                if (g_saveDataBuffer.saveId != *(u32 *) (saveData + 4) ||
                    g_saveDataBuffer.createdTime != *(u64 *) (saveData + 8)) {
                    return 0xE;
                }
                return 8;
            }
            state->messageKind = 3;
            return 9;
        }
        return ((s32) (-(s32) g_saveDataBuffer.isNewFile | g_saveDataBuffer.isNewFile) >> 0x1F) + 9;

    case -4:
        return 8;

    case -13:
    case -6:
        return 0xA;

    case -3:
        state->messageKind = 1;
        return 1;

    case -2:
        state->messageKind = 5;
        return 0xC;

    case -5:
    case -128:
        state->messageKind = 4;
        return 0xC;

    default:
        return 1;

    case -1:
        return -1;
    }
}

/**
 * @note Address: 0x8009EBB4
 * @note Size: 0xDC
 * @note Match: 100% (fuzzy)
 *
 * Save-screen state (GAME_STATE_SAVE_SCREEN)'s own sub-state handler -
 * real caller: UpdateSaveScreenState (game/UpdateSaveScreenState.c),
 * entry 6 of its own 15-entry `g_saveScreenStateHandlers`
 * function-pointer dispatch table (indexed by `state->phase`, called
 * `(state, pad, dt)` - `pad`/`dt` unused here). One-time init (guarded
 * by the byte flag at `state->subStep`) calls
 * `SubmitCardScanRecordsJob(0, state+0x520)`, then every tick
 * dispatches on `GetCardWorkerResult()`'s result to pick the next
 * sub-state (`state->messageKind`) and a return status code.
 */
s32 UpdateSaveCardWritePhase(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {
    s32 result;
    s32 cfg64;

    if (state->subStep == 0) {
        SubmitCardScanRecordsJob(0, state->records);
        state->subStep = 1;
    }

    result = GetCardWorkerResult();
    switch (result) {
    case -3:
        state->messageKind = 1;
    default:
        return 1;

    case 0:
        cfg64 = GetConfigField0x64();
        if (cfg64 > 0) {
            state->recordCount = cfg64;
            return 7;
        }
        if (GetConfigField0x38() >= 2) {
            if (GetConfigFieldRatio0x34Over0x3C() >= 4) {
                return 8;
            }
            state->messageKind = 7;
            return 0xC;
        }
        state->messageKind = 6;
        return 0xC;

    case -1:
        return -1;
    }
}

/**
 * @note Address: 0x8009EC90
 * @note Size: 0xF8
 * @note Match: 100% (fuzzy)
 *
 * Save-screen state (GAME_STATE_SAVE_SCREEN)'s own sub-state handler -
 * real caller: UpdateSaveScreenState (game/UpdateSaveScreenState.c),
 * entry 5 of its own 15-entry `g_saveScreenStateHandlers`
 * function-pointer dispatch table (indexed by `state->phase`, called
 * `(state, pad, dt)` - `pad`/`dt` unused here). One-time init (guarded
 * by the byte flag at `state->subStep`) calls
 * `SubmitCardMountJob(0, state+0x2D49E0)` to mount the memory card
 * into a work area embedded in this save-screen state, then every tick
 * dispatches on `GetCardWorkerResult()`'s result (the mount job's
 * own cached CARD_RESULT_* completion code) to pick the next sub-state
 * (`state->messageKind`, or `state->cardMounted` for the 0 case) and a return
 * status code.
 */
s32 UpdateSaveCardMountPhase(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {
    s32 result;

    if (state->subStep == 0) {
        SubmitCardMountJob(0, state->workArea);
        state->subStep = 1;
    }

    result = GetCardWorkerResult();
    switch (result) {
    case 0:
        state->cardMounted = 1;
        return 6;

    case -13:
    case -6:
        state->messageKind = 2;
        return 0xA;

    case -3:
        state->messageKind = 1;
        return 0xC;

    case -2:
        state->messageKind = 5;
        return 0xC;

    case -5:
    case -128:
        state->messageKind = 4;
        return 0xC;

    default:
        return -1;
    }
}

/**
 * @note Address: 0x8009ED88
 * @note Size: 0xE4
 * @note Match: 100% (fuzzy)
 *
 * One-time-init clears `recordCount`, `unk69` and `cardStatus` (guarded
 * by `subStep`). If `arg1`'s own +0x8 flags word has
 * bit 0x200 set, plays UI sound 0x17B, clears `saveResult`, and
 * returns 0 early. Otherwise calls ProbeCardStatus(arg0, 0); if the result
 * differs from the cached `cardStatus`, updates it and (for result
 * 1/2/3 only) sets `messageKind` to 0/5/1 respectively, returning
 * 5 only for the result==1 case (else -1). `result` must stay
 * declared/initialized before `b` to match retail's register assignment.
 */
s32 PollCardStatusOrCancel(SaveSlotSelectState *arg0, void *arg1) {
    s32 result = -1;
    u8 *b = (u8 *) arg1;
    s32 newState;

    if (arg0->subStep == 0) {
        arg0->recordCount = 0;
        arg0->unk69 = 0;
        arg0->cardStatus = 0;
        arg0->subStep = 1;
    }
    if (*(s32 *) (b + 8) & 0x200) {
        PlayUISound(0x17b);
        arg0->saveResult = 0;
        return 0;
    }
    newState = ProbeCardStatus(arg0, 0);
    if (arg0->cardStatus != newState) {
        arg0->cardStatus = (u8) newState;
        switch (newState) {
        case 1:
            result = 5;
            arg0->messageKind = 0;
            break;
        case 3:
            arg0->messageKind = 1;
            break;
        case 2:
            arg0->messageKind = 5;
            break;
        }
    }
    return result;
}

/**
 * @note Address: 0x8009EE6C
 * @note Size: 0xDC
 * @note Match: 100% (fuzzy)
 *
 * First-time init of a state block (`subStep` guard): resets
 * several flag/counter bytes and clears bits 16..19 of `flags`, then
 * (if `cardMounted` is set) calls SubmitCardUnmountJob(0). Afterward,
 * if `cardMounted` is still set, reads GetCardWorkerResult() and
 * either clears `cardMounted` (result in [-1,1)) or calls
 * SubmitCardUnmountJob(0) again (result outside that range, or
 * == -3) - result == -1 does neither. Returns -1 if `cardMounted` is set,
 * else 2.
 */
s32 InitConfigDependentState(SaveSlotSelectState *arg0) {
    s32 temp_r3;
    s32 var_r3;

    if (arg0->subStep == 0) {
        arg0->flags &= 0xFFF0FFFF;
        arg0->recordCount = 0;
        arg0->unk69 = 0;
        arg0->cardStatus = 0;
        arg0->cursor = 0;
        arg0->newSaveFile = 1;
        arg0->unk6E = 1;
        arg0->savedSlotCount = 0;
        arg0->messageKind = 0;
        if (arg0->cardMounted != 0) {
            SubmitCardUnmountJob(0);
        }
        arg0->subStep = 1;
    }
    if (arg0->cardMounted != 0) {
        temp_r3 = GetCardWorkerResult();
        if (temp_r3 != -1) {
            if (temp_r3 < -1) {
                if (temp_r3 == -3) {
                    goto block_10;
                }
                goto block_11;
            }
            if (temp_r3 < 1) {
block_10:
                arg0->cardMounted = 0;
            } else {
block_11:
                SubmitCardUnmountJob(0);
            }
        }
    }
    var_r3 = 2;
    if (arg0->cardMounted != 0) {
        var_r3 = -1;
    }
    return var_r3;
}

/* SubmitCardUnmountJob(0)/StopCardWorkerThread(0) (was
 * fn_800AF078/fn_800AE764 - see include/game/CardWorkerState.h for the
 * full card-worker-thread cluster): unmount channel 0's memory card and
 * tell the background card-job worker thread to exit. Reused verbatim
 * at every other g_screenFadeOverlay-completion site in the project
 * (game/GameBoot.c, game/InitConfigDependentState.c,
 * game/SaveSlotPhaseInit.c, game/ReprobeCardAfterUnmount.c) - a generic shared "leaving
 * a card-using screen" cleanup pair, not something specific to Movie
 * state. */

/**
 * @note Address: 0x8009EF48
 * @note Size: 0x1A4
 *
 * Save screen phases 3 and 4: fades to black (kSaveScreenFadeColorStart
 * to kSaveScreenFadeColorEnd), unmounting the memory card if it is
 * mounted (otherwise just stopping the card worker) and waiting for that
 * job. Once the fade is done and the card worker is idle it leaves the
 * save screen: to state 0 if the scripts' dialogue answer was yes, else
 * back to the previous state. `pad` and `dt` are unused.
 */
s32 WaitAndFadeSaveScreenTransition(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {
    ActorEventRecordManager *events = g_scene->eventRecords;

    if (state->subStep == 0) {
        AlignedColor4f colorStart;
        AlignedColor4f colorEnd;

        colorStart.c = kSaveScreenFadeColorStart;
        colorEnd.c = kSaveScreenFadeColorEnd;

        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 2, &colorStart.c, &colorEnd.c, lbl_8029EB38, lbl_8029EB4C);
        SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);

        if (state->cardMounted != 0) {
            SubmitCardUnmountJob(0);
        } else {
            StopCardWorkerThread(0);
        }

        state->subStep = 1;
    }

    if (state->cardMounted != 0) {
        if (GetCardWorkerResult() == 0) {
            state->cardMounted = 0;
            StopCardWorkerThread(0);
        } else {
            return -1;
        }
    }

    if (g_screenFadeOverlay.elapsed >= g_screenFadeOverlay.duration && GetCardWorkerResult() == 0) {
        if (events->dialogChoice != 1) {
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            g_nextGameStateIndex = g_prevGameStateIndex;
        } else {
            g_gameStateFlags |= GAME_STATE_FLAG_TRANSITION_PENDING;
            g_nextGameStateIndex = 0;
        }
    }

    return -1;
}

/**
 * @note Address: 0x8009F0EC
 * @note Size: 0x240
 *
 * Save screen phase 0: runs the save dialogue with the event scripts.
 * The first frame hides the widget, drops any popup, starts the dialogue
 * at step 10 with the save result (after another phase) or at step 0,
 * and unmounts the memory card if mounted; the unmount is retried until
 * the card worker reports done (0) or no card (-3).
 *
 * By dialogStep: 0 and 2 put the cursor on yes and no; 1 and 3 ask yes
 * or no (up/down moves, A answers with the cursor, B cancels with -1)
 * and advance the step; 5 and 6 go to phases 3 and 4; 10 shows the save
 * result; 20 counts the save (the 50th unlocks King Hippity-Hop,
 * UnlockBottleCap 0x29) and returns phase 1.
 *
 * NonMatching: the code matches, but its jump table belongs to the save
 * screen TU's .data (0x80172BC0 onward, with g_saveScreenStateHandlers),
 * which a unit on its own can't reach at the 4-aligned 0x80172CCC.
 */
s32 UpdateSaveScreenActorState(SaveSlotSelectState *state, PadSlot *pad, f32 dt) {
    ActorEventRecordManager *events = g_scene->eventRecords;
    u32 bits;

    if (state->subStep == 0) {
        state->widget->flags |= 4;

        if (state->popup != NULL) {
            ReleasePadTriggerPopupRecord(state->popup);
            state->popup = NULL;
        }

        if (state->prevPhase != 0) {
            events->dialogStep = 0xA;
            events->dialogChoice = state->saveResult;
        } else {
            events->dialogStep = 0;
        }

        if (state->cardMounted != 0) {
            SubmitCardUnmountJob(0);
        }

        state->subStep += 1;
    }

    if (state->cardMounted != 0) {
        switch (GetCardWorkerResult()) {
        case -1:
            break;
        case -3:
        case 0:
            state->cardMounted = 0;
            break;
        default:
            SubmitCardUnmountJob(0);
            break;
        }
    }

    switch (events->dialogStep) {
    case 0:
        state->cursor = 0;
        break;

    case 1:
    case 3:
        state->flags |= 1;

        if ((pad->trg & (PAD_BUTTON_DOWN | PAD_BUTTON_UP | PAD_SYNTH_SUBSTICK_UP |
                PAD_SYNTH_SUBSTICK_DOWN | PAD_SYNTH_STICK_UP | PAD_SYNTH_STICK_DOWN)) != 0) {
            state->cursor ^= 1;
            PlayUISound(0x177);
        }

        bits = pad->trg;
        if (bits & (PAD_BUTTON_B | PAD_BUTTON_A)) {
            if (bits & PAD_BUTTON_B) {
                PlayUISound(0x17B);
                events->dialogChoice = -1;
            } else if (bits & PAD_BUTTON_A) {
                events->dialogChoice = (state->cursor == 0);
                PlayUISound(0x178);
            }
            events->dialogStep += 1;
            state->flags &= ~1;
        }
        break;

    case 2:
        state->cursor = 1;
        break;

    case 5:
        return 3;

    case 6:
        return 4;

    case 10:
        state->cursor = (state->saveResult == 1);
        break;

    case 20:
        if (g_currentSaveSlot->saveCount < 50 && ++g_currentSaveSlot->saveCount >= 50) {
            UnlockBottleCap(0x29);
        }
        state->saveResult = 0;
        return 1;

    default:
        break;
    }

    return -1;
}

/* Real 1-arg signature confirmed via this call site (called once per
 * elapsed-frame loop iteration with just `state`, return value unused) -
 * not yet independently landed; size 0x2C4 suggests real per-frame movie
 * UI/text-crawl work, not confirmed further. */

/**
 * @note Address: 0x8009F32C
 * @note Size: 0x2A0
 * @note Match: 99.88% (fuzzy)
 *
 * GAME_STATE_SAVE_SCREEN (10)'s real per-frame update handler - see
 * game/GameStates.c's own dispatch table. Real signature is
 * `(s32 elapsedFrames)` (NOT the stale 0-arg prototype
 * include/game/UpdateSaveScreenState.h previously had - fixed alongside
 * this file), same "elapsed-frame catch-up loop" convention already
 * confirmed for game/SaveSlotSelectState.c's own
 * UpdateSaveSlotSelectState - this function is in fact
 * near-byte-identical in shape to that one (same field offsets for
 * `widget`/+0x10, `movie`/+0x54, `prevMessageKind`/+0x6D,
 * `messageKind`/+0x72, same shared g_screenFadeOverlay/g_fadeState/
 * lbl_80169B4C globals, same tail housekeeping sequence), strongly
 * suggesting this is a shared "hub state" update idiom reused across
 * several game states (also seen in game/CharacterSelectState.c,
 * game/WorldHubStateUpdate.c, game/FrontEnd.c,
 * game/LevelStateUpdate.c).
 *
 * First advances `state->pulsePhase` (a continuously-running phase
 * accumulator, same role/wrap-at-`12*pi` idiom as
 * SaveSlotSelectState.pulsePhase) by `elapsedFrames * (1/30)`. Then runs
 * the elapsed-frame catch-up loop: advances `state->bgScrollPhase` (a free-
 * running counter wrapping at 0x780, same role as
 * SaveSlotSelectState.bgScrollPhase), refreshes `g_padStatus` via
 * UpdatePadSystem(0) on every iteration after the first, dispatches
 * through `g_saveScreenStateHandlers[state->phase](state, g_padStatus, 1/30)`
 * and applies any non-`-1`/non-same-index result as a phase transition
 * (saving the old index to `state->prevPhase`, resetting `state->subStep`'s
 * own first-tick flag - see WaitAndFadeSaveScreenTransition.c/UpdateSaveScreenActorState.c's own use of
 * both), updates the shared hint/message widget at `state->widget`
 * whenever `state->messageKind` (current message kind) differs from
 * `state->prevMessageKind` (the last-applied one) via fn_800BA768 +
 * SetWidgetRecordText(widget, lbl_80169B4C[GetLanguage()]
 * [messageKind-1]) - toggling the widget's own `+0x20` bit 2 to hide it
 * when messageKind is 0 - runs the message box per-frame tick
 * (UpdateTypewriterText(state->typewriter, dt)) and, if the movie
 * (`state->movie`) is set, UpdateMovieState(state->movie); ticks
 * `TickChampionSceneFrame(scene, dt)`/UpdateActiveWidgetRecords/UpdateActivePadTriggerPopupRecords(g_padStatus->
 * trg, dt) (generic per-tick actor/pad housekeeping, same calls
 * SaveSlotSelectState/CharacterSelectState/WorldHubState's own
 * update loops make) and advances g_screenFadeOverlay/g_fadeState
 * via AdvanceScreenFadeOverlay/UpdateFadeState when each is active.
 *
 * After the loop, if `g_frameUpdateSuspended` is 0: runs the shared
 * text-window/render-state reset (ResetRenderState/
 * SetTextRenderState), draws the movie's current frame via
 * DrawMovieFrame(state->movie) if set, calls DrawSaveScreenTextCrawl(state) (real per-
 * frame movie UI work, not independently decompiled), conditionally
 * ticks `DrawTypewriterText(state->typewriter)` when `state->phase==0`, then runs the
 * exact same "flush render queue" tail every sibling hub-state update
 * shares: DrawActiveWidgetRecords(); DrawActivePadTriggerPopupRecords(); draw g_screenFadeOverlay/
 * g_fadeState if active (DrawScreenFadeOverlay/DrawFadeState);
 * RestoreRenderState(); FinishFrameCopy(); and finally
 * MovieDrawDone(state->movie) if set.
 *
 * NonMatching: register numbering only (the int-to-float constant and
 * 1/30 swap f2/f3 in the pulse update).
 */
void UpdateSaveScreenState(s32 elapsedFrames) {
    SaveScreenStateHandler *handlers;
    s32 i;
    SaveSlotSelectState *state = g_saveSlotSelectState;
    Scene *scene = g_scene;

    state->pulsePhase += (f32) elapsedFrames * (1.0f / 30.0f);
    if (state->pulsePhase > (12.0f * PI_F)) {
        state->pulsePhase -= (12.0f * PI_F);
    }

    /* Real disasm computes handlers', g_screenFadeOverlay's and
     * g_fadeState's own base addresses together right here
     * (immediately before the loop), not at function entry - same
     * placement game/SaveSlotSelectState.c's own UpdateSaveSlotSelectState
     * documents for its identical lbl_8016EFF0/g_screenFadeOverlay/
     * g_fadeState triple. */
    handlers = (SaveScreenStateHandler *) g_saveScreenStateHandlers;

    for (i = 0; i < elapsedFrames; i++) {
        s32 result;

        if (++state->bgScrollPhase >= 0x780) {
            state->bgScrollPhase = 0;
        }

        if (i > 0) {
            g_padStatus = UpdatePadSystem(0);
        }

        result = handlers[state->phase](state, g_padStatus, 1.0f / 30.0f);
        if (result >= 0 && result != state->phase) {
            state->prevPhase = state->phase;
            state->phase = (u8) result;
            state->subStep = 0;
        }

        if (state->messageKind != state->prevMessageKind) {
            fn_800BA768(state->widget);
            if (state->messageKind > 0) {
                SetWidgetRecordText(state->widget, lbl_80169B4C[GetLanguage()][state->messageKind - 1]);
                state->widget->flags &= ~4;
            } else {
                state->widget->flags |= 4;
            }
            state->prevMessageKind = (u8) state->messageKind;
        }

        TickChampionSceneFrame(scene, 1.0f / 30.0f);
        UpdateActiveWidgetRecords((s32) g_padStatus->trg, 1.0f / 30.0f);
        UpdateActivePadTriggerPopupRecords((s32) g_padStatus->trg, 1.0f / 30.0f);

        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            AdvanceScreenFadeOverlay(&g_screenFadeOverlay, 1.0f / 30.0f);
        }
        if (g_fadeState.phase != 0) {
            UpdateFadeState(&g_fadeState, 1.0f / 30.0f);
        }

        if (state->movie != NULL) {
            UpdateMovieState(state->movie, 1.0f / 30.0f);
        }

        UpdateTypewriterText(state->typewriter, 1.0f / 30.0f);
    }

    if (g_frameUpdateSuspended == 0) {
        ResetRenderState();
        SetTextRenderState();

        if (state->movie != NULL) {
            DrawMovieFrame(state->movie);
        }

        DrawSaveScreenTextCrawl(state);

        if (state->phase == 0) {
            DrawTypewriterText(state->typewriter);
        }

        DrawActiveWidgetRecords();
        DrawActivePadTriggerPopupRecords();
        if (g_screenFadeOverlay.kind != SCREEN_FADE_OVERLAY_KIND_INACTIVE) {
            DrawScreenFadeOverlay(&g_screenFadeOverlay);
        }
        if (g_fadeState.phase != 0) {
            DrawFadeState(&g_fadeState);
        }
        RestoreRenderState();
        FinishFrameCopy();
        if (state->movie != NULL) {
            MovieDrawDone(state->movie);
        }
    }
}

/* Real 2-arg signature confirmed via this call site (called with (0,
 * 0)); not yet independently landed. */
/* Real 1-arg signature confirmed via this call site (called with the
 * state's widget); real name via symbols.txt, not yet
 * independently landed. */
/* Real call-site argument NOT confirmed - no explicit register load
 * precedes either of these 2 calls in retail's own disasm (see this
 * file's own top comment), so whatever value r3 happens to hold at each
 * site (DestroyTypewriterText's own return, unconfirmed) may just be
 * leftover, not a deliberate argument. Declared 0-arg here rather than
 * guessing a signature from a coincidental register value - same
 * functions game/ExitJpTitleState.c calls, whose own comment
 * previously (wrongly) asserted a confirmed 1-arg `state` signature for
 * the identical reason; that file needs the same correction. */

/**
 * @note Address: 0x8009F5CC
 * @note Size: 0x9C
 * @note Match: 100% (fuzzy)
 *
 * GAME_STATE_SAVE_SCREEN (10)'s real exit handler: mutes the ambient
 * sound channel; conditionally releases the state's widget
 * via FreeRecordHeapBuffers and its movie via DestroyMovie;
 * conditionally frees its dvdAssetList via Z_Free
 * (clearing it); calls DestroyTypewriterText(state->typewriter) then
 * FreeAllWidgetRecords()/ReleaseAllPadTriggerPopupRecords() (both 0-arg); resets the scene;
 * frees the whole state blob via Z_Free; clears the state
 * pointer.
 */
void ExitSaveScreenState(void) {
    SetAmbientSoundChannel(0, 0);
    if (g_saveSlotSelectState->widget != NULL) {
        FreeRecordHeapBuffers(g_saveSlotSelectState->widget);
    }
    if (g_saveSlotSelectState->movie != NULL) {
        DestroyMovie(g_saveSlotSelectState->movie);
    }
    if (g_saveSlotSelectState->dvdAssetList != NULL) {
        Z_Free(g_saveSlotSelectState->dvdAssetList);
        g_saveSlotSelectState->dvdAssetList = NULL;
    }
    DestroyTypewriterText(g_saveSlotSelectState->typewriter);
    FreeAllWidgetRecords();
    ReleaseAllPadTriggerPopupRecords();
    ResetScene(g_scene);
    Z_Free(g_saveSlotSelectState);
    g_saveSlotSelectState = NULL;
}

/* Real .data object, size 0x80 (32 pointers) - see game/GetGlobalStateField.c's
 * own extern comment for the real definition (game/sweep_data/sweep_data_80167448.c's
 * `void *g_moviePaths[32] = {...}`), the movie file names. Index 22 is
 * the save screen's movie. */

/**
 * @note Address: 0x8009F668
 * @note Size: 0x2E8
 * @note Match: 98.92% (fuzzy)
 *
 * GAME_STATE_SAVE_SCREEN (10)'s real `init` handler - see
 * game/GameStates.c's own dispatch table. Allocates the state's own
 * 0x2E39E0-byte blob via `Z_Malloc`, zeroes its first 0x2DF9E0
 * bytes via `memset` (leaving the trailing ~0x4A00 bytes, including the
 * save-record scratch area `BuildOrRepairSaveRecord.c`/`ValidateSaveRecordMagicChecksum.c` already
 * established, uninitialized on purpose), and stores it into the
 * shared `g_saveSlotSelectState` pointer. Runs the cluster's shared per-screen
 * setup (`ResetScene`/`ResetFontAtlases`/2 confirmed-0-arg
 * calls `FreeAllWidgetRecords`/`ReleaseAllPadTriggerPopupRecords`, also seen in
 * game/ExitSaveScreenState.c), creates a typewriter message box into
 * `state->typewriter` via `CreateTypewriterText(0x100)` (same allocator
 * game/WaitAndFadeSaveScreenTransition.c's cluster siblings use elsewhere), then
 * synchronously streams `savetex.cat` (`g_stateAssetTable[7]`'s own
 * neighboring `.sdata:0x8029BC50`-family texture-catalog slot, NOT
 * `g_stateAssetTable` itself - see kero_save_screen_bathroom_easter_egg
 * memory for the full trace of why `g_stateAssetTable[7]`'s own
 * `save.db` slot is computed here but passed to `LoadStateScene` which
 * provably never reads it) via `LoadDvdAssetEntry`, binding each of the
 * loaded sub-asset's own `[start,end)` byte ranges into a
 * `state->textures[i]` via
 * `FlushTextureCacheEntry` (4-arg local shape, same
 * convention as game/FrontEndEntry.c/game/ResultsState.c) and
 * stashing the raw loaded buffer into `state->dvdAssetList`.
 *
 * Allocates the shared hint/message widget via `AllocWidgetRecord(0x20, 0xE0,
 * 0x14, 8)` into `state->widget`, and if that succeeds, sets up its
 * flags, text offsets and color, flushes it via `fn_800BAF34`, widens
 * `boxWidth` by 0xA, and sets flags bit 0x4 (the "message hidden" flag
 * every sibling dispatch handler in this cluster toggles).
 *
 * Sets `state->fileLength` to `0x4000`, starts the card worker thread on
 * `state->workerStack`, builds the save code's CRC-32 table in
 * `state->crcTable` with `MakeCrc32Table`, sets `state->newSaveFile`, and
 * allocates the save screen's movie (`state->movie`) via `CreateMovie`. If that
 * succeeds, sizes it full screen, then opens movie 22 from g_moviePaths
 * (from memory, looping) and plays it. Finally clears `scene->unk44->unk14` (the
 * actor's own internal 21-way sub-phase index `UpdateSaveScreenActorState.c` already
 * established) back to 0.
 *
 * Starts the fade-IN (opposite direction of `WaitAndFadeSaveScreenTransition.c`'s own
 * fade-OUT): `SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1,
 * kSaveScreenFadeInColorStart{0,0,0,1.0f}, kSaveScreenFadeInColorEnd
 * {0,0,0,0}, ...)`, sets `g_screenFadeOverlay.flags |= 1`, flushes it via
 * `SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1)`, clears `g_fadeState[0]`,
 * and calls `SetAmbientSoundChannel(0, 6)` (the save screen's own
 * ambient loop channel - same helper game/ExitSaveScreenState.c's
 * own `SetAmbientSoundChannel(0, 0)` mutes on exit). Sets
 * `g_frameTimeNeedsReset` to 1.
 *
 * NonMatching: register numbering only (`scene` and `state` swap r30/r31,
 * and the sub-asset copy loop's cursors are numbered differently).
 */
void InitSaveScreenState(void) {
    Scene *scene = g_scene;
    SaveSlotSelectState *state;
    void *buffer;
    s32 sizeOut;

    g_resetHandled = FALSE;
    state = Z_Malloc(0x2E39E0);
    g_saveSlotSelectState = state;
    if (state != NULL) {
        void *actor;

        memset(state, 0, 0x2DF9E0);
        ResetScene(scene);
        ResetFontAtlases();
        FreeAllWidgetRecords();
        ReleaseAllPadTriggerPopupRecords();
        state->typewriter = CreateTypewriterText(0x100);

        SetDvdReadMode(1);
        LoadStateScene(scene, &g_stateAssetTable[7], FALSE, NULL);

        buffer = LoadDvdAssetEntry(&g_saveTexCatPath, &sizeOut);
        if (buffer != NULL) {
            s32 count = *(s32 *) buffer;
            s32 i;

            for (i = 0; i < count; i++) {
                u32 start = *(u32 *) ((u8 *) buffer + 4 + i * 4);
                u32 end = *(u32 *) ((u8 *) buffer + 8 + i * 4);

                FlushTextureCacheEntry(
                    &state->textures[i],
                    (u8 *) buffer + start,
                    end - start,
                    0x530);
            }
        }
        state->dvdAssetList = buffer;
        SetSyncDvdRead();

        state->widget = AllocWidgetRecord(0x20, 0xE0, 0x14, 8);
        if (state->widget != NULL) {
            state->widget->flags &= ~0x2000;
            state->widget->flags |= 0x8400;
            SetWidgetTextOrigin(state->widget, 0x14, 0x10);
            state->widget->color = 0xC8FF;
            fn_800BAF34(state->widget, 0xA, 0x16);
            state->widget->boxWidth += 0xA;
            state->widget->flags |= 4;
        }

        state->fileLength = 0x4000;
        StartCardWorkerThread(state->workerStack + sizeof(state->workerStack), sizeof(state->workerStack), 0x12);
        MakeCrc32Table(state->crcTable);
        state->newSaveFile = 1;

        state->movie = CreateMovie();
        if (state->movie != NULL) {
            SetMovieDrawRect(state->movie, 0, 0, 0x280, 0x1E0);
            SetDvdReadMode(1);
            if (OpenMovie(state->movie, &g_moviePaths[22], TRUE, TRUE)) {
                PlayMovie(state->movie);
            }
            SetSyncDvdRead();
        }

        actor = scene->eventRecords;
        *(s32 *) ((u8 *) actor + 0x14) = 0;
    }

    {
        AlignedColor4f colorStart;
        AlignedColor4f colorEnd;

        colorStart.c = kSaveScreenFadeInColorStart;
        colorEnd.c = kSaveScreenFadeInColorEnd;

        SetScreenFadeOverlayThresholds(&g_screenFadeOverlay, 1, &colorStart.c, &colorEnd.c, lbl_8029EB38, lbl_8029EB60);
    }
    g_screenFadeOverlay.flags |= 1;
    SetScreenFadeOverlayEasingType(&g_screenFadeOverlay, 1);
    g_fadeState.phase = 0;
    SetAmbientSoundChannel(0, 6);
    g_frameTimeNeedsReset = 1;
}
