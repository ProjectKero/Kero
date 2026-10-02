#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/AllocSnapshotRingSlot.h"
#include "game/RewindSnapshotRing.h"

/**
 * @note Address: 0x8000716C
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * A ring-buffer "pop" allocator: `g_levelData`'s own `+0x7B0` array pointer,
 * `+0x800` read cursor, and `+0x801` write cursor together form a 64-slot,
 * 0x40-byte-stride pool. Returns 0 if the array pointer is NULL or the
 * cursors are equal (empty), otherwise returns the slot at the write cursor
 * and advances it (wrapping mod 0x40).
 *
 * The `+0x7B0` array-pointer load is split into its own `static inline`
 * helper, and `g_levelData` is assigned into an otherwise-unused-until-reused
 * local (`result`) right before the `arr != NULL` check - both are
 * permuter-found register-allocator perturbations with no confirmed semantic
 * basis in retail's real source; removing either one individually regresses
 * the match. Purely a codegen artifact, not evidence of retail's real source
 * shape.
 */
static inline u8 *LoadRingBufferArray(void) {
    return *(u8 **) ((u8 *) g_levelData + 0x7B0);
}

u8 *AllocSnapshotRingSlot(void) {
    u8 *result;
    u8 *arr = LoadRingBufferArray();
    result = (u8 *) g_levelData;

    if (arr != NULL) {
        u8 readIdx = *((u8 *) result + 0x800);
        u8 writeIdx = *((u8 *) g_levelData + 0x801);

        if (writeIdx != readIdx) {
            result = arr + writeIdx * 0x40;
            *((u8 *) g_levelData + 0x801) = (writeIdx + 1) & 0x3F;
            return result;
        }
    }
    return 0;
}

/**
 * @note Address: 0x800071AC
 * @note Size: 0x50
 * @note Match: 100.00% (fuzzy)
 *
 * If the ring buffer's own array pointer (`g_levelData+0x7B0`, same
 * ring buffer as this file's own AllocSnapshotRingSlot) is NULL, returns 0.
 * Otherwise clamps `a` to at most `g_levelData+0x802` (a maximum-
 * distance threshold), computes `readIdx - a` (the ring buffer's own
 * `+0x800` read cursor minus the clamped distance) wrapped into
 * `[0, 0x40)`, and stores that back into the ring buffer's own write
 * cursor (`+0x801`) - effectively rewinding the write cursor to
 * reserve `a` slots behind the read cursor. Always returns 1 on the
 * non-NULL path. Was previously unclaimed, address-contiguous right
 * after AllocSnapshotRingSlot; sole real caller at 0x80011554, itself still
 * fully unclaimed.
 */
s32 RewindSnapshotRing(s32 a) {
    if (LoadRingBufferArray() != NULL) {
        u8 minDist = *((u8 *) g_levelData + 0x802);
        s32 dist = a;

        if (dist > minDist) {
            dist = minDist;
        }

        dist = *((u8 *) g_levelData + 0x800) - dist;
        if (dist < 0) {
            dist += 0x40;
        }
        if (dist >= 0x40) {
            dist -= 0x40;
        }

        *((u8 *) g_levelData + 0x801) = (u8) dist;

        return 1;
    }
    return 0;
}
