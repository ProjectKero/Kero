#include <dolphin/types.h>
#include <stddef.h>

#include "game/SetAnimChannelNodeFlag.h"
#include "game/RenderSlotExtraData.h"
#include "game/Actor.h"
#include "game/ParseResourceBlobAndComputeBounds.h"
#include "game/ShapeRecord.h"

/**
 * @note Address: 0x8012C390
 * @note Size: 0x50
 * @note Match: 100%
 *
 * Shows or hides shape `index` of render slot `actor`'s model by clearing
 * or setting its SHAPE_RECORD_HIDDEN flag. Returns the shape, or NULL if
 * `index` is out of range. Callers pair it on two models to move a part
 * (shape 5) from one to the other, which is what `visible` is read as;
 * the flag's effect on drawing is not yet traced.
 */
ShapeRecord *SetAnimChannelNodeFlag(Actor *actor, s32 index, BOOL visible) {
    RenderSlotExtraData *extraData = actor->extraData;
    ParsedBlobHeader *model = extraData->link;
    ShapeRecord *shape;

    if (index < model->recordCount) {
        shape = model->recordTable[index];
        if (visible) {
            shape->flags &= ~SHAPE_RECORD_HIDDEN;
        } else {
            shape->flags |= SHAPE_RECORD_HIDDEN;
        }
    } else {
        shape = NULL;
    }
    return shape;
}
