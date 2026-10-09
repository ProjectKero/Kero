#ifndef GAME_PICWICKSCREEN_H
#define GAME_PICWICKSCREEN_H

#include <dolphin/types.h>
#include "game/GameSystem.h"
#include "game/DrawQuad.h"
#include "game/ApproachValue.h"
#include "game/OverlayFade.h"

void UpdatePicwickState(s32 elapsedFrames);

/* The Picwick screen's (game state 4) real outer per-catch-up-frame loop
 * - called once per frame from game/PicwickState_2.c's UpdatePicwickState
 * as `UpdatePicwickScreenFrame(g_picwickState, arg)`. See src/game/UpdatePicwickScreenFrame.c for the
 * full writeup. */
void UpdatePicwickScreenFrame(struct PicwickScreen *state, s32 frames);

/* The Picwick screen's (game state 4, see GAME_STATE_PICWICK) real
 * per-catch-up-frame state-machine body - called once per frame from
 * UpdatePicwickScreenFrame (game/UpdatePicwickScreenFrame.c, now decompiled - game/PicwickState_2.c's
 * UpdatePicwickState forwards to this via UpdatePicwickScreenFrame, the outer
 * pad-polling loop) as `fn_8005B898(state, state->pad0)`, i.e.
 * `UpdatePicwickMenuGrid(state, state's own cached PadSlot *)`. See
 * src/game/PicwickMenuGrid.c for the full writeup. */
void UpdatePicwickMenuGrid(struct PicwickScreen *state, PadSlot *pad);

/* Picwick's own (game state 4) real top-level per-frame draw dispatcher -
 * called once per frame from game/PicwickState_2.c's UpdatePicwickState.
 * See src/game/DrawPicwickScreenFrame.c for the full writeup. */
void DrawPicwickScreenFrame(struct PicwickScreen *state);

void DrawPicwickScreenBackdrop(struct PicwickScreen *state);

void DrawPicwickItemsTab(struct PicwickScreen *state);

/* Picwick's own FROGS-tab draw half - see src/game/DrawPicwickFrogsTab.c
 * for the full writeup. Called from DrawPicwickScreenFrame (game/DrawPicwickScreenFrame.c, now
 * decompiled - game/PicwickState_2.c's UpdatePicwickState -> DrawPicwickScreenFrame)
 * only while the tab's own crossfade byte at `state+0x20` is nonzero, the
 * SAME gate byte this function reads again internally to build its own
 * text colors. */
void DrawPicwickFrogsTab(struct PicwickScreen *state);

void DrawPicwickOptionsTab(struct PicwickScreen *state);

void DrawPicwickSelectionWindow(struct PicwickScreen *state);

void ExitPicwickState(void);

void InitPicwickState(void);

extern TexturedRect g_picwickFrameRects[102];  /* panel, headers and the frog tab's style rectangles */

extern TexturedRect g_picwickTabRects[45];     /* tab strip, fade overlays and badges */

extern TexturedRect g_picwickBadgeRects[18];

/* Set when the shop opened the Picwick screen, so leaving it returns to the
 * shop rather than the world hub. */
extern u8 g_picwickFromShop;

#endif
