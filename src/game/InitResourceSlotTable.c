#include <dolphin/types.h>
#include "game/InitResourceSlotTable.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/GameHeap.h"

extern s32 lbl_8029BC50; /* a single DVD asset-table entry slot (a `char*` format-string address, forwarded verbatim to LoadDvdAssetEntry - see that header's own comment) - not otherwise referenced elsewhere yet */
extern void *lbl_8029C178; /* the loaded resource-descriptor blob itself - kept alive (never freed here) since every lbl_8029C17C slot's own +0 pointer points INTO it */
extern u8 *lbl_8029C17C; /* base of the 0xC-byte-stride array this function builds - see game/GetIndirectArrayField0x8.c's own extern */
extern s32 lbl_8029C180; /* cached slot count, read by fn_800B9AAC/fn_800B9AEC's own callers elsewhere */

/**
 * @note Address: 0x800B9B84
 * @note Size: 0x9C
 * @note Match: 100% (fuzzy)
 *
 * Loads a resource-descriptor blob (LoadDvdAssetEntry(&lbl_8029BC50,
 * &size)) shaped as a leading `s32 count` followed by `count` relative
 * `s32` offsets, then builds the shared 0xC-byte-stride slot array
 * (`lbl_8029C17C`, see game/fn_800B9AAC.c/game/fn_800B9AEC.c/game/
 * GetIndirectArrayField0x8.c's own real per-slot field derivation):
 * each slot's own +0x0 becomes `blob + offset[i]` (an absolute pointer
 * into the blob), +0x4 and +0x8 both start at the -1 "not yet loaded"
 * sentinel. Does nothing if the blob fails to load; frees the blob and
 * returns without building the table if the `count * 0xC`-byte
 * allocation fails.
 */
void InitResourceSlotTable(void) {
    s32 size;
    void *blob = LoadDvdAssetEntry(&lbl_8029BC50, &size);
    s32 count;
    u8 *slot;
    s32 i;

    if (blob == NULL) {
        return;
    }

    count = *(s32 *) blob;
    lbl_8029C180 = count;

    slot = (u8 *) GameHeapAlloc(count * 0xC);
    if (slot == NULL) {
        GameHeapFree(blob);
        return;
    }

    lbl_8029C178 = blob;
    lbl_8029C17C = slot;

    for (i = 0; i < lbl_8029C180; i++) {
        *(u8 **) slot = (u8 *) blob + *(s32 *) ((u8 *) blob + 4 + i * 4);
        *(s32 *) (slot + 4) = -1;
        *(s32 *) (slot + 8) = -1;
        slot += 0xC;
    }
}
