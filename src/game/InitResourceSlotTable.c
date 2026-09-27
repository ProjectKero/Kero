#include <dolphin/types.h>
#include "game/DvdAssetPaths.h"
#include "game/InitResourceSlotTable.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/GameHeap.h"
#include "game/GetIndirectArrayField0x8.h"

extern void *lbl_8029C178; /* the loaded resource-descriptor blob itself - kept alive (never freed here) since every g_resourceSlotTable slot's own +0 pointer points INTO it */
extern s32 lbl_8029C180; /* cached slot count, read by fn_800B9AAC/fn_800B9AEC's own callers elsewhere */

/**
 * @note Address: 0x800B9B84
 * @note Size: 0x9C
 * @note Match: 100% (fuzzy)
 *
 * Loads a resource-descriptor blob (LoadDvdAssetEntry(&g_commTexCatPath,
 * &size)) shaped as a leading `s32 count` followed by `count` relative
 * `s32` offsets, then builds g_resourceSlotTable from it: each entry's
 * image is `blob + offset[i]`, unloaded and unbound. Does nothing if the
 * blob fails to load; frees the blob and returns without building the
 * table if the allocation fails.
 */
void InitResourceSlotTable(void) {
    s32 size;
    void *blob = LoadDvdAssetEntry(&g_commTexCatPath, &size);
    s32 count;
    TextureCacheEntry *slot;
    s32 i;

    if (blob == NULL) {
        return;
    }

    count = *(s32 *) blob;
    lbl_8029C180 = count;

    slot = GameHeapAlloc(count * sizeof(TextureCacheEntry));
    if (slot == NULL) {
        GameHeapFree(blob);
        return;
    }

    lbl_8029C178 = blob;
    g_resourceSlotTable = slot;

    for (i = 0; i < lbl_8029C180; i++) {
        slot->image = (TexImageDesc *) ((u8 *) blob + ((s32 *) blob)[i + 1]);
        slot->handle = -1;
        slot->boundIndex = -1;
        slot++;
    }
}
