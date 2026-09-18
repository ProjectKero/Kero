#ifndef _GAME_RESETRESOURCESLOTTOUNLOADED
#define _GAME_RESETRESOURCESLOTTOUNLOADED

#include <dolphin/types.h>

/* Resets a lbl_8029C17C-style resource slot's own +4/+8 fields back to the
 * -1 "not yet loaded" sentinel - see game/fn_8012D754.c. */
void ResetResourceSlotToUnloaded(s32 *slot);

#endif
