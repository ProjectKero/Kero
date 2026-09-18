#include <dolphin/types.h>
#include "game/LookupOptionalOutParamTable.h"


/**
 * @note Address: 0x8011E050
 * @note Size: 0x24
 * @note Match: 100%
 *
 * Confirmed via ground-truth disasm. A transparent forwarding wrapper:
 * `index` passes straight through untouched (retail never sets up r3
 * itself), calling LookupOptionalOutParamTable(index, NULL) - LookupOptionalOutParamTable (still
 * auto-blob passthrough, not independently landed) is a 16-byte-stride
 * table lookup that optionally writes one field through its 2nd
 * (pointer) argument when non-NULL and always returns another field;
 * this wrapper only wants the return value, discarding the optional
 * out-write. Only one direct `bl` caller found (0x8010A860), not yet
 * identified.
 */
s32 MaybeGetTableFieldOnly(s32 index) {
    return LookupOptionalOutParamTable(index, NULL);
}
