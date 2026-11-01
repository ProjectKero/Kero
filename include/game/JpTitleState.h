#ifndef GAME_JPTITLESTATE_H
#define GAME_JPTITLESTATE_H

#include <dolphin/types.h>
#include "game/Quads.h"
#include "game/Movie.h"
#include "game/TextureCacheEntry.h"
#include "game/TexBindingCache.h"
#include "game/WidgetRecord.h"
#include "game/WidgetRecords.h"
#include "game/GameSystem.h"

/* JpTitleState.phase: an index into g_jpTitlePhaseHandlers. */
typedef enum JpTitlePhase {
    JP_TITLE_PHASE_MENU = 0,
    JP_TITLE_PHASE_FADE_TO_HUB = 1,
    JP_TITLE_PHASE_MOVIE_NEW_GAME = 2,  /* the opening movie, then Champion mode starts */
    JP_TITLE_PHASE_MOVIE_CONTINUE = 3,  /* the other movie (index 0x12), then the world hub */
    JP_TITLE_PHASE_FADE_TO_VS_SETUP = 4,
    JP_TITLE_PHASE_OPTIONS = 5
} JpTitlePhase;

/* The JP title screen's state (0x38 bytes, allocated by InitJpTitleState and
 * pointed to by g_jpTitleState). The screen runs one of six phase handlers,
 * picked by `phase`; `step` is the phase's own entry counter. */
typedef struct JpTitleState {
    u8 phase;               /* 0x00 - a JpTitlePhase */
    u8 prevPhase;           /* 0x01 */
    u8 step;                /* 0x02 - 0 on entry to a phase, then counts its stages */
    u8 menuIndex;           /* 0x03 - highlighted entry of the main menu */
    u8 optionIndex;         /* 0x04 - highlighted entry of the options menu */
    u8 option[3];           /* 0x05 - options menu toggles: stereo sound (the sound mode byte reads 0), then bits 1 and 2 of the save slot flags */
    s32 wrapCounter;        /* 0x08 - frame counter, wraps at 0x780 */
    f32 timer;              /* 0x0C */
    WidgetRecord *widget;   /* 0x10 - the menu's text panel */
    u8 pad14[4];            /* 0x14 */
    Movie *movie;           /* 0x18 */
    TextureCacheEntry tex[2]; /* 0x1C - the main-menu and options-menu sheets (InitJpTitleState) */
    void *asset;            /* 0x34 - the DVD asset blob */
} JpTitleState;

/* The JP title screen's rectangle tables: the main menu's, the options menu's, and the options menu's two text pointers per row. */
extern TexturedRect g_jpTitleMenuRects[0xB];

extern TexturedRect g_jpTitleOptionsRects[0x17];

extern char *g_jpTitleMenuTexts[3];

void DrawJpTitleState(JpTitleState *ctx);

/* The JP title screen's phase handlers, called through the table at
 * g_jpTitlePhaseHandlers with the title state, the pad and the frame time. They return
 * the phase to switch to, or -1 to stay in the current one. */
s32 UpdateJpTitleOptionsPhase(void *arg, PadSlot *pad, f32 dt);

s32 UpdateJpTitleFadeToVsSetupPhase(void *arg, PadSlot *pad, f32 dt);

s32 UpdateJpTitleMoviePhase(void *arg, PadSlot *pad, f32 dt);

s32 UpdateJpTitleFadeToHubPhase(void *arg, PadSlot *pad, f32 dt);

s32 UpdateJpTitleMenuPhase(void *arg, PadSlot *pad, f32 dt);

void UpdateJpTitleState(s32 elapsedFrames);

void ExitJpTitleState(void);

void InitJpTitleState(void);

/* The JP title state, allocated by InitJpTitleState and freed by
 * ExitJpTitleState; NULL otherwise. */
extern JpTitleState *g_jpTitleState;

#endif
