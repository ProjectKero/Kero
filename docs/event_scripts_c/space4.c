// space4.db: 28 events, 249 subroutines (61 script starts, 156 orphan functions); 40664 code words, 40664 emitted (15 unreachable) (tools/kerovm_decompile.py)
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
 *    68  INTRO_CURVES_68; event_10
 */

/* unreachable:
  00000  0x002a  OpNop
*/

attach_blizzard_monster_effect(arg0) {  // 00001
    var local_2, local_3, local_4;
    local_3 = AllocActor(ACTOR_TYPE_PARTICLE, arg0, 1 | HI);
    if (local_3) {
        SetActorPos(local_3, 0, 1.0f, 0);
        local_4 = AllocAnimationNode(arg0, 9, 0);
        if (!local_4) {
            ReleaseActor(local_3);
            local_3 = 0;
        } else {
            SetAnimationTarget(local_4, local_3);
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
    local_2 = local_3;
    return local_2;
}

play_smushy_burst_effect(arg0, arg1) {  // 00114
    var local_2, local_3;
    local_2 = AllocActor(ACTOR_TYPE_PARTICLE, arg0, -1);
    if (local_2) {
        local_3 = AllocAnimationNode(arg0, 9, 0);
        if (!local_3) {
            ReleaseActor(local_2);
            local_2 = 0;
        } else {
            ClearActorFlags(local_2, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
            SetActorFlags(local_2, ACTOR_FLAG_DYNAMIC);
            SetAnimationTarget(local_3, local_2);
            SetAnimationPlacePoint(local_3, 0, 1.2f, 0);
            SpawnQuadParticleTask(local_2, 0, 40, SMUSHY_BURST_EFFECT_QUAD_PARTICLES, GetActor(632));
            SetTaskFlags(local_2, 0, PARTICLE_TASK_PAUSED | PARTICLE_TASK_CONE_EDGE | PARTICLE_TASK_JITTER_ALONG_VELOCITY);
            SetTaskCone(0, local_2, 0, 1.0f);
            SetTaskParticleSpin(local_2, 0, 60.0f);
            Wait(3);
            ClearTaskFlags(local_2, -1, PARTICLE_TASK_PAUSED);
            Wait(5);
            SetTaskFlags(local_2, -1, PARTICLE_TASK_PAUSED);
            Wait(150);
            ReleaseActor(local_3);
            ReleaseActor(local_2);
        }
    }
    return;
}

orphan_00200(arg0) {
    var local_2, local_3, local_4;
    local_3 = AllocActor(ACTOR_TYPE_PARTICLE, arg0, 1 | HI);
    if (local_3) {
        local_4 = AllocAnimationNode(arg0, 9, 0);
        if (!local_4) {
            ReleaseActor(local_3);
            local_3 = 0;
        } else {
            SetAnimationTarget(local_4, local_3);
            AllocTaskAndApplySpawnTemplateInline1(local_3, 0, 256, PARTICLES_4);
            SetTaskSpeedSpread(local_3, 0, 0.05f);
            SetTaskSizeSpread(local_3, 0, 0.05f);
            ClearActorFlags(local_3, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
            SetActorFlags(local_3, ACTOR_FLAG_DYNAMIC);
        }
    }
    local_2 = local_3;
    return local_2;
}

attach_cloud_effect(arg0) {  // 00292
    var local_2, local_3, local_4;
    SpawnPositionedSfxEmitterActor(356, arg0, 0, -10.0f, 0, 30.0f);
    local_3 = AllocActor(ACTOR_TYPE_PARTICLE, arg0, 1 | HI);
    if (local_3) {
        local_4 = AllocAnimationNode(arg0, 9, 0);
        if (!local_4) {
            ReleaseActor(local_3);
            local_3 = 0;
        } else {
            SetAnimationTarget(local_4, local_3);
            AllocTaskAndApplySpawnTemplateInline1(local_3, 0, 256, CLOUD_EFFECT_PARTICLES);
            SetTaskSpeedSpread(local_3, 0, 0.05f);
            SetTaskSizeSpread(local_3, 0, 0.05f);
            ClearActorFlags(local_3, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
            SetActorFlags(local_3, ACTOR_FLAG_DYNAMIC);
        }
    }
    local_2 = local_3;
    return local_2;
}

orphan_00339(arg0, arg1, arg2, arg3) {
    var local_4;
    local_4 = InitExplosion(arg0, arg1, EXPLOSION_6, 0, -0.1f, 0);
    LinkAlphaFollower(arg1, arg2);
    return;
}

attach_timing_gimmick_effect(arg0) {  // 0035F
    var local_2, local_3, local_4, local_5, local_6;
    local_3 = AllocActor(ACTOR_TYPE_PARTICLE, arg0, 1 | HI);
    local_5 = AllocActor(ACTOR_TYPE_PARTICLE, arg0, 1 | HI);
    if (local_3 && local_5) {
        local_4 = AllocAnimationNode(arg0, 9, 0);
        local_6 = AllocAnimationNode(arg0, 9, 0);
        if (!(local_4 && local_6)) {
            ReleaseActor(local_3);
            ReleaseActor(local_5);
            local_3 = 0;
            local_5 = 0;
        } else {
            ClearActorFlags(local_3, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
            SetActorFlags(local_3, ACTOR_FLAG_DYNAMIC);
            SetAnimationTarget(local_4, local_3);
            SetAnimationPlacePoint(local_4, 0, 0.4f, 5.0f);
            SpawnQuadParticleTask(local_3, 2, 15, TIMING_GIMMICK_EFFECT_QUAD_PARTICLES_1, GetActor(27));
            SetTaskParticleSpin(local_3, 2, 60.0f);
            AllocTaskAndApplySpawnTemplateInline1(local_3, 3, 10, TIMING_GIMMICK_EFFECT_PARTICLES_2);
            SetTaskRadius(local_3, 3, 3.0f);
            SetTaskFlags(local_3, -1, PARTICLE_TASK_PAUSED);
            ClearActorFlags(local_5, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DYNAMIC);
            SetAnimationTarget(local_6, local_5);
            SetAnimationPlacePoint(local_6, 0, 0.5f, 5.0f);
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
    local_2 = local_3;
    return local_2;
}

pulse_timing_gimmick_effect(arg0, arg1) {  // 004ED
    var local_2;
    local_2 = FindNthChildOfType(arg0, ACTOR_TYPE_PARTICLE, 1);
    if (local_2) {
        ClearTaskFlags(local_2, 0, PARTICLE_TASK_PAUSED);
        Wait(arg1);
        SetTaskFlags(local_2, 0, PARTICLE_TASK_PAUSED);
    }
    return;
}

start_timing_gimmick_effect(arg0, arg1) {  // 00524
    var local_2, local_3;
    local_2 = FindNthChildOfType(arg0, ACTOR_TYPE_PARTICLE, 0);
    local_3 = FindNthChildOfType(arg0, ACTOR_TYPE_PARTICLE, 1);
    if (local_2) {
        ClearTaskFlags(local_2, -1, PARTICLE_TASK_PAUSED);
    }
    if (local_3) {
        ClearTaskFlags(local_3, 1, PARTICLE_TASK_PAUSED);
    }
    return;
}

stop_timing_gimmick_effect(arg0, arg1) {  // 00568
    var local_2, local_3;
    local_2 = FindNthChildOfType(arg0, ACTOR_TYPE_PARTICLE, 0);
    local_3 = FindNthChildOfType(arg0, ACTOR_TYPE_PARTICLE, 1);
    if (local_2) {
        SetTaskFlags(local_2, -1, PARTICLE_TASK_PAUSED);
    }
    if (local_3) {
        SetTaskFlags(local_3, 1, PARTICLE_TASK_PAUSED);
    }
    return;
}

orphan_005AC(arg0, arg1) {
    var local_2, local_3, local_4;
    local_3 = AllocActor(ACTOR_TYPE_PARTICLE, arg0, -1);
    if (local_3) {
        local_4 = AllocAnimationNode(arg0, 9, 0);
        SetAnimationPlacePoint(local_4, 0, 0.6f, -1.0f);
        if (!local_4) {
            ReleaseActor(local_3);
            local_3 = 0;
        } else {
            ClearActorFlags(local_3, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
            SetActorFlags(local_3, ACTOR_FLAG_DYNAMIC);
            SetAnimationTarget(local_4, local_3);
            SpawnQuadParticleTask(local_3, 0, 25, QUAD_PARTICLES_14, GetActor(638));
            SetTaskFlags(local_3, -1, PARTICLE_TASK_LOCAL_SPACE);
            Wait(30);
            SetTaskFlags(local_3, -1, PARTICLE_TASK_PAUSED);
            Wait(150);
            ReleaseActor(local_4);
            ReleaseActor(local_3);
        }
    }
    local_2 = local_3;
    return local_2;
}

attach_clod_effect(arg0) {  // 00670
    var local_2, local_3;
    local_3 = AllocActor(ACTOR_TYPE_PARTICLE, arg0, 1 | HI);
    if (local_3) {
        ClearActorFlags(local_3, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(local_3, ACTOR_FLAG_DYNAMIC);
        SpawnQuadParticleTask(local_3, 0, 30, CLOD_EFFECT_QUAD_PARTICLES, GetActor(28));
        SetTaskCone(0, local_3, 0, 0.7f);
        SetTaskParticleSpin(local_3, 0, 60.0f);
        SetTaskFlags(local_3, -1, PARTICLE_TASK_CONE_EDGE);
        SetTaskFlags(local_3, -1, PARTICLE_TASK_PAUSED);
    }
    local_2 = local_3;
    return local_2;
}

burst_clod_effect(arg0, arg1) {  // 006F7
    var local_2;
    local_2 = FindNthChildOfType(arg0, ACTOR_TYPE_PARTICLE, 0);
    SetActorFlags(local_2, ACTOR_FLAG_HIDDEN);
    ClearTaskFlags(local_2, -1, PARTICLE_TASK_PAUSED);
    Wait(3);
    ClearActorFlags(local_2, ACTOR_FLAG_HIDDEN);
    SetTaskFlags(local_2, -1, PARTICLE_TASK_PAUSED);
    return;
}

init_mystery_space_effect() {  // 0073E
    var local_2, local_3;
    local_3 = GetLevelEffectActor(0);
    if (local_3) {
        SetActorFlags(local_3, ACTOR_FLAG_DYNAMIC);
        AllocTaskAndApplySpawnTemplateInline1(local_3, 0, 2, MYSTERY_SPACE_EFFECT_PARTICLES_1);
        BuildParticlePool(local_3, 1, POOL_BUILD_RIBBON, MYSTERY_SPACE_EFFECT_RIBBON_POOL);
        AllocTaskAndApplySpawnTemplateInline1(local_3, 2, 2, MYSTERY_SPACE_EFFECT_PARTICLES_2);
        AllocTaskAndApplySpawnTemplate(local_3, 3, 10, MYSTERY_SPACE_EFFECT_PARTICLES_3, GetActor(27));
        SetTaskParticleSpin(local_3, 3, 60.0f);
        SetTaskFlags(local_3, 3, PARTICLE_TASK_JITTER_ALONG_VELOCITY);
        SetTaskFlags(local_3, -1, PARTICLE_TASK_PAUSED);
    }
    return local_2;
}

play_mystery_space_beam(arg0, arg1, arg2) {  // 007C5
    var local_2;
    if (arg0) {
        local_2 = AllocActor(ACTOR_TYPE_PARTICLE, arg0, -1);
        if (local_2) {
            ClearActorFlags(local_2, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
            SetActorPosFromExtraData(arg0, local_2, 0);
            if (arg1 == 1) {
                BuildParticlePool(local_2, 0, POOL_BUILD_WAVE, MYSTERY_SPACE_BEAM_WAVE_POOL_1M);
            } else {
                BuildParticlePool(local_2, 0, POOL_BUILD_WAVE, MYSTERY_SPACE_BEAM_WAVE_POOL_2M);
            }
            Wait(60);
            Wait(1);
            Wait(45);
            ReleaseActor(local_2);
        } else {
            Wait(45);
        }
    }
    return;
}

play_mystery_space_effect() {  // 00848
    var local_2;
    local_2 = GetLevelEffectActor(0);
    if (local_2) {
        ClearTaskFlags(local_2, -1, PARTICLE_TASK_PAUSED);
        Wait(1);
        SetTaskFlags(local_2, 0, PARTICLE_TASK_PAUSED);
        SetTaskFlags(local_2, 2, PARTICLE_TASK_PAUSED);
        SetTaskFlags(local_2, 3, PARTICLE_TASK_PAUSED);
        Wait(90);
        SetTaskFlags(local_2, -1, PARTICLE_TASK_PAUSED);
    }
    return;
}

orphan_008A5(arg0, arg1) {
    var local_2, local_3;
    local_2 = AllocActor(ACTOR_TYPE_PARTICLE, arg0, 1 | HI);
    if (local_2) {
        local_3 = AllocAnimationNode(arg0, 9, 0);
        if (!local_3) {
            ReleaseActor(local_2);
            local_2 = 0;
        } else {
            SetActorFlags(local_2, ACTOR_FLAG_DYNAMIC);
            ClearActorFlags(local_2, ACTOR_FLAG_HIDDEN);
            SetAnimationTarget(local_3, local_2);
            SetAnimationPlacePoint(local_3, 0, 1.2f, 0);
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
            ReleaseActor(local_3);
            ReleaseActor(local_2);
        }
    }
    return;
}

attach_gold_fly_effect(arg0) {  // 009BD
    var local_2, local_3, local_4;
    local_3 = AllocActor(ACTOR_TYPE_PARTICLE, arg0, 1 | HI);
    if (local_3) {
        local_4 = AllocAnimationNode(arg0, 9, 0);
        if (!local_4) {
            ReleaseActor(local_3);
            local_3 = 0;
        } else {
            SetActorFlags(local_3, ACTOR_FLAG_DYNAMIC);
            ClearActorFlags(local_3, ACTOR_FLAG_HIDDEN);
            SetAnimationTarget(local_4, local_3);
            SetAnimationPlacePoint(local_4, 0, 0, 0);
            SpawnQuadParticleTask(local_3, 0, 3, GOLD_FLY_EFFECT_QUAD_PARTICLES, GetActor(24));
            SetTaskDrawFlags(local_3, 0, 2);
            AllocTaskAndApplySpawnTemplateInline1(local_3, 1, 15, GOLD_FLY_EFFECT_PARTICLES_1);
            AllocTaskAndApplySpawnTemplateInline1(local_3, 2, 15, GOLD_FLY_EFFECT_PARTICLES_2);
            SetTaskColorSpread(local_3, 2, 1.0f, 1.0f, 1.0f, 0.54f);
        }
    }
    local_2 = local_3;
    return local_2;
}

attach_poison_fly_effect(arg0) {  // 00A85
    var local_2, local_3, local_4;
    local_3 = AllocActor(ACTOR_TYPE_PARTICLE, arg0, 1 | HI);
    if (local_3) {
        local_4 = AllocAnimationNode(arg0, 9, 0);
        if (!local_4) {
            ReleaseActor(local_3);
            local_3 = 0;
        } else {
            SetActorFlags(local_3, ACTOR_FLAG_DYNAMIC);
            ClearActorFlags(local_3, ACTOR_FLAG_HIDDEN);
            SetAnimationTarget(local_4, local_3);
            SetAnimationPlacePoint(local_4, 0, 0, 0);
            AllocTaskAndApplySpawnTemplateInline1(local_3, 0, 4, POISON_FLY_EFFECT_PARTICLES);
            SpawnQuadParticleTask(local_3, 1, 4, POISON_FLY_EFFECT_QUAD_PARTICLES, GetActor(639));
            SetTaskDrawFlags(local_3, 1, 2);
        }
    }
    local_2 = local_3;
    return local_2;
}

make_ufo_front_effect(arg0) {  // 00B29
    var local_2, local_3;
    local_3 = AllocActor(ACTOR_TYPE_PARTICLE, arg0, -1);
    if (local_3) {
        SetActorFlags(local_3, ACTOR_FLAG_DYNAMIC);
        ClearActorFlags(local_3, ACTOR_FLAG_HIDDEN);
        SpawnQuadParticleTask(local_3, 0, 10, UFO_FRONT_EFFECT_QUAD_PARTICLES, GetActor(631));
        SetTaskDrawFlags(local_3, 0, 2);
    }
    local_2 = local_3;
    return local_2;
}

orphan_00B83(arg0, arg1, arg2, arg3) {
    var local_2, local_3, local_4, local_5;
    local_5 = InitExplosion(arg0, arg2, EXPLOSION_35, 0, -0.5f, 0);
    LinkAlphaFollower(local_5, arg3);
    local_3 = AllocActor(ACTOR_TYPE_PARTICLE, arg0, -1);
    if (local_3) {
        local_4 = AllocAnimationNode(arg0, 9, 0);
        if (!local_4) {
            ReleaseActor(local_3);
            local_3 = 0;
        } else {
            SetActorFlags(local_3, ACTOR_FLAG_DYNAMIC);
            ClearActorFlags(local_3, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
            SetAnimationTarget(local_4, local_3);
            SetAnimationPlacePoint(local_4, 0.1f, 0.1f, 0.1f);
            SpawnQuadParticleTask(local_3, 2, 65, QUAD_PARTICLES_33, GetActor(638));
            SpawnAnimatedQuadParticleTask(local_3, 0, 60, QUAD_PARTICLES_32, GetActor(630));
            SetTaskFlags(local_3, -1, PARTICLE_TASK_PAUSED);
            SetTaskCone(0, local_3, 0, 5.0f);
            SetTaskFlags(local_3, 0, PARTICLE_TASK_LOCAL_SPACE);
            SetTaskCone(0, local_3, 2, 3.0f);
            SetTaskFlags(local_3, 2, PARTICLE_TASK_LOCAL_SPACE | PARTICLE_TASK_JITTER_ALONG_VELOCITY);
            Wait(3);
            ClearTaskFlags(local_3, -1, PARTICLE_TASK_PAUSED);
            ReleaseActor(local_4);
            Wait(15);
            Wait(30);
            SetTaskFlags(local_3, -1, PARTICLE_TASK_PAUSED);
            Wait(90);
            ReleaseActor(local_3);
        }
    }
    local_2 = local_3;
    return local_2;
}

orphan_00CD2(arg0, arg1) {
    var local_2, local_3;
    local_2 = AllocActor(ACTOR_TYPE_PARTICLE, arg0, 1 | HI);
    if (local_2) {
        local_3 = AllocAnimationNode(arg0, 9, 0);
        if (!local_3) {
            ReleaseActor(local_2);
            local_2 = 0;
        } else {
            SetActorFlags(local_2, ACTOR_FLAG_DYNAMIC);
            ClearActorFlags(local_2, ACTOR_FLAG_HIDDEN);
            SetAnimationTarget(local_3, local_2);
            SetAnimationPlacePoint(local_3, 0, 0, 0);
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
            ReleaseActor(local_3);
            ReleaseActor(local_2);
        }
    }
    return;
}

attach_launch_pad_effect(arg0) {  // 00DD3
    var local_2, local_3;
    local_3 = AllocActor(ACTOR_TYPE_PARTICLE, arg0, -1);
    if (local_3) {
        AllocTaskAndApplySpawnTemplateInline1(local_3, 0, 3, LAUNCH_PAD_EFFECT_PARTICLES);
        ClearActorFlags(local_3, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(local_3, ACTOR_FLAG_DYNAMIC);
        SetTaskParticleSpin(local_3, 0, 60.0f);
        PlaceActorAtOffset(local_3, arg0, 0, -0.2f, 0);
        SetTaskFlags(local_3, -1, PARTICLE_TASK_LOCAL_SPACE);
    }
    local_2 = local_3;
    return local_2;
}

play_meteor_crater_explosion(arg0, arg1, arg2) {  // 00E48
    var local_2, local_3, local_4;
    local_4 = InitExplosion(GetMeteorCraterMeteor(arg0), arg1, METEOR_CRATER_EXPLOSION, 0, 0.5f, 0);
    LinkAlphaFollower(local_4, arg2);
    local_2 = AllocActor(ACTOR_TYPE_PARTICLE, GetMeteorCraterMeteor(arg0), 1 | HI);
    if (local_2) {
        local_3 = AllocAnimationNode(GetMeteorCraterMeteor(arg0), 9, 0);
        if (!local_3) {
            ReleaseActor(local_2);
            local_2 = 0;
        } else {
            SetAnimationTarget(local_3, local_2);
            SetAnimationPlacePoint(local_3, 0, 0, 0);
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
            ReleaseActor(local_3);
            ReleaseActor(local_2);
        }
    }
    return;
}

play_meteor_crater_trail(arg0, arg1) {  // 00F79
    var local_2, local_3, local_4;
    if (arg0) {
        local_2 = AllocActor(ACTOR_TYPE_PARTICLE, arg0, -1);
        if (local_2) {
            ClearActorFlags(local_2, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
            local_3 = GetMeteorCraterMeteor(arg0);
            PlaceActorAtOffset(local_2, local_3, 0, 0.3f, 0);
            local_4 = GetMeteorCraterSize(arg0);
            if (local_4 == 1) {
                BuildParticlePool(local_2, 0, POOL_BUILD_WAVE, METEOR_CRATER_TRAIL_WAVE_POOL_1);
            } else {
                BuildParticlePool(local_2, 0, POOL_BUILD_WAVE, METEOR_CRATER_TRAIL_WAVE_POOL_2);
            }
            Wait(150);
            ReleaseActor(local_2);
        } else {
            Wait(60);
        }
    }
    return;
}

play_water_splash_particles(arg0, arg1) {  // 01009
    var local_2, local_3;
    local_2 = AllocActor(ACTOR_TYPE_PARTICLE, arg0, -1);
    if (local_2) {
        local_3 = AllocAnimationNode(arg0, 9, 0);
        if (!local_3) {
            ReleaseActor(local_2);
            local_2 = 0;
        } else {
            SetAnimationTarget(local_3, local_2);
            SetAnimationPlacePoint(local_3, 0, 0, 0.4f);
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
            ReleaseActor(local_3);
            ReleaseActor(local_2);
        }
    }
    return;
}

orphan_01108(arg0, arg1) {
    var local_2, local_3, local_4;
    local_3 = AllocActor(ACTOR_TYPE_PARTICLE, arg0, -1);
    if (local_3) {
        local_4 = AllocAnimationNode(arg0, 9, 0);
        if (!local_4) {
            ReleaseActor(local_3);
            local_3 = 0;
        } else {
            SetAnimationTarget(local_4, local_3);
            SetAnimationPlacePoint(local_4, 0, 0, 0);
            SetActorFlags(local_3, ACTOR_FLAG_DYNAMIC);
            ClearActorFlags(local_3, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
            SpawnQuadParticleTask(local_3, 0, 8, QUAD_PARTICLES_48, GetActor(638));
            SetTaskCone(0, local_3, 0, 1.2f);
            SetTaskFlags(local_3, 0, PARTICLE_TASK_LOCAL_SPACE | PARTICLE_TASK_JITTER_ALONG_VELOCITY);
            Wait(10);
            SetTaskFlags(local_3, -1, PARTICLE_TASK_PAUSED);
            Wait(120);
            ReleaseActor(local_4);
            ReleaseActor(local_3);
        }
    }
    return local_2;
}

init_random_fly(arg0) {  // 011D4
    var local_2, local_3;
    local_2 = GetActor(arg0);
    InitFly(arg0, FLY_KIND_RANDOM, Random() % 1);
    local_3 = GetFlyKind(local_2);
    if (local_3 == FLY_KIND_GOLD) {
        attach_gold_fly_effect(local_2);
    } else if (local_3 == FLY_KIND_POISON) {
        attach_poison_fly_effect(local_2);
    }
    return;
}

hide_child_effects(arg0) {  // 0121C
    var local_2, local_3;
    local_2 = 0;
    local_3 = FindNthChildOfType(arg0, ACTOR_TYPE_PARTICLE, local_2);
    while (local_3) {
        SetActorFlags(local_3, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        local_2 = local_2 + 1;
        local_3 = FindNthChildOfType(arg0, ACTOR_TYPE_PARTICLE, local_2);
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
    var local_2;
    ResetTimedEventPhaseLogs();
    AppendTimedEventPhase3(arg0 + 0, 30);
    AppendTimedEventPhase3(arg0 + 1, 30);
    AppendTimedEventPhase3(arg0 + 2, 30);
    AppendTimedEventPhase3(arg0 + 0, 1);
    local_2 = arg0 + 3 - 1;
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
    var local_2;
    ResetTimedEventLogSet();
    AppendTimedEventLog0(arg0 + 0, 12);
    AppendTimedEventLog0(arg0 + 1, 12);
    AppendTimedEventLog0(arg0 + 2, 12);
    AppendTimedEventLog0(arg0 + 3, 8);
    local_2 = arg0 + 4 - 1;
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
    var local_2;
    local_2 = FindNthChildOfType(arg0, ACTOR_TYPE_PARTICLE, 0);
    ClearTaskFlags(local_2, -1, PARTICLE_TASK_PAUSED);
    Wait(arg1);
    ClearActorFlags(GetActor(175), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetTaskFlags(local_2, -1, PARTICLE_TASK_PAUSED);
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
    var local_2;
    local_2 = LevelMode();
    if (local_2 == 0 || local_2 == 1) {
        SetGimmickSeenBits(0, 1 << arg0);
        if (GetGimmickSeenBits(0) & 1 << 0 && GetGimmickSeenBits(0) & 1 << 1) {
            UnlockBottleCap(29);
        }
    }
    return;
}

mark_tiny_tee_seen(arg0) {  // 01844
    var local_2;
    local_2 = LevelMode();
    if (local_2 == 0 || local_2 == 1) {
        SetGimmickSeenBits(1, 1 << arg0);
        if (GetGimmickSeenBits(1) & 1 << 0 && GetGimmickSeenBits(1) & 1 << 1 && GetGimmickSeenBits(1) & 1 << 2) {
            UnlockBottleCap(25);
        }
    }
    return;
}

mark_salamander_seen(arg0) {  // 018A5
    var local_2;
    local_2 = LevelMode();
    if (local_2 == 0 || local_2 == 1) {
        SetGimmickSeenBits(2, 1 << arg0);
        if (GetGimmickSeenBits(2) & 1 << 0 && GetGimmickSeenBits(2) & 1 << 1 && GetGimmickSeenBits(2) & 1 << 2 && GetGimmickSeenBits(2) & 1 << 3) {
            UnlockBottleCap(23);
        }
    }
    return;
}

mark_black_hole_seen(arg0) {  // 01915
    var local_2;
    local_2 = LevelMode();
    if (local_2 == 0 || local_2 == 1) {
        SetGimmickSeenBits(3, 1 << arg0);
        if (GetGimmickSeenBits(3) == 15) {
            UnlockBottleCap(27);
        }
    }
    return;
}

mark_frog_launcher_seen(arg0) {  // 01955
    var local_2;
    local_2 = LevelMode();
    if (local_2 == 0 || local_2 == 1) {
        SetGimmickSeenBits(4, 1 << arg0);
        if (GetGimmickSeenBits(4) == 511) {
            UnlockBottleCap(22);
        }
    }
    return;
}

mark_blizzard_monster_seen(arg0) {  // 01995
    var local_2;
    local_2 = LevelMode();
    if (local_2 == 0 || local_2 == 1) {
        SetGimmickSeenBits(5, 1 << arg0);
        if (GetGimmickSeenBits(5) == 7) {
            UnlockBottleCap(24);
        }
    }
    return;
}

mark_chomp_seen(arg0) {  // 019D5
    var local_2;
    local_2 = LevelMode();
    if (local_2 == 0 || local_2 == 1) {
        SetGimmickSeenBits(6, 1 << arg0);
        if (GetGimmickSeenBits(6) == 255) {
            UnlockBottleCap(26);
        }
    }
    return;
}

mark_woolly_seen(arg0) {  // 01A15
    var local_2;
    local_2 = LevelMode();
    if (local_2 == 0 || local_2 == 1) {
        SetGimmickSeenBits(7, 1 << arg0);
        if (GetGimmickSeenBits(7) == 15) {
            UnlockBottleCap(28);
        }
    }
    return;
}

mark_frozo_seen(arg0) {  // 01A55
    var local_2;
    local_2 = LevelMode();
    if (local_2 == 0 || local_2 == 1) {
        SetGimmickSeenBits(8, 1 << arg0);
        if (GetGimmickSeenBits(8) == 3) {
            UnlockBottleCap(36);
        }
    }
    return;
}

mark_bomb_seen(arg0) {  // 01A95
    var local_2;
    local_2 = LevelMode();
    if (local_2 == 0 || local_2 == 1) {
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
    var local_2;
    local_2 = LevelMode();
    if (local_2 == 0 || local_2 == 1) {
        SetGimmickSeenBits(10, 1 << arg0);
        if (GetGimmickSeenBits(10) == 3) {
            UnlockBottleCap(21);
        }
    }
    return;
}

mark_flying_whale_seen(arg0) {  // 01B94
    var local_2;
    local_2 = LevelMode();
    if (local_2 == 0 || local_2 == 1) {
        SetGimmickSeenBits(11, 1 << arg0);
        if (GetGimmickSeenBits(11) == 15) {
            UnlockBottleCap(37);
        }
    }
    return;
}

mark_smushy_seen(arg0) {  // 01BD4
    var local_2;
    local_2 = LevelMode();
    if (local_2 == 0 || local_2 == 1) {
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
    var local_2;
    local_2 = LevelMode();
    if (local_2 == 0 || local_2 == 1) {
        SetGimmickSeenBits(13, 1 << arg0);
        if (GetGimmickSeenBits(13) == 3) {
            UnlockBottleCap(39);
        }
    }
    return;
}

mark_bubble_ghost_seen(arg0) {  // 01C80
    var local_2;
    local_2 = LevelMode();
    if (local_2 == 0 || local_2 == 1) {
        SetGimmickSeenBits(14, 1 << arg0);
        if (GetGimmickSeenBits(14) == 127) {
            UnlockBottleCap(31);
        }
    }
    return;
}

mark_bubble_tower_seen(arg0) {  // 01CC0
    var local_2;
    local_2 = LevelMode();
    if (local_2 == 0 || local_2 == 1) {
        SetGimmickSeenBits(15, 1 << arg0);
        if (GetGimmickSeenBits(15) == 15) {
            UnlockBottleCap(34);
        }
    }
    return;
}

mark_cloud_seen(arg0) {  // 01D00
    var local_2;
    local_2 = LevelMode();
    if (local_2 == 0 || local_2 == 1) {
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
    var local_2, local_3, local_4, local_5, local_6, local_7, local_8, local_9, local_10, local_11, local_12;
    SetActorFlags(arg0, ACTOR_FLAG_DISABLED);
    local_4 = GetActor(7);
    local_11 = FindNthChildOfType(local_4, ACTOR_TYPE_PARTICLE, 1);
    if (local_11) {
        SetActorFlags(local_11, ACTOR_FLAG_HIDDEN);
    }
    EnterLevelCameraPhase();
    SetMusicStreamVolumeRamp(62, 500);
    PlayUISound(336);
    Wait(10);
    local_12 = GetActivePlayer();
    while (SubState() == 6) {
        Wait(1);
        local_3 = PhaseStep();
        switch (local_3) {
        case 2:
            ActivateView(1);
            SetCameraMode(0);
            SetCameraFollowTarget(local_4, 0);
            PlaceFollowViewEye(0, 5.0f, 4.0f);
            RefreshCameraLookAt();
            StartSceneLightFade(0, 1.0f, 0.2f, 0.01f);
            StartSceneLightFade(1, 1.0f, 0.2f, 0.01f);
            StartSceneLightFade(2, 1.0f, 0.2f, 0.01f);
            local_5 = AllocActor(ACTOR_TYPE_PARTICLE, local_4, -1);
            local_6 = AllocAnimationNode(local_4, 11, 0);
            ClearActorFlags(local_5, ACTOR_FLAG_HIDDEN);
            SetAnimationTarget(local_6, local_5);
            SetAnimationPlacePoint(local_6, 0, 1.0f, 0);
            SetAnimationPlaceRotation(local_6, 1, 0);
            BuildParticlePool(local_5, 1, POOL_BUILD_TRAIL, TRAIL_POOL_49);
            SetTaskFlags(local_5, 1, PARTICLE_TASK_LOCAL_SPACE);
            Wait(5);
            local_7 = AllocActor(ACTOR_TYPE_PARTICLE, local_4, -1);
            local_8 = AllocAnimationNode(local_4, 11, 0);
            ClearActorFlags(local_7, ACTOR_FLAG_HIDDEN);
            SetAnimationTarget(local_8, local_7);
            SetAnimationPlacePoint(local_8, 0, -1.3f, 0);
            SetAnimationPlaceRotation(local_8, 1, 0);
            BuildParticlePool(local_7, 0, POOL_BUILD_WAVE, WAVE_POOL_51);
            BuildParticlePool(local_7, 1, POOL_BUILD_WAVE, WAVE_POOL_52);
            BuildParticlePool(local_7, 2, POOL_BUILD_WAVE, WAVE_POOL_53);
            Wait(5);
            if (ActivePlayerStrokeIndex() == 0) {
                PlayUISound(371);
            } else {
                PlayUISound(370);
            }
            Wait(15);
            SetTaskFlags(local_5, 1, PARTICLE_TASK_PAUSED);
            Wait(40);
            local_9 = AllocActor(ACTOR_TYPE_PARTICLE, local_4, -1);
            local_10 = AllocAnimationNode(local_4, 11, 0);
            ClearActorFlags(local_9, ACTOR_FLAG_HIDDEN);
            SetAnimationTarget(local_10, local_9);
            SetAnimationPlacePoint(local_10, 0, 1.0f, 0);
            SetAnimationPlaceRotation(local_10, 1, 0);
            AllocTaskAndApplySpawnTemplateInlineQuantized1(local_9, 1, 150, PACKED_PARTICLES_56, 19);
            Wait(5);
            BuildParticlePool(local_9, 0, POOL_BUILD_RIBBON, RIBBON_POOL_54);
            BuildParticlePool(local_5, 2, POOL_BUILD_RIBBON, RIBBON_POOL_50);
            SetTaskFlags(local_5, 2, PARTICLE_TASK_LOCAL_SPACE);
            Wait(5);
            AllocTaskAndApplySpawnTemplateInline1(local_5, 3, 2, PARTICLES_55);
            Wait(5);
            SetTaskFlags(local_5, 3, PARTICLE_TASK_PAUSED);
            Wait(15);
            SetTaskFlags(local_9, 1, PARTICLE_TASK_PAUSED);
            Wait(10);
            SetTaskFlags(local_9, -1, PARTICLE_TASK_PAUSED);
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
            sub_05377();
            SetMusicStreamVolumeRamp(127, 500);
            EnterLevelNextTurnPhase();
            break;
        }
    }
    ReleaseActor(local_5);
    ReleaseActor(local_6);
    ReleaseActor(local_7);
    ReleaseActor(local_8);
    ReleaseActor(local_9);
    ReleaseActor(local_10);
    ClearActorFlags(local_11, ACTOR_FLAG_HIDDEN);
    ClearActorFlags(arg0, ACTOR_FLAG_DISABLED);
    return;
}

sub_02185() {
    var local_2, local_4, local_5, local_6;
    local_2 = AimZone();
    if (local_2 > 0) {
        local_4 = GetActor(7);
        RelinkActorPoolNode(local_4, 0);
        PlaceActorAtAimTarget(local_4, 0, 1.0f, 0);
        local_5 = AllocActor(ACTOR_TYPE_PARTICLE, local_4, -1);
        if (local_5) {
            AllocTaskAndApplySpawnTemplateInlineQuantized1(local_5, 0, 64, PACKED_PARTICLES_59, 9);
            SetTaskFlags(local_5, 0, PARTICLE_TASK_LOCAL_SPACE | PARTICLE_TASK_CONE_EDGE);
            FillBurstPoolFromShape(local_5, 0, GetActor(9));
            ClearActorFlags(local_5, ACTOR_FLAG_HIDDEN);
            local_6 = AllocAnimationNode(local_4, 11, 0);
            SetAnimationTarget(local_6, local_5);
            SetAnimationPlacePoint(local_6, 0, 1.0f, 0);
            SetAnimationPlaceRotation(local_6, 1, 0);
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
    var local_2, local_3;
    local_2 = ScoreComboEvent(COMBO_SCORE_FLY_EATEN, arg1);
    local_3 = SpawnNumberPopup(0, 2, 0, local_2, arg0);
    SetNumberPopupMode(local_3, 1, 3.0f, 0);
    AddToScore(local_2);
    return;
}

score_combo_3(arg0) {  // 0231D
    var local_2, local_3, local_4;
    local_4 = ActiveFrog();
    local_2 = ScoreComboEvent(3, arg0);
    local_3 = SpawnNumberPopup(0, 2, 0, local_2, local_4);
    SetNumberPopupMode(local_3, 1, 3.0f, 0);
    SetActorPos(local_3, 0, 0.5f, 0);
    AddToScore(local_2);
    return;
}

score_combo_5(arg0) {  // 02376
    var local_2, local_3, local_4;
    local_4 = ActiveFrog();
    local_2 = ScoreComboEvent(5, arg0);
    local_3 = SpawnNumberPopup(0, 2, 0, local_2, local_4);
    SetNumberPopupMode(local_3, 1, 3.0f, 0);
    SetActorPos(local_3, 0, 0.5f, 0);
    AddToScore(local_2);
    return;
}

score_combo_21(arg0, arg1) {  // 023CF
    var local_2, local_3;
    local_2 = ScoreComboEvent(21, arg1);
    local_3 = SpawnNumberPopup(0, 2, 0, local_2, arg0);
    SetNumberPopupMode(local_3, 1, 3.0f, 0);
    SetActorPos(local_3, 0, 1.5f, 0);
    AddToScore(local_2);
    return;
}

score_frog_teleporter(arg0, arg1) {  // 0241A
    var local_2, local_3;
    local_2 = ScoreComboEvent(COMBO_SCORE_FROG_TELEPORTER, arg1);
    local_3 = SpawnNumberPopup(0, 2, 0, local_2, arg0);
    SetNumberPopupMode(local_3, 1, 3.0f, 0);
    SetActorPos(local_3, 0, 0.5f, 0);
    AddToScore(local_2);
    return;
}

score_wiggle_escape_1(arg0, arg1) {  // 02465
    var local_2, local_3;
    local_2 = ScoreComboEvent(COMBO_SCORE_WIGGLE_ESCAPE, arg1);
    local_3 = SpawnNumberPopup(0, 2, 0, local_2, arg0);
    SetNumberPopupMode(local_3, 1, 3.0f, 0);
    SetActorPos(local_3, 0, 1.0f, 0);
    AddToScore(local_2);
    return;
}

score_combo_19_1(arg0) {  // 024B0
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(19, arg0);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 3.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToScore(local_3);
    return;
}

score_combo_18(arg0) {  // 02509
    var local_2, local_3, local_4;
    local_4 = ActiveFrog();
    local_2 = ScoreComboEvent(18, arg0);
    local_3 = SpawnNumberPopup(0, 2, 0, local_2, local_4);
    SetNumberPopupMode(local_3, 1, 3.0f, 0);
    SetActorPos(local_3, 0, 1.0f, 0);
    AddToScore(local_2);
    return;
}

score_combo_39(arg0) {  // 02562
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(39, arg0);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 3.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToScore(local_3);
    return;
}

score_wiggle_escape_2(arg0) {  // 025BB
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(COMBO_SCORE_WIGGLE_ESCAPE, arg0);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 3.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToScore(local_3);
    return;
}

score_combo_27(arg0) {  // 02614
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(27, arg0);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 3.0f, 0);
    SetActorPos(local_4, 0, 2.5f, 0);
    AddToScore(local_3);
    return;
}

score_combo_6(arg0) {  // 0266D
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(6, arg0);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 3.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToScore(local_3);
    return;
}

score_combo_19_2(arg0) {  // 026C6
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(19, arg0);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 3.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToScore(local_3);
    return;
}

score_combo_20(arg0) {  // 0271F
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(20, arg0);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 3.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToScore(local_3);
    return;
}

score_combo_26(arg0) {  // 02778
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(26, arg0);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 3.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToScore(local_3);
    return;
}

score_combo_29(arg0) {  // 027D1
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(29, arg0);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 3.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToScore(local_3);
    return;
}

score_wall_splat(arg0, arg1) {  // 0282A
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(COMBO_SCORE_WALL_SPLAT, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 3.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToScore(local_3);
    return;
}

score_combo_44(arg0) {  // 02883
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(44, arg0);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 3.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToScore(local_3);
    return;
}

score_swim_second(arg0, arg1) {  // 028DC
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(COMBO_SCORE_SWIM_SECOND, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 2.0f, 0);
    SetActorPos(local_4, 0, 0.5f, 0);
    AddToScore(local_3);
    return;
}

score_dino_bird_ride(arg0) {  // 02935
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(COMBO_SCORE_DINO_BIRD_RIDE, arg0);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 1.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToScore(local_3);
    return;
}

score_flying_whale_second(arg0) {  // 0298E
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(COMBO_SCORE_FLYING_WHALE_SECOND, arg0);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 1.0f, 0);
    SetActorPos(local_4, 0, 2.0f, 0);
    AddToScore(local_3);
    return;
}

score_salamander_second(arg0) {  // 029E7
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(COMBO_SCORE_SALAMANDER_SECOND, arg0);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 1.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToScore(local_3);
    return;
}

score_conveyor_second(arg0) {  // 02A40
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(COMBO_SCORE_CONVEYOR_SECOND, arg0);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 1.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToScore(local_3);
    return;
}

score_tube_ride_second(arg0, arg1) {  // 02A99
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(COMBO_SCORE_TUBE_RIDE_SECOND, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 1.0f, 0);
    SetActorPos(local_4, 0, 2.0f, 0);
    AddToScore(local_3);
    return;
}

score_ice_conveyor_second(arg0) {  // 02AF2
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(COMBO_SCORE_ICE_CONVEYOR_SECOND, arg0);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 1.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToScore(local_3);
    return;
}

score_combo_38(arg0) {  // 02B4B
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(38, arg0);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 3.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToScore(local_3);
    return;
}

score_combo_22(arg0) {  // 02BA4
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(22, arg0);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 3.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToScore(local_3);
    return;
}

score_combo_45(arg0) {  // 02BFD
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(45, arg0);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 3.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToScore(local_3);
    return;
}

score_combo_8(arg0) {  // 02C56
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(8, arg0);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 1.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToScore(local_3);
    return;
}

score_combo_30(arg0) {  // 02CAF
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(30, arg0);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 1.5f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToScore(local_3);
    return;
}

score_combo_14(arg0) {  // 02D08
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(14, arg0);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 2.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToScore(local_3);
    return;
}

score_combo_34(arg0, arg1) {  // 02D61
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(34, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, arg0);
    SetNumberPopupMode(local_4, 1, 2.0f, 0);
    SetActorPos(local_4, 0, 1.0f, -1.0f);
    AddToScore(local_3);
    return;
}

score_combo_35(arg0, arg1) {  // 02DBC
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(35, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, arg0);
    SetNumberPopupMode(local_4, 1, 2.0f, 0);
    SetActorPos(local_4, 0, 1.0f, -1.0f);
    AddToScore(local_3);
    return;
}

score_combo_36_1(arg0, arg1) {  // 02E17
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(36, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, arg0);
    SetNumberPopupMode(local_4, 1, 2.0f, 0);
    SetActorPos(local_4, 0, 1.0f, -1.0f);
    AddToScore(local_3);
    return;
}

score_combo_36_2(arg0) {  // 02E72
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(36, arg0);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 2.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToScore(local_3);
    return;
}

score_mystery_space(arg0, arg1) {  // 02ECB
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(COMBO_SCORE_MYSTERY_SPACE, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, arg0);
    SetNumberPopupMode(local_4, 1, 3.0f, 0);
    SetActorPos(local_4, 0, 0.8f, -0.5f);
    AddToScore(local_3);
    return;
}

score_shot_lost(arg0, arg1) {  // 02F26
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(COMBO_SCORE_SHOT_LOST, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 1.0f, 0);
    SetActorPos(local_4, 0, 0.5f, 0);
    AddToScore(local_3);
    return;
}

score_combo_25_without_popup(arg0) {  // 02F7F
    var local_2;
    local_2 = ScoreComboEvent(25, arg0);
    AddToScore(local_2);
    return;
}

score_combo_23(arg0, arg1) {  // 02F98
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(23, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 3.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToScore(local_3);
    return;
}

score_combo_24_1(arg0) {  // 02FF1
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(24, arg0);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 3.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToScore(local_3);
    return;
}

score_combo_24_2(arg0, arg1) {  // 0304A
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(24, 1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 3.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToScore(local_3);
    return;
}

goal_scooter_very_happy_reaction(arg0, arg1) {  // 030A3
    PlayUISound(arg1 + 196);
    Wait(13);
    SetShapePrimitiveTexture(arg0, 5, 0, 2);
    Wait(68);
    SetShapePrimitiveTexture(arg0, 5, 0, 1);
    end_event();
    return;
}

goal_scooter_happy_reaction(arg0, arg1) {  // 030DC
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

goal_scooter_good_reaction(arg0, arg1) {  // 0312A
    PlayUISound(arg1 + 198);
    Wait(23);
    SetShapePrimitiveTexture(arg0, 5, 0, 3);
    Wait(35);
    SetShapePrimitiveTexture(arg0, 5, 0, 1);
    end_event();
    return;
}

goal_scooter_bad_reaction(arg0, arg1) {  // 03163
    PlayUISound(arg1 + 199);
    Wait(6);
    SetShapePrimitiveTexture(arg0, 5, 0, 4);
    Wait(129);
    end_event();
    return;
}

goal_scooter_very_bad_reaction(arg0, arg1) {  // 0318E
    PlayUISound(arg1 + 200);
    Wait(7);
    SetShapePrimitiveTexture(arg0, 5, 0, 5);
    Wait(139);
    end_event();
    return;
}

goal_pan_pan_1_very_happy_reaction(arg0, arg1) {  // 031B9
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

goal_pan_pan_1_happy_reaction(arg0, arg1) {  // 03246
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

goal_pan_pan_1_good_reaction(arg0, arg1) {  // 032D3
    PlayUISound(arg1 + 175);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 5, 1, 5);
    Wait(18);
    SetShapePrimitiveTexture(arg0, 5, 1, 1);
    end_event();
    return;
}

goal_pan_pan_1_bad_reaction(arg0, arg1) {  // 0330C
    PlayUISound(arg1 + 176);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 5, 1, 7);
    Wait(44);
    SetShapePrimitiveTexture(arg0, 5, 1, 8);
    Wait(34);
    end_event();
    return;
}

goal_pan_pan_2_very_happy_reaction(arg0, arg1) {  // 0334C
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

goal_pan_pan_2_happy_reaction(arg0, arg1) {  // 033D9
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

goal_pan_pan_2_good_reaction(arg0, arg1) {  // 03466
    PlayUISound(arg1 + 175);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 3, 0, 5);
    Wait(18);
    SetShapePrimitiveTexture(arg0, 3, 0, 1);
    end_event();
    return;
}

goal_pan_pan_2_bad_reaction(arg0, arg1) {  // 0349F
    PlayUISound(arg1 + 176);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    Wait(44);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(34);
    end_event();
    return;
}

goal_picwick_very_happy_reaction(arg0, arg1) {  // 034DF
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

goal_picwick_happy_reaction(arg0, arg1) {  // 03542
    PlayUISound(arg1 + 183);
    Wait(3);
    SetShapePrimitiveTexture(arg0, 5, 0, 2);
    Wait(51);
    SetShapePrimitiveTexture(arg0, 5, 0, 0);
    end_event();
    return;
}

goal_picwick_good_reaction(arg0, arg1) {  // 0357B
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

goal_picwick_bad_reaction(arg0, arg1) {  // 035DE
    PlayUISound(arg1 + 185);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 5, 0, 4);
    Wait(19);
    SetShapePrimitiveTexture(arg0, 5, 0, 5);
    Wait(17);
    end_event();
    return;
}

goal_lunk_1_very_happy_reaction(arg0, arg1) {  // 0361E
    PlayUISound(arg1 + 135);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(52);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

goal_lunk_1_happy_reaction(arg0, arg1) {  // 03657
    PlayUISound(arg1 + 136);
    Wait(15);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(44);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

goal_lunk_1_good_reaction(arg0, arg1) {  // 03690
    PlayUISound(arg1 + 137);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

goal_lunk_1_bad_reaction(arg0, arg1) {  // 036C9
    PlayUISound(arg1 + 138);
    Wait(26);
    SetShapePrimitiveTexture(arg0, 0, 0, 3);
    end_event();
    return;
}

goal_lunk_2_very_happy_reaction(arg0, arg1) {  // 036ED
    PlayUISound(arg1 + 135);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(52);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

goal_lunk_2_happy_reaction(arg0, arg1) {  // 03726
    PlayUISound(arg1 + 136);
    Wait(15);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(44);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

goal_lunk_2_good_reaction(arg0, arg1) {  // 0375F
    PlayUISound(arg1 + 137);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

goal_lunk_2_bad_reaction(arg0, arg1) {  // 03798
    PlayUISound(arg1 + 138);
    Wait(26);
    SetShapePrimitiveTexture(arg0, 0, 0, 3);
    end_event();
    return;
}

goal_tippi_1_very_happy_reaction(arg0, arg1) {  // 037BC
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

goal_tippi_1_happy_reaction(arg0, arg1) {  // 0381F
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

goal_tippi_1_good_reaction(arg0, arg1) {  // 0386D
    PlayUISound(arg1 + 165);
    SetShapePrimitiveTexture(arg0, 2, 0, 7);
    Wait(32);
    SetShapePrimitiveTexture(arg0, 2, 0, 13);
    Wait(31);
    SetShapePrimitiveTexture(arg0, 2, 0, 1);
    end_event();
    return;
}

goal_tippi_1_bad_reaction(arg0, arg1) {  // 038B4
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

goal_tippi_2_very_happy_reaction(arg0, arg1) {  // 03902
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

goal_tippi_2_happy_reaction(arg0, arg1) {  // 03965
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

goal_tippi_2_good_reaction(arg0, arg1) {  // 039B3
    PlayUISound(arg1 + 165);
    SetShapePrimitiveTexture(arg0, 2, 0, 7);
    Wait(32);
    SetShapePrimitiveTexture(arg0, 2, 0, 13);
    Wait(31);
    SetShapePrimitiveTexture(arg0, 2, 0, 1);
    end_event();
    return;
}

goal_tippi_2_bad_reaction(arg0, arg1) {  // 039FA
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

goal_sluggy_very_happy_reaction(arg0, arg1) {  // 03A48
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

goal_sluggy_happy_reaction(arg0, arg1) {  // 03A9D
    PlayUISound(arg1 + 85);
    end_event();
    return;
}

goal_sluggy_good_reaction(arg0, arg1) {  // 03AAC
    PlayUISound(arg1 + 86);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 3, 1, 1);
    Wait(10);
    SetShapePrimitiveTexture(arg0, 3, 1, 0);
    end_event();
    return;
}

goal_sluggy_bad_reaction(arg0, arg1) {  // 03AE5
    PlayUISound(arg1 + 87);
    Wait(19);
    SetShapePrimitiveTexture(arg0, 3, 1, 1);
    Wait(111);
    SetShapePrimitiveTexture(arg0, 3, 1, 0);
    end_event();
    return;
}

goal_pappy_very_happy_reaction(arg0, arg1) {  // 03B1E
    PlayUISound(arg1 + 154);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(50);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

goal_pappy_happy_reaction(arg0, arg1) {  // 03B57
    PlayUISound(arg1 + 155);
    Wait(6);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

goal_pappy_good_reaction(arg0, arg1) {  // 03B90
    PlayUISound(arg1 + 156);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

goal_pappy_bad_reaction(arg0, arg1) {  // 03BC9
    PlayUISound(arg1 + 157);
    Wait(25);
    SetActorShapeHidden(arg0, 6, 1);
    Wait(50);
    SetActorShapeHidden(arg0, 6, 0);
    end_event();
    return;
}

goal_pepe_pappy_papoo_very_happy_reaction(arg0, arg1) {  // 03BFE
    StartSfx(arg1 + 145, 90);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(50);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

goal_pepe_pappy_papoo_happy_reaction(arg0, arg1) {  // 03C3A
    StartSfx(arg1 + 146, 90);
    Wait(6);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

goal_pepe_pappy_papoo_good_reaction(arg0, arg1) {  // 03C76
    StartSfx(arg1 + 147, 90);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

goal_pepe_pappy_papoo_bad_reaction(arg0, arg1) {  // 03CB2
    StartSfx(arg1 + 148, 90);
    Wait(25);
    SetActorShapeHidden(arg0, 6, 1);
    Wait(45);
    SetActorShapeHidden(arg0, 6, 0);
    end_event();
    return;
}

goal_pepe_pappy_papoo_very_happy_reaction_models_2_3(arg0, arg1) {  // 03CEA
    Wait(1);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(50);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

goal_pepe_pappy_papoo_happy_reaction_models_2_3(arg0, arg1) {  // 03D19
    Wait(6);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

goal_pepe_pappy_papoo_good_reaction_models_2_3(arg0, arg1) {  // 03D48
    Wait(5);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

goal_pepe_pappy_papoo_bad_reaction_models_2_3(arg0, arg1) {  // 03D77
    Wait(25);
    SetActorShapeHidden(arg0, 6, 1);
    Wait(45);
    SetActorShapeHidden(arg0, 6, 0);
    end_event();
    return;
}

goal_gumbah_goo_very_happy_reaction(arg0, arg1) {  // 03DA2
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

goal_gumbah_goo_happy_reaction(arg0, arg1) {  // 03E05
    PlayUISound(arg1 + 94);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 0, 0, 7);
    Wait(15);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

goal_gumbah_goo_good_reaction(arg0, arg1) {  // 03E3E
    PlayUISound(arg1 + 95);
    Wait(4);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    Wait(45);
    SetShapePrimitiveTexture(arg0, 0, 0, 0);
    end_event();
    return;
}

goal_gumbah_goo_bad_reaction(arg0, arg1) {  // 03E77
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

goal_king_hippity_hop_very_happy_reaction(arg0, arg1) {  // 03EC5
    PlayUISound(arg1 + 12);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 3, 0, 2);
    Wait(135);
    end_event();
    return;
}

goal_king_hippity_hop_happy_reaction(arg0, arg1) {  // 03EF0
    PlayUISound(arg1 + 13);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 3, 0, 3);
    Wait(151);
    end_event();
    return;
}

goal_king_hippity_hop_good_reaction(arg0, arg1) {  // 03F1B
    PlayUISound(arg1 + 14);
    Wait(24);
    SetShapePrimitiveTexture(arg0, 3, 0, 4);
    Wait(111);
    end_event();
    return;
}

goal_king_hippity_hop_bad_reaction(arg0, arg1) {  // 03F46
    PlayUISound(arg1 + 15);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 3, 0, 5);
    Wait(474);
    end_event();
    return;
}

goal_captain_oinka_very_happy_reaction(arg0, arg1) {  // 03F71
    PlayUISound(arg1 + 4);
    Wait(6);
    SetShapePrimitiveTexture(arg0, 0, 0, 3);
    Wait(59);
    SetShapePrimitiveTexture(arg0, 0, 0, 4);
    Wait(80);
    end_event();
    return;
}

goal_captain_oinka_happy_reaction(arg0, arg1) {  // 03FB1
    PlayUISound(arg1 + 5);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 0, 0, 4);
    Wait(145);
    end_event();
    return;
}

goal_captain_oinka_good_reaction(arg0, arg1) {  // 03FDC
    PlayUISound(arg1 + 6);
    Wait(11);
    SetShapePrimitiveTexture(arg0, 0, 0, 4);
    Wait(168);
    end_event();
    return;
}

goal_captain_oinka_bad_reaction(arg0, arg1) {  // 04007
    PlayUISound(arg1 + 7);
    Wait(6);
    SetShapePrimitiveTexture(arg0, 0, 0, 3);
    Wait(157);
    SetShapePrimitiveTexture(arg0, 0, 0, 6);
    Wait(162);
    end_event();
    return;
}

scooter_blink_loop(arg0, arg1) {  // 04047
    var local_2;
L04049:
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
    goto L04049;
}

/* unreachable:
  04097  0x0020  OpRestoreFrame
  04098  0x0018  OpReturn
*/

results_scooter_very_happy_reaction(arg0, arg1) {  // 04099
    PlayUISound(arg1 + 196);
    Wait(13);
    SetShapePrimitiveTexture(arg0, 5, 0, 2);
    Wait(68);
    SetShapePrimitiveTexture(arg0, 5, 0, 1);
    end_event();
    return;
}

results_scooter_happy_reaction(arg0, arg1) {  // 040D2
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

results_scooter_good_reaction(arg0, arg1) {  // 04120
    PlayUISound(arg1 + 198);
    Wait(23);
    SetShapePrimitiveTexture(arg0, 5, 0, 3);
    Wait(35);
    SetShapePrimitiveTexture(arg0, 5, 0, 1);
    end_event();
    return;
}

results_scooter_bad_reaction(arg0, arg1) {  // 04159
    PlayUISound(arg1 + 199);
    Wait(6);
    SetShapePrimitiveTexture(arg0, 5, 0, 4);
    Wait(129);
    SetShapePrimitiveTexture(arg0, 5, 0, 1);
    end_event();
    return;
}

results_scooter_very_bad_reaction(arg0, arg1) {  // 04192
    PlayUISound(arg1 + 199);
    Wait(7);
    SetShapePrimitiveTexture(arg0, 5, 0, 5);
    Wait(139);
    SetShapePrimitiveTexture(arg0, 5, 0, 1);
    end_event();
    return;
}

results_pan_pan_1_very_happy_reaction(arg0, arg1) {  // 041CB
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

results_pan_pan_1_happy_reaction(arg0, arg1) {  // 04258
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

results_pan_pan_1_good_reaction(arg0, arg1) {  // 042E5
    PlayUISound(arg1 + 175);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 5, 1, 5);
    Wait(18);
    SetShapePrimitiveTexture(arg0, 5, 1, 1);
    end_event();
    return;
}

results_pan_pan_1_bad_reaction(arg0, arg1) {  // 0431E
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

results_pan_pan_2_very_happy_reaction(arg0, arg1) {  // 0436C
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

results_pan_pan_2_happy_reaction(arg0, arg1) {  // 043F9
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

results_pan_pan_2_good_reaction(arg0, arg1) {  // 04486
    PlayUISound(arg1 + 175);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 3, 0, 5);
    Wait(18);
    SetShapePrimitiveTexture(arg0, 3, 0, 1);
    end_event();
    return;
}

results_pan_pan_2_bad_reaction(arg0, arg1) {  // 044BF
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

results_picwick_very_happy_reaction(arg0, arg1) {  // 0450D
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

results_picwick_happy_reaction(arg0, arg1) {  // 04570
    PlayUISound(arg1 + 183);
    Wait(3);
    SetShapePrimitiveTexture(arg0, 5, 0, 2);
    Wait(51);
    SetShapePrimitiveTexture(arg0, 5, 0, 0);
    end_event();
    return;
}

results_picwick_good_reaction(arg0, arg1) {  // 045A9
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

results_picwick_bad_reaction(arg0, arg1) {  // 0460C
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

results_lunk_1_very_happy_reaction(arg0, arg1) {  // 0465A
    PlayUISound(arg1 + 135);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(52);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

results_lunk_1_happy_reaction(arg0, arg1) {  // 04693
    PlayUISound(arg1 + 136);
    Wait(15);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(44);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

results_lunk_1_good_reaction(arg0, arg1) {  // 046CC
    PlayUISound(arg1 + 137);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

results_lunk_1_bad_reaction(arg0, arg1) {  // 04705
    PlayUISound(arg1 + 138);
    Wait(26);
    SetShapePrimitiveTexture(arg0, 0, 0, 3);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

results_lunk_2_very_happy_reaction(arg0, arg1) {  // 0473E
    PlayUISound(arg1 + 135);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(52);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

results_lunk_2_happy_reaction(arg0, arg1) {  // 04777
    PlayUISound(arg1 + 136);
    Wait(15);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(44);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

results_lunk_2_good_reaction(arg0, arg1) {  // 047B0
    PlayUISound(arg1 + 137);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

results_lunk_2_bad_reaction(arg0, arg1) {  // 047E9
    PlayUISound(arg1 + 138);
    Wait(26);
    SetShapePrimitiveTexture(arg0, 0, 0, 3);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

results_tippi_1_very_happy_reaction(arg0, arg1) {  // 04822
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

results_tippi_1_happy_reaction(arg0, arg1) {  // 04885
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

results_tippi_1_good_reaction(arg0, arg1) {  // 048D3
    PlayUISound(arg1 + 165);
    SetShapePrimitiveTexture(arg0, 2, 0, 7);
    Wait(32);
    SetShapePrimitiveTexture(arg0, 2, 0, 13);
    Wait(31);
    SetShapePrimitiveTexture(arg0, 2, 0, 1);
    end_event();
    return;
}

results_tippi_1_bad_reaction(arg0, arg1) {  // 0491A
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

results_tippi_2_very_happy_reaction(arg0, arg1) {  // 04968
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

results_tippi_2_happy_reaction(arg0, arg1) {  // 049CB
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

results_tippi_2_good_reaction(arg0, arg1) {  // 04A19
    PlayUISound(arg1 + 165);
    SetShapePrimitiveTexture(arg0, 2, 0, 7);
    Wait(32);
    SetShapePrimitiveTexture(arg0, 2, 0, 13);
    Wait(31);
    SetShapePrimitiveTexture(arg0, 2, 0, 1);
    end_event();
    return;
}

results_tippi_2_bad_reaction(arg0, arg1) {  // 04A60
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

results_sluggy_very_happy_reaction(arg0, arg1) {  // 04AAE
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

results_sluggy_happy_reaction(arg0) {  // 04B11
    PlayUISound(arg0 + 85);
    end_event();
    return;
}

results_sluggy_good_reaction(arg0, arg1) {  // 04B20
    PlayUISound(arg1 + 86);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 3, 1, 1);
    Wait(10);
    SetShapePrimitiveTexture(arg0, 3, 1, 0);
    end_event();
    return;
}

results_sluggy_bad_reaction(arg0, arg1) {  // 04B59
    PlayUISound(arg1 + 87);
    Wait(19);
    SetShapePrimitiveTexture(arg0, 3, 1, 1);
    Wait(111);
    SetShapePrimitiveTexture(arg0, 3, 1, 0);
    end_event();
    return;
}

results_pappy_very_happy_reaction(arg0, arg1) {  // 04B92
    PlayUISound(arg1 + 154);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(50);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

results_pappy_happy_reaction(arg0, arg1) {  // 04BCB
    PlayUISound(arg1 + 155);
    Wait(6);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

results_pappy_good_reaction(arg0, arg1) {  // 04C04
    PlayUISound(arg1 + 156);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

results_pappy_bad_reaction(arg0, arg1) {  // 04C3D
    PlayUISound(arg1 + 157);
    Wait(25);
    SetActorShapeHidden(arg0, 6, 1);
    Wait(45);
    SetActorShapeHidden(arg0, 6, 0);
    end_event();
    return;
}

results_pepe_pappy_papoo_very_happy_reaction(arg0, arg1) {  // 04C72
    var local_2, local_3, local_4;
    local_2 = GetResultsCharacterPart(arg0, 0);
    local_3 = GetResultsCharacterPart(arg0, 1);
    local_4 = GetResultsCharacterPart(arg0, 2);
    PlayUISound(arg1 + 145);
    Wait(1);
    SetShapePrimitiveTexture(local_2, 3, 0, 8);
    SetShapePrimitiveTexture(local_3, 3, 0, 8);
    SetShapePrimitiveTexture(local_4, 3, 0, 8);
    Wait(50);
    SetShapePrimitiveTexture(local_2, 3, 0, 7);
    SetShapePrimitiveTexture(local_3, 3, 0, 7);
    SetShapePrimitiveTexture(local_4, 3, 0, 7);
    end_event();
    return;
}

results_pepe_pappy_papoo_happy_reaction(arg0, arg1) {  // 04D0D
    var local_2, local_3, local_4;
    local_2 = GetResultsCharacterPart(arg0, 0);
    local_3 = GetResultsCharacterPart(arg0, 1);
    local_4 = GetResultsCharacterPart(arg0, 2);
    PlayUISound(arg1 + 146);
    Wait(6);
    SetShapePrimitiveTexture(local_2, 3, 0, 8);
    SetShapePrimitiveTexture(local_3, 3, 0, 8);
    SetShapePrimitiveTexture(local_4, 3, 0, 8);
    Wait(40);
    SetShapePrimitiveTexture(local_2, 3, 0, 7);
    SetShapePrimitiveTexture(local_3, 3, 0, 7);
    SetShapePrimitiveTexture(local_4, 3, 0, 7);
    end_event();
    return;
}

results_pepe_pappy_papoo_good_reaction(arg0, arg1) {  // 04DA8
    var local_2, local_3, local_4;
    local_2 = GetResultsCharacterPart(arg0, 0);
    local_3 = GetResultsCharacterPart(arg0, 1);
    local_4 = GetResultsCharacterPart(arg0, 2);
    PlayUISound(arg1 + 147);
    Wait(5);
    SetShapePrimitiveTexture(local_2, 3, 0, 8);
    SetShapePrimitiveTexture(local_3, 3, 0, 8);
    SetShapePrimitiveTexture(local_4, 3, 0, 8);
    Wait(30);
    SetShapePrimitiveTexture(local_2, 3, 0, 7);
    SetShapePrimitiveTexture(local_3, 3, 0, 7);
    SetShapePrimitiveTexture(local_4, 3, 0, 7);
    end_event();
    return;
}

results_pepe_pappy_papoo_bad_reaction(arg0, arg1) {  // 04E43
    var local_2, local_3, local_4;
    local_2 = GetResultsCharacterPart(arg0, 0);
    local_3 = GetResultsCharacterPart(arg0, 1);
    local_4 = GetResultsCharacterPart(arg0, 2);
    PlayUISound(arg1 + 148);
    Wait(25);
    SetActorShapeHidden(local_2, 6, 1);
    SetActorShapeHidden(local_3, 6, 1);
    SetActorShapeHidden(local_4, 6, 1);
    Wait(45);
    SetActorShapeHidden(local_2, 6, 0);
    SetActorShapeHidden(local_3, 6, 0);
    SetActorShapeHidden(local_4, 6, 0);
    end_event();
    return;
}

results_gumbah_goo_very_happy_reaction(arg0, arg1) {  // 04ED2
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

results_gumbah_goo_happy_reaction(arg0, arg1) {  // 04F4A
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

results_gumbah_goo_good_reaction(arg0, arg1) {  // 04F98
    PlayUISound(arg1 + 95);
    Wait(4);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    Wait(45);
    SetShapePrimitiveTexture(arg0, 0, 0, 0);
    end_event();
    return;
}

results_gumbah_goo_bad_reaction(arg0, arg1) {  // 04FD1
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

results_king_hippity_hop_very_happy_reaction(arg0, arg1) {  // 0501F
    PlayUISound(arg1 + 12);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 3, 0, 2);
    Wait(135);
    SetShapePrimitiveTexture(arg0, 3, 0, 1);
    end_event();
    return;
}

results_king_hippity_hop_happy_reaction(arg0, arg1) {  // 05058
    PlayUISound(arg1 + 13);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 3, 0, 3);
    Wait(151);
    SetShapePrimitiveTexture(arg0, 3, 0, 1);
    end_event();
    return;
}

results_king_hippity_hop_good_reaction(arg0, arg1) {  // 05091
    PlayUISound(arg1 + 14);
    Wait(24);
    SetShapePrimitiveTexture(arg0, 3, 0, 4);
    Wait(111);
    SetShapePrimitiveTexture(arg0, 3, 0, 1);
    end_event();
    return;
}

results_king_hippity_hop_bad_reaction(arg0, arg1) {  // 050CA
    PlayUISound(arg1 + 15);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 3, 0, 5);
    Wait(474);
    SetShapePrimitiveTexture(arg0, 3, 0, 1);
    end_event();
    return;
}

results_captain_oinka_very_happy_reaction(arg0, arg1) {  // 05103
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

results_captain_oinka_happy_reaction(arg0, arg1) {  // 05151
    PlayUISound(arg1 + 5);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 0, 0, 4);
    Wait(145);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    end_event();
    return;
}

results_captain_oinka_good_reaction(arg0, arg1) {  // 0518A
    PlayUISound(arg1 + 6);
    Wait(11);
    SetShapePrimitiveTexture(arg0, 0, 0, 4);
    Wait(168);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    end_event();
    return;
}

results_captain_oinka_bad_reaction(arg0, arg1) {  // 051C3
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

sub_05211() {
    var local_2, local_3, local_4, local_5;
    local_2 = AimZone();
    local_3 = ActivePlayerModel();
    local_4 = ActivePlayerModel2();
    local_5 = ActivePlayerModel3();
    switch (local_2) {
    case 1:
        SetActorPos(local_3, 33.33f, 10.0f, 18.5f);
        if (local_4) {
            SetActorPos(local_4, 33.33f, 10.0f, 18.5f);
        }
        if (local_5) {
            SetActorPos(local_5, 33.33f, 10.0f, 18.5f);
        }
        SettleYOnGround(local_3);
        if (local_4) {
            SettleYOnGround(local_4);
        }
        if (local_5) {
            SettleYOnGround(local_5);
        }
        break;
    case 2:
        SetActorPos(local_3, 82.42f, 20.0f, 45.0f);
        if (local_4) {
            SetActorPos(local_4, 82.42f, 20.0f, 45.0f);
        }
        if (local_5) {
            SetActorPos(local_5, 82.42f, 20.0f, 45.0f);
        }
        SettleYOnGround(local_3);
        if (local_4) {
            SettleYOnGround(local_4);
        }
        if (local_5) {
            SettleYOnGround(local_5);
        }
        break;
    case 3:
        SetActorPos(local_3, 18.35f, 27.0f, 66.85f);
        if (local_4) {
            SetActorPos(local_4, 18.35f, 27.0f, 66.85f);
        }
        if (local_5) {
            SetActorPos(local_5, 18.35f, 27.0f, 66.85f);
        }
        SettleYOnGround(local_3);
        if (local_4) {
            SettleYOnGround(local_4);
        }
        if (local_5) {
            SettleYOnGround(local_5);
        }
        break;
    }
    return;
}

sub_05377() {
    var local_2, local_3, local_4, local_5, local_6, local_7, local_8, local_9, local_10, local_11, local_12, local_13, local_14, local_15, local_16, local_17;
    sub_05211();
    local_15 = ActivePlayerStrokeIndex();
    local_16 = AimZone();
    local_2 = 0;
    local_3 = 0;
    local_4 = 0;
    local_9 = GetActivePlayer();
    local_7 = ActivePlayerModel();
    local_11 = ActivePlayerModel2();
    local_12 = ActivePlayerModel3();
    local_17 = PlayerCharacterKind(local_9);
    local_8 = PlayerScore(local_9);
    local_5 = ActivePlayerStrokeIndex();
    if (local_5 == 0) {
        local_14 = CHARACTER_ANIM_VERY_HAPPY;
    } else {
        local_10 = PlayerCount();
        while (local_2 < local_10) {
            if (local_2 != local_9) {
                if (PlayerFinished(local_2)) {
                    local_13 = PlayerScore(local_2);
                    if (local_8 < local_13) {
                        local_3 = 1;
                    } else if (local_8 == local_13 && local_3 != 1) {
                        local_3 = 2;
                    }
                } else {
                    local_4 += 1;
                }
            }
            local_2 += 1;
        }
        if (local_10 - 1 == local_4) {
            local_14 = CHARACTER_ANIM_GOOD;
        } else if (local_3 == 2) {
            local_14 = CHARACTER_ANIM_GOOD;
        } else if (local_3 == 1) {
            if (local_17 == CHARACTER_SCOOTER || local_17 == CHARACTER_SPARKY_WHOOSH_1 || local_17 == CHARACTER_SPARKY_WHOOSH_2) {
                local_14 = CHARACTER_ANIM_VERY_BAD;
            } else {
                local_14 = CHARACTER_ANIM_BAD;
            }
        } else if (local_3 == 0) {
            local_14 = CHARACTER_ANIM_HAPPY;
        }
    }
    ClearActorFlags(local_7, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    if (local_11) {
        ClearActorFlags(local_11, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    }
    if (local_12) {
        ClearActorFlags(local_12, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    }
    ActivateView(1);
    SetCameraMode(4);
    switch (local_16) {
    case 1:
        SetCameraAxisAngle(-0.308f, -0.944f, 0.108f, 0.913f);
        SetCameraEye(30.34f, 11.3f, 16.1f);
        FaceToward(local_7, 30.34f, 11.3f, 16.1f);
        if (local_11) {
            FaceToward(local_11, 30.34f, 11.3f, 16.1f);
        }
        if (local_12) {
            FaceToward(local_12, 30.34f, 11.3f, 16.1f);
        }
        break;
    case 2:
        SetCameraAxisAngle(-0.113f, 0.984f, -0.13f, 1.59f);
        SetCameraEye(86.34f, 21.09f, 45.01f);
        FaceToward(local_7, 86.34f, 21.09f, 45.01f);
        if (local_11) {
            FaceToward(local_11, 86.34f, 21.09f, 45.01f);
        }
        if (local_12) {
            FaceToward(local_12, 86.34f, 21.09f, 45.01f);
        }
        break;
    case 3:
        SetCameraAxisAngle(0.061f, 0.989f, -0.133f, 3.875f);
        SetCameraEye(15.84f, 28.24f, 69.56f);
        FaceToward(local_7, 15.84f, 28.24f, 69.56f);
        if (local_11) {
            FaceToward(local_11, 15.84f, 28.24f, 69.56f);
        }
        if (local_12) {
            FaceToward(local_12, 15.84f, 28.24f, 69.56f);
        }
        break;
    }
    SetActorSubtype(local_7, 7);
    SwitchAnimAndHold(local_7, local_14);
    if (local_11) {
        SetActorSubtype(local_11, 7);
        SwitchAnimAndHold(local_11, local_14);
    }
    if (local_12) {
        SetActorSubtype(local_12, 7);
        SwitchAnimAndHold(local_12, local_14);
    }
    if (local_17 == CHARACTER_KING_HIPPITY_HOP) {
        SetActorShapeHidden(local_7, 5, 0);
    } else if (local_17 == CHARACTER_CAPTAIN_OINKA) {
        SetActorShapeHidden(local_7, 6, 0);
    }
    local_6 = 0;
    if (local_14 == CHARACTER_ANIM_VERY_HAPPY) {
        switch (local_17) {
        case CHARACTER_SCOOTER:
            StartScript(goal_scooter_very_happy_reaction, local_7, local_6);
            break;
        case CHARACTER_PICWICK:
            StartScript(goal_picwick_very_happy_reaction, local_7, local_6);
            break;
        case CHARACTER_SLUGGY:
            StartScript(goal_sluggy_very_happy_reaction, local_7, local_6);
            break;
        case CHARACTER_PAN_PAN_1:
            StartScript(goal_pan_pan_1_very_happy_reaction, local_7, local_6);
            break;
        case CHARACTER_PAN_PAN_2:
            StartScript(goal_pan_pan_2_very_happy_reaction, local_7, local_6);
            break;
        case CHARACTER_LUNK_1:
            StartScript(goal_lunk_1_very_happy_reaction, local_7, local_6);
            break;
        case CHARACTER_LUNK_2:
            StartScript(goal_lunk_2_very_happy_reaction, local_7, local_6);
            break;
        case CHARACTER_TIPPI_1:
            StartScript(goal_tippi_1_very_happy_reaction, local_7, local_6);
            break;
        case CHARACTER_TIPPI_2:
            StartScript(goal_tippi_2_very_happy_reaction, local_7, local_6);
            break;
        case CHARACTER_PAPPY:
            StartScript(goal_pappy_very_happy_reaction, local_7, local_6);
            break;
        case CHARACTER_PEPE_PAPPY_PAPOO:
            StartScript(goal_pepe_pappy_papoo_very_happy_reaction, local_7, local_6);
            if (local_11) {
                StartScript(goal_pepe_pappy_papoo_very_happy_reaction_models_2_3, local_11, 0);
            }
            if (local_12) {
                StartScript(goal_pepe_pappy_papoo_very_happy_reaction_models_2_3, local_12, 0);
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
            StartScript(goal_gumbah_goo_very_happy_reaction, local_7, local_6);
            break;
        case CHARACTER_KING_HIPPITY_HOP:
            StartScript(goal_king_hippity_hop_very_happy_reaction, local_7, local_6);
            break;
        case CHARACTER_CAPTAIN_OINKA:
            StartScript(goal_captain_oinka_very_happy_reaction, local_7, local_6);
            break;
        }
    } else if (local_14 == CHARACTER_ANIM_HAPPY) {
        switch (local_17) {
        case CHARACTER_SCOOTER:
            StartScript(goal_scooter_happy_reaction, local_7, local_6);
            break;
        case CHARACTER_PICWICK:
            StartScript(goal_picwick_happy_reaction, local_7, local_6);
            break;
        case CHARACTER_SLUGGY:
            StartScript(goal_sluggy_happy_reaction, local_7, local_6);
            break;
        case CHARACTER_PAN_PAN_1:
            StartScript(goal_pan_pan_1_happy_reaction, local_7, local_6);
            break;
        case CHARACTER_PAN_PAN_2:
            StartScript(goal_pan_pan_2_happy_reaction, local_7, local_6);
            break;
        case CHARACTER_LUNK_1:
            StartScript(goal_lunk_1_happy_reaction, local_7, local_6);
            break;
        case CHARACTER_LUNK_2:
            StartScript(goal_lunk_2_happy_reaction, local_7, local_6);
            break;
        case CHARACTER_TIPPI_1:
            StartScript(goal_tippi_1_happy_reaction, local_7, local_6);
            break;
        case CHARACTER_TIPPI_2:
            StartScript(goal_tippi_2_happy_reaction, local_7, local_6);
            break;
        case CHARACTER_PAPPY:
            StartScript(goal_pappy_happy_reaction, local_7, local_6);
            break;
        case CHARACTER_PEPE_PAPPY_PAPOO:
            StartScript(goal_pepe_pappy_papoo_happy_reaction, local_7, local_6);
            if (local_11) {
                StartScript(goal_pepe_pappy_papoo_happy_reaction_models_2_3, local_11, 0);
            }
            if (local_12) {
                StartScript(goal_pepe_pappy_papoo_happy_reaction_models_2_3, local_12, 0);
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
            StartScript(goal_gumbah_goo_happy_reaction, local_7, local_6);
            break;
        case CHARACTER_KING_HIPPITY_HOP:
            StartScript(goal_king_hippity_hop_happy_reaction, local_7, local_6);
            break;
        case CHARACTER_CAPTAIN_OINKA:
            StartScript(goal_captain_oinka_happy_reaction, local_7, local_6);
            break;
        }
    } else if (local_14 == CHARACTER_ANIM_GOOD) {
        switch (local_17) {
        case CHARACTER_SCOOTER:
            StartScript(goal_scooter_good_reaction, local_7, local_6);
            break;
        case CHARACTER_PICWICK:
            StartScript(goal_picwick_good_reaction, local_7, local_6);
            break;
        case CHARACTER_SLUGGY:
            StartScript(goal_sluggy_good_reaction, local_7, local_6);
            break;
        case CHARACTER_PAN_PAN_1:
            StartScript(goal_pan_pan_1_good_reaction, local_7, local_6);
            break;
        case CHARACTER_PAN_PAN_2:
            StartScript(goal_pan_pan_2_good_reaction, local_7, local_6);
            break;
        case CHARACTER_LUNK_1:
            StartScript(goal_lunk_1_good_reaction, local_7, local_6);
            break;
        case CHARACTER_LUNK_2:
            StartScript(goal_lunk_2_good_reaction, local_7, local_6);
            break;
        case CHARACTER_TIPPI_1:
            StartScript(goal_tippi_1_good_reaction, local_7, local_6);
            break;
        case CHARACTER_TIPPI_2:
            StartScript(goal_tippi_2_good_reaction, local_7, local_6);
            break;
        case CHARACTER_PAPPY:
            StartScript(goal_pappy_good_reaction, local_7, local_6);
            break;
        case CHARACTER_PEPE_PAPPY_PAPOO:
            StartScript(goal_pepe_pappy_papoo_good_reaction, local_7, local_6);
            if (local_11) {
                StartScript(goal_pepe_pappy_papoo_good_reaction_models_2_3, local_11, 0);
            }
            if (local_12) {
                StartScript(goal_pepe_pappy_papoo_good_reaction_models_2_3, local_12, 0);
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
            StartScript(goal_gumbah_goo_good_reaction, local_7, local_6);
            break;
        case CHARACTER_KING_HIPPITY_HOP:
            StartScript(goal_king_hippity_hop_good_reaction, local_7, local_6);
            break;
        case CHARACTER_CAPTAIN_OINKA:
            StartScript(goal_captain_oinka_good_reaction, local_7, local_6);
            break;
        }
    } else if (local_14 == CHARACTER_ANIM_BAD) {
        switch (local_17) {
        case CHARACTER_SCOOTER:
            StartScript(goal_scooter_bad_reaction, local_7, local_6);
            break;
        case CHARACTER_PICWICK:
            StartScript(goal_picwick_bad_reaction, local_7, local_6);
            break;
        case CHARACTER_SLUGGY:
            StartScript(goal_sluggy_bad_reaction, local_7, local_6);
            break;
        case CHARACTER_PAN_PAN_1:
            StartScript(goal_pan_pan_1_bad_reaction, local_7, local_6);
            break;
        case CHARACTER_PAN_PAN_2:
            StartScript(goal_pan_pan_2_bad_reaction, local_7, local_6);
            break;
        case CHARACTER_LUNK_1:
            StartScript(goal_lunk_1_bad_reaction, local_7, local_6);
            break;
        case CHARACTER_LUNK_2:
            StartScript(goal_lunk_2_bad_reaction, local_7, local_6);
            break;
        case CHARACTER_TIPPI_1:
            StartScript(goal_tippi_1_bad_reaction, local_7, local_6);
            break;
        case CHARACTER_TIPPI_2:
            StartScript(goal_tippi_2_bad_reaction, local_7, local_6);
            break;
        case CHARACTER_PAPPY:
            StartScript(goal_pappy_bad_reaction, local_7, local_6);
            break;
        case CHARACTER_PEPE_PAPPY_PAPOO:
            StartScript(goal_pepe_pappy_papoo_bad_reaction, local_7, local_6);
            if (local_11) {
                StartScript(goal_pepe_pappy_papoo_bad_reaction_models_2_3, local_11, 0);
            }
            if (local_12) {
                StartScript(goal_pepe_pappy_papoo_bad_reaction_models_2_3, local_12, 0);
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
            StartScript(goal_gumbah_goo_bad_reaction, local_7, local_6);
            break;
        case CHARACTER_KING_HIPPITY_HOP:
            StartScript(goal_king_hippity_hop_bad_reaction, local_7, local_6);
            break;
        case CHARACTER_CAPTAIN_OINKA:
            StartScript(goal_captain_oinka_bad_reaction, local_7, local_6);
            break;
        }
    } else {
        switch (local_17) {
        case CHARACTER_SCOOTER:
            StartScript(goal_scooter_very_bad_reaction, local_7, local_6);
            break;
        case CHARACTER_SPARKY_WHOOSH_1:
            PlayUISound(local_6 + 108);
            break;
        case CHARACTER_SPARKY_WHOOSH_2:
            PlayUISound(local_6 + 108);
            break;
        }
    }
    while (!(GetModelFlags(local_7) & MODEL_ANIM_DONE)) {
        Wait(1);
    }
    Wait(20);
    RecordPlayerTurn();
    Wait(2);
    SetActorSubtype(local_7, 1);
    if (local_11) {
        SetActorSubtype(local_11, 1);
    }
    if (local_12) {
        SetActorSubtype(local_12, 1);
    }
    return;
}

event_0(arg0, arg1) {
    var local_3, local_4;
    local_4 = ActivePlayerStrokeIndex();
    if (local_4 < 9) {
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
    var local_2, local_3;
    local_3 = GetActivePlayer();
    switch (arg0) {
    case 0:
        break;
    case 1:
        score_swim_second(0, 0);
        local_2 = ActiveFrogKind();
        if (local_2 == FROG_KIND_BINKY) {
            SetFrogEnergy(FROG_ENERGY_HIGH);
        } else if (local_2 == FROG_KIND_SHAKEY || local_2 == FROG_KIND_ATOM || local_2 == FROG_KIND_FLY_GUY || local_2 == FROG_KIND_SCRAPPY) {
            SetFrogEnergy(FROG_ENERGY_NORMAL);
        } else if (local_2 == FROG_KIND_SLUGGER || local_2 == FROG_KIND_LIL_LUNK || local_2 == FROG_KIND_WADSWORTH) {
            SetFrogEnergy(FROG_ENERGY_TIRED);
        } else {
            SetFrogEnergy(FROG_ENERGY_GOOD);
        }
        break;
    case 2:
        score_wall_splat(0, 0);
        if (GetLastUsedItem(local_3) != ITEM_FROG_GUARD || local_2 != FROG_KIND_FLY_GUY || local_2 != FROG_KIND_SCRAPPY) {
            SetFrogEnergy(FROG_ENERGY_TIRED);
        }
        break;
    case 9:
        score_shot_lost(0, 0);
        break;
    case 7:
        score_tube_ride_second(0, 0);
        break;
    }
    end;
}

event_2(arg0, arg1) {
    switch (arg1) {
    case 0:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(4);
        SetViewEyeAroundActor(ActiveFrog(), 0, 10.0f, 5.0f);
        break;
    case 1:
        break;
    case 2:
        SetCameraMode(1);
        break;
    case 3:
        ActivateView(0);
        RefreshCameraLookAt();
        break;
    }
    end;
}

event_3(arg0, arg1) {
    AddToScore(arg1);
    end;
}

event_4(arg0, arg1) {
    var local_2;
    switch (arg1) {
    case 0:
        local_2 = ActiveFrog();
        StartSceneView(arg0, 1, 0);
        cut_to_reverse_duel_view(arg0, local_2, 4.0f, 0, 5.0f, 0, 0);
        SetCameraMode(18);
        SetViewDuelOrbit(1);
        score_combo_23(arg0, 0);
        break;
    case 1:
        HandOverSceneView(arg0, 0, 1);
        SetViewDuelOrbit(0);
        RefreshCameraLookAt();
        break;
    case 2:
        break;
    case 3:
        break;
    }
    end;
}

event_5(arg0, arg1) {
    var local_2, local_3, local_4, local_5;
    local_5 = arg1;
    if (0 == local_5) {
        local_3 = 0;
        local_2 = ActiveFrog();
        local_4 = GetActor(232);
        if (local_3 == 0) {
            if (IsInLocalBox(arg0, -2.5f, 0, -1.0f, 1.0f, -1.0f, 1.0f, local_2)) {
                local_3 = 100;
            }
        }
        if (local_3 == 0) {
            if (IsInLocalBox(arg0, -2.5f, 0, -1.75f, 1.75f, -1.75f, 1.75f, local_2)) {
                local_3 = 30;
            }
        }
        if (local_3 == 0) {
            if (IsInLocalBox(arg0, -2.5f, 0, -2.4375f, 2.4375f, -2.4375f, 2.4375f, local_2)) {
                local_3 = 70;
            }
        }
        if (local_3 == 0) {
            if (IsInLocalBox(arg0, 2.5f, 0, -1.0f, 1.0f, -1.0f, 1.0f, local_2)) {
                local_3 = 100;
            }
        }
        if (local_3 == 0) {
            if (IsInLocalBox(arg0, 2.5f, 0, -1.75f, 1.75f, -1.75f, 1.75f, local_2)) {
                local_3 = 30;
            }
        }
        if (local_3 == 0) {
            if (IsInLocalBox(arg0, 2.5f, 0, -2.4375f, 2.4375f, -2.4375f, 2.4375f, local_2)) {
                local_3 = 70;
            }
        }
        if (local_3 == 0) {
            score_combo_24_2(arg0, 2);
        } else {
            SetBonusBubblePoints(local_4, local_3);
            SetSquareTargetBubble(arg0, local_4);
        }
    }
    end;
}

event_6(arg0, arg1) {
    var local_2, local_3, local_4, local_5;
    local_5 = arg1;
    if (0 == local_5) {
        local_3 = 0;
        local_2 = ActiveFrog();
        local_4 = GetActor(232);
        if (local_3 == 0) {
            if (IsInLocalBox(arg0, -2.5f, 0, -0.7014f, 0.7014f, -0.7014f, 0.7014f, local_2)) {
                local_3 = 100;
            }
        }
        if (local_3 == 0) {
            if (IsInLocalBox(arg0, -2.5f, 0, -1.5f, 1.5f, -1.5f, 1.5f, local_2)) {
                local_3 = 70;
            }
        }
        if (local_3 == 0) {
            if (IsInLocalBox(arg0, -2.5f, 0, -2.4375f, 2.4375f, -2.4375f, 2.4375f, local_2)) {
                local_3 = 50;
            }
        }
        if (local_3 == 0) {
            if (IsInLocalBox(arg0, 2.5f, 0, -0.7014f, 0.7014f, -0.7014f, 0.7014f, local_2)) {
                local_3 = 100;
            }
        }
        if (local_3 == 0) {
            if (IsInLocalBox(arg0, 2.5f, 0, -1.5f, 1.5f, -1.5f, 1.5f, local_2)) {
                local_3 = 70;
            }
        }
        if (local_3 == 0) {
            if (IsInLocalBox(arg0, 2.5f, 0, -2.4375f, 2.4375f, -2.4375f, 2.4375f, local_2)) {
                local_3 = 50;
            }
        }
        if (local_3 == 0) {
            local_3 = 30;
        }
        SetBonusBubblePoints(local_4, local_3);
        SetSquareTargetBubble(arg0, local_4);
    }
    end;
}

event_7(arg0, arg1) {
    var local_2, local_3, local_4, local_5;
    local_5 = arg1;
    if (0 == local_5) {
        local_3 = 0;
        local_2 = ActiveFrog();
        local_4 = GetActor(232);
        if (IsInLocalRadius(arg0, 0, 0, 1.1875f, local_2)) {
            local_3 = 100;
        }
        if (local_3 == 0) {
            if (IsInLocalRadius(arg0, 0, 0, 1.9375f, local_2)) {
                local_3 = 30;
            }
        }
        if (local_3 == 0) {
            if (IsInLocalRadius(arg0, 0, 0, 2.875f, local_2)) {
                local_3 = 70;
            }
        }
        if (local_3 == 0) {
            score_combo_24_2(arg0, 2);
        } else {
            SetBonusBubblePoints(local_4, local_3);
            SetSquareTargetBubble(arg0, local_4);
        }
    }
    end;
}

event_8(arg0, arg1) {
    var local_2, local_3, local_4, local_5;
    local_5 = arg1;
    if (0 == local_5) {
        local_3 = 0;
        local_2 = ActiveFrog();
        local_4 = GetActor(232);
        if (IsInLocalRadius(arg0, 0, 0, 1.5f, local_2)) {
            local_3 = 30;
        }
        if (local_3 == 0) {
            if (IsInLocalRadius(arg0, 0, 0, 2.75f, local_2)) {
                local_3 = 50;
            }
        }
        if (local_3 == 0) {
            local_3 = 70;
        }
        SetBonusBubblePoints(local_4, local_3);
        SetSquareTargetBubble(arg0, local_4);
    }
    end;
}

event_9(arg0, arg1) {
    var local_2, local_3, local_4, local_5, local_6;
    local_5 = 0;
    local_6 = arg1;
    if (0 == local_6) {
        local_3 = 0;
        local_2 = ActiveFrog();
        local_4 = GetActor(232);
        if (IsInLocalRadius(arg0, 0, 0, 1.125f, local_2)) {
            local_3 = 100;
        }
        if (local_3 == 0) {
            if (IsInLocalRadius(arg0, 0, 0, 2.083f, local_2)) {
                local_3 = 30;
            }
        }
        if (local_3 == 0) {
            if (IsInLocalRadius(arg0, 0, 0, 3.041f, local_2)) {
                local_3 = 70;
            }
        }
        if (local_3 == 0) {
            if (IsInLocalRadius(arg0, 0, 0, 4.0f, local_2)) {
                local_3 = 50;
            }
        }
        if (local_3 == 0) {
            if (IsInLocalBox(arg0, -7.0f, 0, -1.28f, 1.28f, -1.28f, 1.28f, local_2)) {
                local_3 = 50;
            }
        }
        if (local_3 == 0) {
            if (IsInLocalBox(arg0, -7.0f, 0, -2.245f, 2.245f, -2.245f, 2.245f, local_2)) {
                local_3 = 30;
            }
        }
        if (local_3 == 0) {
            if (IsInLocalBox(arg0, -7.0f, 0, -3.1f, 3.1f, -3.1f, 3.1f, local_2)) {
                local_3 = 70;
            }
        }
        if (local_3 == 0) {
            if (IsInLocalBox(arg0, 7.0f, 0, -1.28f, 1.28f, -1.28f, 1.28f, local_2)) {
                local_3 = 50;
            }
        }
        if (local_3 == 0) {
            if (IsInLocalBox(arg0, 7.0f, 0, -2.245f, 2.245f, -2.245f, 2.245f, local_2)) {
                local_3 = 30;
            }
        }
        if (local_3 == 0) {
            if (IsInLocalBox(arg0, 7.0f, 0, -3.1f, 3.1f, -3.1f, 3.1f, local_2)) {
                local_3 = 70;
            }
        }
        if (local_3 == 0) {
            local_3 = 0;
            local_5 = 1;
        }
        SetBonusBubblePoints(local_4, local_3);
        if (local_5) {
            local_4 = 0;
        }
        SetSquareTargetBubble(arg0, local_4);
    }
    end;
}

/* unreachable:
  066C4  0x0019  OpPushImmediate16 62
  066C6  0x0019  OpPushImmediate16 63
  066C8  0x0019  OpPushImmediate16 64
  066CA  0x0019  OpPushImmediate16 65
  066CC  0x0019  OpPushImmediate16 66
  066CE  0x0019  OpPushImmediate16 67
*/

event_10(arg0, arg1) {
    var local_4, local_5, local_6;
    if (CheckMusicEnabled()) {
        PlayStreamTrack(9, 1);
    }
    SetLandingViewHeight(60.0f);
    SetIntroCurveTable(INTRO_CURVES_68);
    sub_02185();
    SetSkyDomePosition(45.0f, -5.0f, 45.0f);
    sub_095CB();
    InitTubePath(GetActor(60), 1.2f, 4.0f, 0.5f);
    InitTubePath(GetActor(61), 1.2f, 4.0f, 0.5f);
    InitTubePath(GetActor(62), 1.2f, 4.0f, 0.5f);
    InitBonusBubble(GetActor(53), 100);
    InitBonusBubble(GetActor(54), 100);
    InitBonusBubble(GetActor(55), 100);
    SetActorFlags(GetActor(53), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(54), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(55), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    InitBonusBubble(GetActor(73), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(74), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(75), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(76), BONUS_BUBBLE_MULTIPLIER | 3);
    InitBonusBubble(GetActor(77), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(78), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(79), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(80), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(81), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(82), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(83), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(84), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(85), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(86), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(87), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(88), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(89), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(90), BONUS_BUBBLE_MULTIPLIER | 3);
    InitBonusBubble(GetActor(91), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(92), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(93), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(94), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(95), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(96), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(97), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(98), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(99), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(100), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(101), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(102), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(103), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(104), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(105), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(106), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(107), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(108), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(109), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(110), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(111), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(112), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(113), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(114), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(115), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(116), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(117), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(118), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(119), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(120), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(121), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(122), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(123), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(124), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(125), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(126), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(127), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(128), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(129), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(130), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(131), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(132), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(133), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(134), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(135), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(136), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(137), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(138), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(139), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(140), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(141), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(142), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(143), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(144), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(145), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(146), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(147), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(148), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(149), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(150), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(151), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(152), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(153), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(154), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(155), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(156), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(157), BONUS_BUBBLE_MULTIPLIER | 3);
    InitBonusBubble(GetActor(158), BONUS_BUBBLE_MULTIPLIER | 3);
    InitBonusBubble(GetActor(159), BONUS_BUBBLE_MULTIPLIER | 3);
    InitBonusBubble(GetActor(160), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(161), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(162), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(163), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(164), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(165), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(166), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(167), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(168), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(169), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(170), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(171), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(172), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(173), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(174), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(175), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(176), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(177), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(178), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(179), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(180), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(181), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(182), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(183), BONUS_BUBBLE_MULTIPLIER | 2);
    InitBonusBubble(GetActor(184), BONUS_BUBBLE_MULTIPLIER | 2);
    local_4 = AimZone();
    local_5 = StartZone();
    if (local_4 == 1 && local_5 == 2 || local_4 == 2 && local_5 == 1) {
        ClearActorFlags(GetActor(55), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    } else if (local_4 == 1 && local_5 == 3 || local_4 == 3 && local_5 == 1) {
        ClearActorFlags(GetActor(54), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    } else if (local_4 == 2 && local_5 == 3 || local_4 == 3 && local_5 == 2) {
        ClearActorFlags(GetActor(53), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    }
    local_6 = InitElevator(GetActor(70), 50, 2.5f, 11.5f);
    AppendElevatorWaypoint(local_6, 58.0f, 30.0f, 34.0f);
    local_6 = InitElevator(GetActor(71), 200, 2.5f, 16.5f);
    AppendElevatorWaypoint(local_6, 49.0f, 43.0f, 69.0f);
    local_6 = InitElevator(GetActor(72), 110, 2.5f, 16.5f);
    AppendElevatorWaypoint(local_6, 13.5f, 43.0f, 44.0f);
    InitBonusBubble(GetActor(232), 30);
    InitSquareTarget(GetActor(200), 0);
    InitSquareTarget(GetActor(201), 0);
    InitSquareTarget(GetActor(202), 0);
    InitSquareTarget(GetActor(203), 0);
    InitSquareTarget(GetActor(204), 0);
    InitSquareTarget(GetActor(205), 1);
    InitSquareTarget(GetActor(206), 1);
    InitSquareTarget(GetActor(207), 1);
    InitSquareTarget(GetActor(208), 1);
    InitSquareTarget(GetActor(209), 1);
    InitSquareTarget(GetActor(210), 1);
    InitSquareTarget(GetActor(211), 1);
    InitSquareTarget(GetActor(212), 2);
    InitSquareTarget(GetActor(213), 2);
    InitSquareTarget(GetActor(214), 2);
    InitSquareTarget(GetActor(215), 2);
    InitSquareTarget(GetActor(216), 2);
    InitSquareTarget(GetActor(217), 2);
    InitSquareTarget(GetActor(218), 2);
    InitSquareTarget(GetActor(219), 2);
    InitSquareTarget(GetActor(220), 2);
    InitSquareTarget(GetActor(221), 2);
    InitSquareTarget(GetActor(222), 3);
    InitSquareTarget(GetActor(223), 3);
    InitSquareTarget(GetActor(224), 3);
    InitSquareTarget(GetActor(225), 3);
    InitSquareTarget(GetActor(226), 3);
    InitSquareTarget(GetActor(227), 3);
    InitSquareTarget(GetActor(228), 3);
    InitSquareTarget(GetActor(229), 4);
    InitSquareTarget(GetActor(230), 4);
    InitSquareTarget(GetActor(231), 4);
    end;
}

find_leading_human() {  // 07264
    var local_2, local_3, local_4;
    local_3 = PlayerCount();
    g_bestHumanPlayer = 1 | HI;
    g_bestHumanScore = 0;
    local_2 = 0;
    while (local_2 < local_3) {
        if (!PlayerIsCpu(local_2)) {
            local_4 = PlayerScore(PlayerCharacterKind(local_2));
            if (local_4 > g_bestHumanScore) {
                g_bestHumanScore = local_4;
                g_bestHumanPlayer = local_2;
            }
        }
        local_2 += 1;
    }
    return;
}

finish_cpu_aim(arg0) {  // 072CA
    var local_2, local_3, local_4;
    if (arg0 >= 0) {
        SetCpuAimPoint(arg0);
        local_2 = ReadSearchTableWord(arg0, 0);
        local_3 = ReadSearchTableWord(arg0, 1);
        local_4 = ReadSearchTableWord(arg0, 2);
        AimAt(local_2, local_3, local_4);
        tune_shot_to_aim();
    } else {
        AimAtAimTarget();
        SetCpuAimPoint(-1);
        lower_angle_while_improving();
    }
    EndCpuAim();
    return;
}

aim_point_actor_usable(arg0) {  // 07335
    var local_2, local_3;
    if (arg0 > 0 && arg0 < 1000) {
        local_3 = GetActor(arg0);
        if (GetActorFlags(local_3) & (ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED)) {
            return 0;
        }
        if (GetActorType(local_3) != ACTOR_TYPE_ANIM_BLEND) {
            local_2 = 0;
        }
    } else {
        local_2 = 1;
    }
    return local_2;
}

target_kind_score(arg0) {  // 07388
    var local_2, local_3;
    if (arg0 == 0) {
        g_targetKind = 0;
        local_2 = 0;
    } else {
        if (arg0 < 1000) {
            local_3 = GetActor(arg0);
            if (GetActorFlags(local_3) & (ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED)) {
                return 0;
            }
            if (GetActorType(local_3) != ACTOR_TYPE_ANIM_BLEND) {
                return 0;
            }
            arg0 = GetActorSubtype(local_3);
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

preferred_distance_score(arg0) {  // 07452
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

pick_best_aim_point(arg0) {  // 0749C
    var local_2, local_3, local_4, local_5, local_6, local_7, local_8, local_9, local_10, local_11, local_12;
    local_4 = 1 | HI;
    local_11 = 0;
    local_5 = ShotRange();
    local_3 = StartTableSearch(g_aimPointTable, 4, arg0, local_5);
    if (local_3) {
        do {
            local_3 -= 1;
            if (!(local_3 == CpuAimPoint())) {
                local_8 = ReadSearchTableWord(local_3, 0);
                local_9 = ReadSearchTableWord(local_3, 1);
                local_10 = ReadSearchTableWord(local_3, 2);
                AimAt(local_8, local_9, local_10);
                local_7 = ReadSearchTableWord(local_3, 3);
                if (!(!aim_point_actor_usable(local_7))) {
                    local_6 = AimDistanceXZ();
                    if (local_5 >= local_6 && can_reach_aim_point()) {
                        local_7 = preferred_distance_score(local_6) + target_kind_score(local_7);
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
    local_2 = local_4;
    return local_2;
}

pick_farthest_aim_point(arg0) {  // 07594
    var local_2, local_3, local_4, local_5, local_6, local_7, local_8, local_9, local_10;
    local_4 = 1 | HI;
    local_5 = 0;
    local_6 = ShotRange();
    local_3 = StartTableSearch(g_aimPointTable, 4, arg0, local_6);
    if (local_3) {
        do {
            local_3 -= 1;
            if (!(local_3 == CpuAimPoint())) {
                local_8 = ReadSearchTableWord(local_3, 0);
                local_9 = ReadSearchTableWord(local_3, 1);
                local_10 = ReadSearchTableWord(local_3, 2);
                AimAt(local_8, local_9, local_10);
                local_7 = AimDistanceXZ();
                if (local_6 >= local_7 && local_7 > local_5) {
                    if (can_reach_aim_point()) {
                        local_4 = local_3;
                        local_5 = local_7;
                    }
                }
            }
            local_3 = NextTableSearchHit();
        } while (local_3);
    }
    local_2 = local_4;
    return local_2;
}

pick_nearest_aim_point(arg0) {  // 07656
    var local_2, local_3, local_4, local_5, local_6, local_7, local_8, local_9, local_10;
    local_4 = 1 | HI;
    local_6 = ShotRange();
    local_5 = local_6;
    local_3 = StartTableSearch(g_aimPointTable, 4, arg0, local_6);
    if (local_3) {
        do {
            local_3 -= 1;
            if (!(local_3 == CpuAimPoint())) {
                local_8 = ReadSearchTableWord(local_3, 0);
                local_9 = ReadSearchTableWord(local_3, 1);
                local_10 = ReadSearchTableWord(local_3, 2);
                AimAt(local_8, local_9, local_10);
                local_7 = AimDistanceXZ();
                if (local_6 >= local_7) {
                    if (local_7 < local_5) {
                        local_4 = local_3;
                        local_5 = local_7;
                    }
                }
            }
            local_3 = NextTableSearchHit();
        } while (local_3);
    }
    local_2 = local_4;
    return local_2;
}

pick_aim_point_nearest_target(arg0) {  // 07713
    var local_2, local_3, local_4, local_5, local_6, local_7, local_8, local_9, local_10;
    local_4 = 1 | HI;
    local_6 = ShotRange();
    local_5 = 99999.9f;
    local_3 = StartTableSearch(g_aimPointTable, 4, arg0, local_6);
    if (local_3) {
        do {
            local_3 -= 1;
            if (!(local_3 == CpuAimPoint())) {
                local_8 = ReadSearchTableWord(local_3, 0);
                local_9 = ReadSearchTableWord(local_3, 1);
                local_10 = ReadSearchTableWord(local_3, 2);
                AimAt(local_8, local_9, local_10);
                local_7 = AimDistanceXZ();
                if (local_6 >= local_7) {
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
    local_2 = local_4;
    return local_2;
}

try_direct_shot() {  // 077DF
    var local_2, local_3, local_4;
    local_3 = ShotRange();
    local_4 = TargetDistanceXZ();
    if (local_3 > local_4) {
        if (local_4 * 0.5f > LandingDistanceXZ()) {
            lower_angle_while_improving();
            g_landingDistance = LandingDistanceXZ();
            if (local_4 * 0.5f < g_landingDistance) {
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

can_reach_aim_point() {  // 07865
    var local_2, local_3, local_4, local_5, local_6;
    local_5 = ShotAngle();
    local_6 = ShotSpeed();
    g_aimDistance = AimDistanceXZ();
    g_aimDistanceFromFrog = AimDistanceFromFrog();
    g_aimHeight = AimHeight();
    local_4 = AimDistanceXZ();
    SetShotSpeedForRange(local_4);
    SimulateShot();
    g_aimDistance = AimDistanceXZ();
    g_landingDistance = LandingDistanceXZ();
    g_overshoot = g_landingDistance - g_aimDistance;
    local_3 = 1;
    if (fabsf(g_overshoot) > 0.2f) {
        lower_angle_for_distance();
        local_3 = refine_shot_speed_quick();
    }
    SetShotAngle(local_5);
    SetShotSpeed(local_6);
    local_2 = local_3;
    return local_2;
}

tune_shot_to_aim() {  // 07935
    var local_2;
    g_aimDistance = AimDistanceXZ();
    g_aimDistanceFromFrog = AimDistanceFromFrog();
    g_aimHeight = AimHeight();
    local_2 = AimDistanceXZ();
    SetShotSpeedForRange(local_2);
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

refine_shot_speed() {  // 079CC
    var local_2, local_3, local_4, local_5, local_6, local_7, local_8, local_9, local_10, local_11;
    local_10 = g_landingDistance;
    local_4 = ShotSpeed();
    local_7 = 0.25f;
    local_11 = 0;
    local_6 = 0;
    local_5 = fabsf(g_landingDistance - g_aimDistance);
    local_9 = g_landingDistance < g_aimDistance;
    local_3 = 0;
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
            SetShotSpeed(local_4);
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
        SetShotSpeed(local_4);
        g_landingDistance = local_10;
    }
    local_2 = 0;
    return local_2;
}

refine_shot_speed_quick() {  // 07B51
    var local_2, local_3, local_4, local_6, local_7, local_8, local_9, local_10, local_11;
    local_10 = g_landingDistance;
    local_4 = ShotSpeed();
    local_6 = 0.25f;
    local_11 = 0;
    local_9 = 0;
    local_8 = g_landingDistance < g_aimDistance;
    local_3 = 0;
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
        SetShotSpeed(local_4);
        g_landingDistance = local_10;
    }
    local_2 = 0;
    return local_2;
}

turn_aim_toward_landing(arg0) {  // 07C7E
    var local_2;
    local_2 = LandingToAimAngle();
    if (fabsf(local_2) >= 0.5f) {
        TurnAim(local_2);
    }
    return;
}

lower_angle_for_distance() {  // 07CA6
    var local_2, local_3, local_4, local_5, local_6, local_7;
    local_3 = ShotRange();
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

lower_angle_to_fit() {  // 07D67
    var local_2, local_3, local_4, local_5;
    g_aimDistance = AimDistanceXZ();
    g_landingDistance = LandingDistanceXZ();
    local_2 = ShotAngle();
    local_3 = fabsf(g_landingDistance - g_aimDistance);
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

lower_angle_until_short() {  // 07DF7
    var local_2, local_3, local_4, local_5, local_6;
    local_4 = ShotAngle();
    local_6 = local_4;
    local_3 = 0;
    for (;;) {
        local_5 = local_4;
        local_4 = AddShotAngle(-1.0f);
        SimulateShot();
        local_2 = LandingDistanceXZ();
        if (local_2 >= g_landingDistance) {
            break;
        }
        if (local_2 < g_aimDistance) {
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

lower_angle_while_improving() {  // 07E6D
    var local_2, local_3, local_4, local_5;
    g_aimDistance = AimDistanceXZ();
    g_landingDistance = LandingDistanceXZ();
    local_2 = g_landingDistance;
    local_4 = ShotAngle();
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

cpu_ai_11(arg0, arg1) {
    var local_2, local_3;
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
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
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

event_12(arg0, arg1) {
    var local_2, local_3;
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
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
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

cpu_ai_13(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1029;
    g_dislikedKind2 = 1028;
    g_preferredDistance = 0;
    find_leading_human();
    g_targetKind = 0;
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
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
        local_2 = pick_best_aim_point(20.0f);
        break;
    case 3:
        local_2 = pick_best_aim_point(20.0f);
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

event_14(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.97f + RandomFloat() * 0.02f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1007;
    g_dislikedKind2 = 1006;
    g_preferredDistance = 0;
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = pick_best_aim_point(90.0f);
        break;
    case 1:
        local_2 = pick_best_aim_point(90.0f);
        break;
    case 2:
        local_2 = pick_best_aim_point(45.0f);
        break;
    case 3:
        if (!try_direct_shot()) {
            local_2 = pick_aim_point_nearest_target(30.0f);
        }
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

cpu_ai_15(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1004;
    g_likedKind2 = 1005;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1029;
    g_dislikedKind2 = 1028;
    g_preferredDistance = 0;
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = pick_best_aim_point(20.0f);
        break;
    case 1:
        g_preferredDistance = 10.0f;
        local_2 = pick_best_aim_point(180.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = pick_best_aim_point(90.0f);
        break;
    case 3:
        g_preferredDistance = 0;
        local_2 = pick_best_aim_point(20.0f);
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

event_16(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.95f + RandomFloat() * 0.04f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 0;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1007;
    g_dislikedKind2 = 1006;
    g_preferredDistance = 20.0f;
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!try_direct_shot()) {
            local_2 = pick_farthest_aim_point(15.0f);
        }
        break;
    case 1:
        if (!try_direct_shot()) {
            local_2 = pick_farthest_aim_point(10.0f);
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
            local_2 = pick_aim_point_nearest_target(180.0f);
        }
        break;
    }
    finish_cpu_aim(local_2);
    end;
}

event_17(arg0, arg1) {
    var local_2, local_3;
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
    local_3 = ActivePlayerStrokeIndex();
    if (local_3 >= 2) {
        if (PlayerScore(arg0) + 700 < g_bestHumanScore) {
            SetCpuAiScript(arg0, cpu_ai_11);
            sub_07EEF(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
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

cpu_ai_18(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1011;
    g_likedKind2 = 1021;
    g_likedKind3 = 1029;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1030;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    find_leading_human();
    g_targetKind = 0;
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = pick_best_aim_point(180.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = pick_best_aim_point(180.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = pick_best_aim_point(45.0f);
        break;
    case 3:
        g_preferredDistance = 0;
        local_2 = pick_best_aim_point(180.0f);
        break;
    case 4:
        local_2 = pick_best_aim_point(5.0f);
        break;
    case 5:
        local_2 = pick_best_aim_point(1.0f);
        break;
    case 6:
        local_2 = pick_best_aim_point(1.0f);
        break;
    case 7:
        local_2 = pick_best_aim_point(1.0f);
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    finish_cpu_aim(local_2);
    end;
}

cpu_ai_19(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1004;
    g_likedKind2 = 1011;
    g_likedKind3 = 1021;
    g_likedKind4 = 1029;
    g_dislikedKind1 = 1030;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    find_leading_human();
    g_targetKind = 0;
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = pick_best_aim_point(180.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = pick_best_aim_point(180.0f);
        break;
    case 2:
        g_preferredDistance = 30.0f;
        local_2 = pick_best_aim_point(60.0f);
        break;
    case 3:
        g_preferredDistance = 0;
        local_2 = pick_best_aim_point(180.0f);
        break;
    case 4:
        local_2 = pick_best_aim_point(5.0f);
        break;
    case 5:
        local_2 = pick_best_aim_point(1.0f);
        break;
    case 6:
        local_2 = pick_best_aim_point(1.0f);
        break;
    case 7:
        local_2 = pick_best_aim_point(1.0f);
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    finish_cpu_aim(local_2);
    end;
}

cpu_ai_20(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.95f + RandomFloat() * 0.04f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 1030;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1021;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    find_leading_human();
    g_targetKind = 0;
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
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
        local_2 = pick_best_aim_point(90.0f);
        break;
    case 3:
        local_2 = pick_best_aim_point(45.0f);
        break;
    case 4:
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 5:
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 6:
        local_2 = pick_aim_point_nearest_target(15.0f);
        break;
    case 7:
        local_2 = pick_aim_point_nearest_target(10.0f);
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    finish_cpu_aim(local_2);
    end;
}

cpu_ai_21(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1004;
    g_likedKind2 = 0;
    g_likedKind3 = 1029;
    g_likedKind4 = 1030;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 0;
    g_preferredDistance = 20.0f;
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 10.0f;
        local_2 = pick_best_aim_point(140.0f);
        break;
    case 1:
        g_preferredDistance = 5.0f;
        local_2 = pick_best_aim_point(210.0f);
        break;
    case 2:
        local_2 = pick_best_aim_point(60.0f);
        break;
    case 3:
        local_2 = pick_aim_point_nearest_target(20.0f);
        break;
    case 4:
        local_2 = pick_aim_point_nearest_target(10.0f);
        break;
    case 5:
        local_2 = pick_aim_point_nearest_target(1.0f);
        break;
    case 6:
        local_2 = pick_aim_point_nearest_target(1.0f);
        break;
    case 7:
        local_2 = pick_aim_point_nearest_target(180.0f);
        break;
    }
    finish_cpu_aim(local_2);
    end;
}

cpu_ai_22(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1004;
    g_likedKind2 = 1029;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1011;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    find_leading_human();
    g_targetKind = 0;
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = pick_best_aim_point(45.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 2:
        g_preferredDistance = 20.0f;
        local_2 = pick_best_aim_point(90.0f);
        break;
    case 3:
        g_preferredDistance = 20.0f;
        local_2 = pick_best_aim_point(1.0f);
        break;
    case 4:
        local_2 = pick_best_aim_point(20.0f);
        break;
    case 5:
        local_2 = pick_best_aim_point(180.0f);
        break;
    case 6:
        local_2 = pick_best_aim_point(180.0f);
        break;
    case 7:
        local_2 = pick_best_aim_point(10.0f);
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    finish_cpu_aim(local_2);
    end;
}

cpu_ai_23(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1007;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1004;
    g_dislikedKind2 = 1011;
    g_preferredDistance = 0;
    find_leading_human();
    g_targetKind = 0;
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = pick_best_aim_point(1.0f);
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
        local_2 = pick_best_aim_point(1.0f);
        break;
    case 4:
        local_2 = pick_best_aim_point(1.0f);
        break;
    case 5:
        local_2 = pick_best_aim_point(1.0f);
        break;
    case 6:
        local_2 = pick_best_aim_point(1.0f);
        break;
    case 7:
        local_2 = pick_best_aim_point(1.0f);
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    finish_cpu_aim(local_2);
    end;
}

cpu_ai_24(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1021;
    g_likedKind2 = 1016;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 1029;
    g_preferredDistance = 0;
    find_leading_human();
    g_targetKind = 0;
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = pick_best_aim_point(90.0f);
        break;
    case 1:
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 2:
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 3:
        local_2 = pick_best_aim_point(1.0f);
        break;
    case 4:
        local_2 = pick_best_aim_point(1.0f);
        break;
    case 5:
        local_2 = pick_best_aim_point(1.0f);
        break;
    case 6:
        local_2 = pick_best_aim_point(1.0f);
        break;
    case 7:
        local_2 = pick_best_aim_point(1.0f);
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    finish_cpu_aim(local_2);
    end;
}

cpu_ai_25(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1004;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1029;
    g_dislikedKind2 = 1021;
    g_preferredDistance = 25.0f;
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = pick_best_aim_point(40.0f);
        break;
    case 1:
        local_2 = pick_best_aim_point(10.0f);
        break;
    case 2:
        local_2 = pick_best_aim_point(10.0f);
        break;
    case 3:
        local_2 = pick_aim_point_nearest_target(20.0f);
        break;
    case 4:
        local_2 = pick_aim_point_nearest_target(10.0f);
        break;
    case 5:
        local_2 = pick_aim_point_nearest_target(10.0f);
        break;
    case 6:
        local_2 = pick_aim_point_nearest_target(10.0f);
        break;
    case 7:
        local_2 = pick_aim_point_nearest_target(180.0f);
        break;
    }
    finish_cpu_aim(local_2);
    end;
}

cpu_ai_26(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 1004;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1029;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    find_leading_human();
    g_targetKind = 0;
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 7.0f;
        local_2 = pick_best_aim_point(90.0f);
        break;
    case 1:
        g_preferredDistance = 10.0f;
        local_2 = pick_best_aim_point(180.0f);
        break;
    case 2:
        SetCpuPowerTarget(0.96f + RandomFloat() * 0.01f);
        local_2 = pick_best_aim_point(60.0f);
        break;
    case 3:
        SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
        local_2 = pick_best_aim_point(1.0f);
        break;
    case 4:
        local_2 = pick_best_aim_point(1.0f);
        break;
    case 5:
        local_2 = pick_best_aim_point(1.0f);
        break;
    case 6:
        local_2 = pick_best_aim_point(1.0f);
        break;
    case 7:
        local_2 = pick_best_aim_point(1.0f);
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    finish_cpu_aim(local_2);
    end;
}

cpu_ai_27(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1007;
    g_likedKind2 = 0;
    g_likedKind3 = 1005;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1027;
    g_dislikedKind2 = 1029;
    g_preferredDistance = 0;
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = pick_best_aim_point(180.0f);
        break;
    case 1:
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 2:
        local_2 = pick_best_aim_point(30.0f);
        break;
    case 3:
        local_2 = pick_aim_point_nearest_target(20.0f);
        break;
    case 4:
        local_2 = pick_aim_point_nearest_target(10.0f);
        break;
    case 5:
        local_2 = pick_aim_point_nearest_target(10.0f);
        break;
    case 6:
        local_2 = pick_aim_point_nearest_target(10.0f);
        break;
    case 7:
        local_2 = pick_aim_point_nearest_target(180.0f);
        break;
    }
    finish_cpu_aim(local_2);
    end;
}

sub_095CB() {
    var local_2, local_3, local_4, local_5, local_6, local_7;
    local_4 = PlayerCount();
    local_6 = AimZone();
    local_7 = StartZone();
    if (local_7 == 1 && local_6 == 2) {
        g_aimPointTable = 69;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case CHARACTER_SCOOTER:
                    local_5 = cpu_ai_13;
                    break;
                case CHARACTER_PICWICK:
                    local_5 = cpu_ai_15;
                    break;
                case CHARACTER_SLUGGY:
                    local_5 = cpu_ai_13;
                    break;
                case CHARACTER_PAN_PAN_1:
                    local_5 = cpu_ai_13;
                    break;
                case CHARACTER_PAN_PAN_2:
                    local_5 = cpu_ai_13;
                    break;
                case CHARACTER_TIPPI_1:
                    local_5 = cpu_ai_15;
                    break;
                case CHARACTER_TIPPI_2:
                    local_5 = cpu_ai_13;
                    break;
                case CHARACTER_LUNK_1:
                    local_5 = cpu_ai_13;
                    break;
                case CHARACTER_LUNK_2:
                    local_5 = cpu_ai_13;
                    break;
                case CHARACTER_PAPPY:
                    local_5 = cpu_ai_15;
                    break;
                case CHARACTER_PEPE_PAPPY_PAPOO:
                    local_5 = cpu_ai_13;
                    break;
                case CHARACTER_WADDLELOT_1:
                    local_5 = cpu_ai_13;
                    break;
                case CHARACTER_WADDLELOT_2:
                    local_5 = cpu_ai_13;
                    break;
                case CHARACTER_SPARKY_WHOOSH_1:
                    local_5 = cpu_ai_13;
                    break;
                case CHARACTER_SPARKY_WHOOSH_2:
                    local_5 = cpu_ai_13;
                    break;
                case CHARACTER_KOSMO_1:
                    local_5 = cpu_ai_15;
                    break;
                case CHARACTER_KOSMO_2:
                    local_5 = cpu_ai_13;
                    break;
                case CHARACTER_GUMBAH_GOO:
                    local_5 = cpu_ai_13;
                    break;
                case CHARACTER_KING_HIPPITY_HOP:
                    local_5 = cpu_ai_15;
                    break;
                case CHARACTER_CAPTAIN_OINKA:
                    local_5 = cpu_ai_13;
                    break;
                }
                SetCpuAiScript(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 1 && local_6 == 3) {
        g_aimPointTable = 70;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case CHARACTER_SCOOTER:
                    local_5 = cpu_ai_18;
                    break;
                case CHARACTER_PICWICK:
                    local_5 = cpu_ai_18;
                    break;
                case CHARACTER_SLUGGY:
                    local_5 = cpu_ai_19;
                    break;
                case CHARACTER_PAN_PAN_1:
                    local_5 = cpu_ai_18;
                    break;
                case CHARACTER_PAN_PAN_2:
                    local_5 = cpu_ai_18;
                    break;
                case CHARACTER_TIPPI_1:
                    local_5 = cpu_ai_18;
                    break;
                case CHARACTER_TIPPI_2:
                    local_5 = cpu_ai_19;
                    break;
                case CHARACTER_LUNK_1:
                    local_5 = cpu_ai_18;
                    break;
                case CHARACTER_LUNK_2:
                    local_5 = cpu_ai_18;
                    break;
                case CHARACTER_PAPPY:
                    local_5 = cpu_ai_18;
                    break;
                case CHARACTER_PEPE_PAPPY_PAPOO:
                    local_5 = cpu_ai_18;
                    break;
                case CHARACTER_WADDLELOT_1:
                    local_5 = cpu_ai_18;
                    break;
                case CHARACTER_WADDLELOT_2:
                    local_5 = cpu_ai_19;
                    break;
                case CHARACTER_SPARKY_WHOOSH_1:
                    local_5 = cpu_ai_18;
                    break;
                case CHARACTER_SPARKY_WHOOSH_2:
                    local_5 = cpu_ai_19;
                    break;
                case CHARACTER_KOSMO_1:
                    local_5 = cpu_ai_18;
                    break;
                case CHARACTER_KOSMO_2:
                    local_5 = cpu_ai_19;
                    break;
                case CHARACTER_GUMBAH_GOO:
                    local_5 = cpu_ai_18;
                    break;
                case CHARACTER_KING_HIPPITY_HOP:
                    local_5 = cpu_ai_19;
                    break;
                case CHARACTER_CAPTAIN_OINKA:
                    local_5 = cpu_ai_18;
                    break;
                }
                SetCpuAiScript(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 2 && local_6 == 1) {
        g_aimPointTable = 71;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case CHARACTER_SCOOTER:
                    local_5 = cpu_ai_20;
                    break;
                case CHARACTER_PICWICK:
                    local_5 = cpu_ai_20;
                    break;
                case CHARACTER_SLUGGY:
                    local_5 = cpu_ai_21;
                    break;
                case CHARACTER_PAN_PAN_1:
                    local_5 = cpu_ai_20;
                    break;
                case CHARACTER_PAN_PAN_2:
                    local_5 = cpu_ai_20;
                    break;
                case CHARACTER_TIPPI_1:
                    local_5 = cpu_ai_20;
                    break;
                case CHARACTER_TIPPI_2:
                    local_5 = cpu_ai_21;
                    break;
                case CHARACTER_LUNK_1:
                    local_5 = cpu_ai_20;
                    break;
                case CHARACTER_LUNK_2:
                    local_5 = cpu_ai_20;
                    break;
                case CHARACTER_PAPPY:
                    local_5 = cpu_ai_20;
                    break;
                case CHARACTER_PEPE_PAPPY_PAPOO:
                    local_5 = cpu_ai_20;
                    break;
                case CHARACTER_WADDLELOT_1:
                    local_5 = cpu_ai_20;
                    break;
                case CHARACTER_WADDLELOT_2:
                    local_5 = cpu_ai_21;
                    break;
                case CHARACTER_SPARKY_WHOOSH_1:
                    local_5 = cpu_ai_20;
                    break;
                case CHARACTER_SPARKY_WHOOSH_2:
                    local_5 = cpu_ai_21;
                    break;
                case CHARACTER_KOSMO_1:
                    local_5 = cpu_ai_20;
                    break;
                case CHARACTER_KOSMO_2:
                    local_5 = cpu_ai_20;
                    break;
                case CHARACTER_GUMBAH_GOO:
                    local_5 = cpu_ai_21;
                    break;
                case CHARACTER_KING_HIPPITY_HOP:
                    local_5 = cpu_ai_21;
                    break;
                case CHARACTER_CAPTAIN_OINKA:
                    local_5 = cpu_ai_20;
                    break;
                }
                SetCpuAiScript(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 2 && local_6 == 3) {
        g_aimPointTable = 72;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case CHARACTER_SCOOTER:
                    local_5 = cpu_ai_23;
                    break;
                case CHARACTER_PICWICK:
                    local_5 = cpu_ai_23;
                    break;
                case CHARACTER_SLUGGY:
                    local_5 = cpu_ai_23;
                    break;
                case CHARACTER_PAN_PAN_1:
                    local_5 = cpu_ai_23;
                    break;
                case CHARACTER_PAN_PAN_2:
                    local_5 = cpu_ai_22;
                    break;
                case CHARACTER_TIPPI_1:
                    local_5 = cpu_ai_23;
                    break;
                case CHARACTER_TIPPI_2:
                    local_5 = cpu_ai_23;
                    break;
                case CHARACTER_LUNK_1:
                    local_5 = cpu_ai_23;
                    break;
                case CHARACTER_LUNK_2:
                    local_5 = cpu_ai_23;
                    break;
                case CHARACTER_PAPPY:
                    local_5 = cpu_ai_23;
                    break;
                case CHARACTER_PEPE_PAPPY_PAPOO:
                    local_5 = cpu_ai_22;
                    break;
                case CHARACTER_WADDLELOT_1:
                    local_5 = cpu_ai_23;
                    break;
                case CHARACTER_WADDLELOT_2:
                    local_5 = cpu_ai_23;
                    break;
                case CHARACTER_SPARKY_WHOOSH_1:
                    local_5 = cpu_ai_23;
                    break;
                case CHARACTER_SPARKY_WHOOSH_2:
                    local_5 = cpu_ai_23;
                    break;
                case CHARACTER_KOSMO_1:
                    local_5 = cpu_ai_23;
                    break;
                case CHARACTER_KOSMO_2:
                    local_5 = cpu_ai_22;
                    break;
                case CHARACTER_GUMBAH_GOO:
                    local_5 = cpu_ai_22;
                    break;
                case CHARACTER_KING_HIPPITY_HOP:
                    local_5 = cpu_ai_23;
                    break;
                case CHARACTER_CAPTAIN_OINKA:
                    local_5 = cpu_ai_22;
                    break;
                }
                SetCpuAiScript(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 3 && local_6 == 1) {
        g_aimPointTable = 73;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case CHARACTER_SCOOTER:
                    local_5 = cpu_ai_24;
                    break;
                case CHARACTER_PICWICK:
                    local_5 = cpu_ai_24;
                    break;
                case CHARACTER_SLUGGY:
                    local_5 = cpu_ai_25;
                    break;
                case CHARACTER_PAN_PAN_1:
                    local_5 = cpu_ai_25;
                    break;
                case CHARACTER_PAN_PAN_2:
                    local_5 = cpu_ai_24;
                    break;
                case CHARACTER_TIPPI_1:
                    local_5 = cpu_ai_25;
                    break;
                case CHARACTER_TIPPI_2:
                    local_5 = cpu_ai_24;
                    break;
                case CHARACTER_LUNK_1:
                    local_5 = cpu_ai_24;
                    break;
                case CHARACTER_LUNK_2:
                    local_5 = cpu_ai_24;
                    break;
                case CHARACTER_PAPPY:
                    local_5 = cpu_ai_25;
                    break;
                case CHARACTER_PEPE_PAPPY_PAPOO:
                    local_5 = cpu_ai_24;
                    break;
                case CHARACTER_WADDLELOT_1:
                    local_5 = cpu_ai_24;
                    break;
                case CHARACTER_WADDLELOT_2:
                    local_5 = cpu_ai_24;
                    break;
                case CHARACTER_SPARKY_WHOOSH_1:
                    local_5 = cpu_ai_24;
                    break;
                case CHARACTER_SPARKY_WHOOSH_2:
                    local_5 = cpu_ai_24;
                    break;
                case CHARACTER_KOSMO_1:
                    local_5 = cpu_ai_25;
                    break;
                case CHARACTER_KOSMO_2:
                    local_5 = cpu_ai_24;
                    break;
                case CHARACTER_GUMBAH_GOO:
                    local_5 = cpu_ai_24;
                    break;
                case CHARACTER_KING_HIPPITY_HOP:
                    local_5 = cpu_ai_25;
                    break;
                case CHARACTER_CAPTAIN_OINKA:
                    local_5 = cpu_ai_24;
                    break;
                }
                SetCpuAiScript(local_2, local_5);
            }
            local_2 += 1;
        }
    } else {
        g_aimPointTable = 74;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case CHARACTER_SCOOTER:
                    local_5 = cpu_ai_26;
                    break;
                case CHARACTER_PICWICK:
                    local_5 = cpu_ai_26;
                    break;
                case CHARACTER_SLUGGY:
                    local_5 = cpu_ai_27;
                    break;
                case CHARACTER_PAN_PAN_1:
                    local_5 = cpu_ai_26;
                    break;
                case CHARACTER_PAN_PAN_2:
                    local_5 = cpu_ai_26;
                    break;
                case CHARACTER_TIPPI_1:
                    local_5 = cpu_ai_26;
                    break;
                case CHARACTER_TIPPI_2:
                    local_5 = cpu_ai_26;
                    break;
                case CHARACTER_LUNK_1:
                    local_5 = cpu_ai_27;
                    break;
                case CHARACTER_LUNK_2:
                    local_5 = cpu_ai_26;
                    break;
                case CHARACTER_PAPPY:
                    local_5 = cpu_ai_27;
                    break;
                case CHARACTER_PEPE_PAPPY_PAPOO:
                    local_5 = cpu_ai_26;
                    break;
                case CHARACTER_WADDLELOT_1:
                    local_5 = cpu_ai_27;
                    break;
                case CHARACTER_WADDLELOT_2:
                    local_5 = cpu_ai_26;
                    break;
                case CHARACTER_SPARKY_WHOOSH_1:
                    local_5 = cpu_ai_26;
                    break;
                case CHARACTER_SPARKY_WHOOSH_2:
                    local_5 = cpu_ai_26;
                    break;
                case CHARACTER_KOSMO_1:
                    local_5 = cpu_ai_27;
                    break;
                case CHARACTER_KOSMO_2:
                    local_5 = cpu_ai_26;
                    break;
                case CHARACTER_GUMBAH_GOO:
                    local_5 = cpu_ai_26;
                    break;
                case CHARACTER_KING_HIPPITY_HOP:
                    local_5 = cpu_ai_26;
                    break;
                case CHARACTER_CAPTAIN_OINKA:
                    local_5 = cpu_ai_27;
                    break;
                }
                SetCpuAiScript(local_2, local_5);
            }
            local_2 += 1;
        }
    }
    return;
}
