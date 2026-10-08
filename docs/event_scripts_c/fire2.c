// fire2.db: 32 events, 35 subroutines (tools/kerovm_decompile.py)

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
        SetActorPos(local_3, 22.91f, 0.5f, 14.6f);
        if (local_4) {
            SetActorPos(local_4, 22.91f, 0.5f, 14.6f);
        }
        if (local_5) {
            SetActorPos(local_5, 22.91f, 0.5f, 14.6f);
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
        SetActorPos(local_3, 78.78f, 1.1f, 45.23f);
        if (local_4) {
            SetActorPos(local_4, 78.78f, 1.1f, 45.23f);
        }
        if (local_5) {
            SetActorPos(local_5, 78.78f, 1.1f, 45.23f);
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
        SetActorPos(local_3, 21.15f, 1.5f, 80.59f);
        if (local_4) {
            SetActorPos(local_4, 21.15f, 1.5f, 80.59f);
        }
        if (local_5) {
            SetActorPos(local_5, 21.15f, 1.5f, 80.59f);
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
        AxisAngleToSceneRotation(-0.983f, -0.136f, -0.114f, 0.259f);
        SetVecXYZ(22.73f, 1.94f, 11.5f);
        FaceToward(local_7, 22.73f, 1.94f, 11.5f);
        if (local_11) {
            FaceToward(local_11, 22.73f, 1.94f, 11.5f);
        }
        if (local_12) {
            FaceToward(local_12, 22.73f, 1.94f, 11.5f);
        }
        break;
    case 2:
        AxisAngleToSceneRotation(-0.334f, 0.925f, -0.176f, 0.862f);
        SetVecXYZ(81.09f, 2.46f, 43.02f);
        FaceToward(local_7, 81.09f, 2.46f, 43.02f);
        if (local_11) {
            FaceToward(local_11, 81.09f, 2.46f, 43.02f);
        }
        if (local_12) {
            FaceToward(local_12, 81.09f, 2.46f, 43.02f);
        }
        break;
    case 3:
        AxisAngleToSceneRotation(0.086f, 0.989f, -0.118f, 4.088f);
        SetVecXYZ(18.57f, 2.43f, 82.16f);
        FaceToward(local_7, 18.57f, 2.43f, 82.16f);
        if (local_11) {
            FaceToward(local_11, 18.57f, 2.43f, 82.16f);
        }
        if (local_12) {
            FaceToward(local_12, 18.57f, 2.43f, 82.16f);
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

event_3(arg0, arg1) {
    AddToLevelTally(arg1);
    end;
}

event_4(arg0, arg1) {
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

event_5(arg0, arg1) {
    HitLilyPad(GetActor(126));
    end;
}

event_6(arg0, arg1) {
    HitLilyPad(GetActor(128));
    end;
}

event_7(arg0, arg1) {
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

event_8(arg0, arg1) {
    HitSnake(GetActor(141));
    end;
}

event_9(arg0, arg1) {
    HitSnake(GetActor(142));
    end;
}

event_10(arg0, arg1) {
    HitSnake(GetActor(144));
    end;
}

event_11(arg0, arg1) {
    var local_4, local_5, local_6;
    if (CheckMusicEnabled()) {
        DispatchOneArgByFlag1(6, 1);
    }
    SetLevelDataField0x85F8(68);
    sub_02185();
    SetSkyDomePosition(44.0f, 0, 44.0f);
    sub_0A507();
    QueueActorSpawnB(GetActor(10), 69);
    FlagsToChain(GetActor(600), GetActor(601));
    InitActorCollisionShapeAndLevelExitCallback(50, 2.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(51, 2.0f + 0.05f, 6.8f);
    InitActorCollisionShapeAndLevelExitCallback(52, 2.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(53, 2.0f + 0.05f, 5.5f);
    InitActorCollisionShapeAndLevelExitCallback(54, 2.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(89, 2.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(90, 2.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(118, 2.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(119, 2.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(120, 2.0f + 0.05f, 5.0f);
    local_4 = Random() % 2 + 1;
    LoadPickedActors(116, local_4);
    if (local_4 == 1) {
        SetActorFlags(GetActor(117), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    }
    PushCandidateActor(GetActor(50));
    PushCandidateActor(GetActor(51));
    PushCandidateActor(GetActor(52));
    PushCandidateActor(GetActor(53));
    PushCandidateActor(GetActor(54));
    PushCandidateActor(GetActor(89));
    PushCandidateActor(GetActor(90));
    PushCandidateActor(GetActor(118));
    PushCandidateActor(GetActor(119));
    PushCandidateActor(GetActor(120));
    PlaceActorsAtRandomCandidates(local_4);
    InitActorCode1F(GetActor(152), 10);
    InitActorCode1F(GetActor(153), 10);
    InitActorCode1F(GetActor(154), 10);
    InitActorCode1F(GetActor(155), 10);
    InitActorCode1F(GetActor(156), 10);
    InitActorCode1F(GetActor(157), 10);
    InitActorCode1F(GetActor(158), 10);
    InitActorCode1F(GetActor(159), 10);
    InitActorCode1F(GetActor(160), 10);
    InitActorCode1F(GetActor(161), 10);
    InitActorCode1F(GetActor(162), 10);
    InitActorCode1F(GetActor(163), 10);
    InitActorCode1F(GetActor(164), 10);
    InitActorCode1F(GetActor(165), 10);
    InitActorCode1F(GetActor(166), 10);
    InitActorCode1F(GetActor(167), 10);
    InitActorCode1F(GetActor(168), 10);
    InitActorCode1F(GetActor(169), 10);
    InitActorCode1F(GetActor(170), 10);
    InitActorCode1F(GetActor(171), 10);
    InitActorCode1F(GetActor(172), 10);
    InitActorCode1F(GetActor(173), 10);
    InitActorCode1F(GetActor(174), 10);
    InitActorCode1F(GetActor(175), 10);
    InitActorCode1F(GetActor(176), 10);
    InitActorCode1F(GetActor(177), 10);
    InitActorCode1F(GetActor(178), 10);
    InitActorCode1F(GetActor(179), 10);
    InitActorCode1F(GetActor(180), 10);
    InitActorCode1F(GetActor(181), 10);
    InitActorCode1F(GetActor(182), 10);
    InitActorCode1F(GetActor(183), 10);
    InitActorCode1F(GetActor(184), 10);
    InitActorCode1F(GetActor(185), 10);
    InitActorCode1F(GetActor(186), 10);
    InitActorCode1F(GetActor(187), 10);
    InitActorCode1F(GetActor(188), 10);
    InitActorCode1F(GetActor(189), 10);
    InitActorCode1F(GetActor(190), 10);
    InitActorCode1F(GetActor(191), 10);
    InitActorCode1F(GetActor(192), 10);
    InitActorCode1F(GetActor(193), 10);
    InitActorCode1F(GetActor(194), 10);
    InitActorCode1F(GetActor(195), 10);
    InitActorCode1F(GetActor(196), 10);
    InitActorCode1F(GetActor(197), 10);
    InitActorCode1F(GetActor(198), 10);
    InitActorCode1F(GetActor(199), 10);
    InitActorCode1F(GetActor(200), 10);
    InitActorCode1F(GetActor(201), 10);
    InitActorCode1F(GetActor(202), 10);
    InitActorCode1F(GetActor(203), 10);
    InitActorCode1F(GetActor(204), 10);
    InitActorCode1F(GetActor(205), 10);
    InitActorCode1F(GetActor(206), 10);
    InitActorCode1F(GetActor(207), 10);
    InitActorCode1F(GetActor(208), 10);
    InitActorCode1F(GetActor(209), 10);
    InitActorCode1F(GetActor(210), 10);
    InitActorCode1F(GetActor(211), 10);
    InitActorCode1F(GetActor(56), 10);
    InitActorCode1F(GetActor(57), 10);
    InitActorCode1F(GetActor(61), 10);
    InitActorCode1F(GetActor(82), 10);
    InitActorCode1F(GetActor(79), 10);
    InitActorCode1F(GetActor(70), 10);
    InitActorCode1F(GetActor(228), 10);
    InitActorCode1F(GetActor(229), 10);
    InitActorCode1F(GetActor(230), 10);
    InitActorCode1F(GetActor(231), 10);
    InitActorCode1F(GetActor(232), 10);
    InitActorCode1F(GetActor(295), 10);
    InitActorCode1F(GetActor(296), 10);
    InitActorCode1F(GetActor(318), 10);
    InitActorCode1F(GetActor(319), 10);
    InitActorCode1F(GetActor(320), 10);
    InitActorCode1F(GetActor(321), 10);
    InitActorCode1F(GetActor(322), 10);
    InitActorCode1F(GetActor(323), 10);
    InitActorCode1F(GetActor(324), 10);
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
    InitActorCode1F(GetActor(55), 50);
    InitActorCode1F(GetActor(58), 50);
    InitActorCode1F(GetActor(59), 50);
    InitActorCode1F(GetActor(60), 50);
    InitActorCode1F(GetActor(62), 50);
    InitActorCode1F(GetActor(63), 50);
    InitActorCode1F(GetActor(64), 50);
    InitActorCode1F(GetActor(65), 50);
    InitActorCode1F(GetActor(66), 50);
    InitActorCode1F(GetActor(67), 50);
    InitActorCode1F(GetActor(68), 50);
    InitActorCode1F(GetActor(69), 50);
    InitActorCode1F(GetActor(80), 50);
    InitActorCode1F(GetActor(81), 50);
    InitActorCode1F(GetActor(83), 50);
    InitActorCode1F(GetActor(84), 50);
    InitActorCode1F(GetActor(85), 50);
    InitActorCode1F(GetActor(86), 50);
    InitActorCode1F(GetActor(87), 50);
    InitActorCode1F(GetActor(88), 50);
    InitActorCode1F(GetActor(91), 50);
    InitActorCode1F(GetActor(92), 50);
    InitActorCode1F(GetActor(93), 50);
    InitActorCode1F(GetActor(94), 50);
    InitActorCode1F(GetActor(95), 50);
    InitActorCode1F(GetActor(96), 50);
    InitActorCode1F(GetActor(97), 50);
    InitActorCode1F(GetActor(98), 50);
    InitActorCode1F(GetActor(99), 50);
    InitActorCode1F(GetActor(100), 50);
    InitActorCode1F(GetActor(101), 50);
    InitActorCode1F(GetActor(102), 50);
    InitActorCode1F(GetActor(103), 50);
    InitActorCode1F(GetActor(104), 50);
    InitActorCode1F(GetActor(105), 50);
    InitActorCode1F(GetActor(106), 50);
    InitActorCode1F(GetActor(107), 50);
    InitActorCode1F(GetActor(108), 50);
    InitActorCode1F(GetActor(109), 50);
    InitActorCode1F(GetActor(110), 50);
    InitActorCode1F(GetActor(101), 50);
    InitActorCode1F(GetActor(102), 50);
    InitActorCode1F(GetActor(103), 50);
    InitActorCode1F(GetActor(104), 50);
    InitActorCode1F(GetActor(105), 50);
    InitActorCode1F(GetActor(106), 50);
    InitActorCode1F(GetActor(107), 50);
    InitActorCode1F(GetActor(108), 50);
    InitActorCode1F(GetActor(109), 50);
    InitActorCode1F(GetActor(110), 50);
    InitActorCode1F(GetActor(111), 50);
    InitActorCode1F(GetActor(129), 50);
    InitActorCode1F(GetActor(130), 50);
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
    InitActorCode1F(GetActor(224), 50);
    InitActorCode1F(GetActor(225), 50);
    InitActorCode1F(GetActor(226), 50);
    InitActorCode1F(GetActor(227), 50);
    InitActorCode1F(GetActor(233), 50);
    InitActorCode1F(GetActor(234), 50);
    InitActorCode1F(GetActor(235), 50);
    InitActorCode1F(GetActor(236), 50);
    InitActorCode1F(GetActor(237), 50);
    InitActorCode1F(GetActor(238), 50);
    InitActorCode1F(GetActor(239), 50);
    InitActorCode1F(GetActor(240), 50);
    InitActorCode1F(GetActor(241), 50);
    InitActorCode1F(GetActor(242), 50);
    InitActorCode1F(GetActor(243), 50);
    InitActorCode1F(GetActor(244), 50);
    InitActorCode1F(GetActor(245), 50);
    InitActorCode1F(GetActor(246), 50);
    InitActorCode1F(GetActor(247), 50);
    InitActorCode1F(GetActor(248), 50);
    InitActorCode1F(GetActor(249), 50);
    InitActorCode1F(GetActor(250), 50);
    InitActorCode1F(GetActor(251), 50);
    InitActorCode1F(GetActor(252), 50);
    InitActorCode1F(GetActor(253), 50);
    InitActorCode1F(GetActor(254), 50);
    InitActorCode1F(GetActor(255), 50);
    InitActorCode1F(GetActor(256), 50);
    InitActorCode1F(GetActor(257), 50);
    InitActorCode1F(GetActor(258), 50);
    InitActorCode1F(GetActor(259), 50);
    InitActorCode1F(GetActor(263), 50);
    InitActorCode1F(GetActor(264), 50);
    InitActorCode1F(GetActor(265), 50);
    InitActorCode1F(GetActor(266), 50);
    InitActorCode1F(GetActor(267), 50);
    InitActorCode1F(GetActor(268), 50);
    InitActorCode1F(GetActor(269), 50);
    InitActorCode1F(GetActor(270), 50);
    InitActorCode1F(GetActor(271), 50);
    InitActorCode1F(GetActor(272), 50);
    InitActorCode1F(GetActor(273), 50);
    InitActorCode1F(GetActor(274), 50);
    InitActorCode1F(GetActor(275), 50);
    InitActorCode1F(GetActor(276), 50);
    InitActorCode1F(GetActor(277), 50);
    InitActorCode1F(GetActor(278), 50);
    InitActorCode1F(GetActor(279), 50);
    InitActorCode1F(GetActor(280), 50);
    InitActorCode1F(GetActor(281), 50);
    InitActorCode1F(GetActor(282), 50);
    InitActorCode1F(GetActor(283), 50);
    InitActorCode1F(GetActor(284), 50);
    InitActorCode1F(GetActor(285), 50);
    InitActorCode1F(GetActor(286), 50);
    InitActorCode1F(GetActor(287), 50);
    InitActorCode1F(GetActor(288), 50);
    InitActorCode1F(GetActor(289), 50);
    InitActorCode1F(GetActor(290), 50);
    InitActorCode1F(GetActor(291), 50);
    InitActorCode1F(GetActor(292), 50);
    InitActorCode1F(GetActor(293), 50);
    InitActorCode1F(GetActor(294), 50);
    InitActorCode1F(GetActor(112), 100);
    InitActorCode1F(GetActor(260), 100);
    InitActorCode1F(GetActor(261), 100);
    InitActorCode1F(GetActor(262), 100);
    InitActorCode1F(GetActor(149), 100);
    InitActorCode1F(GetActor(150), 100);
    InitActorCode1F(GetActor(151), 100);
    SetActorFlags(GetActor(149), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(150), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(151), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    local_5 = AimZone();
    local_6 = StartZone();
    if (local_5 == 1 && local_6 == 2 || local_5 == 2 && local_6 == 1) {
        ClearActorFlags(GetActor(151), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    } else if (local_5 == 1 && local_6 == 3 || local_5 == 3 && local_6 == 1) {
        ClearActorFlags(GetActor(150), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    } else if (local_5 == 2 && local_6 == 3 || local_5 == 3 && local_6 == 2) {
        ClearActorFlags(GetActor(149), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    }
    InitCloud(GetActor(71), 24846, 0, GetActor(71), GetActor(72), GetActor(73));
    sub_011D4(74);
    sub_011D4(75);
    sub_011D4(76);
    sub_011D4(77);
    sub_011D4(78);
    sub_011D4(113);
    sub_011D4(114);
    sub_011D4(115);
    sub_011D4(340);
    sub_011D4(341);
    InitLilyPad(GetActor(126), GetActor(128), 25245, 41.5f, 29.0f);
    InitLilyPad(GetActor(128), GetActor(126), 25566, 52.0f, 66.0f);
    AttachType8ControllerActor(GetActor(125), 1);
    AttachType8ControllerActor(GetActor(127), 1);
    SetLilyPadLaunch(GetActor(126), 2.0f, 45.0f);
    SetLilyPadLaunch(GetActor(128), 2.0f, 45.0f);
    SetLilyPadTextures(GetActor(126), GetActor(125), 121, 122, 123, 124);
    SetLilyPadTextures(GetActor(128), GetActor(127), 121, 122, 123, 124);
    sub_030A3();
    SpawnGimmickModels();
    InitMysterySpace(131, 342, 2.0f);
    InitMysterySpace(132, 343, 2.0f);
    InitMysterySpace(133, 344, 2.0f);
    InitMysterySpace(134, 345, 2.0f);
    InitMysterySpace(135, 346, 2.0f);
    InitMysterySpace(136, 347, 2.0f);
    sub_0073E();
    SetActorFlags(GetActor(145), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(146), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(148), ACTOR_FLAG_TRIGGER_STANDING);
    InitSnake(GetActor(137), GetActor(141), 26506, 23.0f, 79.0f);
    InitSnake(GetActor(138), GetActor(142), 26506, 43.5f, 65.5f);
    InitSnake(GetActor(140), GetActor(144), 26506, 76.5f, 54.5f);
    end;
}

sub_07C75() {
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

sub_07CDB(arg0) {
    var local_2, local_3, local_4;
    if (arg0 >= 0) {
        SetCpuAimPoint(arg0);
        local_2 = ReadSearchTableWord(arg0, 0);
        local_3 = ReadSearchTableWord(arg0, 1);
        local_4 = ReadSearchTableWord(arg0, 2);
        AimAt(local_2, local_3, local_4);
        sub_08346();
    } else {
        AimAtAimTarget();
        SetCpuAimPoint(-1);
        sub_0887E();
    }
    EndCpuAim();
    return;
}

sub_07D46(arg0) {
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

sub_07D99(arg0) {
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

sub_07E63(arg0) {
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

sub_07EAD(arg0) {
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
                if (!(!sub_07D46(local_7))) {
                    local_6 = AimDistanceXZ();
                    if (local_5 >= local_6 && sub_08276()) {
                        local_7 = sub_07E63(local_6) + sub_07D99(local_7);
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

sub_07FA5(arg0) {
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
                    if (sub_08276()) {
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

sub_081F0() {
    var local_2, local_3, local_4;
    local_3 = ShotRange();
    local_4 = TargetDistanceXZ();
    if (local_3 > local_4) {
        if (local_4 * 0.5f > LandingDistanceXZ()) {
            sub_0887E();
            g_landingDistance = LandingDistanceXZ();
            if (local_4 * 0.5f < g_landingDistance) {
                if (sub_08346()) {
                    return 1;
                }
            }
        } else {
            local_2 = sub_08346();
        }
    } else {
        local_2 = 0;
    }
    return local_2;
}

sub_08276() {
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
        sub_086B7();
        local_3 = sub_08562();
    }
    SetShotAngle(local_5);
    SetShotSpeed(local_6);
    local_2 = local_3;
    return local_2;
}

sub_08346() {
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
        sub_086B7();
        sub_083DD();
        sub_08778();
        CloseEventMessageWidget();
    }
    CloseEventMessageWidget();
    return;
}

sub_083DD() {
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
        sub_0868F(g_landingDistance);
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
            sub_08808();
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

sub_0868F(arg0) {
    var local_2;
    local_2 = LandingToAimAngle();
    if (fabsf(local_2) >= 0.5f) {
        TurnAim(local_2);
    }
    return;
}

sub_086B7() {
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

sub_08778() {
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

sub_08808() {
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

sub_0887E() {
    var local_2, local_3, local_4, local_5;
    g_aimDistance = AimDistanceXZ();
    g_landingDistance = LandingDistanceXZ();
    local_2 = g_landingDistance;
    local_4 = ShotAngle();
    do {
        local_3 = local_2;
        local_5 = local_4;
        local_4 = AddShotAngle(-1.0f);
        sub_0868F(local_2);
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
    g_dislikedKind1 = 1027;
    g_dislikedKind2 = 1028;
    g_preferredDistance = 18.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 1:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 2:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 3:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 4:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 5:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 6:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 7:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    }
    sub_07CDB(1 | HI);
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
    g_dislikedKind1 = 1027;
    g_dislikedKind2 = 1028;
    g_preferredDistance = 18.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 1:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 2:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 3:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 4:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 5:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 6:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 7:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    }
    sub_07CDB(1 | HI);
    end;
}

event_14(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1000;
    g_likedKind2 = 1029;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1027;
    g_dislikedKind2 = 0;
    g_preferredDistance = 14.0f;
    sub_07C75();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_07EAD(40.0f);
        break;
    case 1:
        g_preferredDistance = 14.0f;
        local_2 = sub_07EAD(30.0f);
        break;
    case 2:
        g_preferredDistance = 14.0f;
        local_2 = sub_07EAD(30.0f);
        break;
    case 3:
        g_preferredDistance = 14.0f;
        local_2 = sub_07EAD(30.0f);
        break;
    case 4:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(15.0f);
        }
        break;
    case 5:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(15.0f);
        }
        break;
    case 6:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(15.0f);
        }
        break;
    case 7:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(15.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_07CDB(local_2);
    end;
}

event_15(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.96f + RandomFloat() * 0.03f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 1028;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1027;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_07EAD(60.0f);
        break;
    case 1:
        local_2 = sub_07EAD(45.0f);
        break;
    case 2:
        local_2 = sub_07EAD(45.0f);
        break;
    case 3:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(45.0f);
        }
        break;
    case 4:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(30.0f);
        }
        break;
    case 5:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(30.0f);
        }
        break;
    case 6:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(30.0f);
        }
        break;
    case 7:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(20.0f);
        }
        break;
    }
    sub_07CDB(local_2);
    end;
}

event_16(arg0, arg1) {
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
    g_dislikedKind2 = 31;
    g_preferredDistance = 20.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_07EAD(180.0f);
        break;
    case 1:
        local_2 = sub_07EAD(180.0f);
        break;
    case 2:
        local_2 = sub_07EAD(180.0f);
        break;
    case 3:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(20.0f);
        }
        break;
    case 4:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 5:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 6:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 7:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(180.0f);
        }
        break;
    }
    sub_07CDB(local_2);
    end;
}

event_17(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.96f + RandomFloat() * 0.03f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 0;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 0;
    g_dislikedKind2 = 0;
    g_preferredDistance = 20.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 10 + 11);
        local_2 = sub_07EAD(50.0f);
        break;
    case 1:
        if (!sub_081F0()) {
            local_2 = sub_07FA5(30.0f);
        }
        break;
    case 2:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(30.0f);
        }
        break;
    case 3:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(30.0f);
        }
        break;
    case 4:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(30.0f);
        }
        break;
    case 5:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(30.0f);
        }
        break;
    case 6:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(30.0f);
        }
        break;
    case 7:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(30.0f);
        }
        break;
    }
    sub_07CDB(local_2);
    end;
}

event_18(arg0, arg1) {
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
    sub_07C75();
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 10 + 4);
        local_2 = sub_07EAD(90.0f);
        break;
    case 1:
        local_2 = sub_07EAD(60.0f);
        break;
    case 2:
        local_2 = sub_07EAD(45.0f);
        break;
    case 3:
        local_2 = sub_07EAD(30.0f);
        break;
    case 4:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(20.0f);
        }
        break;
    case 5:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 6:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 7:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(15.0f);
        }
        break;
    }
    sub_07CDB(local_2);
    end;
}

event_19(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.95f + RandomFloat() * 0.04f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1011;
    g_likedKind2 = 1000;
    g_likedKind3 = 1029;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1027;
    g_dislikedKind2 = 0;
    g_preferredDistance = 14.0f;
    sub_07C75();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_07EAD(45.0f);
        break;
    case 1:
        g_preferredDistance = 14.0f;
        local_2 = sub_07EAD(30.0f);
        break;
    case 2:
        g_preferredDistance = 14.0f;
        local_2 = sub_07EAD(30.0f);
        break;
    case 3:
        g_preferredDistance = 14.0f;
        local_2 = sub_07EAD(30.0f);
        break;
    case 4:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(15.0f);
        }
        break;
    case 5:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(15.0f);
        }
        break;
    case 6:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(15.0f);
        }
        break;
    case 7:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(15.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_07CDB(local_2);
    end;
}

event_20(arg0, arg1) {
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
    g_dislikedKind2 = 31;
    g_preferredDistance = 20.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_07EAD(180.0f);
        break;
    case 1:
        local_2 = sub_07EAD(180.0f);
        break;
    case 2:
        local_2 = sub_07EAD(180.0f);
        break;
    case 3:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(20.0f);
        }
        break;
    case 4:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 5:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 6:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 7:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(180.0f);
        }
        break;
    }
    sub_07CDB(local_2);
    end;
}

event_21(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.96f + RandomFloat() * 0.03f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 1028;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1027;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_07EAD(60.0f);
        break;
    case 1:
        local_2 = sub_07EAD(120.0f);
        break;
    case 2:
        local_2 = sub_07EAD(45.0f);
        break;
    case 3:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(45.0f);
        }
        break;
    case 4:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(30.0f);
        }
        break;
    case 5:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(30.0f);
        }
        break;
    case 6:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(30.0f);
        }
        break;
    case 7:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(20.0f);
        }
        break;
    }
    sub_07CDB(local_2);
    end;
}

event_22(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1027;
    g_likedKind2 = 1000;
    g_likedKind3 = 1029;
    g_likedKind4 = 1028;
    g_dislikedKind1 = 1030;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    sub_07C75();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_07EAD(90.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_07EAD(180.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_07EAD(50.0f);
        break;
    case 3:
        g_preferredDistance = 0;
        local_2 = sub_07EAD(45.0f);
        break;
    case 4:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(20.0f);
        }
        break;
    case 5:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(20.0f);
        }
        break;
    case 6:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(15.0f);
        }
        break;
    case 7:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(15.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_07CDB(local_2);
    end;
}

event_23(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 31;
    g_preferredDistance = 20.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_07EAD(180.0f);
        break;
    case 1:
        local_2 = sub_07EAD(180.0f);
        break;
    case 2:
        local_2 = sub_07EAD(180.0f);
        break;
    case 3:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(20.0f);
        }
        break;
    case 4:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 5:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 6:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 7:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(180.0f);
        }
        break;
    }
    sub_07CDB(local_2);
    end;
}

event_24(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.93f + RandomFloat() * 0.06f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 1028;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1027;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        SetCpuPowerTarget(0.9f + RandomFloat() * 0.09f);
        local_2 = sub_07EAD(60.0f);
        break;
    case 1:
        local_2 = sub_07EAD(45.0f);
        break;
    case 2:
        local_2 = sub_07EAD(45.0f);
        break;
    case 3:
        g_preferredDistance = 10.0f;
        local_2 = sub_07EAD(1.0f);
        break;
    case 4:
        local_2 = sub_07EAD(30.0f);
        break;
    case 5:
        local_2 = sub_07EAD(30.0f);
        break;
    case 6:
        local_2 = sub_07EAD(30.0f);
        break;
    case 7:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(20.0f);
        }
        break;
    }
    sub_07CDB(local_2);
    end;
}

event_25(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.96f + RandomFloat() * 0.03f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 0;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 0;
    g_dislikedKind2 = 0;
    g_preferredDistance = 20.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 10 + 11);
        local_2 = sub_07EAD(50.0f);
        break;
    case 1:
        local_2 = sub_07FA5(30.0f);
        break;
    case 2:
        local_2 = sub_07EAD(30.0f);
        break;
    case 3:
        local_2 = sub_07EAD(5.0f);
        break;
    case 4:
        local_2 = sub_07EAD(30.0f);
        break;
    case 5:
        local_2 = sub_07EAD(30.0f);
        break;
    case 6:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(30.0f);
        }
        break;
    case 7:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(30.0f);
        }
        break;
    }
    sub_07CDB(local_2);
    end;
}

event_26(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.95f + RandomFloat() * 0.04f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1000;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1027;
    g_dislikedKind2 = 1028;
    g_preferredDistance = 20.0f;
    sub_07C75();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    if (local_3 >= 2) {
        if (PlayerScore(arg0) + 700 < g_bestHumanScore) {
            SetPlayerField88(arg0, 35072);
            sub_08900(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 4 + 16);
        local_2 = sub_07EAD(15.0f);
        break;
    case 1:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 2:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 3:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 4:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 5:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 6:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 7:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(180.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_07CDB(local_2);
    end;
}

event_27(arg0, arg1) {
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
    g_dislikedKind2 = 31;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_07EAD(180.0f);
        break;
    case 1:
        local_2 = sub_07EAD(180.0f);
        break;
    case 2:
        local_2 = sub_07EAD(180.0f);
        break;
    case 3:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(20.0f);
        }
        break;
    case 4:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 5:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 6:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 7:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(180.0f);
        }
        break;
    }
    sub_07CDB(local_2);
    end;
}

event_28(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.96f + RandomFloat() * 0);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1000;
    g_likedKind2 = 1029;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1027;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    sub_07C75();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_07EAD(30.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_07EAD(1.0f);
        break;
    case 2:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(30.0f);
        }
        break;
    case 3:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(30.0f);
        }
        break;
    case 4:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(15.0f);
        }
        break;
    case 5:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(15.0f);
        }
        break;
    case 6:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(15.0f);
        }
        break;
    case 7:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_07CDB(local_2);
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
    g_dislikedKind2 = 31;
    g_preferredDistance = 20.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_07EAD(180.0f);
        break;
    case 1:
        local_2 = sub_07EAD(180.0f);
        break;
    case 2:
        local_2 = sub_07EAD(180.0f);
        break;
    case 3:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(20.0f);
        }
        break;
    case 4:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 5:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 6:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 7:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(180.0f);
        }
        break;
    }
    sub_07CDB(local_2);
    end;
}

event_30(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.95f + RandomFloat() * 0.04f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1000;
    g_likedKind2 = 1029;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1027;
    g_dislikedKind2 = 0;
    g_preferredDistance = 14.0f;
    sub_07C75();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    if (local_3 >= 2) {
        if (PlayerScore(arg0) + 700 < g_bestHumanScore) {
            SetPlayerField88(arg0, 35072);
            sub_08900(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_07EAD(40.0f);
        break;
    case 1:
        g_preferredDistance = 14.0f;
        local_2 = sub_07EAD(30.0f);
        break;
    case 2:
        g_preferredDistance = 14.0f;
        local_2 = sub_07EAD(30.0f);
        break;
    case 3:
        g_preferredDistance = 14.0f;
        local_2 = sub_07EAD(30.0f);
        break;
    case 4:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(15.0f);
        }
        break;
    case 5:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(15.0f);
        }
        break;
    case 6:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(15.0f);
        }
        break;
    case 7:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(180.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_07CDB(local_2);
    end;
}

event_31(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.95f + RandomFloat() * 0.04f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 31;
    g_preferredDistance = 12.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_07EAD(180.0f);
        break;
    case 1:
        local_2 = sub_07EAD(120.0f);
        break;
    case 2:
        local_2 = sub_07EAD(60.0f);
        break;
    case 3:
        g_preferredDistance = 20.0f;
        local_2 = sub_07EAD(20.0f);
        break;
    case 4:
        local_2 = sub_07EAD(10.0f);
        break;
    case 5:
        local_2 = sub_07EAD(10.0f);
        break;
    case 6:
        local_2 = sub_07EAD(10.0f);
        break;
    case 7:
        local_2 = sub_07EAD(180.0f);
        break;
    }
    sub_07CDB(local_2);
    end;
}

sub_0A507() {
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
                    local_5 = 36152;
                    break;
                case 1:
                    local_5 = 36152;
                    break;
                case 2:
                    local_5 = 36876;
                    break;
                case 3:
                    local_5 = 35762;
                    break;
                case 4:
                    local_5 = 36876;
                    break;
                case 5:
                    local_5 = 36152;
                    break;
                case 6:
                    local_5 = 35762;
                    break;
                case 7:
                    local_5 = 36876;
                    break;
                case 8:
                    local_5 = 36152;
                    break;
                case 9:
                    local_5 = 36152;
                    break;
                case 10:
                    local_5 = 35762;
                    break;
                case 11:
                    local_5 = 36876;
                    break;
                case 12:
                    local_5 = 36876;
                    break;
                case 13:
                    local_5 = 35762;
                    break;
                case 14:
                    local_5 = 35762;
                    break;
                case 15:
                    local_5 = 36876;
                    break;
                case 16:
                    local_5 = 36152;
                    break;
                case 17:
                    local_5 = 35762;
                    break;
                case 18:
                    local_5 = 36152;
                    break;
                case 19:
                    local_5 = 36876;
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
                    local_5 = 38290;
                    break;
                case 1:
                    local_5 = 38290;
                    break;
                case 2:
                    local_5 = 36876;
                    break;
                case 3:
                    local_5 = 37582;
                    break;
                case 4:
                    local_5 = 36876;
                    break;
                case 5:
                    local_5 = 38290;
                    break;
                case 6:
                    local_5 = 37582;
                    break;
                case 7:
                    local_5 = 36876;
                    break;
                case 8:
                    local_5 = 37582;
                    break;
                case 9:
                    local_5 = 38290;
                    break;
                case 10:
                    local_5 = 37582;
                    break;
                case 11:
                    local_5 = 36876;
                    break;
                case 12:
                    local_5 = 38290;
                    break;
                case 13:
                    local_5 = 36876;
                    break;
                case 14:
                    local_5 = 37582;
                    break;
                case 15:
                    local_5 = 38290;
                    break;
                case 16:
                    local_5 = 37582;
                    break;
                case 17:
                    local_5 = 36876;
                    break;
                case 18:
                    local_5 = 38290;
                    break;
                case 19:
                    local_5 = 36876;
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
                    local_5 = 39346;
                    break;
                case 1:
                    local_5 = 39346;
                    break;
                case 2:
                    local_5 = 39695;
                    break;
                case 3:
                    local_5 = 39695;
                    break;
                case 4:
                    local_5 = 39346;
                    break;
                case 5:
                    local_5 = 39346;
                    break;
                case 6:
                    local_5 = 39695;
                    break;
                case 7:
                    local_5 = 38642;
                    break;
                case 8:
                    local_5 = 39695;
                    break;
                case 9:
                    local_5 = 39346;
                    break;
                case 10:
                    local_5 = 38642;
                    break;
                case 11:
                    local_5 = 39695;
                    break;
                case 12:
                    local_5 = 39346;
                    break;
                case 13:
                    local_5 = 38642;
                    break;
                case 14:
                    local_5 = 39695;
                    break;
                case 15:
                    local_5 = 39346;
                    break;
                case 16:
                    local_5 = 38642;
                    break;
                case 17:
                    local_5 = 38642;
                    break;
                case 18:
                    local_5 = 39695;
                    break;
                case 19:
                    local_5 = 38642;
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
                    local_5 = 36152;
                    break;
                case 1:
                    local_5 = 36152;
                    break;
                case 2:
                    local_5 = 36876;
                    break;
                case 3:
                    local_5 = 40027;
                    break;
                case 4:
                    local_5 = 36876;
                    break;
                case 5:
                    local_5 = 40027;
                    break;
                case 6:
                    local_5 = 36152;
                    break;
                case 7:
                    local_5 = 40027;
                    break;
                case 8:
                    local_5 = 36876;
                    break;
                case 9:
                    local_5 = 36152;
                    break;
                case 10:
                    local_5 = 40027;
                    break;
                case 11:
                    local_5 = 36876;
                    break;
                case 12:
                    local_5 = 36152;
                    break;
                case 13:
                    local_5 = 36876;
                    break;
                case 14:
                    local_5 = 36876;
                    break;
                case 15:
                    local_5 = 36152;
                    break;
                case 16:
                    local_5 = 40027;
                    break;
                case 17:
                    local_5 = 36876;
                    break;
                case 18:
                    local_5 = 36152;
                    break;
                case 19:
                    local_5 = 36876;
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
                    local_5 = 36152;
                    break;
                case 1:
                    local_5 = 36152;
                    break;
                case 2:
                    local_5 = 36876;
                    break;
                case 3:
                    local_5 = 36876;
                    break;
                case 4:
                    local_5 = 40799;
                    break;
                case 5:
                    local_5 = 36152;
                    break;
                case 6:
                    local_5 = 36876;
                    break;
                case 7:
                    local_5 = 40799;
                    break;
                case 8:
                    local_5 = 36876;
                    break;
                case 9:
                    local_5 = 36152;
                    break;
                case 10:
                    local_5 = 36876;
                    break;
                case 11:
                    local_5 = 36876;
                    break;
                case 12:
                    local_5 = 40799;
                    break;
                case 13:
                    local_5 = 40799;
                    break;
                case 14:
                    local_5 = 36876;
                    break;
                case 15:
                    local_5 = 36152;
                    break;
                case 16:
                    local_5 = 40799;
                    break;
                case 17:
                    local_5 = 40799;
                    break;
                case 18:
                    local_5 = 36152;
                    break;
                case 19:
                    local_5 = 36876;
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
                    local_5 = 41943;
                    break;
                case 1:
                    local_5 = 36152;
                    break;
                case 2:
                    local_5 = 36876;
                    break;
                case 3:
                    local_5 = 36876;
                    break;
                case 4:
                    local_5 = 36152;
                    break;
                case 5:
                    local_5 = 36876;
                    break;
                case 6:
                    local_5 = 41943;
                    break;
                case 7:
                    local_5 = 36152;
                    break;
                case 8:
                    local_5 = 36876;
                    break;
                case 9:
                    local_5 = 36152;
                    break;
                case 10:
                    local_5 = 36152;
                    break;
                case 11:
                    local_5 = 36876;
                    break;
                case 12:
                    local_5 = 36152;
                    break;
                case 13:
                    local_5 = 36876;
                    break;
                case 14:
                    local_5 = 41943;
                    break;
                case 15:
                    local_5 = 36876;
                    break;
                case 16:
                    local_5 = 36152;
                    break;
                case 17:
                    local_5 = 41943;
                    break;
                case 18:
                    local_5 = 36876;
                    break;
                case 19:
                    local_5 = 41943;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    }
    return;
}
