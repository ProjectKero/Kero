#include "game/SoundSystem.h"
#include "game/ActorInitValueSecondHopTargets.h"
#include "game/Actor.h"
#include "game/SfxEmitterExtraData.h"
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
    RemoveSfxEmitter(&((SfxEmitterExtraData *) actor->extraData)->emitter);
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
 * Sound wrappers called from script natives and the pool-node release hook:
 *  - RemoveSceneSoundListener from OpRemoveSoundListener;
 *  - KeyOffSfxVoice from OpKeyOffSfxVoice;
 *  - RemoveActorSoundEmitter from PoolNodeReleaseHook's type-0xD case.
 */
void RemoveSceneSoundListener(void) {
    RemoveSoundListener();
}
