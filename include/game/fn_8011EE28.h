#ifndef _GAME_FN_8011EE28
#define _GAME_FN_8011EE28

#include <dolphin/types.h>

/* Part of the still-unlanded debug-marker callback-registration subsystem
 * (see game/DebugMarker.c's own file comment). 0xC8 bytes claimed at this
 * address, but disasm shows this range's true start is a distinct small
 * table-lookup helper followed by a second function with its own
 * prologue - real boundaries not confirmed, left unclaimed. Real return
 * type is unsigned (retail: cmplwi, not cmpwi). */
u32 fn_8011EE28(void (*callback)(void), s32 arg1, s32 arg2);

#endif
