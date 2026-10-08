// city3.db: 62 events, 42 subroutines (tools/kerovm_decompile.py)

sub_005AC(arg0, arg1) {
    var local_2, local_3, local_4;
    local_3 = AllocActor(5, arg0, -1);
    if (local_3) {
        local_4 = AllocRenderSlotEntry(arg0, 9, 0);
        SetActorExtraDataVec3Field0x18(local_4, 0, 0.6f, -1.0f);
        if (!local_4) {
            ReleaseActor(local_3);
            local_3 = 0;
        } else {
            ClearActorFlags(local_3, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
            SetActorFlags(local_3, ACTOR_FLAG_DYNAMIC);
            SetActorSubStateWord0x0(local_4, local_3);
            AllocTaskAndApplyExtendedSpawnFields2(local_3, 0, 25, 14, GetActor(638));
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

sub_016E0(arg0, arg1, arg2, arg3, arg4, arg5) {
    StartSceneViewDuel(arg0, arg1, arg2, arg3, arg4, 0, arg5, 1);
    return;
}

sub_01955(arg0) {
    var local_2;
    local_2 = PlayMode();
    if (local_2 == 0 || local_2 == 1) {
        SetGimmickSeenBits(4, 1 << arg0);
        if (GetGimmickSeenBits(4) == 511) {
            UnlockBottleCap(22);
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

sub_02376(arg0, arg1) {
    var local_2, local_3, local_4;
    local_4 = ActiveFrog();
    local_2 = UpdateLevelTallySoundAndCounter(5, arg1);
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

sub_02A40(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = UpdateLevelTallySoundAndCounter(7, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 1.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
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
        SetActorPos(local_3, 10.72f, 4.0f, 78.05f);
        if (local_4) {
            SetActorPos(local_4, 10.72f, 4.0f, 78.05f);
        }
        if (local_5) {
            SetActorPos(local_5, 10.72f, 4.0f, 78.05f);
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
        SetActorPos(local_3, 71.37f, 3.0f, 50.79f);
        if (local_4) {
            SetActorPos(local_4, 71.37f, 3.0f, 50.79f);
        }
        if (local_5) {
            SetActorPos(local_5, 71.37f, 3.0f, 50.79f);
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
        SetActorPos(local_3, 34.0f, 0.5f, 13.5f);
        if (local_4) {
            SetActorPos(local_4, 34.0f, 0.5f, 13.5f);
        }
        if (local_5) {
            SetActorPos(local_5, 34.0f, 0.5f, 13.5f);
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
        AxisAngleToSceneRotation(0.049f, 0.992f, -0.117f, 3.764f);
        SetVecXYZ(8.67f, 4.87f, 80.59f);
        FaceToward(local_7, 8.67f, 4.87f, 80.59f);
        if (local_11) {
            FaceToward(local_11, 8.67f, 4.87f, 80.59f);
        }
        if (local_12) {
            FaceToward(local_12, 8.67f, 4.87f, 80.59f);
        }
        break;
    case 2:
        AxisAngleToSceneRotation(-0.062f, 0.991f, -0.111f, 1.931f);
        SetVecXYZ(74.12f, 3.66f, 51.87f);
        FaceToward(local_7, 74.12f, 3.66f, 51.87f);
        if (local_11) {
            FaceToward(local_11, 74.12f, 3.66f, 51.87f);
        }
        if (local_12) {
            FaceToward(local_12, 74.12f, 3.66f, 51.87f);
        }
        break;
    case 3:
        AxisAngleToSceneRotation(-0.795f, -0.605f, -0.023f, 0.275f);
        SetVecXYZ(34.03f, 1.25f, 10.4f);
        FaceToward(local_7, 34.03f, 1.25f, 10.4f);
        if (local_11) {
            FaceToward(local_11, 34.03f, 1.25f, 10.4f);
        }
        if (local_12) {
            FaceToward(local_12, 34.03f, 1.25f, 10.4f);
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
    local_2 = GetActivePlayer();
    switch (arg0) {
    case 0:
        if (TestBitFlagInRecordArray1(15)) {
            ClearActorFlags(GetActor(451), ACTOR_FLAG_DISABLED);
            ClearActorFlags(GetActor(371), ACTOR_FLAG_DISABLED);
            ClearBitFlagInRecordArray1(15);
            end_event();
        }
        break;
    case 1:
        sub_028DC(0, 0);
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
        sub_0282A(0, 0);
        if (GetSlotByteField0x84(local_2) != 7 || local_3 != 11 || local_3 != 12) {
            SetSlotByteField0x70(4);
        }
        break;
    case 3:
        sub_02A40(0, 0);
        break;
    case 9:
        sub_02F26(0, 0);
        break;
    }
    end;
}

event_2(arg0, arg1) {
    SetBitFlagInRecordArray1(15);
    SetActorFlags(GetActor(451), ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(371), ACTOR_FLAG_DISABLED);
    end_event();
    end;
}

event_3(arg0, arg1) {
    ClearBitFlagInRecordArray1(15);
    ClearActorFlags(GetActor(451), ACTOR_FLAG_DISABLED);
    ClearActorFlags(GetActor(371), ACTOR_FLAG_DISABLED);
    end_event();
    end;
}

event_4(arg0, arg1) {
    var local_2, local_4, local_5, local_7;
    local_5 = GetActivePlayer();
    local_7 = ActorField0x1ABits(arg0);
    local_2 = ActiveFrog();
    switch (arg1) {
    case 1:
        if (local_7 == 58) {
            SetActorFlags(GetActor(444), ACTOR_FLAG_DISABLED);
        } else if (local_7 == 50) {
            SetActorFlags(GetActor(445), ACTOR_FLAG_DISABLED);
        } else if (local_7 == 52) {
            SetActorFlags(GetActor(446), ACTOR_FLAG_DISABLED);
        } else if (local_7 == 54) {
            SetActorFlags(GetActor(447), ACTOR_FLAG_DISABLED);
        } else if (local_7 == 56) {
            SetActorFlags(GetActor(448), ACTOR_FLAG_DISABLED);
        } else if (local_7 == 250) {
            SetActorFlags(GetActor(449), ACTOR_FLAG_DISABLED);
        } else if (local_7 == 369) {
            SetActorFlags(GetActor(450), ACTOR_FLAG_DISABLED);
        } else if (local_7 == 371) {
            SetActorFlags(GetActor(451), ACTOR_FLAG_DISABLED);
        } else if (local_7 == 394) {
            SetActorFlags(GetActor(452), ACTOR_FLAG_DISABLED);
        }
        CopySceneSlotView(1, 0);
        ActivateView(1);
        SetCameraMode(0);
        SetCameraFollowTarget(arg0, 0.5f);
        PlaceFollowViewEye(0, -15.0f, 6.0f);
        RefreshCameraLookAt();
        break;
    case 2:
        break;
    case 3:
        StartTimingCountdown(0);
        break;
    case 6:
        SetTimingCountdownStep(0, 3);
        break;
    case 7:
        SetTimingCountdownStep(0, 2);
        break;
    case 8:
        SetTimingCountdownStep(0, 1);
        Wait(35);
        sub_005AC(arg0, 1);
        break;
    case 9:
        SetTimingCountdownStep(0, 0);
        break;
    case 4:
        Wait(16);
        StopTimingCountdown(0);
        local_4 = GetTimingPressError(0);
        if (GetSlotByteField0x84(local_5) == 15 || GetSlotByteField0x84(local_5) == 7) {
            sub_02883(arg0, 5);
        } else if (local_4 == 0) {
            sub_02883(arg0, 5);
        } else if (local_4 < 2) {
            sub_02883(arg0, 4);
        } else if (local_4 < 10) {
            sub_02883(arg0, 3);
        } else if (local_4 < 20) {
            sub_02883(arg0, 2);
            if (GetSlotByteField0x84(local_5) != 7) {
                SetSlotByteField0x70(5);
            }
        } else if (local_4 < 30) {
            sub_02883(arg0, 1);
            if (GetSlotByteField0x84(local_5) != 7) {
                SetSlotByteField0x70(5);
            }
        } else {
            sub_02883(arg0, 0);
            if (GetSlotByteField0x84(local_5) != 7) {
                SetSlotByteField0x70(6);
            }
        }
        break;
    case 5:
        local_2 = ActiveFrog();
        ActivateView(0);
        SetCameraMode(1);
        SetCameraFollowTarget(local_2, 0);
        RefreshCameraLookAt();
        if (local_7 == 58) {
            ClearActorFlags(GetActor(444), ACTOR_FLAG_DISABLED);
            sub_01955(0);
        } else if (local_7 == 50) {
            ClearActorFlags(GetActor(445), ACTOR_FLAG_DISABLED);
            sub_01955(1);
        } else if (local_7 == 52) {
            ClearActorFlags(GetActor(446), ACTOR_FLAG_DISABLED);
            sub_01955(2);
        } else if (local_7 == 54) {
            ClearActorFlags(GetActor(447), ACTOR_FLAG_DISABLED);
            sub_01955(3);
        } else if (local_7 == 56) {
            ClearActorFlags(GetActor(448), ACTOR_FLAG_DISABLED);
            sub_01955(4);
        } else if (local_7 == 250) {
            ClearActorFlags(GetActor(449), ACTOR_FLAG_DISABLED);
            sub_01955(5);
        } else if (local_7 == 369) {
            ClearActorFlags(GetActor(450), ACTOR_FLAG_DISABLED);
            sub_01955(6);
        } else if (local_7 == 371) {
            ClearActorFlags(GetActor(451), ACTOR_FLAG_DISABLED);
            sub_01955(7);
        } else if (local_7 == 394) {
            ClearActorFlags(GetActor(452), ACTOR_FLAG_DISABLED);
            sub_01955(8);
        }
        break;
    }
    end;
}

event_5(arg0, arg1) {
    var local_3, local_4;
    local_3 = GetActivePlayer();
    switch (arg1) {
    case 1:
        break;
    case 2:
        LinkRenderSlot(GetActor(90), ActiveFrog(), 1.0f);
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
        sub_02376(arg0, 0);
        break;
    case 5:
        sub_02376(arg0, 1);
        break;
    case 6:
        break;
    }
    end;
}

event_6(arg0, arg1) {
    var local_2;
    local_2 = ActorField0x1ABits(arg0);
    SetSharedFloatField0x8(8.0f);
    SetSharedFloatField0x4(0);
    switch (arg1) {
    case 1:
        if (TestBitFlagInRecordArray1(0)) {
            CopySceneSlotView(1, 0);
            ActivateView(1);
            SetCameraMode(11);
            SetCornerShotBase(arg0);
            SetCornerShotCorner(-1);
            SetCameraFollowTarget(arg0, 0);
            RefreshCameraLookAt();
        } else {
            SetBitFlagInRecordArray1(0);
            CopySceneSlotView(1, 0);
            ActivateView(1);
            SetCameraMode(0);
            if (local_2 == 95 || local_2 == 136 || local_2 == 141 || local_2 == 416) {
                AxisAngleToSceneRotation(-0.19891f, -0.96053f, 0.19448f, 1.60154f);
                SetVecXYZ(12.02f, 16.46f, 83.37f);
            } else if (local_2 == 129 || local_2 == 130 || local_2 == 131 || local_2 == 132) {
                AxisAngleToSceneRotation(-0.54622f, 0.79416f, -0.26639f, 0.92569f);
                SetVecXYZ(31.43f, 19.54f, 55.32f);
            } else if (local_2 == 147 || local_2 == 219 || local_2 == 247 || local_2 == 413) {
                AxisAngleToSceneRotation(-0.98726f, -0.15796f, -0.01931f, 0.63189f);
                SetVecXYZ(60.16f, 27.73f, 11.78f);
            } else if (local_2 == 223 || local_2 == 224 || local_2 == 225 || local_2 == 411) {
                AxisAngleToSceneRotation(0.1205f, 0.95159f, -0.28276f, 3.94629f);
                SetVecXYZ(22.45f, 31.2f, 46.86f);
            } else {
                CopySceneSlotView(2, 1);
                ActivateView(2);
                SetCameraMode(11);
                SetCornerShotBase(arg0);
                SetCornerShotCorner(-1);
            }
            SetCameraFollowTarget(arg0, 0);
            RefreshCameraLookAt();
        }
        break;
    case 2:
        ActivateView(0);
        RefreshCameraLookAt();
        break;
    case 3:
        break;
    case 5:
        sub_02B4B(arg0, 0);
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(65));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(66));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(67));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(68));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(69));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(70));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(71));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(72));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(73));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(74));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(206));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(207));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(208));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(209));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(210));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(211));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(204));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(205));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(203));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(248));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(249));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(96));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(97));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(349));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(350));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(351));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(352));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(353));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(354));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(355));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(88));
        break;
    case 6:
        sub_02B4B(arg0, 1);
        SetActorFlags(GetActor(65), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(66), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(67), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(68), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(69), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(70), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(71), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(72), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(73), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(74), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(206), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(207), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(208), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(209), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(210), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(211), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(204), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(205), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(203), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(248), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(249), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(96), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(97), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(349), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(350), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(351), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(352), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(353), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(354), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(355), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(88), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        break;
    }
    end;
}

event_7(arg0, arg1) {
    var local_2, local_4, local_5, local_6, local_7, local_8, local_9;
    local_9 = ActiveFrogKind();
    local_7 = ActorField0x1ABits(arg0);
    switch (local_7) {
    case 0:
        local_6 = 0;
        break;
    case 112:
        local_6 = GetActor(106);
        SetActorFlags(GetActor(420), ACTOR_FLAG_DISABLED);
        ClearActorFlags(GetActor(421), ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(116), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        break;
    case 113:
        local_6 = GetActor(107);
        SetActorFlags(GetActor(422), ACTOR_FLAG_DISABLED);
        ClearActorFlags(GetActor(423), ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(117), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        break;
    case 114:
        local_6 = GetActor(108);
        SetActorFlags(GetActor(424), ACTOR_FLAG_DISABLED);
        ClearActorFlags(GetActor(425), ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(118), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        break;
    case 115:
        local_6 = GetActor(109);
        SetActorFlags(GetActor(426), ACTOR_FLAG_DISABLED);
        ClearActorFlags(GetActor(427), ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(119), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        break;
    case 256:
        local_6 = GetActor(252);
        SetActorFlags(GetActor(428), ACTOR_FLAG_DISABLED);
        ClearActorFlags(GetActor(429), ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(260), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        break;
    case 257:
        local_6 = GetActor(253);
        SetActorFlags(GetActor(430), ACTOR_FLAG_DISABLED);
        ClearActorFlags(GetActor(431), ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(261), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        break;
    case 258:
        local_6 = GetActor(254);
        SetActorFlags(GetActor(432), ACTOR_FLAG_DISABLED);
        ClearActorFlags(GetActor(433), ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(262), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        break;
    case 392:
        local_6 = GetActor(419);
        SetActorFlags(GetActor(434), ACTOR_FLAG_DISABLED);
        ClearActorFlags(GetActor(435), ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(393), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        break;
    }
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
        PlaceFollowViewEye(0, -15.0f, 5.0f);
        RefreshCameraLookAt();
        break;
    case 1:
        local_4 = GetActivePlayer();
        if (GetSlotByteField0x84(local_4) == 17 || local_9 == 2) {
            local_8 = Random() % 10 + 1;
            if (local_8 < 4) {
                local_2 = sub_0316F(2);
            } else {
                local_2 = sub_0316F(1);
            }
        } else if (local_9 == 1 || local_9 == 3 || local_9 == 13) {
            local_8 = Random() % 10 + 1;
            if (local_8 < 3) {
                local_2 = sub_0316F(2);
            } else if (local_8 < 9) {
                local_2 = sub_0316F(1);
            } else {
                local_2 = sub_0316F(0);
            }
        } else if (local_9 == 12) {
            local_8 = Random() % 10 + 1;
            if (local_8 < 5) {
                local_2 = sub_0316F(1);
            } else {
                local_2 = sub_0316F(0);
            }
        } else {
            local_8 = Random() % 10 + 1;
            if (local_8 < 2) {
                local_2 = sub_0316F(2);
            } else if (local_8 < 7) {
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
        StartTurningActor(local_6);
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

event_8(arg0, arg1) {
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

event_9(arg0, arg1) {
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

event_10(arg0, arg1) {
    TryPickUpItem(GetActor(93), ActiveFrog());
    end;
}

event_11(arg0, arg1) {
    TryPickUpItem(GetActor(95), ActiveFrog());
    end;
}

event_12(arg0, arg1) {
    TryPickUpItem(GetActor(129), ActiveFrog());
    end;
}

event_13(arg0, arg1) {
    TryPickUpItem(GetActor(130), ActiveFrog());
    end;
}

event_14(arg0, arg1) {
    TryPickUpItem(GetActor(131), ActiveFrog());
    end;
}

event_15(arg0, arg1) {
    TryPickUpItem(GetActor(132), ActiveFrog());
    end;
}

event_16(arg0, arg1) {
    TryPickUpItem(GetActor(133), ActiveFrog());
    end;
}

event_17(arg0, arg1) {
    TryPickUpItem(GetActor(134), ActiveFrog());
    end;
}

event_18(arg0, arg1) {
    TryPickUpItem(GetActor(135), ActiveFrog());
    end;
}

event_19(arg0, arg1) {
    TryPickUpItem(GetActor(136), ActiveFrog());
    end;
}

event_20(arg0, arg1) {
    TryPickUpItem(GetActor(137), ActiveFrog());
    end;
}

event_21(arg0, arg1) {
    TryPickUpItem(GetActor(141), ActiveFrog());
    end;
}

event_22(arg0, arg1) {
    TryPickUpItem(GetActor(143), ActiveFrog());
    end;
}

event_23(arg0, arg1) {
    TryPickUpItem(GetActor(145), ActiveFrog());
    end;
}

event_24(arg0, arg1) {
    TryPickUpItem(GetActor(147), ActiveFrog());
    end;
}

event_25(arg0, arg1) {
    TryPickUpItem(GetActor(219), ActiveFrog());
    end;
}

event_26(arg0, arg1) {
    TryPickUpItem(GetActor(220), ActiveFrog());
    end;
}

event_27(arg0, arg1) {
    TryPickUpItem(GetActor(221), ActiveFrog());
    end;
}

event_28(arg0, arg1) {
    TryPickUpItem(GetActor(222), ActiveFrog());
    end;
}

event_29(arg0, arg1) {
    TryPickUpItem(GetActor(223), ActiveFrog());
    end;
}

event_30(arg0, arg1) {
    TryPickUpItem(GetActor(224), ActiveFrog());
    end;
}

event_31(arg0, arg1) {
    TryPickUpItem(GetActor(225), ActiveFrog());
    end;
}

event_32(arg0, arg1) {
    TryPickUpItem(GetActor(245), ActiveFrog());
    end;
}

event_33(arg0, arg1) {
    TryPickUpItem(GetActor(247), ActiveFrog());
    end;
}

event_34(arg0, arg1) {
    TryPickUpItem(GetActor(410), ActiveFrog());
    end;
}

event_35(arg0, arg1) {
    TryPickUpItem(GetActor(411), ActiveFrog());
    end;
}

event_36(arg0, arg1) {
    TryPickUpItem(GetActor(412), ActiveFrog());
    end;
}

event_37(arg0, arg1) {
    TryPickUpItem(GetActor(413), ActiveFrog());
    end;
}

event_38(arg0, arg1) {
    TryPickUpItem(GetActor(414), ActiveFrog());
    end;
}

event_39(arg0, arg1) {
    TryPickUpItem(GetActor(415), ActiveFrog());
    end;
}

event_40(arg0, arg1) {
    TryPickUpItem(GetActor(416), ActiveFrog());
    end;
}

event_41(arg0, arg1) {
    var local_6, local_7;
    if (CheckMusicEnabled()) {
        DispatchOneArgByFlag1(7, 1);
    }
    SetLevelDataField0x85F8(69);
    sub_02185();
    SetSkyDomePosition(36.0f, -10.0f, 45.0f);
    sub_0B5D1();
    FlagsToChain(GetActor(606), GetActor(607));
    FlagsToChain(GetActor(610), GetActor(611));
    ClearBitFlagInRecordArray1(0);
    sub_08D0F();
    QueueActorSpawnB(GetActor(10), 62);
    QueueActorSpawnB(GetActor(11), 62);
    QueueActorSpawnB(GetActor(12), 62);
    SetActorField0x17AndExtraDataShortField0x56(60, 2.0f + 0.05f, 6.5f);
    SetActorField0x17AndExtraDataShortField0x56(61, 3.0f + 0.05f, 6.5f);
    SetActorField0x17AndExtraDataShortField0x56(62, 3.0f + 0.05f, 6.7f);
    SetActorField0x17AndExtraDataShortField0x56(63, 2.0f + 0.05f, 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(64, 2.0f + 0.05f, 6.3f);
    SetActorField0x17AndExtraDataShortField0x56(239, 2.0f + 0.05f, 5.8f);
    SetActorField0x17AndExtraDataShortField0x56(241, 3.0f + 0.05f, 6.5f);
    SetActorField0x17AndExtraDataShortField0x56(242, 3.0f + 0.05f, 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(243, 2.0f + 0.05f, 6.5f);
    SetActorField0x17AndExtraDataShortField0x56(226, 2.0f + 0.05f, 5.8f);
    SetActorField0x17AndExtraDataShortField0x56(227, 3.0f + 0.05f, 6.5f);
    SetActorField0x17AndExtraDataShortField0x56(228, 2.0f + 0.05f, 6.7f);
    SetActorField0x17AndExtraDataShortField0x56(229, 2.0f + 0.05f, 6.0f);
    SetActorField0x17AndExtraDataShortField0x56(230, 2.0f + 0.05f, 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(231, 2.0f + 0.05f, 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(196, 2.0f + 0.05f, 5.7f);
    SetActorField0x17AndExtraDataShortField0x56(197, 3.0f + 0.05f, 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(198, 2.0f + 0.05f, 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(199, 2.0f + 0.05f, 6.3f);
    SetActorField0x17AndExtraDataShortField0x56(86, 2.0f + 0.05f, 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(98, 2.0f + 0.05f, 6.8f);
    SetActorField0x17AndExtraDataShortField0x56(87, 2.0f + 0.05f, 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(99, 2.0f + 0.05f, 5.0f);
    InitActorLink(GetActor(90), GetActor(91));
    InitActorCode1F(GetActor(148), 50);
    InitActorCode1F(GetActor(149), 50);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(150), 50);
    InitActorCode1F(GetActor(151), 50);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(152), 50);
    InitActorCode1F(GetActor(153), 50);
    InitActorCode1F(GetActor(154), 50);
    InitActorCode1F(GetActor(155), 50);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(156), 50);
    InitActorCode1F(GetActor(157), 50);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(158), 50);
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
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(169), 50);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(170), 50);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(171), 50);
    InitActorCode1F(GetActor(172), 50);
    InitActorCode1F(GetActor(173), 50);
    InitActorCode1F(GetActor(174), 50);
    InitActorCode1F(GetActor(175), 50);
    InitActorCode1F(GetActor(176), 50);
    InitActorCode1F(GetActor(266), 10);
    InitActorCode1F(GetActor(267), 10);
    InitActorCode1F(GetActor(268), 10);
    InitActorCode1F(GetActor(269), 10);
    InitActorCode1F(GetActor(270), 10);
    InitActorCode1F(GetActor(271), 10);
    InitActorCode1F(GetActor(272), 10);
    InitActorCode1F(GetActor(273), 10);
    InitActorCode1F(GetActor(274), 10);
    InitActorCode1F(GetActor(275), 10);
    InitActorCode1F(GetActor(276), 50);
    InitActorCode1F(GetActor(277), 50);
    InitActorCode1F(GetActor(279), 50);
    InitActorCode1F(GetActor(280), 50);
    InitActorCode1F(GetActor(281), 10);
    InitActorCode1F(GetActor(282), 50);
    InitActorCode1F(GetActor(283), 50);
    InitActorCode1F(GetActor(284), 50);
    InitActorCode1F(GetActor(285), 50);
    InitActorCode1F(GetActor(286), 50);
    InitActorCode1F(GetActor(287), 50);
    InitActorCode1F(GetActor(288), 50);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(289), 50);
    InitActorCode1F(GetActor(362), 50);
    InitActorCode1F(GetActor(363), 50);
    InitActorCode1F(GetActor(364), 50);
    InitActorCode1F(GetActor(365), 50);
    InitActorCode1F(GetActor(366), 50);
    InitActorCode1F(GetActor(367), 50);
    InitActorCode1F(GetActor(368), 50);
    InitActorCode1F(GetActor(318), 50);
    InitActorCode1F(GetActor(319), 10);
    InitActorCode1F(GetActor(320), 10);
    InitActorCode1F(GetActor(321), 10);
    InitActorCode1F(GetActor(322), 50);
    InitActorCode1F(GetActor(323), 50);
    InitActorCode1F(GetActor(324), 50);
    InitActorCode1F(GetActor(325), 10);
    InitActorCode1F(GetActor(326), 10);
    InitActorCode1F(GetActor(327), 10);
    InitActorCode1F(GetActor(328), 10);
    InitActorCode1F(GetActor(329), 10);
    InitActorCode1F(GetActor(330), 10);
    InitActorCode1F(GetActor(331), 10);
    InitActorCode1F(GetActor(332), 10);
    InitActorCode1F(GetActor(333), 10);
    InitActorCode1F(GetActor(334), 10);
    InitActorCode1F(GetActor(335), 10);
    InitActorCode1F(GetActor(336), 10);
    InitActorCode1F(GetActor(337), 10);
    InitActorCode1F(GetActor(338), 10);
    InitActorCode1F(GetActor(339), 10);
    InitActorCode1F(GetActor(340), 10);
    InitActorCode1F(GetActor(341), 10);
    InitActorCode1F(GetActor(342), 10);
    InitActorCode1F(GetActor(343), 10);
    InitActorCode1F(GetActor(344), 10);
    InitActorCode1F(GetActor(345), 10);
    InitActorCode1F(GetActor(346), 10);
    InitActorCode1F(GetActor(347), 10);
    InitActorCode1F(GetActor(348), 10);
    InitActorCode1F(GetActor(359), 10);
    InitActorCode1F(GetActor(360), 10);
    InitActorCode1F(GetActor(361), 10);
    InitActorCode1F(GetActor(373), 50);
    InitActorCode1F(GetActor(374), 50);
    InitActorCode1F(GetActor(375), 50);
    InitActorCode1F(GetActor(376), 50);
    InitActorCode1F(GetActor(377), 10);
    InitActorCode1F(GetActor(378), 10);
    InitActorCode1F(GetActor(379), 10);
    InitActorCode1F(GetActor(380), 10);
    InitActorCode1F(GetActor(381), 10);
    InitActorCode1F(GetActor(382), 10);
    InitActorCode1F(GetActor(383), 10);
    InitActorCode1F(GetActor(384), 10);
    InitActorCode1F(GetActor(385), 10);
    InitActorCode1F(GetActor(386), 10);
    InitActorCode1F(GetActor(387), 50);
    InitActorCode1F(GetActor(388), 50);
    InitActorCode1F(GetActor(389), 50);
    InitActorCode1F(GetActor(390), 50);
    InitActorCode1F(GetActor(391), 50);
    InitActorCode1F(GetActor(396), 10);
    InitActorCode1F(GetActor(397), 10);
    InitActorCode1F(GetActor(398), 10);
    InitActorCode1F(GetActor(399), 10);
    InitActorCode1F(GetActor(400), 10);
    InitActorCode1F(GetActor(401), 10);
    InitActorCode1F(GetActor(402), 10);
    InitActorCode1F(GetActor(403), 10);
    InitActorCode1F(GetActor(404), 10);
    InitActorCode1F(GetActor(405), 10);
    InitActorCode1F(GetActor(406), 10);
    InitActorCode1F(GetActor(407), 10);
    InitActorCode1F(GetActor(408), 50);
    InitActorCode1F(GetActor(409), 50);
    InitActorCode1F(GetActor(417), 50);
    InitActorCode1F(GetActor(418), 50);
    InitActorCode1F(GetActor(65), 100);
    InitActorCode1F(GetActor(66), 100);
    InitActorCode1F(GetActor(67), 100);
    InitActorCode1F(GetActor(68), 100);
    InitActorCode1F(GetActor(69), 100);
    InitActorCode1F(GetActor(70), 100);
    InitActorCode1F(GetActor(71), 100);
    InitActorCode1F(GetActor(72), 100);
    InitActorCode1F(GetActor(73), 100);
    InitActorCode1F(GetActor(74), 100);
    InitActorCode1F(GetActor(206), 100);
    InitActorCode1F(GetActor(207), 100);
    InitActorCode1F(GetActor(208), 100);
    InitActorCode1F(GetActor(209), 100);
    InitActorCode1F(GetActor(210), 100);
    InitActorCode1F(GetActor(211), 100);
    InitActorCode1F(GetActor(204), 100);
    InitActorCode1F(GetActor(205), 100);
    InitActorCode1F(GetActor(203), 100);
    InitActorCode1F(GetActor(248), 100);
    InitActorCode1F(GetActor(249), 100);
    InitActorCode1F(GetActor(96), 100);
    InitActorCode1F(GetActor(97), 100);
    InitActorCode1F(GetActor(349), 100);
    InitActorCode1F(GetActor(350), 100);
    InitActorCode1F(GetActor(351), 100);
    InitActorCode1F(GetActor(352), 100);
    InitActorCode1F(GetActor(353), 100);
    InitActorCode1F(GetActor(354), 100);
    InitActorCode1F(GetActor(355), 100);
    InitActorCode1F(GetActor(88), 100);
    SetActorExtraDataBitFlag0x1F(GetActor(65));
    SetActorExtraDataBitFlag0x1F(GetActor(66));
    SetActorExtraDataBitFlag0x1F(GetActor(67));
    SetActorExtraDataBitFlag0x1F(GetActor(68));
    SetActorExtraDataBitFlag0x1F(GetActor(69));
    SetActorExtraDataBitFlag0x1F(GetActor(70));
    SetActorExtraDataBitFlag0x1F(GetActor(71));
    SetActorExtraDataBitFlag0x1F(GetActor(72));
    SetActorExtraDataBitFlag0x1F(GetActor(73));
    SetActorExtraDataBitFlag0x1F(GetActor(74));
    SetActorExtraDataBitFlag0x1F(GetActor(206));
    SetActorExtraDataBitFlag0x1F(GetActor(207));
    SetActorExtraDataBitFlag0x1F(GetActor(208));
    SetActorExtraDataBitFlag0x1F(GetActor(209));
    SetActorExtraDataBitFlag0x1F(GetActor(210));
    SetActorExtraDataBitFlag0x1F(GetActor(211));
    SetActorExtraDataBitFlag0x1F(GetActor(204));
    SetActorExtraDataBitFlag0x1F(GetActor(205));
    SetActorExtraDataBitFlag0x1F(GetActor(203));
    SetActorExtraDataBitFlag0x1F(GetActor(248));
    SetActorExtraDataBitFlag0x1F(GetActor(249));
    SetActorExtraDataBitFlag0x1F(GetActor(96));
    SetActorExtraDataBitFlag0x1F(GetActor(97));
    SetActorExtraDataBitFlag0x1F(GetActor(349));
    SetActorExtraDataBitFlag0x1F(GetActor(350));
    SetActorExtraDataBitFlag0x1F(GetActor(351));
    SetActorExtraDataBitFlag0x1F(GetActor(352));
    SetActorExtraDataBitFlag0x1F(GetActor(353));
    SetActorExtraDataBitFlag0x1F(GetActor(354));
    SetActorExtraDataBitFlag0x1F(GetActor(355));
    SetActorExtraDataBitFlag0x1F(GetActor(88));
    SetActorFlags(GetActor(65), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(66), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(67), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(68), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(69), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(70), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(71), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(72), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(73), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(74), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(206), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(207), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(208), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(209), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(210), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(211), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(204), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(205), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(203), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(248), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(249), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(96), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(97), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(349), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(350), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(351), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(352), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(353), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(354), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(355), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(88), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    sub_011D4(177);
    sub_011D4(178);
    sub_011D4(179);
    sub_011D4(180);
    sub_011D4(181);
    sub_011D4(182);
    sub_011D4(183);
    sub_011D4(184);
    sub_011D4(185);
    sub_011D4(186);
    sub_011D4(187);
    sub_011D4(188);
    sub_011D4(189);
    sub_011D4(190);
    sub_011D4(191);
    sub_011D4(192);
    sub_011D4(193);
    sub_011D4(194);
    sub_011D4(195);
    sub_011D4(232);
    sub_011D4(233);
    sub_011D4(234);
    sub_011D4(235);
    sub_011D4(236);
    sub_011D4(237);
    sub_011D4(356);
    sub_011D4(357);
    sub_011D4(358);
    InitFly(89, 0, 0);
    sub_011D4(453);
    sub_01261(100, 110);
    sub_013A5(100, 200);
    InitFrogLauncher(50, 51, 60.0f, 51.5f);
    InitFrogLauncher(52, 53, 12.0f, 9.5f);
    InitFrogLauncher(54, 55, 19.5f, 59.0f);
    InitFrogLauncher(56, 57, 11.5f, 64.5f);
    InitFrogLauncher(58, 59, 36.0f, 21.5f);
    InitFrogLauncher(250, 251, 65.75f, 50.0f);
    InitFrogLauncher(369, 370, 64.3f, 14.6f);
    InitFrogLauncher(371, 372, 25.3f, 62.9f);
    InitFrogLauncher(394, 395, 34.8f, 16.1f);
    ResetLinkedActorList(GetActor(138), GetActor(139), GetActor(120), GetActor(129));
    InitActorCode37Link(GetActor(92), GetActor(93));
    InitActorCode37Link(GetActor(94), GetActor(95));
    InitActorCode37Link(GetActor(120), GetActor(129));
    InitActorCode37Link(GetActor(121), GetActor(130));
    InitActorCode37Link(GetActor(123), GetActor(131));
    InitActorCode37Link(GetActor(122), GetActor(132));
    InitActorCode37Link(GetActor(124), GetActor(133));
    InitActorCode37Link(GetActor(125), GetActor(134));
    InitActorCode37Link(GetActor(126), GetActor(135));
    InitActorCode37Link(GetActor(127), GetActor(136));
    InitActorCode37Link(GetActor(128), GetActor(137));
    InitActorCode37Link(GetActor(140), GetActor(141));
    InitActorCode37Link(GetActor(142), GetActor(143));
    InitActorCode37Link(GetActor(144), GetActor(145));
    InitActorCode37Link(GetActor(146), GetActor(147));
    InitActorCode37Link(GetActor(212), GetActor(219));
    InitActorCode37Link(GetActor(213), GetActor(220));
    InitActorCode37Link(GetActor(214), GetActor(221));
    InitActorCode37Link(GetActor(215), GetActor(222));
    InitActorCode37Link(GetActor(216), GetActor(223));
    InitActorCode37Link(GetActor(217), GetActor(224));
    InitActorCode37Link(GetActor(218), GetActor(225));
    InitActorCode37Link(GetActor(244), GetActor(245));
    InitActorCode37Link(GetActor(246), GetActor(247));
    InitActorCode37Link(GetActor(290), GetActor(410));
    InitActorCode37Link(GetActor(291), GetActor(411));
    InitActorCode37Link(GetActor(292), GetActor(412));
    InitActorCode37Link(GetActor(293), GetActor(413));
    InitActorCode37Link(GetActor(294), GetActor(414));
    InitActorCode37Link(GetActor(295), GetActor(415));
    InitActorCode37Link(GetActor(296), GetActor(416));
    sub_030A3();
    SpawnGimmickModels();
    InitMysterySpace(112, 436, 2.0f);
    InitMysterySpace(113, 437, 2.0f);
    InitMysterySpace(114, 438, 2.0f);
    InitMysterySpace(115, 439, 2.0f);
    InitMysterySpace(256, 440, 2.0f);
    InitMysterySpace(257, 441, 1.0f);
    InitMysterySpace(258, 442, 2.0f);
    InitMysterySpace(392, 443, 2.0f);
    sub_0073E();
    InitTurningActor(GetActor(106));
    InitTurningActor(GetActor(107));
    InitTurningActor(GetActor(108));
    InitTurningActor(GetActor(109));
    InitTurningActor(GetActor(252));
    InitTurningActor(GetActor(253));
    InitTurningActor(GetActor(254));
    InitTurningActor(GetActor(419));
    SetActorFlags(GetActor(421), ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(423), ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(425), ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(427), ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(429), ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(431), ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(433), ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(435), ACTOR_FLAG_DISABLED);
    InitActorCode1F(GetActor(263), 100);
    InitActorCode1F(GetActor(264), 100);
    InitActorCode1F(GetActor(265), 100);
    SetActorFlags(GetActor(263), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(264), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(265), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    local_6 = AimZone();
    local_7 = StartZone();
    if (local_6 == 1 && local_7 == 2 || local_6 == 2 && local_7 == 1) {
        ClearActorFlags(GetActor(265), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    } else if (local_6 == 1 && local_7 == 3 || local_6 == 3 && local_7 == 1) {
        ClearActorFlags(GetActor(264), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    } else if (local_6 == 2 && local_7 == 3 || local_6 == 3 && local_7 == 2) {
        ClearActorFlags(GetActor(263), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    }
    end;
}

sub_08D0F() {
    var local_2, local_3, local_4;
    local_3 = GetActor(20);
    if (local_3) {
        local_4 = AllocRenderSlotEntry(0, 23, -1);
        if (local_4) {
            SetActorSubStateWord0x0(local_4, local_3);
            SetActorSubStateVec2AndClearFlags(local_4, 0, 1.0f);
        }
    }
    local_4 = AllocRenderSlotEntry(0, 24, -1);
    if (local_4) {
        SetActorExtraDataNegatedXYAndWord0x10(local_4, 0, 1.0f, 43);
        local_2 = 0;
        while (local_2 < 11) {
            ActorExtraDataPtrEvent(local_4, GetActor(local_2 + 32));
            local_2 += 1;
        }
    }
    return;
}

sub_08D96() {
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

sub_08DFC(arg0) {
    var local_2, local_3, local_4;
    if (arg0 >= 0) {
        SetCpuAimPoint(arg0);
        local_2 = ReadSearchTableWord(arg0, 0);
        local_3 = ReadSearchTableWord(arg0, 1);
        local_4 = ReadSearchTableWord(arg0, 2);
        AimAt(local_2, local_3, local_4);
        sub_09467();
    } else {
        AimAtAimTarget();
        SetCpuAimPoint(-1);
        sub_0999F();
    }
    EndCpuAim();
    return;
}

sub_08E67(arg0) {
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

sub_08EBA(arg0) {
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

sub_08F84(arg0) {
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

sub_08FCE(arg0) {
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
                if (!(!sub_08E67(local_7))) {
                    local_6 = AimDistanceXZ();
                    if (local_5 >= local_6 && sub_09397()) {
                        local_7 = sub_08F84(local_6) + sub_08EBA(local_7);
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

sub_090C6(arg0) {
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
                    if (sub_09397()) {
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

sub_09245(arg0) {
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

sub_09311() {
    var local_2, local_3, local_4;
    local_3 = ShotRange();
    local_4 = TargetDistanceXZ();
    if (local_3 > local_4) {
        if (local_4 * 0.5f > LandingDistanceXZ()) {
            sub_0999F();
            g_landingDistance = LandingDistanceXZ();
            if (local_4 * 0.5f < g_landingDistance) {
                if (sub_09467()) {
                    return 1;
                }
            }
        } else {
            local_2 = sub_09467();
        }
    } else {
        local_2 = 0;
    }
    return local_2;
}

sub_09397() {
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
        sub_097D8();
        local_3 = sub_09683();
    }
    SetShotAngle(local_5);
    SetShotSpeed(local_6);
    local_2 = local_3;
    return local_2;
}

sub_09467() {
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
        sub_097D8();
        sub_094FE();
        sub_09899();
        CloseEventMessageWidget();
    }
    CloseEventMessageWidget();
    return;
}

sub_094FE() {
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
        sub_097B0(g_landingDistance);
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
            sub_09929();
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

sub_097B0(arg0) {
    var local_2;
    local_2 = LandingToAimAngle();
    if (fabsf(local_2) >= 0.5f) {
        TurnAim(local_2);
    }
    return;
}

sub_097D8() {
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

sub_09899() {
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

sub_09929() {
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

sub_0999F() {
    var local_2, local_3, local_4, local_5;
    g_aimDistance = AimDistanceXZ();
    g_landingDistance = LandingDistanceXZ();
    local_2 = g_landingDistance;
    local_4 = ShotAngle();
    do {
        local_3 = local_2;
        local_5 = local_4;
        local_4 = AddShotAngle(-1.0f);
        sub_097B0(local_2);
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
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1011;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    case 1:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    case 2:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    case 3:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    case 4:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    case 5:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    case 6:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    case 7:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    }
    sub_08DFC(1 | HI);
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
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1011;
    g_preferredDistance = 18.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    case 1:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    case 2:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    case 3:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    case 4:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    case 5:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    case 6:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    case 7:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    }
    sub_08DFC(1 | HI);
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
    g_dislikedKind1 = 1028;
    g_dislikedKind2 = 1020;
    g_preferredDistance = 0;
    sub_08D96();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_08FCE(60.0f);
        break;
    case 1:
        g_preferredDistance = 14.0f;
        local_2 = sub_08FCE(45.0f);
        break;
    case 2:
        g_preferredDistance = 14.0f;
        local_2 = sub_08FCE(45.0f);
        break;
    case 3:
        g_preferredDistance = 14.0f;
        local_2 = sub_08FCE(30.0f);
        break;
    case 4:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    case 5:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    case 6:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    case 7:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_08DFC(local_2);
    end;
}

event_45(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.96f + RandomFloat() * 0.03f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1004;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1010;
    g_dislikedKind2 = 0;
    g_preferredDistance = 20.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 20.0f;
        SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
        local_2 = sub_08FCE(60.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_090C6(60.0f);
        break;
    case 2:
        g_preferredDistance = 20.0f;
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 3:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 4:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 5:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 6:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 7:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    }
    sub_08DFC(local_2);
    end;
}

event_46(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.96f + RandomFloat() * 0.03f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 1015;
    g_likedKind3 = 1030;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1010;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_08FCE(45.0f);
        break;
    case 1:
        local_2 = sub_08FCE(45.0f);
        break;
    case 2:
        local_2 = sub_08FCE(40.0f);
        break;
    case 3:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 4:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 5:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 6:
        if (!sub_09311()) {
            local_2 = sub_08FCE(20.0f);
        }
        break;
    case 7:
        if (!sub_09311()) {
            local_2 = sub_08FCE(20.0f);
        }
        break;
    }
    sub_08DFC(local_2);
    end;
}

event_47(arg0, arg1) {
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
        local_2 = sub_08FCE(180.0f);
        break;
    case 1:
        local_2 = sub_08FCE(80.0f);
        break;
    case 2:
        local_2 = sub_08FCE(60.0f);
        break;
    case 3:
        if (!sub_09311()) {
            local_2 = sub_09245(20.0f);
        }
        break;
    case 4:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    case 5:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    case 6:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    case 7:
        if (!sub_09311()) {
            local_2 = sub_09245(180.0f);
        }
        break;
    }
    sub_08DFC(local_2);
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
    g_dislikedKind1 = 1010;
    g_dislikedKind2 = 0;
    g_preferredDistance = 20.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 10 + 11);
        local_2 = sub_08FCE(40.0f);
        break;
    case 1:
        if (!sub_09311()) {
            local_2 = sub_090C6(30.0f);
        }
        break;
    case 2:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 3:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 4:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 5:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 6:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 7:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    }
    sub_08DFC(local_2);
    end;
}

event_49(arg0, arg1) {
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
    sub_08D96();
    local_3 = ActivePlayerField00();
    if (local_3 >= 2) {
        if (PlayerScore(arg0) + 700 < g_bestHumanScore) {
            SetPlayerField88(arg0, 39457);
            sub_09A21(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 10 + 4);
        local_2 = sub_08FCE(90.0f);
        break;
    case 1:
        local_2 = sub_08FCE(60.0f);
        break;
    case 2:
        local_2 = sub_08FCE(45.0f);
        break;
    case 3:
        local_2 = sub_08FCE(30.0f);
        break;
    case 4:
        if (!sub_09311()) {
            local_2 = sub_09245(20.0f);
        }
        break;
    case 5:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    case 6:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    case 7:
        if (!sub_09311()) {
            local_2 = sub_09245(180.0f);
        }
        break;
    }
    sub_08DFC(local_2);
    end;
}

event_50(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1010;
    g_likedKind2 = 1015;
    g_likedKind3 = 1029;
    g_likedKind4 = 1000;
    g_dislikedKind1 = 1028;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    sub_08D96();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_08FCE(180.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_08FCE(90.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_08FCE(90.0f);
        break;
    case 3:
        g_preferredDistance = 0;
        local_2 = sub_08FCE(45.0f);
        break;
    case 4:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 5:
        if (!sub_09311()) {
            local_2 = sub_08FCE(20.0f);
        }
        break;
    case 6:
        if (!sub_09311()) {
            local_2 = sub_08FCE(20.0f);
        }
        break;
    case 7:
        if (!sub_09311()) {
            local_2 = sub_08FCE(20.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_08DFC(local_2);
    end;
}

event_51(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.99f + RandomFloat() * 0);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1011;
    g_likedKind2 = 1004;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1013;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08FCE(60.0f);
        break;
    case 1:
        local_2 = sub_08FCE(60.0f);
        break;
    case 2:
        local_2 = sub_08FCE(10.0f);
        break;
    case 3:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 4:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 5:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 6:
        if (!sub_09311()) {
            local_2 = sub_08FCE(20.0f);
        }
        break;
    case 7:
        if (!sub_09311()) {
            local_2 = sub_08FCE(15.0f);
        }
        break;
    }
    if (g_targetKind == 1015) {
        SetCpuPowerTarget(0.9f);
    }
    sub_08DFC(local_2);
    end;
}

event_52(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.99f + RandomFloat() * 0);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1027;
    g_likedKind2 = 1029;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1013;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08FCE(60.0f);
        break;
    case 1:
        local_2 = sub_08FCE(60.0f);
        break;
    case 2:
        local_2 = sub_08FCE(30.0f);
        break;
    case 3:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 4:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 5:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 6:
        if (!sub_09311()) {
            local_2 = sub_08FCE(20.0f);
        }
        break;
    case 7:
        if (!sub_09311()) {
            local_2 = sub_08FCE(15.0f);
        }
        break;
    }
    if (g_targetKind == 1015) {
        SetCpuPowerTarget(0.9f);
    }
    sub_08DFC(local_2);
    end;
}

event_53(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.97f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 0;
    g_likedKind3 = 1029;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1015;
    g_dislikedKind2 = 1019;
    g_preferredDistance = 0;
    sub_08D96();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_08FCE(90.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_08FCE(45.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_08FCE(45.0f);
        break;
    case 3:
        if (!sub_09311()) {
            local_2 = sub_08FCE(45.0f);
        }
        break;
    case 4:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 5:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 6:
        if (!sub_09311()) {
            local_2 = sub_08FCE(15.0f);
        }
        break;
    case 7:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_08DFC(local_2);
    end;
}

event_54(arg0, arg1) {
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
        local_2 = sub_08FCE(80.0f);
        break;
    case 1:
        local_2 = sub_08FCE(180.0f);
        break;
    case 2:
        local_2 = sub_08FCE(180.0f);
        break;
    case 3:
        if (!sub_09311()) {
            local_2 = sub_09245(20.0f);
        }
        break;
    case 4:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    case 5:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    case 6:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    case 7:
        if (!sub_09311()) {
            local_2 = sub_09245(180.0f);
        }
        break;
    }
    sub_08DFC(local_2);
    end;
}

event_55(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.99f + RandomFloat() * 0);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1015;
    g_likedKind2 = 1029;
    g_likedKind3 = 1030;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1010;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    sub_08D96();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_08FCE(180.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_08FCE(45.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_08FCE(30.0f);
        break;
    case 3:
        if (!sub_09311()) {
            local_2 = sub_08FCE(5.0f);
        }
        break;
    case 4:
        if (!sub_09311()) {
            local_2 = sub_08FCE(20.0f);
        }
        break;
    case 5:
        if (!sub_09311()) {
            local_2 = sub_08FCE(15.0f);
        }
        break;
    case 6:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    case 7:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_08DFC(local_2);
    end;
}

event_56(arg0, arg1) {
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
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08FCE(180.0f);
        break;
    case 1:
        local_2 = sub_08FCE(180.0f);
        break;
    case 2:
        local_2 = sub_08FCE(180.0f);
        break;
    case 3:
        if (!sub_09311()) {
            local_2 = sub_09245(20.0f);
        }
        break;
    case 4:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    case 5:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    case 6:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    case 7:
        if (!sub_09311()) {
            local_2 = sub_09245(180.0f);
        }
        break;
    }
    sub_08DFC(local_2);
    end;
}

event_57(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.97f + RandomFloat() * 0.02f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 1030;
    g_likedKind3 = 1015;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1010;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    sub_08D96();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_08FCE(90.0f);
        break;
    case 1:
        g_preferredDistance = 14.0f;
        local_2 = sub_08FCE(45.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_08FCE(40.0f);
        break;
    case 3:
        g_preferredDistance = 0;
        local_2 = sub_08FCE(30.0f);
        break;
    case 4:
        if (!sub_09311()) {
            local_2 = sub_08FCE(45.0f);
        }
        break;
    case 5:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    case 6:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    case 7:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_08DFC(local_2);
    end;
}

event_58(arg0, arg1) {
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
        local_2 = sub_08FCE(180.0f);
        break;
    case 1:
        local_2 = sub_08FCE(180.0f);
        break;
    case 2:
        local_2 = sub_08FCE(180.0f);
        break;
    case 3:
        if (!sub_09311()) {
            local_2 = sub_09245(20.0f);
        }
        break;
    case 4:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    case 5:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    case 6:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    case 7:
        if (!sub_09311()) {
            local_2 = sub_09245(180.0f);
        }
        break;
    }
    sub_08DFC(local_2);
    end;
}

event_59(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.96f + RandomFloat() * 0.03f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 0;
    g_likedKind2 = 1004;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1010;
    g_dislikedKind2 = 0;
    g_preferredDistance = 20.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 5.0f;
        local_2 = sub_08FCE(40.0f);
        break;
    case 1:
        if (!sub_09311()) {
            local_2 = sub_090C6(30.0f);
        }
        break;
    case 2:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 3:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 4:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 5:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 6:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 7:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    }
    sub_08DFC(local_2);
    end;
}

event_60(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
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
    sub_08D96();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_08FCE(60.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_08FCE(45.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_08FCE(30.0f);
        break;
    case 3:
        g_preferredDistance = 0;
        local_2 = sub_08FCE(30.0f);
        break;
    case 4:
        local_2 = sub_08FCE(20.0f);
        break;
    case 5:
        local_2 = sub_08FCE(90.0f);
        break;
    case 6:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    case 7:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_08DFC(local_2);
    end;
}

event_61(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 0;
    g_likedKind2 = 1000;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1027;
    g_dislikedKind2 = 1029;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08FCE(180.0f);
        break;
    case 1:
        local_2 = sub_08FCE(60.0f);
        break;
    case 2:
        local_2 = sub_08FCE(60.0f);
        break;
    case 3:
        local_2 = sub_09245(60.0f);
        break;
    case 4:
        local_2 = sub_09245(40.0f);
        break;
    case 5:
        local_2 = sub_09245(30.0f);
        break;
    case 6:
        local_2 = sub_09245(30.0f);
        break;
    case 7:
        local_2 = sub_09245(180.0f);
        break;
    }
    sub_08DFC(local_2);
    end;
}

sub_0B5D1() {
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
                    local_5 = 40916;
                    break;
                case 1:
                    local_5 = 41268;
                    break;
                case 2:
                    local_5 = 40520;
                    break;
                case 3:
                    local_5 = 40520;
                    break;
                case 4:
                    local_5 = 40916;
                    break;
                case 5:
                    local_5 = 40916;
                    break;
                case 6:
                    local_5 = 40520;
                    break;
                case 7:
                    local_5 = 40520;
                    break;
                case 8:
                    local_5 = 40916;
                    break;
                case 9:
                    local_5 = 40916;
                    break;
                case 10:
                    local_5 = 40520;
                    break;
                case 11:
                    local_5 = 40520;
                    break;
                case 12:
                    local_5 = 40916;
                    break;
                case 13:
                    local_5 = 40916;
                    break;
                case 14:
                    local_5 = 41268;
                    break;
                case 15:
                    local_5 = 40520;
                    break;
                case 16:
                    local_5 = 40916;
                    break;
                case 17:
                    local_5 = 41268;
                    break;
                case 18:
                    local_5 = 40916;
                    break;
                case 19:
                    local_5 = 41268;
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
                    local_5 = 40916;
                    break;
                case 1:
                    local_5 = 40916;
                    break;
                case 2:
                    local_5 = 41601;
                    break;
                case 3:
                    local_5 = 42354;
                    break;
                case 4:
                    local_5 = 40916;
                    break;
                case 5:
                    local_5 = 41601;
                    break;
                case 6:
                    local_5 = 42354;
                    break;
                case 7:
                    local_5 = 42725;
                    break;
                case 8:
                    local_5 = 41601;
                    break;
                case 9:
                    local_5 = 40916;
                    break;
                case 10:
                    local_5 = 42354;
                    break;
                case 11:
                    local_5 = 40916;
                    break;
                case 12:
                    local_5 = 41601;
                    break;
                case 13:
                    local_5 = 42725;
                    break;
                case 14:
                    local_5 = 41601;
                    break;
                case 15:
                    local_5 = 40916;
                    break;
                case 16:
                    local_5 = 42354;
                    break;
                case 17:
                    local_5 = 42725;
                    break;
                case 18:
                    local_5 = 40916;
                    break;
                case 19:
                    local_5 = 42725;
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
                    local_5 = 40916;
                    break;
                case 1:
                    local_5 = 40916;
                    break;
                case 2:
                    local_5 = 41601;
                    break;
                case 3:
                    local_5 = 43423;
                    break;
                case 4:
                    local_5 = 41601;
                    break;
                case 5:
                    local_5 = 40916;
                    break;
                case 6:
                    local_5 = 43423;
                    break;
                case 7:
                    local_5 = 41601;
                    break;
                case 8:
                    local_5 = 40916;
                    break;
                case 9:
                    local_5 = 40916;
                    break;
                case 10:
                    local_5 = 41601;
                    break;
                case 11:
                    local_5 = 43423;
                    break;
                case 12:
                    local_5 = 43423;
                    break;
                case 13:
                    local_5 = 41601;
                    break;
                case 14:
                    local_5 = 40916;
                    break;
                case 15:
                    local_5 = 43423;
                    break;
                case 16:
                    local_5 = 40916;
                    break;
                case 17:
                    local_5 = 41601;
                    break;
                case 18:
                    local_5 = 40916;
                    break;
                case 19:
                    local_5 = 41601;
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
                    local_5 = 40916;
                    break;
                case 1:
                    local_5 = 40916;
                    break;
                case 2:
                    local_5 = 41601;
                    break;
                case 3:
                    local_5 = 41601;
                    break;
                case 4:
                    local_5 = 44129;
                    break;
                case 5:
                    local_5 = 40916;
                    break;
                case 6:
                    local_5 = 41601;
                    break;
                case 7:
                    local_5 = 41601;
                    break;
                case 8:
                    local_5 = 44129;
                    break;
                case 9:
                    local_5 = 40916;
                    break;
                case 10:
                    local_5 = 44129;
                    break;
                case 11:
                    local_5 = 41601;
                    break;
                case 12:
                    local_5 = 40916;
                    break;
                case 13:
                    local_5 = 41601;
                    break;
                case 14:
                    local_5 = 40916;
                    break;
                case 15:
                    local_5 = 44129;
                    break;
                case 16:
                    local_5 = 44129;
                    break;
                case 17:
                    local_5 = 41601;
                    break;
                case 18:
                    local_5 = 40916;
                    break;
                case 19:
                    local_5 = 41601;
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
                    local_5 = 40916;
                    break;
                case 1:
                    local_5 = 40916;
                    break;
                case 2:
                    local_5 = 41601;
                    break;
                case 3:
                    local_5 = 44834;
                    break;
                case 4:
                    local_5 = 41601;
                    break;
                case 5:
                    local_5 = 44834;
                    break;
                case 6:
                    local_5 = 44834;
                    break;
                case 7:
                    local_5 = 40916;
                    break;
                case 8:
                    local_5 = 41601;
                    break;
                case 9:
                    local_5 = 44834;
                    break;
                case 10:
                    local_5 = 40916;
                    break;
                case 11:
                    local_5 = 41601;
                    break;
                case 12:
                    local_5 = 40916;
                    break;
                case 13:
                    local_5 = 41601;
                    break;
                case 14:
                    local_5 = 40916;
                    break;
                case 15:
                    local_5 = 44834;
                    break;
                case 16:
                    local_5 = 40916;
                    break;
                case 17:
                    local_5 = 41601;
                    break;
                case 18:
                    local_5 = 40916;
                    break;
                case 19:
                    local_5 = 41601;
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
                    local_5 = 40916;
                    break;
                case 1:
                    local_5 = 46248;
                    break;
                case 2:
                    local_5 = 45538;
                    break;
                case 3:
                    local_5 = 45538;
                    break;
                case 4:
                    local_5 = 40916;
                    break;
                case 5:
                    local_5 = 40916;
                    break;
                case 6:
                    local_5 = 45538;
                    break;
                case 7:
                    local_5 = 45538;
                    break;
                case 8:
                    local_5 = 40916;
                    break;
                case 9:
                    local_5 = 40916;
                    break;
                case 10:
                    local_5 = 45538;
                    break;
                case 11:
                    local_5 = 45538;
                    break;
                case 12:
                    local_5 = 46248;
                    break;
                case 13:
                    local_5 = 40916;
                    break;
                case 14:
                    local_5 = 45538;
                    break;
                case 15:
                    local_5 = 45538;
                    break;
                case 16:
                    local_5 = 46248;
                    break;
                case 17:
                    local_5 = 45538;
                    break;
                case 18:
                    local_5 = 40916;
                    break;
                case 19:
                    local_5 = 46248;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    }
    return;
}
