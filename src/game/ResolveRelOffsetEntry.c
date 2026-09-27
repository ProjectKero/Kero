#include <dolphin/types.h>
#include "game/ResolveRelOffsetEntry.h"

/**
 * @note Address: 0x80135074
 * @note Size: 0x14
 * @note Match: 100% (fuzzy)
 *
 * Resolves entry `index` of `owner`'s relative-offset table (the
 * pointer at `owner` +0x8, a list of signed 4-byte offsets from the
 * table's own base) into an address. Records such as spawn templates
 * and curve channels start with a 4-byte header, so their callers take
 * `+ 4` to reach the payload; message text is used from the entry itself.
 */
void *ResolveRelOffsetEntry(void *owner, s32 index) {
    u8 *table = *(u8 **) ((u8 *) owner + 8);
    return table + *(s32 *) (table + index * 4);
}
