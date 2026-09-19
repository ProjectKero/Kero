#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/exi/EXIBios.h>

static void WriteSramCallback(s32 chan, OSContext* context);
static BOOL WriteSram(void* buffer, u32 offset, u32 size);

SramControlBlock Scb;

static void WriteSramCallback(s32 chan, OSContext* context) {
    Scb.sync = WriteSram(Scb.sram + Scb.offset, Scb.offset, RTC_SRAM_SIZE - Scb.offset);
    if (Scb.sync) {
        Scb.offset = RTC_SRAM_SIZE;
    }
}

static inline BOOL ReadSram(void* buffer) {
    BOOL err;
    u32 cmd;

    DCInvalidateRange(buffer, RTC_SRAM_SIZE);

    if (!EXILock(RTC_CHAN, RTC_DEV, 0)) {
        return FALSE;
    }
    if (!EXISelect(RTC_CHAN, RTC_DEV, RTC_FREQ)) {
        EXIUnlock(RTC_CHAN);
        return FALSE;
    }

    cmd = RTC_CMD_READ | RTC_SRAM_ADDR;
    err = FALSE;
    err |= !EXIImm(RTC_CHAN, &cmd, 4, 1, NULL);
    err |= !EXISync(RTC_CHAN);
    err |= !EXIDma(RTC_CHAN, buffer, RTC_SRAM_SIZE, 0, NULL);
    err |= !EXISync(RTC_CHAN);
    err |= !EXIDeselect(RTC_CHAN);
    EXIUnlock(RTC_CHAN);

    return !err;
}

static BOOL WriteSram(void* buffer, u32 offset, u32 size) {
    BOOL err;
    u32 cmd;

    if (!EXILock(RTC_CHAN, RTC_DEV, WriteSramCallback)) {
        return FALSE;
    }
    if (!EXISelect(RTC_CHAN, RTC_DEV, RTC_FREQ)) {
        EXIUnlock(RTC_CHAN);
        return FALSE;
    }

    offset <<= 6;
    cmd = RTC_CMD_WRITE | RTC_SRAM_ADDR + offset;
    err = FALSE;
    err |= !EXIImm(RTC_CHAN, &cmd, 4, 1, NULL);
    err |= !EXISync(RTC_CHAN);
    err |= !EXIImmEx(RTC_CHAN, buffer, (s32) size, 1);
    err |= !EXIDeselect(RTC_CHAN);
    EXIUnlock(RTC_CHAN);

    return !err;
}

void __OSInitSram(void) {
    Scb.locked = Scb.enabled = FALSE;
    Scb.sync = ReadSram(Scb.sram);
    Scb.offset = RTC_SRAM_SIZE;
    OSSetGbsMode(OSGetGbsMode());
}

static void* LockSram(u32 offset) {
    BOOL enabled;
    enabled = OSDisableInterrupts();

    if (Scb.locked != FALSE) {
        OSRestoreInterrupts(enabled);
        return NULL;
    }

    Scb.enabled = enabled;
    Scb.locked = TRUE;

    return Scb.sram + offset;
}

OSSram* __OSLockSram(void) {
    return LockSram(0);
}

OSSramEx* __OSLockSramEx(void) {
    return LockSram(sizeof(OSSram));
}

BOOL UnlockSram(BOOL commit, u32 offset) {
    u16* p;

    if (commit) {
        if (offset == 0) {
            OSSram* sram = (OSSram*) Scb.sram;

            if (2u < (sram->flags & 3)) {
                sram->flags &= ~3;
            }

            sram->checkSum = sram->checkSumInv = 0;
            for (p = (u16*) &sram->counterBias; p < (u16*) (Scb.sram + sizeof(OSSram)); p++) {
                sram->checkSum += *p;
                sram->checkSumInv += ~*p;
            }
        }

        if (offset < Scb.offset) {
            Scb.offset = offset;
        }

        if (Scb.offset <= sizeof(OSSram)) {
            OSSramEx* sramEx = (OSSramEx*) (Scb.sram + sizeof(OSSram));
            if ((sramEx->gbs & 0x7C00u) == 0x5000u || (sramEx->gbs & 0xC0u) == 0xC0u) {
                sramEx->gbs = 0;
            }
        }

        Scb.sync = WriteSram(Scb.sram + Scb.offset, Scb.offset, RTC_SRAM_SIZE - Scb.offset);
        if (Scb.sync) {
            Scb.offset = RTC_SRAM_SIZE;
        }
    }
    Scb.locked = FALSE;
    OSRestoreInterrupts(Scb.enabled);
    return Scb.sync;
}

BOOL __OSUnlockSram(BOOL commit) {
    return UnlockSram(commit, 0);
}

BOOL __OSUnlockSramEx(BOOL commit) {
    return UnlockSram(commit, sizeof(OSSram));
}

BOOL __OSSyncSram(void) {
    return Scb.sync;
}

/**
 * @note Address: 0x800D563C
 * @note Size: 0x124
 * @note Match: 100% (fuzzy)
 *
 * Confirmed real name/behavior via m2c against pikmin2's real OSRtc.c
 * __OSReadROM (exact 0x124-byte size match). Same EXILock/EXISelect/
 * EXIImm/EXISync/EXIDma/EXIDeselect/EXIUnlock shape as this file's own
 * ReadSram/WriteSram helpers above, reading `length` bytes from the RTC/
 * SRAM device's ROM region at `offset` (encoded into the command word via
 * offset<<6, same as retail). Address-contiguous with this file's own
 * range - directly follows __OSSyncSram above.
 */
BOOL __OSReadROM(void *buffer, s32 length, s32 offset) {
    BOOL err;
    u32 cmd;

    DCInvalidateRange(buffer, (u32) length);

    if (!EXILock(RTC_CHAN, RTC_DEV, 0)) {
        return FALSE;
    }
    if (!EXISelect(RTC_CHAN, RTC_DEV, RTC_FREQ)) {
        EXIUnlock(RTC_CHAN);
        return FALSE;
    }

    cmd = (u32) (offset << 6);
    err = FALSE;
    err |= !EXIImm(RTC_CHAN, &cmd, 4, 1, NULL);
    err |= !EXISync(RTC_CHAN);
    err |= !EXIDma(RTC_CHAN, buffer, length, 0, NULL);
    err |= !EXISync(RTC_CHAN);
    err |= !EXIDeselect(RTC_CHAN);
    EXIUnlock(RTC_CHAN);

    return !err;
}

/**
 * @note Address: 0x800D5760
 * @note Size: 0x80
 * @note Match: 100% (fuzzy)
 *
 * pikmin2 OSRtc.c. The unused `tmp` local is what gives retail its extra
 * 8 bytes of stack frame.
 */
u32 OSGetSoundMode(void) {
    OSSram* sram;
    u32 mode;
    u32 tmp; // dumbass compiler

    sram = LockSram(0);
    mode = (sram->flags & 0x4) ? OS_SOUND_MODE_STEREO : OS_SOUND_MODE_MONO;
    __OSUnlockSram(FALSE);
    return mode;
}

/**
 * @note Address: 0x800D57E0
 * @note Size: 0xA4
 * @note Match: 100% (fuzzy)
 *
 * pikmin2 OSRtc.c.
 */
void OSSetSoundMode(u32 mode) {
    OSSram* sram;
    u32 tmp; // dumbass compiler

    mode <<= 2;
    mode &= 4;

    sram = LockSram(0);
    if (mode == (sram->flags & 4)) {
        __OSUnlockSram(FALSE);
        return;
    }

    sram->flags &= ~4;
    sram->flags |= mode;
    __OSUnlockSram(TRUE);
}

/**
 * @note Address: 0x800D5884
 * @note Size: 0x6C
 * @note Match: 100% (fuzzy)
 *
 * tww OSRtc.c (not in pikmin2), in its siblings' LockSram/`tmp` shape.
 */
u8 OSGetLanguage(void) {
    OSSram* sram;
    u8 language;
    u32 tmp;

    sram = LockSram(0);
    language = sram->language;
    __OSUnlockSram(FALSE);
    return language;
}

/**
 * @note Address: 0x800D58F0
 * @note Size: 0x84
 * @note Match: 100% (fuzzy)
 *
 * pikmin2 OSRtc.c.
 */
u16 OSGetWirelessID(s32 channel) {
    OSSramEx* sram;
    u16 id;

    sram = __OSLockSramEx();
    id   = sram->wirelessPadID[channel];
    __OSUnlockSramEx(FALSE);
    return id;
}

/**
 * @note Address: 0x800D5974
 * @note Size: 0xAC
 * @note Match: 100% (fuzzy)
 *
 * pikmin2 OSRtc.c.
 */
void OSSetWirelessID(s32 channel, u16 id) {
    OSSramEx* sram;

    sram = __OSLockSramEx();
    if (sram->wirelessPadID[channel] != id) {
        sram->wirelessPadID[channel] = id;
        __OSUnlockSramEx(TRUE);
        return;
    }

    __OSUnlockSramEx(FALSE);
}

/* Same real logic as __OSLockSramEx()+gbs-read+__OSUnlockSramEx(FALSE), but
 * with __OSLockSramEx's body inlined and UnlockSram called directly with a
 * literal offset - confirmed via disasm this is what -O4 actually produced
 * for these two callers specifically (not a difference in source, just a
 * per-call-site inlining decision within this file's own single
 * translation unit). */
u16 OSGetGbsMode(void) {
    BOOL enabled;
    u8* sramBase;
    OSSramEx* sram;
    long gbs;
    u16 id;

    sramBase = Scb.sram;
    enabled = OSDisableInterrupts();
    if (Scb.locked != FALSE) {
        OSRestoreInterrupts(enabled);
        sram = NULL;
    } else {
        Scb.enabled = enabled;
        Scb.locked = TRUE;
        sram = (OSSramEx*) (sramBase + sizeof(OSSram));
    }

    gbs = sram->gbs;
    id = gbs;
    UnlockSram(FALSE, sizeof(OSSram));
    return id;
}

/* Pure register-allocation artifact (decomp-permuter), not a real
 * semantic helper - routing the mode-mask's u32 widen through a
 * separate inline function nudges MWCC's -O4 codegen closer to
 * retail's real instruction schedule in OSSetGbsMode below. */
static inline u32 WidenU32(s32 value) {
    return (u32) value;
}

/* TRUE 100%. The register-scheduling gap this needed was a real
 * pointer-materialization idiom, not a tie-break: retail takes `&Scb` once
 * into a resident register (`scb` below) rather than re-deriving it after
 * the `OSDisableInterrupts()` call boundary, and separately takes
 * `&scb->locked` once (`lockedPtr` below) for both its read (the lock
 * check) and its later write (`*lockedPtr = TRUE`) instead of two
 * independent field accesses. */
void OSSetGbsMode(u16 mode) {
    BOOL enabled;
    OSSramEx* sram;
    s32 lockMask;
    u8* sramBase;
    SramControlBlock* scb = &Scb;

    lockMask = mode & 0x7C00;
    sramBase = scb->sram;
    if ((u32) lockMask == 0x5000 || WidenU32(mode & 0xC0) == 0xC0) {
        mode = 0;
    }

    enabled = OSDisableInterrupts();
    {
        BOOL* lockedPtr = &scb->locked;
        if (*lockedPtr != FALSE) {
            OSRestoreInterrupts(enabled);
            sram = NULL;
        } else {
            scb->enabled = enabled;
            *lockedPtr = TRUE;
            sram = (OSSramEx*) (sramBase + sizeof(OSSram));
        }
    }

    if (mode == sram->gbs) {
        UnlockSram(FALSE, sizeof(OSSram));
        return;
    }

    sram->gbs = mode;
    UnlockSram(TRUE, sizeof(OSSram));
}
