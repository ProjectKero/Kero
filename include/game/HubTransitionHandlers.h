#ifndef _GAME_HUBTRANSITIONHANDLERS
#define _GAME_HUBTRANSITIONHANDLERS

#include <dolphin/types.h>
#include "game/GameSystem.h"
#include "game/HubItem.h"
#include "game/MainMenuState.h"

extern void *g_hubTransitionHandlers[];

/* The phase handlers in g_hubTransitionHandlers (their signatures still
 * differ; the dispatcher passes (item, pad, elapsedSeconds)). */
s32 HubTransitionForwardToConfirm(void);
s32 UpdateTitleScreenState(MainMenuState *item, PadSlot *pad, f32 elapsedSeconds);
s32 HubTransitionAwaitSaveSlotSelectLoad(void *item);
s32 HubTransitionFirstBoot(void);
s32 HubTransitionEntry(HubItem *item);
s32 UpdateLanguageSettingScreen(HubItem *item, PadSlot *pad, f32 elapsedSeconds);
s32 HubTransitionIdle(void);

#endif
