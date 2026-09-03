#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *g_actorManager;

/**
 * @note Address: 0x80028B24
 * @note Size: 0x34
 *
 * Entry 381 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. Stores `list[-1]` (an actor
 * pointer) into `g_actorManager`'s own pointer array at `+0x2c`,
 * indexed by `list[-2]`, then masks that same actor's `+0x10` flags
 * word down to just 2 bits (0x20000040). `list[-1]` is re-read fresh
 * from memory for the second use rather than cached. True 100%.
 */
void fn_80028B24(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    ((void **) ((u8 *) g_actorManager + 0x2c))[args[-2]] = (void *) args[-1];
    *(u32 *) ((u8 *) (void *) args[-1] + 0x10) &= 0x20000040;
}
