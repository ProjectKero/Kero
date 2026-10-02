#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/DispatchActorHit.h"
#include "game/ActorTick.h"
#include "game/Scene.h"
#include "game/TickMeshParticleBurst.h"
#include "game/TickActorCode02.h"
#include "game/TickAttachedProjectile.h"
#include "game/TickActorCode03.h"
#include "game/TickActorType4Swing.h"
#include "game/DispatchChampionBallMarker.h"
#include "game/TickActorCode06.h"
#include "game/TickActorCode07.h"
#include "game/sweep_data/TickActorCode08.h"
#include "game/TickActorCode09.h"
#include "game/sweep_data/TickActorCode0A.h"
#include "game/TickActorCode0C.h"
#include "game/TickActorCode0F.h"
#include "game/sweep_data/TickActorCode0D.h"
#include "game/TickActorCode11.h"
#include "game/TickActorCode12.h"
#include "game/TickActorCode18.h"
#include "game/TickActorCode1C.h"
#include "game/TickActorCode1D.h"
#include "game/TickActorCode1E.h"
#include "game/TickActorCode1F.h"
#include "game/sweep_data/TickActorCode20.h"
#include "game/sweep_data/TickGadget.h"
#include "game/sweep_data/TickActorCode22.h"
#include "game/TickActorCode26.h"
#include "game/TickActorCode29.h"
#include "game/TickActorCode2A.h"
#include "game/sweep_data/TickActorCode28.h"
#include "game/TickActorCode3D.h"
#include "game/sweep_data/TickActorCode2E.h"
#include "game/TickActorCode2D.h"
#include "game/TickActorCode33.h"
#include "game/sweep_data/TickLandingBonusBalloon.h"
#include "game/StartTurningActor.h"
#include "game/HitActorCode35.h"
#include "game/TickActorCode36.h"
#include "game/TickActorCode37.h"
#include "game/TickActorCode38.h"
#include "game/sweep_data/TickActorCode39.h"
#include "game/sweep_data/TickActorCode3A.h"
#include "game/sweep_data/TickActorCode3B.h"
#include "game/TickActorCode3C.h"
#include "game/TickTimedSequence.h"
#include "game/fn_80099944.h"
#include "game/sweep_data/DispatchActorTick.h"
#include "game/fn_80062350.h"
#include "game/CompareAndTriggerHeight.h"
#include "game/HitActorCode07.h"
#include "game/ResetActorCounterByte0x1D.h"
#include "game/CheckAndMarkSlotFlag.h"
#include "game/SetLevelSlotStateByteAndFlag.h"
#include "game/ActorCounterByte0x1E_2.h"
#include "game/HitActorCode13.h"
#include "game/HitActorCode04.h"
#include "game/HitActorCode11.h"
#include "game/HitActorCode16.h"
#include "game/HitActorCode24.h"
#include "game/HitSwitch.h"
#include "game/HitActorCode2E.h"
#include "game/HitActorCode2F.h"
#include "game/HitActorCode35.h"
#include "game/HitActorCode02.h"
#include "game/HitActorCode37.h"
#include "game/HitActorCode3A.h"

/**
 * @note Address: 0x8003E43C
 * @note Size: 0xDC
 * @note Match: 100.00% (fuzzy)
 *
 * Runs the hit handler for `target`, a node a moving actor (`mover`) ran
 * into; `moverPos` is the mover's position (its +0x38) or a probe
 * position. Every movement state calls this as
 * `DispatchActorHit(hitNode, self, self + 0x38)`.
 *
 * Dispatches on `target->subtype` through a 67-slot jump table (most
 * slots return 0) and tail-calls the mapped handler with the same three
 * arguments, which pass through in r3-r5 without being touched. Two case
 * groups share a handler: 0x1F/0x42 call fn_80062350 and 0x28/0x2C call
 * HitSwitch.
 *
 * Case bodies are declared in the order of their code addresses in
 * retail, not in case-value order, to reproduce retail's layout.
 *
 * This file claims the .data range of its own jump table (0x80167EC0) and
 * DispatchActorTick's (0x80167FCC-0x801680D8), kept here to avoid a dtk link-order
 * cycle with game/sweep_data/sweep_data_80167448_2.c.
 */
s32 DispatchActorHit(Actor *target, void *mover, void *moverPos) {
    switch (target->subtype) {
    case 2:
        return HitActorCode02(target, mover, moverPos);
    case 4:
        return HitActorCode04(target, mover, moverPos);
    case 0x11:
        return HitActorCode11(target, mover, moverPos);
    case 0x16:
        return HitActorCode16(target, mover, moverPos);
    case 0x13:
        return HitActorCode13(target, mover, moverPos);
    case 7:
        return HitActorCode07(target, mover);
    case 9:
        return ResetActorCounterByte0x1DToOne(target);
    case 0xC:
        return CheckAndMarkSlotFlag(target, mover, moverPos);
    case 0x12:
        return SetLevelSlotStateByteAndFlag(target, mover, moverPos);
    case 0x1C:
        return ResetActorCounterByte0x1EToOne_2(target);
    case 0x1F:
    case 0x42:
        return fn_80062350(target);
    case 0x24:
        return HitActorCode24(target, mover, moverPos);
    case 0x25:
        return CompareAndTriggerHeight(target, mover);
    case 0x28:
    case 0x2C:
        return HitSwitch(target, mover, moverPos);
    case 0x2E:
        return HitActorCode2E();
    case 0x2F:
        return HitActorCode2F(target, mover, moverPos);
    case 0x35:
        return HitActorCode35(target, mover, moverPos);
    case 0x37:
        return HitActorCode37((Actor *) target, (Actor *) mover, moverPos);
    case 0x3A:
        return HitActorCode3A(target, mover, moverPos);
    default:
        return 0;
    }
}

/**
 * @note Address: 0x8003E518
 * @note Size: 0x1A0
 * @note Match: 100% (fuzzy)
 *
 * The per-frame counterpart of DispatchActorHit: runs the tick handler of `actor`
 * by its subtype through a 67-slot jump table (most slots do nothing), passing
 * `tick` and `actor` on to it. Always returns 0. Case bodies are declared in
 * the order of their code addresses in retail; subtypes 0x1F, 0x25 and 0x42
 * share TickActorCode1F.
 */
s32 DispatchActorTick(ActorTick *tick, Actor *actor) {
    switch (actor->subtype) {
    case 0x1:
        TickMeshParticleBurst(tick, actor);
        break;
    case 0x2:
        TickActorCode02(tick, actor);
        break;
    case 0x13:
        TickAttachedProjectile(tick, actor);
        break;
    case 0x3:
        TickActorCode03(tick, actor);
        break;
    case 0x4:
        TickActorType4Swing(tick, actor);
        break;
    case 0x5:
        DispatchChampionBallMarker(tick, actor);
        break;
    case 0x6:
        TickActorCode06(tick, actor);
        break;
    case 0x7:
        TickActorCode07(tick, actor);
        break;
    case 0x8:
        TickActorCode08(tick, actor);
        break;
    case 0x9:
        TickActorCode09(tick, actor);
        break;
    case 0xA:
        TickActorCode0A(tick, actor);
        break;
    case 0xC:
        TickActorCode0C(tick, actor);
        break;
    case 0xF:
        TickActorCode0F(tick, actor);
        break;
    case 0xD:
        TickActorCode0D(tick, actor);
        break;
    case 0x11:
        TickActorCode11(tick, actor);
        break;
    case 0x12:
        TickActorCode12(tick, actor);
        break;
    case 0x18:
        TickActorCode18(tick, actor);
        break;
    case 0x1C:
        TickActorCode1C(tick, actor);
        break;
    case 0x1D:
        TickActorCode1D(tick, actor);
        break;
    case 0x1E:
        TickActorCode1E(tick, actor);
        break;
    case 0x1F:
    case 0x25:
    case 0x42:
        TickActorCode1F(tick, actor);
        break;
    case 0x20:
        TickActorCode20(tick, actor);
        break;
    case 0x21:
        TickGadget(tick, actor);
        break;
    case 0x22:
        TickActorCode22(tick, actor);
        break;
    case 0x26:
        TickActorCode26(tick, actor);
        break;
    case 0x29:
        TickActorCode29(tick, actor);
        break;
    case 0x2A:
        TickActorCode2A(tick, actor);
        break;
    case 0x28:
        TickActorCode28(tick, actor);
        break;
    case 0x3D:
        TickActorCode3D(tick, actor);
        break;
    case 0x2E:
        TickActorCode2E(tick, actor);
        break;
    case 0x2D:
        TickActorCode2D(tick, actor);
        break;
    case 0x33:
        TickActorCode33(tick, actor);
        break;
    case 0x31:
        TickLandingBonusBalloon(tick, actor);
        break;
    case 0x32:
        UpdateTurningActor((Scene *) tick, (Actor *) actor);
        break;
    case 0x35:
        TickActorCode35(tick, actor);
        break;
    case 0x36:
        TickActorCode36(tick, actor);
        break;
    case 0x37:
        TickActorCode37(tick, actor);
        break;
    case 0x38:
        TickActorCode38(tick, actor);
        break;
    case 0x39:
        TickActorCode39(tick, actor);
        break;
    case 0x3A:
        TickActorCode3A(tick, actor);
        break;
    case 0x3B:
        TickActorCode3B(tick, actor);
        break;
    case 0x3C:
        TickActorCode3C(tick, actor);
        break;
    case 0x40:
        TickTimedSequence(tick, actor);
        break;
    case 0x41:
        fn_80099944(tick, actor);
        break;
    }
    return 0;
}
