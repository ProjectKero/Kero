#include <dolphin/types.h>
#include "game/SetActorSpawnRecordFlagBit0x8000.h"

typedef struct ActorSpawnRecord {
    u8 pad[0x44]; /* unconfirmed */
    u32 flags;    /* +0x44 - bit 0x8000 toggled by SetActorSpawnRecordFlagBit0x8000 */
    u8 pad2[0x60 - 0x48]; /* unconfirmed */
} ActorSpawnRecord;

/**
 * @note Address: 0x800A62B4
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Sets or clears bit 0x8000 of entry `b`'s own `flags` word (offset +0x44)
 * in `a`'s own 0x60-byte-stride table (header: counter at +4,
 * `ActorSpawnRecord[]` entries starting at +0xC), based on whether `c` is
 * nonzero. `a` is `g_actorManager+0x58` at its only known call site.
 */
void SetActorSpawnRecordFlagBit0x8000(s32 a, s32 b, s32 c) {
    if (c != 0) {
        ((ActorSpawnRecord *) (a + 0xC))[b].flags |= 0x8000;
    } else {
        ((ActorSpawnRecord *) (a + 0xC))[b].flags &= ~0x8000;
    }
}
