#ifndef GAME_SELECTSCREENSTATE_H
#define GAME_SELECTSCREENSTATE_H

#include <dolphin/types.h>
#include "game/CharacterSelectState.h"
#include "game/CourseSelectState.h"

/* The fields both select screens' states begin with. */
typedef struct SelectScreenCommon {
    u8 phase;
    u8 prevPhase;
    u8 phaseEntered; /* cleared on every phase change */
} SelectScreenCommon;

/* The active select screen's state: set by character select and by course
 * select to their own struct, NULL otherwise. Code that runs under either
 * screen goes through `common`. */
typedef union SelectScreenState {
    SelectScreenCommon *common;
    CharacterSelectState *characterSelect;
    CourseSelectState *courseSelect;
} SelectScreenState;

extern SelectScreenState g_selectScreenState;

#endif
