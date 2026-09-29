#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/Actor.h"
#include "game/ActorPairEffectExtraData.h"
#include "game/CheckRenderSlotState.h"
#include "game/CosPoly.h"
#include "game/Fmodf.h"
#include "game/GameState.h"
#include "game/PsVec.h"
#include "game/fn_80056FC4.h"

extern const f32 lbl_8029DA38; /* 0.0f */
extern const f32 lbl_8029DA3C;
extern const f32 lbl_8029DA40;
extern const f32 lbl_8029DA48;
extern const f32 lbl_8029DA60;
extern const f32 lbl_8029DA64;
extern const f32 lbl_8029DA68;

/**
 * @note Address: 0x80056FC4
 * @note Size: 0x18C
 * @note Match: 100% (fuzzy)
 *
 * Tick callback of a timed effect (state 1 of its extraData; other states do
 * nothing). Counts its timer up by the frame time; once it reaches the
 * duration it ends the effect: state 0, the two actors flagged 0x20000040
 * and its values cleared. Otherwise it derives a wobble from the running
 * time, a pulse from the timer (a cosine, scaled and offset) and stretches
 * the second actor's scale along the effect's direction by the pulse, then
 * puts both actors at the level's actor position if there is one. Retail
 * loads the shared constant afresh at each use, hence no common
 * subexpression elimination.
 */
#pragma opt_common_subs off
void fn_80056FC4(ActorTick *tick, Actor *actor) {
    ActorPairEffectExtraData *extra = (ActorPairEffectExtraData *) actor->extraData;
    Actor *player;
    Actor *second;

    switch (extra->state) {
    case 0:
        break;
    case 1:
        extra->timer = extra->timer + tick->dt;
        if (extra->timer >= extra->duration) {
            extra->unk1C = 0;
            extra->first->flags |= 0x20000000 | 0x40;
            extra->second->flags |= 0x20000000 | 0x40;
            extra->pulse = lbl_8029DA38;
            extra->unk40 = lbl_8029DA38;
            extra->unk3C = lbl_8029DA38;
            extra->timer = lbl_8029DA38;
            extra->state = 0;
            break;
        }
        extra->unk3C = Fmodf(tick->time, lbl_8029DA60);
        extra->unk3C = extra->unk3C * lbl_8029DA64;
        extra->pulse = lbl_8029DA40 * (lbl_8029DA48 * (lbl_8029DA3C + CosPoly(lbl_8029DA68 * extra->timer))) + lbl_8029DA3C;
        ScaleVec(&extra->second->scale, &extra->direction, extra->pulse);
        extra->unk40 = extra->timer;
        CheckRenderSlotState((void **) actor);
        player = *(Actor **) ((u8 *) g_levelData + 0x294);
        if (player != NULL) {
            second = extra->second;
            second->pos = player->pos;
            extra->first->pos = second->pos;
        }
        break;
    }
}
#pragma opt_common_subs reset
