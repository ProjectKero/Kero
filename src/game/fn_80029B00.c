#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/ResolveRelOffsetEntry.h"

/**
 * @note Address: 0x80029B00
 * @note Size: 0x54
 *
 * Entry 141 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record->result = ResolveRelOffsetEntry(
 * record->ownerPtr, list[-2])[list[-1] + 1]` - a struct-array-subscript
 * read one slot past the resolved index, same trick as
 * GetArrayElementField0xC.c. True 100%.
 */
void fn_80029B00(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    s32 resolved = ResolveRelOffsetEntry((s32) record->ownerPtr, args[-2]);
    s32 *arr = (s32 *) resolved;

    record->result = arr[args[-1] + 1];
}
