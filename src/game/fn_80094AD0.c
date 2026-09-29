#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/fn_80094AD0.h"

extern u8 lbl_8029C141;
extern f32 lbl_8029C14C;
extern u8 lbl_8029C154;
extern const f32 lbl_8029E8B0; /* 4.0f */
extern const f32 lbl_8029E8B4; /* 1.0f */
extern const f32 lbl_8029E8D4; /* 0.25f */

/**
 * @note Address: 0x80094AD0
 * @note Size: 0xF8
 * @note Match: 100% (fuzzy)
 *
 * Picks a result code 0 to 3 for the case `kind` (0 to 2, else 0), each
 * falling through to "1 unless lbl_8029C14C is below 0.25": kind 0 gives 2
 * when lbl_8029C14C has reached 1.0; kind 1 gives 3 when lbl_8029C154 is
 * set and 2 when the active player's float at +0x80 is below 4.0; kind 2
 * gives 3 when lbl_8029C141 is above 1 and 2 when it is 1.
 */
s32 fn_80094AD0(s32 kind) {
    switch (kind) {
    case 0:
        if (lbl_8029C14C >= lbl_8029E8B4) {
            return 2;
        }
        return !(lbl_8029C14C < lbl_8029E8D4);
    case 1:
        if (lbl_8029C154 != 0) {
            return 3;
        }
        if (*(f32 *) ((u8 (*)[0xA0]) ((u8 *) g_levelData + 0x80))[*((u8 *) g_levelData + 0xE)] < lbl_8029E8B0) {
            return 2;
        }
        return !(lbl_8029C14C < lbl_8029E8D4);
    case 2:
        if (lbl_8029C141 > 1) {
            return 3;
        }
        if (lbl_8029C141 == 1) {
            return 2;
        }
        return !(lbl_8029C14C < lbl_8029E8D4);
    default:
        return 0;
    }
}
