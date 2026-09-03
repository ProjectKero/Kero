#include <dolphin/types.h>
#include <string.h>

/**
 * @note Address: 0x8006DE64
 * @note Size: 0x40
 *
 * TRUE 100%. Zeroes the first 4 bytes of arg0, then sets its +0x1 and
 * +0x2 bytes to -1 (0xFF). m2c's naive 2-arg `memset(0, 4)` prototype
 * guess dropped the real 1st argument (arg0) and put the length (4)
 * where the fill-value belonged; the real 3-arg memset(arg0, 0, 4)
 * fixes it. Real struct/field names unconfirmed, no caller found yet.
 */
void fn_8006DE64(void *arg0) {
    memset(arg0, 0, 4);
    *((s8 *) arg0 + 1) = -1;
    *((s8 *) arg0 + 2) = -1;
}
