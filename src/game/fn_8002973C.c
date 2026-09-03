#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x8002973C
 * @note Size: 0x24
 *
 * Entry 443 of the 508-entry g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h) - confirmed via
 * ground-truth disasm. `record` is dead. `inner = ((void*)list[-2])->
 * unk74`; if non-NULL, clears the bits of `list[-1]` from `inner`'s own
 * first word. True 100%.
 */
void fn_8002973C(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    void *inner = *(void **) ((u8 *) (void *) args[-2] + 0x74);

    if (inner != NULL) {
        s32 mask = args[-1];

        *(u32 *) inner = *(u32 *) inner & ~mask;
    }
}
