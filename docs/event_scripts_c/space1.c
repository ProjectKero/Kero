// space1.db: 35 events, 33 subroutines (tools/kerovm_decompile.py)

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
            sub_05377();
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

sub_05211() {
    var local_2, local_3, local_4, local_5;
    local_2 = AimZone();
    local_3 = ActivePlayerCharacter();
    local_4 = ActivePlayerGimmick1();
    local_5 = ActivePlayerGimmick2();
    switch (local_2) {
    case 1:
        SetActorPos(local_3, 32.0f, 0.75f, 60.75f);
        if (local_4) {
            SetActorPos(local_4, 32.0f, 0.75f, 60.75f);
        }
        if (local_5) {
            SetActorPos(local_5, 32.0f, 0.75f, 60.75f);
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
        SetActorPos(local_3, 3.5f, 0.75f, 32.05f);
        if (local_4) {
            SetActorPos(local_4, 3.5f, 0.75f, 32.05f);
        }
        if (local_5) {
            SetActorPos(local_5, 3.5f, 0.75f, 32.05f);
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
        SetActorPos(local_3, 56.84f, 0.75f, 17.48f);
        if (local_4) {
            SetActorPos(local_4, 56.84f, 0.75f, 17.48f);
        }
        if (local_5) {
            SetActorPos(local_5, 56.84f, 0.75f, 17.48f);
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

sub_05377() {
    var local_2, local_3, local_4, local_5, local_6, local_7, local_8, local_9, local_10, local_11, local_12, local_13, local_14, local_15, local_16, local_17;
    sub_05211();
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
        AxisAngleToSceneRotation(0.012f, 0.994f, -0.102f, 3.154f);
        SetVecXYZ(31.94f, 1.21f, 63.65f);
        FaceToward(local_7, 31.94f, 1.21f, 63.65f);
        if (local_11) {
            FaceToward(local_11, 31.94f, 1.21f, 63.65f);
        }
        if (local_12) {
            FaceToward(local_12, 31.94f, 1.21f, 63.65f);
        }
        break;
    case 2:
        AxisAngleToSceneRotation(-0.114f, -0.998f, 0.098f, 1.592f);
        SetVecXYZ(0.2f, 1.29f, 32.05f);
        FaceToward(local_7, 0.2f, 1.29f, 32.05f);
        if (local_11) {
            FaceToward(local_11, 0.2f, 1.29f, 32.05f);
        }
        if (local_12) {
            FaceToward(local_12, 0.2f, 1.29f, 32.05f);
        }
        break;
    case 3:
        AxisAngleToSceneRotation(-0.173f, 0.977f, -0.119f, 1.063f);
        SetVecXYZ(59.7f, 1.33f, 15.97f);
        FaceToward(local_7, 59.7f, 1.33f, 15.97f);
        if (local_11) {
            FaceToward(local_11, 59.7f, 1.33f, 15.97f);
        }
        if (local_12) {
            FaceToward(local_12, 59.7f, 1.33f, 15.97f);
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
            StartScript(12451, local_7, local_6);
            break;
        case 1:
            StartScript(13535, local_7, local_6);
            break;
        case 2:
            StartScript(14920, local_7, local_6);
            break;
        case 3:
            StartScript(12729, local_7, local_6);
            break;
        case 4:
            StartScript(13132, local_7, local_6);
            break;
        case 7:
            StartScript(13854, local_7, local_6);
            break;
        case 8:
            StartScript(14061, local_7, local_6);
            break;
        case 5:
            StartScript(14268, local_7, local_6);
            break;
        case 6:
            StartScript(14594, local_7, local_6);
            break;
        case 9:
            StartScript(15134, local_7, local_6);
            break;
        case 10:
            StartScript(15358, local_7, local_6);
            if (local_11) {
                StartScript(15594, local_11, 0);
            }
            if (local_12) {
                StartScript(15594, local_12, 0);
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
            StartScript(15778, local_7, local_6);
            break;
        case 18:
            StartScript(16069, local_7, local_6);
            break;
        case 19:
            StartScript(16241, local_7, local_6);
            break;
        }
    } else if (local_14 == 7) {
        switch (local_17) {
        case 0:
            StartScript(12508, local_7, local_6);
            break;
        case 1:
            StartScript(13634, local_7, local_6);
            break;
        case 2:
            StartScript(15005, local_7, local_6);
            break;
        case 3:
            StartScript(12870, local_7, local_6);
            break;
        case 4:
            StartScript(13273, local_7, local_6);
            break;
        case 7:
            StartScript(13911, local_7, local_6);
            break;
        case 8:
            StartScript(14118, local_7, local_6);
            break;
        case 5:
            StartScript(14367, local_7, local_6);
            break;
        case 6:
            StartScript(14693, local_7, local_6);
            break;
        case 9:
            StartScript(15191, local_7, local_6);
            break;
        case 10:
            StartScript(15418, local_7, local_6);
            if (local_11) {
                StartScript(15641, local_11, 0);
            }
            if (local_12) {
                StartScript(15641, local_12, 0);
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
            StartScript(15877, local_7, local_6);
            break;
        case 18:
            StartScript(16112, local_7, local_6);
            break;
        case 19:
            StartScript(16305, local_7, local_6);
            break;
        }
    } else if (local_14 == 9) {
        switch (local_17) {
        case 0:
            StartScript(12586, local_7, local_6);
            break;
        case 1:
            StartScript(13691, local_7, local_6);
            break;
        case 2:
            StartScript(15020, local_7, local_6);
            break;
        case 3:
            StartScript(13011, local_7, local_6);
            break;
        case 4:
            StartScript(13414, local_7, local_6);
            break;
        case 7:
            StartScript(13968, local_7, local_6);
            break;
        case 8:
            StartScript(14175, local_7, local_6);
            break;
        case 5:
            StartScript(14445, local_7, local_6);
            break;
        case 6:
            StartScript(14771, local_7, local_6);
            break;
        case 9:
            StartScript(15248, local_7, local_6);
            break;
        case 10:
            StartScript(15478, local_7, local_6);
            if (local_11) {
                StartScript(15688, local_11, 0);
            }
            if (local_12) {
                StartScript(15688, local_12, 0);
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
            StartScript(15934, local_7, local_6);
            break;
        case 18:
            StartScript(16155, local_7, local_6);
            break;
        case 19:
            StartScript(16348, local_7, local_6);
            break;
        }
    } else if (local_14 == 10) {
        switch (local_17) {
        case 0:
            StartScript(12643, local_7, local_6);
            break;
        case 1:
            StartScript(13790, local_7, local_6);
            break;
        case 2:
            StartScript(15077, local_7, local_6);
            break;
        case 3:
            StartScript(13068, local_7, local_6);
            break;
        case 4:
            StartScript(13471, local_7, local_6);
            break;
        case 7:
            StartScript(14025, local_7, local_6);
            break;
        case 8:
            StartScript(14232, local_7, local_6);
            break;
        case 5:
            StartScript(14516, local_7, local_6);
            break;
        case 6:
            StartScript(14842, local_7, local_6);
            break;
        case 9:
            StartScript(15305, local_7, local_6);
            break;
        case 10:
            StartScript(15538, local_7, local_6);
            if (local_11) {
                StartScript(15735, local_11, 0);
            }
            if (local_12) {
                StartScript(15735, local_12, 0);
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
            StartScript(15991, local_7, local_6);
            break;
        case 18:
            StartScript(16198, local_7, local_6);
            break;
        case 19:
            StartScript(16391, local_7, local_6);
            break;
        }
    } else {
        switch (local_17) {
        case 0:
            StartScript(12686, local_7, local_6);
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
        sub_028DC(0, 1);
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
    AddToLevelTally(arg1);
    end;
}

event_3(arg0, arg1) {
    AddToLevelTally(arg1);
    UnlockBottleCap(17);
    end;
}

event_4(arg0, arg1) {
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

event_5(arg0, arg1) {
    HitLilyPad(GetActor(156));
    end;
}

event_6(arg0, arg1) {
    HitLilyPad(GetActor(159));
    end;
}

event_7(arg0, arg1) {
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
        sub_02B4B(arg0, 0);
        Wait(15);
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(127));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(162));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(163));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(164));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(165));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(166));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(167));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(168));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(169));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(170));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(171));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(172));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(173));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(174));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(175));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(176));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(177));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(178));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(179));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(180));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(181));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(182));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(183));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(184));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(213));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(214));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(215));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(216));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(217));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(218));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(219));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(220));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(221));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(222));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(223));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(224));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(225));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(226));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(227));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(228));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(229));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(230));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(231));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(232));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(233));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(236));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(237));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(240));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(241));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(244));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(245));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(248));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(249));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(252));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(253));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(254));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(257));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(258));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(259));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(260));
        Wait(30);
        break;
    case 6:
        sub_02B4B(arg0, 1);
        Wait(15);
        SetActorFlags(GetActor(127), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(162), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(163), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(164), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(165), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(166), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(167), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(168), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(169), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(170), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(171), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(172), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(173), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(174), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(175), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(176), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(177), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(178), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(179), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(180), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(181), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(182), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(183), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(184), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(213), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(214), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(215), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(216), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(217), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(218), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(219), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(220), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(221), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(222), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(223), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(224), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(225), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(226), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(227), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(228), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(229), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(230), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(231), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(232), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(233), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(236), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(237), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(240), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(241), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(244), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(245), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(248), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(249), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(252), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(253), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(254), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(257), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(258), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(259), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(260), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        Wait(30);
        break;
    }
    end;
}

event_8(arg0, arg1) {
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

event_9(arg0, arg1) {
    TryPickUpItem(GetActor(131), ActiveFrog());
    end;
}

event_10(arg0, arg1) {
    TryPickUpItem(GetActor(132), ActiveFrog());
    end;
}

event_11(arg0, arg1) {
    TryPickUpItem(GetActor(133), ActiveFrog());
    end;
}

event_12(arg0, arg1) {
    var local_2, local_3, local_4;
    if (CheckMusicEnabled()) {
        DispatchOneArgByFlag1(12, 1);
    }
    SetLevelDataField0x85F8(69);
    sub_02185();
    SetSkyDomePosition(32.0f, -10.0f, 32.0f);
    ClearBitFlagInRecordArray1(0);
    sub_0AD06();
    QueueActorSpawnB(GetActor(10), 70);
    QueueActorSpawnB(GetActor(11), 70);
    QueueActorSpawnB(GetActor(12), 70);
    QueueActorSpawnB(GetActor(13), 70);
    QueueActorSpawnB(GetActor(14), 70);
    QueueActorSpawnB(GetActor(15), 70);
    QueueActorSpawnB(GetActor(16), 70);
    QueueActorSpawnB(GetActor(17), 70);
    QueueActorSpawnB(GetActor(18), 70);
    InitActorCollisionShapeAndLevelExitCallback(50, 2.0f + 0.05f, 3.9f);
    InitActorCollisionShapeAndLevelExitCallback(51, 2.0f + 0.05f, 3.9f);
    InitActorCollisionShapeAndLevelExitCallback(52, 2.0f + 0.05f, 3.9f);
    InitActorCollisionShapeAndLevelExitCallback(53, 2.0f + 0.05f, 3.9f);
    InitActorCollisionShapeAndLevelExitCallback(54, 2.0f + 0.05f, 3.9f);
    local_4 = Random() % 2 + 1;
    LoadPickedActors(211, local_4);
    if (local_4 == 1) {
        SetActorFlags(GetActor(212), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    }
    PushCandidateActor(GetActor(50));
    PushCandidateActor(GetActor(51));
    PushCandidateActor(GetActor(52));
    PushCandidateActor(GetActor(53));
    PushCandidateActor(GetActor(54));
    PlaceActorsAtRandomCandidates(local_4);
    InitActorCode1F(GetActor(55), 50);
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
    InitActorCode1F(GetActor(76), 50);
    InitActorCode1F(GetActor(77), 50);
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
    InitActorCode1F(GetActor(127), 100);
    SetActorExtraDataBitFlag0x1F(GetActor(127));
    SetActorFlags(GetActor(127), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    InitActorCode1F(GetActor(162), 100);
    InitActorCode1F(GetActor(163), 100);
    InitActorCode1F(GetActor(164), 100);
    InitActorCode1F(GetActor(165), 100);
    InitActorCode1F(GetActor(166), 100);
    InitActorCode1F(GetActor(167), 100);
    InitActorCode1F(GetActor(168), 100);
    InitActorCode1F(GetActor(169), 100);
    InitActorCode1F(GetActor(170), 100);
    InitActorCode1F(GetActor(171), 100);
    InitActorCode1F(GetActor(172), 100);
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
    InitActorCode1F(GetActor(236), 50);
    InitActorCode1F(GetActor(237), 50);
    InitActorCode1F(GetActor(240), 50);
    InitActorCode1F(GetActor(241), 50);
    InitActorCode1F(GetActor(244), 50);
    InitActorCode1F(GetActor(245), 50);
    InitActorCode1F(GetActor(248), 50);
    InitActorCode1F(GetActor(249), 50);
    InitActorCode1F(GetActor(252), 50);
    InitActorCode1F(GetActor(253), 50);
    InitActorCode1F(GetActor(254), 50);
    InitActorCode1F(GetActor(257), 50);
    InitActorCode1F(GetActor(258), 50);
    InitActorCode1F(GetActor(259), 50);
    InitActorCode1F(GetActor(260), 50);
    SetActorExtraDataBitFlag0x1F(GetActor(162));
    SetActorExtraDataBitFlag0x1F(GetActor(163));
    SetActorExtraDataBitFlag0x1F(GetActor(164));
    SetActorExtraDataBitFlag0x1F(GetActor(165));
    SetActorExtraDataBitFlag0x1F(GetActor(166));
    SetActorExtraDataBitFlag0x1F(GetActor(167));
    SetActorExtraDataBitFlag0x1F(GetActor(168));
    SetActorExtraDataBitFlag0x1F(GetActor(169));
    SetActorExtraDataBitFlag0x1F(GetActor(170));
    SetActorExtraDataBitFlag0x1F(GetActor(171));
    SetActorExtraDataBitFlag0x1F(GetActor(172));
    SetActorExtraDataBitFlag0x1F(GetActor(173));
    SetActorExtraDataBitFlag0x1F(GetActor(174));
    SetActorExtraDataBitFlag0x1F(GetActor(175));
    SetActorExtraDataBitFlag0x1F(GetActor(176));
    SetActorExtraDataBitFlag0x1F(GetActor(177));
    SetActorExtraDataBitFlag0x1F(GetActor(178));
    SetActorExtraDataBitFlag0x1F(GetActor(179));
    SetActorExtraDataBitFlag0x1F(GetActor(180));
    SetActorExtraDataBitFlag0x1F(GetActor(181));
    SetActorExtraDataBitFlag0x1F(GetActor(182));
    SetActorExtraDataBitFlag0x1F(GetActor(183));
    SetActorExtraDataBitFlag0x1F(GetActor(184));
    SetActorExtraDataBitFlag0x1F(GetActor(213));
    SetActorExtraDataBitFlag0x1F(GetActor(214));
    SetActorExtraDataBitFlag0x1F(GetActor(215));
    SetActorExtraDataBitFlag0x1F(GetActor(216));
    SetActorExtraDataBitFlag0x1F(GetActor(217));
    SetActorExtraDataBitFlag0x1F(GetActor(218));
    SetActorExtraDataBitFlag0x1F(GetActor(219));
    SetActorExtraDataBitFlag0x1F(GetActor(220));
    SetActorExtraDataBitFlag0x1F(GetActor(221));
    SetActorExtraDataBitFlag0x1F(GetActor(222));
    SetActorExtraDataBitFlag0x1F(GetActor(223));
    SetActorExtraDataBitFlag0x1F(GetActor(224));
    SetActorExtraDataBitFlag0x1F(GetActor(225));
    SetActorExtraDataBitFlag0x1F(GetActor(226));
    SetActorExtraDataBitFlag0x1F(GetActor(227));
    SetActorExtraDataBitFlag0x1F(GetActor(228));
    SetActorExtraDataBitFlag0x1F(GetActor(229));
    SetActorExtraDataBitFlag0x1F(GetActor(230));
    SetActorExtraDataBitFlag0x1F(GetActor(231));
    SetActorExtraDataBitFlag0x1F(GetActor(232));
    SetActorExtraDataBitFlag0x1F(GetActor(233));
    SetActorExtraDataBitFlag0x1F(GetActor(236));
    SetActorExtraDataBitFlag0x1F(GetActor(237));
    SetActorExtraDataBitFlag0x1F(GetActor(240));
    SetActorExtraDataBitFlag0x1F(GetActor(241));
    SetActorExtraDataBitFlag0x1F(GetActor(244));
    SetActorExtraDataBitFlag0x1F(GetActor(245));
    SetActorExtraDataBitFlag0x1F(GetActor(248));
    SetActorExtraDataBitFlag0x1F(GetActor(249));
    SetActorExtraDataBitFlag0x1F(GetActor(252));
    SetActorExtraDataBitFlag0x1F(GetActor(253));
    SetActorExtraDataBitFlag0x1F(GetActor(254));
    SetActorExtraDataBitFlag0x1F(GetActor(257));
    SetActorExtraDataBitFlag0x1F(GetActor(258));
    SetActorExtraDataBitFlag0x1F(GetActor(259));
    SetActorExtraDataBitFlag0x1F(GetActor(260));
    SetActorFlags(GetActor(162), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(163), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(164), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(165), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(166), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(167), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(168), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(169), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(170), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(171), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(172), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(173), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(174), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(175), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(176), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(177), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(178), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(179), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(180), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(181), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(182), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(183), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(184), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(213), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(214), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(215), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(216), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(217), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(218), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(219), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(220), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(221), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(222), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(223), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(224), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(225), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(226), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(227), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(228), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(229), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(230), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(231), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(232), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(233), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(236), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(237), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(240), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(241), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(244), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(245), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(248), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(249), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(252), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(253), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(254), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(257), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(258), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(259), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(260), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    InitActorCode1F(GetActor(149), 100);
    InitActorCode1F(GetActor(150), 100);
    InitActorCode1F(GetActor(151), 100);
    SetActorFlags(GetActor(149), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(150), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(151), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    local_2 = AimZone();
    local_3 = StartZone();
    if (local_2 == 1 && local_3 == 2 || local_2 == 2 && local_3 == 1) {
        ClearActorFlags(GetActor(151), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    } else if (local_2 == 1 && local_3 == 3 || local_2 == 3 && local_3 == 1) {
        ClearActorFlags(GetActor(150), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    } else if (local_2 == 2 && local_3 == 3 || local_2 == 3 && local_3 == 2) {
        ClearActorFlags(GetActor(149), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    }
    InitLilyPad(GetActor(156), GetActor(159), 24689, 40.0f, 40.0f);
    SetActorExtraDataFloatField0x68(GetActor(156), 0.5f);
    SetLilyPadLaunch(GetActor(156), 2.5f, 73.0f);
    SetActorSubStateAnglesAt0x6C(GetActor(156), 3.0f, 0.3f, 3.0f);
    AttachType8ControllerActor(GetActor(157), 1);
    SetLilyPadTextures(GetActor(156), GetActor(157), 152, 153, 154, 155);
    InitLilyPad(GetActor(159), GetActor(156), 25024, 25.5f, 27.5f);
    SetActorExtraDataFloatField0x68(GetActor(159), 0.5f);
    SetLilyPadLaunch(GetActor(159), 2.5f, 73.0f);
    SetActorSubStateAnglesAt0x6C(GetActor(159), 3.0f, 0.3f, 3.0f);
    AttachType8ControllerActor(GetActor(160), 1);
    SetLilyPadTextures(GetActor(159), GetActor(160), 152, 153, 154, 155);
    ResetLinkedActorList(GetActor(134), GetActor(131), GetActor(128), GetActor(131));
    InitActorCode37Link(GetActor(128), GetActor(131));
    InitActorCode37Link(GetActor(129), GetActor(132));
    InitActorCode37Link(GetActor(130), GetActor(133));
    InitFly(205, 0, 0);
    InitFly(206, 0, 0);
    InitFly(207, 0, 0);
    sub_011D4(208);
    sub_011D4(209);
    sub_011D4(264);
    end;
}

sub_08275() {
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

sub_082DB(arg0) {
    var local_2, local_3, local_4;
    if (arg0 >= 0) {
        SetCpuAimPoint(arg0);
        local_2 = ReadSearchTableWord(arg0, 0);
        local_3 = ReadSearchTableWord(arg0, 1);
        local_4 = ReadSearchTableWord(arg0, 2);
        AimAt(local_2, local_3, local_4);
        sub_08946();
    } else {
        AimAtAimTarget();
        SetCpuAimPoint(-1);
        sub_08E7E();
    }
    EndCpuAim();
    return;
}

sub_08346(arg0) {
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

sub_08399(arg0) {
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

sub_08463(arg0) {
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

sub_084AD(arg0) {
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
                if (!(!sub_08346(local_7))) {
                    local_6 = AimDistanceXZ();
                    if (local_5 >= local_6 && sub_08876()) {
                        local_7 = sub_08463(local_6) + sub_08399(local_7);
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

sub_085A5(arg0) {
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
                    if (sub_08876()) {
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

sub_08724(arg0) {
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

sub_087F0() {
    var local_2, local_3, local_4;
    local_3 = ShotRange();
    local_4 = TargetDistanceXZ();
    if (local_3 > local_4) {
        if (local_4 * 0.5f > LandingDistanceXZ()) {
            sub_08E7E();
            g_landingDistance = LandingDistanceXZ();
            if (local_4 * 0.5f < g_landingDistance) {
                if (sub_08946()) {
                    return 1;
                }
            }
        } else {
            local_2 = sub_08946();
        }
    } else {
        local_2 = 0;
    }
    return local_2;
}

sub_08876() {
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
        sub_08CB7();
        local_3 = sub_08B62();
    }
    SetShotAngle(local_5);
    SetShotSpeed(local_6);
    local_2 = local_3;
    return local_2;
}

sub_08946() {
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
        sub_08CB7();
        sub_089DD();
        sub_08D78();
        CloseEventMessageWidget();
    }
    CloseEventMessageWidget();
    return;
}

sub_089DD() {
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
        sub_08C8F(g_landingDistance);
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
            sub_08E08();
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

sub_08C8F(arg0) {
    var local_2;
    local_2 = LandingToAimAngle();
    if (fabsf(local_2) >= 0.5f) {
        TurnAim(local_2);
    }
    return;
}

sub_08CB7() {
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

sub_08D78() {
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

sub_08E08() {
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

sub_08E7E() {
    var local_2, local_3, local_4, local_5;
    g_aimDistance = AimDistanceXZ();
    g_landingDistance = LandingDistanceXZ();
    local_2 = g_landingDistance;
    local_4 = ShotAngle();
    do {
        local_3 = local_2;
        local_5 = local_4;
        local_4 = AddShotAngle(-1.0f);
        sub_08C8F(local_2);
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
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1011;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_087F0()) {
            local_2 = sub_084AD(10.0f);
        }
        break;
    case 1:
        if (!sub_087F0()) {
            local_2 = sub_084AD(10.0f);
        }
        break;
    case 2:
        if (!sub_087F0()) {
            local_2 = sub_084AD(10.0f);
        }
        break;
    case 3:
        if (!sub_087F0()) {
            local_2 = sub_084AD(10.0f);
        }
        break;
    case 4:
        if (!sub_087F0()) {
            local_2 = sub_084AD(10.0f);
        }
        break;
    case 5:
        if (!sub_087F0()) {
            local_2 = sub_084AD(10.0f);
        }
        break;
    case 6:
        if (!sub_087F0()) {
            local_2 = sub_08724(10.0f);
        }
        break;
    case 7:
        if (!sub_087F0()) {
            local_2 = sub_08724(10.0f);
        }
        break;
    }
    sub_082DB(1 | HI);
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
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1011;
    g_preferredDistance = 18.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_087F0()) {
            local_2 = sub_084AD(10.0f);
        }
        break;
    case 1:
        if (!sub_087F0()) {
            local_2 = sub_084AD(10.0f);
        }
        break;
    case 2:
        if (!sub_087F0()) {
            local_2 = sub_084AD(10.0f);
        }
        break;
    case 3:
        if (!sub_087F0()) {
            local_2 = sub_084AD(10.0f);
        }
        break;
    case 4:
        if (!sub_087F0()) {
            local_2 = sub_084AD(10.0f);
        }
        break;
    case 5:
        if (!sub_087F0()) {
            local_2 = sub_084AD(10.0f);
        }
        break;
    case 6:
        if (!sub_087F0()) {
            local_2 = sub_08724(10.0f);
        }
        break;
    case 7:
        if (!sub_087F0()) {
            local_2 = sub_08724(10.0f);
        }
        break;
    }
    sub_082DB(1 | HI);
    end;
}

event_15(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.97f + RandomFloat() * 0.02f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1015;
    g_likedKind2 = 1000;
    g_likedKind3 = 1005;
    g_likedKind4 = 1029;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1011;
    g_preferredDistance = 0;
    sub_08275();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_084AD(90.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_084AD(50.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_084AD(45.0f);
        break;
    case 3:
        local_2 = sub_084AD(45.0f);
        break;
    case 4:
        if (!sub_087F0()) {
            local_2 = sub_084AD(15.0f);
        }
        break;
    case 5:
        if (!sub_087F0()) {
            local_2 = sub_084AD(15.0f);
        }
        break;
    case 6:
        if (!sub_087F0()) {
            local_2 = sub_08724(15.0f);
        }
        break;
    case 7:
        if (!sub_087F0()) {
            local_2 = sub_08724(15.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_082DB(local_2);
    end;
}

event_16(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.97f + RandomFloat() * 0.02f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 1011;
    g_likedKind3 = 1020;
    g_likedKind4 = 1030;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_084AD(90.0f);
        break;
    case 1:
        local_2 = sub_084AD(45.0f);
        break;
    case 2:
        local_2 = sub_084AD(45.0f);
        break;
    case 3:
        if (!sub_087F0()) {
            local_2 = sub_084AD(40.0f);
        }
        break;
    case 4:
        if (!sub_087F0()) {
            local_2 = sub_084AD(30.0f);
        }
        break;
    case 5:
        if (!sub_087F0()) {
            local_2 = sub_084AD(30.0f);
        }
        break;
    case 6:
        if (!sub_087F0()) {
            local_2 = sub_084AD(30.0f);
        }
        break;
    case 7:
        if (!sub_087F0()) {
            local_2 = sub_084AD(30.0f);
        }
        break;
    }
    sub_082DB(local_2);
    end;
}

event_17(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1007;
    g_likedKind2 = 1029;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1015;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_084AD(90.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_084AD(60.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_084AD(20.0f);
        break;
    case 3:
        local_2 = sub_084AD(20.0f);
        break;
    case 4:
        if (!sub_087F0()) {
            local_2 = sub_084AD(15.0f);
        }
        break;
    case 5:
        if (!sub_087F0()) {
            local_2 = sub_084AD(15.0f);
        }
        break;
    case 6:
        if (!sub_087F0()) {
            local_2 = sub_084AD(10.0f);
        }
        break;
    case 7:
        if (!sub_087F0()) {
            local_2 = sub_084AD(10.0f);
        }
        break;
    }
    sub_082DB(local_2);
    end;
}

event_18(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.97f + RandomFloat() * 0.02f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 1011;
    g_likedKind3 = 1020;
    g_likedKind4 = 1030;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_084AD(90.0f);
        break;
    case 1:
        local_2 = sub_084AD(45.0f);
        break;
    case 2:
        g_preferredDistance = 20.0f;
        local_2 = sub_084AD(45.0f);
        break;
    case 3:
        local_2 = sub_084AD(40.0f);
        break;
    case 4:
        if (!sub_087F0()) {
            local_2 = sub_084AD(30.0f);
        }
        break;
    case 5:
        if (!sub_087F0()) {
            local_2 = sub_084AD(30.0f);
        }
        break;
    case 6:
        if (!sub_087F0()) {
            local_2 = sub_084AD(30.0f);
        }
        break;
    case 7:
        if (!sub_087F0()) {
            local_2 = sub_084AD(30.0f);
        }
        break;
    }
    sub_082DB(local_2);
    end;
}

event_19(arg0, arg1) {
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
    g_dislikedKind2 = 1027;
    g_preferredDistance = 20.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 10 + 11);
        local_2 = sub_084AD(70.0f);
        break;
    case 1:
        if (!sub_087F0()) {
            local_2 = sub_085A5(30.0f);
        }
        break;
    case 2:
        if (!sub_087F0()) {
            local_2 = sub_084AD(30.0f);
        }
        break;
    case 3:
        if (!sub_087F0()) {
            local_2 = sub_084AD(30.0f);
        }
        break;
    case 4:
        if (!sub_087F0()) {
            local_2 = sub_084AD(30.0f);
        }
        break;
    case 5:
        if (!sub_087F0()) {
            local_2 = sub_084AD(30.0f);
        }
        break;
    case 6:
        if (!sub_087F0()) {
            local_2 = sub_084AD(30.0f);
        }
        break;
    case 7:
        if (!sub_087F0()) {
            local_2 = sub_084AD(30.0f);
        }
        break;
    }
    sub_082DB(local_2);
    end;
}

event_20(arg0, arg1) {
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
    sub_08275();
    local_3 = ActivePlayerField00();
    if (local_3 >= 2) {
        if (PlayerScore(arg0) + 700 < g_bestHumanScore) {
            SetPlayerField88(arg0, 36608);
            sub_08F00(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 10 + 4);
        local_2 = sub_084AD(90.0f);
        break;
    case 1:
        local_2 = sub_084AD(60.0f);
        break;
    case 2:
        local_2 = sub_084AD(45.0f);
        break;
    case 3:
        local_2 = sub_084AD(30.0f);
        break;
    case 4:
        if (!sub_087F0()) {
            local_2 = sub_08724(20.0f);
        }
        break;
    case 5:
        if (!sub_087F0()) {
            local_2 = sub_08724(10.0f);
        }
        break;
    case 6:
        if (!sub_087F0()) {
            local_2 = sub_08724(10.0f);
        }
        break;
    case 7:
        if (!sub_087F0()) {
            local_2 = sub_08724(180.0f);
        }
        break;
    }
    sub_082DB(local_2);
    end;
}

event_21(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1028;
    g_likedKind2 = 1029;
    g_likedKind3 = 1020;
    g_likedKind4 = 1015;
    g_dislikedKind1 = 1011;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    sub_08275();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_084AD(180.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_084AD(30.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_084AD(20.0f);
        break;
    case 3:
        g_preferredDistance = 0;
        local_2 = sub_084AD(20.0f);
        break;
    case 4:
        if (!sub_087F0()) {
            local_2 = sub_084AD(10.0f);
        }
        break;
    case 5:
        if (!sub_087F0()) {
            local_2 = sub_084AD(10.0f);
        }
        break;
    case 6:
        if (!sub_087F0()) {
            local_2 = sub_08724(10.0f);
        }
        break;
    case 7:
        if (!sub_087F0()) {
            local_2 = sub_08724(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_082DB(local_2);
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
        local_2 = sub_084AD(45.0f);
        break;
    case 1:
        local_2 = sub_084AD(45.0f);
        break;
    case 2:
        local_2 = sub_084AD(45.0f);
        break;
    case 3:
        if (!sub_087F0()) {
            local_2 = sub_08724(20.0f);
        }
        break;
    case 4:
        if (!sub_087F0()) {
            local_2 = sub_08724(10.0f);
        }
        break;
    case 5:
        if (!sub_087F0()) {
            local_2 = sub_08724(10.0f);
        }
        break;
    case 6:
        if (!sub_087F0()) {
            local_2 = sub_08724(10.0f);
        }
        break;
    case 7:
        if (!sub_087F0()) {
            local_2 = sub_08724(180.0f);
        }
        break;
    }
    sub_082DB(local_2);
    end;
}

event_23(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 1029;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 0;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    sub_08275();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_084AD(180.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_084AD(90.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_084AD(45.0f);
        break;
    case 3:
        if (!sub_087F0()) {
            local_2 = sub_084AD(30.0f);
        }
        break;
    case 4:
        if (!sub_087F0()) {
            local_2 = sub_084AD(30.0f);
        }
        break;
    case 5:
        if (!sub_087F0()) {
            local_2 = sub_084AD(15.0f);
        }
        break;
    case 6:
        if (!sub_087F0()) {
            local_2 = sub_084AD(15.0f);
        }
        break;
    case 7:
        if (!sub_087F0()) {
            local_2 = sub_084AD(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_082DB(local_2);
    end;
}

event_24(arg0, arg1) {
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
        local_2 = sub_084AD(80.0f);
        break;
    case 1:
        local_2 = sub_084AD(180.0f);
        break;
    case 2:
        local_2 = sub_084AD(180.0f);
        break;
    case 3:
        if (!sub_087F0()) {
            local_2 = sub_08724(20.0f);
        }
        break;
    case 4:
        if (!sub_087F0()) {
            local_2 = sub_08724(10.0f);
        }
        break;
    case 5:
        if (!sub_087F0()) {
            local_2 = sub_08724(10.0f);
        }
        break;
    case 6:
        if (!sub_087F0()) {
            local_2 = sub_08724(10.0f);
        }
        break;
    case 7:
        if (!sub_087F0()) {
            local_2 = sub_08724(180.0f);
        }
        break;
    }
    sub_082DB(local_2);
    end;
}

event_25(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.97f + RandomFloat() * 0.02f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 1011;
    g_likedKind3 = 1020;
    g_likedKind4 = 1030;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_084AD(90.0f);
        break;
    case 1:
        g_preferredDistance = 20.0f;
        local_2 = sub_084AD(45.0f);
        break;
    case 2:
        local_2 = sub_084AD(45.0f);
        break;
    case 3:
        if (!sub_087F0()) {
            local_2 = sub_084AD(40.0f);
        }
        break;
    case 4:
        if (!sub_087F0()) {
            local_2 = sub_084AD(30.0f);
        }
        break;
    case 5:
        if (!sub_087F0()) {
            local_2 = sub_084AD(30.0f);
        }
        break;
    case 6:
        if (!sub_087F0()) {
            local_2 = sub_084AD(30.0f);
        }
        break;
    case 7:
        if (!sub_087F0()) {
            local_2 = sub_084AD(30.0f);
        }
        break;
    }
    sub_082DB(local_2);
    end;
}

event_26(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1007;
    g_likedKind2 = 1029;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1027;
    g_dislikedKind2 = 1020;
    g_preferredDistance = 0;
    sub_08275();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_084AD(180.0f);
        break;
    case 1:
        g_preferredDistance = 18.0f;
        local_2 = sub_084AD(90.0f);
        break;
    case 2:
        g_preferredDistance = 18.0f;
        local_2 = sub_084AD(90.0f);
        break;
    case 3:
        g_preferredDistance = 18.0f;
        local_2 = sub_084AD(40.0f);
        break;
    case 4:
        if (!sub_087F0()) {
            local_2 = sub_084AD(15.0f);
        }
        break;
    case 5:
        if (!sub_087F0()) {
            local_2 = sub_084AD(15.0f);
        }
        break;
    case 6:
        if (!sub_087F0()) {
            local_2 = sub_084AD(10.0f);
        }
        break;
    case 7:
        if (!sub_087F0()) {
            local_2 = sub_084AD(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_082DB(local_2);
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
    g_dislikedKind1 = 1006;
    g_dislikedKind2 = 1007;
    g_preferredDistance = 20.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_084AD(180.0f);
        break;
    case 1:
        local_2 = sub_084AD(180.0f);
        break;
    case 2:
        local_2 = sub_084AD(180.0f);
        break;
    case 3:
        if (!sub_087F0()) {
            local_2 = sub_08724(20.0f);
        }
        break;
    case 4:
        if (!sub_087F0()) {
            local_2 = sub_08724(10.0f);
        }
        break;
    case 5:
        if (!sub_087F0()) {
            local_2 = sub_08724(10.0f);
        }
        break;
    case 6:
        if (!sub_087F0()) {
            local_2 = sub_08724(10.0f);
        }
        break;
    case 7:
        if (!sub_087F0()) {
            local_2 = sub_08724(180.0f);
        }
        break;
    }
    sub_082DB(local_2);
    end;
}

event_28(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 1007;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1011;
    g_preferredDistance = 0;
    sub_08275();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_084AD(50.0f);
        break;
    case 1:
        SetCpuPowerTarget(0.6f + RandomFloat() * 0.15f);
        g_preferredDistance = 0;
        local_2 = sub_084AD(60.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_084AD(1.0f);
        break;
    case 3:
        g_preferredDistance = 0;
        local_2 = sub_084AD(1.0f);
        break;
    case 4:
        local_2 = sub_084AD(10.0f);
        break;
    case 5:
        local_2 = sub_084AD(10.0f);
        break;
    case 6:
        local_2 = sub_084AD(10.0f);
        break;
    case 7:
        local_2 = sub_084AD(10.0f);
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_082DB(local_2);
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
        local_2 = sub_084AD(180.0f);
        break;
    case 1:
        local_2 = sub_084AD(180.0f);
        break;
    case 2:
        local_2 = sub_084AD(180.0f);
        break;
    case 3:
        local_2 = sub_08724(20.0f);
        break;
    case 4:
        local_2 = sub_08724(10.0f);
        break;
    case 5:
        local_2 = sub_08724(10.0f);
        break;
    case 6:
        local_2 = sub_08724(10.0f);
        break;
    case 7:
        local_2 = sub_08724(180.0f);
        break;
    }
    sub_082DB(local_2);
    end;
}

event_30(arg0, arg1) {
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
    sub_08275();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_084AD(90.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_084AD(90.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_084AD(30.0f);
        break;
    case 3:
        local_2 = sub_084AD(30.0f);
        break;
    case 4:
        local_2 = sub_084AD(45.0f);
        break;
    case 5:
        local_2 = sub_084AD(45.0f);
        break;
    case 6:
        local_2 = sub_08724(45.0f);
        break;
    case 7:
        local_2 = sub_08724(45.0f);
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_082DB(local_2);
    end;
}

event_31(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1027;
    g_dislikedKind2 = 1029;
    g_preferredDistance = 20.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_084AD(60.0f);
        break;
    case 1:
        local_2 = sub_084AD(30.0f);
        break;
    case 2:
        local_2 = sub_084AD(10.0f);
        break;
    case 3:
        local_2 = sub_08724(20.0f);
        break;
    case 4:
        local_2 = sub_08724(10.0f);
        break;
    case 5:
        local_2 = sub_08724(10.0f);
        break;
    case 6:
        local_2 = sub_08724(10.0f);
        break;
    case 7:
        local_2 = sub_08724(180.0f);
        break;
    }
    sub_082DB(local_2);
    end;
}

event_32(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.97f + RandomFloat() * 0.02f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 1011;
    g_likedKind3 = 1020;
    g_likedKind4 = 1030;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
        g_preferredDistance = 20.0f;
        local_2 = sub_084AD(90.0f);
        break;
    case 1:
        local_2 = sub_084AD(45.0f);
        break;
    case 2:
        g_preferredDistance = 20.0f;
        local_2 = sub_084AD(60.0f);
        break;
    case 3:
        SetCpuPowerTarget(0.96f + RandomFloat() * 0.01f);
        g_preferredDistance = 20.0f;
        local_2 = sub_084AD(15.0f);
        break;
    case 4:
        local_2 = sub_084AD(15.0f);
        break;
    case 5:
        local_2 = sub_084AD(30.0f);
        break;
    case 6:
        if (!sub_087F0()) {
            local_2 = sub_084AD(30.0f);
        }
        break;
    case 7:
        if (!sub_087F0()) {
            local_2 = sub_084AD(30.0f);
        }
        break;
    }
    sub_082DB(local_2);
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
    g_dislikedKind1 = 1027;
    g_dislikedKind2 = 1029;
    g_preferredDistance = 20.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_084AD(60.0f);
        break;
    case 1:
        local_2 = sub_084AD(30.0f);
        break;
    case 2:
        local_2 = sub_084AD(30.0f);
        break;
    case 3:
        local_2 = sub_08724(20.0f);
        break;
    case 4:
        local_2 = sub_08724(10.0f);
        break;
    case 5:
        local_2 = sub_08724(10.0f);
        break;
    case 6:
        local_2 = sub_08724(10.0f);
        break;
    case 7:
        if (!sub_087F0()) {
            local_2 = sub_08724(180.0f);
        }
        break;
    }
    sub_082DB(local_2);
    end;
}

event_34(arg0, arg1) {
    var local_2, local_3, local_4;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.96f + RandomFloat() * 0.03f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 0;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 1027;
    g_preferredDistance = 20.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_4 = Random() % 10 + 1;
        if (local_4 < 4) {
            g_preferredDistance = 0;
        } else {
            g_preferredDistance = 20.0f;
        }
        local_2 = sub_084AD(70.0f);
        break;
    case 1:
        local_2 = sub_085A5(30.0f);
        break;
    case 2:
        local_2 = sub_084AD(30.0f);
        break;
    case 3:
        local_2 = sub_084AD(30.0f);
        break;
    case 4:
        local_2 = sub_084AD(30.0f);
        break;
    case 5:
        local_2 = sub_084AD(30.0f);
        break;
    case 6:
        local_2 = sub_084AD(30.0f);
        break;
    case 7:
        if (!sub_087F0()) {
            local_2 = sub_084AD(30.0f);
        }
        break;
    }
    sub_082DB(local_2);
    end;
}

sub_0AD06() {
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
                    local_5 = 38350;
                    break;
                case 1:
                    local_5 = 38350;
                    break;
                case 2:
                    local_5 = 38701;
                    break;
                case 3:
                    local_5 = 38701;
                    break;
                case 4:
                    local_5 = 37297;
                    break;
                case 5:
                    local_5 = 38350;
                    break;
                case 6:
                    local_5 = 37297;
                    break;
                case 7:
                    local_5 = 38015;
                    break;
                case 8:
                    local_5 = 38701;
                    break;
                case 9:
                    local_5 = 38350;
                    break;
                case 10:
                    local_5 = 38701;
                    break;
                case 11:
                    local_5 = 37297;
                    break;
                case 12:
                    local_5 = 38015;
                    break;
                case 13:
                    local_5 = 38015;
                    break;
                case 14:
                    local_5 = 38350;
                    break;
                case 15:
                    local_5 = 38701;
                    break;
                case 16:
                    local_5 = 38350;
                    break;
                case 17:
                    local_5 = 38015;
                    break;
                case 18:
                    local_5 = 38350;
                    break;
                case 19:
                    local_5 = 38701;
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
                    local_5 = 37663;
                    break;
                case 1:
                    local_5 = 39825;
                    break;
                case 2:
                    local_5 = 38701;
                    break;
                case 3:
                    local_5 = 38701;
                    break;
                case 4:
                    local_5 = 37663;
                    break;
                case 5:
                    local_5 = 37663;
                    break;
                case 6:
                    local_5 = 38701;
                    break;
                case 7:
                    local_5 = 38701;
                    break;
                case 8:
                    local_5 = 37663;
                    break;
                case 9:
                    local_5 = 37663;
                    break;
                case 10:
                    local_5 = 38701;
                    break;
                case 11:
                    local_5 = 38701;
                    break;
                case 12:
                    local_5 = 37663;
                    break;
                case 13:
                    local_5 = 39825;
                    break;
                case 14:
                    local_5 = 38701;
                    break;
                case 15:
                    local_5 = 38701;
                    break;
                case 16:
                    local_5 = 37663;
                    break;
                case 17:
                    local_5 = 38701;
                    break;
                case 18:
                    local_5 = 37663;
                    break;
                case 19:
                    local_5 = 38701;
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
                    local_5 = 40863;
                    break;
                case 1:
                    local_5 = 37663;
                    break;
                case 2:
                    local_5 = 38701;
                    break;
                case 3:
                    local_5 = 38701;
                    break;
                case 4:
                    local_5 = 37663;
                    break;
                case 5:
                    local_5 = 38701;
                    break;
                case 6:
                    local_5 = 40157;
                    break;
                case 7:
                    local_5 = 38701;
                    break;
                case 8:
                    local_5 = 37663;
                    break;
                case 9:
                    local_5 = 38701;
                    break;
                case 10:
                    local_5 = 40157;
                    break;
                case 11:
                    local_5 = 38701;
                    break;
                case 12:
                    local_5 = 37663;
                    break;
                case 13:
                    local_5 = 40157;
                    break;
                case 14:
                    local_5 = 38701;
                    break;
                case 15:
                    local_5 = 37663;
                    break;
                case 16:
                    local_5 = 38701;
                    break;
                case 17:
                    local_5 = 40157;
                    break;
                case 18:
                    local_5 = 37663;
                    break;
                case 19:
                    local_5 = 38701;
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
                    local_5 = 37663;
                    break;
                case 1:
                    local_5 = 37663;
                    break;
                case 2:
                    local_5 = 38701;
                    break;
                case 3:
                    local_5 = 41221;
                    break;
                case 4:
                    local_5 = 38701;
                    break;
                case 5:
                    local_5 = 37663;
                    break;
                case 6:
                    local_5 = 41221;
                    break;
                case 7:
                    local_5 = 38701;
                    break;
                case 8:
                    local_5 = 37663;
                    break;
                case 9:
                    local_5 = 41221;
                    break;
                case 10:
                    local_5 = 37663;
                    break;
                case 11:
                    local_5 = 41221;
                    break;
                case 12:
                    local_5 = 38701;
                    break;
                case 13:
                    local_5 = 38701;
                    break;
                case 14:
                    local_5 = 37663;
                    break;
                case 15:
                    local_5 = 38701;
                    break;
                case 16:
                    local_5 = 37663;
                    break;
                case 17:
                    local_5 = 41221;
                    break;
                case 18:
                    local_5 = 37663;
                    break;
                case 19:
                    local_5 = 38701;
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
                    local_5 = 37663;
                    break;
                case 1:
                    local_5 = 37663;
                    break;
                case 2:
                    local_5 = 38701;
                    break;
                case 3:
                    local_5 = 38701;
                    break;
                case 4:
                    local_5 = 41928;
                    break;
                case 5:
                    local_5 = 41928;
                    break;
                case 6:
                    local_5 = 37663;
                    break;
                case 7:
                    local_5 = 38701;
                    break;
                case 8:
                    local_5 = 37663;
                    break;
                case 9:
                    local_5 = 41928;
                    break;
                case 10:
                    local_5 = 37663;
                    break;
                case 11:
                    local_5 = 38701;
                    break;
                case 12:
                    local_5 = 37663;
                    break;
                case 13:
                    local_5 = 41928;
                    break;
                case 14:
                    local_5 = 38701;
                    break;
                case 15:
                    local_5 = 41928;
                    break;
                case 16:
                    local_5 = 37663;
                    break;
                case 17:
                    local_5 = 38701;
                    break;
                case 18:
                    local_5 = 37663;
                    break;
                case 19:
                    local_5 = 38701;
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
                    local_5 = 42945;
                    break;
                case 1:
                    local_5 = 43243;
                    break;
                case 2:
                    local_5 = 43955;
                    break;
                case 3:
                    local_5 = 43955;
                    break;
                case 4:
                    local_5 = 42945;
                    break;
                case 5:
                    local_5 = 43243;
                    break;
                case 6:
                    local_5 = 43955;
                    break;
                case 7:
                    local_5 = 43955;
                    break;
                case 8:
                    local_5 = 42945;
                    break;
                case 9:
                    local_5 = 43243;
                    break;
                case 10:
                    local_5 = 43955;
                    break;
                case 11:
                    local_5 = 43955;
                    break;
                case 12:
                    local_5 = 42945;
                    break;
                case 13:
                    local_5 = 43243;
                    break;
                case 14:
                    local_5 = 43650;
                    break;
                case 15:
                    local_5 = 43955;
                    break;
                case 16:
                    local_5 = 42945;
                    break;
                case 17:
                    local_5 = 43650;
                    break;
                case 18:
                    local_5 = 42945;
                    break;
                case 19:
                    local_5 = 43955;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    }
    return;
}
