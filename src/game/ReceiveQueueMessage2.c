#include <dolphin/types.h>
#include <dolphin/os.h>
#include "game/ThpPlayer.h"

/**
 * @note Address: 0x80079E10
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Byte-for-byte identical shape to PopDecodedAudioBuffer
 * (game/ReceiveQueueMessage.c), just a different queue offset
 * (ctx+0x41C4).
 */
OSMessage PopDecodedTextureSet(ThpPlayer *player, s32 flags) {
    OSMessage msg;

    if (OSReceiveMessage(&player->decodedTextureSetQueue, &msg, flags) == TRUE) {
        return msg;
    }
    return NULL;
}
