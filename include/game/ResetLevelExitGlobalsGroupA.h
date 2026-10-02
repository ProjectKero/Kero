#ifndef _GAME_RESETLEVELEXITGLOBALSGROUPA
#define _GAME_RESETLEVELEXITGLOBALSGROUPA

#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/CandidateActors.h"

/* Set once the picked actors have settled into their first positions
 * (TickSpiderwebTrampoline). */
extern s32 g_pickedActorsSettled;
/* The spiderweb a frog is on, or NULL. */
extern Actor *g_currentSpiderweb;

void ResetPickedActorGlobals(void);

#endif
