// city4.db: 52 events, 254 subroutines (61 script starts, 152 orphan functions); 45879 code words, 45879 emitted (15 unreachable) (tools/kerovm_decompile.py)
/* script resources the code names (GetKeroResource index: name; users)
 *     1  BLIZZARD_MONSTER_EFFECT_PARTICLES_1; attach_blizzard_monster_effect
 *     2  BLIZZARD_MONSTER_EFFECT_PARTICLES_2; attach_blizzard_monster_effect
 *     3  SMUSHY_BURST_EFFECT_QUAD_PARTICLES; play_smushy_burst_effect
 *     4  PARTICLES_4; orphan_00200
 *     5  CLOUD_EFFECT_PARTICLES; attach_cloud_effect
 *     6  EXPLOSION_6; orphan_00339
 *     8  TIMING_GIMMICK_EFFECT_PARTICLES_1; attach_timing_gimmick_effect
 *    11  TIMING_GIMMICK_EFFECT_QUAD_PARTICLES_1; attach_timing_gimmick_effect
 *    12  TIMING_GIMMICK_EFFECT_PARTICLES_2; attach_timing_gimmick_effect
 *    13  TIMING_GIMMICK_EFFECT_QUAD_PARTICLES_2; attach_timing_gimmick_effect
 *    14  QUAD_PARTICLES_14; orphan_005AC
 *    15  CLOD_EFFECT_QUAD_PARTICLES; attach_clod_effect
 *    17  MYSTERY_SPACE_EFFECT_PARTICLES_1; init_mystery_space_effect
 *    18  MYSTERY_SPACE_EFFECT_PARTICLES_2; init_mystery_space_effect
 *    19  MYSTERY_SPACE_EFFECT_RIBBON_POOL; init_mystery_space_effect
 *    20  MYSTERY_SPACE_EFFECT_PARTICLES_3; init_mystery_space_effect
 *    21  MYSTERY_SPACE_BEAM_WAVE_POOL_1M; play_mystery_space_beam
 *    22  MYSTERY_SPACE_BEAM_WAVE_POOL_2M; play_mystery_space_beam
 *    23  QUAD_PARTICLES_23; sub_008A5
 *    24  QUAD_PARTICLES_24; sub_008A5
 *    25  PARTICLES_25; sub_008A5
 *    26  GOLD_FLY_EFFECT_QUAD_PARTICLES; attach_gold_fly_effect
 *    27  GOLD_FLY_EFFECT_PARTICLES_1; attach_gold_fly_effect
 *    28  GOLD_FLY_EFFECT_PARTICLES_2; attach_gold_fly_effect
 *    29  POISON_FLY_EFFECT_PARTICLES; attach_poison_fly_effect
 *    30  POISON_FLY_EFFECT_QUAD_PARTICLES; attach_poison_fly_effect
 *    31  UFO_FRONT_EFFECT_QUAD_PARTICLES; make_ufo_front_effect
 *    32  QUAD_PARTICLES_32; orphan_00B83
 *    33  QUAD_PARTICLES_33; orphan_00B83
 *    35  EXPLOSION_35; orphan_00B83
 *    37  QUAD_PARTICLES_37; orphan_00CD2
 *    38  QUAD_PARTICLES_38; orphan_00CD2
 *    39  LAUNCH_PAD_EFFECT_PARTICLES; attach_launch_pad_effect
 *    40  METEOR_CRATER_EXPLOSION; play_meteor_crater_explosion
 *    41  METEOR_CRATER_EXPLOSION_TRAIL_POOL; play_meteor_crater_explosion
 *    42  METEOR_CRATER_EXPLOSION_QUAD_PARTICLES; play_meteor_crater_explosion
 *    43  METEOR_CRATER_TRAIL_WAVE_POOL_1; play_meteor_crater_trail
 *    44  METEOR_CRATER_TRAIL_WAVE_POOL_2; play_meteor_crater_trail
 *    45  WATER_SPLASH_PARTICLES_1; play_water_splash_particles
 *    46  WATER_SPLASH_PARTICLES_2; play_water_splash_particles
 *    48  QUAD_PARTICLES_48; orphan_01108
 *    49  TRAIL_POOL_49; sub_02C8F
 *    50  RIBBON_POOL_50; sub_02C8F
 *    51  WAVE_POOL_51; sub_02C8F
 *    52  WAVE_POOL_52; sub_02C8F
 *    53  WAVE_POOL_53; sub_02C8F
 *    54  RIBBON_POOL_54; sub_02C8F
 *    55  PARTICLES_55; sub_02C8F
 *    56  PACKED_PARTICLES_56; sub_02C8F
 *    57  NOISE_POOL_57; sub_03046
 *    58  NOISE_POOL_58; sub_03046
 *    59  PACKED_PARTICLES_59; sub_03046
 *    60  TEX_ANIM_60; sub_03046
 *    68  INTRO_CURVES_68; event_29
 */

/* unreachable:
  00000  0x002a  OpNop
*/

attach_blizzard_monster_effect(arg0) {  // 00001
    var animation_node;
    var local_3 = AllocActor(ACTOR_TYPE_PARTICLE, arg0, 1 | HI);
    if (local_3) {
        SetActorPos(local_3, 0, 1.0f, 0);
        animation_node = AllocAnimationNode(arg0, 9, 0);
        if (!animation_node) {
            ReleaseActor(local_3);
            local_3 = 0;
        } else {
            SetAnimationTarget(animation_node, local_3);
            AllocTaskAndApplySpawnTemplateInline1(local_3, 0, 32, BLIZZARD_MONSTER_EFFECT_PARTICLES_1);
            SetTaskSpeedSpread(local_3, 0, 0.1f);
            SetTaskSizeSpread(local_3, 0, 0.1f);
            SetTaskColorSpread(local_3, 0, 0.1f, 0, 0, 0);
            SetTaskRadius(local_3, 0, 1.0f);
            AllocTaskAndApplySpawnTemplateInline1(local_3, 1, 128, BLIZZARD_MONSTER_EFFECT_PARTICLES_2);
            SetTaskSpeedSpread(local_3, 1, 0.1f);
            SetTaskSizeSpread(local_3, 1, 0.1f);
            SetTaskColorSpread(local_3, 1, 0.1f, 0, 0, 0);
            SetTaskRadius(local_3, 1, 1.0f);
            ClearActorFlags(local_3, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
            SetActorFlags(local_3, ACTOR_FLAG_DYNAMIC);
            SetParticleRotateHook(local_3, 1);
        }
    }
    var local_2 = local_3;
    return local_2;
}

play_smushy_burst_effect(arg0, arg1) {  // 00114
    var animation_node;
    var local_2 = AllocActor(ACTOR_TYPE_PARTICLE, arg0, -1);
    if (local_2) {
        animation_node = AllocAnimationNode(arg0, 9, 0);
        if (!animation_node) {
            ReleaseActor(local_2);
            local_2 = 0;
        } else {
            ClearActorFlags(local_2, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
            SetActorFlags(local_2, ACTOR_FLAG_DYNAMIC);
            SetAnimationTarget(animation_node, local_2);
            SetAnimationPlacePoint(animation_node, 0, 1.2f, 0);
            SpawnQuadParticleTask(local_2, 0, 40, SMUSHY_BURST_EFFECT_QUAD_PARTICLES, GetActor(632));
            SetTaskFlags(local_2, 0, PARTICLE_TASK_PAUSED | PARTICLE_TASK_CONE_EDGE | PARTICLE_TASK_JITTER_ALONG_VELOCITY);
            SetTaskCone(0, local_2, 0, 1.0f);
            SetTaskParticleSpin(local_2, 0, 60.0f);
            Wait(3);
            ClearTaskFlags(local_2, -1, PARTICLE_TASK_PAUSED);
            Wait(5);
            SetTaskFlags(local_2, -1, PARTICLE_TASK_PAUSED);
            Wait(150);
            ReleaseActor(animation_node);
            ReleaseActor(local_2);
        }
    }
    return;
}

orphan_00200(arg0) {
    var animation_node;
    var local_3 = AllocActor(ACTOR_TYPE_PARTICLE, arg0, 1 | HI);
    if (local_3) {
        animation_node = AllocAnimationNode(arg0, 9, 0);
        if (!animation_node) {
            ReleaseActor(local_3);
            local_3 = 0;
        } else {
            SetAnimationTarget(animation_node, local_3);
            AllocTaskAndApplySpawnTemplateInline1(local_3, 0, 256, PARTICLES_4);
            SetTaskSpeedSpread(local_3, 0, 0.05f);
            SetTaskSizeSpread(local_3, 0, 0.05f);
            ClearActorFlags(local_3, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
            SetActorFlags(local_3, ACTOR_FLAG_DYNAMIC);
        }
    }
    var local_2 = local_3;
    return local_2;
}

attach_cloud_effect(arg0) {  // 00292
    var animation_node;
    SpawnPositionedSfxEmitterActor(356, arg0, 0, -10.0f, 0, 30.0f);
    var local_3 = AllocActor(ACTOR_TYPE_PARTICLE, arg0, 1 | HI);
    if (local_3) {
        animation_node = AllocAnimationNode(arg0, 9, 0);
        if (!animation_node) {
            ReleaseActor(local_3);
            local_3 = 0;
        } else {
            SetAnimationTarget(animation_node, local_3);
            AllocTaskAndApplySpawnTemplateInline1(local_3, 0, 256, CLOUD_EFFECT_PARTICLES);
            SetTaskSpeedSpread(local_3, 0, 0.05f);
            SetTaskSizeSpread(local_3, 0, 0.05f);
            ClearActorFlags(local_3, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
            SetActorFlags(local_3, ACTOR_FLAG_DYNAMIC);
        }
    }
    var local_2 = local_3;
    return local_2;
}

orphan_00339(arg0, arg1, arg2, arg3) {
    var explosion = InitExplosion(arg0, arg1, EXPLOSION_6, 0, -0.1f, 0);
    LinkAlphaFollower(arg1, arg2);
    return;
}

attach_timing_gimmick_effect(arg0) {  // 0035F
    var animation_node, animation_node_2;
    var local_3 = AllocActor(ACTOR_TYPE_PARTICLE, arg0, 1 | HI);
    var local_5 = AllocActor(ACTOR_TYPE_PARTICLE, arg0, 1 | HI);
    if (local_3 && local_5) {
        animation_node = AllocAnimationNode(arg0, 9, 0);
        animation_node_2 = AllocAnimationNode(arg0, 9, 0);
        if (!(animation_node && animation_node_2)) {
            ReleaseActor(local_3);
            ReleaseActor(local_5);
            local_3 = 0;
            local_5 = 0;
        } else {
            ClearActorFlags(local_3, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
            SetActorFlags(local_3, ACTOR_FLAG_DYNAMIC);
            SetAnimationTarget(animation_node, local_3);
            SetAnimationPlacePoint(animation_node, 0, 0.4f, 5.0f);
            SpawnQuadParticleTask(local_3, 2, 15, TIMING_GIMMICK_EFFECT_QUAD_PARTICLES_1, GetActor(27));
            SetTaskParticleSpin(local_3, 2, 60.0f);
            AllocTaskAndApplySpawnTemplateInline1(local_3, 3, 10, TIMING_GIMMICK_EFFECT_PARTICLES_2);
            SetTaskRadius(local_3, 3, 3.0f);
            SetTaskFlags(local_3, -1, PARTICLE_TASK_PAUSED);
            ClearActorFlags(local_5, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DYNAMIC);
            SetAnimationTarget(animation_node_2, local_5);
            SetAnimationPlacePoint(animation_node_2, 0, 0.5f, 5.0f);
            AllocTaskAndApplySpawnTemplateInline1(local_5, 0, 5, TIMING_GIMMICK_EFFECT_PARTICLES_1);
            SetTaskRadius(local_5, 0, 1.0f);
            SetTaskFlags(local_5, 0, PARTICLE_TASK_PAUSED);
            SpawnQuadParticleTask(local_5, 1, 20, TIMING_GIMMICK_EFFECT_QUAD_PARTICLES_2, GetActor(27));
            SetTaskRadius(local_5, 1, 1.7f);
            SetTaskParticleSpin(local_3, 1, 60.0f);
            SetTaskFlags(local_5, 1, PARTICLE_TASK_CONE_EDGE);
            SetTaskFlags(local_5, -1, PARTICLE_TASK_PAUSED);
        }
    }
    var local_2 = local_3;
    return local_2;
}

pulse_timing_gimmick_effect(arg0, arg1) {  // 004ED
    var child = FindNthChildOfType(arg0, ACTOR_TYPE_PARTICLE, 1);
    if (child) {
        ClearTaskFlags(child, 0, PARTICLE_TASK_PAUSED);
        Wait(arg1);
        SetTaskFlags(child, 0, PARTICLE_TASK_PAUSED);
    }
    return;
}

start_timing_gimmick_effect(arg0, arg1) {  // 00524
    var child = FindNthChildOfType(arg0, ACTOR_TYPE_PARTICLE, 0);
    var child_2 = FindNthChildOfType(arg0, ACTOR_TYPE_PARTICLE, 1);
    if (child) {
        ClearTaskFlags(child, -1, PARTICLE_TASK_PAUSED);
    }
    if (child_2) {
        ClearTaskFlags(child_2, 1, PARTICLE_TASK_PAUSED);
    }
    return;
}

stop_timing_gimmick_effect(arg0, arg1) {  // 00568
    var child = FindNthChildOfType(arg0, ACTOR_TYPE_PARTICLE, 0);
    var child_2 = FindNthChildOfType(arg0, ACTOR_TYPE_PARTICLE, 1);
    if (child) {
        SetTaskFlags(child, -1, PARTICLE_TASK_PAUSED);
    }
    if (child_2) {
        SetTaskFlags(child_2, 1, PARTICLE_TASK_PAUSED);
    }
    return;
}

orphan_005AC(arg0, arg1) {
    var animation_node;
    var local_3 = AllocActor(ACTOR_TYPE_PARTICLE, arg0, -1);
    if (local_3) {
        animation_node = AllocAnimationNode(arg0, 9, 0);
        SetAnimationPlacePoint(animation_node, 0, 0.6f, -1.0f);
        if (!animation_node) {
            ReleaseActor(local_3);
            local_3 = 0;
        } else {
            ClearActorFlags(local_3, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
            SetActorFlags(local_3, ACTOR_FLAG_DYNAMIC);
            SetAnimationTarget(animation_node, local_3);
            SpawnQuadParticleTask(local_3, 0, 25, QUAD_PARTICLES_14, GetActor(638));
            SetTaskFlags(local_3, -1, PARTICLE_TASK_LOCAL_SPACE);
            Wait(30);
            SetTaskFlags(local_3, -1, PARTICLE_TASK_PAUSED);
            Wait(150);
            ReleaseActor(animation_node);
            ReleaseActor(local_3);
        }
    }
    var local_2 = local_3;
    return local_2;
}

attach_clod_effect(arg0) {  // 00670
    var actor = AllocActor(ACTOR_TYPE_PARTICLE, arg0, 1 | HI);
    if (actor) {
        ClearActorFlags(actor, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(actor, ACTOR_FLAG_DYNAMIC);
        SpawnQuadParticleTask(actor, 0, 30, CLOD_EFFECT_QUAD_PARTICLES, GetActor(28));
        SetTaskCone(0, actor, 0, 0.7f);
        SetTaskParticleSpin(actor, 0, 60.0f);
        SetTaskFlags(actor, -1, PARTICLE_TASK_CONE_EDGE);
        SetTaskFlags(actor, -1, PARTICLE_TASK_PAUSED);
    }
    var local_2 = actor;
    return local_2;
}

burst_clod_effect(arg0, arg1) {  // 006F7
    var child = FindNthChildOfType(arg0, ACTOR_TYPE_PARTICLE, 0);
    SetActorFlags(child, ACTOR_FLAG_HIDDEN);
    ClearTaskFlags(child, -1, PARTICLE_TASK_PAUSED);
    Wait(3);
    ClearActorFlags(child, ACTOR_FLAG_HIDDEN);
    SetTaskFlags(child, -1, PARTICLE_TASK_PAUSED);
    return;
}

init_mystery_space_effect() {  // 0073E
    var local_2;
    var level_effect_actor = GetLevelEffectActor(0);
    if (level_effect_actor) {
        SetActorFlags(level_effect_actor, ACTOR_FLAG_DYNAMIC);
        AllocTaskAndApplySpawnTemplateInline1(level_effect_actor, 0, 2, MYSTERY_SPACE_EFFECT_PARTICLES_1);
        BuildParticlePool(level_effect_actor, 1, POOL_BUILD_RIBBON, MYSTERY_SPACE_EFFECT_RIBBON_POOL);
        AllocTaskAndApplySpawnTemplateInline1(level_effect_actor, 2, 2, MYSTERY_SPACE_EFFECT_PARTICLES_2);
        AllocTaskAndApplySpawnTemplate(level_effect_actor, 3, 10, MYSTERY_SPACE_EFFECT_PARTICLES_3, GetActor(27));
        SetTaskParticleSpin(level_effect_actor, 3, 60.0f);
        SetTaskFlags(level_effect_actor, 3, PARTICLE_TASK_JITTER_ALONG_VELOCITY);
        SetTaskFlags(level_effect_actor, -1, PARTICLE_TASK_PAUSED);
    }
    return local_2;
}

play_mystery_space_beam(arg0, arg1, arg2) {  // 007C5
    var actor;
    if (arg0) {
        actor = AllocActor(ACTOR_TYPE_PARTICLE, arg0, -1);
        if (actor) {
            ClearActorFlags(actor, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
            SetActorPosFromExtraData(arg0, actor, 0);
            if (arg1 == 1) {
                BuildParticlePool(actor, 0, POOL_BUILD_WAVE, MYSTERY_SPACE_BEAM_WAVE_POOL_1M);
            } else {
                BuildParticlePool(actor, 0, POOL_BUILD_WAVE, MYSTERY_SPACE_BEAM_WAVE_POOL_2M);
            }
            Wait(60);
            Wait(1);
            Wait(45);
            ReleaseActor(actor);
        } else {
            Wait(45);
        }
    }
    return;
}

play_mystery_space_effect() {  // 00848
    var level_effect_actor = GetLevelEffectActor(0);
    if (level_effect_actor) {
        ClearTaskFlags(level_effect_actor, -1, PARTICLE_TASK_PAUSED);
        Wait(1);
        SetTaskFlags(level_effect_actor, 0, PARTICLE_TASK_PAUSED);
        SetTaskFlags(level_effect_actor, 2, PARTICLE_TASK_PAUSED);
        SetTaskFlags(level_effect_actor, 3, PARTICLE_TASK_PAUSED);
        Wait(90);
        SetTaskFlags(level_effect_actor, -1, PARTICLE_TASK_PAUSED);
    }
    return;
}

sub_008A5(arg0, arg1) {
    var animation_node;
    var local_2 = AllocActor(ACTOR_TYPE_PARTICLE, arg0, 1 | HI);
    if (local_2) {
        animation_node = AllocAnimationNode(arg0, 9, 0);
        if (!animation_node) {
            ReleaseActor(local_2);
            local_2 = 0;
        } else {
            SetActorFlags(local_2, ACTOR_FLAG_DYNAMIC);
            ClearActorFlags(local_2, ACTOR_FLAG_HIDDEN);
            SetAnimationTarget(animation_node, local_2);
            SetAnimationPlacePoint(animation_node, 0, 1.2f, 0);
            AllocTaskAndApplySpawnTemplateInline1(local_2, 0, 1, PARTICLES_25);
            SetTaskFlags(local_2, 0, PARTICLE_TASK_LOCAL_SPACE);
            SpawnQuadParticleTask(local_2, 1, 64, QUAD_PARTICLES_23, GetActor(632));
            SetTaskCone(0, local_2, 1, 1.0f);
            SetTaskFlags(local_2, 1, PARTICLE_TASK_LOCAL_SPACE | PARTICLE_TASK_JITTER_ALONG_VELOCITY);
            SpawnQuadParticleTask(local_2, 2, 5, QUAD_PARTICLES_24, GetActor(638));
            SetTaskFlags(local_2, 2, PARTICLE_TASK_LOCAL_SPACE | PARTICLE_TASK_JITTER_ALONG_VELOCITY);
            Wait(2);
            SetTaskFlags(local_2, 0, PARTICLE_TASK_PAUSED);
            Wait(10);
            SetTaskFlags(local_2, -1, PARTICLE_TASK_PAUSED);
            Wait(120);
            ReleaseActor(animation_node);
            ReleaseActor(local_2);
        }
    }
    return;
}

attach_gold_fly_effect(arg0) {  // 009BD
    var animation_node;
    var local_3 = AllocActor(ACTOR_TYPE_PARTICLE, arg0, 1 | HI);
    if (local_3) {
        animation_node = AllocAnimationNode(arg0, 9, 0);
        if (!animation_node) {
            ReleaseActor(local_3);
            local_3 = 0;
        } else {
            SetActorFlags(local_3, ACTOR_FLAG_DYNAMIC);
            ClearActorFlags(local_3, ACTOR_FLAG_HIDDEN);
            SetAnimationTarget(animation_node, local_3);
            SetAnimationPlacePoint(animation_node, 0, 0, 0);
            SpawnQuadParticleTask(local_3, 0, 3, GOLD_FLY_EFFECT_QUAD_PARTICLES, GetActor(24));
            SetTaskDrawFlags(local_3, 0, 2);
            AllocTaskAndApplySpawnTemplateInline1(local_3, 1, 15, GOLD_FLY_EFFECT_PARTICLES_1);
            AllocTaskAndApplySpawnTemplateInline1(local_3, 2, 15, GOLD_FLY_EFFECT_PARTICLES_2);
            SetTaskColorSpread(local_3, 2, 1.0f, 1.0f, 1.0f, 0.54f);
        }
    }
    var local_2 = local_3;
    return local_2;
}

attach_poison_fly_effect(arg0) {  // 00A85
    var animation_node;
    var local_3 = AllocActor(ACTOR_TYPE_PARTICLE, arg0, 1 | HI);
    if (local_3) {
        animation_node = AllocAnimationNode(arg0, 9, 0);
        if (!animation_node) {
            ReleaseActor(local_3);
            local_3 = 0;
        } else {
            SetActorFlags(local_3, ACTOR_FLAG_DYNAMIC);
            ClearActorFlags(local_3, ACTOR_FLAG_HIDDEN);
            SetAnimationTarget(animation_node, local_3);
            SetAnimationPlacePoint(animation_node, 0, 0, 0);
            AllocTaskAndApplySpawnTemplateInline1(local_3, 0, 4, POISON_FLY_EFFECT_PARTICLES);
            SpawnQuadParticleTask(local_3, 1, 4, POISON_FLY_EFFECT_QUAD_PARTICLES, GetActor(639));
            SetTaskDrawFlags(local_3, 1, 2);
        }
    }
    var local_2 = local_3;
    return local_2;
}

make_ufo_front_effect(arg0) {  // 00B29
    var actor = AllocActor(ACTOR_TYPE_PARTICLE, arg0, -1);
    if (actor) {
        SetActorFlags(actor, ACTOR_FLAG_DYNAMIC);
        ClearActorFlags(actor, ACTOR_FLAG_HIDDEN);
        SpawnQuadParticleTask(actor, 0, 10, UFO_FRONT_EFFECT_QUAD_PARTICLES, GetActor(631));
        SetTaskDrawFlags(actor, 0, 2);
    }
    var local_2 = actor;
    return local_2;
}

orphan_00B83(arg0, arg1, arg2, arg3) {
    var animation_node;
    var explosion = InitExplosion(arg0, arg2, EXPLOSION_35, 0, -0.5f, 0);
    LinkAlphaFollower(explosion, arg3);
    var local_3 = AllocActor(ACTOR_TYPE_PARTICLE, arg0, -1);
    if (local_3) {
        animation_node = AllocAnimationNode(arg0, 9, 0);
        if (!animation_node) {
            ReleaseActor(local_3);
            local_3 = 0;
        } else {
            SetActorFlags(local_3, ACTOR_FLAG_DYNAMIC);
            ClearActorFlags(local_3, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
            SetAnimationTarget(animation_node, local_3);
            SetAnimationPlacePoint(animation_node, 0.1f, 0.1f, 0.1f);
            SpawnQuadParticleTask(local_3, 2, 65, QUAD_PARTICLES_33, GetActor(638));
            SpawnAnimatedQuadParticleTask(local_3, 0, 60, QUAD_PARTICLES_32, GetActor(630));
            SetTaskFlags(local_3, -1, PARTICLE_TASK_PAUSED);
            SetTaskCone(0, local_3, 0, 5.0f);
            SetTaskFlags(local_3, 0, PARTICLE_TASK_LOCAL_SPACE);
            SetTaskCone(0, local_3, 2, 3.0f);
            SetTaskFlags(local_3, 2, PARTICLE_TASK_LOCAL_SPACE | PARTICLE_TASK_JITTER_ALONG_VELOCITY);
            Wait(3);
            ClearTaskFlags(local_3, -1, PARTICLE_TASK_PAUSED);
            ReleaseActor(animation_node);
            Wait(15);
            Wait(30);
            SetTaskFlags(local_3, -1, PARTICLE_TASK_PAUSED);
            Wait(90);
            ReleaseActor(local_3);
        }
    }
    var local_2 = local_3;
    return local_2;
}

orphan_00CD2(arg0, arg1) {
    var animation_node;
    var local_2 = AllocActor(ACTOR_TYPE_PARTICLE, arg0, 1 | HI);
    if (local_2) {
        animation_node = AllocAnimationNode(arg0, 9, 0);
        if (!animation_node) {
            ReleaseActor(local_2);
            local_2 = 0;
        } else {
            SetActorFlags(local_2, ACTOR_FLAG_DYNAMIC);
            ClearActorFlags(local_2, ACTOR_FLAG_HIDDEN);
            SetAnimationTarget(animation_node, local_2);
            SetAnimationPlacePoint(animation_node, 0, 0, 0);
            SpawnQuadParticleTask(local_2, 0, 25, QUAD_PARTICLES_37, GetActor(27));
            SpawnQuadParticleTask(local_2, 1, 20, QUAD_PARTICLES_38, GetActor(27));
            SetTaskCone(0, local_2, 1, 1.5f);
            SetTaskFlags(local_2, 1, PARTICLE_TASK_CONE_EDGE | PARTICLE_TASK_JITTER_ALONG_VELOCITY);
            SetTaskFlags(local_2, -1, PARTICLE_TASK_LOCAL_SPACE);
            SetTaskParticleSpin(local_2, 0, 60.0f);
            SetTaskParticleSpin(local_2, 1, 30.0f);
            Wait(10);
            SetTaskFlags(local_2, -1, PARTICLE_TASK_PAUSED);
            Wait(120);
            ReleaseActor(animation_node);
            ReleaseActor(local_2);
        }
    }
    return;
}

attach_launch_pad_effect(arg0) {  // 00DD3
    var actor = AllocActor(ACTOR_TYPE_PARTICLE, arg0, -1);
    if (actor) {
        AllocTaskAndApplySpawnTemplateInline1(actor, 0, 3, LAUNCH_PAD_EFFECT_PARTICLES);
        ClearActorFlags(actor, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(actor, ACTOR_FLAG_DYNAMIC);
        SetTaskParticleSpin(actor, 0, 60.0f);
        PlaceActorAtOffset(actor, arg0, 0, -0.2f, 0);
        SetTaskFlags(actor, -1, PARTICLE_TASK_LOCAL_SPACE);
    }
    var local_2 = actor;
    return local_2;
}

play_meteor_crater_explosion(arg0, arg1, arg2) {  // 00E48
    var animation_node;
    var explosion = InitExplosion(GetMeteorCraterMeteor(arg0), arg1, METEOR_CRATER_EXPLOSION, 0, 0.5f, 0);
    LinkAlphaFollower(explosion, arg2);
    var local_2 = AllocActor(ACTOR_TYPE_PARTICLE, GetMeteorCraterMeteor(arg0), 1 | HI);
    if (local_2) {
        animation_node = AllocAnimationNode(GetMeteorCraterMeteor(arg0), 9, 0);
        if (!animation_node) {
            ReleaseActor(local_2);
            local_2 = 0;
        } else {
            SetAnimationTarget(animation_node, local_2);
            SetAnimationPlacePoint(animation_node, 0, 0, 0);
            SetActorFlags(local_2, ACTOR_FLAG_DYNAMIC);
            ClearActorFlags(local_2, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
            BuildParticlePool(local_2, 2, POOL_BUILD_TRAIL, METEOR_CRATER_EXPLOSION_TRAIL_POOL);
            SpawnQuadParticleTask(local_2, 1, 30, METEOR_CRATER_EXPLOSION_QUAD_PARTICLES, GetActor(638));
            SetTaskCone(0, local_2, 1, 1.0f);
            SetTaskParticleSpin(local_2, 1, 60.0f);
            SetTaskFlags(local_2, 1, PARTICLE_TASK_LOCAL_SPACE | PARTICLE_TASK_CONE_EDGE);
            Wait(10);
            Wait(30);
            SetTaskFlags(local_2, 1, PARTICLE_TASK_PAUSED);
            Wait(30);
            SetTaskFlags(local_2, -1, PARTICLE_TASK_PAUSED);
            Wait(90);
            ReleaseActor(animation_node);
            ReleaseActor(local_2);
        }
    }
    return;
}

play_meteor_crater_trail(arg0, arg1) {  // 00F79
    var actor, meteor_crater_meteor, meteor_crater_size;
    if (arg0) {
        actor = AllocActor(ACTOR_TYPE_PARTICLE, arg0, -1);
        if (actor) {
            ClearActorFlags(actor, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
            meteor_crater_meteor = GetMeteorCraterMeteor(arg0);
            PlaceActorAtOffset(actor, meteor_crater_meteor, 0, 0.3f, 0);
            meteor_crater_size = GetMeteorCraterSize(arg0);
            if (meteor_crater_size == 1) {
                BuildParticlePool(actor, 0, POOL_BUILD_WAVE, METEOR_CRATER_TRAIL_WAVE_POOL_1);
            } else {
                BuildParticlePool(actor, 0, POOL_BUILD_WAVE, METEOR_CRATER_TRAIL_WAVE_POOL_2);
            }
            Wait(150);
            ReleaseActor(actor);
        } else {
            Wait(60);
        }
    }
    return;
}

play_water_splash_particles(arg0, arg1) {  // 01009
    var animation_node;
    var local_2 = AllocActor(ACTOR_TYPE_PARTICLE, arg0, -1);
    if (local_2) {
        animation_node = AllocAnimationNode(arg0, 9, 0);
        if (!animation_node) {
            ReleaseActor(local_2);
            local_2 = 0;
        } else {
            SetAnimationTarget(animation_node, local_2);
            SetAnimationPlacePoint(animation_node, 0, 0, 0.4f);
            SetActorFlags(local_2, ACTOR_FLAG_DYNAMIC);
            ClearActorFlags(local_2, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
            AllocTaskAndApplySpawnTemplateInline1(local_2, 0, 512, WATER_SPLASH_PARTICLES_1);
            SetTaskRadius(local_2, 0, 0.2f);
            SetTaskColorSpread(local_2, 0, 0.1f, 0.1f, 0.2f, 0.1f);
            SetTaskFlags(local_2, 0, PARTICLE_TASK_LOCAL_SPACE | PARTICLE_TASK_JITTER_ALONG_VELOCITY);
            AllocTaskAndApplySpawnTemplateInline1(local_2, 1, 512, WATER_SPLASH_PARTICLES_2);
            SetTaskFlags(local_2, 1, PARTICLE_TASK_LOCAL_SPACE | PARTICLE_TASK_CONE_EDGE);
            SetTaskRadius(local_2, 1, 0.2f);
            Wait(20);
            SetTaskFlags(local_2, -1, PARTICLE_TASK_PAUSED);
            Wait(60);
            ReleaseActor(animation_node);
            ReleaseActor(local_2);
        }
    }
    return;
}

orphan_01108(arg0, arg1) {
    var local_2, animation_node;
    var local_3 = AllocActor(ACTOR_TYPE_PARTICLE, arg0, -1);
    if (local_3) {
        animation_node = AllocAnimationNode(arg0, 9, 0);
        if (!animation_node) {
            ReleaseActor(local_3);
            local_3 = 0;
        } else {
            SetAnimationTarget(animation_node, local_3);
            SetAnimationPlacePoint(animation_node, 0, 0, 0);
            SetActorFlags(local_3, ACTOR_FLAG_DYNAMIC);
            ClearActorFlags(local_3, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
            SpawnQuadParticleTask(local_3, 0, 8, QUAD_PARTICLES_48, GetActor(638));
            SetTaskCone(0, local_3, 0, 1.2f);
            SetTaskFlags(local_3, 0, PARTICLE_TASK_LOCAL_SPACE | PARTICLE_TASK_JITTER_ALONG_VELOCITY);
            Wait(10);
            SetTaskFlags(local_3, -1, PARTICLE_TASK_PAUSED);
            Wait(120);
            ReleaseActor(animation_node);
            ReleaseActor(local_3);
        }
    }
    return local_2;
}

init_random_fly(arg0) {  // 011D4
    var actor = GetActor(arg0);
    InitFly(arg0, FLY_KIND_RANDOM, Random() % 1);
    var fly_kind = GetFlyKind(actor);
    if (fly_kind == FLY_KIND_GOLD) {
        attach_gold_fly_effect(actor);
    } else if (fly_kind == FLY_KIND_POISON) {
        attach_poison_fly_effect(actor);
    }
    return;
}

hide_child_effects(arg0) {  // 0121C
    var local_2 = 0;
    var child = FindNthChildOfType(arg0, ACTOR_TYPE_PARTICLE, local_2);
    while (child) {
        SetActorFlags(child, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        local_2 = local_2 + 1;
        child = FindNthChildOfType(arg0, ACTOR_TYPE_PARTICLE, local_2);
    }
    return;
}

set_frog_launcher_aim_arcs(arg0, arg1) {  // 01261
    ResetAimArcBuffer();
    AppendAimArcEntry(arg0 + 0, 3);
    AppendAimArcEntry(arg0 + 1, 3);
    AppendAimArcEntry(arg0 + 1, 3);
    AppendAimArcEntry(arg0 + 2, 6);
    AppendAimArcEntry(arg0 + 2, 3);
    AppendAimArcEntry(arg0 + 1, 3);
    AppendAimArcEntry(arg0 + 1, 4);
    AppendAimArcEntry(arg0 + 0, 3);
    AppendAimArcEntry(arg0 + 3, 3);
    AppendAimArcEntry(arg0 + 0, 79);
    AppendAimArcEntry(arg0 + 4, 10);
    AppendAimArcEntry(arg0 + 4, 2);
    AppendAimArcEntry(arg0 + 5, 10);
    AppendAimArcEntry(arg0 + 4, 8);
    AppendAimArcEntry(arg0 + 0, 0);
    SetAimArcPairKinds(arg1 + 0, arg1 + 1);
    AppendAimArcColorAndDecalKeys(158, 123, 161, 15, arg0 + 0, 31);
    AppendAimArcColorAndDecalKeys(158, 123, 161, 120, arg0 + 1, 60);
    AppendAimArcColorAndDecalKeys(232, 34, 122, 130, arg0 + 2, 90);
    AppendAimArcColorAndDecalKeys(158, 123, 161, 15, arg0 + 3, 134);
    AppendAimArcColorAndDecalKeys(158, 123, 161, 147, arg0 + 0, 135);
    return;
}

set_frog_launcher_aim_arc_actors(arg0, arg1) {  // 013A5
    AppendAimArcActor(arg0, 9);
    AppendAimArcActor(arg1 + 0, 11);
    AppendAimArcActor(arg1 + 2, 15);
    AppendAimArcActor(arg0, 21);
    AppendAimArcActor(arg0, 10);
    AppendAimArcActor(arg1 + 1, 14);
    AppendAimArcActor(arg1 + 2, 16);
    AppendAimArcActor(arg0, 24);
    AppendAimArcActor(arg0, 1);
    return;
}

init_spin_switch_config(arg0, arg1, arg2, arg3, arg4) {  // 0140F
    InitSpinSwitchConfig(arg0, arg1, 0.3f, arg2, arg3, arg4, 0.3f);
    return;
}

set_chomp_timed_phases(arg0) {  // 01429
    ResetTimedEventPhaseLogs();
    AppendTimedEventPhase3(arg0 + 0, 30);
    AppendTimedEventPhase3(arg0 + 1, 30);
    AppendTimedEventPhase3(arg0 + 2, 30);
    AppendTimedEventPhase3(arg0 + 0, 1);
    var local_2 = arg0 + 3 - 1;
    AppendTimedEventPhase0(arg0 + 0, 4);
    AppendTimedEventPhase0(local_2 + 4, 3);
    AppendTimedEventPhase0(local_2 + 2, 3);
    AppendTimedEventPhase0(local_2 + 1, 7);
    AppendTimedEventPhase0(local_2 + 1, 0);
    AppendTimedEventPhase1(local_2 + 2, 5);
    AppendTimedEventPhase1(local_2 + 1, 5);
    AppendTimedEventPhase1(local_2 + 3, 5);
    AppendTimedEventPhase1(local_2 + 2, 5);
    AppendTimedEventPhase2(local_2 + 1, 5);
    AppendTimedEventPhase2(local_2 + 3, 5);
    AppendTimedEventPhase2(local_2 + 1, 4);
    AppendTimedEventPhase2(local_2 + 5, 3);
    AppendTimedEventPhase2(local_2 + 4, 11);
    AppendTimedEventPhase2(local_2 + 4, 6);
    AppendTimedEventPhase2(local_2 + 1, 10);
    AppendTimedEventPhase2(arg0 + 0, 0);
    return;
}

set_bubble_ghost_timed_logs(arg0) {  // 0154D
    ResetTimedEventLogSet();
    AppendTimedEventLog0(arg0 + 0, 12);
    AppendTimedEventLog0(arg0 + 1, 12);
    AppendTimedEventLog0(arg0 + 2, 12);
    AppendTimedEventLog0(arg0 + 3, 8);
    var local_2 = arg0 + 4 - 1;
    AppendTimedEventLog1(arg0 + 0, 3);
    AppendTimedEventLog1(local_2 + 1, 7);
    AppendTimedEventLog1(local_2 + 1, 4);
    AppendTimedEventLog1(local_2 + 2, 4);
    AppendTimedEventLog1(local_2 + 3, 5);
    AppendTimedEventLog1(local_2 + 4, 1);
    AppendTimedEventLog2(local_2 + 4, 5);
    AppendTimedEventLog2(local_2 + 3, 5);
    AppendTimedEventLog2(local_2 + 4, 1);
    AppendTimedEventLog3(local_2 + 4, 10);
    AppendTimedEventLog3(local_2 + 5, 10);
    AppendTimedEventLog3(local_2 + 6, 0);
    SetBubbleGhostTimes(4.4f, 4.4f, 1.46f);
    return;
}

set_black_hole_idle_frames(arg0, arg1) {  // 0163F
    ResetTimedEventLog();
    AddBlackHoleIdleFramePair(arg0 + 0, arg1 + 0, 15);
    AddBlackHoleIdleFramePair(arg0 + 1, arg1 + 1, 15);
    AddBlackHoleIdleFramePair(arg0 + 2, arg1 + 2, 15);
    return;
}

bob_mystery_space_on_string(arg0) {  // 0167D
    SetMysterySpaceBobMode(arg0, 1);
    return;
}

bob_mystery_space(arg0) {  // 0168B
    SetMysterySpaceBobMode(arg0, 2);
    return;
}

orphan_01699(arg0, arg1) {
    var child = FindNthChildOfType(arg0, ACTOR_TYPE_PARTICLE, 0);
    ClearTaskFlags(child, -1, PARTICLE_TASK_PAUSED);
    Wait(arg1);
    ClearActorFlags(GetActor(175), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetTaskFlags(child, -1, PARTICLE_TASK_PAUSED);
    return;
}

ease_to_duel_view_no_lift(arg0, arg1, arg2, arg3, arg4, arg5) {  // 016E0
    StartSceneViewDuel(arg0, arg1, arg2, arg3, arg4, 0, arg5, 1);
    return;
}

cut_to_raised_reverse_duel_view(arg0, arg1, arg2, arg3, arg4, arg5, arg6) {  // 016FA
    StartSceneViewDuel(arg1, arg0, arg2, arg3, arg4 + 0.5f, arg5, arg6, 0);
    return;
}

cut_to_duel_view_1(arg0, arg1, arg2, arg3, arg4, arg5, arg6) {  // 0171E
    StartSceneViewDuel(arg0, arg1, arg2, arg3, arg4, arg5, arg6, 0);
    return;
}

cut_to_duel_view_2(arg0, arg1, arg2, arg3, arg4, arg5, arg6) {  // 01738
    StartSceneViewDuel(arg0, arg1, arg2, arg3, arg4, arg5, arg6, 0);
    return;
}

ease_to_duel_view_1(arg0, arg1, arg2, arg3, arg4, arg5, arg6) {  // 01752
    StartSceneViewDuel(arg0, arg1, arg2, arg3, arg4, arg5, arg6, 1);
    return;
}

cut_to_duel_view_3(arg0, arg1, arg2, arg3, arg4, arg5, arg6) {  // 0176C
    StartSceneViewDuel(arg0, arg1, arg2, arg3, arg4, arg5, arg6, 0);
    return;
}

ease_to_duel_view_2(arg0, arg1, arg2, arg3, arg4, arg5, arg6) {  // 01786
    StartSceneViewDuel(arg0, arg1, arg2, arg3, arg4, arg5, arg6, 1);
    return;
}

ease_to_duel_view_3(arg0, arg1, arg2, arg3, arg4, arg5, arg6) {  // 017A0
    StartSceneViewDuel(arg0, arg1, arg2, arg3, arg4, arg5, arg6, 1);
    return;
}

cut_to_reverse_duel_view(arg0, arg1, arg2, arg3, arg4, arg5, arg6) {  // 017BA
    StartSceneViewDuel(arg1, arg0, arg2, arg3, arg4, arg5, arg6, 0);
    return;
}

cut_to_duel_view_4(arg0, arg1, arg2, arg3, arg4, arg5, arg6) {  // 017D4
    StartSceneViewDuel(arg0, arg1, arg2, arg3, arg4, arg5, arg6, 0);
    return;
}

orphan_017EE() {
    return;
}

orphan_017F2(arg0, arg1, arg2, arg3, arg4) {
    var shape_frames_animation = AllocShapeFramesAnimation(arg0);
    if (shape_frames_animation) {
        AppendAnimationFrame(shape_frames_animation, arg1, 2.0f, 3);
        AppendAnimationFrame(shape_frames_animation, arg2, 0.7f, 2);
        AppendAnimationFrame(shape_frames_animation, arg3, 0.7f, 2);
        AppendAnimationFrame(shape_frames_animation, arg4, 1.2f, 2);
    }
    var local_2 = shape_frames_animation;
    return local_2;
}

orphan_0184C(arg0, arg1, arg2, arg3) {
    var shape_frames_animation = AllocShapeFramesAnimation(arg0);
    if (shape_frames_animation) {
        AppendAnimationFrame(shape_frames_animation, arg1, 1.3f, 3);
        AppendAnimationFrame(shape_frames_animation, arg2, 1.3f, 2);
        AppendAnimationFrame(shape_frames_animation, arg3, 1.3f, 3);
        AppendAnimationFrame(shape_frames_animation, arg2, 1.3f, 2);
    }
    var local_2 = shape_frames_animation;
    return local_2;
}

orphan_018A6(arg0, arg1, arg2, arg3) {
    var shape_frames_animation = AllocShapeFramesAnimation(arg0);
    if (shape_frames_animation) {
        AppendAnimationFrame(shape_frames_animation, arg1, 1.0f, 1);
        AppendAnimationFrame(shape_frames_animation, arg2, 1.0f, 1);
        AppendAnimationFrame(shape_frames_animation, arg3, 1.0f, 1);
    }
    var local_2 = shape_frames_animation;
    return local_2;
}

mark_slimy_seen(arg0) {  // 018F1
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(0, 1 << arg0);
        if (GetGimmickSeenBits(0) & 1 << 0 && GetGimmickSeenBits(0) & 1 << 1) {
            UnlockBottleCap(29);
        }
    }
    return;
}

mark_tiny_tee_seen(arg0) {  // 01943
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(1, 1 << arg0);
        if (GetGimmickSeenBits(1) & 1 << 0 && GetGimmickSeenBits(1) & 1 << 1 && GetGimmickSeenBits(1) & 1 << 2) {
            UnlockBottleCap(25);
        }
    }
    return;
}

mark_salamander_seen(arg0) {  // 019A4
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(2, 1 << arg0);
        if (GetGimmickSeenBits(2) & 1 << 0 && GetGimmickSeenBits(2) & 1 << 1 && GetGimmickSeenBits(2) & 1 << 2 && GetGimmickSeenBits(2) & 1 << 3) {
            UnlockBottleCap(23);
        }
    }
    return;
}

mark_black_hole_seen(arg0) {  // 01A14
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(3, 1 << arg0);
        if (GetGimmickSeenBits(3) == 15) {
            UnlockBottleCap(27);
        }
    }
    return;
}

mark_frog_launcher_seen(arg0) {  // 01A54
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(4, 1 << arg0);
        if (GetGimmickSeenBits(4) == 511) {
            UnlockBottleCap(22);
        }
    }
    return;
}

mark_blizzard_monster_seen(arg0) {  // 01A94
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(5, 1 << arg0);
        if (GetGimmickSeenBits(5) == 7) {
            UnlockBottleCap(24);
        }
    }
    return;
}

mark_chomp_seen(arg0) {  // 01AD4
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(6, 1 << arg0);
        if (GetGimmickSeenBits(6) == 255) {
            UnlockBottleCap(26);
        }
    }
    return;
}

mark_woolly_seen(arg0) {  // 01B14
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(7, 1 << arg0);
        if (GetGimmickSeenBits(7) == 15) {
            UnlockBottleCap(28);
        }
    }
    return;
}

mark_frozo_seen(arg0) {  // 01B54
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(8, 1 << arg0);
        if (GetGimmickSeenBits(8) == 3) {
            UnlockBottleCap(36);
        }
    }
    return;
}

mark_bomb_seen(arg0) {  // 01B94
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        if (arg0 < 15) {
            SetGimmickSeenBits(9, 1 << arg0);
        } else if (arg0 >= 15) {
            arg0 = arg0 - 5;
            SetGimmickSeenBits(0, 1 << arg0);
        }
        if (GetGimmickSeenBits(9) == 32767 && GetGimmickSeenBits(0) & 1 << 15 && GetGimmickSeenBits(0) & 1 << 14 && GetGimmickSeenBits(0) & 1 << 13 && GetGimmickSeenBits(0) & 1 << 12 && GetGimmickSeenBits(0) & 1 << 11 && GetGimmickSeenBits(0) & 1 << 10) {
            UnlockBottleCap(38);
        }
    }
    return;
}

mark_dino_bird_seen(arg0) {  // 01C53
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(10, 1 << arg0);
        if (GetGimmickSeenBits(10) == 3) {
            UnlockBottleCap(21);
        }
    }
    return;
}

mark_flying_whale_seen(arg0) {  // 01C93
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(11, 1 << arg0);
        if (GetGimmickSeenBits(11) == 15) {
            UnlockBottleCap(37);
        }
    }
    return;
}

mark_smushy_seen(arg0) {  // 01CD3
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        if (arg0 < 15) {
            SetGimmickSeenBits(12, 1 << arg0);
        } else if (arg0 == 15) {
            SetGimmickSeenBits(2, 1 << arg0);
        }
        if (GetGimmickSeenBits(12) == 32767 && GetGimmickSeenBits(2) & 1 << 15) {
            UnlockBottleCap(32);
        }
    }
    return;
}

mark_clod_seen(arg0) {  // 01D3F
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(13, 1 << arg0);
        if (GetGimmickSeenBits(13) == 3) {
            UnlockBottleCap(39);
        }
    }
    return;
}

mark_bubble_ghost_seen(arg0) {  // 01D7F
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(14, 1 << arg0);
        if (GetGimmickSeenBits(14) == 127) {
            UnlockBottleCap(31);
        }
    }
    return;
}

mark_bubble_tower_seen(arg0) {  // 01DBF
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(15, 1 << arg0);
        if (GetGimmickSeenBits(15) == 15) {
            UnlockBottleCap(34);
        }
    }
    return;
}

mark_cloud_seen(arg0) {  // 01DFF
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        if (arg0 < 15) {
            SetGimmickSeenBits(16, 1 << arg0);
        } else if (arg0 >= 15) {
            arg0 = arg0 - 6;
            SetGimmickSeenBits(1, 1 << arg0);
        }
        if (GetGimmickSeenBits(16) == 32767 && GetGimmickSeenBits(1) & 1 << 15 && GetGimmickSeenBits(1) & 1 << 14 && GetGimmickSeenBits(1) & 1 << 13 && GetGimmickSeenBits(1) & 1 << 12 && GetGimmickSeenBits(1) & 1 << 11 && GetGimmickSeenBits(1) & 1 << 10 && GetGimmickSeenBits(1) & 1 << 9) {
            UnlockBottleCap(35);
        }
    }
    return;
}

score_fly_eaten(arg0, arg1) {  // 01ECD
    var points = ScoreComboEvent(COMBO_SCORE_FLY_EATEN, arg1);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, arg0);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    AddToScore(points);
    return;
}

score_combo_3(arg0) {  // 01F09
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(3, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 0.5f, 0);
    AddToScore(points);
    return;
}

score_combo_5(arg0, arg1) {  // 01F62
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(5, arg1);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 0.5f, 0);
    AddToScore(points);
    return;
}

score_combo_21(arg0, arg1) {  // 01FBB
    var points = ScoreComboEvent(21, arg1);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, arg0);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 1.5f, 0);
    AddToScore(points);
    return;
}

score_frog_teleporter(arg0, arg1) {  // 02006
    var points = ScoreComboEvent(COMBO_SCORE_FROG_TELEPORTER, arg1);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, arg0);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 0.5f, 0);
    AddToScore(points);
    return;
}

score_wiggle_escape_1(arg0, arg1) {  // 02051
    var points = ScoreComboEvent(COMBO_SCORE_WIGGLE_ESCAPE, arg1);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, arg0);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_combo_19_1(arg0) {  // 0209C
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(19, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_combo_18(arg0) {  // 020F5
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(18, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_combo_39(arg0) {  // 0214E
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(39, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_wiggle_escape_2(arg0) {  // 021A7
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(COMBO_SCORE_WIGGLE_ESCAPE, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_combo_27(arg0) {  // 02200
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(27, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 2.5f, 0);
    AddToScore(points);
    return;
}

score_combo_6(arg0) {  // 02259
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(6, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_combo_19_2(arg0) {  // 022B2
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(19, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_combo_20(arg0) {  // 0230B
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(20, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_combo_26(arg0) {  // 02364
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(26, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_combo_29(arg0) {  // 023BD
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(29, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_wall_splat(arg0, arg1) {  // 02416
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(COMBO_SCORE_WALL_SPLAT, arg1);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_combo_44(arg0) {  // 0246F
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(44, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_swim_second(arg0, arg1) {  // 024C8
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(COMBO_SCORE_SWIM_SECOND, arg1);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 2.0f, 0);
    SetActorPos(number_popup, 0, 0.5f, 0);
    AddToScore(points);
    return;
}

score_dino_bird_ride(arg0) {  // 02521
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(COMBO_SCORE_DINO_BIRD_RIDE, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 1.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_flying_whale_second(arg0) {  // 0257A
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(COMBO_SCORE_FLYING_WHALE_SECOND, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 1.0f, 0);
    SetActorPos(number_popup, 0, 2.0f, 0);
    AddToScore(points);
    return;
}

score_salamander_second(arg0) {  // 025D3
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(COMBO_SCORE_SALAMANDER_SECOND, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 1.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_conveyor_second(arg0, arg1) {  // 0262C
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(COMBO_SCORE_CONVEYOR_SECOND, arg1);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 1.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_tube_ride_second(arg0) {  // 02685
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(COMBO_SCORE_TUBE_RIDE_SECOND, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 1.0f, 0);
    SetActorPos(number_popup, 0, 2.0f, 0);
    AddToScore(points);
    return;
}

score_ice_conveyor_second(arg0) {  // 026DE
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(COMBO_SCORE_ICE_CONVEYOR_SECOND, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 1.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_combo_38(arg0, arg1) {  // 02737
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(38, arg1);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_combo_22(arg0, arg1) {  // 02790
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(22, arg1);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_combo_45(arg0) {  // 027E9
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(45, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_combo_8(arg0) {  // 02842
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(8, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 1.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_combo_30(arg0) {  // 0289B
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(30, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 1.5f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_combo_14(arg0) {  // 028F4
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(14, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 2.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_combo_34(arg0, arg1) {  // 0294D
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(34, arg1);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, arg0);
    SetNumberPopupMode(number_popup, 1, 2.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, -1.0f);
    AddToScore(points);
    return;
}

score_combo_35(arg0, arg1) {  // 029A8
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(35, arg1);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, arg0);
    SetNumberPopupMode(number_popup, 1, 2.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, -1.0f);
    AddToScore(points);
    return;
}

score_combo_36_1(arg0, arg1) {  // 02A03
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(36, arg1);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, arg0);
    SetNumberPopupMode(number_popup, 1, 2.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, -1.0f);
    AddToScore(points);
    return;
}

score_combo_36_2(arg0) {  // 02A5E
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(36, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 2.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_mystery_space(arg0, arg1) {  // 02AB7
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(COMBO_SCORE_MYSTERY_SPACE, arg1);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, arg0);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 0.8f, -0.5f);
    AddToScore(points);
    return;
}

score_shot_lost(arg0, arg1) {  // 02B12
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(COMBO_SCORE_SHOT_LOST, arg1);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 1.0f, 0);
    SetActorPos(number_popup, 0, 0.5f, 0);
    AddToScore(points);
    return;
}

score_combo_25_without_popup(arg0) {  // 02B6B
    var points = ScoreComboEvent(25, arg0);
    AddToScore(points);
    return;
}

score_combo_23(arg0) {  // 02B84
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(23, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_combo_24_1(arg0, arg1) {  // 02BDD
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(24, arg1);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_combo_24_2() {  // 02C36
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(24, 1);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

sub_02C8F(arg0) {
    var local_2, phase_step, actor_2, animation_node, actor_3, animation_node_2, actor_4, animation_node_3;
    SetActorFlags(arg0, ACTOR_FLAG_DISABLED);
    var actor = GetActor(7);
    var child = FindNthChildOfType(actor, ACTOR_TYPE_PARTICLE, 1);
    if (child) {
        SetActorFlags(child, ACTOR_FLAG_HIDDEN);
    }
    EnterLevelCameraPhase();
    SetMusicStreamVolumeRamp(62, 500);
    PlayUISound(336);
    Wait(10);
    var active_player = GetActivePlayer();
    while (SubState() == 6) {
        Wait(1);
        phase_step = PhaseStep();
        switch (phase_step) {
        case 2:
            ActivateView(1);
            SetCameraMode(0);
            SetCameraFollowTarget(actor, 0);
            PlaceFollowViewEye(0, 5.0f, 4.0f);
            RefreshCameraLookAt();
            StartSceneLightFade(0, 1.0f, 0.2f, 0.01f);
            StartSceneLightFade(1, 1.0f, 0.2f, 0.01f);
            StartSceneLightFade(2, 1.0f, 0.2f, 0.01f);
            actor_2 = AllocActor(ACTOR_TYPE_PARTICLE, actor, -1);
            animation_node = AllocAnimationNode(actor, 11, 0);
            ClearActorFlags(actor_2, ACTOR_FLAG_HIDDEN);
            SetAnimationTarget(animation_node, actor_2);
            SetAnimationPlacePoint(animation_node, 0, 1.0f, 0);
            SetAnimationPlaceRotation(animation_node, 1, 0);
            BuildParticlePool(actor_2, 1, POOL_BUILD_TRAIL, TRAIL_POOL_49);
            SetTaskFlags(actor_2, 1, PARTICLE_TASK_LOCAL_SPACE);
            Wait(5);
            actor_3 = AllocActor(ACTOR_TYPE_PARTICLE, actor, -1);
            animation_node_2 = AllocAnimationNode(actor, 11, 0);
            ClearActorFlags(actor_3, ACTOR_FLAG_HIDDEN);
            SetAnimationTarget(animation_node_2, actor_3);
            SetAnimationPlacePoint(animation_node_2, 0, -1.3f, 0);
            SetAnimationPlaceRotation(animation_node_2, 1, 0);
            BuildParticlePool(actor_3, 0, POOL_BUILD_WAVE, WAVE_POOL_51);
            BuildParticlePool(actor_3, 1, POOL_BUILD_WAVE, WAVE_POOL_52);
            BuildParticlePool(actor_3, 2, POOL_BUILD_WAVE, WAVE_POOL_53);
            Wait(5);
            if (ActivePlayerStrokeIndex() == 0) {
                PlayUISound(371);
            } else {
                PlayUISound(370);
            }
            Wait(15);
            SetTaskFlags(actor_2, 1, PARTICLE_TASK_PAUSED);
            Wait(40);
            actor_4 = AllocActor(ACTOR_TYPE_PARTICLE, actor, -1);
            animation_node_3 = AllocAnimationNode(actor, 11, 0);
            ClearActorFlags(actor_4, ACTOR_FLAG_HIDDEN);
            SetAnimationTarget(animation_node_3, actor_4);
            SetAnimationPlacePoint(animation_node_3, 0, 1.0f, 0);
            SetAnimationPlaceRotation(animation_node_3, 1, 0);
            AllocTaskAndApplySpawnTemplateInlineQuantized1(actor_4, 1, 150, PACKED_PARTICLES_56, 19);
            Wait(5);
            BuildParticlePool(actor_4, 0, POOL_BUILD_RIBBON, RIBBON_POOL_54);
            BuildParticlePool(actor_2, 2, POOL_BUILD_RIBBON, RIBBON_POOL_50);
            SetTaskFlags(actor_2, 2, PARTICLE_TASK_LOCAL_SPACE);
            Wait(5);
            AllocTaskAndApplySpawnTemplateInline1(actor_2, 3, 2, PARTICLES_55);
            Wait(5);
            SetTaskFlags(actor_2, 3, PARTICLE_TASK_PAUSED);
            Wait(15);
            SetTaskFlags(actor_4, 1, PARTICLE_TASK_PAUSED);
            Wait(10);
            SetTaskFlags(actor_4, -1, PARTICLE_TASK_PAUSED);
            RestoreSceneLightColor(0);
            RestoreSceneLightColor(1);
            RestoreSceneLightColor(2);
            StartSceneLightFade(0, 0.2f, 1.0f, 0.01f);
            StartSceneLightFade(1, 0.2f, 1.0f, 0.01f);
            StartSceneLightFade(2, 0.2f, 1.0f, 0.01f);
            SetPhaseStep(3);
            local_2 = 0;
            break;
        case 3:
            local_2 += 1;
            SetPhaseStep(4);
            break;
        case 4:
            sub_054F8();
            SetMusicStreamVolumeRamp(127, 500);
            EnterLevelNextTurnPhase();
            break;
        }
    }
    ReleaseActor(actor_2);
    ReleaseActor(animation_node);
    ReleaseActor(actor_3);
    ReleaseActor(animation_node_2);
    ReleaseActor(actor_4);
    ReleaseActor(animation_node_3);
    ClearActorFlags(child, ACTOR_FLAG_HIDDEN);
    ClearActorFlags(arg0, ACTOR_FLAG_DISABLED);
    return;
}

sub_03046() {
    var local_4, local_5, animation_node;
    var aim_zone = AimZone();
    if (aim_zone > 0) {
        local_4 = GetActor(7);
        RelinkActorPoolNode(local_4, 0);
        PlaceActorAtAimTarget(local_4, 0, 1.0f, 0);
        local_5 = AllocActor(ACTOR_TYPE_PARTICLE, local_4, -1);
        if (local_5) {
            AllocTaskAndApplySpawnTemplateInlineQuantized1(local_5, 0, 64, PACKED_PARTICLES_59, 9);
            SetTaskFlags(local_5, 0, PARTICLE_TASK_LOCAL_SPACE | PARTICLE_TASK_CONE_EDGE);
            FillBurstPoolFromShape(local_5, 0, GetActor(9));
            ClearActorFlags(local_5, ACTOR_FLAG_HIDDEN);
            animation_node = AllocAnimationNode(local_4, 11, 0);
            SetAnimationTarget(animation_node, local_5);
            SetAnimationPlacePoint(animation_node, 0, 1.0f, 0);
            SetAnimationPlaceRotation(animation_node, 1, 0);
        }
        ClearActorFlags(local_4, ACTOR_FLAG_HIDDEN);
        local_5 = AllocAnimationNode(local_4, 20, 0);
        SetYawSpinRate(local_5, 30.0f);
        local_4 = AllocActor(ACTOR_TYPE_PARTICLE, 0, -1);
        PlaceActorAtAimTarget(local_4, 0, -0.1f, 0);
        ClearActorFlags(local_4, ACTOR_FLAG_HIDDEN);
        SetActorFlags(local_4, ACTOR_FLAG_DEFER_DRAW);
        BuildParticlePool(local_4, 0, POOL_BUILD_NOISE, NOISE_POOL_57);
        BuildParticlePool(local_4, 1, POOL_BUILD_NOISE, NOISE_POOL_58);
        local_4 = GetActor(29);
        PlaceActorAtAimTarget(local_4, 0, -0.2f, 0);
        QueueLateTimedShapeNode(local_4, TEX_ANIM_60);
    }
    return;
}

goal_scooter_very_happy_reaction(arg0, arg1) {  // 031A2
    PlayUISound(arg1 + 196);
    Wait(13);
    SetShapePrimitiveTexture(arg0, 5, 0, 2);
    Wait(68);
    SetShapePrimitiveTexture(arg0, 5, 0, 1);
    end_event();
    return;
}

goal_scooter_happy_reaction(arg0, arg1) {  // 031DB
    PlayUISound(arg1 + 197);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 5, 0, 3);
    Wait(15);
    SetShapePrimitiveTexture(arg0, 5, 0, 2);
    Wait(39);
    SetShapePrimitiveTexture(arg0, 5, 0, 1);
    end_event();
    return;
}

goal_scooter_good_reaction(arg0, arg1) {  // 03229
    PlayUISound(arg1 + 198);
    Wait(23);
    SetShapePrimitiveTexture(arg0, 5, 0, 3);
    Wait(35);
    SetShapePrimitiveTexture(arg0, 5, 0, 1);
    end_event();
    return;
}

goal_scooter_bad_reaction(arg0, arg1) {  // 03262
    PlayUISound(arg1 + 199);
    Wait(6);
    SetShapePrimitiveTexture(arg0, 5, 0, 4);
    Wait(129);
    end_event();
    return;
}

goal_scooter_very_bad_reaction(arg0, arg1) {  // 0328D
    PlayUISound(arg1 + 200);
    Wait(7);
    SetShapePrimitiveTexture(arg0, 5, 0, 5);
    Wait(139);
    end_event();
    return;
}

goal_pan_pan_1_very_happy_reaction(arg0, arg1) {  // 032B8
    PlayUISound(arg1 + 173);
    Wait(3);
    SetShapePrimitiveTexture(arg0, 5, 1, 3);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 5, 1, 8);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 5, 1, 5);
    Wait(18);
    SetShapePrimitiveTexture(arg0, 5, 1, 2);
    Wait(38);
    SetShapePrimitiveTexture(arg0, 5, 1, 4);
    Wait(19);
    SetShapePrimitiveTexture(arg0, 5, 1, 1);
    end_event();
    return;
}

goal_pan_pan_1_happy_reaction(arg0, arg1) {  // 03345
    PlayUISound(arg1 + 174);
    Wait(3);
    SetShapePrimitiveTexture(arg0, 5, 1, 3);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 5, 1, 8);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 5, 1, 5);
    Wait(18);
    SetShapePrimitiveTexture(arg0, 5, 1, 2);
    Wait(25);
    SetShapePrimitiveTexture(arg0, 5, 1, 4);
    Wait(19);
    SetShapePrimitiveTexture(arg0, 5, 1, 1);
    end_event();
    return;
}

goal_pan_pan_1_good_reaction(arg0, arg1) {  // 033D2
    PlayUISound(arg1 + 175);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 5, 1, 5);
    Wait(18);
    SetShapePrimitiveTexture(arg0, 5, 1, 1);
    end_event();
    return;
}

goal_pan_pan_1_bad_reaction(arg0, arg1) {  // 0340B
    PlayUISound(arg1 + 176);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 5, 1, 7);
    Wait(44);
    SetShapePrimitiveTexture(arg0, 5, 1, 8);
    Wait(34);
    end_event();
    return;
}

goal_pan_pan_2_very_happy_reaction(arg0, arg1) {  // 0344B
    PlayUISound(arg1 + 173);
    Wait(3);
    SetShapePrimitiveTexture(arg0, 3, 0, 3);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 3, 0, 5);
    Wait(18);
    SetShapePrimitiveTexture(arg0, 3, 0, 2);
    Wait(38);
    SetShapePrimitiveTexture(arg0, 3, 0, 4);
    Wait(19);
    SetShapePrimitiveTexture(arg0, 3, 0, 1);
    end_event();
    return;
}

goal_pan_pan_2_happy_reaction(arg0, arg1) {  // 034D8
    PlayUISound(arg1 + 174);
    Wait(3);
    SetShapePrimitiveTexture(arg0, 3, 0, 3);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 3, 0, 5);
    Wait(18);
    SetShapePrimitiveTexture(arg0, 3, 0, 2);
    Wait(25);
    SetShapePrimitiveTexture(arg0, 3, 0, 4);
    Wait(19);
    SetShapePrimitiveTexture(arg0, 3, 0, 1);
    end_event();
    return;
}

goal_pan_pan_2_good_reaction(arg0, arg1) {  // 03565
    PlayUISound(arg1 + 175);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 3, 0, 5);
    Wait(18);
    SetShapePrimitiveTexture(arg0, 3, 0, 1);
    end_event();
    return;
}

goal_pan_pan_2_bad_reaction(arg0, arg1) {  // 0359E
    PlayUISound(arg1 + 176);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    Wait(44);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(34);
    end_event();
    return;
}

goal_picwick_very_happy_reaction(arg0, arg1) {  // 035DE
    PlayUISound(arg1 + 182);
    Wait(3);
    SetShapePrimitiveTexture(arg0, 5, 0, 2);
    Wait(23);
    SetShapePrimitiveTexture(arg0, 5, 0, 3);
    Wait(43);
    SetShapePrimitiveTexture(arg0, 5, 0, 2);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 5, 0, 0);
    end_event();
    return;
}

goal_picwick_happy_reaction(arg0, arg1) {  // 03641
    PlayUISound(arg1 + 183);
    Wait(3);
    SetShapePrimitiveTexture(arg0, 5, 0, 2);
    Wait(51);
    SetShapePrimitiveTexture(arg0, 5, 0, 0);
    end_event();
    return;
}

goal_picwick_good_reaction(arg0, arg1) {  // 0367A
    PlayUISound(arg1 + 184);
    Wait(3);
    SetShapePrimitiveTexture(arg0, 5, 0, 10);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 5, 0, 1);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 5, 0, 12);
    Wait(27);
    SetShapePrimitiveTexture(arg0, 5, 0, 0);
    end_event();
    return;
}

goal_picwick_bad_reaction(arg0, arg1) {  // 036DD
    PlayUISound(arg1 + 185);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 5, 0, 4);
    Wait(19);
    SetShapePrimitiveTexture(arg0, 5, 0, 5);
    Wait(17);
    end_event();
    return;
}

goal_lunk_1_very_happy_reaction(arg0, arg1) {  // 0371D
    PlayUISound(arg1 + 135);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(52);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

goal_lunk_1_happy_reaction(arg0, arg1) {  // 03756
    PlayUISound(arg1 + 136);
    Wait(15);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(44);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

goal_lunk_1_good_reaction(arg0, arg1) {  // 0378F
    PlayUISound(arg1 + 137);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

goal_lunk_1_bad_reaction(arg0, arg1) {  // 037C8
    PlayUISound(arg1 + 138);
    Wait(26);
    SetShapePrimitiveTexture(arg0, 0, 0, 3);
    end_event();
    return;
}

goal_lunk_2_very_happy_reaction(arg0, arg1) {  // 037EC
    PlayUISound(arg1 + 135);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(52);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

goal_lunk_2_happy_reaction(arg0, arg1) {  // 03825
    PlayUISound(arg1 + 136);
    Wait(15);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(44);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

goal_lunk_2_good_reaction(arg0, arg1) {  // 0385E
    PlayUISound(arg1 + 137);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

goal_lunk_2_bad_reaction(arg0, arg1) {  // 03897
    PlayUISound(arg1 + 138);
    Wait(26);
    SetShapePrimitiveTexture(arg0, 0, 0, 3);
    end_event();
    return;
}

goal_tippi_1_very_happy_reaction(arg0, arg1) {  // 038BB
    PlayUISound(arg1 + 163);
    Wait(17);
    SetShapePrimitiveTexture(arg0, 2, 0, 2);
    Wait(41);
    SetShapePrimitiveTexture(arg0, 2, 0, 3);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 2, 0, 4);
    Wait(144);
    SetShapePrimitiveTexture(arg0, 2, 0, 1);
    end_event();
    return;
}

goal_tippi_1_happy_reaction(arg0, arg1) {  // 0391E
    PlayUISound(arg1 + 164);
    Wait(4);
    SetShapePrimitiveTexture(arg0, 2, 0, 5);
    Wait(47);
    SetShapePrimitiveTexture(arg0, 2, 0, 6);
    Wait(29);
    SetShapePrimitiveTexture(arg0, 2, 0, 1);
    end_event();
    return;
}

goal_tippi_1_good_reaction(arg0, arg1) {  // 0396C
    PlayUISound(arg1 + 165);
    SetShapePrimitiveTexture(arg0, 2, 0, 7);
    Wait(32);
    SetShapePrimitiveTexture(arg0, 2, 0, 13);
    Wait(31);
    SetShapePrimitiveTexture(arg0, 2, 0, 1);
    end_event();
    return;
}

goal_tippi_1_bad_reaction(arg0, arg1) {  // 039B3
    PlayUISound(arg1 + 166);
    Wait(2);
    SetShapePrimitiveTexture(arg0, 2, 0, 2);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 2, 0, 8);
    Wait(48);
    SetShapePrimitiveTexture(arg0, 2, 0, 9);
    end_event();
    return;
}

goal_tippi_2_very_happy_reaction(arg0, arg1) {  // 03A01
    PlayUISound(arg1 + 163);
    Wait(17);
    SetShapePrimitiveTexture(arg0, 2, 0, 2);
    Wait(41);
    SetShapePrimitiveTexture(arg0, 2, 0, 3);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 2, 0, 4);
    Wait(144);
    SetShapePrimitiveTexture(arg0, 2, 0, 1);
    end_event();
    return;
}

goal_tippi_2_happy_reaction(arg0, arg1) {  // 03A64
    PlayUISound(arg1 + 164);
    Wait(4);
    SetShapePrimitiveTexture(arg0, 2, 0, 5);
    Wait(47);
    SetShapePrimitiveTexture(arg0, 2, 0, 6);
    Wait(29);
    SetShapePrimitiveTexture(arg0, 2, 0, 1);
    end_event();
    return;
}

goal_tippi_2_good_reaction(arg0, arg1) {  // 03AB2
    PlayUISound(arg1 + 165);
    SetShapePrimitiveTexture(arg0, 2, 0, 7);
    Wait(32);
    SetShapePrimitiveTexture(arg0, 2, 0, 13);
    Wait(31);
    SetShapePrimitiveTexture(arg0, 2, 0, 1);
    end_event();
    return;
}

goal_tippi_2_bad_reaction(arg0, arg1) {  // 03AF9
    PlayUISound(arg1 + 166);
    Wait(2);
    SetShapePrimitiveTexture(arg0, 2, 0, 2);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 2, 0, 8);
    Wait(48);
    SetShapePrimitiveTexture(arg0, 2, 0, 9);
    end_event();
    return;
}

goal_sluggy_very_happy_reaction(arg0, arg1) {  // 03B47
    PlayUISound(arg1 + 84);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 3, 1, 1);
    Wait(16);
    SetShapePrimitiveTexture(arg0, 3, 1, 0);
    Wait(45);
    SetShapePrimitiveTexture(arg0, 3, 1, 1);
    Wait(12);
    end_event();
    return;
}

goal_sluggy_happy_reaction(arg0, arg1) {  // 03B9C
    PlayUISound(arg1 + 85);
    end_event();
    return;
}

goal_sluggy_good_reaction(arg0, arg1) {  // 03BAB
    PlayUISound(arg1 + 86);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 3, 1, 1);
    Wait(10);
    SetShapePrimitiveTexture(arg0, 3, 1, 0);
    end_event();
    return;
}

goal_sluggy_bad_reaction(arg0, arg1) {  // 03BE4
    PlayUISound(arg1 + 87);
    Wait(19);
    SetShapePrimitiveTexture(arg0, 3, 1, 1);
    Wait(111);
    SetShapePrimitiveTexture(arg0, 3, 1, 0);
    end_event();
    return;
}

goal_pappy_very_happy_reaction(arg0, arg1) {  // 03C1D
    PlayUISound(arg1 + 154);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(50);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

goal_pappy_happy_reaction(arg0, arg1) {  // 03C56
    PlayUISound(arg1 + 155);
    Wait(6);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

goal_pappy_good_reaction(arg0, arg1) {  // 03C8F
    PlayUISound(arg1 + 156);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

goal_pappy_bad_reaction(arg0, arg1) {  // 03CC8
    PlayUISound(arg1 + 157);
    Wait(25);
    SetActorShapeHidden(arg0, 6, 1);
    Wait(50);
    SetActorShapeHidden(arg0, 6, 0);
    end_event();
    return;
}

goal_pepe_pappy_papoo_very_happy_reaction(arg0, arg1) {  // 03CFD
    StartSfx(arg1 + 145, 90);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(50);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

goal_pepe_pappy_papoo_happy_reaction(arg0, arg1) {  // 03D39
    StartSfx(arg1 + 146, 90);
    Wait(6);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

goal_pepe_pappy_papoo_good_reaction(arg0, arg1) {  // 03D75
    StartSfx(arg1 + 147, 90);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

goal_pepe_pappy_papoo_bad_reaction(arg0, arg1) {  // 03DB1
    StartSfx(arg1 + 148, 90);
    Wait(25);
    SetActorShapeHidden(arg0, 6, 1);
    Wait(45);
    SetActorShapeHidden(arg0, 6, 0);
    end_event();
    return;
}

goal_pepe_pappy_papoo_very_happy_reaction_models_2_3(arg0, arg1) {  // 03DE9
    Wait(1);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(50);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

goal_pepe_pappy_papoo_happy_reaction_models_2_3(arg0, arg1) {  // 03E18
    Wait(6);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

goal_pepe_pappy_papoo_good_reaction_models_2_3(arg0, arg1) {  // 03E47
    Wait(5);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

goal_pepe_pappy_papoo_bad_reaction_models_2_3(arg0, arg1) {  // 03E76
    Wait(25);
    SetActorShapeHidden(arg0, 6, 1);
    Wait(45);
    SetActorShapeHidden(arg0, 6, 0);
    end_event();
    return;
}

goal_gumbah_goo_very_happy_reaction(arg0, arg1) {  // 03EA1
    PlayUISound(arg1 + 93);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 0, 0, 6);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 0, 0, 6);
    Wait(20);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

goal_gumbah_goo_happy_reaction(arg0, arg1) {  // 03F04
    PlayUISound(arg1 + 94);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 0, 0, 7);
    Wait(15);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

goal_gumbah_goo_good_reaction(arg0, arg1) {  // 03F3D
    PlayUISound(arg1 + 95);
    Wait(4);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    Wait(45);
    SetShapePrimitiveTexture(arg0, 0, 0, 0);
    end_event();
    return;
}

goal_gumbah_goo_bad_reaction(arg0, arg1) {  // 03F76
    PlayUISound(arg1 + 96);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 0, 0, 6);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 0, 0, 5);
    Wait(60);
    SetShapePrimitiveTexture(arg0, 0, 0, 0);
    end_event();
    return;
}

goal_king_hippity_hop_very_happy_reaction(arg0, arg1) {  // 03FC4
    PlayUISound(arg1 + 12);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 3, 0, 2);
    Wait(135);
    end_event();
    return;
}

goal_king_hippity_hop_happy_reaction(arg0, arg1) {  // 03FEF
    PlayUISound(arg1 + 13);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 3, 0, 3);
    Wait(151);
    end_event();
    return;
}

goal_king_hippity_hop_good_reaction(arg0, arg1) {  // 0401A
    PlayUISound(arg1 + 14);
    Wait(24);
    SetShapePrimitiveTexture(arg0, 3, 0, 4);
    Wait(111);
    end_event();
    return;
}

goal_king_hippity_hop_bad_reaction(arg0, arg1) {  // 04045
    PlayUISound(arg1 + 15);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 3, 0, 5);
    Wait(474);
    end_event();
    return;
}

goal_captain_oinka_very_happy_reaction(arg0, arg1) {  // 04070
    PlayUISound(arg1 + 4);
    Wait(6);
    SetShapePrimitiveTexture(arg0, 0, 0, 3);
    Wait(59);
    SetShapePrimitiveTexture(arg0, 0, 0, 4);
    Wait(80);
    end_event();
    return;
}

goal_captain_oinka_happy_reaction(arg0, arg1) {  // 040B0
    PlayUISound(arg1 + 5);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 0, 0, 4);
    Wait(145);
    end_event();
    return;
}

goal_captain_oinka_good_reaction(arg0, arg1) {  // 040DB
    PlayUISound(arg1 + 6);
    Wait(11);
    SetShapePrimitiveTexture(arg0, 0, 0, 4);
    Wait(168);
    end_event();
    return;
}

goal_captain_oinka_bad_reaction(arg0, arg1) {  // 04106
    PlayUISound(arg1 + 7);
    Wait(6);
    SetShapePrimitiveTexture(arg0, 0, 0, 3);
    Wait(157);
    SetShapePrimitiveTexture(arg0, 0, 0, 6);
    Wait(162);
    end_event();
    return;
}

scooter_blink_loop(arg0, arg1) {  // 04146
    var local_2;
L04148:
    local_2 = Random() % 2;
    Wait(60);
    SetShapePrimitiveTexture(arg0, 5, 0, 12);
    Wait(4);
    SetShapePrimitiveTexture(arg0, 5, 0, 1);
    if (local_2 == 0) {
        Wait(90);
    } else {
        Wait(60);
    }
    goto L04148;
}

/* unreachable:
  04196  0x0020  OpRestoreFrame
  04197  0x0018  OpReturn
*/

results_scooter_very_happy_reaction(arg0, arg1) {  // 04198
    PlayUISound(arg1 + 196);
    Wait(13);
    SetShapePrimitiveTexture(arg0, 5, 0, 2);
    Wait(68);
    SetShapePrimitiveTexture(arg0, 5, 0, 1);
    end_event();
    return;
}

results_scooter_happy_reaction(arg0, arg1) {  // 041D1
    PlayUISound(arg1 + 197);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 5, 0, 3);
    Wait(15);
    SetShapePrimitiveTexture(arg0, 5, 0, 2);
    Wait(39);
    SetShapePrimitiveTexture(arg0, 5, 0, 1);
    end_event();
    return;
}

results_scooter_good_reaction(arg0, arg1) {  // 0421F
    PlayUISound(arg1 + 198);
    Wait(23);
    SetShapePrimitiveTexture(arg0, 5, 0, 3);
    Wait(35);
    SetShapePrimitiveTexture(arg0, 5, 0, 1);
    end_event();
    return;
}

results_scooter_bad_reaction(arg0, arg1) {  // 04258
    PlayUISound(arg1 + 199);
    Wait(6);
    SetShapePrimitiveTexture(arg0, 5, 0, 4);
    Wait(129);
    SetShapePrimitiveTexture(arg0, 5, 0, 1);
    end_event();
    return;
}

results_scooter_very_bad_reaction(arg0, arg1) {  // 04291
    PlayUISound(arg1 + 199);
    Wait(7);
    SetShapePrimitiveTexture(arg0, 5, 0, 5);
    Wait(139);
    SetShapePrimitiveTexture(arg0, 5, 0, 1);
    end_event();
    return;
}

results_pan_pan_1_very_happy_reaction(arg0, arg1) {  // 042CA
    PlayUISound(arg1 + 173);
    Wait(3);
    SetShapePrimitiveTexture(arg0, 5, 1, 3);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 5, 1, 8);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 5, 1, 5);
    Wait(18);
    SetShapePrimitiveTexture(arg0, 5, 1, 2);
    Wait(38);
    SetShapePrimitiveTexture(arg0, 5, 1, 4);
    Wait(19);
    SetShapePrimitiveTexture(arg0, 5, 1, 1);
    end_event();
    return;
}

results_pan_pan_1_happy_reaction(arg0, arg1) {  // 04357
    PlayUISound(arg1 + 174);
    Wait(3);
    SetShapePrimitiveTexture(arg0, 5, 1, 3);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 5, 1, 8);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 5, 1, 5);
    Wait(18);
    SetShapePrimitiveTexture(arg0, 5, 1, 2);
    Wait(25);
    SetShapePrimitiveTexture(arg0, 5, 1, 4);
    Wait(19);
    SetShapePrimitiveTexture(arg0, 5, 1, 1);
    end_event();
    return;
}

results_pan_pan_1_good_reaction(arg0, arg1) {  // 043E4
    PlayUISound(arg1 + 175);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 5, 1, 5);
    Wait(18);
    SetShapePrimitiveTexture(arg0, 5, 1, 1);
    end_event();
    return;
}

results_pan_pan_1_bad_reaction(arg0, arg1) {  // 0441D
    PlayUISound(arg1 + 176);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 5, 1, 7);
    Wait(44);
    SetShapePrimitiveTexture(arg0, 5, 1, 8);
    Wait(34);
    SetShapePrimitiveTexture(arg0, 5, 1, 1);
    end_event();
    return;
}

results_pan_pan_2_very_happy_reaction(arg0, arg1) {  // 0446B
    PlayUISound(arg1 + 173);
    Wait(3);
    SetShapePrimitiveTexture(arg0, 3, 0, 3);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 3, 0, 5);
    Wait(18);
    SetShapePrimitiveTexture(arg0, 3, 0, 2);
    Wait(38);
    SetShapePrimitiveTexture(arg0, 3, 0, 4);
    Wait(19);
    SetShapePrimitiveTexture(arg0, 3, 0, 1);
    end_event();
    return;
}

results_pan_pan_2_happy_reaction(arg0, arg1) {  // 044F8
    PlayUISound(arg1 + 174);
    Wait(3);
    SetShapePrimitiveTexture(arg0, 3, 0, 3);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 3, 0, 5);
    Wait(18);
    SetShapePrimitiveTexture(arg0, 3, 0, 2);
    Wait(25);
    SetShapePrimitiveTexture(arg0, 3, 0, 4);
    Wait(19);
    SetShapePrimitiveTexture(arg0, 3, 0, 1);
    end_event();
    return;
}

results_pan_pan_2_good_reaction(arg0, arg1) {  // 04585
    PlayUISound(arg1 + 175);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 3, 0, 5);
    Wait(18);
    SetShapePrimitiveTexture(arg0, 3, 0, 1);
    end_event();
    return;
}

results_pan_pan_2_bad_reaction(arg0, arg1) {  // 045BE
    PlayUISound(arg1 + 176);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    Wait(44);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(34);
    SetShapePrimitiveTexture(arg0, 3, 0, 1);
    end_event();
    return;
}

results_picwick_very_happy_reaction(arg0, arg1) {  // 0460C
    PlayUISound(arg1 + 182);
    Wait(3);
    SetShapePrimitiveTexture(arg0, 5, 0, 2);
    Wait(23);
    SetShapePrimitiveTexture(arg0, 5, 0, 3);
    Wait(43);
    SetShapePrimitiveTexture(arg0, 5, 0, 2);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 5, 0, 0);
    end_event();
    return;
}

results_picwick_happy_reaction(arg0, arg1) {  // 0466F
    PlayUISound(arg1 + 183);
    Wait(3);
    SetShapePrimitiveTexture(arg0, 5, 0, 2);
    Wait(51);
    SetShapePrimitiveTexture(arg0, 5, 0, 0);
    end_event();
    return;
}

results_picwick_good_reaction(arg0, arg1) {  // 046A8
    PlayUISound(arg1 + 184);
    Wait(3);
    SetShapePrimitiveTexture(arg0, 5, 0, 10);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 5, 0, 1);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 5, 0, 12);
    Wait(27);
    SetShapePrimitiveTexture(arg0, 5, 0, 0);
    end_event();
    return;
}

results_picwick_bad_reaction(arg0, arg1) {  // 0470B
    PlayUISound(arg1 + 185);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 5, 0, 4);
    Wait(19);
    SetShapePrimitiveTexture(arg0, 5, 0, 5);
    Wait(17);
    SetShapePrimitiveTexture(arg0, 5, 0, 6);
    end_event();
    return;
}

results_lunk_1_very_happy_reaction(arg0, arg1) {  // 04759
    PlayUISound(arg1 + 135);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(52);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

results_lunk_1_happy_reaction(arg0, arg1) {  // 04792
    PlayUISound(arg1 + 136);
    Wait(15);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(44);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

results_lunk_1_good_reaction(arg0, arg1) {  // 047CB
    PlayUISound(arg1 + 137);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

results_lunk_1_bad_reaction(arg0, arg1) {  // 04804
    PlayUISound(arg1 + 138);
    Wait(26);
    SetShapePrimitiveTexture(arg0, 0, 0, 3);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

results_lunk_2_very_happy_reaction(arg0, arg1) {  // 0483D
    PlayUISound(arg1 + 135);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(52);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

results_lunk_2_happy_reaction(arg0, arg1) {  // 04876
    PlayUISound(arg1 + 136);
    Wait(15);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(44);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

results_lunk_2_good_reaction(arg0, arg1) {  // 048AF
    PlayUISound(arg1 + 137);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

results_lunk_2_bad_reaction(arg0, arg1) {  // 048E8
    PlayUISound(arg1 + 138);
    Wait(26);
    SetShapePrimitiveTexture(arg0, 0, 0, 3);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

results_tippi_1_very_happy_reaction(arg0, arg1) {  // 04921
    PlayUISound(arg1 + 163);
    Wait(17);
    SetShapePrimitiveTexture(arg0, 2, 0, 2);
    Wait(41);
    SetShapePrimitiveTexture(arg0, 2, 0, 3);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 2, 0, 4);
    Wait(144);
    SetShapePrimitiveTexture(arg0, 2, 0, 1);
    end_event();
    return;
}

results_tippi_1_happy_reaction(arg0, arg1) {  // 04984
    PlayUISound(arg1 + 164);
    Wait(4);
    SetShapePrimitiveTexture(arg0, 2, 0, 5);
    Wait(47);
    SetShapePrimitiveTexture(arg0, 2, 0, 6);
    Wait(29);
    SetShapePrimitiveTexture(arg0, 2, 0, 1);
    end_event();
    return;
}

results_tippi_1_good_reaction(arg0, arg1) {  // 049D2
    PlayUISound(arg1 + 165);
    SetShapePrimitiveTexture(arg0, 2, 0, 7);
    Wait(32);
    SetShapePrimitiveTexture(arg0, 2, 0, 13);
    Wait(31);
    SetShapePrimitiveTexture(arg0, 2, 0, 1);
    end_event();
    return;
}

results_tippi_1_bad_reaction(arg0, arg1) {  // 04A19
    PlayUISound(arg1 + 166);
    Wait(2);
    SetShapePrimitiveTexture(arg0, 2, 0, 2);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 2, 0, 8);
    Wait(48);
    SetShapePrimitiveTexture(arg0, 2, 0, 9);
    end_event();
    return;
}

results_tippi_2_very_happy_reaction(arg0, arg1) {  // 04A67
    PlayUISound(arg1 + 163);
    Wait(17);
    SetShapePrimitiveTexture(arg0, 2, 0, 2);
    Wait(41);
    SetShapePrimitiveTexture(arg0, 2, 0, 3);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 2, 0, 4);
    Wait(144);
    SetShapePrimitiveTexture(arg0, 2, 0, 1);
    end_event();
    return;
}

results_tippi_2_happy_reaction(arg0, arg1) {  // 04ACA
    PlayUISound(arg1 + 164);
    Wait(4);
    SetShapePrimitiveTexture(arg0, 2, 0, 5);
    Wait(47);
    SetShapePrimitiveTexture(arg0, 2, 0, 6);
    Wait(29);
    SetShapePrimitiveTexture(arg0, 2, 0, 1);
    end_event();
    return;
}

results_tippi_2_good_reaction(arg0, arg1) {  // 04B18
    PlayUISound(arg1 + 165);
    SetShapePrimitiveTexture(arg0, 2, 0, 7);
    Wait(32);
    SetShapePrimitiveTexture(arg0, 2, 0, 13);
    Wait(31);
    SetShapePrimitiveTexture(arg0, 2, 0, 1);
    end_event();
    return;
}

results_tippi_2_bad_reaction(arg0, arg1) {  // 04B5F
    PlayUISound(arg1 + 166);
    Wait(2);
    SetShapePrimitiveTexture(arg0, 2, 0, 2);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 2, 0, 8);
    Wait(48);
    SetShapePrimitiveTexture(arg0, 2, 0, 9);
    end_event();
    return;
}

results_sluggy_very_happy_reaction(arg0, arg1) {  // 04BAD
    PlayUISound(arg1 + 84);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 3, 1, 1);
    Wait(16);
    SetShapePrimitiveTexture(arg0, 3, 1, 0);
    Wait(45);
    SetShapePrimitiveTexture(arg0, 3, 1, 1);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 3, 1, 0);
    end_event();
    return;
}

results_sluggy_happy_reaction(arg0) {  // 04C10
    PlayUISound(arg0 + 85);
    end_event();
    return;
}

results_sluggy_good_reaction(arg0, arg1) {  // 04C1F
    PlayUISound(arg1 + 86);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 3, 1, 1);
    Wait(10);
    SetShapePrimitiveTexture(arg0, 3, 1, 0);
    end_event();
    return;
}

results_sluggy_bad_reaction(arg0, arg1) {  // 04C58
    PlayUISound(arg1 + 87);
    Wait(19);
    SetShapePrimitiveTexture(arg0, 3, 1, 1);
    Wait(111);
    SetShapePrimitiveTexture(arg0, 3, 1, 0);
    end_event();
    return;
}

results_pappy_very_happy_reaction(arg0, arg1) {  // 04C91
    PlayUISound(arg1 + 154);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(50);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

results_pappy_happy_reaction(arg0, arg1) {  // 04CCA
    PlayUISound(arg1 + 155);
    Wait(6);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

results_pappy_good_reaction(arg0, arg1) {  // 04D03
    PlayUISound(arg1 + 156);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

results_pappy_bad_reaction(arg0, arg1) {  // 04D3C
    PlayUISound(arg1 + 157);
    Wait(25);
    SetActorShapeHidden(arg0, 6, 1);
    Wait(45);
    SetActorShapeHidden(arg0, 6, 0);
    end_event();
    return;
}

results_pepe_pappy_papoo_very_happy_reaction(arg0, arg1) {  // 04D71
    var results_character_part = GetResultsCharacterPart(arg0, 0);
    var results_character_part_2 = GetResultsCharacterPart(arg0, 1);
    var results_character_part_3 = GetResultsCharacterPart(arg0, 2);
    PlayUISound(arg1 + 145);
    Wait(1);
    SetShapePrimitiveTexture(results_character_part, 3, 0, 8);
    SetShapePrimitiveTexture(results_character_part_2, 3, 0, 8);
    SetShapePrimitiveTexture(results_character_part_3, 3, 0, 8);
    Wait(50);
    SetShapePrimitiveTexture(results_character_part, 3, 0, 7);
    SetShapePrimitiveTexture(results_character_part_2, 3, 0, 7);
    SetShapePrimitiveTexture(results_character_part_3, 3, 0, 7);
    end_event();
    return;
}

results_pepe_pappy_papoo_happy_reaction(arg0, arg1) {  // 04E0C
    var results_character_part = GetResultsCharacterPart(arg0, 0);
    var results_character_part_2 = GetResultsCharacterPart(arg0, 1);
    var results_character_part_3 = GetResultsCharacterPart(arg0, 2);
    PlayUISound(arg1 + 146);
    Wait(6);
    SetShapePrimitiveTexture(results_character_part, 3, 0, 8);
    SetShapePrimitiveTexture(results_character_part_2, 3, 0, 8);
    SetShapePrimitiveTexture(results_character_part_3, 3, 0, 8);
    Wait(40);
    SetShapePrimitiveTexture(results_character_part, 3, 0, 7);
    SetShapePrimitiveTexture(results_character_part_2, 3, 0, 7);
    SetShapePrimitiveTexture(results_character_part_3, 3, 0, 7);
    end_event();
    return;
}

results_pepe_pappy_papoo_good_reaction(arg0, arg1) {  // 04EA7
    var results_character_part = GetResultsCharacterPart(arg0, 0);
    var results_character_part_2 = GetResultsCharacterPart(arg0, 1);
    var results_character_part_3 = GetResultsCharacterPart(arg0, 2);
    PlayUISound(arg1 + 147);
    Wait(5);
    SetShapePrimitiveTexture(results_character_part, 3, 0, 8);
    SetShapePrimitiveTexture(results_character_part_2, 3, 0, 8);
    SetShapePrimitiveTexture(results_character_part_3, 3, 0, 8);
    Wait(30);
    SetShapePrimitiveTexture(results_character_part, 3, 0, 7);
    SetShapePrimitiveTexture(results_character_part_2, 3, 0, 7);
    SetShapePrimitiveTexture(results_character_part_3, 3, 0, 7);
    end_event();
    return;
}

results_pepe_pappy_papoo_bad_reaction(arg0, arg1) {  // 04F42
    var results_character_part = GetResultsCharacterPart(arg0, 0);
    var results_character_part_2 = GetResultsCharacterPart(arg0, 1);
    var results_character_part_3 = GetResultsCharacterPart(arg0, 2);
    PlayUISound(arg1 + 148);
    Wait(25);
    SetActorShapeHidden(results_character_part, 6, 1);
    SetActorShapeHidden(results_character_part_2, 6, 1);
    SetActorShapeHidden(results_character_part_3, 6, 1);
    Wait(45);
    SetActorShapeHidden(results_character_part, 6, 0);
    SetActorShapeHidden(results_character_part_2, 6, 0);
    SetActorShapeHidden(results_character_part_3, 6, 0);
    end_event();
    return;
}

results_gumbah_goo_very_happy_reaction(arg0, arg1) {  // 04FD1
    PlayUISound(arg1 + 93);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 0, 0, 6);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 0, 0, 6);
    Wait(20);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    Wait(98);
    SetShapePrimitiveTexture(arg0, 0, 0, 0);
    end_event();
    return;
}

results_gumbah_goo_happy_reaction(arg0, arg1) {  // 05049
    PlayUISound(arg1 + 94);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 0, 0, 7);
    Wait(15);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    Wait(155);
    SetShapePrimitiveTexture(arg0, 0, 0, 0);
    end_event();
    return;
}

results_gumbah_goo_good_reaction(arg0, arg1) {  // 05097
    PlayUISound(arg1 + 95);
    Wait(4);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    Wait(45);
    SetShapePrimitiveTexture(arg0, 0, 0, 0);
    end_event();
    return;
}

results_gumbah_goo_bad_reaction(arg0, arg1) {  // 050D0
    PlayUISound(arg1 + 96);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 0, 0, 6);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 0, 0, 5);
    Wait(60);
    SetShapePrimitiveTexture(arg0, 0, 0, 0);
    end_event();
    return;
}

results_king_hippity_hop_very_happy_reaction(arg0, arg1) {  // 0511E
    PlayUISound(arg1 + 12);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 3, 0, 2);
    Wait(135);
    SetShapePrimitiveTexture(arg0, 3, 0, 1);
    end_event();
    return;
}

results_king_hippity_hop_happy_reaction(arg0, arg1) {  // 05157
    PlayUISound(arg1 + 13);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 3, 0, 3);
    Wait(151);
    SetShapePrimitiveTexture(arg0, 3, 0, 1);
    end_event();
    return;
}

results_king_hippity_hop_good_reaction(arg0, arg1) {  // 05190
    PlayUISound(arg1 + 14);
    Wait(24);
    SetShapePrimitiveTexture(arg0, 3, 0, 4);
    Wait(111);
    SetShapePrimitiveTexture(arg0, 3, 0, 1);
    end_event();
    return;
}

results_king_hippity_hop_bad_reaction(arg0, arg1) {  // 051C9
    PlayUISound(arg1 + 15);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 3, 0, 5);
    Wait(474);
    SetShapePrimitiveTexture(arg0, 3, 0, 1);
    end_event();
    return;
}

results_captain_oinka_very_happy_reaction(arg0, arg1) {  // 05202
    PlayUISound(arg1 + 4);
    Wait(6);
    SetShapePrimitiveTexture(arg0, 0, 0, 3);
    Wait(59);
    SetShapePrimitiveTexture(arg0, 0, 0, 4);
    Wait(80);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    end_event();
    return;
}

results_captain_oinka_happy_reaction(arg0, arg1) {  // 05250
    PlayUISound(arg1 + 5);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 0, 0, 4);
    Wait(145);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    end_event();
    return;
}

results_captain_oinka_good_reaction(arg0, arg1) {  // 05289
    PlayUISound(arg1 + 6);
    Wait(11);
    SetShapePrimitiveTexture(arg0, 0, 0, 4);
    Wait(168);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    end_event();
    return;
}

results_captain_oinka_bad_reaction(arg0, arg1) {  // 052C2
    PlayUISound(arg1 + 7);
    Wait(6);
    SetShapePrimitiveTexture(arg0, 0, 0, 3);
    Wait(157);
    SetShapePrimitiveTexture(arg0, 0, 0, 6);
    Wait(162);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    end_event();
    return;
}

orphan_05310() {
    var local_2, animation_node;
    var actor = GetActor(20);
    if (actor) {
        animation_node = AllocAnimationNode(0, 23, -1);
        if (animation_node) {
            SetAnimationTarget(animation_node, actor);
            SetTextureScroll(animation_node, 0, 0.5f);
        }
    }
    animation_node = AllocAnimationNode(0, 24, -1);
    if (animation_node) {
        InitConveyorBeltAnimation(animation_node, 0, 0.5f);
        local_2 = 21;
        while (local_2 <= 34) {
            SetActorBorrowedExtraData(animation_node, GetActor(local_2));
            local_2 += 1;
        }
    }
    return;
}

sub_05392() {
    var aim_zone = AimZone();
    var active_player_model = ActivePlayerModel();
    var active_player_model2 = ActivePlayerModel2();
    var active_player_model3 = ActivePlayerModel3();
    switch (aim_zone) {
    case 1:
        SetActorPos(active_player_model, 25.92f, 4.0f, 12.71f);
        if (active_player_model2) {
            SetActorPos(active_player_model2, 25.92f, 4.0f, 12.71f);
        }
        if (active_player_model3) {
            SetActorPos(active_player_model3, 25.92f, 4.0f, 12.71f);
        }
        SettleYOnGround(active_player_model);
        if (active_player_model2) {
            SettleYOnGround(active_player_model2);
        }
        if (active_player_model3) {
            SettleYOnGround(active_player_model3);
        }
        break;
    case 2:
        SetActorPos(active_player_model, 77.5f, 7.0f, 33.0f);
        if (active_player_model2) {
            SetActorPos(active_player_model2, 77.5f, 7.0f, 33.0f);
        }
        if (active_player_model3) {
            SetActorPos(active_player_model3, 77.5f, 7.0f, 33.0f);
        }
        SettleYOnGround(active_player_model);
        if (active_player_model2) {
            SettleYOnGround(active_player_model2);
        }
        if (active_player_model3) {
            SettleYOnGround(active_player_model3);
        }
        break;
    case 3:
        SetActorPos(active_player_model, 17.33f, 10.0f, 60.7f);
        if (active_player_model2) {
            SetActorPos(active_player_model2, 17.33f, 10.0f, 60.7f);
        }
        if (active_player_model3) {
            SetActorPos(active_player_model3, 17.33f, 10.0f, 60.7f);
        }
        SettleYOnGround(active_player_model);
        if (active_player_model2) {
            SettleYOnGround(active_player_model2);
        }
        if (active_player_model3) {
            SettleYOnGround(active_player_model3);
        }
        break;
    }
    return;
}

sub_054F8() {
    var player_count, player_score_2, local_14;
    sub_05392();
    var aim_zone = AimZone();
    var local_2 = 0;
    var local_3 = 0;
    var local_4 = 0;
    var active_player = GetActivePlayer();
    var active_player_model = ActivePlayerModel();
    var active_player_model2 = ActivePlayerModel2();
    var active_player_model3 = ActivePlayerModel3();
    var player_character_kind = PlayerCharacterKind(active_player);
    var player_score = PlayerScore(active_player);
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    if (active_player_stroke_index == 0) {
        local_14 = CHARACTER_ANIM_VERY_HAPPY;
    } else {
        player_count = PlayerCount();
        while (local_2 < player_count) {
            if (local_2 != active_player) {
                if (PlayerFinished(local_2)) {
                    player_score_2 = PlayerScore(local_2);
                    if (player_score < player_score_2) {
                        local_3 = 1;
                    } else if (player_score == player_score_2 && local_3 != 1) {
                        local_3 = 2;
                    }
                } else {
                    local_4 += 1;
                }
            }
            local_2 += 1;
        }
        if (player_count - 1 == local_4) {
            local_14 = CHARACTER_ANIM_GOOD;
        } else if (local_3 == 2) {
            local_14 = CHARACTER_ANIM_GOOD;
        } else if (local_3 == 1) {
            if (player_character_kind == CHARACTER_SCOOTER || player_character_kind == CHARACTER_SPARKY_WHOOSH_1 || player_character_kind == CHARACTER_SPARKY_WHOOSH_2) {
                local_14 = CHARACTER_ANIM_VERY_BAD;
            } else {
                local_14 = CHARACTER_ANIM_BAD;
            }
        } else if (local_3 == 0) {
            local_14 = CHARACTER_ANIM_HAPPY;
        }
    }
    ClearActorFlags(active_player_model, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    if (active_player_model2) {
        ClearActorFlags(active_player_model2, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    }
    if (active_player_model3) {
        ClearActorFlags(active_player_model3, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    }
    ActivateView(1);
    SetCameraMode(4);
    switch (aim_zone) {
    case 1:
        SetCameraAxisAngle(-0.426f, -0.904f, 0.005f, 0.546f);
        SetCameraEye(24.14f, 4.85f, 9.79f);
        FaceToward(active_player_model, 24.14f, 4.85f, 9.79f);
        if (active_player_model2) {
            FaceToward(active_player_model2, 24.14f, 4.85f, 9.79f);
        }
        if (active_player_model3) {
            FaceToward(active_player_model3, 24.14f, 4.85f, 9.79f);
        }
        break;
    case 2:
        SetCameraAxisAngle(-0.102f, 0.985f, -0.133f, 1.577f);
        SetCameraEye(80.89f, 7.92f, 32.93f);
        FaceToward(active_player_model, 80.89f, 7.92f, 32.93f);
        if (active_player_model2) {
            FaceToward(active_player_model2, 80.89f, 7.92f, 32.93f);
        }
        if (active_player_model3) {
            FaceToward(active_player_model3, 80.89f, 7.92f, 32.93f);
        }
        break;
    case 3:
        SetCameraAxisAngle(0.082f, 0.99f, -0.112f, 3.931f);
        SetCameraEye(15.24f, 10.85f, 62.72f);
        FaceToward(active_player_model, 15.24f, 10.85f, 62.72f);
        if (active_player_model2) {
            FaceToward(active_player_model2, 15.24f, 10.85f, 62.72f);
        }
        if (active_player_model3) {
            FaceToward(active_player_model3, 15.24f, 10.85f, 62.72f);
        }
        break;
    }
    SetActorSubtype(active_player_model, 7);
    SwitchAnimAndHold(active_player_model, local_14);
    if (active_player_model2) {
        SetActorSubtype(active_player_model2, 7);
        SwitchAnimAndHold(active_player_model2, local_14);
    }
    if (active_player_model3) {
        SetActorSubtype(active_player_model3, 7);
        SwitchAnimAndHold(active_player_model3, local_14);
    }
    if (player_character_kind == CHARACTER_KING_HIPPITY_HOP) {
        SetActorShapeHidden(active_player_model, 5, 0);
    } else if (player_character_kind == CHARACTER_CAPTAIN_OINKA) {
        SetActorShapeHidden(active_player_model, 6, 0);
    }
    var local_6 = 0;
    if (local_14 == CHARACTER_ANIM_VERY_HAPPY) {
        switch (player_character_kind) {
        case CHARACTER_SCOOTER:
            StartScript(goal_scooter_very_happy_reaction, active_player_model, local_6);
            break;
        case CHARACTER_PICWICK:
            StartScript(goal_picwick_very_happy_reaction, active_player_model, local_6);
            break;
        case CHARACTER_SLUGGY:
            StartScript(goal_sluggy_very_happy_reaction, active_player_model, local_6);
            break;
        case CHARACTER_PAN_PAN_1:
            StartScript(goal_pan_pan_1_very_happy_reaction, active_player_model, local_6);
            break;
        case CHARACTER_PAN_PAN_2:
            StartScript(goal_pan_pan_2_very_happy_reaction, active_player_model, local_6);
            break;
        case CHARACTER_LUNK_1:
            StartScript(goal_lunk_1_very_happy_reaction, active_player_model, local_6);
            break;
        case CHARACTER_LUNK_2:
            StartScript(goal_lunk_2_very_happy_reaction, active_player_model, local_6);
            break;
        case CHARACTER_TIPPI_1:
            StartScript(goal_tippi_1_very_happy_reaction, active_player_model, local_6);
            break;
        case CHARACTER_TIPPI_2:
            StartScript(goal_tippi_2_very_happy_reaction, active_player_model, local_6);
            break;
        case CHARACTER_PAPPY:
            StartScript(goal_pappy_very_happy_reaction, active_player_model, local_6);
            break;
        case CHARACTER_PEPE_PAPPY_PAPOO:
            StartScript(goal_pepe_pappy_papoo_very_happy_reaction, active_player_model, local_6);
            if (active_player_model2) {
                StartScript(goal_pepe_pappy_papoo_very_happy_reaction_models_2_3, active_player_model2, 0);
            }
            if (active_player_model3) {
                StartScript(goal_pepe_pappy_papoo_very_happy_reaction_models_2_3, active_player_model3, 0);
            }
            break;
        case CHARACTER_KOSMO_1:
            StartSfx(local_6 + 126, 100);
            break;
        case CHARACTER_KOSMO_2:
            StartSfx(local_6 + 126, 100);
            break;
        case CHARACTER_WADDLELOT_1:
            PlayUISound(local_6 + 115);
            break;
        case CHARACTER_WADDLELOT_2:
            PlayUISound(local_6 + 115);
            break;
        case CHARACTER_SPARKY_WHOOSH_1:
            PlayUISound(local_6 + 104);
            break;
        case CHARACTER_SPARKY_WHOOSH_2:
            PlayUISound(local_6 + 104);
            break;
        case CHARACTER_GUMBAH_GOO:
            StartScript(goal_gumbah_goo_very_happy_reaction, active_player_model, local_6);
            break;
        case CHARACTER_KING_HIPPITY_HOP:
            StartScript(goal_king_hippity_hop_very_happy_reaction, active_player_model, local_6);
            break;
        case CHARACTER_CAPTAIN_OINKA:
            StartScript(goal_captain_oinka_very_happy_reaction, active_player_model, local_6);
            break;
        }
    } else if (local_14 == CHARACTER_ANIM_HAPPY) {
        switch (player_character_kind) {
        case CHARACTER_SCOOTER:
            StartScript(goal_scooter_happy_reaction, active_player_model, local_6);
            break;
        case CHARACTER_PICWICK:
            StartScript(goal_picwick_happy_reaction, active_player_model, local_6);
            break;
        case CHARACTER_SLUGGY:
            StartScript(goal_sluggy_happy_reaction, active_player_model, local_6);
            break;
        case CHARACTER_PAN_PAN_1:
            StartScript(goal_pan_pan_1_happy_reaction, active_player_model, local_6);
            break;
        case CHARACTER_PAN_PAN_2:
            StartScript(goal_pan_pan_2_happy_reaction, active_player_model, local_6);
            break;
        case CHARACTER_LUNK_1:
            StartScript(goal_lunk_1_happy_reaction, active_player_model, local_6);
            break;
        case CHARACTER_LUNK_2:
            StartScript(goal_lunk_2_happy_reaction, active_player_model, local_6);
            break;
        case CHARACTER_TIPPI_1:
            StartScript(goal_tippi_1_happy_reaction, active_player_model, local_6);
            break;
        case CHARACTER_TIPPI_2:
            StartScript(goal_tippi_2_happy_reaction, active_player_model, local_6);
            break;
        case CHARACTER_PAPPY:
            StartScript(goal_pappy_happy_reaction, active_player_model, local_6);
            break;
        case CHARACTER_PEPE_PAPPY_PAPOO:
            StartScript(goal_pepe_pappy_papoo_happy_reaction, active_player_model, local_6);
            if (active_player_model2) {
                StartScript(goal_pepe_pappy_papoo_happy_reaction_models_2_3, active_player_model2, 0);
            }
            if (active_player_model3) {
                StartScript(goal_pepe_pappy_papoo_happy_reaction_models_2_3, active_player_model3, 0);
            }
            break;
        case CHARACTER_KOSMO_1:
            StartSfx(local_6 + 127, 100);
            break;
        case CHARACTER_KOSMO_2:
            StartSfx(local_6 + 127, 100);
            break;
        case CHARACTER_WADDLELOT_1:
            PlayUISound(local_6 + 116);
            break;
        case CHARACTER_WADDLELOT_2:
            PlayUISound(local_6 + 116);
            break;
        case CHARACTER_SPARKY_WHOOSH_1:
            PlayUISound(local_6 + 105);
            break;
        case CHARACTER_SPARKY_WHOOSH_2:
            PlayUISound(local_6 + 105);
            break;
        case CHARACTER_GUMBAH_GOO:
            StartScript(goal_gumbah_goo_happy_reaction, active_player_model, local_6);
            break;
        case CHARACTER_KING_HIPPITY_HOP:
            StartScript(goal_king_hippity_hop_happy_reaction, active_player_model, local_6);
            break;
        case CHARACTER_CAPTAIN_OINKA:
            StartScript(goal_captain_oinka_happy_reaction, active_player_model, local_6);
            break;
        }
    } else if (local_14 == CHARACTER_ANIM_GOOD) {
        switch (player_character_kind) {
        case CHARACTER_SCOOTER:
            StartScript(goal_scooter_good_reaction, active_player_model, local_6);
            break;
        case CHARACTER_PICWICK:
            StartScript(goal_picwick_good_reaction, active_player_model, local_6);
            break;
        case CHARACTER_SLUGGY:
            StartScript(goal_sluggy_good_reaction, active_player_model, local_6);
            break;
        case CHARACTER_PAN_PAN_1:
            StartScript(goal_pan_pan_1_good_reaction, active_player_model, local_6);
            break;
        case CHARACTER_PAN_PAN_2:
            StartScript(goal_pan_pan_2_good_reaction, active_player_model, local_6);
            break;
        case CHARACTER_LUNK_1:
            StartScript(goal_lunk_1_good_reaction, active_player_model, local_6);
            break;
        case CHARACTER_LUNK_2:
            StartScript(goal_lunk_2_good_reaction, active_player_model, local_6);
            break;
        case CHARACTER_TIPPI_1:
            StartScript(goal_tippi_1_good_reaction, active_player_model, local_6);
            break;
        case CHARACTER_TIPPI_2:
            StartScript(goal_tippi_2_good_reaction, active_player_model, local_6);
            break;
        case CHARACTER_PAPPY:
            StartScript(goal_pappy_good_reaction, active_player_model, local_6);
            break;
        case CHARACTER_PEPE_PAPPY_PAPOO:
            StartScript(goal_pepe_pappy_papoo_good_reaction, active_player_model, local_6);
            if (active_player_model2) {
                StartScript(goal_pepe_pappy_papoo_good_reaction_models_2_3, active_player_model2, 0);
            }
            if (active_player_model3) {
                StartScript(goal_pepe_pappy_papoo_good_reaction_models_2_3, active_player_model3, 0);
            }
            break;
        case CHARACTER_KOSMO_1:
            StartSfx(local_6 + 128, 100);
            break;
        case CHARACTER_KOSMO_2:
            StartSfx(local_6 + 128, 100);
            break;
        case CHARACTER_WADDLELOT_1:
            PlayUISound(local_6 + 120);
            break;
        case CHARACTER_WADDLELOT_2:
            PlayUISound(local_6 + 120);
            break;
        case CHARACTER_SPARKY_WHOOSH_1:
            PlayUISound(local_6 + 106);
            break;
        case CHARACTER_SPARKY_WHOOSH_2:
            PlayUISound(local_6 + 106);
            break;
        case CHARACTER_GUMBAH_GOO:
            StartScript(goal_gumbah_goo_good_reaction, active_player_model, local_6);
            break;
        case CHARACTER_KING_HIPPITY_HOP:
            StartScript(goal_king_hippity_hop_good_reaction, active_player_model, local_6);
            break;
        case CHARACTER_CAPTAIN_OINKA:
            StartScript(goal_captain_oinka_good_reaction, active_player_model, local_6);
            break;
        }
    } else if (local_14 == CHARACTER_ANIM_BAD) {
        switch (player_character_kind) {
        case CHARACTER_SCOOTER:
            StartScript(goal_scooter_bad_reaction, active_player_model, local_6);
            break;
        case CHARACTER_PICWICK:
            StartScript(goal_picwick_bad_reaction, active_player_model, local_6);
            break;
        case CHARACTER_SLUGGY:
            StartScript(goal_sluggy_bad_reaction, active_player_model, local_6);
            break;
        case CHARACTER_PAN_PAN_1:
            StartScript(goal_pan_pan_1_bad_reaction, active_player_model, local_6);
            break;
        case CHARACTER_PAN_PAN_2:
            StartScript(goal_pan_pan_2_bad_reaction, active_player_model, local_6);
            break;
        case CHARACTER_LUNK_1:
            StartScript(goal_lunk_1_bad_reaction, active_player_model, local_6);
            break;
        case CHARACTER_LUNK_2:
            StartScript(goal_lunk_2_bad_reaction, active_player_model, local_6);
            break;
        case CHARACTER_TIPPI_1:
            StartScript(goal_tippi_1_bad_reaction, active_player_model, local_6);
            break;
        case CHARACTER_TIPPI_2:
            StartScript(goal_tippi_2_bad_reaction, active_player_model, local_6);
            break;
        case CHARACTER_PAPPY:
            StartScript(goal_pappy_bad_reaction, active_player_model, local_6);
            break;
        case CHARACTER_PEPE_PAPPY_PAPOO:
            StartScript(goal_pepe_pappy_papoo_bad_reaction, active_player_model, local_6);
            if (active_player_model2) {
                StartScript(goal_pepe_pappy_papoo_bad_reaction_models_2_3, active_player_model2, 0);
            }
            if (active_player_model3) {
                StartScript(goal_pepe_pappy_papoo_bad_reaction_models_2_3, active_player_model3, 0);
            }
            break;
        case CHARACTER_KOSMO_1:
            StartSfx(local_6 + 129, 100);
            break;
        case CHARACTER_KOSMO_2:
            StartSfx(local_6 + 129, 100);
            break;
        case CHARACTER_WADDLELOT_1:
            PlayUISound(local_6 + 117);
            break;
        case CHARACTER_WADDLELOT_2:
            PlayUISound(local_6 + 117);
            break;
        case CHARACTER_SPARKY_WHOOSH_1:
            PlayUISound(local_6 + 107);
            break;
        case CHARACTER_SPARKY_WHOOSH_2:
            PlayUISound(local_6 + 107);
            break;
        case CHARACTER_GUMBAH_GOO:
            StartScript(goal_gumbah_goo_bad_reaction, active_player_model, local_6);
            break;
        case CHARACTER_KING_HIPPITY_HOP:
            StartScript(goal_king_hippity_hop_bad_reaction, active_player_model, local_6);
            break;
        case CHARACTER_CAPTAIN_OINKA:
            StartScript(goal_captain_oinka_bad_reaction, active_player_model, local_6);
            break;
        }
    } else {
        switch (player_character_kind) {
        case CHARACTER_SCOOTER:
            StartScript(goal_scooter_very_bad_reaction, active_player_model, local_6);
            break;
        case CHARACTER_SPARKY_WHOOSH_1:
            PlayUISound(local_6 + 108);
            break;
        case CHARACTER_SPARKY_WHOOSH_2:
            PlayUISound(local_6 + 108);
            break;
        }
    }
    while (!(GetModelFlags(active_player_model) & MODEL_ANIM_DONE)) {
        Wait(1);
    }
    Wait(20);
    RecordPlayerTurn();
    Wait(2);
    SetActorSubtype(active_player_model, 1);
    if (active_player_model2) {
        SetActorSubtype(active_player_model2, 1);
    }
    if (active_player_model3) {
        SetActorSubtype(active_player_model3, 1);
    }
    return;
}

event_0(arg0, arg1) {
    var local_3;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    if (active_player_stroke_index < 9) {
        local_3 = FinishBonus();
        AddToScore(local_3);
    } else {
        local_3 = 0;
    }
    BeginBlockingEvent();
    sub_02C8F(arg0);
    end;
}

event_1(arg0, arg1) {
    var active_frog_kind;
    var active_player = GetActivePlayer();
    switch (arg0) {
    case 0:
        break;
    case 1:
        score_swim_second(0, 0);
        active_frog_kind = ActiveFrogKind();
        if (active_frog_kind == FROG_KIND_WADSWORTH || active_frog_kind == FROG_KIND_FLIPPY || active_frog_kind == FROG_KIND_PIG_STY) {
            SetFrogEnergy(FROG_ENERGY_GOOD);
        } else if (active_frog_kind == FROG_KIND_SEBASTIAN || active_frog_kind == FROG_KIND_ATOM || active_frog_kind == FROG_KIND_FLY_GUY || active_frog_kind == FROG_KIND_SCRAPPY) {
            SetFrogEnergy(FROG_ENERGY_NORMAL);
        } else {
            SetFrogEnergy(FROG_ENERGY_TIRED);
        }
        break;
    case 2:
        score_wall_splat(0, 0);
        if (GetLastUsedItem(active_player) != ITEM_FROG_GUARD || active_frog_kind != FROG_KIND_FLY_GUY || active_frog_kind != FROG_KIND_SCRAPPY) {
            SetFrogEnergy(FROG_ENERGY_TIRED);
        }
        break;
    case 3:
        score_conveyor_second(0, 0);
        break;
    case 9:
        score_shot_lost(0, 0);
        break;
    }
    end;
}

event_2(arg0, arg1) {
    var active_frog;
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(4);
        active_frog = ActiveFrog();
        SetCameraFollowTarget(active_frog, 0);
        SetViewEyeAroundActor(active_frog, 0, 4.0f, 7.0f);
        RefreshCameraLookAt();
        break;
    case 2:
        break;
    case 3:
        score_combo_22(arg0, 0);
        SetCameraMode(1);
        break;
    case 4:
        ActivateView(0);
        RefreshCameraLookAt();
        break;
    }
    end;
}

event_3(arg0, arg1) {
    var active_frog_kind;
    var active_player = GetActivePlayer();
    switch (arg1) {
    case 1:
        break;
    case 2:
        StartElectricBall(GetActor(64), ActiveFrog(), 1.0f);
        active_frog_kind = ActiveFrogKind();
        if (active_frog_kind == FROG_KIND_WADSWORTH) {
            SetFrogEnergy(FROG_ENERGY_MAX);
        } else if (active_frog_kind == FROG_KIND_ATOM || active_frog_kind == FROG_KIND_FLY_GUY || active_frog_kind == FROG_KIND_SCRAPPY) {
            SetFrogEnergy(FROG_ENERGY_HIGH);
        } else if (GetLastUsedItem(active_player) != ITEM_FROG_GUARD) {
            SetFrogEnergy(FROG_ENERGY_VERY_TIRED);
        }
        Wait(90);
        break;
    case 3:
        break;
    case 4:
        score_combo_5(arg0, 0);
        break;
    case 5:
        score_combo_5(arg0, 1);
        break;
    case 6:
        break;
    }
    end;
}

event_4(arg0, arg1) {
    AddToScore(arg1);
    end;
}

event_5(arg0, arg1) {
    SetCornerShotSpread(8.0f);
    SetCornerShotField4(0);
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(11);
        SetCornerShotBase(arg0);
        SetCornerShotCorner(-1);
        SetCameraFollowTarget(arg0, 0);
        RefreshCameraLookAt();
        break;
    case 2:
        ActivateView(0);
        RefreshCameraLookAt();
        break;
    case 3:
        break;
    case 5:
        score_combo_38(arg0, 0);
        Wait(15);
        ResetBonusBubble(GetActor(363));
        ResetBonusBubble(GetActor(364));
        ResetBonusBubble(GetActor(365));
        ResetBonusBubble(GetActor(366));
        ResetBonusBubble(GetActor(367));
        ResetBonusBubble(GetActor(368));
        ResetBonusBubble(GetActor(369));
        ResetBonusBubble(GetActor(370));
        ResetBonusBubble(GetActor(560));
        ResetBonusBubble(GetActor(561));
        ResetBonusBubble(GetActor(562));
        ResetBonusBubble(GetActor(563));
        ResetBonusBubble(GetActor(564));
        ResetBonusBubble(GetActor(565));
        ResetBonusBubble(GetActor(566));
        ResetBonusBubble(GetActor(567));
        ResetBonusBubble(GetActor(568));
        ResetBonusBubble(GetActor(569));
        ResetBonusBubble(GetActor(570));
        ResetBonusBubble(GetActor(571));
        ResetBonusBubble(GetActor(572));
        Wait(30);
        break;
    case 6:
        score_combo_38(arg0, 1);
        Wait(15);
        SetActorFlags(GetActor(363), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(364), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(365), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(366), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(367), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(368), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(369), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(370), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(560), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(561), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(562), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(563), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(564), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(565), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(566), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(567), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(568), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(569), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(570), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(571), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(572), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        Wait(30);
        break;
    }
    end;
}

event_6(arg0, arg1) {
    var fly_kind = GetFlyKind(arg0);
    SetCornerShotSpread(2.0f);
    SetCornerShotField4(-1.0f);
    switch (arg1) {
    case 1:
        StartSceneView(arg0, 1, 1);
        ease_to_duel_view_no_lift(ActiveFrog(), arg0, 2.0f, 75.0f, 0.6f, 0.7f);
        SetCameraMode(18);
        break;
    case 2:
        if (fly_kind == FLY_KIND_NORMAL) {
            SetFrogEnergy(FROG_ENERGY_GOOD);
            score_fly_eaten(arg0, 0);
        } else if (fly_kind == FLY_KIND_GOLD) {
            SetFrogEnergy(FROG_ENERGY_HIGH);
            score_fly_eaten(arg0, 1);
            hide_child_effects(arg0);
        } else if (fly_kind == FLY_KIND_POISON) {
            SetFrogEnergy(FROG_ENERGY_DIZZY);
            hide_child_effects(arg0);
            score_fly_eaten(arg0, 2);
        }
        Wait(10);
        HandOverSceneView(arg0, 0, 1);
        RefreshCameraLookAt();
        break;
    }
    end;
}

event_7(arg0, arg1) {
    var timing_press_error, local_8, local_9, local_10, local_11, local_12;
    var active_player = GetActivePlayer();
    var active_frog = ActiveFrog();
    var actor_slot = GetActorSlot(arg0);
    switch (arg1) {
    case 1:
        if (actor_slot == 410) {
            local_8 = 576;
            local_10 = 320.0f;
            local_11 = 330.0f;
            local_12 = 5.5f;
        } else if (actor_slot == 411) {
            local_8 = 577;
            local_10 = 310.0f;
            local_11 = 330.0f;
            local_12 = 7.0f;
        } else if (actor_slot == 412) {
            local_8 = 578;
            local_10 = 90.0f;
            local_11 = 323.0f;
            local_12 = 6.0f;
        } else if (actor_slot == 413) {
            local_8 = 579;
            local_10 = 45.0f;
            local_11 = 330.0f;
            local_12 = 6.0f;
        } else if (actor_slot == 414) {
            local_8 = 580;
            local_10 = 150.0f;
            local_11 = 330.0f;
            local_12 = 6.0f;
        }
        SetActorFlags(GetActor(local_8), ACTOR_FLAG_DISABLED);
        StartSceneView(arg0, 1, 0);
        SetCameraFollowTarget(arg0, 0);
        PlaceFollowViewEye(local_10, local_11, local_12);
        SetCameraMode(4);
        RefreshCameraLookAt();
        break;
    case 2:
        StartTimingCountdown(0);
        break;
    case 3:
        SetTimingCountdownStep(0, 3);
        break;
    case 4:
        SetTimingCountdownStep(0, 2);
        break;
    case 5:
        SetTimingCountdownStep(0, 1);
        Wait(27);
        sub_008A5(arg0, 10);
        break;
    case 6:
        SetTimingCountdownStep(0, 0);
        break;
    case 7:
        Wait(16);
        StopTimingCountdown(0);
        timing_press_error = GetTimingPressError(0);
        if (GetLastUsedItem(active_player) == ITEM_POWER_STAR || GetLastUsedItem(active_player) == ITEM_FROG_GUARD) {
            score_combo_24_1(arg0, 5);
        } else if (timing_press_error == 0) {
            score_combo_24_1(arg0, 5);
        } else if (timing_press_error < 2) {
            score_combo_24_1(arg0, 4);
        } else if (timing_press_error < 10) {
            score_combo_24_1(arg0, 3);
        } else if (timing_press_error < 20) {
            score_combo_24_1(arg0, 2);
            if (GetLastUsedItem(active_player) != ITEM_FROG_GUARD) {
                SetFrogEnergy(FROG_ENERGY_VERY_TIRED);
            }
        } else if (timing_press_error < 30) {
            score_combo_24_1(arg0, 1);
            if (GetLastUsedItem(active_player) != ITEM_FROG_GUARD) {
                SetFrogEnergy(FROG_ENERGY_VERY_TIRED);
            }
        } else {
            score_combo_24_1(arg0, 0);
            if (GetLastUsedItem(active_player) != ITEM_FROG_GUARD) {
                SetFrogEnergy(FROG_ENERGY_EXHAUSTED);
            }
        }
        if (actor_slot == 410) {
            local_9 = 555;
            mark_bomb_seen(16);
        } else if (actor_slot == 411) {
            local_9 = 556;
            mark_bomb_seen(17);
        } else if (actor_slot == 412) {
            local_9 = 557;
            mark_bomb_seen(18);
        } else if (actor_slot == 413) {
            local_9 = 558;
            mark_bomb_seen(19);
        } else if (actor_slot == 414) {
            local_9 = 559;
            mark_bomb_seen(20);
        }
        ClearActorFlags(GetActor(local_9), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        HandOverSceneView(arg0, 0, 1);
        RefreshCameraLookAt();
        break;
    }
    end;
}

event_8(arg0, arg1) {
    TryPickUpItem(GetActor(248), ActiveFrog());
    end;
}

event_9(arg0, arg1) {
    TryPickUpItem(GetActor(249), ActiveFrog());
    end;
}

event_10(arg0, arg1) {
    TryPickUpItem(GetActor(250), ActiveFrog());
    end;
}

event_11(arg0, arg1) {
    TryPickUpItem(GetActor(251), ActiveFrog());
    end;
}

event_12(arg0, arg1) {
    TryPickUpItem(GetActor(252), ActiveFrog());
    end;
}

event_13(arg0, arg1) {
    TryPickUpItem(GetActor(253), ActiveFrog());
    end;
}

event_14(arg0, arg1) {
    TryPickUpItem(GetActor(254), ActiveFrog());
    end;
}

event_15(arg0, arg1) {
    TryPickUpItem(GetActor(372), ActiveFrog());
    end;
}

event_16(arg0, arg1) {
    TryPickUpItem(GetActor(397), ActiveFrog());
    end;
}

event_17(arg0, arg1) {
    TryPickUpItem(GetActor(398), ActiveFrog());
    end;
}

event_18(arg0, arg1) {
    TryPickUpItem(GetActor(399), ActiveFrog());
    end;
}

event_19(arg0, arg1) {
    TryPickUpItem(GetActor(400), ActiveFrog());
    end;
}

event_20(arg0, arg1) {
    TryPickUpItem(GetActor(401), ActiveFrog());
    end;
}

event_21(arg0, arg1) {
    TryPickUpItem(GetActor(402), ActiveFrog());
    end;
}

event_22(arg0, arg1) {
    TryPickUpItem(GetActor(403), ActiveFrog());
    end;
}

event_23(arg0, arg1) {
    TryPickUpItem(GetActor(404), ActiveFrog());
    end;
}

event_24(arg0, arg1) {
    TryPickUpItem(GetActor(405), ActiveFrog());
    end;
}

event_25(arg0, arg1) {
    TryPickUpItem(GetActor(406), ActiveFrog());
    end;
}

event_26(arg0, arg1) {
    TryPickUpItem(GetActor(407), ActiveFrog());
    end;
}

event_27(arg0, arg1) {
    TryPickUpItem(GetActor(408), ActiveFrog());
    end;
}

event_28(arg0, arg1) {
    TryPickUpItem(GetActor(409), ActiveFrog());
    end;
}

/* unreachable:
  06C3D  0x0019  OpPushImmediate16 62
  06C3F  0x0019  OpPushImmediate16 63
  06C41  0x0019  OpPushImmediate16 64
  06C43  0x0019  OpPushImmediate16 65
  06C45  0x0019  OpPushImmediate16 66
  06C47  0x0019  OpPushImmediate16 67
*/

event_29(arg0, arg1) {
    if (CheckMusicEnabled()) {
        PlayStreamTrack(11, 1);
    }
    SetIntroCurveTable(INTRO_CURVES_68);
    sub_03046();
    SetSkyDomePosition(40.0f, 0, 38.0f);
    sub_0AA2A();
    LinkChildShapesToChain(GetActor(606), GetActor(607));
    sub_07E24();
    InitBonusBubble(GetActor(415), 50);
    InitBonusBubble(GetActor(416), 50);
    InitBonusBubble(GetActor(417), 50);
    InitBonusBubble(GetActor(418), 50);
    InitBonusBubble(GetActor(419), 50);
    InitBonusBubble(GetActor(420), 50);
    InitBonusBubble(GetActor(421), 10);
    InitBonusBubble(GetActor(422), 50);
    InitBonusBubble(GetActor(423), 50);
    InitBonusBubble(GetActor(424), 50);
    InitBonusBubble(GetActor(425), 50);
    InitBonusBubble(GetActor(426), 50);
    InitBonusBubble(GetActor(427), 50);
    InitBonusBubble(GetActor(428), 50);
    InitBonusBubble(GetActor(429), 50);
    InitBonusBubble(GetActor(434), 10);
    InitBonusBubble(GetActor(435), 10);
    InitBonusBubble(GetActor(436), 10);
    InitBonusBubble(GetActor(437), 10);
    InitBonusBubble(GetActor(438), 10);
    InitBonusBubble(GetActor(439), 10);
    InitBonusBubble(GetActor(440), 10);
    InitBonusBubble(GetActor(441), 10);
    InitBonusBubble(GetActor(442), 10);
    InitBonusBubble(GetActor(443), 10);
    InitBonusBubble(GetActor(444), 10);
    InitBonusBubble(GetActor(445), 10);
    InitBonusBubble(GetActor(446), 10);
    InitBonusBubble(GetActor(447), 10);
    InitBonusBubble(GetActor(448), 10);
    InitBonusBubble(GetActor(449), 10);
    InitBonusBubble(GetActor(450), 10);
    InitBonusBubble(GetActor(451), 10);
    InitBonusBubble(GetActor(452), 50);
    InitBonusBubble(GetActor(453), 50);
    InitBonusBubble(GetActor(454), 50);
    InitBonusBubble(GetActor(455), 50);
    InitBonusBubble(GetActor(456), 50);
    InitBonusBubble(GetActor(457), 50);
    InitBonusBubble(GetActor(458), 50);
    InitBonusBubble(GetActor(459), 50);
    InitBonusBubble(GetActor(460), 50);
    InitBonusBubble(GetActor(461), 50);
    InitBonusBubble(GetActor(462), 10);
    InitBonusBubble(GetActor(463), 10);
    InitBonusBubble(GetActor(464), 10);
    InitBonusBubble(GetActor(465), 10);
    InitBonusBubble(GetActor(466), 10);
    InitBonusBubble(GetActor(467), 10);
    InitBonusBubble(GetActor(468), 10);
    InitBonusBubble(GetActor(469), 10);
    InitBonusBubble(GetActor(470), 10);
    InitBonusBubble(GetActor(471), 10);
    InitBonusBubble(GetActor(472), 10);
    InitBonusBubble(GetActor(473), 10);
    InitBonusBubble(GetActor(480), 50);
    InitBonusBubble(GetActor(481), 50);
    InitBonusBubble(GetActor(482), 50);
    InitBonusBubble(GetActor(483), 50);
    InitBonusBubble(GetActor(484), 50);
    InitBonusBubble(GetActor(485), 50);
    InitBonusBubble(GetActor(486), 50);
    InitBonusBubble(GetActor(487), 50);
    InitBonusBubble(GetActor(488), 50);
    InitBonusBubble(GetActor(489), 50);
    InitBonusBubble(GetActor(490), 50);
    InitBonusBubble(GetActor(491), 50);
    InitBonusBubble(GetActor(492), 50);
    InitBonusBubble(GetActor(494), 50);
    InitBonusBubble(GetActor(495), 50);
    InitBonusBubble(GetActor(496), 50);
    InitBonusBubble(GetActor(497), 50);
    InitBonusBubble(GetActor(498), 50);
    InitBonusBubble(GetActor(499), 50);
    InitBonusBubble(GetActor(500), 50);
    InitBonusBubble(GetActor(501), 50);
    InitBonusBubble(GetActor(502), 50);
    InitBonusBubble(GetActor(503), 50);
    InitBonusBubble(GetActor(504), 50);
    InitBonusBubble(GetActor(505), 50);
    InitBonusBubble(GetActor(506), 50);
    InitBonusBubble(GetActor(507), 50);
    InitBonusBubble(GetActor(508), 50);
    InitBonusBubble(GetActor(509), 50);
    InitBonusBubble(GetActor(510), 50);
    InitBonusBubble(GetActor(511), 50);
    InitBonusBubble(GetActor(512), 50);
    InitBonusBubble(GetActor(513), 50);
    InitBonusBubble(GetActor(514), 50);
    InitBonusBubble(GetActor(515), 50);
    InitBonusBubble(GetActor(516), 50);
    InitBonusBubble(GetActor(517), 50);
    InitBonusBubble(GetActor(518), 50);
    InitBonusBubble(GetActor(519), 50);
    InitBonusBubble(GetActor(520), 50);
    InitBonusBubble(GetActor(521), 50);
    InitBonusBubble(GetActor(522), 50);
    InitBonusBubble(GetActor(523), 50);
    InitBonusBubble(GetActor(524), 50);
    InitBonusBubble(GetActor(525), 50);
    InitBonusBubble(GetActor(526), 50);
    InitBonusBubble(GetActor(527), 50);
    InitBonusBubble(GetActor(528), 50);
    InitBonusBubble(GetActor(529), 50);
    InitBonusBubble(GetActor(530), 50);
    InitBonusBubble(GetActor(531), 50);
    InitBonusBubble(GetActor(532), 50);
    InitBonusBubble(GetActor(533), 50);
    InitBonusBubble(GetActor(534), 50);
    InitBonusBubble(GetActor(535), 50);
    InitBonusBubble(GetActor(536), 50);
    InitBonusBubble(GetActor(537), 50);
    InitBonusBubble(GetActor(538), 50);
    InitBonusBubble(GetActor(539), 50);
    InitBonusBubble(GetActor(540), 50);
    InitBonusBubble(GetActor(541), 50);
    InitBonusBubble(GetActor(542), 50);
    InitBonusBubble(GetActor(543), 50);
    InitBonusBubble(GetActor(544), 50);
    InitBonusBubble(GetActor(545), 50);
    InitBonusBubble(GetActor(546), 50);
    InitBonusBubble(GetActor(547), 50);
    InitBonusBubble(GetActor(548), 50);
    InitBonusBubble(GetActor(549), 100);
    InitBonusBubble(GetActor(550), 100);
    InitBonusBubble(GetActor(551), 100);
    InitBonusBubble(GetActor(552), 100);
    InitBonusBubble(GetActor(553), 100);
    InitBonusBubble(GetActor(554), 100);
    InitBonusBubble(GetActor(555), 100);
    InitBonusBubble(GetActor(556), 100);
    InitBonusBubble(GetActor(557), 100);
    InitBonusBubble(GetActor(558), 100);
    InitBonusBubble(GetActor(559), 100);
    SetActorFlags(GetActor(555), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(556), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(557), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(558), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(559), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    InitBonusBubble(GetActor(363), 100);
    InitBonusBubble(GetActor(364), 100);
    InitBonusBubble(GetActor(365), 100);
    InitBonusBubble(GetActor(366), 100);
    InitBonusBubble(GetActor(367), 100);
    InitBonusBubble(GetActor(368), 100);
    InitBonusBubble(GetActor(369), 100);
    InitBonusBubble(GetActor(370), 100);
    InitBonusBubble(GetActor(560), 100);
    InitBonusBubble(GetActor(561), 100);
    InitBonusBubble(GetActor(562), 100);
    InitBonusBubble(GetActor(563), 100);
    InitBonusBubble(GetActor(564), 100);
    InitBonusBubble(GetActor(565), 100);
    InitBonusBubble(GetActor(566), 100);
    InitBonusBubble(GetActor(567), 100);
    InitBonusBubble(GetActor(568), 100);
    InitBonusBubble(GetActor(569), 100);
    InitBonusBubble(GetActor(570), 100);
    InitBonusBubble(GetActor(571), 100);
    InitBonusBubble(GetActor(572), 100);
    SetBonusBubbleOneShot(GetActor(363));
    SetBonusBubbleOneShot(GetActor(364));
    SetBonusBubbleOneShot(GetActor(365));
    SetBonusBubbleOneShot(GetActor(366));
    SetBonusBubbleOneShot(GetActor(367));
    SetBonusBubbleOneShot(GetActor(368));
    SetBonusBubbleOneShot(GetActor(369));
    SetBonusBubbleOneShot(GetActor(370));
    SetBonusBubbleOneShot(GetActor(560));
    SetBonusBubbleOneShot(GetActor(561));
    SetBonusBubbleOneShot(GetActor(562));
    SetBonusBubbleOneShot(GetActor(563));
    SetBonusBubbleOneShot(GetActor(564));
    SetBonusBubbleOneShot(GetActor(565));
    SetBonusBubbleOneShot(GetActor(566));
    SetBonusBubbleOneShot(GetActor(567));
    SetBonusBubbleOneShot(GetActor(568));
    SetBonusBubbleOneShot(GetActor(569));
    SetBonusBubbleOneShot(GetActor(570));
    SetBonusBubbleOneShot(GetActor(571));
    SetBonusBubbleOneShot(GetActor(572));
    SetActorFlags(GetActor(363), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(364), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(365), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(366), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(367), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(368), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(369), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(370), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(560), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(561), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(562), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(563), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(564), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(565), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(566), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(567), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(568), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(569), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(570), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(571), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(572), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    ResetSwitchList(GetActor(255), GetActor(256), GetActor(241), GetActor(248));
    InitSwitch(GetActor(241), GetActor(248));
    InitSwitch(GetActor(242), GetActor(249));
    InitSwitch(GetActor(243), GetActor(250));
    InitSwitch(GetActor(244), GetActor(251));
    InitSwitch(GetActor(245), GetActor(252));
    InitSwitch(GetActor(246), GetActor(253));
    InitSwitch(GetActor(247), GetActor(254));
    InitSwitch(GetActor(371), GetActor(372));
    InitSwitch(GetActor(384), GetActor(397));
    InitSwitch(GetActor(385), GetActor(398));
    InitSwitch(GetActor(386), GetActor(399));
    InitSwitch(GetActor(387), GetActor(400));
    InitSwitch(GetActor(388), GetActor(401));
    InitSwitch(GetActor(389), GetActor(402));
    InitSwitch(GetActor(390), GetActor(403));
    InitSwitch(GetActor(391), GetActor(404));
    InitSwitch(GetActor(392), GetActor(405));
    InitSwitch(GetActor(393), GetActor(406));
    InitSwitch(GetActor(394), GetActor(407));
    InitSwitch(GetActor(395), GetActor(408));
    InitSwitch(GetActor(396), GetActor(409));
    init_spin_switch_config(50, 59, 51, 57, 58);
    InitSpinSwitch2(0, 50, 51, 5.0f);
    InitTargetWeb(60, 3.0f + 0.05f, 5.0f);
    InitTargetWeb(61, 1.5f + 0.05f, 5.0f);
    InitTargetWeb(62, 3.0f + 0.05f, 6.2f);
    InitTargetWeb(63, 3.0f + 0.05f, 5.0f);
    InitTargetWeb(257, 3.0f + 0.05f, 5.0f);
    InitTargetWeb(258, 3.0f + 0.05f, 5.0f);
    InitTargetWeb(259, 3.0f + 0.05f, 5.0f);
    InitTargetWeb(260, 3.0f + 0.05f, 5.0f);
    InitTargetWeb(261, 3.0f + 0.05f, 5.0f);
    InitTargetWeb(373, 3.0f + 0.05f, 5.0f);
    InitElectricBall(GetActor(64), GetActor(65));
    init_random_fly(374);
    init_random_fly(375);
    init_random_fly(376);
    init_random_fly(377);
    init_random_fly(378);
    init_random_fly(379);
    init_random_fly(380);
    init_random_fly(381);
    init_random_fly(382);
    init_random_fly(383);
    init_random_fly(581);
    init_random_fly(582);
    InitBomb(GetActor(410), 3.0f);
    InitBomb(GetActor(411), 3.0f);
    InitBomb(GetActor(412), 3.0f);
    InitBomb(GetActor(413), 3.0f);
    InitBomb(GetActor(414), 3.0f);
    InitBonusBubble(GetActor(573), 100);
    InitBonusBubble(GetActor(574), 100);
    InitBonusBubble(GetActor(575), 100);
    SetActorFlags(GetActor(573), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(574), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(575), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    var aim_zone = AimZone();
    var start_zone = StartZone();
    if (aim_zone == 1 && start_zone == 2 || aim_zone == 2 && start_zone == 1) {
        ClearActorFlags(GetActor(575), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    } else if (aim_zone == 1 && start_zone == 3 || aim_zone == 3 && start_zone == 1) {
        ClearActorFlags(GetActor(574), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    } else if (aim_zone == 2 && start_zone == 3 || aim_zone == 3 && start_zone == 2) {
        ClearActorFlags(GetActor(573), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    }
    end;
}

sub_07E24() {
    var local_2, animation_node;
    var actor = GetActor(66);
    if (actor) {
        animation_node = AllocAnimationNode(0, 23, -1);
        if (animation_node) {
            SetAnimationTarget(animation_node, actor);
            SetTextureScroll(animation_node, 0, -1.0f);
        }
    }
    animation_node = AllocAnimationNode(0, 24, -1);
    if (animation_node) {
        InitConveyorBeltAnimation(animation_node, 0, -1.0f, 1);
        local_2 = 0;
        while (local_2 < 173) {
            SetActorBorrowedExtraData(animation_node, GetActor(local_2 + 67));
            local_2 += 2;
        }
    }
    return;
}

find_leading_human() {  // 07EAD
    var player_score;
    var player_count = PlayerCount();
    g_bestHumanPlayer = 1 | HI;
    g_bestHumanScore = 0;
    var local_2 = 0;
    while (local_2 < player_count) {
        if (!PlayerIsCpu(local_2)) {
            player_score = PlayerScore(PlayerCharacterKind(local_2));
            if (player_score > g_bestHumanScore) {
                g_bestHumanScore = player_score;
                g_bestHumanPlayer = local_2;
            }
        }
        local_2 += 1;
    }
    return;
}

finish_cpu_aim(arg0) {  // 07F13
    var search_table_word, search_table_word_2, search_table_word_3;
    if (arg0 >= 0) {
        SetCpuAimPoint(arg0);
        search_table_word = ReadSearchTableWord(arg0, 0);
        search_table_word_2 = ReadSearchTableWord(arg0, 1);
        search_table_word_3 = ReadSearchTableWord(arg0, 2);
        AimAt(search_table_word, search_table_word_2, search_table_word_3);
        tune_shot_to_aim();
    } else {
        AimAtAimTarget();
        SetCpuAimPoint(-1);
        lower_angle_while_improving();
    }
    EndCpuAim();
    return;
}

aim_point_actor_usable(arg0) {  // 07F7E
    var local_2, actor;
    if (arg0 > 0 && arg0 < 1000) {
        actor = GetActor(arg0);
        if (GetActorFlags(actor) & (ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED)) {
            return 0;
        }
        if (GetActorType(actor) != ACTOR_TYPE_ANIM_BLEND) {
            local_2 = 0;
        }
    } else {
        local_2 = 1;
    }
    return local_2;
}

target_kind_score(arg0) {  // 07FD1
    var local_2, actor;
    if (arg0 == 0) {
        g_targetKind = 0;
        local_2 = 0;
    } else {
        if (arg0 < 1000) {
            actor = GetActor(arg0);
            if (GetActorFlags(actor) & (ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED)) {
                return 0;
            }
            if (GetActorType(actor) != ACTOR_TYPE_ANIM_BLEND) {
                return 0;
            }
            arg0 = GetActorSubtype(actor);
        }
        g_targetKind = arg0;
        if (arg0 == g_likedKind1) {
            local_2 = 80;
        } else if (arg0 == g_likedKind2) {
            local_2 = 60;
        } else if (arg0 == g_likedKind3) {
            local_2 = 40;
        } else if (arg0 == g_likedKind4) {
            local_2 = 20;
        } else if (arg0 == g_dislikedKind1) {
            local_2 = -20;
        } else if (arg0 == g_dislikedKind2) {
            local_2 = -40;
        } else {
            local_2 = 10;
        }
    }
    return local_2;
}

preferred_distance_score(arg0) {  // 0809B
    var local_2, local_3;
    if (g_preferredDistance == 0) {
        local_2 = 0;
    } else {
        local_3 = fabsf(g_preferredDistance - arg0);
        if (local_3 > 20.0f) {
            local_2 = 0;
        } else {
            local_2 = 40 - (int)local_3 * 2;
        }
    }
    return local_2;
}

pick_best_aim_point(arg0) {  // 080E5
    var aim_distance_xz, local_7, search_table_word, search_table_word_2, search_table_word_3, local_12;
    var local_4 = 1 | HI;
    var local_11 = 0;
    var shot_range = ShotRange();
    var local_3 = StartTableSearch(g_aimPointTable, 4, arg0, shot_range);
    if (local_3) {
        do {
            local_3 -= 1;
            if (!(local_3 == CpuAimPoint())) {
                search_table_word = ReadSearchTableWord(local_3, 0);
                search_table_word_2 = ReadSearchTableWord(local_3, 1);
                search_table_word_3 = ReadSearchTableWord(local_3, 2);
                AimAt(search_table_word, search_table_word_2, search_table_word_3);
                local_7 = ReadSearchTableWord(local_3, 3);
                if (!(!aim_point_actor_usable(local_7))) {
                    aim_distance_xz = AimDistanceXZ();
                    if (shot_range >= aim_distance_xz && can_reach_aim_point()) {
                        local_7 = preferred_distance_score(aim_distance_xz) + target_kind_score(local_7);
                        if (local_7 > local_11) {
                            local_11 = local_7;
                            local_4 = local_3;
                            local_12 = g_targetKind;
                        }
                    }
                }
            }
            local_3 = NextTableSearchHit();
        } while (local_3);
    }
    g_targetKind = local_12;
    var local_2 = local_4;
    return local_2;
}

pick_farthest_aim_point(arg0) {  // 081DD
    var aim_distance_xz, search_table_word, search_table_word_2, search_table_word_3;
    var local_4 = 1 | HI;
    var local_5 = 0;
    var shot_range = ShotRange();
    var local_3 = StartTableSearch(g_aimPointTable, 4, arg0, shot_range);
    if (local_3) {
        do {
            local_3 -= 1;
            if (!(local_3 == CpuAimPoint())) {
                search_table_word = ReadSearchTableWord(local_3, 0);
                search_table_word_2 = ReadSearchTableWord(local_3, 1);
                search_table_word_3 = ReadSearchTableWord(local_3, 2);
                AimAt(search_table_word, search_table_word_2, search_table_word_3);
                aim_distance_xz = AimDistanceXZ();
                if (shot_range >= aim_distance_xz && aim_distance_xz > local_5) {
                    if (can_reach_aim_point()) {
                        local_4 = local_3;
                        local_5 = aim_distance_xz;
                    }
                }
            }
            local_3 = NextTableSearchHit();
        } while (local_3);
    }
    var local_2 = local_4;
    return local_2;
}

pick_nearest_aim_point(arg0) {  // 0829F
    var aim_distance_xz, search_table_word, search_table_word_2, search_table_word_3;
    var local_4 = 1 | HI;
    var shot_range = ShotRange();
    var local_5 = shot_range;
    var local_3 = StartTableSearch(g_aimPointTable, 4, arg0, shot_range);
    if (local_3) {
        do {
            local_3 -= 1;
            if (!(local_3 == CpuAimPoint())) {
                search_table_word = ReadSearchTableWord(local_3, 0);
                search_table_word_2 = ReadSearchTableWord(local_3, 1);
                search_table_word_3 = ReadSearchTableWord(local_3, 2);
                AimAt(search_table_word, search_table_word_2, search_table_word_3);
                aim_distance_xz = AimDistanceXZ();
                if (shot_range >= aim_distance_xz) {
                    if (aim_distance_xz < local_5) {
                        local_4 = local_3;
                        local_5 = aim_distance_xz;
                    }
                }
            }
            local_3 = NextTableSearchHit();
        } while (local_3);
    }
    var local_2 = local_4;
    return local_2;
}

pick_aim_point_nearest_target(arg0) {  // 0835C
    var local_7, search_table_word, search_table_word_2, search_table_word_3;
    var local_4 = 1 | HI;
    var shot_range = ShotRange();
    var local_5 = 99999.9f;
    var local_3 = StartTableSearch(g_aimPointTable, 4, arg0, shot_range);
    if (local_3) {
        do {
            local_3 -= 1;
            if (!(local_3 == CpuAimPoint())) {
                search_table_word = ReadSearchTableWord(local_3, 0);
                search_table_word_2 = ReadSearchTableWord(local_3, 1);
                search_table_word_3 = ReadSearchTableWord(local_3, 2);
                AimAt(search_table_word, search_table_word_2, search_table_word_3);
                local_7 = AimDistanceXZ();
                if (shot_range >= local_7) {
                    local_7 = TargetToAimDistanceXZ();
                    if (local_7 < local_5) {
                        local_4 = local_3;
                        local_5 = local_7;
                    }
                }
            }
            local_3 = NextTableSearchHit();
        } while (local_3);
    }
    var local_2 = local_4;
    return local_2;
}

try_direct_shot() {  // 08428
    var local_2;
    var shot_range = ShotRange();
    var target_distance_xz = TargetDistanceXZ();
    if (shot_range > target_distance_xz) {
        if (target_distance_xz * 0.5f > LandingDistanceXZ()) {
            lower_angle_while_improving();
            g_landingDistance = LandingDistanceXZ();
            if (target_distance_xz * 0.5f < g_landingDistance) {
                if (tune_shot_to_aim()) {
                    return 1;
                }
            }
        } else {
            local_2 = tune_shot_to_aim();
        }
    } else {
        local_2 = 0;
    }
    return local_2;
}

can_reach_aim_point() {  // 084AE
    var shot_angle = ShotAngle();
    var shot_speed = ShotSpeed();
    g_aimDistance = AimDistanceXZ();
    g_aimDistanceFromFrog = AimDistanceFromFrog();
    g_aimHeight = AimHeight();
    var aim_distance_xz = AimDistanceXZ();
    SetShotSpeedForRange(aim_distance_xz);
    SimulateShot();
    g_aimDistance = AimDistanceXZ();
    g_landingDistance = LandingDistanceXZ();
    g_overshoot = g_landingDistance - g_aimDistance;
    var local_3 = 1;
    if (fabsf(g_overshoot) > 0.2f) {
        lower_angle_for_distance();
        local_3 = refine_shot_speed_quick();
    }
    SetShotAngle(shot_angle);
    SetShotSpeed(shot_speed);
    var local_2 = local_3;
    return local_2;
}

tune_shot_to_aim() {  // 0857E
    g_aimDistance = AimDistanceXZ();
    g_aimDistanceFromFrog = AimDistanceFromFrog();
    g_aimHeight = AimHeight();
    var aim_distance_xz = AimDistanceXZ();
    SetShotSpeedForRange(aim_distance_xz);
    SimulateShot();
    g_aimDistance = AimDistanceXZ();
    g_landingDistance = LandingDistanceXZ();
    g_overshoot = g_landingDistance - g_aimDistance;
    if (fabsf(g_overshoot) > 0.25f) {
        lower_angle_for_distance();
        refine_shot_speed();
        lower_angle_to_fit();
        CloseEventMessageWidget();
    }
    CloseEventMessageWidget();
    return;
}

refine_shot_speed() {  // 08615
    var local_8;
    var local_10 = g_landingDistance;
    var shot_speed = ShotSpeed();
    var local_7 = 0.25f;
    var local_11 = 0;
    var local_6 = 0;
    var local_5 = fabsf(g_landingDistance - g_aimDistance);
    var local_9 = g_landingDistance < g_aimDistance;
    var local_3 = 0;
    do {
        local_8 = local_9;
        if (local_8) {
            if (!AddShotSpeed(local_7)) {
                local_7 = local_7 * 0.5f;
                local_11 += 1;
                if (local_11 > 3) {
                    SimulateShot();
                    return 0;
                }
            } else {
                local_11 = 0;
            }
        } else {
            AddShotSpeed(local_7 | HI);
            local_11 = 0;
        }
        turn_aim_toward_landing(g_landingDistance);
        SimulateShot();
        g_landingDistance = LandingDistanceXZ();
        g_overshoot = fabsf(g_landingDistance - g_aimDistance);
        if (g_overshoot < 0.1f) {
            return 1;
        }
        if (fabsf(local_5 - g_overshoot) < 0.01f) {
            if (local_6 > 2) {
                return 1;
            }
            SetShotSpeed(shot_speed);
            g_landingDistance = local_10;
            return 0;
        }
        local_5 = g_overshoot;
        local_9 = g_landingDistance < g_aimDistance;
        if (local_8 != local_9) {
            local_7 = local_7 * 0.5f;
            local_6 += 1;
        }
        if (!local_9) {
            lower_angle_until_short();
        }
        g_landingDistance = LandingDistanceXZ();
        local_3 += 1;
    } while (local_3 < 60);
    if (local_10 < g_landingDistance) {
        SetShotSpeed(shot_speed);
        g_landingDistance = local_10;
    }
    var local_2 = 0;
    return local_2;
}

refine_shot_speed_quick() {  // 0879A
    var local_7;
    var local_10 = g_landingDistance;
    var shot_speed = ShotSpeed();
    var local_6 = 0.25f;
    var local_11 = 0;
    var local_9 = 0;
    var local_8 = g_landingDistance < g_aimDistance;
    var local_3 = 0;
    do {
        local_7 = local_8;
        if (local_7) {
            if (!AddShotSpeed(local_6)) {
                local_6 = local_6 * 0.5f;
                local_11 += 1;
                if (local_11 > 3) {
                    SimulateShot();
                    return 0;
                }
            } else {
                local_11 = 0;
            }
        } else {
            AddShotSpeed(local_6 | HI);
            local_11 = 0;
        }
        turn_aim_toward_landing(g_landingDistance);
        SimulateShot();
        g_landingDistance = LandingDistanceXZ();
        g_overshoot = g_landingDistance - g_aimDistance;
        if (fabsf(g_overshoot) < 0.1f) {
            return 1;
        }
        local_8 = g_landingDistance < g_aimDistance;
        if (local_7 != local_8) {
            local_6 = local_6 * 0.5f;
            local_9 += 1;
            if (local_9 >= 3) {
                return 1;
            }
        }
        local_3 += 1;
    } while (local_3 < 30);
    if (local_10 < g_landingDistance) {
        SetShotSpeed(shot_speed);
        g_landingDistance = local_10;
    }
    var local_2 = 0;
    return local_2;
}

turn_aim_toward_landing(arg0) {  // 088C7
    var landing_to_aim_angle = LandingToAimAngle();
    if (fabsf(landing_to_aim_angle) >= 0.5f) {
        TurnAim(landing_to_aim_angle);
    }
    return;
}

lower_angle_for_distance() {  // 088EF
    var local_2, local_4, local_5, local_6, local_7;
    var local_3 = ShotRange();
    if (local_3 > g_landingDistance) {
        if (local_3 * 0.5f > g_landingDistance) {
            local_7 = 0;
            local_3 = g_landingDistance;
            local_5 = ShotAngle();
            do {
                if (local_7 == 0) {
                    local_4 = local_3;
                    local_6 = local_5;
                }
                local_5 = AddShotAngle(-2.0f);
                SimulateShot();
                local_3 = LandingDistanceXZ();
                if (local_3 >= local_4) {
                    local_7 = 0;
                } else {
                    local_7 += 1;
                }
            } while (local_3 >= local_4 || local_7 > 3);
            SetShotAngle(local_6);
            SimulateShot();
            g_landingDistance = LandingDistanceXZ();
        }
    }
    return local_2;
}

lower_angle_to_fit() {  // 089B0
    var local_4, local_5;
    g_aimDistance = AimDistanceXZ();
    g_landingDistance = LandingDistanceXZ();
    var local_2 = ShotAngle();
    var local_3 = fabsf(g_landingDistance - g_aimDistance);
    do {
        local_5 = local_2;
        local_2 = AddShotAngle(-1.0f);
        SimulateShot();
        g_landingDistance = LandingDistanceXZ();
        local_4 = fabsf(g_landingDistance - g_aimDistance);
    } while (local_3 >= local_4);
    SetShotAngle(local_5);
    return;
}

lower_angle_until_short() {  // 08A40
    var landing_distance_xz, local_5;
    var local_4 = ShotAngle();
    var local_6 = local_4;
    var local_3 = 0;
    for (;;) {
        local_5 = local_4;
        local_4 = AddShotAngle(-1.0f);
        SimulateShot();
        landing_distance_xz = LandingDistanceXZ();
        if (landing_distance_xz >= g_landingDistance) {
            break;
        }
        if (landing_distance_xz < g_aimDistance) {
            break;
        }
        local_3 += 1;
        if (local_3 < 30) {
            continue;
        }
        local_5 = local_6;
        break;
    }
    SetShotAngle(local_5);
    return;
}

lower_angle_while_improving() {  // 08AB6
    var local_3, local_5;
    g_aimDistance = AimDistanceXZ();
    g_landingDistance = LandingDistanceXZ();
    var local_2 = g_landingDistance;
    var local_4 = ShotAngle();
    do {
        local_3 = local_2;
        local_5 = local_4;
        local_4 = AddShotAngle(-1.0f);
        turn_aim_toward_landing(local_2);
        SimulateShot();
        local_2 = LandingDistanceXZ();
    } while (local_2 > local_3 && local_2 < g_aimDistance);
    SetShotAngle(local_5);
    return;
}

cpu_ai_30(arg0, arg1) {
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 0;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1011;
    g_preferredDistance = 0;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(10.0f);
        }
        break;
    case 1:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(10.0f);
        }
        break;
    case 2:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(10.0f);
        }
        break;
    case 3:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(10.0f);
        }
        break;
    case 4:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(10.0f);
        }
        break;
    case 5:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(10.0f);
        }
        break;
    case 6:
        if (!try_direct_shot()) {
            local_2 = pick_aim_point_nearest_target(10.0f);
        }
        break;
    case 7:
        if (!try_direct_shot()) {
            local_2 = pick_aim_point_nearest_target(10.0f);
        }
        break;
    }
    finish_cpu_aim(1 | HI);
    end;
}

event_31(arg0, arg1) {
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 0;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1011;
    g_preferredDistance = 18.0f;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(10.0f);
        }
        break;
    case 1:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(10.0f);
        }
        break;
    case 2:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(10.0f);
        }
        break;
    case 3:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(10.0f);
        }
        break;
    case 4:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(10.0f);
        }
        break;
    case 5:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(10.0f);
        }
        break;
    case 6:
        if (!try_direct_shot()) {
            local_2 = pick_aim_point_nearest_target(10.0f);
        }
        break;
    case 7:
        if (!try_direct_shot()) {
            local_2 = pick_aim_point_nearest_target(10.0f);
        }
        break;
    }
    finish_cpu_aim(1 | HI);
    end;
}

cpu_ai_32(arg0, arg1) {
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1019;
    g_likedKind2 = 1031;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1029;
    g_dislikedKind2 = 1028;
    g_preferredDistance = 0;
    find_leading_human();
    g_targetKind = 0;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        g_preferredDistance = 0;
        local_2 = pick_best_aim_point(45.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = pick_best_aim_point(20.0f);
        break;
    case 3:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(20.0f);
        }
        break;
    case 4:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(15.0f);
        }
        break;
    case 5:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(15.0f);
        }
        break;
    case 6:
        if (!try_direct_shot()) {
            local_2 = pick_aim_point_nearest_target(15.0f);
        }
        break;
    case 7:
        if (!try_direct_shot()) {
            local_2 = pick_aim_point_nearest_target(15.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    finish_cpu_aim(local_2);
    end;
}

event_33(arg0, arg1) {
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.96f + RandomFloat() * 0.03f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 0;
    g_likedKind2 = 0;
    g_likedKind3 = 1031;
    g_likedKind4 = 0;
    g_dislikedKind1 = 0;
    g_dislikedKind2 = 0;
    g_preferredDistance = 14.0f;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        g_preferredDistance = 0;
        local_2 = pick_farthest_aim_point(90.0f);
        break;
    case 1:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(90.0f);
        }
        break;
    case 2:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(180.0f);
        }
        break;
    case 3:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(90.0f);
        }
        break;
    case 4:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(90.0f);
        }
        break;
    case 5:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(180.0f);
        }
        break;
    case 6:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(90.0f);
        }
        break;
    case 7:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(180.0f);
        }
        break;
    }
    finish_cpu_aim(local_2);
    end;
}

cpu_ai_34(arg0, arg1) {
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 0;
    g_likedKind3 = 1031;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1019;
    g_dislikedKind2 = 1028;
    g_preferredDistance = 0;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        local_2 = pick_best_aim_point(45.0f);
        break;
    case 1:
        local_2 = pick_best_aim_point(60.0f);
        break;
    case 2:
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 3:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    case 4:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    case 5:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    case 6:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    case 7:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    }
    finish_cpu_aim(local_2);
    end;
}

cpu_ai_35(arg0, arg1) {
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 0;
    g_likedKind3 = 1031;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1019;
    g_dislikedKind2 = 1028;
    g_preferredDistance = 0;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        g_likedKind1 = 1000;
        g_preferredDistance = 20.0f;
        local_2 = pick_best_aim_point(270.0f);
        break;
    case 1:
        g_preferredDistance = 20.0f;
        local_2 = pick_best_aim_point(270.0f);
        SetCpuPowerTarget(0.8f + RandomFloat() * 0.01f);
        break;
    case 2:
        local_2 = pick_best_aim_point(20.0f);
        SetCpuPowerTarget(0.5f + RandomFloat() * 0.01f);
        break;
    case 3:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    case 4:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    case 5:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    case 6:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    case 7:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    }
    finish_cpu_aim(local_2);
    end;
}

cpu_ai_36(arg0, arg1) {
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.96f + RandomFloat() * 0.03f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 0;
    g_likedKind2 = 0;
    g_likedKind3 = 1031;
    g_likedKind4 = 0;
    g_dislikedKind1 = 0;
    g_dislikedKind2 = 0;
    g_preferredDistance = 20.0f;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        g_preferredDistance = (float)(Random() % 10 + 11);
        local_2 = pick_best_aim_point(90.0f);
        break;
    case 1:
        if (!try_direct_shot()) {
            local_2 = pick_farthest_aim_point(90.0f);
        }
        break;
    case 2:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(180.0f);
        }
        break;
    case 3:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(90.0f);
        }
        break;
    case 4:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(90.0f);
        }
        break;
    case 5:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(180.0f);
        }
        break;
    case 6:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(90.0f);
        }
        break;
    case 7:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(180.0f);
        }
        break;
    }
    finish_cpu_aim(local_2);
    end;
}

event_37(arg0, arg1) {
    SetCpuPowerTarget(0.75f + RandomFloat() * 0.24f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 0;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 0;
    g_dislikedKind2 = 0;
    g_preferredDistance = 12.0f;
    find_leading_human();
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    if (active_player_stroke_index >= 2) {
        if (PlayerScore(arg0) + 700 < g_bestHumanScore) {
            SetCpuAiScript(arg0, cpu_ai_30);
            sub_08B38(arg0, arg1);
            end_event();
        }
    }
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        g_preferredDistance = (float)(Random() % 10 + 4);
        local_2 = pick_best_aim_point(90.0f);
        break;
    case 1:
        local_2 = pick_best_aim_point(60.0f);
        break;
    case 2:
        local_2 = pick_best_aim_point(45.0f);
        break;
    case 3:
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 4:
        if (!try_direct_shot()) {
            local_2 = pick_aim_point_nearest_target(20.0f);
        }
        break;
    case 5:
        if (!try_direct_shot()) {
            local_2 = pick_aim_point_nearest_target(10.0f);
        }
        break;
    case 6:
        if (!try_direct_shot()) {
            local_2 = pick_aim_point_nearest_target(10.0f);
        }
        break;
    case 7:
        if (!try_direct_shot()) {
            local_2 = pick_aim_point_nearest_target(180.0f);
        }
        break;
    }
    finish_cpu_aim(local_2);
    end;
}

cpu_ai_38(arg0, arg1) {
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 0;
    g_likedKind3 = 1031;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1028;
    g_dislikedKind2 = 1011;
    g_preferredDistance = 0;
    find_leading_human();
    g_targetKind = 0;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        g_preferredDistance = 4.0f;
        local_2 = pick_best_aim_point(40.0f);
        break;
    case 1:
        SetCpuPowerTarget(0.9f);
        g_preferredDistance = 18.0f;
        local_2 = pick_best_aim_point(100.0f);
        break;
    case 2:
        SetCpuPowerTarget(0.99f);
        g_preferredDistance = 0;
        local_2 = pick_best_aim_point(20.0f);
        break;
    case 3:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(20.0f);
        }
        break;
    case 4:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(10.0f);
        }
        break;
    case 5:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(10.0f);
        }
        break;
    case 6:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(10.0f);
        }
        break;
    case 7:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    finish_cpu_aim(local_2);
    end;
}

cpu_ai_39(arg0, arg1) {
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1015;
    g_likedKind2 = 0;
    g_likedKind3 = 1031;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1029;
    g_dislikedKind2 = 1011;
    g_preferredDistance = 0;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        local_2 = pick_best_aim_point(90.0f);
        break;
    case 1:
        local_2 = pick_best_aim_point(200.0f);
        break;
    case 2:
        SetCpuPowerTarget(0.98f);
        local_2 = pick_best_aim_point(10.0f);
        break;
    case 3:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    case 4:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(20.0f);
        }
        break;
    case 5:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(20.0f);
        }
        break;
    case 6:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(20.0f);
        }
        break;
    case 7:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(20.0f);
        }
        break;
    }
    finish_cpu_aim(local_2);
    end;
}

cpu_ai_40(arg0, arg1) {
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1011;
    g_preferredDistance = 0;
    find_leading_human();
    g_targetKind = 0;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        g_preferredDistance = 0;
        local_2 = pick_best_aim_point(90.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = pick_best_aim_point(90.0f);
        break;
    case 2:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(45.0f);
        }
        break;
    case 3:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(20.0f);
        }
        break;
    case 4:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(15.0f);
        }
        break;
    case 5:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(15.0f);
        }
        break;
    case 6:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(15.0f);
        }
        break;
    case 7:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    finish_cpu_aim(local_2);
    end;
}

cpu_ai_41(arg0, arg1) {
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1004;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1005;
    g_dislikedKind2 = 1011;
    g_preferredDistance = 0;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        local_2 = pick_best_aim_point(90.0f);
        break;
    case 1:
        local_2 = pick_best_aim_point(90.0f);
        break;
    case 2:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    case 3:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    case 4:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    case 5:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    case 6:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(20.0f);
        }
        break;
    case 7:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(20.0f);
        }
        break;
    }
    finish_cpu_aim(local_2);
    end;
}

cpu_ai_42(arg0, arg1) {
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.99f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1005;
    g_dislikedKind2 = 1011;
    g_preferredDistance = 0;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        local_2 = pick_best_aim_point(160.0f);
        break;
    case 1:
        local_2 = pick_best_aim_point(90.0f);
        break;
    case 2:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    case 3:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    case 4:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    case 5:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    case 6:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(20.0f);
        }
        break;
    case 7:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(20.0f);
        }
        break;
    }
    finish_cpu_aim(local_2);
    end;
}

cpu_ai_43(arg0, arg1) {
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.99f + RandomFloat() * 0);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1011;
    g_likedKind2 = 1031;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 1020;
    g_preferredDistance = 0;
    find_leading_human();
    g_targetKind = 0;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        g_preferredDistance = 0;
        local_2 = pick_best_aim_point(90.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = pick_best_aim_point(90.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = pick_best_aim_point(90.0f);
        break;
    case 3:
        g_preferredDistance = 0;
        local_2 = pick_best_aim_point(90.0f);
        break;
    case 4:
        SetCpuPowerTarget(0.96f);
        local_2 = pick_best_aim_point(20.0f);
        break;
    case 5:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    case 6:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    case 7:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    finish_cpu_aim(local_2);
    end;
}

cpu_ai_44(arg0, arg1) {
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1004;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1011;
    g_dislikedKind2 = 1015;
    g_preferredDistance = 0;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        SetCpuPowerTarget(0.98f);
        local_2 = pick_best_aim_point(90.0f);
        break;
    case 1:
        local_2 = pick_best_aim_point(120.0f);
        break;
    case 2:
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 3:
        local_2 = pick_best_aim_point(1.0f);
        break;
    case 4:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    case 5:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    case 6:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    case 7:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    }
    finish_cpu_aim(local_2);
    end;
}

cpu_ai_45(arg0, arg1) {
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1011;
    g_dislikedKind2 = 1015;
    g_preferredDistance = 0;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        SetCpuPowerTarget(0.92f);
        local_2 = pick_best_aim_point(120.0f);
        break;
    case 1:
        g_preferredDistance = 20.0f;
        local_2 = pick_best_aim_point(120.0f);
        break;
    case 2:
        SetCpuPowerTarget(0.97f);
        local_2 = pick_best_aim_point(90.0f);
        break;
    case 3:
        g_preferredDistance = 10.0f;
        local_2 = pick_best_aim_point(200.0f);
        break;
    case 4:
        local_2 = pick_best_aim_point(1.0f);
        break;
    case 5:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    case 6:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    case 7:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    }
    finish_cpu_aim(local_2);
    end;
}

cpu_ai_46(arg0, arg1) {
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1011;
    g_likedKind2 = 0;
    g_likedKind3 = 1031;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 1002;
    g_preferredDistance = 0;
    find_leading_human();
    g_targetKind = 0;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        g_preferredDistance = 0;
        local_2 = pick_best_aim_point(90.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = pick_best_aim_point(90.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = pick_best_aim_point(90.0f);
        break;
    case 3:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    case 4:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(20.0f);
        }
        break;
    case 5:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(20.0f);
        }
        break;
    case 6:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(20.0f);
        }
        break;
    case 7:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(20.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    finish_cpu_aim(local_2);
    end;
}

cpu_ai_47(arg0, arg1) {
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1004;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1011;
    g_dislikedKind2 = 1002;
    g_preferredDistance = 0;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        local_2 = pick_best_aim_point(40.0f);
        break;
    case 1:
        local_2 = pick_best_aim_point(90.0f);
        break;
    case 2:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    case 3:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(45.0f);
        }
        break;
    case 4:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(20.0f);
        }
        break;
    case 5:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(20.0f);
        }
        break;
    case 6:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(20.0f);
        }
        break;
    case 7:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(20.0f);
        }
        break;
    }
    finish_cpu_aim(local_2);
    end;
}

cpu_ai_48(arg0, arg1) {
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.96f + RandomFloat() * 0.03f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 0;
    g_likedKind2 = 0;
    g_likedKind3 = 1031;
    g_likedKind4 = 0;
    g_dislikedKind1 = 0;
    g_dislikedKind2 = 0;
    g_preferredDistance = 20.0f;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        g_preferredDistance = (float)(Random() % 10 + 11);
        local_2 = pick_best_aim_point(90.0f);
        break;
    case 1:
        if (!try_direct_shot()) {
            local_2 = pick_farthest_aim_point(90.0f);
        }
        break;
    case 2:
        local_2 = pick_best_aim_point(60.0f);
        break;
    case 3:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(90.0f);
        }
        break;
    case 4:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(90.0f);
        }
        break;
    case 5:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(180.0f);
        }
        break;
    case 6:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(90.0f);
        }
        break;
    case 7:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(180.0f);
        }
        break;
    }
    finish_cpu_aim(local_2);
    end;
}

cpu_ai_49(arg0, arg1) {
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1000;
    g_likedKind2 = 1031;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1002;
    g_dislikedKind2 = 1004;
    g_preferredDistance = 0;
    find_leading_human();
    g_targetKind = 0;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        g_preferredDistance = 0;
        local_2 = pick_best_aim_point(90.0f);
        break;
    case 1:
        SetCpuPowerTarget(0.98f);
        g_preferredDistance = 0;
        local_2 = pick_best_aim_point(90.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 3:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    case 4:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(45.0f);
        }
        break;
    case 5:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(45.0f);
        }
        break;
    case 6:
        if (!try_direct_shot()) {
            local_2 = pick_aim_point_nearest_target(45.0f);
        }
        break;
    case 7:
        if (!try_direct_shot()) {
            local_2 = pick_aim_point_nearest_target(45.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    finish_cpu_aim(local_2);
    end;
}

event_50(arg0, arg1) {
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 1011;
    g_preferredDistance = 0;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        g_preferredDistance = 20.0f;
        local_2 = pick_best_aim_point(180.0f);
        break;
    case 1:
        g_preferredDistance = 10.0f;
        local_2 = pick_best_aim_point(180.0f);
        break;
    case 2:
        g_preferredDistance = 10.0f;
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 3:
        g_preferredDistance = 10.0f;
        local_2 = pick_best_aim_point(20.0f);
        break;
    case 4:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    case 5:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    case 6:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    case 7:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    }
    finish_cpu_aim(local_2);
    end;
}

cpu_ai_51(arg0, arg1) {
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1015;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 1011;
    g_preferredDistance = 0;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        local_2 = pick_best_aim_point(90.0f);
        break;
    case 1:
        SetCpuPowerTarget(0.9f + RandomFloat() * 0.01f);
        local_2 = pick_best_aim_point(50.0f);
        break;
    case 2:
        local_2 = pick_best_aim_point(50.0f);
        break;
    case 3:
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 4:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    case 5:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    case 6:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    case 7:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    }
    finish_cpu_aim(local_2);
    end;
}

sub_0AA2A() {
    var local_2, player_character_kind, local_5;
    var player_count = PlayerCount();
    var aim_zone = AimZone();
    var start_zone = StartZone();
    if (start_zone == 1 && aim_zone == 2) {
        g_aimPointTable = 69;
        local_2 = 0;
        while (local_2 < player_count) {
            if (PlayerIsCpu(local_2)) {
                player_character_kind = PlayerCharacterKind(local_2);
                switch (player_character_kind) {
                case CHARACTER_SCOOTER:
                    local_5 = cpu_ai_35;
                    break;
                case CHARACTER_PICWICK:
                    local_5 = cpu_ai_32;
                    break;
                case CHARACTER_SLUGGY:
                    local_5 = cpu_ai_34;
                    break;
                case CHARACTER_PAN_PAN_1:
                    local_5 = cpu_ai_34;
                    break;
                case CHARACTER_PAN_PAN_2:
                    local_5 = cpu_ai_32;
                    break;
                case CHARACTER_TIPPI_1:
                    local_5 = cpu_ai_32;
                    break;
                case CHARACTER_TIPPI_2:
                    local_5 = cpu_ai_34;
                    break;
                case CHARACTER_LUNK_1:
                    local_5 = cpu_ai_34;
                    break;
                case CHARACTER_LUNK_2:
                    local_5 = cpu_ai_35;
                    break;
                case CHARACTER_PAPPY:
                    local_5 = cpu_ai_32;
                    break;
                case CHARACTER_PEPE_PAPPY_PAPOO:
                    local_5 = cpu_ai_34;
                    break;
                case CHARACTER_WADDLELOT_1:
                    local_5 = cpu_ai_32;
                    break;
                case CHARACTER_WADDLELOT_2:
                    local_5 = cpu_ai_35;
                    break;
                case CHARACTER_SPARKY_WHOOSH_1:
                    local_5 = cpu_ai_34;
                    break;
                case CHARACTER_SPARKY_WHOOSH_2:
                    local_5 = cpu_ai_34;
                    break;
                case CHARACTER_KOSMO_1:
                    local_5 = cpu_ai_32;
                    break;
                case CHARACTER_KOSMO_2:
                    local_5 = cpu_ai_34;
                    break;
                case CHARACTER_GUMBAH_GOO:
                    local_5 = cpu_ai_35;
                    break;
                case CHARACTER_KING_HIPPITY_HOP:
                    local_5 = cpu_ai_35;
                    break;
                case CHARACTER_CAPTAIN_OINKA:
                    local_5 = cpu_ai_34;
                    break;
                }
                SetCpuAiScript(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (start_zone == 1 && aim_zone == 3) {
        g_aimPointTable = 70;
        local_2 = 0;
        while (local_2 < player_count) {
            if (PlayerIsCpu(local_2)) {
                player_character_kind = PlayerCharacterKind(local_2);
                switch (player_character_kind) {
                case CHARACTER_SCOOTER:
                    local_5 = cpu_ai_38;
                    break;
                case CHARACTER_PICWICK:
                    local_5 = cpu_ai_39;
                    break;
                case CHARACTER_SLUGGY:
                    local_5 = cpu_ai_38;
                    break;
                case CHARACTER_PAN_PAN_1:
                    local_5 = cpu_ai_38;
                    break;
                case CHARACTER_PAN_PAN_2:
                    local_5 = cpu_ai_39;
                    break;
                case CHARACTER_TIPPI_1:
                    local_5 = cpu_ai_39;
                    break;
                case CHARACTER_TIPPI_2:
                    local_5 = cpu_ai_38;
                    break;
                case CHARACTER_LUNK_1:
                    local_5 = cpu_ai_38;
                    break;
                case CHARACTER_LUNK_2:
                    local_5 = cpu_ai_39;
                    break;
                case CHARACTER_PAPPY:
                    local_5 = cpu_ai_39;
                    break;
                case CHARACTER_PEPE_PAPPY_PAPOO:
                    local_5 = cpu_ai_38;
                    break;
                case CHARACTER_WADDLELOT_1:
                    local_5 = cpu_ai_38;
                    break;
                case CHARACTER_WADDLELOT_2:
                    local_5 = cpu_ai_39;
                    break;
                case CHARACTER_SPARKY_WHOOSH_1:
                    local_5 = cpu_ai_39;
                    break;
                case CHARACTER_SPARKY_WHOOSH_2:
                    local_5 = cpu_ai_38;
                    break;
                case CHARACTER_KOSMO_1:
                    local_5 = cpu_ai_38;
                    break;
                case CHARACTER_KOSMO_2:
                    local_5 = cpu_ai_39;
                    break;
                case CHARACTER_GUMBAH_GOO:
                    local_5 = cpu_ai_39;
                    break;
                case CHARACTER_KING_HIPPITY_HOP:
                    local_5 = cpu_ai_38;
                    break;
                case CHARACTER_CAPTAIN_OINKA:
                    local_5 = cpu_ai_39;
                    break;
                }
                SetCpuAiScript(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (start_zone == 2 && aim_zone == 1) {
        g_aimPointTable = 71;
        local_2 = 0;
        while (local_2 < player_count) {
            if (PlayerIsCpu(local_2)) {
                player_character_kind = PlayerCharacterKind(local_2);
                switch (player_character_kind) {
                case CHARACTER_SCOOTER:
                    local_5 = cpu_ai_41;
                    break;
                case CHARACTER_PICWICK:
                    local_5 = cpu_ai_41;
                    break;
                case CHARACTER_SLUGGY:
                    local_5 = cpu_ai_42;
                    break;
                case CHARACTER_PAN_PAN_1:
                    local_5 = cpu_ai_40;
                    break;
                case CHARACTER_PAN_PAN_2:
                    local_5 = cpu_ai_41;
                    break;
                case CHARACTER_TIPPI_1:
                    local_5 = cpu_ai_41;
                    break;
                case CHARACTER_TIPPI_2:
                    local_5 = cpu_ai_40;
                    break;
                case CHARACTER_LUNK_1:
                    local_5 = cpu_ai_40;
                    break;
                case CHARACTER_LUNK_2:
                    local_5 = cpu_ai_42;
                    break;
                case CHARACTER_PAPPY:
                    local_5 = cpu_ai_41;
                    break;
                case CHARACTER_PEPE_PAPPY_PAPOO:
                    local_5 = cpu_ai_40;
                    break;
                case CHARACTER_WADDLELOT_1:
                    local_5 = cpu_ai_40;
                    break;
                case CHARACTER_WADDLELOT_2:
                    local_5 = cpu_ai_42;
                    break;
                case CHARACTER_SPARKY_WHOOSH_1:
                    local_5 = cpu_ai_40;
                    break;
                case CHARACTER_SPARKY_WHOOSH_2:
                    local_5 = cpu_ai_41;
                    break;
                case CHARACTER_KOSMO_1:
                    local_5 = cpu_ai_40;
                    break;
                case CHARACTER_KOSMO_2:
                    local_5 = cpu_ai_42;
                    break;
                case CHARACTER_GUMBAH_GOO:
                    local_5 = cpu_ai_41;
                    break;
                case CHARACTER_KING_HIPPITY_HOP:
                    local_5 = cpu_ai_41;
                    break;
                case CHARACTER_CAPTAIN_OINKA:
                    local_5 = cpu_ai_42;
                    break;
                }
                SetCpuAiScript(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (start_zone == 2 && aim_zone == 3) {
        g_aimPointTable = 72;
        local_2 = 0;
        while (local_2 < player_count) {
            if (PlayerIsCpu(local_2)) {
                player_character_kind = PlayerCharacterKind(local_2);
                switch (player_character_kind) {
                case CHARACTER_SCOOTER:
                    local_5 = cpu_ai_44;
                    break;
                case CHARACTER_PICWICK:
                    local_5 = cpu_ai_44;
                    break;
                case CHARACTER_SLUGGY:
                    local_5 = cpu_ai_45;
                    break;
                case CHARACTER_PAN_PAN_1:
                    local_5 = cpu_ai_43;
                    break;
                case CHARACTER_PAN_PAN_2:
                    local_5 = cpu_ai_44;
                    break;
                case CHARACTER_TIPPI_1:
                    local_5 = cpu_ai_45;
                    break;
                case CHARACTER_TIPPI_2:
                    local_5 = cpu_ai_43;
                    break;
                case CHARACTER_LUNK_1:
                    local_5 = cpu_ai_43;
                    break;
                case CHARACTER_LUNK_2:
                    local_5 = cpu_ai_44;
                    break;
                case CHARACTER_PAPPY:
                    local_5 = cpu_ai_44;
                    break;
                case CHARACTER_PEPE_PAPPY_PAPOO:
                    local_5 = cpu_ai_43;
                    break;
                case CHARACTER_WADDLELOT_1:
                    local_5 = cpu_ai_45;
                    break;
                case CHARACTER_WADDLELOT_2:
                    local_5 = cpu_ai_44;
                    break;
                case CHARACTER_SPARKY_WHOOSH_1:
                    local_5 = cpu_ai_44;
                    break;
                case CHARACTER_SPARKY_WHOOSH_2:
                    local_5 = cpu_ai_43;
                    break;
                case CHARACTER_KOSMO_1:
                    local_5 = cpu_ai_45;
                    break;
                case CHARACTER_KOSMO_2:
                    local_5 = cpu_ai_44;
                    break;
                case CHARACTER_GUMBAH_GOO:
                    local_5 = cpu_ai_44;
                    break;
                case CHARACTER_KING_HIPPITY_HOP:
                    local_5 = cpu_ai_44;
                    break;
                case CHARACTER_CAPTAIN_OINKA:
                    local_5 = cpu_ai_45;
                    break;
                }
                SetCpuAiScript(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (start_zone == 3 && aim_zone == 1) {
        g_aimPointTable = 73;
        local_2 = 0;
        while (local_2 < player_count) {
            if (PlayerIsCpu(local_2)) {
                player_character_kind = PlayerCharacterKind(local_2);
                switch (player_character_kind) {
                case CHARACTER_SCOOTER:
                    local_5 = cpu_ai_46;
                    break;
                case CHARACTER_PICWICK:
                    local_5 = cpu_ai_46;
                    break;
                case CHARACTER_SLUGGY:
                    local_5 = cpu_ai_48;
                    break;
                case CHARACTER_PAN_PAN_1:
                    local_5 = cpu_ai_47;
                    break;
                case CHARACTER_PAN_PAN_2:
                    local_5 = cpu_ai_46;
                    break;
                case CHARACTER_TIPPI_1:
                    local_5 = cpu_ai_46;
                    break;
                case CHARACTER_TIPPI_2:
                    local_5 = cpu_ai_47;
                    break;
                case CHARACTER_LUNK_1:
                    local_5 = cpu_ai_47;
                    break;
                case CHARACTER_LUNK_2:
                    local_5 = cpu_ai_48;
                    break;
                case CHARACTER_PAPPY:
                    local_5 = cpu_ai_46;
                    break;
                case CHARACTER_PEPE_PAPPY_PAPOO:
                    local_5 = cpu_ai_47;
                    break;
                case CHARACTER_WADDLELOT_1:
                    local_5 = cpu_ai_47;
                    break;
                case CHARACTER_WADDLELOT_2:
                    local_5 = cpu_ai_46;
                    break;
                case CHARACTER_SPARKY_WHOOSH_1:
                    local_5 = cpu_ai_47;
                    break;
                case CHARACTER_SPARKY_WHOOSH_2:
                    local_5 = cpu_ai_46;
                    break;
                case CHARACTER_KOSMO_1:
                    local_5 = cpu_ai_36;
                    break;
                case CHARACTER_KOSMO_2:
                    local_5 = cpu_ai_46;
                    break;
                case CHARACTER_GUMBAH_GOO:
                    local_5 = cpu_ai_47;
                    break;
                case CHARACTER_KING_HIPPITY_HOP:
                    local_5 = cpu_ai_46;
                    break;
                case CHARACTER_CAPTAIN_OINKA:
                    local_5 = cpu_ai_48;
                    break;
                }
                SetCpuAiScript(local_2, local_5);
            }
            local_2 += 1;
        }
    } else {
        g_aimPointTable = 74;
        local_2 = 0;
        while (local_2 < player_count) {
            if (PlayerIsCpu(local_2)) {
                player_character_kind = PlayerCharacterKind(local_2);
                switch (player_character_kind) {
                case CHARACTER_SCOOTER:
                    local_5 = cpu_ai_49;
                    break;
                case CHARACTER_PICWICK:
                    local_5 = cpu_ai_49;
                    break;
                case CHARACTER_SLUGGY:
                    local_5 = cpu_ai_51;
                    break;
                case CHARACTER_PAN_PAN_1:
                    local_5 = cpu_ai_51;
                    break;
                case CHARACTER_PAN_PAN_2:
                    local_5 = cpu_ai_49;
                    break;
                case CHARACTER_TIPPI_1:
                    local_5 = cpu_ai_49;
                    break;
                case CHARACTER_TIPPI_2:
                    local_5 = cpu_ai_51;
                    break;
                case CHARACTER_LUNK_1:
                    local_5 = cpu_ai_51;
                    break;
                case CHARACTER_LUNK_2:
                    local_5 = cpu_ai_49;
                    break;
                case CHARACTER_PAPPY:
                    local_5 = cpu_ai_51;
                    break;
                case CHARACTER_PEPE_PAPPY_PAPOO:
                    local_5 = cpu_ai_49;
                    break;
                case CHARACTER_WADDLELOT_1:
                    local_5 = cpu_ai_49;
                    break;
                case CHARACTER_WADDLELOT_2:
                    local_5 = cpu_ai_51;
                    break;
                case CHARACTER_SPARKY_WHOOSH_1:
                    local_5 = cpu_ai_51;
                    break;
                case CHARACTER_SPARKY_WHOOSH_2:
                    local_5 = cpu_ai_49;
                    break;
                case CHARACTER_KOSMO_1:
                    local_5 = cpu_ai_51;
                    break;
                case CHARACTER_KOSMO_2:
                    local_5 = cpu_ai_49;
                    break;
                case CHARACTER_GUMBAH_GOO:
                    local_5 = cpu_ai_51;
                    break;
                case CHARACTER_KING_HIPPITY_HOP:
                    local_5 = cpu_ai_49;
                    break;
                case CHARACTER_CAPTAIN_OINKA:
                    local_5 = cpu_ai_51;
                    break;
                }
                SetCpuAiScript(local_2, local_5);
            }
            local_2 += 1;
        }
    }
    return;
}
