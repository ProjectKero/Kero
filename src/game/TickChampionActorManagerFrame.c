#include <dolphin/types.h>
#include "game/TickChampionActorManagerFrame.h"
#include "game/UpdateActorEventRecords.h"
#include "game/fn_800CBD58.h"
#include "game/fn_800A6118.h"
#include "game/RunPerPlayerTypeDispatchLoop.h"

/* real signature, game/ActorInitValueSecondHopTargets.c */
extern void fn_80022718(s32 actorManager);

/**
 * @note Address: 0x800AD144
 * @note Size: 0x80
 * @note Match: 99.69%
 *
 * Champion mode's actor-manager per-frame TICK helper (paired with the
 * "draw" sibling DrawChampionActorManagerFrame - both called back-to-back from
 * LevelStateUpdate.c's own per-frame update). Stores `dt` into
 * `actorManager+0x4`, accumulates it into a running total at
 * `actorManager+0x0`, clears `actorManager+0x28` (the same "node/scratch"
 * flag DrawChampionActorManagerFrame's own draw half reads), then - if `actorManager+0x44`
 * is set - forwards that field's own VALUE (not the actorManager pointer
 * itself) to the already-landed `UpdateActorEventRecords` as its real
 * `owner` argument (confirmed via ground-truth disasm: r3 is never
 * reloaded between the null check and the call, so the value already in
 * r3 - `actorManager->0x44` - is what gets passed). Always ticks
 * `fn_800CBD58` (real signature already landed, game/
 * ActorInitValueSecondHopTargets.c), conditionally `fn_80022718` if
 * `actorManager+0x10` is set, always `RunPerPlayerTypeDispatchLoop`, and finally
 * `fn_800A6118(actorManager->0x58, dt)`.
 *
 * Confirmed via m2c + full ground-truth disasm cross-check
 * (build/GKREB2/asm/auto_01_800AD144_text.s) - every field offset/call arg
 * matches exactly. NonMatching, 99.69% fuzzy match (report.json) after
 * fixing 2 real gaps found via rawdiff: the `owner != 0` check needs to be
 * an unsigned compare (retail's `cmplwi`, not a signed `cmpwi` - fixed by
 * typing `owner` as `u32`) and the earlier `s32 actorManager` param type
 * for `owner`'s source field. Sole remaining residual (2 raw words, offsets
 * +0x44/+0x48) is a pure register tie-break: retail loads the
 * `actorManager+0x10` flag into r4 (`lwz r4, 0x10(r31)` / `cmplwi r4, 0`),
 * our build loads it into r0 - every other instruction in the function is
 * byte-identical. Re-attempted 2026-09-10 with a real isolated permuter
 * scaffold (tools/permuter_new.py + tools/permuter_run.py, genetic/
 * population mode, -j 16): two separate ~8-9 minute runs (~118k combined
 * iterations) never produced a candidate below the base score of 10 (the
 * unmodified source's own score). Also manually tried the
 * register-tiebreak playbook's declaration-order/block-scoping levers
 * (naming the flag load as its own local, swapping its declaration order
 * against `owner`) - neither moved the allocator's choice. Confirmed
 * plateau; not chased further.
 */
void TickChampionActorManagerFrame(s32 actorManager, f32 dt) {
    u8 *am = (u8 *) actorManager;
    u32 owner;

    *(f32 *) (am + 4) = dt;
    *(f32 *) (am + 0) = *(f32 *) (am + 0) + dt;
    *(s32 *) (am + 0x28) = 0;

    owner = *(u32 *) (am + 0x44);
    if (owner != 0U) {
        UpdateActorEventRecords((void *) owner);
    }

    fn_800CBD58((void *) am);

    if (*(u32 *) (am + 0x10) != 0U) {
        fn_80022718(actorManager);
    }

    RunPerPlayerTypeDispatchLoop(actorManager);
    fn_800A6118(*(s32 *) (am + 0x58), *(f32 *) (am + 4));
}
