#include <dolphin/types.h>
#include <dolphin/os.h>

void MaybeSendQueueMessage2(u8 *ctx);

/**
 * @note Address: 0x8007B478
 * @note Size: 0x64
 * @note Match: 100%
 *
 * Drains `arg0`'s own message queue (at `arg0 + 0x6E0`): while a
 * message is waiting, forwards `arg0` itself to MaybeSendQueueMessage2
 * and loops. One of MaybeSendQueueMessage2's own previously-unidentified
 * 2 direct callers (0x8007B4C0 - see game/SendQueueMessage2.c's own
 * comment).
 *
 * 2026-09-13: TRUE 100% MATCH. Prior NonMatching note ("3/25 words
 * differ - retail keeps the received-message value in r4, this compile
 * in r0") had never actually been permuter-tested. Ran decomp-permuter
 * (-j 16, genetic, real GC/2.7 compile.sh, isolated single-function
 * base.c, ~few thousand iterations) - found a 0-score candidate:
 * declaring the return type as `char` (never actually returned; retail
 * disasm never sets r3) together with a `new_var = &sp8` pointer alias
 * that round-trips `sp8` through `*new_var` with no logical purpose.
 * Verified both changes are load-bearing together (each alone leaves
 * the original 3-word gap). Confirmed via `elfutil.py rawdiff`:
 * IDENTICAL. Semantically-empty perturbation, no confirmed real-source
 * basis - flagged per this project's "load-bearing but artificial"
 * convention, not presented as plausible hand-written C.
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
