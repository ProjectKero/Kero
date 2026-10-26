#ifndef GAME_GASHAPON_H
#define GAME_GASHAPON_H

#include <dolphin/types.h>
#include "game/SaveSlotState.h"
#include "game/DrawQuad.h"

struct GashaponState;

/* The Gashapon state's update (a GameStateUpdateFunc slot in
 * game/GameStates.c's table). `elapsedFrames` is MainLoop's per-frame
 * elapsed count, passed on unchanged as RunGashaponFrames's frame count. */
void UpdateGashaponState(s32 elapsedFrames);

void RunGashaponFrames(struct GashaponState *state, s32 frames);

void DrawGashaponPanelAndCoins(struct GashaponState *state);

void DrawGashaponPrizePopup(struct GashaponState *state);

void ExitGashaponState(void);

void InitGashaponState(void);

/* Picks the prize index (0-19) a gashapon capsule holds. */
u8 PickGashaponPrize(SaveSlotData *save);

/* The Gashapon screen's quads, defined in game/Gashapon.c: the panel, the
 * atlas (the digits from index 5) and one picture per prize. */
extern TexturedRect g_gashaponPanelRects[6];

extern TexturedRect g_gashaponRects[19];

extern TexturedRect g_gashaponPrizeRects[20];

#endif
