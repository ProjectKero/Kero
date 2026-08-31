#include <dolphin/types.h>
#include <dolphin/os.h>

#define __VIRegs ((vu16*) 0xCC002000)

#define VI_VERT_COUNT (22)
#define VI_HORIZ_COUNT (23)

/* real name/address confirmed (0x800DD7BC, 0x21C - immediately after
 * VIGetTvFormat, see vi_6.c) via this file's own disasm, not yet
 * independently implemented */
extern void __VIDisplayPositionToXY(u32 hcount, u32 vcount, s16* x, s16* y);

/* real SDK name/body, verbatim (projectPiki/pikmin2 src/Dolphin/vi/vi.c) -
 * GetCurrentDisplayPosition is confirmed inlined here (not a real call) via
 * disasm: this function reads __VIRegs[VI_VERT_COUNT]/[VI_HORIZ_COUNT]
 * directly with the same stable-read retry loop as pikmin2's real
 * GetCurrentDisplayPosition body, rather than calling it. */
void __VIGetCurrentPosition(s16* x, s16* y) {
    u32 hcount, vcount0, vcount;

    vcount = __VIRegs[VI_VERT_COUNT] & 0x7FF;
    do {
        vcount0 = vcount;
        hcount = __VIRegs[VI_HORIZ_COUNT] & 0x7FF;
        vcount = __VIRegs[VI_VERT_COUNT] & 0x7FF;
    } while (vcount0 != vcount);

    __VIDisplayPositionToXY(hcount, vcount, x, y);
}
