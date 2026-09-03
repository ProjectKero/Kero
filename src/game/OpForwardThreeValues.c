#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *fn_8012C390(void *a, s32 index, s32 flag);

/**
 * @note Address: 0x80025D38
 * @note Size: 0x38
 *
 * Entry 500 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Real logic confirmed
 * via ground-truth disasm: if `list[-3]` is non-NULL, forwards it plus
 * `list[-2]`/`list[-1]` to fn_8012C390 (a bounds-checked array-lookup +
 * flag-bit toggle helper, not independently landed); return value
 * unused.
 */
void OpForwardThreeValues(ActorEventRecord *record, void *list) {
    void *a = (void *) ARG(s32, 3);

    if (a != NULL) {
        fn_8012C390(a, ARG(s32, 2), ARG(s32, 1));
    }
}
