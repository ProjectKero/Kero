#include <dolphin/types.h>
#include <dolphin/os.h>
#include "game/ThpPlayer.h"

/**
 * @note Address: 0x80079AE4
 * @note Size: 0x28
 * @note Match: 88% (fuzzy)
 *
 * Confirmed via ground-truth disasm. Sends a message to the
 * OSMessageQueue at ctx+0x2E2C with flags 0. The real disasm never sets
 * up a msg value (r4 is left as whatever the caller already had there) -
 * an uninitialized local reproduces this exactly, since nothing in this
 * function ever writes to it. 3 direct `bl` callers found (0x8007B084,
 * 0x8007B2D4, 0x8007BCEC), none yet identified. Real struct/field name
 * for ctx unconfirmed.
 *
 * raw_bytes_match 2/10 words differ (both in the prologue): retail
 * schedules `li r5,0` before `addi r3,r3,0x2E2C`, this compile does the
 * reverse. Tried reordering the source statements, materializing each
 * argument into its own named local first, and removing the `void*`
 * cast layer - none changed MWCC's instruction order. Also ran the
 * permuter (single-function extracted base.c, ~22000 iterations, base
 * score 60, never improved) - a genuine scheduling choice tied to this
 * call shape, not something source-level restructuring can influence.
 * Accepted as a documented NonMatching plateau (same class/cause as
 * this file's 4 siblings: PushFreeTextureSet,
 * PushReadedBuffer2, PushFreeReadBuffer,
 * PrepareReady).
 */
void PushFreeAudioBuffer(ThpPlayer *player, OSMessage audioBuffer) {
    OSSendMessage(&player->freeAudioBufferQueue, audioBuffer, OS_MESSAGE_NOBLOCK);
}
