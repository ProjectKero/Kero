// space3.db: 63 events, 44 subroutines (tools/kerovm_decompile.py)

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

sub_00B29(arg0) {
    var local_2, local_3;
    local_3 = AllocActor(5, arg0, -1);
    if (local_3) {
        SetActorFlags(local_3, ACTOR_FLAG_DYNAMIC);
        ClearActorFlags(local_3, ACTOR_FLAG_HIDDEN);
        AllocTaskAndApplyExtendedSpawnFields2(local_3, 0, 10, 31, GetActor(631));
        SetChannelBitField0x102(local_3, 0, 2);
    }
    local_2 = local_3;
    return local_2;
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

sub_0168B(arg0) {
    SetActorExtraDataByteField0x23AndSubState(arg0, 2);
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
            sub_05458();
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

sub_02A99(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = UpdateLevelTallySoundAndCounter(10, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 1.0f, 0);
    SetActorPos(local_4, 0, 2.0f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_02B4B(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = UpdateLevelTallySoundAndCounter(38, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 3.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_02CAF(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = UpdateLevelTallySoundAndCounter(30, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 1.5f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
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
        SetActorPos(local_3, 44.52f, 0, 4.57f);
        if (local_4) {
            SetActorPos(local_4, 44.52f, 0, 4.57f);
        }
        if (local_5) {
            SetActorPos(local_5, 44.52f, 0, 4.57f);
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
        SetActorPos(local_3, 0.52f, -1.0f, 29.97f);
        if (local_4) {
            SetActorPos(local_4, 0.52f, -1.0f, 29.97f);
        }
        if (local_5) {
            SetActorPos(local_5, 0.52f, -1.0f, 29.97f);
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
        SetActorPos(local_3, 45.0f, 7.0f, 69.27f);
        if (local_4) {
            SetActorPos(local_4, 45.0f, 7.0f, 69.27f);
        }
        if (local_5) {
            SetActorPos(local_5, 45.0f, 7.0f, 69.27f);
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

sub_05458() {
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
        AxisAngleToSceneRotation(-0.75f, -0.658f, -0.053f, 0.307f);
        SetVecXYZ(43.75f, 0.9f, 1.08f);
        FaceToward(local_7, 43.75f, 0.9f, 1.08f);
        if (local_11) {
            FaceToward(local_11, 43.75f, 0.9f, 1.08f);
        }
        if (local_12) {
            FaceToward(local_12, 43.75f, 0.9f, 1.08f);
        }
        break;
    case 2:
        AxisAngleToSceneRotation(-0.15f, -0.984f, 0.087f, 1.37f);
        SetVecXYZ(-2.96f, -0.14f, 29.21f);
        FaceToward(local_7, -2.96f, -0.14f, 29.21f);
        if (local_11) {
            FaceToward(local_11, -2.96f, -0.14f, 29.21f);
        }
        if (local_12) {
            FaceToward(local_12, -2.96f, -0.14f, 29.21f);
        }
        break;
    case 3:
        AxisAngleToSceneRotation(-0.001f, 0.992f, -0.122f, 2.947f);
        SetVecXYZ(45.47f, 7.73f, 71.87f);
        FaceToward(local_7, 45.47f, 7.73f, 71.87f);
        if (local_11) {
            FaceToward(local_11, 45.47f, 7.73f, 71.87f);
        }
        if (local_12) {
            FaceToward(local_12, 45.47f, 7.73f, 71.87f);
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
    case 7:
        sub_02A99(0, 0);
        break;
    }
    end;
}

event_2(arg0, arg1) {
    var local_2, local_4, local_5, local_6;
    local_2 = ActiveFrog();
    local_4 = GetActor(50);
    local_5 = GetActivePlayer();
    local_6 = PlayMode();
    switch (arg1) {
    case 0:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(0);
        AxisAngleToSceneRotation(0, 1.0f, 0, 3.26f);
        SetVecXYZ(39.51f, 0.87f, 44.67f);
        SetCameraFollowTarget(GetActor(100), 0.2f);
        RefreshCameraLookAt();
        break;
    case 1:
        Wait(150);
        StartCameraTransition(2.0f, 39.51f, 0.87f, 44.67f, 40.0f, 9.0f, 39.0f);
        break;
    case 2:
        CopySceneSlotView(2, 1);
        ActivateView(2);
        AxisAngleToSceneRotation(0.08f, 0.95f, -0.3f, 3.6f);
        SetVecXYZ(36.5f, 11.91f, 46.27f);
        SetCameraFollowTarget(GetActor(100), 6.0f);
        RefreshCameraLookAt();
        break;
    case 3:
        SetCameraMode(1);
        SetCameraFollowTarget(local_2, 0);
        break;
    case 4:
        sub_02CAF(arg0, 0);
        ArraySlotField0x94(local_5, 4);
        break;
    case 5:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(0);
        AxisAngleToSceneRotation(0, 1.0f, 0, 3.7799f);
        SetVecXYZ(22.51f, 11.585f, 67.5934f);
        RefreshCameraLookAt();
        ToggleGameSystemFlag0x400(1);
        break;
    case 6:
        sub_02CAF(arg0, 1);
        if (GetSlotByteField0x84(local_5) != 7) {
            SetSlotByteField0x70(6);
        }
        sub_00B83(GetActor(50), 1, GetActor(289), GetActor(290));
        break;
    case 7:
        ClearActorFlags(GetActor(251), ACTOR_FLAG_HIDDEN);
        SpawnMarkerDecalSlot(GetActor(251), 2.0f);
        Wait(15);
        SetActorExtraDataFlag0x2At0x21(arg0);
        ToggleGameSystemFlag0x400(0);
        ActivateView(0);
        RefreshCameraLookAt();
        if (local_6 == 0 || local_6 == 1) {
            UnlockBottleCap(33);
        }
        Wait(15);
        ClearActorFlags(GetActor(80), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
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
    local_2 = ActiveFrog();
    switch (arg1) {
    case 0:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(0);
        AxisAngleToSceneRotation(-0.42f, -0.9f, 0.09f, 0.84f);
        SetVecXYZ(53.65f, 8.4f, 33.0f);
        SetCameraFollowTarget(arg0, 0);
        RefreshCameraLookAt();
        break;
    case 1:
        Wait(60);
        StartCameraTransition(1.5f, 53.65f, 8.4f, 33.0f, 11.0f, 12.0f, 50.0f);
        Wait(15);
        break;
    case 2:
        CopySceneSlotView(0, 2);
        ActivateView(0);
        SetCameraMode(0);
        AxisAngleToSceneRotation(-0.42f, -0.9f, 0.09f, 0.84f);
        SetVecXYZ(53.65f, 8.4f, 33.0f);
        SetCameraFollowTarget(arg0, 0);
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
        sub_01915(2);
        break;
    }
    end;
}

event_5(arg0, arg1) {
    var local_2;
    local_2 = ActiveFrog();
    switch (arg1) {
    case 0:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        AxisAngleToSceneRotation(-0.49f, -0.87f, 0.1f, 0.64f);
        AxisAngleToSceneRotation(-0.55345f, 0.77112f, -0.31477f, 0.87741f);
        SetVecXYZ(12.8f, 15.9f, 41.23f);
        SetCameraMode(0);
        SetCameraFollowTarget(arg0, 0);
        RefreshCameraLookAt();
        break;
    case 1:
        Wait(60);
        StartCameraTransition(1.5f, 12.8f, 15.9f, 41.23f, 60.0f, 5.0f, 40.0f);
        Wait(15);
        break;
    case 5:
        sub_01108(arg0, 1);
        break;
    case 2:
        CopySceneSlotView(0, 2);
        ActivateView(0);
        SetCameraMode(0);
        AxisAngleToSceneRotation(-0.55345f, 0.77112f, -0.31477f, 0.87741f);
        SetVecXYZ(12.8f, 15.9f, 41.23f);
        SetCameraFollowTarget(arg0, 0);
        RefreshCameraLookAt();
        break;
    case 3:
        Wait(25);
        SetCameraMode(1);
        SetCameraFollowTarget(local_2, 0);
        sub_02D08(arg0, 0);
        SetSlotByteField0x70(4);
        break;
    case 4:
        sub_01915(3);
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

event_7(arg0, arg1) {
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

event_8(arg0, arg1) {
    HitSnake(GetActor(185));
    end;
}

event_9(arg0, arg1) {
    HitSnake(GetActor(186));
    end;
}

event_10(arg0, arg1) {
    HitSnake(GetActor(187));
    end;
}

event_11(arg0, arg1) {
    HitSnake(GetActor(199));
    end;
}

event_12(arg0, arg1) {
    HitSnake(GetActor(270));
    end;
}

event_13(arg0, arg1) {
    HitSnake(GetActor(285));
    end;
}

event_14(arg0, arg1) {
    HitSnake(GetActor(286));
    end;
}

event_15(arg0, arg1) {
    var local_2;
    local_2 = ActorField0x1ABits(arg0);
    SetSharedFloatField0x8(8.0f);
    SetSharedFloatField0x4(0);
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        if (local_2 == 220) {
            SetCameraMode(4);
            SetVecXYZ(45.0f, 5.0f, 31.0f);
        } else if (local_2 == 213) {
            SetCameraMode(4);
            SetVecXYZ(34.5f, 6.0f, 45.5f);
        } else {
            SetCameraMode(11);
            SetCornerShotBase(arg0);
            SetCornerShotCorner(-1);
        }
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
        sub_02B4B(arg0, 0);
        Wait(15);
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(81));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(82));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(83));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(84));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(85));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(86));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(88));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(89));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(91));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(92));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(93));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(94));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(95));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(96));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(97));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(98));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(99));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(155));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(156));
        Wait(30);
        break;
    case 6:
        sub_02B4B(arg0, 1);
        Wait(15);
        SetActorFlags(GetActor(81), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(82), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(83), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(84), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(85), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(86), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(88), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(89), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(91), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(92), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(93), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(94), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(95), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(96), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(97), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(98), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(99), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(155), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(156), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        Wait(30);
        break;
    }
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
    TryPickUpItem(GetActor(202), ActiveFrog());
    end;
}

event_18(arg0, arg1) {
    TryPickUpItem(GetActor(203), ActiveFrog());
    end;
}

event_19(arg0, arg1) {
    TryPickUpItem(GetActor(204), ActiveFrog());
    end;
}

event_20(arg0, arg1) {
    TryPickUpItem(GetActor(205), ActiveFrog());
    end;
}

event_21(arg0, arg1) {
    TryPickUpItem(GetActor(206), ActiveFrog());
    end;
}

event_22(arg0, arg1) {
    TryPickUpItem(GetActor(207), ActiveFrog());
    end;
}

event_23(arg0, arg1) {
    TryPickUpItem(GetActor(208), ActiveFrog());
    end;
}

event_24(arg0, arg1) {
    TryPickUpItem(GetActor(209), ActiveFrog());
    end;
}

event_25(arg0, arg1) {
    TryPickUpItem(GetActor(210), ActiveFrog());
    end;
}

event_26(arg0, arg1) {
    TryPickUpItem(GetActor(211), ActiveFrog());
    end;
}

event_27(arg0, arg1) {
    TryPickUpItem(GetActor(212), ActiveFrog());
    end;
}

event_28(arg0, arg1) {
    TryPickUpItem(GetActor(213), ActiveFrog());
    end;
}

event_29(arg0, arg1) {
    TryPickUpItem(GetActor(214), ActiveFrog());
    end;
}

event_30(arg0, arg1) {
    TryPickUpItem(GetActor(215), ActiveFrog());
    end;
}

event_31(arg0, arg1) {
    TryPickUpItem(GetActor(216), ActiveFrog());
    end;
}

event_32(arg0, arg1) {
    TryPickUpItem(GetActor(217), ActiveFrog());
    end;
}

event_33(arg0, arg1) {
    TryPickUpItem(GetActor(218), ActiveFrog());
    end;
}

event_34(arg0, arg1) {
    TryPickUpItem(GetActor(219), ActiveFrog());
    end;
}

event_35(arg0, arg1) {
    TryPickUpItem(GetActor(220), ActiveFrog());
    end;
}

event_36(arg0, arg1) {
    var local_4, local_5, local_6, local_7, local_8;
    if (CheckMusicEnabled()) {
        DispatchOneArgByFlag1(12, 1);
    }
    SetLevelDataField0x85F8(69);
    sub_02185();
    SetSkyDomePosition(40.0f, 0, 38.0f);
    QueueActorSpawnB(GetActor(10), 70);
    QueueActorSpawnB(GetActor(11), 70);
    QueueActorSpawnB(GetActor(12), 70);
    QueueActorSpawnB(GetActor(13), 70);
    QueueActorSpawnB(GetActor(14), 70);
    QueueActorSpawnB(GetActor(15), 70);
    QueueActorSpawnB(GetActor(16), 70);
    sub_0B800();
    local_7 = InitSwitch(100, 50, 51, 66);
    local_8 = sub_00B29(local_7);
    SetActorExtraDataIntField0x74(local_7, local_8);
    SetActorExtraDataFields0x22And0x60(local_7, 225, 2.5f);
    SetActorFlags(GetActor(251), ACTOR_FLAG_HIDDEN);
    sub_0163F(52, 55);
    InitBlackHolePair(58, 59, 60, 61, 62, 63);
    SetBlackHoleLaunchSpeed(GetActor(58), 2.15f);
    SetBlackHoleLaunchSpeed(GetActor(61), 1.0f);
    InitSlimy(GetActor(75), 61, 26032);
    InitSlimy(GetActor(76), 61, 26619);
    SetActorExtraDataFloatField0x78(GetActor(75), 3.1f);
    SetActorExtraDataFloatField0x78(GetActor(76), 3.1f);
    SetSlimyLaunchParams(GetActor(75), 34.5f, 35.0f, 3.0f, 60.0f, 0, 0, 0);
    SetSlimyLaunchParams(GetActor(76), 49.0f, 42.0f, 2.9f, 60.0f, 0, 0, 0);
    InitActorCode1F(GetActor(80), 100);
    SetActorFlags(GetActor(80), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    InitActorCode1F(GetActor(81), 100);
    InitActorCode1F(GetActor(82), 100);
    InitActorCode1F(GetActor(83), 100);
    InitActorCode1F(GetActor(84), 100);
    InitActorCode1F(GetActor(85), 100);
    InitActorCode1F(GetActor(86), 100);
    InitActorCode1F(GetActor(88), 100);
    InitActorCode1F(GetActor(89), 100);
    InitActorCode1F(GetActor(91), 100);
    InitActorCode1F(GetActor(92), 100);
    InitActorCode1F(GetActor(93), 100);
    InitActorCode1F(GetActor(94), 100);
    InitActorCode1F(GetActor(95), 100);
    InitActorCode1F(GetActor(96), 100);
    InitActorCode1F(GetActor(97), 100);
    InitActorCode1F(GetActor(98), 100);
    InitActorCode1F(GetActor(99), 100);
    InitActorCode1F(GetActor(155), 100);
    InitActorCode1F(GetActor(156), 100);
    SetActorExtraDataBitFlag0x1F(GetActor(81));
    SetActorExtraDataBitFlag0x1F(GetActor(82));
    SetActorExtraDataBitFlag0x1F(GetActor(83));
    SetActorExtraDataBitFlag0x1F(GetActor(84));
    SetActorExtraDataBitFlag0x1F(GetActor(85));
    SetActorExtraDataBitFlag0x1F(GetActor(86));
    SetActorExtraDataBitFlag0x1F(GetActor(88));
    SetActorExtraDataBitFlag0x1F(GetActor(89));
    SetActorExtraDataBitFlag0x1F(GetActor(91));
    SetActorExtraDataBitFlag0x1F(GetActor(92));
    SetActorExtraDataBitFlag0x1F(GetActor(93));
    SetActorExtraDataBitFlag0x1F(GetActor(94));
    SetActorExtraDataBitFlag0x1F(GetActor(95));
    SetActorExtraDataBitFlag0x1F(GetActor(96));
    SetActorExtraDataBitFlag0x1F(GetActor(97));
    SetActorExtraDataBitFlag0x1F(GetActor(98));
    SetActorExtraDataBitFlag0x1F(GetActor(99));
    SetActorExtraDataBitFlag0x1F(GetActor(155));
    SetActorExtraDataBitFlag0x1F(GetActor(156));
    SetActorFlags(GetActor(81), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(82), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(83), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(84), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(85), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(86), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(88), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(89), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(91), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(92), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(93), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(94), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(95), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(96), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(97), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(98), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(99), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(155), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(156), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    InitActorCode1F(GetActor(87), 200);
    InitActorCode1F(GetActor(106), 10);
    InitActorCode1F(GetActor(107), 100);
    InitActorCode1F(GetActor(108), 100);
    InitActorCode1F(GetActor(109), 10);
    InitActorCode1F(GetActor(110), 100);
    InitActorCode1F(GetActor(111), 100);
    InitActorCode1F(GetActor(112), 10);
    InitActorCode1F(GetActor(113), 50);
    InitActorCode1F(GetActor(114), 50);
    InitActorCode1F(GetActor(115), 50);
    InitActorCode1F(GetActor(116), 50);
    InitActorCode1F(GetActor(117), 50);
    InitActorCode1F(GetActor(118), 50);
    InitActorCode1F(GetActor(119), 50);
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
    InitActorCode1F(GetActor(130), 50);
    InitActorCode1F(GetActor(131), 50);
    InitActorCode1F(GetActor(132), 50);
    InitActorCode1F(GetActor(133), 50);
    InitActorCode1F(GetActor(134), 50);
    InitActorCode1F(GetActor(135), 50);
    InitActorCode1F(GetActor(136), 50);
    InitActorCode1F(GetActor(159), 50);
    InitActorCode1F(GetActor(160), 50);
    InitActorCode1F(GetActor(161), 50);
    InitActorCode1F(GetActor(162), 50);
    InitActorCode1F(GetActor(163), 50);
    InitActorCode1F(GetActor(164), 50);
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
    InitActorCode1F(GetActor(178), 50);
    InitActorCode1F(GetActor(179), 50);
    InitActorCode1F(GetActor(256), 50);
    InitActorCode1F(GetActor(257), 50);
    InitActorCode1F(GetActor(258), 50);
    InitActorCode1F(GetActor(259), 50);
    InitActorCode1F(GetActor(77), 100);
    InitActorCode1F(GetActor(78), 100);
    InitActorCode1F(GetActor(79), 100);
    SetActorFlags(GetActor(77), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(78), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(79), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    local_5 = AimZone();
    local_6 = StartZone();
    if (local_5 == 1 && local_6 == 2 || local_5 == 2 && local_6 == 1) {
        ClearActorFlags(GetActor(79), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    } else if (local_5 == 1 && local_6 == 3 || local_5 == 3 && local_6 == 1) {
        ClearActorFlags(GetActor(78), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    } else if (local_5 == 2 && local_6 == 3 || local_5 == 3 && local_6 == 2) {
        ClearActorFlags(GetActor(77), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    }
    ConfigureActorFromCtx(GetActor(68), 1.7f, 5.0f, 0.25f);
    ConfigureActorFromCtx(GetActor(69), 1.7f, 5.0f, 0.25f);
    InitActorCollisionShapeAndLevelExitCallback(137, 2.0f + 0.05f, 4.2f);
    InitActorCollisionShapeAndLevelExitCallback(138, 2.0f + 0.05f, 3.7f);
    InitActorCollisionShapeAndLevelExitCallback(139, 2.0f + 0.05f, 3.9f);
    InitActorCollisionShapeAndLevelExitCallback(140, 2.0f + 0.05f, 4.0f);
    InitActorCollisionShapeAndLevelExitCallback(141, 2.0f + 0.05f, 4.0f);
    InitActorCollisionShapeAndLevelExitCallback(142, 2.0f + 0.05f, 3.9f);
    InitActorCollisionShapeAndLevelExitCallback(143, 1.5f + 0.05f, 3.2f);
    InitActorCollisionShapeAndLevelExitCallback(144, 2.0f + 0.05f, 3.5f);
    InitActorCollisionShapeAndLevelExitCallback(145, 2.0f + 0.05f, 4.1f);
    InitActorCollisionShapeAndLevelExitCallback(154, 1.5f + 0.05f, 3.2f);
    InitActorCollisionShapeAndLevelExitCallback(157, 2.0f + 0.05f, 4.1f);
    InitActorCollisionShapeAndLevelExitCallback(158, 1.5f + 0.05f, 4.0f);
    InitActorCollisionShapeAndLevelExitCallback(191, 1.5f + 0.05f, 4.0f);
    InitActorCollisionShapeAndLevelExitCallback(192, 2.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(193, 1.5f + 0.05f, 4.2f);
    local_4 = Random() % 2 + 1;
    LoadPickedActors(64, local_4);
    if (local_4 == 1) {
        SetActorFlags(GetActor(65), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    }
    PushCandidateActor(GetActor(140));
    PushCandidateActor(GetActor(141));
    PushCandidateActor(GetActor(192));
    PushCandidateActor(GetActor(193));
    PlaceActorsAtRandomCandidates(local_4);
    sub_030A3();
    SpawnGimmickModels();
    InitMysterySpace(146, 240, 2.0f);
    InitMysterySpace(147, 241, 1.0f);
    InitMysterySpace(148, 242, 2.0f);
    InitMysterySpace(149, 243, 2.0f);
    InitMysterySpace(150, 244, 2.0f);
    InitMysterySpace(151, 245, 2.0f);
    InitMysterySpace(152, 246, 2.0f);
    InitMysterySpace(153, 247, 2.0f);
    InitMysterySpace(194, 248, 2.0f);
    InitMysterySpace(195, 249, 2.0f);
    InitMysterySpace(196, 250, 2.0f);
    InitMysterySpace(277, 278, 2.0f);
    sub_0073E();
    sub_0168B(GetActor(146));
    sub_0168B(GetActor(147));
    sub_0168B(GetActor(148));
    sub_0168B(GetActor(149));
    sub_0168B(GetActor(150));
    sub_0168B(GetActor(151));
    sub_0168B(GetActor(152));
    sub_0168B(GetActor(153));
    sub_0168B(GetActor(194));
    sub_0168B(GetActor(195));
    sub_0168B(GetActor(196));
    sub_0168B(GetActor(277));
    SetActorFlags(GetActor(188), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(189), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(190), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(200), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(271), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(287), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(288), ACTOR_FLAG_TRIGGER_STANDING);
    InitSnake(GetActor(182), GetActor(185), 27919, 40.0f, 45.0f);
    InitSnake(GetActor(183), GetActor(186), 27919, 40.5f, 61.5f);
    InitSnake(GetActor(184), GetActor(187), 27919, 43.0f, 58.0f);
    InitSnake(GetActor(198), GetActor(199), 27919, 45.0f, 39.0f);
    InitSnake(GetActor(269), GetActor(270), 27919, 59.0f, 30.0f);
    InitSnake(GetActor(283), GetActor(285), 27919, 49.0f, 30.5f);
    InitSnake(GetActor(284), GetActor(286), 27919, 27.5f, 40.0f);
    SetActorExtraDataFloatFields0x3CAnd0x40(GetActor(185), 1.3f, -45.0f);
    SetActorExtraDataFloatFields0x3CAnd0x40(GetActor(186), 1.7f, -45.0f);
    SetActorExtraDataFloatFields0x3CAnd0x40(GetActor(187), 1.9f, -45.0f);
    SetActorExtraDataFloatFields0x3CAnd0x40(GetActor(199), 1.5f, -45.0f);
    SetActorExtraDataFloatFields0x3CAnd0x40(GetActor(270), 1.9f, -45.0f);
    SetActorExtraDataFloatFields0x3CAnd0x40(GetActor(285), 1.9f, -45.0f);
    SetActorExtraDataFloatFields0x3CAnd0x40(GetActor(286), 1.5f, -45.0f);
    ResetLinkedActorList(GetActor(201), GetActor(202), GetActor(221), GetActor(202));
    InitActorCode37Link(GetActor(221), GetActor(202));
    InitActorCode37Link(GetActor(222), GetActor(203));
    InitActorCode37Link(GetActor(223), GetActor(204));
    InitActorCode37Link(GetActor(224), GetActor(205));
    InitActorCode37Link(GetActor(225), GetActor(206));
    InitActorCode37Link(GetActor(226), GetActor(207));
    InitActorCode37Link(GetActor(227), GetActor(208));
    InitActorCode37Link(GetActor(228), GetActor(209));
    InitActorCode37Link(GetActor(229), GetActor(210));
    InitActorCode37Link(GetActor(230), GetActor(211));
    InitActorCode37Link(GetActor(231), GetActor(212));
    InitActorCode37Link(GetActor(232), GetActor(213));
    InitActorCode37Link(GetActor(233), GetActor(214));
    InitActorCode37Link(GetActor(234), GetActor(215));
    InitActorCode37Link(GetActor(235), GetActor(216));
    InitActorCode37Link(GetActor(236), GetActor(217));
    InitActorCode37Link(GetActor(237), GetActor(218));
    InitActorCode37Link(GetActor(238), GetActor(219));
    InitActorCode37Link(GetActor(239), GetActor(220));
    sub_011D4(272);
    InitFly(273, 0, 0);
    sub_011D4(275);
    sub_011D4(276);
    sub_011D4(279);
    sub_011D4(280);
    sub_011D4(281);
    sub_011D4(282);
    end;
}

sub_086B5() {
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

sub_0871B(arg0) {
    var local_2, local_3, local_4;
    if (arg0 >= 0) {
        SetCpuAimPoint(arg0);
        local_2 = ReadSearchTableWord(arg0, 0);
        local_3 = ReadSearchTableWord(arg0, 1);
        local_4 = ReadSearchTableWord(arg0, 2);
        AimAt(local_2, local_3, local_4);
        sub_08D86();
    } else {
        AimAtAimTarget();
        SetCpuAimPoint(-1);
        sub_092BE();
    }
    EndCpuAim();
    return;
}

sub_08786(arg0) {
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

sub_087D9(arg0) {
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

sub_088A3(arg0) {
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

sub_088ED(arg0) {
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
                if (!(!sub_08786(local_7))) {
                    local_6 = AimDistanceXZ();
                    if (local_5 >= local_6 && sub_08CB6()) {
                        local_7 = sub_088A3(local_6) + sub_087D9(local_7);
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

sub_089E5(arg0) {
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
                    if (sub_08CB6()) {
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

sub_08B64(arg0) {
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

sub_08C30() {
    var local_2, local_3, local_4;
    local_3 = ShotRange();
    local_4 = TargetDistanceXZ();
    if (local_3 > local_4) {
        if (local_4 * 0.5f > LandingDistanceXZ()) {
            sub_092BE();
            g_landingDistance = LandingDistanceXZ();
            if (local_4 * 0.5f < g_landingDistance) {
                if (sub_08D86()) {
                    return 1;
                }
            }
        } else {
            local_2 = sub_08D86();
        }
    } else {
        local_2 = 0;
    }
    return local_2;
}

sub_08CB6() {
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
        sub_090F7();
        local_3 = sub_08FA2();
    }
    SetShotAngle(local_5);
    SetShotSpeed(local_6);
    local_2 = local_3;
    return local_2;
}

sub_08D86() {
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
        sub_090F7();
        sub_08E1D();
        sub_091B8();
        CloseEventMessageWidget();
    }
    CloseEventMessageWidget();
    return;
}

sub_08E1D() {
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
        sub_090CF(g_landingDistance);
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
            sub_09248();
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

sub_090CF(arg0) {
    var local_2;
    local_2 = LandingToAimAngle();
    if (fabsf(local_2) >= 0.5f) {
        TurnAim(local_2);
    }
    return;
}

sub_090F7() {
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

sub_091B8() {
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

sub_09248() {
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

sub_092BE() {
    var local_2, local_3, local_4, local_5;
    g_aimDistance = AimDistanceXZ();
    g_landingDistance = LandingDistanceXZ();
    local_2 = g_landingDistance;
    local_4 = ShotAngle();
    do {
        local_3 = local_2;
        local_5 = local_4;
        local_4 = AddShotAngle(-1.0f);
        sub_090CF(local_2);
        SimulateShot();
        local_2 = LandingDistanceXZ();
    } while (local_2 > local_3 && local_2 < g_aimDistance);
    SetShotAngle(local_5);
    return;
}

event_37(arg0, arg1) {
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
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_08C30()) {
            local_2 = sub_088ED(10.0f);
        }
        break;
    case 1:
        if (!sub_08C30()) {
            local_2 = sub_088ED(10.0f);
        }
        break;
    case 2:
        if (!sub_08C30()) {
            local_2 = sub_088ED(10.0f);
        }
        break;
    case 3:
        if (!sub_08C30()) {
            local_2 = sub_088ED(10.0f);
        }
        break;
    case 4:
        if (!sub_08C30()) {
            local_2 = sub_088ED(10.0f);
        }
        break;
    case 5:
        if (!sub_08C30()) {
            local_2 = sub_088ED(10.0f);
        }
        break;
    case 6:
        if (!sub_08C30()) {
            local_2 = sub_08B64(10.0f);
        }
        break;
    case 7:
        if (!sub_08C30()) {
            local_2 = sub_08B64(10.0f);
        }
        break;
    }
    sub_0871B(1 | HI);
    end;
}

event_38(arg0, arg1) {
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
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_08C30()) {
            local_2 = sub_088ED(10.0f);
        }
        break;
    case 1:
        if (!sub_08C30()) {
            local_2 = sub_088ED(10.0f);
        }
        break;
    case 2:
        if (!sub_08C30()) {
            local_2 = sub_088ED(10.0f);
        }
        break;
    case 3:
        if (!sub_08C30()) {
            local_2 = sub_088ED(10.0f);
        }
        break;
    case 4:
        if (!sub_08C30()) {
            local_2 = sub_088ED(10.0f);
        }
        break;
    case 5:
        if (!sub_08C30()) {
            local_2 = sub_088ED(10.0f);
        }
        break;
    case 6:
        if (!sub_08C30()) {
            local_2 = sub_08B64(10.0f);
        }
        break;
    case 7:
        if (!sub_08C30()) {
            local_2 = sub_08B64(10.0f);
        }
        break;
    }
    sub_0871B(1 | HI);
    end;
}

event_39(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.94f + RandomFloat() * 0);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 1015;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 0;
    sub_086B5();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        SetCpuPowerTarget(0.93f);
        g_preferredDistance = 0;
        local_2 = sub_088ED(180.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_088ED(90.0f);
        break;
    case 2:
        SetCpuPowerTarget(0.9f + RandomFloat() * 0.01f);
        g_preferredDistance = 10.0f;
        local_2 = sub_088ED(45.0f);
        break;
    case 3:
        local_2 = sub_088ED(45.0f);
        break;
    case 4:
        local_2 = sub_088ED(30.0f);
        break;
    case 5:
        local_2 = sub_088ED(30.0f);
        break;
    case 6:
        local_2 = sub_08B64(15.0f);
        break;
    case 7:
        local_2 = sub_08B64(15.0f);
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_0871B(local_2);
    end;
}

event_40(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 1025;
    g_likedKind3 = 1015;
    g_likedKind4 = 1030;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_088ED(90.0f);
        break;
    case 1:
        SetCpuPowerTarget(0.9f + RandomFloat() * 0.01f);
        g_preferredDistance = 10.0f;
        local_2 = sub_088ED(45.0f);
        break;
    case 2:
        g_preferredDistance = 10.0f;
        local_2 = sub_088ED(45.0f);
        break;
    case 3:
        SetCpuPowerTarget(0.86f + RandomFloat() * 0.01f);
        g_preferredDistance = 10.0f;
        local_2 = sub_088ED(45.0f);
        break;
    case 4:
        g_preferredDistance = 10.0f;
        if (!sub_08C30()) {
            local_2 = sub_088ED(45.0f);
        }
        break;
    case 5:
        g_preferredDistance = 10.0f;
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    case 6:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    case 7:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_0871B(local_2);
    end;
}

event_41(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 1025;
    g_likedKind3 = 1015;
    g_likedKind4 = 1030;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_088ED(90.0f);
        break;
    case 1:
        local_2 = sub_088ED(45.0f);
        break;
    case 2:
        local_2 = sub_088ED(45.0f);
        break;
    case 3:
        local_2 = sub_088ED(45.0f);
        break;
    case 4:
        if (!sub_08C30()) {
            local_2 = sub_088ED(45.0f);
        }
        break;
    case 5:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    case 6:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    case 7:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_0871B(local_2);
    end;
}

event_42(arg0, arg1) {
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
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_088ED(80.0f);
        break;
    case 1:
        local_2 = sub_088ED(180.0f);
        break;
    case 2:
        local_2 = sub_088ED(180.0f);
        break;
    case 3:
        if (!sub_08C30()) {
            local_2 = sub_08B64(20.0f);
        }
        break;
    case 4:
        if (!sub_08C30()) {
            local_2 = sub_08B64(10.0f);
        }
        break;
    case 5:
        if (!sub_08C30()) {
            local_2 = sub_08B64(10.0f);
        }
        break;
    case 6:
        if (!sub_08C30()) {
            local_2 = sub_08B64(10.0f);
        }
        break;
    case 7:
        if (!sub_08C30()) {
            local_2 = sub_08B64(180.0f);
        }
        break;
    }
    sub_0871B(local_2);
    end;
}

event_43(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 0;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 0;
    g_preferredDistance = 20.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 10 + 11);
        local_2 = sub_088ED(50.0f);
        break;
    case 1:
        if (!sub_08C30()) {
            local_2 = sub_089E5(30.0f);
        }
        break;
    case 2:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    case 3:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    case 4:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    case 5:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    case 6:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    case 7:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    }
    sub_0871B(local_2);
    end;
}

event_44(arg0, arg1) {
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
    sub_086B5();
    local_3 = ActivePlayerField00();
    if (local_3 >= 2) {
        if (PlayerScore(arg0) + 700 < g_bestHumanScore) {
            SetPlayerField88(arg0, 37696);
            sub_09340(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 10 + 4);
        local_2 = sub_088ED(90.0f);
        break;
    case 1:
        local_2 = sub_088ED(60.0f);
        break;
    case 2:
        local_2 = sub_088ED(45.0f);
        break;
    case 3:
        local_2 = sub_088ED(30.0f);
        break;
    case 4:
        if (!sub_08C30()) {
            local_2 = sub_08B64(20.0f);
        }
        break;
    case 5:
        if (!sub_08C30()) {
            local_2 = sub_08B64(10.0f);
        }
        break;
    case 6:
        if (!sub_08C30()) {
            local_2 = sub_08B64(10.0f);
        }
        break;
    case 7:
        if (!sub_08C30()) {
            local_2 = sub_08B64(180.0f);
        }
        break;
    }
    sub_0871B(local_2);
    end;
}

event_45(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.97f + RandomFloat() * 0.02f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1025;
    g_likedKind2 = 1029;
    g_likedKind3 = 1015;
    g_likedKind4 = 1030;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 0;
    sub_086B5();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_088ED(60.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_088ED(60.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_088ED(180.0f);
        break;
    case 3:
        g_preferredDistance = 3.0f;
        local_2 = sub_088ED(180.0f);
        break;
    case 4:
        local_2 = sub_088ED(1.0f);
        break;
    case 5:
        local_2 = sub_088ED(1.0f);
        break;
    case 6:
        local_2 = sub_088ED(1.0f);
        break;
    case 7:
        local_2 = sub_088ED(1.0f);
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_0871B(local_2);
    end;
}

event_46(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1011;
    g_likedKind2 = 1029;
    g_likedKind3 = 1015;
    g_likedKind4 = 1030;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 0;
    sub_086B5();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        SetCpuPowerTarget(0.99f);
        g_preferredDistance = 0;
        local_2 = sub_088ED(60.0f);
        break;
    case 1:
        SetCpuPowerTarget(0.95f + RandomFloat() * 0.04f);
        g_preferredDistance = 10.0f;
        local_2 = sub_088ED(140.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_088ED(45.0f);
        break;
    case 3:
        local_2 = sub_088ED(180.0f);
        break;
    case 4:
        local_2 = sub_088ED(180.0f);
        break;
    case 5:
        SetCpuPowerTarget(0.99f);
        local_2 = sub_088ED(1.0f);
        break;
    case 6:
        SetCpuPowerTarget(0.99f);
        local_2 = sub_088ED(1.0f);
        break;
    case 7:
        SetCpuPowerTarget(0.99f);
        local_2 = sub_088ED(1.0f);
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_0871B(local_2);
    end;
}

event_47(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1004;
    g_likedKind2 = 1011;
    g_likedKind3 = 1015;
    g_likedKind4 = 1030;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 20.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 25.0f;
        local_2 = sub_088ED(60.0f);
        break;
    case 1:
        local_2 = sub_088ED(60.0f);
        break;
    case 2:
        local_2 = sub_088ED(30.0f);
        break;
    case 3:
        g_preferredDistance = 0;
        local_2 = sub_088ED(180.0f);
        break;
    case 4:
        g_preferredDistance = 0;
        local_2 = sub_088ED(1.0f);
        break;
    case 5:
        g_preferredDistance = 0;
        local_2 = sub_088ED(1.0f);
        break;
    case 6:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    case 7:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    }
    sub_0871B(local_2);
    end;
}

event_48(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.99f + RandomFloat() * 0);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 0;
    sub_086B5();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_088ED(90.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_088ED(20.0f);
        break;
    case 2:
        if (!sub_08C30()) {
            local_2 = sub_088ED(20.0f);
        }
        break;
    case 3:
        if (!sub_08C30()) {
            local_2 = sub_088ED(15.0f);
        }
        break;
    case 4:
        if (!sub_08C30()) {
            local_2 = sub_088ED(15.0f);
        }
        break;
    case 5:
        if (!sub_08C30()) {
            local_2 = sub_088ED(15.0f);
        }
        break;
    case 6:
        if (!sub_08C30()) {
            local_2 = sub_088ED(15.0f);
        }
        break;
    case 7:
        if (!sub_08C30()) {
            local_2 = sub_088ED(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_0871B(local_2);
    end;
}

event_49(arg0, arg1) {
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
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_088ED(80.0f);
        break;
    case 1:
        local_2 = sub_088ED(180.0f);
        break;
    case 2:
        local_2 = sub_088ED(180.0f);
        break;
    case 3:
        if (!sub_08C30()) {
            local_2 = sub_08B64(20.0f);
        }
        break;
    case 4:
        if (!sub_08C30()) {
            local_2 = sub_08B64(10.0f);
        }
        break;
    case 5:
        if (!sub_08C30()) {
            local_2 = sub_08B64(10.0f);
        }
        break;
    case 6:
        if (!sub_08C30()) {
            local_2 = sub_08B64(10.0f);
        }
        break;
    case 7:
        if (!sub_08C30()) {
            local_2 = sub_08B64(180.0f);
        }
        break;
    }
    sub_0871B(local_2);
    end;
}

event_50(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 1025;
    g_likedKind3 = 1015;
    g_likedKind4 = 1030;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 20.0f;
        local_2 = sub_088ED(90.0f);
        break;
    case 1:
        g_preferredDistance = 20.0f;
        local_2 = sub_088ED(30.0f);
        break;
    case 2:
        g_preferredDistance = 10.0f;
        local_2 = sub_088ED(90.0f);
        break;
    case 3:
        local_2 = sub_088ED(30.0f);
        break;
    case 4:
        if (!sub_08C30()) {
            local_2 = sub_088ED(45.0f);
        }
        break;
    case 5:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    case 6:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    case 7:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_0871B(local_2);
    end;
}

event_51(arg0, arg1) {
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
    g_dislikedKind2 = 1020;
    g_preferredDistance = 0;
    sub_086B5();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_088ED(90.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_088ED(180.0f);
        break;
    case 2:
        local_2 = sub_088ED(180.0f);
        break;
    case 3:
        local_2 = sub_088ED(1.0f);
        break;
    case 4:
        local_2 = sub_088ED(1.0f);
        break;
    case 5:
        local_2 = sub_088ED(1.0f);
        break;
    case 6:
        local_2 = sub_088ED(1.0f);
        break;
    case 7:
        local_2 = sub_088ED(1.0f);
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_0871B(local_2);
    end;
}

event_52(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1004;
    g_likedKind2 = 1005;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 1020;
    g_preferredDistance = 0;
    sub_086B5();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_088ED(90.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_088ED(90.0f);
        break;
    case 2:
        local_2 = sub_088ED(180.0f);
        break;
    case 3:
        local_2 = sub_088ED(1.0f);
        break;
    case 4:
        local_2 = sub_088ED(1.0f);
        break;
    case 5:
        local_2 = sub_088ED(1.0f);
        break;
    case 6:
        local_2 = sub_088ED(1.0f);
        break;
    case 7:
        local_2 = sub_088ED(1.0f);
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_0871B(local_2);
    end;
}

event_53(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 1025;
    g_likedKind3 = 1015;
    g_likedKind4 = 1030;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_088ED(90.0f);
        break;
    case 1:
        SetCpuPowerTarget(0.92f + RandomFloat() * 0.01f);
        local_2 = sub_088ED(45.0f);
        break;
    case 2:
        local_2 = sub_088ED(45.0f);
        break;
    case 3:
        local_2 = sub_088ED(180.0f);
        break;
    case 4:
        local_2 = sub_088ED(1.0f);
        break;
    case 5:
        local_2 = sub_088ED(1.0f);
        break;
    case 6:
        local_2 = sub_088ED(1.0f);
        break;
    case 7:
        local_2 = sub_088ED(1.0f);
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_0871B(local_2);
    end;
}

event_54(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 1025;
    g_likedKind3 = 1015;
    g_likedKind4 = 1030;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_088ED(90.0f);
        break;
    case 1:
        SetCpuPowerTarget(0.9f);
        local_2 = sub_088ED(45.0f);
        break;
    case 2:
        local_2 = sub_088ED(45.0f);
        break;
    case 3:
        local_2 = sub_088ED(180.0f);
        break;
    case 4:
        local_2 = sub_088ED(1.0f);
        break;
    case 5:
        local_2 = sub_088ED(1.0f);
        break;
    case 6:
        local_2 = sub_088ED(1.0f);
        break;
    case 7:
        local_2 = sub_088ED(1.0f);
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_0871B(local_2);
    end;
}

event_55(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 0;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 1005;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 0;
    g_preferredDistance = 20.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_088ED(60.0f);
        break;
    case 1:
        g_preferredDistance = 15.0f;
        local_2 = sub_088ED(120.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_088ED(60.0f);
        break;
    case 3:
        g_preferredDistance = 0;
        local_2 = sub_088ED(1.0f);
        break;
    case 4:
        g_preferredDistance = 0;
        local_2 = sub_088ED(1.0f);
        break;
    case 5:
        g_preferredDistance = 0;
        local_2 = sub_088ED(1.0f);
        break;
    case 6:
        g_preferredDistance = 0;
        local_2 = sub_088ED(1.0f);
        break;
    case 7:
        g_preferredDistance = 0;
        local_2 = sub_088ED(1.0f);
        break;
    }
    sub_0871B(local_2);
    end;
}

event_56(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1015;
    g_dislikedKind2 = 1029;
    g_preferredDistance = 0;
    sub_086B5();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_088ED(180.0f);
        break;
    case 1:
        g_preferredDistance = 5.0f;
        local_2 = sub_088ED(90.0f);
        break;
    case 2:
        g_preferredDistance = 2.0f;
        local_2 = sub_088ED(90.0f);
        break;
    case 3:
        if (!sub_08C30()) {
            local_2 = sub_088ED(45.0f);
        }
        break;
    case 4:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    case 5:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    case 6:
        if (!sub_08C30()) {
            local_2 = sub_088ED(1.0f);
        }
        break;
    case 7:
        if (!sub_08C30()) {
            local_2 = sub_088ED(1.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_0871B(local_2);
    end;
}

event_57(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1000;
    g_likedKind2 = 1029;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1030;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_088ED(30.0f);
        break;
    case 1:
        local_2 = sub_088ED(30.0f);
        break;
    case 2:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    case 3:
        if (!sub_08C30()) {
            local_2 = sub_088ED(25.0f);
        }
        break;
    case 4:
        if (!sub_08C30()) {
            local_2 = sub_088ED(25.0f);
        }
        break;
    case 5:
        if (!sub_08C30()) {
            local_2 = sub_088ED(20.0f);
        }
        break;
    case 6:
        if (!sub_08C30()) {
            local_2 = sub_088ED(20.0f);
        }
        break;
    case 7:
        if (!sub_08C30()) {
            local_2 = sub_088ED(20.0f);
        }
        break;
    }
    sub_0871B(local_2);
    end;
}

event_58(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1007;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_088ED(30.0f);
        break;
    case 1:
        local_2 = sub_088ED(30.0f);
        break;
    case 2:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    case 3:
        if (!sub_08C30()) {
            local_2 = sub_088ED(25.0f);
        }
        break;
    case 4:
        if (!sub_08C30()) {
            local_2 = sub_088ED(25.0f);
        }
        break;
    case 5:
        if (!sub_08C30()) {
            local_2 = sub_088ED(20.0f);
        }
        break;
    case 6:
        if (!sub_08C30()) {
            local_2 = sub_088ED(20.0f);
        }
        break;
    case 7:
        if (!sub_08C30()) {
            local_2 = sub_088ED(20.0f);
        }
        break;
    }
    sub_0871B(local_2);
    end;
}

event_59(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1020;
    g_likedKind2 = 1015;
    g_likedKind3 = 1029;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 1025;
    g_preferredDistance = 0;
    sub_086B5();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_088ED(90.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_088ED(90.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_088ED(180.0f);
        break;
    case 3:
        g_preferredDistance = 18.0f;
        local_2 = sub_088ED(15.0f);
        break;
    case 4:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    case 5:
        if (!sub_08C30()) {
            local_2 = sub_088ED(20.0f);
        }
        break;
    case 6:
        if (!sub_08C30()) {
            local_2 = sub_088ED(15.0f);
        }
        break;
    case 7:
        if (!sub_08C30()) {
            local_2 = sub_088ED(15.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_0871B(local_2);
    end;
}

event_60(arg0, arg1) {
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
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_088ED(180.0f);
        break;
    case 1:
        local_2 = sub_088ED(180.0f);
        break;
    case 2:
        local_2 = sub_088ED(180.0f);
        break;
    case 3:
        if (!sub_08C30()) {
            local_2 = sub_08B64(20.0f);
        }
        break;
    case 4:
        if (!sub_08C30()) {
            local_2 = sub_08B64(10.0f);
        }
        break;
    case 5:
        if (!sub_08C30()) {
            local_2 = sub_08B64(10.0f);
        }
        break;
    case 6:
        if (!sub_08C30()) {
            local_2 = sub_08B64(10.0f);
        }
        break;
    case 7:
        if (!sub_08C30()) {
            local_2 = sub_08B64(180.0f);
        }
        break;
    }
    sub_0871B(local_2);
    end;
}

event_61(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 1025;
    g_likedKind3 = 1015;
    g_likedKind4 = 1030;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_088ED(90.0f);
        break;
    case 1:
        local_2 = sub_088ED(45.0f);
        break;
    case 2:
        SetCpuPowerTarget(0.94f + RandomFloat() * 0.01f);
        local_2 = sub_088ED(45.0f);
        break;
    case 3:
        local_2 = sub_088ED(45.0f);
        break;
    case 4:
        if (!sub_08C30()) {
            local_2 = sub_088ED(45.0f);
        }
        break;
    case 5:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    case 6:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    case 7:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_0871B(local_2);
    end;
}

event_62(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 0;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 0;
    g_preferredDistance = 20.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)5.0f;
        local_2 = sub_088ED(50.0f);
        break;
    case 1:
        SetCpuPowerTarget(0.9f + RandomFloat() * 0.08f);
        local_2 = sub_089E5(30.0f);
        break;
    case 2:
        SetCpuPowerTarget(0.9f + RandomFloat() * 0.08f);
        local_2 = sub_088ED(30.0f);
        break;
    case 3:
        local_2 = sub_088ED(30.0f);
        break;
    case 4:
        local_2 = sub_088ED(30.0f);
        break;
    case 5:
        local_2 = sub_088ED(30.0f);
        break;
    case 6:
        local_2 = sub_088ED(30.0f);
        break;
    case 7:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    }
    sub_0871B(local_2);
    end;
}

sub_0B800() {
    var local_2, local_3, local_4, local_5, local_6, local_7;
    local_4 = PlayerCount();
    local_6 = AimZone();
    local_7 = StartZone();
    if (local_7 == 1 && local_6 == 2) {
        g_aimPointTable = 71;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case 0:
                    local_5 = 38773;
                    break;
                case 1:
                    local_5 = 38773;
                    break;
                case 2:
                    local_5 = 39940;
                    break;
                case 3:
                    local_5 = 38385;
                    break;
                case 4:
                    local_5 = 38385;
                    break;
                case 5:
                    local_5 = 39940;
                    break;
                case 6:
                    local_5 = 38385;
                    break;
                case 7:
                    local_5 = 38773;
                    break;
                case 8:
                    local_5 = 39940;
                    break;
                case 9:
                    local_5 = 38385;
                    break;
                case 10:
                    local_5 = 38773;
                    break;
                case 11:
                    local_5 = 38773;
                    break;
                case 12:
                    local_5 = 38385;
                    break;
                case 13:
                    local_5 = 39940;
                    break;
                case 14:
                    local_5 = 38773;
                    break;
                case 15:
                    local_5 = 38773;
                    break;
                case 16:
                    local_5 = 39940;
                    break;
                case 17:
                    local_5 = 38773;
                    break;
                case 18:
                    local_5 = 38773;
                    break;
                case 19:
                    local_5 = 39940;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 1 && local_6 == 3) {
        g_aimPointTable = 72;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case 0:
                    local_5 = 40693;
                    break;
                case 1:
                    local_5 = 40693;
                    break;
                case 2:
                    local_5 = 41459;
                    break;
                case 3:
                    local_5 = 40693;
                    break;
                case 4:
                    local_5 = 41459;
                    break;
                case 5:
                    local_5 = 40693;
                    break;
                case 6:
                    local_5 = 41037;
                    break;
                case 7:
                    local_5 = 41037;
                    break;
                case 8:
                    local_5 = 41459;
                    break;
                case 9:
                    local_5 = 40693;
                    break;
                case 10:
                    local_5 = 41037;
                    break;
                case 11:
                    local_5 = 41037;
                    break;
                case 12:
                    local_5 = 40693;
                    break;
                case 13:
                    local_5 = 41459;
                    break;
                case 14:
                    local_5 = 41037;
                    break;
                case 15:
                    local_5 = 41037;
                    break;
                case 16:
                    local_5 = 41037;
                    break;
                case 17:
                    local_5 = 41037;
                    break;
                case 18:
                    local_5 = 40693;
                    break;
                case 19:
                    local_5 = 41459;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 2 && local_6 == 1) {
        g_aimPointTable = 73;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case 0:
                    local_5 = 42499;
                    break;
                case 1:
                    local_5 = 42499;
                    break;
                case 2:
                    local_5 = 39940;
                    break;
                case 3:
                    local_5 = 39940;
                    break;
                case 4:
                    local_5 = 41792;
                    break;
                case 5:
                    local_5 = 42499;
                    break;
                case 6:
                    local_5 = 39940;
                    break;
                case 7:
                    local_5 = 41792;
                    break;
                case 8:
                    local_5 = 39940;
                    break;
                case 9:
                    local_5 = 42499;
                    break;
                case 10:
                    local_5 = 41792;
                    break;
                case 11:
                    local_5 = 39940;
                    break;
                case 12:
                    local_5 = 41792;
                    break;
                case 13:
                    local_5 = 39940;
                    break;
                case 14:
                    local_5 = 42499;
                    break;
                case 15:
                    local_5 = 41792;
                    break;
                case 16:
                    local_5 = 42499;
                    break;
                case 17:
                    local_5 = 39940;
                    break;
                case 18:
                    local_5 = 42499;
                    break;
                case 19:
                    local_5 = 39940;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 2 && local_6 == 3) {
        g_aimPointTable = 74;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case 0:
                    local_5 = 43526;
                    break;
                case 1:
                    local_5 = 43880;
                    break;
                case 2:
                    local_5 = 44206;
                    break;
                case 3:
                    local_5 = 42860;
                    break;
                case 4:
                    local_5 = 43526;
                    break;
                case 5:
                    local_5 = 43880;
                    break;
                case 6:
                    local_5 = 42860;
                    break;
                case 7:
                    local_5 = 44206;
                    break;
                case 8:
                    local_5 = 44206;
                    break;
                case 9:
                    local_5 = 43880;
                    break;
                case 10:
                    local_5 = 43880;
                    break;
                case 11:
                    local_5 = 44206;
                    break;
                case 12:
                    local_5 = 44206;
                    break;
                case 13:
                    local_5 = 43193;
                    break;
                case 14:
                    local_5 = 43193;
                    break;
                case 15:
                    local_5 = 43193;
                    break;
                case 16:
                    local_5 = 42860;
                    break;
                case 17:
                    local_5 = 43193;
                    break;
                case 18:
                    local_5 = 43880;
                    break;
                case 19:
                    local_5 = 43193;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 3 && local_6 == 1) {
        g_aimPointTable = 75;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case 0:
                    local_5 = 44540;
                    break;
                case 1:
                    local_5 = 44915;
                    break;
                case 2:
                    local_5 = 45259;
                    break;
                case 3:
                    local_5 = 44540;
                    break;
                case 4:
                    local_5 = 45259;
                    break;
                case 5:
                    local_5 = 44915;
                    break;
                case 6:
                    local_5 = 44540;
                    break;
                case 7:
                    local_5 = 45259;
                    break;
                case 8:
                    local_5 = 44915;
                    break;
                case 9:
                    local_5 = 44540;
                    break;
                case 10:
                    local_5 = 44915;
                    break;
                case 11:
                    local_5 = 45259;
                    break;
                case 12:
                    local_5 = 44915;
                    break;
                case 13:
                    local_5 = 44540;
                    break;
                case 14:
                    local_5 = 44915;
                    break;
                case 15:
                    local_5 = 44540;
                    break;
                case 16:
                    local_5 = 44915;
                    break;
                case 17:
                    local_5 = 45259;
                    break;
                case 18:
                    local_5 = 44915;
                    break;
                case 19:
                    local_5 = 45259;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    } else {
        g_aimPointTable = 76;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case 0:
                    local_5 = 46307;
                    break;
                case 1:
                    local_5 = 46307;
                    break;
                case 2:
                    local_5 = 46709;
                    break;
                case 3:
                    local_5 = 46709;
                    break;
                case 4:
                    local_5 = 45603;
                    break;
                case 5:
                    local_5 = 46307;
                    break;
                case 6:
                    local_5 = 46709;
                    break;
                case 7:
                    local_5 = 46709;
                    break;
                case 8:
                    local_5 = 45603;
                    break;
                case 9:
                    local_5 = 46307;
                    break;
                case 10:
                    local_5 = 46709;
                    break;
                case 11:
                    local_5 = 46709;
                    break;
                case 12:
                    local_5 = 45603;
                    break;
                case 13:
                    local_5 = 45603;
                    break;
                case 14:
                    local_5 = 46709;
                    break;
                case 15:
                    local_5 = 46307;
                    break;
                case 16:
                    local_5 = 46307;
                    break;
                case 17:
                    local_5 = 45603;
                    break;
                case 18:
                    local_5 = 46307;
                    break;
                case 19:
                    local_5 = 46709;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    }
    return;
}
