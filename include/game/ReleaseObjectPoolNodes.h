#ifndef GAME_RELEASEOBJECTPOOLNODES_H
#define GAME_RELEASEOBJECTPOOLNODES_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/LayoutGlyphCells.h"
#include "game/CatalogDisplay.h"

void ReleaseCatalogDisplay(struct Scene *scene, CatalogDisplay *catalog);

/* `scene` is never read. */
s32 InitCatalogDisplay(struct Scene *scene, CatalogDisplay *catalog, s32 mode);

#endif
