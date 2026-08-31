#include <dolphin/types.h>
#include <dolphin/os.h>

extern SramControlBlock Scb;
extern BOOL UnlockSram(BOOL commit, u32 offset);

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

void OSSetGbsMode(u16 mode) {
    BOOL enabled;
    OSSramEx* sram;

    if ((u32) (mode & 0x7C00) == 0x5000 || (u32) (mode & 0xC0) == 0xC0) {
        mode = 0;
    }

    enabled = OSDisableInterrupts();
    if (Scb.locked != FALSE) {
        OSRestoreInterrupts(enabled);
        sram = NULL;
    } else {
        Scb.enabled = enabled;
        Scb.locked = TRUE;
        sram = (OSSramEx*) (Scb.sram + sizeof(OSSram));
    }

    if (mode == sram->gbs) {
        UnlockSram(FALSE, sizeof(OSSram));
        return;
    }

    sram->gbs = mode;
    UnlockSram(TRUE, sizeof(OSSram));
}
