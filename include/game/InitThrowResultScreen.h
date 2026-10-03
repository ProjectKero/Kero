#ifndef GAME_INITTHROWRESULTSCREEN_H
#define GAME_INITTHROWRESULTSCREEN_H

#include <dolphin/types.h>

struct ThrowResultScreen;

/* `sub` is the throw-result screen record at ctx+0x808, see ResetThrowResultBoardLayout. */
void InitThrowResultScreen(struct ThrowResultScreen *board);

#endif
