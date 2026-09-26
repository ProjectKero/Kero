#include <dolphin/types.h>
#include <dolphin/os.h>
#include "game/ThpPlayer.h"

/**
 * @note Address: 0x80079E50
 * @note Size: 0x28
 * @note Match: 88% (fuzzy)
 *
 * Confirmed via ground-truth disasm - identical shape to
 * PushFreeAudioBuffer (game/SendQueueMessage.c, see its own comment
 * for the accepted instruction-scheduling gap), just a different queue
 * offset (ctx+0x41A4). 2 direct `bl` callers found (0x8007B4C0,
 * 0x8007BCBC), neither yet identified.
 */
void PushFreeTextureSet(ThpPlayer *player, OSMessage textureSet) {
    OSSendMessage(&player->freeTextureSetQueue, textureSet, OS_MESSAGE_NOBLOCK);
}
