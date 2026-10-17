#include <stddef.h>

#include "game/DrawDepthSortedDraws.h"
#include "game/DrawDepthSortedDrawList.h"
#include "game/DepthSortedDrawList.h"
#include "game/Scene.h"

/**
 * @note Address: 0x8012DD0C
 * @note Size: 0x38
 * @note Match: 100%
 *
 * Draws `list` into `view` unless it is empty, starting with no model
 * matrix loaded.
 */
void DrawDepthSortedDrawList(SceneView *view, DepthSortedDrawList *list) {
    if (list->root != NULL) {
        view->lastDrawnNode = NULL;
        DrawDepthSortedDraws(view, list->root);
    }
}
