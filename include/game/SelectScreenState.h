#ifndef GAME_SELECTSCREENSTATE_H
#define GAME_SELECTSCREENSTATE_H

#include <dolphin/types.h>
#include "game/PlanetSelectState.h"
#include "game/PlanetSelect.h"
#include "game/WorldHubState.h"
#include "game/WorldHub.h"
#include "game/WorldHubPauseMenu.h"

/* The fields both select screens' states begin with. */
typedef struct SelectScreenCommon {
    u8 phase;
    u8 prevPhase;
    u8 phaseStep; /* the step within the phase; cleared on every phase change */
} SelectScreenCommon;

/* The active select screen's state: set by character select and by course
 * select to their own struct, NULL otherwise. Code that runs under either
 * screen goes through `common`. */
typedef union SelectScreenState {
    SelectScreenCommon *common;
    PlanetSelectState *planetSelect;
    WorldHubState *courseSelect;
} SelectScreenState;

extern SelectScreenState g_selectScreenState;

#endif
