#ifndef GAME_GASHAPON_H
#define GAME_GASHAPON_H

#include <dolphin/types.h>
#include "game/SaveSlotState.h"
#include "game/DrawQuad.h"

struct GashaponState;

/* Real 1-arg signature - `arg` is MainLoop's own per-frame `elapsed`
 * value (MainLoop: `g_gameStates[i].update` is invoked as
 * `(void(*)(s32, void*))update(elapsed, &g_gameStates[i])` in the 30Hz
 * path), confirmed via direct disasm: this function reads r3 at entry
 * and forwards it unchanged as RunGashaponFrames's own 2nd argument. (The
 * project's earlier uniform `void(void)` table-cast shape is gone -
 * GameStates.c's own table now stores this function through the typed
 * `GameStateUpdateFunc` slot, `void(s32)`, see game/GameState.h's own
 * slot-typedef comment, so this file's real 1-arg shape matches its own
 * table slot directly.) */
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
