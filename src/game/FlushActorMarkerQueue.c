#include <dolphin/types.h>
#include "game/PsVec.h"
#include "game/ActorMarkerQueue.h"
#include "game/GetTextureCacheSlot.h"
#include "game/RenderPipelineState.h"
#include "game/IndexedElementArray.h"
#include "game/DrawEngineFlush.h"
#include "game/DrawActorMarkerGeometry.h"
#include "game/GetIndirectArrayField0x8.h"
#include "game/fn_800B9AAC.h"
#include "game/fn_800B9AEC.h"
#include "game/Scene.h"

extern const f32 lbl_8029ED20;

/**
 * @note Address: 0x800ADFC4
 * @note Size: 0x1C0
 *
 * Takes `queue` = g_scene->0x64 (the AllocActorMarkerQueue-allocated
 * descriptor block). Both `bl` callers load `r3 = *(mgr + 0x64)` right
 * before the call, and `record.unk8`'s -1 sentinel and `count` are the
 * fields ResetActorMarkerQueue resets.
 *
 * If the queue holds nodes:
 * 1. Lazily allocates the IndexedElementArray at `vertexArray`
 *    (`CreateIndexedElementArray(4, 0x200, 0x100)`; freed by
 *    ResetActorMarkerQueue).
 * 2. Ensures message-texture resource slot 7 is loaded
 *    (`fn_800B9AEC(7)` / `fn_800B9AAC(7)`).
 * 3. While `record.unk8` still holds the -1 sentinel, caches the
 *    texture-cache slot's item index into it via
 *    `GetTextureCacheSlot(texBindingCache, GetIndirectArrayField0x8(7))`.
 * 4. Resets the embedded render list via `fn_8013069C`.
 * 5. Walks the queued node pointers at +0x58, picking a per-node
 *    `scale`:
 *    - kind 3 or 12 with `node->unk10 & 3` of 2 or 3: the scene shape
 *      table entry's +0x1C float.
 *    - kind 3 or 12 otherwise: the largest component of the node's
 *      +0x2C minus +0x20 extent, times lbl_8029ED20.
 *    - kind 4: `node->unk74->unk80`.
 *    - any other kind: `scale` keeps its previous value (retail reads it
 *      uninitialized for a leading entry of that kind too).
 *    then draws the node via DrawActorMarkerGeometry(vertexArray, node,
 *    scale).
 */
void FlushActorMarkerQueue(ActorMarkerQueue *queue) {
    f32 scale;

    if (queue->count != 0) {
        void *base;
        u8 *walk;
        s32 i;

        if (queue->vertexArray == NULL) {
            queue->vertexArray = CreateIndexedElementArray(4, 0x200, 0x100);
        }

        if (fn_800B9AEC(7) == 0) {
            fn_800B9AAC(7);
        }

        if (queue->record.unk8 < 0) {
            DrawItemList *list;

            base = g_renderState.texBindingCache;
            list = GetTextureCacheSlot(base, GetIndirectArrayField0x8(7));

            queue->record.unk8 = list->items->unk8;
        }

        fn_8013069C(&queue->list);

        walk = (u8 *) queue;
        for (i = 0; i < queue->count; i++) {
            u8 *node = *(u8 **) (walk + 0x58);
            u8 kind = node[0x16];

            switch (kind) {
            case 3:
            case 0xC: {
                switch (*(s32 *) (node + 0x10) & 3) {
                case 2:
                case 3: {
                    u16 shapeIndex = *(u16 *) (node + 0x14);
                    void *shape = g_scene->shapeTable->entries[shapeIndex].shape;

                    scale = *(f32 *) ((u8 *) shape + 0x1C);
                    break;
                }
                default: {
                    Vec size;

                    SubVec(&size, (Vec *) (node + 0x2C), (Vec *) (node + 0x20));
                    scale = size.x > size.y ? size.x : size.y;
                    if (scale < size.z) {
                        scale = size.z;
                    }
                    scale *= lbl_8029ED20;
                    break;
                }
                }
                break;
            }
            case 4:
                scale = *(f32 *) (*(u8 **) (node + 0x74) + 0x80);
                break;
            }

            DrawActorMarkerGeometry(queue->vertexArray, node, scale);
            walk += 4;
        }
    }
}
