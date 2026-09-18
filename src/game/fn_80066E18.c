#include <dolphin/types.h>

extern u8 lbl_80263D90[0x18]; /* real config-state blob - see game/GetConfigStateWord0x4.c/SetConfigStateWord.c */

/**
 * @note Address: 0x80066E18
 * @note Size: 0x1C
 * @note Match: 100% (fuzzy)
 *
 * If lbl_80263D90's own offset-0 flag is set, copies its +0x8 s32 field
 * into its +0x4 field - the same +0x4 field game/GetConfigStateWord0x4.c's
 * GetConfigStateWord0x4 reads and game/SetConfigStateWord.c's sibling
 * setter writes. No confirmed caller found yet.
 */
void fn_80066E18(void) {
    if (lbl_80263D90[0] != 0) {
        *(s32 *) (lbl_80263D90 + 4) = *(s32 *) (lbl_80263D90 + 8);
    }
}
