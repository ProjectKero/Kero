#include <dolphin/types.h>
#include <dolphin/os.h>
#include "game/ThpPlayer.h"

/**
 * @note Address: 0x80079AA4
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Receives a message from the OSMessageQueue at ctx+0x2E4C with the given
 * flags, returning the received message value if OSReceiveMessage reports
 * success (return code 1), else 0. The receive counterpart to
 * PushFreeAudioBuffer (game/SendQueueMessage.c, a different queue offset).
 */
OSMessage PopDecodedAudioBuffer(ThpPlayer *player, s32 flags) {
    OSMessage msg;

    if (OSReceiveMessage(&player->decodedAudioBufferQueue, &msg, flags) == TRUE) {
        return msg;
    }
    return NULL;
}
