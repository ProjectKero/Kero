#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 fn_800438AC(s32 a, s32 b, s32 c, u16 d, u16 e, u16 f);

/**
 * @note Address: 0x8002BB14
 * @note Size: 0x58
 *
 * Event-forwarder: unpacks 3 int argSlots plus, for the remaining 3
 * argSlots (each treated as a pointer), each one's own +0x14 u16 field
 * into fn_800438AC, storing its return in dest->result. Reached only
 * through g_actorInitValueHandlers. True 100%. Graduated out of the
 * sweep pile.
 */
void MaybeForwardSpawnParamsWithChannels(ActorEventRecord *dest, s32 *list) {
    dest->result = fn_800438AC(list[-6], list[-5], list[-4],
        *(u16 *) ((u8 *) (void *) list[-3] + 0x14),
        *(u16 *) ((u8 *) (void *) list[-2] + 0x14),
        *(u16 *) ((u8 *) (void *) list[-1] + 0x14));
}
