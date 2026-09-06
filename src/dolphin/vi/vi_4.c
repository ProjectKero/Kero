#include <dolphin/types.h>
#include <dolphin/os.h>

typedef struct VIRegState {
    u16 regs[60];
    u16 shdwRegs[60];
    u8 pad[0x120 - 0xF0];
    u32 bufAddr;
} VIRegState;

/* partial local view of the real shared HorVer global (0x8026AE68), same
 * pattern as vi_3.c - each file models only the fields it needs */
extern VIRegState HorVer;

extern u32 changeMode;
extern u64 changed;
extern u32 shdwChangeMode;
extern u64 shdwChanged;
extern BOOL flushFlag;
extern u32 NextBufAddr;

static s32 cntlzd(u64 bit) {
    u32 hi;
    u32 lo;
    s32 value;

    hi = bit >> 32;
    lo = bit & 0xFFFFFFFF;
    value = __cntlzw(hi);
    if (value < 32) {
        return value;
    }
    return __cntlzw(lo) + 32;
}

/* pikmin2's real source (projectPiki/pikmin2 src/Dolphin/vi/vi.c) writes this
 * as direct HorVer.field access with no local pointer - tried verbatim here
 * and it measurably REGRESSED Kero's match (87 instrs, 69 mismatches vs
 * better with the pointer form below) - Kero's specific -O4 compile wants a
 * persistent base-address register kept live across the loop, same class of
 * gap as VISetBlack (matching literal C source style doesn't guarantee
 * matching codegen - the permuter is still the right tool for this).
 *
 * INVESTIGATED 2026-09-06: reviewed a full decomp-permuter scaffold
 * (best saved score 2255) for this function - REJECTED THE WHOLE
 * SCAFFOLD, not just the top candidate. Every one of the 12+ lowest-
 * scoring outputs sampled (2255 through 2750) carried a real bug, not
 * just a register tie-break: most collapse `shdwChangeMode |=
 * changeMode; changeMode = 0;` into either `changeMode = (shdwChangeMode
 * = 0);` or reorder `changeMode = 0` to before the `|=`/before
 * OSDisableInterrupts(), both of which discard shdwChangeMode's real
 * accumulated bits instead of OR-ing them in (confirmed wrong via
 * target.o disasm: retail's real 0x28-0x40 block does the OR into
 * shdwChangeMode THEN zeroes changeMode); others read `regIndex`
 * uninitialized before its first real assignment (via a `* 0` no-op
 * multiply meant to be dead but still evaluated, or an uninitialized
 * `VIRegState*`/`u64` local used before being set) - genuine UB, not
 * just cosmetic; one moved `changeMode = 0` inside the while loop so it
 * never executes at all if `changed` starts at 0; one changed the loop
 * condition to key off `shdwChanged` instead of `changed`, which can
 * both loop when it shouldn't and index `regs[]`/`shdwRegs[]` out of
 * bounds via `cntlzd(0)`; one added an early duplicate `NextBufAddr =
 * p->bufAddr` store that retail's real disasm confirms doesn't exist
 * (only one store, right before OSRestoreInterrupts). Do not re-land
 * from this scaffold without re-verifying against target.o disasm
 * line-by-line first - see kero_permuter_playbook memory. */
void VIFlush(void) {
    VIRegState* p = &HorVer;
    BOOL enabled;
    s32 regIndex;

    enabled = OSDisableInterrupts();
    shdwChangeMode |= changeMode;
    changeMode = 0;
    shdwChanged |= changed;

    while (changed != 0) {
        regIndex = cntlzd(changed);
        p->shdwRegs[regIndex] = p->regs[regIndex];
        changed &= ~((u64)1 << (63 - regIndex));
    }

    flushFlag = 1;
    NextBufAddr = p->bufAddr;
    OSRestoreInterrupts(enabled);
}
