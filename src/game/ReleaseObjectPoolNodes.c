#include <dolphin/types.h>
#include <stddef.h>

#include "game/Scene.h"
#include "game/CatalogDisplay.h"
#include "game/LayoutCatalogDisplay.h"
#include "game/ReleaseObjectPoolNodes.h"
#include "game/ReleasePoolNodeTree.h"
#include "doom/z_zone.h"

/**
 * @note Address: 0x800A14D4
 * @note Size: 0x38
 * @note Match: 100%
 *
 * Clears the catalog's two buffers and lays it out for `mode`; always
 * returns 1. `scene` is never read.
 */
s32 InitCatalogDisplay(Scene *scene, CatalogDisplay *catalog, s32 mode) {

    catalog->buffer3C4 = NULL;
    catalog->buffer3C8 = NULL;
    LayoutCatalogDisplay(catalog, mode);
    return 1;
}

/**
 * @note Address: 0x800A145C
 * @note Size: 0x78
 * @note Match: 100%
 *
 * Releases the catalog's pool node tree to g_scene's actor pool and frees
 * its two buffers. `scene` is never read; the pool comes from g_scene.
 */
void ReleaseCatalogDisplay(Scene *scene, CatalogDisplay *catalog) {
    if (catalog->poolTree != NULL) {
        ReleasePoolNodeTree(g_scene->actorPool, catalog->poolTree);
        catalog->poolTree = NULL;
    }
    if (catalog->buffer3C4 != NULL) {
        Z_Free(catalog->buffer3C4);
        catalog->buffer3C4 = NULL;
    }
    if (catalog->buffer3C8 != NULL) {
        Z_Free(catalog->buffer3C8);
        catalog->buffer3C8 = NULL;
    }
}
