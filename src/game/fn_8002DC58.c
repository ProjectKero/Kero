#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void fn_80074920(s32 a, f32 b);
extern void fn_800748F0(s32 a, f32 b);

/**
 * @note Address: 0x8002DC58
 * @note Size: 0x54
 *
 * Switches on list[-3]: case 0 forwards list[-2] and list[-1]-as-float
 * to fn_80074920; case 1 forwards the same pair to fn_800748F0; any
 * other value is a no-op. No result stored.
 */
void fn_8002DC58(ActorEventRecord *record, void *list) {
    s32 *args = (s32 *) list;

    switch (args[-3]) {
    case 0:
        fn_80074920(args[-2], *(f32 *) &args[-1]);
        break;
    case 1:
        fn_800748F0(args[-2], *(f32 *) &args[-1]);
        break;
    }
}
