#ifndef _GAME_FN_8006D57C
#define _GAME_FN_8006D57C

#include <dolphin/types.h>

struct ThrowResultScreen;

/* `sub` is the throw-result screen record at ctx+0x808, see ResetThrowResultBoardLayout. */
void InitThrowResultScreen(struct ThrowResultScreen *board);

#endif
