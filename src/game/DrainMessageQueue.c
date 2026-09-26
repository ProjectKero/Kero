#include <dolphin/types.h>
#include <dolphin/os.h>
#include "game/ThpPlayer.h"


static inline OSMessage PopUsedTextureSet(ThpPlayer *player) {
    OSMessage msg;

    if (OSReceiveMessage(&player->usedTextureSetQueue, &msg, OS_MESSAGE_NOBLOCK) == TRUE) {
        return msg;
    }
    return NULL;
}

/**
 * @note Address: 0x8007B478
 * @note Size: 0x64
 * @note Match: 100% (fuzzy)
 *
 * Drains `arg0`'s own message queue (at `arg0 + 0x6E0`): while a message is
 * waiting, forwards `arg0` itself to PushFreeTextureSet and loops. One of
 * PushFreeTextureSet's own previously-unidentified 2 direct callers
 * (0x8007B4C0 - see game/SendQueueMessage2.c's own comment).
 */
void ThpPlayerDrawDone(ThpPlayer *player) {
    OSMessage textureSet;

    if (player != NULL) {
        while (TRUE) {
            textureSet = PopUsedTextureSet(player);
            if (textureSet == NULL) {
                break;
            }
            PushFreeTextureSet(player, textureSet);
        }
    }
}
