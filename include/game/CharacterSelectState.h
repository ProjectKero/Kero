#ifndef _GAME_CHARACTERSELECTSTATE
#define _GAME_CHARACTERSELECTSTATE

#include <dolphin/types.h>
#include "game/GameSystem.h"

/* Real per-frame state for GAME_STATE_CHARACTER_SELECT (14) - see
 * include/game/GameState.h's own enum comment for the full 13->14->19->20
 * VS-mode chain evidence. Allocated (GameHeapAlloc(0x230), zeroed) by
 * MaybeInitCharacterSelectState and pointed to by the real global
 * `lbl_8029C0A8` (see game/OSInternalStateGap1a.c's own placeholder `u8
 * lbl_8029C0A8[0x8]` reservation - like HolePreviewState's own
 * lbl_8029C1A0, that reservation only covers the leading bytes; the real
 * struct is 0x230 bytes total, confirmed by the Init allocation size).
 * Only fields touched by Init/Update/Exit are named here; most of the
 * 0x230 bytes remain unconfirmed padding. */
typedef struct CharacterSelectState {
    u8 phase;      /* 0x00: dispatch index into the real 2-entry phase-handler table lbl_8029BD58 (fn_80084370 phase 0 = main selection screen, fn_80084260 phase 1 = a much smaller confirm/exit screen - neither independently decompiled, out of this pass's scope) */
    u8 prevPhase;  /* 0x01: previous phase, latched whenever phase changes */
    u8 unk2;       /* 0x02: cleared alongside phase/prevPhase on a phase change */
    u8 pad3[8 - 3]; /* 0x03: unconfirmed */
    f32 highlightPulsePhase; /* 0x08: advances by elapsedFrames/30 each Update call (real elapsed seconds, NOT a per-catch-up-tick value), wraps at 12*pi (~37.699, lbl_8029E568), and feeds a periodic blend (via fn_80140A30) into a pulsing red-tinted TEV color applied to a single BindTextTexture'd 2D quad - a highlight-glow pulse effect, NOT a 3D rotating carousel (that reading doesn't fit: TexturedRect is a flat 2D screen-space quad type project-wide, the wrap bound is 12*pi not 2*pi, and the value only ever feeds a color blend, never a transform/rotation matrix). Corrected 2026-09-05 after the user questioned the original "carousel" naming. */
    u8 pad0C[0x14 - 0xC]; /* 0x0C: unconfirmed */
    u32 helpOverlayHandle; /* 0x14: an fn_800BFC14-allocated handle, freed via fn_800BC618 when state->unk154 becomes 0 */
    u8 pad18[0x38 - 0x18]; /* 0x18: unconfirmed */
    PadSlot *pads[4]; /* 0x38: this frame's 4 cached PadSlot pointers, refreshed every catch-up tick (same shape as VsArenaSetupState.pads/HolePreviewState.pads) */
    u8 pad48[0x154 - 0x48]; /* 0x48: unconfirmed */
    s32 unk154;   /* 0x154: nonzero -> ensure helpOverlayHandle is allocated; zero -> ensure it's freed. Reset to 0 on a phase change */
    u8 pad158[0x16C - 0x158]; /* 0x158: unconfirmed */
    u8 texCacheEntry16C[0xC]; /* 0x16C: a MaybeFlushMessageTextureCacheEntry destination slot, shape unconfirmed (see game/MessageTextureCache.c) */
    u8 texCacheEntry178[0xC]; /* 0x178: the OTHER of the same pair - ALSO reused as fn_800BFC14's own 3rd (out-buffer) argument in Update, a real per-call-site-confirmed pointer use (not the u32 scalar include/game/fn_800BFC14.h's header type implies at its OTHER call sites) */
    u32 texId174;  /* 0x174: BindTextTexture id for the main selection-screen draw */
    u32 texId180;  /* 0x180: BindTextTexture id for the 2nd (confirm-panel) draw */
    u8 pad184[0x1A8 - 0x184]; /* 0x184: unconfirmed */
    void *dvdAssetEntry; /* 0x1A8: LoadDvdAssetEntry's own returned decompressed-asset pointer, cached for later use/teardown */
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
void MaybeInitCharacterSelectState(void *gameStates, s32 prevState, s32 initFlag, s32 stateIndex);
void MaybeUpdateCharacterSelectState(s32 elapsedFrames);
void MaybeExitCharacterSelectState(void);

#endif
