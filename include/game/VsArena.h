#ifndef GAME_VSARENA_H
#define GAME_VSARENA_H

#include <dolphin/types.h>
#include "game/VsArenaTables.h"
#include "game/VsArenaSetupState.h"
#include "game/ApproachValue.h"
#include "game/GameSystem.h"
#include "game/OverlayFade.h"
#include "game/DrawQuad.h"
#include "game/VsArenaSlotGrid.h"

/* Real 1-arg signature - forwards unchanged as UpdateVsArenaSetupState's
 * own `catchUpFrames` (see that function's own header), confirmed via
 * direct disasm: this function reads r3 at entry and forwards it
 * unchanged as that call's 2nd argument, same as this project's other
 * Update*State siblings (see game/UpdateGashaponState.h's own
 * comment for the shared `GameStateUpdateFunc` per-slot convention). */
void UpdateVsArenaState(s32 catchUpFrames);

/* Real body behind GAME_STATE_VS_ARENA's UpdateVsArenaState (game/
 * GameStates.c) - runs `catchUpFrames` fixed (1/60s) timesteps of VS Mode's
 * player-setup wizard: reads up to 4 PadSlots plus accumulates per-player
 * stick tilt into synthesized cursor-repeat pulses, dispatches a state
 * machine covering ENTRY (join as controller or COM), ASSIGN PLAYERS
 * (controller-port cycling), SELECT A CHARACTER AND FROG (per-player
 * character then frog pick with mutual exclusion), a short idle transition,
 * and GET READY for each of up to 4 players in turn (picking up to 5 items
 * from a shared-catalog "STOCKED" pool into a loadout), and finally ticks
 * every VsArenaWidget and 3 fixed cursor-highlight widgets before advancing
 * g_scene/g_screenFadeOverlay by one frame. */
void UpdateVsArenaSetupState(VsArenaSetupState *state, s32 catchUpFrames);

/*
 * VS Arena ENTRY screen's "cycle to next controller/COM assignment"
 * helper (state 0/1's L/R or D-pad input, VsArenaStateCluster.c). Given
 * the current per-player `padSlot` cursor value (0-3 = a real physical
 * controller port index into `state->pads[]`, 5 = "COM"), returns the
 * next value in the cycle 0->1->2->3->5->0->..., skipping any physical
 * port that isn't actually connected this frame (state->pads[i] is
 * NULL, or its PADStatus.err reads PAD_ERR_NO_CONTROLLER) - see game/
 * GetConnectedPadSlot.h's own comment for that connectivity check.
 */
s32 GetNextPadSlot(VsArenaSetupState *state, s32 padSlot);

/*
 * VS Arena ENTRY screen's "cycle to previous controller/COM assignment"
 * helper - the mirror-image decrement counterpart of game/GetNextPadSlot.h's
 * own next-cycle helper (same cycle 0<-1<-2<-3<-5<-0<-..., same
 * connectivity check).
 */
s32 GetPrevPadSlot(VsArenaSetupState *state, s32 padSlot);

/*
 * VS Arena's "get this pad-slot index's PadSlot pointer, only if it's a
 * real connected controller" helper. `padIndex` must be in [0,3] (any
 * other value, including the header's own documented "5 = none/COM"
 * sentinel, returns NULL directly) and `state->pads[padIndex]` must be
 * non-NULL with PADStatus.err != PAD_ERR_NO_CONTROLLER (dolphin/pad.h) -
 * that err byte survives into PadSlot::rawAnalogPair's own raw copy of
 * PADStatus (analogA/analogB/err/pad, see game/GameSystem_2.c's own
 * UpdatePadSlot), landing at PadSlot+0x22.
 */
PadSlot *GetConnectedPadSlot(VsArenaSetupState *state, s32 padIndex);

/* Draws the ruleset page of the VS arena setup (tab 0) (see VsArenaSetupState.tabGlow[0]). */
void DrawVsArenaRulesetSelect(VsArenaSetupState *state);

/* Draws the player rows of the VS arena setup (see VsArenaSetupState.tabGlow[1]). */
void DrawVsArenaPlayerRows(VsArenaSetupState *state);

/* Draws the player slots of the VS arena setup (see VsArenaSetupState.tabGlow[2]). */
void DrawVsArenaPlayerSlots(VsArenaSetupState *state);

/* Draws the SELECT A CHARACTER AND FROG tab of the VS arena setup (see VsArenaSetupState.tabGlow[3]). */
void DrawVsArenaCharacterAndFrogSelect(VsArenaSetupState *state);

void DrawVsArenaItemShop(VsArenaSetupState *state, s32 playerIndex);

/* Draws the VS arena screens' button prompt bar in `*color` (see the .c). */
void DrawVsArenaPromptBar(void *unused, s32 itemShop, s32 *color, u8 textAlpha);

void ExitVsArenaState(void);

void InitVsArenaState(void);

/* The VS arena setup screens' UI data, defined in game/VsArena.c. */
extern u8 g_vsDefaultFrog[20];

extern u8 g_vsNextDefaultCharacter[20];

extern u8 g_vsStockedItemCounts[17];

extern u8 g_vsDoneMenuIcons[3][6];

extern TexturedRect g_vsPromptBarRects[18];

extern TexturedRect g_vsCharacterPortraitRects[20];

extern TexturedRect g_vsFrogPortraitRects[15];

extern s16 g_vsJoinSlotX[4][4];

extern s16 g_vsPickSlotX[4][4];

extern TexturedRect g_vsEntryRects[46];

extern TexturedRect g_vsArenaRects[VS_RECT_COUNT];

extern TexturedRect g_vsStockGridPanelRect;

extern TexturedRect g_vsItemIconRects[VS_ITEM_ICON_COUNT];

extern s32 g_vsPlayerRowY[4];

#endif
