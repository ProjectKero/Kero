#include "game/SoundSystem.h"
#include "game/ActorInitValueSecondHopTargets.h"
#include "game/Actor.h"
#include "game/Scene.h"
#include "musyx/musyx.h"

/**
 * @note Match: 100%
 */
void KeyOffSfxVoice(SND_VOICEID vid) {
    StopSfxVoice(vid);
}

/**
 * @note Match: 100%
 */
void RemoveActorSoundEmitter(Actor *actor) {
    RemoveSfxEmitter((SND_EMITTER *) ((u8 *) actor->extraData + 4));
}

/**
 * @note Match: 100%
 */
void UpdateSceneSoundListener(Scene *scene) {
    SceneView *view = scene->activeView;

    UpdateSoundListener(view, &view->camera.eye, &view->camera.forward, &view->camera.up, scene->frameDt);
}

/**
 * @note Address: 0x800CBD38
 * @note Size: 0xA0 (4 functions)
 * @note Match: 100%
 *
 * 2 of these 4 functions have
 * confirmed callers, already landed elsewhere in the project, that
 * place this whole cluster inside the g_keroNatives dispatch
 * mechanism (see include/game/KeroVM.h) as second-hop targets -
 * i.e. these are what a first-hop table-entry forwarder calls, not
 * necessarily direct table entries themselves:
 *  - RemoveSceneSoundListener is called by ForwardVoidCallToThunk800CBD38's
 *    OpRemoveSoundListener, itself "sandwiched between OpKeyOffSfxVoice
 *    and OpAttachMatrixSpinAnimation in retail's own layout" (that file's
 *    own comment).
 *  - KeyOffSfxVoice is called by OpKeyOffSfxVoice's
 *    OpKeyOffSfxVoice, explicitly documented there as
 *    "byte-for-byte identical shape to OpAssignResultsPlaceBanners... [the]
 *    same per-actor-type dispatch table".
 *  - RemoveActorSoundEmitter is called by PoolNodeReleaseHook's own type-0xD case
 *    (the shared pool-node release hook's per-actor-type dispatch).
 * UpdateSceneSoundListener has no independently-landed caller yet, but sits
 * contiguously between the confirmed ones in retail's own address layout
 * with no gap, so is kept together in this file rather than split
 * further. All 4 forward onward to still-undecompiled functions
 * (RemoveSoundListener, UpdateSoundListener, RemoveSfxEmitter, StopSfxVoice) - none of
 * those give back any additional field/name context yet.
 */
void RemoveSceneSoundListener(void) {
    RemoveSoundListener();
}
