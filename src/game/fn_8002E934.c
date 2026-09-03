#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 lbl_80262AD8[];
extern void MaybeSetActorField0x17AndExtraDataShortField0x56(s32 a, f32 b, f32 c);

/**
 * @note Address: 0x8002E934
 * @note Size: 0x40
 *
 * Forwards lbl_80262AD8[list[-3]-1] and list[-2],list[-1] (as floats)
 * to MaybeSetActorField0x17AndExtraDataShortField0x56 (game/
 * SetActorField0x17AndExtraDataShortField0x56.c) - its real 1-arg
 * signature never reads the 2 float args this call site sets up, a
 * historical prototype mismatch of the same kind already documented
 * on several sibling files in this project. No result stored. True
 * 100%.
 */
void fn_8002E934(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    MaybeSetActorField0x17AndExtraDataShortField0x56(lbl_80262AD8[args[-3] - 1], *(f32 *) &args[-2],
                                                      *(f32 *) &args[-1]);
}
