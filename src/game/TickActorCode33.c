#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorTick.h"
#include "game/ActorType51ExtraData.h"
#include "game/FloatSplitUtil.h"
#include "game/MTRandomFloat.h"
#include "game/Mtx44Identity.h"
#include "game/PsVec.h"
#include "game/SharedConstants.h"
#include "game/TickActorCode33.h"
#include "game/CosPoly.h"
#include "game/SinPoly.h"

/**
 * @note Address: 0x80077B4C
 * @note Size: 0x370
 *
 * Tick callback of a code 0x33 actor, an effect that swells, holds and fades
 * (the actor and its `linked` node). The state byte picks the stage. In 0 the
 * time counts to v[2] seconds while the scale eases from v[0] to v[1] along a
 * cosine and the colour is faded from words[1] to words[2]; then the linked
 * node is flagged 0x20000040. In 1 it counts to v[3] seconds holding words[2]
 * as the colour (alpha 1). In 2 it counts to v[4] seconds with the alpha
 * falling from 1 and the colour faded from words[2] to words[3]; at the end
 * the owner is flagged 0x20000040. In 3 the alpha is 0. Every tick, while there
 * is a linked node, its own clock drives a sine pulse of unkC4 and of the
 * linked node's scale (unkC8); the texture scroll matrix is reset and its scroll
 * advanced, the bound texture flips every fourth tick, and the actor is
 * shaken about its home by a random amount of its scale on each axis.
 *
 * NonMatching: the float constants are loaded and numbered differently (retail keeps the swell fraction in f31 across the cosine call).
 */
void TickActorCode33(ActorTick *tick, Actor *actor) {
    ActorType51ExtraData *extra = actor->extraData;

    switch (extra->unk24) {
    case 0: {
        f32 t;

        extra->unk1C = extra->unk1C + tick->dt;
        if (extra->unk1C >= extra->v[2]) {
            if (extra->linked != NULL) {
                extra->linked->flags |= 0x20000040;
            }
            extra->unk1C = lbl_8029E290;
            extra->unk24 = 1;
            break;
        }
        t = extra->unk1C / extra->v[2];
        t = lbl_8029E298 - CosPoly(lbl_8029E29C * t * lbl_8029E2A0);
        extra->alpha = lbl_8029E298;
        LerpColor(&extra->color, (GXColor *) &extra->words[1], (GXColor *) &extra->words[2], t);
        {
            f32 scale = t * (extra->v[1] - extra->v[0]) + extra->v[0];

            actor->scale.z = scale;
            actor->scale.y = scale;
            actor->scale.x = scale;
        }
        break;
    }
    case 1:
        extra->unk1C = extra->unk1C + tick->dt;
        if (extra->unk1C >= extra->v[3]) {
            extra->unk1C = lbl_8029E290;
            extra->unk24 = 2;
            break;
        }
        extra->color = *(GXColor *) &extra->words[2];
        SinPoly(lbl_8029E29C * (extra->unk1C / extra->v[3]) * lbl_8029E2A0);
        break;
    case 2: {
        f32 t;

        extra->unk1C = extra->unk1C + tick->dt;
        if (extra->unk1C >= extra->v[4]) {
            extra->unk1C = lbl_8029E290;
            extra->unk24 = 3;
            extra->unkCC = lbl_8029E290;
            extra->owner->flags |= 0x20000040;
            break;
        }
        t = extra->unk1C / extra->v[4];
        extra->alpha = lbl_8029E298 - t;
        LerpColor(&extra->color, (GXColor *) &extra->words[2], (GXColor *) &extra->words[3], t);
        break;
    }
    case 3:
        extra->alpha = lbl_8029E290;
        break;
    }
    extra->unk27 = 0;
    if (extra->linked != NULL) {
        f32 pulse;

        extra->unkCC = extra->unkCC + tick->dt;
        pulse = SinPoly(lbl_8029E29C * (extra->unkCC / (extra->v[4] + (extra->v[2] + extra->v[3]))) * lbl_8029E2A0);
        extra->unkC4 = pulse * lbl_8029E2A4 + lbl_8029E2A0;
        extra->unkC8 = kSlotHeightThreshold * extra->owner->scale.x * pulse + extra->owner->scale.x;
    }
    extra->jitterTime = extra->jitterTime + tick->dt;
    Mtx44Identity(extra->mtx);
    extra->mtx[2][1] = SplitFloatToFloat(&extra->mtx[2][1], extra->jitterTime);
    if (extra->scrollTicks++ >= 3) {
        extra->flip = extra->flip + 1;
        extra->flip = extra->flip & 1;
        extra->scrollTicks = 0;
    }
    actor->pos.x = lbl_8029E2A0 * (actor->scale.x * (lbl_8029E2AC * MTRandomFloat())) + extra->home.x;
    actor->pos.y = lbl_8029E2A0 * (actor->scale.y * (lbl_8029E2AC * MTRandomFloat())) + extra->home.y;
    actor->pos.z = lbl_8029E2A0 * (actor->scale.z * (lbl_8029E2AC * MTRandomFloat())) + extra->home.z;
}
