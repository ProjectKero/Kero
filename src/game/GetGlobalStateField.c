#include <dolphin/types.h>
#include "m2c_macros.h"

extern void *lbl_8029C0A8;

/**
 * @note Address: 0x80043D4C
 * @note Size: 0x1C
 *
 * Confirmed via ground-truth disasm (matches m2c's translation exactly).
 * Returns lbl_8029C0A8's own +0x1C field if lbl_8029C0A8 is non-NULL,
 * else NULL. Sole caller is MaybeCheckObjectTrigger
 * (game/ObjectTriggerCheck.c), which uses the result as a target
 * object pointer when g_gameStateIndex is GAME_STATE_COURSE_SELECT (3).
 * Real struct/field names unconfirmed.
 */
void *MaybeGetGlobalStateField(void) {
    if (lbl_8029C0A8 != NULL) {
        return *(void **) ((u8 *) lbl_8029C0A8 + 0x1C);
    }
    return NULL;
}

/* Auto-integrated by tools/m2c_sweep.py: byte-exact match confirmed by
 * objdiff against the retail DOL, but NOT yet graduated/narrowed - names,
 * types, and locals below are m2c's raw guesses, treat every "fn_"/"lbl_"
 * as an unconfirmed placeholder. Address-contiguous with
 * MaybeGetGlobalStateField above and shares its lbl_8029C0A8 global,
 * moved here from game/sweep/sweep_80043D68.c on that basis. */
void fn_80043D68(s32 arg0) {
    void *MaybeAllocViewportState();                    /* extern */

    u32 MaybeCreateTextWindow(s32, s32, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */

    s32 MaybeGetLanguage();                             /* extern */

    M2C_UNK MaybeMarkSlotType2(void *);                 /* extern */

    M2C_UNK MaybeSetAmbientSoundChannel(M2C_UNK, M2C_UNK); /* extern */

    M2C_UNK MaybeSetTextWindowBuffer(u32, M2C_UNK);     /* extern */

    M2C_UNK fn_800478EC(s32, M2C_UNK);                  /* extern */

    M2C_UNK fn_800482D4(s32, M2C_UNK, u8);              /* extern */

    M2C_UNK fn_8007ACD8(s32, M2C_UNK, M2C_UNK);         /* extern */

    M2C_UNK fn_800BEC50(void *, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */

    s32 fn_800BEDD8(void *, M2C_UNK **, M2C_UNK, M2C_UNK); /* extern */

    M2C_UNK fn_800BEF70(void *);                        /* extern */

    extern M2C_UNK lbl_80144248;

    extern M2C_UNK lbl_80144258;

    extern M2C_UNK lbl_80144268;

    extern M2C_UNK lbl_80144278;

    extern M2C_UNK lbl_80144288;

    extern M2C_UNK lbl_80144298;

    extern M2C_UNK lbl_801442A8;

    extern M2C_UNK lbl_801442B8;

    extern M2C_UNK lbl_801442C8;

    extern M2C_UNK lbl_801442D8;

    extern M2C_UNK lbl_801442E8;

    extern M2C_UNK lbl_801442F8;

    extern M2C_UNK lbl_80144308;

    extern M2C_UNK lbl_80144318;

    extern M2C_UNK lbl_80144328;

    extern M2C_UNK lbl_80144338;

    extern M2C_UNK lbl_80144348;

    extern M2C_UNK lbl_80144358;

    extern M2C_UNK lbl_80144368;

    extern M2C_UNK lbl_80144378;

    extern M2C_UNK lbl_80144388;

    extern M2C_UNK lbl_80144398;

    extern M2C_UNK lbl_801443A8;

    extern M2C_UNK lbl_801443B8;

    extern M2C_UNK lbl_801443C8;

    extern M2C_UNK lbl_801443D8;

    extern M2C_UNK lbl_801443E8;

    extern M2C_UNK lbl_801443F8;

    extern M2C_UNK lbl_80144408;

    extern M2C_UNK lbl_80144418;

    extern M2C_UNK lbl_80144428;

    extern M2C_UNK lbl_8014443C;

    static M2C_UNK *lbl_80167B98[0x20] = {

        &lbl_80144248,

        &lbl_80144258,

        &lbl_80144268,

        &lbl_80144278,

        &lbl_80144288,

        &lbl_80144298,

        &lbl_801442A8,

        &lbl_801442B8,

        &lbl_801442C8,

        &lbl_801442D8,

        &lbl_801442E8,

        &lbl_801442F8,

        &lbl_80144308,

        &lbl_80144318,

        &lbl_80144328,

        &lbl_80144338,

        &lbl_80144348,

        &lbl_80144358,

        &lbl_80144368,

        &lbl_80144378,

        &lbl_80144388,

        &lbl_80144398,

        &lbl_801443A8,

        &lbl_801443B8,

        &lbl_801443C8,

        &lbl_801443D8,

        &lbl_801443E8,

        &lbl_801443F8,

        &lbl_80144408,

        &lbl_80144418,

        &lbl_80144428,

        &lbl_8014443C,

    };

    M2C_UNK **temp_r30;

    u32 temp_r3_2;

    u8 temp_r5;

    void *temp_r31;

    void *temp_r3;



    temp_r31 = lbl_8029C0A8;

    M2C_FIELD(temp_r31, s32 *, 0x1AC) = 0;

    temp_r30 = &lbl_80167B98[arg0];

    M2C_FIELD(temp_r31, s32 *, 0x1B4) = 0;

    if (((M2C_UNK *) *temp_r30 != NULL) && (temp_r3 = MaybeAllocViewportState(), ((temp_r3 == NULL) == 0))) {

        MaybeSetAmbientSoundChannel(0, 0);

        fn_800BEC50(temp_r3, 0, 0, 0x280, 0x1E0);

        if (fn_800BEDD8(temp_r3, temp_r30, 0, 0) != 0) {

            fn_8007ACD8(M2C_FIELD(temp_r3, s32 *, 0xC), 0x64, 0);

            MaybeMarkSlotType2(temp_r3);

            temp_r3_2 = MaybeCreateTextWindow(arg0, MaybeGetLanguage(), 0x18B, 0x280, 0x1A4, 0x280);

            M2C_FIELD(temp_r31, u32 *, 0x1B4) = temp_r3_2;

            if (temp_r3_2 != 0U) {

                MaybeSetTextWindowBuffer(M2C_FIELD(temp_r31, u32 *, 0x1B4), 1);

            }

            M2C_FIELD(temp_r31, s32 *, 0x1B0) = arg0;

            M2C_FIELD(temp_r31, void **, 0x1AC) = temp_r3;

            temp_r5 = M2C_FIELD(temp_r31, u8 *, 0);

            M2C_FIELD(temp_r31, u8 *, 1) = temp_r5;

            M2C_FIELD(temp_r31, u8 *, 0) = 9U;

            M2C_FIELD(temp_r31, s8 *, 2) = 0;

            fn_800482D4(M2C_FIELD(temp_r31, s32 *, 0x1CC), 0, temp_r5);

            fn_800478EC(M2C_FIELD(temp_r31, s32 *, 0x1EC), 0);

            return;

        }

        fn_800BEF70(temp_r3);

    }

}
