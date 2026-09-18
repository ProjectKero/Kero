#include <dolphin/types.h>
#include <dolphin/os.h>

/**
 * @note Address: 0x8007BDC0
 * @note Size: 0x28
 * @note Match: 88% (fuzzy)
 *
 * Same shape/gap as MaybeSendQueueMessage (game/SendQueueMessage.c, see
 * its own comment for the accepted instruction-scheduling gap) and its
 * siblings: retail schedules `li r5,0x1` before `addi r3,r3,0x6c0`, this
 * compile does the reverse - confirmed via direct disasm of both the
 * retail DOL bytes and this compile's own .o (objdiff-cli's side-by-side
 * display reorders these two lines in a way that looks like a REGISTER
 * mismatch rather than an ORDER mismatch; trust raw disasm over that
 * display, per elfutil's own docstring). OSSendMessage to the queue at
 * ctx+0x6C0 with flags OS_MESSAGE_BLOCK; real disasm never sets up a msg
 * value (r4 is left as whatever the caller already had there) - an
 * uninitialized local reproduces this exactly. 7 confirmed `bl` callers
 * (0x80079F94, 0x8007A000, 0x8007A150, 0x8007A1C0, 0x8007A2A0,
 * 0x8007A310, 0x8007A584), none yet independently decompiled.
 */
void MaybeSendBlockingQueueMessage0x6C0(u8 *ctx) {
    OSMessage msg;

    OSSendMessage((OSMessageQueue *) (ctx + 0x6C0), msg, OS_MESSAGE_BLOCK);
}
