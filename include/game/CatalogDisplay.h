#ifndef GAME_CATALOGDISPLAY_H
#define GAME_CATALOGDISPLAY_H

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/LayoutGlyphCells.h"
#include "game/Scene.h"

struct Actor;

struct Scene;

struct SceneLight;

/* One frog or stocked item: its model, its name and description laid
 * out as glyph cells, and the model's rotation and position. */
typedef struct CatalogEntry {
    struct Actor *model;     /* 0x000: the render slot's actor (items only) */
    u8 nameCellCount;        /* 0x004 */
    u8 textCellCount;        /* 0x005 */
    GlyphCell nameCells[32]; /* 0x008 */
    GlyphCell textCells[32]; /* 0x188: the frog's bio or the item's description */
    Mtx33 rotation;          /* 0x308 */
    Vec pos;                 /* 0x32C */
} CatalogEntry; /* 0x338 */

/* The frog and item catalog that the shop, Gashapon, Vs setup and level
 * screens embed: InitCatalogDisplay lays out every frog's and item's text
 * for the screen's layout mode, loads the pointing hand and adds a camera
 * light; ReleaseCatalogDisplay frees it. */
typedef struct CatalogDisplay {
    u8 pad000[0x3C0];
    void *poolTree;          /* 0x3C0: released to the scene's actor pool */
    void *buffer3C4;         /* 0x3C4: Z_Malloc'd */
    void *buffer3C8;         /* 0x3C8: Z_Malloc'd */
    struct Actor *hand;      /* 0x3CC: the "hand" model */
    struct SceneLight *light; /* 0x3D0 */
    f32 unused3D4;           /* 0x3D4: cleared by LayoutCatalogDisplay, never read */
    f32 unused3D8;           /* 0x3D8: likewise */
    f32 unused3DC;           /* 0x3DC: likewise */
    u16 fontTexSlot;         /* 0x3E0: the font's texture cache slot */
    CatalogEntry frogs[15];  /* 0x3E4 */
    CatalogEntry items[20];  /* 0x342C */
} CatalogDisplay; /* 0x748C */

void ReleaseCatalogDisplay(struct Scene *scene, CatalogDisplay *catalog);

/* `scene` is never read. */
s32 InitCatalogDisplay(struct Scene *scene, CatalogDisplay *catalog, s32 mode);

/* Loads the course data at `path` (a DVD asset-table entry, e.g.
 * `g_stateAssetTable + N`, handed to LoadDvdAssetEntry) into `scene`. */
s32 ResolveCourseHandle(Scene *scene, char **path);

#endif
