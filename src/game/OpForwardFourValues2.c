#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_8008CA48(s32 a, s32 b, s32 c, s32 d);

/**
 * @note Address: 0x8002C52C
 * @note Size: 0x34
 *
 * Real logic confirmed via ground-truth disasm. Byte-for-byte identical
 * shape to game/ForwardFourValues1.c, forwarding to fn_8008CA48
 * instead. Target not independently landed.
 */
void OpForwardFourValues2(ActorEventRecord *dest, s32 *list) {
    fn_8008CA48(ARG(s32, 4), ARG(s32, 3), ARG(s32, 2), ARG(s32, 1));
}
