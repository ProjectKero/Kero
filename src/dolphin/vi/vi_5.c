#include <dolphin/types.h>
#include <dolphin/os.h>

typedef struct VIRegState {
    u16 regs[60];
} VIRegState;

/* partial local view of the real shared HorVer global (0x8026AE68), same
 * pattern as vi_4.c - each file models only the fields it needs */
extern VIRegState HorVer;

#define VI_VERT_TIMING (0)
#define VI_VERT_TIMING_ODD (6)
#define VI_VERT_TIMING_ODD_U (7)
#define VI_VERT_TIMING_EVEN (8)
#define VI_VERT_TIMING_EVEN_U (9)
#define VI_CLOCK_SEL (54)

/* real SDK macro, verbatim (pikmin2 vi.c) - matches the (u64)1 << (63-i)
 * pattern already used directly in vi_4.c's VIFlush */
#define VI_BITMASK(index) (1ull << (63 - (index)))

extern u64 changed;

/* real SDK name/body, verbatim (projectPiki/pikmin2 src/Dolphin/vi/vi.c) - no
 * confirmed live caller in Kero's source yet (real callers are two much
 * larger still-unclaimed VI functions), landed on the strength of its own
 * confirmed address/size alone. Writes the shadow `regs[]` (HorVer.regs, not
 * the live __VIRegs MMIO) - confirmed via disasm (HorVer-relative offset
 * 0x6c, matching regs[VI_CLOCK_SEL]'s byte offset). */
static void setVerticalRegs(u16 dispPosY, u16 dispSizeY, u8 equ, u16 acv, u16 prbOdd, u16 prbEven, u16 psbOdd, u16 psbEven, BOOL black) {
    u16 actualPrbOdd, actualPrbEven, actualPsbOdd, actualPsbEven, actualAcv, c, d;

    if (HorVer.regs[VI_CLOCK_SEL] & 1) {
        c = 1;
        d = 2;
    } else {
        c = 2;
        d = 1;
    }

    if (dispPosY % 2 == 0) {
        actualPrbOdd = (u16) (prbOdd + d * dispPosY);
        actualPsbOdd = (u16) (psbOdd + d * ((c * acv - dispSizeY) - dispPosY));
        actualPrbEven = (u16) (prbEven + d * dispPosY);
        actualPsbEven = (u16) (psbEven + d * ((c * acv - dispSizeY) - dispPosY));
    } else {
        actualPrbOdd = (u16) (prbEven + d * dispPosY);
        actualPsbOdd = (u16) (psbEven + d * ((c * acv - dispSizeY) - dispPosY));
        actualPrbEven = (u16) (prbOdd + d * dispPosY);
        actualPsbEven = (u16) (psbOdd + d * ((c * acv - dispSizeY) - dispPosY));
    }

    actualAcv = (u16) (dispSizeY / c);

    if (black) {
        actualPrbOdd += 2 * actualAcv - 2;
        actualPsbOdd += 2;
        actualPrbEven += 2 * actualAcv - 2;
        actualPsbEven += 2;
        actualAcv = 0;
    }

    HorVer.regs[VI_VERT_TIMING] = (u16) (equ | actualAcv << 4);
    changed |= VI_BITMASK(VI_VERT_TIMING);

    HorVer.regs[VI_VERT_TIMING_ODD_U] = (u16) actualPrbOdd << 0;
    changed |= VI_BITMASK(VI_VERT_TIMING_ODD_U);

    HorVer.regs[VI_VERT_TIMING_ODD] = (u16) actualPsbOdd << 0;
    changed |= VI_BITMASK(VI_VERT_TIMING_ODD);

    HorVer.regs[VI_VERT_TIMING_EVEN_U] = (u16) actualPrbEven << 0;
    changed |= VI_BITMASK(VI_VERT_TIMING_EVEN_U);

    HorVer.regs[VI_VERT_TIMING_EVEN] = (u16) actualPsbEven << 0;
    changed |= VI_BITMASK(VI_VERT_TIMING_EVEN);
}
