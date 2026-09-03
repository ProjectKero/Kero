#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/game.h"

extern void fn_8012ED64(s32 a, s32 b, s32 c, s32 d);

/**
 * @note Address: 0x80029B54
 * @note Size: 0x4C
 *
 * Entry 129 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record`/`list` beyond `list[-1]` are dead. If
 * `list[-1]` is non-zero, calls `fn_8012ED64(1, 0xF0000F, 0xA, 5)`;
 * otherwise calls `ClearPadSlotFlags(1)`. True 100%.
 */
void fn_80029B54(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    if (args[-1] != 0) {
        fn_8012ED64(1, 0xf0000f, 0xa, 5);
    } else {
        ClearPadSlotFlags(1);
    }
}
