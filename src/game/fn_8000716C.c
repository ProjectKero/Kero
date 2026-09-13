#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/fn_8000716C.h"

/**
 * @note Address: 0x8000716C
 * @note Size: 0x40
 * @note Match: 94.38%
 *
 * A ring-buffer "pop" allocator: `g_levelData`'s own `+0x7B0` array
 * pointer, `+0x800` read cursor, and `+0x801` write cursor together
 * form a 64-slot, 0x40-byte-stride pool. Returns 0 if the array pointer
 * is NULL or the cursors are equal (empty), otherwise returns the slot
 * at the write cursor and advances it (wrapping mod 0x40).
 *
 * NonMatching: logic/offsets fully confirmed, byte-length identical -
 * remaining gap is a pure register-allocation tie.
 */
s32 fn_8000716C(void) {
    u8 *arr = *(u8 **) ((u8 *) g_levelData + 0x7B0);

    if (arr != NULL) {
        u8 writeIdx = *((u8 *) g_levelData + 0x801);
        u8 readIdx = *((u8 *) g_levelData + 0x800);

        if (writeIdx != readIdx) {
            *((u8 *) g_levelData + 0x801) = (writeIdx + 1) & 0x3F;
            return (s32) (arr + writeIdx * 0x40);
        }
    }
    return 0;
}
