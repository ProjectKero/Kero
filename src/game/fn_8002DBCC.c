#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 lbl_80262AD8[];
extern void MaybeSetCurrentActorContext(s32 a);

/**
 * @note Address: 0x8002DBCC
 * @note Size: 0x38
 *
 * Forwards lbl_80262AD8[list[-1]-1] to the already-named
 * MaybeSetCurrentActorContext (game/SetCurrentActorContext.c, real
 * `(void *actor)` signature). No result stored. True 100%.
 */
void fn_8002DBCC(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    MaybeSetCurrentActorContext(lbl_80262AD8[args[-1] - 1]);
}
