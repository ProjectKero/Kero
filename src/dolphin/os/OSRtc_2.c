#include <dolphin/types.h>
#include <dolphin/os.h>

extern SramControlBlock Scb;

/* Same real logic as __OSLockSramEx()+gbs-read+__OSUnlockSramEx(FALSE), but
 * with __OSLockSramEx's body inlined and UnlockSram called directly with a
 * literal offset - confirmed via disasm this is what -O4 actually produced
 * for these two callers specifically (not a difference in source, just a
 * per-call-site inlining decision within OSRtc.c's real single translation
 * unit; can't be reproduced by simply calling __OSLockSramEx() here since
 * cross-TU inlining isn't possible). Isolated single-file pair since
 * they're not address-contiguous with the rest of OSRtc.c's already-landed
 * range - see kero_linker_hang_bug memory (this exact file has twice
 * triggered a GC/2.6 linker hang; only safe to land while GC/2.7 is
 * temporarily standing in for the final link, see config.linker_version). */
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

/* UPDATED 2026-09-06 (decomp-permuter): hoisted `Scb.sram` and
 * `mode & 0x7C00` into locals ahead of the mode-clearing guard - safe,
 * since Scb.sram is never written before its second use below - and
 * routed the `mode & 0xC0` widen through WidenU32(). fuzzy_match
 * 55.33% -> 95.33%.
 *
 * CLOSED 2026-09-10: TRUE 100%. The remaining register-scheduling gap
 * was a real pointer-materialization idiom, not a tie-break: retail
 * takes `&Scb` once into a resident register (`scb` below) rather than
 * re-deriving it after the `OSDisableInterrupts()` call boundary, and
 * separately takes `&scb->locked` once (`lockedPtr` below) for both its
 * read (the lock check) and its later write (`*lockedPtr = TRUE`)
 * instead of two independent field accesses. */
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
