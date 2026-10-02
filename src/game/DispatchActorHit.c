#include <dolphin/types.h>
#include "game/Actor.h"
#include "game/DispatchActorHit.h"
#include "game/ActorTick.h"
#include "game/Scene.h"
#include "game/TickMeshParticleBurst.h"
#include "game/fn_80085D84.h"
#include "game/TickAttachedProjectile.h"
#include "game/fn_8004D530.h"
#include "game/TickActorType4Swing.h"
#include "game/DispatchChampionBallMarker.h"
#include "game/fn_80035650.h"
#include "game/fn_80037240.h"
#include "game/sweep_data/fn_80041CD4.h"
#include "game/fn_800432E4.h"
#include "game/sweep_data/fn_8004DB6C.h"
#include "game/fn_8004ADBC.h"
#include "game/fn_8004A284.h"
#include "game/sweep_data/fn_8004869C.h"
#include "game/fn_8004F024.h"
#include "game/fn_800512D0.h"
#include "game/fn_80056FC4.h"
#include "game/fn_80058454.h"
#include "game/fn_8005AEE8.h"
#include "game/fn_8005A46C.h"
#include "game/TickActorCode1F.h"
#include "game/sweep_data/fn_8005FCD8.h"
#include "game/sweep_data/TickGadget.h"
#include "game/sweep_data/fn_80067A94.h"
#include "game/fn_80066F40.h"
#include "game/fn_80073530.h"
#include "game/fn_800742EC.h"
#include "game/sweep_data/fn_80078E10.h"
#include "game/fn_800788B4.h"
#include "game/sweep_data/fn_80076B50.h"
#include "game/fn_80078114.h"
#include "game/fn_80077B4C.h"
#include "game/sweep_data/fn_8007CD00.h"
#include "game/StartTurningActor.h"
#include "game/HitActorCode35.h"
#include "game/fn_80086A24.h"
#include "game/fn_80087C80.h"
#include "game/fn_8004A870.h"
#include "game/sweep_data/fn_8008CB1C.h"
#include "game/sweep_data/fn_8008EEF4.h"
#include "game/sweep_data/fn_8008DF74.h"
#include "game/fn_8008FA00.h"
#include "game/TickTimedSequence.h"
#include "game/fn_80099944.h"
#include "game/sweep_data/DispatchActorTick.h"
#include "game/fn_80062350.h"
#include "game/CompareAndTriggerHeight.h"
#include "game/fn_80037204.h"
#include "game/ResetActorCounterByte0x1D.h"
#include "game/CheckAndMarkSlotFlag.h"
#include "game/SetLevelSlotStateByteAndFlag.h"
#include "game/ActorCounterByte0x1E_2.h"
#include "game/HitActorCode13.h"
#include "game/HitActorCode4.h"
#include "game/HitActorCode11.h"
#include "game/fn_8004EAE8.h"
#include "game/fn_800676A8.h"
#include "game/HitSwitch.h"
#include "game/fn_80076B48.h"
#include "game/HitActorCode2F.h"
#include "game/HitActorCode35.h"
#include "game/fn_80085AD4.h"
#include "game/fn_80087B0C.h"
#include "game/fn_8008EBF0.h"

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
        return fn_80085AD4(target, mover, moverPos);
    case 4:
        return HitActorCode4(target, mover, moverPos);
    case 0x11:
        return HitActorCode11(target, mover, moverPos);
    case 0x16:
        return fn_8004EAE8(target, mover, moverPos);
    case 0x13:
        return HitActorCode13(target, mover, moverPos);
    case 7:
        return fn_80037204(target, mover);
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
        return fn_800676A8(target, mover, moverPos);
    case 0x25:
        return CompareAndTriggerHeight(target, mover);
    case 0x28:
    case 0x2C:
        return HitSwitch(target, mover, moverPos);
    case 0x2E:
        return fn_80076B48();
    case 0x2F:
        return HitActorCode2F(target, mover, moverPos);
    case 0x35:
        return HitActorCode35(target, mover, moverPos);
    case 0x37:
        return fn_80087B0C((Actor *) target, (Actor *) mover, moverPos);
    case 0x3A:
        return fn_8008EBF0(target, mover, moverPos);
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
        fn_80085D84(tick, actor);
        break;
    case 0x13:
        TickAttachedProjectile(tick, actor);
        break;
    case 0x3:
        fn_8004D530(tick, actor);
        break;
    case 0x4:
        TickActorType4Swing(tick, actor);
        break;
    case 0x5:
        DispatchChampionBallMarker(tick, actor);
        break;
    case 0x6:
        fn_80035650(tick, actor);
        break;
    case 0x7:
        fn_80037240(tick, actor);
        break;
    case 0x8:
        fn_80041CD4(tick, actor);
        break;
    case 0x9:
        fn_800432E4(tick, actor);
        break;
    case 0xA:
        fn_8004DB6C(tick, actor);
        break;
    case 0xC:
        fn_8004ADBC(tick, actor);
        break;
    case 0xF:
        fn_8004A284(tick, actor);
        break;
    case 0xD:
        fn_8004869C(tick, actor);
        break;
    case 0x11:
        fn_8004F024(tick, actor);
        break;
    case 0x12:
        fn_800512D0(tick, actor);
        break;
    case 0x18:
        fn_80056FC4(tick, actor);
        break;
    case 0x1C:
        fn_80058454(tick, actor);
        break;
    case 0x1D:
        fn_8005AEE8(tick, actor);
        break;
    case 0x1E:
        fn_8005A46C(tick, actor);
        break;
    case 0x1F:
    case 0x25:
    case 0x42:
        TickActorCode1F(tick, actor);
        break;
    case 0x20:
        fn_8005FCD8(tick, actor);
        break;
    case 0x21:
        TickGadget(tick, actor);
        break;
    case 0x22:
        fn_80067A94(tick, actor);
        break;
    case 0x26:
        fn_80066F40(tick, actor);
        break;
    case 0x29:
        fn_80073530(tick, actor);
        break;
    case 0x2A:
        fn_800742EC(tick, actor);
        break;
    case 0x28:
        fn_80078E10(tick, actor);
        break;
    case 0x3D:
        fn_800788B4(tick, actor);
        break;
    case 0x2E:
        fn_80076B50(tick, actor);
        break;
    case 0x2D:
        fn_80078114(tick, actor);
        break;
    case 0x33:
        fn_80077B4C(tick, actor);
        break;
    case 0x31:
        fn_8007CD00(tick, actor);
        break;
    case 0x32:
        UpdateTurningActor((Scene *) tick, (Actor *) actor);
        break;
    case 0x35:
        TickActorCode35(tick, actor);
        break;
    case 0x36:
        fn_80086A24(tick, actor);
        break;
    case 0x37:
        fn_80087C80(tick, actor);
        break;
    case 0x38:
        fn_8004A870(tick, actor);
        break;
    case 0x39:
        fn_8008CB1C(tick, actor);
        break;
    case 0x3A:
        fn_8008EEF4(tick, actor);
        break;
    case 0x3B:
        fn_8008DF74(tick, actor);
        break;
    case 0x3C:
        fn_8008FA00(tick, actor);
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
