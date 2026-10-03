#ifndef GAME_FN_8006D70C
#define GAME_FN_8006D70C

#include <dolphin/types.h>

struct ThrowResultScreen;

/* The throw-result screen's layout reset for its later phase; `sub` is the
 * record at ctx+0x808 that StartThrowResultScreen and the ResetThrowResultLayoutPhase
 * functions set up. */
void ResetThrowResultBoardLayout(struct ThrowResultScreen *board);

#endif
