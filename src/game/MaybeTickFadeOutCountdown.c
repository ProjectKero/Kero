#include <dolphin/types.h>

extern const f32 kFadeCountdownFloorZero;

/**
 * @note Address: 0x800690C0
 * @note Size: 0x30
 *
 * Task tick callback for the fade-out countdown task
 * (game/CreateFadeTask.c's MaybeCreateFadeTask, which registers this
 * exact signature via AllocTask). While `self`'s own +0x44 float is
 * above the floor value kFadeCountdownFloorZero, subtracts `delta` from it,
 * clamping back up to the floor if it undershoots. Always returns 0.
 * Real struct/field names unconfirmed.
 *
 * TRUE 100% (raw_bytes_match). Was NonMatching, 2/13 raw diffs:
 * logic/values fully correct, just a load-scheduling artifact - retail
 * loads `self->0x44` before the kFadeCountdownFloorZero constant, but MWCC's
 * scheduler hoisted the independent constant load first regardless of
 * source statement order. Closed via decomp-permuter
 * (tools/permuter_work/MaybeTickFadeOutCountdown, ~42 iterations): the trailing
 * `current++; current--;` is a genuinely artificial, semantically-empty
 * perturbation (current is dead after this point either way, and it
 * costs 0 real instructions - verified same 0x30 size) - it exists only
 * to nudge MWCC's scheduler into the retail load order, not because
 * retail's real source is believed to have had a matching statement
 * here.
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
