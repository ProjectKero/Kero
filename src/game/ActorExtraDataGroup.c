#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/SetConfigStateWord.h"
#include "game/GetConfigStateWord0x4.h"
#include "game/StepTracker.h"
#include "game/ActorExtraDataGroup.h"
#include "game/AppendTimedEventToLog.h"
#include "game/fn_80066EA8.h"





/**
 * @note Address: 0x8006DC00
 * @note Size: 0x34
 * @note Match: 100% (fuzzy)
 *
 * Guarded reset: if the tracker has left step -1 behind, puts it back to idle:
 * config -1, timer 0, step 0, state 4.
 */
void ResetStepTracker(StepTracker *tracker) {
    if (tracker->step != -1) {
        tracker->config = -1;
        tracker->timer = 0.0f;
        tracker->step = 0;
        tracker->state = 4;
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
void ResetTrackerConfig(StepTracker *tracker) {
    ResetConfigStateByte(tracker->config);
}

/**
 * @note Address: 0x8006DC5C
 * @note Size: 0x10
 * @note Match: 100% (fuzzy)
 *
 * Returns the id of entry `index` of a timed event log (its `longs`).
 */
s32 GetTimedEventLogId(StepTracker *log, s32 index) {
    return log->longs[index];
}

/**
 * @note Address: 0x8006DC6C
 * @note Size: 0xC
 * @note Match: 100% (fuzzy)
 *
 * Returns the tracker's step. The mask is how retail loads it (a plain return
 * of the s8 reads it with a different register).
 */
s8 GetTrackerStep(StepTracker *tracker) {
    u8 val = (u8) tracker->step & (u64) -1;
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
 * Starts a tracker: leaves a run that was in progress behind (step -1 reset
 * as ResetStepTracker does), begins at step 0, running, tracking the config
 * word of the active player's pad slot, and passes `arg` and the last
 * step's threshold on to fn_80066EA8.
 */
void StartStepTracker(StepTracker *tracker, s32 arg) {
    if (tracker->step != -1) {
        tracker->config = -1;
        tracker->timer = 0.0f;
        tracker->step = 0;
        tracker->state = 4;
    }
    tracker->step = 0;
    tracker->state = 1;
    tracker->config = g_levelData->players[g_levelData->activePlayer].padSlotIndex;
    fn_80066EA8(arg, tracker->thresholds[tracker->count - 1]);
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
