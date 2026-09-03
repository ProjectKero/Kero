#include <dolphin/types.h>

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
