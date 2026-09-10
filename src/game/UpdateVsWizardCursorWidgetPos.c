#include <dolphin/types.h>
#include "m2c_macros.h"

/**
 * @note Address: 0x80081414
 * @note Size: 0xF8
 *
 * Refreshes the GET READY screen's current cursor-highlight widget
 * position within a VS setup wizard record (see
 * game/MaybeUpdateVsSetupWizard.c's own struct-layout notes - `wizard`
 * is the same shared per-wizard record, field +0x38 the sub-state byte).
 * Only sub-states 1 and 2 (the 2 GET READY list layouts) compute a new
 * highlight rect at +0x1BA8/+0x1BAC/+0x1BB8/+0x1BBC (x/w/y/h); any other
 * state value is a no-op. State 2's row/column split (`% 5`, `/ 5`) is a
 * real compiler-generated signed-divide-by-5 idiom, not hand-written
 * shift/mask.
 *
 * Instruction-for-instruction identical to retail (62/62, confirmed via
 * rawdiff --full) except 5 relocation targets: this TU's own private
 * float-literal constant pool (0.4f/170.0f/the u8->f32 conversion magic
 * double) gets fresh per-object addresses (@9/@10/@12) pre-link, while
 * retail's extracted-from-DOL object already shows the final
 * whole-binary-deduped addresses (lbl_8029E458/lbl_8029E490/lbl_8029E4A0).
 * Same accepted residual class as game/FloatSplitUtil.c's own comment;
 * that file's writeup also covers why explicitly extern-declaring the
 * retail addresses here regresses the match instead of fixing it (forces
 * conservative reload-per-use instead of retail's real register reuse
 * across the 4 stores in each case).
 */
void UpdateVsWizardCursorWidgetPos(void *wizard) {
    s32 state = M2C_FIELD(wizard, u8 *, 0x38);

    switch (state) {
    case 1:
        M2C_FIELD(wizard, f32 *, 0x1BA8) = (f32) (M2C_FIELD(wizard, u8 *, 0x39) * 0x3D + 0x14A);
        M2C_FIELD(wizard, f32 *, 0x1BAC) = 0.4f;
        M2C_FIELD(wizard, f32 *, 0x1BB8) = 170.0f;
        M2C_FIELD(wizard, f32 *, 0x1BBC) = 0.4f;
        return;
    case 2:
        M2C_FIELD(wizard, f32 *, 0x1BA8) = (f32) ((M2C_FIELD(wizard, u8 *, 0x3A) % 5) * 0x69 + 0x82);
        M2C_FIELD(wizard, f32 *, 0x1BAC) = 0.4f;
        M2C_FIELD(wizard, f32 *, 0x1BB8) = (f32) ((M2C_FIELD(wizard, u8 *, 0x3A) / 5) * 0x28 + 0xFA);
        M2C_FIELD(wizard, f32 *, 0x1BBC) = 0.4f;
        return;
    }
}
