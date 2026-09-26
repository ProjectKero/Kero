#ifndef GAME_MAYBEINITVSSETUPSTATE
#define GAME_MAYBEINITVSSETUPSTATE

#include <dolphin/types.h>

void MaybeInitVsSetupState(void);

/* The VS setup wizard record (0x9170 bytes), allocated by MaybeInitVsSetupState
 * and freed by MaybeExitVsSetupState; NULL otherwise. */
extern void *g_vsSetupState;

#endif
