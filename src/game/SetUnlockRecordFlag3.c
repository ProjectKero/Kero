#include <dolphin/types.h>

extern u8 *g_soundEngineState;

/**
 * @note Address: 0x8002A984
 * @note Size: 0x18
 *
 * true 100% - a single combined array-subscript expression on the
 * original pointer avoids the indexed_load_store_plateau codegen
 * (splitting into an intermediate `elem` pointer first does NOT work -
 * confirmed). Real first arg (r3) is dead - sets
 * `*(g_soundEngineState + end[-4])`'s own +9 byte to the constant 3. Same
 * g_soundEngineState global as game/GetSoundEngineField.c/ApplyUnlockMask.c,
 * but indexed dynamically here rather than at a fixed offset. Part of
 * a pair with MaybeSetUnlockRecordFlag1 (game/SetUnlockRecordFlag1.c).
 * No direct bl callers found - likely function-pointer-table
 * referenced. Real struct/field names unconfirmed.
 */
void MaybeSetUnlockRecordFlag3(s32 unused, u8 *end) {
    g_soundEngineState[*(s32 *) (end - 4) + 9] = 3;
}

/**
 * @note Address: 0x8002A99C
 * @note Size: 0x18
 *
 * true 100% - same fix as MaybeSetUnlockRecordFlag3 (single combined
 * array-subscript expression on the original pointer). Byte-identical
 * shape to MaybeSetUnlockRecordFlag3 (game/SetUnlockRecordFlag3.c),
 * writing the constant 1 instead of 3.
 */
void MaybeSetUnlockRecordFlag1(s32 unused, u8 *end) {
    g_soundEngineState[*(s32 *) (end - 4) + 9] = 1;
}
