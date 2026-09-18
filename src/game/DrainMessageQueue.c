#include <dolphin/types.h>
#include <dolphin/os.h>

void MaybeSendQueueMessage2(u8 *ctx);

/**
 * @note Address: 0x8007B478
 * @note Size: 0x64
 * @note Match: 100% (fuzzy)
 *
 * Drains `arg0`'s own message queue (at `arg0 + 0x6E0`): while a message is
 * waiting, forwards `arg0` itself to MaybeSendQueueMessage2 and loops. One of
 * MaybeSendQueueMessage2's own previously-unidentified 2 direct callers
 * (0x8007B4C0 - see game/SendQueueMessage2.c's own comment).
 */
char DrainMessageQueue(u8 *arg0) {
    OSMessage msg;
    OSMessage *new_var;
    OSMessage sp8;

    if (arg0 != NULL) {
        new_var = &sp8;
    loop:
        if (OSReceiveMessage((OSMessageQueue *) (arg0 + 0x6E0), &sp8, 0) == 1) {
            msg = *new_var;
        } else {
            sp8 = *new_var;
            msg = NULL;
        }
        if (0 != msg) {
            MaybeSendQueueMessage2(arg0);
            goto loop;
        }
    }
}
