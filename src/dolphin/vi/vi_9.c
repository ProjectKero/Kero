#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/hw_regs.h>
#include "dolphin/vi/getCurrentFieldEvenOdd.h"

/* partial local view of the real shared VITiming (CurrTiming points at one
 * of vi.c's own timing[] entries) - same per-file partial-struct pattern as
 * vi_3.c/vi_4.c, only the fields this file needs. */
typedef struct VITiming {
    u8 pad0[0x18];
    u16 nhlines; /* _18 */
    u16 hlw;     /* _1A */
} VITiming;

/* partial local view of the real shared HorVer global, same pattern as
 * vi_3.c/vi_4.c - offset is pikmin2's real VIPositionInfo offset (_0A) +0xF0
 * (Kero embeds regs[60]+shdwRegs[60] inline at the struct's front). */
typedef struct VIPositionInfo {
    u8 pad0[0xFA];
    u16 adjDispPosY; /* _FA (pikmin2 _0A) */
} VIPositionInfo;

extern VITiming* CurrTiming;
extern VIPositionInfo HorVer;

/* real SDK name/body, verbatim (projectPiki/pikmin2 src/Dolphin/vi/vi.c) -
 * a real, STANDALONE function here (unlike __VIGetCurrentPosition's own
 * call site, see vi_7.c's own comment: that site inlines this same body
 * instead of calling it). Real name/size confirmed by the exact 0x3C-byte
 * gap this fills between VIGetRetraceCount (vi_3.c, ends 0x800DD57C) and
 * getCurrentFieldEvenOdd below (starts 0x800DD5B8) - matches pikmin2's own
 * GetCurrentDisplayPosition size (0x3C) exactly, and is a real (not
 * inlined) call from getCurrentHalfLine below, confirmed by that address
 * math working out with no slack left over. */
static void GetCurrentDisplayPosition(u32* hct, u32* vct) {
    u32 hcount, vcount0, vcount;

    vcount = __VIRegs[VI_VERT_COUNT] & 0x7FF;
    do {
        vcount0 = vcount;
        hcount = __VIRegs[VI_HORIZ_COUNT] & 0x7FF;
        vcount = __VIRegs[VI_VERT_COUNT] & 0x7FF;
    } while (vcount0 != vcount);

    *hct = hcount;
    *vct = vcount;
}

/* real SDK name/body, verbatim (projectPiki/pikmin2 vi.c) - has no standalone
 * address in pikmin2's own build either (its doc comment there also reads
 * "Address: N/A"), so this project's -O4 build inlining it into both real
 * callers below (getCurrentFieldEvenOdd/VIGetCurrentLine) matches pikmin2's
 * own compiler behavior, not a Kero-specific quirk. */
static u32 getCurrentHalfLine(void) {
    u32 hcount, vcount;
    GetCurrentDisplayPosition(&hcount, &vcount);
    return ((vcount - 1) << 1) + ((hcount - 1) / CurrTiming->hlw);
}

/* real SDK name/body, verbatim (projectPiki/pikmin2 vi.c) */
BOOL getCurrentFieldEvenOdd(void) {
    return (getCurrentHalfLine() < CurrTiming->nhlines) ? 1 : 0;
}

/* real SDK name/body, verbatim (projectPiki/pikmin2 vi.c). Only remaining
 * gap (objdiff-cli confirmed, see this project's own verification
 * standard): retail's real compiled HorVer.adjDispPosY access splits its
 * address as a materialized `HorVer+0xf0` intermediate (lis/addi) then a
 * +0xa D-form load offset, exactly the same final address (HorVer+0xfa)
 * this file's own direct `HorVer.adjDispPosY` produces as a single
 * `HorVer@ha/@l` + 0xfa load - tried both an inline
 * `((VIPositionInfo*)((u8*)&HorVer+0xF0))->adjDispPosY` cast (pikmin2's own
 * no-prefix field offset, mirroring vi_5.c's setFbbRegs call convention)
 * and the same cast stored in an explicit local pointer variable (both
 * right after OSRestoreInterrupts, matching source order) - MWCC
 * constant-folds the +0xF0/+0xA split back into one +0xfa offset either
 * way, so this exact retail split isn't reachable via source
 * restructuring alone. Only 3 real diffs (2 DIFF_ARG_MISMATCH relocation
 * addends + the resulting load immediate byte), same final semantic
 * address on both sides - a genuine addressing-split residual, not a
 * logic gap. */
u32 VIGetNextField(void) {
    u32 nextField;
    BOOL interrupt;

    interrupt = OSDisableInterrupts();
    nextField = getCurrentFieldEvenOdd() ^ 1;
    OSRestoreInterrupts(interrupt);
    return nextField ^ (HorVer.adjDispPosY & 1);
}

/* real SDK name/body, verbatim (projectPiki/pikmin2 vi.c) */
u32 VIGetCurrentLine(void) {
    u32 line;
    VITiming* tm;
    BOOL interrupt;

    tm = CurrTiming;
    interrupt = OSDisableInterrupts();
    line = getCurrentHalfLine();
    OSRestoreInterrupts(interrupt);

    if (line >= tm->nhlines) {
        line -= tm->nhlines;
    }

    return (line >> 1);
}
