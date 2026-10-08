// fire1.db: 66 events, 41 subroutines (tools/kerovm_decompile.py)

sub_00292(arg0) {
    var local_2, local_3, local_4;
    SpawnPositionedSfxEmitterActor(356, arg0, 0, -10.0f, 0, 30.0f);
    local_3 = AllocActor(5, arg0, 1 | HI);
    if (local_3) {
        local_4 = AllocRenderSlotEntry(arg0, 9, 0);
        if (!local_4) {
            ReleaseActor(local_3);
            local_3 = 0;
        } else {
            SetActorSubStateWord0x0(local_4, local_3);
            AllocTaskAndApplySpawnTemplateInline1(local_3, 0, 256, 5);
            SetTaskSpeedSpread(local_3, 0, 0.05f);
            SetTaskSizeSpread(local_3, 0, 0.05f);
            ClearActorFlags(local_3, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
            SetActorFlags(local_3, ACTOR_FLAG_DYNAMIC);
        }
    }
    local_2 = local_3;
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

sub_01429(arg0) {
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

sub_0154D(arg0) {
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
    SetVec3State0xCC(4.4f, 4.4f, 1.46f);
    return;
}

sub_016E0(arg0, arg1, arg2, arg3, arg4, arg5) {
    StartSceneViewDuel(arg0, arg1, arg2, arg3, arg4, 0, arg5, 1);
    return;
}

sub_019D5(arg0) {
    var local_2;
    local_2 = PlayMode();
    if (local_2 == 0 || local_2 == 1) {
        SetGimmickSeenBits(6, 1 << arg0);
        if (GetGimmickSeenBits(6) == 255) {
            UnlockBottleCap(26);
        }
    }
    return;
}

sub_01C80(arg0) {
    var local_2;
    local_2 = PlayMode();
    if (local_2 == 0 || local_2 == 1) {
        SetGimmickSeenBits(14, 1 << arg0);
        if (GetGimmickSeenBits(14) == 127) {
            UnlockBottleCap(31);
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
            sub_05455();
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
        SetActorPos(local_3, 6.47f, 3.5f, 13.5f);
        if (local_4) {
            SetActorPos(local_4, 6.47f, 3.5f, 13.5f);
        }
        if (local_5) {
            SetActorPos(local_5, 6.47f, 3.5f, 13.5f);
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
        SetActorPos(local_3, 51.52f, 3.6f, 26.68f);
        if (local_4) {
            SetActorPos(local_4, 51.52f, 3.6f, 26.68f);
        }
        if (local_5) {
            SetActorPos(local_5, 51.52f, 3.6f, 26.68f);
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
        SetActorPos(local_3, 56.48f, 0, 61.16f);
        if (local_4) {
            SetActorPos(local_4, 56.48f, 0, 61.16f);
        }
        if (local_5) {
            SetActorPos(local_5, 56.48f, 0, 61.16f);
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

sub_05455() {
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
        AxisAngleToSceneRotation(-0.128f, -0.987f, 0.091f, 1.416f);
        SetVecXYZ(3.3f, 4.57f, 13.06f);
        FaceToward(local_7, 3.3f, 4.57f, 13.06f);
        if (local_11) {
            FaceToward(local_11, 3.3f, 4.57f, 13.06f);
        }
        if (local_12) {
            FaceToward(local_12, 3.3f, 4.57f, 13.06f);
        }
        break;
    case 2:
        AxisAngleToSceneRotation(-0.084f, 0.99f, -0.111f, 1.446f);
        SetVecXYZ(54.92f, 4.95f, 26.22f);
        FaceToward(local_7, 54.92f, 4.95f, 26.22f);
        if (local_11) {
            FaceToward(local_11, 54.92f, 4.95f, 26.22f);
        }
        if (local_12) {
            FaceToward(local_12, 54.92f, 4.95f, 26.22f);
        }
        break;
    case 3:
        AxisAngleToSceneRotation(-0.029f, 0.992f, -0.114f, 2.597f);
        SetVecXYZ(57.94f, 1.15f, 64.8f);
        FaceToward(local_7, 57.94f, 1.15f, 64.8f);
        if (local_11) {
            FaceToward(local_11, 57.94f, 1.15f, 64.8f);
        }
        if (local_12) {
            FaceToward(local_12, 57.94f, 1.15f, 64.8f);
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
        case 18:
            StartScript(16294, local_7, local_6);
            break;
        case 19:
            StartScript(16466, local_7, local_6);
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
        case 18:
            StartScript(16337, local_7, local_6);
            break;
        case 19:
            StartScript(16530, local_7, local_6);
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
        case 18:
            StartScript(16380, local_7, local_6);
            break;
        case 19:
            StartScript(16573, local_7, local_6);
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
        case 18:
            StartScript(16423, local_7, local_6);
            break;
        case 19:
            StartScript(16616, local_7, local_6);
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

event_3(arg0, arg1) {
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

event_4(arg0, arg1) {
    HitLilyPad(GetActor(59));
    end;
}

event_5(arg0, arg1) {
    HitLilyPad(GetActor(61));
    end;
}

event_6(arg0, arg1) {
    HitLilyPad(GetActor(63));
    end;
}

event_7(arg0, arg1) {
    HitLilyPad(GetActor(65));
    end;
}

event_8(arg0, arg1) {
    AddToLevelTally(arg1);
    TriggerBubbleGhostEffect(GetActor(70));
    end;
}

event_9(arg0, arg1) {
    AddToLevelTally(arg1);
    TriggerBubbleGhostEffect(GetActor(82));
    end;
}

event_10(arg0, arg1) {
    AddToLevelTally(arg1);
    TriggerBubbleGhostEffect(GetActor(84));
    end;
}

event_11(arg0, arg1) {
    AddToLevelTally(arg1);
    TriggerBubbleGhostEffect(GetActor(86));
    end;
}

event_12(arg0, arg1) {
    AddToLevelTally(arg1);
    TriggerBubbleGhostEffect(GetActor(88));
    end;
}

event_13(arg0, arg1) {
    AddToLevelTally(arg1);
    TriggerBubbleGhostEffect(GetActor(109));
    end;
}

event_14(arg0, arg1) {
    AddToLevelTally(arg1);
    TriggerBubbleGhostEffect(GetActor(184));
    end;
}

event_15(arg0, arg1) {
    var local_2;
    local_2 = GetActivePlayer();
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(0);
        AxisAngleToSceneRotation(-0.0344f, 0.979f, -0.201f, 2.892f);
        SetVecXYZ(23.925f, 16.517f, 20.195f);
        break;
    case 2:
        ActivateView(0);
        RefreshCameraLookAt();
        break;
    case 3:
        ActivateView(0);
        RefreshCameraLookAt();
        sub_01C80(0);
        break;
    }
    end;
}

event_16(arg0, arg1) {
    var local_2;
    local_2 = GetActivePlayer();
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(0);
        AxisAngleToSceneRotation(-0.334f, 0.916f, -0.224f, 1.21f);
        SetVecXYZ(23.58f, 11.13f, 30.92f);
        break;
    case 2:
        ActivateView(0);
        RefreshCameraLookAt();
        break;
    case 3:
        ActivateView(0);
        RefreshCameraLookAt();
        sub_01C80(1);
        break;
    }
    end;
}

event_17(arg0, arg1) {
    var local_2;
    local_2 = GetActivePlayer();
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(0);
        AxisAngleToSceneRotation(-0.376f, 0.91f, -0.174f, 0.797f);
        SetVecXYZ(41.16f, 6.84f, 34.68f);
        break;
    case 2:
        ActivateView(0);
        RefreshCameraLookAt();
        break;
    case 3:
        ActivateView(0);
        RefreshCameraLookAt();
        sub_01C80(2);
        break;
    }
    end;
}

event_18(arg0, arg1) {
    var local_2;
    local_2 = GetActivePlayer();
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(0);
        AxisAngleToSceneRotation(-0.0455f, -0.998f, 0.0413f, 1.54f);
        SetVecXYZ(48.46f, 6.67f, 43.22f);
        break;
    case 2:
        ActivateView(0);
        RefreshCameraLookAt();
        break;
    case 3:
        ActivateView(0);
        RefreshCameraLookAt();
        sub_01C80(3);
        break;
    }
    end;
}

event_19(arg0, arg1) {
    var local_2;
    local_2 = GetActivePlayer();
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(0);
        AxisAngleToSceneRotation(0.0048f, 0.998f, -0.065f, 3.308f);
        SetVecXYZ(33.01f, 9.48f, 25.47f);
        break;
    case 2:
        ActivateView(0);
        RefreshCameraLookAt();
        break;
    case 3:
        ActivateView(0);
        RefreshCameraLookAt();
        sub_01C80(4);
        break;
    }
    end;
}

event_20(arg0, arg1) {
    var local_2;
    local_2 = GetActivePlayer();
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(0);
        AxisAngleToSceneRotation(-0.183f, -0.964f, 0.191f, 1.673f);
        SetVecXYZ(33.83f, 13.59f, 59.49f);
        break;
    case 2:
        ActivateView(0);
        RefreshCameraLookAt();
        break;
    case 3:
        sub_01C80(5);
        break;
    }
    end;
}

event_21(arg0, arg1) {
    var local_2;
    local_2 = GetActivePlayer();
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(0);
        AxisAngleToSceneRotation(0.035f, 0.979f, -0.198f, 3.51f);
        SetVecXYZ(43.85f, 11.55f, 40.07f);
        break;
    case 2:
        ActivateView(0);
        RefreshCameraLookAt();
        break;
    case 3:
        ActivateView(0);
        RefreshCameraLookAt();
        sub_01C80(6);
        break;
    }
    end;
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
        sub_019D5(0);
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
        sub_019D5(1);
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
        sub_019D5(2);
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
        sub_019D5(3);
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
        sub_019D5(4);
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
        sub_019D5(5);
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
        sub_019D5(6);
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
        sub_019D5(7);
        break;
    }
    end;
}

event_30(arg0, arg1) {
    AddToLevelTally(arg1);
    end;
}

event_31(arg0, arg1) {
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

event_41(arg0, arg1) {
    var local_4, local_5, local_6, local_7;
    if (CheckMusicEnabled()) {
        DispatchOneArgByFlag1(5, 1);
    }
    SetLevelDataField0x85F8(70);
    sub_02185();
    SetSkyDomePosition(34.0f, 0, 34.0f);
    sub_0C026();
    QueueActorSpawnB(GetActor(10), 71);
    QueueActorSpawnB(GetActor(11), 71);
    QueueActorSpawnB(GetActor(12), 71);
    QueueActorSpawnB(GetActor(13), 71);
    QueueActorSpawnB(GetActor(14), 71);
    QueueActorSpawnB(GetActor(15), 72);
    QueueActorSpawnB(GetActor(16), 72);
    QueueActorSpawnB(GetActor(17), 71);
    QueueActorSpawnB(GetActor(18), 72);
    QueueActorSpawnB(GetActor(19), 71);
    InitActorCollisionShapeAndLevelExitCallback(50, 2.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(51, 2.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(52, 2.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(53, 2.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(54, 2.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(55, 2.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(56, 2.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(57, 2.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(58, 2.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(67, 2.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(68, 2.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(186, 1.5f + 0.05f, 5.0f);
    local_5 = Random() % 2 + 1;
    LoadPickedActors(187, local_5);
    if (local_5 == 1) {
        SetActorFlags(GetActor(188), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    }
    PushCandidateActor(GetActor(50));
    PushCandidateActor(GetActor(51));
    PushCandidateActor(GetActor(53));
    PushCandidateActor(GetActor(54));
    PushCandidateActor(GetActor(55));
    PushCandidateActor(GetActor(56));
    PushCandidateActor(GetActor(57));
    PushCandidateActor(GetActor(58));
    PushCandidateActor(GetActor(67));
    PushCandidateActor(GetActor(68));
    PushCandidateActor(GetActor(186));
    PlaceActorsAtRandomCandidates(local_5);
    InitLilyPad(GetActor(59), GetActor(61), 25273, 34.0f, 43.0f);
    InitLilyPad(GetActor(61), GetActor(59), 25595, 22.0f, 49.0f);
    InitLilyPad(GetActor(63), GetActor(61), 25917, 41.0f, 58.0f);
    InitLilyPad(GetActor(65), GetActor(61), 26238, 27.0f, 55.0f);
    AttachType8ControllerActor(GetActor(60), 1);
    AttachType8ControllerActor(GetActor(62), 1);
    AttachType8ControllerActor(GetActor(64), 1);
    AttachType8ControllerActor(GetActor(66), 1);
    SetLilyPadLaunch(GetActor(59), 1.8f, 68.755f);
    SetLilyPadLaunch(GetActor(63), 1.8f, 68.755f);
    SetLilyPadLaunch(GetActor(65), 1.8f, 68.755f);
    SetLilyPadTextures(GetActor(59), GetActor(60), 200, 201, 202, 203);
    SetLilyPadTextures(GetActor(61), GetActor(62), 200, 201, 202, 203);
    SetLilyPadTextures(GetActor(63), GetActor(64), 200, 201, 202, 203);
    SetLilyPadTextures(GetActor(65), GetActor(66), 200, 201, 202, 203);
    sub_0154D(71);
    InitActorCode1F(GetActor(81), 100);
    InitActorCode1F(GetActor(83), 100);
    InitActorCode1F(GetActor(85), 100);
    InitActorCode1F(GetActor(87), 100);
    InitActorCode1F(GetActor(89), 100);
    InitActorCode1F(GetActor(110), 200);
    SetActorFlags(GetActor(184), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(185), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    local_6 = AimZone();
    local_7 = StartZone();
    if (local_6 != 2 && local_7 != 2) {
        ClearActorFlags(GetActor(184), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        ClearActorFlags(GetActor(185), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        InitActorCode1F(GetActor(185), 100);
        local_4 = InitBubbleGhost(184, 185);
        SetBubbleGhostPointTier(local_4, 0);
    }
    local_4 = InitBubbleGhost(70, 81);
    SetBubbleGhostPointTier(local_4, 0);
    SetSubFieldsAndClampGap(local_4, 340, 5, 3.0f, 3.5f);
    local_4 = InitBubbleGhost(82, 83);
    SetBubbleGhostPointTier(local_4, 0);
    local_4 = InitBubbleGhost(84, 85);
    SetBubbleGhostPointTier(local_4, 0);
    local_4 = InitBubbleGhost(86, 87);
    SetBubbleGhostPointTier(local_4, 0);
    local_4 = InitBubbleGhost(88, 89);
    SetBubbleGhostPointTier(local_4, 0);
    local_4 = InitBubbleGhost(109, 110);
    SetBubbleGhostPointTier(local_4, 1);
    AppendTimedEventLogEntry(2.0f, 4500, 27645);
    AppendTimedEventLogEntry(3.0f, 4500, 27645);
    AppendTimedEventLogEntry(4.0f, 4500, 27645);
    AppendTimedEventLogEntry(6.0f, 4500, 27645);
    sub_01429(90);
    InitChomp(99);
    InitChomp(100);
    InitChomp(101);
    InitChomp(102);
    InitChomp(103);
    InitChomp(104);
    InitChomp(105);
    InitChomp(106);
    SetActorExtraDataShortFields0x38And0x3AAndFloatField0x50(GetActor(99), 20, 10, 5.5f);
    SetActorExtraDataShortFields0x38And0x3AAndFloatField0x50(GetActor(100), 220, 1, 5.5f);
    SetActorExtraDataShortFields0x38And0x3AAndFloatField0x50(GetActor(101), 93, 5, 7.0f);
    SetActorExtraDataShortFields0x38And0x3AAndFloatField0x50(GetActor(102), 93, 10, 5.5f);
    SetActorExtraDataShortFields0x38And0x3AAndFloatField0x50(GetActor(103), 140, 1, 7.0f);
    SetActorExtraDataShortFields0x38And0x3AAndFloatField0x50(GetActor(104), 45, 10, 5.5f);
    SetActorExtraDataShortFields0x38And0x3AAndFloatField0x50(GetActor(105), 278, 10, 5.5f);
    SetActorExtraDataShortFields0x38And0x3AAndFloatField0x50(GetActor(106), 35, 1, 5.0f);
    AppendTimedEventPhaseLogEntry(2.5f, 4500, 29074);
    AppendTimedEventPhaseLogEntry(4.2f, 6000, 29074);
    AppendTimedEventPhaseLogEntry(6.5f, 6000, 29074);
    AppendTimedEventPhaseLogEntry(8.0f, 6000, 29074);
    AppendTimedEventPhaseLogEntry(10.0f, 6000, 29074);
    InitActorCode1F(GetActor(111), 50);
    InitActorCode1F(GetActor(112), 10);
    InitActorCode1F(GetActor(113), 10);
    InitActorCode1F(GetActor(115), 50);
    InitActorCode1F(GetActor(116), 50);
    InitActorCode1F(GetActor(117), 50);
    InitActorCode1F(GetActor(119), 50);
    InitActorCode1F(GetActor(125), 50);
    InitActorCode1F(GetActor(126), 50);
    InitActorCode1F(GetActor(127), 50);
    InitActorCode1F(GetActor(143), 50);
    InitActorCode1F(GetActor(144), 50);
    InitActorCode1F(GetActor(145), 50);
    InitActorCode1F(GetActor(146), 50);
    InitActorCode1F(GetActor(157), 50);
    InitActorCode1F(GetActor(158), 50);
    InitActorCode1F(GetActor(159), 50);
    InitActorCode1F(GetActor(318), 50);
    InitActorCode1F(GetActor(319), 10);
    InitActorCode1F(GetActor(320), 10);
    InitActorCode1F(GetActor(321), 10);
    InitActorCode1F(GetActor(323), 10);
    InitActorCode1F(GetActor(325), 50);
    InitActorCode1F(GetActor(326), 10);
    InitActorCode1F(GetActor(329), 10);
    InitActorCode1F(GetActor(331), 10);
    InitActorCode1F(GetActor(332), 50);
    InitActorCode1F(GetActor(334), 10);
    InitActorCode1F(GetActor(335), 10);
    InitActorCode1F(GetActor(337), 10);
    InitActorCode1F(GetActor(339), 50);
    InitActorCode1F(GetActor(340), 10);
    InitActorCode1F(GetActor(343), 10);
    InitActorCode1F(GetActor(345), 10);
    InitActorCode1F(GetActor(346), 50);
    InitActorCode1F(GetActor(348), 10);
    InitActorCode1F(GetActor(349), 10);
    InitActorCode1F(GetActor(351), 10);
    InitActorCode1F(GetActor(360), 50);
    InitActorCode1F(GetActor(361), 10);
    InitActorCode1F(GetActor(364), 10);
    InitActorCode1F(GetActor(366), 10);
    InitActorCode1F(GetActor(367), 50);
    InitActorCode1F(GetActor(368), 10);
    InitActorCode1F(GetActor(371), 10);
    InitActorCode1F(GetActor(373), 10);
    InitActorCode1F(GetActor(374), 50);
    InitActorCode1F(GetActor(376), 10);
    InitActorCode1F(GetActor(377), 10);
    InitActorCode1F(GetActor(379), 10);
    InitActorCode1F(GetActor(381), 50);
    InitActorCode1F(GetActor(383), 10);
    InitActorCode1F(GetActor(384), 10);
    InitActorCode1F(GetActor(386), 10);
    InitActorCode1F(GetActor(388), 50);
    InitActorCode1F(GetActor(389), 10);
    InitActorCode1F(GetActor(392), 10);
    InitActorCode1F(GetActor(394), 10);
    InitActorCode1F(GetActor(395), 50);
    InitActorCode1F(GetActor(396), 10);
    InitActorCode1F(GetActor(399), 10);
    InitActorCode1F(GetActor(401), 10);
    InitActorCode1F(GetActor(402), 50);
    InitActorCode1F(GetActor(403), 50);
    InitActorCode1F(GetActor(404), 50);
    InitActorCode1F(GetActor(405), 50);
    InitActorCode1F(GetActor(406), 50);
    InitActorCode1F(GetActor(407), 50);
    InitActorCode1F(GetActor(408), 10);
    InitActorCode1F(GetActor(409), 10);
    InitActorCode1F(GetActor(410), 10);
    InitActorCode1F(GetActor(411), 10);
    InitActorCode1F(GetActor(412), 10);
    InitActorCode1F(GetActor(413), 10);
    InitActorCode1F(GetActor(414), 50);
    InitActorCode1F(GetActor(415), 50);
    InitActorCode1F(GetActor(416), 10);
    InitActorCode1F(GetActor(417), 10);
    InitActorCode1F(GetActor(418), 10);
    InitActorCode1F(GetActor(419), 10);
    InitActorCode1F(GetActor(420), 10);
    InitActorCode1F(GetActor(421), 10);
    InitActorCode1F(GetActor(422), 10);
    InitActorCode1F(GetActor(423), 10);
    InitActorCode1F(GetActor(424), 10);
    InitActorCode1F(GetActor(425), 10);
    InitActorCode1F(GetActor(426), 10);
    InitActorCode1F(GetActor(427), 10);
    InitActorCode1F(GetActor(428), 10);
    InitActorCode1F(GetActor(429), 10);
    InitActorCode1F(GetActor(430), 10);
    InitActorCode1F(GetActor(431), 10);
    InitActorCode1F(GetActor(432), 100);
    InitActorCode1F(GetActor(433), 100);
    InitActorCode1F(GetActor(434), 100);
    InitActorCode1F(GetActor(435), 100);
    InitActorCode1F(GetActor(436), 100);
    InitActorCode1F(GetActor(437), 50);
    InitActorCode1F(GetActor(438), 50);
    InitActorCode1F(GetActor(439), 100);
    InitActorCode1F(GetActor(440), 10);
    InitActorCode1F(GetActor(441), 10);
    InitActorCode1F(GetActor(442), 10);
    InitActorCode1F(GetActor(216), 100);
    InitActorCode1F(GetActor(217), 100);
    SetActorFlags(GetActor(216), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(217), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    local_6 = AimZone();
    local_7 = StartZone();
    if (local_6 == 1 && local_7 == 2 || local_6 == 2 && local_7 == 1) {
        ClearActorFlags(GetActor(217), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    } else if (local_6 == 2 && local_7 == 3 || local_6 == 3 && local_7 == 2) {
        ClearActorFlags(GetActor(216), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    }
    InitCloud(GetActor(150), 29297, 0, GetActor(147), GetActor(148), GetActor(149));
    InitCloud(GetActor(151), 29297, 0, GetActor(147), GetActor(148), GetActor(149));
    InitCloud(GetActor(156), 29297, 0, GetActor(147), GetActor(148), GetActor(149));
    InitCloud(GetActor(152), 31138, 1, GetActor(152), GetActor(153), GetActor(154));
    sub_00292(GetActor(152));
    InitCloud(GetActor(129), 29532, 2, GetActor(129), GetActor(130), GetActor(131));
    SpawnScaledActorCopy(GetActor(129), GetActor(132), 61);
    InitCloud(GetActor(155), 30335, 2, GetActor(129), GetActor(130), GetActor(131));
    SpawnScaledActorCopy(GetActor(155), GetActor(132), 61);
    InitActorLink(GetActor(247), GetActor(248));
    sub_011D4(69);
    sub_011D4(160);
    sub_011D4(161);
    sub_011D4(162);
    sub_011D4(163);
    sub_011D4(164);
    sub_011D4(165);
    sub_011D4(166);
    sub_011D4(167);
    sub_011D4(168);
    sub_011D4(169);
    sub_011D4(170);
    sub_011D4(171);
    sub_011D4(173);
    InitFly(175, 0, 0);
    InitFly(176, 0, 0);
    InitFly(177, 0, 0);
    sub_011D4(179);
    sub_011D4(180);
    sub_011D4(182);
    sub_011D4(183);
    sub_011D4(189);
    sub_011D4(191);
    sub_011D4(219);
    sub_011D4(220);
    InitFly(222, 0, 0);
    sub_011D4(223);
    sub_011D4(224);
    sub_011D4(225);
    sub_030A3();
    SpawnGimmickModels();
    InitMysterySpace(192, 241, 2.0f);
    InitMysterySpace(193, 242, 2.0f);
    InitMysterySpace(194, 243, 2.0f);
    InitMysterySpace(195, 244, 2.0f);
    sub_0073E();
    SetActorFlags(GetActor(208), ACTOR_FLAG_TRIGGER_STANDING);
    InitSnake(GetActor(204), GetActor(209), 32231, 55.0f, 60.0f);
    SetActorFlags(GetActor(210), ACTOR_FLAG_TRIGGER_STANDING);
    InitSnake(GetActor(205), GetActor(211), 32231, 47.0f, 51.5f);
    SetActorFlags(GetActor(212), ACTOR_FLAG_TRIGGER_STANDING);
    InitSnake(GetActor(206), GetActor(213), 32231, 50.2f, 36.2f);
    SetActorFlags(GetActor(214), ACTOR_FLAG_TRIGGER_STANDING);
    InitSnake(GetActor(207), GetActor(215), 32231, 57.2f, 33.5f);
    SetActorFlags(GetActor(236), ACTOR_FLAG_TRIGGER_STANDING);
    InitSnake(GetActor(226), GetActor(231), 32231, 14.0f, 28.5f);
    SetActorFlags(GetActor(237), ACTOR_FLAG_TRIGGER_STANDING);
    InitSnake(GetActor(227), GetActor(232), 32231, 31.5f, 11.0f);
    SetActorFlags(GetActor(238), ACTOR_FLAG_TRIGGER_STANDING);
    InitSnake(GetActor(228), GetActor(233), 32231, 41.0f, 23.0f);
    SetActorFlags(GetActor(239), ACTOR_FLAG_TRIGGER_STANDING);
    InitSnake(GetActor(229), GetActor(234), 32231, 58.0f, 56.0f);
    SetActorFlags(GetActor(240), ACTOR_FLAG_TRIGGER_STANDING);
    InitSnake(GetActor(230), GetActor(235), 32231, 62.0f, 35.0f);
    end;
}

sub_091C0() {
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

sub_09226(arg0) {
    var local_2, local_3, local_4;
    if (arg0 >= 0) {
        SetCpuAimPoint(arg0);
        local_2 = ReadSearchTableWord(arg0, 0);
        local_3 = ReadSearchTableWord(arg0, 1);
        local_4 = ReadSearchTableWord(arg0, 2);
        AimAt(local_2, local_3, local_4);
        sub_09891();
    } else {
        AimAtAimTarget();
        SetCpuAimPoint(-1);
        sub_09DC9();
    }
    EndCpuAim();
    return;
}

sub_09291(arg0) {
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

sub_092E4(arg0) {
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

sub_093AE(arg0) {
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

sub_093F8(arg0) {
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
                if (!(!sub_09291(local_7))) {
                    local_6 = AimDistanceXZ();
                    if (local_5 >= local_6 && sub_097C1()) {
                        local_7 = sub_093AE(local_6) + sub_092E4(local_7);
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

sub_094F0(arg0) {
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
                    if (sub_097C1()) {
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

sub_0966F(arg0) {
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

sub_0973B() {
    var local_2, local_3, local_4;
    local_3 = ShotRange();
    local_4 = TargetDistanceXZ();
    if (local_3 > local_4) {
        if (local_4 * 0.5f > LandingDistanceXZ()) {
            sub_09DC9();
            g_landingDistance = LandingDistanceXZ();
            if (local_4 * 0.5f < g_landingDistance) {
                if (sub_09891()) {
                    return 1;
                }
            }
        } else {
            local_2 = sub_09891();
        }
    } else {
        local_2 = 0;
    }
    return local_2;
}

sub_097C1() {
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
        sub_09C02();
        local_3 = sub_09AAD();
    }
    SetShotAngle(local_5);
    SetShotSpeed(local_6);
    local_2 = local_3;
    return local_2;
}

sub_09891() {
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
        sub_09C02();
        sub_09928();
        sub_09CC3();
        CloseEventMessageWidget();
    }
    CloseEventMessageWidget();
    return;
}

sub_09928() {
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
        sub_09BDA(g_landingDistance);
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
            sub_09D53();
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

sub_09BDA(arg0) {
    var local_2;
    local_2 = LandingToAimAngle();
    if (fabsf(local_2) >= 0.5f) {
        TurnAim(local_2);
    }
    return;
}

sub_09C02() {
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

sub_09CC3() {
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

sub_09D53() {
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

sub_09DC9() {
    var local_2, local_3, local_4, local_5;
    g_aimDistance = AimDistanceXZ();
    g_landingDistance = LandingDistanceXZ();
    local_2 = g_landingDistance;
    local_4 = ShotAngle();
    do {
        local_3 = local_2;
        local_5 = local_4;
        local_4 = AddShotAngle(-1.0f);
        sub_09BDA(local_2);
        SimulateShot();
        local_2 = LandingDistanceXZ();
    } while (local_2 > local_3 && local_2 < g_aimDistance);
    SetShotAngle(local_5);
    return;
}

event_42(arg0, arg1) {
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
        if (!sub_0973B()) {
            local_2 = sub_093F8(10.0f);
        }
        break;
    case 1:
        if (!sub_0973B()) {
            local_2 = sub_093F8(10.0f);
        }
        break;
    case 2:
        if (!sub_0973B()) {
            local_2 = sub_093F8(10.0f);
        }
        break;
    case 3:
        if (!sub_0973B()) {
            local_2 = sub_093F8(10.0f);
        }
        break;
    case 4:
        if (!sub_0973B()) {
            local_2 = sub_093F8(10.0f);
        }
        break;
    case 5:
        if (!sub_0973B()) {
            local_2 = sub_093F8(10.0f);
        }
        break;
    case 6:
        if (!sub_0973B()) {
            local_2 = sub_0966F(10.0f);
        }
        break;
    case 7:
        if (!sub_0973B()) {
            local_2 = sub_0966F(10.0f);
        }
        break;
    }
    sub_09226(1 | HI);
    end;
}

event_43(arg0, arg1) {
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
        if (!sub_0973B()) {
            local_2 = sub_093F8(10.0f);
        }
        break;
    case 1:
        if (!sub_0973B()) {
            local_2 = sub_093F8(10.0f);
        }
        break;
    case 2:
        if (!sub_0973B()) {
            local_2 = sub_093F8(10.0f);
        }
        break;
    case 3:
        if (!sub_0973B()) {
            local_2 = sub_093F8(10.0f);
        }
        break;
    case 4:
        if (!sub_0973B()) {
            local_2 = sub_093F8(10.0f);
        }
        break;
    case 5:
        if (!sub_0973B()) {
            local_2 = sub_093F8(10.0f);
        }
        break;
    case 6:
        if (!sub_0973B()) {
            local_2 = sub_0966F(10.0f);
        }
        break;
    case 7:
        if (!sub_0973B()) {
            local_2 = sub_0966F(10.0f);
        }
        break;
    }
    sub_09226(1 | HI);
    end;
}

event_44(arg0, arg1) {
    var local_2, local_3;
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
    sub_091C0();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_093F8(90.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_093F8(90.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_093F8(90.0f);
        break;
    case 3:
        g_preferredDistance = 0;
        local_2 = sub_093F8(45.0f);
        break;
    case 4:
        if (!sub_0973B()) {
            local_2 = sub_093F8(30.0f);
        }
        break;
    case 5:
        if (!sub_0973B()) {
            local_2 = sub_093F8(30.0f);
        }
        break;
    case 6:
        if (!sub_0973B()) {
            local_2 = sub_093F8(30.0f);
        }
        break;
    case 7:
        if (!sub_0973B()) {
            local_2 = sub_0966F(20.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_09226(local_2);
    end;
}

event_45(arg0, arg1) {
    var local_2, local_3;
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
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_093F8(30.0f);
        break;
    case 1:
        local_2 = sub_093F8(30.0f);
        break;
    case 2:
        local_2 = sub_093F8(30.0f);
        break;
    case 3:
        if (!sub_0973B()) {
            local_2 = sub_093F8(30.0f);
        }
        break;
    case 4:
        if (!sub_0973B()) {
            local_2 = sub_093F8(30.0f);
        }
        break;
    case 5:
        if (!sub_0973B()) {
            local_2 = sub_093F8(30.0f);
        }
        break;
    case 6:
        if (!sub_0973B()) {
            local_2 = sub_093F8(30.0f);
        }
        break;
    case 7:
        if (!sub_0973B()) {
            local_2 = sub_093F8(20.0f);
        }
        break;
    }
    sub_09226(local_2);
    end;
}

event_46(arg0, arg1) {
    var local_2, local_3;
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
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_093F8(30.0f);
        break;
    case 1:
        local_2 = sub_093F8(30.0f);
        break;
    case 2:
        local_2 = sub_093F8(90.0f);
        break;
    case 3:
        if (!sub_0973B()) {
            local_2 = sub_093F8(30.0f);
        }
        break;
    case 4:
        if (!sub_0973B()) {
            local_2 = sub_093F8(30.0f);
        }
        break;
    case 5:
        if (!sub_0973B()) {
            local_2 = sub_093F8(30.0f);
        }
        break;
    case 6:
        if (!sub_0973B()) {
            local_2 = sub_093F8(30.0f);
        }
        break;
    case 7:
        if (!sub_0973B()) {
            local_2 = sub_093F8(20.0f);
        }
        break;
    }
    sub_09226(local_2);
    end;
}

event_47(arg0, arg1) {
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
        local_2 = sub_093F8(80.0f);
        break;
    case 1:
        local_2 = sub_093F8(180.0f);
        break;
    case 2:
        local_2 = sub_093F8(180.0f);
        break;
    case 3:
        if (!sub_0973B()) {
            local_2 = sub_0966F(20.0f);
        }
        break;
    case 4:
        if (!sub_0973B()) {
            local_2 = sub_0966F(10.0f);
        }
        break;
    case 5:
        if (!sub_0973B()) {
            local_2 = sub_0966F(10.0f);
        }
        break;
    case 6:
        if (!sub_0973B()) {
            local_2 = sub_0966F(10.0f);
        }
        break;
    case 7:
        if (!sub_0973B()) {
            local_2 = sub_0966F(180.0f);
        }
        break;
    }
    sub_09226(local_2);
    end;
}

event_48(arg0, arg1) {
    var local_2, local_3;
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
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 11.0f;
        local_2 = sub_093F8(30.0f);
        break;
    case 1:
        local_2 = sub_094F0(30.0f);
        break;
    case 2:
        local_2 = sub_093F8(30.0f);
        break;
    case 3:
        local_2 = sub_093F8(30.0f);
        break;
    case 4:
        local_2 = sub_093F8(30.0f);
        break;
    case 5:
        local_2 = sub_093F8(30.0f);
        break;
    case 6:
        local_2 = sub_093F8(30.0f);
        break;
    case 7:
        local_2 = sub_093F8(30.0f);
        break;
    }
    sub_09226(local_2);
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
    g_dislikedKind1 = 1006;
    g_dislikedKind2 = 1007;
    g_preferredDistance = 20.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 10 + 11);
        local_2 = sub_093F8(30.0f);
        break;
    case 1:
        local_2 = sub_094F0(30.0f);
        break;
    case 2:
        local_2 = sub_093F8(30.0f);
        break;
    case 3:
        local_2 = sub_093F8(30.0f);
        break;
    case 4:
        local_2 = sub_093F8(30.0f);
        break;
    case 5:
        local_2 = sub_093F8(30.0f);
        break;
    case 6:
        local_2 = sub_093F8(30.0f);
        break;
    case 7:
        if (!sub_0973B()) {
            local_2 = sub_093F8(30.0f);
        }
        break;
    }
    sub_09226(local_2);
    end;
}

event_50(arg0, arg1) {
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
    sub_091C0();
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 10 + 4);
        local_2 = sub_093F8(90.0f);
        break;
    case 1:
        local_2 = sub_093F8(60.0f);
        break;
    case 2:
        local_2 = sub_093F8(45.0f);
        break;
    case 3:
        local_2 = sub_093F8(30.0f);
        break;
    case 4:
        if (!sub_0973B()) {
            local_2 = sub_0966F(20.0f);
        }
        break;
    case 5:
        if (!sub_0973B()) {
            local_2 = sub_0966F(10.0f);
        }
        break;
    case 6:
        if (!sub_0973B()) {
            local_2 = sub_0966F(10.0f);
        }
        break;
    case 7:
        if (!sub_0973B()) {
            local_2 = sub_0966F(180.0f);
        }
        break;
    }
    sub_09226(local_2);
    end;
}

event_51(arg0, arg1) {
    var local_2, local_3;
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
    sub_091C0();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_093F8(40.0f);
        break;
    case 1:
        if (!sub_0973B()) {
            local_2 = sub_093F8(30.0f);
        }
        break;
    case 2:
        local_2 = sub_093F8(20.0f);
        break;
    case 3:
        if (!sub_0973B()) {
            local_2 = sub_093F8(20.0f);
        }
        break;
    case 4:
        if (!sub_0973B()) {
            local_2 = sub_093F8(20.0f);
        }
        break;
    case 5:
        if (!sub_0973B()) {
            local_2 = sub_093F8(15.0f);
        }
        break;
    case 6:
        if (!sub_0973B()) {
            local_2 = sub_093F8(15.0f);
        }
        break;
    case 7:
        if (!sub_0973B()) {
            local_2 = sub_093F8(15.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_09226(local_2);
    end;
}

event_52(arg0, arg1) {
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
        local_2 = sub_093F8(45.0f);
        break;
    case 1:
        local_2 = sub_093F8(45.0f);
        break;
    case 2:
        local_2 = sub_093F8(45.0f);
        break;
    case 3:
        if (!sub_0973B()) {
            local_2 = sub_0966F(20.0f);
        }
        break;
    case 4:
        if (!sub_0973B()) {
            local_2 = sub_0966F(10.0f);
        }
        break;
    case 5:
        if (!sub_0973B()) {
            local_2 = sub_0966F(10.0f);
        }
        break;
    case 6:
        if (!sub_0973B()) {
            local_2 = sub_0966F(10.0f);
        }
        break;
    case 7:
        if (!sub_0973B()) {
            local_2 = sub_0966F(180.0f);
        }
        break;
    }
    sub_09226(local_2);
    end;
}

event_53(arg0, arg1) {
    var local_2, local_3;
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
    sub_091C0();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_093F8(30.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_093F8(30.0f);
        break;
    case 2:
        if (!sub_0973B()) {
            local_2 = sub_093F8(15.0f);
        }
        break;
    case 3:
        if (!sub_0973B()) {
            local_2 = sub_093F8(15.0f);
        }
        break;
    case 4:
        if (!sub_0973B()) {
            local_2 = sub_093F8(15.0f);
        }
        break;
    case 5:
        if (!sub_0973B()) {
            local_2 = sub_093F8(15.0f);
        }
        break;
    case 6:
        if (!sub_0973B()) {
            local_2 = sub_0966F(15.0f);
        }
        break;
    case 7:
        if (!sub_0973B()) {
            local_2 = sub_0966F(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_09226(local_2);
    end;
}

event_54(arg0, arg1) {
    var local_2, local_3;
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
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_093F8(30.0f);
        break;
    case 1:
        local_2 = sub_093F8(30.0f);
        break;
    case 2:
        if (!sub_0973B()) {
            local_2 = sub_093F8(20.0f);
        }
        break;
    case 3:
        if (!sub_0973B()) {
            local_2 = sub_093F8(20.0f);
        }
        break;
    case 4:
        if (!sub_0973B()) {
            local_2 = sub_093F8(10.0f);
        }
        break;
    case 5:
        if (!sub_0973B()) {
            local_2 = sub_093F8(10.0f);
        }
        break;
    case 6:
        if (!sub_0973B()) {
            local_2 = sub_093F8(10.0f);
        }
        break;
    case 7:
        if (!sub_0973B()) {
            local_2 = sub_093F8(10.0f);
        }
        break;
    }
    sub_09226(local_2);
    end;
}

event_55(arg0, arg1) {
    var local_2, local_3;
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
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
        g_preferredDistance = 15.0f;
        local_2 = sub_093F8(180.0f);
        break;
    case 1:
        local_2 = sub_094F0(40.0f);
        break;
    case 2:
        if (!sub_0973B()) {
            local_2 = sub_093F8(30.0f);
        }
        break;
    case 3:
        if (!sub_0973B()) {
            local_2 = sub_093F8(30.0f);
        }
        break;
    case 4:
        if (!sub_0973B()) {
            local_2 = sub_093F8(30.0f);
        }
        break;
    case 5:
        if (!sub_0973B()) {
            local_2 = sub_093F8(30.0f);
        }
        break;
    case 6:
        if (!sub_0973B()) {
            local_2 = sub_093F8(30.0f);
        }
        break;
    case 7:
        if (!sub_0973B()) {
            local_2 = sub_093F8(30.0f);
        }
        break;
    }
    sub_09226(local_2);
    end;
}

event_56(arg0, arg1) {
    var local_2, local_3;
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
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
        g_preferredDistance = 15.0f;
        local_2 = sub_093F8(180.0f);
        break;
    case 1:
        local_2 = sub_094F0(40.0f);
        break;
    case 2:
        if (!sub_0973B()) {
            local_2 = sub_093F8(30.0f);
        }
        break;
    case 3:
        if (!sub_0973B()) {
            local_2 = sub_093F8(30.0f);
        }
        break;
    case 4:
        if (!sub_0973B()) {
            local_2 = sub_093F8(30.0f);
        }
        break;
    case 5:
        if (!sub_0973B()) {
            local_2 = sub_093F8(30.0f);
        }
        break;
    case 6:
        if (!sub_0973B()) {
            local_2 = sub_093F8(30.0f);
        }
        break;
    case 7:
        if (!sub_0973B()) {
            local_2 = sub_093F8(30.0f);
        }
        break;
    }
    sub_09226(local_2);
    end;
}

event_57(arg0, arg1) {
    var local_2, local_3;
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
    sub_091C0();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_093F8(40.0f);
        break;
    case 1:
        g_preferredDistance = 14.0f;
        local_2 = sub_093F8(30.0f);
        break;
    case 2:
        g_preferredDistance = 14.0f;
        local_2 = sub_093F8(30.0f);
        break;
    case 3:
        g_preferredDistance = 14.0f;
        local_2 = sub_093F8(30.0f);
        break;
    case 4:
        if (!sub_0973B()) {
            local_2 = sub_093F8(15.0f);
        }
        break;
    case 5:
        if (!sub_0973B()) {
            local_2 = sub_093F8(15.0f);
        }
        break;
    case 6:
        if (!sub_0973B()) {
            local_2 = sub_0966F(15.0f);
        }
        break;
    case 7:
        if (!sub_0973B()) {
            local_2 = sub_0966F(180.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_09226(local_2);
    end;
}

event_58(arg0, arg1) {
    var local_2, local_3;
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
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_093F8(180.0f);
        break;
    case 1:
        local_2 = sub_093F8(40.0f);
        break;
    case 2:
        local_2 = sub_093F8(30.0f);
        break;
    case 3:
        if (!sub_0973B()) {
            local_2 = sub_0966F(20.0f);
        }
        break;
    case 4:
        if (!sub_0973B()) {
            local_2 = sub_0966F(10.0f);
        }
        break;
    case 5:
        if (!sub_0973B()) {
            local_2 = sub_0966F(10.0f);
        }
        break;
    case 6:
        if (!sub_0973B()) {
            local_2 = sub_0966F(10.0f);
        }
        break;
    case 7:
        if (!sub_0973B()) {
            local_2 = sub_0966F(180.0f);
        }
        break;
    }
    sub_09226(local_2);
    end;
}

event_59(arg0, arg1) {
    var local_2, local_3;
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
    sub_091C0();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_093F8(180.0f);
        break;
    case 1:
        SetCpuPowerTarget(0.96f + RandomFloat() * 0.01f);
        g_preferredDistance = 0;
        local_2 = sub_093F8(30.0f);
        break;
    case 2:
        g_preferredDistance = 18.0f;
        local_2 = sub_093F8(30.0f);
        break;
    case 3:
        g_preferredDistance = 10.0f;
        local_2 = sub_093F8(30.0f);
        break;
    case 4:
        if (!sub_0973B()) {
            local_2 = sub_093F8(30.0f);
        } else if (g_targetKind == 1000) {
            SetCpuPowerTarget(0.88f + RandomFloat() * 0.01f);
        }
        break;
    case 5:
        if (!sub_0973B()) {
            local_2 = sub_093F8(30.0f);
        } else if (g_targetKind == 1000) {
            SetCpuPowerTarget(0.88f + RandomFloat() * 0.01f);
        }
        break;
    case 6:
        if (!sub_0973B()) {
            local_2 = sub_093F8(15.0f);
        } else if (g_targetKind == 1000) {
            SetCpuPowerTarget(0.88f + RandomFloat() * 0.01f);
        }
        break;
    case 7:
        if (!sub_0973B()) {
            local_2 = sub_093F8(15.0f);
        } else if (g_targetKind == 1000) {
            SetCpuPowerTarget(0.88f + RandomFloat() * 0.01f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_09226(local_2);
    end;
}

event_60(arg0, arg1) {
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
        local_2 = sub_093F8(180.0f);
        break;
    case 1:
        local_2 = sub_093F8(180.0f);
        break;
    case 2:
        local_2 = sub_093F8(180.0f);
        break;
    case 3:
        if (!sub_0973B()) {
            local_2 = sub_0966F(20.0f);
        }
        break;
    case 4:
        if (!sub_0973B()) {
            local_2 = sub_0966F(10.0f);
        }
        break;
    case 5:
        if (!sub_0973B()) {
            local_2 = sub_0966F(10.0f);
        }
        break;
    case 6:
        if (!sub_0973B()) {
            local_2 = sub_0966F(10.0f);
        }
        break;
    case 7:
        if (!sub_0973B()) {
            local_2 = sub_0966F(180.0f);
        }
        break;
    }
    sub_09226(local_2);
    end;
}

event_61(arg0, arg1) {
    var local_2, local_3;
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
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 5 + 15);
        local_2 = sub_093F8(30.0f);
        break;
    case 1:
        local_2 = sub_094F0(30.0f);
        break;
    case 2:
        local_2 = sub_093F8(40.0f);
        break;
    case 3:
        local_2 = sub_093F8(40.0f);
        break;
    case 4:
        local_2 = sub_093F8(40.0f);
        break;
    case 5:
        local_2 = sub_093F8(30.0f);
        break;
    case 6:
        local_2 = sub_093F8(30.0f);
        break;
    case 7:
        if (!sub_0973B()) {
            local_2 = sub_093F8(30.0f);
        }
        break;
    }
    sub_09226(local_2);
    end;
}

event_62(arg0, arg1) {
    var local_2, local_3;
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
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_093F8(30.0f);
        break;
    case 1:
        local_2 = sub_093F8(30.0f);
        break;
    case 2:
        local_2 = sub_093F8(30.0f);
        break;
    case 3:
        local_2 = sub_093F8(30.0f);
        break;
    case 4:
        local_2 = sub_093F8(30.0f);
        break;
    case 5:
        local_2 = sub_093F8(30.0f);
        break;
    case 6:
        local_2 = sub_093F8(20.0f);
        break;
    case 7:
        local_2 = sub_093F8(20.0f);
        break;
    }
    sub_09226(local_2);
    end;
}

event_63(arg0, arg1) {
    var local_2, local_3;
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
    sub_091C0();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_093F8(90.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_093F8(45.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_093F8(30.0f);
        break;
    case 3:
        if (!sub_0973B()) {
            local_2 = sub_093F8(30.0f);
        }
        break;
    case 4:
        if (!sub_0973B()) {
            local_2 = sub_093F8(20.0f);
        }
        break;
    case 5:
        if (!sub_0973B()) {
            local_2 = sub_093F8(15.0f);
        }
        break;
    case 6:
        if (!sub_0973B()) {
            local_2 = sub_093F8(15.0f);
        }
        break;
    case 7:
        if (!sub_0973B()) {
            local_2 = sub_093F8(15.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_09226(local_2);
    end;
}

event_64(arg0, arg1) {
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
    g_preferredDistance = 10.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        SetCpuPowerTarget(0.94f + RandomFloat() * 0.03f);
        local_2 = sub_093F8(90.0f);
        break;
    case 1:
        local_2 = sub_093F8(60.0f);
        break;
    case 2:
        local_2 = sub_093F8(30.0f);
        break;
    case 3:
        if (!sub_0973B()) {
            local_2 = sub_0966F(20.0f);
        }
        break;
    case 4:
        if (!sub_0973B()) {
            local_2 = sub_0966F(10.0f);
        }
        break;
    case 5:
        if (!sub_0973B()) {
            local_2 = sub_0966F(10.0f);
        }
        break;
    case 6:
        if (!sub_0973B()) {
            local_2 = sub_0966F(10.0f);
        }
        break;
    case 7:
        if (!sub_0973B()) {
            local_2 = sub_0966F(180.0f);
        }
        break;
    }
    sub_09226(local_2);
    end;
}

event_65(arg0, arg1) {
    var local_2, local_3;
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
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 6 + 15);
        local_2 = sub_093F8(30.0f);
        break;
    case 1:
        if (!sub_0973B()) {
            local_2 = sub_094F0(30.0f);
        }
        break;
    case 2:
        if (!sub_0973B()) {
            local_2 = sub_093F8(30.0f);
        }
        break;
    case 3:
        if (!sub_0973B()) {
            local_2 = sub_093F8(30.0f);
        }
        break;
    case 4:
        if (!sub_0973B()) {
            local_2 = sub_093F8(30.0f);
        }
        break;
    case 5:
        if (!sub_0973B()) {
            local_2 = sub_093F8(30.0f);
        }
        break;
    case 6:
        if (!sub_0973B()) {
            local_2 = sub_093F8(30.0f);
        }
        break;
    case 7:
        if (!sub_0973B()) {
            local_2 = sub_093F8(30.0f);
        }
        break;
    }
    sub_09226(local_2);
    end;
}

sub_0C026() {
    var local_2, local_3, local_4, local_5, local_6, local_7;
    local_4 = PlayerCount();
    local_6 = AimZone();
    local_7 = StartZone();
    if (local_7 == 1 && local_6 == 2) {
        g_aimPointTable = 73;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case 0:
                    local_5 = 41936;
                    break;
                case 1:
                    local_5 = 41936;
                    break;
                case 2:
                    local_5 = 42621;
                    break;
                case 3:
                    local_5 = 41936;
                    break;
                case 4:
                    local_5 = 41213;
                    break;
                case 5:
                    local_5 = 41936;
                    break;
                case 6:
                    local_5 = 42621;
                    break;
                case 7:
                    local_5 = 41213;
                    break;
                case 8:
                    local_5 = 41936;
                    break;
                case 9:
                    local_5 = 41936;
                    break;
                case 10:
                    local_5 = 42621;
                    break;
                case 11:
                    local_5 = 41213;
                    break;
                case 12:
                    local_5 = 42621;
                    break;
                case 13:
                    local_5 = 41213;
                    break;
                case 14:
                    local_5 = 41936;
                    break;
                case 15:
                    local_5 = 42621;
                    break;
                case 16:
                    local_5 = 41936;
                    break;
                case 17:
                    local_5 = 41213;
                    break;
                case 18:
                    local_5 = 41936;
                    break;
                case 19:
                    local_5 = 42621;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 1 && local_6 == 3) {
        g_aimPointTable = 74;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case 0:
                    local_5 = 41584;
                    break;
                case 1:
                    local_5 = 41584;
                    break;
                case 2:
                    local_5 = 42925;
                    break;
                case 3:
                    local_5 = 43589;
                    break;
                case 4:
                    local_5 = 41584;
                    break;
                case 5:
                    local_5 = 41584;
                    break;
                case 6:
                    local_5 = 43589;
                    break;
                case 7:
                    local_5 = 43589;
                    break;
                case 8:
                    local_5 = 42925;
                    break;
                case 9:
                    local_5 = 43589;
                    break;
                case 10:
                    local_5 = 41584;
                    break;
                case 11:
                    local_5 = 42925;
                    break;
                case 12:
                    local_5 = 41584;
                    break;
                case 13:
                    local_5 = 42925;
                    break;
                case 14:
                    local_5 = 41584;
                    break;
                case 15:
                    local_5 = 42925;
                    break;
                case 16:
                    local_5 = 41584;
                    break;
                case 17:
                    local_5 = 42925;
                    break;
                case 18:
                    local_5 = 41584;
                    break;
                case 19:
                    local_5 = 42925;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 2 && local_6 == 1) {
        g_aimPointTable = 75;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case 0:
                    local_5 = 44667;
                    break;
                case 1:
                    local_5 = 44667;
                    break;
                case 2:
                    local_5 = 45391;
                    break;
                case 3:
                    local_5 = 44291;
                    break;
                case 4:
                    local_5 = 45391;
                    break;
                case 5:
                    local_5 = 44667;
                    break;
                case 6:
                    local_5 = 45391;
                    break;
                case 7:
                    local_5 = 44291;
                    break;
                case 8:
                    local_5 = 44667;
                    break;
                case 9:
                    local_5 = 44291;
                    break;
                case 10:
                    local_5 = 44667;
                    break;
                case 11:
                    local_5 = 44667;
                    break;
                case 12:
                    local_5 = 45006;
                    break;
                case 13:
                    local_5 = 44291;
                    break;
                case 14:
                    local_5 = 45006;
                    break;
                case 15:
                    local_5 = 44291;
                    break;
                case 16:
                    local_5 = 44667;
                    break;
                case 17:
                    local_5 = 45006;
                    break;
                case 18:
                    local_5 = 44291;
                    break;
                case 19:
                    local_5 = 45006;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 2 && local_6 == 3) {
        g_aimPointTable = 76;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case 0:
                    local_5 = 46166;
                    break;
                case 1:
                    local_5 = 41584;
                    break;
                case 2:
                    local_5 = 42925;
                    break;
                case 3:
                    local_5 = 42925;
                    break;
                case 4:
                    local_5 = 41584;
                    break;
                case 5:
                    local_5 = 41584;
                    break;
                case 6:
                    local_5 = 46166;
                    break;
                case 7:
                    local_5 = 42925;
                    break;
                case 8:
                    local_5 = 41584;
                    break;
                case 9:
                    local_5 = 41584;
                    break;
                case 10:
                    local_5 = 42925;
                    break;
                case 11:
                    local_5 = 42925;
                    break;
                case 12:
                    local_5 = 41584;
                    break;
                case 13:
                    local_5 = 42925;
                    break;
                case 14:
                    local_5 = 46166;
                    break;
                case 15:
                    local_5 = 41584;
                    break;
                case 16:
                    local_5 = 42925;
                    break;
                case 17:
                    local_5 = 46166;
                    break;
                case 18:
                    local_5 = 41584;
                    break;
                case 19:
                    local_5 = 46166;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 3 && local_6 == 1) {
        g_aimPointTable = 77;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case 0:
                    local_5 = 47761;
                    break;
                case 1:
                    local_5 = 47761;
                    break;
                case 2:
                    local_5 = 47436;
                    break;
                case 3:
                    local_5 = 47436;
                    break;
                case 4:
                    local_5 = 46499;
                    break;
                case 5:
                    local_5 = 47761;
                    break;
                case 6:
                    local_5 = 47436;
                    break;
                case 7:
                    local_5 = 47761;
                    break;
                case 8:
                    local_5 = 46499;
                    break;
                case 9:
                    local_5 = 46499;
                    break;
                case 10:
                    local_5 = 47761;
                    break;
                case 11:
                    local_5 = 47436;
                    break;
                case 12:
                    local_5 = 47761;
                    break;
                case 13:
                    local_5 = 46499;
                    break;
                case 14:
                    local_5 = 47436;
                    break;
                case 15:
                    local_5 = 47761;
                    break;
                case 16:
                    local_5 = 46499;
                    break;
                case 17:
                    local_5 = 46499;
                    break;
                case 18:
                    local_5 = 47761;
                    break;
                case 19:
                    local_5 = 46499;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    } else {
        g_aimPointTable = 78;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case 0:
                    local_5 = 48451;
                    break;
                case 1:
                    local_5 = 48078;
                    break;
                case 2:
                    local_5 = 48823;
                    break;
                case 3:
                    local_5 = 48078;
                    break;
                case 4:
                    local_5 = 48823;
                    break;
                case 5:
                    local_5 = 48078;
                    break;
                case 6:
                    local_5 = 42925;
                    break;
                case 7:
                    local_5 = 48823;
                    break;
                case 8:
                    local_5 = 48078;
                    break;
                case 9:
                    local_5 = 48078;
                    break;
                case 10:
                    local_5 = 48823;
                    break;
                case 11:
                    local_5 = 48823;
                    break;
                case 12:
                    local_5 = 48451;
                    break;
                case 13:
                    local_5 = 48823;
                    break;
                case 14:
                    local_5 = 48078;
                    break;
                case 15:
                    local_5 = 48823;
                    break;
                case 16:
                    local_5 = 48451;
                    break;
                case 17:
                    local_5 = 48823;
                    break;
                case 18:
                    local_5 = 48451;
                    break;
                case 19:
                    local_5 = 48823;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    }
    return;
}
