#ifndef _GAME_LANGUAGEMENU
#define _GAME_LANGUAGEMENU

#include <dolphin/types.h>
#include "game/GameSystem.h"

/* LanguageMenuState.state */
typedef enum LanguageMenuPhase {
    LANGUAGE_MENU_NOT_STARTED = 0,
    LANGUAGE_MENU_CHOOSING = 1, /* the interactive loop */
    LANGUAGE_MENU_CONFIRMED = 2
} LanguageMenuPhase;

/* Per-instance state for the 2-way language-toggle widget, shared
 * between UpdateLanguageSelectMenu and its draw routine
 * DrawLanguageSelectMenu. */
typedef struct LanguageMenuState {
    u8 state;              /* 0x00 - a LanguageMenuPhase */
    s8 cursor;               /* 0x01 - 0 or 1 once the widget owns it; GameBoot
                              * writes a -1 "not yet set" sentinel before the first update */
    s16 resetValue;          /* 0x02 - set to 0 when the menu starts; nothing reads it */
    f32 choiceScales[2];     /* 0x04 - each choice's animated highlight scale */
    u8 pad0C[0xC];           /* 0x0C */
    f32 highlightScale;      /* 0x18 - set once to 1.0f; read by DrawLanguageSelectMenu for the selected choice's alpha animation */
} LanguageMenuState;

#endif
