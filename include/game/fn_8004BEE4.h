#ifndef GAME_FN_8004BEE4
#define GAME_FN_8004BEE4

#include <dolphin/types.h>

/* Called with the caller's own two arguments untouched, plus the movement sub-record
 * (`sub + 0x1C`) in the third register. */
void fn_8004BEE4(void *tick, void *actor, void *sub);

#endif
