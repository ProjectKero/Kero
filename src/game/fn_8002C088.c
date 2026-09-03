#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *fn_80037AC4(s32 a, s32 b, s32 c, s32 d, u16 e, u16 f, u16 g, u16 h, u16 i, u16 j, u16 k);

/**
 * @note Address: 0x8002C088
 * @note Size: 0x88
 *
 * Entry in the g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Forwards
 * list[-11..-8] raw (4 int args), then each of list[-7..-4] and
 * list[-3..-1]'s own +0x14 u16 field (7 more args, 11 total) to
 * fn_80037AC4 (target not independently landed - signature a working
 * guess from this call site), and stores the returned value into
 * record->result.
 */
void fn_8002C088(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    record->result = (s32) fn_80037AC4(
        args[-11], args[-10], args[-9], args[-8],
        *(u16 *) ((u8 *) args[-7] + 0x14), *(u16 *) ((u8 *) args[-6] + 0x14),
        *(u16 *) ((u8 *) args[-5] + 0x14), *(u16 *) ((u8 *) args[-4] + 0x14),
        *(u16 *) ((u8 *) args[-3] + 0x14), *(u16 *) ((u8 *) args[-2] + 0x14),
        *(u16 *) ((u8 *) args[-1] + 0x14));
}
