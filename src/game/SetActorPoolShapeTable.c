#include <dolphin/types.h>
#include "game/ActorPool.h"
#include "game/SetActorPoolShapeTable.h"

/**
 * @note Address: 0x8012C524
 * @note Size: 0x8
 * @note Match: 100% (fuzzy)
 *
 * Records the scene's shape table in the actor pool's header (InitScene).
 */
void SetActorPoolShapeTable(ActorPool *pool, struct ShapeTable *shapeTable) {
    pool->shapeTable = shapeTable;
}
