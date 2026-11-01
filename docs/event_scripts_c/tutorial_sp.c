// tutorial_sp.db: 19 events, 36 subroutines (tools/kerovm_decompile.py)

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

sub_01DCE(arg0) {
    var local_2, local_3, local_4, local_5, local_6, local_7, local_8, local_9, local_10, local_11, local_12;
    SetActorFlags(arg0, ACTOR_FLAG_DISABLED);
    local_4 = GetActor(7);
    local_11 = FindNthChildOfType(local_4, 5, 1);
    if (local_11) {
        SetActorFlags(local_11, ACTOR_FLAG_HIDDEN);
    }
    SetLevelSubState6();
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
            sub_0544F();
            SetMusicStreamVolumeRamp(127, 500);
            SetLevelSubState4();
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
        AddStatePositionOffsetToTarget(local_4, 0, 1.0f, 0);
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
        AddStatePositionOffsetToTarget(local_4, 0, -0.1f, 0);
        ClearActorFlags(local_4, ACTOR_FLAG_HIDDEN);
        SetActorFlags(local_4, ACTOR_FLAG_DEFER_DRAW);
        StepTrailPool(local_4, 0, 0, 57);
        StepTrailPool(local_4, 1, 0, 58);
        local_4 = GetActor(29);
        AddStatePositionOffsetToTarget(local_4, 0, -0.2f, 0);
        QueueLateTimedShapeNode(local_4, 60);
    }
    return;
}

sub_022E1(arg0, arg1) {
    var local_2, local_3;
    local_2 = ScoreComboEvent(1, arg1);
    local_3 = SpawnNumberPopup(0, 2, 0, local_2, arg0);
    SetNumberPopupMode(local_3, 1, 3.0f, 0);
    AddToScore(local_2);
    return;
}

sub_0231D(arg0, arg1) {
    var local_2, local_3, local_4;
    local_4 = ActiveFrog();
    local_2 = ScoreComboEvent(3, arg1);
    local_3 = SpawnNumberPopup(0, 2, 0, local_2, local_4);
    SetNumberPopupMode(local_3, 1, 3.0f, 0);
    SetActorPos(local_3, 0, 0.5f, 0);
    AddToScore(local_2);
    return;
}

sub_023CF(arg0, arg1) {
    var local_2, local_3;
    local_2 = ScoreComboEvent(21, arg1);
    local_3 = SpawnNumberPopup(0, 2, 0, local_2, arg0);
    SetNumberPopupMode(local_3, 1, 3.0f, 0);
    SetActorPos(local_3, 0, 1.5f, 0);
    AddToScore(local_2);
    return;
}

sub_0282A(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(43, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 3.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToScore(local_3);
    return;
}

sub_028DC(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(41, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 2.0f, 0);
    SetActorPos(local_4, 0, 0.5f, 0);
    AddToScore(local_3);
    return;
}

sub_02ECB(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(46, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, arg0);
    SetNumberPopupMode(local_4, 1, 3.0f, 0);
    SetActorPos(local_4, 0, 0.8f, -0.5f);
    AddToScore(local_3);
    return;
}

sub_02F26(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = ScoreComboEvent(47, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 1.0f, 0);
    SetActorPos(local_4, 0, 0.5f, 0);
    AddToScore(local_3);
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
    var local_2;
    local_2 = RollWeightedTable(arg0);
    return local_2;
}

sub_052F2() {
    var local_2, local_3, local_4, local_5;
    local_2 = AimZone();
    local_3 = ActivePlayerCharacter();
    local_4 = ActivePlayerGimmick1();
    local_5 = ActivePlayerGimmick2();
    switch (local_2) {
    case 1:
        SetActorPos(local_3, 6.8f, 0, 6.8f);
        if (local_4) {
            SetActorPos(local_4, 6.8f, 0, 6.8f);
        }
        if (local_5) {
            SetActorPos(local_5, 6.8f, 0, 6.8f);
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
        SetActorPos(local_3, 21.5f, 0, 25.5f);
        if (local_4) {
            SetActorPos(local_4, 21.5f, 0, 25.5f);
        }
        if (local_5) {
            SetActorPos(local_5, 21.5f, 0, 25.5f);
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
        SetActorPos(local_3, 36.0f, 0, 36.0f);
        if (local_4) {
            SetActorPos(local_4, 36.0f, 0, 36.0f);
        }
        if (local_5) {
            SetActorPos(local_5, 36.0f, 0, 36.0f);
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

sub_0544F() {
    var local_2, local_3, local_4, local_5, local_6, local_7, local_8, local_9, local_10, local_11, local_12, local_13, local_14, local_15, local_16;
    sub_052F2();
    local_15 = AimZone();
    local_2 = 0;
    local_3 = 0;
    local_4 = 0;
    local_9 = GetActivePlayer();
    local_7 = ActivePlayerCharacter();
    local_11 = ActivePlayerGimmick1();
    local_12 = ActivePlayerGimmick2();
    local_16 = PlayerCharacterKind(local_9);
    local_8 = PlayerScore(local_9);
    local_5 = ActivePlayerStrokeIndex();
    if (local_5 == 0) {
        local_14 = 8;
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
            local_14 = 9;
        } else if (local_3 == 2) {
            local_14 = 9;
        } else if (local_3 == 1) {
            if (local_16 == 0 || local_16 == 13 || local_16 == 14) {
                local_14 = 11;
            } else {
                local_14 = 10;
            }
        } else if (local_3 == 0) {
            local_14 = 7;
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
    switch (local_15) {
    case 1:
        AxisAngleToSceneRotation(-0.262f, -0.957f, 0.117f, 0.883f);
        SetVecXYZ(4.21f, 0.81f, 4.68f);
        FaceToward(local_7, 4.21f, 0.81f, 4.68f);
        if (local_11) {
            FaceToward(local_11, 4.21f, 0.81f, 4.68f);
        }
        if (local_12) {
            FaceToward(local_12, 4.21f, 0.81f, 4.68f);
        }
        break;
    case 2:
        AxisAngleToSceneRotation(0.017f, 0.996f, -0.082f, 3.567f);
        SetVecXYZ(20.02f, 0.67f, 28.42f);
        FaceToward(local_7, 20.02f, 0.67f, 28.42f);
        if (local_11) {
            FaceToward(local_11, 20.02f, 0.67f, 28.42f);
        }
        if (local_12) {
            FaceToward(local_12, 20.02f, 0.67f, 28.42f);
        }
        break;
    case 3:
        AxisAngleToSceneRotation(-0.054f, 0.995f, -0.073f, 1.528f);
        SetVecXYZ(38.7f, 0.74f, 35.78f);
        FaceToward(local_7, 38.7f, 0.74f, 35.78f);
        if (local_11) {
            FaceToward(local_11, 38.7f, 0.74f, 35.78f);
        }
        if (local_12) {
            FaceToward(local_12, 38.7f, 0.74f, 35.78f);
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
    if (local_16 == 18) {
        SetActorAnimChannelNodeFlag(local_7, 5, 0);
    } else if (local_16 == 19) {
        SetActorAnimChannelNodeFlag(local_7, 6, 0);
    }
    local_6 = 0;
    if (local_14 == 8) {
        switch (local_16) {
        case 0:
            StartScript(12676, local_7, local_6);
            break;
        case 1:
            StartScript(13760, local_7, local_6);
            break;
        case 2:
            StartScript(15145, local_7, local_6);
            break;
        case 3:
            StartScript(12954, local_7, local_6);
            break;
        case 4:
            StartScript(13357, local_7, local_6);
            break;
        case 7:
            StartScript(14079, local_7, local_6);
            break;
        case 8:
            StartScript(14286, local_7, local_6);
            break;
        case 5:
            StartScript(14493, local_7, local_6);
            break;
        case 6:
            StartScript(14819, local_7, local_6);
            break;
        case 9:
            StartScript(15359, local_7, local_6);
            break;
        case 10:
            StartScript(15583, local_7, local_6);
            if (local_11) {
                StartScript(15819, local_11, 0);
            }
            if (local_12) {
                StartScript(15819, local_12, 0);
            }
            break;
        case 15:
            StartSfx(local_6 + 126, 100);
            break;
        case 16:
            StartSfx(local_6 + 126, 100);
            break;
        case 11:
            PlayUISound(local_6 + 115);
            break;
        case 12:
            PlayUISound(local_6 + 115);
            break;
        case 13:
            PlayUISound(local_6 + 104);
            break;
        case 14:
            PlayUISound(local_6 + 104);
            break;
        case 17:
            StartScript(16003, local_7, local_6);
            break;
        }
    } else if (local_14 == 7) {
        switch (local_16) {
        case 0:
            StartScript(12733, local_7, local_6);
            break;
        case 1:
            StartScript(13859, local_7, local_6);
            break;
        case 2:
            StartScript(15230, local_7, local_6);
            break;
        case 3:
            StartScript(13095, local_7, local_6);
            break;
        case 4:
            StartScript(13498, local_7, local_6);
            break;
        case 7:
            StartScript(14136, local_7, local_6);
            break;
        case 8:
            StartScript(14343, local_7, local_6);
            break;
        case 5:
            StartScript(14592, local_7, local_6);
            break;
        case 6:
            StartScript(14918, local_7, local_6);
            break;
        case 9:
            StartScript(15416, local_7, local_6);
            break;
        case 10:
            StartScript(15643, local_7, local_6);
            if (local_11) {
                StartScript(15866, local_11, 0);
            }
            if (local_12) {
                StartScript(15866, local_12, 0);
            }
            break;
        case 15:
            StartSfx(local_6 + 127, 100);
            break;
        case 16:
            StartSfx(local_6 + 127, 100);
            break;
        case 11:
            PlayUISound(local_6 + 116);
            break;
        case 12:
            PlayUISound(local_6 + 116);
            break;
        case 13:
            PlayUISound(local_6 + 105);
            break;
        case 14:
            PlayUISound(local_6 + 105);
            break;
        case 17:
            StartScript(16102, local_7, local_6);
            break;
        }
    } else if (local_14 == 9) {
        switch (local_16) {
        case 0:
            StartScript(12811, local_7, local_6);
            break;
        case 1:
            StartScript(13916, local_7, local_6);
            break;
        case 2:
            StartScript(15245, local_7, local_6);
            break;
        case 3:
            StartScript(13236, local_7, local_6);
            break;
        case 4:
            StartScript(13639, local_7, local_6);
            break;
        case 7:
            StartScript(14193, local_7, local_6);
            break;
        case 8:
            StartScript(14400, local_7, local_6);
            break;
        case 5:
            StartScript(14670, local_7, local_6);
            break;
        case 6:
            StartScript(14996, local_7, local_6);
            break;
        case 9:
            StartScript(15473, local_7, local_6);
            break;
        case 10:
            StartScript(15703, local_7, local_6);
            if (local_11) {
                StartScript(15913, local_11, 0);
            }
            if (local_12) {
                StartScript(15913, local_12, 0);
            }
            break;
        case 15:
            StartSfx(local_6 + 128, 100);
            break;
        case 16:
            StartSfx(local_6 + 128, 100);
            break;
        case 11:
            PlayUISound(local_6 + 120);
            break;
        case 12:
            PlayUISound(local_6 + 120);
            break;
        case 13:
            PlayUISound(local_6 + 106);
            break;
        case 14:
            PlayUISound(local_6 + 106);
            break;
        case 17:
            StartScript(16159, local_7, local_6);
            break;
        }
    } else if (local_14 == 10) {
        switch (local_16) {
        case 0:
            StartScript(12868, local_7, local_6);
            break;
        case 1:
            StartScript(14015, local_7, local_6);
            break;
        case 2:
            StartScript(15302, local_7, local_6);
            break;
        case 3:
            StartScript(13293, local_7, local_6);
            break;
        case 4:
            StartScript(13696, local_7, local_6);
            break;
        case 7:
            StartScript(14250, local_7, local_6);
            break;
        case 8:
            StartScript(14457, local_7, local_6);
            break;
        case 5:
            StartScript(14741, local_7, local_6);
            break;
        case 6:
            StartScript(15067, local_7, local_6);
            break;
        case 9:
            StartScript(15530, local_7, local_6);
            break;
        case 10:
            StartScript(15763, local_7, local_6);
            if (local_11) {
                StartScript(15960, local_11, 0);
            }
            if (local_12) {
                StartScript(15960, local_12, 0);
            }
            break;
        case 15:
            StartSfx(local_6 + 129, 100);
            break;
        case 16:
            StartSfx(local_6 + 129, 100);
            break;
        case 11:
            PlayUISound(local_6 + 117);
            break;
        case 12:
            PlayUISound(local_6 + 117);
            break;
        case 13:
            PlayUISound(local_6 + 107);
            break;
        case 14:
            PlayUISound(local_6 + 107);
            break;
        case 17:
            StartScript(16216, local_7, local_6);
            break;
        }
    } else {
        switch (local_16) {
        case 0:
            StartScript(12911, local_7, local_6);
            break;
        case 13:
            PlayUISound(local_6 + 108);
            break;
        case 14:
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
    var local_2;
    local_2 = GetActivePlayer();
    switch (arg0) {
    case 0:
        break;
    case 1:
        sub_028DC(0, 0);
        SetFrogEnergy(FROG_ENERGY_GOOD);
        break;
    case 2:
        sub_0282A(0, 0);
        if (GetLastUsedItem(local_2) != ITEM_FROG_GUARD) {
            SetFrogEnergy(FROG_ENERGY_TIRED);
        }
        break;
    case 9:
        sub_02F26(0, 0);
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
        IncrementScriptCounter();
        local_2 = IsSpiderUnderWeb(arg0);
        if (local_2 == 0) {
            sub_0231D(arg0, 0);
        } else if (local_2 == 1) {
            sub_0231D(arg0, 1);
        }
        break;
    case 4:
        break;
    }
    end;
}

event_3(arg0, arg1) {
    switch (arg1) {
    case 1:
        break;
    case 2:
        break;
    case 3:
        sub_023CF(arg0, 0);
        break;
    case 4:
        break;
    }
    end;
}

event_4(arg0, arg1) {
    HitSnake(GetActor(58));
    end;
}

event_5(arg0, arg1) {
    HitSnake(GetActor(59));
    end;
}

event_6(arg0, arg1) {
    HitSnake(GetActor(60));
    end;
}

event_7(arg0, arg1) {
    HitSnake(GetActor(61));
    end;
}

event_8(arg0, arg1) {
    AddToScore(arg1);
    end;
}

event_9(arg0, arg1) {
    var local_2, local_4, local_5;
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
        if (GetLastUsedItem(local_4) == ITEM_LUCKY_PLAQUE) {
            local_2 = sub_0316F(2);
        } else {
            local_2 = sub_0316F(0);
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
        sub_02ECB(arg0, local_5);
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

event_10(arg0, arg1) {
    var local_2;
    local_2 = GetFlyKind(arg0);
    SetCornerShotSpread(2.0f);
    SetCornerShotField4(-1.0f);
    switch (arg1) {
    case 1:
        StartSceneView(arg0, 1, 1);
        sub_016E0(ActiveFrog(), arg0, 2.0f, 75.0f, 0.6f, 0.7f);
        SetCameraMode(18);
        if (GetStrokePlaySelected() == 6) {
            Wait(50);
            SetUseEventTick(1);
            ShowMessage(80);
            CloseEventMessageWidget();
            SetUseEventTick(0);
        }
        break;
    case 2:
        IncrementScriptCounter();
        if (local_2 == FLY_KIND_NORMAL) {
            SetFrogEnergy(FROG_ENERGY_GOOD);
            sub_022E1(arg0, 0);
        } else if (local_2 == FLY_KIND_GOLD) {
            SetFrogEnergy(FROG_ENERGY_HIGH);
            sub_022E1(arg0, 1);
            sub_0121C(arg0);
        } else if (local_2 == FLY_KIND_POISON) {
            SetFrogEnergy(FROG_ENERGY_DIZZY);
            sub_0121C(arg0);
            sub_022E1(arg0, 2);
        }
        Wait(10);
        HandOverSceneView(arg0, 0, 1);
        RefreshCameraLookAt();
        break;
    }
    end;
}

event_11(arg0, arg1) {
    var local_2, local_3, local_4;
    if (CheckMusicEnabled()) {
        PlayStreamTrack(0, 1);
    }
    SetIntroCurveTable(87);
    sub_02185();
    SetSkyDomePosition(20.0f, 0, 25.0f);
    QueueLateTimedShapeNode(GetActor(10), 88);
    QueueLateTimedShapeNode(GetActor(11), 88);
    QueueLateTimedShapeNode(GetActor(12), 88);
    QueueLateTimedShapeNode(GetActor(13), 88);
    FlagsToChain(GetActor(600), GetActor(601));
    FlagsToChain(GetActor(602), GetActor(603));
    FlagsToChain(GetActor(604), GetActor(605));
    InitTrampoline(51, 2.0f + 0.05f, 2.8f);
    InitTrampoline(52, 2.0f + 0.05f, 5.0f);
    InitLilyPad(53, 4.0f, 15.0f, 0.4f, 0.1f);
    SetActorFlags(GetActor(54), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(55), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(56), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(57), ACTOR_FLAG_TRIGGER_STANDING);
    InitSnake(GetActor(62), GetActor(58), 24675, 26.0f, 13.5f);
    InitSnake(GetActor(63), GetActor(59), 24675, 16.0f, 11.0f);
    InitSnake(GetActor(64), GetActor(60), 24675, 21.0f, 6.0f);
    InitSnake(GetActor(65), GetActor(61), 24675, 27.0f, 10.0f);
    InitBonusBubble(GetActor(66), 50);
    InitBonusBubble(GetActor(67), 50);
    InitBonusBubble(GetActor(68), 50);
    InitBonusBubble(GetActor(69), 50);
    InitBonusBubble(GetActor(70), 50);
    InitBonusBubble(GetActor(71), 100);
    InitBonusBubble(GetActor(72), 100);
    InitBonusBubble(GetActor(73), 100);
    InitBonusBubble(GetActor(74), 50);
    InitBonusBubble(GetActor(75), 50);
    InitBonusBubble(GetActor(76), 50);
    InitBonusBubble(GetActor(77), 50);
    InitBonusBubble(GetActor(78), 50);
    InitBonusBubble(GetActor(79), 50);
    InitBonusBubble(GetActor(80), 50);
    InitBonusBubble(GetActor(81), 50);
    InitBonusBubble(GetActor(82), 50);
    InitBonusBubble(GetActor(83), 50);
    InitBonusBubble(GetActor(96), 50);
    InitBonusBubble(GetActor(97), 50);
    InitBonusBubble(GetActor(98), 100);
    InitBonusBubble(GetActor(99), 100);
    InitBonusBubble(GetActor(100), 100);
    SetActorFlags(GetActor(98), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(99), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(100), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    local_2 = AimZone();
    local_3 = StartZone();
    if (local_2 == 1 && local_3 == 2 || local_2 == 2 && local_3 == 1) {
        ClearActorFlags(GetActor(100), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    } else if (local_2 == 1 && local_3 == 3 || local_2 == 3 && local_3 == 1) {
        ClearActorFlags(GetActor(99), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    } else if (local_2 == 2 && local_3 == 3 || local_2 == 3 && local_3 == 2) {
        ClearActorFlags(GetActor(98), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    }
    sub_030A3();
    SpawnGimmickModels();
    InitMysterySpace(84, 102, 2.0f);
    InitMysterySpace(85, 101, 2.0f);
    sub_0073E();
    sub_0167D(GetActor(84));
    sub_0167D(GetActor(85));
    sub_011D4(86);
    sub_011D4(87);
    InitFly(88, 0, 0);
    sub_011D4(89);
    sub_011D4(90);
    sub_011D4(91);
    sub_011D4(92);
    sub_011D4(93);
    sub_011D4(94);
    sub_011D4(95);
    local_4 = GetStrokePlaySelected();
    switch (local_4) {
    case 1:
        sub_06B20();
        break;
    case 2:
        sub_06C4D();
        break;
    case 3:
        SetActorFlags(GetActor(71), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(72), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(103), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(104), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(105), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(106), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(107), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(108), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(600), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        sub_06CC9();
        break;
    case 4:
        sub_06E72();
        break;
    case 5:
        sub_06F9B();
        break;
    case 6:
        sub_06FF0();
        break;
    case 7:
        sub_07091();
        break;
    case 8:
        SetActorFlags(GetActor(71), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(72), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(103), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(104), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(105), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(106), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(107), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(108), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(600), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        sub_07373(0);
        break;
    case 9:
        sub_07373(1);
        break;
    case 10:
        sub_07373(2);
        break;
    case 0:
        sub_08C51();
        break;
    }
    end;
}

sub_07638() {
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

sub_0769E(arg0) {
    var local_2, local_3, local_4;
    if (arg0 >= 0) {
        SetCpuAimPoint(arg0);
        local_2 = ReadSearchTableWord(arg0, 0);
        local_3 = ReadSearchTableWord(arg0, 1);
        local_4 = ReadSearchTableWord(arg0, 2);
        AimAt(local_2, local_3, local_4);
        sub_07D09();
    } else {
        AimAtAimTarget();
        SetCpuAimPoint(-1);
        sub_08241();
    }
    EndCpuAim();
    return;
}

sub_07709(arg0) {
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

sub_0775C(arg0) {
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

sub_07826(arg0) {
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

sub_07870(arg0) {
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
                if (!(!sub_07709(local_7))) {
                    local_6 = AimDistanceXZ();
                    if (local_5 >= local_6 && sub_07C39()) {
                        local_7 = sub_07826(local_6) + sub_0775C(local_7);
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

sub_07968(arg0) {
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
                    if (sub_07C39()) {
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

sub_07AE7(arg0) {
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

sub_07BB3() {
    var local_2, local_3, local_4;
    local_3 = ShotRange();
    local_4 = TargetDistanceXZ();
    if (local_3 > local_4) {
        if (local_4 * 0.5f > LandingDistanceXZ()) {
            sub_08241();
            g_landingDistance = LandingDistanceXZ();
            if (local_4 * 0.5f < g_landingDistance) {
                if (sub_07D09()) {
                    return 1;
                }
            }
        } else {
            local_2 = sub_07D09();
        }
    } else {
        local_2 = 0;
    }
    return local_2;
}

sub_07C39() {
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
        sub_0807A();
        local_3 = sub_07F25();
    }
    SetShotAngle(local_5);
    SetShotSpeed(local_6);
    local_2 = local_3;
    return local_2;
}

sub_07D09() {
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
        sub_0807A();
        sub_07DA0();
        sub_0813B();
        CloseEventMessageWidget();
    }
    CloseEventMessageWidget();
    return;
}

sub_07DA0() {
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
        sub_08052(g_landingDistance);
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
            sub_081CB();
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

sub_08052(arg0) {
    var local_2;
    local_2 = LandingToAimAngle();
    if (fabsf(local_2) >= 0.5f) {
        TurnAim(local_2);
    }
    return;
}

sub_0807A() {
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

sub_0813B() {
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

sub_081CB() {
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

sub_08241() {
    var local_2, local_3, local_4, local_5;
    g_aimDistance = AimDistanceXZ();
    g_landingDistance = LandingDistanceXZ();
    local_2 = g_landingDistance;
    local_4 = ShotAngle();
    do {
        local_3 = local_2;
        local_5 = local_4;
        local_4 = AddShotAngle(-1.0f);
        sub_08052(local_2);
        SimulateShot();
        local_2 = LandingDistanceXZ();
    } while (local_2 > local_3 && local_2 < g_aimDistance);
    SetShotAngle(local_5);
    return;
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
    g_dislikedKind1 = 1005;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 18.0f;
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_07BB3()) {
            local_2 = sub_07870(10.0f);
        }
        break;
    case 1:
        if (!sub_07BB3()) {
            local_2 = sub_07870(10.0f);
        }
        break;
    case 2:
        if (!sub_07BB3()) {
            local_2 = sub_07870(10.0f);
        }
        break;
    case 3:
        if (!sub_07BB3()) {
            local_2 = sub_07870(10.0f);
        }
        break;
    case 4:
        if (!sub_07BB3()) {
            local_2 = sub_07870(10.0f);
        }
        break;
    case 5:
        if (!sub_07BB3()) {
            local_2 = sub_07870(10.0f);
        }
        break;
    case 6:
        if (!sub_07BB3()) {
            local_2 = sub_07AE7(10.0f);
        }
        break;
    case 7:
        if (!sub_07BB3()) {
            local_2 = sub_07AE7(10.0f);
        }
        break;
    }
    sub_0769E(1 | HI);
    end;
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
    g_dislikedKind1 = 1005;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 18.0f;
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_07BB3()) {
            local_2 = sub_07870(10.0f);
        }
        break;
    case 1:
        if (!sub_07BB3()) {
            local_2 = sub_07870(10.0f);
        }
        break;
    case 2:
        if (!sub_07BB3()) {
            local_2 = sub_07870(10.0f);
        }
        break;
    case 3:
        if (!sub_07BB3()) {
            local_2 = sub_07870(10.0f);
        }
        break;
    case 4:
        if (!sub_07BB3()) {
            local_2 = sub_07870(10.0f);
        }
        break;
    case 5:
        if (!sub_07BB3()) {
            local_2 = sub_07870(10.0f);
        }
        break;
    case 6:
        if (!sub_07BB3()) {
            local_2 = sub_07AE7(10.0f);
        }
        break;
    case 7:
        if (!sub_07BB3()) {
            local_2 = sub_07AE7(10.0f);
        }
        break;
    }
    sub_0769E(1 | HI);
    end;
}

event_14(arg0, arg1) {
    var local_2, local_3;
    SetCpuPowerTarget(0.97f + RandomFloat() * 0.02f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1005;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 0;
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_07870(90.0f);
        break;
    case 1:
        local_2 = sub_07870(90.0f);
        break;
    case 2:
        local_2 = sub_07870(45.0f);
        break;
    case 3:
        if (!sub_07BB3()) {
            local_2 = sub_07AE7(30.0f);
        }
        break;
    case 4:
        if (!sub_07BB3()) {
            local_2 = sub_07AE7(20.0f);
        }
        break;
    case 5:
        if (!sub_07BB3()) {
            local_2 = sub_07AE7(10.0f);
        }
        break;
    case 6:
        if (!sub_07BB3()) {
            local_2 = sub_07AE7(10.0f);
        }
        break;
    case 7:
        if (!sub_07BB3()) {
            local_2 = sub_07AE7(180.0f);
        }
        break;
    }
    sub_0769E(local_2);
    end;
}

event_15(arg0, arg1) {
    var local_2, local_3;
    SetCpuPowerTarget(0.95f + RandomFloat() * 0.04f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 0;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 1005;
    g_preferredDistance = 20.0f;
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_07BB3()) {
            local_2 = sub_07968(15.0f);
        }
        break;
    case 1:
        if (!sub_07BB3()) {
            local_2 = sub_07968(10.0f);
        }
        break;
    case 2:
        if (!sub_07BB3()) {
            local_2 = sub_07870(10.0f);
        }
        break;
    case 3:
        if (!sub_07BB3()) {
            local_2 = sub_07870(10.0f);
        }
        break;
    case 4:
        if (!sub_07BB3()) {
            local_2 = sub_07870(10.0f);
        }
        break;
    case 5:
        if (!sub_07BB3()) {
            local_2 = sub_07870(10.0f);
        }
        break;
    case 6:
        if (!sub_07BB3()) {
            local_2 = sub_07AE7(10.0f);
        }
        break;
    case 7:
        if (!sub_07BB3()) {
            local_2 = sub_07AE7(180.0f);
        }
        break;
    }
    sub_0769E(local_2);
    end;
}

event_16(arg0, arg1) {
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
    sub_07638();
    local_3 = ActivePlayerStrokeIndex();
    if (local_3 >= 2) {
        if (PlayerScore(arg0) + 700 < g_bestHumanScore) {
            SetCpuAiScript(arg0, 33475);
            sub_082C3(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 10 + 4);
        local_2 = sub_07870(90.0f);
        break;
    case 1:
        local_2 = sub_07870(60.0f);
        break;
    case 2:
        local_2 = sub_07870(45.0f);
        break;
    case 3:
        local_2 = sub_07870(30.0f);
        break;
    case 4:
        if (!sub_07BB3()) {
            local_2 = sub_07AE7(20.0f);
        }
        break;
    case 5:
        if (!sub_07BB3()) {
            local_2 = sub_07AE7(10.0f);
        }
        break;
    case 6:
        if (!sub_07BB3()) {
            local_2 = sub_07AE7(10.0f);
        }
        break;
    case 7:
        if (!sub_07BB3()) {
            local_2 = sub_07AE7(180.0f);
        }
        break;
    }
    sub_0769E(local_2);
    end;
}

event_17(arg0, arg1) {
    var local_2, local_3;
    SetCpuPowerTarget(0.9f + RandomFloat() * 0.06f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 1029;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 0;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    sub_07638();
    g_targetKind = 0;
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_07870(45.0f);
        break;
    case 1:
        g_preferredDistance = 1.0f;
        local_2 = sub_07870(60.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_07870(110.0f);
        break;
    case 3:
        g_preferredDistance = 0;
        local_2 = sub_07870(20.0f);
        break;
    case 4:
        if (!sub_07BB3()) {
            local_2 = sub_07870(15.0f);
        }
        break;
    case 5:
        if (!sub_07BB3()) {
            local_2 = sub_07870(15.0f);
        }
        break;
    case 6:
        if (!sub_07BB3()) {
            local_2 = sub_07AE7(15.0f);
        }
        break;
    case 7:
        if (!sub_07BB3()) {
            local_2 = sub_07AE7(180.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_0769E(local_2);
    end;
}

event_18(arg0, arg1) {
    var local_2, local_3;
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1020;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1029;
    g_dislikedKind2 = 1028;
    g_preferredDistance = 0;
    local_3 = ActivePlayerStrokeIndex();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_07870(10.0f);
        break;
    case 1:
        local_2 = sub_07870(180.0f);
        break;
    case 2:
        local_2 = sub_07870(180.0f);
        break;
    case 3:
        if (!sub_07BB3()) {
            local_2 = sub_07AE7(20.0f);
        }
        break;
    case 4:
        if (!sub_07BB3()) {
            local_2 = sub_07AE7(10.0f);
        }
        break;
    case 5:
        if (!sub_07BB3()) {
            local_2 = sub_07AE7(10.0f);
        }
        break;
    case 6:
        if (!sub_07BB3()) {
            local_2 = sub_07AE7(10.0f);
        }
        break;
    case 7:
        if (!sub_07BB3()) {
            local_2 = sub_07AE7(180.0f);
        }
        break;
    }
    sub_0769E(local_2);
    end;
}
