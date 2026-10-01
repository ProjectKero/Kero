#include <dolphin/types.h>
#include "game/SharedConstants.h"
#include "game/Actor.h"
#include "game/ActorTick.h"
#include "game/GadgetStateExtraData.h"
#include "game/PsVec.h"
#include "game/RenderSlotAnim.h"
#include "game/Scene.h"
#include "game/SetActorStateAndForward.h"
#include "game/fabsf.h"
#include "game/fn_800128F8.h"
#include "game/fn_80062AE0.h"
#include "game/fn_80062E58.h"
#include "game/fn_80134D70.h"
#include "game/sweep_data/fn_800628AC.h"

extern const f32 lbl_8029DC68;

/**
 * @note Address: 0x800628AC
 * @note Size: 0x234
 * @note Match: 95.69% (fuzzy)
 *
 * The tick of a gadget state machine, dispatched on extraData+0x24: 0 and 1
 * run fn_80062E58 and fn_80062AE0. 2 runs the trigger's event 0xA (when it
 * has events) and moves to 3. 3 runs its event 0xB, switches the carried
 * actor to animation 0x15 and clears and sets flags in its state, then moves
 * to 4. 4 waits for the carried actor to finish (flag 0x80000000), then hands
 * it back (state -1) and moves to 6. 5 restarts at 0. 6 waits for the trigger
 * (or for its `event` to reach a condition), runs event 0xC, lets the
 * carried actor go (fn_800128F8) and moves to 7. Real struct names are
 * unconfirmed - kept partly as raw offsets.
 *
 * NonMatching: register numbering (retail keeps the carried actor's speed in
 * f30 and its absolute value in f31, this compile one float register less)
 * and its jump table still sits in sweep_data_8016B678.c.
 */
void fn_800628AC(ActorTick *tick, Actor *actor) {
    GadgetStateExtraData *extra = (GadgetStateExtraData *) actor->extraData;
    Actor *carried;
    u8 *carriedExtra;
    Actor *trigger;
    f32 speed;
    f32 speedAbs;

    switch (extra->state) {
    case 0:
        fn_80062E58(tick, actor, extra);
        break;
    case 1:
        fn_80062AE0(tick, actor, extra);
        break;
    case 2:
        trigger = extra->trigger;
        if (trigger->flags & 0x800000) {
            extra->event = fn_80134D70((s32) g_scene->eventRecords, trigger->unk18, trigger, 0xA);
        }
        extra->state = 3;
        break;
    case 3:
        trigger = extra->trigger;
        carried = extra->carried;
        carriedExtra = (u8 *) carried->extraData;
        if (trigger->flags & 0x800000) {
            extra->event = fn_80134D70((s32) g_scene->eventRecords, trigger->unk18, trigger, 0xB);
        }
        SwitchAnimChannel(carried, 0x15);
        *(u32 *) carriedExtra &= ~0x10000000;
        *(u32 *) carriedExtra |= 0x40000000;
        extra->state = 4;
        break;
    case 4:
        carried = extra->carried;
        carriedExtra = (u8 *) carried->extraData;
        if (*(u32 *) carriedExtra & 0x80000000) {
            *(u32 *) carriedExtra &= 0x40000000;
            SetActorStateAndForward((s32) carried, 0, -1);
            extra->state = 6;
        } else {
            AdvanceAnimTimerAndEvaluate(carried, tick->dt);
            speed = *(f32 *) (carriedExtra + 0xA8);
            speedAbs = speed;
            speedAbs = fabsf(speedAbs);
            if (speedAbs > lbl_8029DC68) {
                ScaleAddVec(&carried->pos, (Vec *) &carried->rot[1], speed, &carried->pos);
            }
        }
        break;
    case 6:
        trigger = extra->trigger;
        if (!(trigger->flags & 0x800000) || (((Actor *) extra->event)->param2 & 0x80)) {
            if (trigger->flags & 0x800000) {
                extra->event = fn_80134D70((s32) g_scene->eventRecords, trigger->unk18, trigger, 0xC);
            }
            actor->flags |= 4;
            fn_800128F8(extra->carried, extra->carried->extraData);
            extra->carried = NULL;
            extra->flags |= 4;
            extra->state = 7;
        }
        break;
    case 5:
        extra->unk20 = lbl_8029DC6C;
        extra->state = 0;
        break;
    case 7:
        break;
    }
}
