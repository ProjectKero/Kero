#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>
#include <dolphin/gx/GXFifo.h>

extern void __GXSetSUTexRegs(void);
extern void Nop_800EED08(void);
extern void __GXSetGenMode(void);
extern void __GXSetVCD(void);
extern void __GXSetVAT(void);
extern void __GXCalculateVLim(void);

/* __GXUpdateBPMask (pikmin2) is a real no-op in this retail build - already
 * landed under its auto-assigned name (Nop_800EED08, confirmed via disasm:
 * its call slot here is a literal blr-only stub), not a naming coincidence. */
void __GXSetDirtyState(void) {
    u32 dirtyFlags = __GXData->dirtyState;

    if (dirtyFlags & 1) {
        __GXSetSUTexRegs();
    }
    if (dirtyFlags & 2) {
        Nop_800EED08();
    }
    if (dirtyFlags & 4) {
        __GXSetGenMode();
    }
    if (dirtyFlags & 8) {
        __GXSetVCD();
    }
    if (dirtyFlags & 0x10) {
        __GXSetVAT();
    }
    if (dirtyFlags & 0x18) {
        __GXCalculateVLim();
    }

    __GXData->dirtyState = 0;
}
