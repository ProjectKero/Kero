#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 lbl_80262AD8[];
extern s32 fn_80049ED0(s32 a, s32 b);

/**
 * @note Address: 0x8002ED9C
 * @note Size: 0x58
 *
 * Forwards lbl_80262AD8[list[-2]-1] and lbl_80262AD8[list[-1]-1] to
 * fn_80049ED0, storing its return into record->result.
 *
 * NOT byte-matched (17 words, all register-allocation/scheduling) -
 * same residual class as game/fn_8002D880.c/fn_8002DAEC.c.
 */
void fn_8002ED9C(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    record->result = fn_80049ED0(lbl_80262AD8[args[-2] - 1], lbl_80262AD8[args[-1] - 1]);
}
