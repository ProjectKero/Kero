/* Landed 2026-09 (13-entry callback-table investigation follow-up):
 * NOT byte-exact - a real residual gap remains, documented below rather
 * than chased further this pass. This is the generic event/state
 * CALLBACK REGISTRATION function referenced from game/sweep/
 * sweep_800603A8.c's own top comment (fn_800603A8/fn_800603DC are two
 * of its callback targets, `bl`-called from inside its own body once
 * registered). Real signature confirmed by disasm, not m2c's raw guess
 * (which typed the 3rd argument as a plain `s32`): `arg0` is an object
 * pointer, `arg1` a small state/slot id (seen as 1 or 2 at every real
 * call site), `arg2` the callback function pointer itself (stored
 * verbatim into the target record's own +0x24 slot, later invoked
 * through it with no arguments - see the `temp_r12` indirect call at
 * the end of this function for the SAME record's own +0x14 slot, a
 * different, permanently-installed callback (`fn_8003268C`, stored into
 * a THIRD record via +0x20's own +0x78) fires unconditionally whenever
 * this function's target record's own "armed" flag (bit 0x2000 of +6)
 * is set - i.e. `arg0`'s real `+0x74` field is a nested per-object
 * "timer/animation" record (further offset by +0x10 for its own
 * sub-block) shared with at least 2 OTHER already-identified small
 * helpers (AdvanceMotionProgress, a getter/interpolator taking the record and a
 * float; the 3 float globals read here - lbl_8029D070, kZeroDuration
 * (0x8029D074, a shared 0.0f also used by game/ResetActorSubStateAt0x10.c,
 * game/SetRenderSlotFlags2.c and game/sweep/sweep_80032C34.c), and
 * lbl_8029D078 - are very likely that same interpolator's own
 * duration/curve constants).
 * `arg1` selects between two setup modes (1 = snap to
 * `AdvanceMotionProgress(record, lbl_8029D078)`, 2 = its complement against
 * `lbl_8029D070`) before immediately re-checking the SAME "armed" bit to
 * decide whether to fire the record's own completion callback right
 * away.
 *
 * KNOWN RESIDUAL (raw_bytes_match confirms real, not a false-positive):
 * retail keeps the `arg0->0x74` record pointer in r30 and its own
 * `+0x10` sub-block pointer in r31 (computed via a scratch r6 first,
 * then moved into r31 with a redundant `mr`); this compile picks the
 * opposite register pair (r31/r30) and skips the redundant scratch-then-
 * move step, 8 bytes shorter overall - a register-number tie-break
 * immune to the declaration-order-swap trick that fixed several similar
 * ties elsewhere in this same investigation (tried here too, no
 * material effect). The 2-case switch on `arg1` also tests case 2
 * before case 1 here despite case 1 appearing first in source, the
 * opposite of retail's own test order - not chased further. 62 of 74
 * words differ, essentially all downstream of the one register-role
 * swap; a permuter run targeting the ~6-instruction record-pointer setup
 * is the natural next step, not attempted this pass. */
#include <dolphin/types.h>
#include "m2c_macros.h"
#include "game/SharedConstants.h"
#include "game/fn_8003268C.h"
#include "game/fn_80032930.h"

f32 AdvanceMotionProgress(void *, f32);
extern const f32 lbl_8029D070;
extern const f32 lbl_8029D078;

s32 fn_80032930(void *arg0, u8 arg1, s32 (*arg2)(void *)) {
    void *temp_r6;
    void *temp_r30;
    void *temp_r3;
    u8 temp_r0;
    s32 (*temp_r12)(void *);

    temp_r30 = M2C_FIELD(arg0, void **, 0x74);
    M2C_FIELD(arg0, s32 *, 0x10) = M2C_FIELD(arg0, s32 *, 0x10) & ~0x20000000;
    temp_r6 = (u8 *) temp_r30 + 0x10;
    M2C_FIELD(temp_r30, u16 *, 6) = M2C_FIELD(temp_r30, u16 *, 6) & ~0x2000;
    M2C_FIELD(temp_r30, u8 *, 0x12) = arg1;
    M2C_FIELD(M2C_FIELD(temp_r30, void **, 0x20), s32 (**)(void *), 0x78) = fn_8003268C;
    M2C_FIELD(temp_r30, s32 (**)(void *), 0x24) = arg2;
    temp_r0 = M2C_FIELD(temp_r30, u8 *, 0x12);
    switch (temp_r0) {
    case 1:
        M2C_FIELD(temp_r6, f32 *, 8) = AdvanceMotionProgress(temp_r30, lbl_8029D078);
        M2C_FIELD(temp_r6, f32 *, 0xC) = M2C_FIELD(temp_r6, f32 *, 8);
        break;
    case 2:
        M2C_FIELD(temp_r6, f32 *, 8) = AdvanceMotionProgress(temp_r30, lbl_8029D078);
        M2C_FIELD(temp_r6, f32 *, 0xC) = lbl_8029D070 - M2C_FIELD(temp_r6, f32 *, 8);
        break;
    }
    if (M2C_FIELD(temp_r30, u16 *, 6) & 0x2000) {
        M2C_FIELD(temp_r30, f32 *, 8) = kZeroDuration;
        M2C_FIELD(arg0, s32 *, 0x10) = M2C_FIELD(arg0, s32 *, 0x10) | 0x20000000;
        if (M2C_FIELD(temp_r6, u8 *, 2) == 2) {
            temp_r3 = M2C_FIELD(temp_r6, void **, 0x10);
            M2C_FIELD(temp_r3, s32 *, 0x10) = M2C_FIELD(temp_r3, s32 *, 0x10) | 0x40;
        }
        M2C_FIELD(temp_r6, u8 *, 2) = 0U;
        temp_r12 = M2C_FIELD(temp_r6, s32 (**)(void *), 0x14);
        if (temp_r12 != NULL) {
            temp_r12(temp_r6);
        }
    }
    return 1;
}
