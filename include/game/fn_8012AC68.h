#ifndef _GAME_FN_8012AC68
#define _GAME_FN_8012AC68

#include <dolphin/types.h>

/* Real struct/field names unconfirmed - a generic "free variable-length
 * array + reset counts" helper (own +0xc array/+0xa u16 count freed and
 * zeroed in a 0x60-byte-stride loop, +0x14 optional secondary buffer
 * freed separately, +2/+0x10 also cleared). */
void fn_8012AC68(void *arg0);

#endif
