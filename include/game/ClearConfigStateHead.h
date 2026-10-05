#ifndef GAME_CLEARCONFIGSTATEHEAD_H
#define GAME_CLEARCONFIGSTATEHEAD_H

#include <dolphin/types.h>

/* Clears the first 0x14 bytes of g_configState. It reads no argument: the
 * stroke play and attract mode inits still pass `ctx + 0x10000`, the champion
 * init passes nothing, so the parameter list is left unspecified. */
void ClearConfigStateHead(void);

#endif
