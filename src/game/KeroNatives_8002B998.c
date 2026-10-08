#include <dolphin/types.h>
#include <game/KeroVM.h>
#include "game/ActorCounterByte0x1D_2.h"
#include "game/ActorCounterByte0x1D_4.h"
#include "game/ActorCounterByte0x1E_1.h"
#include "game/SetActorSubStateAnglesAt0x44.h"
#include "game/SetProjectileVelocity.h"
#include "game/SpawnSmushyEmitter.h"
#include "game/InitSmushy.h"
#include "game/SpawnActorCode0FWithTextures.h"
#include "game/SpawnScaledActorCopy.h"
#include "game/InitCloud.h"
#include "game/SpawnActorCopy.h"
#include "game/GetKeroResource.h"
#include "game/OpDecrementActorCounterByte0x1D_4.h"
#include "game/OpIncrementActorCounterByte0x1D_4.h"
#include "game/OpDecrementActorCounterByte0x1E_1.h"
#include "game/OpIncrementActorCounterByte0x1E_1.h"
#include "game/OpDecrementActorCounterByte0x1D_2.h"
#include "game/OpIncrementActorCounterByte0x1D_2.h"
#include "game/OpSetActorSubStateAnglesAt0x44.h"
#include "game/OpSetProjectileVelocity.h"
#include "game/OpInitSmushy.h"
#include "game/OpSpawnScaledActorCopy.h"
#include "game/OpSpawnActorCode0FWithTextures.h"
#include "game/OpSpawnSmushyEmitter.h"
#include "game/OpInitCloud.h"
#include "game/OpSpawnActorCopy.h"


/**
 * @note Address: 0x8002B998
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Decrements the byte at actor stack[-1]'s extraData + 0x1D.
 */
void OpDecrementActorCounterByte0x1D_4(KeroFiber *unused, void *ctx) {
    DecrementActorCounterByte0x1D_4(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002B9BC
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Increments the byte at actor stack[-1]'s extraData + 0x1D.
 */
void OpIncrementActorCounterByte0x1D_4(KeroFiber *unused, void *ctx) {
    IncrementActorCounterByte0x1D_4(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002B9E0
 * @note Size: 0x40
 * @note Match: 100% (fuzzy)
 *
 * Spawns a copy of actor stack[-3] that remembers stack[-2] and stack[-1]
 * (SpawnActorCopy); the result is the copy.
 */
void OpSpawnActorCopy(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) SpawnActorCopy((Actor *) stack[-3], stack[-2], stack[-1]);
}

/**
 * @note Address: 0x8002BA20
 * @note Size: 0x54
 * @note Match: 100% (fuzzy)
 *
 * Spawns a code 0x0F actor for stack[-2] textured from the render slots in
 * resource stack[-1], past its 4-byte header
 * (SpawnActorCode0FWithTextures); the result is the actor.
 */
void OpSpawnActorCode0FWithTextures(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) SpawnActorCode0FWithTextures((Actor *) stack[-2], (s32 *) ((u8 *) GetKeroResource(dest->vm, stack[-1]) + 4));
}

/**
 * @note Address: 0x8002BA74
 * @note Size: 0x58
 * @note Match: 100% (fuzzy)
 *
 * Spawns an enlarged, flickering copy of actor stack[-3] with stack[-2]'s
 * param2 and textures from the render slots in resource stack[-1], past
 * its 4-byte header (SpawnScaledActorCopy); the result is the copy.
 */
void OpSpawnScaledActorCopy(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) SpawnScaledActorCopy((Actor *) stack[-3], (Actor *) stack[-2], (s32 *) ((u8 *) GetKeroResource(dest->vm, stack[-1]) + 4));
}

/**
 * @note Address: 0x8002BACC
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Decrements the byte at actor stack[-1]'s extraData + 0x1E.
 */
void OpDecrementActorCounterByte0x1E_1(KeroFiber *unused, void *ctx) {
    DecrementActorCounterByte0x1E_1(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BAF0
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Increments the byte at actor stack[-1]'s extraData + 0x1E.
 */
void OpIncrementActorCounterByte0x1E_1(KeroFiber *unused, void *ctx) {
    IncrementActorCounterByte0x1E_1(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BB14
 * @note Size: 0x58
 * @note Match: 100% (fuzzy)
 *
 * Makes actor stack[-6] a cloud (InitCloud) with stack[-5], sequence order
 * stack[-4] and the shape indices of actors stack[-3], stack[-2] and
 * stack[-1]; the result is the actor.
 */
void OpInitCloud(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) InitCloud((Actor *) stack[-6], stack[-5], stack[-4],
        *(u16 *) ((u8 *) (void *) stack[-3] + 0x14),
        *(u16 *) ((u8 *) (void *) stack[-2] + 0x14),
        *(u16 *) ((u8 *) (void *) stack[-1] + 0x14));
}

/**
 * @note Address: 0x8002BB6C
 * @note Size: 0x30
 * @note Match: 100% (fuzzy)
 *
 * Sets the Smushy stack[-4]'s spread: direction (degrees) stack[-3], speed
 * stack[-2] and angle (degrees) stack[-1] (SetActorSubStateAnglesAt0x44).
 */
void OpSetActorSubStateAnglesAt0x44(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetActorSubStateAnglesAt0x44((Actor *) stack[-4], *(f32 *) &stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002BB9C
 * @note Size: 0x2C
 * @note Match: 100% (fuzzy)
 *
 * Sets actor stack[-3]'s launch speed: horizontal stack[-2], vertical
 * (degrees) stack[-1] (SetProjectileVelocity).
 */
void OpSetProjectileVelocity(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    SetProjectileVelocity((Actor *) stack[-3], *(f32 *) &stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002BBC8
 * @note Size: 0x38
 * @note Match: 100% (fuzzy)
 *
 * Spawns the Smushy's particle emitter under actor stack[-2] with
 * stack[-1] (SpawnSmushyEmitter); the result is the emitter.
 */
void OpSpawnSmushyEmitter(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) SpawnSmushyEmitter((Actor *) stack[-2], *(f32 *) &stack[-1]);
}

/**
 * @note Address: 0x8002BC00
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Decrements the byte at actor stack[-1]'s extraData + 0x1D.
 */
void OpDecrementActorCounterByte0x1D_2(KeroFiber *unused, void *ctx) {
    DecrementActorCounterByte0x1D_2(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BC24
 * @note Size: 0x24
 * @note Match: 100% (fuzzy)
 *
 * Increments the byte at actor stack[-1]'s extraData + 0x1D.
 */
void OpIncrementActorCounterByte0x1D_2(KeroFiber *unused, void *ctx) {
    IncrementActorCounterByte0x1D_2(*(Actor **) ((u8 *) ctx - 4));
}

/**
 * @note Address: 0x8002BC48
 * @note Size: 0x58
 * @note Match: 100% (fuzzy)
 *
 * Makes actor stack[-3] a Smushy (InitSmushy), its shapes from the render
 * slots in resource stack[-2] (past its 4-byte header) and its param
 * stack[-1]; the result is the actor.
 */
void OpInitSmushy(KeroFiber *dest, void *stackRaw) {
    s32 *stack = (s32 *) stackRaw;
    dest->result = (s32) InitSmushy((Actor *) stack[-3], (s32 *) ((u8 *) GetKeroResource(dest->vm, stack[-2]) + 4), stack[-1]);
}
