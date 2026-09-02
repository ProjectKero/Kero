#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_8008F370(s32 a, s32 b, f32 c, f32 d);

/**
 * @note Address: 0x8002CCE4
 * @note Size: 0x34
 *
 * Real logic confirmed via ground-truth disasm; target not
 * independently landed. Forwards 4 argSlots values (2 int, 2 float)
 * to a 4-arg target, no result stored. Part of the same SpawnParams
 * family as game/ForwardSpawnParams1-6.c.
 */
void MaybeForwardSpawnParams7(ActorEventRecord *dest, s32 *list) {
    fn_8008F370(list[-4], list[-3], *(f32 *) &list[-2], *(f32 *) &list[-1]);
}
