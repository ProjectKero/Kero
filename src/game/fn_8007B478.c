#include <dolphin/types.h>
#include <dolphin/os.h>

void MaybeSendQueueMessage2(u8 *ctx);

/**
 * @note Address: 0x8007B478
 * @note Size: 0x64
 *
 * Drains `arg0`'s own message queue (at `arg0 + 0x6E0`): while a
 * message is waiting, forwards `arg0` itself to MaybeSendQueueMessage2
 * and loops. One of MaybeSendQueueMessage2's own previously-unidentified
 * 2 direct callers (0x8007B4C0 - see game/SendQueueMessage2.c's own
 * comment).
 *
 * NonMatching: 3/25 words differ - a register-allocation tie-break
 * (retail keeps the received-message value in r4, this compile in r0)
 * with control flow and every field/argument otherwise confirmed
 * identical against ground-truth disasm; not chased further.
 */
void fn_8007B478(u8 *arg0) {
    OSMessage msg;
    OSMessage sp8;

    if (arg0 != NULL) {
    loop:
        if (OSReceiveMessage((OSMessageQueue *) (arg0 + 0x6E0), &sp8, 0) == 1) {
            msg = sp8;
        } else {
            msg = NULL;
        }
        if (msg != NULL) {
            MaybeSendQueueMessage2(arg0);
            goto loop;
        }
    }
}
