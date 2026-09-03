#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_8003E6B8(void *actor, s32 flag);

typedef struct {
    u8 pad_0x0[0x1F];
    u8 hi7 : 7;
    u8 lo1 : 1;
} ExtraDataTail0x1F;

/**
 * @note Address: 0x8002C33C
 * @note Size: 0x88
 *
 * Entry in the g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * If list[-2] (actor) is non-NULL, calls fn_8003E6B8(actor, 0x42)
 * (target not independently landed - signature a working guess), then
 * if list[-1] is nonzero writes it into actor's extra-data buffer
 * (+0x74) own +0x1C u16 field: if bit 0x8000 is set, only the low 15
 * bits are stored and extra-data +0x1F's bit 0 is also set; otherwise
 * the full value is stored as-is.
 */
void fn_8002C33C(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    void *actor = (void *) args[-2];
    s32 flags;

    if (actor == NULL) {
        return;
    }

    fn_8003E6B8(actor, 0x42);

    flags = args[-1];
    if (flags != 0) {
        if (flags & 0x8000) {
            *(u16 *) (*(u8 **) ((u8 *) actor + 0x74) + 0x1C) = flags & 0x7FFF;
            ((ExtraDataTail0x1F *) *(u8 **) ((u8 *) actor + 0x74))->lo1 = 1;
        } else {
            *(u16 *) (*(u8 **) ((u8 *) actor + 0x74) + 0x1C) = (u16) flags;
        }
    }
}
