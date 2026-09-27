#ifndef _GAME_FRONTENDLAYOUT
#define _GAME_FRONTENDLAYOUT

#include <dolphin/types.h>
#include "game/DrawQuad.h"
#include "game/DrawFloatUvRectQuad.h"
#include "game/GameSystem.h"
#include "game/FrontEndState.h"
#include "game/MainMenuState.h"

/* The front end's .data, in address order. They are separate objects, not
 * one struct: game/FrontEnd.c addresses them all off one pooled base
 * register, and a constant index into an array is added to that array's
 * own address (`addi rX, base, array; addi rX, rX, 0x10`) where a struct
 * field's offset would fold into one addi. */
extern void *g_frontEndPhaseHandlers[10];       /* FrontEndPhase order */
extern TexturedRect g_frontEndBackgroundRect;    /* the shared background's left 512 px */
extern TexturedRect g_frontEndMenuRects[10];     /* [0] the background's right strip, [1] the menu frame,
                                                  * [2]/[3] an item's icon (not selected/selected),
                                                  * [4 + 2 * item] its box, +1 when selected */
extern FloatUvRect g_frontEndTitleBox;           /* DrawPulsingTitleBox's box */
extern TexturedRect g_frontEndLoadingRectEarly;  /* loading screen, steps 0-4 */
extern TexturedRect g_frontEndLoadingRectLate;   /* loading screen, steps 5 on */
extern TexturedRect g_languageSelectBgRects[2];         /* each choice's panel */
extern TexturedRect g_languageSelectCursorRects[2][2];  /* per choice: [0] selected or no cursor, [1] another choice selected */
extern TexturedRect g_languageSelectChoiceRects[2];     /* each choice's label */
extern TexturedRect g_languageSelectDecorRects[4];

/* The phase handlers in g_frontEndPhaseHandlers (their signatures still
 * differ; the dispatcher passes (item, pad, elapsedSeconds)). */
s32 FrontEndForwardToTitleScreen(void);
s32 UpdateTitleScreenState(MainMenuState *item, PadSlot *pad, f32 elapsedSeconds);
s32 FrontEndAwaitSaveSlotSelectLoad(void *item);
s32 FrontEndFirstBoot(void);
s32 FrontEndEntry(FrontEndState *item);
s32 UpdateLanguageSettingScreen(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds);
s32 FrontEndIdle(void);

#endif
