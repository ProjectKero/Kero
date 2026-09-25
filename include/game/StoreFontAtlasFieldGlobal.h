#ifndef _GAME_STOREFONTATLASFIELDGLOBAL
#define _GAME_STOREFONTATLASFIELDGLOBAL

#include <dolphin/types.h>

/* Real canonical return type is void* (&lbl_8016C378), not void - see
 * game/StoreFontAtlasFieldGlobal.c's own doc comment; one real caller
 * (game/ShopState.c) uses the return value. TRUE 0 diff confirmed. */
void *StoreFontAtlasFieldGlobal(void);

#endif
