// ice1.db: 33 events, 105 subroutines (tools/kerovm_decompile.py)

sub_0073E() {
    var local_2, local_3;
    local_3 = GetLevelEffectActor(0);
    if (local_3) {
        SetActorFlags(local_3, ACTOR_FLAG_DYNAMIC);
        AllocTaskAndApplySpawnTemplateInline1(local_3, 0, 2, 17);
        StepTrailPool(local_3, 1, 2, 19);
        AllocTaskAndApplySpawnTemplateInline1(local_3, 2, 2, 18);
        AllocTaskAndApplySpawnTemplate(local_3, 3, 10, 20, GetActor(27));
        SetTaskParticleSpin(local_3, 3, 60.0f);
        SetTaskFlags(local_3, 3, PARTICLE_TASK_JITTER_ALONG_VELOCITY);
        SetTaskFlags(local_3, -1, PARTICLE_TASK_PAUSED);
    }
    return local_2;
}

sub_007C5(arg0, arg1, arg2) {
    var local_2;
    if (arg0) {
        local_2 = AllocActor(5, arg0, -1);
        if (local_2) {
            ClearActorFlags(local_2, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
            SetActorPosFromExtraData(arg0, local_2, 0);
            if (arg1 == 1) {
                StepTrailPool(local_2, 0, 4, 21);
            } else {
                StepTrailPool(local_2, 0, 4, 22);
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

sub_00848(arg0, arg1) {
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

sub_009BD(arg0) {
    var local_2, local_3, local_4;
    local_3 = AllocActor(5, arg0, 1 | HI);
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
            SpawnQuadParticleTask(local_3, 0, 3, 26, GetActor(24));
            SetTaskDrawFlags(local_3, 0, 2);
            AllocTaskAndApplySpawnTemplateInline1(local_3, 1, 15, 27);
            AllocTaskAndApplySpawnTemplateInline1(local_3, 2, 15, 28);
            SetTaskColorSpread(local_3, 2, 1.0f, 1.0f, 1.0f, 0.54f);
        }
    }
    local_2 = local_3;
    return local_2;
}

sub_00A85(arg0) {
    var local_2, local_3, local_4;
    local_3 = AllocActor(5, arg0, 1 | HI);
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
            AllocTaskAndApplySpawnTemplateInline1(local_3, 0, 4, 29);
            SpawnQuadParticleTask(local_3, 1, 4, 30, GetActor(639));
            SetTaskDrawFlags(local_3, 1, 2);
        }
    }
    local_2 = local_3;
    return local_2;
}

sub_011D4(arg0) {
    var local_2, local_3;
    local_2 = GetActor(arg0);
    InitFly(arg0, 3, Random() % 1);
    local_3 = GetFlyKind(local_2);
    if (local_3 == FLY_KIND_GOLD) {
        sub_009BD(local_2);
    } else if (local_3 == FLY_KIND_POISON) {
        sub_00A85(local_2);
    }
    return;
}

sub_0121C(arg0) {
    var local_2, local_3;
    local_2 = 0;
    local_3 = FindNthChildOfType(arg0, 5, local_2);
    while (local_3) {
        SetActorFlags(local_3, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        local_2 = local_2 + 1;
        local_3 = FindNthChildOfType(arg0, 5, local_2);
    }
    return;
}

sub_0167D(arg0) {
    SetMysterySpaceBobMode(arg0, 1);
    return;
}

sub_016E0(arg0, arg1, arg2, arg3, arg4, arg5) {
    StartSceneViewDuel(arg0, arg1, arg2, arg3, arg4, 0, arg5, 1);
    return;
}

sub_016FA(arg0, arg1, arg2, arg3, arg4, arg5, arg6) {
    StartSceneViewDuel(arg1, arg0, arg2, arg3, arg4 + 0.5f, arg5, arg6, 0);
    return;
}

sub_017A0(arg0, arg1, arg2, arg3, arg4, arg5, arg6) {
    StartSceneViewDuel(arg0, arg1, arg2, arg3, arg4, arg5, arg6, 1);
    return;
}

sub_01ECD(arg0) {
    var local_2, local_3, local_4, local_5, local_6, local_7, local_8, local_9, local_10, local_11, local_12;
    SetActorFlags(arg0, ACTOR_FLAG_DISABLED);
    local_4 = GetActor(7);
    local_11 = FindNthChildOfType(local_4, 5, 1);
    if (local_11) {
        SetActorFlags(local_11, ACTOR_FLAG_HIDDEN);
    }
    EnterLevelCameraPhase();
    SetMusicStreamVolumeRamp(62, 500);
    PlayUISound(336);
    Wait(10);
    local_12 = GetActivePlayer();
    while (LevelSubState() == 6) {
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
            local_5 = AllocActor(5, local_4, -1);
            local_6 = AllocAnimationNode(local_4, 11, 0);
            ClearActorFlags(local_5, ACTOR_FLAG_HIDDEN);
            SetAnimationTarget(local_6, local_5);
            SetAnimationPlacePoint(local_6, 0, 1.0f, 0);
            SetAnimationPlaceRotation(local_6, 1, 0);
            StepTrailPool(local_5, 1, 3, 49);
            SetTaskFlags(local_5, 1, PARTICLE_TASK_LOCAL_SPACE);
            Wait(5);
            local_7 = AllocActor(5, local_4, -1);
            local_8 = AllocAnimationNode(local_4, 11, 0);
            ClearActorFlags(local_7, ACTOR_FLAG_HIDDEN);
            SetAnimationTarget(local_8, local_7);
            SetAnimationPlacePoint(local_8, 0, -1.3f, 0);
            SetAnimationPlaceRotation(local_8, 1, 0);
            StepTrailPool(local_7, 0, 4, 51);
            StepTrailPool(local_7, 1, 4, 52);
            StepTrailPool(local_7, 2, 4, 53);
            Wait(5);
            if (ActivePlayerStrokeIndex() == 0) {
                PlayUISound(371);
            } else {
                PlayUISound(370);
            }
            Wait(15);
            SetTaskFlags(local_5, 1, PARTICLE_TASK_PAUSED);
            Wait(40);
            local_9 = AllocActor(5, local_4, -1);
            local_10 = AllocAnimationNode(local_4, 11, 0);
            ClearActorFlags(local_9, ACTOR_FLAG_HIDDEN);
            SetAnimationTarget(local_10, local_9);
            SetAnimationPlacePoint(local_10, 0, 1.0f, 0);
            SetAnimationPlaceRotation(local_10, 1, 0);
            AllocTaskAndApplySpawnTemplateInlineQuantized1(local_9, 1, 150, 56, 19);
            Wait(5);
            StepTrailPool(local_9, 0, 2, 54);
            StepTrailPool(local_5, 2, 2, 50);
            SetTaskFlags(local_5, 2, PARTICLE_TASK_LOCAL_SPACE);
            Wait(5);
            AllocTaskAndApplySpawnTemplateInline1(local_5, 3, 2, 55);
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
            sub_05557();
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

sub_02284() {
    var local_2, local_4, local_5, local_6;
    local_2 = AimZone();
    if (local_2 > 0) {
        local_4 = GetActor(7);
        RelinkActorPoolNode(local_4, 0);
        PlaceActorAtAimTarget(local_4, 0, 1.0f, 0);
        local_5 = AllocActor(5, local_4, -1);
        if (local_5) {
            AllocTaskAndApplySpawnTemplateInlineQuantized1(local_5, 0, 64, 59, 9);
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
        local_4 = AllocActor(5, 0, -1);
        PlaceActorAtAimTarget(local_4, 0, -0.1f, 0);
        ClearActorFlags(local_4, ACTOR_FLAG_HIDDEN);
        SetActorFlags(local_4, ACTOR_FLAG_DEFER_DRAW);
        StepTrailPool(local_4, 0, 0, 57);
        StepTrailPool(local_4, 1, 0, 58);
        local_4 = GetActor(29);
        PlaceActorAtAimTarget(local_4, 0, -0.2f, 0);
        QueueLateTimedShapeNode(local_4, 60);
    }
    return;
}

sub_023E0(arg0, arg1) {
    var local_2, local_3;
    local_2 = ScoreComboEvent(1, arg1);
    local_3 = SpawnNumberPopup(0, 2, 0, local_2, arg0);
    SetNumberPopupMode(local_3, 1, 3.0f, 0);
    AddToScore(local_2);
    return;
}

sub_0241C(arg0, arg1) {
    var local_2, local_3, local_4;
    local_4 = ActiveFrog();
    local_2 = ScoreComboEvent(3, arg1);
    local_3 = SpawnNumberPopup(0, 2, 0, local_2, local_4);
    SetNumberPopupMode(local_3, 1, 3.0f, 0);
    SetActorPos(local_3, 0, 0.5f, 0);
    AddToScore(local_2);
    return;
}

sub_02564(arg0, arg1) {
    var local_2, local_3;
    local_2 = ScoreComboEvent(16, arg1);
    local_3 = SpawnNumberPopup(0, 2, 0, local_2, arg0);
    SetNumberPopupMode(local_3, 1, 3.0f, 0);
    SetActorPos(local_3, 0, 1.0f, 0);
    AddToScore(local_2);
    return;
}

sub_02929(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(43, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 3.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToScore(local_3);
    return;
}

sub_029DB(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(41, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 2.0f, 0);
    SetActorPos(local_4, 0, 0.5f, 0);
    AddToScore(local_3);
    return;
}

sub_02FCA(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(46, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, arg0);
    SetNumberPopupMode(local_4, 1, 3.0f, 0);
    SetActorPos(local_4, 0, 0.8f, -0.5f);
    AddToScore(local_3);
    return;
}

sub_03025(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(47, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 1.0f, 0);
    SetActorPos(local_4, 0, 0.5f, 0);
    AddToScore(local_3);
    return;
}

sub_031A2() {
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

sub_0326E(arg0) {
    var local_2;
    local_2 = RollWeightedTable(arg0);
    return local_2;
}

script_03283(arg0, arg1) {
    PlayUISound(arg1 + 196);
    Wait(13);
    SetShapePrimitiveTexture(arg0, 5, 0, 2);
    Wait(68);
    SetShapePrimitiveTexture(arg0, 5, 0, 1);
    end_event();
    return;
}

script_032BC(arg0, arg1) {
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

script_0330A(arg0, arg1) {
    PlayUISound(arg1 + 198);
    Wait(23);
    SetShapePrimitiveTexture(arg0, 5, 0, 3);
    Wait(35);
    SetShapePrimitiveTexture(arg0, 5, 0, 1);
    end_event();
    return;
}

script_03343(arg0, arg1) {
    PlayUISound(arg1 + 199);
    Wait(6);
    SetShapePrimitiveTexture(arg0, 5, 0, 4);
    Wait(129);
    end_event();
    return;
}

script_0336E(arg0, arg1) {
    PlayUISound(arg1 + 200);
    Wait(7);
    SetShapePrimitiveTexture(arg0, 5, 0, 5);
    Wait(139);
    end_event();
    return;
}

script_03399(arg0, arg1) {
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

script_03426(arg0, arg1) {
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

script_034B3(arg0, arg1) {
    PlayUISound(arg1 + 175);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 5, 1, 5);
    Wait(18);
    SetShapePrimitiveTexture(arg0, 5, 1, 1);
    end_event();
    return;
}

script_034EC(arg0, arg1) {
    PlayUISound(arg1 + 176);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 5, 1, 7);
    Wait(44);
    SetShapePrimitiveTexture(arg0, 5, 1, 8);
    Wait(34);
    end_event();
    return;
}

script_0352C(arg0, arg1) {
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

script_035B9(arg0, arg1) {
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

script_03646(arg0, arg1) {
    PlayUISound(arg1 + 175);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 3, 0, 5);
    Wait(18);
    SetShapePrimitiveTexture(arg0, 3, 0, 1);
    end_event();
    return;
}

script_0367F(arg0, arg1) {
    PlayUISound(arg1 + 176);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    Wait(44);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(34);
    end_event();
    return;
}

script_036BF(arg0, arg1) {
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

script_03722(arg0, arg1) {
    PlayUISound(arg1 + 183);
    Wait(3);
    SetShapePrimitiveTexture(arg0, 5, 0, 2);
    Wait(51);
    SetShapePrimitiveTexture(arg0, 5, 0, 0);
    end_event();
    return;
}

script_0375B(arg0, arg1) {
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

script_037BE(arg0, arg1) {
    PlayUISound(arg1 + 185);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 5, 0, 4);
    Wait(19);
    SetShapePrimitiveTexture(arg0, 5, 0, 5);
    Wait(17);
    end_event();
    return;
}

script_037FE(arg0, arg1) {
    PlayUISound(arg1 + 135);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(52);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

script_03837(arg0, arg1) {
    PlayUISound(arg1 + 136);
    Wait(15);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(44);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

script_03870(arg0, arg1) {
    PlayUISound(arg1 + 137);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

script_038A9(arg0, arg1) {
    PlayUISound(arg1 + 138);
    Wait(26);
    SetShapePrimitiveTexture(arg0, 0, 0, 3);
    end_event();
    return;
}

script_038CD(arg0, arg1) {
    PlayUISound(arg1 + 135);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(52);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

script_03906(arg0, arg1) {
    PlayUISound(arg1 + 136);
    Wait(15);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(44);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

script_0393F(arg0, arg1) {
    PlayUISound(arg1 + 137);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

script_03978(arg0, arg1) {
    PlayUISound(arg1 + 138);
    Wait(26);
    SetShapePrimitiveTexture(arg0, 0, 0, 3);
    end_event();
    return;
}

script_0399C(arg0, arg1) {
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

script_039FF(arg0, arg1) {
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

script_03A4D(arg0, arg1) {
    PlayUISound(arg1 + 165);
    SetShapePrimitiveTexture(arg0, 2, 0, 7);
    Wait(32);
    SetShapePrimitiveTexture(arg0, 2, 0, 13);
    Wait(31);
    SetShapePrimitiveTexture(arg0, 2, 0, 1);
    end_event();
    return;
}

script_03A94(arg0, arg1) {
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

script_03AE2(arg0, arg1) {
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

script_03B45(arg0, arg1) {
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

script_03B93(arg0, arg1) {
    PlayUISound(arg1 + 165);
    SetShapePrimitiveTexture(arg0, 2, 0, 7);
    Wait(32);
    SetShapePrimitiveTexture(arg0, 2, 0, 13);
    Wait(31);
    SetShapePrimitiveTexture(arg0, 2, 0, 1);
    end_event();
    return;
}

script_03BDA(arg0, arg1) {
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

script_03C28(arg0, arg1) {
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

script_03C7D(arg0, arg1) {
    PlayUISound(arg1 + 85);
    end_event();
    return;
}

script_03C8C(arg0, arg1) {
    PlayUISound(arg1 + 86);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 3, 1, 1);
    Wait(10);
    SetShapePrimitiveTexture(arg0, 3, 1, 0);
    end_event();
    return;
}

script_03CC5(arg0, arg1) {
    PlayUISound(arg1 + 87);
    Wait(19);
    SetShapePrimitiveTexture(arg0, 3, 1, 1);
    Wait(111);
    SetShapePrimitiveTexture(arg0, 3, 1, 0);
    end_event();
    return;
}

script_03CFE(arg0, arg1) {
    PlayUISound(arg1 + 154);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(50);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

script_03D37(arg0, arg1) {
    PlayUISound(arg1 + 155);
    Wait(6);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

script_03D70(arg0, arg1) {
    PlayUISound(arg1 + 156);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

script_03DA9(arg0, arg1) {
    PlayUISound(arg1 + 157);
    Wait(25);
    SetActorShapeHidden(arg0, 6, 1);
    Wait(50);
    SetActorShapeHidden(arg0, 6, 0);
    end_event();
    return;
}

script_03DDE(arg0, arg1) {
    StartSfx(arg1 + 145, 90);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(50);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

script_03E1A(arg0, arg1) {
    StartSfx(arg1 + 146, 90);
    Wait(6);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

script_03E56(arg0, arg1) {
    StartSfx(arg1 + 147, 90);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

script_03E92(arg0, arg1) {
    StartSfx(arg1 + 148, 90);
    Wait(25);
    SetActorShapeHidden(arg0, 6, 1);
    Wait(45);
    SetActorShapeHidden(arg0, 6, 0);
    end_event();
    return;
}

script_03ECA(arg0, arg1) {
    Wait(1);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(50);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

script_03EF9(arg0, arg1) {
    Wait(6);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

script_03F28(arg0, arg1) {
    Wait(5);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

script_03F57(arg0, arg1) {
    Wait(25);
    SetActorShapeHidden(arg0, 6, 1);
    Wait(45);
    SetActorShapeHidden(arg0, 6, 0);
    end_event();
    return;
}

script_03F82(arg0, arg1) {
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

script_03FE5(arg0, arg1) {
    PlayUISound(arg1 + 94);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 0, 0, 7);
    Wait(15);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

script_0401E(arg0, arg1) {
    PlayUISound(arg1 + 95);
    Wait(4);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    Wait(45);
    SetShapePrimitiveTexture(arg0, 0, 0, 0);
    end_event();
    return;
}

script_04057(arg0, arg1) {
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

script_040A5(arg0, arg1) {
    PlayUISound(arg1 + 12);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 3, 0, 2);
    Wait(135);
    end_event();
    return;
}

script_040D0(arg0, arg1) {
    PlayUISound(arg1 + 13);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 3, 0, 3);
    Wait(151);
    end_event();
    return;
}

script_040FB(arg0, arg1) {
    PlayUISound(arg1 + 14);
    Wait(24);
    SetShapePrimitiveTexture(arg0, 3, 0, 4);
    Wait(111);
    end_event();
    return;
}

script_04126(arg0, arg1) {
    PlayUISound(arg1 + 15);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 3, 0, 5);
    Wait(474);
    end_event();
    return;
}

script_04151(arg0, arg1) {
    PlayUISound(arg1 + 4);
    Wait(6);
    SetShapePrimitiveTexture(arg0, 0, 0, 3);
    Wait(59);
    SetShapePrimitiveTexture(arg0, 0, 0, 4);
    Wait(80);
    end_event();
    return;
}

script_04191(arg0, arg1) {
    PlayUISound(arg1 + 5);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 0, 0, 4);
    Wait(145);
    end_event();
    return;
}

script_041BC(arg0, arg1) {
    PlayUISound(arg1 + 6);
    Wait(11);
    SetShapePrimitiveTexture(arg0, 0, 0, 4);
    Wait(168);
    end_event();
    return;
}

script_041E7(arg0, arg1) {
    PlayUISound(arg1 + 7);
    Wait(6);
    SetShapePrimitiveTexture(arg0, 0, 0, 3);
    Wait(157);
    SetShapePrimitiveTexture(arg0, 0, 0, 6);
    Wait(162);
    end_event();
    return;
}

sub_053F1() {
    var local_2, local_3, local_4, local_5;
    local_2 = AimZone();
    local_3 = ActivePlayerCharacter();
    local_4 = ActivePlayerGimmick1();
    local_5 = ActivePlayerGimmick2();
    switch (local_2) {
    case 1:
        SetActorPos(local_3, 11.12f, 2.5f, 5.485f);
        if (local_4) {
            SetActorPos(local_4, 11.12f, 2.5f, 5.485f);
        }
        if (local_5) {
            SetActorPos(local_5, 11.12f, 2.5f, 5.485f);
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
        SetActorPos(local_3, 59.42f, 1.0f, 12.21f);
        if (local_4) {
            SetActorPos(local_4, 59.42f, 1.0f, 12.21f);
        }
        if (local_5) {
            SetActorPos(local_5, 59.42f, 1.0f, 12.21f);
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
        SetActorPos(local_3, 6.7f, 3.0f, 43.23f);
        if (local_4) {
            SetActorPos(local_4, 6.7f, 3.0f, 43.23f);
        }
        if (local_5) {
            SetActorPos(local_5, 6.7f, 3.0f, 43.23f);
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

sub_05557() {
    var local_2, local_3, local_5, local_6, local_7, local_8, local_9, local_10, local_11, local_12, local_13, local_14, local_15, local_16, local_17, local_18;
    sub_053F1();
    local_10 = ActivePlayerCharacter();
    local_2 = ActivePlayerStrokeIndex();
    local_3 = AimZone();
    local_5 = 0;
    local_6 = 0;
    local_7 = 0;
    local_12 = GetActivePlayer();
    local_10 = ActivePlayerCharacter();
    local_14 = ActivePlayerGimmick1();
    local_15 = ActivePlayerGimmick2();
    local_18 = PlayerCharacterKind(local_12);
    local_11 = PlayerScore(local_12);
    local_8 = ActivePlayerStrokeIndex();
    if (local_8 == 0) {
        local_17 = 8;
    } else {
        local_13 = PlayerCount();
        while (local_5 < local_13) {
            if (local_5 != local_12) {
                if (PlayerFinished(local_5)) {
                    local_16 = PlayerScore(local_5);
                    if (local_11 < local_16) {
                        local_6 = 1;
                    } else if (local_11 == local_16 && local_6 != 1) {
                        local_6 = 2;
                    }
                } else {
                    local_7 += 1;
                }
            }
            local_5 += 1;
        }
        if (local_13 - 1 == local_7) {
            local_17 = 9;
        } else if (local_6 == 2) {
            local_17 = 9;
        } else if (local_6 == 1) {
            if (local_18 == 0 || local_18 == 13 || local_18 == 14) {
                local_17 = 11;
            } else {
                local_17 = 10;
            }
        } else if (local_6 == 0) {
            local_17 = 7;
        }
    }
    ClearActorFlags(local_10, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    if (local_14) {
        ClearActorFlags(local_14, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    }
    if (local_15) {
        ClearActorFlags(local_15, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    }
    ActivateView(1);
    SetCameraMode(4);
    switch (local_3) {
    case 1:
        SetCameraAxisAngle(0.652f, -0.748f, -0.117f, 0.259f);
        SetCameraEye(10.42f, 3.15f, 2.39f);
        FaceToward(local_10, 10.42f, 3.15f, 2.39f);
        if (local_14) {
            FaceToward(local_14, 10.42f, 3.15f, 2.39f);
        }
        if (local_15) {
            FaceToward(local_15, 10.42f, 3.15f, 2.39f);
        }
        break;
    case 2:
        SetCameraAxisAngle(0.022f, 0.999f, 0.017f, 1.307f);
        SetCameraEye(62.55f, 1.91f, 11.39f);
        FaceToward(local_10, 62.55f, 1.91f, 11.39f);
        if (local_14) {
            FaceToward(local_14, 62.55f, 1.91f, 11.39f);
        }
        if (local_15) {
            FaceToward(local_15, 62.55f, 1.91f, 11.39f);
        }
        break;
    case 3:
        SetCameraAxisAngle(0.034f, 0.997f, -0.067f, 3.718f);
        SetCameraEye(5.08f, 3.77f, 45.47f);
        FaceToward(local_10, 5.08f, 3.77f, 45.47f);
        if (local_14) {
            FaceToward(local_14, 5.08f, 3.77f, 45.47f);
        }
        if (local_15) {
            FaceToward(local_15, 5.08f, 3.77f, 45.47f);
        }
        break;
    }
    SetActorSubtype(local_10, 7);
    SwitchAnimAndHold(local_10, local_17);
    if (local_14) {
        SetActorSubtype(local_14, 7);
        SwitchAnimAndHold(local_14, local_17);
    }
    if (local_15) {
        SetActorSubtype(local_15, 7);
        SwitchAnimAndHold(local_15, local_17);
    }
    if (local_18 == 18) {
        SetActorShapeHidden(local_10, 5, 0);
    } else if (local_18 == 19) {
        SetActorShapeHidden(local_10, 6, 0);
    }
    local_9 = 0;
    if (local_17 == 8) {
        switch (local_18) {
        case 0:
            StartScript(script_03283, local_10, local_9);
            break;
        case 1:
            StartScript(script_036BF, local_10, local_9);
            break;
        case 2:
            StartScript(script_03C28, local_10, local_9);
            break;
        case 3:
            StartScript(script_03399, local_10, local_9);
            break;
        case 4:
            StartScript(script_0352C, local_10, local_9);
            break;
        case 7:
            StartScript(script_037FE, local_10, local_9);
            break;
        case 8:
            StartScript(script_038CD, local_10, local_9);
            break;
        case 5:
            StartScript(script_0399C, local_10, local_9);
            break;
        case 6:
            StartScript(script_03AE2, local_10, local_9);
            break;
        case 9:
            StartScript(script_03CFE, local_10, local_9);
            break;
        case 10:
            StartScript(script_03DDE, local_10, local_9);
            if (local_14) {
                StartScript(script_03ECA, local_14, 0);
            }
            if (local_15) {
                StartScript(script_03ECA, local_15, 0);
            }
            break;
        case 15:
            StartSfx(local_9 + 126, 100);
            break;
        case 16:
            StartSfx(local_9 + 126, 100);
            break;
        case 11:
            PlayUISound(local_9 + 115);
            break;
        case 12:
            PlayUISound(local_9 + 115);
            break;
        case 13:
            PlayUISound(local_9 + 104);
            break;
        case 14:
            PlayUISound(local_9 + 104);
            break;
        case 17:
            StartScript(script_03F82, local_10, local_9);
            break;
        case 18:
            StartScript(script_040A5, local_10, local_9);
            break;
        case 19:
            StartScript(script_04151, local_10, local_9);
            break;
        }
    } else if (local_17 == 7) {
        switch (local_18) {
        case 0:
            StartScript(script_032BC, local_10, local_9);
            break;
        case 1:
            StartScript(script_03722, local_10, local_9);
            break;
        case 2:
            StartScript(script_03C7D, local_10, local_9);
            break;
        case 3:
            StartScript(script_03426, local_10, local_9);
            break;
        case 4:
            StartScript(script_035B9, local_10, local_9);
            break;
        case 7:
            StartScript(script_03837, local_10, local_9);
            break;
        case 8:
            StartScript(script_03906, local_10, local_9);
            break;
        case 5:
            StartScript(script_039FF, local_10, local_9);
            break;
        case 6:
            StartScript(script_03B45, local_10, local_9);
            break;
        case 9:
            StartScript(script_03D37, local_10, local_9);
            break;
        case 10:
            StartScript(script_03E1A, local_10, local_9);
            if (local_14) {
                StartScript(script_03EF9, local_14, 0);
            }
            if (local_15) {
                StartScript(script_03EF9, local_15, 0);
            }
            break;
        case 15:
            StartSfx(local_9 + 127, 100);
            break;
        case 16:
            StartSfx(local_9 + 127, 100);
            break;
        case 11:
            PlayUISound(local_9 + 116);
            break;
        case 12:
            PlayUISound(local_9 + 116);
            break;
        case 13:
            PlayUISound(local_9 + 105);
            break;
        case 14:
            PlayUISound(local_9 + 105);
            break;
        case 17:
            StartScript(script_03FE5, local_10, local_9);
            break;
        case 18:
            StartScript(script_040D0, local_10, local_9);
            break;
        case 19:
            StartScript(script_04191, local_10, local_9);
            break;
        }
    } else if (local_17 == 9) {
        switch (local_18) {
        case 0:
            StartScript(script_0330A, local_10, local_9);
            break;
        case 1:
            StartScript(script_0375B, local_10, local_9);
            break;
        case 2:
            StartScript(script_03C8C, local_10, local_9);
            break;
        case 3:
            StartScript(script_034B3, local_10, local_9);
            break;
        case 4:
            StartScript(script_03646, local_10, local_9);
            break;
        case 7:
            StartScript(script_03870, local_10, local_9);
            break;
        case 8:
            StartScript(script_0393F, local_10, local_9);
            break;
        case 5:
            StartScript(script_03A4D, local_10, local_9);
            break;
        case 6:
            StartScript(script_03B93, local_10, local_9);
            break;
        case 9:
            StartScript(script_03D70, local_10, local_9);
            break;
        case 10:
            StartScript(script_03E56, local_10, local_9);
            if (local_14) {
                StartScript(script_03F28, local_14, 0);
            }
            if (local_15) {
                StartScript(script_03F28, local_15, 0);
            }
            break;
        case 15:
            StartSfx(local_9 + 128, 100);
            break;
        case 16:
            StartSfx(local_9 + 128, 100);
            break;
        case 11:
            PlayUISound(local_9 + 120);
            break;
        case 12:
            PlayUISound(local_9 + 120);
            break;
        case 13:
            PlayUISound(local_9 + 106);
            break;
        case 14:
            PlayUISound(local_9 + 106);
            break;
        case 17:
            StartScript(script_0401E, local_10, local_9);
            break;
        case 18:
            StartScript(script_040FB, local_10, local_9);
            break;
        case 19:
            StartScript(script_041BC, local_10, local_9);
            break;
        }
    } else if (local_17 == 10) {
        switch (local_18) {
        case 0:
            StartScript(script_03343, local_10, local_9);
            break;
        case 1:
            StartScript(script_037BE, local_10, local_9);
            break;
        case 2:
            StartScript(script_03CC5, local_10, local_9);
            break;
        case 3:
            StartScript(script_034EC, local_10, local_9);
            break;
        case 4:
            StartScript(script_0367F, local_10, local_9);
            break;
        case 7:
            StartScript(script_038A9, local_10, local_9);
            break;
        case 8:
            StartScript(script_03978, local_10, local_9);
            break;
        case 5:
            StartScript(script_03A94, local_10, local_9);
            break;
        case 6:
            StartScript(script_03BDA, local_10, local_9);
            break;
        case 9:
            StartScript(script_03DA9, local_10, local_9);
            break;
        case 10:
            StartScript(script_03E92, local_10, local_9);
            if (local_14) {
                StartScript(script_03F57, local_14, 0);
            }
            if (local_15) {
                StartScript(script_03F57, local_15, 0);
            }
            break;
        case 15:
            StartSfx(local_9 + 129, 100);
            break;
        case 16:
            StartSfx(local_9 + 129, 100);
            break;
        case 11:
            PlayUISound(local_9 + 117);
            break;
        case 12:
            PlayUISound(local_9 + 117);
            break;
        case 13:
            PlayUISound(local_9 + 107);
            break;
        case 14:
            PlayUISound(local_9 + 107);
            break;
        case 17:
            StartScript(script_04057, local_10, local_9);
            break;
        case 18:
            StartScript(script_04126, local_10, local_9);
            break;
        case 19:
            StartScript(script_041E7, local_10, local_9);
            break;
        }
    } else {
        switch (local_18) {
        case 0:
            StartScript(script_0336E, local_10, local_9);
            break;
        case 13:
            PlayUISound(local_9 + 108);
            break;
        case 14:
            PlayUISound(local_9 + 108);
            break;
        }
    }
    while (!(GetModelFlags(local_10) & MODEL_ANIM_DONE)) {
        Wait(1);
    }
    Wait(20);
    RecordPlayerTurn();
    Wait(2);
    SetActorSubtype(local_10, 1);
    if (local_14) {
        SetActorSubtype(local_14, 1);
    }
    if (local_15) {
        SetActorSubtype(local_15, 1);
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
    sub_01ECD(arg0);
    end;
}

event_1(arg0, arg1) {
    var local_2, local_3;
    local_3 = GetActivePlayer();
    switch (arg0) {
    case 0:
        break;
    case 1:
        sub_029DB(0, 0);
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
        sub_02929(0, 0);
        if (GetLastUsedItem(local_3) != ITEM_FROG_GUARD || local_2 != FROG_KIND_FLY_GUY || local_2 != FROG_KIND_SCRAPPY) {
            SetFrogEnergy(FROG_ENERGY_TIRED);
        }
        break;
    case 9:
        sub_03025(0, 0);
        break;
    }
    end;
}

event_2(arg0, arg1) {
    var local_2;
    switch (arg1) {
    case 5:
        break;
    case 1:
        break;
    case 2:
        break;
    case 3:
        local_2 = IsSpiderUnderWeb(arg0);
        if (local_2 == 0) {
            sub_0241C(arg0, 0);
        } else if (local_2 == 1) {
            sub_0241C(arg0, 1);
        }
        break;
    case 4:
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
        StartSceneView(arg0, 1, 1);
        local_2 = ActiveFrog();
        sub_017A0(arg0, local_2, 4.0f, 0, 3.0f, 0, 0);
        SetCameraMode(18);
        break;
    case 1:
        SetCurrentBonusBubblePoints(arg0, 30);
        break;
    case 2:
        SetCurrentBonusBubblePoints(arg0, 50);
        break;
    case 3:
        SetCurrentBonusBubblePoints(arg0, 70);
        break;
    case 4:
        SetCurrentBonusBubblePoints(arg0, 100);
        break;
    case 5:
        break;
    case 6:
        HandOverSceneView(arg0, 0, 1);
        RefreshCameraLookAt();
        break;
    }
    end;
}

event_5(arg0, arg1) {
    var local_2;
    local_2 = GetFlyKind(arg0);
    SetCornerShotSpread(2.0f);
    SetCornerShotField4(-1.0f);
    switch (arg1) {
    case 1:
        StartSceneView(arg0, 1, 1);
        sub_016E0(ActiveFrog(), arg0, 2.0f, 75.0f, 0.6f, 0.7f);
        SetCameraMode(18);
        break;
    case 2:
        if (local_2 == FLY_KIND_NORMAL) {
            SetFrogEnergy(FROG_ENERGY_GOOD);
            sub_023E0(arg0, 0);
        } else if (local_2 == FLY_KIND_GOLD) {
            SetFrogEnergy(FROG_ENERGY_HIGH);
            sub_023E0(arg0, 1);
            sub_0121C(arg0);
        } else if (local_2 == FLY_KIND_POISON) {
            SetFrogEnergy(FROG_ENERGY_DIZZY);
            sub_0121C(arg0);
            sub_023E0(arg0, 2);
        }
        Wait(10);
        HandOverSceneView(arg0, 0, 1);
        RefreshCameraLookAt();
        break;
    }
    end;
}

event_6(arg0, arg1) {
    var local_2, local_4, local_5, local_6, local_7;
    local_7 = ActiveFrogKind();
    switch (arg1) {
    case 0:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(0);
        SetCameraFollowTarget(arg0, -1.0f);
        PlaceFollowViewEye(0, 0, 4.0f);
        SetCameraFollowTarget(ActiveFrog(), 0);
        RefreshCameraLookAt();
        sub_007C5(arg0, GetMysterySpaceRadius(arg0), 1);
        CopySceneSlotView(2, 1);
        ActivateView(2);
        SetCameraMode(4);
        SetCameraFollowTarget(arg0, 0.5f);
        PlaceFollowViewEye(0, -15.0f, 3.0f);
        RefreshCameraLookAt();
        break;
    case 1:
        local_4 = GetActivePlayer();
        if (GetLastUsedItem(local_4) == ITEM_LUCKY_PLAQUE || local_7 == FROG_KIND_SLUGGER) {
            local_6 = Random() % 10 + 1;
            if (local_6 < 4) {
                local_2 = sub_0326E(2);
            } else {
                local_2 = sub_0326E(1);
            }
        } else if (local_7 == FROG_KIND_SEBASTIAN || local_7 == FROG_KIND_POUNCER || local_7 == FROG_KIND_KING_CROAKY) {
            local_6 = Random() % 10 + 1;
            if (local_6 < 3) {
                local_2 = sub_0326E(2);
            } else if (local_6 < 9) {
                local_2 = sub_0326E(1);
            } else {
                local_2 = sub_0326E(0);
            }
        } else if (local_7 == FROG_KIND_SCRAPPY) {
            local_6 = Random() % 10 + 1;
            if (local_6 < 5) {
                local_2 = sub_0326E(1);
            } else {
                local_2 = sub_0326E(0);
            }
        } else {
            local_6 = Random() % 10 + 1;
            if (local_6 < 2) {
                local_2 = sub_0326E(2);
            } else if (local_6 < 7) {
                local_2 = sub_0326E(1);
            } else {
                local_2 = sub_0326E(0);
            }
        }
        SetMysterySpacePrize(arg0, local_2);
        break;
    case 2:
        sub_00848(arg0, 5);
        local_2 = GetMysterySpaceKind(arg0);
        if (local_2 == 15) {
            local_5 = 2;
        } else if (local_2 == 0 || local_2 == 1 || local_2 == 2 || local_2 == 3) {
            local_5 = 0;
        } else {
            local_5 = 1;
        }
        sub_02FCA(arg0, local_5);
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

event_7(arg0, arg1) {
    HitSnake(GetActor(149));
    end;
}

event_8(arg0, arg1) {
    HitSnake(GetActor(150));
    end;
}

event_9(arg0, arg1) {
    HitSnake(GetActor(151));
    end;
}

event_10(arg0, arg1) {
    HitSnake(GetActor(152));
    end;
}

event_11(arg0, arg1) {
    HitSnake(GetActor(154));
    end;
}

script_06665(arg0, arg1) {
    var local_2, local_6;
    local_6 = GetActivePlayer();
    PauseSnake(arg0);
    switch (arg1) {
    case 1:
        StartSceneView(arg0, 1, 0);
        sub_016FA(ActiveFrog(), GetSnakeTarget(arg0), 2.0f, 80.0f, 0.3f, 0.65f, 0.3f);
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
        local_2 = GetStickWiggleStage(0);
        if (GetLastUsedItem(local_6) == ITEM_POWER_STAR) {
            sub_02564(arg0, 4);
        } else if (local_2 < 4) {
            sub_02564(arg0, 4);
        } else if (local_2 < 7) {
            sub_02564(arg0, 3);
        } else if (local_2 < 8) {
            sub_02564(arg0, 2);
            if (GetLastUsedItem(local_6) != ITEM_FROG_GUARD) {
                SetFrogEnergy(FROG_ENERGY_TIRED);
            }
        } else if (local_2 < 9) {
            sub_02564(arg0, 1);
            if (GetLastUsedItem(local_6) != ITEM_FROG_GUARD) {
                SetFrogEnergy(FROG_ENERGY_TIRED);
            }
        } else {
            sub_02564(arg0, 0);
            if (GetLastUsedItem(local_6) != ITEM_FROG_GUARD) {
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

event_12(arg0, arg1) {
    var local_4, local_5;
    if (CheckMusicEnabled()) {
        PlayStreamTrack(2, 1);
    }
    SetIntroCurveTable(68);
    sub_02284();
    SetSkyDomePosition(25.0f, -5.0f, 20.0f);
    QueueLateTimedShapeNode(GetActor(10), 69);
    QueueLateTimedShapeNode(GetActor(11), 69);
    QueueLateTimedShapeNode(GetActor(12), 69);
    QueueLateTimedShapeNode(GetActor(13), 69);
    QueueLateTimedShapeNode(GetActor(14), 69);
    QueueLateTimedShapeNode(GetActor(15), 69);
    QueueLateTimedShapeNode(GetActor(16), 69);
    QueueLateTimedShapeNode(GetActor(17), 69);
    QueueLateTimedShapeNode(GetActor(18), 69);
    QueueLateTimedShapeNode(GetActor(19), 69);
    QueueLateTimedShapeNode(GetActor(20), 69);
    QueueLateTimedShapeNode(GetActor(21), 69);
    sub_0991C();
    ResetTargetZoneSets();
    AddTargetRingRadius(0, 0, 1.5f);
    AddTargetRingRadius(0, 1, 1.1562f);
    AddTargetRingRadius(0, 2, 0.812475f);
    AddTargetRingRadius(0, 3, 0.46875f);
    InitBonusBubble(GetActor(76), 50);
    SetCurrentBonusBubble(76);
    InitTarget(77);
    InitTarget(78);
    InitTarget(79);
    InitTarget(82);
    InitTarget(83);
    InitTarget(84);
    InitTarget(85);
    InitTarget(86);
    InitTarget(87);
    InitTarget(88);
    InitTarget(89);
    InitTarget(90);
    InitTarget(91);
    InitTarget(92);
    InitTarget(93);
    InitTarget(94);
    InitTarget(100);
    InitTrampoline(51, 1.5f + 0.05f, 3.8f);
    InitTrampoline(52, 1.5f + 0.05f, 5.0f);
    InitTrampoline(53, 1.5f + 0.05f, 6.3f);
    InitTrampoline(55, 1.5f + 0.05f, 4.5f);
    InitBonusBubble(GetActor(56), 50);
    InitBonusBubble(GetActor(57), 50);
    InitBonusBubble(GetActor(58), 50);
    InitBonusBubble(GetActor(59), 50);
    InitBonusBubble(GetActor(60), 50);
    InitBonusBubble(GetActor(61), 50);
    InitBonusBubble(GetActor(62), 50);
    InitBonusBubble(GetActor(63), 50);
    InitBonusBubble(GetActor(64), 50);
    InitBonusBubble(GetActor(65), 50);
    InitBonusBubble(GetActor(66), 50);
    InitBonusBubble(GetActor(67), 50);
    InitBonusBubble(GetActor(68), 50);
    InitBonusBubble(GetActor(69), 50);
    InitBonusBubble(GetActor(70), 50);
    InitBonusBubble(GetActor(71), 50);
    InitBonusBubble(GetActor(72), 50);
    InitBonusBubble(GetActor(73), 50);
    InitBonusBubble(GetActor(74), 50);
    InitBonusBubble(GetActor(75), 50);
    InitBonusBubble(GetActor(95), 50);
    InitBonusBubble(GetActor(96), 50);
    InitBonusBubble(GetActor(97), 50);
    InitBonusBubble(GetActor(98), 50);
    InitBonusBubble(GetActor(99), 50);
    InitBonusBubble(GetActor(104), 50);
    InitBonusBubble(GetActor(105), 50);
    InitBonusBubble(GetActor(106), 50);
    InitBonusBubble(GetActor(107), 50);
    InitBonusBubble(GetActor(108), 50);
    InitBonusBubble(GetActor(109), 50);
    InitBonusBubble(GetActor(110), 50);
    InitBonusBubble(GetActor(111), 50);
    InitBonusBubble(GetActor(112), 50);
    InitBonusBubble(GetActor(113), 50);
    InitBonusBubble(GetActor(114), 50);
    InitBonusBubble(GetActor(115), 50);
    InitBonusBubble(GetActor(116), 50);
    InitBonusBubble(GetActor(117), 50);
    InitBonusBubble(GetActor(118), 50);
    InitBonusBubble(GetActor(119), 50);
    InitBonusBubble(GetActor(120), 50);
    InitBonusBubble(GetActor(121), 50);
    InitBonusBubble(GetActor(122), 50);
    InitBonusBubble(GetActor(123), 50);
    InitBonusBubble(GetActor(124), 50);
    InitBonusBubble(GetActor(125), 50);
    InitBonusBubble(GetActor(126), 50);
    InitBonusBubble(GetActor(127), 50);
    InitBonusBubble(GetActor(128), 50);
    InitBonusBubble(GetActor(129), 50);
    InitBonusBubble(GetActor(130), 50);
    InitBonusBubble(GetActor(131), 50);
    InitBonusBubble(GetActor(132), 50);
    InitBonusBubble(GetActor(133), 50);
    InitBonusBubble(GetActor(134), 50);
    InitBonusBubble(GetActor(163), 50);
    InitBonusBubble(GetActor(164), 10);
    InitBonusBubble(GetActor(165), 10);
    InitBonusBubble(GetActor(166), 10);
    InitBonusBubble(GetActor(167), 10);
    InitBonusBubble(GetActor(101), 100);
    InitBonusBubble(GetActor(102), 100);
    InitBonusBubble(GetActor(103), 100);
    SetActorFlags(GetActor(101), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(102), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(103), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    local_4 = AimZone();
    local_5 = StartZone();
    if (local_4 == 1 && local_5 == 2 || local_4 == 2 && local_5 == 1) {
        ClearActorFlags(GetActor(103), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    } else if (local_4 == 1 && local_5 == 3 || local_4 == 3 && local_5 == 1) {
        ClearActorFlags(GetActor(102), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    } else if (local_4 == 2 && local_5 == 3 || local_4 == 3 && local_5 == 2) {
        ClearActorFlags(GetActor(101), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    }
    sub_011D4(135);
    InitFly(136, 0, 0);
    sub_011D4(137);
    sub_011D4(138);
    sub_011D4(139);
    sub_011D4(168);
    sub_011D4(169);
    sub_011D4(170);
    sub_031A2();
    SpawnGimmickModels();
    InitMysterySpace(140, 172, 1.0f);
    InitMysterySpace(141, 173, 1.0f);
    InitMysterySpace(142, 174, 1.0f);
    InitMysterySpace(143, 175, 2.0f);
    InitMysterySpace(171, 176, 1.0f);
    InitMysterySpace(178, 177, 1.0f);
    sub_0073E();
    sub_0167D(GetActor(140));
    sub_0167D(GetActor(141));
    sub_0167D(GetActor(142));
    sub_0167D(GetActor(143));
    sub_0167D(GetActor(171));
    sub_0167D(GetActor(178));
    SetActorFlags(GetActor(162), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(144), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(145), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(146), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(148), ACTOR_FLAG_TRIGGER_STANDING);
    InitSnake(GetActor(156), GetActor(149), script_06665, 8.7f, 10.2f);
    InitSnake(GetActor(157), GetActor(150), script_06665, 19.0f, 26.5f);
    InitSnake(GetActor(158), GetActor(151), script_06665, 8.0f, 41.0f);
    InitSnake(GetActor(159), GetActor(152), script_06665, 34.0f, 31.5f);
    InitSnake(GetActor(161), GetActor(154), script_06665, 57.0f, 13.0f);
    end;
}

sub_07095() {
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

sub_070FB(arg0) {
    var local_2, local_3, local_4;
    if (arg0 >= 0) {
        SetCpuAimPoint(arg0);
        local_2 = ReadSearchTableWord(arg0, 0);
        local_3 = ReadSearchTableWord(arg0, 1);
        local_4 = ReadSearchTableWord(arg0, 2);
        AimAt(local_2, local_3, local_4);
        sub_07766();
    } else {
        AimAtAimTarget();
        SetCpuAimPoint(-1);
        sub_07C9E();
    }
    EndCpuAim();
    return;
}

sub_07166(arg0) {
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

sub_071B9(arg0) {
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

sub_07283(arg0) {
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

sub_072CD(arg0) {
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
                if (!(!sub_07166(local_7))) {
                    local_6 = AimDistanceXZ();
                    if (local_5 >= local_6 && sub_07696()) {
                        local_7 = sub_07283(local_6) + sub_071B9(local_7);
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

sub_073C5(arg0) {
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
                    if (sub_07696()) {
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

sub_07544(arg0) {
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

sub_07610() {
    var local_2, local_3, local_4;
    local_3 = ShotRange();
    local_4 = TargetDistanceXZ();
    if (local_3 > local_4) {
        if (local_4 * 0.5f > LandingDistanceXZ()) {
            sub_07C9E();
            g_landingDistance = LandingDistanceXZ();
            if (local_4 * 0.5f < g_landingDistance) {
                if (sub_07766()) {
                    return 1;
                }
            }
        } else {
            local_2 = sub_07766();
        }
    } else {
        local_2 = 0;
    }
    return local_2;
}

sub_07696() {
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
        sub_07AD7();
        local_3 = sub_07982();
    }
    SetShotAngle(local_5);
    SetShotSpeed(local_6);
    local_2 = local_3;
    return local_2;
}

sub_07766() {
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
        sub_07AD7();
        sub_077FD();
        sub_07B98();
        CloseEventMessageWidget();
    }
    CloseEventMessageWidget();
    return;
}

sub_077FD() {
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
        sub_07AAF(g_landingDistance);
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
            sub_07C28();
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

sub_07982() {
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
        sub_07AAF(g_landingDistance);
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

sub_07AAF(arg0) {
    var local_2;
    local_2 = LandingToAimAngle();
    if (fabsf(local_2) >= 0.5f) {
        TurnAim(local_2);
    }
    return;
}

sub_07AD7() {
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

sub_07B98() {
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

sub_07C28() {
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

sub_07C9E() {
    var local_2, local_3, local_4, local_5;
    g_aimDistance = AimDistanceXZ();
    g_landingDistance = LandingDistanceXZ();
    local_2 = g_landingDistance;
    local_4 = ShotAngle();
    do {
        local_3 = local_2;
        local_5 = local_4;
        local_4 = AddShotAngle(-1.0f);
        sub_07AAF(local_2);
        SimulateShot();
        local_2 = LandingDistanceXZ();
    } while (local_2 > local_3 && local_2 < g_aimDistance);
    SetShotAngle(local_5);
    return;
}

event_13(arg0, arg1) {
    var local_2, local_3;
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 0;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1029;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 1:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 2:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 3:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 4:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 5:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 6:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    }
    sub_070FB(1 | HI);
    end;
}

event_14(arg0, arg1) {
    var local_2, local_3;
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
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 1:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 2:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 3:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 4:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 5:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 6:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    }
    sub_070FB(1 | HI);
    end;
}

event_15(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 1029;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1028;
    g_dislikedKind2 = 1020;
    g_preferredDistance = 0;
    sub_07095();
    g_targetKind = 0;
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_072CD(60.0f);
        break;
    case 1:
        g_preferredDistance = 14.0f;
        local_2 = sub_072CD(45.0f);
        SetCpuPowerTarget(0.92f + RandomFloat() * 0.01f);
        break;
    case 2:
        g_preferredDistance = 14.0f;
        local_2 = sub_072CD(45.0f);
        break;
    case 3:
        if (!sub_07610()) {
            local_2 = sub_072CD(45.0f);
        }
        break;
    case 4:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 5:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 6:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_070FB(local_2);
    end;
}

event_16(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1016;
    g_likedKind2 = 1029;
    g_likedKind3 = 1030;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 1028;
    g_preferredDistance = 0;
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_072CD(90.0f);
        break;
    case 1:
        local_2 = sub_072CD(90.0f);
        break;
    case 2:
        local_2 = sub_072CD(60.0f);
        break;
    case 3:
        if (!sub_07610()) {
            local_2 = sub_072CD(50.0f);
        }
        break;
    case 4:
        if (!sub_07610()) {
            local_2 = sub_072CD(45.0f);
        }
        break;
    case 5:
        if (!sub_07610()) {
            local_2 = sub_072CD(30.0f);
        }
        break;
    case 6:
        if (!sub_07610()) {
            local_2 = sub_072CD(30.0f);
        }
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_072CD(30.0f);
        }
        break;
    }
    sub_070FB(local_2);
    end;
}

event_17(arg0, arg1) {
    var local_2, local_3;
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
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_072CD(80.0f);
        break;
    case 1:
        local_2 = sub_072CD(180.0f);
        break;
    case 2:
        local_2 = sub_072CD(180.0f);
        break;
    case 3:
        if (!sub_07610()) {
            local_2 = sub_07544(20.0f);
        }
        break;
    case 4:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 5:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 6:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_07544(180.0f);
        }
        break;
    }
    sub_070FB(local_2);
    end;
}

event_18(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.96f + RandomFloat() * 0.03f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 0;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 0;
    g_preferredDistance = 20.0f;
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 10 + 11);
        local_2 = sub_072CD(50.0f);
        break;
    case 1:
        if (!sub_07610()) {
            local_2 = sub_073C5(40.0f);
        }
        break;
    case 2:
        if (!sub_07610()) {
            local_2 = sub_072CD(30.0f);
        }
        break;
    case 3:
        if (!sub_07610()) {
            local_2 = sub_072CD(30.0f);
        }
        break;
    case 4:
        if (!sub_07610()) {
            local_2 = sub_072CD(30.0f);
        }
        break;
    case 5:
        if (!sub_07610()) {
            local_2 = sub_072CD(30.0f);
        }
        break;
    case 6:
        if (!sub_07610()) {
            local_2 = sub_072CD(30.0f);
        }
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_072CD(30.0f);
        }
        break;
    }
    sub_070FB(local_2);
    end;
}

event_19(arg0, arg1) {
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
    sub_07095();
    local_3 = ActivePlayerStrokeIndex();
    if (local_3 >= 2) {
        if (PlayerScore(arg0) + 700 < g_bestHumanScore) {
            SetCpuAiScript(arg0, 32032);
            sub_07D20(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 10 + 4);
        local_2 = sub_072CD(90.0f);
        break;
    case 1:
        local_2 = sub_072CD(60.0f);
        break;
    case 2:
        local_2 = sub_072CD(45.0f);
        break;
    case 3:
        local_2 = sub_072CD(30.0f);
        break;
    case 4:
        if (!sub_07610()) {
            local_2 = sub_07544(20.0f);
        }
        break;
    case 5:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 6:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_07544(180.0f);
        }
        break;
    }
    sub_070FB(local_2);
    end;
}

event_20(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1016;
    g_likedKind2 = 1029;
    g_likedKind3 = 1030;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 1028;
    g_preferredDistance = 0;
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_072CD(90.0f);
        break;
    case 1:
        local_2 = sub_072CD(90.0f);
        break;
    case 2:
        local_2 = sub_072CD(15.0f);
        break;
    case 3:
        if (!sub_07610()) {
            local_2 = sub_072CD(50.0f);
        }
        break;
    case 4:
        if (!sub_07610()) {
            local_2 = sub_072CD(45.0f);
        }
        break;
    case 5:
        if (!sub_07610()) {
            local_2 = sub_072CD(30.0f);
        }
        break;
    case 6:
        if (!sub_07610()) {
            local_2 = sub_072CD(30.0f);
        }
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_072CD(30.0f);
        }
        break;
    }
    sub_070FB(local_2);
    end;
}

event_21(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.91f + RandomFloat() * 0.08f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1000;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1007;
    g_dislikedKind2 = 0;
    g_preferredDistance = 20.0f;
    sub_07095();
    g_targetKind = 0;
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 4 + 16);
        local_2 = sub_072CD(40.0f);
        break;
    case 1:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 2:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 3:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 4:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 5:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 6:
        if (!sub_07610()) {
            local_2 = sub_07544(15.0f);
        }
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_07544(180.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_070FB(local_2);
    end;
}

event_22(arg0, arg1) {
    var local_2, local_3;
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
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_072CD(45.0f);
        break;
    case 1:
        local_2 = sub_072CD(45.0f);
        break;
    case 2:
        local_2 = sub_072CD(45.0f);
        break;
    case 3:
        if (!sub_07610()) {
            local_2 = sub_07544(20.0f);
        }
        break;
    case 4:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 5:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 6:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_07544(180.0f);
        }
        break;
    }
    sub_070FB(local_2);
    end;
}

event_23(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1016;
    g_dislikedKind2 = 1027;
    g_preferredDistance = 0;
    sub_07095();
    g_targetKind = 0;
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_072CD(90.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_072CD(30.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_072CD(30.0f);
        break;
    case 3:
        g_preferredDistance = 0;
        local_2 = sub_072CD(30.0f);
        break;
    case 4:
        if (!sub_07610()) {
            local_2 = sub_072CD(15.0f);
        }
        break;
    case 5:
        if (!sub_07610()) {
            local_2 = sub_072CD(15.0f);
        }
        break;
    case 6:
        if (!sub_07610()) {
            local_2 = sub_072CD(15.0f);
        }
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_070FB(local_2);
    end;
}

event_24(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuAccuracy(0);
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
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_072CD(80.0f);
        break;
    case 1:
        local_2 = sub_072CD(180.0f);
        break;
    case 2:
        local_2 = sub_072CD(180.0f);
        break;
    case 3:
        if (!sub_07610()) {
            local_2 = sub_07544(20.0f);
        }
        break;
    case 4:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 5:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 6:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_07544(180.0f);
        }
        break;
    }
    sub_070FB(local_2);
    end;
}

event_25(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 1016;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 0;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    sub_07095();
    g_targetKind = 0;
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_072CD(30.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_072CD(30.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_072CD(30.0f);
        break;
    case 3:
        if (!sub_07610()) {
            local_2 = sub_072CD(15.0f);
        }
        break;
    case 4:
        if (!sub_07610()) {
            local_2 = sub_072CD(15.0f);
        }
        break;
    case 5:
        if (!sub_07610()) {
            local_2 = sub_072CD(15.0f);
        }
        break;
    case 6:
        if (!sub_07610()) {
            local_2 = sub_072CD(15.0f);
        }
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_070FB(local_2);
    end;
}

event_26(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1027;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1006;
    g_dislikedKind2 = 1007;
    g_preferredDistance = 20.0f;
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_072CD(180.0f);
        break;
    case 1:
        local_2 = sub_072CD(180.0f);
        break;
    case 2:
        local_2 = sub_072CD(180.0f);
        break;
    case 3:
        if (!sub_07610()) {
            local_2 = sub_07544(20.0f);
        }
        break;
    case 4:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 5:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 6:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_07544(180.0f);
        }
        break;
    }
    sub_070FB(local_2);
    end;
}

event_27(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1016;
    g_likedKind2 = 1029;
    g_likedKind3 = 1030;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 1028;
    g_preferredDistance = 0;
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_072CD(90.0f);
        break;
    case 1:
        local_2 = sub_072CD(90.0f);
        break;
    case 2:
        local_2 = sub_072CD(15.0f);
        break;
    case 3:
        local_2 = sub_072CD(50.0f);
        break;
    case 4:
        local_2 = sub_072CD(45.0f);
        break;
    case 5:
        local_2 = sub_072CD(30.0f);
        SetCpuPowerTarget(0.92f + RandomFloat() * 0.01f);
        break;
    case 6:
        local_2 = sub_072CD(5.0f);
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_072CD(30.0f);
        }
        break;
    }
    sub_070FB(local_2);
    end;
}

event_28(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.9f + RandomFloat() * 0.08f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 1000;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1028;
    g_preferredDistance = 0;
    sub_07095();
    g_targetKind = 0;
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 3.0f;
        local_2 = sub_072CD(40.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_072CD(40.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_072CD(40.0f);
        break;
    case 3:
        g_preferredDistance = 0;
        local_2 = sub_072CD(30.0f);
        break;
    case 4:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 5:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 6:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_070FB(local_2);
    end;
}

event_29(arg0, arg1) {
    var local_2, local_3;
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
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_072CD(180.0f);
        break;
    case 1:
        local_2 = sub_072CD(180.0f);
        break;
    case 2:
        local_2 = sub_072CD(180.0f);
        break;
    case 3:
        if (!sub_07610()) {
            local_2 = sub_07544(20.0f);
        }
        break;
    case 4:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 5:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 6:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_07544(180.0f);
        }
        break;
    }
    sub_070FB(local_2);
    end;
}

event_30(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.97f + RandomFloat() * 0.02f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 1029;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1028;
    g_preferredDistance = 0;
    sub_07095();
    g_targetKind = 0;
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_072CD(60.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_072CD(45.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_072CD(30.0f);
        break;
    case 3:
        g_preferredDistance = 0;
        local_2 = sub_072CD(30.0f);
        break;
    case 4:
        local_2 = sub_072CD(20.0f);
        break;
    case 5:
        local_2 = sub_072CD(90.0f);
        break;
    case 6:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_070FB(local_2);
    end;
}

event_31(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1200;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1027;
    g_dislikedKind2 = 1029;
    g_preferredDistance = 0;
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_072CD(180.0f);
        break;
    case 1:
        local_2 = sub_072CD(180.0f);
        break;
    case 2:
        local_2 = sub_072CD(180.0f);
        break;
    case 3:
        if (!sub_07610()) {
            local_2 = sub_07544(20.0f);
        }
        break;
    case 4:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 5:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 6:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_07544(180.0f);
        }
        break;
    }
    sub_070FB(local_2);
    end;
}

event_32(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1016;
    g_likedKind2 = 1029;
    g_likedKind3 = 1030;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 1028;
    g_preferredDistance = 0;
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 18.0f;
        local_2 = sub_072CD(90.0f);
        break;
    case 1:
        local_2 = sub_072CD(90.0f);
        break;
    case 2:
        local_2 = sub_072CD(60.0f);
        break;
    case 3:
        SetCpuPowerTarget(0.95f + RandomFloat() * 0.01f);
        local_2 = sub_072CD(50.0f);
        break;
    case 4:
        if (!sub_07610()) {
            local_2 = sub_072CD(45.0f);
        }
        break;
    case 5:
        if (!sub_07610()) {
            local_2 = sub_072CD(30.0f);
        }
        break;
    case 6:
        if (!sub_07610()) {
            local_2 = sub_072CD(30.0f);
        }
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_072CD(30.0f);
        }
        break;
    }
    sub_070FB(local_2);
    end;
}

sub_0991C() {
    var local_2, local_3, local_4, local_5, local_6, local_7;
    local_4 = PlayerCount();
    local_6 = AimZone();
    local_7 = StartZone();
    if (local_7 == 1 && local_6 == 2) {
        g_aimPointTable = 70;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case 0:
                    local_5 = 33135;
                    break;
                case 1:
                    local_5 = 33135;
                    break;
                case 2:
                    local_5 = 33820;
                    break;
                case 3:
                    local_5 = 33135;
                    break;
                case 4:
                    local_5 = 33820;
                    break;
                case 5:
                    local_5 = 33135;
                    break;
                case 6:
                    local_5 = 32721;
                    break;
                case 7:
                    local_5 = 33820;
                    break;
                case 8:
                    local_5 = 33135;
                    break;
                case 9:
                    local_5 = 32721;
                    break;
                case 10:
                    local_5 = 33135;
                    break;
                case 11:
                    local_5 = 33820;
                    break;
                case 12:
                    local_5 = 32721;
                    break;
                case 13:
                    local_5 = 33820;
                    break;
                case 14:
                    local_5 = 32721;
                    break;
                case 15:
                    local_5 = 33135;
                    break;
                case 16:
                    local_5 = 32721;
                    break;
                case 17:
                    local_5 = 33820;
                    break;
                case 18:
                    local_5 = 33135;
                    break;
                case 19:
                    local_5 = 33820;
                    break;
                }
                SetCpuAiScript(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 1 && local_6 == 3) {
        g_aimPointTable = 71;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case 0:
                    local_5 = 35318;
                    break;
                case 1:
                    local_5 = 34573;
                    break;
                case 2:
                    local_5 = 33820;
                    break;
                case 3:
                    local_5 = 33820;
                    break;
                case 4:
                    local_5 = 34573;
                    break;
                case 5:
                    local_5 = 34573;
                    break;
                case 6:
                    local_5 = 35318;
                    break;
                case 7:
                    local_5 = 33820;
                    break;
                case 8:
                    local_5 = 34573;
                    break;
                case 9:
                    local_5 = 34573;
                    break;
                case 10:
                    local_5 = 33820;
                    break;
                case 11:
                    local_5 = 33820;
                    break;
                case 12:
                    local_5 = 34573;
                    break;
                case 13:
                    local_5 = 35318;
                    break;
                case 14:
                    local_5 = 33820;
                    break;
                case 15:
                    local_5 = 33820;
                    break;
                case 16:
                    local_5 = 34573;
                    break;
                case 17:
                    local_5 = 35318;
                    break;
                case 18:
                    local_5 = 34573;
                    break;
                case 19:
                    local_5 = 33820;
                    break;
                }
                SetCpuAiScript(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 2 && local_6 == 1) {
        g_aimPointTable = 72;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case 0:
                    local_5 = 33135;
                    break;
                case 1:
                    local_5 = 33135;
                    break;
                case 2:
                    local_5 = 33820;
                    break;
                case 3:
                    local_5 = 33820;
                    break;
                case 4:
                    local_5 = 33135;
                    break;
                case 5:
                    local_5 = 33135;
                    break;
                case 6:
                    local_5 = 35650;
                    break;
                case 7:
                    local_5 = 33820;
                    break;
                case 8:
                    local_5 = 35650;
                    break;
                case 9:
                    local_5 = 33135;
                    break;
                case 10:
                    local_5 = 35650;
                    break;
                case 11:
                    local_5 = 35650;
                    break;
                case 12:
                    local_5 = 33820;
                    break;
                case 13:
                    local_5 = 35650;
                    break;
                case 14:
                    local_5 = 33135;
                    break;
                case 15:
                    local_5 = 33820;
                    break;
                case 16:
                    local_5 = 33135;
                    break;
                case 17:
                    local_5 = 33820;
                    break;
                case 18:
                    local_5 = 33135;
                    break;
                case 19:
                    local_5 = 33820;
                    break;
                }
                SetCpuAiScript(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 2 && local_6 == 3) {
        g_aimPointTable = 73;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case 0:
                    local_5 = 37070;
                    break;
                case 1:
                    local_5 = 37070;
                    break;
                case 2:
                    local_5 = 33820;
                    break;
                case 3:
                    local_5 = 36364;
                    break;
                case 4:
                    local_5 = 37070;
                    break;
                case 5:
                    local_5 = 33820;
                    break;
                case 6:
                    local_5 = 37070;
                    break;
                case 7:
                    local_5 = 33820;
                    break;
                case 8:
                    local_5 = 36364;
                    break;
                case 9:
                    local_5 = 37070;
                    break;
                case 10:
                    local_5 = 33820;
                    break;
                case 11:
                    local_5 = 36364;
                    break;
                case 12:
                    local_5 = 37070;
                    break;
                case 13:
                    local_5 = 33820;
                    break;
                case 14:
                    local_5 = 36364;
                    break;
                case 15:
                    local_5 = 36364;
                    break;
                case 16:
                    local_5 = 37070;
                    break;
                case 17:
                    local_5 = 33820;
                    break;
                case 18:
                    local_5 = 37070;
                    break;
                case 19:
                    local_5 = 33820;
                    break;
                }
                SetCpuAiScript(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 3 && local_6 == 1) {
        g_aimPointTable = 74;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case 0:
                    local_5 = 33135;
                    break;
                case 1:
                    local_5 = 33135;
                    break;
                case 2:
                    local_5 = 33820;
                    break;
                case 3:
                    local_5 = 37433;
                    break;
                case 4:
                    local_5 = 33820;
                    break;
                case 5:
                    local_5 = 37433;
                    break;
                case 6:
                    local_5 = 33135;
                    break;
                case 7:
                    local_5 = 33135;
                    break;
                case 8:
                    local_5 = 33820;
                    break;
                case 9:
                    local_5 = 37433;
                    break;
                case 10:
                    local_5 = 33820;
                    break;
                case 11:
                    local_5 = 33135;
                    break;
                case 12:
                    local_5 = 37433;
                    break;
                case 13:
                    local_5 = 33135;
                    break;
                case 14:
                    local_5 = 33820;
                    break;
                case 15:
                    local_5 = 33820;
                    break;
                case 16:
                    local_5 = 33135;
                    break;
                case 17:
                    local_5 = 33135;
                    break;
                case 18:
                    local_5 = 33135;
                    break;
                case 19:
                    local_5 = 33820;
                    break;
                }
                SetCpuAiScript(local_2, local_5);
            }
            local_2 += 1;
        }
    } else {
        g_aimPointTable = 75;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case 0:
                    local_5 = 38826;
                    break;
                case 1:
                    local_5 = 38826;
                    break;
                case 2:
                    local_5 = 33820;
                    break;
                case 3:
                    local_5 = 33820;
                    break;
                case 4:
                    local_5 = 38137;
                    break;
                case 5:
                    local_5 = 38137;
                    break;
                case 6:
                    local_5 = 38826;
                    break;
                case 7:
                    local_5 = 38826;
                    break;
                case 8:
                    local_5 = 33820;
                    break;
                case 9:
                    local_5 = 33820;
                    break;
                case 10:
                    local_5 = 38826;
                    break;
                case 11:
                    local_5 = 38137;
                    break;
                case 12:
                    local_5 = 38826;
                    break;
                case 13:
                    local_5 = 38137;
                    break;
                case 14:
                    local_5 = 38137;
                    break;
                case 15:
                    local_5 = 33820;
                    break;
                case 16:
                    local_5 = 33820;
                    break;
                case 17:
                    local_5 = 38137;
                    break;
                case 18:
                    local_5 = 38826;
                    break;
                case 19:
                    local_5 = 33820;
                    break;
                }
                SetCpuAiScript(local_2, local_5);
            }
            local_2 += 1;
        }
    }
    return;
}
