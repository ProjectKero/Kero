#include <dolphin/types.h>
#include "game/ActorEventRecord.h"
#include "game/MaybeCopyIndexedField0x2C.h"

/**
 * @note Address: 0x80135750
 * @note Size: 0x18
 * @note Match: 100% (fuzzy)
 *
 * Struct/field names unconfirmed. Reads an index from self+8, uses it
 * as a raw 4-byte offset from self (not self+8), and copies that
 * element's field at +0x2C into self+0x10 - expressed as a struct-array
 * subscript (index' = idx+11, remainder 0) per kero_indexed_load_store_plateau
 * to get retail's real immediate-offset (not lwzx) addressing.
 */
void MaybeCopyIndexedField0x2C(ActorEventRecord *self, void *stack) {
    s32 idx = *(s32 *) ((u8 *) self + 8);
    s32 *elems = (s32 *) self;
    *(s32 *) ((u8 *) self + 0x10) = elems[idx + 11];
}
