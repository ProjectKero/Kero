#include <dolphin/types.h>
#include <dolphin/ai.h>
#include <dolphin/os.h>
#include <dolphin/os/OSCache.h>
#include <string.h>
#include "game/GameHeap.h"
#include "game/ThpPlayer.h"
#include <dolphin/thp.h>

/* The THP audio DMA callback (game code at 0x8007B310). */
extern void fn_8007B310(void);

/**
 * @note Address: 0x8007C320
 * @note Size: 0x6C
 * @note Match: 100.00% (fuzzy)
 *
 * THPPlayerQuit: restores the AI DMA callback the player replaced and
 * frees it.
 */
void ThpPlayerQuit(ThpPlayer *player) {
    if (player != NULL) {
        BOOL interrupt;

        LCDisable();
        interrupt = OSDisableInterrupts();
        if (player->oldAIDCallback != NULL) {
            AIRegisterDMACallback(player->oldAIDCallback);
        }
        OSRestoreInterrupts(interrupt);
        GameHeapFree(player);
        g_thpPlayer = NULL;
    }
}

/**
 * @note Address: 0x8007C38C
 * @note Size: 0x148
 *
 * THPPlayerInit: allocates the player, hooks the audio DMA callback and,
 * without an external audio system, starts DMA from its own silent
 * buffers. Returns NULL on failure.
 */
ThpPlayer *ThpPlayerInit(s32 audioSystem) {
    BOOL interrupt;
    ThpPlayer *player = GameHeapAlloc(sizeof(ThpPlayer));

    if (player == NULL) {
        return NULL;
    }
    memset(player, 0, sizeof(ThpPlayer));
    LCEnable();
    OSInitMessageQueue(&player->usedTextureSetQueue, player->usedTextureSetMessage, 3);
    if (THPInit() == FALSE) {
        GameHeapFree(player);
        return NULL;
    }
    interrupt = OSDisableInterrupts();
    g_thpPlayer = player;
    player->audioSystem = audioSystem;
    player->soundBufferIndex = 0;
    player->lastAudioBuffer = NULL;
    player->curAudioBuffer = NULL;
    player->oldAIDCallback = AIRegisterDMACallback(fn_8007B310);
    if (player->oldAIDCallback == NULL && player->audioSystem != 0) {
        AIRegisterDMACallback(NULL);
        OSRestoreInterrupts(interrupt);
        GameHeapFree(player);
        g_thpPlayer = NULL;
        return NULL;
    }
    OSRestoreInterrupts(interrupt);
    if (player->audioSystem == 0) {
        memset(player->soundBuffer, 0, sizeof(player->soundBuffer));
        DCFlushRange(player->soundBuffer, sizeof(player->soundBuffer));
        AIInitDMA((u32) player->soundBuffer[player->soundBufferIndex], sizeof(player->soundBuffer[0]));
        AIStartDMA();
    }
    return player;
}
