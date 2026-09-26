#include <dolphin/types.h>
#include <dolphin/os.h>
#include "game/ThpPlayer.h"

/**
 * @note Address: 0x80079D70
 * @note Size: 0xA0
 *
 * The sample's CreateAudioDecodeThread; the thread gets the player and
 * finds `task` (the movie data when playing from memory) in it.
 */
BOOL CreateAudioDecodeThread(ThpPlayer *player, OSPriority priority, void *task) {
    player->audioDecodeTask = task;
    if (!OSCreateThread(&player->audioDecodeThread, task != NULL ? fn_80079B0C : fn_80079C28, player,
                        player->audioDecodeThreadStack + sizeof(player->audioDecodeThreadStack),
                        sizeof(player->audioDecodeThreadStack), priority, OS_THREAD_ATTR_DETACH)) {
        return FALSE;
    }
    OSInitMessageQueue(&player->freeAudioBufferQueue, player->freeAudioBufferMessage, 3);
    OSInitMessageQueue(&player->decodedAudioBufferQueue, player->decodedAudioBufferMessage, 3);
    player->audioDecodeThreadCreated = TRUE;
    return TRUE;
}
