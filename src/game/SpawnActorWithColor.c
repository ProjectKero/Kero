#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern void Nop_800CBA50(f32 a);
extern s32 fn_800CBF34(s32 a, s32 b, s32 c, s32 d, f32 e);

/**
 * @note Address: 0x8002B028
 * @note Size: 0x5C
 *
 * Reached through g_actorInitValueHandlers (see game/ActorEventRecord.h) -
 * `dest`/`list` are the real record/argSlots pair, not independent
 * pointers, same convention as MaybeQueueActorSpawnA/B
 * (game/ActorSpawnQueue.c). `dest` IS used here - the spawn result is
 * stored into its own `result` field (+0x10), confirming `owner`/`dest`
 * really is the dispatching ActorEventRecord itself. Spawns via
 * fn_800CBF34 using 5 of `list`'s own argSlots (list[-6]/[-5]/[-3]/[-2]/
 * a float at [-4]), then calls the confirmed no-op Nop_800CBA50 with
 * another float slot ([-1]). 91.3% - the only diff is a pure
 * argument-load scheduling reorder (retail evaluates the float arg before
 * the last 2 int args; reordering the equivalent local-variable
 * computations here had no effect on the generated order) - not resolved.
 */
void MaybeSpawnActorWithColor(ActorEventRecord *dest, s32 *list) {
    s32 result = fn_800CBF34(list[-6], list[-5], list[-3], list[-2], *(f32 *) &list[-4]);

    Nop_800CBA50(*(f32 *) &list[-1]);
    dest->result = result;
}
