#include <dolphin/types.h>
#include <dolphin/os.h>

/**
 * @note Address: 0x80079E10
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Byte-for-byte identical shape to MaybeReceiveQueueMessage
 * (game/ReceiveQueueMessage.c), just a different queue offset
 * (ctx+0x41C4).
 */
OSMessage MaybeReceiveQueueMessage2(u8 *ctx, s32 flags) {
    OSMessage msg;

    if (OSReceiveMessage((OSMessageQueue *) (ctx + 0x41C4), &msg, flags) == 1) {
        return msg;
    }
    return 0;
}
