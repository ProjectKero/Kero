#include <dolphin/types.h>
#include "game/ActorCode.h"
#include "game/InitCtxSubtypeAndAllocExtraData.h"
#include "game/AllocExtraBuffer.h"
#include "game/MeshBurstGroupsSize.h"
#include "game/BillboardNumberActor.h"
#include "game/Unused0FExtraData.h"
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
#include "game/FrogLauncher.h"
#include "game/FrogLauncherExtraData.h"
#include "game/FrogTeleporterState.h"
#include "game/FrozoExtraData.h"
#include "game/GrassBurstExtraData.h"
#include "game/LaunchPadExtraData.h"
#include "game/LilyPadExtraData.h"
#include "game/MeteorCraterExtraData.h"
#include "game/MountaintopExtraData.h"
#include "game/DolphinRuntimeState.h"
#include "game/MysterySpaceExtraData.h"
#include "game/MysterySpace.h"
#include "game/SalamanderExtraData.h"
#include "game/SlimyExtraData.h"
#include "game/SmushyExtraData.h"
#include "game/SnakeState.h"
#include "game/SpiderwebExtraData.h"
#include "game/SwitchExtraData.h"
#include "game/TargetExtraData.h"
#include "game/TinyTeeExtraData.h"
#include "game/TinyTee.h"
#include "game/UfoBeamExtraData.h"
#include "game/UfoExtraData.h"

/**
 * @note Address: 0x8003E6B8
 * @note Size: 0x244
 * @note Match: 100.00% (fuzzy) 0 (objcmp) 2 (rawdiff)
 *
 * Makes `ctx` an actor of the given code (type 12, subtype `code`) and
 * allocates its extra data; a new bonus bubble is also filled in. Each
 * case's size is its extra data struct.
 *
 * The cases are in retail's order (that of their bodies), not by value. An
 * unlisted code leaves `size` unset, and in retail as here the register
 * then still holds `code`, so that many bytes are allocated.
 */
void InitCtxSubtypeAndAllocExtraData(Actor *ctx, s32 code) {
    u8 *base = (u8 *) ctx;
    u32 size;

    ctx->type = ACTOR_TYPE_ANIM_BLEND;
    ctx->subtype = (u8) code;

    switch ((u32) code) {
    case ACTOR_CODE_FF:
        size = 0x0;
        break;
    case ACTOR_CODE_UNUSED_01:
        size = MeshBurstGroupsSize(ctx) + 0x34;
        break;
    case ACTOR_CODE_SPIDERWEB_TRAMPOLINE:
        size = sizeof(SpiderwebExtraData);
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
    case ACTOR_CODE_UNUSED_0F:
        size = sizeof(Unused0FExtraData);
        break;
    case ACTOR_CODE_SPIN_SWITCH:
        size = sizeof(SpinSwitchExtraData);
        break;
    case ACTOR_CODE_SPIN_SWITCH_BASE:
        size = 0x0;
        break;
    case ACTOR_CODE_SPIDER_WEB:
        size = sizeof(SpiderwebExtraData);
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
    case ACTOR_CODE_MOUNTAINTOP:
        size = sizeof(MountaintopExtraData);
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
                InitBonusBubble((Actor *) ctx);
                break;
            }
        }
    }
}
