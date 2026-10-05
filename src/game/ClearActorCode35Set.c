#include <dolphin/types.h>
#include "game/ActorCode35ExtraData.h"
#include "game/ActorCode.h"
#include "game/InitActorCode35.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/ClearActorCode35Set.h"

/**
 * @note Address: 0x8008699C
 * @note Size: 0x5C
 * @note Match: 100.00% (fuzzy)
 *
 * Makes `actor` a code 0x35 actor (its extra data's +0x20 byte set to 3)
 * and registers it in g_actorCode35Set. Called by the OpInitActorCode35
 * script op.
 */
void InitActorCode35(Actor *actor) {
    InitCtxSubtypeAndAllocExtraData(actor, ACTOR_CODE_35);
    ((ActorCode35ExtraData *) actor->extraData)->state = 3;
    g_actorCode35Set.actors[g_actorCode35Set.count++] = actor;
}

/**
 * @note Address: 0x800869F8
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Empties g_actorCode35Set: count first, then the actor slots, then the
 * toggle, in retail's store order.
 */
void ClearActorCode35Set(void) {
    g_actorCode35Set.count = 0;
    g_actorCode35Set.actors[0] = NULL;
    g_actorCode35Set.actors[1] = NULL;
    g_actorCode35Set.actors[2] = NULL;
    g_actorCode35Set.actors[3] = NULL;
    g_actorCode35Set.actors[4] = NULL;
    g_actorCode35Set.toggle = 0;
}
