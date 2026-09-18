#include <dolphin/types.h>
#include "game/GameHeap.h"

/**
 * @note Address: 0x8008AEBC
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Frees `ptr` via GameHeapFree only if it's non-NULL - unlike GameHeapFree's
 * own documented call-site idiom, this does NOT null out the caller's pointer
 * afterward (it only has the value, not the variable's address).
 */
void ConditionalHeapFree(void *ptr) {
    if (ptr != 0) {
        GameHeapFree(ptr);
    }
}
