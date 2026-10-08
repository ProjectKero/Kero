#include <dolphin/types.h>
#include <game/KeroVM.h>
#include "game/SetActorSubStateAnglesAt0x80.h"
#include "game/SpawnMeshParticleBurstActor.h"
#include "game/SetParticleRotateHook.h"
#include "game/OpSetActorSubStateAnglesAt0x80.h"
#include "game/OpSpawnMeshParticleBurstActor.h"
#include "game/OpSetParticleRotateHook.h"


/**
 * @note Address: 0x8002BCB4
 * @note Size: 0x44
 * @note Match: 100% (fuzzy)
 *
 * Shatters actor stack[-5]'s shape into a particle burst
 * (SpawnMeshParticleBurstActor) with duration, speed, drag and gravity
 * stack[-4..-1]; the result is the burst actor.
 */
void OpSpawnMeshParticleBurstActor(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) SpawnMeshParticleBurstActor((Actor *) stack[-5], *(f32 *) &stack[-4], *(f32 *) &stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002BCF8
 * @note Size: 0x28
 * @note Match: 100% (fuzzy)
 *
 * Makes particle task stack[-1] of actor stack[-2] rotate its particles
 * about the emitter (SetParticleRotateHook).
 */
void OpSetParticleRotateHook(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetParticleRotateHook((Actor *) stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002BD20
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Sets the Blizzard Monster stack[-4]'s launch spreads: aim (degrees)
 * stack[-3], speed stack[-2] and angle (degrees) stack[-1].
 */
void OpSetActorSubStateAnglesAt0x80(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetActorSubStateAnglesAt0x80((Actor *) stack[-4], *(f32 *) &stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}
