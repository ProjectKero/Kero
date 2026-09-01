#include <dolphin/types.h>
#include <dolphin/os.h>

typedef struct VITiming {
    u8 equ;
    u8 pad1;
    u16 acv;
    u16 prbOdd;
    u16 prbEven;
    u16 psbOdd;
    u16 psbEven;
} VITiming;

typedef struct VIPositionInfo {
    u8 pad0[0xf6];
    u16 DispSizeY;
    u8 padf8[2];
    u16 AdjustedDispPosY;
    u8 padfc[0x130 - 0xfc];
    BOOL black;
    u8 pad134[0x144 - 0x134];
    VITiming* timing;
} VIPositionInfo;

extern VIPositionInfo HorVer;
extern void setVerticalRegs(u16, u16, u8, u16, u16, u16, u16, u16, BOOL);
extern u32 retraceCount;

/* real SDK name, verbatim (tww/ac-decomp vi.c) - merged from vi_1.c (adjacent
 * 0x800DD574-0x800DD57C block, immediately following this file's own range) */
u32 VIGetRetraceCount(void) {
    return retraceCount;
}

/* 100% byte-match, found via decomp-permuter (see tools/permuter_work/VISetBlack/output-0-1)
 * once the real GC/1.2.5n compiler was used (this file's real mw_version - see
 * kero_permuter_setup memory) - the VIPositionInfo* alias is pure register-allocation
 * shaping, not a real semantic difference. */
void VISetBlack(BOOL black) {
    VITiming* tm;
    VIPositionInfo* p;
    BOOL wasEnabled;
    BOOL enabled;
    p = &HorVer;
    wasEnabled = OSDisableInterrupts();
    HorVer.black = black;
    enabled = wasEnabled;
    tm = p->timing;
    setVerticalRegs(p->AdjustedDispPosY, p->DispSizeY,
                tm->equ, tm->acv, tm->prbOdd, tm->prbEven, tm->psbOdd, tm->psbEven,
                p->black);
    OSRestoreInterrupts(enabled);
}
