#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/os/OSInterrupt.h>
#include <dolphin/exi/EXIBios.h>

#define EXI_MAGIC 0xa5ff005a

/* NOT static, unlike pikmin2's source - real retail link requires external
 * linkage here: dolphin/exi/WriteUARTN.c references Chan by name too, so a
 * static (internal-linkage) definition here fails the link with
 * "undefined: 'Chan'" when that neighbor's own object tries to resolve it. */
s32 Chan;
u32 Dev;
u32 Enabled;
u32 BarnacleEnabled;

static BOOL ProbeBarnacle(s32 chan, u32 dev, u32 *revision) {
    BOOL err;
    u32 cmd;

    if (chan != 2 && dev == 0 && !EXIAttach(chan, NULL)) {
        return FALSE;
    }

    err = !EXILock(chan, dev, NULL);
    if (!err) {
        err = !EXISelect(chan, dev, EXI_FREQ_1M);
        if (!err) {
            cmd = 0x20011300;
            err = FALSE;
            err |= !EXIImm(chan, &cmd, 4, EXI_WRITE, NULL);
            err |= !EXISync(chan);
            err |= !EXIImm(chan, revision, 4, EXI_READ, NULL);
            err |= !EXISync(chan);
            err |= !EXIDeselect(chan);
        }
        EXIUnlock(chan);
    }

    if (chan != 2 && dev == 0) {
        EXIDetach(chan);
    }

    if (err) {
        return FALSE;
    }

    return (*revision != 0xFFFFFFFF) ? TRUE : FALSE;
}

void __OSEnableBarnacle(s32 chan, u32 dev) {
    u32 id;

    if (EXIGetID(chan, dev, &id)) {
        switch (id) {
        case 0xffffffff:
        case EXI_MEMORY_CARD_59:
        case EXI_MEMORY_CARD_123:
        case EXI_MEMORY_CARD_251:
        case EXI_MEMORY_CARD_507:
        case EXI_USB_ADAPTER:
        case EXI_NPDP_GDEV:
        case EXI_MODEM:
        case EXI_MARLIN:
        case 0x04220000:
        case 0x04020100:
        case 0x04020200:
        case 0x04020300:
        case 0x04040404:
        case 0x04060000:
        case 0x04120000:
        case 0x04130000:
        case 0x80000000 | EXI_MEMORY_CARD_59:
        case 0x80000000 | EXI_MEMORY_CARD_123:
        case 0x80000000 | EXI_MEMORY_CARD_251:
        case 0x80000000 | EXI_MEMORY_CARD_507:
            break;
        default:
            if (ProbeBarnacle(chan, dev, &id)) {
                Chan = chan;
                Dev = dev;
                Enabled = BarnacleEnabled = EXI_MAGIC;
            }
            break;
        }
    }
}

/* Fused 2026-09-12 from dolphin/sweep/sweep_80101194.c (address-contiguous
 * immediately after, 0x80101194-0x80101204) - real name/body confirmed
 * against pikmin2/ac-decomp/tww's own src/Dolphin/exi/EXIUart.c
 * InitializeUART (real signature `int InitializeUART(void)` in every
 * reference decomp, taking no parameters) - yet the only landed caller,
 * src/MSL/uart_console_io.c's __write_console (already independently
 * TRUE 100%), really does materialize an unused `0xE100` argument
 * before the call. NOT a bug: retail's own real compiled __write_console
 * does the exact same thing (confirmed by that caller's own byte-exact
 * match) - PPC EABI's calling convention doesn't care about an unread
 * argument register, so this is a genuine, harmless quirk already
 * correctly reflected on both sides, not something to "fix" by removing
 * the argument (that would regress __write_console's own match).
 * Chan/Dev/Enabled/BarnacleEnabled are this file's own real
 * globals (defined above), dropping the sweep placeholder's own
 * `extern s32 BarnacleEnabled/Chan/Dev/Enabled` re-declarations (2 of
 * which were the wrong type - Dev/Enabled/BarnacleEnabled are u32, not
 * s32; only Chan is really s32). The `(BarnacleEnabled + 0x5A010000) ==
 * 0x5A` sentinel check is retail's own real compiled comparison for
 * `BarnacleEnabled == EXI_MAGIC` (0xa5ff005a) - kept in this exact
 * add-based form rather than "cleaned up" to a direct `==` since the
 * placeholder body is already TRUE 100% and an equivalent-looking
 * rewrite risks a different codegen choice, per this project's own
 * established caution around touching already-byte-matching bodies. */

/**
 * @note Address: 0x80101194
 * @note Size: 0x70
 * @note Match: 100% (fuzzy)
 */
s32 InitializeUART(void) {
    if ((u32) (BarnacleEnabled + 0x5A010000) == 0x5AU) {
        return 0;
    }

    if (!(OSGetConsoleType() & 0x10000000)) {
        Enabled = 0;
        return 2;
    }

    Enabled = 0xA5FF005A;
    Chan = 0;
    Dev = 1;
    return 0;
}

/* Fused 2026-09-12 from dolphin/exi/WriteUARTN.c (address-contiguous
 * immediately after, 0x80101204-0x80101420) - both real fragments of the
 * same ac-decomp/pikmin2/tww src/dolphin/exi/EXIUart.c TU. WriteUARTN.c's
 * own comment cited a real dtk cyclic-link-order dependency through the
 * intervening dolphin/sweep/sweep_80101194.c - that file is no longer a
 * separate link-order node (its own InitializeUART was merged into this
 * same file just above), so that specific cycle no longer exists,
 * confirmed by a clean dtk split with zero errors (same pattern as
 * dvd.c absorbing dvd_4.c earlier this session). Dropped WriteUARTN.c's
 * own redundant `extern s32/u32 Chan/Dev/Enabled` re-declarations in
 * favor of this file's own real globals directly. */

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
 * @note Match: 95.99% (fuzzy)
 *
 * Real body confirmed against ac-decomp's own src/static/dolphin/exi/
 * EXIUart.c WriteUARTN - writes `len` bytes from `buf` to the UART/
 * Barnacle debug cable, translating '\n' to '\r' first, then streaming
 * in EXI immediate-mode chunks while the device's own queue has room.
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
