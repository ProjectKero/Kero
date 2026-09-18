#include <dolphin/types.h>
#include <game/GameState.h>

/**
 * @note Address: 0x800063F8
 * @note Size: 0x1C
 * @note Match: 80.71% (fuzzy)
 *
 * NonMatching: real logic 100% correct (confirmed via ground-truth
 * disasm) - unusually, retail itself uses indexed `stbx` here (keeping
 * the base pointer and computed byte offset in separate registers
 * through to the store), while every source form tried (combined
 * expression, struct-array subscript per kero_indexed_load_store_plateau's
 * fix) compiles to a plain immediate-offset `stb` instead - the
 * opposite direction of that plateau. Not chased further. No incoming
 * event args - reads the "current player index" byte at
 * g_levelData+0xE, then sets that player record's own +0x92 byte flag
 * (per-player records are 0xA0 bytes each, per game/GameState.h's
 * g_levelData documentation).
 */
void MaybeSetCurrentSlotFlag0x92(void) {
    u8 *base = g_levelData;
    s32 index = base[0xE];
    base[index * 0xA0 + 0x92] = 1;
}
