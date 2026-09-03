#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

extern s32 MaybeInterpolateEasedValue(void *ctx, f32 *out);

/**
 * @note Address: 0x8002D32C
 * @note Size: 0x24
 *
 * Batch-mined from g_actorInitValueHandlers. `dest` (K&R dead first
 * param) is never touched. `list[-2]`'s own `+0x68` is a flat pointer
 * array (same "channels" shape as game/ActorEventHandlerCluster_8002772C.c, though
 * this handler never broadcasts - only ever installs into a single
 * indexed slot); `list[-1]` selects which entry. Installs
 * MaybeInterpolateEasedValue's own address (game/InterpolateEasedValue.c
 * - previously noted there as "likely referenced only through a
 * function-pointer table", now confirmed to be exactly this table)
 * into the selected channel's own `+0x14` field, with no NULL check on
 * the channel pointer before writing. TRUE 100%, confirmed via
 * raw_bytes_match.
 */
void OpInstallEasedValueInterpolator(ActorEventRecord *dest, s32 *list) {
    void **channels = (void **) ((u8 *) ARG(s32, 2) + 0x68);
    void *target = channels[ARG(s32, 1)];

    *(void **) ((u8 *) target + 0x14) = (void *) MaybeInterpolateEasedValue;
}
