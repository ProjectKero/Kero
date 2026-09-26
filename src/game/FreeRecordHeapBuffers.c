#include <dolphin/types.h>
#include <game/GameHeap.h>
#include "game/WidgetRecord.h"
#include "game/AllocWidgetRecord.h"

/**
 * @note Address: 0x800BB074
 * @note Size: 0x80
 * @note Match: 100% (fuzzy)
 *
 * Releases one record's runtime-owned resources: clears its bit in the
 * shared g_widgetRecordManager bitfield (index from the record's own +0x15 byte,
 * same idiom as game/ToggleRecordFlagAndTeardown.c's own true-branch) and frees its
 * +0x24/+0x70 heap buffers if set (the +0x70 buffer only if its own
 * +0x6C flags word has bit 0 set). This is the exact same body as
 * ToggleRecordFlagAndTeardown.c's "flags & 0x20" branch, standing alone as its own
 * function here - not a call target of that function (both are real,
 * separately-compiled copies of the same source logic). Real struct/
 * field names unconfirmed. Caller: game/fn_8006F650.c, passing the
 * pointer stored at g_resultsScreenContext+0xC.
 */
void FreeRecordHeapBuffers(WidgetRecord *arg0) {
    g_widgetRecordManager[1] &= ~(1 << *((u8 *)arg0 + 0x15));
    if (*(u32 *)((u8 *)arg0 + 0x24) != 0) {
        GameHeapFree(*(void **)((u8 *)arg0 + 0x24));
        *(u32 *)((u8 *)arg0 + 0x24) = 0;
    }
    if (*(u32 *)((u8 *)arg0 + 0x70) != 0) {
        if (*(s32 *)((u8 *)arg0 + 0x6C) & 1) {
            GameHeapFree(*(void **)((u8 *)arg0 + 0x70));
        }
        *(u32 *)((u8 *)arg0 + 0x70) = 0;
    }
}
