#ifndef _GAME_HUBTRANSITIONHANDLERS
#define _GAME_HUBTRANSITIONHANDLERS

#include <dolphin/types.h>
#include "game/DrawQuad.h"
#include "game/DrawFloatUvRectQuad.h"
#include "game/GameSystem.h"
#include "game/HubItem.h"
#include "game/MainMenuState.h"

/* The hub's phase handlers followed by the front end's screen layout. */
typedef struct HubLayout {
    void *handlers[10];             /* 0x000 - HubPhase order */
    TexturedRect rects[11];         /* 0x028 - backgrounds and main-menu items */
    FloatUvRect titleBox;           /* 0x0D8 - DrawPulsingTitleBox's box */
    TexturedRect loadingBg[2];         /* 0x0F0 - loading-screen background */
    TexturedRect languageBg[2];        /* 0x110 - language select: each choice's panel */
    TexturedRect languageCursor[2][2]; /* 0x130 - per choice: [0] selected or no cursor, [1] another choice selected */
    TexturedRect languageChoice[2];    /* 0x170 - each choice's label */
    TexturedRect languageDecor[4];     /* 0x190 */
} HubLayout;

extern HubLayout g_hubTransitionHandlers;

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
