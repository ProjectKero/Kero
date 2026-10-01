#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ActorCode1FExtraData.h"
#include "game/ActorTick.h"
#include "game/DolphinRuntimeState.h"
#include "game/GameState.h"
#include "game/MTRandomFloat.h"
#include "game/Scene.h"
#include "game/SharedConstants.h"
#include "game/FloatSplitUtil.h"
#include "game/fn_80134D70.h"
#include "perlin/noise.h"
#include "game/fn_800624E0.h"

extern const f32 lbl_8029DC38;
extern const f32 lbl_8029DC58;
extern const f32 lbl_8029DC5C;
extern const f32 lbl_8029DC60;
extern const f32 lbl_8029DC64;

/**
 * @note Address: 0x800624E0
 * @note Size: 0x2BC
 * @note Match: 99.43% (fuzzy)
 *
 * The tick of a code 0x1F billboard. State 0 jitters it: unless mode bit 8 is
 * set the position, and always the scale, follow noise2 of the start values
 * and the running time. While the actor has flag 0x80000 a flicker runs, and
 * in each even half of it a new random angle is picked. A code 0x42 actor
 * also fires its event (-1) once the level player, in state 0x13, comes
 * within its radius, but only if the player is hurt (bit 1 of its record) or
 * the level asks for sub-state 0xD. State 1 counts `timer` to 1 and then
 * leaves the actor flagged 0x20000040 in state 2.
 *
 * NonMatching: float register numbering in the radius test.
 */
void fn_800624E0(ActorTick *tick, Actor *actor) {
    Actor *player;
    ActorCode1FExtraData *extra = (ActorCode1FExtraData *) actor->extraData;

    player = *(Actor **) ((u8 *) g_levelData + 0x294);
    switch (extra->state) {
    case 0:
        if (!(extra->mode & 8)) {
            actor->pos.x = lbl_8029DC58 * noise2(extra->base.x, tick->time) + extra->base.x;
            actor->pos.y = lbl_8029DC58 * noise2(extra->base.y, tick->time) + extra->base.y;
            actor->pos.z = lbl_8029DC58 * noise2(extra->base.z, tick->time) + extra->base.z;
        }
        actor->scale.x = lbl_8029DC58 * noise2(extra->base.x, lbl_8029DC5C * tick->time) + extra->scaleBase.x;
        actor->scale.y = lbl_8029DC58 * noise2(extra->base.y, lbl_8029DC5C * tick->time) + extra->scaleBase.y;
        actor->scale.z = lbl_8029DC58 * noise2(extra->base.z, lbl_8029DC5C * tick->time) + extra->scaleBase.z;
        if (actor->flags & 0x80000) {
            s32 half;

            extra->flickerTime += tick->dt;
            SplitFloatToInt(&half, lbl_8029DC60 * extra->flickerTime);
            if (!(half & 1)) {
                if (!(extra->bits & 1)) {
                    extra->flickerAngle = lbl_8029DC64 * MTRandomFloat();
                }
                extra->bits |= 1;
            } else {
                extra->bits &= ~1;
            }
        } else {
            extra->bits &= ~1;
            extra->flickerTime = kExtraDataField0x2CZero;
        }
        if (actor->subtype == 0x42 && player != NULL && ((u8 *) player->extraData)[0x7A] == 0x13) {
            u8 *level = (u8 *) g_levelData;
            s32 subState;

            if (!(level[level[0xE] * 0xA0 + 0x7A] & 1)) {
                if (*(s32 *) (level + 4) & 0x08000000) {
                    subState = -1;
                } else {
                    subState = *(s32 *) (level + 0x29C);
                }
                if (subState != 0xD) {
                    break;
                }
            }
            {
                f32 dx = actor->pos.x - player->pos.x;
                f32 radius = actor->vecB.z * actor->scale.z;
                f32 dz = actor->pos.z - player->pos.z;

                if (dz * dz + dx * dx < radius * radius && (actor->flags & 0x800000)) {
                    fn_80134D70((s32) g_scene->eventRecords, actor->eventIndex, actor, -1);
                }
            }
        }
        break;
    case 1:
        extra->timer += tick->dt;
        if (extra->timer > lbl_8029DC38) {
            extra->state = 2;
            actor->flags |= 0x20000040;
        }
        break;
    }
}
