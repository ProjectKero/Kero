#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *g_soundEngineState;
extern s32 fn_8006E3DC(void *state, s32 index);

/**
 * @note Address: 0x8002AAF4
 * @note Size: 0x60
 *
 * Entry 334 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused. If
 * list[-1] is nonzero, calls fn_8006E3DC(g_soundEngineState, list[-1]-1)
 * (target not independently landed - signature is a working guess from
 * this call site); if the result is less than 99, increments the byte
 * counter at g_soundEngineState[list[-1]]+0x1D.
 */
void fn_8002AAF4(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    u8 *state = (u8 *) g_soundEngineState;
    s32 index = args[-1];

    if (index != 0) {
        if (fn_8006E3DC(state, index - 1) < 0x63) {
            state[index + 0x1D]++;
        }
    }
}
