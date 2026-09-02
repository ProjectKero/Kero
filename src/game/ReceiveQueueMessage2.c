#include <dolphin/types.h>
#include <dolphin/os.h>

/**
 * @note Address: 0x80079E10
 * @note Size: 0x40
 *
 * Byte-for-byte identical shape to MaybeReceiveQueueMessage
 * (game/ReceiveQueueMessage.c), just a different queue offset
 * (ctx+0x41C4). 4 direct `bl` callers found (0x8007B6BC, 0x8007B6F4,
 * 0x8007B84C, 0x8007B878), none yet identified.
 */
s32 MaybeReceiveQueueMessage2(u8 *ctx, s32 flags) {
    OSMessage msg;

    if (OSReceiveMessage((OSMessageQueue *) (ctx + 0x41C4), &msg, flags) == 1) {
        return (s32) msg;
    }
    return 0;
}
