#ifndef GAME_FN_8006D70C
#define GAME_FN_8006D70C

#include <dolphin/types.h>

/* The throw-result screen's layout reset for its later phase; `sub` is the
 * record at ctx+0x808 that fn_8006CCF0 and the ResetThrowResultLayoutPhase
 * functions set up. */
void fn_8006D70C(void *sub);

#endif
