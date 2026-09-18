#include <dolphin/types.h>
#include <dolphin/os.h>

/* Real global (.sbss, 4 bytes) - a saved OSGetTick() timestamp,
 * presumably set by a not-yet-found "start timer" function. */
extern u32 lbl_8029C71C;

/**
 * @note Address: 0x8011F070
 * @note Size: 0x4C
 * @note Match: 100% (fuzzy)
 *
 * Confirmed via ground-truth disasm - real disasm's `(__OSBusClock>>2)/
 * 500000` divisor and `*8` numerator are exactly the real Dolphin SDK
 * macro OSTicksToMicroseconds(ticks) = ((ticks*8) / (OS_TIMER_CLOCK /
 * 125000)) with OS_TIMER_CLOCK = __OSBusClock/4 substituted in (see
 * dolphin/os/OSTime.h) - this function is just
 * OSTicksToMicroseconds(OSGetTick() - lbl_8029C71C). Only one direct
 * `bl` caller found (0x8011F010), not yet identified. m2c mis-inferred
 * an `f32` return type from a caller's later use; the function itself
 * is pure integer math returning microseconds.
 */
u32 GetElapsedTimeUnits(void) {
    return OSTicksToMicroseconds(OSGetTick() - lbl_8029C71C);
}
