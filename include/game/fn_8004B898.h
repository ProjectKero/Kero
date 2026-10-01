#ifndef GAME_FN_8004B898
#define GAME_FN_8004B898

#include <dolphin/types.h>

/* Called with the caller's own two arguments untouched, plus the movement sub-record
 * (`sub + 0x1C`) in the third register. */
void fn_8004B898(void *tick, void *actor, void *sub);

#endif
