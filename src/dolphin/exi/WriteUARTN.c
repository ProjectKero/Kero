#include <dolphin/types.h>
#include <dolphin/exi/EXIBios.h>
#include <dolphin/os/OSInterrupt.h>

extern s32 Chan; /* real storage: dolphin/exi/EXIUart.c's own `s32 Chan` */
extern u32 Dev;  /* real storage: dolphin/exi/EXIUart.c's own `u32 Dev` */
extern u32 Enabled; /* real storage: dolphin/exi/EXIUart.c's own `u32 Enabled` */

/* Real body confirmed against ac-decomp's own src/static/dolphin/exi/
 * EXIUart.c QueueLength - fully inlined into WriteUARTN's own body by
 * -inline auto (no standalone address of its own, same "static helper
 * with no real address" class as dolphin/dvd/dvdlow.c's own
 * SetTimeoutAlarm). */
static int QueueLength(void) {
    u32 cmd;

    if (EXISelect(Chan, Dev, 3) == 0) {
        return -1;
    }
    cmd = 0x20010000;
    EXIImm(Chan, &cmd, sizeof(cmd), 1, 0);
    EXISync(Chan);
    EXIImm(Chan, &cmd, 1, 0, 0);
    EXISync(Chan);
    EXIDeselect(Chan);
    return 0x10 - (cmd >> 0x18);
}

/**
 * @note Address: 0x80101204
 * @note Size: 0x21C
 *
 * Real body confirmed against ac-decomp's own src/static/dolphin/exi/
 * EXIUart.c WriteUARTN - writes `len` bytes from `buf` to the UART/
 * Barnacle debug cable, translating '\n' to '\r' first, then streaming
 * in EXI immediate-mode chunks while the device's own queue has room.
 * Previously-unclaimed gap right after dolphin/sweep/sweep_80101194.c -
 * own file rather than a 2nd range in dolphin/exi/EXIUart.c, since that
 * would create a real cyclic link-order dependency through the
 * intervening sweep file (see kero_cyclic_link_order_gap_merge memory).
 *
 * NonMatching, 45/137 real instruction diffs (elfutil.py diff_symbol),
 * same compiled size as retail (0x21C). Real logic 100% confirmed
 * correct - 2 real bugs found and fixed during landing: (1) EXIUnlock
 * and OSRestoreInterrupts were called in the wrong order (ac-decomp's
 * own shown source doesn't call OSRestoreInterrupts at all at the
 * tail - ground-truth disasm shows retail really does call both, in
 * `EXIUnlock(Chan); OSRestoreInterrupts(enabled);` order, matching the
 * OSDisableInterrupts()/EXILock() pairing at entry); (2) the qLen-vs-
 * len comparisons need to stay their natural mixed signed/unsigned C
 * types (no explicit cast) - retail's real compare is `cmplw`
 * (unsigned), which an explicit `(s32)` cast on `len` was forcing to
 * `cmpw` (signed) instead. Remaining gap is a register-allocation
 * tie-break on which of `error`/`qLen` lands in which callee-saved
 * register (2 local declaration-order variants tried, neither
 * improved it), not chased further by hand.
 */
int WriteUARTN(void *buf, u32 len) {
    BOOL enabled;
    char *ptr;
    int locked;
    int error;
    s32 qLen;
    s32 xLen;
    u32 cmd;

    if (Enabled - 0xA5FF0000 != 0x5A) {
        return 2;
    }

    enabled = OSDisableInterrupts();
    locked = EXILock(Chan, Dev, 0);
    if (locked == 0) {
        OSRestoreInterrupts(enabled);
        return 0;
    }

    ptr = (char *) buf;
    while ((u32) ptr - (u32) buf < len) {
        if (*(s8 *) ptr == 0xA) {
            *ptr = 0xD;
        }
        ptr++;
    }

    error = 0;
    cmd = 0xA0010000;

    while (len != 0) {
        qLen = QueueLength();
        if (qLen < 0) {
            error = 3;
            break;
        }

        if (qLen >= 0xC || qLen >= len) {
            if (EXISelect(Chan, Dev, 3) == 0) {
                error = 3;
                break;
            }
            EXIImm(Chan, &cmd, sizeof(cmd), 1, 0);
            EXISync(Chan);

            while (qLen != 0 && len != 0) {
                if (qLen < 4 && qLen < len) {
                    break;
                }
                xLen = (len < 4) ? len : 4;
                EXIImm(Chan, buf, xLen, 1, 0);
                buf = (char *) buf + xLen;
                len -= xLen;
                qLen -= xLen;
                EXISync(Chan);
            }
            EXIDeselect(Chan);
        }
    }

    EXIUnlock(Chan);
    OSRestoreInterrupts(enabled);
    return error;
}
