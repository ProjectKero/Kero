#include <dolphin/types.h>
#include <dolphin/os.h>

extern u8 lbl_8026B000[0x220];

/**
 * @note Address: 0x800E373C
 * @note Size: 0xB8
 *
 * The real "acquire" function for the lock-guarded 2-slot resource pool
 * shared with game/GetArrayField0xB8.c's MaybeGetArrayField0xB8 and
 * game/sweep/sweep_800E500C.c/sweep_800E5410.c (all 3 read different
 * fields of the SAME lbl_8026B000 element this function locks). Confirmed
 * via disasm: computes the same base+index*0x110 address as those
 * getters, validates `index` (must be 0/1) and the slot's own +0x10C
 * "enabled" flag (else returns -0x80), then - inside a real critical
 * section (OSDisableInterrupts/OSRestoreInterrupts) - checks +0 (0 means
 * "not ready", returns -3) and +4 (-1 means "already locked", returns
 * -1), or else claims the slot (+4 = -1, +0xD0 = 0) and writes the
 * acquired element's own address out through `slotOut` before returning
 * 0. 14 real bl callers exist (0x800E38xx-0x800E91xx per
 * game/sweep/sweep_800E5410.c's own count), all still undecompiled - the
 * pooled resource's real-world meaning (2 players? 2 DVD/worker-thread
 * queues?) still isn't confirmed.
 *
 * 74.5% match (38/51 real instructions, all logic/branches/relocations
 * correct) - residual gap is confined to prologue register-save
 * scheduling (retail interleaves `mflr r0`/`stw r0,4(r1)` with the
 * `mulli` BEFORE `stwu`, ours emits `stwu` first then stores LR at
 * 0x24(r1) after) plus 2 small knock-on register-preference picks in the
 * epilogue (an `addi rD,rS,0` vs `mr rD,rS` move-encoding choice, and
 * which scratch register briefly holds the literal -1 before it's
 * stored) - every branch target, comparison, and field offset is
 * byte-identical to retail; not chased further this pass.
 */
s32 fn_800E373C(s32 index, void **slotOut) {
    s32 ret;
    u8 *p;
    BOOL intrMask;

    p = lbl_8026B000 + index * 0x110;
    if ((index < 0) || (index >= 2) || (*(u32 *) (p + 0x10C) == 0)) {
        return -0x80;
    }
    intrMask = OSDisableInterrupts();
    if (*(s32 *) (p + 0) == 0) {
        ret = -3;
    } else if (*(s32 *) (p + 4) == -1) {
        ret = -1;
    } else {
        *(s32 *) (p + 4) = -1;
        ret = 0;
        *(s32 *) (p + 0xD0) = 0;
        *slotOut = p;
    }
    OSRestoreInterrupts(intrMask);
    return ret;
}
