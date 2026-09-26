#include <dolphin/types.h>
#include <dolphin/os.h>
#include "game/ThpPlayer.h"

/**
 * @note Address: 0x8007A3A0
 * @note Size: 0xA4
 *
 * The sample's CreateVideoDecodeThread; the thread gets the player and
 * finds `task` (the movie data when playing from memory) in it.
 */
BOOL CreateVideoDecodeThread(ThpPlayer *player, OSPriority priority, void *task) {
    player->videoDecodeTask = task;
    if (!OSCreateThread(&player->videoDecodeThread, task != NULL ? fn_80079E78 : fn_8007A068, player,
                        player->videoDecodeThreadStack + sizeof(player->videoDecodeThreadStack),
                        sizeof(player->videoDecodeThreadStack), priority, OS_THREAD_ATTR_DETACH)) {
        return FALSE;
    }
    OSInitMessageQueue(&player->freeTextureSetQueue, player->freeTextureSetMessage, 3);
    OSInitMessageQueue(&player->decodedTextureSetQueue, player->decodedTextureSetMessage, 3);
    player->videoDecodeThreadCreated = TRUE;
    player->first = TRUE;
    return TRUE;
}
