#ifndef GAME_JPTITLESTATE_H
#define GAME_JPTITLESTATE_H

#include <dolphin/types.h>
#include "game/DrawQuad.h"
#include "game/Movie.h"
#include "game/TextureCacheEntry.h"
#include "game/TexObjCache.h"
#include "game/WidgetRecord.h"
#include "game/WidgetRecords.h"
#include "game/GameSystem.h"
#include "game/GameSystem_2.h"

/* The JP title screen's state (0x38 bytes, allocated by InitJpTitleState and
 * pointed to by g_jpTitleState). The screen runs one of six phase handlers,
 * picked by `phase`; `step` is the phase's own entry counter. */
typedef struct JpTitleState {
    u8 phase;               /* 0x00 - index into the phase handler table */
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

/* The JP title screen's rectangle tables (game/sweep_data/sweep_data_8016C628.c): the main menu's,
 * the options menu's, and the options menu's two text pointers per row. */
extern TexturedRect g_jpTitleMenuRects[0xB];

extern TexturedRect g_jpTitleOptionsRects[0x17];

extern char *g_jpTitleMenuTexts[3];

void DrawJpTitleState(JpTitleState *ctx);

/* The JP title screen's phase handlers, called through the table at
 * g_jpTitlePhaseHandlers with the title state, the pad and the frame time. They return
 * the phase to switch to, or -1 to stay in the current one. */
s32 UpdateJpTitleOptionsPhase(void *ctx, PadSlot *pad, f32 dt);

s32 UpdateJpTitleFadeToVsSetupPhase(void *ctx, PadSlot *pad, f32 dt);

s32 UpdateJpTitleMoviePhase(void *ctx, PadSlot *pad, f32 dt);

s32 UpdateJpTitleFadeToHubPhase(void *ctx, PadSlot *pad, f32 dt);

s32 UpdateJpTitleMenuPhase(void *ctx, PadSlot *pad, f32 dt);

/* Real 1-arg signature (s32 elapsedFrames) - was void(void), a stale
 * placeholder (dropped a real argument). Matches this project's own
 * established `UpdateXState(s32 elapsedFrames)` convention. */
void UpdateJpTitleState(s32 elapsedFrames);

void ExitJpTitleState(void);

void InitJpTitleState(void);

/* The JP title state, allocated by InitJpTitleState and freed by
 * ExitJpTitleState; NULL otherwise. */
extern JpTitleState *g_jpTitleState;

#endif
