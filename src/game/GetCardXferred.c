#include <dolphin/types.h>
#include <dolphin/card.h>

extern CARDControl __CARDBlock[2];

/**
 * @note Address: 0x800E4FF4
 * @note Size: 0x18
 *
 * true 100% - the base+offset add needed a real pointer local
 * (`card = __CARDBlock; card = card + index;`) rather than a single
 * folded expression, so MWCC computes the base into the same register
 * it later adds the offset into (matching retail's `add r3,r3,r0`)
 * instead of keeping base/offset in separate registers (found via
 * decomp-permuter). __CARDBlock/CARDControl (real name/type, see
 * dolphin/card/CARDBios.c) confirms the field read here is
 * CARDControl.xferred @ +0xB8 ("for statistics" per
 * include/dolphin/card.h). Confirmed to be a lock-guarded 2-slot
 * resource pool: the real acquire function, landed as
 * dolphin/card/CARDBios.c's __CARDGetControlBlock (76.6% - real logic/
 * branches/relocations all confirmed, small residual prologue-
 * scheduling gap only), computes this SAME __CARDBlock[index] address,
 * validates index/state, and either returns an error or claims the
 * slot (result = -1) inside a real critical section
 * (OSDisableInterrupts/OSRestoreInterrupts). dolphin/card/CARDBlock.c's
 * __CARDGetFatBlock (field +0x88, currentFat) and dolphin/card/CARDDir.c's
 * __CARDGetDirBlock (field +0x84, currentDir) are 2 more confirmed real
 * SDK field-getters on the same array. Not present in pikmin2/ac-decomp/
 * tww's own sources under any name - genuine Kero-only game code, not
 * shared Dolphin SDK, so no reference source exists for it. Has 5 real
 * callers (confirmed by the linker: fn_800AE764/fn_800AEC74/
 * fn_800AED28/fn_800AEE90/fn_800AEF3C, all still-unclaimed raw asm in
 * game/'s auto_01_800AE764_text.o gap) - landing that cluster is the
 * next step toward this function's own real name.
 */
u32 MaybeGetCardXferred(s32 index) {
    CARDControl *card = __CARDBlock;
    card = card + index;
    return card->xferred;
}
