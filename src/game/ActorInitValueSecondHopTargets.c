#include <dolphin/types.h>
#include "game/ForwardToSndFXKeyOff.h"
#include "game/SoundListener.h"
#include "game/UpdateSceneSoundListener.h"

#include "game/ActorInitValueSecondHopTargets.h"
#include "game/ForwardToSndRemoveEmitter.h"

/**
 * @note Address: 0x800CBD38
 * @note Size: 0xA0 (4 functions)
 * @note Match: 100.00% (fuzzy)
 *
 * Graduated out of game/sweep/sweep_800CBD38.c. 2 of these 4 functions have
 * confirmed real callers, already landed elsewhere in the project, that
 * place this whole cluster inside the g_actorEventOpcodeTable dispatch
 * mechanism (see include/game/ActorEventRecord.h) as second-hop targets -
 * i.e. these are what a first-hop table-entry forwarder calls, not
 * necessarily direct table entries themselves:
 *  - RemoveSoundListenerThunk is called by game/ForwardVoidCallToThunk800CBD38.c's
 *    OpRemoveSoundListener, itself "sandwiched between OpForwardActorInitValue36
 *    and OpAttachType8ControllerActor in retail's own layout" (that file's
 *    own comment).
 *  - KeyOffSfxVoice is called by game/OpForwardActorInitValue36.c's
 *    OpForwardActorInitValue36, explicitly documented there as
 *    "byte-for-byte identical shape to OpForwardActorInitValue... [the]
 *    same per-actor-type dispatch table".
 *  - RemoveActorSoundEmitter is called by game/PoolNodeReleaseHook.c's own type-0xD case
 *    (the shared pool-node release hook's per-actor-type dispatch).
 * UpdateSceneSoundListener has no independently-landed caller yet, but sits
 * contiguously between the confirmed ones in retail's own address layout
 * with no gap, so is kept together in this file rather than split
 * further. All 4 forward onward to still-undecompiled functions
 * (RemoveSoundListener, UpdateSoundListener, ForwardToSndRemoveEmitter, ForwardToSndFXKeyOff) - none of
 * those give back any additional field/name context yet.
 */
void RemoveSoundListenerThunk(void) {
    RemoveSoundListener();
}

void UpdateSceneSoundListener(Scene *scene) {
    SceneView *view = scene->activeView;

    UpdateSoundListener(view, &view->camera.eye, &view->camera.forward, &view->camera.up, scene->frameDt);
}

void RemoveActorSoundEmitter(Actor *actor) {
    ForwardToSndRemoveEmitter((SND_EMITTER *) ((u8 *) actor->extraData + 4));
}

void KeyOffSfxVoice(SND_VOICEID vid) {
    ForwardToSndFXKeyOff(vid);
}
