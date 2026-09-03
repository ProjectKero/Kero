#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void *g_actorManager;

/**
 * @note Address: 0x8002CD18
 * @note Size: 0x60
 *
 * Entry in the g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). Indexes into
 * g_actorManager's own array (stride 0x3A0) at list[-2], reading a
 * 3-word block at that element's own +0x70, and selects one word by
 * list[-1] (0/1/2) into record->result; any other selector value is a
 * no-op.
 */
void fn_8002CD18(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    s32 index = args[-2];
    s32 code = args[-1];
    u8 *base = (u8 *) g_actorManager + index * 0x3A0 + 0x70;

    switch (code) {
        case 0:
            record->result = *(s32 *) (base + 0);
            break;
        case 1:
            record->result = *(s32 *) (base + 4);
            break;
        case 2:
            record->result = *(s32 *) (base + 8);
            break;
    }
}
