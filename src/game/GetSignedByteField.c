#include <dolphin/types.h>

/**
 * @note Address: 0x8006DC6C
 * @note Size: 0xC
 *
 * NonMatching: real logic 100% correct - retail loads and sign-extends
 * directly into r3 (lbz r3,2(r3); extsb r3,r3), this compile stages
 * through r0 (lbz r0,2(r3); extsb r3,r0) - a 2-instruction register
 * tie-break, not chased. Returns ctx's own +2 byte field, sign-
 * extended. 4 direct bl callers found, none yet identified. Real
 * struct/field names unconfirmed.
 */
s8 MaybeGetSignedByteField(void *ctx) {
    return (s8) *(u8 *) ((u8 *) ctx + 2);
}
