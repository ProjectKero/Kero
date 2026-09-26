#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/PsVec.h"
#include "game/Scene.h"
#include "game/StartSceneViewFollow.h"

extern const f32 kZeroInitDefault;          /* 0.0f */
extern const f32 kTwoPointFive;             /* 2.5f */
extern const f32 kZeroPointFiveInitDefault; /* 0.5f */
extern const f32 lbl_8029EE14;
extern const f32 lbl_8029EE18;              /* default height above the target */

/**
 * @note Address: 0x800BCC38
 * @note Size: 0x100
 *
 * Unless `view` is already following (status 1), points it at `target`:
 * the look target sits lbl_8029EE18 above the target's position, or on
 * it when `atTarget` is set. Also resets the follow tuning fields.
 */
void StartSceneViewFollow(SceneView *view, Actor *target, BOOL atTarget) {
    if (view->status == 1) {
        return;
    }
    view->unk340 = kTwoPointFive;
    view->unk344 = kTwoPointFive;
    view->unk33C = kTwoPointFive;
    view->unk334 = lbl_8029EE14;
    view->unk338 = lbl_8029EE14;
    view->unk348 = kTwoPointFive;
    view->unk34C = kZeroPointFiveInitDefault;
    if (!atTarget) {
        view->followTarget = target;
        view->targetOffset.x = kZeroInitDefault;
        view->targetOffset.y = lbl_8029EE18;
        view->targetOffset.z = kZeroInitDefault;
        AddVec(&view->lookTarget, (Vec *) &target->posX, &view->targetOffset);
        view->lookTargetStart.x = view->lookTarget.x;
        view->lookTargetStart.y = view->lookTarget.y;
        view->lookTargetStart.z = view->lookTarget.z;
    } else {
        view->followTarget = target;
        view->targetOffset.x = kZeroInitDefault;
        view->targetOffset.y = kZeroInitDefault;
        view->targetOffset.z = kZeroInitDefault;
        AddVec(&view->lookTarget, (Vec *) &target->posX, &view->targetOffset);
        view->lookTargetStart.x = view->lookTarget.x;
        view->lookTargetStart.y = view->lookTarget.y;
        view->lookTargetStart.z = view->lookTarget.z;
    }
    view->status = 1;
    view->lookTargetStart = view->lookTarget;
}
