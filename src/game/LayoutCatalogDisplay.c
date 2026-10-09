#include <dolphin/types.h>
#include "game/sweep_data/sweep_data_80143640.h"
#include "game/LoadLevelThread.h"
#include "game/main.h"
#include "game/CatalogDisplay.h"
#include "game/LayoutCatalogDisplay.h"
#include "game/ReleaseObjectPoolNodes.h"
#include "game/LanguageStringTables.h"
#include "game/LocalizedText.h"
#include "game/Scene.h"
#include "game/SceneViewCameras.h"
#include "game/CameraMatrices.h"
#include "game/ScaleMtx44Rows3.h"
#include "game/Mtx44Mtx33Convert.h"
#include "game/LayoutGlyphCells.h"
#include "game/Message.h"
#include "game/RenderPipeline.h"
#include "game/RenderPipelineState.h"
#include "game/GameStates.h"
#include "game/DrawItemListSetup.h"
#include "game/AppendTextureCacheEntryIndex.h"
#include "game/InitDrawItemRecord.h"
#include "game/TexBindingCacheAlloc.h"
#include "game/DolphinRuntimeState.h"
#include "game/DvdAssetPaths.h"
#include "game/MathConstants.h"
#include "game/AlignedMtx44.h"



/**
 * @note Address: 0x8006E440
 * @note Size: 0x4BC
 * @note Match: 95.58% (fuzzy)
 *
 * Sets up a CatalogDisplay for one screen layout (`mode`, 0-4):
 * 1) Resets the scene's fourth view to an eye at (0, 0.5, -1.4) with an
 *    identity basis.
 * 2) Lays out each of the 15 frogs' name and bio as glyph cells, at the
 *    position and line spacing `mode` picks (mode 2 leaves the frogs
 *    empty).
 * 3) Registers the font texture in the texture cache (fontTexSlot).
 * 4) For each of the 20 stocked items: records its render-slot model
 *    (g_actorTable[0x12B + i]) with its rotation and position, then lays
 *    out its name and description the same way (mode 2 has its own
 *    layout here).
 * 5) Loads the "hand" model at scale 15, clears field3D4-3DC and adds a
 *    disabled white camera light.
 *
 * Retail dispatches `mode` through a compare chain; this switch compiles
 * to a jump table, and an if/else-if chain compiled further from retail.
 */
void LayoutCatalogDisplay(CatalogDisplay *catalog, s32 mode) {
    SceneView *view;
    Vec unitScale;
    AlignedMtx44 rotate;
    s32 i;

    unitScale = kCatalogItemScale;
    view = &g_scene->views[3];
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
    view->status = 0;
    RotYXZToMtx44(rotate.m, -0.5f, PI_F, 0.0f);

    for (i = 0; i < 15; i++) {
        CatalogEntry *entry = &catalog->frogs[i];

        switch (mode) {
        case 0:
            entry->nameCellCount = (u8) LayoutGlyphCells(entry->nameCells, g_activeFrogRosterTable[i].name, 0x25, 0x36);
            entry->textCellCount = (u8) LayoutGlyphCellsLfLines(entry->textCells, g_activeFrogRosterTable[i].bio, 0x25, 0x4b, 0x15);
            break;
        case 1:
            entry->nameCellCount = (u8) LayoutGlyphCells(entry->nameCells, g_activeFrogRosterTable[i].name, 0x3e, 0x18a);
            entry->textCellCount = (u8) LayoutGlyphCells(entry->textCells, g_activeFrogRosterTable[i].bio, 0x40, 0x19f);
            break;
        case 3:
            entry->nameCellCount = (u8) LayoutGlyphCells(entry->nameCells, g_activeFrogRosterTable[i].name, -0x45, -0x11);
            entry->textCellCount = (u8) LayoutGlyphCellsCrLines(entry->textCells, g_activeFrogRosterTable[i].bio, -0x45, 0xb, 0x18);
            break;
        case 4:
            entry->nameCellCount = 0;
            entry->textCellCount = (u8) LayoutGlyphCells(entry->textCells, g_activeFrogRosterTable[i].bio, 0x40, 0x17c);
            break;
        default:
            entry->nameCellCount = 0;
            entry->textCellCount = 0;
            break;
        }
    }

    g_fontBindingDesc.item.unk8 = GetFontAtlas(0)->fontTexIndex;
    catalog->fontTexSlot = AppendTextureCacheEntryIndex(g_renderState.texBindingCache, &g_fontBindingDesc);

    for (i = 0; i < 20; i++) {
        CatalogEntry *entry = &catalog->items[i];
        Actor *handle = g_actorTable[0x12b + i];

        if (handle != 0) {
            Mtx44 tmp44;

            entry->model = handle;
            Mtx33ToMtx44Alt(tmp44, handle->rotMtx);
            ScaleMtx44ByAxisVec(tmp44, &unitScale);
            Mtx44ToMtx33(tmp44, entry->rotation);
            entry->pos = handle->pos;
            handle->flags |= (ACTOR_FLAG_SCALED | ACTOR_FLAG_ROTATED | ACTOR_FLAG_HIDDEN);
        }

        switch (mode) {
        case 0:
            entry->nameCellCount = (u8) LayoutGlyphCells(entry->nameCells, g_activeStockedItemTable[i].name, 0x25, 0x36);
            entry->textCellCount = (u8) LayoutGlyphCellsLfLines(entry->textCells, g_activeStockedItemTable[i].desc, 0x25, 0x4b, 0x15);
            break;
        case 1:
            entry->nameCellCount = (u8) LayoutGlyphCells(entry->nameCells, g_activeStockedItemTable[i].name, 0x3e, 0x18a);
            entry->textCellCount = (u8) LayoutGlyphCells(entry->textCells, g_activeStockedItemTable[i].desc, 0x40, 0x19f);
            break;
        case 2:
            entry->nameCellCount = (u8) LayoutGlyphCells(entry->nameCells, g_activeStockedItemTable[i].name, 0x36, 0x170);
            entry->textCellCount = (u8) LayoutGlyphCellsLfLines(entry->textCells, g_activeStockedItemTable[i].desc, 0x36, 0x185, 0x15);
            break;
        case 3:
            entry->nameCellCount = (u8) LayoutGlyphCells(entry->nameCells, g_activeStockedItemTable[i].name, -0x45, -0x11);
            entry->textCellCount = (u8) LayoutGlyphCellsCrLines(entry->textCells, g_activeStockedItemTable[i].desc, -0x45, 0xb, 0x18);
            break;
        case 4:
            entry->nameCellCount = 0;
            entry->textCellCount = (u8) LayoutGlyphCells(entry->textCells, g_activeStockedItemTable[i].desc, 0x40, 0x17c);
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
        hand->flags &= ~0x60000000; /* dead: fully overwritten by the next line */
        hand->flags = 0x18000040;
        hand->scale.z = 15.0f;
        hand->scale.y = 15.0f;
        hand->scale.x = 15.0f;
    }
    catalog->field3D4 = 0.0f;
    catalog->field3D8 = 0.0f;
    catalog->field3DC = 0.0f;

    {
        SceneLight *light = AddSceneLight(g_scene->lights);

        if (light != NULL) {
            light->desc.type = LIGHT_CAMERA;
            light->desc.unk0C = 0xC0C0C0;
            *(u32 *) &light->desc.color = 0xFFFFFF00; /* white */
            light->desc.flags &= ~SCENE_LIGHT_ENABLED;
        }
        catalog->light = light;
    }
}
