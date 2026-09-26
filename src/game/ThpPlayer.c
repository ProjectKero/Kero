#include <dolphin/types.h>
#include <dolphin/ai.h>
#include <dolphin/os.h>
#include <dolphin/os/OSCache.h>
#include <string.h>
#include "game/GameHeap.h"
#include "game/ServiceLargeStreamBuffer.h"
#include "game/ThpPlayer.h"
#include <dolphin/thp.h>

/* The THP audio DMA callback (game code at 0x8007B310). */
extern void fn_8007B310(void);

#define THP_ROUND_UP_32(x) (((x) + 0x1F) & ~0x1F)

/**
 * @note Address: 0x8007C004
 * @note Size: 0xA0
 *
 * The buffer memory an open `player` needs: its read buffers (or the whole
 * movie when playing from memory), three YUV frame buffers, three audio
 * buffers if it has audio, and 0x1000 bytes of work space. 0 if the player
 * isn't open.
 */
u32 ThpPlayerCalcNeedMemory(ThpPlayer *player) {
    u32 size;

    if (player->isOpen) {
        if (player->isOnMemory) {
            size = THP_ROUND_UP_32(player->header.movieDataSize);
        } else {
            size = THP_ROUND_UP_32(player->header.bufSize) * 10;
        }
        size += THP_ROUND_UP_32(player->videoInfo.xSize * player->videoInfo.ySize) * 3;
        size += THP_ROUND_UP_32(player->videoInfo.xSize * player->videoInfo.ySize / 4) * 3;
        size += THP_ROUND_UP_32(player->videoInfo.xSize * player->videoInfo.ySize / 4) * 3;
        if (player->audioExist) {
            size += THP_ROUND_UP_32(player->header.audioMaxSamples * 4) * 3;
        }
        return size + 0x1000;
    }
    return 0;
}

/**
 * @note Address: 0x8007C0A4
 * @note Size: 0x50
 *
 * THPPlayerClose: closes the movie file of an open, stopped player.
 */
BOOL ThpPlayerClose(ThpPlayer *player) {
    if (player->isOpen && player->state == 0) {
        player->isOpen = FALSE;
        CloseStreamBufferSlot(player->stream);
        return TRUE;
    }
    return FALSE;
}

/**
 * @note Address: 0x8007C0F4
 * @note Size: 0x22C
 *
 * THPPlayerOpen: opens the movie `desc` names and reads its header and
 * video/audio info.
 */
BOOL ThpPlayerOpen(ThpPlayer *player, void *desc, BOOL onMemory) {
    u32 i;

    if (player == NULL) {
        return FALSE;
    }
    if (player->isOpen) {
        return FALSE;
    }
    memset(&player->videoInfo, 0, sizeof(THPVideoInfo));
    memset(&player->audioInfo, 0, sizeof(THPAudioInfo));
    player->stream = OpenDvdAudioStream(desc, "rb");
    if (player->stream == NULL) {
        return FALSE;
    }
    if (ServiceLargeStreamBuffer(&player->header, sizeof(THPHeader), 1, player->stream) != sizeof(THPHeader)) {
        CloseStreamBufferSlot(player->stream);
        return FALSE;
    }
    if (strcmp(player->header.magic, "THP") != 0) {
        CloseStreamBufferSlot(player->stream);
        return FALSE;
    }
    if (player->header.version != 0x11000) {
        CloseStreamBufferSlot(player->stream);
        return FALSE;
    }
    SeekStreamBufferSlot(player->stream, player->header.compInfoDataOffsets, 0);
    if (ServiceLargeStreamBuffer(&player->compInfo, sizeof(THPFrameCompInfo), 1, player->stream) != sizeof(THPFrameCompInfo)) {
        CloseStreamBufferSlot(player->stream);
        return FALSE;
    }
    player->audioExist = FALSE;
    for (i = 0; i < player->compInfo.numComponents; i++) {
        switch (player->compInfo.frameComp[i]) {
        case 0:
            if (ServiceLargeStreamBuffer(&player->videoInfo, sizeof(THPVideoInfo), 1, player->stream) != sizeof(THPVideoInfo)) {
                CloseStreamBufferSlot(player->stream);
                return FALSE;
            }
            break;
        case 1:
            if (ServiceLargeStreamBuffer(&player->audioInfo, sizeof(THPAudioInfo), 1, player->stream) != sizeof(THPAudioInfo)) {
                CloseStreamBufferSlot(player->stream);
                return FALSE;
            }
            player->audioExist = TRUE;
            break;
        default:
            return FALSE;
        }
    }
    player->internalState = 0;
    player->state = 0;
    player->playFlag = 0;
    player->isOnMemory = onMemory;
    player->isOpen = TRUE;
    player->curVolume = 127.0f;
    player->targetVolume = player->curVolume;
    player->rampCount = 0;
    return TRUE;
}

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
