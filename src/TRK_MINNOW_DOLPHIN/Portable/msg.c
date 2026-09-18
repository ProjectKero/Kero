#include <dolphin/types.h>
#include <TRK_MINNOW_DOLPHIN/trk.h>

/**
 * @note Address: 0x800F0D50
 * @note Size: 0x1DC
 * @note Match: 98.99% (fuzzy)
 *
 * Landed against ac-decomp's real source (msg.c) - own file, contiguous
 * with nubinit.c's own claim on the left, sandwiched in the not-yet-
 * landed msgbuf.c-cluster auto-blob gap on the right (see trk.h's own
 * comment on this function's bare extern, now superseded by this
 * landing). Real Kero types: `checksum`/`byte`/`byte2` are u8 (ac-decomp's
 * own var_r30/var_r28/var_r28_2). Both `WriteUART1(byte)`/
 * `WriteUART1(byte2)` call sites need an explicit `(s8)` cast on the
 * argument to reproduce retail's real `extsb` right before the call
 * (confirmed via disasm) - typing the locals themselves as signed char
 * instead regressed further (the earlier `byte ^= 0x20` xor-assign step
 * then also picks up an unwanted sign-extend retail doesn't have there).
 * The `i < msg->length` loop bounds must NOT be explicitly cast to s32 -
 * `msg->length` is real u32, so the natural C usual-arithmetic-conversion
 * promotes `i` to unsigned for the comparison, matching retail's real
 * `cmplw`/`cmplwi` (an explicit cast here would force a signed
 * `cmpw`/`cmpwi` instead). WriteUART1/WriteUARTFlush's real return type
 * is UARTError (not ac-decomp's plain s32 `var_r3`) - cast to DSError
 * only at the final return, matching this function's own real signature.
 * NonMatching: 2 of 124 instructions differ (99%+ raw match) - at the
 * shared merge point right after the escape-xor block, retail
 * materializes the call argument via `extsb r3,r28` where our compile
 * reuses the already-masked `clrlwi`'d register directly (both bit
 * patterns are equivalent once WriteUART1 only reads the low byte) - a
 * redundant-cast-elimination tie MWCC resolves differently than retail at
 * just this one control-flow merge point (the structurally-identical
 * checksum-byte stuffing block below matches exactly). Not chased
 * further - low-priority cluster, real logic 100% confirmed.
 */
DSError TRKMessageSend(MessageBuffer *msg) {
    u8 checksum;
    u8 byte;
    u8 byte2;
    UARTError err;
    s32 i;

    checksum = 0;
    for (i = 0; i < msg->length; i++) {
        checksum = checksum + msg->data[i];
    }
    checksum = checksum ^ 0xFF;

    err = WriteUART1(0x7E);
    if (err == 0) {
        for (i = 0; i < msg->length; i++) {
            byte = msg->data[i];
            if (byte == 0x7E || byte == 0x7D) {
                err = WriteUART1(0x7D);
                byte ^= 0x20;
                if (err != 0) {
                    break;
                }
            }
            err = WriteUART1((s8) byte);
            if (err != 0) {
                break;
            }
        }
    }

    if (err == 0) {
        byte2 = checksum;
        for (i = 0; i < 1; i++) {
            if (byte2 == 0x7E || byte2 == 0x7D) {
                err = WriteUART1(0x7D);
                byte2 ^= 0x20;
                if (err != 0) {
                    break;
                }
            }
            err = WriteUART1((s8) byte2);
            if (err != 0) {
                break;
            }
        }
    }

    if (err == 0) {
        err = WriteUART1(0x7E);
    }
    if (err == 0) {
        err = WriteUARTFlush();
    }

    return (DSError) err;
}
