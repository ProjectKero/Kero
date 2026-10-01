#ifndef _GAME_JPTITLESTATE
#define _GAME_JPTITLESTATE

#include <dolphin/types.h>
#include "game/DrawQuad.h"
#include "game/Movie.h"
#include "game/WidgetRecord.h"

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
    s32 wrapCounter;        /* 0x08 */
    f32 timer;              /* 0x0C */
    WidgetRecord *widget;   /* 0x10 - the menu's text panel */
    u8 pad14[4];            /* 0x14 */
    Movie *movie;           /* 0x18 */
    u8 pad1C[0x34 - 0x1C];  /* 0x1C - texture cache entries */
    void *asset;            /* 0x34 - the DVD asset blob */
} JpTitleState;

/* The JP title screen's rectangle tables (game/sweep_data/sweep_data_8016C628.c): the main menu's,
 * the options menu's, and the options menu's two text pointers per row. */
extern TexturedRect lbl_8016D6A4[0xB];
extern TexturedRect lbl_8016D754[0x17];
extern char *lbl_8016D698[3];

#endif
