#include <stddef.h>

#include "game/CatalogDisplay.h"
#include "game/LayoutCatalogDisplay.h"
#include "game/LanguageStringTables.h"
#include "game/Scene.h"
#include "game/SceneViewCameras.h"
#include "game/CameraMatrices.h"
#include "game/Mtx44.h"
#include "game/FindChildActorByType.h"
#include "game/LayoutGlyphCells.h"
#include "game/Font.h"
#include "game/RenderPipelineState.h"
#include "game/DrawItemList.h"
#include "game/TexCacheEntries.h"
#include "game/DolphinRuntimeState.h"
#include "game/AssetTables.h"
#include "game/MathConstants.h"
#include "game/AlignedMtx44.h"
#include "dolphin/mtx.h"
#include "game/Actor.h"
#include "game/SceneLight.h"
#include "musyx/musyx.h"

/**
 * @note Address: 0x8006E8FC
 * @note Size: 0x34
 * @note Match: 100%
 *
 * Points the font binding's item at font atlas 0's texture and returns
 * the binding.
 */
DrawItemListDesc *GetFontTextureBinding(void) {
    FontAtlasContext *atlas = GetFontAtlas(0);

    g_fontBindingDesc.item.texIndex = atlas->fontTexIndex;
    return &g_fontBindingDesc;
}

/* The render-slot actor of stocked item `index`. */
static inline Actor *GetStockedItemActor(s32 index) {
    return g_actorTable[0x12b + index];
}

/**
 * @note Address: 0x8006E440
 * @note Size: 0x4BC
 * @note Match: 100%
 *
 * Sets up a CatalogDisplay for one screen layout (`mode`, 0-4):
 * 1) Resets the scene's fourth view to an eye at (0, 0.5, -1.4) with an
 *    identity basis.
 * 2) Lays out each of the 15 frogs' name and bio as glyph cells, at the
 *    position and line spacing `mode` picks (mode 2 leaves the frogs
 *    empty).
 * 3) Registers the font texture in the texture cache (fontTexSlot).
 * 4) For each of the 20 stocked items: records its render-slot actor
 *    (g_actorTable[0x12B + i]) with its rotation and position, then lays
 *    out its name and description the same way (mode 2 has its own
 *    layout here).
 * 5) Loads the "hand" model at scale 15, clears unused3D4-3DC and adds a
 *    disabled white camera light.
 */
void LayoutCatalogDisplay(CatalogDisplay *catalog, s32 mode) {
    SceneView *view;
    Vec unitScale = {1.0f, 1.0f, 1.0f};
    Mtx44 tmp44;
    AlignedMtx44 rotate;
    CatalogEntry *entry;
    s32 i;

    view = &g_scene->views[3];
    view->status = SCENE_VIEW_IDLE;
    SetVec3(&view->camera.eye, 0.0f, 0.5f, -1.4f);
    view->camera.right.x = 1.0f;
    view->camera.right.y = 0.0f;
    view->camera.right.z = 0.0f;
    view->camera.up.x = 0.0f;
    view->camera.up.y = 1.0f;
    view->camera.up.z = 0.0f;
    view->camera.forward.x = 0.0f;
    view->camera.forward.y = 0.0f;
    view->camera.forward.z = 1.0f;
    RotYXZToMtx44(rotate.m, -0.5f, PI_F, 0.0f);

    for (i = 0, entry = catalog->frogs; i < 15; i++, entry++) {

        switch (mode) {
        case 0:
            entry->nameCellCount = LayoutGlyphCells(entry->nameCells, g_activeFrogRosterTable[i].name, 0x25, 0x36);
            entry->textCellCount = LayoutGlyphCellsLfLines(entry->textCells, g_activeFrogRosterTable[i].bio, 0x25, 0x4b, 0x15);
            break;
        case 1:
            entry->nameCellCount = LayoutGlyphCells(entry->nameCells, g_activeFrogRosterTable[i].name, 0x3e, 0x18a);
            entry->textCellCount = LayoutGlyphCells(entry->textCells, g_activeFrogRosterTable[i].bio, 0x40, 0x19f);
            break;
        case 3:
            entry->nameCellCount = LayoutGlyphCells(entry->nameCells, g_activeFrogRosterTable[i].name, -0x45, -0x11);
            entry->textCellCount = LayoutGlyphCellsCrLines(entry->textCells, g_activeFrogRosterTable[i].bio, -0x45, 0xb, 0x18);
            break;
        case 4:
            entry->nameCellCount = 0;
            entry->textCellCount = LayoutGlyphCells(entry->textCells, g_activeFrogRosterTable[i].bio, 0x40, 0x17c);
            break;
        default:
            entry->nameCellCount = 0;
            entry->textCellCount = 0;
            break;
        }
    }

    g_fontBindingDesc.item.texIndex = GetFontAtlas(0)->fontTexIndex;
    catalog->fontTexSlot = AppendTextureCacheEntryIndex(g_renderState.texBindingCache, &g_fontBindingDesc);

    for (i = 0, entry = catalog->items; i < 20; i++, entry++) {
        Actor *handle = GetStockedItemActor(i);

        if (handle != 0) {

            entry->model = handle;
            Mtx33ToMtx44Alt(tmp44, handle->rotMtx);
            ScaleMtx44ByAxisVec(tmp44, &unitScale);
            Mtx44ToMtx33(tmp44, entry->rotation);
            entry->pos = handle->pos;
            handle->flags |= (ACTOR_FLAG_SCALED | ACTOR_FLAG_ROTATED | ACTOR_FLAG_HIDDEN);
        }

        switch (mode) {
        case 0:
            entry->nameCellCount = LayoutGlyphCells(entry->nameCells, g_activeStockedItemTable[i].name, 0x25, 0x36);
            entry->textCellCount = LayoutGlyphCellsLfLines(entry->textCells, g_activeStockedItemTable[i].desc, 0x25, 0x4b, 0x15);
            break;
        case 2:
            entry->nameCellCount = LayoutGlyphCells(entry->nameCells, g_activeStockedItemTable[i].name, 0x36, 0x170);
            entry->textCellCount = LayoutGlyphCellsLfLines(entry->textCells, g_activeStockedItemTable[i].desc, 0x36, 0x185, 0x15);
            break;
        case 1:
            entry->nameCellCount = LayoutGlyphCells(entry->nameCells, g_activeStockedItemTable[i].name, 0x3e, 0x18a);
            entry->textCellCount = LayoutGlyphCells(entry->textCells, g_activeStockedItemTable[i].desc, 0x40, 0x19f);
            break;
        case 3:
            entry->nameCellCount = LayoutGlyphCells(entry->nameCells, g_activeStockedItemTable[i].name, -0x45, -0x11);
            entry->textCellCount = LayoutGlyphCellsCrLines(entry->textCells, g_activeStockedItemTable[i].desc, -0x45, 0xb, 0x18);
            break;
        case 4:
            entry->nameCellCount = 0;
            entry->textCellCount = LayoutGlyphCells(entry->textCells, g_activeStockedItemTable[i].desc, 0x40, 0x17c);
            break;
        default:
            entry->nameCellCount = 0;
            entry->textCellCount = 0;
            break;
        }
    }

    catalog->hand = SpawnSceneModel(g_scene, &g_handMsfPath, "hand");
    {
        Actor *hand = catalog->hand;
        hand->flags &= ~(ACTOR_FLAG_HIDDEN_TREE | ACTOR_FLAG_DISABLED); /* dead: fully overwritten by the next line */
        hand->flags = ACTOR_FLAG_SCALED | ACTOR_FLAG_ROTATED | ACTOR_FLAG_HIDDEN;
        hand->scale.z = 15.0f;
        hand->scale.y = 15.0f;
        hand->scale.x = 15.0f;
    }
    catalog->unused3D4 = 0.0f;
    catalog->unused3D8 = 0.0f;
    catalog->unused3DC = 0.0f;

    {
        SceneLight *light = AddSceneLight(g_scene->lights);

        if (light != NULL) {
            light->desc.type = LIGHT_CAMERA;
            light->desc.ambient = 0xC0C0C0;
            *(u32 *) &light->desc.color = 0xFFFFFF00; /* white */
            light->desc.flags &= ~SCENE_LIGHT_ENABLED;
        }
        catalog->light = light;
    }
}
