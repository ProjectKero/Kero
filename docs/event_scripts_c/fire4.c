// fire4.db: 34 events, 32 subroutines (tools/kerovm_decompile.py)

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
            sub_05476();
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

sub_05310() {
    var local_2, local_3, local_4, local_5;
    local_2 = AimZone();
    local_3 = ActivePlayerCharacter();
    local_4 = ActivePlayerGimmick1();
    local_5 = ActivePlayerGimmick2();
    switch (local_2) {
    case 1:
        SetActorPos(local_3, 10.54f, 2.45f, 57.95f);
        if (local_4) {
            SetActorPos(local_4, 10.54f, 2.45f, 57.95f);
        }
        if (local_5) {
            SetActorPos(local_5, 10.54f, 2.45f, 57.95f);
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
        SetActorPos(local_3, 83.0f, 1.8f, 50.5f);
        if (local_4) {
            SetActorPos(local_4, 83.0f, 1.8f, 50.5f);
        }
        if (local_5) {
            SetActorPos(local_5, 83.0f, 1.8f, 50.5f);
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
        SetActorPos(local_3, 23.7f, 0.35f, 97.92f);
        if (local_4) {
            SetActorPos(local_4, 23.7f, 0.35f, 97.92f);
        }
        if (local_5) {
            SetActorPos(local_5, 23.7f, 0.35f, 97.92f);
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

sub_05476() {
    var local_2, local_3, local_4, local_5, local_6, local_7, local_8, local_9, local_10, local_11, local_12, local_13, local_14, local_15, local_16;
    sub_05310();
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
        AxisAngleToSceneRotation(-0.131f, -0.985f, 0.106f, 1.555f);
        SetVecXYZ(7.56f, 3.24f, 57.85f);
        FaceToward(local_7, 7.56f, 3.24f, 57.85f);
        if (local_11) {
            FaceToward(local_11, 7.56f, 3.24f, 57.85f);
        }
        if (local_12) {
            FaceToward(local_12, 7.56f, 3.24f, 57.85f);
        }
        break;
    case 2:
        AxisAngleToSceneRotation(-0.232f, 0.952f, -0.191f, 1.132f);
        SetVecXYZ(86.59f, 3.44f, 49.01f);
        FaceToward(local_7, 86.59f, 3.44f, 49.01f);
        if (local_11) {
            FaceToward(local_11, 86.59f, 3.44f, 49.01f);
        }
        if (local_12) {
            FaceToward(local_12, 86.59f, 3.44f, 49.01f);
        }
        break;
    case 3:
        AxisAngleToSceneRotation(-0.119f, -0.983f, 0.133f, 1.985f);
        SetVecXYZ(20.67f, 1.37f, 99.28f);
        FaceToward(local_7, 21.1f, 1.32f, 99.0f);
        if (local_11) {
            FaceToward(local_11, 21.1f, 1.32f, 99.0f);
        }
        if (local_12) {
            FaceToward(local_12, 21.1f, 1.32f, 99.0f);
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
            StartScript(15849, local_7, local_6);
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
    case 8:
        local_2 = ActiveFrogKind();
        if (local_2 == 5 || local_2 == 8) {
            SetSlotByteField0x70(2);
        } else if (local_2 == 9 || local_2 == 11 || local_2 == 12) {
            SetSlotByteField0x70(3);
        } else if (local_2 == 4) {
            SetSlotByteField0x70(5);
        } else {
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

event_5(arg0, arg1) {
    HitSnake(GetActor(209));
    end;
}

event_6(arg0, arg1) {
    HitSnake(GetActor(211));
    end;
}

event_7(arg0, arg1) {
    HitSnake(GetActor(268));
    end;
}

event_8(arg0, arg1) {
    HitSnake(GetActor(269));
    end;
}

event_9(arg0, arg1) {
    HitSnake(GetActor(270));
    end;
}

event_10(arg0, arg1) {
    HitSnake(GetActor(271));
    end;
}

event_11(arg0, arg1) {
    HitSnake(GetActor(272));
    end;
}

event_12(arg0, arg1) {
    HitSnake(GetActor(280));
    end;
}

event_13(arg0, arg1) {
    HitSnake(GetActor(281));
    end;
}

event_14(arg0, arg1) {
    var local_4, local_5, local_6;
    if (CheckMusicEnabled()) {
        DispatchOneArgByFlag1(13, 1);
    }
    SetLevelDataField0x85F8(69);
    sub_02284();
    SetSkyDomePosition(50.0f, 0, 60.0f);
    sub_0A00B();
    QueueActorSpawnA(GetActor(10), 70);
    QueueActorSpawnA(GetActor(11), 70);
    QueueActorSpawnA(GetActor(12), 70);
    QueueActorSpawnA(GetActor(13), 70);
    QueueActorSpawnA(GetActor(14), 70);
    QueueActorSpawnA(GetActor(15), 70);
    QueueActorSpawnA(GetActor(16), 70);
    QueueActorSpawnA(GetActor(17), 70);
    QueueActorSpawnA(GetActor(18), 70);
    QueueActorSpawnA(GetActor(19), 70);
    QueueActorSpawnA(GetActor(20), 70);
    QueueActorSpawnA(GetActor(21), 70);
    InitSmushy(GetActor(54), 61, 24860);
    InitSmushy(GetActor(55), 61, 24860);
    InitSmushy(GetActor(56), 61, 24860);
    InitSmushy(GetActor(58), 61, 24860);
    InitSmushy(GetActor(59), 61, 24860);
    InitSmushy(GetActor(60), 61, 24860);
    InitSmushy(GetActor(61), 61, 24860);
    InitSmushy(GetActor(63), 61, 24860);
    InitSmushy(GetActor(109), 61, 24860);
    InitSmushy(GetActor(110), 61, 24860);
    InitSmushy(GetActor(111), 61, 24860);
    InitSmushy(GetActor(112), 61, 24860);
    InitSmushy(GetActor(198), 61, 24860);
    InitSmushy(GetActor(199), 61, 24860);
    InitSmushy(GetActor(261), 61, 24860);
    InitSmushy(GetActor(262), 61, 24860);
    InitActorCode1F(GetActor(64), 10);
    InitActorCode1F(GetActor(65), 10);
    InitActorCode1F(GetActor(66), 10);
    InitActorCode1F(GetActor(67), 10);
    InitActorCode1F(GetActor(68), 10);
    InitActorCode1F(GetActor(69), 10);
    InitActorCode1F(GetActor(70), 10);
    InitActorCode1F(GetActor(71), 10);
    InitActorCode1F(GetActor(72), 10);
    InitActorCode1F(GetActor(73), 10);
    InitActorCode1F(GetActor(74), 10);
    InitActorCode1F(GetActor(75), 10);
    InitActorCode1F(GetActor(76), 10);
    InitActorCode1F(GetActor(77), 10);
    InitActorCode1F(GetActor(78), 10);
    InitActorCode1F(GetActor(79), 10);
    InitActorCode1F(GetActor(80), 10);
    InitActorCode1F(GetActor(246), 10);
    InitActorCode1F(GetActor(247), 10);
    InitActorCode1F(GetActor(248), 10);
    InitActorCode1F(GetActor(249), 10);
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
    InitActorCode1F(GetActor(91), 50);
    InitActorCode1F(GetActor(92), 50);
    InitActorCode1F(GetActor(93), 50);
    InitActorCode1F(GetActor(130), 50);
    InitActorCode1F(GetActor(131), 50);
    InitActorCode1F(GetActor(132), 50);
    InitActorCode1F(GetActor(133), 50);
    InitActorCode1F(GetActor(134), 50);
    InitActorCode1F(GetActor(135), 50);
    InitActorCode1F(GetActor(136), 50);
    InitActorCode1F(GetActor(137), 50);
    InitActorCode1F(GetActor(138), 50);
    InitActorCode1F(GetActor(139), 50);
    InitActorCode1F(GetActor(140), 50);
    InitActorCode1F(GetActor(141), 50);
    InitActorCode1F(GetActor(142), 50);
    InitActorCode1F(GetActor(143), 50);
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
    InitActorCode1F(GetActor(178), 50);
    InitActorCode1F(GetActor(191), 50);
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
    InitActorCode1F(GetActor(242), 50);
    InitActorCode1F(GetActor(243), 50);
    InitActorCode1F(GetActor(244), 50);
    InitActorCode1F(GetActor(245), 50);
    InitActorCode1F(GetActor(179), 100);
    InitActorCode1F(GetActor(180), 100);
    InitActorCode1F(GetActor(181), 100);
    InitActorCode1F(GetActor(182), 100);
    InitActorCode1F(GetActor(183), 100);
    InitActorCode1F(GetActor(184), 100);
    InitActorCode1F(GetActor(185), 100);
    InitActorCode1F(GetActor(186), 100);
    InitActorCode1F(GetActor(187), 100);
    InitActorCode1F(GetActor(188), 100);
    InitActorCode1F(GetActor(189), 100);
    InitActorCode1F(GetActor(190), 100);
    InitActorCode1F(GetActor(192), 100);
    InitActorCode1F(GetActor(193), 100);
    InitActorCode1F(GetActor(194), 100);
    InitActorCode1F(GetActor(195), 100);
    InitActorCode1F(GetActor(196), 100);
    InitActorCode1F(GetActor(197), 100);
    InitActorCode1F(GetActor(250), 100);
    InitActorCode1F(GetActor(284), 50);
    InitActorCode1F(GetActor(285), 50);
    InitActorCode1F(GetActor(286), 50);
    InitActorCode1F(GetActor(287), 50);
    InitActorCode1F(GetActor(288), 50);
    InitActorCode1F(GetActor(295), 100);
    InitActorCode1F(GetActor(127), 100);
    InitActorCode1F(GetActor(128), 100);
    InitActorCode1F(GetActor(129), 100);
    SetActorFlags(GetActor(127), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(128), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(129), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    local_5 = AimZone();
    local_6 = StartZone();
    if (local_5 == 1 && local_6 == 2 || local_5 == 2 && local_6 == 1) {
        ClearActorFlags(GetActor(129), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    } else if (local_5 == 1 && local_6 == 3 || local_5 == 3 && local_6 == 1) {
        ClearActorFlags(GetActor(128), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    } else if (local_5 == 2 && local_6 == 3 || local_5 == 3 && local_6 == 2) {
        ClearActorFlags(GetActor(127), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    }
    InitActorCollisionShapeAndLevelExitCallback(94, 2.0f + 0.05f, 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(95, 2.0f + 0.05f, 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(96, 2.0f + 0.05f, 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(97, 2.0f + 0.05f, 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(99, 2.0f + 0.05f, 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(100, 2.0f + 0.05f, 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(101, 2.0f + 0.05f, 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(102, 2.0f + 0.05f, 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(103, 2.0f + 0.05f, 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(104, 2.0f + 0.05f, 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(105, 2.0f + 0.05f, 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(113, 2.0f + 0.05f, 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(114, 2.0f + 0.05f, 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(115, 2.0f + 0.05f, 5.2f);
    InitActorCollisionShapeAndLevelExitCallback(116, 2.0f + 0.05f, 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(117, 2.0f + 0.05f, 6.3f);
    InitActorCollisionShapeAndLevelExitCallback(118, 2.0f + 0.05f, 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(119, 2.0f + 0.05f, 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(120, 2.0f + 0.05f, 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(121, 2.0f + 0.05f, 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(122, 2.0f + 0.05f, 5.9f);
    InitActorCollisionShapeAndLevelExitCallback(123, 2.0f + 0.05f, 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(124, 2.0f + 0.05f, 5.8f);
    local_4 = Random() % 2 + 1;
    LoadPickedActors(125, local_4);
    if (local_4 == 1) {
        SetActorFlags(GetActor(126), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    }
    PushCandidateActor(GetActor(94));
    PushCandidateActor(GetActor(95));
    PushCandidateActor(GetActor(96));
    PushCandidateActor(GetActor(97));
    PushCandidateActor(GetActor(99));
    PushCandidateActor(GetActor(100));
    PushCandidateActor(GetActor(101));
    PushCandidateActor(GetActor(102));
    PushCandidateActor(GetActor(104));
    PushCandidateActor(GetActor(113));
    PushCandidateActor(GetActor(115));
    PushCandidateActor(GetActor(117));
    PushCandidateActor(GetActor(119));
    PushCandidateActor(GetActor(121));
    PushCandidateActor(GetActor(123));
    PlaceActorsAtRandomCandidates(local_4);
    InitFly(200, 0, 0);
    sub_011D4(201);
    sub_011D4(202);
    sub_011D4(203);
    sub_011D4(204);
    sub_011D4(205);
    sub_011D4(251);
    sub_011D4(252);
    sub_011D4(253);
    sub_011D4(254);
    sub_011D4(255);
    sub_011D4(260);
    sub_011D4(289);
    sub_011D4(290);
    sub_011D4(291);
    sub_011D4(292);
    sub_011D4(293);
    sub_011D4(294);
    SetActorFlags(GetActor(208), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(210), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(263), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(264), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(265), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(266), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(267), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(282), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(283), ACTOR_FLAG_TRIGGER_STANDING);
    InitSnake(GetActor(206), GetActor(209), 26109, 13.0f, 58.0f);
    InitSnake(GetActor(207), GetActor(211), 26109, 73.0f, 35.0f);
    InitSnake(GetActor(273), GetActor(268), 26109, 23.0f, 66.0f);
    InitSnake(GetActor(274), GetActor(269), 26109, 49.0f, 89.0f);
    InitSnake(GetActor(275), GetActor(270), 26109, 77.0f, 86.0f);
    InitSnake(GetActor(276), GetActor(271), 26109, 78.0f, 99.0f);
    InitSnake(GetActor(277), GetActor(272), 26109, 86.0f, 96.0f);
    InitSnake(GetActor(278), GetActor(280), 26109, 81.0f, 52.0f);
    InitSnake(GetActor(279), GetActor(281), 26109, 67.0f, 95.0f);
    end;
}

sub_078D2() {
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

sub_07938(arg0) {
    var local_2, local_3, local_4;
    if (arg0 >= 0) {
        SetCpuAimPoint(arg0);
        local_2 = ReadSearchTableWord(arg0, 0);
        local_3 = ReadSearchTableWord(arg0, 1);
        local_4 = ReadSearchTableWord(arg0, 2);
        AimAt(local_2, local_3, local_4);
        sub_07FA3();
    } else {
        AimAtAimTarget();
        SetCpuAimPoint(-1);
        sub_084DB();
    }
    EndCpuAim();
    return;
}

sub_079A3(arg0) {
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

sub_079F6(arg0) {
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

sub_07AC0(arg0) {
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

sub_07B0A(arg0) {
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
                if (!(!sub_079A3(local_7))) {
                    local_6 = AimDistanceXZ();
                    if (local_5 >= local_6 && sub_07ED3()) {
                        local_7 = sub_07AC0(local_6) + sub_079F6(local_7);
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

sub_07C02(arg0) {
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
                    if (sub_07ED3()) {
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

sub_07D81(arg0) {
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

sub_07E4D() {
    var local_2, local_3, local_4;
    local_3 = ShotRange();
    local_4 = TargetDistanceXZ();
    if (local_3 > local_4) {
        if (local_4 * 0.5f > LandingDistanceXZ()) {
            sub_084DB();
            g_landingDistance = LandingDistanceXZ();
            if (local_4 * 0.5f < g_landingDistance) {
                if (sub_07FA3()) {
                    return 1;
                }
            }
        } else {
            local_2 = sub_07FA3();
        }
    } else {
        local_2 = 0;
    }
    return local_2;
}

sub_07ED3() {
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
        sub_08314();
        local_3 = sub_081BF();
    }
    SetShotAngle(local_5);
    SetShotSpeed(local_6);
    local_2 = local_3;
    return local_2;
}

sub_07FA3() {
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
        sub_08314();
        sub_0803A();
        sub_083D5();
        CloseEventMessageWidget();
    }
    CloseEventMessageWidget();
    return;
}

sub_0803A() {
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
        sub_082EC(g_landingDistance);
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
            sub_08465();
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

sub_082EC(arg0) {
    var local_2;
    local_2 = LandingToAimAngle();
    if (fabsf(local_2) >= 0.5f) {
        TurnAim(local_2);
    }
    return;
}

sub_08314() {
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

sub_083D5() {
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

sub_08465() {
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

sub_084DB() {
    var local_2, local_3, local_4, local_5;
    g_aimDistance = AimDistanceXZ();
    g_landingDistance = LandingDistanceXZ();
    local_2 = g_landingDistance;
    local_4 = ShotAngle();
    do {
        local_3 = local_2;
        local_5 = local_4;
        local_4 = AddShotAngle(-1.0f);
        sub_082EC(local_2);
        SimulateShot();
        local_2 = LandingDistanceXZ();
    } while (local_2 > local_3 && local_2 < g_aimDistance);
    SetShotAngle(local_5);
    return;
}

event_15(arg0, arg1) {
    var local_2, local_3;
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 0;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 49;
    g_preferredDistance = 18.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(10.0f);
        }
        break;
    case 1:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(10.0f);
        }
        break;
    case 2:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(10.0f);
        }
        break;
    case 3:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(10.0f);
        }
        break;
    case 4:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(10.0f);
        }
        break;
    case 5:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(10.0f);
        }
        break;
    case 6:
        if (!sub_07E4D()) {
            local_2 = sub_07D81(10.0f);
        }
        break;
    case 7:
        if (!sub_07E4D()) {
            local_2 = sub_07D81(10.0f);
        }
        break;
    }
    sub_07938(1 | HI);
    end;
}

event_16(arg0, arg1) {
    var local_2, local_3;
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 0;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 49;
    g_preferredDistance = 18.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(10.0f);
        }
        break;
    case 1:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(10.0f);
        }
        break;
    case 2:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(10.0f);
        }
        break;
    case 3:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(10.0f);
        }
        break;
    case 4:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(10.0f);
        }
        break;
    case 5:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(10.0f);
        }
        break;
    case 6:
        if (!sub_07E4D()) {
            local_2 = sub_07D81(10.0f);
        }
        break;
    case 7:
        if (!sub_07E4D()) {
            local_2 = sub_07D81(10.0f);
        }
        break;
    }
    sub_07938(1 | HI);
    end;
}

event_17(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1004;
    g_likedKind2 = 1000;
    g_likedKind3 = 1008;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1020;
    g_preferredDistance = 0;
    sub_078D2();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 4 + 16);
        local_2 = sub_07B0A(180.0f);
        break;
    case 1:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(180.0f);
        }
        break;
    case 2:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(180.0f);
        }
        break;
    case 3:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    case 4:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(10.0f);
        }
        break;
    case 5:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(10.0f);
        }
        break;
    case 6:
        if (!sub_07E4D()) {
            local_2 = sub_07D81(10.0f);
        }
        break;
    case 7:
        if (!sub_07E4D()) {
            local_2 = sub_07D81(180.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_07938(local_2);
    end;
}

event_18(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.97f + RandomFloat() * 0.02f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1000;
    g_likedKind2 = 0;
    g_likedKind3 = 1008;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1004;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_07B0A(10.0f);
        break;
    case 1:
        local_2 = sub_07B0A(60.0f);
        break;
    case 2:
        local_2 = sub_07B0A(45.0f);
        break;
    case 3:
        local_2 = sub_07B0A(30.0f);
        break;
    case 4:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    case 5:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    case 6:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    case 7:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    }
    sub_07938(local_2);
    end;
}

event_19(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.96f + RandomFloat() * 0.03f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1008;
    g_likedKind2 = 1004;
    g_likedKind3 = 1000;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1020;
    g_preferredDistance = 0;
    sub_078D2();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 6.0f;
        local_2 = sub_07B0A(180.0f);
        break;
    case 1:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(180.0f);
        }
        break;
    case 2:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(180.0f);
        }
        break;
    case 3:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    case 4:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    case 5:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    case 6:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    case 7:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(15.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_07938(local_2);
    end;
}

event_20(arg0, arg1) {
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
        local_2 = sub_07B0A(90.0f);
        break;
    case 1:
        if (!sub_07E4D()) {
            local_2 = sub_07C02(45.0f);
        }
        break;
    case 2:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(45.0f);
        }
        break;
    case 3:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    case 4:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    case 5:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    case 6:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    case 7:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    }
    sub_07938(local_2);
    end;
}

event_21(arg0, arg1) {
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
    sub_078D2();
    local_3 = ActivePlayerField00();
    if (local_3 >= 2) {
        if (PlayerScore(arg0) + 700 < g_bestHumanScore) {
            SetPlayerField88(arg0, 34141);
            sub_0855D(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 10 + 4);
        local_2 = sub_07B0A(90.0f);
        break;
    case 1:
        local_2 = sub_07B0A(60.0f);
        break;
    case 2:
        local_2 = sub_07B0A(45.0f);
        break;
    case 3:
        local_2 = sub_07B0A(30.0f);
        break;
    case 4:
        if (!sub_07E4D()) {
            local_2 = sub_07D81(20.0f);
        }
        break;
    case 5:
        if (!sub_07E4D()) {
            local_2 = sub_07D81(10.0f);
        }
        break;
    case 6:
        if (!sub_07E4D()) {
            local_2 = sub_07D81(10.0f);
        }
        break;
    case 7:
        if (!sub_07E4D()) {
            local_2 = sub_07D81(180.0f);
        }
        break;
    }
    sub_07938(local_2);
    end;
}

event_22(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.96f + RandomFloat() * 0.03f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1000;
    g_likedKind2 = 1029;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1020;
    g_preferredDistance = 0;
    sub_078D2();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_07B0A(60.0f);
        break;
    case 1:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(45.0f);
        }
        break;
    case 2:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    case 3:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    case 4:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    case 5:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    case 6:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    case 7:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_07938(local_2);
    end;
}

event_23(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1011;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_07B0A(180.0f);
        break;
    case 1:
        local_2 = sub_07B0A(30.0f);
        break;
    case 2:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    case 3:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    case 4:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    case 5:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    case 6:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    case 7:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    }
    sub_07938(local_2);
    end;
}

event_24(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 1000;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1011;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        SetCpuPowerTarget(0.93f + RandomFloat() * 0.01f);
        local_2 = sub_07B0A(180.0f);
        break;
    case 1:
        local_2 = sub_07B0A(90.0f);
        break;
    case 2:
        SetCpuPowerTarget(0.99f);
        local_2 = sub_07B0A(60.0f);
        break;
    case 3:
        g_preferredDistance = 10.0f;
        local_2 = sub_07B0A(45.0f);
        break;
    case 4:
        local_2 = sub_07B0A(45.0f);
        break;
    case 5:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(45.0f);
        }
        break;
    case 6:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(45.0f);
        }
        break;
    case 7:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    }
    sub_07938(local_2);
    end;
}

event_25(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.97f + RandomFloat() * 0.02f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1004;
    g_likedKind2 = 0;
    g_likedKind3 = 1029;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1008;
    g_preferredDistance = 14.0f;
    sub_078D2();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 20.0f;
        local_2 = sub_07B0A(180.0f);
        break;
    case 1:
        g_preferredDistance = 20.0f;
        local_2 = sub_07B0A(20.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_07B0A(10.0f);
        break;
    case 3:
        g_preferredDistance = 14.0f;
        local_2 = sub_07B0A(10.0f);
        break;
    case 4:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(10.0f);
        }
        break;
    case 5:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(10.0f);
        }
        break;
    case 6:
        if (!sub_07E4D()) {
            local_2 = sub_07D81(10.0f);
        }
        break;
    case 7:
        if (!sub_07E4D()) {
            local_2 = sub_07D81(180.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_07938(local_2);
    end;
}

event_26(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1011;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1004;
    g_dislikedKind2 = 1020;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_07B0A(180.0f);
        break;
    case 1:
        local_2 = sub_07B0A(30.0f);
        break;
    case 2:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    case 3:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    case 4:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    case 5:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    case 6:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    case 7:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    }
    sub_07938(local_2);
    end;
}

event_27(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.95f + RandomFloat() * 0);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1004;
    g_likedKind2 = 1008;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 49;
    g_preferredDistance = 14.0f;
    sub_078D2();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_07B0A(40.0f);
        break;
    case 1:
        g_preferredDistance = 4.0f;
        local_2 = sub_07B0A(45.0f);
        break;
    case 2:
        g_preferredDistance = 14.0f;
        local_2 = sub_07B0A(30.0f);
        break;
    case 3:
        g_preferredDistance = 14.0f;
        local_2 = sub_07B0A(30.0f);
        break;
    case 4:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(15.0f);
        }
        break;
    case 5:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(15.0f);
        }
        break;
    case 6:
        if (!sub_07E4D()) {
            local_2 = sub_07D81(15.0f);
        }
        break;
    case 7:
        if (!sub_07E4D()) {
            local_2 = sub_07D81(180.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_07938(local_2);
    end;
}

event_28(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1000;
    g_likedKind2 = 1029;
    g_likedKind3 = 1008;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1004;
    g_dislikedKind2 = 1020;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_07B0A(180.0f);
        break;
    case 1:
        local_2 = sub_07B0A(30.0f);
        break;
    case 2:
        SetCpuPowerTarget(0.96f);
        local_2 = sub_07B0A(30.0f);
        break;
    case 3:
        local_2 = sub_07B0A(30.0f);
        break;
    case 4:
        local_2 = sub_07B0A(30.0f);
        break;
    case 5:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    case 6:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    case 7:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    }
    sub_07938(local_2);
    end;
}

event_29(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.99f + RandomFloat() * 0);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1007;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1008;
    g_preferredDistance = 0;
    sub_078D2();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_07B0A(180.0f);
        break;
    case 1:
        g_preferredDistance = 2.0f;
        local_2 = sub_07B0A(180.0f);
        break;
    case 2:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    case 3:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    case 4:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    case 5:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    case 6:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(15.0f);
        }
        break;
    case 7:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(15.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_07938(local_2);
    end;
}

event_30(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1008;
    g_likedKind2 = 1000;
    g_likedKind3 = 1029;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_07B0A(180.0f);
        break;
    case 1:
        local_2 = sub_07B0A(20.0f);
        break;
    case 2:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(45.0f);
        }
        break;
    case 3:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(45.0f);
        }
        break;
    case 4:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(45.0f);
        }
        break;
    case 5:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(45.0f);
        }
        break;
    case 6:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(45.0f);
        }
        break;
    case 7:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(45.0f);
        }
        break;
    }
    sub_07938(local_2);
    end;
}

event_31(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 1008;
    g_likedKind3 = 1000;
    g_likedKind4 = 0;
    g_dislikedKind1 = 0;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_likedKind1 = 1008;
        g_likedKind2 = 1000;
        g_likedKind3 = 1029;
        local_2 = sub_07B0A(180.0f);
        break;
    case 1:
        local_2 = sub_07B0A(90.0f);
        break;
    case 2:
        local_2 = sub_07B0A(60.0f);
        break;
    case 3:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(45.0f);
        }
        break;
    case 4:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(45.0f);
        }
        break;
    case 5:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(45.0f);
        }
        break;
    case 6:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(45.0f);
        }
        break;
    case 7:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    }
    sub_07938(local_2);
    end;
}

event_32(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 1029;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 0;
    sub_078D2();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_07B0A(45.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_07B0A(180.0f);
        break;
    case 2:
        g_preferredDistance = 5.0f;
        local_2 = sub_07B0A(15.0f);
        break;
    case 3:
        g_preferredDistance = 0;
        local_2 = sub_07B0A(15.0f);
        break;
    case 4:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(15.0f);
        }
        break;
    case 5:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(15.0f);
        }
        break;
    case 6:
        if (!sub_07E4D()) {
            local_2 = sub_07D81(15.0f);
        }
        break;
    case 7:
        if (!sub_07E4D()) {
            local_2 = sub_07D81(180.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_07938(local_2);
    end;
}

event_33(arg0, arg1) {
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
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_07B0A(90.0f);
        break;
    case 1:
        local_2 = sub_07B0A(180.0f);
        break;
    case 2:
        local_2 = sub_07B0A(60.0f);
        break;
    case 3:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    case 4:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    case 5:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    case 6:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    case 7:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    }
    sub_07938(local_2);
    end;
}

sub_0A00B() {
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
                    local_5 = 34831;
                    break;
                case 1:
                    local_5 = 35553;
                    break;
                case 2:
                    local_5 = 35553;
                    break;
                case 3:
                    local_5 = 35553;
                    break;
                case 4:
                    local_5 = 34831;
                    break;
                case 5:
                    local_5 = 34831;
                    break;
                case 6:
                    local_5 = 35553;
                    break;
                case 7:
                    local_5 = 35931;
                    break;
                case 8:
                    local_5 = 35931;
                    break;
                case 9:
                    local_5 = 35553;
                    break;
                case 10:
                    local_5 = 34831;
                    break;
                case 11:
                    local_5 = 34831;
                    break;
                case 12:
                    local_5 = 35553;
                    break;
                case 13:
                    local_5 = 35931;
                    break;
                case 14:
                    local_5 = 35931;
                    break;
                case 15:
                    local_5 = 34831;
                    break;
                case 16:
                    local_5 = 35553;
                    break;
                case 17:
                    local_5 = 35553;
                    break;
                case 18:
                    local_5 = 34831;
                    break;
                case 19:
                    local_5 = 35553;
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
                    local_5 = 37400;
                    break;
                case 1:
                    local_5 = 37400;
                    break;
                case 2:
                    local_5 = 37061;
                    break;
                case 3:
                    local_5 = 36684;
                    break;
                case 4:
                    local_5 = 37061;
                    break;
                case 5:
                    local_5 = 36684;
                    break;
                case 6:
                    local_5 = 37061;
                    break;
                case 7:
                    local_5 = 37061;
                    break;
                case 8:
                    local_5 = 36684;
                    break;
                case 9:
                    local_5 = 36684;
                    break;
                case 10:
                    local_5 = 37061;
                    break;
                case 11:
                    local_5 = 37061;
                    break;
                case 12:
                    local_5 = 37400;
                    break;
                case 13:
                    local_5 = 37061;
                    break;
                case 14:
                    local_5 = 36684;
                    break;
                case 15:
                    local_5 = 36684;
                    break;
                case 16:
                    local_5 = 37061;
                    break;
                case 17:
                    local_5 = 37400;
                    break;
                case 18:
                    local_5 = 37400;
                    break;
                case 19:
                    local_5 = 37061;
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
                    local_5 = 37774;
                    break;
                case 1:
                    local_5 = 37774;
                    break;
                case 2:
                    local_5 = 38149;
                    break;
                case 3:
                    local_5 = 37774;
                    break;
                case 4:
                    local_5 = 38149;
                    break;
                case 5:
                    local_5 = 37774;
                    break;
                case 6:
                    local_5 = 38149;
                    break;
                case 7:
                    local_5 = 35931;
                    break;
                case 8:
                    local_5 = 35931;
                    break;
                case 9:
                    local_5 = 38149;
                    break;
                case 10:
                    local_5 = 37774;
                    break;
                case 11:
                    local_5 = 38149;
                    break;
                case 12:
                    local_5 = 37774;
                    break;
                case 13:
                    local_5 = 37774;
                    break;
                case 14:
                    local_5 = 37774;
                    break;
                case 15:
                    local_5 = 38149;
                    break;
                case 16:
                    local_5 = 37774;
                    break;
                case 17:
                    local_5 = 38149;
                    break;
                case 18:
                    local_5 = 37774;
                    break;
                case 19:
                    local_5 = 38149;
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
                    local_5 = 38877;
                    break;
                case 1:
                    local_5 = 38877;
                    break;
                case 2:
                    local_5 = 38877;
                    break;
                case 3:
                    local_5 = 38877;
                    break;
                case 4:
                    local_5 = 38877;
                    break;
                case 5:
                    local_5 = 38877;
                    break;
                case 6:
                    local_5 = 38877;
                    break;
                case 7:
                    local_5 = 38488;
                    break;
                case 8:
                    local_5 = 35223;
                    break;
                case 9:
                    local_5 = 38877;
                    break;
                case 10:
                    local_5 = 38877;
                    break;
                case 11:
                    local_5 = 38877;
                    break;
                case 12:
                    local_5 = 38877;
                    break;
                case 13:
                    local_5 = 35223;
                    break;
                case 14:
                    local_5 = 35223;
                    break;
                case 15:
                    local_5 = 38877;
                    break;
                case 16:
                    local_5 = 38877;
                    break;
                case 17:
                    local_5 = 38877;
                    break;
                case 18:
                    local_5 = 38877;
                    break;
                case 19:
                    local_5 = 38877;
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
                    local_5 = 39920;
                    break;
                case 1:
                    local_5 = 39581;
                    break;
                case 18:
                    local_5 = 37774;
                    break;
                case 19:
                    local_5 = 38149;
                    break;
                case 2:
                    local_5 = 39206;
                    break;
                case 3:
                    local_5 = 39206;
                    break;
                case 4:
                    local_5 = 39581;
                    break;
                case 5:
                    local_5 = 39581;
                    break;
                case 6:
                    local_5 = 39920;
                    break;
                case 7:
                    local_5 = 39206;
                    break;
                case 8:
                    local_5 = 39206;
                    break;
                case 9:
                    local_5 = 39581;
                    break;
                case 10:
                    local_5 = 39206;
                    break;
                case 11:
                    local_5 = 39581;
                    break;
                case 12:
                    local_5 = 39920;
                    break;
                case 13:
                    local_5 = 39206;
                    break;
                case 14:
                    local_5 = 39206;
                    break;
                case 15:
                    local_5 = 39581;
                    break;
                case 16:
                    local_5 = 39206;
                    break;
                case 17:
                    local_5 = 39920;
                    break;
                case 18:
                    local_5 = 39920;
                    break;
                case 19:
                    local_5 = 39581;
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
                    local_5 = 40639;
                    break;
                case 1:
                    local_5 = 40267;
                    break;
                case 2:
                    local_5 = 40639;
                    break;
                case 3:
                    local_5 = 40639;
                    break;
                case 4:
                    local_5 = 40267;
                    break;
                case 5:
                    local_5 = 40639;
                    break;
                case 6:
                    local_5 = 40267;
                    break;
                case 7:
                    local_5 = 35223;
                    break;
                case 8:
                    local_5 = 40639;
                    break;
                case 9:
                    local_5 = 40639;
                    break;
                case 10:
                    local_5 = 40267;
                    break;
                case 11:
                    local_5 = 40639;
                    break;
                case 12:
                    local_5 = 40639;
                    break;
                case 13:
                    local_5 = 40639;
                    break;
                case 14:
                    local_5 = 35223;
                    break;
                case 15:
                    local_5 = 40639;
                    break;
                case 16:
                    local_5 = 40639;
                    break;
                case 17:
                    local_5 = 40639;
                    break;
                case 18:
                    local_5 = 40267;
                    break;
                case 19:
                    local_5 = 40639;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    }
    return;
}
