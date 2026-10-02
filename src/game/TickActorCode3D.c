#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/ActorCode3DExtraData.h"
#include "game/ActorTick.h"
#include "game/ComputeNormalizedDelta.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/SharedConstants.h"
#include "game/TickActorCode3D.h"

/* Sets the alpha of a colour, writing the whole packed colour back. */
static inline void SetGlowAlpha(GXColor *color, u8 alpha) {
    *(u32 *) color = (color->r << 24) | (color->g << 16) | (color->b << 8) | alpha;
}

/**
 * @note Address: 0x800788B4
 * @note Size: 0x38C
 *
 * Tick callback of a code 0x3D actor, a coloured glow round the child (+0x30)
 * of the actor it follows. It is drawn at a fixed scale (1.5 by 1.0 by 1.5, the
 * middle one the fade-in or out fraction while it fades). Over half a second
 * it fades in (state 0, the alpha of both colours rising to `maxAlpha`), then
 * holds (1) until something sets state 2, which fades it out the same way and
 * hides the actor (flag 0x40, state 3). Its two spin angles turn all the
 * while, it is put on the child's position, and that child's own extra data, if
 * it has any, has its position moved to 2.7 units from the child away from the
 * camera.
 *
 * NonMatching: retail builds each packed colour with a chain of rlwimi (the colour is written as bit fields); this builds it with shifts and ors.
 */
void TickActorCode3D(ActorTick *tick, Actor *actor) {
    ActorCode3DExtraData *extra = actor->extraData;
    Actor *anchor;
    Actor *child;

    actor->scale.x = lbl_8029E2D8;
    actor->scale.y = lbl_8029E2DC;
    actor->scale.z = lbl_8029E2D8;
    extra->unk25 = 0;
    switch ((s32) extra->state) {
    case 0:
        extra->timer = extra->timer + tick->dt;
        if (extra->timer > lbl_8029E2E4) {
            SetGlowAlpha(&extra->colorA, extra->maxAlpha);
            SetGlowAlpha(&extra->colorB, extra->maxAlpha);
            actor->scale.y = lbl_8029E2DC;
            extra->timer = lbl_8029E2E8;
            extra->state = 1;
        } else {
            f32 fraction = extra->timer / lbl_8029E2E4;

            SetGlowAlpha(&extra->colorA, (s32) ((f32) extra->maxAlpha * fraction));
            SetGlowAlpha(&extra->colorB, (s32) ((f32) extra->maxAlpha * fraction));
            actor->scale.y = fraction;
        }
        break;
    case 1:
        extra->timer = extra->timer + tick->dt;
        break;
    case 2:
        extra->timer = extra->timer + tick->dt;
        if (extra->timer > lbl_8029E2E4) {
            SetGlowAlpha(&extra->colorA, 0);
            SetGlowAlpha(&extra->colorB, 0);
            actor->flags |= 0x40;
            extra->state = 3;
        } else {
            f32 fraction = lbl_8029E2DC - extra->timer / lbl_8029E2E4;

            SetGlowAlpha(&extra->colorA, (s32) ((f32) extra->maxAlpha * fraction));
            SetGlowAlpha(&extra->colorB, (s32) ((f32) extra->maxAlpha * fraction));
        }
        break;
    }
    extra->spinA = lbl_8029E2EC * tick->dt + extra->spinA;
    if (extra->spinA > lbl_8029E2F0) {
        extra->spinA = lbl_8029E2E8;
    }
    extra->spinB = lbl_8029E2F4 * tick->dt + extra->spinB;
    if (extra->spinB > lbl_8029E2F0) {
        extra->spinB = lbl_8029E2E8;
    }
    actor->pos.x = (*(Actor **) ((u8 *) extra->target + 0x30))->pos.x;
    actor->pos.y = (*(Actor **) ((u8 *) extra->target + 0x30))->pos.y;
    actor->pos.z = (*(Actor **) ((u8 *) extra->target + 0x30))->pos.z;
    anchor = extra->target;
    if (anchor->extraData != NULL) {
        Vec toCamera;

        child = *(Actor **) ((u8 *) anchor + 0x30);
        ComputeNormalizedDelta(&toCamera, (Vec *) g_scene->activeView, &child->pos);
        ScaleAddVec((Vec *) ((u8 *) anchor->extraData + 0x38), &toCamera, lbl_8029E2F8, &child->pos);
    }
}
