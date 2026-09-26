#include <dolphin/types.h>
#include "game/ThpPlayer.h"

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
