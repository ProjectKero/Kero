// ice1.db: 33 events, 37 subroutines (tools/kerovm_decompile.py)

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

sub_017A0(arg0, arg1, arg2, arg3, arg4, arg5, arg6) {
    StartSceneViewDuel(arg0, arg1, arg2, arg3, arg4, arg5, arg6, 1);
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
            sub_05557();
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
        SetActorPos(local_3, 11.12f, 2.5f, 5.485f);
        if (local_4) {
            SetActorPos(local_4, 11.12f, 2.5f, 5.485f);
        }
        if (local_5) {
            SetActorPos(local_5, 11.12f, 2.5f, 5.485f);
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
        SetActorPos(local_3, 59.42f, 1.0f, 12.21f);
        if (local_4) {
            SetActorPos(local_4, 59.42f, 1.0f, 12.21f);
        }
        if (local_5) {
            SetActorPos(local_5, 59.42f, 1.0f, 12.21f);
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
        SetActorPos(local_3, 6.7f, 3.0f, 43.23f);
        if (local_4) {
            SetActorPos(local_4, 6.7f, 3.0f, 43.23f);
        }
        if (local_5) {
            SetActorPos(local_5, 6.7f, 3.0f, 43.23f);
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

sub_05557() {
    var local_2, local_3, local_5, local_6, local_7, local_8, local_9, local_10, local_11, local_12, local_13, local_14, local_15, local_16, local_17, local_18;
    sub_053F1();
    local_10 = ActivePlayerCharacter();
    local_2 = ActivePlayerField00();
    local_3 = AimZone();
    local_5 = 0;
    local_6 = 0;
    local_7 = 0;
    local_12 = GetActivePlayer();
    local_10 = ActivePlayerCharacter();
    local_14 = ActivePlayerGimmick1();
    local_15 = ActivePlayerGimmick2();
    local_18 = PlayerCharacterKind(local_12);
    local_11 = PlayerScore(local_12);
    local_8 = ActivePlayerField00();
    if (local_8 == 0) {
        local_17 = 8;
    } else {
        local_13 = PlayerCount();
        while (local_5 < local_13) {
            if (local_5 != local_12) {
                if (PlayerFinished(local_5)) {
                    local_16 = PlayerScore(local_5);
                    if (local_11 < local_16) {
                        local_6 = 1;
                    } else if (local_11 == local_16 && local_6 != 1) {
                        local_6 = 2;
                    }
                } else {
                    local_7 += 1;
                }
            }
            local_5 += 1;
        }
        if (local_13 - 1 == local_7) {
            local_17 = 9;
        } else if (local_6 == 2) {
            local_17 = 9;
        } else if (local_6 == 1) {
            if (local_18 == 0 || local_18 == 13 || local_18 == 14) {
                local_17 = 11;
            } else {
                local_17 = 10;
            }
        } else if (local_6 == 0) {
            local_17 = 7;
        }
    }
    ClearActorFlags(local_10, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    if (local_14) {
        ClearActorFlags(local_14, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    }
    if (local_15) {
        ClearActorFlags(local_15, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    }
    ActivateView(1);
    SetCameraMode(4);
    switch (local_3) {
    case 1:
        AxisAngleToSceneRotation(0.652f, -0.748f, -0.117f, 0.259f);
        SetVecXYZ(10.42f, 3.15f, 2.39f);
        FaceToward(local_10, 10.42f, 3.15f, 2.39f);
        if (local_14) {
            FaceToward(local_14, 10.42f, 3.15f, 2.39f);
        }
        if (local_15) {
            FaceToward(local_15, 10.42f, 3.15f, 2.39f);
        }
        break;
    case 2:
        AxisAngleToSceneRotation(0.022f, 0.999f, 0.017f, 1.307f);
        SetVecXYZ(62.55f, 1.91f, 11.39f);
        FaceToward(local_10, 62.55f, 1.91f, 11.39f);
        if (local_14) {
            FaceToward(local_14, 62.55f, 1.91f, 11.39f);
        }
        if (local_15) {
            FaceToward(local_15, 62.55f, 1.91f, 11.39f);
        }
        break;
    case 3:
        AxisAngleToSceneRotation(0.034f, 0.997f, -0.067f, 3.718f);
        SetVecXYZ(5.08f, 3.77f, 45.47f);
        FaceToward(local_10, 5.08f, 3.77f, 45.47f);
        if (local_14) {
            FaceToward(local_14, 5.08f, 3.77f, 45.47f);
        }
        if (local_15) {
            FaceToward(local_15, 5.08f, 3.77f, 45.47f);
        }
        break;
    }
    SetActorSubtype(local_10, 7);
    SetActorExtraDataFlagBit0x40000000(local_10, local_17);
    if (local_14) {
        SetActorSubtype(local_14, 7);
        SetActorExtraDataFlagBit0x40000000(local_14, local_17);
    }
    if (local_15) {
        SetActorSubtype(local_15, 7);
        SetActorExtraDataFlagBit0x40000000(local_15, local_17);
    }
    if (local_18 == 18) {
        SetActorAnimChannelNodeFlag(local_10, 5, 0);
    } else if (local_18 == 19) {
        SetActorAnimChannelNodeFlag(local_10, 6, 0);
    }
    local_9 = 0;
    if (local_17 == 8) {
        switch (local_18) {
        case 0:
            StartScript(12931, local_10, local_9);
            break;
        case 1:
            StartScript(14015, local_10, local_9);
            break;
        case 2:
            StartScript(15400, local_10, local_9);
            break;
        case 3:
            StartScript(13209, local_10, local_9);
            break;
        case 4:
            StartScript(13612, local_10, local_9);
            break;
        case 7:
            StartScript(14334, local_10, local_9);
            break;
        case 8:
            StartScript(14541, local_10, local_9);
            break;
        case 5:
            StartScript(14748, local_10, local_9);
            break;
        case 6:
            StartScript(15074, local_10, local_9);
            break;
        case 9:
            StartScript(15614, local_10, local_9);
            break;
        case 10:
            StartScript(15838, local_10, local_9);
            if (local_14) {
                StartScript(16074, local_14, 0);
            }
            if (local_15) {
                StartScript(16074, local_15, 0);
            }
            break;
        case 15:
            StartSfx(local_9 + 126, 100);
            break;
        case 16:
            StartSfx(local_9 + 126, 100);
            break;
        case 11:
            PlayUISound(local_9 + 115);
            break;
        case 12:
            PlayUISound(local_9 + 115);
            break;
        case 13:
            PlayUISound(local_9 + 104);
            break;
        case 14:
            PlayUISound(local_9 + 104);
            break;
        case 17:
            StartScript(16258, local_10, local_9);
            break;
        case 18:
            StartScript(16549, local_10, local_9);
            break;
        case 19:
            StartScript(16721, local_10, local_9);
            break;
        }
    } else if (local_17 == 7) {
        switch (local_18) {
        case 0:
            StartScript(12988, local_10, local_9);
            break;
        case 1:
            StartScript(14114, local_10, local_9);
            break;
        case 2:
            StartScript(15485, local_10, local_9);
            break;
        case 3:
            StartScript(13350, local_10, local_9);
            break;
        case 4:
            StartScript(13753, local_10, local_9);
            break;
        case 7:
            StartScript(14391, local_10, local_9);
            break;
        case 8:
            StartScript(14598, local_10, local_9);
            break;
        case 5:
            StartScript(14847, local_10, local_9);
            break;
        case 6:
            StartScript(15173, local_10, local_9);
            break;
        case 9:
            StartScript(15671, local_10, local_9);
            break;
        case 10:
            StartScript(15898, local_10, local_9);
            if (local_14) {
                StartScript(16121, local_14, 0);
            }
            if (local_15) {
                StartScript(16121, local_15, 0);
            }
            break;
        case 15:
            StartSfx(local_9 + 127, 100);
            break;
        case 16:
            StartSfx(local_9 + 127, 100);
            break;
        case 11:
            PlayUISound(local_9 + 116);
            break;
        case 12:
            PlayUISound(local_9 + 116);
            break;
        case 13:
            PlayUISound(local_9 + 105);
            break;
        case 14:
            PlayUISound(local_9 + 105);
            break;
        case 17:
            StartScript(16357, local_10, local_9);
            break;
        case 18:
            StartScript(16592, local_10, local_9);
            break;
        case 19:
            StartScript(16785, local_10, local_9);
            break;
        }
    } else if (local_17 == 9) {
        switch (local_18) {
        case 0:
            StartScript(13066, local_10, local_9);
            break;
        case 1:
            StartScript(14171, local_10, local_9);
            break;
        case 2:
            StartScript(15500, local_10, local_9);
            break;
        case 3:
            StartScript(13491, local_10, local_9);
            break;
        case 4:
            StartScript(13894, local_10, local_9);
            break;
        case 7:
            StartScript(14448, local_10, local_9);
            break;
        case 8:
            StartScript(14655, local_10, local_9);
            break;
        case 5:
            StartScript(14925, local_10, local_9);
            break;
        case 6:
            StartScript(15251, local_10, local_9);
            break;
        case 9:
            StartScript(15728, local_10, local_9);
            break;
        case 10:
            StartScript(15958, local_10, local_9);
            if (local_14) {
                StartScript(16168, local_14, 0);
            }
            if (local_15) {
                StartScript(16168, local_15, 0);
            }
            break;
        case 15:
            StartSfx(local_9 + 128, 100);
            break;
        case 16:
            StartSfx(local_9 + 128, 100);
            break;
        case 11:
            PlayUISound(local_9 + 120);
            break;
        case 12:
            PlayUISound(local_9 + 120);
            break;
        case 13:
            PlayUISound(local_9 + 106);
            break;
        case 14:
            PlayUISound(local_9 + 106);
            break;
        case 17:
            StartScript(16414, local_10, local_9);
            break;
        case 18:
            StartScript(16635, local_10, local_9);
            break;
        case 19:
            StartScript(16828, local_10, local_9);
            break;
        }
    } else if (local_17 == 10) {
        switch (local_18) {
        case 0:
            StartScript(13123, local_10, local_9);
            break;
        case 1:
            StartScript(14270, local_10, local_9);
            break;
        case 2:
            StartScript(15557, local_10, local_9);
            break;
        case 3:
            StartScript(13548, local_10, local_9);
            break;
        case 4:
            StartScript(13951, local_10, local_9);
            break;
        case 7:
            StartScript(14505, local_10, local_9);
            break;
        case 8:
            StartScript(14712, local_10, local_9);
            break;
        case 5:
            StartScript(14996, local_10, local_9);
            break;
        case 6:
            StartScript(15322, local_10, local_9);
            break;
        case 9:
            StartScript(15785, local_10, local_9);
            break;
        case 10:
            StartScript(16018, local_10, local_9);
            if (local_14) {
                StartScript(16215, local_14, 0);
            }
            if (local_15) {
                StartScript(16215, local_15, 0);
            }
            break;
        case 15:
            StartSfx(local_9 + 129, 100);
            break;
        case 16:
            StartSfx(local_9 + 129, 100);
            break;
        case 11:
            PlayUISound(local_9 + 117);
            break;
        case 12:
            PlayUISound(local_9 + 117);
            break;
        case 13:
            PlayUISound(local_9 + 107);
            break;
        case 14:
            PlayUISound(local_9 + 107);
            break;
        case 17:
            StartScript(16471, local_10, local_9);
            break;
        case 18:
            StartScript(16678, local_10, local_9);
            break;
        case 19:
            StartScript(16871, local_10, local_9);
            break;
        }
    } else {
        switch (local_18) {
        case 0:
            StartScript(13166, local_10, local_9);
            break;
        case 13:
            PlayUISound(local_9 + 108);
            break;
        case 14:
            PlayUISound(local_9 + 108);
            break;
        }
    }
    while (!(GetActorExtraDataField(local_10) & 0x80000000)) {
        Wait(1);
    }
    Wait(20);
    ForwardVoidCallToRecordPlayerTurn();
    Wait(2);
    SetActorSubtype(local_10, 1);
    if (local_14) {
        SetActorSubtype(local_14, 1);
    }
    if (local_15) {
        SetActorSubtype(local_15, 1);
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

event_7(arg0, arg1) {
    HitSnake(GetActor(149));
    end;
}

event_8(arg0, arg1) {
    HitSnake(GetActor(150));
    end;
}

event_9(arg0, arg1) {
    HitSnake(GetActor(151));
    end;
}

event_10(arg0, arg1) {
    HitSnake(GetActor(152));
    end;
}

event_11(arg0, arg1) {
    HitSnake(GetActor(154));
    end;
}

event_12(arg0, arg1) {
    var local_4, local_5;
    if (CheckMusicEnabled()) {
        DispatchOneArgByFlag1(2, 1);
    }
    SetLevelDataField0x85F8(68);
    sub_02284();
    SetSkyDomePosition(25.0f, -5.0f, 20.0f);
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
    sub_0991C();
    ForwardVoidCallToResetSpawnParamRecordCluster();
    TwoValuesSwitch1(0, 0, 1.5f);
    TwoValuesSwitch1(0, 1, 1.1562f);
    TwoValuesSwitch1(0, 2, 0.812475f);
    TwoValuesSwitch1(0, 3, 0.46875f);
    InitActorCode1F(GetActor(76), 50);
    LookupToSetCurrentActorContext(76);
    NotifyActorSoundEvent(77);
    NotifyActorSoundEvent(78);
    NotifyActorSoundEvent(79);
    NotifyActorSoundEvent(82);
    NotifyActorSoundEvent(83);
    NotifyActorSoundEvent(84);
    NotifyActorSoundEvent(85);
    NotifyActorSoundEvent(86);
    NotifyActorSoundEvent(87);
    NotifyActorSoundEvent(88);
    NotifyActorSoundEvent(89);
    NotifyActorSoundEvent(90);
    NotifyActorSoundEvent(91);
    NotifyActorSoundEvent(92);
    NotifyActorSoundEvent(93);
    NotifyActorSoundEvent(94);
    NotifyActorSoundEvent(100);
    InitActorCollisionShapeAndLevelExitCallback(51, 1.5f + 0.05f, 3.8f);
    InitActorCollisionShapeAndLevelExitCallback(52, 1.5f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(53, 1.5f + 0.05f, 6.3f);
    InitActorCollisionShapeAndLevelExitCallback(55, 1.5f + 0.05f, 4.5f);
    InitActorCode1F(GetActor(56), 50);
    InitActorCode1F(GetActor(57), 50);
    InitActorCode1F(GetActor(58), 50);
    InitActorCode1F(GetActor(59), 50);
    InitActorCode1F(GetActor(60), 50);
    InitActorCode1F(GetActor(61), 50);
    InitActorCode1F(GetActor(62), 50);
    InitActorCode1F(GetActor(63), 50);
    InitActorCode1F(GetActor(64), 50);
    InitActorCode1F(GetActor(65), 50);
    InitActorCode1F(GetActor(66), 50);
    InitActorCode1F(GetActor(67), 50);
    InitActorCode1F(GetActor(68), 50);
    InitActorCode1F(GetActor(69), 50);
    InitActorCode1F(GetActor(70), 50);
    InitActorCode1F(GetActor(71), 50);
    InitActorCode1F(GetActor(72), 50);
    InitActorCode1F(GetActor(73), 50);
    InitActorCode1F(GetActor(74), 50);
    InitActorCode1F(GetActor(75), 50);
    InitActorCode1F(GetActor(95), 50);
    InitActorCode1F(GetActor(96), 50);
    InitActorCode1F(GetActor(97), 50);
    InitActorCode1F(GetActor(98), 50);
    InitActorCode1F(GetActor(99), 50);
    InitActorCode1F(GetActor(104), 50);
    InitActorCode1F(GetActor(105), 50);
    InitActorCode1F(GetActor(106), 50);
    InitActorCode1F(GetActor(107), 50);
    InitActorCode1F(GetActor(108), 50);
    InitActorCode1F(GetActor(109), 50);
    InitActorCode1F(GetActor(110), 50);
    InitActorCode1F(GetActor(111), 50);
    InitActorCode1F(GetActor(112), 50);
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
    InitActorCode1F(GetActor(163), 50);
    InitActorCode1F(GetActor(164), 10);
    InitActorCode1F(GetActor(165), 10);
    InitActorCode1F(GetActor(166), 10);
    InitActorCode1F(GetActor(167), 10);
    InitActorCode1F(GetActor(101), 100);
    InitActorCode1F(GetActor(102), 100);
    InitActorCode1F(GetActor(103), 100);
    SetActorFlags(GetActor(101), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(102), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(103), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    local_4 = AimZone();
    local_5 = StartZone();
    if (local_4 == 1 && local_5 == 2 || local_4 == 2 && local_5 == 1) {
        ClearActorFlags(GetActor(103), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    } else if (local_4 == 1 && local_5 == 3 || local_4 == 3 && local_5 == 1) {
        ClearActorFlags(GetActor(102), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    } else if (local_4 == 2 && local_5 == 3 || local_4 == 3 && local_5 == 2) {
        ClearActorFlags(GetActor(101), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    }
    sub_011D4(135);
    InitFly(136, 0, 0);
    sub_011D4(137);
    sub_011D4(138);
    sub_011D4(139);
    sub_011D4(168);
    sub_011D4(169);
    sub_011D4(170);
    sub_031A2();
    SpawnGimmickModels();
    InitMysterySpace(140, 172, 1.0f);
    InitMysterySpace(141, 173, 1.0f);
    InitMysterySpace(142, 174, 1.0f);
    InitMysterySpace(143, 175, 2.0f);
    InitMysterySpace(171, 176, 1.0f);
    InitMysterySpace(178, 177, 1.0f);
    sub_0073E();
    sub_0167D(GetActor(140));
    sub_0167D(GetActor(141));
    sub_0167D(GetActor(142));
    sub_0167D(GetActor(143));
    sub_0167D(GetActor(171));
    sub_0167D(GetActor(178));
    SetActorFlags(GetActor(162), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(144), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(145), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(146), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(148), ACTOR_FLAG_TRIGGER_STANDING);
    InitSnake(GetActor(156), GetActor(149), 26213, 8.7f, 10.2f);
    InitSnake(GetActor(157), GetActor(150), 26213, 19.0f, 26.5f);
    InitSnake(GetActor(158), GetActor(151), 26213, 8.0f, 41.0f);
    InitSnake(GetActor(159), GetActor(152), 26213, 34.0f, 31.5f);
    InitSnake(GetActor(161), GetActor(154), 26213, 57.0f, 13.0f);
    end;
}

sub_07095() {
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

sub_070FB(arg0) {
    var local_2, local_3, local_4;
    if (arg0 >= 0) {
        SetCpuAimPoint(arg0);
        local_2 = ReadSearchTableWord(arg0, 0);
        local_3 = ReadSearchTableWord(arg0, 1);
        local_4 = ReadSearchTableWord(arg0, 2);
        AimAt(local_2, local_3, local_4);
        sub_07766();
    } else {
        AimAtAimTarget();
        SetCpuAimPoint(-1);
        sub_07C9E();
    }
    EndCpuAim();
    return;
}

sub_07166(arg0) {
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

sub_071B9(arg0) {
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

sub_07283(arg0) {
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

sub_072CD(arg0) {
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
                if (!(!sub_07166(local_7))) {
                    local_6 = AimDistanceXZ();
                    if (local_5 >= local_6 && sub_07696()) {
                        local_7 = sub_07283(local_6) + sub_071B9(local_7);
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

sub_073C5(arg0) {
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
                    if (sub_07696()) {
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

sub_07544(arg0) {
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

sub_07610() {
    var local_2, local_3, local_4;
    local_3 = ShotRange();
    local_4 = TargetDistanceXZ();
    if (local_3 > local_4) {
        if (local_4 * 0.5f > LandingDistanceXZ()) {
            sub_07C9E();
            g_landingDistance = LandingDistanceXZ();
            if (local_4 * 0.5f < g_landingDistance) {
                if (sub_07766()) {
                    return 1;
                }
            }
        } else {
            local_2 = sub_07766();
        }
    } else {
        local_2 = 0;
    }
    return local_2;
}

sub_07696() {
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
        sub_07AD7();
        local_3 = sub_07982();
    }
    SetShotAngle(local_5);
    SetShotSpeed(local_6);
    local_2 = local_3;
    return local_2;
}

sub_07766() {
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
        sub_07AD7();
        sub_077FD();
        sub_07B98();
        CloseEventMessageWidget();
    }
    CloseEventMessageWidget();
    return;
}

sub_077FD() {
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
        sub_07AAF(g_landingDistance);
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
            sub_07C28();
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

sub_07AAF(arg0) {
    var local_2;
    local_2 = LandingToAimAngle();
    if (fabsf(local_2) >= 0.5f) {
        TurnAim(local_2);
    }
    return;
}

sub_07AD7() {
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

sub_07B98() {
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

sub_07C28() {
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

sub_07C9E() {
    var local_2, local_3, local_4, local_5;
    g_aimDistance = AimDistanceXZ();
    g_landingDistance = LandingDistanceXZ();
    local_2 = g_landingDistance;
    local_4 = ShotAngle();
    do {
        local_3 = local_2;
        local_5 = local_4;
        local_4 = AddShotAngle(-1.0f);
        sub_07AAF(local_2);
        SimulateShot();
        local_2 = LandingDistanceXZ();
    } while (local_2 > local_3 && local_2 < g_aimDistance);
    SetShotAngle(local_5);
    return;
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
    g_dislikedKind1 = 1029;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 1:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 2:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 3:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 4:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 5:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 6:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    }
    sub_070FB(1 | HI);
    end;
}

event_14(arg0, arg1) {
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
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 1:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 2:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 3:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 4:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 5:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 6:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    }
    sub_070FB(1 | HI);
    end;
}

event_15(arg0, arg1) {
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
    sub_07095();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_072CD(60.0f);
        break;
    case 1:
        g_preferredDistance = 14.0f;
        local_2 = sub_072CD(45.0f);
        SetCpuPowerTarget(0.92f + RandomFloat() * 0.01f);
        break;
    case 2:
        g_preferredDistance = 14.0f;
        local_2 = sub_072CD(45.0f);
        break;
    case 3:
        if (!sub_07610()) {
            local_2 = sub_072CD(45.0f);
        }
        break;
    case 4:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 5:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 6:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_070FB(local_2);
    end;
}

event_16(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1016;
    g_likedKind2 = 1029;
    g_likedKind3 = 1030;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 1028;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_072CD(90.0f);
        break;
    case 1:
        local_2 = sub_072CD(90.0f);
        break;
    case 2:
        local_2 = sub_072CD(60.0f);
        break;
    case 3:
        if (!sub_07610()) {
            local_2 = sub_072CD(50.0f);
        }
        break;
    case 4:
        if (!sub_07610()) {
            local_2 = sub_072CD(45.0f);
        }
        break;
    case 5:
        if (!sub_07610()) {
            local_2 = sub_072CD(30.0f);
        }
        break;
    case 6:
        if (!sub_07610()) {
            local_2 = sub_072CD(30.0f);
        }
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_072CD(30.0f);
        }
        break;
    }
    sub_070FB(local_2);
    end;
}

event_17(arg0, arg1) {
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
        local_2 = sub_072CD(80.0f);
        break;
    case 1:
        local_2 = sub_072CD(180.0f);
        break;
    case 2:
        local_2 = sub_072CD(180.0f);
        break;
    case 3:
        if (!sub_07610()) {
            local_2 = sub_07544(20.0f);
        }
        break;
    case 4:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 5:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 6:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_07544(180.0f);
        }
        break;
    }
    sub_070FB(local_2);
    end;
}

event_18(arg0, arg1) {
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
        local_2 = sub_072CD(50.0f);
        break;
    case 1:
        if (!sub_07610()) {
            local_2 = sub_073C5(40.0f);
        }
        break;
    case 2:
        if (!sub_07610()) {
            local_2 = sub_072CD(30.0f);
        }
        break;
    case 3:
        if (!sub_07610()) {
            local_2 = sub_072CD(30.0f);
        }
        break;
    case 4:
        if (!sub_07610()) {
            local_2 = sub_072CD(30.0f);
        }
        break;
    case 5:
        if (!sub_07610()) {
            local_2 = sub_072CD(30.0f);
        }
        break;
    case 6:
        if (!sub_07610()) {
            local_2 = sub_072CD(30.0f);
        }
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_072CD(30.0f);
        }
        break;
    }
    sub_070FB(local_2);
    end;
}

event_19(arg0, arg1) {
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
    sub_07095();
    local_3 = ActivePlayerField00();
    if (local_3 >= 2) {
        if (PlayerScore(arg0) + 700 < g_bestHumanScore) {
            SetPlayerField88(arg0, 32032);
            sub_07D20(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 10 + 4);
        local_2 = sub_072CD(90.0f);
        break;
    case 1:
        local_2 = sub_072CD(60.0f);
        break;
    case 2:
        local_2 = sub_072CD(45.0f);
        break;
    case 3:
        local_2 = sub_072CD(30.0f);
        break;
    case 4:
        if (!sub_07610()) {
            local_2 = sub_07544(20.0f);
        }
        break;
    case 5:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 6:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_07544(180.0f);
        }
        break;
    }
    sub_070FB(local_2);
    end;
}

event_20(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1016;
    g_likedKind2 = 1029;
    g_likedKind3 = 1030;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 1028;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_072CD(90.0f);
        break;
    case 1:
        local_2 = sub_072CD(90.0f);
        break;
    case 2:
        local_2 = sub_072CD(15.0f);
        break;
    case 3:
        if (!sub_07610()) {
            local_2 = sub_072CD(50.0f);
        }
        break;
    case 4:
        if (!sub_07610()) {
            local_2 = sub_072CD(45.0f);
        }
        break;
    case 5:
        if (!sub_07610()) {
            local_2 = sub_072CD(30.0f);
        }
        break;
    case 6:
        if (!sub_07610()) {
            local_2 = sub_072CD(30.0f);
        }
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_072CD(30.0f);
        }
        break;
    }
    sub_070FB(local_2);
    end;
}

event_21(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.91f + RandomFloat() * 0.08f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1000;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1007;
    g_dislikedKind2 = 0;
    g_preferredDistance = 20.0f;
    sub_07095();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 4 + 16);
        local_2 = sub_072CD(40.0f);
        break;
    case 1:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 2:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 3:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 4:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 5:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 6:
        if (!sub_07610()) {
            local_2 = sub_07544(15.0f);
        }
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_07544(180.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_070FB(local_2);
    end;
}

event_22(arg0, arg1) {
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
        local_2 = sub_072CD(45.0f);
        break;
    case 1:
        local_2 = sub_072CD(45.0f);
        break;
    case 2:
        local_2 = sub_072CD(45.0f);
        break;
    case 3:
        if (!sub_07610()) {
            local_2 = sub_07544(20.0f);
        }
        break;
    case 4:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 5:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 6:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_07544(180.0f);
        }
        break;
    }
    sub_070FB(local_2);
    end;
}

event_23(arg0, arg1) {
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
    g_dislikedKind2 = 1027;
    g_preferredDistance = 0;
    sub_07095();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_072CD(90.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_072CD(30.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_072CD(30.0f);
        break;
    case 3:
        g_preferredDistance = 0;
        local_2 = sub_072CD(30.0f);
        break;
    case 4:
        if (!sub_07610()) {
            local_2 = sub_072CD(15.0f);
        }
        break;
    case 5:
        if (!sub_07610()) {
            local_2 = sub_072CD(15.0f);
        }
        break;
    case 6:
        if (!sub_07610()) {
            local_2 = sub_072CD(15.0f);
        }
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_070FB(local_2);
    end;
}

event_24(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuAccuracy(0);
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
        local_2 = sub_072CD(80.0f);
        break;
    case 1:
        local_2 = sub_072CD(180.0f);
        break;
    case 2:
        local_2 = sub_072CD(180.0f);
        break;
    case 3:
        if (!sub_07610()) {
            local_2 = sub_07544(20.0f);
        }
        break;
    case 4:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 5:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 6:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_07544(180.0f);
        }
        break;
    }
    sub_070FB(local_2);
    end;
}

event_25(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 1016;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 0;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    sub_07095();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_072CD(30.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_072CD(30.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_072CD(30.0f);
        break;
    case 3:
        if (!sub_07610()) {
            local_2 = sub_072CD(15.0f);
        }
        break;
    case 4:
        if (!sub_07610()) {
            local_2 = sub_072CD(15.0f);
        }
        break;
    case 5:
        if (!sub_07610()) {
            local_2 = sub_072CD(15.0f);
        }
        break;
    case 6:
        if (!sub_07610()) {
            local_2 = sub_072CD(15.0f);
        }
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_070FB(local_2);
    end;
}

event_26(arg0, arg1) {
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
        local_2 = sub_072CD(180.0f);
        break;
    case 1:
        local_2 = sub_072CD(180.0f);
        break;
    case 2:
        local_2 = sub_072CD(180.0f);
        break;
    case 3:
        if (!sub_07610()) {
            local_2 = sub_07544(20.0f);
        }
        break;
    case 4:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 5:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 6:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_07544(180.0f);
        }
        break;
    }
    sub_070FB(local_2);
    end;
}

event_27(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1016;
    g_likedKind2 = 1029;
    g_likedKind3 = 1030;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 1028;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_072CD(90.0f);
        break;
    case 1:
        local_2 = sub_072CD(90.0f);
        break;
    case 2:
        local_2 = sub_072CD(15.0f);
        break;
    case 3:
        local_2 = sub_072CD(50.0f);
        break;
    case 4:
        local_2 = sub_072CD(45.0f);
        break;
    case 5:
        local_2 = sub_072CD(30.0f);
        SetCpuPowerTarget(0.92f + RandomFloat() * 0.01f);
        break;
    case 6:
        local_2 = sub_072CD(5.0f);
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_072CD(30.0f);
        }
        break;
    }
    sub_070FB(local_2);
    end;
}

event_28(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.9f + RandomFloat() * 0.08f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 1000;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1028;
    g_preferredDistance = 0;
    sub_07095();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 3.0f;
        local_2 = sub_072CD(40.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_072CD(40.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_072CD(40.0f);
        break;
    case 3:
        g_preferredDistance = 0;
        local_2 = sub_072CD(30.0f);
        break;
    case 4:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 5:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 6:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_070FB(local_2);
    end;
}

event_29(arg0, arg1) {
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
        local_2 = sub_072CD(180.0f);
        break;
    case 1:
        local_2 = sub_072CD(180.0f);
        break;
    case 2:
        local_2 = sub_072CD(180.0f);
        break;
    case 3:
        if (!sub_07610()) {
            local_2 = sub_07544(20.0f);
        }
        break;
    case 4:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 5:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 6:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_07544(180.0f);
        }
        break;
    }
    sub_070FB(local_2);
    end;
}

event_30(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(0);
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
    sub_07095();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_072CD(60.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_072CD(45.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_072CD(30.0f);
        break;
    case 3:
        g_preferredDistance = 0;
        local_2 = sub_072CD(30.0f);
        break;
    case 4:
        local_2 = sub_072CD(20.0f);
        break;
    case 5:
        local_2 = sub_072CD(90.0f);
        break;
    case 6:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_072CD(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_070FB(local_2);
    end;
}

event_31(arg0, arg1) {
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
        local_2 = sub_072CD(180.0f);
        break;
    case 1:
        local_2 = sub_072CD(180.0f);
        break;
    case 2:
        local_2 = sub_072CD(180.0f);
        break;
    case 3:
        if (!sub_07610()) {
            local_2 = sub_07544(20.0f);
        }
        break;
    case 4:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 5:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 6:
        if (!sub_07610()) {
            local_2 = sub_07544(10.0f);
        }
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_07544(180.0f);
        }
        break;
    }
    sub_070FB(local_2);
    end;
}

event_32(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1016;
    g_likedKind2 = 1029;
    g_likedKind3 = 1030;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 1028;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 18.0f;
        local_2 = sub_072CD(90.0f);
        break;
    case 1:
        local_2 = sub_072CD(90.0f);
        break;
    case 2:
        local_2 = sub_072CD(60.0f);
        break;
    case 3:
        SetCpuPowerTarget(0.95f + RandomFloat() * 0.01f);
        local_2 = sub_072CD(50.0f);
        break;
    case 4:
        if (!sub_07610()) {
            local_2 = sub_072CD(45.0f);
        }
        break;
    case 5:
        if (!sub_07610()) {
            local_2 = sub_072CD(30.0f);
        }
        break;
    case 6:
        if (!sub_07610()) {
            local_2 = sub_072CD(30.0f);
        }
        break;
    case 7:
        if (!sub_07610()) {
            local_2 = sub_072CD(30.0f);
        }
        break;
    }
    sub_070FB(local_2);
    end;
}

sub_0991C() {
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
                    local_5 = 33135;
                    break;
                case 1:
                    local_5 = 33135;
                    break;
                case 2:
                    local_5 = 33820;
                    break;
                case 3:
                    local_5 = 33135;
                    break;
                case 4:
                    local_5 = 33820;
                    break;
                case 5:
                    local_5 = 33135;
                    break;
                case 6:
                    local_5 = 32721;
                    break;
                case 7:
                    local_5 = 33820;
                    break;
                case 8:
                    local_5 = 33135;
                    break;
                case 9:
                    local_5 = 32721;
                    break;
                case 10:
                    local_5 = 33135;
                    break;
                case 11:
                    local_5 = 33820;
                    break;
                case 12:
                    local_5 = 32721;
                    break;
                case 13:
                    local_5 = 33820;
                    break;
                case 14:
                    local_5 = 32721;
                    break;
                case 15:
                    local_5 = 33135;
                    break;
                case 16:
                    local_5 = 32721;
                    break;
                case 17:
                    local_5 = 33820;
                    break;
                case 18:
                    local_5 = 33135;
                    break;
                case 19:
                    local_5 = 33820;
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
                    local_5 = 35318;
                    break;
                case 1:
                    local_5 = 34573;
                    break;
                case 2:
                    local_5 = 33820;
                    break;
                case 3:
                    local_5 = 33820;
                    break;
                case 4:
                    local_5 = 34573;
                    break;
                case 5:
                    local_5 = 34573;
                    break;
                case 6:
                    local_5 = 35318;
                    break;
                case 7:
                    local_5 = 33820;
                    break;
                case 8:
                    local_5 = 34573;
                    break;
                case 9:
                    local_5 = 34573;
                    break;
                case 10:
                    local_5 = 33820;
                    break;
                case 11:
                    local_5 = 33820;
                    break;
                case 12:
                    local_5 = 34573;
                    break;
                case 13:
                    local_5 = 35318;
                    break;
                case 14:
                    local_5 = 33820;
                    break;
                case 15:
                    local_5 = 33820;
                    break;
                case 16:
                    local_5 = 34573;
                    break;
                case 17:
                    local_5 = 35318;
                    break;
                case 18:
                    local_5 = 34573;
                    break;
                case 19:
                    local_5 = 33820;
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
                    local_5 = 33135;
                    break;
                case 1:
                    local_5 = 33135;
                    break;
                case 2:
                    local_5 = 33820;
                    break;
                case 3:
                    local_5 = 33820;
                    break;
                case 4:
                    local_5 = 33135;
                    break;
                case 5:
                    local_5 = 33135;
                    break;
                case 6:
                    local_5 = 35650;
                    break;
                case 7:
                    local_5 = 33820;
                    break;
                case 8:
                    local_5 = 35650;
                    break;
                case 9:
                    local_5 = 33135;
                    break;
                case 10:
                    local_5 = 35650;
                    break;
                case 11:
                    local_5 = 35650;
                    break;
                case 12:
                    local_5 = 33820;
                    break;
                case 13:
                    local_5 = 35650;
                    break;
                case 14:
                    local_5 = 33135;
                    break;
                case 15:
                    local_5 = 33820;
                    break;
                case 16:
                    local_5 = 33135;
                    break;
                case 17:
                    local_5 = 33820;
                    break;
                case 18:
                    local_5 = 33135;
                    break;
                case 19:
                    local_5 = 33820;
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
                    local_5 = 37070;
                    break;
                case 1:
                    local_5 = 37070;
                    break;
                case 2:
                    local_5 = 33820;
                    break;
                case 3:
                    local_5 = 36364;
                    break;
                case 4:
                    local_5 = 37070;
                    break;
                case 5:
                    local_5 = 33820;
                    break;
                case 6:
                    local_5 = 37070;
                    break;
                case 7:
                    local_5 = 33820;
                    break;
                case 8:
                    local_5 = 36364;
                    break;
                case 9:
                    local_5 = 37070;
                    break;
                case 10:
                    local_5 = 33820;
                    break;
                case 11:
                    local_5 = 36364;
                    break;
                case 12:
                    local_5 = 37070;
                    break;
                case 13:
                    local_5 = 33820;
                    break;
                case 14:
                    local_5 = 36364;
                    break;
                case 15:
                    local_5 = 36364;
                    break;
                case 16:
                    local_5 = 37070;
                    break;
                case 17:
                    local_5 = 33820;
                    break;
                case 18:
                    local_5 = 37070;
                    break;
                case 19:
                    local_5 = 33820;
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
                    local_5 = 33135;
                    break;
                case 1:
                    local_5 = 33135;
                    break;
                case 2:
                    local_5 = 33820;
                    break;
                case 3:
                    local_5 = 37433;
                    break;
                case 4:
                    local_5 = 33820;
                    break;
                case 5:
                    local_5 = 37433;
                    break;
                case 6:
                    local_5 = 33135;
                    break;
                case 7:
                    local_5 = 33135;
                    break;
                case 8:
                    local_5 = 33820;
                    break;
                case 9:
                    local_5 = 37433;
                    break;
                case 10:
                    local_5 = 33820;
                    break;
                case 11:
                    local_5 = 33135;
                    break;
                case 12:
                    local_5 = 37433;
                    break;
                case 13:
                    local_5 = 33135;
                    break;
                case 14:
                    local_5 = 33820;
                    break;
                case 15:
                    local_5 = 33820;
                    break;
                case 16:
                    local_5 = 33135;
                    break;
                case 17:
                    local_5 = 33135;
                    break;
                case 18:
                    local_5 = 33135;
                    break;
                case 19:
                    local_5 = 33820;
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
                    local_5 = 38826;
                    break;
                case 1:
                    local_5 = 38826;
                    break;
                case 2:
                    local_5 = 33820;
                    break;
                case 3:
                    local_5 = 33820;
                    break;
                case 4:
                    local_5 = 38137;
                    break;
                case 5:
                    local_5 = 38137;
                    break;
                case 6:
                    local_5 = 38826;
                    break;
                case 7:
                    local_5 = 38826;
                    break;
                case 8:
                    local_5 = 33820;
                    break;
                case 9:
                    local_5 = 33820;
                    break;
                case 10:
                    local_5 = 38826;
                    break;
                case 11:
                    local_5 = 38137;
                    break;
                case 12:
                    local_5 = 38826;
                    break;
                case 13:
                    local_5 = 38137;
                    break;
                case 14:
                    local_5 = 38137;
                    break;
                case 15:
                    local_5 = 33820;
                    break;
                case 16:
                    local_5 = 33820;
                    break;
                case 17:
                    local_5 = 38137;
                    break;
                case 18:
                    local_5 = 38826;
                    break;
                case 19:
                    local_5 = 33820;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    }
    return;
}
