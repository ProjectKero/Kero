#include <dolphin/types.h>
#include <dolphin/os.h>
#include "game/ThpPlayer.h"

/**
 * @note Address: 0x8007A444
 * @note Size: 0x28
 * @note Match: 88% (fuzzy)
 *
 * Confirmed via ground-truth disasm - same shape as PushFreeAudioBuffer
 * (game/SendQueueMessage.c, see its own comment for the accepted
 * instruction-scheduling gap), but with flags=1 (OS_MESSAGE_BLOCK) rather
 * than 0, sent to the queue at ctx+0x1A70. Only one direct `bl` caller
 * found (0x80079CF4), not yet identified.
 */
void PushReadedBuffer2(ThpPlayer *player, OSMessage readBuffer) {
    OSSendMessage(&player->readedBufferQueue2, readBuffer, OS_MESSAGE_BLOCK);
}
