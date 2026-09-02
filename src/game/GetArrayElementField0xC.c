#include <dolphin/types.h>

typedef struct {
    u8 pad[4];
    s32 field4;
} Elem;

/**
 * @note Address: 0x8012A4F8
 * @note Size: 0x10
 *
 * true 100% - re-derived as (index+1)'s own +4 field (base+index*8+0xC
 * == base+(index+1)*8+4) so a struct-array subscript can be used,
 * avoiding the indexed_load_store_plateau codegen. Returns the s32 at
 * `(base + index * 8)`'s own +0xC field - an accessor into an array of
 * 8-byte-stride elements. 7 direct bl callers found, widely scattered,
 * none yet identified. Real struct/field names unconfirmed.
 */
s32 MaybeGetArrayElementField0xC(u8 *base, s32 index) {
    Elem *elems = (Elem *) base;
    return elems[index + 1].field4;
}
