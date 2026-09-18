#include <dolphin/types.h>
#include <dolphin/os.h>

/**
 * @note Address: 0x8007A444
 * @note Size: 0x28
 * @note Match: 88% (fuzzy)
 *
 * Confirmed via ground-truth disasm - same shape as MaybeSendQueueMessage
 * (game/SendQueueMessage.c, see its own comment for the accepted
 * instruction-scheduling gap), but with flags=1 (OS_MESSAGE_BLOCK) rather
 * than 0, sent to the queue at ctx+0x1A70. Only one direct `bl` caller
 * found (0x80079CF4), not yet identified.
 */
void MaybeSendBlockingQueueMessage(u8 *ctx) {
    OSMessage msg;

    OSSendMessage((OSMessageQueue *) (ctx + 0x1A70), msg, OS_MESSAGE_BLOCK);
}
