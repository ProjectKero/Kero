#include <dolphin/types.h>
#include <game/ActorEventRecord.h>

/**
 * @note Address: 0x800285D0
 * @note Size: 0x3C
 *
 * True 100%. Reached only through g_actorInitValueHandlers. Forwards
 * g_actorManager's own +0x58 field (a pool/type id) plus `list[-1]` to
 * fn_800A62EC (the same spawn helper used by game/SpawnActorFromList.c),
 * passing g_actorManager itself as the 3rd arg; stores the returned actor
 * pointer into dest->result. Graduated out of the sweep pile - target
 * fn_800A62EC not independently landed.
 */
void MaybeForwardSpawnActorFromPool(ActorEventRecord *dest, s32 *list) {
    extern s32 fn_800A62EC(s32 a, s32 b, void *c);
    extern void *g_actorManager;

    dest->result = fn_800A62EC(*(s32 *) ((u8 *) g_actorManager + 0x58), list[-1], g_actorManager);
}
