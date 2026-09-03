#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 lbl_80262AD8[640];
extern void fn_8007D4F0(s32 a, f32 b);
extern void fn_8007D40C(s32 a, s32 b, f32 c);

/**
 * @note Address: 0x8002D624
 * @note Size: 0x68
 *
 * Entry in the g_actorInitValueHandlers dispatch table
 * (.data:0x80166C58, see game/ActorEventRecord.h). `record` unused.
 * Looks up lbl_80262AD8[list[-2]-1] (a 1-indexed lookup table). If
 * list[0] (not a negative argSlots offset - a positive read at the
 * call's own base slot) equals 2, forwards the looked-up value to
 * fn_8007D4F0. Else if list[0] equals 3, looks up a second table entry
 * at lbl_80262AD8[list[-3]-1] and forwards both values (second, first)
 * to fn_8007D40C. Either target not independently landed - signatures
 * are working guesses from this call site (the trailing float param
 * on both is a genuinely-dead extra argument - retail loads list[-1]
 * unconditionally but its value is never otherwise used).
 *
 * NOT byte-matched (8/26 words differ): retail keeps the table-minus-4
 * base pointer in r6 and `code` in r5, this compile picks the
 * opposite - a pure MWCC -O4 register-allocation tie-break, not a
 * logic difference; every other instruction matches byte-for-byte.
 */
void fn_8002D624(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;
    s32 idx1 = args[-2];
    s32 code = args[0];
    f32 dead = *(f32 *) &args[-1];
    s32 v1 = lbl_80262AD8[idx1 - 1];

    if (code == 2) {
        fn_8007D4F0(v1, dead);
    } else if (code == 3) {
        s32 v2 = lbl_80262AD8[args[-3] - 1];

        fn_8007D40C(v2, v1, dead);
    }
}
