#include <dolphin/types.h>
#include "game/GetGlobalStateField.h"
#include <game/GameState.h>

extern s32 fn_800B76C8(void *a, void *b);
extern void fn_80134D70(s32 a, s16 b, void *c, s32 d);

/**
 * @note Address: 0x80022858
 * @note Size: 0xDC
 *
 * Confirmed via ground-truth disasm (build/GKREB2/asm/auto_01_80022858_text.s).
 * Checks whether `trigger` (arg1, a s16 id field at +0x18 must be >= 0 to
 * even run) overlaps a target object - the current level's boss/actor at
 * g_levelData+0x294, or a special one from MaybeGetGlobalStateField when
 * g_gameStateIndex is GAME_STATE_COURSE_SELECT (3) - via
 * fn_800B76C8(trigger, target). If it
 * overlaps, and either flag bit 0x2000 (of trigger+0x10) is clear or the
 * target's own nested state (target+0x74, byte +0x7A) equals 6, dispatches
 * via fn_80134D70(owner+0x44, trigger's id, trigger, 0) once (guarded by
 * flag bit 0x4000, set right after dispatching so it only fires once per
 * trigger) - otherwise clears flag bit 0x4000 so it can fire again once
 * the object stops overlapping and re-enters. True 100%.
 */
s32 MaybeCheckObjectTrigger(void *owner, void *trigger) {
    void *target;
    s32 flags;

    if (*(s16 *) ((u8 *) trigger + 0x18) >= 0) {
        if (g_gameStateIndex == GAME_STATE_COURSE_SELECT) {
            target = MaybeGetGlobalStateField();
        } else {
            target = *(void **) ((u8 *) g_levelData + 0x294);
        }
        if (target != NULL) {
            if ((fn_800B76C8(trigger, target) != 0) &&
                ((((flags = *(s32 *) ((u8 *) trigger + 0x10)) & 0x2000) == 0) ||
                 (*(u8 *) (*(u8 **) ((u8 *) target + 0x74) + 0x7A) == 6))) {
                if (!(flags & 0x4000)) {
                    fn_80134D70(*(s32 *) ((u8 *) owner + 0x44), *(s16 *) ((u8 *) trigger + 0x18), trigger, 0);
                    *(s32 *) ((u8 *) trigger + 0x10) |= 0x4000;
                }
            } else {
                *(s32 *) ((u8 *) trigger + 0x10) &= ~0x4000;
            }
        }
    }
    return 0;
}
