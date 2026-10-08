// space2.db: 60 events, 42 subroutines (tools/kerovm_decompile.py)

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
        local_4 = AllocRenderSlotEntry(arg0, 9, 0);
        if (!local_4) {
            ReleaseActor(local_3);
            local_3 = 0;
        } else {
            SetActorFlags(local_3, ACTOR_FLAG_DYNAMIC);
            ClearActorFlags(local_3, ACTOR_FLAG_HIDDEN);
            SetActorSubStateWord0x0(local_4, local_3);
            SetActorExtraDataVec3Field0x18(local_4, 0, 0, 0);
            AllocTaskAndApplyExtendedSpawnFields2(local_3, 0, 3, 26, GetActor(24));
            SetChannelBitField0x102(local_3, 0, 2);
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
        local_4 = AllocRenderSlotEntry(arg0, 9, 0);
        if (!local_4) {
            ReleaseActor(local_3);
            local_3 = 0;
        } else {
            SetActorFlags(local_3, ACTOR_FLAG_DYNAMIC);
            ClearActorFlags(local_3, ACTOR_FLAG_HIDDEN);
            SetActorSubStateWord0x0(local_4, local_3);
            SetActorExtraDataVec3Field0x18(local_4, 0, 0, 0);
            AllocTaskAndApplySpawnTemplateInline1(local_3, 0, 4, 29);
            AllocTaskAndApplyExtendedSpawnFields2(local_3, 1, 4, 30, GetActor(639));
            SetChannelBitField0x102(local_3, 1, 2);
        }
    }
    local_2 = local_3;
    return local_2;
}

sub_00E48(arg0, arg1, arg2) {
    var local_2, local_3, local_4;
    local_4 = InitActorCode33(GetActorExtraDataIntField0x28(arg0), arg1, 40, 0, 0.5f, 0);
    LinkAlphaFollower(local_4, arg2);
    local_2 = AllocActor(5, GetActorExtraDataIntField0x28(arg0), 1 | HI);
    if (local_2) {
        local_3 = AllocRenderSlotEntry(GetActorExtraDataIntField0x28(arg0), 9, 0);
        if (!local_3) {
            ReleaseActor(local_2);
            local_2 = 0;
        } else {
            SetActorSubStateWord0x0(local_3, local_2);
            SetActorExtraDataVec3Field0x18(local_3, 0, 0, 0);
            SetActorFlags(local_2, ACTOR_FLAG_DYNAMIC);
            ClearActorFlags(local_2, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
            StepTrailPool(local_2, 2, 3, 41);
            AllocTaskAndApplyExtendedSpawnFields2(local_2, 1, 30, 42, GetActor(638));
            SetTaskCone(0, local_2, 1, 1.0f);
            SetTaskAngleField0x78AndCallbackField0x14(local_2, 1, 60.0f);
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

sub_00F79(arg0, arg1) {
    var local_2, local_3, local_4;
    if (arg0) {
        local_2 = AllocActor(5, arg0, -1);
        if (local_2) {
            ClearActorFlags(local_2, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
            local_3 = GetActorExtraDataIntField0x28(arg0);
            AccumulateVec3Field0x38(local_2, local_3, 0, 0.3f, 0);
            local_4 = ClassifySlotHeight(arg0);
            if (local_4 == 1) {
                StepTrailPool(local_2, 0, 4, 43);
            } else {
                StepTrailPool(local_2, 0, 4, 44);
            }
            Wait(150);
            ReleaseActor(local_2);
        } else {
            Wait(60);
        }
    }
    return;
}

sub_01108(arg0, arg1) {
    var local_2, local_3, local_4;
    local_3 = AllocActor(5, arg0, -1);
    if (local_3) {
        local_4 = AllocRenderSlotEntry(arg0, 9, 0);
        if (!local_4) {
            ReleaseActor(local_3);
            local_3 = 0;
        } else {
            SetActorSubStateWord0x0(local_4, local_3);
            SetActorExtraDataVec3Field0x18(local_4, 0, 0, 0);
            SetActorFlags(local_3, ACTOR_FLAG_DYNAMIC);
            ClearActorFlags(local_3, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
            AllocTaskAndApplyExtendedSpawnFields2(local_3, 0, 8, 48, GetActor(638));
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

sub_011D4(arg0) {
    var local_2, local_3;
    local_2 = GetActor(arg0);
    InitFly(arg0, 3, Random() % 1);
    local_3 = GetFlyKind(local_2);
    if (local_3 == 1) {
        sub_009BD(local_2);
    } else if (local_3 == 2) {
        sub_00A85(local_2);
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

sub_0163F(arg0, arg1) {
    ForwardVoidCallToResetTimedEventLog();
    AppendPairedTimedEvent0(arg0 + 0, arg1 + 0, 15);
    AppendPairedTimedEvent0(arg0 + 1, arg1 + 1, 15);
    AppendPairedTimedEvent0(arg0 + 2, arg1 + 2, 15);
    return;
}

sub_016E0(arg0, arg1, arg2, arg3, arg4, arg5) {
    StartSceneViewDuel(arg0, arg1, arg2, arg3, arg4, 0, arg5, 1);
    return;
}

sub_01915(arg0) {
    var local_2;
    local_2 = PlayMode();
    if (local_2 == 0 || local_2 == 1) {
        SetGimmickSeenBits(3, 1 << arg0);
        if (GetGimmickSeenBits(3) == 15) {
            UnlockBottleCap(27);
        }
    }
    return;
}

sub_01DCE(arg0) {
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
            sub_05452();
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

sub_022E1(arg0, arg1) {
    var local_2, local_3;
    local_2 = UpdateLevelTallySoundAndCounter(1, arg1);
    local_3 = SpawnNumberPopup(0, 2, 0, local_2, arg0);
    SetNumberPopupMode(local_3, 1, 3.0f, 0);
    AddToLevelTally(local_2);
    return;
}

sub_0231D(arg0, arg1) {
    var local_2, local_3, local_4;
    local_4 = ActiveFrog();
    local_2 = UpdateLevelTallySoundAndCounter(3, arg1);
    local_3 = SpawnNumberPopup(0, 2, 0, local_2, local_4);
    SetNumberPopupMode(local_3, 1, 3.0f, 0);
    SetActorPos(local_3, 0, 0.5f, 0);
    AddToLevelTally(local_2);
    return;
}

sub_0282A(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = UpdateLevelTallySoundAndCounter(43, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 3.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_02883(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = UpdateLevelTallySoundAndCounter(44, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 3.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_028DC(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = UpdateLevelTallySoundAndCounter(41, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 2.0f, 0);
    SetActorPos(local_4, 0, 0.5f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_02D08(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = UpdateLevelTallySoundAndCounter(14, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 2.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_02ECB(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = UpdateLevelTallySoundAndCounter(46, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, arg0);
    SetNumberPopupMode(local_4, 1, 3.0f, 0);
    SetActorPos(local_4, 0, 0.8f, -0.5f);
    AddToLevelTally(local_3);
    return;
}

sub_02F26(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = UpdateLevelTallySoundAndCounter(47, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 1.0f, 0);
    SetActorPos(local_4, 0, 0.5f, 0);
    AddToLevelTally(local_3);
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
        SetActorPos(local_3, 42.75f, 2.0f, 15.25f);
        if (local_4) {
            SetActorPos(local_4, 42.75f, 2.0f, 15.25f);
        }
        if (local_5) {
            SetActorPos(local_5, 42.75f, 2.0f, 15.25f);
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
        SetActorPos(local_3, 89.31f, 0, 60.47f);
        if (local_4) {
            SetActorPos(local_4, 89.31f, 0, 60.47f);
        }
        if (local_5) {
            SetActorPos(local_5, 89.31f, 0, 60.47f);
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
        SetActorPos(local_3, 16.65f, 0, 55.36f);
        if (local_4) {
            SetActorPos(local_4, 16.65f, 0, 55.36f);
        }
        if (local_5) {
            SetActorPos(local_5, 16.65f, 0, 55.36f);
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

sub_05452() {
    var local_2, local_3, local_4, local_5, local_6, local_7, local_8, local_9, local_10, local_11, local_12, local_13, local_14, local_15, local_16, local_17;
    sub_052F2();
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
        AxisAngleToSceneRotation(-0.57f, 0.803f, -0.17f, 0.483f);
        SetVecXYZ(43.67f, 1.89f, 12.88f);
        FaceToward(local_7, 43.67f, 1.89f, 12.88f);
        if (local_11) {
            FaceToward(local_11, 43.67f, 1.89f, 12.88f);
        }
        if (local_12) {
            FaceToward(local_12, 43.67f, 1.89f, 12.88f);
        }
        break;
    case 2:
        AxisAngleToSceneRotation(-0.078f, 0.984f, -0.156f, 1.968f);
        SetVecXYZ(92.11f, 0.85f, 61.63f);
        FaceToward(local_7, 92.11f, 0.85f, 61.63f);
        if (local_11) {
            FaceToward(local_11, 92.11f, 0.85f, 61.63f);
        }
        if (local_12) {
            FaceToward(local_12, 92.11f, 0.85f, 61.63f);
        }
        break;
    case 3:
        AxisAngleToSceneRotation(-0.121f, -0.983f, 0.131f, 1.754f);
        SetVecXYZ(13.25f, 0.76f, 55.81f);
        FaceToward(local_7, 13.25f, 0.76f, 55.81f);
        if (local_11) {
            FaceToward(local_11, 13.25f, 0.76f, 55.81f);
        }
        if (local_12) {
            FaceToward(local_12, 13.25f, 0.76f, 55.81f);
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
        case 18:
            StartScript(16294, local_7, local_6);
            break;
        case 19:
            StartScript(16466, local_7, local_6);
            break;
        }
    } else if (local_14 == 7) {
        switch (local_17) {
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
        case 18:
            StartScript(16337, local_7, local_6);
            break;
        case 19:
            StartScript(16530, local_7, local_6);
            break;
        }
    } else if (local_14 == 9) {
        switch (local_17) {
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
        case 18:
            StartScript(16380, local_7, local_6);
            break;
        case 19:
            StartScript(16573, local_7, local_6);
            break;
        }
    } else if (local_14 == 10) {
        switch (local_17) {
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
        case 18:
            StartScript(16423, local_7, local_6);
            break;
        case 19:
            StartScript(16616, local_7, local_6);
            break;
        }
    } else {
        switch (local_17) {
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
        sub_028DC(0, 0);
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
        sub_0282A(0, 0);
        if (GetSlotByteField0x84(local_3) != 7 || local_2 != 11 || local_2 != 12) {
            SetSlotByteField0x70(4);
        }
        break;
    case 9:
        sub_02F26(0, 0);
        break;
    }
    end;
}

event_2(arg0, arg1) {
    var local_2, local_3, local_4;
    local_3 = GetActivePlayer();
    local_4 = ActiveFrog();
    switch (arg1) {
    case 0:
        CopySceneSlotView(1, 0);
        StartSceneView(arg0, 1, 0);
        SetCameraMode(0);
        SetCameraFollowTarget(ActiveFrog(), 0);
        PlaceFollowViewEye(0, -50.0f, 12.0f);
        RefreshCameraLookAt();
        StartSceneViewShake(1, 0.3f, 0.3f, -4.0f);
        SetCameraMode(12);
        sub_00F79(arg0, 1);
        break;
    case 1:
        StartTimingCountdown(0);
        SetTimingCountdownStep(0, 3);
        break;
    case 2:
        SetTimingCountdownStep(0, 2);
        break;
    case 3:
        SetTimingCountdownStep(0, 1);
        Wait(28);
        sub_00E48(arg0, GetActor(398), GetActor(397));
        break;
    case 4:
        SetTimingCountdownStep(0, 0);
        StartSceneViewShake(0, 0.5f, 2.5f, 0.4f);
        SetCameraMode(12);
        Wait(15);
        break;
    case 5:
        Wait(16);
        StopTimingCountdown(0);
        local_2 = GetTimingPressError(0);
        if (GetSlotByteField0x84(local_3) == 15 || GetSlotByteField0x84(local_3) == 7) {
            sub_02883(arg0, 5);
        } else if (local_2 == 0) {
            sub_02883(arg0, 5);
        } else if (local_2 < 2) {
            sub_02883(arg0, 4);
        } else if (local_2 < 10) {
            sub_02883(arg0, 3);
        } else if (local_2 < 20) {
            sub_02883(arg0, 2);
            if (GetSlotByteField0x84(local_3) != 7) {
                SetSlotByteField0x70(5);
            }
        } else if (local_2 < 30) {
            sub_02883(arg0, 1);
            if (GetSlotByteField0x84(local_3) != 7) {
                SetSlotByteField0x70(5);
            }
        } else {
            sub_02883(arg0, 0);
            if (GetSlotByteField0x84(local_3) != 7) {
                SetSlotByteField0x70(6);
            }
        }
        Wait(45);
        break;
    case 6:
        HandOverSceneView(arg0, 0, 1);
        RefreshCameraLookAt();
        break;
    }
    end;
}

event_3(arg0, arg1) {
    var local_2;
    switch (arg1) {
    case 5:
        break;
    case 1:
        local_2 = GetActorExtraDataShortField0x2E(arg0);
        if (local_2 == 0) {
            sub_0231D(arg0, 0);
        } else if (local_2 == 1) {
            sub_0231D(arg0, 1);
        }
        break;
    case 2:
        break;
    case 3:
        break;
    case 4:
        break;
    }
    end;
}

event_4(arg0, arg1) {
    var local_2;
    if (arg1 < 0) {
        local_2 = ActiveFrog();
        SpawnActorFromDirectionVector(local_2, arg0);
        FireActorMovementEvent(local_2, 33);
        do {
            Wait(1);
        } while (ExtraDataStateByte0x7A(local_2) == 33);
        SpawnActorFromDirectionVector(0, 0);
    } else {
        AddToLevelTally(arg1);
    }
    end;
}

event_5(arg0, arg1) {
    var local_2;
    switch (arg1) {
    case 0:
        StartSceneView(arg0, 1, 0);
        SetCameraMode(1);
        SetCameraFollowTarget(ActiveFrog(), 0);
        PlaceFollowViewEye(180.0f, -15.0f, 1.0f);
        RefreshCameraLookAt();
        local_2 = GetActivePlayer();
        if (GetSlotByteField0x84(local_2) != 7) {
            SetSlotByteField0x70(4);
        }
        break;
    case 1:
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(148));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(149));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(150));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(151));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(152));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(153));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(154));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(111));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(112));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(113));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(243));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(245));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(247));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(250));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(251));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(253));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(254));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(256));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(257));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(259));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(260));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(282));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(283));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(284));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(286));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(287));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(289));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(290));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(291));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(292));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(293));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(294));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(318));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(319));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(320));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(321));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(322));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(323));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(324));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(325));
        break;
    case 2:
        SetActorFlags(GetActor(148), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(149), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(150), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(151), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(152), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(153), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(154), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(111), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(112), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(113), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(243), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(245), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(247), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(250), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(251), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(253), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(254), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(256), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(257), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(259), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(260), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(282), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(283), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(284), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(286), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(287), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(289), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(290), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(291), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(292), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(293), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(294), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(318), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(319), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(320), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(321), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(322), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(323), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(324), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(325), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        break;
    case 3:
        HandOverSceneView(arg0, 0, 1);
        RefreshCameraLookAt();
        break;
    }
    end;
}

event_6(arg0, arg1) {
    var local_2;
    local_2 = ActiveFrog();
    switch (arg1) {
    case 0:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(4);
        SetVecXYZ(45.08f, 6.31f, 90.12f);
        SetCameraFollowTarget(local_2, 0);
        RefreshCameraLookAt();
        break;
    case 1:
        Wait(60);
        StartCameraTransition(1.5f, 45.08f, 6.31f, 90.12f, 33.0f, 6.0f, 26.5f);
        Wait(15);
        break;
    case 2:
        CopySceneSlotView(0, 2);
        ActivateView(0);
        SetCameraMode(0);
        AxisAngleToSceneRotation(-0.2f, 0.97f, -0.09f, 0.48f);
        SetVecXYZ(51.21f, 6.86f, 85.65f);
        SetCameraFollowTarget(local_2, 0);
        RefreshCameraLookAt();
        break;
    case 5:
        sub_01108(arg0, 1);
        break;
    case 3:
        Wait(25);
        SetCameraMode(1);
        SetCameraFollowTarget(local_2, 0);
        sub_02D08(arg0, 0);
        SetSlotByteField0x70(4);
        break;
    case 4:
        sub_01915(0);
        break;
    }
    end;
}

event_7(arg0, arg1) {
    var local_2;
    local_2 = ActiveFrog();
    switch (arg1) {
    case 0:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(4);
        SetVecXYZ(26.83f, 6.78f, 28.68f);
        SetCameraFollowTarget(local_2, 0);
        RefreshCameraLookAt();
        break;
    case 1:
        Wait(60);
        StartCameraTransition(1.5f, 26.83f, 6.78f, 28.68f, 46.7f, 6.0f, 95.8f);
        Wait(15);
        break;
    case 2:
        CopySceneSlotView(0, 2);
        ActivateView(0);
        SetCameraMode(0);
        AxisAngleToSceneRotation(-0.06f, -0.99f, 0.04f, 1.54f);
        SetVecXYZ(24.24f, 7.2f, 26.46f);
        SetCameraFollowTarget(local_2, 0);
        RefreshCameraLookAt();
        break;
    case 5:
        sub_01108(arg0, 1);
        break;
    case 3:
        Wait(25);
        SetCameraMode(1);
        SetCameraFollowTarget(local_2, 0);
        sub_02D08(arg0, 0);
        SetSlotByteField0x70(4);
        break;
    case 4:
        sub_01915(1);
        break;
    }
    end;
}

event_8(arg0, arg1) {
    HitLilyPad(GetActor(171));
    end;
}

event_9(arg0, arg1) {
    HitLilyPad(GetActor(174));
    end;
}

event_10(arg0, arg1) {
    HitLilyPad(GetActor(184));
    end;
}

event_11(arg0, arg1) {
    HitLilyPad(GetActor(187));
    end;
}

event_12(arg0, arg1) {
    HitLilyPad(GetActor(190));
    end;
}

event_13(arg0, arg1) {
    HitLilyPad(GetActor(193));
    end;
}

event_14(arg0, arg1) {
    HitLilyPad(GetActor(196));
    end;
}

event_15(arg0, arg1) {
    HitLilyPad(GetActor(199));
    end;
}

event_16(arg0, arg1) {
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
            sub_022E1(arg0, 0);
        } else if (local_2 == 1) {
            SetSlotByteField0x70(1);
            sub_022E1(arg0, 1);
            sub_0121C(arg0);
        } else if (local_2 == 2) {
            SetSlotByteField0x70(7);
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

event_17(arg0, arg1) {
    HitSnake(GetActor(209));
    end;
}

event_18(arg0, arg1) {
    HitSnake(GetActor(210));
    end;
}

event_19(arg0, arg1) {
    HitSnake(GetActor(211));
    end;
}

event_20(arg0, arg1) {
    HitSnake(GetActor(212));
    end;
}

event_21(arg0, arg1) {
    HitSnake(GetActor(213));
    end;
}

event_22(arg0, arg1) {
    HitSnake(GetActor(214));
    end;
}

event_23(arg0, arg1) {
    HitSnake(GetActor(215));
    end;
}

event_24(arg0, arg1) {
    HitSnake(GetActor(273));
    end;
}

event_25(arg0, arg1) {
    HitSnake(GetActor(274));
    end;
}

event_26(arg0, arg1) {
    HitSnake(GetActor(276));
    end;
}

event_27(arg0, arg1) {
    HitSnake(GetActor(380));
    end;
}

event_28(arg0, arg1) {
    HitSnake(GetActor(382));
    end;
}

event_29(arg0, arg1) {
    HitSnake(GetActor(384));
    end;
}

event_30(arg0, arg1) {
    HitSnake(GetActor(386));
    end;
}

event_31(arg0, arg1) {
    HitSnake(GetActor(406));
    end;
}

event_32(arg0, arg1) {
    HitSnake(GetActor(410));
    end;
}

event_33(arg0, arg1) {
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
                local_2 = sub_0316F(2);
            } else {
                local_2 = sub_0316F(1);
            }
        } else if (local_7 == 1 || local_7 == 3 || local_7 == 13) {
            local_6 = Random() % 10 + 1;
            if (local_6 < 3) {
                local_2 = sub_0316F(2);
            } else if (local_6 < 9) {
                local_2 = sub_0316F(1);
            } else {
                local_2 = sub_0316F(0);
            }
        } else if (local_7 == 12) {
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
        sub_02ECB(arg0, local_5);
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

event_34(arg0, arg1) {
    var local_4, local_5, local_6, local_7;
    if (CheckMusicEnabled()) {
        DispatchOneArgByFlag1(8, 1);
    }
    SetLevelDataField0x85F8(68);
    sub_0CB97();
    sub_02185();
    SetSkyDomePosition(47.0f, 0, 47.0f);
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
    InitActorCode1F(GetActor(78), 50);
    InitActorCode1F(GetActor(79), 50);
    InitActorCode1F(GetActor(80), 50);
    InitActorCode1F(GetActor(81), 50);
    InitActorCode1F(GetActor(82), 50);
    InitActorCode1F(GetActor(83), 50);
    InitActorCode1F(GetActor(84), 50);
    InitActorCode1F(GetActor(85), 50);
    InitActorCode1F(GetActor(86), 50);
    InitActorCode1F(GetActor(87), 50);
    InitActorCode1F(GetActor(88), 50);
    InitActorCode1F(GetActor(89), 50);
    InitActorCode1F(GetActor(90), 50);
    InitActorCode1F(GetActor(91), 100);
    InitActorCode1F(GetActor(92), 50);
    InitActorCode1F(GetActor(93), 50);
    InitActorCode1F(GetActor(94), 50);
    InitActorCode1F(GetActor(95), 50);
    InitActorCode1F(GetActor(96), 100);
    InitActorCode1F(GetActor(97), 50);
    InitActorCode1F(GetActor(98), 50);
    InitActorCode1F(GetActor(99), 50);
    InitActorCode1F(GetActor(100), 50);
    InitActorCode1F(GetActor(101), 50);
    InitActorCode1F(GetActor(102), 50);
    InitActorCode1F(GetActor(103), 50);
    InitActorCode1F(GetActor(104), 50);
    InitActorCode1F(GetActor(105), 100);
    InitActorCode1F(GetActor(106), 50);
    InitActorCode1F(GetActor(107), 50);
    InitActorCode1F(GetActor(108), 50);
    InitActorCode1F(GetActor(109), 50);
    InitActorCode1F(GetActor(242), 100);
    InitActorCode1F(GetActor(244), 100);
    InitActorCode1F(GetActor(246), 100);
    InitActorCode1F(GetActor(248), 100);
    InitActorCode1F(GetActor(249), 100);
    InitActorCode1F(GetActor(252), 100);
    InitActorCode1F(GetActor(255), 100);
    InitActorCode1F(GetActor(258), 100);
    InitActorCode1F(GetActor(261), 100);
    InitActorCode1F(GetActor(243), 100);
    InitActorCode1F(GetActor(245), 100);
    InitActorCode1F(GetActor(247), 100);
    InitActorCode1F(GetActor(250), 100);
    InitActorCode1F(GetActor(251), 100);
    InitActorCode1F(GetActor(253), 100);
    InitActorCode1F(GetActor(254), 100);
    InitActorCode1F(GetActor(256), 100);
    InitActorCode1F(GetActor(257), 100);
    InitActorCode1F(GetActor(259), 100);
    InitActorCode1F(GetActor(260), 100);
    InitActorCode1F(GetActor(262), 50);
    InitActorCode1F(GetActor(281), 100);
    InitActorCode1F(GetActor(285), 100);
    InitActorCode1F(GetActor(288), 100);
    InitActorCode1F(GetActor(295), 100);
    InitActorCode1F(GetActor(326), 100);
    InitActorCode1F(GetActor(327), 100);
    InitActorCode1F(GetActor(328), 100);
    InitActorCode1F(GetActor(329), 100);
    InitActorCode1F(GetActor(330), 50);
    InitActorCode1F(GetActor(331), 50);
    InitActorCode1F(GetActor(332), 50);
    InitActorCode1F(GetActor(333), 50);
    InitActorCode1F(GetActor(334), 50);
    InitActorCode1F(GetActor(335), 50);
    InitActorCode1F(GetActor(336), 50);
    InitActorCode1F(GetActor(337), 50);
    InitActorCode1F(GetActor(338), 50);
    InitActorCode1F(GetActor(339), 50);
    InitActorCode1F(GetActor(340), 50);
    InitActorCode1F(GetActor(341), 50);
    InitActorCode1F(GetActor(342), 50);
    InitActorCode1F(GetActor(343), 50);
    InitActorCode1F(GetActor(344), 50);
    InitActorCode1F(GetActor(345), 50);
    InitActorCode1F(GetActor(346), 50);
    InitActorCode1F(GetActor(347), 50);
    InitActorCode1F(GetActor(348), 50);
    InitActorCode1F(GetActor(349), 50);
    InitActorCode1F(GetActor(350), 50);
    InitActorCode1F(GetActor(351), 10);
    InitActorCode1F(GetActor(352), 10);
    InitActorCode1F(GetActor(353), 10);
    InitActorCode1F(GetActor(354), 10);
    InitActorCode1F(GetActor(355), 10);
    InitActorCode1F(GetActor(356), 10);
    InitActorCode1F(GetActor(357), 10);
    InitActorCode1F(GetActor(358), 10);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(399), 50);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(400), 50);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(401), 50);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(402), 50);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(403), 50);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(404), 50);
    InitActorCode1F(GetActor(111), 100);
    InitActorCode1F(GetActor(112), 100);
    InitActorCode1F(GetActor(113), 100);
    InitActorCode1F(GetActor(148), 100);
    InitActorCode1F(GetActor(149), 100);
    InitActorCode1F(GetActor(150), 100);
    InitActorCode1F(GetActor(151), 100);
    InitActorCode1F(GetActor(152), 100);
    InitActorCode1F(GetActor(153), 100);
    InitActorCode1F(GetActor(154), 100);
    InitActorCode1F(GetActor(243), 100);
    InitActorCode1F(GetActor(245), 100);
    InitActorCode1F(GetActor(247), 100);
    InitActorCode1F(GetActor(250), 100);
    InitActorCode1F(GetActor(251), 100);
    InitActorCode1F(GetActor(253), 100);
    InitActorCode1F(GetActor(254), 100);
    InitActorCode1F(GetActor(256), 100);
    InitActorCode1F(GetActor(257), 100);
    InitActorCode1F(GetActor(259), 100);
    InitActorCode1F(GetActor(260), 100);
    InitActorCode1F(GetActor(282), 100);
    InitActorCode1F(GetActor(283), 100);
    InitActorCode1F(GetActor(284), 100);
    InitActorCode1F(GetActor(286), 100);
    InitActorCode1F(GetActor(287), 100);
    InitActorCode1F(GetActor(289), 100);
    InitActorCode1F(GetActor(290), 100);
    InitActorCode1F(GetActor(291), 100);
    InitActorCode1F(GetActor(292), 100);
    InitActorCode1F(GetActor(293), 100);
    InitActorCode1F(GetActor(294), 100);
    InitActorCode1F(GetActor(318), 100);
    InitActorCode1F(GetActor(319), 100);
    InitActorCode1F(GetActor(320), 100);
    InitActorCode1F(GetActor(321), 100);
    InitActorCode1F(GetActor(322), 100);
    InitActorCode1F(GetActor(323), 100);
    InitActorCode1F(GetActor(324), 100);
    InitActorCode1F(GetActor(325), 100);
    SetActorExtraDataBitFlag0x1F(GetActor(148));
    SetActorExtraDataBitFlag0x1F(GetActor(149));
    SetActorExtraDataBitFlag0x1F(GetActor(150));
    SetActorExtraDataBitFlag0x1F(GetActor(151));
    SetActorExtraDataBitFlag0x1F(GetActor(152));
    SetActorExtraDataBitFlag0x1F(GetActor(153));
    SetActorExtraDataBitFlag0x1F(GetActor(154));
    SetActorExtraDataBitFlag0x1F(GetActor(111));
    SetActorExtraDataBitFlag0x1F(GetActor(112));
    SetActorExtraDataBitFlag0x1F(GetActor(113));
    SetActorExtraDataBitFlag0x1F(GetActor(243));
    SetActorExtraDataBitFlag0x1F(GetActor(245));
    SetActorExtraDataBitFlag0x1F(GetActor(247));
    SetActorExtraDataBitFlag0x1F(GetActor(250));
    SetActorExtraDataBitFlag0x1F(GetActor(251));
    SetActorExtraDataBitFlag0x1F(GetActor(253));
    SetActorExtraDataBitFlag0x1F(GetActor(254));
    SetActorExtraDataBitFlag0x1F(GetActor(256));
    SetActorExtraDataBitFlag0x1F(GetActor(257));
    SetActorExtraDataBitFlag0x1F(GetActor(259));
    SetActorExtraDataBitFlag0x1F(GetActor(260));
    SetActorExtraDataBitFlag0x1F(GetActor(282));
    SetActorExtraDataBitFlag0x1F(GetActor(283));
    SetActorExtraDataBitFlag0x1F(GetActor(284));
    SetActorExtraDataBitFlag0x1F(GetActor(286));
    SetActorExtraDataBitFlag0x1F(GetActor(287));
    SetActorExtraDataBitFlag0x1F(GetActor(289));
    SetActorExtraDataBitFlag0x1F(GetActor(290));
    SetActorExtraDataBitFlag0x1F(GetActor(291));
    SetActorExtraDataBitFlag0x1F(GetActor(292));
    SetActorExtraDataBitFlag0x1F(GetActor(293));
    SetActorExtraDataBitFlag0x1F(GetActor(294));
    SetActorExtraDataBitFlag0x1F(GetActor(318));
    SetActorExtraDataBitFlag0x1F(GetActor(319));
    SetActorExtraDataBitFlag0x1F(GetActor(320));
    SetActorExtraDataBitFlag0x1F(GetActor(321));
    SetActorExtraDataBitFlag0x1F(GetActor(322));
    SetActorExtraDataBitFlag0x1F(GetActor(323));
    SetActorExtraDataBitFlag0x1F(GetActor(324));
    SetActorExtraDataBitFlag0x1F(GetActor(325));
    SetActorFlags(GetActor(111), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(112), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(113), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(148), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(149), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(150), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(151), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(152), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(153), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(154), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(243), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(245), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(247), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(250), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(251), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(253), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(254), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(256), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(257), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(259), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(260), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(282), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(283), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(284), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(286), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(287), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(289), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(290), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(291), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(292), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(293), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(294), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(318), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(319), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(320), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(321), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(322), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(323), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(324), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(325), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    InitActorCode1F(GetActor(228), 100);
    InitActorCode1F(GetActor(229), 100);
    InitActorCode1F(GetActor(230), 100);
    SetActorFlags(GetActor(228), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(229), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(230), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    local_4 = AimZone();
    local_5 = StartZone();
    if (local_4 == 1 && local_5 == 2 || local_4 == 2 && local_5 == 1) {
        ClearActorFlags(GetActor(230), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    } else if (local_4 == 1 && local_5 == 3 || local_4 == 3 && local_5 == 1) {
        ClearActorFlags(GetActor(229), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    } else if (local_4 == 2 && local_5 == 3 || local_4 == 3 && local_5 == 2) {
        ClearActorFlags(GetActor(228), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    }
    InitActorCollisionShapeAndLevelExitCallback(72, 1.5f + 0.05f, 4.0f);
    InitActorCollisionShapeAndLevelExitCallback(73, 1.5f + 0.05f, 4.0f);
    InitActorCollisionShapeAndLevelExitCallback(74, 1.5f + 0.05f, 4.0f);
    InitActorCollisionShapeAndLevelExitCallback(75, 1.5f + 0.05f, 4.0f);
    InitActorCollisionShapeAndLevelExitCallback(76, 1.5f + 0.05f, 4.3f);
    InitActorCollisionShapeAndLevelExitCallback(121, 2.0f + 0.05f, 4.6f);
    InitActorCollisionShapeAndLevelExitCallback(122, 1.5f + 0.05f, 4.0f);
    InitActorCollisionShapeAndLevelExitCallback(123, 1.5f + 0.05f, 3.9f);
    InitActorCollisionShapeAndLevelExitCallback(124, 2.0f + 0.05f, 4.0f);
    InitActorCollisionShapeAndLevelExitCallback(125, 1.5f + 0.05f, 3.6f);
    InitActorCollisionShapeAndLevelExitCallback(126, 1.5f + 0.05f, 3.9f);
    InitActorCollisionShapeAndLevelExitCallback(127, 2.0f + 0.05f, 2.5f);
    InitActorCollisionShapeAndLevelExitCallback(128, 1.5f + 0.05f, 3.6f);
    InitActorCollisionShapeAndLevelExitCallback(129, 2.0f + 0.05f, 3.9f);
    InitActorCollisionShapeAndLevelExitCallback(130, 3.0f + 0.05f, 4.0f);
    InitActorCollisionShapeAndLevelExitCallback(131, 1.5f + 0.05f, 3.9f);
    InitActorCollisionShapeAndLevelExitCallback(132, 1.5f + 0.05f, 4.0f);
    InitActorCollisionShapeAndLevelExitCallback(133, 1.45f + 0.05f, 3.5f);
    InitActorCollisionShapeAndLevelExitCallback(134, 1.5f + 0.05f, 4.1f);
    InitActorCollisionShapeAndLevelExitCallback(135, 1.5f + 0.05f, 4.0f);
    InitActorCollisionShapeAndLevelExitCallback(136, 1.5f + 0.05f, 4.0f);
    InitActorCollisionShapeAndLevelExitCallback(137, 1.5f + 0.05f, 4.0f);
    InitActorCollisionShapeAndLevelExitCallback(138, 1.5f + 0.05f, 4.0f);
    InitActorCollisionShapeAndLevelExitCallback(139, 1.5f + 0.05f, 3.4f);
    InitActorCollisionShapeAndLevelExitCallback(140, 1.5f + 0.05f, 4.0f);
    InitActorCollisionShapeAndLevelExitCallback(223, 1.5f + 0.05f, 3.5f);
    local_6 = Random() % 2 + 1;
    LoadPickedActors(377, local_6);
    if (local_6 == 1) {
        SetActorFlags(GetActor(378), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    }
    PushCandidateActor(GetActor(72));
    PushCandidateActor(GetActor(73));
    PushCandidateActor(GetActor(74));
    PushCandidateActor(GetActor(75));
    PushCandidateActor(GetActor(76));
    PushCandidateActor(GetActor(121));
    PushCandidateActor(GetActor(122));
    PushCandidateActor(GetActor(123));
    PushCandidateActor(GetActor(124));
    PushCandidateActor(GetActor(125));
    PushCandidateActor(GetActor(126));
    PushCandidateActor(GetActor(127));
    PushCandidateActor(GetActor(128));
    PushCandidateActor(GetActor(129));
    PushCandidateActor(GetActor(130));
    PushCandidateActor(GetActor(131));
    PushCandidateActor(GetActor(132));
    PushCandidateActor(GetActor(133));
    PushCandidateActor(GetActor(134));
    PushCandidateActor(GetActor(135));
    PushCandidateActor(GetActor(136));
    PushCandidateActor(GetActor(137));
    PushCandidateActor(GetActor(138));
    PushCandidateActor(GetActor(139));
    PushCandidateActor(GetActor(140));
    PushCandidateActor(GetActor(223));
    PlaceActorsAtRandomCandidates(local_6);
    InitActorCode2D(50, 51, 2.0f);
    InitActorCode2D(52, 53, 2.0f);
    InitActorCode2D(54, 55, 2.0f);
    InitActorCode2D(56, 57, 2.0f);
    local_7 = InitActorCode2D(58, 59, 1.5f);
    SetActorExtraDataFields0x34And0x38(local_7, 80, 2.8f);
    InitActorCode2D(60, 61, 2.0f);
    InitActorCode2D(62, 63, 1.5f);
    InitActorCode2D(64, 65, 1.5f);
    InitActorCode2D(68, 69, 2.0f);
    InitActorCode2D(70, 71, 1.5f);
    InitActorCode2D(117, 118, 1.5f);
    InitActorCode2D(120, 119, 1.5f);
    ClearActorCode35Set();
    InitActorCode35(GetActor(114));
    InitActorCode35(GetActor(115));
    InitActorCode35(GetActor(116));
    InitActorCode35(GetActor(141));
    InitActorCode35(GetActor(142));
    InitActorCode35(GetActor(143));
    InitActorCode35(GetActor(144));
    InitActorCode35(GetActor(145));
    InitActorCode35(GetActor(146));
    InitActorCode35(GetActor(147));
    InitActorCode35(GetActor(231));
    InitActorCode35(GetActor(232));
    InitActorCode35(GetActor(233));
    InitActorCode35(GetActor(234));
    InitActorCode35(GetActor(235));
    InitActorCode35(GetActor(236));
    InitActorCode35(GetActor(237));
    InitActorCode35(GetActor(238));
    InitActorCode35(GetActor(239));
    InitActorCode35(GetActor(240));
    InitActorCode35(GetActor(241));
    InitActorCode35(GetActor(296));
    InitActorCode35(GetActor(359));
    InitActorCode35(GetActor(360));
    InitActorCode35(GetActor(361));
    InitActorCode35(GetActor(362));
    InitActorCode35(GetActor(363));
    InitActorCode35(GetActor(364));
    InitActorCode35(GetActor(365));
    InitActorCode35(GetActor(366));
    InitActorCode35(GetActor(367));
    InitActorCode35(GetActor(368));
    InitActorCode35(GetActor(369));
    InitActorCode35(GetActor(370));
    InitActorCode35(GetActor(371));
    InitActorCode35(GetActor(372));
    InitActorCode35(GetActor(373));
    InitActorCode35(GetActor(374));
    InitActorCode35(GetActor(375));
    InitActorCode35(GetActor(376));
    sub_0163F(155, 158);
    InitBlackHolePair(161, 162, 163, 164, 165, 166);
    SetBlackHoleLaunchSpeed(GetActor(161), 2.5f);
    SetBlackHoleLaunchSpeed(GetActor(164), 3.4f);
    InitLilyPad(GetActor(171), GetActor(174), 27686, 49.2f, 44.5f);
    SetActorExtraDataFloatField0x68(GetActor(171), 0.5f);
    SetLilyPadLaunch(GetActor(171), 2.7f, 73.0f);
    SetActorSubStateAnglesAt0x6C(GetActor(171), 5.0f, 0.2f, 0.5f);
    AttachType8ControllerActor(GetActor(172), 1);
    SetLilyPadTextures(GetActor(171), GetActor(172), 167, 168, 169, 170);
    InitLilyPad(GetActor(174), GetActor(171), 28017, 16.6f, 71.5f);
    SetActorExtraDataFloatField0x68(GetActor(174), 0.5f);
    SetLilyPadLaunch(GetActor(174), 2.8f, 73.0f);
    AttachType8ControllerActor(GetActor(175), 1);
    SetLilyPadTextures(GetActor(174), GetActor(175), 167, 168, 169, 170);
    InitLilyPad(GetActor(184), GetActor(187), 28349, 39.0f, 42.5f);
    SetActorExtraDataFloatField0x68(GetActor(184), 0.5f);
    SetLilyPadLaunch(GetActor(184), 2.5f, 73.0f);
    SetActorSubStateAnglesAt0x6C(GetActor(184), 0.1f, 0.2f, 0.2f);
    AttachType8ControllerActor(GetActor(185), 1);
    SetLilyPadTextures(GetActor(184), GetActor(185), 167, 168, 169, 170);
    InitLilyPad(GetActor(187), GetActor(184), 28681, 17.0f, 23.0f);
    SetActorExtraDataFloatField0x68(GetActor(187), 0.5f);
    SetLilyPadLaunch(GetActor(187), 2.3f, 71.0f);
    SetActorSubStateAnglesAt0x6C(GetActor(187), 0.1f, 0.1f, 0.1f);
    AttachType8ControllerActor(GetActor(188), 1);
    SetLilyPadTextures(GetActor(187), GetActor(188), 167, 168, 169, 170);
    InitLilyPad(GetActor(190), GetActor(193), 29013, 53.0f, 63.7f);
    SetActorExtraDataFloatField0x68(GetActor(190), 0.5f);
    SetLilyPadLaunch(GetActor(190), 2.4f, 72.0f);
    SetActorSubStateAnglesAt0x6C(GetActor(190), 0.1f, 0.2f, 0.2f);
    AttachType8ControllerActor(GetActor(191), 1);
    SetLilyPadTextures(GetActor(190), GetActor(191), 167, 168, 169, 170);
    InitLilyPad(GetActor(193), GetActor(190), 29345, 69.0f, 73.0f);
    SetActorExtraDataFloatField0x68(GetActor(193), 0.5f);
    SetLilyPadLaunch(GetActor(193), 2.5f, 73.0f);
    SetActorSubStateAnglesAt0x6C(GetActor(193), 0.1f, 0.2f, 0.2f);
    AttachType8ControllerActor(GetActor(194), 1);
    SetLilyPadTextures(GetActor(193), GetActor(194), 167, 168, 169, 170);
    InitLilyPad(GetActor(196), GetActor(199), 29677, 59.5f, 79.5f);
    SetActorExtraDataFloatField0x68(GetActor(196), 0.5f);
    SetLilyPadLaunch(GetActor(196), 2.5f, 73.0f);
    SetActorSubStateAnglesAt0x6C(GetActor(196), 0.1f, 0.2f, 0.2f);
    AttachType8ControllerActor(GetActor(197), 1);
    SetLilyPadTextures(GetActor(196), GetActor(197), 167, 168, 169, 170);
    InitLilyPad(GetActor(199), GetActor(196), 30009, 63.5f, 9.5f);
    SetActorExtraDataFloatField0x68(GetActor(199), 0.5f);
    SetLilyPadLaunch(GetActor(199), 2.5f, 73.0f);
    SetActorSubStateAnglesAt0x6C(GetActor(199), 0.1f, 0.2f, 0.2f);
    AttachType8ControllerActor(GetActor(200), 1);
    SetLilyPadTextures(GetActor(199), GetActor(200), 167, 168, 169, 170);
    sub_011D4(110);
    sub_011D4(177);
    sub_011D4(178);
    sub_011D4(179);
    sub_011D4(180);
    sub_011D4(181);
    sub_011D4(182);
    InitFly(183, 0, 0);
    sub_011D4(183);
    sub_011D4(264);
    sub_011D4(265);
    sub_011D4(266);
    sub_011D4(267);
    sub_011D4(268);
    sub_011D4(227);
    sub_011D4(391);
    sub_011D4(392);
    sub_011D4(408);
    SetActorFlags(GetActor(216), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(217), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(218), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(219), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(220), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(221), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(222), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(277), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(278), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(279), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(280), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(379), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(381), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(383), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(385), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(407), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(411), ACTOR_FLAG_TRIGGER_STANDING);
    InitSnake(GetActor(202), GetActor(209), 30842, 26.0f, 22.0f);
    InitSnake(GetActor(203), GetActor(210), 30842, 33.8f, 7.5f);
    InitSnake(GetActor(204), GetActor(211), 30842, 55.8f, 4.0f);
    InitSnake(GetActor(205), GetActor(212), 30842, 45.8f, 42.0f);
    InitSnake(GetActor(206), GetActor(213), 30842, 69.0f, 39.0f);
    InitSnake(GetActor(207), GetActor(214), 30842, 33.0f, 26.0f);
    InitSnake(GetActor(208), GetActor(215), 30842, 86.5f, 40.5f);
    InitSnake(GetActor(269), GetActor(273), 30842, 75.75f, 53.5f);
    InitSnake(GetActor(270), GetActor(274), 30842, 80.5f, 29.0f);
    InitSnake(GetActor(272), GetActor(276), 30842, 48.0f, 61.25f);
    InitSnake(GetActor(387), GetActor(380), 30842, 26.0f, 36.0f);
    InitSnake(GetActor(388), GetActor(382), 30842, 5.0f, 43.0f);
    InitSnake(GetActor(389), GetActor(384), 30842, 67.0f, 33.0f);
    InitSnake(GetActor(390), GetActor(386), 30842, 76.0f, 28.0f);
    InitSnake(GetActor(405), GetActor(406), 30842, 63.0f, 72.0f);
    InitSnake(GetActor(409), GetActor(410), 30842, 34.5f, 14.5f);
    SetActorExtraDataFloatFields0x3CAnd0x40(GetActor(215), 1.8f, -45.0f);
    SetActorExtraDataFloatFields0x3CAnd0x40(GetActor(273), 2.0f, -45.0f);
    SetActorExtraDataFloatFields0x3CAnd0x40(GetActor(274), 2.0f, -45.0f);
    SetActorExtraDataFloatFields0x3CAnd0x40(GetActor(276), 2.0f, -45.0f);
    SetActorExtraDataFloatFields0x3CAnd0x40(GetActor(386), 2.0f, -45.0f);
    SetActorExtraDataFloatFields0x3CAnd0x40(GetActor(410), 1.8f, -45.0f);
    sub_030A3();
    SpawnGimmickModels();
    InitMysterySpace(224, 394, 2.0f);
    InitMysterySpace(225, 395, 2.0f);
    InitMysterySpace(226, 396, 2.0f);
    InitMysterySpace(263, 393, 1.0f);
    sub_0073E();
    sub_0168B(GetActor(224));
    sub_0168B(GetActor(225));
    sub_0168B(GetActor(226));
    sub_0168B(GetActor(263));
    end;
}

sub_09B93() {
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

sub_09BF9(arg0) {
    var local_2, local_3, local_4;
    if (arg0 >= 0) {
        SetCpuAimPoint(arg0);
        local_2 = ReadSearchTableWord(arg0, 0);
        local_3 = ReadSearchTableWord(arg0, 1);
        local_4 = ReadSearchTableWord(arg0, 2);
        AimAt(local_2, local_3, local_4);
        sub_0A264();
    } else {
        AimAtAimTarget();
        SetCpuAimPoint(-1);
        sub_0A79C();
    }
    EndCpuAim();
    return;
}

sub_09C64(arg0) {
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

sub_09CB7(arg0) {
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

sub_09D81(arg0) {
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

sub_09DCB(arg0) {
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
                if (!(!sub_09C64(local_7))) {
                    local_6 = AimDistanceXZ();
                    if (local_5 >= local_6 && sub_0A194()) {
                        local_7 = sub_09D81(local_6) + sub_09CB7(local_7);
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

sub_0A042(arg0) {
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

sub_0A10E() {
    var local_2, local_3, local_4;
    local_3 = ShotRange();
    local_4 = TargetDistanceXZ();
    if (local_3 > local_4) {
        if (local_4 * 0.5f > LandingDistanceXZ()) {
            sub_0A79C();
            g_landingDistance = LandingDistanceXZ();
            if (local_4 * 0.5f < g_landingDistance) {
                if (sub_0A264()) {
                    return 1;
                }
            }
        } else {
            local_2 = sub_0A264();
        }
    } else {
        local_2 = 0;
    }
    return local_2;
}

sub_0A194() {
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
        sub_0A5D5();
        local_3 = sub_0A480();
    }
    SetShotAngle(local_5);
    SetShotSpeed(local_6);
    local_2 = local_3;
    return local_2;
}

sub_0A264() {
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
        sub_0A5D5();
        sub_0A2FB();
        sub_0A696();
        CloseEventMessageWidget();
    }
    CloseEventMessageWidget();
    return;
}

sub_0A2FB() {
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
        sub_0A5AD(g_landingDistance);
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
            sub_0A726();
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

sub_0A5AD(arg0) {
    var local_2;
    local_2 = LandingToAimAngle();
    if (fabsf(local_2) >= 0.5f) {
        TurnAim(local_2);
    }
    return;
}

sub_0A5D5() {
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

sub_0A696() {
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

sub_0A726() {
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

sub_0A79C() {
    var local_2, local_3, local_4, local_5;
    g_aimDistance = AimDistanceXZ();
    g_landingDistance = LandingDistanceXZ();
    local_2 = g_landingDistance;
    local_4 = ShotAngle();
    do {
        local_3 = local_2;
        local_5 = local_4;
        local_4 = AddShotAngle(-1.0f);
        sub_0A5AD(local_2);
        SimulateShot();
        local_2 = LandingDistanceXZ();
    } while (local_2 > local_3 && local_2 < g_aimDistance);
    SetShotAngle(local_5);
    return;
}

event_35(arg0, arg1) {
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
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(10.0f);
        }
        break;
    case 1:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(10.0f);
        }
        break;
    case 2:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(10.0f);
        }
        break;
    case 3:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(10.0f);
        }
        break;
    case 4:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(10.0f);
        }
        break;
    case 5:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(10.0f);
        }
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    }
    sub_09BF9(1 | HI);
    end;
}

event_36(arg0, arg1) {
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
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(10.0f);
        }
        break;
    case 1:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(10.0f);
        }
        break;
    case 2:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(10.0f);
        }
        break;
    case 3:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(10.0f);
        }
        break;
    case 4:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(10.0f);
        }
        break;
    case 5:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(10.0f);
        }
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    }
    sub_09BF9(1 | HI);
    end;
}

event_37(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.96f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1007;
    g_likedKind2 = 1029;
    g_likedKind3 = 1000;
    g_likedKind4 = 1200;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1024;
    g_preferredDistance = 0;
    sub_09B93();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 18.0f;
        SetCpuPowerTarget(0.92f + RandomFloat() * 0.01f);
        local_2 = sub_09DCB(30.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_09DCB(45.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_09DCB(45.0f);
        break;
    case 3:
        g_preferredDistance = 0;
        local_2 = sub_09DCB(30.0f);
        break;
    case 4:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(20.0f);
        }
        break;
    case 5:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(20.0f);
        }
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(15.0f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(15.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_09BF9(local_2);
    end;
}

event_38(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(120);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1027;
    g_likedKind2 = 1031;
    g_likedKind3 = 1000;
    g_likedKind4 = 1200;
    g_dislikedKind1 = 0;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_09DCB(60.0f);
        break;
    case 1:
        local_2 = sub_09DCB(200.0f);
        break;
    case 2:
        local_2 = sub_09DCB(30.0f);
        break;
    case 3:
        local_2 = sub_09DCB(30.0f);
        break;
    case 4:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 5:
        local_2 = sub_09DCB(40.0f);
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(20.0f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(20.0f);
        }
        break;
    }
    sub_09BF9(local_2);
    end;
}

event_39(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(120);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1031;
    g_likedKind2 = 1000;
    g_likedKind3 = 1200;
    g_likedKind4 = 0;
    g_dislikedKind1 = 0;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_09DCB(60.0f);
        break;
    case 1:
        local_2 = sub_09DCB(45.0f);
        break;
    case 2:
        local_2 = sub_09DCB(45.0f);
        break;
    case 3:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 4:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 5:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(20.0f);
        }
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(20.0f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(20.0f);
        }
        break;
    }
    sub_09BF9(local_2);
    end;
}

event_40(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(120);
    SetCpuPowerTarget(0.97f + RandomFloat() * 0.02f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1031;
    g_likedKind2 = 1000;
    g_likedKind3 = 1200;
    g_likedKind4 = 0;
    g_dislikedKind1 = 0;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_09DCB(60.0f);
        break;
    case 1:
        local_2 = sub_09DCB(45.0f);
        break;
    case 2:
        local_2 = sub_09DCB(45.0f);
        break;
    case 3:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 4:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        } else {
            SetCpuPowerTarget(0.9f);
        }
        break;
    case 5:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(20.0f);
        } else {
            SetCpuPowerTarget(0.9f);
        }
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(20.0f);
        } else {
            SetCpuPowerTarget(0.9f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(20.0f);
        } else {
            SetCpuPowerTarget(0.9f);
        }
        break;
    }
    sub_09BF9(local_2);
    end;
}

event_41(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(120);
    SetCpuPowerTarget(0.97f + RandomFloat() * 0.02f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1031;
    g_likedKind2 = 1000;
    g_likedKind3 = 1200;
    g_likedKind4 = 0;
    g_dislikedKind1 = 0;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 5.0f;
        local_2 = sub_09DCB(60.0f);
        break;
    case 1:
        local_2 = sub_09DCB(45.0f);
        break;
    case 2:
        local_2 = sub_09DCB(45.0f);
        break;
    case 3:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 4:
        SetCpuPowerTarget(0.9f);
        local_2 = sub_09DCB(1.0f);
        break;
    case 5:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(20.0f);
        } else {
            SetCpuPowerTarget(0.9f);
        }
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(20.0f);
        } else {
            SetCpuPowerTarget(0.9f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(20.0f);
        } else {
            SetCpuPowerTarget(0.9f);
        }
        break;
    }
    sub_09BF9(local_2);
    end;
}

event_42(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 1029;
    g_preferredDistance = 20.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_09DCB(180.0f);
        break;
    case 1:
        local_2 = sub_09DCB(180.0f);
        break;
    case 2:
        local_2 = sub_09DCB(180.0f);
        break;
    case 3:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(20.0f);
        }
        break;
    case 4:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    case 5:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(180.0f);
        }
        break;
    }
    sub_09BF9(local_2);
    end;
}

event_43(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(120);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1031;
    g_likedKind2 = 1000;
    g_likedKind3 = 1200;
    g_likedKind4 = 0;
    g_dislikedKind1 = 0;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_09DCB(5.0f);
        break;
    case 1:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(45.0f);
        }
        break;
    case 2:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(45.0f);
        }
        break;
    case 3:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 4:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 5:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    }
    sub_09BF9(local_2);
    end;
}

event_44(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(120);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1031;
    g_likedKind2 = 1000;
    g_likedKind3 = 1200;
    g_likedKind4 = 0;
    g_dislikedKind1 = 0;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_09DCB(5.0f);
        break;
    case 1:
        local_2 = sub_09DCB(45.0f);
        break;
    case 2:
        local_2 = sub_09DCB(45.0f);
        break;
    case 3:
        local_2 = sub_09DCB(30.0f);
        break;
    case 4:
        local_2 = sub_09DCB(30.0f);
        break;
    case 5:
        local_2 = sub_09DCB(30.0f);
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    }
    sub_09BF9(local_2);
    end;
}

event_45(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(120);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1031;
    g_likedKind2 = 1000;
    g_likedKind3 = 1200;
    g_likedKind4 = 0;
    g_dislikedKind1 = 0;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_09DCB(5.0f);
        break;
    case 1:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(45.0f);
        } else {
            SetCpuPowerTarget(0.9f);
        }
        break;
    case 2:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(45.0f);
        } else {
            SetCpuPowerTarget(0.9f);
        }
        break;
    case 3:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        } else {
            SetCpuPowerTarget(0.9f);
        }
        break;
    case 4:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        } else {
            SetCpuPowerTarget(0.9f);
        }
        break;
    case 5:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        } else {
            SetCpuPowerTarget(0.9f);
        }
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        } else {
            SetCpuPowerTarget(0.9f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        } else {
            SetCpuPowerTarget(0.9f);
        }
        break;
    }
    sub_09BF9(local_2);
    end;
}

event_46(arg0, arg1) {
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
    sub_09B93();
    local_3 = ActivePlayerField00();
    if (local_3 >= 2) {
        if (PlayerScore(arg0) + 700 < g_bestHumanScore) {
            SetPlayerField88(arg0, 43038);
            sub_0A81E(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 10 + 4);
        local_2 = sub_09DCB(90.0f);
        break;
    case 1:
        local_2 = sub_09DCB(60.0f);
        break;
    case 2:
        local_2 = sub_09DCB(45.0f);
        break;
    case 3:
        local_2 = sub_09DCB(30.0f);
        break;
    case 4:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(20.0f);
        }
        break;
    case 5:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(180.0f);
        }
        break;
    }
    sub_09BF9(local_2);
    end;
}

event_47(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.9f + RandomFloat() * 0.09f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 1000;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1005;
    g_dislikedKind2 = 1027;
    g_preferredDistance = 14.0f;
    sub_09B93();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    if (local_3 >= 2) {
        if (PlayerScore(arg0) + 700 < g_bestHumanScore) {
            SetPlayerField88(arg0, 43038);
            sub_0A81E(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_09DCB(40.0f);
        break;
    case 1:
        g_preferredDistance = 14.0f;
        local_2 = sub_09DCB(30.0f);
        break;
    case 2:
        g_preferredDistance = 14.0f;
        local_2 = sub_09DCB(30.0f);
        break;
    case 3:
        g_preferredDistance = 14.0f;
        local_2 = sub_09DCB(30.0f);
        break;
    case 4:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(15.0f);
        }
        break;
    case 5:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(15.0f);
        }
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(15.0f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(180.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_09BF9(local_2);
    end;
}

event_48(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1024;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1029;
    g_dislikedKind2 = 1028;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 5.0f;
        local_2 = sub_09DCB(180.0f);
        break;
    case 1:
        g_preferredDistance = 20.0f;
        local_2 = sub_09DCB(30.0f);
        break;
    case 2:
        local_2 = sub_09DCB(60.0f);
        break;
    case 3:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(20.0f);
        }
        break;
    case 4:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    case 5:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(180.0f);
        }
        break;
    }
    sub_09BF9(local_2);
    end;
}

event_49(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(105);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 1000;
    g_likedKind3 = 1024;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    sub_09B93();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        SetCpuPowerTarget(0.97f);
        g_preferredDistance = 0;
        local_2 = sub_09DCB(90.0f);
        break;
    case 1:
        SetCpuPowerTarget(0.92f + RandomFloat() * 0.07f);
        local_2 = sub_09DCB(30.0f);
        break;
    case 2:
        SetCpuPowerTarget(0.99f);
        local_2 = sub_09DCB(45.0f);
        break;
    case 3:
        local_2 = sub_09DCB(45.0f);
        break;
    case 4:
        local_2 = sub_09DCB(45.0f);
        break;
    case 5:
        local_2 = sub_09DCB(30.0f);
        break;
    case 6:
        local_2 = sub_09DCB(30.0f);
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_09BF9(local_2);
    end;
}

event_50(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 1029;
    g_preferredDistance = 20.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_09DCB(180.0f);
        break;
    case 1:
        local_2 = sub_09DCB(180.0f);
        break;
    case 2:
        local_2 = sub_09DCB(180.0f);
        break;
    case 3:
        local_2 = sub_0A042(20.0f);
        break;
    case 4:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    case 5:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(180.0f);
        }
        break;
    }
    sub_09BF9(local_2);
    end;
}

event_51(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(120);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1031;
    g_likedKind2 = 1000;
    g_likedKind3 = 1200;
    g_likedKind4 = 0;
    g_dislikedKind1 = 0;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        SetCpuPowerTarget(0.99f);
        g_preferredDistance = 10.0f;
        local_2 = sub_09DCB(60.0f);
        break;
    case 1:
        local_2 = sub_09DCB(45.0f);
        break;
    case 2:
        local_2 = sub_09DCB(90.0f);
        break;
    case 3:
        local_2 = sub_09DCB(10.0f);
        break;
    case 4:
        local_2 = sub_09DCB(30.0f);
        break;
    case 5:
        local_2 = sub_09DCB(20.0f);
        break;
    case 6:
        local_2 = sub_09DCB(20.0f);
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(20.0f);
        }
        break;
    }
    sub_09BF9(local_2);
    end;
}

event_52(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(120);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1031;
    g_likedKind2 = 1000;
    g_likedKind3 = 1200;
    g_likedKind4 = 0;
    g_dislikedKind1 = 0;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_09DCB(5.0f);
        break;
    case 1:
        local_2 = sub_09DCB(45.0f);
        break;
    case 2:
        g_preferredDistance = 20.0f;
        local_2 = sub_09DCB(1.0f);
        break;
    case 3:
        local_2 = sub_09DCB(30.0f);
        break;
    case 4:
        local_2 = sub_09DCB(30.0f);
        break;
    case 5:
        local_2 = sub_09DCB(30.0f);
        break;
    case 6:
        local_2 = sub_09DCB(30.0f);
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    }
    sub_09BF9(local_2);
    end;
}

event_53(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(120);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 1031;
    g_likedKind3 = 1000;
    g_likedKind4 = 1024;
    g_dislikedKind1 = 1027;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    sub_09B93();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_09DCB(180.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_09DCB(180.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_09DCB(30.0f);
        break;
    case 3:
        g_preferredDistance = 0;
        local_2 = sub_09DCB(1.0f);
        break;
    case 4:
        local_2 = sub_09DCB(5.0f);
        break;
    case 5:
        local_2 = sub_09DCB(5.0f);
        break;
    case 6:
        local_2 = sub_09DCB(5.0f);
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_09BF9(local_2);
    end;
}

event_54(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1027;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1005;
    g_dislikedKind2 = 1029;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_09DCB(180.0f);
        break;
    case 1:
        local_2 = sub_09DCB(180.0f);
        break;
    case 2:
        local_2 = sub_09DCB(180.0f);
        break;
    case 3:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(20.0f);
        }
        break;
    case 4:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    case 5:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(180.0f);
        }
        break;
    }
    sub_09BF9(local_2);
    end;
}

event_55(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(130);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 1000;
    g_likedKind3 = 1029;
    g_likedKind4 = 0;
    g_dislikedKind1 = 0;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    sub_09B93();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_09DCB(180.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_09DCB(45.0f);
        break;
    case 2:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 3:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 4:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 5:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_09BF9(local_2);
    end;
}

event_56(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.99f + RandomFloat() * 0);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1007;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1005;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 0;
    sub_09B93();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_09DCB(180.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_09DCB(45.0f);
        break;
    case 2:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(10.0f);
        }
        break;
    case 3:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 4:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 5:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_09BF9(local_2);
    end;
}

event_57(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(120);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1031;
    g_likedKind2 = 1000;
    g_likedKind3 = 1200;
    g_likedKind4 = 0;
    g_dislikedKind1 = 0;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 20.0f;
        local_2 = sub_09DCB(60.0f);
        break;
    case 1:
        local_2 = sub_09DCB(45.0f);
        break;
    case 2:
        local_2 = sub_09DCB(45.0f);
        break;
    case 3:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 4:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 5:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(20.0f);
        }
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(20.0f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(20.0f);
        }
        break;
    }
    sub_09BF9(local_2);
    end;
}

event_58(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.97f + RandomFloat() * 0.02f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 1000;
    g_likedKind3 = 1029;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1024;
    g_dislikedKind2 = 1027;
    g_preferredDistance = 0;
    sub_09B93();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_09DCB(90.0f);
        break;
    case 1:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(20.0f);
        }
        break;
    case 2:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(45.0f);
        }
        break;
    case 3:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 4:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 5:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_09BF9(local_2);
    end;
}

event_59(arg0, arg1) {
    var local_2, local_3;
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
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_09DCB(45.0f);
        break;
    case 1:
        local_2 = sub_09DCB(30.0f);
        break;
    case 2:
        local_2 = sub_09DCB(30.0f);
        break;
    case 3:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(20.0f);
        }
        break;
    case 4:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(10.0f);
        }
        break;
    case 5:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(180.0f);
        }
        break;
    }
    sub_09BF9(local_2);
    end;
}

sub_0CB97() {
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
                    local_5 = 44139;
                    break;
                case 1:
                    local_5 = 44139;
                    break;
                case 2:
                    local_5 = 45947;
                    break;
                case 3:
                    local_5 = 46313;
                    break;
                case 4:
                    local_5 = 43728;
                    break;
                case 5:
                    local_5 = 44139;
                    break;
                case 6:
                    local_5 = 46313;
                    break;
                case 7:
                    local_5 = 46313;
                    break;
                case 8:
                    local_5 = 43728;
                    break;
                case 9:
                    local_5 = 43728;
                    break;
                case 10:
                    local_5 = 44139;
                    break;
                case 11:
                    local_5 = 44139;
                    break;
                case 12:
                    local_5 = 43728;
                    break;
                case 13:
                    local_5 = 43728;
                    break;
                case 14:
                    local_5 = 44139;
                    break;
                case 15:
                    local_5 = 46313;
                    break;
                case 16:
                    local_5 = 44139;
                    break;
                case 17:
                    local_5 = 43728;
                    break;
                case 18:
                    local_5 = 44139;
                    break;
                case 19:
                    local_5 = 43728;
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
                    local_5 = 47924;
                    break;
                case 1:
                    local_5 = 44829;
                    break;
                case 2:
                    local_5 = 46644;
                    break;
                case 3:
                    local_5 = 46644;
                    break;
                case 4:
                    local_5 = 44829;
                    break;
                case 5:
                    local_5 = 44829;
                    break;
                case 6:
                    local_5 = 46644;
                    break;
                case 7:
                    local_5 = 47924;
                    break;
                case 8:
                    local_5 = 44829;
                    break;
                case 9:
                    local_5 = 44829;
                    break;
                case 10:
                    local_5 = 46644;
                    break;
                case 11:
                    local_5 = 46644;
                    break;
                case 12:
                    local_5 = 44829;
                    break;
                case 13:
                    local_5 = 44829;
                    break;
                case 14:
                    local_5 = 46644;
                    break;
                case 15:
                    local_5 = 46644;
                    break;
                case 16:
                    local_5 = 47924;
                    break;
                case 17:
                    local_5 = 46644;
                    break;
                case 18:
                    local_5 = 47924;
                    break;
                case 19:
                    local_5 = 46644;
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
                    local_5 = 48990;
                    break;
                case 1:
                    local_5 = 48990;
                    break;
                case 2:
                    local_5 = 49311;
                    break;
                case 3:
                    local_5 = 48268;
                    break;
                case 4:
                    local_5 = 48990;
                    break;
                case 5:
                    local_5 = 49311;
                    break;
                case 6:
                    local_5 = 48268;
                    break;
                case 7:
                    local_5 = 49311;
                    break;
                case 8:
                    local_5 = 48990;
                    break;
                case 9:
                    local_5 = 49311;
                    break;
                case 10:
                    local_5 = 48990;
                    break;
                case 11:
                    local_5 = 48268;
                    break;
                case 12:
                    local_5 = 49311;
                    break;
                case 13:
                    local_5 = 48268;
                    break;
                case 14:
                    local_5 = 48990;
                    break;
                case 15:
                    local_5 = 48990;
                    break;
                case 16:
                    local_5 = 48268;
                    break;
                case 17:
                    local_5 = 48990;
                    break;
                case 18:
                    local_5 = 48268;
                    break;
                case 19:
                    local_5 = 49311;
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
                    local_5 = 45233;
                    break;
                case 1:
                    local_5 = 45233;
                    break;
                case 2:
                    local_5 = 46644;
                    break;
                case 3:
                    local_5 = 49641;
                    break;
                case 4:
                    local_5 = 46644;
                    break;
                case 5:
                    local_5 = 45233;
                    break;
                case 6:
                    local_5 = 46644;
                    break;
                case 7:
                    local_5 = 49641;
                    break;
                case 8:
                    local_5 = 46644;
                    break;
                case 9:
                    local_5 = 45233;
                    break;
                case 10:
                    local_5 = 49641;
                    break;
                case 11:
                    local_5 = 46644;
                    break;
                case 12:
                    local_5 = 45233;
                    break;
                case 13:
                    local_5 = 46644;
                    break;
                case 14:
                    local_5 = 49641;
                    break;
                case 15:
                    local_5 = 49641;
                    break;
                case 16:
                    local_5 = 46644;
                    break;
                case 17:
                    local_5 = 49641;
                    break;
                case 18:
                    local_5 = 45233;
                    break;
                case 19:
                    local_5 = 46644;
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
                    local_5 = 44477;
                    break;
                case 1:
                    local_5 = 44477;
                    break;
                case 2:
                    local_5 = 50323;
                    break;
                case 3:
                    local_5 = 44477;
                    break;
                case 4:
                    local_5 = 50323;
                    break;
                case 5:
                    local_5 = 44477;
                    break;
                case 6:
                    local_5 = 44477;
                    break;
                case 7:
                    local_5 = 44477;
                    break;
                case 8:
                    local_5 = 50698;
                    break;
                case 9:
                    local_5 = 50323;
                    break;
                case 10:
                    local_5 = 44477;
                    break;
                case 11:
                    local_5 = 44477;
                    break;
                case 12:
                    local_5 = 50698;
                    break;
                case 13:
                    local_5 = 44477;
                    break;
                case 14:
                    local_5 = 50323;
                    break;
                case 15:
                    local_5 = 50323;
                    break;
                case 16:
                    local_5 = 51072;
                    break;
                case 17:
                    local_5 = 50323;
                    break;
                case 18:
                    local_5 = 50323;
                    break;
                case 19:
                    local_5 = 51072;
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
                    local_5 = 44477;
                    break;
                case 1:
                    local_5 = 44477;
                    break;
                case 2:
                    local_5 = 46313;
                    break;
                case 3:
                    local_5 = 46313;
                    break;
                case 4:
                    local_5 = 44477;
                    break;
                case 5:
                    local_5 = 44477;
                    break;
                case 6:
                    local_5 = 46313;
                    break;
                case 7:
                    local_5 = 51410;
                    break;
                case 8:
                    local_5 = 51410;
                    break;
                case 9:
                    local_5 = 46313;
                    break;
                case 10:
                    local_5 = 44477;
                    break;
                case 11:
                    local_5 = 46313;
                    break;
                case 12:
                    local_5 = 51410;
                    break;
                case 13:
                    local_5 = 51410;
                    break;
                case 14:
                    local_5 = 44477;
                    break;
                case 15:
                    local_5 = 46313;
                    break;
                case 16:
                    local_5 = 51410;
                    break;
                case 17:
                    local_5 = 51410;
                    break;
                case 18:
                    local_5 = 44477;
                    break;
                case 19:
                    local_5 = 51410;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    }
    return;
}
