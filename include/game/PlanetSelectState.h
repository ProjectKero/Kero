#ifndef _GAME_PLANETSELECTSTATE
#define _GAME_PLANETSELECTSTATE

#include <dolphin/types.h>
#include "game/PadTriggerPopup.h"
#include "game/WorldHubCourse.h"
#include "game/CompareLevelTransitionParamRecords.h"
#include "game/GameSystem.h"
#include "game/TextureCacheEntry.h"
#include "game/TexObjCache.h"
#include "game/WidgetRecord.h"
#include "game/WidgetRecords.h"

/* One entry (0x20 bytes) of PlanetSelectPickPhase's selection list: the
 * slot's planet spin and its highlight crossfade. The rest of each entry is
 * unconfirmed. */
typedef struct PlanetSelectSlot {
    f32 spinAngle; /* 0x00: Y rotation of the slot's planet model, radians */
    f32 spinSpeed; /* 0x04: radians per second */
    f32 highlight; /* 0x08: 1.0 while this index is the committed selection,
                     * 0.0 otherwise - crossfades by +=/-= a per-tick delta
                     * while a transition is in progress. See
                     * PlanetSelectPickPhase's own comment. */
    u8 pad0C[0x20 - 0xC]; /* 0x0C: unconfirmed */
} PlanetSelectSlot;

/* Per-frame state for GAME_STATE_PLANET_SELECT (14) - see the
 * GameStateIndex enum in include/game/GameState.h for the 13->14->19->20
 * VS-mode chain. Allocated (Z_Malloc(0x230), zeroed) by
 * InitPlanetSelectState and pointed to by `g_selectScreenState`
 * (include/game/SelectScreenState.h).
 * Only fields touched by Init/Update/Exit are named here; the rest of the
 * 0x230 bytes are unknown. */
typedef struct PlanetSelectState {
    u8 phase;      /* 0x00: dispatch index into the 2-entry phase-handler table g_planetSelectPhaseHandlers (PlanetSelectPickPhase = phase 0, the main selection screen; PlanetSelectConfirmPhase = phase 1, the shared ScreenFadeOverlay "confirm and transition to GAME_STATE_NOW_LOADING" completion gate - see their own comments) */
    u8 prevPhase;  /* 0x01: previous phase, latched whenever phase changes */
    u8 phaseStarted; /* 0x02: "first tick since a phase change" flag, cleared alongside phase/prevPhase on a phase change - each phase handler uses it to gate its own once-per-phase-entry setup (PlanetSelectPickPhase: allocate+configure the name/portrait widget; PlanetSelectConfirmPhase: kick off the shared ScreenFadeOverlay non-visual completion timer) */
    u8 pad3[8 - 3]; /* 0x03: unconfirmed */
    f32 highlightPulsePhase; /* 0x08: advances by elapsedFrames/30 each Update call (real elapsed seconds, NOT a per-catch-up-tick value), wraps at 12*pi (~37.699, 37.69911f), and feeds a periodic blend (via SinPoly) into a pulsing red-tinted TEV color applied to a single BindTexture'd 2D quad - a highlight-glow pulse on the 2D tab quads. The planet carousel itself is turned by RotateWorldCarousel, not by this field. */
    WidgetRecord *widget; /* 0x0C: an AllocWidgetRecord-allocated UI widget/panel, used by PlanetSelectPickPhase to show the selected planet's name and description (via SetWidgetRecordText). Allocated on phase 0's own first tick (state->phaseStarted==0), freed (CloseWidgetRecord) and NULLed the moment a pick is confirmed. */
    u8 pad10[0x14 - 0x10]; /* 0x10: unconfirmed */
    PadTriggerPopupRecord *helpOverlayHandle; /* 0x14: an SetupHelpPopupWidget-allocated handle, freed via ReleasePadTriggerPopupRecord when state->helpRequested becomes 0 */
    u8 pad18[0x38 - 0x18]; /* 0x18: unconfirmed */
    PadSlot *pads[4]; /* 0x38: this frame's 4 cached PadSlot pointers, refreshed every catch-up tick (same shape as VsArenaSetupState.pads/HolePreviewState.pads) */
    u8 pad48[0xA0 - 0x48]; /* 0x48: unconfirmed */
    f32 transitionBlend; /* 0xA0: PlanetSelectPickPhase's own cursor-move easing scalar - 0.0 when idle (selectedIndex == targetIndex), eases by +=/-= dt toward +-1.0 while a move is in progress, snaps back to 0.0 and commits the move (selectedIndex = targetIndex) the tick it reaches/passes +-1.0. */
    s8 targetIndex; /* 0xA4: the index the cursor is easing toward via transitionBlend; equals selectedIndex whenever idle. */
    s8 selectedIndex; /* 0xA5: the committed selection index, 0-4 (wraps both directions over exactly 5 entries - see PlanetSelectPickPhase's own comment). Also used directly as this pick's "course group" (group*4+8..+11) once a pick is made - the same 5-group course layout ResultsStateExit uses when handing out rewards. */
    PlanetSelectSlot slots[5]; /* 0xA8..0x148: per-index highlight-crossfade records, see PlanetSelectSlot. */
    u8 pad148[0x154 - 0x148]; /* 0x148: unconfirmed gap before helpRequested */
    s32 helpRequested; /* 0x154: set while X is held in the pick phase; nonzero -> ensure helpOverlayHandle is allocated; zero -> ensure it's freed. Reset to 0 on a phase change */
    u8 pad158[0x16C - 0x158]; /* 0x158: unconfirmed */
    TextureCacheEntry texCacheEntry16C; /* 0x16C: the main selection-screen texture */
    TextureCacheEntry texCacheEntry178; /* 0x178: the confirm-panel texture, also the help popup's resourceSlot */
    u8 pad184[0x1A8 - 0x184]; /* 0x184: unconfirmed */
    void *dvdAssetEntry; /* 0x1A8: LoadDvdAssetEntry's own returned decompressed-asset pointer, cached for later use/teardown */
    u8 pad1AC[0x230 - 0x1AC]; /* 0x1AC: unconfirmed */
} PlanetSelectState;

#endif
