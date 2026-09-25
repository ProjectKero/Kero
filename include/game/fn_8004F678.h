#ifndef _GAME_FN_8004F678
#define _GAME_FN_8004F678

#include <dolphin/types.h>

/* Real canonical signature is 0-arg - confirmed via its own ground-
 * truth disasm (game/fn_8004F6A4.c's own doc comment): the very first
 * instruction unconditionally overwrites r3 with its own sda21 global
 * load before ever reading it, so any incoming argument register is
 * discarded. 3 of its 6 real callers already agreed; the other 3
 * passed g_levelData as a genuinely dead extra argument. */
void fn_8004F678(void);

#endif
