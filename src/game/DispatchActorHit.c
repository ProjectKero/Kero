#include <stddef.h>

#include "game/ActorCode.h"
#include "game/Actor.h"
#include "game/DispatchActorHit.h"
#include "game/Scene.h"
#include "game/MeshParticleBurst.h"
#include "game/Trampoline.h"
#include "game/TargetWeb.h"
#include "game/Fly.h"
#include "game/LilyPad.h"
#include "game/FrogLauncher.h"
#include "game/Slimy.h"
#include "game/TinyTee.h"
#include "game/Smushy.h"
#include "game/Cloud.h"
#include "game/MammothEvent.h"
#include "game/Snake.h"
#include "game/ShapeEffect.h"
#include "game/DinoBird.h"
#include "game/SpinSwitch.h"
#include "game/FrogTeleporter.h"
#include "game/ElectricBall.h"
#include "game/BlizzardMonster.h"
#include "game/Bomb.h"
#include "game/Chomp.h"
#include "game/BillboardNumberActor.h"
#include "game/BubbleGhost.h"
#include "game/Clod.h"
#include "game/BubbleTower.h"
#include "game/Frozo.h"
#include "game/FlyingWhale.h"
#include "game/Target.h"
#include "game/Ufo.h"
#include "game/BlackHole.h"
#include "game/MeteorCrater.h"
#include "game/MysterySpace.h"
#include "game/BubblePost.h"
#include "game/Tube.h"
#include "game/Switch.h"
#include "game/Salamander.h"
#include "game/Elevator.h"
#include "game/LaunchPad.h"
#include "game/DirtClod.h"
#include "game/SquareTarget.h"
#include "musyx/musyx.h"
#include "game/ModelNodeDraw.h"
#include "game/ShapeEffectExtraData.h"
#include "game/SpinSwitchExtraData.h"
#include "game/BubblePostExtraData.h"
#include "game/ElevatorExtraData.h"
#include "game/DirtClodExtraData.h"
#include "game/MeteorSmokeExtraData.h"
#include "game/SquareTargetExtraData.h"
#include "game/WaterSplashExtraData.h"
#include "game/MammothEventExtraData.h"
#include "game/BlackHoleExtraData.h"
#include "game/BlizzardMonsterExtraData.h"
#include "game/BombExtraData.h"
#include "game/BonusBubbleExtraData.h"
#include "game/BubbleGhostExtraData.h"
#include "game/BubbleTowerExtraData.h"
#include "game/ChompExtraData.h"
#include "game/ClodExtraData.h"
#include "game/CloudExtraData.h"
#include "game/CraneArmExtraData.h"
#include "game/DinoBirdExtraData.h"
#include "game/ElectricBallExtraData.h"
#include "game/ExplosionExtraData.h"
#include "game/FlyExtraData.h"
#include "game/FrogLauncherExtraData.h"
#include "game/FrogTeleporterState.h"
#include "game/FrozoExtraData.h"
#include "game/GrassBurstExtraData.h"
#include "game/LaunchPadExtraData.h"
#include "game/LilyPadExtraData.h"
#include "game/MeteorCraterExtraData.h"
#include "game/FlyingWhaleExtraData.h"
#include "game/MysterySpaceExtraData.h"
#include "game/SalamanderExtraData.h"
#include "game/SlimyExtraData.h"
#include "game/SmushyExtraData.h"
#include "game/SnakeState.h"
#include "game/TrampolineExtraData.h"
#include "game/SwitchExtraData.h"
#include "game/TargetExtraData.h"
#include "game/TinyTeeExtraData.h"
#include "game/UfoBeamExtraData.h"
#include "game/UfoExtraData.h"

/**
 * @note Address: 0x8003E6B8
 * @note Size: 0x244
 * @note Match: 100%
 *
 * Makes `ctx` an actor of the given code (type 12, subtype `code`) and
 * allocates its extra data; a new bonus bubble is also filled in. Each
 * case's size is its extra data struct. An unlisted code leaves `size`
 * unset; the game then allocates `code` bytes.
 */
void InitCtxSubtypeAndAllocExtraData(Actor *ctx, s32 code) {
    u32 size;

    ctx->type = ACTOR_TYPE_ANIM_BLEND;
    ctx->subtype = code;

    switch (code) {
    case ACTOR_CODE_NONE:
        size = 0x0;
        break;
    case ACTOR_CODE_MESH_PARTICLE_BURST:
        size = MeshBurstGroupsSize(ctx) + 0x34;
        break;
    case ACTOR_CODE_TRAMPOLINE:
        size = sizeof(TrampolineExtraData);
        break;
    case ACTOR_CODE_FLY:
        size = sizeof(FlyExtraData);
        break;
    case ACTOR_CODE_LILY_PAD:
        size = sizeof(LilyPadExtraData);
        break;
    case ACTOR_CODE_FROG_LAUNCHER:
        size = sizeof(FrogLauncherExtraData);
        break;
    case ACTOR_CODE_SLIMY:
        size = sizeof(SlimyExtraData);
        break;
    case ACTOR_CODE_TINY_TEE:
        size = sizeof(TinyTeeExtraData);
        break;
    case ACTOR_CODE_SMUSHY:
        size = sizeof(SmushyExtraData);
        break;
    case ACTOR_CODE_CLOUD:
        size = sizeof(CloudExtraData);
        break;
    case ACTOR_CODE_MAMMOTH_EVENT:
        size = sizeof(MammothEventExtraData);
        break;
    case ACTOR_CODE_UNUSED_0B: /* nothing makes this code, and it has no handlers */
        size = 0x2C;
        break;
    case ACTOR_CODE_SNAKE:
        size = sizeof(SnakeExtraData);
        break;
    case ACTOR_CODE_DINO_BIRD:
        size = sizeof(DinoBirdExtraData);
        break;
    case ACTOR_CODE_SHAPE_EFFECT:
        size = sizeof(ShapeEffectExtraData);
        break;
    case ACTOR_CODE_SPIN_SWITCH:
        size = sizeof(SpinSwitchExtraData);
        break;
    case ACTOR_CODE_SPIN_SWITCH_BASE:
        size = 0x0;
        break;
    case ACTOR_CODE_TARGET_WEB:
        size = sizeof(TrampolineExtraData);
        break;
    case ACTOR_CODE_UNUSED_17:
        size = 0x0;
        break;
    case ACTOR_CODE_FROG_TELEPORTER:
        size = sizeof(FrogTeleporterExtraData);
        break;
    case ACTOR_CODE_ELECTRIC_BALL:
        size = sizeof(ElectricBallExtraData);
        break;
    case ACTOR_CODE_BLIZZARD_MONSTER:
        size = sizeof(BlizzardMonsterExtraData);
        break;
    case ACTOR_CODE_BOMB:
        size = sizeof(BombExtraData);
        break;
    case ACTOR_CODE_CHOMP:
        size = sizeof(ChompExtraData);
        break;
    case ACTOR_CODE_BONUS_BUBBLE:
    case ACTOR_CODE_EVENT_BONUS_BUBBLE:
        size = sizeof(BonusBubbleExtraData);
        break;
    case ACTOR_CODE_BUBBLE_GHOST:
        size = sizeof(BubbleGhostExtraData);
        break;
    case ACTOR_CODE_CLOD:
        size = sizeof(ClodExtraData);
        break;
    case ACTOR_CODE_BUBBLE_TOWER:
        size = sizeof(BubbleTowerExtraData);
        break;
    case ACTOR_CODE_UNUSED_23:
        size = 0x0;
        break;
    case ACTOR_CODE_BUBBLE_TOWER_PART:
        size = sizeof(BubbleTowerPartExtraData);
        break;
    case ACTOR_CODE_FROZO:
        size = sizeof(FrozoExtraData);
        break;
    case ACTOR_CODE_FLYING_WHALE:
        size = sizeof(FlyingWhaleExtraData);
        break;
    case ACTOR_CODE_TARGET:
        size = sizeof(TargetExtraData);
        break;
    case ACTOR_CODE_UFO:
        size = sizeof(UfoExtraData);
        break;
    case ACTOR_CODE_UFO_SAUCER:
        size = sizeof(UfoSaucerExtraData);
        break;
    case ACTOR_CODE_UFO_BEAM:
        size = sizeof(UfoBeamExtraData);
        break;
    case ACTOR_CODE_BLACK_HOLE:
        size = sizeof(BlackHoleExtraData);
        break;
    case ACTOR_CODE_BLACK_HOLE_TAG:
        size = sizeof(BlackHoleTagExtraData);
        break;
    case ACTOR_CODE_METEOR_CRATER:
        size = sizeof(MeteorCraterExtraData);
        break;
    case ACTOR_CODE_EXPLOSION:
        size = sizeof(ExplosionExtraData);
        break;
    case ACTOR_CODE_METEOR_SMOKE:
        size = sizeof(MeteorSmokeExtraData);
        break;
    case ACTOR_CODE_MYSTERY_SPACE:
        size = sizeof(MysterySpaceExtraData);
        break;
    case ACTOR_CODE_CRANE_ARM:
        size = sizeof(CraneArmExtraData);
        break;
    case ACTOR_CODE_BUBBLE_POST:
        size = sizeof(BubblePostExtraData);
        break;
    case ACTOR_CODE_TUBE:
        size = 0x0;
        break;
    case ACTOR_CODE_SWITCH:
        size = sizeof(SwitchExtraData);
        break;
    case ACTOR_CODE_GRASS_BURST:
        size = sizeof(GrassBurstExtraData);
        break;
    case ACTOR_CODE_SALAMANDER:
        size = sizeof(SalamanderExtraData);
        break;
    case ACTOR_CODE_ELEVATOR:
        size = sizeof(ElevatorExtraData);
        break;
    case ACTOR_CODE_LAUNCH_PAD:
        size = sizeof(LaunchPadExtraData);
        break;
    case ACTOR_CODE_DIRT_CLOD:
        size = sizeof(DirtClodExtraData);
        break;
    case ACTOR_CODE_WATER_SPLASH:
        size = sizeof(WaterSplashExtraData);
        break;
    case ACTOR_CODE_SQUARE_TARGET:
        size = sizeof(SquareTargetExtraData);
        break;
    default:
        break;
    }

    if (size != 0) {
        if (AllocExtraBuffer(ctx, size, 0) != NULL) {
            switch (code) {
            case ACTOR_CODE_BONUS_BUBBLE:
            case ACTOR_CODE_EVENT_BONUS_BUBBLE:
                InitBonusBubble(ctx);
                break;
            }
        }
    }
}

/**
 * @note Address: 0x8003E518
 * @note Size: 0x1A0
 * @note Match: 100%
 *
 * The per-frame counterpart of DispatchActorHit: runs the tick handler of `actor`
 * by its subtype through a 67-slot jump table (most slots do nothing), passing
 * `tick` and `actor` on to it. Always returns 0. Subtypes 0x1F, 0x25 and
 * 0x42 share TickBonusBubble.
 */
s32 DispatchActorTick(Scene *scene, Actor *actor) {
    switch (actor->subtype) {
    case ACTOR_CODE_MESH_PARTICLE_BURST:
        TickMeshParticleBurst(scene, actor);
        break;
    case ACTOR_CODE_TRAMPOLINE:
        TickTrampoline(scene, actor);
        break;
    case ACTOR_CODE_TARGET_WEB:
        TickTargetWeb(scene, actor);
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
    case ACTOR_CODE_SHAPE_EFFECT:
        TickShapeEffect(scene, actor);
        break;
    case ACTOR_CODE_DINO_BIRD:
        TickDinoBird(scene, actor);
        break;
    case ACTOR_CODE_SPIN_SWITCH:
        TickSpinSwitch(scene, actor);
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
    case ACTOR_CODE_FLYING_WHALE:
        TickFlyingWhale(scene, actor);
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
        TickCraneArm(scene, actor);
        break;
    case ACTOR_CODE_BUBBLE_POST:
        TickBubblePost(scene, actor);
        break;
    case ACTOR_CODE_TUBE:
        TickTube(scene, actor);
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

/**
 * @note Address: 0x8003E43C
 * @note Size: 0xDC
 * @note Match: 100%
 *
 * Runs the hit handler for `target`, a node a moving actor (`mover`) ran
 * into; `moverPos` is the mover's position (its +0x38) or a probe
 * position. Every movement state calls this as
 * `DispatchActorHit(hitNode, self, self + 0x38)`.
 *
 * Dispatches on `target->subtype` through a 67-slot jump table (most
 * slots return 0) and tail-calls the mapped handler with the same three
 * arguments. Two case groups share a handler: 0x1F/0x42 call HitBonusBubble
 * and 0x28/0x2C call HitUfo.
 */
s32 DispatchActorHit(Actor *target, Actor *mover, Vec *moverPos) {
    switch (target->subtype) {
    case 2:
        return HitTrampoline(target, mover, moverPos);
    case 4:
        return HitLilyPad(target, mover, moverPos);
    case ACTOR_CODE_SPIN_SWITCH:
        return HitSpinSwitch(target, mover, moverPos);
    case ACTOR_CODE_SPIN_SWITCH_BASE:
        return HitSpinSwitchBase(target, mover, moverPos);
    case ACTOR_CODE_TARGET_WEB:
        return HitTargetWeb(target, mover, moverPos);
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
