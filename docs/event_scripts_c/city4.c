// city4.db: 52 events, 40 subroutines (tools/kerovm_decompile.py)

sub_008A5(arg0, arg1) {
    var local_2, local_3;
    local_2 = AllocActor(5, arg0, 1 | HI);
    if (local_2) {
        local_3 = AllocRenderSlotEntry(arg0, 9, 0);
        if (!local_3) {
            ReleaseActor(local_2);
            local_2 = 0;
        } else {
            SetActorFlags(local_2, ACTOR_FLAG_DYNAMIC);
            ClearActorFlags(local_2, ACTOR_FLAG_HIDDEN);
            SetActorSubStateWord0x0(local_3, local_2);
            SetActorExtraDataVec3Field0x18(local_3, 0, 1.2f, 0);
            AllocTaskAndApplySpawnTemplateInline1(local_2, 0, 1, 25);
            SetTaskFlags(local_2, 0, PARTICLE_TASK_LOCAL_SPACE);
            AllocTaskAndApplyExtendedSpawnFields2(local_2, 1, 64, 23, GetActor(632));
            SetTaskCone(0, local_2, 1, 1.0f);
            SetTaskFlags(local_2, 1, PARTICLE_TASK_LOCAL_SPACE | PARTICLE_TASK_JITTER_ALONG_VELOCITY);
            AllocTaskAndApplyExtendedSpawnFields2(local_2, 2, 5, 24, GetActor(638));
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

sub_0140F(arg0, arg1, arg2, arg3, arg4) {
    InitActorCode11Config(arg0, arg1, 0.3f, arg2, arg3, arg4, 0.3f);
    return;
}

sub_016E0(arg0, arg1, arg2, arg3, arg4, arg5) {
    StartSceneViewDuel(arg0, arg1, arg2, arg3, arg4, 0, arg5, 1);
    return;
}

sub_01B94(arg0) {
    var local_2;
    local_2 = PlayMode();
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

sub_01ECD(arg0, arg1) {
    var local_2, local_3;
    local_2 = UpdateLevelTallySoundAndCounter(1, arg1);
    local_3 = SpawnNumberPopup(0, 2, 0, local_2, arg0);
    SetNumberPopupMode(local_3, 1, 3.0f, 0);
    AddToLevelTally(local_2);
    return;
}

sub_01F62(arg0, arg1) {
    var local_2, local_3, local_4;
    local_4 = ActiveFrog();
    local_2 = UpdateLevelTallySoundAndCounter(5, arg1);
    local_3 = SpawnNumberPopup(0, 2, 0, local_2, local_4);
    SetNumberPopupMode(local_3, 1, 3.0f, 0);
    SetActorPos(local_3, 0, 0.5f, 0);
    AddToLevelTally(local_2);
    return;
}

sub_02416(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = UpdateLevelTallySoundAndCounter(43, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 3.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_024C8(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = UpdateLevelTallySoundAndCounter(41, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 2.0f, 0);
    SetActorPos(local_4, 0, 0.5f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_0262C(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = UpdateLevelTallySoundAndCounter(7, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 1.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_02737(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = UpdateLevelTallySoundAndCounter(38, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 3.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_02790(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = UpdateLevelTallySoundAndCounter(22, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 3.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_02B12(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = UpdateLevelTallySoundAndCounter(47, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 1.0f, 0);
    SetActorPos(local_4, 0, 0.5f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_02BDD(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = UpdateLevelTallySoundAndCounter(24, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 3.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_02C8F(arg0) {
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
            sub_054F8();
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

sub_03046() {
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

sub_05392() {
    var local_2, local_3, local_4, local_5;
    local_2 = AimZone();
    local_3 = ActivePlayerCharacter();
    local_4 = ActivePlayerGimmick1();
    local_5 = ActivePlayerGimmick2();
    switch (local_2) {
    case 1:
        SetActorPos(local_3, 25.92f, 4.0f, 12.71f);
        if (local_4) {
            SetActorPos(local_4, 25.92f, 4.0f, 12.71f);
        }
        if (local_5) {
            SetActorPos(local_5, 25.92f, 4.0f, 12.71f);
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
        SetActorPos(local_3, 77.5f, 7.0f, 33.0f);
        if (local_4) {
            SetActorPos(local_4, 77.5f, 7.0f, 33.0f);
        }
        if (local_5) {
            SetActorPos(local_5, 77.5f, 7.0f, 33.0f);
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
        SetActorPos(local_3, 17.33f, 10.0f, 60.7f);
        if (local_4) {
            SetActorPos(local_4, 17.33f, 10.0f, 60.7f);
        }
        if (local_5) {
            SetActorPos(local_5, 17.33f, 10.0f, 60.7f);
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

sub_054F8() {
    var local_2, local_3, local_4, local_5, local_6, local_7, local_8, local_9, local_10, local_11, local_12, local_13, local_14, local_15, local_16;
    sub_05392();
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
        AxisAngleToSceneRotation(-0.426f, -0.904f, 0.005f, 0.546f);
        SetVecXYZ(24.14f, 4.85f, 9.79f);
        FaceToward(local_7, 24.14f, 4.85f, 9.79f);
        if (local_11) {
            FaceToward(local_11, 24.14f, 4.85f, 9.79f);
        }
        if (local_12) {
            FaceToward(local_12, 24.14f, 4.85f, 9.79f);
        }
        break;
    case 2:
        AxisAngleToSceneRotation(-0.102f, 0.985f, -0.133f, 1.577f);
        SetVecXYZ(80.89f, 7.92f, 32.93f);
        FaceToward(local_7, 80.89f, 7.92f, 32.93f);
        if (local_11) {
            FaceToward(local_11, 80.89f, 7.92f, 32.93f);
        }
        if (local_12) {
            FaceToward(local_12, 80.89f, 7.92f, 32.93f);
        }
        break;
    case 3:
        AxisAngleToSceneRotation(0.082f, 0.99f, -0.112f, 3.931f);
        SetVecXYZ(15.24f, 10.85f, 62.72f);
        FaceToward(local_7, 15.24f, 10.85f, 62.72f);
        if (local_11) {
            FaceToward(local_11, 15.24f, 10.85f, 62.72f);
        }
        if (local_12) {
            FaceToward(local_12, 15.24f, 10.85f, 62.72f);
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
            StartScript(12706, local_7, local_6);
            break;
        case 1:
            StartScript(13790, local_7, local_6);
            break;
        case 2:
            StartScript(15175, local_7, local_6);
            break;
        case 3:
            StartScript(12984, local_7, local_6);
            break;
        case 4:
            StartScript(13387, local_7, local_6);
            break;
        case 7:
            StartScript(14109, local_7, local_6);
            break;
        case 8:
            StartScript(14316, local_7, local_6);
            break;
        case 5:
            StartScript(14523, local_7, local_6);
            break;
        case 6:
            StartScript(14849, local_7, local_6);
            break;
        case 9:
            StartScript(15389, local_7, local_6);
            break;
        case 10:
            StartScript(15613, local_7, local_6);
            if (local_11) {
                StartScript(15849, local_11, 0);
            }
            if (local_12) {
                StartScript(15849, local_12, 0);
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
            StartScript(16033, local_7, local_6);
            break;
        case 18:
            StartScript(16324, local_7, local_6);
            break;
        case 19:
            StartScript(16496, local_7, local_6);
            break;
        }
    } else if (local_14 == 7) {
        switch (local_16) {
        case 0:
            StartScript(12763, local_7, local_6);
            break;
        case 1:
            StartScript(13889, local_7, local_6);
            break;
        case 2:
            StartScript(15260, local_7, local_6);
            break;
        case 3:
            StartScript(13125, local_7, local_6);
            break;
        case 4:
            StartScript(13528, local_7, local_6);
            break;
        case 7:
            StartScript(14166, local_7, local_6);
            break;
        case 8:
            StartScript(14373, local_7, local_6);
            break;
        case 5:
            StartScript(14622, local_7, local_6);
            break;
        case 6:
            StartScript(14948, local_7, local_6);
            break;
        case 9:
            StartScript(15446, local_7, local_6);
            break;
        case 10:
            StartScript(15673, local_7, local_6);
            if (local_11) {
                StartScript(15896, local_11, 0);
            }
            if (local_12) {
                StartScript(15896, local_12, 0);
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
            StartScript(16132, local_7, local_6);
            break;
        case 18:
            StartScript(16367, local_7, local_6);
            break;
        case 19:
            StartScript(16560, local_7, local_6);
            break;
        }
    } else if (local_14 == 9) {
        switch (local_16) {
        case 0:
            StartScript(12841, local_7, local_6);
            break;
        case 1:
            StartScript(13946, local_7, local_6);
            break;
        case 2:
            StartScript(15275, local_7, local_6);
            break;
        case 3:
            StartScript(13266, local_7, local_6);
            break;
        case 4:
            StartScript(13669, local_7, local_6);
            break;
        case 7:
            StartScript(14223, local_7, local_6);
            break;
        case 8:
            StartScript(14430, local_7, local_6);
            break;
        case 5:
            StartScript(14700, local_7, local_6);
            break;
        case 6:
            StartScript(15026, local_7, local_6);
            break;
        case 9:
            StartScript(15503, local_7, local_6);
            break;
        case 10:
            StartScript(15733, local_7, local_6);
            if (local_11) {
                StartScript(15943, local_11, 0);
            }
            if (local_12) {
                StartScript(15943, local_12, 0);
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
            StartScript(16189, local_7, local_6);
            break;
        case 18:
            StartScript(16410, local_7, local_6);
            break;
        case 19:
            StartScript(16603, local_7, local_6);
            break;
        }
    } else if (local_14 == 10) {
        switch (local_16) {
        case 0:
            StartScript(12898, local_7, local_6);
            break;
        case 1:
            StartScript(14045, local_7, local_6);
            break;
        case 2:
            StartScript(15332, local_7, local_6);
            break;
        case 3:
            StartScript(13323, local_7, local_6);
            break;
        case 4:
            StartScript(13726, local_7, local_6);
            break;
        case 7:
            StartScript(14280, local_7, local_6);
            break;
        case 8:
            StartScript(14487, local_7, local_6);
            break;
        case 5:
            StartScript(14771, local_7, local_6);
            break;
        case 6:
            StartScript(15097, local_7, local_6);
            break;
        case 9:
            StartScript(15560, local_7, local_6);
            break;
        case 10:
            StartScript(15793, local_7, local_6);
            if (local_11) {
                StartScript(15990, local_11, 0);
            }
            if (local_12) {
                StartScript(15990, local_12, 0);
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
            StartScript(16246, local_7, local_6);
            break;
        case 18:
            StartScript(16453, local_7, local_6);
            break;
        case 19:
            StartScript(16646, local_7, local_6);
            break;
        }
    } else {
        switch (local_16) {
        case 0:
            StartScript(12941, local_7, local_6);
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
    sub_02C8F(arg0);
    end;
}

event_1(arg0, arg1) {
    var local_2, local_3;
    local_2 = GetActivePlayer();
    switch (arg0) {
    case 0:
        break;
    case 1:
        sub_024C8(0, 0);
        local_3 = ActiveFrogKind();
        if (local_3 == 7 || local_3 == 10 || local_3 == 14) {
            SetSlotByteField0x70(2);
        } else if (local_3 == 1 || local_3 == 9 || local_3 == 11 || local_3 == 12) {
            SetSlotByteField0x70(3);
        } else {
            SetSlotByteField0x70(4);
        }
        break;
    case 2:
        sub_02416(0, 0);
        if (GetSlotByteField0x84(local_2) != 7 || local_3 != 11 || local_3 != 12) {
            SetSlotByteField0x70(4);
        }
        break;
    case 3:
        sub_0262C(0, 0);
        break;
    case 9:
        sub_02B12(0, 0);
        break;
    }
    end;
}

event_2(arg0, arg1) {
    var local_2;
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(4);
        local_2 = ActiveFrog();
        SetCameraFollowTarget(local_2, 0);
        SetScenePositionFromRotatedOffset(local_2, 0, 4.0f, 7.0f);
        RefreshCameraLookAt();
        break;
    case 2:
        break;
    case 3:
        sub_02790(arg0, 0);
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
    var local_3, local_4;
    local_3 = GetActivePlayer();
    switch (arg1) {
    case 1:
        break;
    case 2:
        LinkRenderSlot(GetActor(64), ActiveFrog(), 1.0f);
        local_4 = ActiveFrogKind();
        if (local_4 == 7) {
            SetSlotByteField0x70(0);
        } else if (local_4 == 9 || local_4 == 11 || local_4 == 12) {
            SetSlotByteField0x70(1);
        } else if (GetSlotByteField0x84(local_3) != 7) {
            SetSlotByteField0x70(5);
        }
        Wait(90);
        break;
    case 3:
        break;
    case 4:
        sub_01F62(arg0, 0);
        break;
    case 5:
        sub_01F62(arg0, 1);
        break;
    case 6:
        break;
    }
    end;
}

event_4(arg0, arg1) {
    AddToLevelTally(arg1);
    end;
}

event_5(arg0, arg1) {
    SetSharedFloatField0x8(8.0f);
    SetSharedFloatField0x4(0);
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
        sub_02737(arg0, 0);
        Wait(15);
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(363));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(364));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(365));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(366));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(367));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(368));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(369));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(370));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(560));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(561));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(562));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(563));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(564));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(565));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(566));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(567));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(568));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(569));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(570));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(571));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(572));
        Wait(30);
        break;
    case 6:
        sub_02737(arg0, 1);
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
            sub_01ECD(arg0, 0);
        } else if (local_2 == 1) {
            SetSlotByteField0x70(1);
            sub_01ECD(arg0, 1);
            sub_0121C(arg0);
        } else if (local_2 == 2) {
            SetSlotByteField0x70(7);
            sub_0121C(arg0);
            sub_01ECD(arg0, 2);
        }
        Wait(10);
        HandOverSceneView(arg0, 0, 1);
        RefreshCameraLookAt();
        break;
    }
    end;
}

event_7(arg0, arg1) {
    var local_4, local_5, local_6, local_7, local_8, local_9, local_10, local_11, local_12;
    local_6 = GetActivePlayer();
    local_5 = ActiveFrog();
    local_7 = ActorField0x1ABits(arg0);
    switch (arg1) {
    case 1:
        if (local_7 == 410) {
            local_8 = 576;
            local_10 = 320.0f;
            local_11 = 330.0f;
            local_12 = 5.5f;
        } else if (local_7 == 411) {
            local_8 = 577;
            local_10 = 310.0f;
            local_11 = 330.0f;
            local_12 = 7.0f;
        } else if (local_7 == 412) {
            local_8 = 578;
            local_10 = 90.0f;
            local_11 = 323.0f;
            local_12 = 6.0f;
        } else if (local_7 == 413) {
            local_8 = 579;
            local_10 = 45.0f;
            local_11 = 330.0f;
            local_12 = 6.0f;
        } else if (local_7 == 414) {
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
        local_4 = GetTimingPressError(0);
        if (GetSlotByteField0x84(local_6) == 15 || GetSlotByteField0x84(local_6) == 7) {
            sub_02BDD(arg0, 5);
        } else if (local_4 == 0) {
            sub_02BDD(arg0, 5);
        } else if (local_4 < 2) {
            sub_02BDD(arg0, 4);
        } else if (local_4 < 10) {
            sub_02BDD(arg0, 3);
        } else if (local_4 < 20) {
            sub_02BDD(arg0, 2);
            if (GetSlotByteField0x84(local_6) != 7) {
                SetSlotByteField0x70(5);
            }
        } else if (local_4 < 30) {
            sub_02BDD(arg0, 1);
            if (GetSlotByteField0x84(local_6) != 7) {
                SetSlotByteField0x70(5);
            }
        } else {
            sub_02BDD(arg0, 0);
            if (GetSlotByteField0x84(local_6) != 7) {
                SetSlotByteField0x70(6);
            }
        }
        if (local_7 == 410) {
            local_9 = 555;
            sub_01B94(16);
        } else if (local_7 == 411) {
            local_9 = 556;
            sub_01B94(17);
        } else if (local_7 == 412) {
            local_9 = 557;
            sub_01B94(18);
        } else if (local_7 == 413) {
            local_9 = 558;
            sub_01B94(19);
        } else if (local_7 == 414) {
            local_9 = 559;
            sub_01B94(20);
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

event_29(arg0, arg1) {
    var local_4, local_5;
    if (CheckMusicEnabled()) {
        DispatchOneArgByFlag1(11, 1);
    }
    SetLevelDataField0x85F8(68);
    sub_03046();
    SetSkyDomePosition(40.0f, 0, 38.0f);
    sub_0AA2A();
    FlagsToChain(GetActor(606), GetActor(607));
    sub_07E24();
    InitActorCode1F(GetActor(415), 50);
    InitActorCode1F(GetActor(416), 50);
    InitActorCode1F(GetActor(417), 50);
    InitActorCode1F(GetActor(418), 50);
    InitActorCode1F(GetActor(419), 50);
    InitActorCode1F(GetActor(420), 50);
    InitActorCode1F(GetActor(421), 10);
    InitActorCode1F(GetActor(422), 50);
    InitActorCode1F(GetActor(423), 50);
    InitActorCode1F(GetActor(424), 50);
    InitActorCode1F(GetActor(425), 50);
    InitActorCode1F(GetActor(426), 50);
    InitActorCode1F(GetActor(427), 50);
    InitActorCode1F(GetActor(428), 50);
    InitActorCode1F(GetActor(429), 50);
    InitActorCode1F(GetActor(434), 10);
    InitActorCode1F(GetActor(435), 10);
    InitActorCode1F(GetActor(436), 10);
    InitActorCode1F(GetActor(437), 10);
    InitActorCode1F(GetActor(438), 10);
    InitActorCode1F(GetActor(439), 10);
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
    InitActorCode1F(GetActor(450), 10);
    InitActorCode1F(GetActor(451), 10);
    InitActorCode1F(GetActor(452), 50);
    InitActorCode1F(GetActor(453), 50);
    InitActorCode1F(GetActor(454), 50);
    InitActorCode1F(GetActor(455), 50);
    InitActorCode1F(GetActor(456), 50);
    InitActorCode1F(GetActor(457), 50);
    InitActorCode1F(GetActor(458), 50);
    InitActorCode1F(GetActor(459), 50);
    InitActorCode1F(GetActor(460), 50);
    InitActorCode1F(GetActor(461), 50);
    InitActorCode1F(GetActor(462), 10);
    InitActorCode1F(GetActor(463), 10);
    InitActorCode1F(GetActor(464), 10);
    InitActorCode1F(GetActor(465), 10);
    InitActorCode1F(GetActor(466), 10);
    InitActorCode1F(GetActor(467), 10);
    InitActorCode1F(GetActor(468), 10);
    InitActorCode1F(GetActor(469), 10);
    InitActorCode1F(GetActor(470), 10);
    InitActorCode1F(GetActor(471), 10);
    InitActorCode1F(GetActor(472), 10);
    InitActorCode1F(GetActor(473), 10);
    InitActorCode1F(GetActor(480), 50);
    InitActorCode1F(GetActor(481), 50);
    InitActorCode1F(GetActor(482), 50);
    InitActorCode1F(GetActor(483), 50);
    InitActorCode1F(GetActor(484), 50);
    InitActorCode1F(GetActor(485), 50);
    InitActorCode1F(GetActor(486), 50);
    InitActorCode1F(GetActor(487), 50);
    InitActorCode1F(GetActor(488), 50);
    InitActorCode1F(GetActor(489), 50);
    InitActorCode1F(GetActor(490), 50);
    InitActorCode1F(GetActor(491), 50);
    InitActorCode1F(GetActor(492), 50);
    InitActorCode1F(GetActor(494), 50);
    InitActorCode1F(GetActor(495), 50);
    InitActorCode1F(GetActor(496), 50);
    InitActorCode1F(GetActor(497), 50);
    InitActorCode1F(GetActor(498), 50);
    InitActorCode1F(GetActor(499), 50);
    InitActorCode1F(GetActor(500), 50);
    InitActorCode1F(GetActor(501), 50);
    InitActorCode1F(GetActor(502), 50);
    InitActorCode1F(GetActor(503), 50);
    InitActorCode1F(GetActor(504), 50);
    InitActorCode1F(GetActor(505), 50);
    InitActorCode1F(GetActor(506), 50);
    InitActorCode1F(GetActor(507), 50);
    InitActorCode1F(GetActor(508), 50);
    InitActorCode1F(GetActor(509), 50);
    InitActorCode1F(GetActor(510), 50);
    InitActorCode1F(GetActor(511), 50);
    InitActorCode1F(GetActor(512), 50);
    InitActorCode1F(GetActor(513), 50);
    InitActorCode1F(GetActor(514), 50);
    InitActorCode1F(GetActor(515), 50);
    InitActorCode1F(GetActor(516), 50);
    InitActorCode1F(GetActor(517), 50);
    InitActorCode1F(GetActor(518), 50);
    InitActorCode1F(GetActor(519), 50);
    InitActorCode1F(GetActor(520), 50);
    InitActorCode1F(GetActor(521), 50);
    InitActorCode1F(GetActor(522), 50);
    InitActorCode1F(GetActor(523), 50);
    InitActorCode1F(GetActor(524), 50);
    InitActorCode1F(GetActor(525), 50);
    InitActorCode1F(GetActor(526), 50);
    InitActorCode1F(GetActor(527), 50);
    InitActorCode1F(GetActor(528), 50);
    InitActorCode1F(GetActor(529), 50);
    InitActorCode1F(GetActor(530), 50);
    InitActorCode1F(GetActor(531), 50);
    InitActorCode1F(GetActor(532), 50);
    InitActorCode1F(GetActor(533), 50);
    InitActorCode1F(GetActor(534), 50);
    InitActorCode1F(GetActor(535), 50);
    InitActorCode1F(GetActor(536), 50);
    InitActorCode1F(GetActor(537), 50);
    InitActorCode1F(GetActor(538), 50);
    InitActorCode1F(GetActor(539), 50);
    InitActorCode1F(GetActor(540), 50);
    InitActorCode1F(GetActor(541), 50);
    InitActorCode1F(GetActor(542), 50);
    InitActorCode1F(GetActor(543), 50);
    InitActorCode1F(GetActor(544), 50);
    InitActorCode1F(GetActor(545), 50);
    InitActorCode1F(GetActor(546), 50);
    InitActorCode1F(GetActor(547), 50);
    InitActorCode1F(GetActor(548), 50);
    InitActorCode1F(GetActor(549), 100);
    InitActorCode1F(GetActor(550), 100);
    InitActorCode1F(GetActor(551), 100);
    InitActorCode1F(GetActor(552), 100);
    InitActorCode1F(GetActor(553), 100);
    InitActorCode1F(GetActor(554), 100);
    InitActorCode1F(GetActor(555), 100);
    InitActorCode1F(GetActor(556), 100);
    InitActorCode1F(GetActor(557), 100);
    InitActorCode1F(GetActor(558), 100);
    InitActorCode1F(GetActor(559), 100);
    SetActorFlags(GetActor(555), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(556), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(557), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(558), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(559), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    InitActorCode1F(GetActor(363), 100);
    InitActorCode1F(GetActor(364), 100);
    InitActorCode1F(GetActor(365), 100);
    InitActorCode1F(GetActor(366), 100);
    InitActorCode1F(GetActor(367), 100);
    InitActorCode1F(GetActor(368), 100);
    InitActorCode1F(GetActor(369), 100);
    InitActorCode1F(GetActor(370), 100);
    InitActorCode1F(GetActor(560), 100);
    InitActorCode1F(GetActor(561), 100);
    InitActorCode1F(GetActor(562), 100);
    InitActorCode1F(GetActor(563), 100);
    InitActorCode1F(GetActor(564), 100);
    InitActorCode1F(GetActor(565), 100);
    InitActorCode1F(GetActor(566), 100);
    InitActorCode1F(GetActor(567), 100);
    InitActorCode1F(GetActor(568), 100);
    InitActorCode1F(GetActor(569), 100);
    InitActorCode1F(GetActor(570), 100);
    InitActorCode1F(GetActor(571), 100);
    InitActorCode1F(GetActor(572), 100);
    SetActorExtraDataBitFlag0x1F(GetActor(363));
    SetActorExtraDataBitFlag0x1F(GetActor(364));
    SetActorExtraDataBitFlag0x1F(GetActor(365));
    SetActorExtraDataBitFlag0x1F(GetActor(366));
    SetActorExtraDataBitFlag0x1F(GetActor(367));
    SetActorExtraDataBitFlag0x1F(GetActor(368));
    SetActorExtraDataBitFlag0x1F(GetActor(369));
    SetActorExtraDataBitFlag0x1F(GetActor(370));
    SetActorExtraDataBitFlag0x1F(GetActor(560));
    SetActorExtraDataBitFlag0x1F(GetActor(561));
    SetActorExtraDataBitFlag0x1F(GetActor(562));
    SetActorExtraDataBitFlag0x1F(GetActor(563));
    SetActorExtraDataBitFlag0x1F(GetActor(564));
    SetActorExtraDataBitFlag0x1F(GetActor(565));
    SetActorExtraDataBitFlag0x1F(GetActor(566));
    SetActorExtraDataBitFlag0x1F(GetActor(567));
    SetActorExtraDataBitFlag0x1F(GetActor(568));
    SetActorExtraDataBitFlag0x1F(GetActor(569));
    SetActorExtraDataBitFlag0x1F(GetActor(570));
    SetActorExtraDataBitFlag0x1F(GetActor(571));
    SetActorExtraDataBitFlag0x1F(GetActor(572));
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
    ResetLinkedActorList(GetActor(255), GetActor(256), GetActor(241), GetActor(248));
    InitActorCode37Link(GetActor(241), GetActor(248));
    InitActorCode37Link(GetActor(242), GetActor(249));
    InitActorCode37Link(GetActor(243), GetActor(250));
    InitActorCode37Link(GetActor(244), GetActor(251));
    InitActorCode37Link(GetActor(245), GetActor(252));
    InitActorCode37Link(GetActor(246), GetActor(253));
    InitActorCode37Link(GetActor(247), GetActor(254));
    InitActorCode37Link(GetActor(371), GetActor(372));
    InitActorCode37Link(GetActor(384), GetActor(397));
    InitActorCode37Link(GetActor(385), GetActor(398));
    InitActorCode37Link(GetActor(386), GetActor(399));
    InitActorCode37Link(GetActor(387), GetActor(400));
    InitActorCode37Link(GetActor(388), GetActor(401));
    InitActorCode37Link(GetActor(389), GetActor(402));
    InitActorCode37Link(GetActor(390), GetActor(403));
    InitActorCode37Link(GetActor(391), GetActor(404));
    InitActorCode37Link(GetActor(392), GetActor(405));
    InitActorCode37Link(GetActor(393), GetActor(406));
    InitActorCode37Link(GetActor(394), GetActor(407));
    InitActorCode37Link(GetActor(395), GetActor(408));
    InitActorCode37Link(GetActor(396), GetActor(409));
    sub_0140F(50, 59, 51, 57, 58);
    ThreeLookupsOneFloatClampNegative2(0, 50, 51, 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(60, 3.0f + 0.05f, 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(61, 1.5f + 0.05f, 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(62, 3.0f + 0.05f, 6.2f);
    SetActorField0x17AndExtraDataShortField0x56(63, 3.0f + 0.05f, 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(257, 3.0f + 0.05f, 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(258, 3.0f + 0.05f, 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(259, 3.0f + 0.05f, 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(260, 3.0f + 0.05f, 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(261, 3.0f + 0.05f, 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(373, 3.0f + 0.05f, 5.0f);
    InitActorLink(GetActor(64), GetActor(65));
    sub_011D4(374);
    sub_011D4(375);
    sub_011D4(376);
    sub_011D4(377);
    sub_011D4(378);
    sub_011D4(379);
    sub_011D4(380);
    sub_011D4(381);
    sub_011D4(382);
    sub_011D4(383);
    sub_011D4(581);
    sub_011D4(582);
    InitBomb(GetActor(410), 3.0f);
    InitBomb(GetActor(411), 3.0f);
    InitBomb(GetActor(412), 3.0f);
    InitBomb(GetActor(413), 3.0f);
    InitBomb(GetActor(414), 3.0f);
    InitActorCode1F(GetActor(573), 100);
    InitActorCode1F(GetActor(574), 100);
    InitActorCode1F(GetActor(575), 100);
    SetActorFlags(GetActor(573), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(574), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(575), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    local_4 = AimZone();
    local_5 = StartZone();
    if (local_4 == 1 && local_5 == 2 || local_4 == 2 && local_5 == 1) {
        ClearActorFlags(GetActor(575), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    } else if (local_4 == 1 && local_5 == 3 || local_4 == 3 && local_5 == 1) {
        ClearActorFlags(GetActor(574), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    } else if (local_4 == 2 && local_5 == 3 || local_4 == 3 && local_5 == 2) {
        ClearActorFlags(GetActor(573), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    }
    end;
}

sub_07E24() {
    var local_2, local_3, local_4;
    local_3 = GetActor(66);
    if (local_3) {
        local_4 = AllocRenderSlotEntry(0, 23, -1);
        if (local_4) {
            SetActorSubStateWord0x0(local_4, local_3);
            SetActorSubStateVec2AndClearFlags(local_4, 0, -1.0f);
        }
    }
    local_4 = AllocRenderSlotEntry(0, 24, -1);
    if (local_4) {
        SetActorExtraDataNegatedXYAndWord0x10(local_4, 0, -1.0f, 1);
        local_2 = 0;
        while (local_2 < 173) {
            ActorExtraDataPtrEvent(local_4, GetActor(local_2 + 67));
            local_2 += 2;
        }
    }
    return;
}

sub_07EAD() {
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

sub_07F13(arg0) {
    var local_2, local_3, local_4;
    if (arg0 >= 0) {
        SetCpuAimPoint(arg0);
        local_2 = ReadSearchTableWord(arg0, 0);
        local_3 = ReadSearchTableWord(arg0, 1);
        local_4 = ReadSearchTableWord(arg0, 2);
        AimAt(local_2, local_3, local_4);
        sub_0857E();
    } else {
        AimAtAimTarget();
        SetCpuAimPoint(-1);
        sub_08AB6();
    }
    EndCpuAim();
    return;
}

sub_07F7E(arg0) {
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

sub_07FD1(arg0) {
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

sub_0809B(arg0) {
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

sub_080E5(arg0) {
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
                if (!(!sub_07F7E(local_7))) {
                    local_6 = AimDistanceXZ();
                    if (local_5 >= local_6 && sub_084AE()) {
                        local_7 = sub_0809B(local_6) + sub_07FD1(local_7);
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

sub_081DD(arg0) {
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
                    if (sub_084AE()) {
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

sub_0835C(arg0) {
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

sub_08428() {
    var local_2, local_3, local_4;
    local_3 = ShotRange();
    local_4 = TargetDistanceXZ();
    if (local_3 > local_4) {
        if (local_4 * 0.5f > LandingDistanceXZ()) {
            sub_08AB6();
            g_landingDistance = LandingDistanceXZ();
            if (local_4 * 0.5f < g_landingDistance) {
                if (sub_0857E()) {
                    return 1;
                }
            }
        } else {
            local_2 = sub_0857E();
        }
    } else {
        local_2 = 0;
    }
    return local_2;
}

sub_084AE() {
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
        sub_088EF();
        local_3 = sub_0879A();
    }
    SetShotAngle(local_5);
    SetShotSpeed(local_6);
    local_2 = local_3;
    return local_2;
}

sub_0857E() {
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
        sub_088EF();
        sub_08615();
        sub_089B0();
        CloseEventMessageWidget();
    }
    CloseEventMessageWidget();
    return;
}

sub_08615() {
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
        sub_088C7(g_landingDistance);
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
            sub_08A40();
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

sub_088C7(arg0) {
    var local_2;
    local_2 = LandingToAimAngle();
    if (fabsf(local_2) >= 0.5f) {
        TurnAim(local_2);
    }
    return;
}

sub_088EF() {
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

sub_089B0() {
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

sub_08A40() {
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

sub_08AB6() {
    var local_2, local_3, local_4, local_5;
    g_aimDistance = AimDistanceXZ();
    g_landingDistance = LandingDistanceXZ();
    local_2 = g_landingDistance;
    local_4 = ShotAngle();
    do {
        local_3 = local_2;
        local_5 = local_4;
        local_4 = AddShotAngle(-1.0f);
        sub_088C7(local_2);
        SimulateShot();
        local_2 = LandingDistanceXZ();
    } while (local_2 > local_3 && local_2 < g_aimDistance);
    SetShotAngle(local_5);
    return;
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
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1011;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_08428()) {
            local_2 = sub_080E5(10.0f);
        }
        break;
    case 1:
        if (!sub_08428()) {
            local_2 = sub_080E5(10.0f);
        }
        break;
    case 2:
        if (!sub_08428()) {
            local_2 = sub_080E5(10.0f);
        }
        break;
    case 3:
        if (!sub_08428()) {
            local_2 = sub_080E5(10.0f);
        }
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_080E5(10.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(10.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_0835C(10.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_0835C(10.0f);
        }
        break;
    }
    sub_07F13(1 | HI);
    end;
}

event_31(arg0, arg1) {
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
        if (!sub_08428()) {
            local_2 = sub_080E5(10.0f);
        }
        break;
    case 1:
        if (!sub_08428()) {
            local_2 = sub_080E5(10.0f);
        }
        break;
    case 2:
        if (!sub_08428()) {
            local_2 = sub_080E5(10.0f);
        }
        break;
    case 3:
        if (!sub_08428()) {
            local_2 = sub_080E5(10.0f);
        }
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_080E5(10.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(10.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_0835C(10.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_0835C(10.0f);
        }
        break;
    }
    sub_07F13(1 | HI);
    end;
}

event_32(arg0, arg1) {
    var local_2, local_3;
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
    sub_07EAD();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_080E5(45.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_080E5(30.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_080E5(20.0f);
        break;
    case 3:
        if (!sub_08428()) {
            local_2 = sub_080E5(20.0f);
        }
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_080E5(15.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(15.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_0835C(15.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_0835C(15.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_07F13(local_2);
    end;
}

event_33(arg0, arg1) {
    var local_2, local_3;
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
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_081DD(90.0f);
        break;
    case 1:
        if (!sub_08428()) {
            local_2 = sub_080E5(90.0f);
        }
        break;
    case 2:
        if (!sub_08428()) {
            local_2 = sub_080E5(180.0f);
        }
        break;
    case 3:
        if (!sub_08428()) {
            local_2 = sub_080E5(90.0f);
        }
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_080E5(90.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(180.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_080E5(90.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_080E5(180.0f);
        }
        break;
    }
    sub_07F13(local_2);
    end;
}

event_34(arg0, arg1) {
    var local_2, local_3;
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
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_080E5(45.0f);
        break;
    case 1:
        local_2 = sub_080E5(60.0f);
        break;
    case 2:
        local_2 = sub_080E5(30.0f);
        break;
    case 3:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    }
    sub_07F13(local_2);
    end;
}

event_35(arg0, arg1) {
    var local_2, local_3;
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
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_likedKind1 = 1000;
        g_preferredDistance = 20.0f;
        local_2 = sub_080E5(270.0f);
        break;
    case 1:
        g_preferredDistance = 20.0f;
        local_2 = sub_080E5(270.0f);
        SetCpuPowerTarget(0.8f + RandomFloat() * 0.01f);
        break;
    case 2:
        local_2 = sub_080E5(20.0f);
        SetCpuPowerTarget(0.5f + RandomFloat() * 0.01f);
        break;
    case 3:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    }
    sub_07F13(local_2);
    end;
}

event_36(arg0, arg1) {
    var local_2, local_3;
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
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 10 + 11);
        local_2 = sub_080E5(90.0f);
        break;
    case 1:
        if (!sub_08428()) {
            local_2 = sub_081DD(90.0f);
        }
        break;
    case 2:
        if (!sub_08428()) {
            local_2 = sub_080E5(180.0f);
        }
        break;
    case 3:
        if (!sub_08428()) {
            local_2 = sub_080E5(90.0f);
        }
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_080E5(90.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(180.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_080E5(90.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_080E5(180.0f);
        }
        break;
    }
    sub_07F13(local_2);
    end;
}

event_37(arg0, arg1) {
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
    sub_07EAD();
    local_3 = ActivePlayerField00();
    if (local_3 >= 2) {
        if (PlayerScore(arg0) + 700 < g_bestHumanScore) {
            SetPlayerField88(arg0, 35640);
            sub_08B38(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 10 + 4);
        local_2 = sub_080E5(90.0f);
        break;
    case 1:
        local_2 = sub_080E5(60.0f);
        break;
    case 2:
        local_2 = sub_080E5(45.0f);
        break;
    case 3:
        local_2 = sub_080E5(30.0f);
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_0835C(20.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_0835C(10.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_0835C(10.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_0835C(180.0f);
        }
        break;
    }
    sub_07F13(local_2);
    end;
}

event_38(arg0, arg1) {
    var local_2, local_3;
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
    sub_07EAD();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 4.0f;
        local_2 = sub_080E5(40.0f);
        break;
    case 1:
        SetCpuPowerTarget(0.9f);
        g_preferredDistance = 18.0f;
        local_2 = sub_080E5(100.0f);
        break;
    case 2:
        SetCpuPowerTarget(0.99f);
        g_preferredDistance = 0;
        local_2 = sub_080E5(20.0f);
        break;
    case 3:
        if (!sub_08428()) {
            local_2 = sub_080E5(20.0f);
        }
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_080E5(10.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(10.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_080E5(10.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_080E5(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_07F13(local_2);
    end;
}

event_39(arg0, arg1) {
    var local_2, local_3;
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
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_080E5(90.0f);
        break;
    case 1:
        local_2 = sub_080E5(200.0f);
        break;
    case 2:
        SetCpuPowerTarget(0.98f);
        local_2 = sub_080E5(10.0f);
        break;
    case 3:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_080E5(20.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(20.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_080E5(20.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_080E5(20.0f);
        }
        break;
    }
    sub_07F13(local_2);
    end;
}

event_40(arg0, arg1) {
    var local_2, local_3;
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
    sub_07EAD();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_080E5(90.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_080E5(90.0f);
        break;
    case 2:
        if (!sub_08428()) {
            local_2 = sub_080E5(45.0f);
        }
        break;
    case 3:
        if (!sub_08428()) {
            local_2 = sub_080E5(20.0f);
        }
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_080E5(15.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(15.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_080E5(15.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_080E5(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_07F13(local_2);
    end;
}

event_41(arg0, arg1) {
    var local_2, local_3;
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
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_080E5(90.0f);
        break;
    case 1:
        local_2 = sub_080E5(90.0f);
        break;
    case 2:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 3:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_080E5(20.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_080E5(20.0f);
        }
        break;
    }
    sub_07F13(local_2);
    end;
}

event_42(arg0, arg1) {
    var local_2, local_3;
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
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_080E5(160.0f);
        break;
    case 1:
        local_2 = sub_080E5(90.0f);
        break;
    case 2:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 3:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_080E5(20.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_080E5(20.0f);
        }
        break;
    }
    sub_07F13(local_2);
    end;
}

event_43(arg0, arg1) {
    var local_2, local_3;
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
    sub_07EAD();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_080E5(90.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_080E5(90.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_080E5(90.0f);
        break;
    case 3:
        g_preferredDistance = 0;
        local_2 = sub_080E5(90.0f);
        break;
    case 4:
        SetCpuPowerTarget(0.96f);
        local_2 = sub_080E5(20.0f);
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_07F13(local_2);
    end;
}

event_44(arg0, arg1) {
    var local_2, local_3;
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
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        SetCpuPowerTarget(0.98f);
        local_2 = sub_080E5(90.0f);
        break;
    case 1:
        local_2 = sub_080E5(120.0f);
        break;
    case 2:
        local_2 = sub_080E5(30.0f);
        break;
    case 3:
        local_2 = sub_080E5(1.0f);
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    }
    sub_07F13(local_2);
    end;
}

event_45(arg0, arg1) {
    var local_2, local_3;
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
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        SetCpuPowerTarget(0.92f);
        local_2 = sub_080E5(120.0f);
        break;
    case 1:
        g_preferredDistance = 20.0f;
        local_2 = sub_080E5(120.0f);
        break;
    case 2:
        SetCpuPowerTarget(0.97f);
        local_2 = sub_080E5(90.0f);
        break;
    case 3:
        g_preferredDistance = 10.0f;
        local_2 = sub_080E5(200.0f);
        break;
    case 4:
        local_2 = sub_080E5(1.0f);
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    }
    sub_07F13(local_2);
    end;
}

event_46(arg0, arg1) {
    var local_2, local_3;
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
    sub_07EAD();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_080E5(90.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_080E5(90.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_080E5(90.0f);
        break;
    case 3:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_080E5(20.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(20.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_080E5(20.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_080E5(20.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_07F13(local_2);
    end;
}

event_47(arg0, arg1) {
    var local_2, local_3;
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
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_080E5(40.0f);
        break;
    case 1:
        local_2 = sub_080E5(90.0f);
        break;
    case 2:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 3:
        if (!sub_08428()) {
            local_2 = sub_080E5(45.0f);
        }
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_080E5(20.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(20.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_080E5(20.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_080E5(20.0f);
        }
        break;
    }
    sub_07F13(local_2);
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
    g_likedKind3 = 1031;
    g_likedKind4 = 0;
    g_dislikedKind1 = 0;
    g_dislikedKind2 = 0;
    g_preferredDistance = 20.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 10 + 11);
        local_2 = sub_080E5(90.0f);
        break;
    case 1:
        if (!sub_08428()) {
            local_2 = sub_081DD(90.0f);
        }
        break;
    case 2:
        local_2 = sub_080E5(60.0f);
        break;
    case 3:
        if (!sub_08428()) {
            local_2 = sub_080E5(90.0f);
        }
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_080E5(90.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(180.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_080E5(90.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_080E5(180.0f);
        }
        break;
    }
    sub_07F13(local_2);
    end;
}

event_49(arg0, arg1) {
    var local_2, local_3;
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
    sub_07EAD();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_080E5(90.0f);
        break;
    case 1:
        SetCpuPowerTarget(0.98f);
        g_preferredDistance = 0;
        local_2 = sub_080E5(90.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_080E5(30.0f);
        break;
    case 3:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_080E5(45.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(45.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_0835C(45.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_0835C(45.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_07F13(local_2);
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
    g_dislikedKind2 = 1011;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 20.0f;
        local_2 = sub_080E5(180.0f);
        break;
    case 1:
        g_preferredDistance = 10.0f;
        local_2 = sub_080E5(180.0f);
        break;
    case 2:
        g_preferredDistance = 10.0f;
        local_2 = sub_080E5(30.0f);
        break;
    case 3:
        g_preferredDistance = 10.0f;
        local_2 = sub_080E5(20.0f);
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    }
    sub_07F13(local_2);
    end;
}

event_51(arg0, arg1) {
    var local_2, local_3;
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
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_080E5(90.0f);
        break;
    case 1:
        SetCpuPowerTarget(0.9f + RandomFloat() * 0.01f);
        local_2 = sub_080E5(50.0f);
        break;
    case 2:
        local_2 = sub_080E5(50.0f);
        break;
    case 3:
        local_2 = sub_080E5(30.0f);
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    }
    sub_07F13(local_2);
    end;
}

sub_0AA2A() {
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
                case 0:
                    local_5 = 37386;
                    break;
                case 1:
                    local_5 = 36329;
                    break;
                case 2:
                    local_5 = 37054;
                    break;
                case 3:
                    local_5 = 37054;
                    break;
                case 4:
                    local_5 = 36329;
                    break;
                case 5:
                    local_5 = 36329;
                    break;
                case 6:
                    local_5 = 37054;
                    break;
                case 7:
                    local_5 = 37054;
                    break;
                case 8:
                    local_5 = 37386;
                    break;
                case 9:
                    local_5 = 36329;
                    break;
                case 10:
                    local_5 = 37054;
                    break;
                case 11:
                    local_5 = 36329;
                    break;
                case 12:
                    local_5 = 37386;
                    break;
                case 13:
                    local_5 = 37054;
                    break;
                case 14:
                    local_5 = 37054;
                    break;
                case 15:
                    local_5 = 36329;
                    break;
                case 16:
                    local_5 = 37054;
                    break;
                case 17:
                    local_5 = 37386;
                    break;
                case 18:
                    local_5 = 37386;
                    break;
                case 19:
                    local_5 = 37054;
                    break;
                }
                SetPlayerField88(local_2, local_5);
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
                case 0:
                    local_5 = 38566;
                    break;
                case 1:
                    local_5 = 38963;
                    break;
                case 2:
                    local_5 = 38566;
                    break;
                case 3:
                    local_5 = 38566;
                    break;
                case 4:
                    local_5 = 38963;
                    break;
                case 5:
                    local_5 = 38963;
                    break;
                case 6:
                    local_5 = 38566;
                    break;
                case 7:
                    local_5 = 38566;
                    break;
                case 8:
                    local_5 = 38963;
                    break;
                case 9:
                    local_5 = 38963;
                    break;
                case 10:
                    local_5 = 38566;
                    break;
                case 11:
                    local_5 = 38566;
                    break;
                case 12:
                    local_5 = 38963;
                    break;
                case 13:
                    local_5 = 38963;
                    break;
                case 14:
                    local_5 = 38566;
                    break;
                case 15:
                    local_5 = 38566;
                    break;
                case 16:
                    local_5 = 38963;
                    break;
                case 17:
                    local_5 = 38963;
                    break;
                case 18:
                    local_5 = 38566;
                    break;
                case 19:
                    local_5 = 38963;
                    break;
                }
                SetPlayerField88(local_2, local_5);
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
                case 0:
                    local_5 = 39681;
                    break;
                case 1:
                    local_5 = 39681;
                    break;
                case 2:
                    local_5 = 40020;
                    break;
                case 3:
                    local_5 = 39306;
                    break;
                case 4:
                    local_5 = 39681;
                    break;
                case 5:
                    local_5 = 39681;
                    break;
                case 6:
                    local_5 = 39306;
                    break;
                case 7:
                    local_5 = 39306;
                    break;
                case 8:
                    local_5 = 40020;
                    break;
                case 9:
                    local_5 = 39681;
                    break;
                case 10:
                    local_5 = 39306;
                    break;
                case 11:
                    local_5 = 39306;
                    break;
                case 12:
                    local_5 = 40020;
                    break;
                case 13:
                    local_5 = 39306;
                    break;
                case 14:
                    local_5 = 39681;
                    break;
                case 15:
                    local_5 = 39306;
                    break;
                case 16:
                    local_5 = 40020;
                    break;
                case 17:
                    local_5 = 39681;
                    break;
                case 18:
                    local_5 = 39681;
                    break;
                case 19:
                    local_5 = 40020;
                    break;
                }
                SetPlayerField88(local_2, local_5);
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
                case 0:
                    local_5 = 40705;
                    break;
                case 1:
                    local_5 = 40705;
                    break;
                case 2:
                    local_5 = 41041;
                    break;
                case 3:
                    local_5 = 40331;
                    break;
                case 4:
                    local_5 = 40705;
                    break;
                case 5:
                    local_5 = 41041;
                    break;
                case 6:
                    local_5 = 40331;
                    break;
                case 7:
                    local_5 = 40331;
                    break;
                case 8:
                    local_5 = 40705;
                    break;
                case 9:
                    local_5 = 40705;
                    break;
                case 10:
                    local_5 = 40331;
                    break;
                case 11:
                    local_5 = 41041;
                    break;
                case 12:
                    local_5 = 40705;
                    break;
                case 13:
                    local_5 = 40705;
                    break;
                case 14:
                    local_5 = 40331;
                    break;
                case 15:
                    local_5 = 41041;
                    break;
                case 16:
                    local_5 = 40705;
                    break;
                case 17:
                    local_5 = 40705;
                    break;
                case 18:
                    local_5 = 40705;
                    break;
                case 19:
                    local_5 = 41041;
                    break;
                }
                SetPlayerField88(local_2, local_5);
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
                case 0:
                    local_5 = 41393;
                    break;
                case 1:
                    local_5 = 41393;
                    break;
                case 2:
                    local_5 = 42105;
                    break;
                case 3:
                    local_5 = 41766;
                    break;
                case 4:
                    local_5 = 41393;
                    break;
                case 5:
                    local_5 = 41393;
                    break;
                case 6:
                    local_5 = 41766;
                    break;
                case 7:
                    local_5 = 41766;
                    break;
                case 8:
                    local_5 = 42105;
                    break;
                case 9:
                    local_5 = 41393;
                    break;
                case 10:
                    local_5 = 41766;
                    break;
                case 11:
                    local_5 = 41766;
                    break;
                case 12:
                    local_5 = 41393;
                    break;
                case 13:
                    local_5 = 41766;
                    break;
                case 14:
                    local_5 = 41393;
                    break;
                case 15:
                    local_5 = 37813;
                    break;
                case 16:
                    local_5 = 41393;
                    break;
                case 17:
                    local_5 = 41766;
                    break;
                case 18:
                    local_5 = 41393;
                    break;
                case 19:
                    local_5 = 42105;
                    break;
                }
                SetPlayerField88(local_2, local_5);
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
                case 0:
                    local_5 = 42465;
                    break;
                case 1:
                    local_5 = 42465;
                    break;
                case 2:
                    local_5 = 43198;
                    break;
                case 3:
                    local_5 = 43198;
                    break;
                case 4:
                    local_5 = 42465;
                    break;
                case 5:
                    local_5 = 42465;
                    break;
                case 6:
                    local_5 = 43198;
                    break;
                case 7:
                    local_5 = 43198;
                    break;
                case 8:
                    local_5 = 42465;
                    break;
                case 9:
                    local_5 = 43198;
                    break;
                case 10:
                    local_5 = 42465;
                    break;
                case 11:
                    local_5 = 42465;
                    break;
                case 12:
                    local_5 = 43198;
                    break;
                case 13:
                    local_5 = 43198;
                    break;
                case 14:
                    local_5 = 42465;
                    break;
                case 15:
                    local_5 = 43198;
                    break;
                case 16:
                    local_5 = 42465;
                    break;
                case 17:
                    local_5 = 43198;
                    break;
                case 18:
                    local_5 = 42465;
                    break;
                case 19:
                    local_5 = 43198;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    }
    return;
}
