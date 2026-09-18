#include <dolphin/types.h>

extern void *lbl_80264148[30]; /* pool of actor pointers pushed by this function - same
                                 * `actor` convention as game/GetActorExtraDataShortField0x2E.c
                                 * (extra-data buffer at actor+0x74) */
extern s32 lbl_8029C120;       /* running count of entries pushed into lbl_80264148 */

/**
 * @note Address: 0x8008645C
 * @note Size: 0x20
 * @note Match: 100% (fuzzy)
 *
 * Pushes arg0 onto the end of lbl_80264148's pool and bumps its count
 * (lbl_8029C120). Retail-contiguous with fn_80086384 above and
 * fn_8008647C below (both still unclaimed) - all 3 clearly share this
 * same pool (fn_8008647C resets it to empty, fn_80086384 randomly draws
 * from it, reading each entry's own extra-data +0x2E field the same way
 * game/GetActorExtraDataShortField0x2E.c does). No confirmed caller found
 * yet.
 */
void fn_8008645C(void *actor) {
    lbl_80264148[lbl_8029C120++] = actor;
}
