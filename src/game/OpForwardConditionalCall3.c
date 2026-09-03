#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *g_actorManager;
extern void fn_800BCBF8(s32 a, s32 b);

/**
 * @note Address: 0x8002CE14
 * @note Size: 0x34
 *
 * Real logic confirmed via ground-truth disasm; target not
 * independently landed. If list[-1] is non-zero, calls
 * fn_800BCBF8(g_actorManager's own +0xC field, list[-1]).
 */
void OpForwardConditionalCall3(ActorEventRecord *dest, s32 *list) {
    if (ARG(s32, 1) != 0) {
        fn_800BCBF8(*(s32 *) ((u8 *) g_actorManager + 0xC), ARG(s32, 1));
    }
}
