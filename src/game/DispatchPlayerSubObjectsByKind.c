#include <dolphin/types.h>
#include "game/GameState.h"
#include "game/DispatchPlayerSubObjectsByKind.h"
#include "game/fn_8008A5BC.h"
#include "game/ActorManager.h"
#include "game/PoolNodeList.h"

/* Real .sbss global holding a pointer to the level data blob - same
 * symbol game/fn_8008A5BC.c's own real callers (game/ChampionLevelState.c/
 * game/LevelStateExitAttractMode.c/game/StrokePlayLevelState.c) already
 * pass in as `ctx`, but this function's own real body independently
 * re-reads it via its own sda21 slot rather than through the incoming
 * parameter (confirmed via ground-truth disasm - `ctx` is provably dead,
 * overwritten before ever being read). */
extern void *g_levelData;

/**
 * @note Address: 0x8008A5BC
 * @note Size: 0x64
 * @note Match: 96.00% (fuzzy)
 *
 * Releases up to 4 pool nodes cached in `g_levelData`'s own +0x2A8..
 * +0x2B4 word array - the SAME per-player pointer array this file's
 * own DispatchPlayerSubObjectsByKind reads (confirmed sibling): for
 * each nonzero entry, calls
 * MaybeReleasePoolNode(g_actorManager->actorPool, entry, <unused>).
 * Neither of this function's own 2 formal parameters is actually read
 * (both `ctx`/`actorManager` are dead - confirmed via ground-truth
 * disasm, the body independently re-reads g_levelData/g_actorManager
 * via their own sda21 slots) - kept per the header's own already-
 * established signature, matching all 3 real callers' deliberate
 * (if unread) argument setup. Was previously unclaimed, address-
 * contiguous right before this file's own DispatchPlayerSubObjectsByKind.
 */
void fn_8008A5BC(void *ctx, s32 actorManager) {
    s32 i;

    for (i = 0; i < 4; i++) {
        void *node = *(void **) ((u8 *) g_levelData + 0x2A8 + i * 4);

        if (node != NULL) {
            MaybeReleasePoolNode((s32) g_actorManager->actorPool, node, NULL);
        }
    }
}

extern u8 lbl_8024FC50[0x50];

/**
 * @note Address: 0x8008A620
 * @note Size: 0x138
 * @note Match: 88.46% (fuzzy)
 *
 * Called from LevelStateUpdate.c as `DispatchPlayerSubObjectsByKind(ctx, g_actorManager)` -
 * `ctx` is confirmed genuinely unused (never read in the disasm, only `r4`/
 * `actorManager` is saved in the prologue). `actorManager` is really a
 * pointer value (dereferenced with `+0xC`), but kept as the existing `s32`
 * per project convention - `g_actorManager` itself is scattered-extern
 * declared as `s32` across ~31 call sites project-wide (a real but
 * out-of-scope cleanup, see kero_header_consolidation memory), so a `void*`
 * parameter here would need an explicit cast at every one of those callers
 * instead of just this function's own body.
 *
 * For each of the 4 fixed slots in `g_levelData`'s own +0x2A8 per-player
 * pointer array, skips a NULL slot or one whose own +0x10 bit 0x40 is set,
 * then - for each of that player's own 4 sub-object pointers (+0x68/+0x6C/
 * +0x70/+0x74) that's non-NULL - reads a `u16 @+0xC` "kind" field from the
 * sub-object and indirectly calls `lbl_8024FC50[kind]` (the same real
 * function-pointer dispatch table already reverse-engineered from THIS
 * exact call site's own disasm - see that table's own comment in
 * game/sweep_data/sweep_data_8024B138.c) as `handler(actorManager->0xC,
 * subObject)`. Kept as an opaque byte array + raw indexed call (matching
 * the table's own existing declaration) rather than redeclaring a
 * conflicting struct type across translation units - none of the 20
 * possible callee targets are independently landed/confirmed for this
 * exact 2-arg call shape yet.
 *
 * Confirmed via m2c + full ground-truth disasm cross-check
 * (build/GKREB2/asm/auto_01_8008A4F8_text.s) - every field offset/loop
 * bound/call arg verified. NonMatching, 88.46% fuzzy match - each of the 4
 * identical dispatch blocks has the same small register-tiebreak (retail
 * keeps the sub-object pointer in r5 and the table base in r3 through the
 * indexed load, this compiles with them swapped) plus a scheduling
 * difference in when `actorManager->0xC` is loaded relative to the
 * indirect-call setup; tried both an inlined single-expression call and
 * reordering reads, neither improved it - not chased further.
 */
void DispatchPlayerSubObjectsByKind(void *ctx, s32 actorManager) {
    s32 i;
    void *player;
    void *sub;
    s32 kind;
    void (*handler)(s32, void *);

    for (i = 0; i < 4; i++) {
        player = *(void **) ((u8 *) g_levelData + 0x2A8 + i * 4);
        if (player != NULL && (*(u32 *) ((u8 *) player + 0x10) & 0x40) == 0) {
            sub = *(void **) ((u8 *) player + 0x68);
            if (sub != NULL) {
                kind = *(u16 *) ((u8 *) sub + 0xC);
                handler = *(void (**)(s32, void *)) (lbl_8024FC50 + kind * 4);
                handler(*(s32 *) ((u8 *) actorManager + 0xC), player);
            }
            sub = *(void **) ((u8 *) player + 0x6C);
            if (sub != NULL) {
                kind = *(u16 *) ((u8 *) sub + 0xC);
                handler = *(void (**)(s32, void *)) (lbl_8024FC50 + kind * 4);
                handler(*(s32 *) ((u8 *) actorManager + 0xC), player);
            }
            sub = *(void **) ((u8 *) player + 0x70);
            if (sub != NULL) {
                kind = *(u16 *) ((u8 *) sub + 0xC);
                handler = *(void (**)(s32, void *)) (lbl_8024FC50 + kind * 4);
                handler(*(s32 *) ((u8 *) actorManager + 0xC), player);
            }
            sub = *(void **) ((u8 *) player + 0x74);
            if (sub != NULL) {
                kind = *(u16 *) ((u8 *) sub + 0xC);
                handler = *(void (**)(s32, void *)) (lbl_8024FC50 + kind * 4);
                handler(*(s32 *) ((u8 *) actorManager + 0xC), player);
            }
        }
    }
}
