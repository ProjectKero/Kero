#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 lbl_80262AD8[];
extern s32 fn_800798E0(s32 a, s32 b, s32 c, s32 d);

/**
 * @note Address: 0x8002DAEC
 * @note Size: 0x70
 *
 * Looks up 4 consecutive table entries lbl_80262AD8[list[-N]-1] for
 * N=4..1 and forwards all 4 to fn_800798E0, storing its return into
 * record->result.
 *
 * NOT byte-matched (19 words, all register-allocation/scheduling):
 * retail computes the first call argument into a scratch register and
 * `mr`s it into r3 at the end; this compile's -O4 allocator puts it
 * directly into r3 up front instead - same residual class as
 * game/fn_8002D880.c.
 */
void fn_8002DAEC(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    record->result = fn_800798E0(lbl_80262AD8[args[-4] - 1], lbl_80262AD8[args[-3] - 1],
                                  lbl_80262AD8[args[-2] - 1], lbl_80262AD8[args[-1] - 1]);
}
