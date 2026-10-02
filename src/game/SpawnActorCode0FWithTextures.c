#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/Actor.h"
#include "game/DolphinRuntimeState.h"
#include "game/GetSceneTextureId.h"
#include "game/InvokeMarkerCallbackA.h"
#include "game/MTRandom.h"
#include "game/SpawnActorCode0FWithTextures.h"
#include "game/ActorCode0FExtraData.h"
#include "game/SpawnActorCode0F.h"

extern const f32 lbl_8029D358;

/**
 * @note Address: 0x80042F1C
 * @note Size: 0xE4
 * @note Match: 100.00% (fuzzy)
 *
 * Makes the actor SpawnActorCode0F(2, ...) builds for `owner` and reads three
 * render-slot handles from `handles` (their shape indices, +0x14) into its
 * extra data as texture ids (+0x30, +0x32, +0x34), plus a random 0 to 2 at
 * +0x38; the actor takes the first handle's shape index as its own +0x14.
 * Plays sound 0x163 at the owner's position and returns the actor. Real
 * struct names past the offsets used here are unconfirmed - kept as raw
 * offset casts.
 *
 * NonMatching: instruction order of the call setup only (retail moves `handles`
 * to its saved register before loading the call's arguments).
 */
Actor *SpawnActorCode0FWithTextures(Actor *owner, s32 *handles) {
    Actor **table;
    Actor *actor = SpawnActorCode0F(2, owner, owner, lbl_8029D354);
    ActorCode0FExtraData *extra;

    table = g_actorTable - 1;
    extra = (ActorCode0FExtraData *) actor->extraData;
    extra->body.texture[0] = GetSceneTextureId(table[handles[0]]->param2);
    extra->body.texture[1] = GetSceneTextureId(table[handles[1]]->param2);
    extra->body.texture[2] = GetSceneTextureId(table[handles[2]]->param2);
    extra->body.pick = (u8) (MTRandom() % 3);
    actor->param2 = table[handles[0]]->param2;
    PlaySfxAtPositionB(0x163, &owner->pos, lbl_8029D358);
    return actor;
}
