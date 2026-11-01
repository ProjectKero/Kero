#ifndef _GAME_STOREFONTATLASFIELDGLOBAL
#define _GAME_STOREFONTATLASFIELDGLOBAL

#include <dolphin/types.h>
#include "game/DrawItemList.h"

/* Returns &g_fontBindingDesc; ShopState uses the return value. */
DrawItemListDesc *GetFontTextureBinding(void);

#endif
