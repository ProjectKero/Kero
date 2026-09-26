#ifndef _GAME_CHARACTERSELECTSTATE
#define _GAME_CHARACTERSELECTSTATE

#include <dolphin/types.h>
#include "game/GameSystem.h"
#include "game/TextureCacheEntry.h"

/* Real per-index highlight-crossfade record for
 * MaybeCharacterSelectPickPhase's own selection list - CONFIRMED size 0x20
 * bytes/entry (real disasm indexes `(u8 *) state + index*0x20`, then reads
 * the SAME +0xB0 field every time - i.e. this is really `&state->slots[0] +
 * index*sizeof(CharacterSelectSlot)`, not raw pointer arithmetic on state
 * itself) and CONFIRMED leading f32 field (the only field either of this
 * pass's 2 landed functions touch); the remaining 0x1C bytes of each entry
 * are unconfirmed, not read/written anywhere in this pass. */
typedef struct CharacterSelectSlot {
    f32 highlight; /* 0x00: 1.0 while this index is the committed selection,
                     * 0.0 otherwise - crossfades by +=/-= a per-tick delta
                     * while a transition is in progress. See
                     * MaybeCharacterSelectPickPhase's own comment. */
    u8 pad4[0x20 - 4]; /* 0x04: unconfirmed */
} CharacterSelectSlot;

/* Real per-frame state for GAME_STATE_CHARACTER_SELECT (14) - see
 * include/game/GameState.h's own enum comment for the full 13->14->19->20
 * VS-mode chain evidence. Allocated (GameHeapAlloc(0x230), zeroed) by
 * InitCharacterSelectState and pointed to by `g_selectScreenState`
 * (include/game/SelectScreenState.h).
 * Only fields touched by Init/Update/Exit are named here; most of the
 * 0x230 bytes remain unconfirmed padding. */
typedef struct CharacterSelectState {
    u8 phase;      /* 0x00: dispatch index into the real 2-entry phase-handler table lbl_8029BD58 (MaybeCharacterSelectPickPhase = phase 0, the main selection screen; MaybeCharacterSelectConfirmPhase = phase 1, the shared ScreenFadeOverlay "confirm and transition to GAME_STATE_LOGO" completion gate - both landed 2026-09-05, see their own comments) */
    u8 prevPhase;  /* 0x01: previous phase, latched whenever phase changes */
    u8 unk2;       /* 0x02: "first tick since a phase change" flag, cleared alongside phase/prevPhase on a phase change - each phase handler uses it to gate its own once-per-phase-entry setup (MaybeCharacterSelectPickPhase: allocate+configure the name/portrait widget; MaybeCharacterSelectConfirmPhase: kick off the shared ScreenFadeOverlay non-visual completion timer) */
    u8 pad3[8 - 3]; /* 0x03: unconfirmed */
    f32 highlightPulsePhase; /* 0x08: advances by elapsedFrames/30 each Update call (real elapsed seconds, NOT a per-catch-up-tick value), wraps at 12*pi (~37.699, lbl_8029E568), and feeds a periodic blend (via SinPoly) into a pulsing red-tinted TEV color applied to a single BindTextTexture'd 2D quad - a highlight-glow pulse effect, NOT a 3D rotating carousel (that reading doesn't fit: TexturedRect is a flat 2D screen-space quad type project-wide, the wrap bound is 12*pi not 2*pi, and the value only ever feeds a color blend, never a transform/rotation matrix). Corrected 2026-09-05 after the user questioned the original "carousel" naming. */
    void *widget; /* 0x0C: an AllocWidgetRecord-allocated UI widget/panel (same generic "panel" object DrawableQuadSetters.c/game/fn_8006F690.c configure via the same +0x1C/+0x1D/+0x20/+0x38 fields), used by MaybeCharacterSelectPickPhase to show the selected index's own name/portrait label (via MaybeStoreDualSlotValue). Allocated on phase 0's own first tick (state->unk2==0), freed (ToggleRecordFlagAndTeardown) and NULLed the moment a pick is confirmed. */
    u8 pad10[0x14 - 0x10]; /* 0x10: unconfirmed */
    u32 helpOverlayHandle; /* 0x14: an SetupHubTransitionHintWidget-allocated handle, freed via ReleasePadTriggerPopupRecord when state->unk154 becomes 0 */
    u8 pad18[0x38 - 0x18]; /* 0x18: unconfirmed */
    PadSlot *pads[4]; /* 0x38: this frame's 4 cached PadSlot pointers, refreshed every catch-up tick (same shape as VsArenaSetupState.pads/HolePreviewState.pads) */
    u8 pad48[0xA0 - 0x48]; /* 0x48: unconfirmed */
    f32 transitionBlend; /* 0xA0: MaybeCharacterSelectPickPhase's own cursor-move easing scalar - 0.0 when idle (selectedIndex == targetIndex), eases by +=/-= dt toward +-1.0 while a move is in progress, snaps back to 0.0 and commits the move (selectedIndex = targetIndex) the tick it reaches/passes +-1.0. */
    u8 targetIndex; /* 0xA4: the index the cursor is easing toward via transitionBlend; equals selectedIndex whenever idle. */
    u8 selectedIndex; /* 0xA5: the committed selection index, 0-4 (wraps both directions over exactly 5 entries - see MaybeCharacterSelectPickPhase's own comment). Also reused directly as this pick's "course group" (group*4+8..+11) once confirmed - the SAME 5-group course layout game/ResultsStateExit.c's own comment already documents from the opposite (reward-time) side. */
    u8 pad_A6[0xB0 - 0xA6]; /* 0xA6: unconfirmed */
    CharacterSelectSlot slots[5]; /* 0xB0..0x150: per-index highlight-crossfade records, see CharacterSelectSlot's own comment. Ends exactly at 0x150 - does NOT reach/overlap unk154 below (a separate, independently-confirmed field starting 4 bytes later at 0x154). */
    u8 pad150[0x154 - 0x150]; /* 0x150: unconfirmed 4-byte gap before unk154 */
    s32 unk154;   /* 0x154: nonzero -> ensure helpOverlayHandle is allocated; zero -> ensure it's freed. Reset to 0 on a phase change */
    u8 pad158[0x16C - 0x158]; /* 0x158: unconfirmed */
    TextureCacheEntry texCacheEntry16C; /* 0x16C: a MaybeFlushTextureCacheEntry destination slot; its own +0x8 `boundIndex` (real absolute offset 0x174) is the BindTextTexture id for the main selection-screen draw - CONFIRMED: this field, not a separate scalar, was the real struct-layout bug that made the file's `texId174`/`texId180` fields declared out-of-sequence-order, corrupting every later field's offset (dvdAssetEntry compiled 8 bytes too high) until this fix. */
    TextureCacheEntry texCacheEntry178; /* 0x178: the OTHER of the same pair - ALSO reused as SetupHubTransitionHintWidget's own 3rd (out-buffer) argument in Update, a real per-call-site-confirmed pointer use (not the u32 scalar include/game/SetupHubTransitionHintWidget.h's header type implies at its OTHER call sites). Its own +0x8 `boundIndex` (absolute 0x180) is the 2nd (confirm-panel) BindTextTexture id. */
    u8 pad184[0x1A8 - 0x184]; /* 0x184: unconfirmed */
    void *dvdAssetEntry; /* 0x1A8: LoadDvdAssetEntry's own returned decompressed-asset pointer, cached for later use/teardown */
    u8 pad1AC[0x230 - 0x1AC]; /* 0x1AC: unconfirmed - real struct is confirmed 0x230 bytes total via InitCharacterSelectState's own GameHeapAlloc(0x230) call */
} CharacterSelectState;

/* GAME_STATE_CHARACTER_SELECT (14)'s real init/update/exit - see
 * include/game/CharacterSelectState.h's own struct writeup and
 * include/game/GameState.h's enum entry for the full evidence trail this
 * pass confirmed. This is Champion mode's own single-player character-
 * selection screen: a SEPARATE implementation from VS Mode's own "SELECT
 * A CHARACTER AND FROG" (game/UpdateVsArenaSetupState.c / that state's own
 * MaybeUpdateVsSetupWizard) - confirmed via a completely different state
 * shape (a 2-entry phase-handler table dispatch here vs. VS's own inline
 * cursor/exclusion-bitmask state machine there) and a completely
 * different struct layout/size (0x230 bytes here vs VsArenaSetupState's
 * much larger blob) - not shared code, not a duplicate. */
void InitCharacterSelectState(void);
void UpdateCharacterSelectState(s32 elapsedFrames);
void ExitCharacterSelectState(void);

/* lbl_8029BD58's own 2-entry phase-handler table - see each function's own
 * comment (in game/CharacterSelectState.c) for the full behavior writeup.
 * Both share the CharacterSelectPhaseFn signature (state, trg-OR, held-OR,
 * dt) that game/CharacterSelectState.c's own typedef already documents. */
s32 MaybeCharacterSelectPickPhase(CharacterSelectState *state, s32 trgOr, s32 heldOr, f32 dt);
s32 MaybeCharacterSelectConfirmPhase(CharacterSelectState *state, s32 trgOr, s32 heldOr, f32 dt);

/* The "who just leveled up an unlock" descriptor pointer: pointed at the
 * 0xC-byte lbl_802625C0 descriptor block by the character-select results,
 * read back (and NULL-checked) by the results screen, and cleared to NULL
 * on course-select init. */
extern u8 *lbl_8029C040;

#endif
