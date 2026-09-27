#include <dolphin/types.h>
#include <string.h>
#include "game/SongBank.h"
#include "game/SoundBankState.h"

/**
 * @note Address: 0x800CD860
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * The music/song-bank table. See game/SongBank.h for the full writeup.
 */
void SetSongBankEntry(s32 index, s32 groupId, s32 songId, void *arrangement) {
    SongBankEntry *table = g_songBankState.songTable;
    SongBankEntry *entry = &table[index];

    entry->arrangement = arrangement;
    entry->groupId = groupId;
    entry->songId = songId;
}

/**
 * @note Address: 0x800CD884
 * @note Size: 0x13C
 * @note Match: 97.28% (fuzzy)
 *
 * First-time decompile (cross-checked via m2c - retail's own real 8x
 * unrolled `handle = -1` init loop reproduced here as a plain `for`, the
 * same "natural C loop, let -O4 do its own unrolling" convention used
 * throughout this project). See game/SongBank.h for the full writeup.
 *
 * UPDATE 2026-09-05: closed the previously-documented 252-vs-316-byte gap.
 * Ground truth (tools/elfutil.py raw_symbol_bytes/disasm on the real
 * retail object) shows the fill loop is genuinely MWCC's own automatic
 * "unroll an ascending counted loop by 8, with a 1-at-a-time remainder
 * loop" transform - not a manually-unrolled source, and not the separate
 * `for(count=N;--count;)` decrement-loop idiom used by game/MTRandom.c
 * (that idiom is for a compile-time-KNOWN trip count; here `count` is a
 * genuine runtime parameter, which is exactly the shape MWCC's automatic
 * unroller targets on its own with a plain ascending `for`). 2 real
 * structural gaps found and fixed, both by comparing raw instruction
 * addresses against the retail disasm word-for-word:
 * (1) Retail's compiled loop body re-reads `*tablePtr` (the table
 * pointer) fresh from g_songBankState.songTable before EVERY store, even within
 * the 8x-unrolled body - it never caches the pointer into a register
 * across the fill loop. The original `table = (SongBankEntry *)
 * *tablePtr;` local (used for both memset and the loop) let MWCC keep it
 * in a register the whole time instead - removing that cached local and
 * indexing through `*tablePtr` directly at each site (`((SongBankEntry *)
 * *tablePtr)[i].handle = -1;`) reproduces retail's real reload-per-store
 * shape exactly, closing the loop's own bytes to identical and getting
 * the file to its real 316-byte length (was 252).
 * (2) Retail computes `count * sizeof(SongBankEntry)` UNCONDITIONALLY at
 * function entry (before the `*tablePtr == NULL` check), not inside the
 * `if` block - confirmed by the `mulli` instruction's position relative
 * to the branch in the real disasm. Hoisting it into a `size` local
 * declared before the `if` (still computed speculatively even on the
 * already-initialized path, matching retail) fixed the position.
 * raw_bytes_match improved from 53 real word-diffs (wrong length, 252 vs
 * 316 bytes) to 3 - the loop and overall shape are now byte-identical;
 * the 3 remaining diffs are a pure register-order tie-break in the
 * function's first few instructions (retail computes the `size` multiply
 * directly into r3 - the alloc() call's argument register - then copies
 * it to the saved r29 to survive the call; this version's `size` local
 * gets homed to r29 first and copied to r3 at the call site instead,
 * likely because it's declared/used as a named local rather than
 * appearing as a raw call-argument expression). Tried and rejected:
 * inlining the multiply directly as `alloc()`'s argument (`alloc(size =
 * count * sizeof(SongBankEntry))`) to try to force the r3-first order -
 * this stopped the multiply from being hoisted above the null check at
 * all (regressed to 6 diffs), so the named-local-before-the-if form is
 * kept as the better of the two. Also tried: reordering the `size`/
 * `tablePtr` declarations, and swapping `size`'s type between `s32` and
 * `int` - neither changed the register order. Not chased further; a
 * genuine register/scheduling tie-break, not a structural gap.
 */
void InitSongBankTable(s32 count) {
    SongBankEntry **tablePtr = &g_songBankState.songTable;
    s32 size = count * sizeof(SongBankEntry);

    if (*tablePtr == NULL) {
        void *(*alloc)(s32) = (void *(*)(s32)) g_songBankState.allocFn;
        s32 i;

        *tablePtr = alloc(size);
        memset(*tablePtr, 0, size);

        for (i = 0; i < count; i++) {
            (*tablePtr)[i].handle = SND_SEQ_ERROR_ID;
        }
    }
}
