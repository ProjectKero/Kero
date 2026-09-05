#ifndef GAME_FN_800A20D8_H
#define GAME_FN_800A20D8_H

#include <dolphin/types.h>

/* MaybeAppendCurveSampleRef: bounds-checked, order-preserving "append a
 * pointer" primitive - see src/game/fn_800A20D8.c's own header for the
 * full disasm-confirmed writeup. */
BOOL MaybeAppendCurveSampleRef(void *dest, void *src);

#endif
