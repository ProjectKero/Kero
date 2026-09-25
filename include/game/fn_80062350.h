#ifndef _GAME_FN_80062350
#define _GAME_FN_80062350

#include <dolphin/types.h>

/* Real return type is s32, not void - game/fn_8003E43C.c's own call
 * site returns this call's own result directly (retail never re-sets
 * r3 afterward there), while game/CompareAndTriggerHeight.c's own call
 * site simply discards the result - consistent with a genuine s32
 * return, not evidence it's void. */
s32 fn_80062350(void);

#endif
