#include <dolphin/types.h>
#include <dolphin/os.h>

/**
 * @note Address: 0x80079AA4
 * @note Size: 0x40
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Receives a message from the OSMessageQueue at ctx+0x2E4C with the
 * given flags, returning the received message value if
 * OSReceiveMessage reports success (return code 1), else 0. The
 * receive counterpart to MaybeSendQueueMessage (game/SendQueueMessage.c,
 * a different queue offset). 2 direct `bl` callers found (0x8007AE70,
 * 0x8007B0F0), neither yet identified.
 */
OSMessage MaybeReceiveQueueMessage(u8 *ctx, s32 flags) {
    OSMessage msg;

    if (OSReceiveMessage((OSMessageQueue *) (ctx + 0x2E4C), &msg, flags) == 1) {
        return msg;
    }
    return 0;
}
