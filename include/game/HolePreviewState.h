#ifndef _GAME_HOLEPREVIEWSTATE
#define _GAME_HOLEPREVIEWSTATE

#include <dolphin/types.h>
#include "game/TextWindow.h"
#include "game/Movie.h"
#include "game/GameSystem.h"
#include "game/GameSystem_2.h"
#include "game/OverlayFade.h"

/* Real per-frame state for GAME_STATE_HOLE_PREVIEW (19) - the "<World> /
 * Hole N" aerial course-layout map shown between holes (see
 * include/game/GameState.h's own enum comment for the real screenshot
 * evidence and the 13->14->19->20 VS-mode chain this state sits in).
 * Pointed to by `g_holePreviewState`. InitHolePreviewState allocates
 * 0x40 bytes; only the fields UpdateHolePreviewState/
 * UpdateHolePreviewLogic touch are named. */
typedef struct HolePreviewState {
    PadSlot *pads[4];    /* 0x00: this catch-up-tick's 4 cached PadSlot pointers, refreshed every tick (same shape as VsArenaSetupState.pads/PlanetSelectState.pads) */
    u8 pad10[0x14 - 0x10]; /* 0x10: unconfirmed */
    s32 stickXAccum;     /* 0x14: pad 0's accumulated horizontal stick tilt (deadzone-integrated, wraps at +-500 by +-200 - same idiom as VsArenaSetupState.stickXAccum) */
    s32 stickYAccum;     /* 0x18: pad 0's accumulated vertical stick tilt */
    f32 timer;           /* 0x1C: counts down by a fixed 1/30s tick each catch-up frame; crossing below 0.0 re-targets AND re-arms itself (see UpdateHolePreviewLogic) */
    u8 frameCounter;     /* 0x20: incremented once per catch-up tick, real consumer not confirmed here */
    u8 useRandomRetarget; /* 0x21: alternates the timer's own re-arm value between a deterministic MTRandom-seeded curve and a plain MTRandomSmall() coin-flip */
    u8 mode;             /* 0x22: the real "mode" byte include/game/GameState.h's own enum comment already documented from the byte-relocation scan - a 2-choice (0/1) cursor moved by up/down, PLUS 2 internal-only sentinel values (2/3) UpdateHolePreviewLogic itself can set as a deferred/pending action */
    u8 xHeld;            /* 0x23: 1 while PAD_BUTTON_X is held on pad 0 this tick - gates whether UpdateHolePreviewState draws the aerial map overlay at all */
    u8 pendingAction;    /* 0x24: 0 = normal per-frame draw; nonzero = a one-shot deferred action UpdateHolePreviewLogic queued (world-not-yet-cleared/tutorial-gate cases) - makes UpdateHolePreviewState take its alternate (AdvanceHolePreviewPendingAction per-catch-up-tick) branch next call instead of the normal map draw */
    u8 promptPhase;      /* 0x25: AdvanceHolePreviewPendingAction's own 4-phase sub-state counter (0=arm, 1=alloc+create message text window, 2=wait for close then dispatch the real followup, 3+=done) - see that function's own header comment */
    u8 pad26[0x28 - 0x26]; /* 0x26-0x27: unconfirmed */
    Movie *movie;        /* 0x28: the prompt video, if any; drawn by UpdateHolePreviewState */
    TextWindowState *textWindow; /* 0x2C: the prompt video's subtitles, drawn by UpdateHolePreviewState */
    OverlayFade fadeA;   /* 0x30: mode 0's panel */
    OverlayFade fadeB;   /* 0x38: mode 1's panel; the chosen mode's panel fades up as the other fades down */
} HolePreviewState;

/* The hole preview state, allocated by InitHolePreviewState and freed by
 * ExitHolePreviewState; NULL otherwise. */
extern HolePreviewState *g_holePreviewState;

#endif
