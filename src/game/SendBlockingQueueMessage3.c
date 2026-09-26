#include <dolphin/types.h>
#include <dolphin/os.h>
#include "game/ThpPlayer.h"

/**
 * @note Address: 0x8007A49C
 * @note Size: 0x28
 * @note Match: 88% (fuzzy)
 *
 * Same shape/gap as PushFreeAudioBuffer (game/SendQueueMessage.c, see
 * its own comment for the accepted instruction-scheduling gap): retail
 * schedules `li r5,0x1` before `addi r3,r3,0x1a30`, this compile does
 * the reverse - confirmed via direct disasm of both the retail DOL
 * bytes and this compile's own .o (objdiff-cli's side-by-side display
 * reorders these two lines in a way that looks like a REGISTER mismatch
 * rather than an ORDER mismatch; trust raw disasm over that display,
 * per elfutil's own docstring). Tried reordering the source statements
 * and materializing the queue pointer into its own named local first;
 * neither changed MWCC's instruction order - same plateau as every
 * other sibling in this family. OSSendMessage to the queue at
 * ctx+0x1A30 with flags OS_MESSAGE_BLOCK; real disasm never sets up a
 * msg value (r4 is left as whatever the caller already had there) - an
 * uninitialized local reproduces this exactly.
 *
 * Sits between the confirmed PopReadedBuffer2
 * (ctx+0x1A70) and PopReadedBuffer (ctx+0x1A50) in
 * retail address order - ctx+0x1A30/0x1A50/0x1A70 read as 3 entries of
 * an OSMessageQueue array (0x20 bytes apart), so this is that array's
 * 3rd send-side member. No `bl` caller found yet.
 */
void PushFreeReadBuffer(ThpPlayer *player, OSMessage readBuffer) {
    OSSendMessage(&player->freeReadBufferQueue, readBuffer, OS_MESSAGE_BLOCK);
}
