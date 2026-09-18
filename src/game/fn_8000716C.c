#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/fn_8000716C.h"

/**
 * @note Address: 0x8000716C
 * @note Size: 0x40
 * @note Match: 100%
 *
 * A ring-buffer "pop" allocator: `g_levelData`'s own `+0x7B0` array
 * pointer, `+0x800` read cursor, and `+0x801` write cursor together
 * form a 64-slot, 0x40-byte-stride pool. Returns 0 if the array pointer
 * is NULL or the cursors are equal (empty), otherwise returns the slot
 * at the write cursor and advances it (wrapping mod 0x40).
 *
 * TRUE 100% via a permuter-found register-allocator perturbation with
 * no confirmed semantic basis in retail's real source: splitting the
 * `+0x7B0` array-pointer load into its own `static inline` helper, and
 * assigning `g_levelData` into an otherwise-unused-until-reused local
 * (`result`) right before the `arr != NULL` check, both changed MWCC's
 * register choice enough to match byte-for-byte - removing either one
 * individually regresses the match (confirmed by testing each in
 * isolation). Purely a codegen artifact, not evidence of retail's real
 * source shape.
 */
static inline u8 *LoadRingBufferArray(void) {
    return *(u8 **) ((u8 *) g_levelData + 0x7B0);
}

s32 fn_8000716C(void) {
    u8 *result;
    u8 *arr = LoadRingBufferArray();
    result = g_levelData;

    if (arr != NULL) {
        u8 readIdx = *((u8 *) result + 0x800);
        u8 writeIdx = *((u8 *) g_levelData + 0x801);

        if (writeIdx != readIdx) {
            result = arr + writeIdx * 0x40;
            *((u8 *) g_levelData + 0x801) = (writeIdx + 1) & 0x3F;
            return (s32) result;
        }
    }
    return 0;
}
