// city1.db: 31 events, 38 subroutines (tools/kerovm_decompile.py)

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

sub_016E0(arg0, arg1, arg2, arg3, arg4, arg5) {
    StartSceneViewDuel(arg0, arg1, arg2, arg3, arg4, 0, arg5, 1);
    return;
}

sub_0171E(arg0, arg1, arg2, arg3, arg4, arg5, arg6) {
    StartSceneViewDuel(arg0, arg1, arg2, arg3, arg4, arg5, arg6, 0);
    return;
}

sub_017F2(arg0) {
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
            sub_0537A();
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

sub_01BA9() {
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

sub_01FA8(arg0) {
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

sub_02FF1(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = ActiveFrog();
    local_3 = UpdateLevelTallySoundAndCounter(24, arg1);
    local_4 = SpawnNumberPopup(0, 2, 0, local_3, local_2);
    SetNumberPopupMode(local_4, 1, 3.0f, 0);
    SetActorPos(local_4, 0, 1.0f, 0);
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
        SetActorPos(local_3, 5.98f, 1.0f, 5.99f);
        if (local_4) {
            SetActorPos(local_4, 5.98f, 1.0f, 5.99f);
        }
        if (local_5) {
            SetActorPos(local_5, 5.98f, 1.0f, 5.99f);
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
        SetActorPos(local_3, 20.43f, -3.0f, 40.78f);
        if (local_4) {
            SetActorPos(local_4, 20.43f, -3.0f, 40.78f);
        }
        if (local_5) {
            SetActorPos(local_5, 20.43f, -3.0f, 40.78f);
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
        SetActorPos(local_3, 54.25f, 4.0f, 49.25f);
        if (local_4) {
            SetActorPos(local_4, 54.25f, 4.0f, 49.25f);
        }
        if (local_5) {
            SetActorPos(local_5, 54.25f, 4.0f, 49.25f);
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

sub_0537A() {
    var local_2, local_3, local_4, local_5, local_6, local_7, local_8, local_9, local_10, local_11, local_12, local_13, local_14, local_15, local_16;
    sub_05211();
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
        AxisAngleToSceneRotation(-0.233f, -0.97f, 0.064f, 0.817f);
        SetVecXYZ(3.28f, 1.77f, 3.4f);
        FaceToward(local_7, 3.28f, 1.77f, 3.4f);
        if (local_11) {
            FaceToward(local_11, 3.28f, 1.77f, 3.4f);
        }
        if (local_12) {
            FaceToward(local_12, 3.28f, 1.77f, 3.4f);
        }
        break;
    case 2:
        AxisAngleToSceneRotation(-0.127f, 0.974f, -0.182f, 1.876f);
        SetVecXYZ(23.62f, -1.29f, 41.61f);
        FaceToward(local_7, 23.62f, -1.29f, 41.61f);
        if (local_11) {
            FaceToward(local_11, 23.62f, -1.29f, 41.61f);
        }
        if (local_12) {
            FaceToward(local_12, 23.62f, -1.29f, 41.61f);
        }
        break;
    case 3:
        AxisAngleToSceneRotation(-0.046f, 0.992f, -0.112f, 2.193f);
        SetVecXYZ(56.58f, 4.73f, 51.23f);
        FaceToward(local_7, 56.58f, 4.73f, 51.23f);
        if (local_11) {
            FaceToward(local_11, 56.58f, 4.73f, 51.23f);
        }
        if (local_12) {
            FaceToward(local_12, 56.58f, 4.73f, 51.23f);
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
        switch (local_16) {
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
        switch (local_16) {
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
        switch (local_16) {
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
        switch (local_16) {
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
    sub_017F2(arg0);
    end;
}

event_1(arg0, arg1) {
    var local_2, local_3;
    local_2 = GetActivePlayer();
    switch (arg0) {
    case 0:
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
    case 9:
        sub_02F26(0, 0);
        break;
    }
    end;
}

event_2(arg0, arg1) {
    var local_4, local_5, local_6, local_7, local_8, local_9, local_10, local_11, local_12, local_13, local_14;
    local_6 = GetActivePlayer();
    local_5 = ActiveFrog();
    local_8 = ActorField0x1ABits(arg0);
    switch (arg1) {
    case 1:
        if (local_8 == 50) {
            local_7 = 270;
            local_10 = 4.3f;
            local_11 = 190.0f;
            local_12 = 4.0f;
            local_13 = 0.5f;
            local_14 = 0;
        } else if (local_8 == 51) {
            local_7 = 271;
            local_10 = 4.7f;
            local_11 = 190.0f;
            local_12 = 0.8f;
            local_13 = 0.8f;
            local_14 = 0.2f;
        } else if (local_8 == 52) {
            local_7 = 272;
            local_11 = 80.0f;
            local_12 = 330.0f;
            local_10 = 6.0f;
        } else if (local_8 == 53) {
            local_7 = 273;
            local_10 = 5.0f;
            local_11 = 190.0f;
            local_12 = 2.3f;
            local_13 = 0.8f;
            local_14 = 0;
        } else if (local_8 == 54) {
            local_7 = 274;
            local_10 = 6.0f;
            local_11 = 190.0f;
            local_12 = 0.8f;
            local_13 = 0.8f;
            local_14 = 0;
        } else if (local_8 == 55) {
            local_7 = 275;
            local_10 = 6.0f;
            local_11 = 190.0f;
            local_12 = 0.8f;
            local_13 = 0.8f;
            local_14 = 0;
        } else if (local_8 == 56) {
            local_7 = 276;
            local_10 = 6.0f;
            local_11 = 190.0f;
            local_12 = 0.8f;
            local_13 = 0.8f;
            local_14 = 0;
        } else if (local_8 == 57) {
            local_7 = 277;
            local_10 = 6.0f;
            local_11 = 190.0f;
            local_12 = 0.8f;
            local_13 = 0.8f;
            local_14 = 0;
        } else if (local_8 == 58) {
            local_7 = 278;
            local_10 = 5.0f;
            local_11 = 190.0f;
            local_12 = 3.3f;
            local_13 = 0.8f;
            local_14 = 0;
        } else if (local_8 == 59) {
            local_7 = 279;
            local_11 = 245.0f;
            local_12 = 330.0f;
            local_10 = 6.0f;
        } else if (local_8 == 60) {
            local_7 = 280;
            local_10 = 6.0f;
            local_11 = 190.0f;
            local_12 = 1.5f;
            local_13 = 0.8f;
            local_14 = 0;
        } else if (local_8 == 61) {
            local_7 = 281;
            local_10 = 5.5f;
            local_11 = 190.0f;
            local_12 = 0.8f;
            local_13 = 0.8f;
            local_14 = 0;
        } else if (local_8 == 62) {
            local_7 = 282;
            local_10 = 6.0f;
            local_11 = 190.0f;
            local_12 = 0.8f;
            local_13 = 0.8f;
            local_14 = 0;
        } else if (local_8 == 63) {
            local_7 = 283;
            local_11 = 225.0f;
            local_12 = 330.0f;
            local_10 = 6.0f;
        } else if (local_8 == 64) {
            local_7 = 284;
            local_10 = 6.0f;
            local_11 = 190.0f;
            local_12 = 0.8f;
            local_13 = 0.8f;
            local_14 = 0;
        } else if (local_8 == 149) {
            local_7 = 285;
            local_10 = 6.0f;
            local_11 = 190.0f;
            local_12 = 0.8f;
            local_13 = 0.8f;
            local_14 = 0;
        }
        SetActorFlags(GetActor(local_7), ACTOR_FLAG_DISABLED);
        StartSceneView(arg0, 1, 0);
        if (local_8 == 52 || local_8 == 59 || local_8 == 63) {
            SetCameraFollowTarget(arg0, 0);
            PlaceFollowViewEye(local_11, local_12, local_10);
            SetCameraMode(4);
            RefreshCameraLookAt();
        } else {
            sub_0171E(arg0, ActiveFrog(), local_10, local_11, local_12, local_13, local_14);
            SetCameraMode(18);
        }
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
            sub_02FF1(arg0, 5);
        } else if (local_4 == 0) {
            sub_02FF1(arg0, 5);
        } else if (local_4 < 2) {
            sub_02FF1(arg0, 4);
        } else if (local_4 < 10) {
            sub_02FF1(arg0, 3);
        } else if (local_4 < 20) {
            sub_02FF1(arg0, 2);
            if (GetSlotByteField0x84(local_6) != 7) {
                SetSlotByteField0x70(5);
            }
        } else if (local_4 < 30) {
            sub_02FF1(arg0, 1);
            if (GetSlotByteField0x84(local_6) != 7) {
                SetSlotByteField0x70(5);
            }
        } else {
            sub_02FF1(arg0, 0);
            if (GetSlotByteField0x84(local_6) != 7) {
                SetSlotByteField0x70(6);
            }
        }
        if (local_8 == 50) {
            local_9 = 241;
            sub_01FA8(0);
        } else if (local_8 == 51) {
            local_9 = 242;
            sub_01FA8(1);
        } else if (local_8 == 52) {
            local_9 = 243;
            sub_01FA8(2);
        } else if (local_8 == 53) {
            local_9 = 244;
            sub_01FA8(3);
        } else if (local_8 == 54) {
            local_9 = 245;
            sub_01FA8(4);
        } else if (local_8 == 55) {
            local_9 = 246;
            sub_01FA8(5);
        } else if (local_8 == 56) {
            local_9 = 247;
            sub_01FA8(6);
        } else if (local_8 == 57) {
            local_9 = 248;
            sub_01FA8(7);
        } else if (local_8 == 58) {
            local_9 = 249;
            sub_01FA8(8);
        } else if (local_8 == 59) {
            local_9 = 250;
            sub_01FA8(9);
        } else if (local_8 == 60) {
            local_9 = 251;
            sub_01FA8(10);
        } else if (local_8 == 61) {
            local_9 = 252;
            sub_01FA8(11);
        } else if (local_8 == 62) {
            local_9 = 253;
            sub_01FA8(12);
        } else if (local_8 == 63) {
            local_9 = 254;
            sub_01FA8(13);
        } else if (local_8 == 64) {
            local_9 = 255;
            sub_01FA8(14);
        } else if (local_8 == 149) {
            local_9 = 152;
            sub_01FA8(15);
        }
        ClearActorFlags(GetActor(local_9), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        Wait(3);
        HandOverSceneView(arg0, 0, 1);
        RefreshCameraLookAt();
        break;
    }
    end;
}

event_3(arg0, arg1) {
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

event_4(arg0, arg1) {
    var local_3, local_4;
    local_3 = GetActivePlayer();
    switch (arg1) {
    case 1:
        break;
    case 2:
        LinkRenderSlot(GetActor(98), ActiveFrog(), 1.0f);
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

event_6(arg0, arg1) {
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
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(177));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(178));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(179));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(180));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(181));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(182));
        Wait(30);
        break;
    case 6:
        sub_02B4B(arg0, 1);
        Wait(15);
        SetActorFlags(GetActor(177), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(178), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(179), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(180), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(181), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(GetActor(182), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        Wait(30);
        break;
    }
    end;
}

event_7(arg0, arg1) {
    TryPickUpItem(GetActor(262), ActiveFrog());
    end;
}

event_8(arg0, arg1) {
    TryPickUpItem(GetActor(263), ActiveFrog());
    end;
}

event_9(arg0, arg1) {
    TryPickUpItem(GetActor(264), ActiveFrog());
    end;
}

event_10(arg0, arg1) {
    TryPickUpItem(GetActor(265), ActiveFrog());
    end;
}

event_11(arg0, arg1) {
    TryPickUpItem(GetActor(266), ActiveFrog());
    end;
}

event_12(arg0, arg1) {
    TryPickUpItem(GetActor(267), ActiveFrog());
    end;
}

event_13(arg0, arg1) {
    var local_3, local_4;
    if (CheckMusicEnabled()) {
        DispatchOneArgByFlag1(7, 1);
    }
    SetLevelDataField0x85F8(68);
    sub_01BA9();
    SetSkyDomePosition(20.0f, 0, 20.0f);
    sub_09DFA();
    FlagsToChain(GetActor(606), GetActor(607));
    FlagsToChain(GetActor(608), GetActor(609));
    sub_078E0();
    InitBomb(GetActor(50), 3.0f);
    InitBomb(GetActor(51), 3.0f);
    InitBomb(GetActor(52), 3.0f);
    InitBomb(GetActor(53), 3.0f);
    InitBomb(GetActor(54), 3.0f);
    InitBomb(GetActor(55), 3.0f);
    InitBomb(GetActor(56), 3.0f);
    InitBomb(GetActor(57), 3.0f);
    InitBomb(GetActor(58), 3.0f);
    InitBomb(GetActor(59), 3.0f);
    InitBomb(GetActor(60), 3.0f);
    InitBomb(GetActor(61), 3.0f);
    InitBomb(GetActor(62), 3.0f);
    InitBomb(GetActor(63), 3.0f);
    InitBomb(GetActor(64), 3.0f);
    InitBomb(GetActor(149), 3.0f);
    SetActorField0x17AndExtraDataShortField0x56(80, 1.5f + 0.05f, 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(81, 2.0f + 0.05f, 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(83, 2.0f + 0.05f, 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(84, 2.0f + 0.05f, 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(85, 2.0f + 0.05f, 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(86, 1.51f + 0.05f, 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(87, 1.5f + 0.05f, 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(88, 1.5f + 0.05f, 5.0f);
    InitActorLink(GetActor(98), GetActor(99));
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
    sub_011D4(129);
    sub_011D4(130);
    sub_011D4(131);
    sub_011D4(132);
    sub_011D4(133);
    sub_011D4(134);
    sub_011D4(135);
    sub_011D4(136);
    sub_011D4(137);
    sub_011D4(138);
    sub_011D4(139);
    sub_011D4(140);
    sub_011D4(141);
    sub_011D4(142);
    sub_011D4(143);
    sub_011D4(144);
    sub_011D4(145);
    sub_011D4(146);
    sub_011D4(147);
    sub_011D4(148);
    InitActorCode1F(GetActor(150), 50);
    InitActorCode1F(GetActor(151), 50);
    InitActorCode1F(GetActor(153), 50);
    InitActorCode1F(GetActor(155), 10);
    InitActorCode1F(GetActor(156), 10);
    InitActorCode1F(GetActor(157), 10);
    InitActorCode1F(GetActor(158), 10);
    InitActorCode1F(GetActor(159), 50);
    InitActorCode1F(GetActor(160), 50);
    InitActorCode1F(GetActor(161), 50);
    InitActorCode1F(GetActor(163), 50);
    InitActorCode1F(GetActor(165), 50);
    InitActorCode1F(GetActor(166), 50);
    InitActorCode1F(GetActor(167), 50);
    InitActorCode1F(GetActor(168), 50);
    InitActorCode1F(GetActor(169), 50);
    InitActorCode1F(GetActor(170), 50);
    InitActorCode1F(GetActor(171), 50);
    InitActorCode1F(GetActor(172), 50);
    InitActorCode1F(GetActor(173), 200);
    InitActorCode1F(GetActor(203), 10);
    InitActorCode1F(GetActor(204), 10);
    InitActorCode1F(GetActor(205), 10);
    InitActorCode1F(GetActor(206), 10);
    InitActorCode1F(GetActor(207), 10);
    InitActorCode1F(GetActor(208), 10);
    InitActorCode1F(GetActor(209), 10);
    InitActorCode1F(GetActor(210), 10);
    InitActorCode1F(GetActor(211), 10);
    InitActorCode1F(GetActor(212), 10);
    InitActorCode1F(GetActor(213), 10);
    InitActorCode1F(GetActor(214), 10);
    InitActorCode1F(GetActor(215), 10);
    InitActorCode1F(GetActor(216), 10);
    InitActorCode1F(GetActor(217), 10);
    InitActorCode1F(GetActor(218), 10);
    InitActorCode1F(GetActor(219), 10);
    InitActorCode1F(GetActor(220), 10);
    InitActorCode1F(GetActor(221), 10);
    InitActorCode1F(GetActor(222), 10);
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
    InitActorCode1F(GetActor(89), 10);
    InitActorCode1F(GetActor(90), 10);
    InitActorCode1F(GetActor(91), 10);
    InitActorCode1F(GetActor(92), 10);
    InitActorCode1F(GetActor(93), 10);
    InitActorCode1F(GetActor(94), 10);
    InitActorCode1F(GetActor(95), 10);
    InitActorCode1F(GetActor(96), 10);
    InitActorCode1F(GetActor(97), 10);
    InitActorCode1F(GetActor(100), 10);
    InitActorCode1F(GetActor(101), 10);
    InitActorCode1F(GetActor(102), 10);
    InitActorCode1F(GetActor(103), 10);
    InitActorCode1F(GetActor(104), 10);
    InitActorCode1F(GetActor(105), 10);
    InitActorCode1F(GetActor(106), 10);
    InitActorCode1F(GetActor(107), 10);
    InitActorCode1F(GetActor(108), 10);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(109), 50);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(110), 50);
    InitActorCode1F(GetActor(111), 50);
    InitActorCode1F(GetActor(112), 50);
    InitActorCode1F(GetActor(113), 50);
    InitActorCode1F(GetActor(241), 100);
    InitActorCode1F(GetActor(242), 100);
    InitActorCode1F(GetActor(243), 100);
    InitActorCode1F(GetActor(244), 100);
    InitActorCode1F(GetActor(245), 100);
    InitActorCode1F(GetActor(246), 100);
    InitActorCode1F(GetActor(247), 100);
    InitActorCode1F(GetActor(248), 100);
    InitActorCode1F(GetActor(249), 100);
    InitActorCode1F(GetActor(250), 100);
    InitActorCode1F(GetActor(251), 100);
    InitActorCode1F(GetActor(252), 100);
    InitActorCode1F(GetActor(253), 100);
    InitActorCode1F(GetActor(254), 100);
    InitActorCode1F(GetActor(255), 100);
    InitActorCode1F(GetActor(152), 100);
    SetActorFlags(GetActor(241), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(242), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(243), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(244), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(245), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(246), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(247), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(248), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(249), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(250), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(251), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(252), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(253), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(254), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(255), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(152), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    InitActorCode1F(GetActor(177), 100);
    InitActorCode1F(GetActor(178), 100);
    InitActorCode1F(GetActor(179), 100);
    InitActorCode1F(GetActor(180), 100);
    InitActorCode1F(GetActor(181), 100);
    InitActorCode1F(GetActor(182), 100);
    SetActorExtraDataBitFlag0x1F(GetActor(177));
    SetActorExtraDataBitFlag0x1F(GetActor(178));
    SetActorExtraDataBitFlag0x1F(GetActor(179));
    SetActorExtraDataBitFlag0x1F(GetActor(180));
    SetActorExtraDataBitFlag0x1F(GetActor(181));
    SetActorExtraDataBitFlag0x1F(GetActor(182));
    SetActorFlags(GetActor(177), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(178), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(179), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(180), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(181), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(182), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    InitActorCode1F(GetActor(154), 100);
    InitActorCode1F(GetActor(162), 100);
    InitActorCode1F(GetActor(164), 100);
    SetActorFlags(GetActor(154), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(162), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(164), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    local_3 = AimZone();
    local_4 = StartZone();
    if (local_3 == 1 && local_4 == 2 || local_3 == 2 && local_4 == 1) {
        ClearActorFlags(GetActor(164), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    } else if (local_3 == 1 && local_4 == 3 || local_3 == 3 && local_4 == 1) {
        ClearActorFlags(GetActor(162), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    } else if (local_3 == 2 && local_4 == 3 || local_3 == 3 && local_4 == 2) {
        ClearActorFlags(GetActor(154), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    }
    InitCloud(GetActor(174), 26539, 0, GetActor(174), GetActor(175), GetActor(176));
    ResetLinkedActorList(GetActor(268), GetActor(269), GetActor(256), GetActor(262));
    InitActorCode37Link(GetActor(256), GetActor(262));
    InitActorCode37Link(GetActor(257), GetActor(263));
    InitActorCode37Link(GetActor(258), GetActor(264));
    InitActorCode37Link(GetActor(259), GetActor(265));
    InitActorCode37Link(GetActor(260), GetActor(266));
    InitActorCode37Link(GetActor(261), GetActor(267));
    end;
}

sub_078E0() {
    var local_2, local_3;
    QueueActorSpawnB(GetActor(10), 72);
    QueueActorSpawnB(GetActor(11), 71);
    QueueActorSpawnB(GetActor(12), 72);
    QueueActorSpawnB(GetActor(13), 72);
    QueueActorSpawnB(GetActor(14), 72);
    local_3 = GetActor(15);
    local_2 = AllocActor(5, local_3, -1);
    if (local_2) {
        ClearActorFlags(local_2, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        SetActorFlags(local_2, ACTOR_FLAG_DEFER_DRAW | ACTOR_FLAG_DYNAMIC);
        AllocTaskWithRateBlockAndSpawnTemplate(local_3, local_2, 0, 100, 69);
        SetTaskRadius(local_2, 0, 0.3f);
        SetTaskSpeedSpread(local_2, 0, 2.0f);
        SetTaskFlags(local_2, 0, PARTICLE_TASK_JITTER_ALONG_VELOCITY);
        AllocTaskWithRateBlockAndSpawnTemplate(local_3, local_2, 1, 100, 70);
        SetTaskRadius(local_2, 1, 0);
        SetTaskFlags(local_2, 1, PARTICLE_TASK_JITTER_ALONG_VELOCITY);
        SetTaskFlags(local_2, -1, PARTICLE_TASK_LOCAL_SPACE);
    }
    return;
}

sub_079DA() {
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

sub_07A40(arg0) {
    var local_2, local_3, local_4;
    if (arg0 >= 0) {
        SetCpuAimPoint(arg0);
        local_2 = ReadSearchTableWord(arg0, 0);
        local_3 = ReadSearchTableWord(arg0, 1);
        local_4 = ReadSearchTableWord(arg0, 2);
        AimAt(local_2, local_3, local_4);
        sub_080AB();
    } else {
        AimAtAimTarget();
        SetCpuAimPoint(-1);
        sub_085E3();
    }
    EndCpuAim();
    return;
}

sub_07AAB(arg0) {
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

sub_07AFE(arg0) {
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

sub_07BC8(arg0) {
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

sub_07C12(arg0) {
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
                if (!(!sub_07AAB(local_7))) {
                    local_6 = AimDistanceXZ();
                    if (local_5 >= local_6 && sub_07FDB()) {
                        local_7 = sub_07BC8(local_6) + sub_07AFE(local_7);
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

sub_07D0A(arg0) {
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
                    if (sub_07FDB()) {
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

sub_07E89(arg0) {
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

sub_07F55() {
    var local_2, local_3, local_4;
    local_3 = ShotRange();
    local_4 = TargetDistanceXZ();
    if (local_3 > local_4) {
        if (local_4 * 0.5f > LandingDistanceXZ()) {
            sub_085E3();
            g_landingDistance = LandingDistanceXZ();
            if (local_4 * 0.5f < g_landingDistance) {
                if (sub_080AB()) {
                    return 1;
                }
            }
        } else {
            local_2 = sub_080AB();
        }
    } else {
        local_2 = 0;
    }
    return local_2;
}

sub_07FDB() {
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
        sub_0841C();
        local_3 = sub_082C7();
    }
    SetShotAngle(local_5);
    SetShotSpeed(local_6);
    local_2 = local_3;
    return local_2;
}

sub_080AB() {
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
        sub_0841C();
        sub_08142();
        sub_084DD();
        CloseEventMessageWidget();
    }
    CloseEventMessageWidget();
    return;
}

sub_08142() {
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
        sub_083F4(g_landingDistance);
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
            sub_0856D();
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

sub_083F4(arg0) {
    var local_2;
    local_2 = LandingToAimAngle();
    if (fabsf(local_2) >= 0.5f) {
        TurnAim(local_2);
    }
    return;
}

sub_0841C() {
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

sub_084DD() {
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

sub_0856D() {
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

sub_085E3() {
    var local_2, local_3, local_4, local_5;
    g_aimDistance = AimDistanceXZ();
    g_landingDistance = LandingDistanceXZ();
    local_2 = g_landingDistance;
    local_4 = ShotAngle();
    do {
        local_3 = local_2;
        local_5 = local_4;
        local_4 = AddShotAngle(-1.0f);
        sub_083F4(local_2);
        SimulateShot();
        local_2 = LandingDistanceXZ();
    } while (local_2 > local_3 && local_2 < g_aimDistance);
    SetShotAngle(local_5);
    return;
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
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    case 1:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    case 2:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    case 3:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    case 4:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    case 5:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    case 6:
        if (!sub_07F55()) {
            local_2 = sub_07E89(10.0f);
        }
        break;
    case 7:
        if (!sub_07F55()) {
            local_2 = sub_07E89(10.0f);
        }
        break;
    }
    sub_07A40(1 | HI);
    end;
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
    g_dislikedKind2 = 1011;
    g_preferredDistance = 18.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    case 1:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    case 2:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    case 3:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    case 4:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    case 5:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    case 6:
        if (!sub_07F55()) {
            local_2 = sub_07E89(10.0f);
        }
        break;
    case 7:
        if (!sub_07F55()) {
            local_2 = sub_07E89(10.0f);
        }
        break;
    }
    sub_07A40(1 | HI);
    end;
}

event_16(arg0, arg1) {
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
    sub_079DA();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_07C12(60.0f);
        break;
    case 1:
        g_preferredDistance = 14.0f;
        local_2 = sub_07C12(45.0f);
        break;
    case 2:
        g_preferredDistance = 14.0f;
        local_2 = sub_07C12(45.0f);
        break;
    case 3:
        g_preferredDistance = 14.0f;
        local_2 = sub_07C12(30.0f);
        break;
    case 4:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    case 5:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    case 6:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    case 7:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_07A40(local_2);
    end;
}

event_17(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.96f + RandomFloat() * 0.04f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1015;
    g_likedKind2 = 1029;
    g_likedKind3 = 1028;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1011;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_07C12(45.0f);
        break;
    case 1:
        local_2 = sub_07C12(40.0f);
        break;
    case 2:
        local_2 = sub_07C12(40.0f);
        break;
    case 3:
        if (!sub_07F55()) {
            local_2 = sub_07C12(30.0f);
        }
        break;
    case 4:
        if (!sub_07F55()) {
            local_2 = sub_07C12(30.0f);
        }
        break;
    case 5:
        if (!sub_07F55()) {
            local_2 = sub_07C12(30.0f);
        }
        break;
    case 6:
        if (!sub_07F55()) {
            local_2 = sub_07C12(30.0f);
        }
        break;
    case 7:
        if (!sub_07F55()) {
            local_2 = sub_07C12(20.0f);
        }
        break;
    }
    sub_07A40(local_2);
    end;
}

event_18(arg0, arg1) {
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
        local_2 = sub_07C12(80.0f);
        break;
    case 1:
        local_2 = sub_07C12(180.0f);
        break;
    case 2:
        local_2 = sub_07C12(180.0f);
        break;
    case 3:
        if (!sub_07F55()) {
            local_2 = sub_07E89(20.0f);
        }
        break;
    case 4:
        if (!sub_07F55()) {
            local_2 = sub_07E89(10.0f);
        }
        break;
    case 5:
        if (!sub_07F55()) {
            local_2 = sub_07E89(10.0f);
        }
        break;
    case 6:
        if (!sub_07F55()) {
            local_2 = sub_07E89(10.0f);
        }
        break;
    case 7:
        if (!sub_07F55()) {
            local_2 = sub_07E89(180.0f);
        }
        break;
    }
    sub_07A40(local_2);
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
    g_dislikedKind1 = 1011;
    g_dislikedKind2 = 1028;
    g_preferredDistance = 20.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 10 + 11);
        local_2 = sub_07C12(40.0f);
        break;
    case 1:
        if (!sub_07F55()) {
            local_2 = sub_07D0A(30.0f);
        }
        break;
    case 2:
        if (!sub_07F55()) {
            local_2 = sub_07C12(30.0f);
        }
        break;
    case 3:
        if (!sub_07F55()) {
            local_2 = sub_07C12(30.0f);
        }
        break;
    case 4:
        if (!sub_07F55()) {
            local_2 = sub_07C12(30.0f);
        }
        break;
    case 5:
        if (!sub_07F55()) {
            local_2 = sub_07C12(30.0f);
        }
        break;
    case 6:
        if (!sub_07F55()) {
            local_2 = sub_07C12(30.0f);
        }
        break;
    case 7:
        if (!sub_07F55()) {
            local_2 = sub_07C12(30.0f);
        }
        break;
    }
    sub_07A40(local_2);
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
    sub_079DA();
    local_3 = ActivePlayerField00();
    if (local_3 >= 2) {
        if (PlayerScore(arg0) + 700 < g_bestHumanScore) {
            SetPlayerField88(arg0, 34405);
            sub_08665(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 10 + 4);
        local_2 = sub_07C12(90.0f);
        break;
    case 1:
        local_2 = sub_07C12(60.0f);
        break;
    case 2:
        local_2 = sub_07C12(45.0f);
        break;
    case 3:
        local_2 = sub_07C12(30.0f);
        break;
    case 4:
        if (!sub_07F55()) {
            local_2 = sub_07E89(20.0f);
        }
        break;
    case 5:
        if (!sub_07F55()) {
            local_2 = sub_07E89(10.0f);
        }
        break;
    case 6:
        if (!sub_07F55()) {
            local_2 = sub_07E89(10.0f);
        }
        break;
    case 7:
        if (!sub_07F55()) {
            local_2 = sub_07E89(180.0f);
        }
        break;
    }
    sub_07A40(local_2);
    end;
}

event_21(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1028;
    g_likedKind2 = 1031;
    g_likedKind3 = 1020;
    g_likedKind4 = 1015;
    g_dislikedKind1 = 1011;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    sub_079DA();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_07C12(180.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_07C12(150.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_07C12(90.0f);
        break;
    case 3:
        g_preferredDistance = 0;
        local_2 = sub_07C12(20.0f);
        break;
    case 4:
        if (!sub_07F55()) {
            local_2 = sub_07C12(20.0f);
        }
        break;
    case 5:
        if (!sub_07F55()) {
            local_2 = sub_07C12(15.0f);
        }
        break;
    case 6:
        if (!sub_07F55()) {
            local_2 = sub_07C12(15.0f);
        }
        break;
    case 7:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_07A40(local_2);
    end;
}

event_22(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.99f + RandomFloat() * 0);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 1004;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1011;
    g_dislikedKind2 = 1015;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_07C12(90.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_07C12(90.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_07C12(90.0f);
        break;
    case 3:
        g_preferredDistance = 0;
        local_2 = sub_07C12(90.0f);
        break;
    case 4:
        if (!sub_07F55()) {
            local_2 = sub_07C12(20.0f);
        }
        break;
    case 5:
        if (!sub_07F55()) {
            local_2 = sub_07C12(20.0f);
        }
        break;
    case 6:
        if (!sub_07F55()) {
            local_2 = sub_07C12(20.0f);
        }
        break;
    case 7:
        if (!sub_07F55()) {
            local_2 = sub_07C12(15.0f);
        }
        break;
    }
    sub_07A40(local_2);
    end;
}

event_23(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.95f + RandomFloat() * 0.04f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1000;
    g_likedKind2 = 1029;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1007;
    g_dislikedKind2 = 1027;
    g_preferredDistance = 14.0f;
    sub_079DA();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_07C12(40.0f);
        break;
    case 1:
        g_preferredDistance = 14.0f;
        local_2 = sub_07C12(30.0f);
        break;
    case 2:
        g_preferredDistance = 14.0f;
        local_2 = sub_07C12(30.0f);
        break;
    case 3:
        g_preferredDistance = 14.0f;
        local_2 = sub_07C12(30.0f);
        break;
    case 4:
        if (!sub_07F55()) {
            local_2 = sub_07C12(15.0f);
        }
        break;
    case 5:
        if (!sub_07F55()) {
            local_2 = sub_07C12(15.0f);
        }
        break;
    case 6:
        if (!sub_07F55()) {
            local_2 = sub_07C12(15.0f);
        }
        break;
    case 7:
        if (!sub_07F55()) {
            local_2 = sub_07C12(180.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_07A40(local_2);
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
        local_2 = sub_07C12(80.0f);
        break;
    case 1:
        local_2 = sub_07C12(180.0f);
        break;
    case 2:
        local_2 = sub_07C12(180.0f);
        break;
    case 3:
        if (!sub_07F55()) {
            local_2 = sub_07E89(20.0f);
        }
        break;
    case 4:
        if (!sub_07F55()) {
            local_2 = sub_07E89(10.0f);
        }
        break;
    case 5:
        if (!sub_07F55()) {
            local_2 = sub_07E89(10.0f);
        }
        break;
    case 6:
        if (!sub_07F55()) {
            local_2 = sub_07E89(10.0f);
        }
        break;
    case 7:
        if (!sub_07F55()) {
            local_2 = sub_07E89(180.0f);
        }
        break;
    }
    sub_07A40(local_2);
    end;
}

event_25(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.97f + RandomFloat() * 0.02f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1015;
    g_likedKind2 = 1029;
    g_likedKind3 = 1000;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1028;
    g_dislikedKind2 = 1011;
    g_preferredDistance = 0;
    sub_079DA();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_07C12(60.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_07C12(45.0f);
        break;
    case 2:
        if (!sub_07F55()) {
            local_2 = sub_07C12(20.0f);
        }
        break;
    case 3:
        if (!sub_07F55()) {
            local_2 = sub_07C12(20.0f);
        }
        break;
    case 4:
        if (!sub_07F55()) {
            local_2 = sub_07C12(15.0f);
        }
        break;
    case 5:
        if (!sub_07F55()) {
            local_2 = sub_07C12(15.0f);
        }
        break;
    case 6:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    case 7:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_07A40(local_2);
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
        local_2 = sub_07C12(180.0f);
        break;
    case 1:
        local_2 = sub_07C12(180.0f);
        break;
    case 2:
        local_2 = sub_07C12(180.0f);
        break;
    case 3:
        if (!sub_07F55()) {
            local_2 = sub_07E89(20.0f);
        }
        break;
    case 4:
        if (!sub_07F55()) {
            local_2 = sub_07E89(10.0f);
        }
        break;
    case 5:
        if (!sub_07F55()) {
            local_2 = sub_07E89(10.0f);
        }
        break;
    case 6:
        if (!sub_07F55()) {
            local_2 = sub_07E89(10.0f);
        }
        break;
    case 7:
        if (!sub_07F55()) {
            local_2 = sub_07E89(180.0f);
        }
        break;
    }
    sub_07A40(local_2);
    end;
}

event_27(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(90);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1004;
    g_likedKind2 = 1029;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    sub_079DA();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 0;
        local_2 = sub_07C12(180.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_07C12(320.0f);
        break;
    case 2:
        local_2 = sub_07C12(45.0f);
        break;
    case 3:
        local_2 = sub_07C12(45.0f);
        break;
    case 4:
        local_2 = sub_07C12(30.0f);
        break;
    case 5:
        if (!sub_07F55()) {
            local_2 = sub_07C12(20.0f);
        }
        break;
    case 6:
        if (!sub_07F55()) {
            local_2 = sub_07C12(20.0f);
        }
        break;
    case 7:
        if (!sub_07F55()) {
            local_2 = sub_07C12(20.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_07A40(local_2);
    end;
}

event_28(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1015;
    g_likedKind2 = 1030;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1029;
    g_dislikedKind2 = 1011;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_07C12(90.0f);
        break;
    case 1:
        local_2 = sub_07C12(90.0f);
        break;
    case 2:
        local_2 = sub_07C12(90.0f);
        break;
    case 3:
        if (!sub_07F55()) {
            local_2 = sub_07C12(45.0f);
        }
        break;
    case 4:
        if (!sub_07F55()) {
            local_2 = sub_07C12(45.0f);
        }
        break;
    case 5:
        if (!sub_07F55()) {
            local_2 = sub_07C12(30.0f);
        }
        break;
    case 6:
        if (!sub_07F55()) {
            local_2 = sub_07C12(15.0f);
        }
        break;
    case 7:
        if (!sub_07F55()) {
            local_2 = sub_07C12(15.0f);
        }
        break;
    }
    sub_07A40(local_2);
    end;
}

event_29(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.96f + RandomFloat() * 0.03f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1005;
    g_likedKind2 = 1015;
    g_likedKind3 = 1029;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1011;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    sub_079DA();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 5.0f;
        local_2 = sub_07C12(180.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_07C12(30.0f);
        break;
    case 2:
        g_preferredDistance = 0;
        local_2 = sub_07C12(20.0f);
        break;
    case 3:
        g_preferredDistance = 0;
        local_2 = sub_07C12(20.0f);
        break;
    case 4:
        if (!sub_07F55()) {
            local_2 = sub_07C12(15.0f);
        }
        break;
    case 5:
        if (!sub_07F55()) {
            local_2 = sub_07C12(15.0f);
        }
        break;
    case 6:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    case 7:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_07A40(local_2);
    end;
}

event_30(arg0, arg1) {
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
        local_2 = sub_07C12(180.0f);
        break;
    case 1:
        local_2 = sub_07C12(180.0f);
        break;
    case 2:
        local_2 = sub_07C12(180.0f);
        break;
    case 3:
        if (!sub_07F55()) {
            local_2 = sub_07E89(20.0f);
        }
        break;
    case 4:
        if (!sub_07F55()) {
            local_2 = sub_07E89(10.0f);
        }
        break;
    case 5:
        if (!sub_07F55()) {
            local_2 = sub_07E89(10.0f);
        }
        break;
    case 6:
        if (!sub_07F55()) {
            local_2 = sub_07E89(10.0f);
        }
        break;
    case 7:
        if (!sub_07F55()) {
            local_2 = sub_07E89(180.0f);
        }
        break;
    }
    sub_07A40(local_2);
    end;
}

sub_09DFA() {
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
                    local_5 = 35468;
                    break;
                case 1:
                    local_5 = 35468;
                    break;
                case 2:
                    local_5 = 36153;
                    break;
                case 3:
                    local_5 = 35094;
                    break;
                case 4:
                    local_5 = 35468;
                    break;
                case 5:
                    local_5 = 35468;
                    break;
                case 6:
                    local_5 = 36153;
                    break;
                case 7:
                    local_5 = 36153;
                    break;
                case 8:
                    local_5 = 35468;
                    break;
                case 9:
                    local_5 = 35468;
                    break;
                case 10:
                    local_5 = 36153;
                    break;
                case 11:
                    local_5 = 36153;
                    break;
                case 12:
                    local_5 = 35468;
                    break;
                case 13:
                    local_5 = 35468;
                    break;
                case 14:
                    local_5 = 35094;
                    break;
                case 15:
                    local_5 = 36153;
                    break;
                case 16:
                    local_5 = 35468;
                    break;
                case 17:
                    local_5 = 35094;
                    break;
                case 18:
                    local_5 = 35468;
                    break;
                case 19:
                    local_5 = 36153;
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
                    local_5 = 35468;
                    break;
                case 1:
                    local_5 = 35468;
                    break;
                case 2:
                    local_5 = 36153;
                    break;
                case 3:
                    local_5 = 36906;
                    break;
                case 4:
                    local_5 = 36153;
                    break;
                case 5:
                    local_5 = 35468;
                    break;
                case 6:
                    local_5 = 37277;
                    break;
                case 7:
                    local_5 = 36153;
                    break;
                case 8:
                    local_5 = 36906;
                    break;
                case 9:
                    local_5 = 35468;
                    break;
                case 10:
                    local_5 = 37277;
                    break;
                case 11:
                    local_5 = 36906;
                    break;
                case 12:
                    local_5 = 36153;
                    break;
                case 13:
                    local_5 = 37277;
                    break;
                case 14:
                    local_5 = 35468;
                    break;
                case 15:
                    local_5 = 37277;
                    break;
                case 16:
                    local_5 = 37277;
                    break;
                case 17:
                    local_5 = 36153;
                    break;
                case 18:
                    local_5 = 35468;
                    break;
                case 19:
                    local_5 = 36153;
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
                    local_5 = 35468;
                    break;
                case 1:
                    local_5 = 35468;
                    break;
                case 2:
                    local_5 = 37621;
                    break;
                case 3:
                    local_5 = 36153;
                    break;
                case 4:
                    local_5 = 35468;
                    break;
                case 5:
                    local_5 = 35468;
                    break;
                case 6:
                    local_5 = 36153;
                    break;
                case 7:
                    local_5 = 36153;
                    break;
                case 8:
                    local_5 = 35468;
                    break;
                case 9:
                    local_5 = 35468;
                    break;
                case 10:
                    local_5 = 36153;
                    break;
                case 11:
                    local_5 = 36153;
                    break;
                case 12:
                    local_5 = 35468;
                    break;
                case 13:
                    local_5 = 35468;
                    break;
                case 14:
                    local_5 = 37621;
                    break;
                case 15:
                    local_5 = 36153;
                    break;
                case 16:
                    local_5 = 35468;
                    break;
                case 17:
                    local_5 = 37621;
                    break;
                case 18:
                    local_5 = 35468;
                    break;
                case 19:
                    local_5 = 36153;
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
                    local_5 = 35468;
                    break;
                case 1:
                    local_5 = 35468;
                    break;
                case 2:
                    local_5 = 36153;
                    break;
                case 3:
                    local_5 = 38344;
                    break;
                case 4:
                    local_5 = 36153;
                    break;
                case 5:
                    local_5 = 38344;
                    break;
                case 6:
                    local_5 = 38344;
                    break;
                case 7:
                    local_5 = 35468;
                    break;
                case 8:
                    local_5 = 36153;
                    break;
                case 9:
                    local_5 = 35468;
                    break;
                case 10:
                    local_5 = 38344;
                    break;
                case 11:
                    local_5 = 36153;
                    break;
                case 12:
                    local_5 = 35468;
                    break;
                case 13:
                    local_5 = 36153;
                    break;
                case 14:
                    local_5 = 38344;
                    break;
                case 15:
                    local_5 = 38344;
                    break;
                case 16:
                    local_5 = 35468;
                    break;
                case 17:
                    local_5 = 36153;
                    break;
                case 18:
                    local_5 = 35468;
                    break;
                case 19:
                    local_5 = 36153;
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
                    local_5 = 35468;
                    break;
                case 1:
                    local_5 = 35468;
                    break;
                case 2:
                    local_5 = 36153;
                    break;
                case 3:
                    local_5 = 36153;
                    break;
                case 4:
                    local_5 = 39052;
                    break;
                case 5:
                    local_5 = 39052;
                    break;
                case 6:
                    local_5 = 35468;
                    break;
                case 7:
                    local_5 = 39052;
                    break;
                case 8:
                    local_5 = 36153;
                    break;
                case 9:
                    local_5 = 39052;
                    break;
                case 10:
                    local_5 = 35468;
                    break;
                case 11:
                    local_5 = 39052;
                    break;
                case 12:
                    local_5 = 36153;
                    break;
                case 13:
                    local_5 = 39052;
                    break;
                case 14:
                    local_5 = 35468;
                    break;
                case 15:
                    local_5 = 36153;
                    break;
                case 16:
                    local_5 = 39052;
                    break;
                case 17:
                    local_5 = 39052;
                    break;
                case 18:
                    local_5 = 35468;
                    break;
                case 19:
                    local_5 = 36153;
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
                    local_5 = 39738;
                    break;
                case 1:
                    local_5 = 35468;
                    break;
                case 2:
                    local_5 = 36153;
                    break;
                case 3:
                    local_5 = 39738;
                    break;
                case 4:
                    local_5 = 35468;
                    break;
                case 5:
                    local_5 = 39738;
                    break;
                case 6:
                    local_5 = 36153;
                    break;
                case 7:
                    local_5 = 36153;
                    break;
                case 8:
                    local_5 = 35468;
                    break;
                case 9:
                    local_5 = 35468;
                    break;
                case 10:
                    local_5 = 36153;
                    break;
                case 11:
                    local_5 = 39738;
                    break;
                case 12:
                    local_5 = 36153;
                    break;
                case 13:
                    local_5 = 36153;
                    break;
                case 14:
                    local_5 = 35468;
                    break;
                case 15:
                    local_5 = 35468;
                    break;
                case 16:
                    local_5 = 39738;
                    break;
                case 17:
                    local_5 = 36153;
                    break;
                case 18:
                    local_5 = 35468;
                    break;
                case 19:
                    local_5 = 36153;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    }
    return;
}
