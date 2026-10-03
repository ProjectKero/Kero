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
/* A front-end phase, called each frame with the front-end state, the pad
 * and the frame time; returns the phase to switch to, or -1 to stay. */
typedef s32 (*FrontEndPhaseHandler)(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds);

extern FrontEndPhaseHandler g_frontEndPhaseHandlers[10]; /* FrontEndPhase order */
extern TexturedRect g_frontEndBackgroundRect;    /* the shared background's left 512 px */
extern TexturedRect g_frontEndMenuRects[10];     /* [0] the background's right strip, [1] the menu frame,
                                                  * [2]/[3] an item's icon (not selected/selected),
                                                  * [4 + 2 * item] its box, +1 when selected */
extern FloatUvRect g_frontEndTitleBox;           /* DrawPulsingTitleBox's box */
extern TexturedRect g_frontEndLoadingRectEarly;  /* loading screen, steps 0-4 */
extern TexturedRect g_frontEndLoadingRectLate;   /* loading screen, steps 5 on */
extern TexturedRect g_languageSelectBgRects[2];         /* each choice's panel */
extern TexturedRect g_languageSelectCursorRects[4];     /* [2 * choice] its highlighted label, +1 its plain one */
extern TexturedRect g_languageSelectChoiceRects[2];     /* each choice's label */
extern TexturedRect g_languageSelectDecorRects[4];
extern TexturedRect g_bootSplashRect;                   /* DrawBootSplashBackground's quad */
extern TexturedRect g_soundOptionsRects[49];            /* each selectable pair: [n] selected, [n + 1] not */
extern TexturedRect g_controllerIconRects[8];
extern u8 g_controllerIconIndices[3][6];                /* per controller type: its 6 icons */
extern s16 g_controllerIconPositions[6][2];             /* {x, y} of each icon */

/* The sound options' two help lines per row (stereo/mono, BGM, SE,
 * rumble), per language; NULL where there is no second line. */
extern char *g_optionsHelpTextEn[4][2];
extern char *g_optionsHelpTextEs[4][2];
extern char *g_optionsHelpTextFr[4][2];
extern char *g_optionsHelpTextDe[4][2];
extern char *g_optionsHelpTextIt[4][2];

/* The phase handlers in g_frontEndPhaseHandlers. */
s32 FrontEndForwardToTitleScreen(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds);
s32 UpdateTitleScreenState(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds);
s32 FrontEndAwaitSaveSlotSelectLoad(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds);
s32 FrontEndFirstBoot(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds);
s32 FrontEndEntry(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds);
s32 UpdateLanguageSettingScreen(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds);
s32 FrontEndIdle(FrontEndState *item, PadSlot *pad, f32 elapsedSeconds);

#endif
