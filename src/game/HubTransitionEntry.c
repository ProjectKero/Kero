#include <dolphin/types.h>
#include "game/game.h"
#include "game/GameState.h"
#include "game/AmbientSoundChannel.h"
#include "game/fn_800A1044.h"

/* MaybeFlushMessageTextureCacheEntry's real signature is the 3-arg
 * (void *entry, s32 value, s32 flags) form (game/FlushMessageTextureCacheEntry.h)
 * - this file's own calls pass 4 distinct pieces (entry, srcPtr, size,
 * flags) instead, a 3rd inconsistent calling convention on top of the
 * 2 already documented as an unresolved oddity in that function's own
 * comment (raw_bytes_match 13/61, flagged there for a future pass).
 * Kept local rather than switching to the shared header. */
extern void MaybeFlushMessageTextureCacheEntry(void *entry, void *srcPtr, s32 size, s32 flags);

/* Real "title%s.cat" DVD-format-string slot (.sdata:0x8029BC58) - the 3rd
 * (index 2) of 12 consecutive 4-byte string-pointer slots at
 * .sdata:0x8029BC50-0x8029BC7C, confirmed via a raw pointer scan of the
 * retail DOL cross-checked against the real FST (orig/GKREB2/GKRE01.iso):
 * commtex%s.cat, gametex%s.cat, title%s.cat, modesel.cat, mapsel%s.cat,
 * awardtex%s.cat, loadtex%s.cat, savetex.cat, catapult.msf, gashpong.msf,
 * hand.msf, songs.pack (only this one slot renamed/claimed so far - the
 * other 11 are each independently referenced elsewhere in still-unported
 * code, left as lbl_8029BC5C.. for now). The retail disc's `title_en.cat`/
 * `title_sp.cat` (362KB/368KB) is the REAL missing title-screen asset this
 * project's title-screen investigation was looking for - see this
 * function's own comment below and kero_mainloop_exoskeleton memory. */
extern char *g_titleCatPath;

/* Real generic "load one DVD asset-table entry, LZ-decompress it, return
 * the decompressed buffer" loader - already confirmed/landed as a
 * dependency in game/LevelState.c (see that file's own comment for the
 * full disasm evidence, including the genuinely dead first argument: the
 * callee immediately clobbers it with fn_8012E70C's own return value
 * without ever reading it). Re-declared locally here rather than given a
 * shared header since every known caller project-wide still does the
 * same (game/LevelState.c only). `tableEntry` is the ADDRESS of a
 * `char*` slot (a format-string pointer) inside one of the game's DVD
 * asset-descriptor tables, not the string itself - see
 * g_levelAssetTable/g_titleCatPath's own comments. */

/* Real 4-argument call shape confirmed via THIS function's own disasm:
 * r3(entry)/r4(srcPtr)/r5(size)/r6(flags) are ALL populated at every one
 * of this function's 5 call sites, with no gaps - a 3rd, independent data
 * point beyond the 2 already-documented-as-inconsistent caller shapes in
 * game/FlushMessageTextureCacheEntry.c's own comment (that file's
 * canonical 3-arg `(entry, value, flags)` declaration matches neither this
 * shape nor its own 2 real Message.c callers, which use yet another
 * r4/r5-only shape skipping r3 entirely - a genuinely unresolved,
 * already-flagged ABI puzzle, not solved here). Declared function-local
 * (shadowing the canonical 3-arg extern) purely to reproduce THIS
 * function's own real register-per-argument shape, matching this
 * project's established convention for a locally-observed call
 * convention that conflicts with a shared declaration elsewhere (see
 * game/GameBoot.c's own FlushTextRingSegment1/2 shadow declarations). */

/**
 * @note Address: 0x80025874
 * @note Size: 0x128
 *
 * Phase 7 of g_hubTransitionHandlers (game/HubTransition.c) - the hub's
 * real "entry" phase, seeded as the very first phase by
 * MaybeInitLoadingScreenState. Confirmed via ground-truth disasm.
 *
 * THIS IS THE MISSING TITLE-SCREEN ASSET LOADER (see the long-open
 * "where's the title screen" investigation in kero_mainloop_exoskeleton
 * memory). It loads `title%s.cat` (via the same generic
 * SetDvdReadMode/fn_800A1044/SetAsyncDvdRead LZ-asset-load sequence used
 * throughout this project) and, if the load succeeds, splits the
 * decompressed archive into 5 sub-images by reading 6 consecutive u32
 * offsets packed at the start of the buffer (buf[1..6], i.e. a tiny
 * embedded "sub-resource directory" - each image is
 * `buf + offset[i]` .. `buf + offset[i+1]`) and registers each one into
 * the shared message-texture-cache system via 5 calls to
 * `MaybeFlushMessageTextureCacheEntry` (game/FlushMessageTextureCacheEntry.c),
 * targeting `item`'s own +0x60/+0x78/+0x84/+0x6c/+0x90 sub-fields (an
 * `item`-relative offset range disjoint from anything MainMenuState.c or
 * OptionsMenu.c currently claim, so likely a dedicated block of 5
 * texture-cache "entry" sub-structs embedded directly in the shared hub
 * `item` blob - real field names not yet given, not enough is independently
 * confirmed about their individual roles yet, e.g. which of the 5 is the
 * background vs the "PRESS START" graphic vs the Help overlay). The raw
 * decompressed buffer pointer is stashed at `item+0x9c` either way (even
 * on a failed load, where it's just NULL) - presumably read back later by
 * whatever draws the hub background each frame (not yet found/landed).
 *
 * This resolves (with real evidence, not just a renewed guess) the
 * standing ambiguity in game/HubTransition.c's own TITLE SCREEN note:
 * there is no separate g_gameStates entry or hub-transition phase that
 * itself IS a "title screen" - instead, this one-time entry phase
 * preloads a shared decoration/background texture set from title%s.cat
 * (confirmed for real: retail's DVD image ships title_en.cat/
 * title_sp.cat, 362KB/368KB) into the SAME shared hub `item` every later
 * phase reuses. UPDATE: game/SoundOptionsMenuDraw.c (phase 4's own draw
 * routine, landed separately) reads item+0x90's own +8 sub-field
 * (item+0x98) as a plain texture-cache index fed into BindTextTexture for
 * its OWN background - i.e. at least one of these 5 cached title%s.cat
 * images is reused by the Options menu too, not exclusive to a single
 * "title screen". This tempers the title-screen theory: these 5 slots
 * are better understood as a shared decoration/background texture set
 * used across MULTIPLE hub-phase screens (loading, main menu, Options,
 * ...), loaded once here rather than per-phase - which still explains why
 * no separate title-screen state/phase was ever found (its background is
 * just one particular use of this shared, already-loaded pool), but does
 * NOT independently confirm a still-unfound MainMenuState.c draw routine
 * uses these SPECIFIC slots for a "PRESS START"/Help-overlay graphic -
 * that remains unconfirmed. The real title-screen DRAW routine (whatever
 * shows the background the user remembers, live behind UpdateMainMenuState's
 * cursor) is still not independently found.
 *
 * After the load, picks the next phase by `g_prevGameStateIndex`: -1
 * (first boot) -> phase 0 (the loading sequence), 0x10 (Sudden Death) ->
 * phase 2 (skip straight to the post-confirm delay, i.e. resume in
 * progress), 0x13 (Hole Preview) -> phase 4 (Options, matching
 * game/OptionsMenu.c's own cross-confirmed reachability note), anything
 * else -> starts ambient channel 0 and enters phase 3 (the main menu).
 *
 * NonMatching, real logic/call-order/globals 100% confirmed via direct
 * disasm (not yet raw_bytes_match-diffed against retail bytes).
 */
s32 MaybeHubTransitionEntry(void *item) {
    s32 size;
    void *buf;

    SetDvdReadMode(1);
    buf = fn_800A1044(&g_titleCatPath, &size);
    SetAsyncDvdRead();

    if (buf != NULL) {
        u32 *offsets = (u32 *) buf;

        MaybeFlushMessageTextureCacheEntry((u8 *) item + 0x60,
            (u8 *) buf + offsets[1], offsets[2] - offsets[1], 0);
        MaybeFlushMessageTextureCacheEntry((u8 *) item + 0x78,
            (u8 *) buf + offsets[2], offsets[3] - offsets[2], 0x430);
        MaybeFlushMessageTextureCacheEntry((u8 *) item + 0x84,
            (u8 *) buf + offsets[3], offsets[4] - offsets[3], 0x430);
        MaybeFlushMessageTextureCacheEntry((u8 *) item + 0x6c,
            (u8 *) buf + offsets[4], offsets[5] - offsets[4], 0);
        MaybeFlushMessageTextureCacheEntry((u8 *) item + 0x90,
            (u8 *) buf + offsets[5], offsets[6] - offsets[5], 0x430);
    }

    *(void **) ((u8 *) item + 0x9c) = buf;

    if (g_prevGameStateIndex == -1) {
        return 0;
    } else if (g_prevGameStateIndex == GAME_STATE_SUDDEN_DEATH) {
        return 2;
    } else if (g_prevGameStateIndex == GAME_STATE_HOLE_PREVIEW) {
        return 4;
    } else {
        MaybeSetAmbientSoundChannel(0, 1);
        return 3;
    }
}
