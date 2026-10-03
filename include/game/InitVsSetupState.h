#ifndef GAME_INITVSSETUPSTATE
#define GAME_INITVSSETUPSTATE

#include <dolphin/types.h>
#include "game/VsSetupWizardState.h"

void InitVsSetupState(void);

/* The VS setup wizard record (0x9170 bytes), allocated by InitVsSetupState
 * and freed by ExitVsSetupState; NULL otherwise. */

#endif
