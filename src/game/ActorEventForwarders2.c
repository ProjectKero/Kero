#include <dolphin/types.h>
#include "game/fn_80086384.h"
#include "game/fn_8008645C.h"


/**
 * @note Address: 0x8002F1A0
 * @note Size: 0x24
 * @note Match: 100%
 *
 * `owner` is a real argument at the call site but never read here;
 * forwards `list`'s own field -4 to fn_80086384.
 */
void MaybeForwardIntEvent5(void *owner, void *list) {
    fn_80086384(*(s32 *) ((u8 *) list - 4));
}

/**
 * @note Address: 0x8002F1C4
 * @note Size: 0x24
 * @note Match: 100%
 *
 * `owner` is a real argument at the call site but never read here;
 * forwards `list`'s own field -4 to fn_8008645C.
 */
void MaybeForwardIntEvent6(void *owner, void *list) {
    fn_8008645C(*(s32 *) ((u8 *) list - 4));
}
