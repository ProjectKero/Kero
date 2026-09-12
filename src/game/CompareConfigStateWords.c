#include <dolphin/types.h>

extern u8 lbl_80263D90[0x18]; /* real config-state blob - see game/GetConfigStateWord0x4.c/SetConfigStateWord.c */

/**
 * @note Address: 0x80066E64
 * @note Size: 0x34
 * @note Match: 100%
 *
 * If `lbl_80263D90`'s own offset-0 flag is clear, returns 0. Otherwise
 * returns `lbl_80263D90`'s own +4 s32 field >= its own +8 s32 field (a
 * plain signed comparison, real 0/1 boolean).
 */
s32 CompareConfigStateWords(void) {
    s32 a;
    s32 b;

    if (lbl_80263D90[0] == 0) {
        return 0;
    }
    a = *(s32 *) (lbl_80263D90 + 4);
    b = *(s32 *) (lbl_80263D90 + 8);
    return a >= b;
}
