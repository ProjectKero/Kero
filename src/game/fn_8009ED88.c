#include <dolphin/types.h>

extern void MaybePlayUISound(s32 soundId);
extern s32 fn_8009D334(void *a, s32 b);

/**
 * @note Address: 0x8009ED88
 * @note Size: 0xE4
 *
 * One-time-init's `arg0`'s +0x68/+0x69/+0x6b bytes to 0 and marks +0x2
 * initialized (guarded by +0x2 itself). If `arg1`'s own +0x8 flags word
 * has bit 0x200 set, plays UI sound 0x17B, clears `arg0`'s +0x71 byte,
 * and returns 0 early. Otherwise calls fn_8009D334(arg0, 0); if the
 * result differs from `arg0`'s cached +0x68 byte, updates that byte and
 * (for result 1/2/3 only) sets `arg0`'s +0x72 s16 field to 0/5/1
 * respectively, returning 5 only for the result==1 case (else -1).
 * Real struct/field names unconfirmed; no caller found yet. TRUE 100%
 * via raw_bytes_match - needed `result` declared/initialized before
 * `a`/`b` to match retail's r30/r31 register assignment.
 */
s32 fn_8009ED88(void *arg0, void *arg1) {
    s32 result = -1;
    u8 *a = (u8 *) arg0;
    u8 *b = (u8 *) arg1;
    s32 newState;

    if (a[2] == 0) {
        a[0x6b] = 0;
        a[0x69] = 0;
        a[0x68] = 0;
        a[2] = 1;
    }
    if (*(s32 *) (b + 8) & 0x200) {
        MaybePlayUISound(0x17b);
        a[0x71] = 0;
        return 0;
    }
    newState = fn_8009D334(a, 0);
    if (a[0x68] != newState) {
        a[0x68] = (u8) newState;
        switch (newState) {
        case 1:
            result = 5;
            *(s16 *) (a + 0x72) = 0;
            break;
        case 3:
            *(s16 *) (a + 0x72) = 1;
            break;
        case 2:
            *(s16 *) (a + 0x72) = 5;
            break;
        }
    }
    return result;
}
