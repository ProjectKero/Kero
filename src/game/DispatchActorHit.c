#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/Actor.h"
#include "game/DispatchActorHit.h"
#include "game/Scene.h"
#include "game/TickMeshParticleBurst.h"
#include "game/TickSpiderwebTrampoline.h"
#include "game/TickSpiderWeb.h"
#include "game/TickFly.h"
#include "game/TickLilyPad.h"
#include "game/TickFrogLauncher.h"
#include "game/TickSlimy.h"
#include "game/TickTinyTee.h"
#include "game/TickSmushy.h"
#include "game/TickCloud.h"
#include "game/sweep_data/TickMammothEvent.h"
#include "game/TickSnake.h"
#include "game/TickActorCode0F.h"
#include "game/TickDinoBird.h"
#include "game/TickActorCode11.h"
#include "game/TickFrogTeleporter.h"
#include "game/TickElectricBall.h"
#include "game/TickBlizzardMonster.h"
#include "game/TickBomb.h"
#include "game/TickChomp.h"
#include "game/TickBonusBubble.h"
#include "game/TickBubbleGhost.h"
#include "game/sweep_data/TickClod.h"
#include "game/TickBubbleTower.h"
#include "game/TickFrozo.h"
#include "game/TickMountaintop.h"
#include "game/TickTarget.h"
#include "game/TickUfo.h"
#include "game/TickUfoBeam.h"
#include "game/TickBlackHole.h"
#include "game/TickMeteorCrater.h"
#include "game/TickExplosion.h"
#include "game/TickMysterySpace.h"
#include "game/StartCraneArm.h"
#include "game/BubblePost.h"
#include "game/TickActorCode36.h"
#include "game/TickSwitch.h"
#include "game/TickGrassBurst.h"
#include "game/TickSalamander.h"
#include "game/TickElevator.h"
#include "game/TickLaunchPad.h"
#include "game/TickDirtClod.h"
#include "game/TickWaterSplash.h"
#include "game/SquareTarget.h"
#include "game/sweep_data/DispatchActorTick.h"
#include "game/HitBonusBubble.h"
#include "game/HitTowerBonusBubble.h"
#include "game/HitTinyTee.h"
#include "game/HitCloud.h"
#include "game/HitSnake.h"
#include "game/HitFrogTeleporter.h"
#include "game/ActorCounterByte0x1E_2.h"
#include "game/HitSpiderWeb.h"
#include "game/HitLilyPad.h"
#include "game/HitActorCode11.h"
#include "game/HitActorCode16.h"
#include "game/HitBubbleTowerPart.h"
#include "game/HitUfo.h"
#include "game/HitBlackHole.h"
#include "game/HitBlackHoleTag.h"
#include "game/HitSpiderwebTrampoline.h"
#include "game/HitSwitch.h"
#include "game/HitElevator.h"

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
 * groups share a handler: 0x1F/0x42 call HitBonusBubble and 0x28/0x2C call
 * HitUfo.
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
        return HitSpiderwebTrampoline(target, mover, moverPos);
    case 4:
        return HitLilyPad(target, mover, moverPos);
    case ACTOR_CODE_11:
        return HitActorCode11(target, mover, moverPos);
    case ACTOR_CODE_16:
        return HitActorCode16(target, mover, moverPos);
    case ACTOR_CODE_SPIDER_WEB:
        return HitSpiderWeb(target, mover, moverPos);
    case 7:
        return HitTinyTee(target, mover, moverPos);
    case ACTOR_CODE_CLOUD:
        return HitCloud(target, mover, moverPos);
    case ACTOR_CODE_SNAKE:
        return HitSnake(target, mover, moverPos);
    case ACTOR_CODE_FROG_TELEPORTER:
        return HitFrogTeleporter(target, mover, moverPos);
    case ACTOR_CODE_BLIZZARD_MONSTER:
        return HitBlizzardMonster(target, mover, moverPos);
    case ACTOR_CODE_BONUS_BUBBLE:
    case ACTOR_CODE_EVENT_BONUS_BUBBLE:
        return HitBonusBubble(target, mover, moverPos);
    case ACTOR_CODE_BUBBLE_TOWER_PART:
        return HitBubbleTowerPart(target, mover, moverPos);
    case ACTOR_CODE_TOWER_BONUS_BUBBLE:
        return HitTowerBonusBubble(target, mover, moverPos);
    case ACTOR_CODE_UFO:
    case ACTOR_CODE_UFO_SAUCER:
        return HitUfo(target, mover, moverPos);
    case ACTOR_CODE_BLACK_HOLE:
        return HitBlackHole(target, mover, moverPos);
    case ACTOR_CODE_BLACK_HOLE_TAG:
        return HitBlackHoleTag(target, mover, moverPos);
    case ACTOR_CODE_BUBBLE_POST:
        return HitBubblePost(target, mover, moverPos);
    case ACTOR_CODE_SWITCH:
        return HitSwitch(target, mover, moverPos);
    case ACTOR_CODE_ELEVATOR:
        return HitElevator(target, mover, moverPos);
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
 * share TickBonusBubble.
 */
s32 DispatchActorTick(Scene *scene, Actor *actor) {
    switch (actor->subtype) {
    case ACTOR_CODE_01:
        TickMeshParticleBurst(scene, actor);
        break;
    case ACTOR_CODE_SPIDERWEB_TRAMPOLINE:
        TickSpiderwebTrampoline(scene, actor);
        break;
    case ACTOR_CODE_SPIDER_WEB:
        TickSpiderWeb(scene, actor);
        break;
    case ACTOR_CODE_FLY:
        TickFly(scene, actor);
        break;
    case ACTOR_CODE_LILY_PAD:
        TickLilyPad(scene, actor);
        break;
    case ACTOR_CODE_FROG_LAUNCHER:
        TickFrogLauncher(scene, actor);
        break;
    case ACTOR_CODE_SLIMY:
        TickSlimy(scene, actor);
        break;
    case ACTOR_CODE_TINY_TEE:
        TickTinyTee(scene, actor);
        break;
    case ACTOR_CODE_SMUSHY:
        TickSmushy(scene, actor);
        break;
    case ACTOR_CODE_CLOUD:
        TickCloud(scene, actor);
        break;
    case ACTOR_CODE_MAMMOTH_EVENT:
        TickMammothEvent(scene, actor);
        break;
    case ACTOR_CODE_SNAKE:
        TickSnake(scene, actor);
        break;
    case ACTOR_CODE_0F:
        TickActorCode0F(scene, actor);
        break;
    case ACTOR_CODE_DINO_BIRD:
        TickDinoBird(scene, actor);
        break;
    case ACTOR_CODE_11:
        TickActorCode11(scene, actor);
        break;
    case ACTOR_CODE_FROG_TELEPORTER:
        TickFrogTeleporter(scene, actor);
        break;
    case ACTOR_CODE_ELECTRIC_BALL:
        TickElectricBall(scene, actor);
        break;
    case ACTOR_CODE_BLIZZARD_MONSTER:
        TickBlizzardMonster(scene, actor);
        break;
    case ACTOR_CODE_BOMB:
        TickBomb(scene, actor);
        break;
    case ACTOR_CODE_CHOMP:
        TickChomp(scene, actor);
        break;
    case ACTOR_CODE_BONUS_BUBBLE:
    case ACTOR_CODE_TOWER_BONUS_BUBBLE:
    case ACTOR_CODE_EVENT_BONUS_BUBBLE:
        TickBonusBubble(scene, actor);
        break;
    case ACTOR_CODE_BUBBLE_GHOST:
        TickBubbleGhost(scene, actor);
        break;
    case ACTOR_CODE_CLOD:
        TickClod(scene, actor);
        break;
    case ACTOR_CODE_BUBBLE_TOWER:
        TickBubbleTower(scene, actor);
        break;
    case ACTOR_CODE_FROZO:
        TickFrozo(scene, actor);
        break;
    case ACTOR_CODE_MOUNTAINTOP:
        TickMountaintop(scene, actor);
        break;
    case ACTOR_CODE_TARGET:
        TickTarget(scene, actor);
        break;
    case ACTOR_CODE_UFO:
        TickUfo(scene, actor);
        break;
    case ACTOR_CODE_UFO_BEAM:
        TickUfoBeam(scene, actor);
        break;
    case ACTOR_CODE_BLACK_HOLE:
        TickBlackHole(scene, actor);
        break;
    case ACTOR_CODE_METEOR_CRATER:
        TickMeteorCrater(scene, actor);
        break;
    case ACTOR_CODE_EXPLOSION:
        TickExplosion(scene, actor);
        break;
    case ACTOR_CODE_MYSTERY_SPACE:
        TickMysterySpace(scene, actor);
        break;
    case ACTOR_CODE_CRANE_ARM:
        TickCraneArm((Scene *) scene, (Actor *) actor);
        break;
    case ACTOR_CODE_BUBBLE_POST:
        TickBubblePost(scene, actor);
        break;
    case ACTOR_CODE_36:
        TickActorCode36(scene, actor);
        break;
    case ACTOR_CODE_SWITCH:
        TickSwitch(scene, actor);
        break;
    case ACTOR_CODE_GRASS_BURST:
        TickGrassBurst(scene, actor);
        break;
    case ACTOR_CODE_SALAMANDER:
        TickSalamander(scene, actor);
        break;
    case ACTOR_CODE_ELEVATOR:
        TickElevator(scene, actor);
        break;
    case ACTOR_CODE_LAUNCH_PAD:
        TickLaunchPad(scene, actor);
        break;
    case ACTOR_CODE_DIRT_CLOD:
        TickDirtClod(scene, actor);
        break;
    case ACTOR_CODE_WATER_SPLASH:
        TickWaterSplash(scene, actor);
        break;
    case ACTOR_CODE_SQUARE_TARGET:
        TickSquareTarget(scene, actor);
        break;
    }
    return 0;
}
