#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *g_soundEngineState;

/**
 * @note Address: 0x800266C8
 * @note Size: 0x30
 *
 * Real logic confirmed via ground-truth disasm. If the global table
 * g_soundEngineState is non-NULL, reads its own element at `list[-1]` (a
 * u16-stride array) offset +0x46 - re-derived as index+35's own
 * element (`index*2 + 0x46 == (index+35)*2 + 0`, remainder 0, same
 * technique as game/GetIndirectArrayField0x24.c) - into dest->result;
 * otherwise dest->result is 0. Real struct/field names unconfirmed.
 */
void OpGetIndirectU16ArrayField0x46(ActorEventRecord *dest, s32 *list) {
    if (g_soundEngineState != NULL) {
        u16 *arr = (u16 *) g_soundEngineState;
        dest->result = arr[ARG(s32, 1) + 35];
    } else {
        dest->result = 0;
    }
}
