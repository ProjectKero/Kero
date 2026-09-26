#include <dolphin/types.h>
#include <dolphin/os.h>
#include "game/ThpPlayer.h"

/**
 * @note Address: 0x8007A46C
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Receive counterpart of the confirmed PushReadedBuffer2
 * (game/SendBlockingQueueMessage.c, its own byte-contiguous predecessor in
 * retail) - both operate on the SAME queue, ctx+0x1A70. Unlike the
 * MaybeReceiveQueueMessage/MaybeReceiveQueueMessage2 family (which take an
 * explicit `flags` param and return 0 on a non-1 OSReceiveMessage result),
 * this always blocks (hardcoded OS_MESSAGE_BLOCK) and returns whatever
 * OSReceiveMessage wrote, without checking its return code - consistent with
 * a blocking wait that cannot itself "fail" in the caller's expected usage.
 * Confirmed real caller: fn_8007A068 (2 direct `bl` sites,
 * 0x8007A090/0x8007A208), a large (0x2C4-byte) still- undecompiled dispatcher
 * that also calls the sibling PopReadedBuffer
 * (game/ReceiveBlockingQueueMessage2.c, ctx+0x1A50) - reads as a
 * worker-thread front-end waiting on 2 distinct queues on the same context
 * struct.:
 */
OSMessage PopReadedBuffer2(ThpPlayer *player) {
    OSMessage msg;

    OSReceiveMessage(&player->readedBufferQueue2, &msg, OS_MESSAGE_BLOCK);
    return msg;
}
