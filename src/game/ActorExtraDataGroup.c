#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/SetConfigStateWord.h"
#include "game/GetConfigStateWord0x4.h"
#include "game/StepTracker.h"
#include "game/AppendTimedEventToLog.h"
#include "game/fn_8006DD84.h"
#include "game/fn_80066EA8.h"





/**
 * @note Address: 0x8006DC00
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Guarded reset: if actor extra-data byte+2 (sign-extended) != -1,
 * sets byte+1 = -1, float+0x38 = 0.0f, byte+2 = 0, byte+3 = 4.
 */
void ResetActorExtraDataGroup0x38(void *ctx) {
    if ((s8) *((u8 *) ctx + 2) != -1) {
        *((s8 *) ctx + 1) = -1;
        *(f32 *) ((u8 *) ctx + 0x38) = 0.0f;
        *((u8 *) ctx + 2) = 0;
        *((s8 *) ctx + 3) = 4;
    }
}

/**
 * @note Address: 0x8006DC34
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Confirmed against the real object. Reads a config-state struct's byte field
 * at +0x1 (the same field StepTimedTracker treats as a "current tier" index) and
 * forwards it to ResetConfigStateByte, which (see game/SetConfigStateWord.c)
 * ignores its argument entirely - so this call is just a plain reset, with
 * the struct's own tier byte passed along unused. Declaring the param as s8*
 * (not u8* with an explicit cast) matches retail's register allocation (a
 * plain lbz+extsb reusing r3), where the u8* form forced an extra r0 scratch
 * register.
 */
void ResetConfigState(s8 *configState) {
    ResetConfigStateByte(configState[1]);
}

/**
 * @note Address: 0x8006DC5C
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Returns `(base + index * 4)`'s own +0x24 s32 field - an accessor
 * into an array of 4-byte-stride elements (likely an array of
 * pointers, given the stride).
 */
s32 GetIndirectArrayField0x24(u8 *base, s32 index) {
    s32 *elems = (s32 *) base;
    return elems[index + 9];
}

/**
 * @note Address: 0x8006DC6C
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Returns ctx's own +2 byte field, sign-extended.
 */
s8 GetSignedByteField(void *ctx) {
    u8 val = *(u8 *) ((u8 *) ctx + 2) & (u64) -1;
    s8 result = (s8) val;
    return result;
}

/**
 * @note Address: 0x8006DC78
 * @note Size: 0xF8
 * @note Match: 100% (fuzzy)
 *
 * Advances a running tracker (state 1) by `dt`: each step whose end time the
 * timer has passed is left behind (the config word for the tracker is set
 * to the new step), and running out of steps ends the run (state 3, the
 * step stays on the last one). Otherwise the run ends with state 2 once the
 * config value has reached the current step's threshold. Returns the state.
 */
s32 StepTimedTracker(StepTracker *tracker, f32 dt) {
    switch (tracker->state) {
    case 1:
        tracker->timer = tracker->timer + dt;
        while (tracker->timer > tracker->times[tracker->step]) {
            tracker->step++;
            SetConfigStateWord(tracker->config, tracker->step);
            if (tracker->step >= tracker->count) {
                tracker->state = 3;
                tracker->step--;
                return tracker->state;
            }
        }
        if (GetConfigStateWord0x4(tracker->config) >= tracker->thresholds[tracker->step]) {
            tracker->state = 2;
            return tracker->state;
        }
        break;
    case 2:
    case 3:
        break;
    }
    return tracker->state;
}

/**
 * @note Address: 0x8006DD84
 * @note Size: 0x94
 * @note Match: 100% (fuzzy)
 *
 * The halfword table is indexed from a base with its offset added,
 * `((s16 *) (aB + 2))[idx]`.
 *
 * Given `a`'s own struct: if `a[2]` (a signed byte) is not -1 (i.e.
 * was previously initialized to something else), resets it: sets
 * `a[1] = -1`, `a[0x38] = 0.0f`, `a[2] = 0`, `a[3] = 4`. Then
 * unconditionally sets `a[2] = 0`, `a[3] = 1`. Reads the current
 * level's own per-player record (`g_levelData`, indexed by a global
 * player-index byte at `+0xe`, 0xA0-byte stride) and copies its own
 * `+0x91` byte into `a[1]`. Finally reads a halfword from `a`'s own
 * self-indexed array (`a + a[0]*2 + 2`, i.e. `a[0]` is itself an
 * index into a halfword array embedded in the same struct) and
 * forwards it to `fn_80066EA8(b, thatHalfword)`. Was previously
 * unclaimed; no real caller found via static analysis - may be
 * reached via a still-unidentified indirect call. Real struct/field
 * names unconfirmed - kept as raw offsets.
 */
void fn_8006DD84(s32 a, s32 b) {
    u8 *aB = (u8 *) a;
    u8 *lvl;
    s8 idx;

    if ((s8) aB[2] != -1) {
        *(s8 *) (aB + 1) = -1;
        *(f32 *) (aB + 0x38) = 0.0f;
        aB[2] = 0;
        aB[3] = 4;
    }

    aB[2] = 0;
    aB[3] = 1;

    lvl = *(u8 **) &g_levelData;
    lvl = lvl + lvl[0xe] * 0xa0;
    aB[1] = lvl[0x91];

    idx = (s8) aB[0];
    fn_80066EA8(b, ((s16 *) (aB + 2))[idx]);
}

/**
 * @note Address: 0x8006DE18
 * @note Size: 0x4C
 * @note Match: 100% (fuzzy)
 *
 * Appends one entry to the timed-event log at `ctx` (see
 * game/TimedEventLog3C.h): `ctx->counter` indexes 3 parallel arrays
 * (`shorts`/`floats`/`longs`), written from `b`/`a`/`c` respectively,
 * then increments.
 */
void AppendTimedEventToLog(TimedEventLog3C *ctx, s32 b, s32 c, f32 a) {
    s8 idx = ctx->counter;

    ctx->floats[idx] = a;
    idx = ctx->counter;
    ctx->shorts[idx] = (u16) b;
    idx = ctx->counter;
    ctx->longs[idx] = c;
    ctx->counter = ctx->counter + 1;
}
