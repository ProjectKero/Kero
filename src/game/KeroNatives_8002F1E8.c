#include <dolphin/types.h>
#include <game/KeroVM.h>
#include "game/SetYawSpinRate.h"
#include "game/InitFly.h"

#include "game/GetFlyKind.h"
#include "game/LoadPickedActors.h"
#include "game/InitActorCollisionShapeAndLevelExitCallback.h"
#include "game/OpLoadPickedActors.h"
#include "game/OpGetFlyKind.h"
#include "game/DolphinRuntimeState.h"
#include "game/OpSetYawSpinRate.h"
#include "game/OpInitFly.h"
#include "game/OpInitActorCollisionShapeAndLevelExitCallback.h"


/**
 * @note Address: 0x8002F1E8
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Empties the candidate pool and loads the picked actors from stack[-1]
 * render slots starting at 1-based slot stack[-2] (LoadPickedActors).
 */
void OpLoadPickedActors(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    LoadPickedActors(stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002F210
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Makes the actor in 1-based render slot stack[-3] a spiderweb trampoline
 * with radius stack[-2] and launch power stack[-1]
 * (InitActorCollisionShapeAndLevelExitCallback).
 */
void OpInitActorCollisionShapeAndLevelExitCallback(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    InitActorCollisionShapeAndLevelExitCallback(g_actorTable[argStack[-3] - 1], *(f32 *) &argStack[-2], *(f32 *) &argStack[-1]);
}

/**
 * @note Address: 0x8002F250
 * @note Size: 0x34
 *
 * Returns the fly stack[-1]'s kind (GetFlyKind).
 */
void OpGetFlyKind(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = GetFlyKind((Actor *) stack[-1]);
}

/**
 * @note Address: 0x8002F284
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Makes the actor in 1-based render slot stack[-3] a fly of kind stack[-2]
 * (3 for random), mirrored if stack[-1] (InitFly).
 */
void OpInitFly(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    InitFly(g_actorTable[argStack[-3] - 1], argStack[-2], argStack[-1]);
}

/**
 * @note Address: 0x8002F2C8
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Sets actor stack[-2]'s yaw spin rate to stack[-1] degrees
 * (SetYawSpinRate).
 */
void OpSetYawSpinRate(KeroFiber *record, void *stack) {
    s32 *argStack = (s32 *) stack;

    SetYawSpinRate((Actor *) argStack[-2], *(f32 *) &argStack[-1]);
}
