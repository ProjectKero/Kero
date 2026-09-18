#include <dolphin/types.h>
#include <string.h>
#include "game/fn_8006DE64.h"

/**
 * @note Address: 0x8006DE64
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Zeroes the first 4 bytes of arg0, then sets its +0x1 and +0x2 bytes
 * to -1 (0xFF).
 */
void fn_8006DE64(void *arg0) {
    memset(arg0, 0, 4);
    *((s8 *) arg0 + 1) = -1;
    *((s8 *) arg0 + 2) = -1;
}
