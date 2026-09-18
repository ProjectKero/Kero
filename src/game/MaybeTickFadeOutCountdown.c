#include <dolphin/types.h>

extern const f32 kFadeCountdownFloorZero;

/**
 * @note Address: 0x800690C0
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Task tick callback for the fade-out countdown task
 * (game/CreateFadeTask.c's MaybeCreateFadeTask). While `self`'s own
 * +0x44 float is above the floor value kFadeCountdownFloorZero,
 * subtracts `delta` from it, clamping back up to the floor if it
 * undershoots. Always returns 0. The trailing `current++; current--;`
 * is a semantically-empty perturbation needed to reproduce retail's
 * load scheduling - do not remove it.
 */
s32 MaybeTickFadeOutCountdown(void *self, f32 delta) {
    u8 *base = (u8 *) self;
    f32 current = *(f32 *) (base + 0x44);
    f32 floor = kFadeCountdownFloorZero;

    if (current > floor) {
        *(f32 *) (base + 0x44) = *(f32 *) (base + 0x44) - delta;
        if (*(f32 *) (base + 0x44) < floor) {
            *(f32 *) (base + 0x44) = floor;
        }
    }
    current++;
    current--;
    return 0;
}
