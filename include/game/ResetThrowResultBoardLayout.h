#ifndef GAME_RESETTHROWRESULTBOARDLAYOUT_H
#define GAME_RESETTHROWRESULTBOARDLAYOUT_H

#include <dolphin/types.h>

struct ThrowResultScreen;

/* The throw-result screen's layout reset for its later phase; `sub` is the
 * record at ctx+0x808 that StartThrowResultScreen and the ResetThrowResultLayoutPhase
 * functions set up. */
void ResetThrowResultBoardLayout(struct ThrowResultScreen *board);

#endif
