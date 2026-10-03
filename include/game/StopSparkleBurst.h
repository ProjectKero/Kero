#ifndef _GAME_STOPSPARKLEBURST
#define _GAME_STOPSPARKLEBURST

#include <dolphin/types.h>

/* Real canonical signature is 0-arg - confirmed via its own ground-
 * truth disasm (game/StartSparkleBurst.c's own doc comment): the very first
 * instruction unconditionally overwrites r3 with its own sda21 global
 * load before ever reading it, so any incoming argument register is
 * discarded. 3 of its 6 real callers already agreed; the other 3
 * passed g_levelData as a genuinely dead extra argument. */
void StopSparkleBurst(void);

#endif
