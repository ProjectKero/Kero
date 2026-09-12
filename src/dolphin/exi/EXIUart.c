#include <dolphin/types.h>
#include <dolphin/os.h>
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
