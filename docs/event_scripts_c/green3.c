// green3.db: 43 events, 42 subroutines (tools/kerovm_decompile.py)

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

sub_01009(arg0, arg1) {
    var local_2, local_3;
    local_2 = AllocActor(5, arg0, -1);
    if (local_2) {
        local_3 = AllocRenderSlotEntry(arg0, 9, 0);
        if (!local_3) {
            ReleaseActor(local_2);
            local_2 = 0;
        } else {
            SetActorSubStateWord0x0(local_3, local_2);
            SetActorExtraDataVec3Field0x18(local_3, 0, 0, 0.4f);
            SetActorFlags(local_2, ACTOR_FLAG_DYNAMIC);
            ClearActorFlags(local_2, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
            AllocTaskAndApplySpawnTemplateInline1(local_2, 0, 512, 45);
            SetTaskRadius(local_2, 0, 0.2f);
            SetTaskColorSpread(local_2, 0, 0.1f, 0.1f, 0.2f, 0.1f);
            SetTaskFlags(local_2, 0, PARTICLE_TASK_LOCAL_SPACE | PARTICLE_TASK_JITTER_ALONG_VELOCITY);
            AllocTaskAndApplySpawnTemplateInline1(local_2, 1, 512, 46);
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

sub_016E0(arg0, arg1, arg2, arg3, arg4, arg5) {
    StartSceneViewDuel(arg0, arg1, arg2, arg3, arg4, 0, arg5, 1);
    return;
}

sub_018A5(arg0) {
    var local_2;
    local_2 = PlayMode();
    if (local_2 == 0 || local_2 == 1) {
        SetGimmickSeenBits(2, 1 << arg0);
        if (GetGimmickSeenBits(2) & 1 << 0 && GetGimmickSeenBits(2) & 1 << 1 && GetGimmickSeenBits(2) & 1 << 2 && GetGimmickSeenBits(2) & 1 << 3) {
            UnlockBottleCap(23);
        }
    }
    return;
}

sub_01DCE(arg0, arg1) {
    var local_2, local_3;
    local_2 = UpdateLevelTallySoundAndCounter(1, arg1);
    local_3 = SpawnNumberPopup(0, 2, 0, local_2, arg0);
    SetNumberPopupMode(local_3, 1, 3.0f, 0);
    AddToLevelTally(local_2);
    return;
}

sub_01E0A(arg0, arg1) {
    var local_2, local_3, local_4;
    local_4 = ActiveFrog();
    local_2 = UpdateLevelTallySoundAndCounter(3, arg1);
    local_3 = SpawnNumberPopup(0, 2, 0, local_2, local_4);
    SetNumberPopupMode(local_3, 1, 3.0f, 0);
    SetActorPos(local_3, 0, 0.5f, 0);
    AddToLevelTally(local_2);
    return;
}

sub_02317(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = UpdateLevelTallySoundAndCounter(43, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 3.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_023C9(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = UpdateLevelTallySoundAndCounter(41, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 2.0f, 0);
    SetActorPos(local_4, 0, 0.5f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_024D4(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = UpdateLevelTallySoundAndCounter(15, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 1.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_029B8(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = UpdateLevelTallySoundAndCounter(46, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, arg0);
    SetNumberPopupMode(local_4, 1, 3.0f, 0);
    SetActorPos(local_4, 0, 0.8f, -0.5f);
    AddToLevelTally(local_3);
    return;
}

sub_02A13(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = UpdateLevelTallySoundAndCounter(47, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 1.0f, 0);
    SetActorPos(local_4, 0, 0.5f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_02B90(arg0) {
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

sub_02F47() {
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
        SetActorPos(local_3, 9.51f, 0.4f, 62.0f);
        if (local_4) {
            SetActorPos(local_4, 9.51f, 0.4f, 62.0f);
        }
        if (local_5) {
            SetActorPos(local_5, 9.51f, 0.4f, 62.0f);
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
        SetActorPos(local_3, 59.25f, 5.0f, 18.5f);
        if (local_4) {
            SetActorPos(local_4, 59.25f, 5.0f, 18.5f);
        }
        if (local_5) {
            SetActorPos(local_5, 59.25f, 5.0f, 18.5f);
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
        SetActorPos(local_3, 23.0f, 7.6f, 4.4f);
        if (local_4) {
            SetActorPos(local_4, 23.0f, 7.6f, 4.4f);
        }
        if (local_5) {
            SetActorPos(local_5, 23.0f, 7.6f, 4.4f);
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
        AxisAngleToSceneRotation(-0.096f, -0.992f, 0.073f, 1.98f);
        SetVecXYZ(6.37f, 1.08f, 63.44f);
        FaceToward(local_7, 6.37f, 1.08f, 63.44f);
        if (local_11) {
            FaceToward(local_11, 6.37f, 1.08f, 63.44f);
        }
        if (local_12) {
            FaceToward(local_12, 6.37f, 1.08f, 63.44f);
        }
        break;
    case 2:
        AxisAngleToSceneRotation(-0.165f, 0.979f, -0.111f, 0.862f);
        SetVecXYZ(62.15f, 4.82f, 16.31f);
        FaceToward(local_7, 62.15f, 4.82f, 16.31f);
        if (local_11) {
            FaceToward(local_11, 62.15f, 4.82f, 16.31f);
        }
        if (local_12) {
            FaceToward(local_12, 62.15f, 4.82f, 16.31f);
        }
        break;
    case 3:
        AxisAngleToSceneRotation(-0.849f, -0.506f, -0.146f, 0.196f);
        SetVecXYZ(22.33f, 8.17f, 0.58f);
        FaceToward(local_7, 22.33f, 8.17f, 0.58f);
        if (local_11) {
            FaceToward(local_11, 22.33f, 8.17f, 0.58f);
        }
        if (local_12) {
            FaceToward(local_12, 22.33f, 8.17f, 0.58f);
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
    sub_02B90(arg0);
    end;
}

event_1(arg0, arg1) {
    var local_2, local_3;
    local_2 = GetActivePlayer();
    switch (arg0) {
    case 0:
        break;
    case 1:
        sub_023C9(0, 0);
        local_3 = ActiveFrogKind();
        if (local_3 == 6) {
            SetSlotByteField0x70(1);
        } else if (local_3 == 8 || local_3 == 9 || local_3 == 11 || local_3 == 12) {
            SetSlotByteField0x70(3);
        } else if (local_3 == 2 || local_3 == 5 || local_3 == 7) {
            SetSlotByteField0x70(4);
        } else {
            SetSlotByteField0x70(2);
        }
        break;
    case 2:
        sub_02317(0, 0);
        if (GetSlotByteField0x84(local_2) != 7 || local_3 != 11 || local_3 != 12) {
            SetSlotByteField0x70(4);
        }
        break;
    case 9:
        sub_02A13(0, 0);
        break;
    case 6:
        sub_024D4(0, 0);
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
            sub_01E0A(arg0, 0);
        } else if (local_2 == 1) {
            sub_01E0A(arg0, 1);
        }
        break;
    case 4:
        break;
    }
    end;
}

event_3(arg0, arg1) {
    HitSnake(GetActor(50));
    end;
}

event_4(arg0, arg1) {
    HitSnake(GetActor(52));
    end;
}

event_5(arg0, arg1) {
    HitSnake(GetActor(74));
    end;
}

event_6(arg0, arg1) {
    HitSnake(GetActor(75));
    end;
}

event_7(arg0, arg1) {
    HitSnake(GetActor(53));
    end;
}

event_8(arg0, arg1) {
    HitSnake(GetActor(51));
    end;
}

event_9(arg0, arg1) {
    HitSnake(GetActor(202));
    end;
}

event_10(arg0, arg1) {
    HitSnake(GetActor(249));
    end;
}

event_11(arg0, arg1) {
    HitSnake(GetActor(340));
    end;
}

event_12(arg0, arg1) {
    HitSnake(GetActor(339));
    end;
}

event_13(arg0, arg1) {
    var local_2, local_3;
    local_3 = GetActivePlayer();
    local_2 = ActiveFrog();
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(1);
        SetCameraFollowTarget(arg0, 0);
        PlaceFollowViewEye(-15.0f, -30.0f, 4.5f);
        RefreshCameraLookAt();
        break;
    case 2:
        break;
    case 3:
        break;
    case 4:
        SetCameraFollowTarget(arg0, 0);
        if (GetSlotByteField0x84(local_3) != 7) {
            SetSlotByteField0x70(5);
        }
        break;
    case 5:
        break;
    case 6:
        break;
    case 7:
        break;
    case 8:
        CopySceneSlotView(2, 1);
        ActivateView(2);
        SetCameraMode(0);
        SetCameraFollowTarget(arg0, 0);
        PlaceFollowViewEye(-30.0f, -30.0f, 4.0f);
        RefreshCameraLookAt();
        break;
    case 9:
        CopySceneSlotView(0, 2);
        ActivateView(0);
        SetCameraMode(1);
        SetCameraFollowTarget(ActiveFrog(), 0);
        break;
    case 10:
        CopySceneSlotView(0, 2);
        ActivateView(0);
        SetCameraMode(1);
        SetCameraFollowTarget(ActiveFrog(), 0);
        sub_018A5(0);
        break;
    case 11:
        StartTimedSequence(GetActor(325), arg0, 0, 0, 0.5f);
        sub_01009(GetActor(325), 1);
        break;
    }
    end;
}

event_14(arg0, arg1) {
    var local_2, local_3;
    local_3 = GetActivePlayer();
    local_2 = ActiveFrog();
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(1);
        SetCameraFollowTarget(arg0, 0);
        PlaceFollowViewEye(-15.0f, -30.0f, 4.5f);
        RefreshCameraLookAt();
        break;
    case 2:
        break;
    case 3:
        break;
    case 4:
        SetCameraFollowTarget(arg0, 0);
        if (GetSlotByteField0x84(local_3) != 7) {
            SetSlotByteField0x70(5);
        }
        break;
    case 5:
        break;
    case 6:
        break;
    case 7:
        break;
    case 8:
        CopySceneSlotView(2, 1);
        ActivateView(2);
        SetCameraMode(0);
        SetCameraFollowTarget(arg0, 0);
        PlaceFollowViewEye(-30.0f, -30.0f, 4.0f);
        RefreshCameraLookAt();
        break;
    case 9:
        CopySceneSlotView(0, 2);
        ActivateView(0);
        SetCameraMode(1);
        SetCameraFollowTarget(ActiveFrog(), 0);
        break;
    case 10:
        CopySceneSlotView(0, 2);
        ActivateView(0);
        SetCameraMode(1);
        SetCameraFollowTarget(ActiveFrog(), 0);
        sub_018A5(1);
        break;
    case 11:
        StartTimedSequence(GetActor(325), arg0, 0, 0, 0.5f);
        sub_01009(GetActor(325), 1);
        break;
    }
    end;
}

event_15(arg0, arg1) {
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
            sub_01DCE(arg0, 0);
        } else if (local_2 == 1) {
            SetSlotByteField0x70(1);
            sub_01DCE(arg0, 1);
            sub_0121C(arg0);
        } else if (local_2 == 2) {
            SetSlotByteField0x70(7);
            sub_0121C(arg0);
            sub_01DCE(arg0, 2);
        }
        Wait(10);
        HandOverSceneView(arg0, 0, 1);
        RefreshCameraLookAt();
        break;
    }
    end;
}

event_16(arg0, arg1) {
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

event_17(arg0, arg1) {
    HitLilyPad(GetActor(182));
    end;
}

event_18(arg0, arg1) {
    HitLilyPad(GetActor(185));
    end;
}

event_19(arg0, arg1) {
    HitLilyPad(GetActor(188));
    end;
}

event_20(arg0, arg1) {
    HitLilyPad(GetActor(191));
    end;
}

event_21(arg0, arg1) {
    HitLilyPad(GetActor(194));
    end;
}

event_22(arg0, arg1) {
    HitLilyPad(GetActor(205));
    end;
}

event_23(arg0, arg1) {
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
        sub_029B8(arg0, local_5);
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

sub_077A1() {
    QueueActorSpawnB(GetActor(22), 76);
    QueueActorSpawnB(GetActor(21), 76);
    QueueActorSpawnB(GetActor(17), 77);
    QueueActorSpawnB(GetActor(18), 77);
    QueueActorSpawnB(GetActor(10), 75);
    QueueActorSpawnB(GetActor(11), 75);
    QueueActorSpawnB(GetActor(12), 75);
    QueueActorSpawnB(GetActor(13), 75);
    QueueActorSpawnB(GetActor(14), 75);
    QueueActorSpawnB(GetActor(15), 75);
    QueueActorSpawnB(GetActor(16), 75);
    return;
}

sub_07855() {
    var local_2, local_3;
    local_3 = GetActor(349);
    local_2 = AllocActor(5, local_3, -1);
    if (local_2) {
        ClearActorFlags(local_2, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(local_2, ACTOR_FLAG_DEFER_DRAW | ACTOR_FLAG_DYNAMIC);
        AllocTaskWithRateBlockAndSpawnTemplate(local_3, local_2, 0, 100, 71);
        SetTaskRadius(local_2, 0, 0.3f);
        SetTaskSpeedSpread(local_2, 0, 2.0f);
        SetTaskFlags(local_2, 0, PARTICLE_TASK_JITTER_ALONG_VELOCITY);
        AllocTaskWithRateBlockAndSpawnTemplate(local_3, local_2, 1, 100, 72);
        SetTaskRadius(local_2, 1, 0);
        SetTaskFlags(local_2, 1, PARTICLE_TASK_JITTER_ALONG_VELOCITY);
        SetTaskFlags(local_2, -1, PARTICLE_TASK_LOCAL_SPACE);
    }
    local_3 = GetActor(350);
    local_2 = AllocActor(5, local_3, -1);
    if (local_2) {
        ClearActorFlags(local_2, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(local_2, ACTOR_FLAG_DEFER_DRAW | ACTOR_FLAG_DYNAMIC);
        AllocTaskWithRateBlockAndSpawnTemplate(local_3, local_2, 0, 30, 73);
        SetTaskRadius(local_2, 0, 0.1f);
        SetTaskSpeedSpread(local_2, 0, 2.0f);
        SetTaskFlags(local_2, 0, PARTICLE_TASK_JITTER_ALONG_VELOCITY);
        AllocTaskWithRateBlockAndSpawnTemplate(local_3, local_2, 1, 30, 74);
        SetTaskRadius(local_2, 1, 0);
        SetTaskFlags(local_2, 1, PARTICLE_TASK_JITTER_ALONG_VELOCITY);
        SetTaskFlags(local_2, -1, PARTICLE_TASK_LOCAL_SPACE);
    }
    return;
}

event_24(arg0, arg1) {
    var local_3, local_4, local_5, local_9, local_10, local_11;
    if (CheckMusicEnabled()) {
        DispatchOneArgByFlag1(1, 1);
    }
    SetLevelDataField0x85F8(70);
    sub_02F47();
    SetSkyDomePosition(30.0f, 0, 33.0f);
    sub_077A1();
    sub_07855();
    sub_0B0EB();
    FlagsToChain(GetActor(600), GetActor(601));
    FlagsToChain(GetActor(602), GetActor(603));
    FlagsToChain(GetActor(604), GetActor(605));
    InitActorCode1F(GetActor(141), 100);
    InitActorCode1F(GetActor(142), 100);
    InitActorCode1F(GetActor(143), 100);
    InitActorCode1F(GetActor(144), 100);
    InitActorCode1F(GetActor(145), 100);
    InitActorCode1F(GetActor(146), 10);
    InitActorCode1F(GetActor(147), 10);
    InitActorCode1F(GetActor(148), 10);
    InitActorCode1F(GetActor(149), 10);
    InitActorCode1F(GetActor(150), 10);
    InitActorCode1F(GetActor(151), 10);
    InitActorCode1F(GetActor(152), 10);
    InitActorCode1F(GetActor(153), 10);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(154), 10);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(155), 10);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(156), 10);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(157), 10);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(158), 10);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(159), 10);
    InitActorCode1F(GetActor(160), 10);
    InitActorCode1F(GetActor(161), 10);
    InitActorCode1F(GetActor(162), 10);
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
    InitActorCode1F(GetActor(213), 50);
    InitActorCode1F(GetActor(214), 50);
    InitActorCode1F(GetActor(215), 50);
    InitActorCode1F(GetActor(216), 50);
    InitActorCode1F(GetActor(220), 50);
    InitActorCode1F(GetActor(221), 50);
    InitActorCode1F(GetActor(223), 50);
    InitActorCode1F(GetActor(224), 50);
    InitActorCode1F(GetActor(225), 50);
    InitActorCode1F(GetActor(226), 50);
    InitActorCode1F(GetActor(227), 50);
    InitActorCode1F(GetActor(228), 50);
    InitActorCode1F(GetActor(229), 50);
    InitActorCode1F(GetActor(230), 50);
    InitActorCode1F(GetActor(231), 50);
    InitActorCode1F(GetActor(232), 50);
    InitActorCode1F(GetActor(233), 50);
    InitActorCode1F(GetActor(234), 50);
    InitActorCode1F(GetActor(235), 50);
    InitActorCode1F(GetActor(236), 50);
    InitActorCode1F(GetActor(237), 50);
    InitActorCode1F(GetActor(238), 50);
    InitActorCode1F(GetActor(239), 50);
    InitActorCode1F(GetActor(240), 50);
    InitActorCode1F(GetActor(241), 50);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(242), 50);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(243), 50);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(244), 50);
    InitActorCode1F(GetActor(245), 100);
    InitActorCode1F(GetActor(246), 200);
    InitActorCode1F(GetActor(247), 200);
    InitActorCode1F(GetActor(343), 50);
    InitActorCollisionShapeAndLevelExitCallback(57, 1.5f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(58, 2.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(59, 2.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(60, 4.0f + 0.05f, 6.0f);
    InitActorCollisionShapeAndLevelExitCallback(61, 2.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(62, 4.0f + 0.05f, 6.0f);
    InitActorCollisionShapeAndLevelExitCallback(63, 2.0f + 0.05f, 6.0f);
    InitActorCollisionShapeAndLevelExitCallback(64, 2.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(65, 2.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(66, 2.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(67, 3.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(68, 2.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(69, 2.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(181, 2.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(97, 2.0f + 0.05f, 5.0f);
    local_9 = Random() % 2 + 1;
    LoadPickedActors(108, local_9);
    if (local_9 == 1) {
        SetActorFlags(GetActor(109), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    }
    PushCandidateActor(GetActor(57));
    PushCandidateActor(GetActor(58));
    PushCandidateActor(GetActor(59));
    PushCandidateActor(GetActor(60));
    PushCandidateActor(GetActor(61));
    PushCandidateActor(GetActor(62));
    PushCandidateActor(GetActor(63));
    PushCandidateActor(GetActor(64));
    PushCandidateActor(GetActor(65));
    PushCandidateActor(GetActor(66));
    PushCandidateActor(GetActor(67));
    PushCandidateActor(GetActor(68));
    PushCandidateActor(GetActor(69));
    PushCandidateActor(GetActor(181));
    PushCandidateActor(GetActor(97));
    PlaceActorsAtRandomCandidates(local_9);
    SetActorFlags(GetActor(55), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(56), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(77), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(79), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(80), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(81), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(201), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(250), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(341), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(342), ACTOR_FLAG_TRIGGER_STANDING);
    InitSnake(GetActor(102), GetActor(50), 24871, 29.0f, 13.75f);
    InitSnake(GetActor(98), GetActor(51), 24871, 23.0f, 15.0f);
    InitSnake(GetActor(103), GetActor(52), 24871, 39.0f, 27.0f);
    InitSnake(GetActor(99), GetActor(53), 24871, 28.0f, 20.0f);
    InitSnake(GetActor(101), GetActor(74), 24871, 48.0f, 28.0f);
    InitSnake(GetActor(106), GetActor(75), 24871, 4.0f, 36.0f);
    InitSnake(GetActor(208), GetActor(202), 24871, 12.0f, 61.0f);
    InitSnake(GetActor(248), GetActor(249), 24871, 8.5f, 27.5f);
    InitSnake(GetActor(337), GetActor(339), 24871, 27.0f, 42.5f);
    InitSnake(GetActor(338), GetActor(340), 24871, 19.0f, 38.0f);
    InitCloud(GetActor(70), 26492, 1, GetActor(70), GetActor(71), GetActor(72));
    sub_00292(GetActor(70));
    InitCloud(GetActor(83), 26914, 2, GetActor(83), GetActor(84), GetActor(85));
    SpawnScaledActorCopy(GetActor(83), GetActor(86), 61);
    InitActorLink(GetActor(351), GetActor(352));
    InitCloud(GetActor(210), 27703, 0, GetActor(210), GetActor(211), GetActor(212));
    InitCloud(GetActor(336), 27703, 0, GetActor(336), GetActor(211), GetActor(212));
    local_3 = SpawnSalamanderController(GetActor(105));
    SlotGroundPosition(local_3, 1, 32.0f, 25.0f);
    SlotGroundPosition(local_3, 2, 33.2f, 25.5f);
    AppendToFieldArray(local_3, GetActor(154));
    AppendToFieldArray(local_3, GetActor(155));
    AppendToFieldArray(local_3, GetActor(156));
    local_4 = SpawnSalamanderController(GetActor(107));
    SlotGroundPosition(local_4, 1, 12.5f, 22.0f);
    SlotGroundPosition(local_4, 2, 12.2f, 22.0f);
    AppendToFieldArray(local_4, GetActor(175));
    AppendToFieldArray(local_4, GetActor(159));
    local_5 = InitActorCode40(GetActor(325));
    AppendActorCode40Record(local_5, GetActor(325), 0, 0xFFFF80);
    AppendActorCode40Record(local_5, GetActor(326), 2, 0xFFFFFF);
    AppendActorCode40Record(local_5, GetActor(327), 2, 0xFFFFFF);
    AppendActorCode40Record(local_5, GetActor(328), 3, 0xFFFFFF);
    AppendActorCode40Record(local_5, GetActor(329), 4, 0xFFFFA0);
    AppendActorCode40Record(local_5, GetActor(330), 5, 0xFFFF50);
    AppendToFieldArray(local_4, GetActor(157));
    AppendToFieldArray(local_4, GetActor(158));
    sub_011D4(110);
    sub_011D4(111);
    sub_011D4(112);
    sub_011D4(113);
    sub_011D4(114);
    sub_011D4(115);
    sub_011D4(116);
    sub_011D4(117);
    sub_011D4(118);
    sub_011D4(119);
    sub_011D4(120);
    sub_011D4(121);
    sub_011D4(122);
    sub_011D4(123);
    sub_011D4(124);
    sub_011D4(125);
    sub_011D4(126);
    sub_011D4(127);
    sub_011D4(128);
    sub_011D4(130);
    sub_011D4(131);
    sub_011D4(132);
    sub_011D4(133);
    sub_011D4(134);
    sub_011D4(135);
    sub_011D4(136);
    sub_011D4(290);
    sub_011D4(291);
    sub_011D4(292);
    sub_011D4(293);
    sub_011D4(294);
    sub_011D4(295);
    sub_011D4(331);
    sub_011D4(332);
    sub_011D4(333);
    sub_011D4(334);
    sub_011D4(335);
    sub_011D4(344);
    InitActorCode1F(GetActor(138), 100);
    InitActorCode1F(GetActor(139), 100);
    InitActorCode1F(GetActor(140), 100);
    SetActorFlags(GetActor(138), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(139), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(140), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    local_10 = AimZone();
    local_11 = StartZone();
    if (local_10 == 1 && local_11 == 2 || local_10 == 2 && local_11 == 1) {
        ClearActorFlags(GetActor(140), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    } else if (local_10 == 1 && local_11 == 3 || local_10 == 3 && local_11 == 1) {
        ClearActorFlags(GetActor(139), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    } else if (local_10 == 2 && local_11 == 3 || local_10 == 3 && local_11 == 2) {
        ClearActorFlags(GetActor(138), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    }
    sub_030A3();
    SpawnGimmickModels();
    InitMysterySpace(178, 318, 1.0f);
    InitMysterySpace(179, 319, 2.0f);
    InitMysterySpace(180, 320, 2.0f);
    InitMysterySpace(217, 321, 2.0f);
    InitMysterySpace(218, 322, 1.0f);
    InitMysterySpace(219, 323, 1.0f);
    InitMysterySpace(296, 324, 2.0f);
    InitMysterySpace(345, 346, 2.0f);
    sub_0073E();
    sub_0167D(GetActor(178));
    sub_0167D(GetActor(179));
    sub_0167D(GetActor(180));
    sub_0167D(GetActor(217));
    sub_0167D(GetActor(218));
    sub_0167D(GetActor(219));
    sub_0167D(GetActor(296));
    sub_0167D(GetActor(345));
    InitLilyPad(GetActor(182), GetActor(185), 28016, 31.0f, 64.0f);
    InitLilyPad(GetActor(185), GetActor(182), 28348, 4.0f, 47.0f);
    AttachType8ControllerActor(GetActor(183), 1);
    AttachType8ControllerActor(GetActor(186), 1);
    SetActorExtraDataFloatField0x68(GetActor(182), 0.7f);
    SetActorExtraDataFloatField0x68(GetActor(185), 0.7f);
    SetLilyPadTextures(GetActor(182), GetActor(183), 197, 199, 199, 200);
    SetLilyPadTextures(GetActor(185), GetActor(186), 197, 199, 199, 200);
    InitLilyPad(GetActor(188), GetActor(191), 28680, 57.8f, 20.1f);
    SetActorExtraDataFloatField0x68(GetActor(188), 0.7f);
    SetLilyPadLaunch(GetActor(188), 2.7f, 73.0f);
    SetActorSubStateAnglesAt0x6C(GetActor(188), 10.0f, 0.5f, 3.0f);
    AttachType8ControllerActor(GetActor(189), 1);
    SetLilyPadTextures(GetActor(188), GetActor(189), 197, 199, 199, 200);
    InitLilyPad(GetActor(191), GetActor(188), 29013, 41.0f, 33.0f);
    AttachType8ControllerActor(GetActor(192), 1);
    SetActorExtraDataFloatField0x68(GetActor(191), 0.7f);
    SetLilyPadTextures(GetActor(191), GetActor(192), 197, 199, 199, 200);
    InitLilyPad(GetActor(194), GetActor(191), 29347, 57.8f, 20.1f);
    SetActorExtraDataFloatField0x68(GetActor(194), 0.7f);
    SetLilyPadLaunch(GetActor(194), 2.7f, 73.0f);
    SetActorSubStateAnglesAt0x6C(GetActor(194), 10.0f, 0.5f, 3.0f);
    AttachType8ControllerActor(GetActor(195), 1);
    SetLilyPadTextures(GetActor(194), GetActor(195), 197, 199, 199, 200);
    InitLilyPad(GetActor(205), GetActor(188), 29679, 16.0f, 13.0f);
    AttachType8ControllerActor(GetActor(206), 1);
    SetActorExtraDataFloatField0x68(GetActor(205), 0.7f);
    SetLilyPadTextures(GetActor(205), GetActor(206), 197, 199, 199, 200);
    InitTargetLockState(GetActor(269), GetActor(271));
    InitTargetLockState(GetActor(270), GetActor(271));
    end;
}

sub_08A6F() {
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

sub_08AD5(arg0) {
    var local_2, local_3, local_4;
    if (arg0 >= 0) {
        SetCpuAimPoint(arg0);
        local_2 = ReadSearchTableWord(arg0, 0);
        local_3 = ReadSearchTableWord(arg0, 1);
        local_4 = ReadSearchTableWord(arg0, 2);
        AimAt(local_2, local_3, local_4);
        sub_09140();
    } else {
        AimAtAimTarget();
        SetCpuAimPoint(-1);
        sub_09678();
    }
    EndCpuAim();
    return;
}

sub_08B40(arg0) {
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

sub_08B93(arg0) {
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

sub_08C5D(arg0) {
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

sub_08CA7(arg0) {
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
                if (!(!sub_08B40(local_7))) {
                    local_6 = AimDistanceXZ();
                    if (local_5 >= local_6 && sub_09070()) {
                        local_7 = sub_08C5D(local_6) + sub_08B93(local_7);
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

sub_08D9F(arg0) {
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
                    if (sub_09070()) {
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

sub_08F1E(arg0) {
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

sub_08FEA() {
    var local_2, local_3, local_4;
    local_3 = ShotRange();
    local_4 = TargetDistanceXZ();
    if (local_3 > local_4) {
        if (local_4 * 0.5f > LandingDistanceXZ()) {
            sub_09678();
            g_landingDistance = LandingDistanceXZ();
            if (local_4 * 0.5f < g_landingDistance) {
                if (sub_09140()) {
                    return 1;
                }
            }
        } else {
            local_2 = sub_09140();
        }
    } else {
        local_2 = 0;
    }
    return local_2;
}

sub_09070() {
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
        sub_094B1();
        local_3 = sub_0935C();
    }
    SetShotAngle(local_5);
    SetShotSpeed(local_6);
    local_2 = local_3;
    return local_2;
}

sub_09140() {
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
        sub_094B1();
        sub_091D7();
        sub_09572();
        CloseEventMessageWidget();
    }
    CloseEventMessageWidget();
    return;
}

sub_091D7() {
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
        sub_09489(g_landingDistance);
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
            sub_09602();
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

sub_09489(arg0) {
    var local_2;
    local_2 = LandingToAimAngle();
    if (fabsf(local_2) >= 0.5f) {
        TurnAim(local_2);
    }
    return;
}

sub_094B1() {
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

sub_09572() {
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

sub_09602() {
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

sub_09678() {
    var local_2, local_3, local_4, local_5;
    g_aimDistance = AimDistanceXZ();
    g_landingDistance = LandingDistanceXZ();
    local_2 = g_landingDistance;
    local_4 = ShotAngle();
    do {
        local_3 = local_2;
        local_5 = local_4;
        local_4 = AddShotAngle(-1.0f);
        sub_09489(local_2);
        SimulateShot();
        local_2 = LandingDistanceXZ();
    } while (local_2 > local_3 && local_2 < g_aimDistance);
    SetShotAngle(local_5);
    return;
}

event_25(arg0, arg1) {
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
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(10.0f);
        }
        break;
    case 1:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(10.0f);
        }
        break;
    case 2:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(10.0f);
        }
        break;
    case 3:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(10.0f);
        }
        break;
    case 4:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(10.0f);
        }
        break;
    case 5:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(10.0f);
        }
        break;
    case 6:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 7:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    }
    sub_08AD5(1 | HI);
    end;
}

event_26(arg0, arg1) {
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
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(10.0f);
        }
        break;
    case 1:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(10.0f);
        }
        break;
    case 2:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(10.0f);
        }
        break;
    case 3:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(10.0f);
        }
        break;
    case 4:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(10.0f);
        }
        break;
    case 5:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(10.0f);
        }
        break;
    case 6:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 7:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    }
    sub_08AD5(1 | HI);
    end;
}

event_27(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.9f + RandomFloat() * 0.09f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1000;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1027;
    g_dislikedKind2 = 1028;
    g_preferredDistance = 14.0f;
    sub_08A6F();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    if (local_3 >= 2) {
        if (PlayerScore(arg0) + 700 < g_bestHumanScore) {
            SetPlayerField88(arg0, 38650);
            sub_096FA(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_08CA7(40.0f);
        break;
    case 1:
        g_preferredDistance = 14.0f;
        local_2 = sub_08CA7(30.0f);
        break;
    case 2:
        g_preferredDistance = 14.0f;
        local_2 = sub_08CA7(30.0f);
        break;
    case 3:
        g_preferredDistance = 14.0f;
        local_2 = sub_08CA7(30.0f);
        break;
    case 4:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(15.0f);
        }
        break;
    case 5:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(15.0f);
        }
        break;
    case 6:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(15.0f);
        }
        break;
    case 7:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(180.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_08AD5(local_2);
    end;
}

event_28(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.96f + RandomFloat() * 0.03f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1027;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_08CA7(50.0f);
        break;
    case 1:
        local_2 = sub_08CA7(45.0f);
        break;
    case 2:
        local_2 = sub_08CA7(40.0f);
        break;
    case 3:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(40.0f);
        }
        break;
    case 4:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(30.0f);
        }
        break;
    case 5:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(30.0f);
        }
        break;
    case 6:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(20.0f);
        }
        break;
    case 7:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(20.0f);
        }
        break;
    }
    sub_08AD5(local_2);
    end;
}

event_29(arg0, arg1) {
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
        local_2 = sub_08CA7(60.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_08CA7(30.0f);
        break;
    case 2:
        local_2 = sub_08CA7(30.0f);
        break;
    case 3:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(20.0f);
        }
        break;
    case 4:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 5:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 6:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 7:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(180.0f);
        }
        break;
    }
    sub_08AD5(local_2);
    end;
}

event_30(arg0, arg1) {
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
    g_dislikedKind2 = 1005;
    g_preferredDistance = 20.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 10 + 11);
        local_2 = sub_08CA7(45.0f);
        break;
    case 1:
        if (!sub_08FEA()) {
            local_2 = sub_08D9F(30.0f);
        }
        break;
    case 2:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(30.0f);
        }
        break;
    case 3:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(30.0f);
        }
        break;
    case 4:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(30.0f);
        }
        break;
    case 5:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(30.0f);
        }
        break;
    case 6:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(30.0f);
        }
        break;
    case 7:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(30.0f);
        }
        break;
    }
    sub_08AD5(local_2);
    end;
}

event_31(arg0, arg1) {
    var local_2, local_3;
    SetCpuPowerTarget(0.75f + RandomFloat() * 0.24f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1200;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 0;
    g_dislikedKind2 = 0;
    g_preferredDistance = 12.0f;
    sub_08A6F();
    local_3 = ActivePlayerField00();
    if (local_3 >= 2) {
        if (PlayerScore(arg0) + 700 < g_bestHumanScore) {
            SetPlayerField88(arg0, 38650);
            sub_096FA(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 10 + 4);
        local_2 = sub_08CA7(90.0f);
        break;
    case 1:
        local_2 = sub_08CA7(60.0f);
        break;
    case 2:
        local_2 = sub_08CA7(45.0f);
        break;
    case 3:
        local_2 = sub_08CA7(30.0f);
        break;
    case 4:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(20.0f);
        }
        break;
    case 5:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 6:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 7:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(180.0f);
        }
        break;
    }
    sub_08AD5(local_2);
    end;
}

event_32(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.97f + RandomFloat() * 0.02f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1000;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1004;
    g_dislikedKind2 = 1027;
    g_preferredDistance = 20.0f;
    sub_08A6F();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    if (local_3 >= 2) {
        if (PlayerScore(arg0) + 700 < g_bestHumanScore) {
            SetPlayerField88(arg0, 38650);
            sub_096FA(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 4.16f + 5);
        local_2 = sub_08CA7(15.0f);
        break;
    case 1:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(10.0f);
        }
        break;
    case 2:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(10.0f);
        }
        break;
    case 3:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(10.0f);
        }
        break;
    case 4:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(10.0f);
        }
        break;
    case 5:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(10.0f);
        }
        break;
    case 6:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(10.0f);
        }
        break;
    case 7:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(180.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_08AD5(local_2);
    end;
}

event_33(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1200;
    g_likedKind2 = 1000;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1027;
    g_dislikedKind2 = 1028;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08CA7(30.0f);
        break;
    case 1:
        local_2 = sub_08CA7(180.0f);
        break;
    case 2:
        local_2 = sub_08CA7(180.0f);
        break;
    case 3:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(20.0f);
        }
        break;
    case 4:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 5:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 6:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 7:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(180.0f);
        }
        break;
    }
    sub_08AD5(local_2);
    end;
}

event_34(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.9f + RandomFloat() * 0.09f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1027;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 14.0f;
    sub_08A6F();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_08CA7(45.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_08CA7(40.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_08CA7(30.0f);
        break;
    case 3:
        g_preferredDistance = 0;
        local_2 = sub_08CA7(30.0f);
        break;
    case 4:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(30.0f);
        }
        break;
    case 5:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(15.0f);
        }
        break;
    case 6:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(15.0f);
        }
        break;
    case 7:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(180.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_08AD5(local_2);
    end;
}

event_35(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1000;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1200;
    g_dislikedKind2 = 1027;
    g_preferredDistance = 20.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08CA7(20.0f);
        break;
    case 1:
        local_2 = sub_08CA7(45.0f);
        break;
    case 2:
        local_2 = sub_08CA7(45.0f);
        break;
    case 3:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(20.0f);
        }
        break;
    case 4:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 5:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 6:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 7:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(180.0f);
        }
        break;
    }
    sub_08AD5(local_2);
    end;
}

event_36(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.94f + RandomFloat() * 0.05f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1000;
    g_likedKind2 = 1029;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1027;
    g_dislikedKind2 = 1028;
    g_preferredDistance = 14.0f;
    sub_08A6F();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    if (local_3 >= 2) {
        if (PlayerScore(arg0) + 700 < g_bestHumanScore) {
            SetPlayerField88(arg0, 38650);
            sub_096FA(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_08CA7(40.0f);
        break;
    case 1:
        g_preferredDistance = 14.0f;
        local_2 = sub_08CA7(30.0f);
        break;
    case 2:
        g_preferredDistance = 14.0f;
        local_2 = sub_08CA7(30.0f);
        break;
    case 3:
        g_preferredDistance = 14.0f;
        local_2 = sub_08CA7(30.0f);
        break;
    case 4:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(15.0f);
        }
        break;
    case 5:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(15.0f);
        }
        break;
    case 6:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(15.0f);
        }
        break;
    case 7:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(180.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_08AD5(local_2);
    end;
}

event_37(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1020;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1200;
    g_dislikedKind2 = 1027;
    g_preferredDistance = 20.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08CA7(180.0f);
        break;
    case 1:
        local_2 = sub_08CA7(180.0f);
        break;
    case 2:
        local_2 = sub_08CA7(180.0f);
        break;
    case 3:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(20.0f);
        }
        break;
    case 4:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 5:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 6:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 7:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(180.0f);
        }
        break;
    }
    sub_08AD5(local_2);
    end;
}

event_38(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1011;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1200;
    g_dislikedKind2 = 1027;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08CA7(45.0f);
        break;
    case 1:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(20.0f);
        }
        break;
    case 2:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(20.0f);
        }
        break;
    case 3:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(20.0f);
        }
        break;
    case 4:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(10.0f);
        }
        break;
    case 5:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 6:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 7:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(180.0f);
        }
        break;
    }
    sub_08AD5(local_2);
    end;
}

event_39(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.99f + RandomFloat() * 0);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 0;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1027;
    g_dislikedKind2 = 1028;
    g_preferredDistance = 0;
    sub_08A6F();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_08CA7(1.0f);
        break;
    case 1:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(15.0f);
        }
        break;
    case 2:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(15.0f);
        }
        break;
    case 3:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(15.0f);
        }
        break;
    case 4:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(15.0f);
        }
        break;
    case 5:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(15.0f);
        }
        break;
    case 6:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(15.0f);
        }
        break;
    case 7:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(180.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_08AD5(local_2);
    end;
}

event_40(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1020;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1027;
    g_dislikedKind2 = 1028;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08CA7(15.0f);
        break;
    case 1:
        local_2 = sub_08CA7(15.0f);
        break;
    case 2:
        local_2 = sub_08CA7(15.0f);
        break;
    case 3:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(20.0f);
        }
        break;
    case 4:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(20.0f);
        }
        break;
    case 5:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(20.0f);
        }
        break;
    case 6:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(20.0f);
        }
        break;
    case 7:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(20.0f);
        }
        break;
    }
    sub_08AD5(local_2);
    end;
}

event_41(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.9f + RandomFloat() * 0.09f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1000;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1027;
    g_dislikedKind2 = 1028;
    g_preferredDistance = 14.0f;
    sub_08A6F();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    if (local_3 >= 2) {
        if (PlayerScore(arg0) + 700 < g_bestHumanScore) {
            SetPlayerField88(arg0, 38650);
            sub_096FA(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_08CA7(40.0f);
        break;
    case 1:
        g_preferredDistance = 14.0f;
        local_2 = sub_08CA7(30.0f);
        break;
    case 2:
        g_preferredDistance = 14.0f;
        local_2 = sub_08CA7(30.0f);
        break;
    case 3:
        g_preferredDistance = 14.0f;
        local_2 = sub_08CA7(30.0f);
        break;
    case 4:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(15.0f);
        }
        break;
    case 5:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(15.0f);
        }
        break;
    case 6:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(15.0f);
        }
        break;
    case 7:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(180.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_08AD5(local_2);
    end;
}

event_42(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1000;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1200;
    g_dislikedKind2 = 1027;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08CA7(180.0f);
        break;
    case 1:
        local_2 = sub_08CA7(180.0f);
        break;
    case 2:
        local_2 = sub_08CA7(180.0f);
        break;
    case 3:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(20.0f);
        }
        break;
    case 4:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 5:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 6:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 7:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(180.0f);
        }
        break;
    }
    sub_08AD5(local_2);
    end;
}

sub_0B0EB() {
    var local_2, local_3, local_4, local_5, local_6, local_7;
    local_4 = PlayerCount();
    local_6 = AimZone();
    local_7 = StartZone();
    if (local_7 == 1 && local_6 == 2) {
        g_aimPointTable = 78;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case 0:
                    local_5 = 39777;
                    break;
                case 1:
                    local_5 = 40129;
                    break;
                case 2:
                    local_5 = 40467;
                    break;
                case 3:
                    local_5 = 39777;
                    break;
                case 4:
                    local_5 = 40467;
                    break;
                case 5:
                    local_5 = 39777;
                    break;
                case 6:
                    local_5 = 40129;
                    break;
                case 7:
                    local_5 = 40467;
                    break;
                case 8:
                    local_5 = 39777;
                    break;
                case 9:
                    local_5 = 39777;
                    break;
                case 10:
                    local_5 = 40467;
                    break;
                case 11:
                    local_5 = 40467;
                    break;
                case 12:
                    local_5 = 40129;
                    break;
                case 13:
                    local_5 = 40467;
                    break;
                case 14:
                    local_5 = 40129;
                    break;
                case 15:
                    local_5 = 40467;
                    break;
                case 16:
                    local_5 = 39777;
                    break;
                case 17:
                    local_5 = 40467;
                    break;
                case 18:
                    local_5 = 39777;
                    break;
                case 19:
                    local_5 = 40129;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 1 && local_6 == 3) {
        g_aimPointTable = 79;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case 0:
                    local_5 = 39777;
                    break;
                case 1:
                    local_5 = 39777;
                    break;
                case 2:
                    local_5 = 40467;
                    break;
                case 3:
                    local_5 = 41220;
                    break;
                case 4:
                    local_5 = 39777;
                    break;
                case 5:
                    local_5 = 41220;
                    break;
                case 6:
                    local_5 = 40467;
                    break;
                case 7:
                    local_5 = 40467;
                    break;
                case 8:
                    local_5 = 41220;
                    break;
                case 9:
                    local_5 = 40467;
                    break;
                case 10:
                    local_5 = 39777;
                    break;
                case 11:
                    local_5 = 40467;
                    break;
                case 12:
                    local_5 = 39777;
                    break;
                case 13:
                    local_5 = 39777;
                    break;
                case 14:
                    local_5 = 41220;
                    break;
                case 15:
                    local_5 = 40467;
                    break;
                case 16:
                    local_5 = 39777;
                    break;
                case 17:
                    local_5 = 41220;
                    break;
                case 18:
                    local_5 = 39777;
                    break;
                case 19:
                    local_5 = 41220;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 2 && local_6 == 1) {
        g_aimPointTable = 80;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case 0:
                    local_5 = 39777;
                    break;
                case 1:
                    local_5 = 39777;
                    break;
                case 2:
                    local_5 = 40467;
                    break;
                case 3:
                    local_5 = 41993;
                    break;
                case 4:
                    local_5 = 39777;
                    break;
                case 5:
                    local_5 = 39777;
                    break;
                case 6:
                    local_5 = 41993;
                    break;
                case 7:
                    local_5 = 40467;
                    break;
                case 8:
                    local_5 = 40467;
                    break;
                case 9:
                    local_5 = 41993;
                    break;
                case 10:
                    local_5 = 39777;
                    break;
                case 11:
                    local_5 = 40467;
                    break;
                case 12:
                    local_5 = 40467;
                    break;
                case 13:
                    local_5 = 40467;
                    break;
                case 14:
                    local_5 = 39777;
                    break;
                case 15:
                    local_5 = 39777;
                    break;
                case 16:
                    local_5 = 41993;
                    break;
                case 17:
                    local_5 = 40467;
                    break;
                case 18:
                    local_5 = 39777;
                    break;
                case 19:
                    local_5 = 41993;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 2 && local_6 == 3) {
        g_aimPointTable = 81;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case 0:
                    local_5 = 39777;
                    break;
                case 1:
                    local_5 = 39777;
                    break;
                case 2:
                    local_5 = 40467;
                    break;
                case 3:
                    local_5 = 42698;
                    break;
                case 4:
                    local_5 = 39777;
                    break;
                case 5:
                    local_5 = 40467;
                    break;
                case 6:
                    local_5 = 43468;
                    break;
                case 7:
                    local_5 = 40467;
                    break;
                case 8:
                    local_5 = 39777;
                    break;
                case 9:
                    local_5 = 43468;
                    break;
                case 10:
                    local_5 = 39777;
                    break;
                case 11:
                    local_5 = 40467;
                    break;
                case 12:
                    local_5 = 43135;
                    break;
                case 13:
                    local_5 = 43135;
                    break;
                case 14:
                    local_5 = 40467;
                    break;
                case 15:
                    local_5 = 42698;
                    break;
                case 16:
                    local_5 = 39777;
                    break;
                case 17:
                    local_5 = 43135;
                    break;
                case 18:
                    local_5 = 39777;
                    break;
                case 19:
                    local_5 = 43135;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 3 && local_6 == 1) {
        g_aimPointTable = 82;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case 0:
                    local_5 = 39777;
                    break;
                case 1:
                    local_5 = 39777;
                    break;
                case 2:
                    local_5 = 40467;
                    break;
                case 3:
                    local_5 = 44190;
                    break;
                case 4:
                    local_5 = 40467;
                    break;
                case 5:
                    local_5 = 39777;
                    break;
                case 6:
                    local_5 = 40467;
                    break;
                case 7:
                    local_5 = 43814;
                    break;
                case 8:
                    local_5 = 40467;
                    break;
                case 9:
                    local_5 = 43814;
                    break;
                case 10:
                    local_5 = 39777;
                    break;
                case 11:
                    local_5 = 40467;
                    break;
                case 12:
                    local_5 = 39777;
                    break;
                case 13:
                    local_5 = 43814;
                    break;
                case 14:
                    local_5 = 39777;
                    break;
                case 15:
                    local_5 = 44190;
                    break;
                case 16:
                    local_5 = 40467;
                    break;
                case 17:
                    local_5 = 43814;
                    break;
                case 18:
                    local_5 = 39777;
                    break;
                case 19:
                    local_5 = 44190;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    } else {
        g_aimPointTable = 83;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case 0:
                    local_5 = 39777;
                    break;
                case 1:
                    local_5 = 39777;
                    break;
                case 2:
                    local_5 = 40467;
                    break;
                case 3:
                    local_5 = 44522;
                    break;
                case 4:
                    local_5 = 40467;
                    break;
                case 5:
                    local_5 = 40467;
                    break;
                case 6:
                    local_5 = 44522;
                    break;
                case 7:
                    local_5 = 40467;
                    break;
                case 8:
                    local_5 = 39777;
                    break;
                case 9:
                    local_5 = 39777;
                    break;
                case 10:
                    local_5 = 44959;
                    break;
                case 11:
                    local_5 = 40467;
                    break;
                case 12:
                    local_5 = 39777;
                    break;
                case 13:
                    local_5 = 44959;
                    break;
                case 14:
                    local_5 = 44959;
                    break;
                case 15:
                    local_5 = 39777;
                    break;
                case 16:
                    local_5 = 44522;
                    break;
                case 17:
                    local_5 = 44959;
                    break;
                case 18:
                    local_5 = 39777;
                    break;
                case 19:
                    local_5 = 44522;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    }
    return;
}
