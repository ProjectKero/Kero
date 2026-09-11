#include <dolphin/types.h>
#include <dolphin/vi.h>

/* partial local view of the real shared VITiming, same per-file
 * partial-struct pattern as vi_3.c/vi_4.c/vi_9.c - only the fields this
 * file needs. */
typedef struct VITiming {
    u8 equ;      /* _00 */
    u8 pad1;
    u16 acv;     /* _02 */
    u16 prbOdd;  /* _04 */
    u16 prbEven; /* _06 */
    u16 psbOdd;  /* _08 */
    u16 psbEven; /* _0A */
    u8 pad0C[0x18 - 0x0C];
    u16 nhlines; /* _18 */
    u16 hlw;     /* _1A */
} VITiming;

/* partial local view of the real shared HorVer global, same pattern as
 * vi_3.c/vi_4.c/vi_9.c - offset is pikmin2's real VIPositionInfo offset
 * (_24) +0xF0 (Kero embeds regs[60]+shdwRegs[60] inline at the struct's
 * front). */
typedef struct VIPositionInfo {
    u8 pad0[0x114];
    u32 nonInter; /* _114 (pikmin2 _24) */
} VIPositionInfo;

extern VITiming* CurrTiming;
extern VIPositionInfo HorVer;

/* real SDK name/body, verbatim (projectPiki/pikmin2 src/Dolphin/vi/vi.c) -
 * real address/size independently confirmed via disasm (0x800DD7BC/0x21C,
 * immediately after VIGetTvFormat, see vi_6.c/vi_7.c) before this body was
 * ported; vi_7.c's own __VIGetCurrentPosition is this function's one real
 * caller. 99.92% fuzzy (objdiff-cli confirmed, only 3/135 instructions
 * flagged): same addressing-split residual class as VIGetNextField
 * (vi_9.c) - retail's first `HorVer.nonInter` read materializes `HorVer+
 * 0xf0` as its own relocation then a +0x24 load offset, this file's direct
 * access folds the same final address (HorVer+0x114) into one `HorVer@ha/
 * @l` + 0x114 load. Tried hoisting a local `VIPositionInfo* p = &HorVer;`
 * to the top (same technique that fixed VISetNextFrameBuffer's real
 * register-order gap, vi_8.c) and rewriting all 3 `HorVer.nonInter` reads
 * through it - MWCC folds the split back to +0x114 either way here (no
 * intervening call forces the address to survive in a saved register the
 * way VISetNextFrameBuffer's OSDisableInterrupts() call does), so this
 * exact retail split isn't reachable via source restructuring alone. Same
 * final semantic address both sides - not a logic gap. */
void __VIDisplayPositionToXY(u32 hcount, u32 vcount, s16* x, s16* y) {
    u32 halfLine = ((vcount - 1) << 1) + ((hcount - 1) / CurrTiming->hlw);

    if (HorVer.nonInter == VI_INTERLACE) {
        if (halfLine < CurrTiming->nhlines) {
            if (halfLine < CurrTiming->equ * 3 + CurrTiming->prbOdd) {
                *y = -1;
            } else if (halfLine >= CurrTiming->nhlines - CurrTiming->psbOdd) {
                *y = -1;
            } else {
                *y = (s16) ((halfLine - CurrTiming->equ * 3 - CurrTiming->prbOdd) & ~1);
            }
        } else {
            halfLine -= CurrTiming->nhlines;

            if (halfLine < CurrTiming->equ * 3 + CurrTiming->prbEven) {
                *y = -1;
            } else if (halfLine >= CurrTiming->nhlines - CurrTiming->psbEven) {
                *y = -1;
            } else {
                *y = (s16) (((halfLine - CurrTiming->equ * 3 - CurrTiming->prbEven) & ~1) + 1);
            }
        }
    } else if (HorVer.nonInter == VI_NON_INTERLACE) {
        if (halfLine >= CurrTiming->nhlines) {
            halfLine -= CurrTiming->nhlines;
        }

        if (halfLine < CurrTiming->equ * 3 + CurrTiming->prbOdd) {
            *y = -1;
        } else if (halfLine >= CurrTiming->nhlines - CurrTiming->psbOdd) {
            *y = -1;
        } else {
            *y = (s16) ((halfLine - CurrTiming->equ * 3 - CurrTiming->prbOdd) & ~1);
        }
    } else if (HorVer.nonInter == VI_PROGRESSIVE) {
        if (halfLine < CurrTiming->nhlines) {
            if (halfLine < CurrTiming->equ * 3 + CurrTiming->prbOdd) {
                *y = -1;
            } else if (halfLine >= CurrTiming->nhlines - CurrTiming->psbOdd) {
                *y = -1;
            } else {
                *y = (s16) (halfLine - CurrTiming->equ * 3 - CurrTiming->prbOdd);
            }
        } else {
            halfLine -= CurrTiming->nhlines;

            if (halfLine < CurrTiming->equ * 3 + CurrTiming->prbEven) {
                *y = -1;
            } else if (halfLine >= CurrTiming->nhlines - CurrTiming->psbEven) {
                *y = -1;
            } else {
                *y = (s16) ((halfLine - CurrTiming->equ * 3 - CurrTiming->prbEven) & ~1);
            }
        }
    }

    *x = (s16) (hcount - 1);
}
