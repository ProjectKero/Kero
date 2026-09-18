#include <dolphin/types.h>
#include <game/ActorEventRecord.h>
#include "game/SetAnimChannelNodeFlag.h"


/**
 * @note Address: 0x80025D38
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Entry 500 of the 508-entry g_actorEventOpcodeTable dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: if `stack[-3]` is non-NULL, forwards it plus
 * `stack[-2]`/`stack[-1]` to SetAnimChannelNodeFlag (a bounds-checked array-lookup +
 * flag-bit toggle helper, not independently landed); return value
 * unused.
 */
void OpForwardThreeValues(ActorEventRecord *record, void *stack) {
    void *a = (void *) ((s32 *) stack)[-3];

    if (a != NULL) {
        SetAnimChannelNodeFlag(a, ((s32 *) stack)[-2], ((s32 *) stack)[-1]);
    }
}
