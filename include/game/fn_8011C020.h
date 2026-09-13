#ifndef _GAME_FN_8011C020
#define _GAME_FN_8011C020

#include <dolphin/types.h>

/* Real signature confirmed via direct disasm of fn_8011C020's own body
 * (0x8011C020, size 0x98, still unclaimed as of this writing) - only
 * r3-r7 are read by the callee, so callers that also pass a 6th argument
 * (as every m2c-guessed extern in this cluster originally did) are
 * passing a dead value in r8 that the real function never touches. */
void fn_8011C020(void *record, u8 charCode, s32 value, u8 flags, s32 hasThreshold);

#endif
