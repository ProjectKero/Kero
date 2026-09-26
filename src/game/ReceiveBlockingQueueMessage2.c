#include <dolphin/types.h>
#include <dolphin/os.h>
#include "game/ThpPlayer.h"

/**
 * @note Address: 0x8007A4C4
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Byte-for-byte identical shape to PopReadedBuffer2
 * (game/ReceiveBlockingQueueMessage.c) but for the queue at ctx+0x1A50
 * instead of ctx+0x1A70. 2 confirmed real `bl` callers, both still
 * undecompiled:
 *  - fn_8007A068 (0x8007A214, 1 site) - the same 0x2C4-byte dispatcher
 *    that also calls PopReadedBuffer2 twice.
 *  - AudioDecoder (0x80079C40, 1 site) - the THP movie player's audio
 *    decode thread: receives a frame from THIS queue (0x1A50), resolves
 *    its component table, calls THPAudioDecode for each audio component
 *    (type 1), then sends the frame on via PushReadedBuffer2
 *    (ctx+0x1A70) and loops. `ctx` is the THP player state.
 */
OSMessage PopReadedBuffer(ThpPlayer *player) {
    OSMessage msg;

    OSReceiveMessage(&player->readedBufferQueue, &msg, OS_MESSAGE_BLOCK);
    return msg;
}
