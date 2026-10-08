// ice3.db: 50 events, 41 subroutines (tools/kerovm_decompile.py)

sub_0073E() {
    var local_2, local_3;
    local_3 = GetLevelEffectActor(0);
    if (local_3) {
        SetActorFlags(local_3, ACTOR_FLAG_DYNAMIC);
        AllocTaskAndApplySpawnTemplateInline1(local_3, 0, 2, 17);
        StepTrailPool(local_3, 1, 2, 19);
        AllocTaskAndApplySpawnTemplateInline1(local_3, 2, 2, 18);
        AllocTaskAndApplySpawnTemplate(local_3, 3, 10, 20, GetActor(27));
        SetTaskAngleField0x78AndCallbackField0x14(local_3, 3, 60.0f);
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
    local_3 = FindNthActorByTypeField0x16(arg0, 5, local_2);
    while (local_3) {
        SetActorFlags(local_3, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        local_2 = local_2 + 1;
        local_3 = FindNthActorByTypeField0x16(arg0, 5, local_2);
    }
    return;
}

sub_0167D(arg0) {
    SetActorExtraDataByteField0x23AndSubState(arg0, 1);
    return;
}

sub_016E0(arg0, arg1, arg2, arg3, arg4, arg5) {
    StartSceneViewDuel(arg0, arg1, arg2, arg3, arg4, 0, arg5, 1);
    return;
}

sub_017A0(arg0, arg1, arg2, arg3, arg4, arg5, arg6) {
    StartSceneViewDuel(arg0, arg1, arg2, arg3, arg4, arg5, arg6, 1);
    return;
}

sub_01C93(arg0) {
    var local_2;
    local_2 = PlayMode();
    if (local_2 == 0 || local_2 == 1) {
        SetGimmickSeenBits(11, 1 << arg0);
        if (GetGimmickSeenBits(11) == 15) {
            UnlockBottleCap(37);
        }
    }
    return;
}

sub_01ECD(arg0) {
    var local_2, local_3, local_4, local_5, local_6, local_7, local_8, local_9, local_10, local_11, local_12;
    SetActorFlags(arg0, ACTOR_FLAG_DISABLED);
    local_4 = GetActor(7);
    local_11 = FindNthActorByTypeField0x16(local_4, 5, 1);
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
            local_6 = AllocRenderSlotEntry(local_4, 11, 0);
            ClearActorFlags(local_5, ACTOR_FLAG_HIDDEN);
            SetActorSubStateWord0x0(local_6, local_5);
            SetActorExtraDataVec3Field0x18(local_6, 0, 1.0f, 0);
            SetActorExtraDataRotationMatrix3x3Fields(local_6, 1, 0);
            StepTrailPool(local_5, 1, 3, 49);
            SetTaskFlags(local_5, 1, PARTICLE_TASK_LOCAL_SPACE);
            Wait(5);
            local_7 = AllocActor(5, local_4, -1);
            local_8 = AllocRenderSlotEntry(local_4, 11, 0);
            ClearActorFlags(local_7, ACTOR_FLAG_HIDDEN);
            SetActorSubStateWord0x0(local_8, local_7);
            SetActorExtraDataVec3Field0x18(local_8, 0, -1.3f, 0);
            SetActorExtraDataRotationMatrix3x3Fields(local_8, 1, 0);
            StepTrailPool(local_7, 0, 4, 51);
            StepTrailPool(local_7, 1, 4, 52);
            StepTrailPool(local_7, 2, 4, 53);
            Wait(5);
            if (ActivePlayerField00() == 0) {
                PlayUISound(371);
            } else {
                PlayUISound(370);
            }
            Wait(15);
            SetTaskFlags(local_5, 1, PARTICLE_TASK_PAUSED);
            Wait(40);
            local_9 = AllocActor(5, local_4, -1);
            local_10 = AllocRenderSlotEntry(local_4, 11, 0);
            ClearActorFlags(local_9, ACTOR_FLAG_HIDDEN);
            SetActorSubStateWord0x0(local_10, local_9);
            SetActorExtraDataVec3Field0x18(local_10, 0, 1.0f, 0);
            SetActorExtraDataRotationMatrix3x3Fields(local_10, 1, 0);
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
            sub_05551();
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

sub_02284() {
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
            local_6 = AllocRenderSlotEntry(local_4, 11, 0);
            SetActorSubStateWord0x0(local_6, local_5);
            SetActorExtraDataVec3Field0x18(local_6, 0, 1.0f, 0);
            SetActorExtraDataRotationMatrix3x3Fields(local_6, 1, 0);
        }
        ClearActorFlags(local_4, ACTOR_FLAG_HIDDEN);
        local_5 = AllocRenderSlotEntry(local_4, 20, 0);
        ActorExtraDataAngle0x14FromDegrees(local_5, 30.0f);
        local_4 = AllocActor(5, 0, -1);
        AddStatePositionOffsetToTarget(local_4, 0, -0.1f, 0);
        ClearActorFlags(local_4, ACTOR_FLAG_HIDDEN);
        SetActorFlags(local_4, ACTOR_FLAG_DEFER_DRAW);
        StepTrailPool(local_4, 0, 0, 57);
        StepTrailPool(local_4, 1, 0, 58);
        local_4 = GetActor(29);
        AddStatePositionOffsetToTarget(local_4, 0, -0.2f, 0);
        QueueActorSpawnB(local_4, 60);
    }
    return;
}

sub_023E0(arg0, arg1) {
    var local_2, local_3;
    local_2 = UpdateLevelTallySoundAndCounter(1, arg1);
    local_3 = SpawnNumberPopup(0, 2, 0, local_2, arg0);
    SetNumberPopupMode(local_3, 1, 3.0f, 0);
    AddToLevelTally(local_2);
    return;
}

sub_0241C(arg0, arg1) {
    var local_2, local_3, local_4;
    local_4 = ActiveFrog();
    local_2 = UpdateLevelTallySoundAndCounter(3, arg1);
    local_3 = SpawnNumberPopup(0, 2, 0, local_2, local_4);
    SetNumberPopupMode(local_3, 1, 3.0f, 0);
    SetActorPos(local_3, 0, 0.5f, 0);
    AddToLevelTally(local_2);
    return;
}

sub_02929(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = UpdateLevelTallySoundAndCounter(43, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 3.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_029DB(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = UpdateLevelTallySoundAndCounter(41, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 2.0f, 0);
    SetActorPos(local_4, 0, 0.5f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_02A8D(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = UpdateLevelTallySoundAndCounter(33, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 1.0f, 0);
    SetActorPos(local_4, 0, 2.0f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_02BF1(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = UpdateLevelTallySoundAndCounter(9, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 1.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_02FCA(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = UpdateLevelTallySoundAndCounter(46, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, arg0);
    SetNumberPopupMode(local_4, 1, 3.0f, 0);
    SetActorPos(local_4, 0, 0.8f, -0.5f);
    AddToLevelTally(local_3);
    return;
}

sub_03025(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = UpdateLevelTallySoundAndCounter(47, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 1.0f, 0);
    SetActorPos(local_4, 0, 0.5f, 0);
    AddToLevelTally(local_3);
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

sub_053F1() {
    var local_2, local_3, local_4, local_5;
    local_2 = AimZone();
    local_3 = ActivePlayerCharacter();
    local_4 = ActivePlayerGimmick1();
    local_5 = ActivePlayerGimmick2();
    switch (local_2) {
    case 1:
        SetActorPos(local_3, 21.88f, 0, 9.015f);
        if (local_4) {
            SetActorPos(local_4, 21.88f, 0, 9.015f);
        }
        if (local_5) {
            SetActorPos(local_5, 21.88f, 0, 9.015f);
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
        SetActorPos(local_3, 58.65f, 8.5f, 47.42f);
        if (local_4) {
            SetActorPos(local_4, 58.65f, 8.5f, 47.42f);
        }
        if (local_5) {
            SetActorPos(local_5, 58.65f, 8.5f, 47.42f);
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
        SetActorPos(local_3, 17.25f, 0, 67.25f);
        if (local_4) {
            SetActorPos(local_4, 17.25f, 0, 67.25f);
        }
        if (local_5) {
            SetActorPos(local_5, 17.25f, 0, 67.25f);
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

sub_05551() {
    var local_2, local_3, local_4, local_5, local_6, local_7, local_8, local_9, local_10, local_11, local_12, local_13, local_14, local_15, local_16, local_17;
    sub_053F1();
    local_15 = ActivePlayerField00();
    local_16 = AimZone();
    local_2 = 0;
    local_3 = 0;
    local_4 = 0;
    local_9 = GetActivePlayer();
    local_7 = ActivePlayerCharacter();
    local_11 = ActivePlayerGimmick1();
    local_12 = ActivePlayerGimmick2();
    local_17 = PlayerCharacterKind(local_9);
    local_8 = PlayerScore(local_9);
    local_5 = ActivePlayerField00();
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
            if (local_17 == 0 || local_17 == 13 || local_17 == 14) {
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
    switch (local_16) {
    case 1:
        AxisAngleToSceneRotation(-0.79f, 0.55f, -0.268f, 0.297f);
        SetVecXYZ(22.44f, 0.98f, 5.5f);
        FaceToward(local_7, 22.44f, 0.98f, 5.5f);
        if (local_11) {
            FaceToward(local_11, 22.44f, 0.98f, 5.5f);
        }
        if (local_12) {
            FaceToward(local_12, 22.44f, 0.98f, 5.5f);
        }
        break;
    case 2:
        AxisAngleToSceneRotation(-0.029f, 0.991f, -0.124f, 2.507f);
        SetVecXYZ(60.41f, 9.41f, 50.06f);
        FaceToward(local_7, 60.41f, 9.41f, 50.06f);
        if (local_11) {
            FaceToward(local_11, 60.41f, 9.41f, 50.06f);
        }
        if (local_12) {
            FaceToward(local_12, 60.41f, 9.41f, 50.06f);
        }
        break;
    case 3:
        AxisAngleToSceneRotation(-0.006f, 0.992f, -0.122f, 2.815f);
        SetVecXYZ(18.23f, 0.81f, 70.04f);
        FaceToward(local_7, 18.23f, 0.81f, 70.04f);
        if (local_11) {
            FaceToward(local_11, 18.23f, 0.81f, 70.04f);
        }
        if (local_12) {
            FaceToward(local_12, 18.23f, 0.81f, 70.04f);
        }
        break;
    }
    SetActorSubtype(local_7, 7);
    SetActorExtraDataFlagBit0x40000000(local_7, local_14);
    if (local_11) {
        SetActorSubtype(local_11, 7);
        SetActorExtraDataFlagBit0x40000000(local_11, local_14);
    }
    if (local_12) {
        SetActorSubtype(local_12, 7);
        SetActorExtraDataFlagBit0x40000000(local_12, local_14);
    }
    if (local_17 == 18) {
        SetActorAnimChannelNodeFlag(local_7, 5, 0);
    } else if (local_17 == 19) {
        SetActorAnimChannelNodeFlag(local_7, 6, 0);
    }
    local_6 = 0;
    if (local_14 == 8) {
        switch (local_17) {
        case 0:
            StartScript(12931, local_7, local_6);
            break;
        case 1:
            StartScript(14015, local_7, local_6);
            break;
        case 2:
            StartScript(15400, local_7, local_6);
            break;
        case 3:
            StartScript(13209, local_7, local_6);
            break;
        case 4:
            StartScript(13612, local_7, local_6);
            break;
        case 7:
            StartScript(14334, local_7, local_6);
            break;
        case 8:
            StartScript(14541, local_7, local_6);
            break;
        case 5:
            StartScript(14748, local_7, local_6);
            break;
        case 6:
            StartScript(15074, local_7, local_6);
            break;
        case 9:
            StartScript(15614, local_7, local_6);
            break;
        case 10:
            StartScript(15838, local_7, local_6);
            if (local_11) {
                StartScript(16074, local_11, 0);
            }
            if (local_12) {
                StartScript(16074, local_12, 0);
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
            StartScript(16258, local_7, local_6);
            break;
        case 18:
            StartScript(16549, local_7, local_6);
            break;
        case 19:
            StartScript(16721, local_7, local_6);
            break;
        }
    } else if (local_14 == 7) {
        switch (local_17) {
        case 0:
            StartScript(12988, local_7, local_6);
            break;
        case 1:
            StartScript(14114, local_7, local_6);
            break;
        case 2:
            StartScript(15485, local_7, local_6);
            break;
        case 3:
            StartScript(13350, local_7, local_6);
            break;
        case 4:
            StartScript(13753, local_7, local_6);
            break;
        case 7:
            StartScript(14391, local_7, local_6);
            break;
        case 8:
            StartScript(14598, local_7, local_6);
            break;
        case 5:
            StartScript(14847, local_7, local_6);
            break;
        case 6:
            StartScript(15173, local_7, local_6);
            break;
        case 9:
            StartScript(15671, local_7, local_6);
            break;
        case 10:
            StartScript(15898, local_7, local_6);
            if (local_11) {
                StartScript(16121, local_11, 0);
            }
            if (local_12) {
                StartScript(16121, local_12, 0);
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
            StartScript(16357, local_7, local_6);
            break;
        case 18:
            StartScript(16592, local_7, local_6);
            break;
        case 19:
            StartScript(16785, local_7, local_6);
            break;
        }
    } else if (local_14 == 9) {
        switch (local_17) {
        case 0:
            StartScript(13066, local_7, local_6);
            break;
        case 1:
            StartScript(14171, local_7, local_6);
            break;
        case 2:
            StartScript(15500, local_7, local_6);
            break;
        case 3:
            StartScript(13491, local_7, local_6);
            break;
        case 4:
            StartScript(13894, local_7, local_6);
            break;
        case 7:
            StartScript(14448, local_7, local_6);
            break;
        case 8:
            StartScript(14655, local_7, local_6);
            break;
        case 5:
            StartScript(14925, local_7, local_6);
            break;
        case 6:
            StartScript(15251, local_7, local_6);
            break;
        case 9:
            StartScript(15728, local_7, local_6);
            break;
        case 10:
            StartScript(15958, local_7, local_6);
            if (local_11) {
                StartScript(16168, local_11, 0);
            }
            if (local_12) {
                StartScript(16168, local_12, 0);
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
            StartScript(16414, local_7, local_6);
            break;
        case 18:
            StartScript(16635, local_7, local_6);
            break;
        case 19:
            StartScript(16828, local_7, local_6);
            break;
        }
    } else if (local_14 == 10) {
        switch (local_17) {
        case 0:
            StartScript(13123, local_7, local_6);
            break;
        case 1:
            StartScript(14270, local_7, local_6);
            break;
        case 2:
            StartScript(15557, local_7, local_6);
            break;
        case 3:
            StartScript(13548, local_7, local_6);
            break;
        case 4:
            StartScript(13951, local_7, local_6);
            break;
        case 7:
            StartScript(14505, local_7, local_6);
            break;
        case 8:
            StartScript(14712, local_7, local_6);
            break;
        case 5:
            StartScript(14996, local_7, local_6);
            break;
        case 6:
            StartScript(15322, local_7, local_6);
            break;
        case 9:
            StartScript(15785, local_7, local_6);
            break;
        case 10:
            StartScript(16018, local_7, local_6);
            if (local_11) {
                StartScript(16215, local_11, 0);
            }
            if (local_12) {
                StartScript(16215, local_12, 0);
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
            StartScript(16471, local_7, local_6);
            break;
        case 18:
            StartScript(16678, local_7, local_6);
            break;
        case 19:
            StartScript(16871, local_7, local_6);
            break;
        }
    } else {
        switch (local_17) {
        case 0:
            StartScript(13166, local_7, local_6);
            break;
        case 13:
            PlayUISound(local_6 + 108);
            break;
        case 14:
            PlayUISound(local_6 + 108);
            break;
        }
    }
    while (!(GetActorExtraDataField(local_7) & 0x80000000)) {
        Wait(1);
    }
    Wait(20);
    ForwardVoidCallToRecordPlayerTurn();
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
    local_4 = ActivePlayerField00();
    if (local_4 < 9) {
        local_3 = FinishBonus();
        AddToLevelTally(local_3);
    } else {
        local_3 = 0;
    }
    SetActorFlag0x40Field0x16();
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
        if (local_2 == 6) {
            SetSlotByteField0x70(1);
        } else if (local_2 == 8 || local_2 == 9 || local_2 == 11 || local_2 == 12) {
            SetSlotByteField0x70(3);
        } else if (local_2 == 2 || local_2 == 5 || local_2 == 7) {
            SetSlotByteField0x70(4);
        } else {
            SetSlotByteField0x70(2);
        }
        break;
    case 2:
        sub_02929(0, 0);
        if (GetSlotByteField0x84(local_3) != 7 || local_2 != 11 || local_2 != 12) {
            SetSlotByteField0x70(4);
        }
        break;
    case 5:
        sub_02A8D(0, 0);
        SetSlotByteField0x70(4);
        break;
    case 3:
        sub_02BF1(0, 0);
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
        local_2 = GetActorExtraDataShortField0x2E(arg0);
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
    AddToLevelTally(arg1);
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
        DispatchActorExtraDataField0x1C(arg0, 30);
        break;
    case 2:
        DispatchActorExtraDataField0x1C(arg0, 50);
        break;
    case 3:
        DispatchActorExtraDataField0x1C(arg0, 70);
        break;
    case 4:
        DispatchActorExtraDataField0x1C(arg0, 100);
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
    switch (arg1) {
    case 0:
        break;
    case 1:
        DispatchActorExtraDataField0x1C(arg0, 70);
        break;
    case 2:
        DispatchActorExtraDataField0x1C(arg0, 100);
        break;
    case 3:
        DispatchActorExtraDataField0x1C(arg0, 100);
        break;
    case 4:
        DispatchActorExtraDataField0x1C(arg0, 100);
        break;
    case 5:
        break;
    case 6:
        break;
    }
    end;
}

event_6(arg0, arg1) {
    HitLilyPad(GetActor(89));
    end;
}

event_7(arg0, arg1) {
    HitLilyPad(GetActor(92));
    end;
}

event_8(arg0, arg1) {
    HitLilyPad(GetActor(95));
    end;
}

event_9(arg0, arg1) {
    HitLilyPad(GetActor(98));
    end;
}

event_10(arg0, arg1) {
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
        sub_007C5(arg0, GetActorExtraDataFloatField0x2C(arg0), 1);
        CopySceneSlotView(2, 1);
        ActivateView(2);
        SetCameraMode(4);
        SetCameraFollowTarget(arg0, 0.5f);
        PlaceFollowViewEye(0, -15.0f, 3.0f);
        RefreshCameraLookAt();
        break;
    case 1:
        local_4 = GetActivePlayer();
        if (GetSlotByteField0x84(local_4) == 17 || local_7 == 2) {
            local_6 = Random() % 10 + 1;
            if (local_6 < 4) {
                local_2 = sub_0326E(2);
            } else {
                local_2 = sub_0326E(1);
            }
        } else if (local_7 == 1 || local_7 == 3 || local_7 == 13) {
            local_6 = Random() % 10 + 1;
            if (local_6 < 3) {
                local_2 = sub_0326E(2);
            } else if (local_6 < 9) {
                local_2 = sub_0326E(1);
            } else {
                local_2 = sub_0326E(0);
            }
        } else if (local_7 == 12) {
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
        LookupAndStoreFieldPair(arg0, local_2);
        break;
    case 2:
        sub_00848(arg0, 5);
        local_2 = GetActorSubStateFlagByte(arg0);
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
        RecordPlayerItemSlotOrIncrementSoundCategoryCounter(GetActivePlayer(), GetActorSubStateFlagByte(arg0));
        ActivateView(0);
        RefreshCameraLookAt();
        break;
    case 4:
        break;
    }
    end;
}

event_11(arg0, arg1) {
    var local_2;
    local_2 = GetActivePlayer();
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(11);
        SetCornerShotBase(arg0);
        SetCornerShotCorner(1);
        SetCameraFollowTarget(arg0, 0);
        RefreshCameraLookAt();
        break;
    case 2:
        CopySceneSlotView(2, 1);
        ActivateView(2);
        SetCameraMode(1);
        SetCameraFollowTarget(arg0, 2.0f);
        PlaceFollowViewEye(180.0f, 0, 15.0f);
        RefreshCameraLookAt();
        break;
    case 3:
        if (GetSlotByteField0x84(local_2) != 7) {
            SetSlotByteField0x70(4);
        }
        SetCameraFollowTarget(ActiveFrog(), 0);
        RefreshCameraLookAt();
        break;
    case 4:
        ActivateView(0);
        RefreshCameraLookAt();
        sub_01C93(2);
        break;
    }
    end;
}

event_12(arg0, arg1) {
    var local_2;
    local_2 = GetActivePlayer();
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(11);
        SetCornerShotBase(arg0);
        SetCornerShotCorner(1);
        SetCameraFollowTarget(arg0, 0);
        RefreshCameraLookAt();
        break;
    case 2:
        CopySceneSlotView(2, 1);
        ActivateView(2);
        SetCameraMode(1);
        SetCameraFollowTarget(arg0, 2.0f);
        PlaceFollowViewEye(180.0f, 0, 15.0f);
        RefreshCameraLookAt();
        break;
    case 3:
        if (GetSlotByteField0x84(local_2) != 7) {
            SetSlotByteField0x70(4);
        }
        SetCameraFollowTarget(ActiveFrog(), 0);
        RefreshCameraLookAt();
        break;
    case 4:
        ActivateView(0);
        RefreshCameraLookAt();
        sub_01C93(3);
        break;
    }
    end;
}

event_13(arg0, arg1) {
    var local_2;
    local_2 = GetFlyKind(arg0);
    SetSharedFloatField0x8(2.0f);
    SetSharedFloatField0x4(-1.0f);
    switch (arg1) {
    case 1:
        StartSceneView(arg0, 1, 1);
        sub_016E0(ActiveFrog(), arg0, 2.0f, 75.0f, 0.6f, 0.7f);
        SetCameraMode(18);
        break;
    case 2:
        if (local_2 == 0) {
            SetSlotByteField0x70(2);
            sub_023E0(arg0, 0);
        } else if (local_2 == 1) {
            SetSlotByteField0x70(1);
            sub_023E0(arg0, 1);
            sub_0121C(arg0);
        } else if (local_2 == 2) {
            SetSlotByteField0x70(7);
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

event_14(arg0, arg1) {
    HitSnake(GetActor(374));
    end;
}

event_15(arg0, arg1) {
    HitSnake(GetActor(375));
    end;
}

event_16(arg0, arg1) {
    HitSnake(GetActor(376));
    end;
}

event_17(arg0, arg1) {
    HitSnake(GetActor(377));
    end;
}

event_18(arg0, arg1) {
    HitSnake(GetActor(378));
    end;
}

event_19(arg0, arg1) {
    HitSnake(GetActor(379));
    end;
}

event_20(arg0, arg1) {
    HitSnake(GetActor(380));
    end;
}

event_21(arg0, arg1) {
    HitSnake(GetActor(381));
    end;
}

event_22(arg0, arg1) {
    HitSnake(GetActor(382));
    end;
}

event_23(arg0, arg1) {
    HitSnake(GetActor(383));
    end;
}

event_24(arg0, arg1) {
    HitSnake(GetActor(384));
    end;
}

event_25(arg0, arg1) {
    HitSnake(GetActor(261));
    end;
}

event_26(arg0, arg1) {
    HitSnake(GetActor(437));
    end;
}

event_27(arg0, arg1) {
    UnlockBottleCap(30);
    end;
}

event_28(arg0, arg1) {
    var local_4, local_5, local_6, local_7;
    if (CheckMusicEnabled()) {
        DispatchOneArgByFlag1(2, 1);
    }
    SetLevelDataField0x85F8(68);
    sub_02284();
    QueueActorSpawnB(GetActor(10), 69);
    QueueActorSpawnB(GetActor(11), 69);
    QueueActorSpawnB(GetActor(12), 69);
    QueueActorSpawnB(GetActor(13), 69);
    QueueActorSpawnB(GetActor(14), 69);
    QueueActorSpawnB(GetActor(15), 69);
    QueueActorSpawnB(GetActor(16), 69);
    QueueActorSpawnB(GetActor(17), 69);
    QueueActorSpawnB(GetActor(18), 69);
    QueueActorSpawnB(GetActor(19), 69);
    QueueActorSpawnB(GetActor(20), 69);
    QueueActorSpawnB(GetActor(21), 69);
    SetSkyDomePosition(37.0f, 0, 37.0f);
    sub_08620();
    SetSceneSlotAndMaskField0x10(0, GetActor(40));
    sub_0B00E();
    ForwardVoidCallToResetSpawnParamRecordCluster();
    TwoValuesSwitch1(0, 0, 1.0f);
    TwoValuesSwitch1(0, 1, 0.7708f);
    TwoValuesSwitch1(0, 2, 0.54165f);
    TwoValuesSwitch1(0, 3, 0.3125f);
    TwoValuesSwitch1(1, 0, 2.0f);
    TwoValuesSwitch1(1, 1, 1.5416f);
    TwoValuesSwitch1(1, 2, 1.0833f);
    TwoValuesSwitch1(1, 3, 0.625f);
    InitActorCode1F(GetActor(67), 50);
    LookupToSetCurrentActorContext(67);
    NotifyActorSoundEvent(59);
    NotifyActorSoundEvent(60);
    NotifyActorSoundEvent(61);
    NotifyActorSoundEvent(62);
    NotifyActorSoundEvent(63);
    NotifyActorSoundEvent(64);
    NotifyActorSoundEvent(65);
    NotifyActorSoundEvent(69);
    NotifyActorSoundEvent(70);
    NotifyActorSoundEvent(73);
    NotifyActorSoundEvent(78);
    NotifyActorSoundEvent(79);
    NotifyActorSoundEvent(80);
    NotifyActorSoundEvent(81);
    NotifyActorSoundEvent(86);
    NotifyActorSoundEvent(58);
    NotifyActorSoundEvent(66);
    NotifyActorSoundEvent(68);
    NotifyActorSoundEvent(71);
    NotifyActorSoundEvent(74);
    NotifyActorSoundEvent(75);
    NotifyActorSoundEvent(76);
    NotifyActorSoundEvent(77);
    NotifyActorSoundEvent(82);
    NotifyActorSoundEvent(83);
    NotifyActorSoundEvent(84);
    NotifyActorSoundEvent(85);
    NotifyActorSoundEvent(137);
    NotifyActorSoundEvent(138);
    NotifyActorSoundEvent(139);
    NotifyActorSoundEvent(141);
    NotifyActorSoundEvent(142);
    NotifyActorSoundEvent(224);
    NotifyActorSoundEvent(227);
    NotifyActorSoundEvent(228);
    NotifyActorSoundEvent(229);
    SetActorExtraDataByteField0x27(GetActor(58), 1);
    SetActorExtraDataByteField0x27(GetActor(66), 1);
    SetActorExtraDataByteField0x27(GetActor(68), 1);
    SetActorExtraDataByteField0x27(GetActor(71), 1);
    SetActorExtraDataByteField0x27(GetActor(74), 1);
    SetActorExtraDataByteField0x27(GetActor(75), 1);
    SetActorExtraDataByteField0x27(GetActor(76), 1);
    SetActorExtraDataByteField0x27(GetActor(77), 1);
    SetActorExtraDataByteField0x27(GetActor(82), 1);
    SetActorExtraDataByteField0x27(GetActor(83), 1);
    SetActorExtraDataByteField0x27(GetActor(84), 1);
    SetActorExtraDataByteField0x27(GetActor(85), 1);
    SetActorExtraDataByteField0x27(GetActor(137), 1);
    SetActorExtraDataByteField0x27(GetActor(138), 1);
    SetActorExtraDataByteField0x27(GetActor(139), 1);
    SetActorExtraDataByteField0x27(GetActor(141), 1);
    SetActorExtraDataByteField0x27(GetActor(142), 1);
    SetActorExtraDataByteField0x27(GetActor(224), 1);
    SetActorExtraDataByteField0x27(GetActor(227), 1);
    SetActorExtraDataByteField0x27(GetActor(228), 1);
    SetActorExtraDataByteField0x27(GetActor(229), 1);
    InitActorCollisionShapeAndLevelExitCallback(50, 3.01f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(51, 3.01f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(52, 3.01f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(88, 3.01f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(130, 2.01f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(131, 2.01f + 0.05f, 5.0f);
    InitLilyPad(GetActor(89), GetActor(95), 25520, 52.0f, 7.0f);
    AttachType8ControllerActor(GetActor(90), 1);
    SetLilyPadTextures(GetActor(89), GetActor(90), 101, 102, 103, 104);
    InitLilyPad(GetActor(95), GetActor(98), 26186, 47.0f, 67.0f);
    AttachType8ControllerActor(GetActor(96), 1);
    SetLilyPadTextures(GetActor(95), GetActor(96), 101, 102, 103, 104);
    InitLilyPad(GetActor(92), GetActor(95), 25853, 52.0f, 7.0f);
    AttachType8ControllerActor(GetActor(93), 1);
    SetLilyPadTextures(GetActor(92), GetActor(93), 101, 102, 103, 104);
    InitLilyPad(GetActor(98), GetActor(89), 26519, 9.0f, 28.0f);
    AttachType8ControllerActor(GetActor(99), 1);
    SetLilyPadTextures(GetActor(98), GetActor(99), 101, 102, 103, 104);
    sub_031A2();
    SpawnGimmickModels();
    InitMysterySpace(106, 413, 1.0f);
    InitMysterySpace(108, 414, 2.0f);
    InitMysterySpace(109, 415, 2.0f);
    InitMysterySpace(110, 416, 2.0f);
    InitMysterySpace(111, 417, 2.0f);
    InitMysterySpace(112, 418, 2.0f);
    InitMysterySpace(113, 419, 2.0f);
    InitMysterySpace(114, 420, 2.0f);
    InitMysterySpace(115, 421, 2.0f);
    InitMysterySpace(116, 422, 2.0f);
    InitMysterySpace(117, 423, 2.0f);
    InitMysterySpace(248, 424, 2.0f);
    InitMysterySpace(250, 425, 2.0f);
    InitMysterySpace(251, 426, 2.0f);
    InitMysterySpace(252, 427, 2.0f);
    InitMysterySpace(253, 428, 2.0f);
    InitMysterySpace(254, 429, 1.0f);
    InitMysterySpace(255, 430, 2.0f);
    InitMysterySpace(256, 431, 2.0f);
    InitMysterySpace(257, 432, 1.0f);
    sub_0073E();
    sub_0167D(GetActor(106));
    sub_0167D(GetActor(108));
    sub_0167D(GetActor(109));
    sub_0167D(GetActor(110));
    sub_0167D(GetActor(111));
    sub_0167D(GetActor(112));
    sub_0167D(GetActor(113));
    sub_0167D(GetActor(114));
    sub_0167D(GetActor(115));
    sub_0167D(GetActor(116));
    sub_0167D(GetActor(117));
    sub_0167D(GetActor(248));
    sub_0167D(GetActor(250));
    sub_0167D(GetActor(251));
    sub_0167D(GetActor(252));
    sub_0167D(GetActor(253));
    sub_0167D(GetActor(254));
    sub_0167D(GetActor(255));
    sub_0167D(GetActor(256));
    sub_0167D(GetActor(257));
    local_4 = TwoLookupsWithOffsetAndResult1(105, 87);
    SpawnMarkerDecalSlot(GetActor(87), 1.5f);
    StoreIndexedRingEntryAndField(local_4, 0, 1.5f, 5);
    StoreIndexedRingEntryAndField(local_4, 1, 1.0f, 5);
    StoreIndexedRingEntryAndField(local_4, 2, 0.5f, 5);
    AppendSecondTimedPoint(local_4, 57.0f, 12.0f, 61.0f, 3.0f);
    AppendSecondTimedPoint(local_4, 34.0f, 14.0f, 73.0f, 3.0f);
    AppendSecondTimedPoint(local_4, 12.0f, 17.0f, 69.0f, 3.0f);
    AppendSecondTimedPoint(local_4, 15.0f, 18.0f, 59.0f, 1.5f);
    AppendSecondTimedPoint(local_4, 22.5f, 19.0f, 55.0f, 1.0f);
    AppendSecondTimedPoint(local_4, 29.5f, 20.0f, 50.5f, 1.0f);
    AppendSecondTimedPoint(local_4, 37.0f, 20.0f, 45.5f, 1.0f);
    AppendSecondTimedPoint(local_4, 41.5f, 20.0f, 40.0f, 1.0f);
    AppendTimedPoint(local_4, 60.75f, 15.2f, 16.25f, 2.0f);
    AppendTimedPoint(local_4, 64.65f, 16.0f, 15.25f, 2.0f);
    AppendTimedPoint(local_4, 65.95f, 15.3f, 10.95f, 2.0f);
    AppendTimedPoint(local_4, 61.95f, 14.4f, 8.95f, 2.0f);
    AppendTimedPoint(local_4, 58.25f, 15.0f, 14.95f, 2.0f);
    local_5 = TwoLookupsWithOffsetAndResult1(118, 119);
    SpawnMarkerDecalSlot(GetActor(119), 1.5f);
    StoreIndexedRingEntryAndField(local_5, 0, 1.5f, 6);
    StoreIndexedRingEntryAndField(local_5, 1, 1.0f, 6);
    StoreIndexedRingEntryAndField(local_5, 2, 0.5f, 6);
    AppendSecondTimedPoint(local_5, 53.0f, 12.0f, 14.0f, 3.2f);
    AppendSecondTimedPoint(local_5, 33.0f, 14.0f, 21.0f, 3.2f);
    AppendSecondTimedPoint(local_5, 8.0f, 16.0f, 34.0f, 2.5f);
    AppendSecondTimedPoint(local_5, 0, 18.0f, 31.0f, 2.5f);
    AppendSecondTimedPoint(local_5, 5.5f, 20.0f, 22.5f, 2.0f);
    AppendSecondTimedPoint(local_5, 22.75f, 20.0f, 35.75f, 2.0f);
    AppendSecondTimedPoint(local_5, 29.5f, 20.0f, 43.5f, 2.0f);
    AppendSecondTimedPoint(local_5, 44.0f, 20.0f, 58.0f, 1.0f);
    AppendSecondTimedPoint(local_5, 56.5f, 20.0f, 71.0f, 1.0f);
    AppendTimedPoint(local_5, 63.0f, 15.2f, 60.5f, 2.0f);
    AppendTimedPoint(local_5, 66.9f, 16.0f, 59.5f, 2.0f);
    AppendTimedPoint(local_5, 68.2f, 15.3f, 55.2f, 2.0f);
    AppendTimedPoint(local_5, 64.2f, 14.4f, 53.2f, 2.0f);
    AppendTimedPoint(local_5, 60.5f, 15.0f, 59.2f, 2.0f);
    InitActorCode1F(GetActor(120), 50);
    InitActorCode1F(GetActor(121), 50);
    InitActorCode1F(GetActor(122), 50);
    InitActorCode1F(GetActor(123), 50);
    InitActorCode1F(GetActor(124), 50);
    InitActorCode1F(GetActor(125), 50);
    InitActorCode1F(GetActor(126), 50);
    InitActorCode1F(GetActor(127), 50);
    InitActorCode1F(GetActor(128), 50);
    InitActorCode1F(GetActor(129), 50);
    InitActorCode1F(GetActor(143), 100);
    InitActorCode1F(GetActor(144), 50);
    InitActorCode1F(GetActor(145), 50);
    InitActorCode1F(GetActor(146), 50);
    InitActorCode1F(GetActor(147), 50);
    InitActorCode1F(GetActor(148), 50);
    InitActorCode1F(GetActor(149), 50);
    InitActorCode1F(GetActor(150), 50);
    InitActorCode1F(GetActor(151), 50);
    InitActorCode1F(GetActor(152), 50);
    InitActorCode1F(GetActor(153), 50);
    InitActorCode1F(GetActor(154), 50);
    InitActorCode1F(GetActor(155), 50);
    InitActorCode1F(GetActor(156), 50);
    InitActorCode1F(GetActor(157), 50);
    InitActorCode1F(GetActor(158), 50);
    InitActorCode1F(GetActor(159), 50);
    InitActorCode1F(GetActor(160), 50);
    InitActorCode1F(GetActor(161), 50);
    InitActorCode1F(GetActor(162), 50);
    InitActorCode1F(GetActor(163), 50);
    InitActorCode1F(GetActor(164), 50);
    InitActorCode1F(GetActor(165), 50);
    InitActorCode1F(GetActor(166), 50);
    InitActorCode1F(GetActor(167), 50);
    InitActorCode1F(GetActor(168), 50);
    InitActorCode1F(GetActor(169), 50);
    InitActorCode1F(GetActor(170), 50);
    InitActorCode1F(GetActor(171), 50);
    InitActorCode1F(GetActor(172), 50);
    InitActorCode1F(GetActor(173), 50);
    InitActorCode1F(GetActor(174), 50);
    InitActorCode1F(GetActor(175), 50);
    InitActorCode1F(GetActor(176), 50);
    InitActorCode1F(GetActor(177), 50);
    InitActorCode1F(GetActor(178), 100);
    InitActorCode1F(GetActor(179), 100);
    InitActorCode1F(GetActor(180), 100);
    InitActorCode1F(GetActor(181), 50);
    InitActorCode1F(GetActor(182), 50);
    InitActorCode1F(GetActor(183), 50);
    InitActorCode1F(GetActor(184), 50);
    InitActorCode1F(GetActor(185), 50);
    InitActorCode1F(GetActor(186), 50);
    InitActorCode1F(GetActor(188), 50);
    InitActorCode1F(GetActor(189), 50);
    InitActorCode1F(GetActor(190), 50);
    InitActorCode1F(GetActor(191), 50);
    InitActorCode1F(GetActor(194), 50);
    InitActorCode1F(GetActor(195), 50);
    InitActorCode1F(GetActor(196), 50);
    InitActorCode1F(GetActor(197), 50);
    InitActorCode1F(GetActor(198), 50);
    InitActorCode1F(GetActor(199), 50);
    InitActorCode1F(GetActor(200), 50);
    InitActorCode1F(GetActor(201), 50);
    InitActorCode1F(GetActor(202), 50);
    InitActorCode1F(GetActor(203), 50);
    InitActorCode1F(GetActor(204), 50);
    InitActorCode1F(GetActor(205), 50);
    InitActorCode1F(GetActor(210), 50);
    InitActorCode1F(GetActor(211), 50);
    InitActorCode1F(GetActor(212), 50);
    InitActorCode1F(GetActor(213), 50);
    InitActorCode1F(GetActor(214), 50);
    InitActorCode1F(GetActor(215), 50);
    InitActorCode1F(GetActor(216), 50);
    InitActorCode1F(GetActor(217), 50);
    InitActorCode1F(GetActor(218), 50);
    InitActorCode1F(GetActor(219), 50);
    InitActorCode1F(GetActor(220), 50);
    InitActorCode1F(GetActor(221), 50);
    InitActorCode1F(GetActor(222), 50);
    InitActorCode1F(GetActor(223), 50);
    InitActorCode1F(GetActor(247), 100);
    InitActorCode1F(GetActor(396), 50);
    InitActorCode1F(GetActor(397), 50);
    InitActorCode1F(GetActor(398), 50);
    InitActorCode1F(GetActor(399), 50);
    InitActorCode1F(GetActor(400), 10);
    InitActorCode1F(GetActor(401), 10);
    InitActorCode1F(GetActor(402), 50);
    InitActorCode1F(GetActor(403), 50);
    InitActorCode1F(GetActor(404), 10);
    InitActorCode1F(GetActor(405), 10);
    InitActorCode1F(GetActor(406), 10);
    InitActorCode1F(GetActor(407), 10);
    InitActorCode1F(GetActor(408), 10);
    InitActorCode1F(GetActor(409), 10);
    InitActorCode1F(GetActor(410), 50);
    InitActorCode1F(GetActor(411), 50);
    InitActorCode1F(GetActor(412), 10);
    InitActorCode1F(GetActor(263), 50);
    InitActorCode1F(GetActor(264), 10);
    InitActorCode1F(GetActor(265), 10);
    InitActorCode1F(GetActor(266), 10);
    InitActorCode1F(GetActor(440), 10);
    InitActorCode1F(GetActor(441), 10);
    InitActorCode1F(GetActor(442), 10);
    InitActorCode1F(GetActor(443), 10);
    InitActorCode1F(GetActor(444), 10);
    InitActorCode1F(GetActor(445), 10);
    InitActorCode1F(GetActor(446), 10);
    InitActorCode1F(GetActor(447), 10);
    InitActorCode1F(GetActor(448), 10);
    InitActorCode1F(GetActor(449), 10);
    InitActorCode1F(GetActor(450), 100);
    InitActorCode1F(GetActor(207), 100);
    InitActorCode1F(GetActor(208), 100);
    InitActorCode1F(GetActor(209), 100);
    SetActorFlags(GetActor(207), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(208), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(209), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    local_6 = AimZone();
    local_7 = StartZone();
    if (local_6 == 1 && local_7 == 2 || local_6 == 2 && local_7 == 1) {
        ClearActorFlags(GetActor(209), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    } else if (local_6 == 1 && local_7 == 3 || local_6 == 3 && local_7 == 1) {
        ClearActorFlags(GetActor(208), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    } else if (local_6 == 2 && local_7 == 3 || local_6 == 3 && local_7 == 2) {
        ClearActorFlags(GetActor(207), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    }
    sub_011D4(132);
    sub_011D4(133);
    sub_011D4(134);
    sub_011D4(135);
    sub_011D4(136);
    sub_011D4(230);
    sub_011D4(231);
    sub_011D4(232);
    sub_011D4(233);
    sub_011D4(234);
    sub_011D4(235);
    sub_011D4(236);
    sub_011D4(237);
    sub_011D4(238);
    sub_011D4(239);
    sub_011D4(240);
    sub_011D4(241);
    sub_011D4(242);
    sub_011D4(243);
    sub_011D4(244);
    sub_011D4(245);
    sub_011D4(246);
    InitFly(258, 0, 0);
    sub_011D4(258);
    sub_011D4(259);
    sub_011D4(433);
    sub_011D4(434);
    sub_011D4(435);
    sub_011D4(439);
    sub_011D4(451);
    sub_011D4(452);
    SetActorFlags(GetActor(385), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(386), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(387), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(388), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(389), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(390), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(391), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(392), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(393), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(394), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(395), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(260), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(436), ACTOR_FLAG_TRIGGER_STANDING);
    InitSnake(GetActor(363), GetActor(374), 28122, 28.0f, 7.0f);
    InitSnake(GetActor(364), GetActor(375), 28122, 20.0f, 19.0f);
    InitSnake(GetActor(365), GetActor(376), 28122, 11.0f, 42.5f);
    InitSnake(GetActor(366), GetActor(377), 28122, 47.5f, 70.0f);
    InitSnake(GetActor(367), GetActor(378), 28122, 11.0f, 42.5f);
    InitSnake(GetActor(368), GetActor(379), 28122, 75.0f, 52.0f);
    InitSnake(GetActor(369), GetActor(380), 28122, 8.0f, 62.0f);
    InitSnake(GetActor(370), GetActor(381), 28122, 16.5f, 65.0f);
    InitSnake(GetActor(371), GetActor(382), 28122, 72.0f, 37.0f);
    InitSnake(GetActor(372), GetActor(383), 28122, 71.0f, 49.5f);
    InitSnake(GetActor(373), GetActor(384), 28122, 72.0f, 41.0f);
    InitSnake(GetActor(262), GetActor(261), 28122, 49.0f, 63.0f);
    InitSnake(GetActor(438), GetActor(437), 28122, 21.0f, 19.0f);
    SpawnMarkerDecalSlot(GetActor(453), 1.0f);
    SetActorFlags(GetActor(454), ACTOR_FLAG_TRIGGER_STANDING);
    end;
}

sub_08620() {
    var local_3, local_4;
    local_3 = GetActor(53);
    if (local_3) {
        local_4 = AllocRenderSlotEntry(0, 23, -1);
        if (local_4) {
            SetActorSubStateWord0x0(local_4, local_3);
            SetActorSubStateVec2AndClearFlags(local_4, 0, 1.0f);
        }
    }
    local_4 = AllocRenderSlotEntry(0, 24, -1);
    if (local_4) {
        SetActorExtraDataNegatedXYAndWord0x10(local_4, 0, 1.0f, 2);
        ActorExtraDataPtrEvent(local_4, GetActor(54));
        ActorExtraDataPtrEvent(local_4, GetActor(55));
    }
    return;
}

sub_086A1() {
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

sub_08707(arg0) {
    var local_2, local_3, local_4;
    if (arg0 >= 0) {
        SetCpuAimPoint(arg0);
        local_2 = ReadSearchTableWord(arg0, 0);
        local_3 = ReadSearchTableWord(arg0, 1);
        local_4 = ReadSearchTableWord(arg0, 2);
        AimAt(local_2, local_3, local_4);
        sub_08D72();
    } else {
        AimAtAimTarget();
        SetCpuAimPoint(-1);
        sub_092AA();
    }
    EndCpuAim();
    return;
}

sub_08772(arg0) {
    var local_2, local_3;
    if (arg0 > 0 && arg0 < 1000) {
        local_3 = GetActor(arg0);
        if (CopyIndirectFieldOrZero1(local_3) & (0x20000000 | 64)) {
            return 0;
        }
        if (ActorField0x16(local_3) != 12) {
            local_2 = 0;
        }
    } else {
        local_2 = 1;
    }
    return local_2;
}

sub_087C5(arg0) {
    var local_2, local_3;
    if (arg0 == 0) {
        g_targetKind = 0;
        local_2 = 0;
    } else {
        if (arg0 < 1000) {
            local_3 = GetActor(arg0);
            if (CopyIndirectFieldOrZero1(local_3) & (0x20000000 | 64)) {
                return 0;
            }
            if (ActorField0x16(local_3) != 12) {
                return 0;
            }
            arg0 = ActorField0x17(local_3);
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

sub_0888F(arg0) {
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

sub_088D9(arg0) {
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
                if (!(!sub_08772(local_7))) {
                    local_6 = AimDistanceXZ();
                    if (local_5 >= local_6 && sub_08CA2()) {
                        local_7 = sub_0888F(local_6) + sub_087C5(local_7);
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

sub_089D1(arg0) {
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
                    if (sub_08CA2()) {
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

sub_08B50(arg0) {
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

sub_08C1C() {
    var local_2, local_3, local_4;
    local_3 = ShotRange();
    local_4 = TargetDistanceXZ();
    if (local_3 > local_4) {
        if (local_4 * 0.5f > LandingDistanceXZ()) {
            sub_092AA();
            g_landingDistance = LandingDistanceXZ();
            if (local_4 * 0.5f < g_landingDistance) {
                if (sub_08D72()) {
                    return 1;
                }
            }
        } else {
            local_2 = sub_08D72();
        }
    } else {
        local_2 = 0;
    }
    return local_2;
}

sub_08CA2() {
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
        sub_090E3();
        local_3 = sub_08F8E();
    }
    SetShotAngle(local_5);
    SetShotSpeed(local_6);
    local_2 = local_3;
    return local_2;
}

sub_08D72() {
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
        sub_090E3();
        sub_08E09();
        sub_091A4();
        CloseEventMessageWidget();
    }
    CloseEventMessageWidget();
    return;
}

sub_08E09() {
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
        sub_090BB(g_landingDistance);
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
            sub_09234();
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

sub_090BB(arg0) {
    var local_2;
    local_2 = LandingToAimAngle();
    if (fabsf(local_2) >= 0.5f) {
        TurnAim(local_2);
    }
    return;
}

sub_090E3() {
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

sub_091A4() {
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

sub_09234() {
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

sub_092AA() {
    var local_2, local_3, local_4, local_5;
    g_aimDistance = AimDistanceXZ();
    g_landingDistance = LandingDistanceXZ();
    local_2 = g_landingDistance;
    local_4 = ShotAngle();
    do {
        local_3 = local_2;
        local_5 = local_4;
        local_4 = AddShotAngle(-1.0f);
        sub_090BB(local_2);
        SimulateShot();
        local_2 = LandingDistanceXZ();
    } while (local_2 > local_3 && local_2 < g_aimDistance);
    SetShotAngle(local_5);
    return;
}

event_29(arg0, arg1) {
    var local_2, local_3;
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 0;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1005;
    g_dislikedKind2 = 1020;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 1:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 2:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 3:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 4:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 5:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 6:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(10.0f);
        }
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(10.0f);
        }
        break;
    }
    sub_08707(1 | HI);
    end;
}

event_30(arg0, arg1) {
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
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 1:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 2:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 3:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 4:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 5:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 6:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(10.0f);
        }
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(10.0f);
        }
        break;
    }
    sub_08707(1 | HI);
    end;
}

event_31(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    local_3 = ActivePlayerField00();
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 1029;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1016;
    g_preferredDistance = 0;
    sub_086A1();
    g_targetKind = 0;
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_088D9(60.0f);
        SetCpuPowerTarget(0.98f);
        break;
    case 1:
        g_preferredDistance = 4.0f;
        local_2 = sub_088D9(90.0f);
        SetCpuPowerTarget(0.92f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_088D9(60.0f);
        break;
    case 3:
        g_preferredDistance = 0;
        local_2 = sub_088D9(60.0f);
        break;
    case 4:
        local_2 = sub_088D9(30.0f);
        break;
    case 5:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(30.0f);
        }
        break;
    case 6:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(45.0f);
        }
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_08707(local_2);
    end;
}

event_32(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.96f + RandomFloat() * 0.03f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 1016;
    g_likedKind3 = 1030;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_088D9(45.0f);
        break;
    case 1:
        local_2 = sub_088D9(45.0f);
        break;
    case 2:
        local_2 = sub_088D9(45.0f);
        break;
    case 3:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(30.0f);
        }
        break;
    case 4:
        local_2 = sub_088D9(30.0f);
        break;
    case 5:
        local_2 = sub_088D9(30.0f);
        break;
    case 6:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(20.0f);
        }
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(20.0f);
        }
        break;
    }
    sub_08707(local_2);
    end;
}

event_33(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1020;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 1029;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_088D9(90.0f);
        break;
    case 1:
        local_2 = sub_088D9(30.0f);
        break;
    case 2:
        SetCpuPowerTarget(0.9f + RandomFloat() * 0.05f);
        local_2 = sub_088D9(20.0f);
        break;
    case 3:
        local_2 = sub_088D9(20.0f);
        break;
    case 4:
        local_2 = sub_088D9(20.0f);
        break;
    case 5:
        local_2 = sub_088D9(20.0f);
        break;
    case 6:
        local_2 = sub_088D9(20.0f);
        break;
    case 7:
        local_2 = sub_088D9(20.0f);
        break;
    }
    sub_08707(local_2);
    end;
}

event_34(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    local_3 = ActivePlayerField00();
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1016;
    g_likedKind2 = 1029;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 0;
    sub_086A1();
    g_targetKind = 0;
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_088D9(60.0f);
        break;
    case 1:
        g_preferredDistance = 20.0f;
        local_2 = sub_088D9(45.0f);
        break;
    case 2:
        g_preferredDistance = 20.0f;
        local_2 = sub_088D9(45.0f);
        break;
    case 3:
        g_preferredDistance = 20.0f;
        local_2 = sub_088D9(45.0f);
        break;
    case 4:
        SetCpuPowerTarget(0.99f);
        local_2 = sub_088D9(60.0f);
        break;
    case 5:
        local_2 = sub_088D9(1.0f);
        break;
    case 6:
        local_2 = sub_088D9(45.0f);
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_08707(local_2);
    end;
}

event_35(arg0, arg1) {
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
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 10 + 11);
        local_2 = sub_088D9(90.0f);
        break;
    case 1:
        local_2 = sub_089D1(30.0f);
        break;
    case 2:
        local_2 = sub_088D9(30.0f);
        break;
    case 3:
        local_2 = sub_088D9(30.0f);
        break;
    case 4:
        local_2 = sub_088D9(30.0f);
        break;
    case 5:
        local_2 = sub_088D9(30.0f);
        break;
    case 6:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(30.0f);
        }
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(30.0f);
        }
        break;
    }
    sub_08707(local_2);
    end;
}

event_36(arg0, arg1) {
    var local_2, local_3;
    SetCpuPowerTarget(0.99f + RandomFloat() * 0);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1031;
    g_likedKind2 = 1016;
    g_likedKind3 = 1029;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1005;
    g_dislikedKind2 = 1020;
    g_preferredDistance = 0;
    sub_086A1();
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 10 + 4);
        local_2 = sub_088D9(90.0f);
        break;
    case 1:
        g_preferredDistance = 18.0f;
        local_2 = sub_088D9(45.0f);
        break;
    case 2:
        g_preferredDistance = 18.0f;
        local_2 = sub_088D9(60.0f);
        break;
    case 3:
        local_2 = sub_088D9(45.0f);
        break;
    case 4:
        local_2 = sub_088D9(45.0f);
        break;
    case 5:
        local_2 = sub_088D9(90.0f);
        break;
    case 6:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(90.0f);
        }
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(45.0f);
        }
        break;
    }
    sub_08707(local_2);
    end;
}

event_37(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.97f + RandomFloat() * 0.02f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    sub_086A1();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_088D9(20.0f);
        break;
    case 1:
        g_preferredDistance = 2.0f;
        local_2 = sub_088D9(10.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_088D9(20.0f);
        break;
    case 3:
        g_preferredDistance = 0;
        local_2 = sub_088D9(10.0f);
        break;
    case 4:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 5:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 6:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(10.0f);
        }
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_08707(local_2);
    end;
}

event_38(arg0, arg1) {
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
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_088D9(45.0f);
        break;
    case 1:
        local_2 = sub_088D9(45.0f);
        break;
    case 2:
        local_2 = sub_088D9(45.0f);
        break;
    case 3:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(20.0f);
        }
        break;
    case 4:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(10.0f);
        }
        break;
    case 5:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(10.0f);
        }
        break;
    case 6:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(10.0f);
        }
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(180.0f);
        }
        break;
    }
    sub_08707(local_2);
    end;
}

event_39(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.8f + RandomFloat() * 0.17f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 1016;
    g_likedKind3 = 1029;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1027;
    g_preferredDistance = 0;
    sub_086A1();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_088D9(90.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_088D9(180.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_088D9(30.0f);
        break;
    case 3:
        g_preferredDistance = 0;
        local_2 = sub_088D9(20.0f);
        break;
    case 4:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(15.0f);
        }
        break;
    case 5:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(15.0f);
        }
        break;
    case 6:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(15.0f);
        }
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(15.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_08707(local_2);
    end;
}

event_40(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.93f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1007;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1005;
    g_dislikedKind2 = 1020;
    g_preferredDistance = 0;
    sub_086A1();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_088D9(90.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_088D9(180.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_088D9(45.0f);
        break;
    case 3:
        g_preferredDistance = 0;
        local_2 = sub_088D9(45.0f);
        break;
    case 4:
        local_2 = sub_088D9(45.0f);
        break;
    case 5:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(15.0f);
        }
        break;
    case 6:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(15.0f);
        }
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(15.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_08707(local_2);
    end;
}

event_41(arg0, arg1) {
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
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 20.0f;
        local_2 = sub_088D9(90.0f);
        break;
    case 1:
        if (!sub_08C1C()) {
            local_2 = sub_089D1(30.0f);
        }
        break;
    case 2:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(30.0f);
        }
        break;
    case 3:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(30.0f);
        }
        break;
    case 4:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(30.0f);
        }
        break;
    case 5:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(30.0f);
        }
        break;
    case 6:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(30.0f);
        }
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(30.0f);
        }
        break;
    }
    sub_08707(local_2);
    end;
}

event_42(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.95f + RandomFloat() * 0.04f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 1016;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 1027;
    g_preferredDistance = 0;
    sub_086A1();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    if (local_3 >= 2) {
        if (PlayerScore(arg0) + 700 < g_bestHumanScore) {
            SetPlayerField88(arg0, 37676);
            sub_0932C(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_088D9(40.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_088D9(45.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_088D9(45.0f);
        break;
    case 3:
        g_preferredDistance = 14.0f;
        local_2 = sub_088D9(30.0f);
        break;
    case 4:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 5:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 6:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(10.0f);
        }
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_08707(local_2);
    end;
}

event_43(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 1020;
    g_likedKind3 = 1029;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1006;
    g_dislikedKind2 = 1007;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 20.0f;
        local_2 = sub_088D9(180.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_088D9(180.0f);
        break;
    case 2:
        local_2 = sub_088D9(60.0f);
        break;
    case 3:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(45.0f);
        }
        break;
    case 4:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(45.0f);
        }
        break;
    case 5:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(45.0f);
        }
        break;
    case 6:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(45.0f);
        }
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(45.0f);
        }
        break;
    }
    sub_08707(local_2);
    end;
}

event_44(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 1029;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 1016;
    g_preferredDistance = 0;
    sub_086A1();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_088D9(90.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_088D9(45.0f);
        break;
    case 2:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(30.0f);
        }
        break;
    case 3:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(15.0f);
        }
        break;
    case 4:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 5:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 6:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_08707(local_2);
    end;
}

event_45(arg0, arg1) {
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
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_088D9(180.0f);
        break;
    case 1:
        local_2 = sub_088D9(180.0f);
        break;
    case 2:
        local_2 = sub_088D9(180.0f);
        break;
    case 3:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(20.0f);
        }
        break;
    case 4:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(10.0f);
        }
        break;
    case 5:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(10.0f);
        }
        break;
    case 6:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(10.0f);
        }
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(180.0f);
        }
        break;
    }
    sub_08707(local_2);
    end;
}

event_46(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 1016;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 1020;
    g_preferredDistance = 0;
    sub_086A1();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_088D9(90.0f);
        break;
    case 1:
        g_preferredDistance = 20.0f;
        local_2 = sub_088D9(180.0f);
        break;
    case 2:
        g_preferredDistance = 20.0f;
        local_2 = sub_088D9(45.0f);
        break;
    case 3:
        g_preferredDistance = 0;
        local_2 = sub_088D9(30.0f);
        break;
    case 4:
        local_2 = sub_088D9(20.0f);
        break;
    case 5:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 6:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(10.0f);
        }
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_08707(local_2);
    end;
}

event_47(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1011;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1005;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_088D9(90.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_088D9(90.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_088D9(45.0f);
        break;
    case 3:
        g_preferredDistance = 2.0f;
        local_2 = sub_088D9(45.0f);
        break;
    case 4:
        g_preferredDistance = 2.0f;
        local_2 = sub_088D9(45.0f);
        break;
    case 5:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(15.0f);
        }
        break;
    case 6:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(15.0f);
        }
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(15.0f);
        }
        break;
    }
    sub_08707(local_2);
    end;
}

event_48(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.96f + RandomFloat() * 0.03f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 1016;
    g_likedKind3 = 1030;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 10.0f;
        local_2 = sub_088D9(45.0f);
        break;
    case 1:
        local_2 = sub_088D9(45.0f);
        break;
    case 2:
        local_2 = sub_088D9(45.0f);
        break;
    case 3:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(30.0f);
        }
        break;
    case 4:
        local_2 = sub_088D9(30.0f);
        break;
    case 5:
        local_2 = sub_088D9(30.0f);
        break;
    case 6:
        local_2 = sub_088D9(20.0f);
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(20.0f);
        }
        break;
    }
    sub_08707(local_2);
    end;
}

event_49(arg0, arg1) {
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
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 10.0f;
        local_2 = sub_088D9(90.0f);
        break;
    case 1:
        local_2 = sub_089D1(60.0f);
        break;
    case 2:
        g_preferredDistance = 10.0f;
        local_2 = sub_088D9(15.0f);
        break;
    case 3:
        local_2 = sub_088D9(1.0f);
        break;
    case 4:
        local_2 = sub_088D9(1.0f);
        break;
    case 5:
        local_2 = sub_088D9(30.0f);
        break;
    case 6:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(30.0f);
        }
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(30.0f);
        }
        break;
    }
    sub_08707(local_2);
    end;
}

sub_0B00E() {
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
                    local_5 = 38365;
                    break;
                case 1:
                    local_5 = 39090;
                    break;
                case 2:
                    local_5 = 39426;
                    break;
                case 3:
                    local_5 = 38365;
                    break;
                case 4:
                    local_5 = 39090;
                    break;
                case 5:
                    local_5 = 39090;
                    break;
                case 6:
                    local_5 = 38365;
                    break;
                case 7:
                    local_5 = 39426;
                    break;
                case 8:
                    local_5 = 39090;
                    break;
                case 9:
                    local_5 = 39090;
                    break;
                case 10:
                    local_5 = 38365;
                    break;
                case 11:
                    local_5 = 38365;
                    break;
                case 12:
                    local_5 = 39090;
                    break;
                case 13:
                    local_5 = 39090;
                    break;
                case 14:
                    local_5 = 39426;
                    break;
                case 15:
                    local_5 = 38365;
                    break;
                case 16:
                    local_5 = 39090;
                    break;
                case 17:
                    local_5 = 39426;
                    break;
                case 18:
                    local_5 = 38365;
                    break;
                case 19:
                    local_5 = 39090;
                    break;
                }
                SetPlayerField88(local_2, local_5);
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
                    local_5 = 38752;
                    break;
                case 1:
                    local_5 = 38752;
                    break;
                case 2:
                    local_5 = 39790;
                    break;
                case 3:
                    local_5 = 39790;
                    break;
                case 4:
                    local_5 = 38752;
                    break;
                case 5:
                    local_5 = 38752;
                    break;
                case 6:
                    local_5 = 40457;
                    break;
                case 7:
                    local_5 = 39790;
                    break;
                case 8:
                    local_5 = 39790;
                    break;
                case 9:
                    local_5 = 40457;
                    break;
                case 10:
                    local_5 = 38752;
                    break;
                case 11:
                    local_5 = 38752;
                    break;
                case 12:
                    local_5 = 40457;
                    break;
                case 13:
                    local_5 = 40457;
                    break;
                case 14:
                    local_5 = 40457;
                    break;
                case 15:
                    local_5 = 39790;
                    break;
                case 16:
                    local_5 = 38752;
                    break;
                case 17:
                    local_5 = 40457;
                    break;
                case 18:
                    local_5 = 38752;
                    break;
                case 19:
                    local_5 = 40457;
                    break;
                }
                SetPlayerField88(local_2, local_5);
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
                    local_5 = 38752;
                    break;
                case 1:
                    local_5 = 38752;
                    break;
                case 2:
                    local_5 = 41896;
                    break;
                case 3:
                    local_5 = 41161;
                    break;
                case 4:
                    local_5 = 41896;
                    break;
                case 5:
                    local_5 = 41532;
                    break;
                case 6:
                    local_5 = 41161;
                    break;
                case 7:
                    local_5 = 38752;
                    break;
                case 8:
                    local_5 = 41896;
                    break;
                case 9:
                    local_5 = 38752;
                    break;
                case 10:
                    local_5 = 41161;
                    break;
                case 11:
                    local_5 = 41896;
                    break;
                case 12:
                    local_5 = 38752;
                    break;
                case 13:
                    local_5 = 41896;
                    break;
                case 14:
                    local_5 = 38752;
                    break;
                case 15:
                    local_5 = 41161;
                    break;
                case 16:
                    local_5 = 41896;
                    break;
                case 17:
                    local_5 = 41896;
                    break;
                case 18:
                    local_5 = 41161;
                    break;
                case 19:
                    local_5 = 41896;
                    break;
                }
                SetPlayerField88(local_2, local_5);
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
                    local_5 = 38752;
                    break;
                case 1:
                    local_5 = 42668;
                    break;
                case 2:
                    local_5 = 39790;
                    break;
                case 3:
                    local_5 = 38752;
                    break;
                case 4:
                    local_5 = 42668;
                    break;
                case 5:
                    local_5 = 38752;
                    break;
                case 6:
                    local_5 = 42668;
                    break;
                case 7:
                    local_5 = 39790;
                    break;
                case 8:
                    local_5 = 38752;
                    break;
                case 9:
                    local_5 = 38752;
                    break;
                case 10:
                    local_5 = 39790;
                    break;
                case 11:
                    local_5 = 39790;
                    break;
                case 12:
                    local_5 = 38752;
                    break;
                case 13:
                    local_5 = 38752;
                    break;
                case 14:
                    local_5 = 42668;
                    break;
                case 15:
                    local_5 = 39790;
                    break;
                case 16:
                    local_5 = 38752;
                    break;
                case 17:
                    local_5 = 39790;
                    break;
                case 18:
                    local_5 = 38752;
                    break;
                case 19:
                    local_5 = 39790;
                    break;
                }
                SetPlayerField88(local_2, local_5);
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
                    local_5 = 38752;
                    break;
                case 1:
                    local_5 = 38752;
                    break;
                case 2:
                    local_5 = 39790;
                    break;
                case 3:
                    local_5 = 39790;
                    break;
                case 4:
                    local_5 = 43011;
                    break;
                case 5:
                    local_5 = 38752;
                    break;
                case 6:
                    local_5 = 43011;
                    break;
                case 7:
                    local_5 = 39790;
                    break;
                case 8:
                    local_5 = 43011;
                    break;
                case 9:
                    local_5 = 38752;
                    break;
                case 10:
                    local_5 = 39790;
                    break;
                case 11:
                    local_5 = 43011;
                    break;
                case 12:
                    local_5 = 38752;
                    break;
                case 13:
                    local_5 = 43011;
                    break;
                case 14:
                    local_5 = 39790;
                    break;
                case 15:
                    local_5 = 38752;
                    break;
                case 16:
                    local_5 = 43011;
                    break;
                case 17:
                    local_5 = 39790;
                    break;
                case 18:
                    local_5 = 38752;
                    break;
                case 19:
                    local_5 = 43011;
                    break;
                }
                SetPlayerField88(local_2, local_5);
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
                    local_5 = 44429;
                    break;
                case 1:
                    local_5 = 44429;
                    break;
                case 2:
                    local_5 = 44746;
                    break;
                case 3:
                    local_5 = 44084;
                    break;
                case 4:
                    local_5 = 44746;
                    break;
                case 5:
                    local_5 = 44429;
                    break;
                case 6:
                    local_5 = 44746;
                    break;
                case 7:
                    local_5 = 44084;
                    break;
                case 8:
                    local_5 = 44429;
                    break;
                case 9:
                    local_5 = 44746;
                    break;
                case 10:
                    local_5 = 44429;
                    break;
                case 11:
                    local_5 = 44084;
                    break;
                case 12:
                    local_5 = 44084;
                    break;
                case 13:
                    local_5 = 44746;
                    break;
                case 14:
                    local_5 = 44429;
                    break;
                case 15:
                    local_5 = 44084;
                    break;
                case 16:
                    local_5 = 44429;
                    break;
                case 17:
                    local_5 = 44746;
                    break;
                case 18:
                    local_5 = 44429;
                    break;
                case 19:
                    local_5 = 44084;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    }
    return;
}
