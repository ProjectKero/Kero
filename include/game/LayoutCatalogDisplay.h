#ifndef GAME_LAYOUTCATALOGDISPLAY_H
#define GAME_LAYOUTCATALOGDISPLAY_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/CatalogDisplay.h"
#include "game/DrawItemList.h"

void LayoutCatalogDisplay(CatalogDisplay *catalog, s32 mode);

/* Returns &g_fontBindingDesc; ShopState uses the return value. */
DrawItemListDesc *GetFontTextureBinding(void);

#endif
