#ifndef GAME_SAVESLOTSELECTSTATE_H
#define GAME_SAVESLOTSELECTSTATE_H

#include <dolphin/types.h>
#include "game/WidgetRecord.h"
#include "game/TypewriterText.h"

/* The persistent per-instance state for `g_gameStates[GAME_STATE_SAVE_SLOT_SELECT]`/
 * `g_gameStates[GAME_STATE_SAVE_SLOT_DELETE]` (see include/game/GameState.h) -
 * i.e. the block `InitSaveSlotSelectState` allocates and stores into the
 * global pointer variable `g_saveSlotSelectState`, which `UpdateSaveSlotSelectState`
 * and `ExitSaveSlotSelectState` (all 3 still raw asm, not yet ported to C)
 * read back every frame, and which this file's own
 * `DrawSaveSlotSelectScreen`/`DrawSaveSlotBox` also re-fetch
 * directly via that same global rather than receiving it as a parameter.
 *
 * NOT the same struct as `FrontEndState` (include/game/FrontEndState.h) - that one is
 * state 0's own g_frontEndState heap block, allocated/owned by a
 * completely different init function. This is a separate persistent block,
 * evidenced by its own global pointer variable and its own per-frame
 * dispatch table (`lbl_8016EFF0`, indexed by this struct's own `phase`
 * byte, called from inside `UpdateSaveSlotSelectState`'s per-elapsed-frame
 * catch-up loop - not yet independently decompiled).
 *
 * Real name/role: despite the historical "MovieState2" name (which predates
 * this investigation and was never based on decompiled content - just the
 * enum's guessed label), ground-truth disasm of this cluster shows no movie/
 * cutscene playback anywhere. Every real thing this state does - reading
 * `g_saveDataBuffer`'s 4 save-slot records directly (see include/game/
 * SaveSlotState.h), drawing each slot's own localized "Play Time"/"Money"/
 * "NEW" labels (see game/sweep_data/sweep_data_801696EC.c's `lbl_8016A058`/
 * `lbl_8016A088`), and tracking a live 0-3 `cursor` field - is exactly the
 * user-identified "PLAY WHICH GAME?" 4-save-slot picker screen shown at
 * boot. `mode` (below) most likely selects between this screen's 2 known
 * entry points: `GAME_STATE_SAVE_SLOT_SELECT` ("Start a game", cursor 0/1 from
 * `UpdateMainMenuState`) and `GAME_STATE_SAVE_SLOT_DELETE` ("Delete a saved
 * game", cursor 1) - both index the exact same
 * InitSaveSlotSelectState/UpdateSaveSlotSelectState/ExitSaveSlotSelectState triple
 * (confirmed via a raw g_gameStates table dump, see game/
 * FrontEndAwaitSaveSlotSelectLoad.c's own top comment), which only makes sense
 * if one shared implementation serves both a "pick a slot to play" flow and
 * a "pick a slot to delete" flow, gated by a single mode-like field - `mode`
 * is the strongest candidate found so far (it also picks between 2 distinct
 * icon-quad sets in `DrawSaveSlotSelectScreen`, and independently gates
 * which of 2 "kind" values `UpdateSaveSlotSelectState` passes to the shared
 * hint/message-box widget factory `fn_800BFC14` for its own X-held help
 * overlay - the same generic factory FrontEndState.helpOverlayHandle uses).
 *
 * Every field below is now CONFIRMED via InitSaveSlotSelectState/
 * UpdateSaveSlotSelectState/ExitSaveSlotSelectState's own real
 * disasm (game/SaveSlotSelectState.c) - fields with a real role are named;
 * genuinely still-unconfirmed spans are left as bare `padXX` byte ranges,
 * following this project's own "leave unconfirmed fields as bare offsets,
 * don't invent a false total size" convention (see include/game/
 * SaveSlotState.h). The struct's real total size is larger still than
 * `sizeof` reports here - the confirmed 0x2E39E0-byte GameHeapAlloc extends
 * past `messageKind` into a trailing TextureCacheEntry[] array (see
 * `bgTextureCacheIndex`'s own comment) and further asset/scratch space this
 * pass didn't need to name; never allocate one from this header alone. */
typedef struct SaveSlotSelectState {
    u8 phase;     /* +0x0 - dispatch index (0-17) into the shared 18-entry
                    * `lbl_8016EFF0` phase-handler table (see game/
                    * SaveSlotSelectState.c's own top comment) - same
                    * phase/prevPhase/result-driven-transition idiom as
                    * FrontEndState.phase, but maintained by
                    * UpdateSaveSlotSelectState itself rather than an
                    * outer dispatcher. */
    u8 prevPhase; /* +0x1 - the phase transitioned FROM, saved whenever
                    * `phase` changes. */
    s8 subStep;   /* +0x2 - reset to 0 every time `phase` changes; not
                    * otherwise read/written in the 3 lifecycle functions
                    * (presumably a per-phase-handler internal sub-step
                    * counter, same role as FrontEndState.initialized). */
    u8 cursor;    /* +0x3 - selected save-slot cursor, 0-3; also the boolean
                    * source (`cursor == slotIndex`) for each slot's own
                    * highlighted/dimmed draw state in DrawSaveSlotBox. */
    u8 pad04[0x8 - 0x4];
    f32 pulsePhase; /* +0x8 - CONFIRMED separate field from `bgScrollPhase`
                    * below: advanced ONCE per UpdateSaveSlotSelectState
                    * call (not per elapsed-frame-loop iteration) by
                    * `elapsedFrames / 30`, wrapping past 37.699112f (12*pi).
                    * Not read anywhere in this struct's own 3 lifecycle
                    * functions - likely feeds a continuous pulse/animation
                    * elsewhere (same real-time-accumulator idiom as
                    * MainMenuState.promptScale), not yet traced further. */
    u32 bgScrollPhase; /* +0xC - free-running counter UpdateSaveSlotSelectState
                    * advances by 1 every real elapsed-frame LOOP ITERATION
                    * (wraps at 0x780, same wrap value as FrontEndState.scrollPhase);
                    * drives the scrolling background tile grid below via a
                    * rotate-based offset, not a plain modulo. */
    WidgetRecord *widget; /* +0x10 - an AllocWidgetRecord-allocated UI widget/"record"
                    * handle (same allocator/class as CharacterSelectState.
                    * widget), used for the shared hint/message-box text via
                    * fn_800BA768 + SetWidgetRecordText whenever
                    * `messageKind` changes, and released via
                    * FreeRecordHeapBuffers on exit (NOT the generic
                    * ToggleRecordFlagAndTeardown teardown CharacterSelectState.widget
                    * uses). */
    u8 pad14[0x1C - 0x14];
    /* NOTE: +0x18 is a 2nd real pointer field (the
     * SetupHelpPopupWidget-allocated help-overlay handle, closed via
     * ReleasePadTriggerPopupRecord - same role as FrontEndState.helpOverlayHandle) but is folded
     * into pad14 here rather than double-declared; see game/
     * SaveSlotSelectState.c for the raw-offset access. */
    TypewriterText *typewriter; /* +0x1C - the save screen's typewriter text,
                    * ticked and drawn by UpdateSaveScreenState. */
    u8 pad20[0x28 - 0x20];
    s32 bgTextureCacheIndex; /* +0x28 - message-texture-cache slot index for
                    * the shared background/decoration atlas, same role as
                    * OptionsMenuState.bgTextureCacheIndex/FrontEndState's own
                    * entries[4].boundIndex. CONFIRMED this is really
                    * `((TextureCacheEntry *) (this + 0x20))[0].
                    * boundIndex` - InitSaveSlotSelectState populates a
                    * whole `TextureCacheEntry[]` run starting at
                    * +0x20 (one entry per loaded DVD sub-asset, see game/
                    * SaveSlotSelectState.c's own LoadSaveSlotSelectTextureAssets), of which this
                    * field is just entry 0's own `boundIndex`. */
    u8 pad2C[0x50 - 0x2C];
    void *dvdAssetList; /* +0x50 - the raw LoadDvdAssetEntry() return value
                    * (a small header + N sub-asset offset table, see
                    * LoadSaveSlotSelectTextureAssets), kept only so ExitSaveSlotSelectState
                    * can GameHeapFree it. */
    s32 *frameCopyPendingPtr; /* +0x54 - nonzero -> UpdateSaveSlotSelectState
                    * passes this pointer to ForwardToThpPlayerDrawDone once per
                    * elapsed-frame batch, and ExitSaveSlotSelectState
                    * separately calls fn_800BEF70(this) on it at exit - same
                    * "pending frame-copy" shape/name as WorldHubState.
                    * frameCopyPendingPtr/HolePreviewState.
                    * frameCopyPendingPtr (real `s32 *` per game/
                    * sweep_800BEC50.h). */
    u8 pad58[0x60 - 0x58];
    u8 mode;      /* +0x60 - 0/nonzero mode flag, see this header's own top
                    * comment; CONFIRMED set at Init time to
                    * `(g_gameStateIndex == GAME_STATE_SAVE_SLOT_DELETE)`.
                    * Selects between 2 icon-quad sets in
                    * DrawSaveSlotSelectScreen and, in
                    * UpdateSaveSlotSelectState, between 2 `kind` values
                    * (1/2) passed to SetupHelpPopupWidget. */
    s8 randPhaseA; /* +0x61 - re-rolled (mod 3) whenever `randTimerA` reloads. */
    s8 randPhaseB; /* +0x62 - re-rolled (mod 2) whenever `randTimerB` reloads. */
    u8 showHelpOverlay; /* +0x63 - CONFIRMED: gates the SetupHelpPopupWidget/
                    * ReleasePadTriggerPopupRecord open/close pair at +0x18 (see above), reset
                    * to 0 whenever `phase` changes (closing any open overlay
                    * on a phase transition). Same functional role as
                    * FrontEndState.xHeld but NOT the same field/mechanism (no
                    * button-held polling found in this struct's own 3
                    * lifecycle functions). */
    u16 randTimerA; /* +0x64 - counts down to 0 (decorative background
                    * animation pacing, decremented once per elapsed frame);
                    * on reaching 0, reloads to `180 + MTRandomSmall() % 240`
                    * and re-rolls `randPhaseA`. */
    u16 randTimerB; /* +0x66 - same idiom as randTimerA, paired with
                    * randPhaseB. */
    u8 pad68[0x6A - 0x68];
    u8 initialized; /* +0x6A - CONFIRMED written to 1 once at the end of
                    * InitSaveSlotSelectState; not read anywhere in
                    * this struct's own 3 lifecycle functions. */
    u8 pad6B[0x6D - 0x6B];
    u8 prevMessageKind; /* +0x6D - caches the last-applied `messageKind`
                    * (truncated to u8 - CONFIRMED real load is `lbz`, zero-
                    * extending, not `lbz`+sign-extend) so
                    * UpdateSaveSlotSelectState can detect a change and
                    * re-fetch/hide the localized hint message via `widget`
                    * above. */
    u8 pad6E[0x72 - 0x6E];
    s16 messageKind; /* +0x72 - 0 = hide the shared hint/message widget;
                    * N>0 = show localized message N of the per-language
                    * table at `lbl_80169B4C[GetLanguage()]` (1-based -
                    * the text is `lbl_80169B4C[lang][N - 1]`). */
} SaveSlotSelectState;

/* The save screen / save slot select state (both allocate this struct); NULL otherwise. */
extern SaveSlotSelectState *g_saveSlotSelectState;

#endif
