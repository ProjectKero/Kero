#include <dolphin/types.h>
#include "game/thp/ThpPlayer.h"
#include "game/SelectScreenState.h"
#include "m2c_macros.h"
#include "game/CreateTextWindow.h"
#include "game/fn_800482D4.h"
#include "game/GetLanguage.h"


/* Real .data symbol at 0x80167B98, size 0x80 (32 pointers) - genuinely
 * DEFINED in game/sweep_data/sweep_data_80167448.c (that file's own
 * `void *lbl_80167B98[32] = {...}`, the .data range that address falls
 * in), not here. fn_80043D68 below used to carry its OWN block-scope
 * `static` copy of this exact same array (an m2c-raw-output leftover
 * that never actually matched retail's real address - `static` gave it
 * internal linkage, so it silently occupied unrelated local storage
 * instead of resolving to the genuine symbol) - fixed to `extern`
 * against the one real definition, which is also what
 * game/AdvanceHolePreviewPendingAction.c's own sibling use of this same
 * table now references. */
extern M2C_UNK *lbl_80167B98[32];

/**
 * @note Address: 0x80043D4C
 * @note Size: 0x1C
 * @note Match: 100.00% (fuzzy)
 *
 * Returns g_selectScreenState's own +0x1C field if g_selectScreenState is non-NULL, else
 * NULL. Sole caller is MaybeCheckObjectTrigger (game/ObjectTriggerCheck.c),
 * which uses the result as a target object pointer when g_gameStateIndex is
 * GAME_STATE_COURSE_SELECT (3).
 */
void *MaybeGetGlobalStateField(void) {
    if (g_selectScreenState.courseSelect != NULL) {
        return g_selectScreenState.courseSelect->field0x1C;
    }
    return NULL;
}

/**
 * @note Address: 0x80043D68
 * @note Size: 0x14C
 * @note Match: 99.04% (fuzzy)
 *
 * Auto-integrated by tools/m2c_sweep.py, NOT yet graduated/narrowed -
 * names, types, and locals below are m2c's raw guesses, treat every
 * "fn_"/"lbl_" as an unconfirmed placeholder. Address-contiguous with
 * MaybeGetGlobalStateField above and shares its g_selectScreenState
 * global, moved here from game/sweep/sweep_80043D68.c on that basis.
 *
 * @note Match: 99.04% (fuzzy) - NOT byte-exact (a stale doc claim
 * corrected here): 16/83 insns, a pure r30-vs-r31 register-allocation
 * tiebreak on the `temp_r31` (g_selectScreenState.courseSelect)
 * pointer, likely introduced by the lbl_80167B98 extern/static fix
 * documented above (which necessarily perturbed register pressure in
 * this m2c-raw, ungraduated body). Tried swapping the temp_r30/
 * temp_r31 initializer statement order (16->20, reverted). Confirmed
 * plateau, not chased further this pass.
 */
void fn_80043D68(s32 arg0) {
    void *MaybeAllocViewportState();                    /* extern */

    M2C_UNK MarkSlotType2(void *);                 /* extern */

    M2C_UNK SetAmbientSoundChannel(M2C_UNK, M2C_UNK); /* extern */

    M2C_UNK SetTextWindowBuffer(u32, M2C_UNK);     /* extern */

    M2C_UNK fn_800478EC(s32, M2C_UNK);                  /* extern */


    M2C_UNK fn_800BEC50(void *, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */

    s32 fn_800BEDD8(void *, M2C_UNK **, M2C_UNK, M2C_UNK); /* extern */

    M2C_UNK fn_800BEF70(void *);                        /* extern */

    M2C_UNK **temp_r30;

    u32 temp_r3_2;

    u8 temp_r5;

    void *temp_r31;

    void *temp_r3;



    temp_r31 = g_selectScreenState.courseSelect;

    M2C_FIELD(temp_r31, s32 *, 0x1AC) = 0;

    temp_r30 = &lbl_80167B98[arg0];

    M2C_FIELD(temp_r31, s32 *, 0x1B4) = 0;

    if (((M2C_UNK *) *temp_r30 != NULL) && (temp_r3 = MaybeAllocViewportState(), ((temp_r3 == NULL) == 0))) {

        SetAmbientSoundChannel(0, 0);

        fn_800BEC50(temp_r3, 0, 0, 0x280, 0x1E0);

        if (fn_800BEDD8(temp_r3, temp_r30, 0, 0) != 0) {

            ThpPlayerSetVolume(M2C_FIELD(temp_r3, ThpPlayer **, 0xC), 100, 0);

            MarkSlotType2(temp_r3);

            temp_r3_2 = CreateTextWindow(arg0, GetLanguage(), 0x18B, 0x280, 0x1A4, 0x280);

            M2C_FIELD(temp_r31, u32 *, 0x1B4) = temp_r3_2;

            if (temp_r3_2 != 0U) {

                SetTextWindowBuffer(M2C_FIELD(temp_r31, u32 *, 0x1B4), 1);

            }

            M2C_FIELD(temp_r31, s32 *, 0x1B0) = arg0;

            M2C_FIELD(temp_r31, void **, 0x1AC) = temp_r3;

            temp_r5 = M2C_FIELD(temp_r31, u8 *, 0);

            M2C_FIELD(temp_r31, u8 *, 1) = temp_r5;

            M2C_FIELD(temp_r31, u8 *, 0) = 9U;

            M2C_FIELD(temp_r31, s8 *, 2) = 0;

            fn_800482D4(M2C_FIELD(temp_r31, Actor **, 0x1CC), 0);

            fn_800478EC(M2C_FIELD(temp_r31, s32 *, 0x1EC), 0);

            return;

        }

        fn_800BEF70(temp_r3);

    }

}
