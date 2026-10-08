// ice2.db: 43 events, 35 subroutines (tools/kerovm_decompile.py)

sub_00001(arg0) {
    var local_2, local_3, local_4;
    local_3 = AllocActor(5, arg0, 1 | HI);
    if (local_3) {
        SetActorPos(local_3, 0, 1.0f, 0);
        local_4 = AllocRenderSlotEntry(arg0, 9, 0);
        if (!local_4) {
            ReleaseActor(local_3);
            local_3 = 0;
        } else {
            SetActorSubStateWord0x0(local_4, local_3);
            AllocTaskAndApplySpawnTemplateInline1(local_3, 0, 32, 1);
            SetTaskSpeedSpread(local_3, 0, 0.1f);
            SetTaskSizeSpread(local_3, 0, 0.1f);
            SetTaskColorSpread(local_3, 0, 0.1f, 0, 0, 0);
            SetTaskRadius(local_3, 0, 1.0f);
            AllocTaskAndApplySpawnTemplateInline1(local_3, 1, 128, 2);
            SetTaskSpeedSpread(local_3, 1, 0.1f);
            SetTaskSizeSpread(local_3, 1, 0.1f);
            SetTaskColorSpread(local_3, 1, 0.1f, 0, 0, 0);
            SetTaskRadius(local_3, 1, 1.0f);
            ClearActorFlags(local_3, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
            SetActorFlags(local_3, ACTOR_FLAG_DYNAMIC);
            SetParticleRotateHook(local_3, 1);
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

sub_017A0(arg0, arg1, arg2, arg3, arg4, arg5, arg6) {
    StartSceneViewDuel(arg0, arg1, arg2, arg3, arg4, arg5, arg6, 1);
    return;
}

sub_01E73(arg0) {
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
            sub_054F7();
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

sub_0222A() {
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

sub_02386(arg0, arg1) {
    var local_2, local_3;
    local_2 = UpdateLevelTallySoundAndCounter(1, arg1);
    local_3 = SpawnNumberPopup(0, 2, 0, local_2, arg0);
    SetNumberPopupMode(local_3, 1, 3.0f, 0);
    AddToLevelTally(local_2);
    return;
}

sub_023C2(arg0, arg1) {
    var local_2, local_3, local_4;
    local_4 = ActiveFrog();
    local_2 = UpdateLevelTallySoundAndCounter(3, arg1);
    local_3 = SpawnNumberPopup(0, 2, 0, local_2, local_4);
    SetNumberPopupMode(local_3, 1, 3.0f, 0);
    SetActorPos(local_3, 0, 0.5f, 0);
    AddToLevelTally(local_2);
    return;
}

sub_028CF(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = UpdateLevelTallySoundAndCounter(43, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 3.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_02981(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = UpdateLevelTallySoundAndCounter(41, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 2.0f, 0);
    SetActorPos(local_4, 0, 0.5f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_02F70(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = UpdateLevelTallySoundAndCounter(46, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, arg0);
    SetNumberPopupMode(local_4, 1, 3.0f, 0);
    SetActorPos(local_4, 0, 0.8f, -0.5f);
    AddToLevelTally(local_3);
    return;
}

sub_02FCB(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = UpdateLevelTallySoundAndCounter(47, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 1.0f, 0);
    SetActorPos(local_4, 0, 0.5f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_03214(arg0) {
    var local_2;
    local_2 = RollWeightedTable(arg0);
    return local_2;
}

sub_05397() {
    var local_2, local_3, local_4, local_5;
    local_2 = AimZone();
    local_3 = ActivePlayerCharacter();
    local_4 = ActivePlayerGimmick1();
    local_5 = ActivePlayerGimmick2();
    switch (local_2) {
    case 1:
        SetActorPos(local_3, 63.23f, 0, 7.81f);
        if (local_4) {
            SetActorPos(local_4, 63.23f, 0, 7.81f);
        }
        if (local_5) {
            SetActorPos(local_5, 63.23f, 0, 7.81f);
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
        SetActorPos(local_3, 71.61f, 3.2f, 51.42f);
        if (local_4) {
            SetActorPos(local_4, 71.61f, 3.2f, 51.42f);
        }
        if (local_5) {
            SetActorPos(local_5, 71.61f, 3.2f, 51.42f);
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
        SetActorPos(local_3, 7.88f, 0, 35.27f);
        if (local_4) {
            SetActorPos(local_4, 7.88f, 0, 35.27f);
        }
        if (local_5) {
            SetActorPos(local_5, 7.88f, 0, 35.27f);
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

sub_054F7() {
    var local_2, local_3, local_4, local_5, local_6, local_7, local_8, local_9, local_10, local_11, local_12, local_13, local_14, local_15, local_16, local_17;
    sub_05397();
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
        AxisAngleToSceneRotation(-0.404f, 0.902f, -0.144f, 0.581f);
        SetVecXYZ(64.61f, 0.81f, 5.48f);
        FaceToward(local_7, 64.61f, 0.81f, 5.48f);
        if (local_11) {
            FaceToward(local_11, 64.61f, 0.81f, 5.48f);
        }
        if (local_12) {
            FaceToward(local_12, 64.61f, 0.81f, 5.48f);
        }
        break;
    case 2:
        AxisAngleToSceneRotation(-0.016f, 0.995f, -0.091f, 2.358f);
        SetVecXYZ(73.71f, 4.28f, 53.63f);
        FaceToward(local_7, 73.71f, 4.28f, 53.63f);
        if (local_11) {
            FaceToward(local_11, 73.71f, 4.28f, 53.63f);
        }
        if (local_12) {
            FaceToward(local_12, 73.71f, 4.28f, 53.63f);
        }
        break;
    case 3:
        AxisAngleToSceneRotation(-0.09f, -0.993f, 0.075f, 1.785f);
        SetVecXYZ(4.63f, 1.01f, 36.12f);
        FaceToward(local_7, 4.63f, 1.01f, 36.12f);
        if (local_11) {
            FaceToward(local_11, 4.63f, 1.01f, 36.12f);
        }
        if (local_12) {
            FaceToward(local_12, 4.63f, 1.01f, 36.12f);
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
            StartScript(12841, local_7, local_6);
            break;
        case 1:
            StartScript(13925, local_7, local_6);
            break;
        case 2:
            StartScript(15310, local_7, local_6);
            break;
        case 3:
            StartScript(13119, local_7, local_6);
            break;
        case 4:
            StartScript(13522, local_7, local_6);
            break;
        case 7:
            StartScript(14244, local_7, local_6);
            break;
        case 8:
            StartScript(14451, local_7, local_6);
            break;
        case 5:
            StartScript(14658, local_7, local_6);
            break;
        case 6:
            StartScript(14984, local_7, local_6);
            break;
        case 9:
            StartScript(15524, local_7, local_6);
            break;
        case 10:
            StartScript(15748, local_7, local_6);
            if (local_11) {
                StartScript(15984, local_11, 0);
            }
            if (local_12) {
                StartScript(15984, local_12, 0);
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
            StartScript(16168, local_7, local_6);
            break;
        case 18:
            StartScript(16459, local_7, local_6);
            break;
        case 19:
            StartScript(16631, local_7, local_6);
            break;
        }
    } else if (local_14 == 7) {
        switch (local_17) {
        case 0:
            StartScript(12898, local_7, local_6);
            break;
        case 1:
            StartScript(14024, local_7, local_6);
            break;
        case 2:
            StartScript(15395, local_7, local_6);
            break;
        case 3:
            StartScript(13260, local_7, local_6);
            break;
        case 4:
            StartScript(13663, local_7, local_6);
            break;
        case 7:
            StartScript(14301, local_7, local_6);
            break;
        case 8:
            StartScript(14508, local_7, local_6);
            break;
        case 5:
            StartScript(14757, local_7, local_6);
            break;
        case 6:
            StartScript(15083, local_7, local_6);
            break;
        case 9:
            StartScript(15581, local_7, local_6);
            break;
        case 10:
            StartScript(15808, local_7, local_6);
            if (local_11) {
                StartScript(16031, local_11, 0);
            }
            if (local_12) {
                StartScript(16031, local_12, 0);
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
            StartScript(16267, local_7, local_6);
            break;
        case 18:
            StartScript(16502, local_7, local_6);
            break;
        case 19:
            StartScript(16695, local_7, local_6);
            break;
        }
    } else if (local_14 == 9) {
        switch (local_17) {
        case 0:
            StartScript(12976, local_7, local_6);
            break;
        case 1:
            StartScript(14081, local_7, local_6);
            break;
        case 2:
            StartScript(15410, local_7, local_6);
            break;
        case 3:
            StartScript(13401, local_7, local_6);
            break;
        case 4:
            StartScript(13804, local_7, local_6);
            break;
        case 7:
            StartScript(14358, local_7, local_6);
            break;
        case 8:
            StartScript(14565, local_7, local_6);
            break;
        case 5:
            StartScript(14835, local_7, local_6);
            break;
        case 6:
            StartScript(15161, local_7, local_6);
            break;
        case 9:
            StartScript(15638, local_7, local_6);
            break;
        case 10:
            StartScript(15868, local_7, local_6);
            if (local_11) {
                StartScript(16078, local_11, 0);
            }
            if (local_12) {
                StartScript(16078, local_12, 0);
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
            StartScript(16324, local_7, local_6);
            break;
        case 18:
            StartScript(16545, local_7, local_6);
            break;
        case 19:
            StartScript(16738, local_7, local_6);
            break;
        }
    } else if (local_14 == 10) {
        switch (local_17) {
        case 0:
            StartScript(13033, local_7, local_6);
            break;
        case 1:
            StartScript(14180, local_7, local_6);
            break;
        case 2:
            StartScript(15467, local_7, local_6);
            break;
        case 3:
            StartScript(13458, local_7, local_6);
            break;
        case 4:
            StartScript(13861, local_7, local_6);
            break;
        case 7:
            StartScript(14415, local_7, local_6);
            break;
        case 8:
            StartScript(14622, local_7, local_6);
            break;
        case 5:
            StartScript(14906, local_7, local_6);
            break;
        case 6:
            StartScript(15232, local_7, local_6);
            break;
        case 9:
            StartScript(15695, local_7, local_6);
            break;
        case 10:
            StartScript(15928, local_7, local_6);
            if (local_11) {
                StartScript(16125, local_11, 0);
            }
            if (local_12) {
                StartScript(16125, local_12, 0);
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
            StartScript(16381, local_7, local_6);
            break;
        case 18:
            StartScript(16588, local_7, local_6);
            break;
        case 19:
            StartScript(16781, local_7, local_6);
            break;
        }
    } else {
        switch (local_17) {
        case 0:
            StartScript(13076, local_7, local_6);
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
    sub_01E73(arg0);
    end;
}

event_1(arg0, arg1) {
    var local_2, local_3;
    local_3 = GetActivePlayer();
    switch (arg0) {
    case 0:
        break;
    case 1:
        sub_02981(0, 0);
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
        sub_028CF(0, 0);
        if (GetSlotByteField0x84(local_3) != 7 || local_2 != 11 || local_2 != 12) {
            SetSlotByteField0x70(4);
        }
        break;
    case 9:
        sub_02FCB(0, 0);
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
            sub_023C2(arg0, 0);
        } else if (local_2 == 1) {
            sub_023C2(arg0, 1);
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
    HitLilyPad(GetActor(85));
    end;
}

event_5(arg0, arg1) {
    HitLilyPad(GetActor(88));
    end;
}

event_6(arg0, arg1) {
    HitLilyPad(GetActor(91));
    end;
}

event_7(arg0, arg1) {
    HitLilyPad(GetActor(94));
    end;
}

event_8(arg0, arg1) {
    HitLilyPad(GetActor(97));
    end;
}

event_9(arg0, arg1) {
    HitLilyPad(GetActor(120));
    end;
}

event_10(arg0, arg1) {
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

event_11(arg0, arg1) {
    HitSnake(GetActor(213));
    end;
}

event_12(arg0, arg1) {
    HitSnake(GetActor(214));
    end;
}

event_13(arg0, arg1) {
    HitSnake(GetActor(215));
    end;
}

event_14(arg0, arg1) {
    HitSnake(GetActor(216));
    end;
}

event_15(arg0, arg1) {
    HitSnake(GetActor(217));
    end;
}

event_16(arg0, arg1) {
    HitSnake(GetActor(356));
    end;
}

event_17(arg0, arg1) {
    HitSnake(GetActor(362));
    end;
}

event_18(arg0, arg1) {
    HitSnake(GetActor(232));
    end;
}

event_19(arg0, arg1) {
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
            sub_02386(arg0, 0);
        } else if (local_2 == 1) {
            SetSlotByteField0x70(1);
            sub_02386(arg0, 1);
            sub_0121C(arg0);
        } else if (local_2 == 2) {
            SetSlotByteField0x70(7);
            sub_0121C(arg0);
            sub_02386(arg0, 2);
        }
        Wait(10);
        HandOverSceneView(arg0, 0, 1);
        RefreshCameraLookAt();
        break;
    }
    end;
}

event_20(arg0, arg1) {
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
                local_2 = sub_03214(2);
            } else {
                local_2 = sub_03214(1);
            }
        } else if (local_7 == 1 || local_7 == 3 || local_7 == 13) {
            local_6 = Random() % 10 + 1;
            if (local_6 < 3) {
                local_2 = sub_03214(2);
            } else if (local_6 < 9) {
                local_2 = sub_03214(1);
            } else {
                local_2 = sub_03214(0);
            }
        } else if (local_7 == 12) {
            local_6 = Random() % 10 + 1;
            if (local_6 < 5) {
                local_2 = sub_03214(1);
            } else {
                local_2 = sub_03214(0);
            }
        } else {
            local_6 = Random() % 10 + 1;
            if (local_6 < 2) {
                local_2 = sub_03214(2);
            } else if (local_6 < 7) {
                local_2 = sub_03214(1);
            } else {
                local_2 = sub_03214(0);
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
        sub_02F70(arg0, local_5);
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

event_21(arg0, arg1) {
    var local_5, local_6;
    if (CheckMusicEnabled()) {
        DispatchOneArgByFlag1(3, 1);
    }
    SetLevelDataField0x85F8(69);
    sub_0222A();
    SetSkyDomePosition(50.0f, -5.0f, 30.0f);
    QueueActorSpawnB(GetActor(10), 70);
    QueueActorSpawnB(GetActor(13), 70);
    QueueActorSpawnB(GetActor(14), 70);
    QueueActorSpawnB(GetActor(15), 70);
    QueueActorSpawnB(GetActor(11), 71);
    QueueActorSpawnB(GetActor(12), 71);
    sub_0B087();
    ForwardVoidCallToResetSpawnParamRecordCluster();
    TwoValuesSwitch1(0, 0, 1.8f);
    TwoValuesSwitch1(0, 1, 1.38834f);
    TwoValuesSwitch1(0, 2, 0.97497f);
    TwoValuesSwitch1(0, 3, 0.5625f);
    InitActorCode1F(GetActor(168), 50);
    LookupToSetCurrentActorContext(168);
    NotifyActorSoundEvent(115);
    NotifyActorSoundEvent(116);
    NotifyActorSoundEvent(117);
    NotifyActorSoundEvent(152);
    NotifyActorSoundEvent(153);
    NotifyActorSoundEvent(154);
    NotifyActorSoundEvent(155);
    NotifyActorSoundEvent(156);
    NotifyActorSoundEvent(157);
    NotifyActorSoundEvent(158);
    NotifyActorSoundEvent(159);
    NotifyActorSoundEvent(160);
    NotifyActorSoundEvent(161);
    NotifyActorSoundEvent(162);
    NotifyActorSoundEvent(163);
    NotifyActorSoundEvent(164);
    NotifyActorSoundEvent(165);
    NotifyActorSoundEvent(166);
    NotifyActorSoundEvent(151);
    NotifyActorSoundEvent(179);
    NotifyActorSoundEvent(223);
    NotifyActorSoundEvent(224);
    NotifyActorSoundEvent(225);
    NotifyActorSoundEvent(226);
    NotifyActorSoundEvent(227);
    NotifyActorSoundEvent(228);
    NotifyActorSoundEvent(229);
    InitBlizzardMonster(GetActor(70), 61, 25255);
    sub_00001(GetActor(70));
    AddActorCode1CLaunch(GetActor(70), 58.0f, 37.0f, 2.5f, 40.0f);
    InitBlizzardMonster(GetActor(71), 61, 25602);
    sub_00001(GetActor(71));
    AddActorCode1CLaunch(GetActor(71), 41.5f, 34.0f, 3.5f, 40.0f);
    InitBlizzardMonster(GetActor(72), 61, 25948);
    sub_00001(GetActor(72));
    AddActorCode1CLaunch(GetActor(72), 50.0f, 22.0f, 2.5f, 40.0f);
    InitActorCode1F(GetActor(73), 50);
    InitActorCode1F(GetActor(74), 100);
    InitActorCode1F(GetActor(75), 50);
    InitActorCode1F(GetActor(76), 50);
    InitActorCode1F(GetActor(77), 50);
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
    InitActorCode1F(GetActor(136), 100);
    InitActorCode1F(GetActor(137), 50);
    InitActorCode1F(GetActor(169), 100);
    InitActorCode1F(GetActor(173), 50);
    InitActorCode1F(GetActor(174), 50);
    InitActorCode1F(GetActor(175), 50);
    InitActorCode1F(GetActor(176), 10);
    InitActorCode1F(GetActor(177), 50);
    InitActorCode1F(GetActor(178), 50);
    InitActorCode1F(GetActor(236), 50);
    InitActorCode1F(GetActor(237), 100);
    InitActorCode1F(GetActor(238), 50);
    InitActorCode1F(GetActor(239), 50);
    InitActorCode1F(GetActor(240), 50);
    InitActorCode1F(GetActor(241), 50);
    InitActorCode1F(GetActor(242), 50);
    InitActorCode1F(GetActor(243), 100);
    InitActorCode1F(GetActor(244), 50);
    InitActorCode1F(GetActor(245), 100);
    InitActorCode1F(GetActor(246), 100);
    InitActorCode1F(GetActor(247), 50);
    InitActorCode1F(GetActor(248), 50);
    InitActorCode1F(GetActor(249), 50);
    InitActorCode1F(GetActor(250), 50);
    InitActorCode1F(GetActor(251), 50);
    InitActorCode1F(GetActor(255), 10);
    InitActorCode1F(GetActor(256), 50);
    InitActorCode1F(GetActor(257), 50);
    InitActorCode1F(GetActor(258), 50);
    InitActorCode1F(GetActor(259), 50);
    InitActorCode1F(GetActor(261), 50);
    InitActorCode1F(GetActor(262), 10);
    InitActorCode1F(GetActor(263), 10);
    InitActorCode1F(GetActor(264), 10);
    InitActorCode1F(GetActor(265), 10);
    InitActorCode1F(GetActor(266), 10);
    InitActorCode1F(GetActor(267), 10);
    InitActorCode1F(GetActor(268), 10);
    InitActorCode1F(GetActor(269), 50);
    InitActorCode1F(GetActor(270), 50);
    InitActorCode1F(GetActor(271), 50);
    InitActorCode1F(GetActor(272), 50);
    InitActorCode1F(GetActor(275), 50);
    InitActorCode1F(GetActor(276), 10);
    InitActorCode1F(GetActor(277), 10);
    InitActorCode1F(GetActor(278), 10);
    InitActorCode1F(GetActor(279), 10);
    InitActorCode1F(GetActor(281), 10);
    InitActorCode1F(GetActor(282), 10);
    InitActorCode1F(GetActor(283), 100);
    InitActorCode1F(GetActor(284), 100);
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
    InitActorCode1F(GetActor(295), 50);
    InitActorCode1F(GetActor(296), 50);
    InitActorCode1F(GetActor(318), 50);
    InitActorCode1F(GetActor(319), 50);
    InitActorCode1F(GetActor(320), 50);
    InitActorCode1F(GetActor(321), 50);
    InitActorCode1F(GetActor(322), 50);
    InitActorCode1F(GetActor(323), 50);
    InitActorCode1F(GetActor(324), 50);
    InitActorCode1F(GetActor(325), 50);
    InitActorCode1F(GetActor(326), 50);
    InitActorCode1F(GetActor(327), 50);
    InitActorCode1F(GetActor(328), 50);
    InitActorCode1F(GetActor(329), 50);
    InitActorCode1F(GetActor(330), 50);
    InitActorCode1F(GetActor(331), 50);
    InitActorCode1F(GetActor(332), 50);
    InitActorCode1F(GetActor(333), 100);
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
    InitActorCode1F(GetActor(345), 10);
    InitActorCode1F(GetActor(346), 10);
    InitActorCode1F(GetActor(347), 10);
    InitActorCode1F(GetActor(348), 10);
    InitActorCode1F(GetActor(358), 50);
    InitActorCode1F(GetActor(359), 50);
    InitActorCode1F(GetActor(234), 50);
    InitActorCode1F(GetActor(235), 50);
    InitActorCode1F(GetActor(252), 100);
    InitActorCode1F(GetActor(253), 100);
    InitActorCode1F(GetActor(254), 100);
    SetActorFlags(GetActor(252), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(253), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(254), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    local_5 = AimZone();
    local_6 = StartZone();
    if (local_5 == 1 && local_6 == 2 || local_5 == 2 && local_6 == 1) {
        ClearActorFlags(GetActor(254), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    } else if (local_5 == 1 && local_6 == 3 || local_5 == 3 && local_6 == 1) {
        ClearActorFlags(GetActor(253), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    } else if (local_5 == 2 && local_6 == 3 || local_5 == 3 && local_6 == 2) {
        ClearActorFlags(GetActor(252), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    }
    InitActorCollisionShapeAndLevelExitCallback(78, 3.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(79, 3.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(80, 3.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(81, 3.0f + 0.05f, 5.5f);
    InitActorCollisionShapeAndLevelExitCallback(82, 3.0f + 0.05f, 5.7f);
    InitActorCollisionShapeAndLevelExitCallback(83, 3.01f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(84, 3.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(124, 2.0f + 0.05f, 5.0f);
    InitLilyPad(GetActor(85), GetActor(88), 26515, 42.0f, 31.0f);
    AttachType8ControllerActor(GetActor(86), 1);
    SetLilyPadLaunch(GetActor(85), 1.8f, 68.755f);
    SetLilyPadTextures(GetActor(85), GetActor(86), 204, 205, 206, 207);
    InitLilyPad(GetActor(88), GetActor(85), 26848, 40.0f, 52.0f);
    AttachType8ControllerActor(GetActor(89), 1);
    SetLilyPadLaunch(GetActor(88), 1.8f, 68.755f);
    SetLilyPadTextures(GetActor(88), GetActor(89), 204, 205, 206, 207);
    InitLilyPad(GetActor(91), GetActor(94), 27181, 46.0f, 6.0f);
    AttachType8ControllerActor(GetActor(92), 1);
    SetLilyPadLaunch(GetActor(91), 1.8f, 68.755f);
    SetLilyPadTextures(GetActor(91), GetActor(92), 204, 205, 206, 207);
    InitLilyPad(GetActor(94), GetActor(91), 27513, 43.0f, 23.0f);
    AttachType8ControllerActor(GetActor(95), 1);
    SetLilyPadLaunch(GetActor(94), 1.8f, 68.755f);
    SetLilyPadTextures(GetActor(94), GetActor(95), 204, 205, 206, 207);
    InitLilyPad(GetActor(97), GetActor(120), 27846, 85.0f, 17.0f);
    AttachType8ControllerActor(GetActor(98), 1);
    SetLilyPadLaunch(GetActor(97), 1.8f, 68.755f);
    SetLilyPadTextures(GetActor(97), GetActor(98), 204, 205, 206, 207);
    InitLilyPad(GetActor(120), GetActor(97), 28179, 48.0f, 28.0f);
    AttachType8ControllerActor(GetActor(121), 1);
    SetLilyPadLaunch(GetActor(120), 1.8f, 68.755f);
    SetLilyPadTextures(GetActor(120), GetActor(121), 204, 205, 206, 207);
    InitCloud(GetActor(138), 28512, 0, GetActor(138), GetActor(139), GetActor(140));
    InitCloud(GetActor(360), 28512, 0, GetActor(360), GetActor(139), GetActor(140));
    SetActorFlags(GetActor(218), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(219), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(220), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(221), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(222), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(357), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(361), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(231), ACTOR_FLAG_TRIGGER_STANDING);
    InitSnake(GetActor(208), GetActor(213), 28918, 23.0f, 26.0f);
    InitSnake(GetActor(209), GetActor(214), 28918, 62.0f, 10.0f);
    InitSnake(GetActor(210), GetActor(215), 28918, 10.0f, 35.0f);
    InitSnake(GetActor(211), GetActor(216), 28918, 38.0f, 43.0f);
    InitSnake(GetActor(212), GetActor(217), 28918, 44.25f, 35.25f);
    InitSnake(GetActor(355), GetActor(356), 28918, 71.0f, 57.0f);
    InitSnake(GetActor(363), GetActor(362), 28918, 3.0f, 38.0f);
    InitSnake(GetActor(233), GetActor(232), 28918, 51.0f, 26.0f);
    sub_011D4(141);
    sub_011D4(142);
    sub_011D4(143);
    sub_011D4(144);
    sub_011D4(145);
    sub_011D4(146);
    sub_011D4(147);
    sub_011D4(148);
    sub_011D4(149);
    sub_011D4(150);
    sub_011D4(349);
    sub_011D4(350);
    sub_011D4(351);
    sub_011D4(352);
    sub_011D4(353);
    sub_011D4(354);
    sub_03148();
    SpawnGimmickModels();
    InitMysterySpace(100, 364, 2.0f);
    InitMysterySpace(101, 365, 2.0f);
    InitMysterySpace(102, 366, 2.0f);
    InitMysterySpace(103, 367, 2.0f);
    InitMysterySpace(104, 368, 1.0f);
    InitMysterySpace(105, 369, 2.0f);
    InitMysterySpace(106, 370, 1.0f);
    InitMysterySpace(108, 371, 2.0f);
    InitMysterySpace(109, 372, 2.0f);
    InitMysterySpace(110, 373, 2.0f);
    InitMysterySpace(111, 374, 2.0f);
    InitMysterySpace(112, 375, 2.0f);
    InitMysterySpace(113, 376, 2.0f);
    InitMysterySpace(114, 377, 1.0f);
    sub_0073E();
    sub_0167D(GetActor(100));
    sub_0167D(GetActor(101));
    sub_0167D(GetActor(102));
    sub_0167D(GetActor(103));
    sub_0167D(GetActor(104));
    sub_0167D(GetActor(105));
    sub_0167D(GetActor(106));
    sub_0167D(GetActor(108));
    sub_0167D(GetActor(109));
    sub_0167D(GetActor(110));
    sub_0167D(GetActor(111));
    sub_0167D(GetActor(112));
    sub_0167D(GetActor(113));
    sub_0167D(GetActor(114));
    end;
}

sub_0872E() {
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

sub_08794(arg0) {
    var local_2, local_3, local_4;
    if (arg0 >= 0) {
        SetCpuAimPoint(arg0);
        local_2 = ReadSearchTableWord(arg0, 0);
        local_3 = ReadSearchTableWord(arg0, 1);
        local_4 = ReadSearchTableWord(arg0, 2);
        AimAt(local_2, local_3, local_4);
        sub_08DFF();
    } else {
        AimAtAimTarget();
        SetCpuAimPoint(-1);
        sub_09337();
    }
    EndCpuAim();
    return;
}

sub_087FF(arg0) {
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

sub_08852(arg0) {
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

sub_0891C(arg0) {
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

sub_08966(arg0) {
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
                if (!(!sub_087FF(local_7))) {
                    local_6 = AimDistanceXZ();
                    if (local_5 >= local_6 && sub_08D2F()) {
                        local_7 = sub_0891C(local_6) + sub_08852(local_7);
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

sub_08A5E(arg0) {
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
                    if (sub_08D2F()) {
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

sub_08BDD(arg0) {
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

sub_08CA9() {
    var local_2, local_3, local_4;
    local_3 = ShotRange();
    local_4 = TargetDistanceXZ();
    if (local_3 > local_4) {
        if (local_4 * 0.5f > LandingDistanceXZ()) {
            sub_09337();
            g_landingDistance = LandingDistanceXZ();
            if (local_4 * 0.5f < g_landingDistance) {
                if (sub_08DFF()) {
                    return 1;
                }
            }
        } else {
            local_2 = sub_08DFF();
        }
    } else {
        local_2 = 0;
    }
    return local_2;
}

sub_08D2F() {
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
        sub_09170();
        local_3 = sub_0901B();
    }
    SetShotAngle(local_5);
    SetShotSpeed(local_6);
    local_2 = local_3;
    return local_2;
}

sub_08DFF() {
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
        sub_09170();
        sub_08E96();
        sub_09231();
        CloseEventMessageWidget();
    }
    CloseEventMessageWidget();
    return;
}

sub_08E96() {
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
        sub_09148(g_landingDistance);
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
            sub_092C1();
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

sub_09148(arg0) {
    var local_2;
    local_2 = LandingToAimAngle();
    if (fabsf(local_2) >= 0.5f) {
        TurnAim(local_2);
    }
    return;
}

sub_09170() {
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

sub_09231() {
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

sub_092C1() {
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

sub_09337() {
    var local_2, local_3, local_4, local_5;
    g_aimDistance = AimDistanceXZ();
    g_landingDistance = LandingDistanceXZ();
    local_2 = g_landingDistance;
    local_4 = ShotAngle();
    do {
        local_3 = local_2;
        local_5 = local_4;
        local_4 = AddShotAngle(-1.0f);
        sub_09148(local_2);
        SimulateShot();
        local_2 = LandingDistanceXZ();
    } while (local_2 > local_3 && local_2 < g_aimDistance);
    SetShotAngle(local_5);
    return;
}

event_22(arg0, arg1) {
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
        if (!sub_08CA9()) {
            local_2 = sub_08966(10.0f);
        }
        break;
    case 1:
        if (!sub_08CA9()) {
            local_2 = sub_08966(10.0f);
        }
        break;
    case 2:
        if (!sub_08CA9()) {
            local_2 = sub_08966(10.0f);
        }
        break;
    case 3:
        if (!sub_08CA9()) {
            local_2 = sub_08966(10.0f);
        }
        break;
    case 4:
        if (!sub_08CA9()) {
            local_2 = sub_08966(10.0f);
        }
        break;
    case 5:
        if (!sub_08CA9()) {
            local_2 = sub_08966(10.0f);
        }
        break;
    case 6:
        if (!sub_08CA9()) {
            local_2 = sub_08BDD(10.0f);
        }
        break;
    case 7:
        if (!sub_08CA9()) {
            local_2 = sub_08BDD(10.0f);
        }
        break;
    }
    sub_08794(1 | HI);
    end;
}

event_23(arg0, arg1) {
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
        if (!sub_08CA9()) {
            local_2 = sub_08966(10.0f);
        }
        break;
    case 1:
        if (!sub_08CA9()) {
            local_2 = sub_08966(10.0f);
        }
        break;
    case 2:
        if (!sub_08CA9()) {
            local_2 = sub_08966(10.0f);
        }
        break;
    case 3:
        if (!sub_08CA9()) {
            local_2 = sub_08966(10.0f);
        }
        break;
    case 4:
        if (!sub_08CA9()) {
            local_2 = sub_08966(10.0f);
        }
        break;
    case 5:
        if (!sub_08CA9()) {
            local_2 = sub_08966(10.0f);
        }
        break;
    case 6:
        if (!sub_08CA9()) {
            local_2 = sub_08BDD(10.0f);
        }
        break;
    case 7:
        if (!sub_08CA9()) {
            local_2 = sub_08BDD(10.0f);
        }
        break;
    }
    sub_08794(1 | HI);
    end;
}

event_24(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.97f + RandomFloat() * 0.02f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 1029;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 1020;
    g_preferredDistance = 0;
    sub_0872E();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_08966(60.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_08966(20.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_08966(20.0f);
        break;
    case 3:
        if (!sub_08CA9()) {
            local_2 = sub_08966(10.0f);
        }
        break;
    case 4:
        if (!sub_08CA9()) {
            local_2 = sub_08966(10.0f);
        }
        break;
    case 5:
        if (!sub_08CA9()) {
            local_2 = sub_08966(10.0f);
        }
        break;
    case 6:
        if (!sub_08CA9()) {
            local_2 = sub_08BDD(10.0f);
        }
        break;
    case 7:
        if (!sub_08CA9()) {
            local_2 = sub_08BDD(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_08794(local_2);
    end;
}

event_25(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.96f + RandomFloat() * 0.03f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 1016;
    g_likedKind3 = 1030;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1018;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_08966(60.0f);
        break;
    case 1:
        local_2 = sub_08966(50.0f);
        break;
    case 2:
        local_2 = sub_08966(45.0f);
        break;
    case 3:
        if (!sub_08CA9()) {
            local_2 = sub_08966(45.0f);
        }
        break;
    case 4:
        if (!sub_08CA9()) {
            local_2 = sub_08966(30.0f);
        }
        break;
    case 5:
        if (!sub_08CA9()) {
            local_2 = sub_08966(30.0f);
        }
        break;
    case 6:
        if (!sub_08CA9()) {
            local_2 = sub_08966(20.0f);
        }
        break;
    case 7:
        if (!sub_08CA9()) {
            local_2 = sub_08966(20.0f);
        }
        break;
    }
    sub_08794(local_2);
    end;
}

event_26(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1004;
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
        local_2 = sub_08966(80.0f);
        break;
    case 1:
        g_preferredDistance = 10.0f;
        local_2 = sub_08966(180.0f);
        break;
    case 2:
        local_2 = sub_08966(60.0f);
        break;
    case 3:
        local_2 = sub_08BDD(1.0f);
        break;
    case 4:
        local_2 = sub_08BDD(10.0f);
        break;
    case 5:
        local_2 = sub_08BDD(10.0f);
        break;
    case 6:
        local_2 = sub_08BDD(45.0f);
        break;
    case 7:
        local_2 = sub_08BDD(180.0f);
        break;
    }
    sub_08794(local_2);
    end;
}

event_27(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.96f + RandomFloat() * 0.03f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 0;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1018;
    g_dislikedKind2 = 0;
    g_preferredDistance = 20.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 10 + 11);
        local_2 = sub_08966(45.0f);
        break;
    case 1:
        if (!sub_08CA9()) {
            local_2 = sub_08A5E(30.0f);
        }
        break;
    case 2:
        if (!sub_08CA9()) {
            local_2 = sub_08966(30.0f);
        }
        break;
    case 3:
        if (!sub_08CA9()) {
            local_2 = sub_08966(30.0f);
        }
        break;
    case 4:
        if (!sub_08CA9()) {
            local_2 = sub_08966(30.0f);
        }
        break;
    case 5:
        if (!sub_08CA9()) {
            local_2 = sub_08966(30.0f);
        }
        break;
    case 6:
        if (!sub_08CA9()) {
            local_2 = sub_08966(30.0f);
        }
        break;
    case 7:
        if (!sub_08CA9()) {
            local_2 = sub_08966(30.0f);
        }
        break;
    }
    sub_08794(local_2);
    end;
}

event_28(arg0, arg1) {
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
    sub_0872E();
    local_3 = ActivePlayerField00();
    if (local_3 >= 2) {
        if (PlayerScore(arg0) + 700 < g_bestHumanScore) {
            SetPlayerField88(arg0, 37817);
            sub_093B9(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 10 + 4);
        local_2 = sub_08966(90.0f);
        break;
    case 1:
        local_2 = sub_08966(60.0f);
        break;
    case 2:
        local_2 = sub_08966(45.0f);
        break;
    case 3:
        local_2 = sub_08966(30.0f);
        break;
    case 4:
        if (!sub_08CA9()) {
            local_2 = sub_08BDD(20.0f);
        }
        break;
    case 5:
        if (!sub_08CA9()) {
            local_2 = sub_08BDD(10.0f);
        }
        break;
    case 6:
        if (!sub_08CA9()) {
            local_2 = sub_08BDD(10.0f);
        }
        break;
    case 7:
        if (!sub_08CA9()) {
            local_2 = sub_08BDD(180.0f);
        }
        break;
    }
    sub_08794(local_2);
    end;
}

event_29(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 1016;
    g_likedKind3 = 1029;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1018;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 0;
    sub_0872E();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 10.0f;
        local_2 = sub_08966(180.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_08966(45.0f);
        break;
    case 2:
        if (!sub_08CA9()) {
            local_2 = sub_08966(30.0f);
        }
        break;
    case 3:
        if (!sub_08CA9()) {
            local_2 = sub_08966(30.0f);
        }
        break;
    case 4:
        if (!sub_08CA9()) {
            local_2 = sub_08966(20.0f);
        }
        break;
    case 5:
        if (!sub_08CA9()) {
            local_2 = sub_08966(10.0f);
        }
        break;
    case 6:
        if (!sub_08CA9()) {
            local_2 = sub_08966(10.0f);
        }
        break;
    case 7:
        if (!sub_08CA9()) {
            local_2 = sub_08966(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_08794(local_2);
    end;
}

event_30(arg0, arg1) {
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
        local_2 = sub_08966(45.0f);
        break;
    case 1:
        local_2 = sub_08966(45.0f);
        break;
    case 2:
        local_2 = sub_08966(45.0f);
        break;
    case 3:
        if (!sub_08CA9()) {
            local_2 = sub_08BDD(20.0f);
        }
        break;
    case 4:
        if (!sub_08CA9()) {
            local_2 = sub_08BDD(10.0f);
        }
        break;
    case 5:
        if (!sub_08CA9()) {
            local_2 = sub_08BDD(10.0f);
        }
        break;
    case 6:
        if (!sub_08CA9()) {
            local_2 = sub_08BDD(10.0f);
        }
        break;
    case 7:
        if (!sub_08CA9()) {
            local_2 = sub_08BDD(180.0f);
        }
        break;
    }
    sub_08794(local_2);
    end;
}

event_31(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.96f + RandomFloat() * 0.03f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1016;
    g_likedKind2 = 1029;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1018;
    g_dislikedKind2 = 1027;
    g_preferredDistance = 0;
    sub_0872E();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_08966(45.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_08966(40.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_08966(30.0f);
        break;
    case 3:
        g_preferredDistance = 0;
        local_2 = sub_08966(30.0f);
        break;
    case 4:
        if (!sub_08CA9()) {
            local_2 = sub_08966(20.0f);
        }
        break;
    case 5:
        if (!sub_08CA9()) {
            local_2 = sub_08966(20.0f);
        }
        break;
    case 6:
        if (!sub_08CA9()) {
            local_2 = sub_08966(15.0f);
        }
        break;
    case 7:
        if (!sub_08CA9()) {
            local_2 = sub_08966(15.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_08794(local_2);
    end;
}

event_32(arg0, arg1) {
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
    g_dislikedKind2 = 1018;
    g_preferredDistance = 20.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08966(160.0f);
        break;
    case 1:
        local_2 = sub_08966(30.0f);
        break;
    case 2:
        g_preferredDistance = 10.0f;
        local_2 = sub_08966(45.0f);
        break;
    case 3:
        local_2 = sub_08966(10.0f);
        break;
    case 4:
        if (!sub_08CA9()) {
            local_2 = sub_08BDD(10.0f);
        }
        break;
    case 5:
        if (!sub_08CA9()) {
            local_2 = sub_08BDD(10.0f);
        }
        break;
    case 6:
        if (!sub_08CA9()) {
            local_2 = sub_08BDD(10.0f);
        }
        break;
    case 7:
        if (!sub_08CA9()) {
            local_2 = sub_08BDD(180.0f);
        }
        break;
    }
    sub_08794(local_2);
    end;
}

event_33(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1004;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1018;
    g_dislikedKind2 = 0;
    g_preferredDistance = 20.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 20.0f;
        local_2 = sub_08966(60.0f);
        break;
    case 1:
        g_preferredDistance = 14.0f;
        local_2 = sub_08966(120.0f);
        break;
    case 2:
        if (!sub_08CA9()) {
            local_2 = sub_08966(30.0f);
        }
        break;
    case 3:
        local_2 = sub_08966(10.0f);
        break;
    case 4:
        local_2 = sub_08966(10.0f);
        break;
    case 5:
        if (!sub_08CA9()) {
            local_2 = sub_08966(30.0f);
        }
        break;
    case 6:
        if (!sub_08CA9()) {
            local_2 = sub_08966(30.0f);
        }
        break;
    case 7:
        if (!sub_08CA9()) {
            local_2 = sub_08966(30.0f);
        }
        break;
    }
    sub_08794(local_2);
    end;
}

event_34(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1016;
    g_likedKind2 = 1027;
    g_likedKind3 = 1029;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1018;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 0;
    sub_0872E();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_08966(90.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_08966(90.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_08966(90.0f);
        break;
    case 3:
        g_preferredDistance = 0;
        local_2 = sub_08966(45.0f);
        break;
    case 4:
        if (!sub_08CA9()) {
            local_2 = sub_08966(30.0f);
        }
        break;
    case 5:
        if (!sub_08CA9()) {
            local_2 = sub_08966(15.0f);
        }
        break;
    case 6:
        if (!sub_08CA9()) {
            local_2 = sub_08966(15.0f);
        }
        break;
    case 7:
        if (!sub_08CA9()) {
            local_2 = sub_08966(15.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_08794(local_2);
    end;
}

event_35(arg0, arg1) {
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
        local_2 = sub_08966(180.0f);
        break;
    case 1:
        local_2 = sub_08966(180.0f);
        break;
    case 2:
        local_2 = sub_08966(180.0f);
        break;
    case 3:
        if (!sub_08CA9()) {
            local_2 = sub_08BDD(20.0f);
        }
        break;
    case 4:
        if (!sub_08CA9()) {
            local_2 = sub_08BDD(10.0f);
        }
        break;
    case 5:
        if (!sub_08CA9()) {
            local_2 = sub_08BDD(10.0f);
        }
        break;
    case 6:
        if (!sub_08CA9()) {
            local_2 = sub_08BDD(10.0f);
        }
        break;
    case 7:
        if (!sub_08CA9()) {
            local_2 = sub_08BDD(180.0f);
        }
        break;
    }
    sub_08794(local_2);
    end;
}

event_36(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.96f + RandomFloat() * 0.03f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 1016;
    g_likedKind3 = 1030;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1018;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 10.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_08966(200.0f);
        break;
    case 1:
        local_2 = sub_08966(50.0f);
        break;
    case 2:
        local_2 = sub_08966(150.0f);
        break;
    case 3:
        if (!sub_08CA9()) {
            local_2 = sub_08966(45.0f);
        }
        break;
    case 4:
        if (!sub_08CA9()) {
            local_2 = sub_08966(30.0f);
        }
        break;
    case 5:
        if (!sub_08CA9()) {
            local_2 = sub_08966(30.0f);
        }
        break;
    case 6:
        if (!sub_08CA9()) {
            local_2 = sub_08966(20.0f);
        }
        break;
    case 7:
        if (!sub_08CA9()) {
            local_2 = sub_08966(20.0f);
        }
        break;
    }
    sub_08794(local_2);
    end;
}

event_37(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.88f + RandomFloat() * 0.11f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 1016;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 1029;
    g_preferredDistance = 0;
    sub_0872E();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_08966(30.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_08966(30.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_08966(30.0f);
        break;
    case 3:
        g_preferredDistance = 0;
        local_2 = sub_08966(30.0f);
        break;
    case 4:
        local_2 = sub_08966(10.0f);
        break;
    case 5:
        if (!sub_08CA9()) {
            local_2 = sub_08966(10.0f);
        }
        break;
    case 6:
        if (!sub_08CA9()) {
            local_2 = sub_08BDD(10.0f);
        }
        break;
    case 7:
        if (!sub_08CA9()) {
            local_2 = sub_08BDD(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_08794(local_2);
    end;
}

event_38(arg0, arg1) {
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
        local_2 = sub_08966(180.0f);
        break;
    case 1:
        local_2 = sub_08966(180.0f);
        break;
    case 2:
        local_2 = sub_08966(180.0f);
        break;
    case 3:
        if (!sub_08CA9()) {
            local_2 = sub_08BDD(20.0f);
        }
        break;
    case 4:
        if (!sub_08CA9()) {
            local_2 = sub_08BDD(10.0f);
        }
        break;
    case 5:
        if (!sub_08CA9()) {
            local_2 = sub_08BDD(10.0f);
        }
        break;
    case 6:
        if (!sub_08CA9()) {
            local_2 = sub_08BDD(10.0f);
        }
        break;
    case 7:
        if (!sub_08CA9()) {
            local_2 = sub_08BDD(180.0f);
        }
        break;
    }
    sub_08794(local_2);
    end;
}

event_39(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.96f + RandomFloat() * 0.03f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 1016;
    g_likedKind3 = 1030;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1018;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_08966(60.0f);
        break;
    case 1:
        local_2 = sub_08966(50.0f);
        break;
    case 2:
        local_2 = sub_08966(45.0f);
        break;
    case 3:
        local_2 = sub_08966(10.0f);
        break;
    case 4:
        if (!sub_08CA9()) {
            local_2 = sub_08966(30.0f);
        }
        break;
    case 5:
        if (!sub_08CA9()) {
            local_2 = sub_08966(30.0f);
        }
        break;
    case 6:
        if (!sub_08CA9()) {
            local_2 = sub_08966(20.0f);
        }
        break;
    case 7:
        if (!sub_08CA9()) {
            local_2 = sub_08966(20.0f);
        }
        break;
    }
    sub_08794(local_2);
    end;
}

event_40(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.95f + RandomFloat() * 0.04f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 0;
    g_likedKind2 = 1000;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1018;
    g_dislikedKind2 = 0;
    g_preferredDistance = 20.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 10 + 5);
        local_2 = sub_08966(45.0f);
        break;
    case 1:
        if (!sub_08CA9()) {
            local_2 = sub_08A5E(30.0f);
        }
        break;
    case 2:
        local_2 = sub_08966(10.0f);
        break;
    case 3:
        local_2 = sub_08966(10.0f);
        break;
    case 4:
        if (!sub_08CA9()) {
            local_2 = sub_08966(30.0f);
        }
        break;
    case 5:
        if (!sub_08CA9()) {
            local_2 = sub_08966(30.0f);
        }
        break;
    case 6:
        if (!sub_08CA9()) {
            local_2 = sub_08966(30.0f);
        }
        break;
    case 7:
        if (!sub_08CA9()) {
            local_2 = sub_08966(30.0f);
        }
        break;
    }
    sub_08794(local_2);
    end;
}

event_41(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 1029;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1028;
    g_preferredDistance = 0;
    sub_0872E();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_08966(30.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_08966(45.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_08966(45.0f);
        break;
    case 3:
        g_preferredDistance = 0;
        local_2 = sub_08966(10.0f);
        break;
    case 4:
        if (!sub_08CA9()) {
            local_2 = sub_08966(10.0f);
        }
        break;
    case 5:
        if (!sub_08CA9()) {
            local_2 = sub_08966(10.0f);
        }
        break;
    case 6:
        if (!sub_08CA9()) {
            local_2 = sub_08966(10.0f);
        }
        break;
    case 7:
        if (!sub_08CA9()) {
            local_2 = sub_08966(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_08794(local_2);
    end;
}

event_42(arg0, arg1) {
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
        local_2 = sub_08966(180.0f);
        break;
    case 1:
        local_2 = sub_08966(180.0f);
        break;
    case 2:
        local_2 = sub_08966(180.0f);
        break;
    case 3:
        if (!sub_08CA9()) {
            local_2 = sub_08BDD(20.0f);
        }
        break;
    case 4:
        if (!sub_08CA9()) {
            local_2 = sub_08BDD(10.0f);
        }
        break;
    case 5:
        if (!sub_08CA9()) {
            local_2 = sub_08BDD(10.0f);
        }
        break;
    case 6:
        if (!sub_08CA9()) {
            local_2 = sub_08BDD(10.0f);
        }
        break;
    case 7:
        if (!sub_08CA9()) {
            local_2 = sub_08BDD(180.0f);
        }
        break;
    }
    sub_08794(local_2);
    end;
}

sub_0B087() {
    var local_2, local_3, local_4, local_5, local_6, local_7;
    local_4 = PlayerCount();
    local_6 = AimZone();
    local_7 = StartZone();
    if (local_7 == 1 && local_6 == 2) {
        g_aimPointTable = 72;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case 0:
                    local_5 = 39231;
                    break;
                case 1:
                    local_5 = 38879;
                    break;
                case 2:
                    local_5 = 38506;
                    break;
                case 3:
                    local_5 = 38506;
                    break;
                case 4:
                    local_5 = 38879;
                    break;
                case 5:
                    local_5 = 38879;
                    break;
                case 6:
                    local_5 = 38506;
                    break;
                case 7:
                    local_5 = 38506;
                    break;
                case 8:
                    local_5 = 38879;
                    break;
                case 9:
                    local_5 = 38879;
                    break;
                case 10:
                    local_5 = 38506;
                    break;
                case 11:
                    local_5 = 38506;
                    break;
                case 12:
                    local_5 = 38879;
                    break;
                case 13:
                    local_5 = 38506;
                    break;
                case 14:
                    local_5 = 39231;
                    break;
                case 15:
                    local_5 = 38879;
                    break;
                case 16:
                    local_5 = 38879;
                    break;
                case 17:
                    local_5 = 39231;
                    break;
                case 18:
                    local_5 = 38879;
                    break;
                case 19:
                    local_5 = 38506;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 1 && local_6 == 3) {
        g_aimPointTable = 73;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case 0:
                    local_5 = 38879;
                    break;
                case 1:
                    local_5 = 38879;
                    break;
                case 2:
                    local_5 = 39535;
                    break;
                case 3:
                    local_5 = 39535;
                    break;
                case 4:
                    local_5 = 38879;
                    break;
                case 5:
                    local_5 = 38879;
                    break;
                case 6:
                    local_5 = 40288;
                    break;
                case 7:
                    local_5 = 39535;
                    break;
                case 8:
                    local_5 = 40288;
                    break;
                case 9:
                    local_5 = 39535;
                    break;
                case 10:
                    local_5 = 38879;
                    break;
                case 11:
                    local_5 = 38879;
                    break;
                case 12:
                    local_5 = 40288;
                    break;
                case 13:
                    local_5 = 40288;
                    break;
                case 14:
                    local_5 = 39535;
                    break;
                case 15:
                    local_5 = 39535;
                    break;
                case 16:
                    local_5 = 38879;
                    break;
                case 17:
                    local_5 = 40288;
                    break;
                case 18:
                    local_5 = 38879;
                    break;
                case 19:
                    local_5 = 40288;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 2 && local_6 == 1) {
        g_aimPointTable = 74;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case 0:
                    local_5 = 41382;
                    break;
                case 1:
                    local_5 = 38879;
                    break;
                case 2:
                    local_5 = 41714;
                    break;
                case 3:
                    local_5 = 41714;
                    break;
                case 4:
                    local_5 = 38879;
                    break;
                case 5:
                    local_5 = 38879;
                    break;
                case 6:
                    local_5 = 41714;
                    break;
                case 7:
                    local_5 = 41714;
                    break;
                case 8:
                    local_5 = 38879;
                    break;
                case 9:
                    local_5 = 38879;
                    break;
                case 10:
                    local_5 = 41714;
                    break;
                case 11:
                    local_5 = 41714;
                    break;
                case 12:
                    local_5 = 38879;
                    break;
                case 13:
                    local_5 = 41382;
                    break;
                case 14:
                    local_5 = 41714;
                    break;
                case 15:
                    local_5 = 41714;
                    break;
                case 16:
                    local_5 = 38879;
                    break;
                case 17:
                    local_5 = 41382;
                    break;
                case 18:
                    local_5 = 38879;
                    break;
                case 19:
                    local_5 = 41382;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 2 && local_6 == 3) {
        g_aimPointTable = 75;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case 0:
                    local_5 = 42756;
                    break;
                case 1:
                    local_5 = 42756;
                    break;
                case 2:
                    local_5 = 39535;
                    break;
                case 3:
                    local_5 = 39535;
                    break;
                case 4:
                    local_5 = 42756;
                    break;
                case 5:
                    local_5 = 42756;
                    break;
                case 6:
                    local_5 = 42052;
                    break;
                case 7:
                    local_5 = 39535;
                    break;
                case 8:
                    local_5 = 42756;
                    break;
                case 9:
                    local_5 = 39535;
                    break;
                case 10:
                    local_5 = 42052;
                    break;
                case 11:
                    local_5 = 42756;
                    break;
                case 12:
                    local_5 = 42052;
                    break;
                case 13:
                    local_5 = 42052;
                    break;
                case 14:
                    local_5 = 39535;
                    break;
                case 15:
                    local_5 = 39535;
                    break;
                case 16:
                    local_5 = 42756;
                    break;
                case 17:
                    local_5 = 42052;
                    break;
                case 18:
                    local_5 = 42756;
                    break;
                case 19:
                    local_5 = 39535;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 3 && local_6 == 1) {
        g_aimPointTable = 76;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case 0:
                    local_5 = 43790;
                    break;
                case 1:
                    local_5 = 43790;
                    break;
                case 2:
                    local_5 = 44135;
                    break;
                case 3:
                    local_5 = 43094;
                    break;
                case 4:
                    local_5 = 44135;
                    break;
                case 5:
                    local_5 = 43094;
                    break;
                case 6:
                    local_5 = 43790;
                    break;
                case 7:
                    local_5 = 43790;
                    break;
                case 8:
                    local_5 = 44135;
                    break;
                case 9:
                    local_5 = 43094;
                    break;
                case 10:
                    local_5 = 44135;
                    break;
                case 11:
                    local_5 = 43094;
                    break;
                case 12:
                    local_5 = 43790;
                    break;
                case 13:
                    local_5 = 44135;
                    break;
                case 14:
                    local_5 = 44135;
                    break;
                case 15:
                    local_5 = 43094;
                    break;
                case 16:
                    local_5 = 43790;
                    break;
                case 17:
                    local_5 = 44135;
                    break;
                case 18:
                    local_5 = 43790;
                    break;
                case 19:
                    local_5 = 44135;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    } else {
        g_aimPointTable = 77;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case 0:
                    local_5 = 38879;
                    break;
                case 1:
                    local_5 = 38879;
                    break;
                case 2:
                    local_5 = 39535;
                    break;
                case 3:
                    local_5 = 44488;
                    break;
                case 4:
                    local_5 = 39535;
                    break;
                case 5:
                    local_5 = 38879;
                    break;
                case 6:
                    local_5 = 39535;
                    break;
                case 7:
                    local_5 = 44488;
                    break;
                case 8:
                    local_5 = 38879;
                    break;
                case 9:
                    local_5 = 44488;
                    break;
                case 10:
                    local_5 = 38879;
                    break;
                case 11:
                    local_5 = 39535;
                    break;
                case 12:
                    local_5 = 44488;
                    break;
                case 13:
                    local_5 = 39535;
                    break;
                case 14:
                    local_5 = 44488;
                    break;
                case 15:
                    local_5 = 44488;
                    break;
                case 16:
                    local_5 = 38879;
                    break;
                case 17:
                    local_5 = 39535;
                    break;
                case 18:
                    local_5 = 38879;
                    break;
                case 19:
                    local_5 = 39535;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    }
    return;
}
