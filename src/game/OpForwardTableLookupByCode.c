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
 * (.data:0x80166C58, see game/ActorEventRecord.h). `dest` unused.
 * Looks up lbl_80262AD8[ARG(s32,2)-1] (a 1-indexed lookup table). If
 * list[0] (not a negative ARG offset - a positive read at the call's
 * own base slot) equals 2, forwards the looked-up value to
 * fn_8007D4F0. Else if list[0] equals 3, looks up a second table entry
 * at lbl_80262AD8[ARG(s32,3)-1] and forwards both values (second,
 * first) to fn_8007D40C. Either target not independently landed -
 * signatures are working guesses from this call site (the trailing
 * float param on both is a genuinely-dead extra argument - retail
 * loads ARG(f32,1) unconditionally but its value is never otherwise
 * used).
 *
 * TRUE 100% (raw_bytes_match 26/26). The old register-allocation
 * tie-break (retail keeps the table-minus-4 base pointer in r6 and
 * `code` in r5, this compile picked the opposite) was fixed by NOT
 * caching `list[0]` into a named `code` local at all - reading it
 * inline at both comparisons instead. Permuter-found: the winning
 * variant simply deleted the `code` variable entirely, keeping
 * `args[0]` used directly.
 */
void OpForwardTableLookupByCode(ActorEventRecord *dest, s32 *list) {
    s32 idx1 = ARG(s32, 2);
    f32 dead = ARG(f32, 1);
    s32 v1 = lbl_80262AD8[idx1 - 1];

    if (list[0] == 2) {
        fn_8007D4F0(v1, dead);
    } else if (list[0] == 3) {
        s32 v2 = lbl_80262AD8[ARG(s32, 3) - 1];

        fn_8007D40C(v2, v1, dead);
    }
}
