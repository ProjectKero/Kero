#include <dolphin/types.h>
#include <dolphin/os.h>

/**
 * @note Address: 0x80079AA4
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Receives a message from the OSMessageQueue at ctx+0x2E4C with the given
 * flags, returning the received message value if OSReceiveMessage reports
 * success (return code 1), else 0. The receive counterpart to
 * MaybeSendQueueMessage (game/SendQueueMessage.c, a different queue offset).
 */
OSMessage MaybeReceiveQueueMessage(u8 *ctx, s32 flags) {
    OSMessage msg;

    if (OSReceiveMessage((OSMessageQueue *) (ctx + 0x2E4C), &msg, flags) == 1) {
        return msg;
    }
    return 0;
}
