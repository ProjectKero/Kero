#include <dolphin/types.h>

extern s32 fn_8011ECD4(s32 index, s32 *out);

/**
 * @note Address: 0x8011E050
 * @note Size: 0x24
 *
 * Confirmed via ground-truth disasm. A transparent forwarding wrapper:
 * `index` passes straight through untouched (retail never sets up r3
 * itself), calling fn_8011ECD4(index, NULL) - fn_8011ECD4 (still
 * auto-blob passthrough, not independently landed) is a 16-byte-stride
 * table lookup that optionally writes one field through its 2nd
 * (pointer) argument when non-NULL and always returns another field;
 * this wrapper only wants the return value, discarding the optional
 * out-write. Only one direct `bl` caller found (0x8010A860), not yet
 * identified.
 */
s32 MaybeGetTableFieldOnly(s32 index) {
    return fn_8011ECD4(index, NULL);
}
