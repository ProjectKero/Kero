#include <dolphin/types.h>
#include <dolphin/gx/GXInit.h>
#include <dolphin/gx/GXTev.h>

/* GX_SET_REG (GXFifo.h) expands through __rlwimi - a plain extern with this
 * exact name is what makes MWCC recognize it as a builtin (see GXInit.c). */
extern int __rlwimi(int, int, int, int, int);

/**
 * @note Address: 0x800EF49C
 * @note Size: 0x28
 *
 * Real address confirmed via direct disasm (count-1 packed into genMode
 * bits 18-21 via `rlwimi ...,0xa,0x12,0x15`, dirtyState|=4, no XF write)
 * which matches pikmin2's real GXTev.c GXSetNumTevStages byte-for-byte in
 * shape/size. Previously this address only had the generic auto-blob
 * fn_800EF49C name - confirmed and renamed while landing GXInit.c/
 * __GXInitGX. Own file (matching pikmin2's real GXTev.c) since it isn't
 * address-contiguous with GXMisc.c's claimed range - a single compiled
 * object can't span non-adjacent DOL addresses (same class of split as
 * dvd.c/dvd_2.c, see kero_dvd_recovery memory).
 */
void GXSetNumTevStages(u8 count) {
    GX_SET_REG(__GXData->genMode, count - 1, 18, 21);
    __GXData->dirtyState |= 4;
}
