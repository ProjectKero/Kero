#include <dolphin/types.h>
#include "game/SetActorExtraDataByteField0x23AndSubState.h"
#include "game/Actor.h"

/**
 * @note Address: 0x8007D300
 * @note Size: 0x24
 * @note Match: 86.67% (fuzzy)
 *
 * First-time decompile of a previously fully-unclaimed gap, sitting
 * between game/GetActorExtraDataFloatField0x2C.c and
 * game/GetActorSubStateFlagByte.c - both of which already establish
 * `actor+0x74` as the real "extra data" substructure pointer this file
 * also uses. Stores `value`'s low byte into that substruct's own +0x23
 * field; only when `value == 1` does it ALSO merge the constant 13
 * (0xD) into the low 6 bits of the actor's own +0x1B byte (clearing the
 * field first via `& ~0x3F`) - the exact same 6-bit-subtype-field idiom
 * game/fn_8008CAB0.c's own body already uses for the same `actor+0x1B`
 * byte (there merging the constant 2 instead). Real struct/field names
 * and this function's own real role/callers unconfirmed.
 *
 * NonMatching: real logic 100% confirmed. Remaining 2/9 real word diffs
 * are the exact same confirmed -O4 constant-fold tie
 * game/fn_8008CAB0.c's own comment already documents for this identical
 * `actor+0x1B` bitfield-merge idiom: retail reuses a real `li r4,0xD` /
 * `rlwimi` register-merge, MWCC here always constant-folds the literal
 * into a `clrrwi`+`ori` immediate sequence instead - tried a named local
 * (both function-scope and block-scope) for the constant, neither moved
 * it - not fixable by source rephrasing (matches that file's own
 * already-tried conclusion).
 */
void SetActorExtraDataByteField0x23AndSubState(void *actor, s32 value) {
    void *extraData = ((Actor *) actor)->extraData;

    *(u8 *) ((u8 *) extraData + 0x23) = (u8) value;
    if (value != 1) {
        return;
    }
    *(u8 *) ((u8 *) actor + 0x1B) = (*(u8 *) ((u8 *) actor + 0x1B) & ~0x3F) | 0xD;
}
