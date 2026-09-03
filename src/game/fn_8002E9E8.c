#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 lbl_80262AD8[];
extern void fn_8004F478(s32 a, s32 b, s32 c, f32 d);

/**
 * @note Address: 0x8002E9E8
 * @note Size: 0x74
 *
 * Forwards lbl_80262AD8[list[-4]-1] (or 0 if list[-4]<0),
 * lbl_80262AD8[list[-3]-1], lbl_80262AD8[list[-2]-1], and list[-1]
 * as a float to fn_8004F478. No result stored.
 *
 * NOT byte-matched (22 words): retail's branch polarity for the
 * list[-4]<0 test and register scheduling for the later table lookups
 * both differ from this compile (tried both a ternary and an explicit
 * if/else - identical codegen either way, so this is -O4's own branch-
 * layout heuristic, not a source-level phrasing issue). Logic/values
 * are correct.
 */
void fn_8002E9E8(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    s32 a = (args[-4] < 0) ? 0 : lbl_80262AD8[args[-4] - 1];

    fn_8004F478(a, lbl_80262AD8[args[-3] - 1], lbl_80262AD8[args[-2] - 1], *(f32 *) &args[-1]);
}
