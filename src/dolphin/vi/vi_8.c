#include <dolphin/types.h>
#include <dolphin/os.h>
#include <dolphin/vi.h>

/* partial local view of the real shared HorVer global (0x8026AE68), same
 * pattern as vi_3.c/vi_4.c - only the fields this file needs. Offsets are
 * pikmin2's real VIPositionInfo offsets +0xF0 (Kero embeds regs[60]+
 * shdwRegs[60] inline at the struct's front - see vi.c's own struct). */
typedef struct VIPositionInfo {
    u8 pad0[0x120];
    u32 bufAddr; /* _120 (pikmin2 _30) */
    u32 tfbb;    /* _124 (pikmin2 _34) */
    u32 bfbb;    /* _128 (pikmin2 _38) */
    u8 pad12C[0x13C - 0x12C];
    u32 rtfbb; /* _13C (pikmin2 _4C) */
    u32 rbfbb; /* _140 (pikmin2 _50) */
} VIPositionInfo;

extern VIPositionInfo HorVer;
extern u32 FBSet; /* real SDK name, verbatim (pikmin2 vi.c: `static u32 FBSet;`) */

/* real SDK name/signature, verbatim (pikmin2 vi.c); defined in vi_5.c, this
 * file's own second real cross-TU caller besides VIConfigure. */
extern void setFbbRegs(u8* hv, u32* tfbb, u32* bfbb, u32* rtfbb, u32* rbfbb);

/* real SDK name/body, verbatim (projectPiki/pikmin2 src/Dolphin/vi/vi.c) -
 * same setFbbRegs call convention already confirmed by vi_5.c's own
 * VIConfigure (pikmin2-relative `(u8*)&HorVer + 0xF0` first argument, not
 * this file's Kero-absolute VIPositionInfo). TRUE 100% (raw_bytes_match
 * confirmed): retail computes `&HorVer` into a saved register (r31) BEFORE
 * OSDisableInterrupts(), keeping `fb` itself in a second saved register
 * (r30) across that call - declaring the local `p = &HorVer` pointer
 * before OSDisableInterrupts() (not after, and not as a bare
 * `HorVer.bufAddr = fb` field access, both of which recompute the address
 * later using a scratch reg) reproduces this exact register-allocation
 * order with zero other source changes. */
void VISetNextFrameBuffer(void* fb) {
    VIPositionInfo* p = &HorVer;
    BOOL enabled = OSDisableInterrupts();
    p->bufAddr = (u32) fb;
    FBSet = 1;
    setFbbRegs((u8*) p + 0xF0, &p->tfbb, &p->bfbb, &p->rtfbb, &p->rbfbb);
    OSRestoreInterrupts(enabled);
}
