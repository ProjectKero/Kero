#ifndef GAME_GETINDEXEDELEMENTPTR_H
#define GAME_GETINDEXEDELEMENTPTR_H

#include <dolphin/types.h>

/* Generic "indexed array" accessor - see game/GetIndexedElementPtr.c's own
 * doc comment. Real 2nd param is u32; both known callers (game/fn_8001E15C.c/
 * game/fn_8001EF20.c) only ever pass a non-negative loop index, so the
 * s32/u32 width is cosmetic there. */
void *MaybeGetIndexedElementPtr(void *ctx, u32 index);

#endif
