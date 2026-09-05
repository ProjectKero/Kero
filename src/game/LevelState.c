#include <dolphin/types.h>
#include <string.h>
#include "game/game.h"
#include "game/GameState.h"
#include "game/GameHeap.h"
#include "game/Message.h"
#include "game/SaveSlotState.h"
#include "game/GetStride0xCArrayElementAddress.h"
#include "game/WorkerThread.h"
#include "game/LoadDvdAssetEntry.h"
#include "game/fn_800A4AD8.h"
#include "game/MaybeResetActorManager.h"
#include "game/fn_800BB260.h"
#include "game/fn_800BC7EC.h"
#include "game/SetTaskManagerSlot.h"

/* fn_800A0C2C/fn_800A0BF0 are now IDENTIFIED (game/WorkerThread.c:
 * MaybeCreateWorkerThread/MaybeResumeWorkerThread) - real signatures are
 * `void *MaybeCreateWorkerThread(s32 arg)` and
 * `s32 MaybeResumeWorkerThread(void *ctx)`, declared via the real shared
 * game/WorkerThread.h header (included above) rather than a local extern.
 * SetDvdReadMode/SetSyncDvdRead are likewise declared via game/game.h
 * (also included above) rather than local externs. */
#include "game/fn_801400A0.h"

/* CONFIRMED via direct DOL byte read (.data:0x80167518, 7 consecutive
 * big-endian u32 words): {0x8014395c, 0x8014396c, 0x8014397c, 0x8014398c,
 * 0x8014399c, 0x0, 0x801439ac} - 6 real pointers into the same
 * 0x80143xxx code/data region as lbl_80143650/lbl_80143660's rects, plus
 * one NULL slot (index 5). g_levelAssetTable (lbl_80167448, read the same
 * way) is ALSO an array of pointers into that same address range - so
 * this is structurally the SAME kind of pointer table as its immediate
 * predecessor, just a smaller 7-entry extension covering the special-case
 * courses (0x1C/0x1D) plus one fallback slot (index 6), not a plain s32
 * value table. Real per-entry MEANING (what each pointer's target struct
 * represents) still isn't independently confirmed - LoadDvdAssetEntry
 * (was fn_800A1044) itself never dereferences the pointer it's given
 * directly; it just forwards it unread to fn_8012E70C as that function's
 * own `desc` argument (which DOES dereference it, one level down, to
 * build a filename - see game/LoadDvdAssetEntry.c and game/fn_8012E70C.c),
 * so this table's own per-entry layout still isn't pinned down by this
 * call alone. */
extern s32 lbl_80167518[7];
extern u8 lbl_80262520[0xA0]; /* the shared progress-bar widget struct - see game/GameBoot.c's own use of it */
extern s32 g_textClearColor;
extern s32 g_actorManager;
extern s8 g_frameTimeNeedsReset;
extern f32 lbl_8029C8C8;
extern f32 lbl_8029C8DC;
extern s32 lbl_80143650[4]; /* a real rect (matches the shape fn_801400A0 expects) */
extern s32 lbl_80143660[4]; /* a second real rect, same shape */

/**
 * @note Address: 0x8000D284
 * @note Size: 0x240
 *
 * Game state 2 (Champion mode)'s `init` - confirmed via disasm/m2c: does
 * generic per-level-entry cleanup (`ResetFontAtlases`, 2 still-unnamed
 * cleanup calls), allocates the 0x86B0-byte `g_levelData` blob and zeroes
 * it, copies 2 bytes out of `g_levelTransitionParams` (course/player
 * selection from the previous menu) into it, and resolves the selected
 * course's real state via `fn_800A4AD8`. Loads the course's DVD asset
 * via `LoadDvdAssetEntry` (now independently decompiled - see
 * game/LoadDvdAssetEntry.c) - if the just-selected course index (offset 0x85F0)
 * is 0x1C or 0x1D, index 0 or 4 of `lbl_80167518`'s own sub-table is
 * used instead of the direct linear mapping (a real special-case, not a
 * guess - confirmed by the 2 `cmpwi`+`beq` checks in the raw disasm) -
 * CONFIRMED 2026-09-05: course index 0x1D (29) is the game's tutorial
 * course (`g_levelAssetTable`/lbl_80167448 index 29 = "tutorial%s.db",
 * see game/ActorEventHandlerCluster_8002A358.c's own
 * `OpStartChampionOrStrokePlayPreset`, which is the only confirmed
 * source of courseIndex==29 anywhere in this project); 0x1C (28) is a
 * 2nd, still-unidentified special course whose own `g_levelAssetTable`
 * slot is NULL (no DVD content of its own - background-only), and
 * if that load fails, falls back to `lbl_80167518[6]` unconditionally
 * (matches retail's real fallthrough, not modeled as a loop). Also sets
 * `SetDvdReadMode`/`SetSyncDvdRead` around the load, and finishes by
 * setting up the shared progress-bar widget (`lbl_80262520`, the SAME
 * one `game/GameBoot.c`'s own boot sequence uses) via `fn_801400A0` with
 * 2 real rect constants (`lbl_80143650`/`lbl_80143660`).
 *
 * UPDATED 2026-09-05: closed both structural gaps this comment used to
 * describe as "not yet seriously attempted." (1) Retail's dynamic-
 * stack-alignment prologue (`clrlwi`/`subfic`/`stwux`) is now reproduced
 * exactly: this project's established `__attribute__((aligned(16)))`-
 * local convention (see e.g. game/DrawItemListSetup.c) applies here too
 * - `rectA`/`rectB` below are real 16-byte-aligned stack locals, and
 * declaring them forces MWCC to emit the same dynamic realignment
 * retail has, byte-for-byte through the whole prologue (`clrlwi r11,r1,
 * 0x1c` / `subfic r11,r11,-0x50` / `stwux r1,r1,r11` / `mflr` / both
 * `stw`s). (2) The "un-reproduced rect stack-copies" are now real: retail
 * copies each of `lbl_80143650`/`lbl_80143660`'s 4 words onto its own
 * stack (at `r1+0x30`/`r1+0x20`) via plain word loads/stores - calling
 * `memcpy()` instead compiled to real `bl memcpy` calls (wrong shape);
 * writing it as 8 explicit `rectN[i] = lbl_..[i];` word assignments (in
 * `rectB` before `rectA` - matches retail's own load/store interleaving,
 * confirmed by trying both orders) gets MWCC to inline the copy as
 * loads/stores and reuse the SAME loaded registers for the `a`/`b`/`c`/`d`
 * call arguments below (`lbl_80143660[2]`/`[1]`/`[0]`/itself) exactly like
 * retail's real register-starved reuse. `fn_801400A0` is now called with
 * the local stack copies (`rectA`/`rectB`) as the 3rd/4th args, not the
 * raw globals. raw_bytes_match improved from 125/154 to 78/144 words
 * differing (object size now matches retail exactly, 576 bytes both
 * sides - it no longer even reports a length mismatch).
 *
 * The remaining 78-word gap is TWO newly-exposed, smaller, and DIFFERENT
 * residuals from the ones above (both real attempts, both reverted after
 * verifying no improvement):
 * (a) retail's `if (ctx[0]==8) {...}`/`if (ctx[0]==9) {...}` pair
 * compiles as a single combined `cmpwi r0,9`/`cmpwi r0,8` dispatch that
 * jumps DIRECTLY into the 2nd block's body when `ctx[0]` was already 9 on
 * entry (skipping a redundant re-test) - tried restructuring the source
 * with an explicit `goto` (checking `==9` first, falling into a shared
 * label placed right after `ctx[0] = 9;`) to force that exact control
 * flow; this changed the emitted instruction COUNT (not just order),
 * reintroducing the whole-function 4-byte size mismatch and regressing
 * to 80 diffs - reverted, kept as plain sequential `if`s.
 * (b) `tableIndex` lands in `r0` in retail vs `r4` here (tried swapping
 * local declaration order with `courseIndex` - no effect, still 78), and
 * retail's rect-copy tail uses only plain `lwz`/`stw`, while this compile
 * opportunistically emits one `lwzu` (load-with-update) for `rectA`'s
 * sequential reads (tried filling `rectA` in descending index order to
 * disrupt the auto-increment recognition - regressed to 89 diffs,
 * reverted). Both (a) and (b) are genuine register/instruction-selection
 * tie-breaks, not logic errors.
 *
 * UPDATED 2026-09-05: ran the decomp-permuter scoped to just this
 * function (isolated single-function base.c, real GC/2.7 flags incl.
 * `-use_lmw_stmw on`/`-lang=c` cross-checked against `ninja -t commands`)
 * for 85,000+ iterations (`-j 8 --better-only --stop-on-zero`, well past
 * this project's 5,000-10,000-iteration minimum) - never found a
 * score-0 (perfect) candidate, confirmed via `tools/elfutil.py
 * permcheck`. It DID find several lower-scored "better" candidates
 * (down to base score 2980 -> 2185), but every one was manually
 * verified to be a false positive of the difflib-based text-similarity
 * scorer (see kero_permuter_playbook memory), not a real improvement:
 * the best (2185) silently DELETES the `if (ctx[0] == 9)` guard around
 * the fallback `LoadDvdAssetEntry` call (a genuine logic bug, not a
 * tie-break), and the next-best (2440) moves one of the two `sp10 = 0;`
 * initializations into only the `courseIndex == 0x1C` sub-branch,
 * changing behavior for the `0x1D`/default cases. Both rejected.
 * Genuine plateau: (a)/(b) above remain the accepted residual class,
 * same as this project's other documented register-allocation/
 * instruction-selection tie-breaks (see kero_register_tiebreak_playbook
 * memory) - not chased further.
 *
 * UPDATED 2026-09-04: this comment's "several still-unnamed callees"
 * list was stale - re-checked every one against configure.py's own
 * Object() entries: `MaybeResetActorManager` (was fn_800AD6DC) and
 * `fn_800B9B10` (now `GetStride0xCArrayElementAddress`, Matching) both
 * already had real Object()s; `fn_800A4AD8` is `AllocScaleRecord`
 * (Matching); `fn_800A0C2C`/`fn_800A0BF0` are `MaybeCreateWorkerThread`/
 * `MaybeResumeWorkerThread` (game/WorkerThread.c, both Matching - this
 * file previously called them via 2 stale placeholder-named local
 * headers instead of the real shared one, a real latent link-time bug
 * masked only by this file's own NonMatching status; fixed 2026-09-04)
 * - only `fn_80136160` was genuinely still a bare extern with
 * no Object() of its own; now decompiled as `MaybeSetTaskManagerSlot`
 * (see game/SetTaskManagerSlot.c, which also covers its 2 address-
 * contiguous blob-mates `MaybeGetTaskManagerSlotId`/
 * `MaybeFreeTaskFromPool`). No remaining bare-extern callees in this
 * function.
 */
void MaybeInitLevelState(void) {
    u8 *ctx;
    s32 courseIndex;
    s32 tableIndex;
    s32 sp10;
    s32 rectA[4] __attribute__((aligned(16)));
    s32 rectB[4] __attribute__((aligned(16)));

    MaybeResetActorManager((void *) g_actorManager);
    MaybeSetTaskManagerSlot(0, (void *) fn_800B9B10(1));
    ResetFontAtlases();
    fn_800BB260();
    fn_800BC7EC();

    ctx = (u8 *) GameHeapAlloc(0x86B0);
    g_levelData = ctx;
    memset(ctx, 0, 0x86B0);

    ctx[0] = 0;
    ctx[0x85F0] = g_levelTransitionParams[1];
    ctx[0x85F1] = g_levelTransitionParams[0];
    *(s32 *) (ctx + 0x85F4) = fn_800A4AD8(ctx + 0x10000, g_levelTransitionParams);

    if (ctx[0x85F1] == 1 && *(u8 *) ((u8 *) g_currentSaveSlot + 0x41) == 0) {
        ctx[0] = 8;
    } else {
        ctx[0] = 9;
    }

    SetDvdReadMode(1);

    if (ctx[0] == 8) {
        /* Real disasm re-reads g_levelData fresh here rather than reusing
         * the local `ctx` - the "don't cache a nested pointer field" tell
         * recurring elsewhere in this project. */
        courseIndex = ((u8 *) g_levelData)[0x85F0];
        if (courseIndex == 0x1D) {
            tableIndex = 0;
        } else if (courseIndex == 0x1C) {
            tableIndex = 4;
        } else {
            tableIndex = (courseIndex - 8) / 4;
        }

        sp10 = 0;
        *(u32 *) (ctx + 0x5F0) = (u32) LoadDvdAssetEntry(&lbl_80167518[tableIndex], &sp10);
        if (*(u32 *) (ctx + 0x5F0) == 0) {
            ctx[0] = 9;
        }
    }

    if (ctx[0] == 9) {
        sp10 = 0;
        *(u32 *) (ctx + 0x5F0) = (u32) LoadDvdAssetEntry(&lbl_80167518[6], &sp10);
    }

    SetSyncDvdRead();
    *(s32 *) (ctx + 0x2B8) = (s32) MaybeCreateWorkerThread((s32) ctx);
    MaybeResumeWorkerThread(ctx);

    rectB[0] = lbl_80143660[0];
    rectB[1] = lbl_80143660[1];
    rectB[2] = lbl_80143660[2];
    rectB[3] = lbl_80143660[3];
    rectA[0] = lbl_80143650[0];
    rectA[1] = lbl_80143650[1];
    rectA[2] = lbl_80143650[2];
    rectA[3] = lbl_80143650[3];
    fn_801400A0(lbl_80262520, 1, rectA, rectB,
                lbl_80143660[2], lbl_80143660[1], lbl_80143660[0],
                lbl_80143660, lbl_8029C8DC, lbl_8029C8C8);

    g_textClearColor = 0;
    lbl_80262520[3] |= 1;
    g_frameTimeNeedsReset = 1;
}
