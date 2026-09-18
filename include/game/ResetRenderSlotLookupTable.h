#ifndef _GAME_RESETRENDERSLOTLOOKUPTABLE
#define _GAME_RESETRENDERSLOTLOOKUPTABLE

#include <dolphin/types.h>

/* Teardown/reset counterpart of game/AllocCounted48ByteArray.c's own
 * MaybeAllocCounted48ByteArray - see the .c file's own doc comment for
 * the full field-by-field writeup. Real struct/field names unconfirmed. */
void ResetRenderSlotLookupTable(void *table);

#endif
