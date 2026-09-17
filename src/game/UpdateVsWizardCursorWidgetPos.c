#include <dolphin/types.h>
#include "m2c_macros.h"

extern const f32 lbl_8029E490;
extern const f32 lbl_8029E4A0;

/**
 * @note Address: 0x80081414
 * @note Size: 0xF8
 * @note Match: 60/62 words (96.77%)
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
 * Instruction-for-instruction identical to retail (62/62). Residual: 2
 * words referencing the u8->f32 conversion's MWCC-synthesized magic
 * double (lbl_8029E458) - not expressible as a source-level literal,
 * same accepted class as game/FloatSplitUtil.c's own comment.
 */
void UpdateVsWizardCursorWidgetPos(void *wizard) {
    s32 state = M2C_FIELD(wizard, u8 *, 0x38);

    switch (state) {
    case 1:
        M2C_FIELD(wizard, f32 *, 0x1BA8) = (f32) (M2C_FIELD(wizard, u8 *, 0x39) * 0x3D + 0x14A);
        M2C_FIELD(wizard, f32 *, 0x1BAC) = lbl_8029E4A0;
        M2C_FIELD(wizard, f32 *, 0x1BB8) = lbl_8029E490;
        M2C_FIELD(wizard, f32 *, 0x1BBC) = lbl_8029E4A0;
        return;
    case 2:
        M2C_FIELD(wizard, f32 *, 0x1BA8) = (f32) ((M2C_FIELD(wizard, u8 *, 0x3A) % 5) * 0x69 + 0x82);
        M2C_FIELD(wizard, f32 *, 0x1BAC) = lbl_8029E4A0;
        M2C_FIELD(wizard, f32 *, 0x1BB8) = (f32) ((M2C_FIELD(wizard, u8 *, 0x3A) / 5) * 0x28 + 0xFA);
        M2C_FIELD(wizard, f32 *, 0x1BBC) = lbl_8029E4A0;
        return;
    }
}
