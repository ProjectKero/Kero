// fire1.db: 66 events, 263 subroutines (72 script starts, 137 orphan functions); 51507 code words, 51507 emitted (15 unreachable) (tools/kerovm_decompile.py)
/* script resources the code names (GetKeroResource index: name; users)
 *     1  BLIZZARD_MONSTER_EFFECT_PARTICLES_1; attach_blizzard_monster_effect
 *     2  BLIZZARD_MONSTER_EFFECT_PARTICLES_2; attach_blizzard_monster_effect
 *     3  SMUSHY_BURST_EFFECT_QUAD_PARTICLES; play_smushy_burst_effect
 *     4  PARTICLES_4; orphan_00200
 *     5  CLOUD_EFFECT_PARTICLES; attach_cloud_effect
 *     6  EXPLOSION_6; sub_00339
 *     7  CLOUD_129_EVENTS_QUAD_PARTICLES; cloud_129_events, cloud_155_events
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
 *    23  QUAD_PARTICLES_23; orphan_008A5
 *    24  QUAD_PARTICLES_24; orphan_008A5
 *    25  PARTICLES_25; orphan_008A5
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
 *    49  TRAIL_POOL_49; sub_01DCE
 *    50  RIBBON_POOL_50; sub_01DCE
 *    51  WAVE_POOL_51; sub_01DCE
 *    52  WAVE_POOL_52; sub_01DCE
 *    53  WAVE_POOL_53; sub_01DCE
 *    54  RIBBON_POOL_54; sub_01DCE
 *    55  PARTICLES_55; sub_01DCE
 *    56  PACKED_PARTICLES_56; sub_01DCE
 *    57  NOISE_POOL_57; sub_02185
 *    58  NOISE_POOL_58; sub_02185
 *    59  PACKED_PARTICLES_59; sub_02185
 *    60  TEX_ANIM_60; sub_02185
 *    61  ELECTRICITY_61; event_41
 *    62  CLOUD_129_EVENTS_LIGHTNING; cloud_129_events, cloud_155_events
 *    70  INTRO_CURVES_70; event_41
 *    71  TEX_ANIM_71; event_41
 *    72  TEX_ANIM_72; event_41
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

sub_00339(arg0, arg1, arg2, arg3, arg4) {
    var explosion = InitExplosion(arg1, arg2, EXPLOSION_6, 0, -0.1f, 0);
    LinkAlphaFollower(arg2, arg3);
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

play_mystery_space_effect(arg0, arg1) {  // 00848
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

orphan_008A5(arg0, arg1) {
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

mark_slimy_seen(arg0) {  // 017F2
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(0, 1 << arg0);
        if (GetGimmickSeenBits(0) & 1 << 0 && GetGimmickSeenBits(0) & 1 << 1) {
            UnlockBottleCap(29);
        }
    }
    return;
}

mark_tiny_tee_seen(arg0) {  // 01844
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(1, 1 << arg0);
        if (GetGimmickSeenBits(1) & 1 << 0 && GetGimmickSeenBits(1) & 1 << 1 && GetGimmickSeenBits(1) & 1 << 2) {
            UnlockBottleCap(25);
        }
    }
    return;
}

mark_salamander_seen(arg0) {  // 018A5
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(2, 1 << arg0);
        if (GetGimmickSeenBits(2) & 1 << 0 && GetGimmickSeenBits(2) & 1 << 1 && GetGimmickSeenBits(2) & 1 << 2 && GetGimmickSeenBits(2) & 1 << 3) {
            UnlockBottleCap(23);
        }
    }
    return;
}

mark_black_hole_seen(arg0) {  // 01915
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(3, 1 << arg0);
        if (GetGimmickSeenBits(3) == 15) {
            UnlockBottleCap(27);
        }
    }
    return;
}

mark_frog_launcher_seen(arg0) {  // 01955
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(4, 1 << arg0);
        if (GetGimmickSeenBits(4) == 511) {
            UnlockBottleCap(22);
        }
    }
    return;
}

mark_blizzard_monster_seen(arg0) {  // 01995
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(5, 1 << arg0);
        if (GetGimmickSeenBits(5) == 7) {
            UnlockBottleCap(24);
        }
    }
    return;
}

mark_chomp_seen(arg0) {  // 019D5
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(6, 1 << arg0);
        if (GetGimmickSeenBits(6) == 255) {
            UnlockBottleCap(26);
        }
    }
    return;
}

mark_woolly_seen(arg0) {  // 01A15
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(7, 1 << arg0);
        if (GetGimmickSeenBits(7) == 15) {
            UnlockBottleCap(28);
        }
    }
    return;
}

mark_frozo_seen(arg0) {  // 01A55
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(8, 1 << arg0);
        if (GetGimmickSeenBits(8) == 3) {
            UnlockBottleCap(36);
        }
    }
    return;
}

mark_bomb_seen(arg0) {  // 01A95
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

mark_dino_bird_seen(arg0) {  // 01B54
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(10, 1 << arg0);
        if (GetGimmickSeenBits(10) == 3) {
            UnlockBottleCap(21);
        }
    }
    return;
}

mark_flying_whale_seen(arg0) {  // 01B94
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(11, 1 << arg0);
        if (GetGimmickSeenBits(11) == 15) {
            UnlockBottleCap(37);
        }
    }
    return;
}

mark_smushy_seen(arg0) {  // 01BD4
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

mark_clod_seen(arg0) {  // 01C40
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(13, 1 << arg0);
        if (GetGimmickSeenBits(13) == 3) {
            UnlockBottleCap(39);
        }
    }
    return;
}

mark_bubble_ghost_seen(arg0) {  // 01C80
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(14, 1 << arg0);
        if (GetGimmickSeenBits(14) == 127) {
            UnlockBottleCap(31);
        }
    }
    return;
}

mark_bubble_tower_seen(arg0) {  // 01CC0
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(15, 1 << arg0);
        if (GetGimmickSeenBits(15) == 15) {
            UnlockBottleCap(34);
        }
    }
    return;
}

mark_cloud_seen(arg0) {  // 01D00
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

sub_01DCE(arg0) {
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
            sub_05455();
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

sub_02185() {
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

score_fly_eaten(arg0, arg1) {  // 022E1
    var points = ScoreComboEvent(COMBO_SCORE_FLY_EATEN, arg1);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, arg0);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    AddToScore(points);
    return;
}

score_combo_3(arg0, arg1) {  // 0231D
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(3, arg1);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 0.5f, 0);
    AddToScore(points);
    return;
}

score_combo_5(arg0) {  // 02376
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(5, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 0.5f, 0);
    AddToScore(points);
    return;
}

score_combo_21(arg0, arg1) {  // 023CF
    var points = ScoreComboEvent(21, arg1);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, arg0);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 1.5f, 0);
    AddToScore(points);
    return;
}

score_frog_teleporter(arg0, arg1) {  // 0241A
    var points = ScoreComboEvent(COMBO_SCORE_FROG_TELEPORTER, arg1);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, arg0);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 0.5f, 0);
    AddToScore(points);
    return;
}

score_wiggle_escape_1(arg0, arg1) {  // 02465
    var points = ScoreComboEvent(COMBO_SCORE_WIGGLE_ESCAPE, arg1);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, arg0);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_combo_19_1(arg0) {  // 024B0
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(19, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_combo_18(arg0, arg1) {  // 02509
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(18, arg1);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_combo_39(arg0) {  // 02562
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(39, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_wiggle_escape_2(arg0) {  // 025BB
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(COMBO_SCORE_WIGGLE_ESCAPE, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_combo_27(arg0) {  // 02614
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(27, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 2.5f, 0);
    AddToScore(points);
    return;
}

score_combo_6(arg0) {  // 0266D
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(6, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_combo_19_2(arg0) {  // 026C6
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(19, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_combo_20(arg0) {  // 0271F
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(20, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_combo_26(arg0) {  // 02778
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(26, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_combo_29(arg0) {  // 027D1
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(29, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_wall_splat(arg0, arg1) {  // 0282A
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(COMBO_SCORE_WALL_SPLAT, arg1);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_combo_44(arg0) {  // 02883
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(44, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_swim_second(arg0, arg1) {  // 028DC
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(COMBO_SCORE_SWIM_SECOND, arg1);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 2.0f, 0);
    SetActorPos(number_popup, 0, 0.5f, 0);
    AddToScore(points);
    return;
}

score_dino_bird_ride(arg0) {  // 02935
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(COMBO_SCORE_DINO_BIRD_RIDE, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 1.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_flying_whale_second(arg0) {  // 0298E
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(COMBO_SCORE_FLYING_WHALE_SECOND, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 1.0f, 0);
    SetActorPos(number_popup, 0, 2.0f, 0);
    AddToScore(points);
    return;
}

score_salamander_second(arg0) {  // 029E7
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(COMBO_SCORE_SALAMANDER_SECOND, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 1.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_conveyor_second(arg0) {  // 02A40
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(COMBO_SCORE_CONVEYOR_SECOND, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 1.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_tube_ride_second(arg0) {  // 02A99
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(COMBO_SCORE_TUBE_RIDE_SECOND, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 1.0f, 0);
    SetActorPos(number_popup, 0, 2.0f, 0);
    AddToScore(points);
    return;
}

score_ice_conveyor_second(arg0) {  // 02AF2
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(COMBO_SCORE_ICE_CONVEYOR_SECOND, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 1.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_combo_38(arg0) {  // 02B4B
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(38, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_combo_22(arg0) {  // 02BA4
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(22, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_combo_45(arg0) {  // 02BFD
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(45, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_combo_8(arg0) {  // 02C56
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(8, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 1.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_combo_30(arg0) {  // 02CAF
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(30, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 1.5f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_combo_14(arg0) {  // 02D08
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(14, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 2.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_combo_34(arg0, arg1) {  // 02D61
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(34, arg1);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, arg0);
    SetNumberPopupMode(number_popup, 1, 2.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, -1.0f);
    AddToScore(points);
    return;
}

score_combo_35(arg0, arg1) {  // 02DBC
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(35, arg1);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, arg0);
    SetNumberPopupMode(number_popup, 1, 2.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, -1.0f);
    AddToScore(points);
    return;
}

score_combo_36_1(arg0, arg1) {  // 02E17
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(36, arg1);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, arg0);
    SetNumberPopupMode(number_popup, 1, 2.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, -1.0f);
    AddToScore(points);
    return;
}

score_combo_36_2(arg0, arg1) {  // 02E72
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(36, arg1);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 2.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_mystery_space(arg0, arg1) {  // 02ECB
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(COMBO_SCORE_MYSTERY_SPACE, arg1);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, arg0);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 0.8f, -0.5f);
    AddToScore(points);
    return;
}

score_shot_lost(arg0, arg1) {  // 02F26
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(COMBO_SCORE_SHOT_LOST, arg1);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 1.0f, 0);
    SetActorPos(number_popup, 0, 0.5f, 0);
    AddToScore(points);
    return;
}

score_combo_25_without_popup(arg0) {  // 02F7F
    var points = ScoreComboEvent(25, arg0);
    AddToScore(points);
    return;
}

score_combo_23(arg0) {  // 02F98
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(23, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_combo_24_1(arg0) {  // 02FF1
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(24, arg0);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

score_combo_24_2() {  // 0304A
    var active_frog = ActiveFrog();
    var points = ScoreComboEvent(24, 1);
    var number_popup = SpawnNumberPopup(0, 2, 0, points, active_frog);
    SetNumberPopupMode(number_popup, 1, 3.0f, 0);
    SetActorPos(number_popup, 0, 1.0f, 0);
    AddToScore(points);
    return;
}

sub_030A3() {
    ClearWeightedRollTables();
    AddWeightedRollOutcome(0, 1, 34);
    AddWeightedRollOutcome(0, 2, 33);
    AddWeightedRollOutcome(0, 3, 33);
    AddWeightedRollOutcome(1, 5, 10);
    AddWeightedRollOutcome(1, 7, 10);
    AddWeightedRollOutcome(1, 8, 10);
    AddWeightedRollOutcome(1, 9, 10);
    AddWeightedRollOutcome(1, 10, 10);
    AddWeightedRollOutcome(1, 11, 10);
    AddWeightedRollOutcome(1, 12, 10);
    AddWeightedRollOutcome(1, 13, 10);
    AddWeightedRollOutcome(1, 14, 10);
    AddWeightedRollOutcome(1, 16, 10);
    AddWeightedRollOutcome(2, 4, 33);
    AddWeightedRollOutcome(2, 6, 33);
    AddWeightedRollOutcome(2, 15, 34);
    Empty348();
    return;
}

sub_0316F(arg0) {
    var roll_weighted_table = RollWeightedTable(arg0);
    return roll_weighted_table;
}

goal_scooter_very_happy_reaction(arg0, arg1) {  // 03184
    PlayUISound(arg1 + 196);
    Wait(13);
    SetShapePrimitiveTexture(arg0, 5, 0, 2);
    Wait(68);
    SetShapePrimitiveTexture(arg0, 5, 0, 1);
    end_event();
    return;
}

goal_scooter_happy_reaction(arg0, arg1) {  // 031BD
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

goal_scooter_good_reaction(arg0, arg1) {  // 0320B
    PlayUISound(arg1 + 198);
    Wait(23);
    SetShapePrimitiveTexture(arg0, 5, 0, 3);
    Wait(35);
    SetShapePrimitiveTexture(arg0, 5, 0, 1);
    end_event();
    return;
}

goal_scooter_bad_reaction(arg0, arg1) {  // 03244
    PlayUISound(arg1 + 199);
    Wait(6);
    SetShapePrimitiveTexture(arg0, 5, 0, 4);
    Wait(129);
    end_event();
    return;
}

goal_scooter_very_bad_reaction(arg0, arg1) {  // 0326F
    PlayUISound(arg1 + 200);
    Wait(7);
    SetShapePrimitiveTexture(arg0, 5, 0, 5);
    Wait(139);
    end_event();
    return;
}

goal_pan_pan_1_very_happy_reaction(arg0, arg1) {  // 0329A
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

goal_pan_pan_1_happy_reaction(arg0, arg1) {  // 03327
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

goal_pan_pan_1_good_reaction(arg0, arg1) {  // 033B4
    PlayUISound(arg1 + 175);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 5, 1, 5);
    Wait(18);
    SetShapePrimitiveTexture(arg0, 5, 1, 1);
    end_event();
    return;
}

goal_pan_pan_1_bad_reaction(arg0, arg1) {  // 033ED
    PlayUISound(arg1 + 176);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 5, 1, 7);
    Wait(44);
    SetShapePrimitiveTexture(arg0, 5, 1, 8);
    Wait(34);
    end_event();
    return;
}

goal_pan_pan_2_very_happy_reaction(arg0, arg1) {  // 0342D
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

goal_pan_pan_2_happy_reaction(arg0, arg1) {  // 034BA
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

goal_pan_pan_2_good_reaction(arg0, arg1) {  // 03547
    PlayUISound(arg1 + 175);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 3, 0, 5);
    Wait(18);
    SetShapePrimitiveTexture(arg0, 3, 0, 1);
    end_event();
    return;
}

goal_pan_pan_2_bad_reaction(arg0, arg1) {  // 03580
    PlayUISound(arg1 + 176);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    Wait(44);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(34);
    end_event();
    return;
}

goal_picwick_very_happy_reaction(arg0, arg1) {  // 035C0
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

goal_picwick_happy_reaction(arg0, arg1) {  // 03623
    PlayUISound(arg1 + 183);
    Wait(3);
    SetShapePrimitiveTexture(arg0, 5, 0, 2);
    Wait(51);
    SetShapePrimitiveTexture(arg0, 5, 0, 0);
    end_event();
    return;
}

goal_picwick_good_reaction(arg0, arg1) {  // 0365C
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

goal_picwick_bad_reaction(arg0, arg1) {  // 036BF
    PlayUISound(arg1 + 185);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 5, 0, 4);
    Wait(19);
    SetShapePrimitiveTexture(arg0, 5, 0, 5);
    Wait(17);
    end_event();
    return;
}

goal_lunk_1_very_happy_reaction(arg0, arg1) {  // 036FF
    PlayUISound(arg1 + 135);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(52);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

goal_lunk_1_happy_reaction(arg0, arg1) {  // 03738
    PlayUISound(arg1 + 136);
    Wait(15);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(44);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

goal_lunk_1_good_reaction(arg0, arg1) {  // 03771
    PlayUISound(arg1 + 137);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

goal_lunk_1_bad_reaction(arg0, arg1) {  // 037AA
    PlayUISound(arg1 + 138);
    Wait(26);
    SetShapePrimitiveTexture(arg0, 0, 0, 3);
    end_event();
    return;
}

goal_lunk_2_very_happy_reaction(arg0, arg1) {  // 037CE
    PlayUISound(arg1 + 135);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(52);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

goal_lunk_2_happy_reaction(arg0, arg1) {  // 03807
    PlayUISound(arg1 + 136);
    Wait(15);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(44);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

goal_lunk_2_good_reaction(arg0, arg1) {  // 03840
    PlayUISound(arg1 + 137);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

goal_lunk_2_bad_reaction(arg0, arg1) {  // 03879
    PlayUISound(arg1 + 138);
    Wait(26);
    SetShapePrimitiveTexture(arg0, 0, 0, 3);
    end_event();
    return;
}

goal_tippi_1_very_happy_reaction(arg0, arg1) {  // 0389D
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

goal_tippi_1_happy_reaction(arg0, arg1) {  // 03900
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

goal_tippi_1_good_reaction(arg0, arg1) {  // 0394E
    PlayUISound(arg1 + 165);
    SetShapePrimitiveTexture(arg0, 2, 0, 7);
    Wait(32);
    SetShapePrimitiveTexture(arg0, 2, 0, 13);
    Wait(31);
    SetShapePrimitiveTexture(arg0, 2, 0, 1);
    end_event();
    return;
}

goal_tippi_1_bad_reaction(arg0, arg1) {  // 03995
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

goal_tippi_2_very_happy_reaction(arg0, arg1) {  // 039E3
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

goal_tippi_2_happy_reaction(arg0, arg1) {  // 03A46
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

goal_tippi_2_good_reaction(arg0, arg1) {  // 03A94
    PlayUISound(arg1 + 165);
    SetShapePrimitiveTexture(arg0, 2, 0, 7);
    Wait(32);
    SetShapePrimitiveTexture(arg0, 2, 0, 13);
    Wait(31);
    SetShapePrimitiveTexture(arg0, 2, 0, 1);
    end_event();
    return;
}

goal_tippi_2_bad_reaction(arg0, arg1) {  // 03ADB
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

goal_sluggy_very_happy_reaction(arg0, arg1) {  // 03B29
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

goal_sluggy_happy_reaction(arg0, arg1) {  // 03B7E
    PlayUISound(arg1 + 85);
    end_event();
    return;
}

goal_sluggy_good_reaction(arg0, arg1) {  // 03B8D
    PlayUISound(arg1 + 86);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 3, 1, 1);
    Wait(10);
    SetShapePrimitiveTexture(arg0, 3, 1, 0);
    end_event();
    return;
}

goal_sluggy_bad_reaction(arg0, arg1) {  // 03BC6
    PlayUISound(arg1 + 87);
    Wait(19);
    SetShapePrimitiveTexture(arg0, 3, 1, 1);
    Wait(111);
    SetShapePrimitiveTexture(arg0, 3, 1, 0);
    end_event();
    return;
}

goal_pappy_very_happy_reaction(arg0, arg1) {  // 03BFF
    PlayUISound(arg1 + 154);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(50);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

goal_pappy_happy_reaction(arg0, arg1) {  // 03C38
    PlayUISound(arg1 + 155);
    Wait(6);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

goal_pappy_good_reaction(arg0, arg1) {  // 03C71
    PlayUISound(arg1 + 156);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

goal_pappy_bad_reaction(arg0, arg1) {  // 03CAA
    PlayUISound(arg1 + 157);
    Wait(25);
    SetActorShapeHidden(arg0, 6, 1);
    Wait(50);
    SetActorShapeHidden(arg0, 6, 0);
    end_event();
    return;
}

goal_pepe_pappy_papoo_very_happy_reaction(arg0, arg1) {  // 03CDF
    StartSfx(arg1 + 145, 90);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(50);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

goal_pepe_pappy_papoo_happy_reaction(arg0, arg1) {  // 03D1B
    StartSfx(arg1 + 146, 90);
    Wait(6);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

goal_pepe_pappy_papoo_good_reaction(arg0, arg1) {  // 03D57
    StartSfx(arg1 + 147, 90);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

goal_pepe_pappy_papoo_bad_reaction(arg0, arg1) {  // 03D93
    StartSfx(arg1 + 148, 90);
    Wait(25);
    SetActorShapeHidden(arg0, 6, 1);
    Wait(45);
    SetActorShapeHidden(arg0, 6, 0);
    end_event();
    return;
}

goal_pepe_pappy_papoo_very_happy_reaction_models_2_3(arg0, arg1) {  // 03DCB
    Wait(1);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(50);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

goal_pepe_pappy_papoo_happy_reaction_models_2_3(arg0, arg1) {  // 03DFA
    Wait(6);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

goal_pepe_pappy_papoo_good_reaction_models_2_3(arg0, arg1) {  // 03E29
    Wait(5);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

goal_pepe_pappy_papoo_bad_reaction_models_2_3(arg0, arg1) {  // 03E58
    Wait(25);
    SetActorShapeHidden(arg0, 6, 1);
    Wait(45);
    SetActorShapeHidden(arg0, 6, 0);
    end_event();
    return;
}

goal_gumbah_goo_very_happy_reaction(arg0, arg1) {  // 03E83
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

goal_gumbah_goo_happy_reaction(arg0, arg1) {  // 03EE6
    PlayUISound(arg1 + 94);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 0, 0, 7);
    Wait(15);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

goal_gumbah_goo_good_reaction(arg0, arg1) {  // 03F1F
    PlayUISound(arg1 + 95);
    Wait(4);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    Wait(45);
    SetShapePrimitiveTexture(arg0, 0, 0, 0);
    end_event();
    return;
}

goal_gumbah_goo_bad_reaction(arg0, arg1) {  // 03F58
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

goal_king_hippity_hop_very_happy_reaction(arg0, arg1) {  // 03FA6
    PlayUISound(arg1 + 12);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 3, 0, 2);
    Wait(135);
    end_event();
    return;
}

goal_king_hippity_hop_happy_reaction(arg0, arg1) {  // 03FD1
    PlayUISound(arg1 + 13);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 3, 0, 3);
    Wait(151);
    end_event();
    return;
}

goal_king_hippity_hop_good_reaction(arg0, arg1) {  // 03FFC
    PlayUISound(arg1 + 14);
    Wait(24);
    SetShapePrimitiveTexture(arg0, 3, 0, 4);
    Wait(111);
    end_event();
    return;
}

goal_king_hippity_hop_bad_reaction(arg0, arg1) {  // 04027
    PlayUISound(arg1 + 15);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 3, 0, 5);
    Wait(474);
    end_event();
    return;
}

goal_captain_oinka_very_happy_reaction(arg0, arg1) {  // 04052
    PlayUISound(arg1 + 4);
    Wait(6);
    SetShapePrimitiveTexture(arg0, 0, 0, 3);
    Wait(59);
    SetShapePrimitiveTexture(arg0, 0, 0, 4);
    Wait(80);
    end_event();
    return;
}

goal_captain_oinka_happy_reaction(arg0, arg1) {  // 04092
    PlayUISound(arg1 + 5);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 0, 0, 4);
    Wait(145);
    end_event();
    return;
}

goal_captain_oinka_good_reaction(arg0, arg1) {  // 040BD
    PlayUISound(arg1 + 6);
    Wait(11);
    SetShapePrimitiveTexture(arg0, 0, 0, 4);
    Wait(168);
    end_event();
    return;
}

goal_captain_oinka_bad_reaction(arg0, arg1) {  // 040E8
    PlayUISound(arg1 + 7);
    Wait(6);
    SetShapePrimitiveTexture(arg0, 0, 0, 3);
    Wait(157);
    SetShapePrimitiveTexture(arg0, 0, 0, 6);
    Wait(162);
    end_event();
    return;
}

scooter_blink_loop(arg0, arg1) {  // 04128
    var local_2;
L0412A:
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
    goto L0412A;
}

/* unreachable:
  04178  0x0020  OpRestoreFrame
  04179  0x0018  OpReturn
*/

results_scooter_very_happy_reaction(arg0, arg1) {  // 0417A
    PlayUISound(arg1 + 196);
    Wait(13);
    SetShapePrimitiveTexture(arg0, 5, 0, 2);
    Wait(68);
    SetShapePrimitiveTexture(arg0, 5, 0, 1);
    end_event();
    return;
}

results_scooter_happy_reaction(arg0, arg1) {  // 041B3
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

results_scooter_good_reaction(arg0, arg1) {  // 04201
    PlayUISound(arg1 + 198);
    Wait(23);
    SetShapePrimitiveTexture(arg0, 5, 0, 3);
    Wait(35);
    SetShapePrimitiveTexture(arg0, 5, 0, 1);
    end_event();
    return;
}

results_scooter_bad_reaction(arg0, arg1) {  // 0423A
    PlayUISound(arg1 + 199);
    Wait(6);
    SetShapePrimitiveTexture(arg0, 5, 0, 4);
    Wait(129);
    SetShapePrimitiveTexture(arg0, 5, 0, 1);
    end_event();
    return;
}

results_scooter_very_bad_reaction(arg0, arg1) {  // 04273
    PlayUISound(arg1 + 199);
    Wait(7);
    SetShapePrimitiveTexture(arg0, 5, 0, 5);
    Wait(139);
    SetShapePrimitiveTexture(arg0, 5, 0, 1);
    end_event();
    return;
}

results_pan_pan_1_very_happy_reaction(arg0, arg1) {  // 042AC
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

results_pan_pan_1_happy_reaction(arg0, arg1) {  // 04339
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

results_pan_pan_1_good_reaction(arg0, arg1) {  // 043C6
    PlayUISound(arg1 + 175);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 5, 1, 5);
    Wait(18);
    SetShapePrimitiveTexture(arg0, 5, 1, 1);
    end_event();
    return;
}

results_pan_pan_1_bad_reaction(arg0, arg1) {  // 043FF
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

results_pan_pan_2_very_happy_reaction(arg0, arg1) {  // 0444D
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

results_pan_pan_2_happy_reaction(arg0, arg1) {  // 044DA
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

results_pan_pan_2_good_reaction(arg0, arg1) {  // 04567
    PlayUISound(arg1 + 175);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 3, 0, 5);
    Wait(18);
    SetShapePrimitiveTexture(arg0, 3, 0, 1);
    end_event();
    return;
}

results_pan_pan_2_bad_reaction(arg0, arg1) {  // 045A0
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

results_picwick_very_happy_reaction(arg0, arg1) {  // 045EE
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

results_picwick_happy_reaction(arg0, arg1) {  // 04651
    PlayUISound(arg1 + 183);
    Wait(3);
    SetShapePrimitiveTexture(arg0, 5, 0, 2);
    Wait(51);
    SetShapePrimitiveTexture(arg0, 5, 0, 0);
    end_event();
    return;
}

results_picwick_good_reaction(arg0, arg1) {  // 0468A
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

results_picwick_bad_reaction(arg0, arg1) {  // 046ED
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

results_lunk_1_very_happy_reaction(arg0, arg1) {  // 0473B
    PlayUISound(arg1 + 135);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(52);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

results_lunk_1_happy_reaction(arg0, arg1) {  // 04774
    PlayUISound(arg1 + 136);
    Wait(15);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(44);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

results_lunk_1_good_reaction(arg0, arg1) {  // 047AD
    PlayUISound(arg1 + 137);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

results_lunk_1_bad_reaction(arg0, arg1) {  // 047E6
    PlayUISound(arg1 + 138);
    Wait(26);
    SetShapePrimitiveTexture(arg0, 0, 0, 3);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

results_lunk_2_very_happy_reaction(arg0, arg1) {  // 0481F
    PlayUISound(arg1 + 135);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(52);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

results_lunk_2_happy_reaction(arg0, arg1) {  // 04858
    PlayUISound(arg1 + 136);
    Wait(15);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(44);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

results_lunk_2_good_reaction(arg0, arg1) {  // 04891
    PlayUISound(arg1 + 137);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

results_lunk_2_bad_reaction(arg0, arg1) {  // 048CA
    PlayUISound(arg1 + 138);
    Wait(26);
    SetShapePrimitiveTexture(arg0, 0, 0, 3);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

results_tippi_1_very_happy_reaction(arg0, arg1) {  // 04903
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

results_tippi_1_happy_reaction(arg0, arg1) {  // 04966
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

results_tippi_1_good_reaction(arg0, arg1) {  // 049B4
    PlayUISound(arg1 + 165);
    SetShapePrimitiveTexture(arg0, 2, 0, 7);
    Wait(32);
    SetShapePrimitiveTexture(arg0, 2, 0, 13);
    Wait(31);
    SetShapePrimitiveTexture(arg0, 2, 0, 1);
    end_event();
    return;
}

results_tippi_1_bad_reaction(arg0, arg1) {  // 049FB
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

results_tippi_2_very_happy_reaction(arg0, arg1) {  // 04A49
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

results_tippi_2_happy_reaction(arg0, arg1) {  // 04AAC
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

results_tippi_2_good_reaction(arg0, arg1) {  // 04AFA
    PlayUISound(arg1 + 165);
    SetShapePrimitiveTexture(arg0, 2, 0, 7);
    Wait(32);
    SetShapePrimitiveTexture(arg0, 2, 0, 13);
    Wait(31);
    SetShapePrimitiveTexture(arg0, 2, 0, 1);
    end_event();
    return;
}

results_tippi_2_bad_reaction(arg0, arg1) {  // 04B41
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

results_sluggy_very_happy_reaction(arg0, arg1) {  // 04B8F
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

results_sluggy_happy_reaction(arg0) {  // 04BF2
    PlayUISound(arg0 + 85);
    end_event();
    return;
}

results_sluggy_good_reaction(arg0, arg1) {  // 04C01
    PlayUISound(arg1 + 86);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 3, 1, 1);
    Wait(10);
    SetShapePrimitiveTexture(arg0, 3, 1, 0);
    end_event();
    return;
}

results_sluggy_bad_reaction(arg0, arg1) {  // 04C3A
    PlayUISound(arg1 + 87);
    Wait(19);
    SetShapePrimitiveTexture(arg0, 3, 1, 1);
    Wait(111);
    SetShapePrimitiveTexture(arg0, 3, 1, 0);
    end_event();
    return;
}

results_pappy_very_happy_reaction(arg0, arg1) {  // 04C73
    PlayUISound(arg1 + 154);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(50);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

results_pappy_happy_reaction(arg0, arg1) {  // 04CAC
    PlayUISound(arg1 + 155);
    Wait(6);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

results_pappy_good_reaction(arg0, arg1) {  // 04CE5
    PlayUISound(arg1 + 156);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

results_pappy_bad_reaction(arg0, arg1) {  // 04D1E
    PlayUISound(arg1 + 157);
    Wait(25);
    SetActorShapeHidden(arg0, 6, 1);
    Wait(45);
    SetActorShapeHidden(arg0, 6, 0);
    end_event();
    return;
}

results_pepe_pappy_papoo_very_happy_reaction(arg0, arg1) {  // 04D53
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

results_pepe_pappy_papoo_happy_reaction(arg0, arg1) {  // 04DEE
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

results_pepe_pappy_papoo_good_reaction(arg0, arg1) {  // 04E89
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

results_pepe_pappy_papoo_bad_reaction(arg0, arg1) {  // 04F24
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

results_gumbah_goo_very_happy_reaction(arg0, arg1) {  // 04FB3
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

results_gumbah_goo_happy_reaction(arg0, arg1) {  // 0502B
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

results_gumbah_goo_good_reaction(arg0, arg1) {  // 05079
    PlayUISound(arg1 + 95);
    Wait(4);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    Wait(45);
    SetShapePrimitiveTexture(arg0, 0, 0, 0);
    end_event();
    return;
}

results_gumbah_goo_bad_reaction(arg0, arg1) {  // 050B2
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

results_king_hippity_hop_very_happy_reaction(arg0, arg1) {  // 05100
    PlayUISound(arg1 + 12);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 3, 0, 2);
    Wait(135);
    SetShapePrimitiveTexture(arg0, 3, 0, 1);
    end_event();
    return;
}

results_king_hippity_hop_happy_reaction(arg0, arg1) {  // 05139
    PlayUISound(arg1 + 13);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 3, 0, 3);
    Wait(151);
    SetShapePrimitiveTexture(arg0, 3, 0, 1);
    end_event();
    return;
}

results_king_hippity_hop_good_reaction(arg0, arg1) {  // 05172
    PlayUISound(arg1 + 14);
    Wait(24);
    SetShapePrimitiveTexture(arg0, 3, 0, 4);
    Wait(111);
    SetShapePrimitiveTexture(arg0, 3, 0, 1);
    end_event();
    return;
}

results_king_hippity_hop_bad_reaction(arg0, arg1) {  // 051AB
    PlayUISound(arg1 + 15);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 3, 0, 5);
    Wait(474);
    SetShapePrimitiveTexture(arg0, 3, 0, 1);
    end_event();
    return;
}

results_captain_oinka_very_happy_reaction(arg0, arg1) {  // 051E4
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

results_captain_oinka_happy_reaction(arg0, arg1) {  // 05232
    PlayUISound(arg1 + 5);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 0, 0, 4);
    Wait(145);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    end_event();
    return;
}

results_captain_oinka_good_reaction(arg0, arg1) {  // 0526B
    PlayUISound(arg1 + 6);
    Wait(11);
    SetShapePrimitiveTexture(arg0, 0, 0, 4);
    Wait(168);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    end_event();
    return;
}

results_captain_oinka_bad_reaction(arg0, arg1) {  // 052A4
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

sub_052F2() {
    var aim_zone = AimZone();
    var active_player_model = ActivePlayerModel();
    var active_player_model2 = ActivePlayerModel2();
    var active_player_model3 = ActivePlayerModel3();
    switch (aim_zone) {
    case 1:
        SetActorPos(active_player_model, 6.47f, 3.5f, 13.5f);
        if (active_player_model2) {
            SetActorPos(active_player_model2, 6.47f, 3.5f, 13.5f);
        }
        if (active_player_model3) {
            SetActorPos(active_player_model3, 6.47f, 3.5f, 13.5f);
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
        SetActorPos(active_player_model, 51.52f, 3.6f, 26.68f);
        if (active_player_model2) {
            SetActorPos(active_player_model2, 51.52f, 3.6f, 26.68f);
        }
        if (active_player_model3) {
            SetActorPos(active_player_model3, 51.52f, 3.6f, 26.68f);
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
        SetActorPos(active_player_model, 56.48f, 0, 61.16f);
        if (active_player_model2) {
            SetActorPos(active_player_model2, 56.48f, 0, 61.16f);
        }
        if (active_player_model3) {
            SetActorPos(active_player_model3, 56.48f, 0, 61.16f);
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

sub_05455() {
    var player_count, player_score_2, local_14;
    sub_052F2();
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
        SetCameraAxisAngle(-0.128f, -0.987f, 0.091f, 1.416f);
        SetCameraEye(3.3f, 4.57f, 13.06f);
        FaceToward(active_player_model, 3.3f, 4.57f, 13.06f);
        if (active_player_model2) {
            FaceToward(active_player_model2, 3.3f, 4.57f, 13.06f);
        }
        if (active_player_model3) {
            FaceToward(active_player_model3, 3.3f, 4.57f, 13.06f);
        }
        break;
    case 2:
        SetCameraAxisAngle(-0.084f, 0.99f, -0.111f, 1.446f);
        SetCameraEye(54.92f, 4.95f, 26.22f);
        FaceToward(active_player_model, 54.92f, 4.95f, 26.22f);
        if (active_player_model2) {
            FaceToward(active_player_model2, 54.92f, 4.95f, 26.22f);
        }
        if (active_player_model3) {
            FaceToward(active_player_model3, 54.92f, 4.95f, 26.22f);
        }
        break;
    case 3:
        SetCameraAxisAngle(-0.029f, 0.992f, -0.114f, 2.597f);
        SetCameraEye(57.94f, 1.15f, 64.8f);
        FaceToward(active_player_model, 57.94f, 1.15f, 64.8f);
        if (active_player_model2) {
            FaceToward(active_player_model2, 57.94f, 1.15f, 64.8f);
        }
        if (active_player_model3) {
            FaceToward(active_player_model3, 57.94f, 1.15f, 64.8f);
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
    sub_01DCE(arg0);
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
        if (active_frog_kind == FROG_KIND_BINKY) {
            SetFrogEnergy(FROG_ENERGY_HIGH);
        } else if (active_frog_kind == FROG_KIND_SHAKEY || active_frog_kind == FROG_KIND_ATOM || active_frog_kind == FROG_KIND_FLY_GUY || active_frog_kind == FROG_KIND_SCRAPPY) {
            SetFrogEnergy(FROG_ENERGY_NORMAL);
        } else if (active_frog_kind == FROG_KIND_SLUGGER || active_frog_kind == FROG_KIND_LIL_LUNK || active_frog_kind == FROG_KIND_WADSWORTH) {
            SetFrogEnergy(FROG_ENERGY_TIRED);
        } else {
            SetFrogEnergy(FROG_ENERGY_GOOD);
        }
        break;
    case 2:
        score_wall_splat(0, 0);
        if (GetLastUsedItem(active_player) != ITEM_FROG_GUARD || active_frog_kind != FROG_KIND_FLY_GUY || active_frog_kind != FROG_KIND_SCRAPPY) {
            SetFrogEnergy(FROG_ENERGY_TIRED);
        }
        break;
    case 9:
        score_shot_lost(0, 0);
        break;
    }
    end;
}

event_2(arg0, arg1) {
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

event_3(arg0, arg1) {
    var is_spider_under_web;
    switch (arg1) {
    case 5:
        break;
    case 1:
        break;
    case 2:
        break;
    case 3:
        is_spider_under_web = IsSpiderUnderWeb(arg0);
        if (is_spider_under_web == 0) {
            score_combo_3(arg0, 0);
        } else if (is_spider_under_web == 1) {
            score_combo_3(arg0, 1);
        }
        break;
    case 4:
        break;
    }
    end;
}

event_4(arg0, arg1) {
    HitFrogTeleporter(GetActor(59));
    end;
}

event_5(arg0, arg1) {
    HitFrogTeleporter(GetActor(61));
    end;
}

event_6(arg0, arg1) {
    HitFrogTeleporter(GetActor(63));
    end;
}

event_7(arg0, arg1) {
    HitFrogTeleporter(GetActor(65));
    end;
}

unused_frog_teleporter_events(arg0, arg1) {  // 0621C
    var active_frog_kind;
    PauseFrogTeleporter(arg0);
    switch (arg1) {
    case 1:
        score_frog_teleporter(arg0, 0);
        break;
    case 2:
        break;
    case 3:
        active_frog_kind = ActiveFrogKind();
        if (active_frog_kind == FROG_KIND_LIL_LUNK || active_frog_kind == FROG_KIND_SHAKEY) {
            SetFrogEnergy(FROG_ENERGY_GOOD);
        } else if (active_frog_kind == FROG_KIND_ATOM || active_frog_kind == FROG_KIND_FLY_GUY || active_frog_kind == FROG_KIND_SCRAPPY) {
            SetFrogEnergy(FROG_ENERGY_NORMAL);
        } else if (active_frog_kind == FROG_KIND_DIPSY) {
            SetFrogEnergy(FROG_ENERGY_VERY_TIRED);
        } else {
            SetFrogEnergy(FROG_ENERGY_TIRED);
        }
        ActivateView(0);
        RefreshCameraLookAt();
        break;
    }
    ResumeFrogTeleporter(arg0);
    return;
}

frog_teleporter_59_events(arg0, arg1) {  // 062B9
    var active_frog_kind;
    var actor = GetActor(61);
    PauseFrogTeleporter(arg0);
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(0);
        SetCameraAxisAngle(-0.415f, -0.879f, 0.231f, 1.287f);
        SetCameraEye(20.62f, -0.25f, 49.17f);
        score_frog_teleporter(arg0, 0);
        break;
    case 2:
        StartCameraTransition(1.0f, 21.35f, 1.04f, 49.3f, 32.03f, 6.71f, 44.56f);
        Wait(45);
        CopySceneSlotView(0, 2);
        ActivateView(0);
        SetCameraMode(0);
        SetCameraFollowTarget(actor, 0);
        PlaceFollowViewEye(0, -40.0f, 6.0f);
        RefreshCameraLookAt();
        Wait(30);
        break;
    case 3:
        active_frog_kind = ActiveFrogKind();
        if (active_frog_kind == FROG_KIND_LIL_LUNK || active_frog_kind == FROG_KIND_SHAKEY) {
            SetFrogEnergy(FROG_ENERGY_GOOD);
        } else if (active_frog_kind == FROG_KIND_ATOM || active_frog_kind == FROG_KIND_FLY_GUY || active_frog_kind == FROG_KIND_SCRAPPY) {
            SetFrogEnergy(FROG_ENERGY_NORMAL);
        } else if (active_frog_kind == FROG_KIND_DIPSY) {
            SetFrogEnergy(FROG_ENERGY_VERY_TIRED);
        } else {
            SetFrogEnergy(FROG_ENERGY_TIRED);
        }
        ActivateView(0);
        RefreshCameraLookAt();
        break;
    }
    ResumeFrogTeleporter(arg0);
    return;
}

frog_teleporter_61_events(arg0, arg1) {  // 063FB
    var active_frog_kind;
    var actor = GetActor(59);
    PauseFrogTeleporter(arg0);
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(0);
        SetCameraAxisAngle(-0.586f, -0.753f, 0.297f, 1.251f);
        SetCameraEye(30.14f, 9.2f, 43.3f);
        score_frog_teleporter(arg0, 0);
        break;
    case 2:
        StartCameraTransition(1.0f, 30.14f, 9.2f, 43.3f, 23.0f, -2.0f, 50.0f);
        Wait(45);
        CopySceneSlotView(0, 2);
        ActivateView(0);
        SetCameraMode(0);
        SetCameraFollowTarget(actor, 0);
        PlaceFollowViewEye(0, -40.0f, 6.0f);
        RefreshCameraLookAt();
        Wait(30);
        break;
    case 3:
        active_frog_kind = ActiveFrogKind();
        if (active_frog_kind == FROG_KIND_LIL_LUNK || active_frog_kind == FROG_KIND_SHAKEY) {
            SetFrogEnergy(FROG_ENERGY_GOOD);
        } else if (active_frog_kind == FROG_KIND_ATOM || active_frog_kind == FROG_KIND_FLY_GUY || active_frog_kind == FROG_KIND_SCRAPPY) {
            SetFrogEnergy(FROG_ENERGY_NORMAL);
        } else if (active_frog_kind == FROG_KIND_DIPSY) {
            SetFrogEnergy(FROG_ENERGY_VERY_TIRED);
        } else {
            SetFrogEnergy(FROG_ENERGY_TIRED);
        }
        ActivateView(0);
        RefreshCameraLookAt();
        break;
    }
    ResumeFrogTeleporter(arg0);
    return;
}

frog_teleporter_63_events(arg0, arg1) {  // 0653D
    var active_frog_kind;
    var actor = GetActor(61);
    PauseFrogTeleporter(arg0);
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(0);
        SetCameraAxisAngle(-0.777f, -0.57f, 0.263f, 1.104f);
        SetCameraEye(43.2f, 2.55f, 15.9f);
        score_frog_teleporter(arg0, 0);
        break;
    case 2:
        StartCameraTransition(1.0f, 43.2f, 2.55f, 15.9f, 32.03f, 6.71f, 44.56f);
        Wait(45);
        CopySceneSlotView(0, 2);
        ActivateView(0);
        SetCameraMode(0);
        SetCameraFollowTarget(actor, 0);
        PlaceFollowViewEye(0, -40.0f, 6.0f);
        RefreshCameraLookAt();
        Wait(30);
        break;
    case 3:
        active_frog_kind = ActiveFrogKind();
        if (active_frog_kind == FROG_KIND_LIL_LUNK || active_frog_kind == FROG_KIND_SHAKEY) {
            SetFrogEnergy(FROG_ENERGY_GOOD);
        } else if (active_frog_kind == FROG_KIND_ATOM || active_frog_kind == FROG_KIND_FLY_GUY || active_frog_kind == FROG_KIND_SCRAPPY) {
            SetFrogEnergy(FROG_ENERGY_NORMAL);
        } else if (active_frog_kind == FROG_KIND_DIPSY) {
            SetFrogEnergy(FROG_ENERGY_VERY_TIRED);
        } else {
            SetFrogEnergy(FROG_ENERGY_TIRED);
        }
        ActivateView(0);
        RefreshCameraLookAt();
        break;
    }
    ResumeFrogTeleporter(arg0);
    return;
}

frog_teleporter_65_events(arg0, arg1) {  // 0667E
    var active_frog_kind;
    var actor = GetActor(61);
    PauseFrogTeleporter(arg0);
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(0);
        SetCameraAxisAngle(-0.797f, 0.525f, -0.296f, 1.017f);
        SetCameraEye(62.95f, 2.15f, 33.38f);
        score_frog_teleporter(arg0, 0);
        break;
    case 2:
        StartCameraTransition(1.0f, 62.95f, 2.15f, 33.38f, 32.03f, 6.71f, 44.56f);
        Wait(45);
        CopySceneSlotView(0, 2);
        ActivateView(0);
        SetCameraMode(0);
        SetCameraFollowTarget(actor, 0);
        PlaceFollowViewEye(0, -40.0f, 6.0f);
        RefreshCameraLookAt();
        Wait(30);
        break;
    case 3:
        active_frog_kind = ActiveFrogKind();
        if (active_frog_kind == FROG_KIND_LIL_LUNK || active_frog_kind == FROG_KIND_SHAKEY) {
            SetFrogEnergy(FROG_ENERGY_GOOD);
        } else if (active_frog_kind == FROG_KIND_ATOM || active_frog_kind == FROG_KIND_FLY_GUY || active_frog_kind == FROG_KIND_SCRAPPY) {
            SetFrogEnergy(FROG_ENERGY_NORMAL);
        } else if (active_frog_kind == FROG_KIND_DIPSY) {
            SetFrogEnergy(FROG_ENERGY_VERY_TIRED);
        } else {
            SetFrogEnergy(FROG_ENERGY_TIRED);
        }
        ActivateView(0);
        RefreshCameraLookAt();
        break;
    }
    ResumeFrogTeleporter(arg0);
    return;
}

event_8(arg0, arg1) {
    AddToScore(arg1);
    TriggerBubbleGhostEffect(GetActor(70));
    end;
}

event_9(arg0, arg1) {
    AddToScore(arg1);
    TriggerBubbleGhostEffect(GetActor(82));
    end;
}

event_10(arg0, arg1) {
    AddToScore(arg1);
    TriggerBubbleGhostEffect(GetActor(84));
    end;
}

event_11(arg0, arg1) {
    AddToScore(arg1);
    TriggerBubbleGhostEffect(GetActor(86));
    end;
}

event_12(arg0, arg1) {
    AddToScore(arg1);
    TriggerBubbleGhostEffect(GetActor(88));
    end;
}

event_13(arg0, arg1) {
    AddToScore(arg1);
    TriggerBubbleGhostEffect(GetActor(109));
    end;
}

event_14(arg0, arg1) {
    AddToScore(arg1);
    TriggerBubbleGhostEffect(GetActor(184));
    end;
}

event_15(arg0, arg1) {
    var active_player = GetActivePlayer();
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(0);
        SetCameraAxisAngle(-0.0344f, 0.979f, -0.201f, 2.892f);
        SetCameraEye(23.925f, 16.517f, 20.195f);
        break;
    case 2:
        ActivateView(0);
        RefreshCameraLookAt();
        break;
    case 3:
        ActivateView(0);
        RefreshCameraLookAt();
        mark_bubble_ghost_seen(0);
        break;
    }
    end;
}

event_16(arg0, arg1) {
    var active_player = GetActivePlayer();
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(0);
        SetCameraAxisAngle(-0.334f, 0.916f, -0.224f, 1.21f);
        SetCameraEye(23.58f, 11.13f, 30.92f);
        break;
    case 2:
        ActivateView(0);
        RefreshCameraLookAt();
        break;
    case 3:
        ActivateView(0);
        RefreshCameraLookAt();
        mark_bubble_ghost_seen(1);
        break;
    }
    end;
}

event_17(arg0, arg1) {
    var active_player = GetActivePlayer();
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(0);
        SetCameraAxisAngle(-0.376f, 0.91f, -0.174f, 0.797f);
        SetCameraEye(41.16f, 6.84f, 34.68f);
        break;
    case 2:
        ActivateView(0);
        RefreshCameraLookAt();
        break;
    case 3:
        ActivateView(0);
        RefreshCameraLookAt();
        mark_bubble_ghost_seen(2);
        break;
    }
    end;
}

event_18(arg0, arg1) {
    var active_player = GetActivePlayer();
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(0);
        SetCameraAxisAngle(-0.0455f, -0.998f, 0.0413f, 1.54f);
        SetCameraEye(48.46f, 6.67f, 43.22f);
        break;
    case 2:
        ActivateView(0);
        RefreshCameraLookAt();
        break;
    case 3:
        ActivateView(0);
        RefreshCameraLookAt();
        mark_bubble_ghost_seen(3);
        break;
    }
    end;
}

event_19(arg0, arg1) {
    var active_player = GetActivePlayer();
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(0);
        SetCameraAxisAngle(0.0048f, 0.998f, -0.065f, 3.308f);
        SetCameraEye(33.01f, 9.48f, 25.47f);
        break;
    case 2:
        ActivateView(0);
        RefreshCameraLookAt();
        break;
    case 3:
        ActivateView(0);
        RefreshCameraLookAt();
        mark_bubble_ghost_seen(4);
        break;
    }
    end;
}

event_20(arg0, arg1) {
    var active_player = GetActivePlayer();
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(0);
        SetCameraAxisAngle(-0.183f, -0.964f, 0.191f, 1.673f);
        SetCameraEye(33.83f, 13.59f, 59.49f);
        break;
    case 2:
        ActivateView(0);
        RefreshCameraLookAt();
        break;
    case 3:
        mark_bubble_ghost_seen(5);
        break;
    }
    end;
}

event_21(arg0, arg1) {
    var active_player = GetActivePlayer();
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(0);
        SetCameraAxisAngle(0.035f, 0.979f, -0.198f, 3.51f);
        SetCameraEye(43.85f, 11.55f, 40.07f);
        break;
    case 2:
        ActivateView(0);
        RefreshCameraLookAt();
        break;
    case 3:
        ActivateView(0);
        RefreshCameraLookAt();
        mark_bubble_ghost_seen(6);
        break;
    }
    end;
}

bubble_ghost_events(arg0, arg1) {  // 06BFD
    var active_player = GetActivePlayer();
    var active_frog = ActiveFrog();
    if (GetLastUsedItem(active_player) == ITEM_POWER_STAR) {
        score_wiggle_escape_1(active_frog, 3);
    } else {
        switch (arg1) {
        case 0:
            score_wiggle_escape_1(active_frog, 4);
            break;
        case 1:
            score_wiggle_escape_1(active_frog, 3);
            break;
        case 2:
            if (GetLastUsedItem(active_player) != ITEM_FROG_GUARD) {
                SetFrogEnergy(FROG_ENERGY_VERY_TIRED);
            }
            score_wiggle_escape_1(active_frog, 2);
            break;
        case 3:
            if (GetLastUsedItem(active_player) != ITEM_FROG_GUARD) {
                SetFrogEnergy(FROG_ENERGY_EXHAUSTED);
            }
            score_wiggle_escape_1(active_frog, 1);
            break;
        case 4:
            if (GetLastUsedItem(active_player) != ITEM_FROG_GUARD) {
                SetFrogEnergy(FROG_ENERGY_EXHAUSTED);
            }
            score_wiggle_escape_1(active_frog, 0);
            break;
        }
    }
    return;
}

event_22(arg0, arg1) {
    var local_2;
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(0);
        SetCameraFollowTarget(arg0, 4.0f);
        local_2 = Random() % 2;
        if (local_2 != 1) {
            PlaceFollowViewEye(110.0f, -20.0f, 7.0f);
        } else {
            PlaceFollowViewEye(-70.0f, -20.0f, 7.0f);
        }
        RefreshCameraLookAt();
        break;
    case 2:
        Wait(5);
        ActivateView(0);
        RefreshCameraLookAt();
        break;
    case 3:
        mark_chomp_seen(0);
        break;
    }
    end;
}

event_23(arg0, arg1) {
    var local_2;
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(0);
        SetCameraFollowTarget(arg0, 4.0f);
        local_2 = Random() % 2;
        if (local_2 != 1) {
            PlaceFollowViewEye(-20.0f, -20.0f, 6.5f);
        } else {
            PlaceFollowViewEye(-70.0f, -20.0f, 6.5f);
        }
        RefreshCameraLookAt();
        break;
    case 2:
        Wait(5);
        ActivateView(0);
        RefreshCameraLookAt();
        break;
    case 3:
        mark_chomp_seen(1);
        break;
    }
    end;
}

event_24(arg0, arg1) {
    var local_2;
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(0);
        SetCameraFollowTarget(arg0, 4.0f);
        local_2 = Random() % 2;
        if (local_2 != 1) {
            PlaceFollowViewEye(-20.0f, -20.0f, 6.5f);
        } else {
            PlaceFollowViewEye(-100.0f, -20.0f, 6.5f);
        }
        RefreshCameraLookAt();
        break;
    case 2:
        Wait(5);
        ActivateView(0);
        RefreshCameraLookAt();
        break;
    case 3:
        mark_chomp_seen(2);
        break;
    }
    end;
}

event_25(arg0, arg1) {
    var local_2;
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(0);
        SetCameraFollowTarget(arg0, 4.0f);
        local_2 = Random() % 2;
        if (local_2 != 1) {
            PlaceFollowViewEye(60.0f, -20.0f, 7.0f);
        } else {
            PlaceFollowViewEye(250.0f, -20.0f, 7.0f);
        }
        RefreshCameraLookAt();
        break;
    case 2:
        Wait(5);
        ActivateView(0);
        RefreshCameraLookAt();
        break;
    case 3:
        mark_chomp_seen(3);
        break;
    }
    end;
}

event_26(arg0, arg1) {
    var local_2;
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(0);
        SetCameraFollowTarget(arg0, 4.0f);
        local_2 = Random() % 2;
        if (local_2 != 1) {
            PlaceFollowViewEye(30.0f, -25.0f, 7.0f);
        } else {
            PlaceFollowViewEye(-60.0f, -30.0f, 7.0f);
        }
        RefreshCameraLookAt();
        break;
    case 2:
        Wait(5);
        ActivateView(0);
        RefreshCameraLookAt();
        break;
    case 3:
        mark_chomp_seen(4);
        break;
    }
    end;
}

event_27(arg0, arg1) {
    var local_2;
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(0);
        SetCameraFollowTarget(arg0, 4.0f);
        local_2 = Random() % 2;
        if (local_2 != 1) {
            PlaceFollowViewEye(180.0f, -20.0f, 6.0f);
        } else {
            PlaceFollowViewEye(225.0f, -20.0f, 6.5f);
        }
        RefreshCameraLookAt();
        break;
    case 2:
        Wait(5);
        ActivateView(0);
        RefreshCameraLookAt();
        break;
    case 3:
        mark_chomp_seen(5);
        break;
    }
    end;
}

event_28(arg0, arg1) {
    var local_2;
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(0);
        SetCameraFollowTarget(arg0, 4.0f);
        local_2 = Random() % 2;
        if (local_2 != 1) {
            PlaceFollowViewEye(-30.0f, -20.0f, 7.0f);
        } else {
            PlaceFollowViewEye(225.0f, -20.0f, 7.0f);
        }
        RefreshCameraLookAt();
        break;
    case 2:
        Wait(5);
        ActivateView(0);
        RefreshCameraLookAt();
        break;
    case 3:
        mark_chomp_seen(6);
        break;
    }
    end;
}

event_29(arg0, arg1) {
    var local_2;
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(0);
        SetCameraFollowTarget(arg0, 4.0f);
        local_2 = Random() % 2;
        if (local_2 != 1) {
            PlaceFollowViewEye(-20.0f, -20.0f, 7.0f);
        } else {
            PlaceFollowViewEye(150.0f, -20.0f, 7.0f);
        }
        RefreshCameraLookAt();
        break;
    case 2:
        Wait(5);
        ActivateView(0);
        RefreshCameraLookAt();
        break;
    case 3:
        mark_chomp_seen(7);
        break;
    }
    end;
}

chomp_events(arg0, arg1) {  // 07192
    var active_player = GetActivePlayer();
    if (GetLastUsedItem(active_player) == ITEM_POWER_STAR) {
        score_combo_18(arg0, 4);
    } else {
        switch (arg1) {
        case 0:
            score_combo_18(arg0, 4);
            break;
        case 1:
            if (GetLastUsedItem(active_player) != ITEM_FROG_GUARD) {
                SetFrogEnergy(FROG_ENERGY_VERY_TIRED);
            }
            score_combo_18(arg0, 3);
            break;
        case 2:
            if (GetLastUsedItem(active_player) != ITEM_FROG_GUARD) {
                SetFrogEnergy(FROG_ENERGY_VERY_TIRED);
            }
            score_combo_18(arg0, 2);
            break;
        case 3:
            if (GetLastUsedItem(active_player) != ITEM_FROG_GUARD) {
                SetFrogEnergy(FROG_ENERGY_EXHAUSTED);
            }
            score_combo_18(arg0, 1);
            break;
        case 4:
            if (GetLastUsedItem(active_player) != ITEM_FROG_GUARD) {
                SetFrogEnergy(FROG_ENERGY_EXHAUSTED);
            }
            score_combo_18(arg0, 0);
            break;
        }
    }
    return;
}

event_30(arg0, arg1) {
    AddToScore(arg1);
    end;
}

cloud_150_151_156_events(arg0, arg1) {  // 07271
    var actor_slot = GetActorSlot(arg0);
    PauseCloud(arg0);
    switch (arg1) {
    case 1:
        if (actor_slot == 150) {
            mark_cloud_seen(0);
        } else if (actor_slot == 151) {
            mark_cloud_seen(1);
        } else if (actor_slot == 156) {
            mark_cloud_seen(2);
        }
        break;
    case 2:
        break;
    case 3:
        StartSceneView(arg0, 1, 1);
        SetCameraMode(1);
        SetCameraFollowTarget(ActiveFrog(), 0);
        PlaceFollowViewEye(140.0f, 0, 5.0f);
        RefreshCameraLookAt();
        score_combo_34(arg0, 0);
        Wait(60);
        HandOverSceneView(arg0, 0, 1);
        RefreshCameraLookAt();
        if (actor_slot == 150) {
            mark_cloud_seen(0);
        } else if (actor_slot == 151) {
            mark_cloud_seen(1);
        } else if (actor_slot == 156) {
            mark_cloud_seen(2);
        }
        break;
    }
    ResumeCloud(arg0);
    return;
}

cloud_129_events(arg0, arg1) {  // 0735C
    var local_2, active_frog_kind, animation_node, local_7;
    var active_player = GetActivePlayer();
    SetCornerShotSpread(5.5f);
    SetCornerShotField4(0);
    var active_frog = ActiveFrog();
    PauseCloud(arg0);
    switch (arg1) {
    case 1:
        StartSceneView(arg0, 1, 1);
        SetCameraMode(0);
        SetCameraAxisAngle(-0.1013f, 0.93086f, -0.35105f, 2.60091f);
        SetCameraEye(55.34f, 11.59f, 60.06f);
        SetCameraFollowTarget(arg0, -3.0f);
        RefreshCameraLookAt();
        local_7 = AllocActor(ACTOR_TYPE_PARTICLE, active_frog, -1);
        if (local_7) {
            animation_node = AllocAnimationNode(active_frog, 9, 0);
            if (!animation_node) {
                ReleaseActor(local_7);
                local_7 = 0;
            } else {
                ClearActorFlags(local_7, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
                SetActorFlags(local_7, ACTOR_FLAG_DYNAMIC);
                SetAnimationTarget(animation_node, local_7);
                SetAnimationPlacePoint(animation_node, 0, 0, 0);
                SpawnQuadParticleTask(local_7, 0, 10, CLOUD_129_EVENTS_QUAD_PARTICLES, GetActor(638));
                SetTaskCone(0, local_7, 0, 0.3f);
                SetTaskFlags(local_7, 0, PARTICLE_TASK_CONE_EDGE | PARTICLE_TASK_JITTER_ALONG_VELOCITY);
            }
        }
        Wait(15);
        sub_00339(arg0, active_frog, GetActor(245), GetActor(246), 1);
        local_2 = 4;
        while (local_2) {
            SpawnCloudLightning(GetActor(129), CLOUD_129_EVENTS_LIGHTNING);
            local_2 -= 1;
            Wait(4);
        }
        Wait(30);
        SetTaskFlags(local_7, -1, PARTICLE_TASK_PAUSED);
        Wait(30);
        ReleaseActor(animation_node);
        ReleaseActor(local_7);
        mark_cloud_seen(3);
        break;
    case 2:
        score_combo_36_2(arg0, 1);
        active_frog_kind = ActiveFrogKind();
        if (active_frog_kind == FROG_KIND_WADSWORTH) {
            SetFrogEnergy(FROG_ENERGY_MAX);
        } else if (active_frog_kind == FROG_KIND_ATOM || active_frog_kind == FROG_KIND_FLY_GUY || active_frog_kind == FROG_KIND_SCRAPPY) {
            SetFrogEnergy(FROG_ENERGY_HIGH);
        } else if (active_frog_kind == FROG_KIND_PIG_STY) {
            SetFrogEnergy(FROG_ENERGY_NORMAL);
        } else if (GetLastUsedItem(active_player) != ITEM_FROG_GUARD) {
            SetFrogEnergy(FROG_ENERGY_EXHAUSTED);
        }
        HandOverSceneView(arg0, 0, 1);
        SetCameraMode(1);
        SetCameraFollowTarget(active_frog, 0);
        break;
    case 3:
        active_frog_kind = ActiveFrogKind();
        if (active_frog_kind == FROG_KIND_WADSWORTH) {
            SetFrogEnergy(FROG_ENERGY_MAX);
        } else if (active_frog_kind == FROG_KIND_ATOM || active_frog_kind == FROG_KIND_FLY_GUY || active_frog_kind == FROG_KIND_SCRAPPY) {
            SetFrogEnergy(FROG_ENERGY_HIGH);
        } else if (active_frog_kind == FROG_KIND_PIG_STY) {
            SetFrogEnergy(FROG_ENERGY_NORMAL);
        } else if (GetLastUsedItem(active_player) != ITEM_FROG_GUARD) {
            SetFrogEnergy(FROG_ENERGY_EXHAUSTED);
        }
        StartSceneView(arg0, 1, 1);
        SetCameraMode(1);
        SetCameraFollowTarget(ActiveFrog(), 0);
        PlaceFollowViewEye(140.0f, 0, 5.0f);
        RefreshCameraLookAt();
        StartElectricBall(GetActor(247), ActiveFrog(), 1.0f);
        if (GetLastUsedItem(active_player) != ITEM_FROG_GUARD) {
            SetFrogEnergy(FROG_ENERGY_EXHAUSTED);
        }
        score_combo_36_1(arg0, 0);
        Wait(60);
        HandOverSceneView(arg0, 0, 1);
        SetCameraMode(1);
        mark_cloud_seen(3);
        break;
    }
    ResumeCloud(arg0);
    return;
}

cloud_155_events(arg0, arg1) {  // 0767F
    var local_2, active_frog_kind, animation_node, local_7;
    var active_player = GetActivePlayer();
    SetCornerShotSpread(5.5f);
    SetCornerShotField4(0);
    var active_frog = ActiveFrog();
    PauseCloud(arg0);
    switch (arg1) {
    case 1:
        StartSceneView(arg0, 1, 1);
        SetCameraMode(0);
        SetCameraAxisAngle(-0.52602f, -0.82033f, 0.22441f, 1.0979f);
        SetCameraEye(23.38f, 12.77f, 28.58f);
        SetCameraFollowTarget(arg0, -3.0f);
        RefreshCameraLookAt();
        local_7 = AllocActor(ACTOR_TYPE_PARTICLE, active_frog, -1);
        if (local_7) {
            animation_node = AllocAnimationNode(active_frog, 9, 0);
            if (!animation_node) {
                ReleaseActor(local_7);
                local_7 = 0;
            } else {
                ClearActorFlags(local_7, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
                SetActorFlags(local_7, ACTOR_FLAG_DYNAMIC);
                SetAnimationTarget(animation_node, local_7);
                SetAnimationPlacePoint(animation_node, 0, 0, 0);
                SpawnQuadParticleTask(local_7, 0, 10, CLOUD_129_EVENTS_QUAD_PARTICLES, GetActor(638));
                SetTaskCone(0, local_7, 0, 0.3f);
                SetTaskFlags(local_7, 0, PARTICLE_TASK_CONE_EDGE | PARTICLE_TASK_JITTER_ALONG_VELOCITY);
            }
        }
        Wait(15);
        sub_00339(arg0, active_frog, GetActor(245), GetActor(246), 1);
        local_2 = 4;
        while (local_2) {
            SpawnCloudLightning(GetActor(155), CLOUD_129_EVENTS_LIGHTNING);
            local_2 -= 1;
            Wait(4);
        }
        Wait(30);
        SetTaskFlags(local_7, -1, PARTICLE_TASK_PAUSED);
        Wait(30);
        ReleaseActor(animation_node);
        ReleaseActor(local_7);
        mark_cloud_seen(4);
        break;
    case 2:
        score_combo_36_2(arg0, 1);
        active_frog_kind = ActiveFrogKind();
        if (active_frog_kind == FROG_KIND_WADSWORTH) {
            SetFrogEnergy(FROG_ENERGY_MAX);
        } else if (active_frog_kind == FROG_KIND_ATOM || active_frog_kind == FROG_KIND_FLY_GUY || active_frog_kind == FROG_KIND_SCRAPPY) {
            SetFrogEnergy(FROG_ENERGY_HIGH);
        } else if (active_frog_kind == FROG_KIND_PIG_STY) {
            SetFrogEnergy(FROG_ENERGY_NORMAL);
        } else if (GetLastUsedItem(active_player) != ITEM_FROG_GUARD) {
            SetFrogEnergy(FROG_ENERGY_EXHAUSTED);
        }
        HandOverSceneView(arg0, 0, 1);
        SetCameraMode(1);
        SetCameraFollowTarget(active_frog, 0);
        break;
    case 3:
        active_frog_kind = ActiveFrogKind();
        if (active_frog_kind == FROG_KIND_WADSWORTH) {
            SetFrogEnergy(FROG_ENERGY_MAX);
        } else if (active_frog_kind == FROG_KIND_ATOM || active_frog_kind == FROG_KIND_FLY_GUY || active_frog_kind == FROG_KIND_SCRAPPY) {
            SetFrogEnergy(FROG_ENERGY_HIGH);
        } else if (active_frog_kind == FROG_KIND_PIG_STY) {
            SetFrogEnergy(FROG_ENERGY_NORMAL);
        } else if (GetLastUsedItem(active_player) != ITEM_FROG_GUARD) {
            SetFrogEnergy(FROG_ENERGY_EXHAUSTED);
        }
        StartSceneView(arg0, 1, 1);
        SetCameraMode(1);
        SetCameraFollowTarget(ActiveFrog(), 0);
        PlaceFollowViewEye(140.0f, 0, 5.0f);
        RefreshCameraLookAt();
        StartElectricBall(GetActor(247), ActiveFrog(), 1.0f);
        if (GetLastUsedItem(active_player) != ITEM_FROG_GUARD) {
            SetFrogEnergy(FROG_ENERGY_EXHAUSTED);
        }
        score_combo_36_1(arg0, 0);
        Wait(60);
        HandOverSceneView(arg0, 0, 1);
        SetCameraMode(1);
        mark_cloud_seen(4);
        break;
    }
    ResumeCloud(arg0);
    return;
}

cloud_152_events(arg0, arg1) {  // 079A2
    var local_2 = 0;
    PauseCloud(arg0);
    switch (arg1) {
    case 1:
        StartSceneView(arg0, 1, 1);
        SetCameraMode(0);
        SetCameraFollowTarget(arg0, 0);
        PlaceFollowViewEye(150.0f, -20.0f, 3.5f);
        RefreshCameraLookAt();
        Wait(60);
        StartSceneView(arg0, 2, 0);
        SetCameraMode(0);
        SetCameraFollowTarget(ActiveFrog(), 0);
        PlaceFollowViewEye(45.0f, -45.0f, 3.5f);
        RefreshCameraLookAt();
        Wait(15);
        SetFrogEnergy(FROG_ENERGY_GOOD);
        do {
            score_swim_second(arg0, 0);
            local_2 = local_2 + 1;
            Wait(15);
        } while (local_2 < 5);
        mark_cloud_seen(5);
        break;
    case 2:
        HandOverSceneView(arg0, 0, 1);
        RefreshCameraLookAt();
        break;
    case 3:
        StartSceneView(arg0, 1, 1);
        SetCameraMode(1);
        SetCameraFollowTarget(ActiveFrog(), 0);
        PlaceFollowViewEye(140.0f, 0, 5.0f);
        RefreshCameraLookAt();
        score_combo_35(arg0, 0);
        Wait(60);
        HandOverSceneView(arg0, 0, 1);
        RefreshCameraLookAt();
        mark_cloud_seen(5);
        break;
    }
    ResumeCloud(arg0);
    return;
}

event_31(arg0, arg1) {
    var local_2, active_player, local_5, local_6;
    var active_frog_kind = ActiveFrogKind();
    switch (arg1) {
    case 0:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(0);
        SetCameraFollowTarget(arg0, -1.0f);
        PlaceFollowViewEye(0, 0, 4.0f);
        SetCameraFollowTarget(ActiveFrog(), 0);
        RefreshCameraLookAt();
        play_mystery_space_beam(arg0, GetMysterySpaceRadius(arg0), 1);
        CopySceneSlotView(2, 1);
        ActivateView(2);
        SetCameraMode(4);
        SetCameraFollowTarget(arg0, 0.5f);
        PlaceFollowViewEye(0, -15.0f, 3.0f);
        RefreshCameraLookAt();
        break;
    case 1:
        active_player = GetActivePlayer();
        if (GetLastUsedItem(active_player) == ITEM_LUCKY_PLAQUE || active_frog_kind == FROG_KIND_SLUGGER) {
            local_6 = Random() % 10 + 1;
            if (local_6 < 4) {
                local_2 = sub_0316F(2);
            } else {
                local_2 = sub_0316F(1);
            }
        } else if (active_frog_kind == FROG_KIND_SEBASTIAN || active_frog_kind == FROG_KIND_POUNCER || active_frog_kind == FROG_KIND_KING_CROAKY) {
            local_6 = Random() % 10 + 1;
            if (local_6 < 3) {
                local_2 = sub_0316F(2);
            } else if (local_6 < 9) {
                local_2 = sub_0316F(1);
            } else {
                local_2 = sub_0316F(0);
            }
        } else if (active_frog_kind == FROG_KIND_SCRAPPY) {
            local_6 = Random() % 10 + 1;
            if (local_6 < 5) {
                local_2 = sub_0316F(1);
            } else {
                local_2 = sub_0316F(0);
            }
        } else {
            local_6 = Random() % 10 + 1;
            if (local_6 < 2) {
                local_2 = sub_0316F(2);
            } else if (local_6 < 7) {
                local_2 = sub_0316F(1);
            } else {
                local_2 = sub_0316F(0);
            }
        }
        SetMysterySpacePrize(arg0, local_2);
        break;
    case 2:
        play_mystery_space_effect(arg0, 5);
        local_2 = GetMysterySpaceKind(arg0);
        if (local_2 == 15) {
            local_5 = 2;
        } else if (local_2 == 0 || local_2 == 1 || local_2 == 2 || local_2 == 3) {
            local_5 = 0;
        } else {
            local_5 = 1;
        }
        score_mystery_space(arg0, local_5);
        break;
    case 3:
        GivePlayerItem(GetActivePlayer(), GetMysterySpaceKind(arg0));
        ActivateView(0);
        RefreshCameraLookAt();
        break;
    case 4:
        break;
    }
    end;
}

event_32(arg0, arg1) {
    HitSnake(GetActor(209));
    end;
}

event_33(arg0, arg1) {
    HitSnake(GetActor(211));
    end;
}

event_34(arg0, arg1) {
    HitSnake(GetActor(213));
    end;
}

event_35(arg0, arg1) {
    HitSnake(GetActor(215));
    end;
}

event_36(arg0, arg1) {
    HitSnake(GetActor(231));
    end;
}

event_37(arg0, arg1) {
    HitSnake(GetActor(232));
    end;
}

event_38(arg0, arg1) {
    HitSnake(GetActor(233));
    end;
}

event_39(arg0, arg1) {
    HitSnake(GetActor(234));
    end;
}

event_40(arg0, arg1) {
    HitSnake(GetActor(235));
    end;
}

snake_events(arg0, arg1) {  // 07DE7
    var stick_wiggle_stage;
    var active_player = GetActivePlayer();
    PauseSnake(arg0);
    switch (arg1) {
    case 1:
        StartSceneView(arg0, 1, 0);
        cut_to_raised_reverse_duel_view(ActiveFrog(), GetSnakeTarget(arg0), 2.0f, 80.0f, 0.3f, 0.65f, 0.3f);
        SetCameraMode(18);
        Wait(30);
        break;
    case 4:
        HandOverSceneView(arg0, 0, 1);
        RefreshCameraLookAt();
        break;
    case 3:
        break;
    case 5:
        StartStickWiggle(0, 4500);
        break;
    case 8:
        StopStickWiggle(0);
        stick_wiggle_stage = GetStickWiggleStage(0);
        if (GetLastUsedItem(active_player) == ITEM_POWER_STAR) {
            score_wiggle_escape_1(arg0, 4);
        } else if (stick_wiggle_stage < 4) {
            score_wiggle_escape_1(arg0, 4);
        } else if (stick_wiggle_stage < 7) {
            score_wiggle_escape_1(arg0, 3);
        } else if (stick_wiggle_stage < 8) {
            score_wiggle_escape_1(arg0, 2);
            if (GetLastUsedItem(active_player) != ITEM_FROG_GUARD) {
                SetFrogEnergy(FROG_ENERGY_TIRED);
            }
        } else if (stick_wiggle_stage < 9) {
            score_wiggle_escape_1(arg0, 1);
            if (GetLastUsedItem(active_player) != ITEM_FROG_GUARD) {
                SetFrogEnergy(FROG_ENERGY_TIRED);
            }
        } else {
            score_wiggle_escape_1(arg0, 0);
            if (GetLastUsedItem(active_player) != ITEM_FROG_GUARD) {
                SetFrogEnergy(FROG_ENERGY_VERY_TIRED);
            }
        }
        break;
    case 9:
        break;
    }
    ResumeSnake(arg0);
    return;
}

/* unreachable:
  07F4E  0x0019  OpPushImmediate16 64
  07F50  0x0019  OpPushImmediate16 65
  07F52  0x0019  OpPushImmediate16 66
  07F54  0x0019  OpPushImmediate16 67
  07F56  0x0019  OpPushImmediate16 68
  07F58  0x0019  OpPushImmediate16 69
*/

event_41(arg0, arg1) {
    var bubble_ghost;
    if (CheckMusicEnabled()) {
        PlayStreamTrack(5, 1);
    }
    SetIntroCurveTable(INTRO_CURVES_70);
    sub_02185();
    SetSkyDomePosition(34.0f, 0, 34.0f);
    sub_0C026();
    QueueLateTimedShapeNode(GetActor(10), TEX_ANIM_71);
    QueueLateTimedShapeNode(GetActor(11), TEX_ANIM_71);
    QueueLateTimedShapeNode(GetActor(12), TEX_ANIM_71);
    QueueLateTimedShapeNode(GetActor(13), TEX_ANIM_71);
    QueueLateTimedShapeNode(GetActor(14), TEX_ANIM_71);
    QueueLateTimedShapeNode(GetActor(15), TEX_ANIM_72);
    QueueLateTimedShapeNode(GetActor(16), TEX_ANIM_72);
    QueueLateTimedShapeNode(GetActor(17), TEX_ANIM_71);
    QueueLateTimedShapeNode(GetActor(18), TEX_ANIM_72);
    QueueLateTimedShapeNode(GetActor(19), TEX_ANIM_71);
    InitTrampoline(50, 2.0f + 0.05f, 5.0f);
    InitTrampoline(51, 2.0f + 0.05f, 5.0f);
    InitTrampoline(52, 2.0f + 0.05f, 5.0f);
    InitTrampoline(53, 2.0f + 0.05f, 5.0f);
    InitTrampoline(54, 2.0f + 0.05f, 5.0f);
    InitTrampoline(55, 2.0f + 0.05f, 5.0f);
    InitTrampoline(56, 2.0f + 0.05f, 5.0f);
    InitTrampoline(57, 2.0f + 0.05f, 5.0f);
    InitTrampoline(58, 2.0f + 0.05f, 5.0f);
    InitTrampoline(67, 2.0f + 0.05f, 5.0f);
    InitTrampoline(68, 2.0f + 0.05f, 5.0f);
    InitTrampoline(186, 1.5f + 0.05f, 5.0f);
    var local_5 = Random() % 2 + 1;
    LoadSpiders(187, local_5);
    if (local_5 == 1) {
        SetActorFlags(GetActor(188), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    }
    AddSpiderWebCandidate(GetActor(50));
    AddSpiderWebCandidate(GetActor(51));
    AddSpiderWebCandidate(GetActor(53));
    AddSpiderWebCandidate(GetActor(54));
    AddSpiderWebCandidate(GetActor(55));
    AddSpiderWebCandidate(GetActor(56));
    AddSpiderWebCandidate(GetActor(57));
    AddSpiderWebCandidate(GetActor(58));
    AddSpiderWebCandidate(GetActor(67));
    AddSpiderWebCandidate(GetActor(68));
    AddSpiderWebCandidate(GetActor(186));
    PlaceSpidersUnderRandomWebs(local_5);
    InitFrogTeleporter(GetActor(59), GetActor(61), frog_teleporter_59_events, 34.0f, 43.0f);
    InitFrogTeleporter(GetActor(61), GetActor(59), frog_teleporter_61_events, 22.0f, 49.0f);
    InitFrogTeleporter(GetActor(63), GetActor(61), frog_teleporter_63_events, 41.0f, 58.0f);
    InitFrogTeleporter(GetActor(65), GetActor(61), frog_teleporter_65_events, 27.0f, 55.0f);
    AttachMatrixSpinAnimation(GetActor(60), 1);
    AttachMatrixSpinAnimation(GetActor(62), 1);
    AttachMatrixSpinAnimation(GetActor(64), 1);
    AttachMatrixSpinAnimation(GetActor(66), 1);
    SetFrogTeleporterLaunch(GetActor(59), 1.8f, 68.755f);
    SetFrogTeleporterLaunch(GetActor(63), 1.8f, 68.755f);
    SetFrogTeleporterLaunch(GetActor(65), 1.8f, 68.755f);
    SetFrogTeleporterTextures(GetActor(59), GetActor(60), 200, 201, 202, 203);
    SetFrogTeleporterTextures(GetActor(61), GetActor(62), 200, 201, 202, 203);
    SetFrogTeleporterTextures(GetActor(63), GetActor(64), 200, 201, 202, 203);
    SetFrogTeleporterTextures(GetActor(65), GetActor(66), 200, 201, 202, 203);
    set_bubble_ghost_timed_logs(71);
    InitBonusBubble(GetActor(81), 100);
    InitBonusBubble(GetActor(83), 100);
    InitBonusBubble(GetActor(85), 100);
    InitBonusBubble(GetActor(87), 100);
    InitBonusBubble(GetActor(89), 100);
    InitBonusBubble(GetActor(110), 200);
    SetActorFlags(GetActor(184), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(185), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    var aim_zone = AimZone();
    var start_zone = StartZone();
    if (aim_zone != 2 && start_zone != 2) {
        ClearActorFlags(GetActor(184), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        ClearActorFlags(GetActor(185), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        InitBonusBubble(GetActor(185), 100);
        bubble_ghost = InitBubbleGhost(184, 185);
        SetBubbleGhostPointTier(bubble_ghost, 0);
    }
    bubble_ghost = InitBubbleGhost(70, 81);
    SetBubbleGhostPointTier(bubble_ghost, 0);
    SetBubbleGhostLaunch(bubble_ghost, 340, 5, 3.0f, 3.5f);
    bubble_ghost = InitBubbleGhost(82, 83);
    SetBubbleGhostPointTier(bubble_ghost, 0);
    bubble_ghost = InitBubbleGhost(84, 85);
    SetBubbleGhostPointTier(bubble_ghost, 0);
    bubble_ghost = InitBubbleGhost(86, 87);
    SetBubbleGhostPointTier(bubble_ghost, 0);
    bubble_ghost = InitBubbleGhost(88, 89);
    SetBubbleGhostPointTier(bubble_ghost, 0);
    bubble_ghost = InitBubbleGhost(109, 110);
    SetBubbleGhostPointTier(bubble_ghost, 1);
    AppendTimedEventLogEntry(2.0f, 4500, bubble_ghost_events);
    AppendTimedEventLogEntry(3.0f, 4500, bubble_ghost_events);
    AppendTimedEventLogEntry(4.0f, 4500, bubble_ghost_events);
    AppendTimedEventLogEntry(6.0f, 4500, bubble_ghost_events);
    set_chomp_timed_phases(90);
    InitChomp(99);
    InitChomp(100);
    InitChomp(101);
    InitChomp(102);
    InitChomp(103);
    InitChomp(104);
    InitChomp(105);
    InitChomp(106);
    SetChompLaunch(GetActor(99), 20, 10, 5.5f);
    SetChompLaunch(GetActor(100), 220, 1, 5.5f);
    SetChompLaunch(GetActor(101), 93, 5, 7.0f);
    SetChompLaunch(GetActor(102), 93, 10, 5.5f);
    SetChompLaunch(GetActor(103), 140, 1, 7.0f);
    SetChompLaunch(GetActor(104), 45, 10, 5.5f);
    SetChompLaunch(GetActor(105), 278, 10, 5.5f);
    SetChompLaunch(GetActor(106), 35, 1, 5.0f);
    AppendTimedEventPhaseLogEntry(2.5f, 4500, chomp_events);
    AppendTimedEventPhaseLogEntry(4.2f, 6000, chomp_events);
    AppendTimedEventPhaseLogEntry(6.5f, 6000, chomp_events);
    AppendTimedEventPhaseLogEntry(8.0f, 6000, chomp_events);
    AppendTimedEventPhaseLogEntry(10.0f, 6000, chomp_events);
    InitBonusBubble(GetActor(111), 50);
    InitBonusBubble(GetActor(112), 10);
    InitBonusBubble(GetActor(113), 10);
    InitBonusBubble(GetActor(115), 50);
    InitBonusBubble(GetActor(116), 50);
    InitBonusBubble(GetActor(117), 50);
    InitBonusBubble(GetActor(119), 50);
    InitBonusBubble(GetActor(125), 50);
    InitBonusBubble(GetActor(126), 50);
    InitBonusBubble(GetActor(127), 50);
    InitBonusBubble(GetActor(143), 50);
    InitBonusBubble(GetActor(144), 50);
    InitBonusBubble(GetActor(145), 50);
    InitBonusBubble(GetActor(146), 50);
    InitBonusBubble(GetActor(157), 50);
    InitBonusBubble(GetActor(158), 50);
    InitBonusBubble(GetActor(159), 50);
    InitBonusBubble(GetActor(318), 50);
    InitBonusBubble(GetActor(319), 10);
    InitBonusBubble(GetActor(320), 10);
    InitBonusBubble(GetActor(321), 10);
    InitBonusBubble(GetActor(323), 10);
    InitBonusBubble(GetActor(325), 50);
    InitBonusBubble(GetActor(326), 10);
    InitBonusBubble(GetActor(329), 10);
    InitBonusBubble(GetActor(331), 10);
    InitBonusBubble(GetActor(332), 50);
    InitBonusBubble(GetActor(334), 10);
    InitBonusBubble(GetActor(335), 10);
    InitBonusBubble(GetActor(337), 10);
    InitBonusBubble(GetActor(339), 50);
    InitBonusBubble(GetActor(340), 10);
    InitBonusBubble(GetActor(343), 10);
    InitBonusBubble(GetActor(345), 10);
    InitBonusBubble(GetActor(346), 50);
    InitBonusBubble(GetActor(348), 10);
    InitBonusBubble(GetActor(349), 10);
    InitBonusBubble(GetActor(351), 10);
    InitBonusBubble(GetActor(360), 50);
    InitBonusBubble(GetActor(361), 10);
    InitBonusBubble(GetActor(364), 10);
    InitBonusBubble(GetActor(366), 10);
    InitBonusBubble(GetActor(367), 50);
    InitBonusBubble(GetActor(368), 10);
    InitBonusBubble(GetActor(371), 10);
    InitBonusBubble(GetActor(373), 10);
    InitBonusBubble(GetActor(374), 50);
    InitBonusBubble(GetActor(376), 10);
    InitBonusBubble(GetActor(377), 10);
    InitBonusBubble(GetActor(379), 10);
    InitBonusBubble(GetActor(381), 50);
    InitBonusBubble(GetActor(383), 10);
    InitBonusBubble(GetActor(384), 10);
    InitBonusBubble(GetActor(386), 10);
    InitBonusBubble(GetActor(388), 50);
    InitBonusBubble(GetActor(389), 10);
    InitBonusBubble(GetActor(392), 10);
    InitBonusBubble(GetActor(394), 10);
    InitBonusBubble(GetActor(395), 50);
    InitBonusBubble(GetActor(396), 10);
    InitBonusBubble(GetActor(399), 10);
    InitBonusBubble(GetActor(401), 10);
    InitBonusBubble(GetActor(402), 50);
    InitBonusBubble(GetActor(403), 50);
    InitBonusBubble(GetActor(404), 50);
    InitBonusBubble(GetActor(405), 50);
    InitBonusBubble(GetActor(406), 50);
    InitBonusBubble(GetActor(407), 50);
    InitBonusBubble(GetActor(408), 10);
    InitBonusBubble(GetActor(409), 10);
    InitBonusBubble(GetActor(410), 10);
    InitBonusBubble(GetActor(411), 10);
    InitBonusBubble(GetActor(412), 10);
    InitBonusBubble(GetActor(413), 10);
    InitBonusBubble(GetActor(414), 50);
    InitBonusBubble(GetActor(415), 50);
    InitBonusBubble(GetActor(416), 10);
    InitBonusBubble(GetActor(417), 10);
    InitBonusBubble(GetActor(418), 10);
    InitBonusBubble(GetActor(419), 10);
    InitBonusBubble(GetActor(420), 10);
    InitBonusBubble(GetActor(421), 10);
    InitBonusBubble(GetActor(422), 10);
    InitBonusBubble(GetActor(423), 10);
    InitBonusBubble(GetActor(424), 10);
    InitBonusBubble(GetActor(425), 10);
    InitBonusBubble(GetActor(426), 10);
    InitBonusBubble(GetActor(427), 10);
    InitBonusBubble(GetActor(428), 10);
    InitBonusBubble(GetActor(429), 10);
    InitBonusBubble(GetActor(430), 10);
    InitBonusBubble(GetActor(431), 10);
    InitBonusBubble(GetActor(432), 100);
    InitBonusBubble(GetActor(433), 100);
    InitBonusBubble(GetActor(434), 100);
    InitBonusBubble(GetActor(435), 100);
    InitBonusBubble(GetActor(436), 100);
    InitBonusBubble(GetActor(437), 50);
    InitBonusBubble(GetActor(438), 50);
    InitBonusBubble(GetActor(439), 100);
    InitBonusBubble(GetActor(440), 10);
    InitBonusBubble(GetActor(441), 10);
    InitBonusBubble(GetActor(442), 10);
    InitBonusBubble(GetActor(216), 100);
    InitBonusBubble(GetActor(217), 100);
    SetActorFlags(GetActor(216), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(217), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    aim_zone = AimZone();
    start_zone = StartZone();
    if (aim_zone == 1 && start_zone == 2 || aim_zone == 2 && start_zone == 1) {
        ClearActorFlags(GetActor(217), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    } else if (aim_zone == 2 && start_zone == 3 || aim_zone == 3 && start_zone == 2) {
        ClearActorFlags(GetActor(216), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    }
    InitCloud(GetActor(150), cloud_150_151_156_events, 0, GetActor(147), GetActor(148), GetActor(149));
    InitCloud(GetActor(151), cloud_150_151_156_events, 0, GetActor(147), GetActor(148), GetActor(149));
    InitCloud(GetActor(156), cloud_150_151_156_events, 0, GetActor(147), GetActor(148), GetActor(149));
    InitCloud(GetActor(152), cloud_152_events, 1, GetActor(152), GetActor(153), GetActor(154));
    attach_cloud_effect(GetActor(152));
    InitCloud(GetActor(129), cloud_129_events, 2, GetActor(129), GetActor(130), GetActor(131));
    SpawnCloudElectricity(GetActor(129), GetActor(132), ELECTRICITY_61);
    InitCloud(GetActor(155), cloud_155_events, 2, GetActor(129), GetActor(130), GetActor(131));
    SpawnCloudElectricity(GetActor(155), GetActor(132), ELECTRICITY_61);
    InitElectricBall(GetActor(247), GetActor(248));
    init_random_fly(69);
    init_random_fly(160);
    init_random_fly(161);
    init_random_fly(162);
    init_random_fly(163);
    init_random_fly(164);
    init_random_fly(165);
    init_random_fly(166);
    init_random_fly(167);
    init_random_fly(168);
    init_random_fly(169);
    init_random_fly(170);
    init_random_fly(171);
    init_random_fly(173);
    InitFly(175, FLY_KIND_NORMAL, 0);
    InitFly(176, FLY_KIND_NORMAL, 0);
    InitFly(177, FLY_KIND_NORMAL, 0);
    init_random_fly(179);
    init_random_fly(180);
    init_random_fly(182);
    init_random_fly(183);
    init_random_fly(189);
    init_random_fly(191);
    init_random_fly(219);
    init_random_fly(220);
    InitFly(222, FLY_KIND_NORMAL, 0);
    init_random_fly(223);
    init_random_fly(224);
    init_random_fly(225);
    sub_030A3();
    SpawnMysterySpacePrizeModels();
    InitMysterySpace(192, 241, 2.0f);
    InitMysterySpace(193, 242, 2.0f);
    InitMysterySpace(194, 243, 2.0f);
    InitMysterySpace(195, 244, 2.0f);
    init_mystery_space_effect();
    SetActorFlags(GetActor(208), ACTOR_FLAG_TRIGGER_STANDING);
    InitSnake(GetActor(204), GetActor(209), snake_events, 55.0f, 60.0f);
    SetActorFlags(GetActor(210), ACTOR_FLAG_TRIGGER_STANDING);
    InitSnake(GetActor(205), GetActor(211), snake_events, 47.0f, 51.5f);
    SetActorFlags(GetActor(212), ACTOR_FLAG_TRIGGER_STANDING);
    InitSnake(GetActor(206), GetActor(213), snake_events, 50.2f, 36.2f);
    SetActorFlags(GetActor(214), ACTOR_FLAG_TRIGGER_STANDING);
    InitSnake(GetActor(207), GetActor(215), snake_events, 57.2f, 33.5f);
    SetActorFlags(GetActor(236), ACTOR_FLAG_TRIGGER_STANDING);
    InitSnake(GetActor(226), GetActor(231), snake_events, 14.0f, 28.5f);
    SetActorFlags(GetActor(237), ACTOR_FLAG_TRIGGER_STANDING);
    InitSnake(GetActor(227), GetActor(232), snake_events, 31.5f, 11.0f);
    SetActorFlags(GetActor(238), ACTOR_FLAG_TRIGGER_STANDING);
    InitSnake(GetActor(228), GetActor(233), snake_events, 41.0f, 23.0f);
    SetActorFlags(GetActor(239), ACTOR_FLAG_TRIGGER_STANDING);
    InitSnake(GetActor(229), GetActor(234), snake_events, 58.0f, 56.0f);
    SetActorFlags(GetActor(240), ACTOR_FLAG_TRIGGER_STANDING);
    InitSnake(GetActor(230), GetActor(235), snake_events, 62.0f, 35.0f);
    end;
}

find_leading_human() {  // 091C0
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

finish_cpu_aim(arg0) {  // 09226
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

aim_point_actor_usable(arg0) {  // 09291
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

target_kind_score(arg0) {  // 092E4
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

preferred_distance_score(arg0) {  // 093AE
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

pick_best_aim_point(arg0) {  // 093F8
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

pick_farthest_aim_point(arg0) {  // 094F0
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

pick_nearest_aim_point(arg0) {  // 095B2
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

pick_aim_point_nearest_target(arg0) {  // 0966F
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

try_direct_shot() {  // 0973B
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

can_reach_aim_point() {  // 097C1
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

tune_shot_to_aim() {  // 09891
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

refine_shot_speed() {  // 09928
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

refine_shot_speed_quick() {  // 09AAD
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

turn_aim_toward_landing(arg0) {  // 09BDA
    var landing_to_aim_angle = LandingToAimAngle();
    if (fabsf(landing_to_aim_angle) >= 0.5f) {
        TurnAim(landing_to_aim_angle);
    }
    return;
}

lower_angle_for_distance() {  // 09C02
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

lower_angle_to_fit() {  // 09CC3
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

lower_angle_until_short() {  // 09D53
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

lower_angle_while_improving() {  // 09DC9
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

event_42(arg0, arg1) {
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 0;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1007;
    g_dislikedKind2 = 1006;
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

event_43(arg0, arg1) {
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 0;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1007;
    g_dislikedKind2 = 1006;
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

cpu_ai_44(arg0, arg1) {
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1000;
    g_likedKind2 = 1029;
    g_likedKind3 = 1028;
    g_likedKind4 = 1006;
    g_dislikedKind1 = 1005;
    g_dislikedKind2 = 1007;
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
        local_2 = pick_best_aim_point(45.0f);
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
            local_2 = pick_aim_point_nearest_target(20.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    finish_cpu_aim(local_2);
    end;
}

cpu_ai_45(arg0, arg1) {
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.96f + RandomFloat() * 0.03f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1007;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 0;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 1:
        local_2 = pick_best_aim_point(30.0f);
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
            local_2 = pick_best_aim_point(20.0f);
        }
        break;
    }
    finish_cpu_aim(local_2);
    end;
}

cpu_ai_46(arg0, arg1) {
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.96f + RandomFloat() * 0.03f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1007;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 0;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 1:
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 2:
        local_2 = pick_best_aim_point(90.0f);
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
            local_2 = pick_best_aim_point(20.0f);
        }
        break;
    }
    finish_cpu_aim(local_2);
    end;
}

event_47(arg0, arg1) {
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1007;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 1029;
    g_preferredDistance = 20.0f;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        local_2 = pick_best_aim_point(80.0f);
        break;
    case 1:
        local_2 = pick_best_aim_point(180.0f);
        break;
    case 2:
        local_2 = pick_best_aim_point(180.0f);
        break;
    case 3:
        if (!try_direct_shot()) {
            local_2 = pick_aim_point_nearest_target(20.0f);
        }
        break;
    case 4:
        if (!try_direct_shot()) {
            local_2 = pick_aim_point_nearest_target(10.0f);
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

cpu_ai_48(arg0, arg1) {
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.96f + RandomFloat() * 0.03f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 0;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1006;
    g_dislikedKind2 = 1007;
    g_preferredDistance = 20.0f;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        g_preferredDistance = 11.0f;
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 1:
        local_2 = pick_farthest_aim_point(30.0f);
        break;
    case 2:
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 3:
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 4:
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 5:
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 6:
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 7:
        local_2 = pick_best_aim_point(30.0f);
        break;
    }
    finish_cpu_aim(local_2);
    end;
}

cpu_ai_49(arg0, arg1) {
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.96f + RandomFloat() * 0.03f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 0;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1006;
    g_dislikedKind2 = 1007;
    g_preferredDistance = 20.0f;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        g_preferredDistance = (float)(Random() % 10 + 11);
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 1:
        local_2 = pick_farthest_aim_point(30.0f);
        break;
    case 2:
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 3:
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 4:
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 5:
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 6:
        local_2 = pick_best_aim_point(30.0f);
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

event_50(arg0, arg1) {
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

cpu_ai_51(arg0, arg1) {
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.96f + RandomFloat() * 0.03f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 1000;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1029;
    g_dislikedKind2 = 1006;
    g_preferredDistance = 0;
    find_leading_human();
    g_targetKind = 0;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        g_preferredDistance = 0;
        local_2 = pick_best_aim_point(40.0f);
        break;
    case 1:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        }
        break;
    case 2:
        local_2 = pick_best_aim_point(20.0f);
        break;
    case 3:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(20.0f);
        }
        break;
    case 4:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(20.0f);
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
            local_2 = pick_best_aim_point(15.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    finish_cpu_aim(local_2);
    end;
}

event_52(arg0, arg1) {
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1006;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1007;
    g_dislikedKind2 = 1002;
    g_preferredDistance = 0;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        local_2 = pick_best_aim_point(45.0f);
        break;
    case 1:
        local_2 = pick_best_aim_point(45.0f);
        break;
    case 2:
        local_2 = pick_best_aim_point(45.0f);
        break;
    case 3:
        if (!try_direct_shot()) {
            local_2 = pick_aim_point_nearest_target(20.0f);
        }
        break;
    case 4:
        if (!try_direct_shot()) {
            local_2 = pick_aim_point_nearest_target(10.0f);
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

cpu_ai_53(arg0, arg1) {
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.95f + RandomFloat() * 0.04f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1004;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1007;
    g_dislikedKind2 = 1006;
    g_preferredDistance = 14.0f;
    find_leading_human();
    g_targetKind = 0;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        g_preferredDistance = 0;
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 2:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(15.0f);
        }
        break;
    case 3:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(15.0f);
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
            local_2 = pick_aim_point_nearest_target(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    finish_cpu_aim(local_2);
    end;
}

cpu_ai_54(arg0, arg1) {
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.97f + RandomFloat() * 0.02f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1011;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 1029;
    g_preferredDistance = 0;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 1:
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 2:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(20.0f);
        }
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
    finish_cpu_aim(local_2);
    end;
}

cpu_ai_55(arg0, arg1) {
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.96f + RandomFloat() * 0.03f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1007;
    g_likedKind2 = 1029;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1006;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 20.0f;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
        g_preferredDistance = 15.0f;
        local_2 = pick_best_aim_point(180.0f);
        break;
    case 1:
        local_2 = pick_farthest_aim_point(40.0f);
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

cpu_ai_56(arg0, arg1) {
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.96f + RandomFloat() * 0.03f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1007;
    g_likedKind2 = 1029;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1006;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 20.0f;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
        g_preferredDistance = 15.0f;
        local_2 = pick_best_aim_point(180.0f);
        break;
    case 1:
        local_2 = pick_farthest_aim_point(40.0f);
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

event_57(arg0, arg1) {
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.95f + RandomFloat() * 0.04f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 1000;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1007;
    g_dislikedKind2 = 1027;
    g_preferredDistance = 14.0f;
    find_leading_human();
    g_targetKind = 0;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = pick_best_aim_point(40.0f);
        break;
    case 1:
        g_preferredDistance = 14.0f;
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 2:
        g_preferredDistance = 14.0f;
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 3:
        g_preferredDistance = 14.0f;
        local_2 = pick_best_aim_point(30.0f);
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
            local_2 = pick_aim_point_nearest_target(180.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    finish_cpu_aim(local_2);
    end;
}

cpu_ai_58(arg0, arg1) {
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1004;
    g_likedKind2 = 0;
    g_likedKind3 = 1000;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1006;
    g_dislikedKind2 = 1007;
    g_preferredDistance = 20.0f;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        local_2 = pick_best_aim_point(180.0f);
        break;
    case 1:
        local_2 = pick_best_aim_point(40.0f);
        break;
    case 2:
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 3:
        if (!try_direct_shot()) {
            local_2 = pick_aim_point_nearest_target(20.0f);
        }
        break;
    case 4:
        if (!try_direct_shot()) {
            local_2 = pick_aim_point_nearest_target(10.0f);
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

cpu_ai_59(arg0, arg1) {
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1007;
    g_likedKind2 = 1000;
    g_likedKind3 = 1029;
    g_likedKind4 = 1028;
    g_dislikedKind1 = 0;
    g_dislikedKind2 = 0;
    g_preferredDistance = 14.0f;
    find_leading_human();
    g_targetKind = 0;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        g_preferredDistance = 0;
        local_2 = pick_best_aim_point(180.0f);
        break;
    case 1:
        SetCpuPowerTarget(0.96f + RandomFloat() * 0.01f);
        g_preferredDistance = 0;
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 2:
        g_preferredDistance = 18.0f;
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 3:
        g_preferredDistance = 10.0f;
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 4:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        } else if (g_targetKind == 1000) {
            SetCpuPowerTarget(0.88f + RandomFloat() * 0.01f);
        }
        break;
    case 5:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(30.0f);
        } else if (g_targetKind == 1000) {
            SetCpuPowerTarget(0.88f + RandomFloat() * 0.01f);
        }
        break;
    case 6:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(15.0f);
        } else if (g_targetKind == 1000) {
            SetCpuPowerTarget(0.88f + RandomFloat() * 0.01f);
        }
        break;
    case 7:
        if (!try_direct_shot()) {
            local_2 = pick_best_aim_point(15.0f);
        } else if (g_targetKind == 1000) {
            SetCpuPowerTarget(0.88f + RandomFloat() * 0.01f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    finish_cpu_aim(local_2);
    end;
}

event_60(arg0, arg1) {
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1000;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1007;
    g_dislikedKind2 = 1006;
    g_preferredDistance = 0;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        local_2 = pick_best_aim_point(180.0f);
        break;
    case 1:
        local_2 = pick_best_aim_point(180.0f);
        break;
    case 2:
        local_2 = pick_best_aim_point(180.0f);
        break;
    case 3:
        if (!try_direct_shot()) {
            local_2 = pick_aim_point_nearest_target(20.0f);
        }
        break;
    case 4:
        if (!try_direct_shot()) {
            local_2 = pick_aim_point_nearest_target(10.0f);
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

cpu_ai_61(arg0, arg1) {
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.96f + RandomFloat() * 0.03f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 0;
    g_likedKind2 = 1004;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1006;
    g_dislikedKind2 = 1007;
    g_preferredDistance = 20.0f;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        g_preferredDistance = (float)(Random() % 5 + 15);
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 1:
        local_2 = pick_farthest_aim_point(30.0f);
        break;
    case 2:
        local_2 = pick_best_aim_point(40.0f);
        break;
    case 3:
        local_2 = pick_best_aim_point(40.0f);
        break;
    case 4:
        local_2 = pick_best_aim_point(40.0f);
        break;
    case 5:
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 6:
        local_2 = pick_best_aim_point(30.0f);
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

cpu_ai_62(arg0, arg1) {
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.97f + RandomFloat() * 0.02f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 1029;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1007;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 0;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 1:
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 2:
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 3:
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 4:
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 5:
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 6:
        local_2 = pick_best_aim_point(20.0f);
        break;
    case 7:
        local_2 = pick_best_aim_point(20.0f);
        break;
    }
    finish_cpu_aim(local_2);
    end;
}

cpu_ai_63(arg0, arg1) {
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.97f + RandomFloat() * 0.02f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 1000;
    g_likedKind3 = 1007;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1006;
    g_dislikedKind2 = 0;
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
        local_2 = pick_best_aim_point(45.0f);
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
            local_2 = pick_best_aim_point(20.0f);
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
            local_2 = pick_best_aim_point(15.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    finish_cpu_aim(local_2);
    end;
}

cpu_ai_64(arg0, arg1) {
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1000;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1027;
    g_dislikedKind2 = 1029;
    g_preferredDistance = 10.0f;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        SetCpuPowerTarget(0.94f + RandomFloat() * 0.03f);
        local_2 = pick_best_aim_point(90.0f);
        break;
    case 1:
        local_2 = pick_best_aim_point(60.0f);
        break;
    case 2:
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 3:
        if (!try_direct_shot()) {
            local_2 = pick_aim_point_nearest_target(20.0f);
        }
        break;
    case 4:
        if (!try_direct_shot()) {
            local_2 = pick_aim_point_nearest_target(10.0f);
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

cpu_ai_65(arg0, arg1) {
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.96f + RandomFloat() * 0.03f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 0;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1006;
    g_dislikedKind2 = 1007;
    g_preferredDistance = 20.0f;
    var active_player_stroke_index = ActivePlayerStrokeIndex();
    var local_2 = 1 | HI;
    switch (active_player_stroke_index) {
    case 0:
        g_preferredDistance = (float)(Random() % 6 + 15);
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 1:
        if (!try_direct_shot()) {
            local_2 = pick_farthest_aim_point(30.0f);
        }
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

sub_0C026() {
    var local_2, player_character_kind, local_5;
    var player_count = PlayerCount();
    var aim_zone = AimZone();
    var start_zone = StartZone();
    if (start_zone == 1 && aim_zone == 2) {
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
                    local_5 = cpu_ai_46;
                    break;
                case CHARACTER_PAN_PAN_2:
                    local_5 = cpu_ai_44;
                    break;
                case CHARACTER_TIPPI_1:
                    local_5 = cpu_ai_46;
                    break;
                case CHARACTER_TIPPI_2:
                    local_5 = cpu_ai_48;
                    break;
                case CHARACTER_LUNK_1:
                    local_5 = cpu_ai_44;
                    break;
                case CHARACTER_LUNK_2:
                    local_5 = cpu_ai_46;
                    break;
                case CHARACTER_PAPPY:
                    local_5 = cpu_ai_46;
                    break;
                case CHARACTER_PEPE_PAPPY_PAPOO:
                    local_5 = cpu_ai_48;
                    break;
                case CHARACTER_WADDLELOT_1:
                    local_5 = cpu_ai_44;
                    break;
                case CHARACTER_WADDLELOT_2:
                    local_5 = cpu_ai_48;
                    break;
                case CHARACTER_SPARKY_WHOOSH_1:
                    local_5 = cpu_ai_44;
                    break;
                case CHARACTER_SPARKY_WHOOSH_2:
                    local_5 = cpu_ai_46;
                    break;
                case CHARACTER_KOSMO_1:
                    local_5 = cpu_ai_48;
                    break;
                case CHARACTER_KOSMO_2:
                    local_5 = cpu_ai_46;
                    break;
                case CHARACTER_GUMBAH_GOO:
                    local_5 = cpu_ai_44;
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
    } else if (start_zone == 1 && aim_zone == 3) {
        g_aimPointTable = 74;
        local_2 = 0;
        while (local_2 < player_count) {
            if (PlayerIsCpu(local_2)) {
                player_character_kind = PlayerCharacterKind(local_2);
                switch (player_character_kind) {
                case CHARACTER_SCOOTER:
                    local_5 = cpu_ai_45;
                    break;
                case CHARACTER_PICWICK:
                    local_5 = cpu_ai_45;
                    break;
                case CHARACTER_SLUGGY:
                    local_5 = cpu_ai_49;
                    break;
                case CHARACTER_PAN_PAN_1:
                    local_5 = cpu_ai_51;
                    break;
                case CHARACTER_PAN_PAN_2:
                    local_5 = cpu_ai_45;
                    break;
                case CHARACTER_TIPPI_1:
                    local_5 = cpu_ai_45;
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
                    local_5 = cpu_ai_45;
                    break;
                case CHARACTER_WADDLELOT_1:
                    local_5 = cpu_ai_49;
                    break;
                case CHARACTER_WADDLELOT_2:
                    local_5 = cpu_ai_45;
                    break;
                case CHARACTER_SPARKY_WHOOSH_1:
                    local_5 = cpu_ai_49;
                    break;
                case CHARACTER_SPARKY_WHOOSH_2:
                    local_5 = cpu_ai_45;
                    break;
                case CHARACTER_KOSMO_1:
                    local_5 = cpu_ai_49;
                    break;
                case CHARACTER_KOSMO_2:
                    local_5 = cpu_ai_45;
                    break;
                case CHARACTER_GUMBAH_GOO:
                    local_5 = cpu_ai_49;
                    break;
                case CHARACTER_KING_HIPPITY_HOP:
                    local_5 = cpu_ai_45;
                    break;
                case CHARACTER_CAPTAIN_OINKA:
                    local_5 = cpu_ai_49;
                    break;
                }
                SetCpuAiScript(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (start_zone == 2 && aim_zone == 1) {
        g_aimPointTable = 75;
        local_2 = 0;
        while (local_2 < player_count) {
            if (PlayerIsCpu(local_2)) {
                player_character_kind = PlayerCharacterKind(local_2);
                switch (player_character_kind) {
                case CHARACTER_SCOOTER:
                    local_5 = cpu_ai_54;
                    break;
                case CHARACTER_PICWICK:
                    local_5 = cpu_ai_54;
                    break;
                case CHARACTER_SLUGGY:
                    local_5 = cpu_ai_56;
                    break;
                case CHARACTER_PAN_PAN_1:
                    local_5 = cpu_ai_53;
                    break;
                case CHARACTER_PAN_PAN_2:
                    local_5 = cpu_ai_56;
                    break;
                case CHARACTER_TIPPI_1:
                    local_5 = cpu_ai_54;
                    break;
                case CHARACTER_TIPPI_2:
                    local_5 = cpu_ai_56;
                    break;
                case CHARACTER_LUNK_1:
                    local_5 = cpu_ai_53;
                    break;
                case CHARACTER_LUNK_2:
                    local_5 = cpu_ai_54;
                    break;
                case CHARACTER_PAPPY:
                    local_5 = cpu_ai_53;
                    break;
                case CHARACTER_PEPE_PAPPY_PAPOO:
                    local_5 = cpu_ai_54;
                    break;
                case CHARACTER_WADDLELOT_1:
                    local_5 = cpu_ai_54;
                    break;
                case CHARACTER_WADDLELOT_2:
                    local_5 = cpu_ai_55;
                    break;
                case CHARACTER_SPARKY_WHOOSH_1:
                    local_5 = cpu_ai_53;
                    break;
                case CHARACTER_SPARKY_WHOOSH_2:
                    local_5 = cpu_ai_55;
                    break;
                case CHARACTER_KOSMO_1:
                    local_5 = cpu_ai_53;
                    break;
                case CHARACTER_KOSMO_2:
                    local_5 = cpu_ai_54;
                    break;
                case CHARACTER_GUMBAH_GOO:
                    local_5 = cpu_ai_55;
                    break;
                case CHARACTER_KING_HIPPITY_HOP:
                    local_5 = cpu_ai_53;
                    break;
                case CHARACTER_CAPTAIN_OINKA:
                    local_5 = cpu_ai_55;
                    break;
                }
                SetCpuAiScript(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (start_zone == 2 && aim_zone == 3) {
        g_aimPointTable = 76;
        local_2 = 0;
        while (local_2 < player_count) {
            if (PlayerIsCpu(local_2)) {
                player_character_kind = PlayerCharacterKind(local_2);
                switch (player_character_kind) {
                case CHARACTER_SCOOTER:
                    local_5 = cpu_ai_58;
                    break;
                case CHARACTER_PICWICK:
                    local_5 = cpu_ai_45;
                    break;
                case CHARACTER_SLUGGY:
                    local_5 = cpu_ai_49;
                    break;
                case CHARACTER_PAN_PAN_1:
                    local_5 = cpu_ai_49;
                    break;
                case CHARACTER_PAN_PAN_2:
                    local_5 = cpu_ai_45;
                    break;
                case CHARACTER_TIPPI_1:
                    local_5 = cpu_ai_45;
                    break;
                case CHARACTER_TIPPI_2:
                    local_5 = cpu_ai_58;
                    break;
                case CHARACTER_LUNK_1:
                    local_5 = cpu_ai_49;
                    break;
                case CHARACTER_LUNK_2:
                    local_5 = cpu_ai_45;
                    break;
                case CHARACTER_PAPPY:
                    local_5 = cpu_ai_45;
                    break;
                case CHARACTER_PEPE_PAPPY_PAPOO:
                    local_5 = cpu_ai_49;
                    break;
                case CHARACTER_WADDLELOT_1:
                    local_5 = cpu_ai_49;
                    break;
                case CHARACTER_WADDLELOT_2:
                    local_5 = cpu_ai_45;
                    break;
                case CHARACTER_SPARKY_WHOOSH_1:
                    local_5 = cpu_ai_49;
                    break;
                case CHARACTER_SPARKY_WHOOSH_2:
                    local_5 = cpu_ai_58;
                    break;
                case CHARACTER_KOSMO_1:
                    local_5 = cpu_ai_45;
                    break;
                case CHARACTER_KOSMO_2:
                    local_5 = cpu_ai_49;
                    break;
                case CHARACTER_GUMBAH_GOO:
                    local_5 = cpu_ai_58;
                    break;
                case CHARACTER_KING_HIPPITY_HOP:
                    local_5 = cpu_ai_45;
                    break;
                case CHARACTER_CAPTAIN_OINKA:
                    local_5 = cpu_ai_58;
                    break;
                }
                SetCpuAiScript(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (start_zone == 3 && aim_zone == 1) {
        g_aimPointTable = 77;
        local_2 = 0;
        while (local_2 < player_count) {
            if (PlayerIsCpu(local_2)) {
                player_character_kind = PlayerCharacterKind(local_2);
                switch (player_character_kind) {
                case CHARACTER_SCOOTER:
                    local_5 = cpu_ai_62;
                    break;
                case CHARACTER_PICWICK:
                    local_5 = cpu_ai_62;
                    break;
                case CHARACTER_SLUGGY:
                    local_5 = cpu_ai_61;
                    break;
                case CHARACTER_PAN_PAN_1:
                    local_5 = cpu_ai_61;
                    break;
                case CHARACTER_PAN_PAN_2:
                    local_5 = cpu_ai_59;
                    break;
                case CHARACTER_TIPPI_1:
                    local_5 = cpu_ai_62;
                    break;
                case CHARACTER_TIPPI_2:
                    local_5 = cpu_ai_61;
                    break;
                case CHARACTER_LUNK_1:
                    local_5 = cpu_ai_62;
                    break;
                case CHARACTER_LUNK_2:
                    local_5 = cpu_ai_59;
                    break;
                case CHARACTER_PAPPY:
                    local_5 = cpu_ai_59;
                    break;
                case CHARACTER_PEPE_PAPPY_PAPOO:
                    local_5 = cpu_ai_62;
                    break;
                case CHARACTER_WADDLELOT_1:
                    local_5 = cpu_ai_61;
                    break;
                case CHARACTER_WADDLELOT_2:
                    local_5 = cpu_ai_62;
                    break;
                case CHARACTER_SPARKY_WHOOSH_1:
                    local_5 = cpu_ai_59;
                    break;
                case CHARACTER_SPARKY_WHOOSH_2:
                    local_5 = cpu_ai_61;
                    break;
                case CHARACTER_KOSMO_1:
                    local_5 = cpu_ai_62;
                    break;
                case CHARACTER_KOSMO_2:
                    local_5 = cpu_ai_59;
                    break;
                case CHARACTER_GUMBAH_GOO:
                    local_5 = cpu_ai_59;
                    break;
                case CHARACTER_KING_HIPPITY_HOP:
                    local_5 = cpu_ai_62;
                    break;
                case CHARACTER_CAPTAIN_OINKA:
                    local_5 = cpu_ai_59;
                    break;
                }
                SetCpuAiScript(local_2, local_5);
            }
            local_2 += 1;
        }
    } else {
        g_aimPointTable = 78;
        local_2 = 0;
        while (local_2 < player_count) {
            if (PlayerIsCpu(local_2)) {
                player_character_kind = PlayerCharacterKind(local_2);
                switch (player_character_kind) {
                case CHARACTER_SCOOTER:
                    local_5 = cpu_ai_64;
                    break;
                case CHARACTER_PICWICK:
                    local_5 = cpu_ai_63;
                    break;
                case CHARACTER_SLUGGY:
                    local_5 = cpu_ai_65;
                    break;
                case CHARACTER_PAN_PAN_1:
                    local_5 = cpu_ai_63;
                    break;
                case CHARACTER_PAN_PAN_2:
                    local_5 = cpu_ai_65;
                    break;
                case CHARACTER_TIPPI_1:
                    local_5 = cpu_ai_63;
                    break;
                case CHARACTER_TIPPI_2:
                    local_5 = cpu_ai_49;
                    break;
                case CHARACTER_LUNK_1:
                    local_5 = cpu_ai_65;
                    break;
                case CHARACTER_LUNK_2:
                    local_5 = cpu_ai_63;
                    break;
                case CHARACTER_PAPPY:
                    local_5 = cpu_ai_63;
                    break;
                case CHARACTER_PEPE_PAPPY_PAPOO:
                    local_5 = cpu_ai_65;
                    break;
                case CHARACTER_WADDLELOT_1:
                    local_5 = cpu_ai_65;
                    break;
                case CHARACTER_WADDLELOT_2:
                    local_5 = cpu_ai_64;
                    break;
                case CHARACTER_SPARKY_WHOOSH_1:
                    local_5 = cpu_ai_65;
                    break;
                case CHARACTER_SPARKY_WHOOSH_2:
                    local_5 = cpu_ai_63;
                    break;
                case CHARACTER_KOSMO_1:
                    local_5 = cpu_ai_65;
                    break;
                case CHARACTER_KOSMO_2:
                    local_5 = cpu_ai_64;
                    break;
                case CHARACTER_GUMBAH_GOO:
                    local_5 = cpu_ai_65;
                    break;
                case CHARACTER_KING_HIPPITY_HOP:
                    local_5 = cpu_ai_64;
                    break;
                case CHARACTER_CAPTAIN_OINKA:
                    local_5 = cpu_ai_65;
                    break;
                }
                SetCpuAiScript(local_2, local_5);
            }
            local_2 += 1;
        }
    }
    return;
}
