// green2.db: 47 events, 34 subroutines (tools/kerovm_decompile.py)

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
        SetActorPos(local_3, 32.5f, 4.0f, 7.6f);
        if (local_4) {
            SetActorPos(local_4, 32.5f, 4.0f, 7.6f);
        }
        if (local_5) {
            SetActorPos(local_5, 32.5f, 4.0f, 7.6f);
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
        SetActorPos(local_3, 54.7f, 3.5f, 45.89f);
        if (local_4) {
            SetActorPos(local_4, 54.7f, 3.5f, 45.89f);
        }
        if (local_5) {
            SetActorPos(local_5, 54.7f, 3.5f, 45.89f);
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
        SetActorPos(local_3, 10.1f, 1.3f, 56.07f);
        if (local_4) {
            SetActorPos(local_4, 10.1f, 1.3f, 56.07f);
        }
        if (local_5) {
            SetActorPos(local_5, 10.1f, 1.3f, 56.07f);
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
        AxisAngleToSceneRotation(-0.867f, 0.495f, -0.048f, 0.258f);
        SetVecXYZ(32.66f, 4.68f, 4.84f);
        FaceToward(local_7, 32.66f, 4.68f, 4.84f);
        if (local_11) {
            FaceToward(local_11, 32.66f, 4.68f, 4.84f);
        }
        if (local_12) {
            FaceToward(local_12, 32.66f, 4.68f, 4.84f);
        }
        break;
    case 2:
        AxisAngleToSceneRotation(-0.066f, 0.988f, -0.133f, 1.893f);
        SetVecXYZ(57.26f, 4.34f, 46.67f);
        FaceToward(local_7, 57.26f, 4.34f, 46.67f);
        if (local_11) {
            FaceToward(local_11, 57.26f, 4.34f, 46.67f);
        }
        if (local_12) {
            FaceToward(local_12, 57.26f, 4.34f, 46.67f);
        }
        break;
    case 3:
        AxisAngleToSceneRotation(0.043f, 0.991f, -0.122f, 3.874f);
        SetVecXYZ(8.32f, 2.15f, 58.03f);
        FaceToward(local_7, 8.32f, 2.15f, 58.03f);
        if (local_11) {
            FaceToward(local_11, 8.32f, 2.15f, 58.03f);
        }
        if (local_12) {
            FaceToward(local_12, 8.32f, 2.15f, 58.03f);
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

event_4(arg0, arg1) {
    HitLilyPad(GetActor(230));
    end;
}

event_5(arg0, arg1) {
    HitLilyPad(GetActor(232));
    end;
}

event_6(arg0, arg1) {
    HitLilyPad(GetActor(234));
    end;
}

event_7(arg0, arg1) {
    HitLilyPad(GetActor(252));
    end;
}

event_8(arg0, arg1) {
    HitSnake(GetActor(236));
    end;
}

event_9(arg0, arg1) {
    HitSnake(GetActor(237));
    end;
}

event_10(arg0, arg1) {
    HitSnake(GetActor(238));
    end;
}

event_11(arg0, arg1) {
    HitSnake(GetActor(239));
    end;
}

event_12(arg0, arg1) {
    HitSnake(GetActor(240));
    end;
}

event_13(arg0, arg1) {
    HitSnake(GetActor(241));
    end;
}

event_14(arg0, arg1) {
    HitSnake(GetActor(242));
    end;
}

event_15(arg0, arg1) {
    HitSnake(GetActor(243));
    end;
}

event_16(arg0, arg1) {
    HitSnake(GetActor(187));
    end;
}

event_17(arg0, arg1) {
    HitSnake(GetActor(188));
    end;
}

event_18(arg0, arg1) {
    HitSnake(GetActor(190));
    end;
}

event_19(arg0, arg1) {
    HitSnake(GetActor(198));
    end;
}

event_20(arg0, arg1) {
    AddToLevelTally(arg1);
    end;
}

event_21(arg0, arg1) {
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

event_22(arg0, arg1) {
    var local_5, local_6, local_7, local_8;
    if (CheckMusicEnabled()) {
        DispatchOneArgByFlag1(0, 1);
    }
    SetLevelDataField0x85F8(75);
    sub_02F47();
    SetSkyDomePosition(30.0f, 0, 33.0f);
    sub_0B66F();
    FlagsToChain(GetActor(600), GetActor(601));
    FlagsToChain(GetActor(604), GetActor(605));
    ClearBitFlagInRecordArray1(0);
    QueueActorSpawnB(GetActor(10), 76);
    QueueActorSpawnB(GetActor(11), 76);
    QueueActorSpawnB(GetActor(12), 76);
    QueueActorSpawnB(GetActor(13), 76);
    QueueActorSpawnB(GetActor(14), 76);
    QueueActorSpawnB(GetActor(15), 76);
    QueueActorSpawnB(GetActor(16), 76);
    QueueActorSpawnB(GetActor(17), 76);
    QueueActorSpawnB(GetActor(18), 76);
    InitCloud(GetActor(51), 28269, 1, GetActor(51), GetActor(52), GetActor(53));
    sub_00292(GetActor(51));
    InitCloud(GetActor(55), 28269, 1, GetActor(55), GetActor(52), GetActor(53));
    sub_00292(GetActor(55));
    InitActorCollisionShapeAndLevelExitCallback(61, 2.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(62, 2.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(63, 2.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(64, 2.0f + 0.05f, 5.3f);
    InitActorCollisionShapeAndLevelExitCallback(65, 2.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(66, 2.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(67, 2.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(68, 2.0f + 0.05f, 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(69, 2.0f + 0.05f, 5.0f);
    local_5 = Random() % 2 + 1;
    LoadPickedActors(58, local_5);
    if (local_5 == 1) {
        SetActorFlags(GetActor(59), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    }
    PushCandidateActor(GetActor(61));
    PushCandidateActor(GetActor(62));
    PushCandidateActor(GetActor(63));
    PushCandidateActor(GetActor(64));
    PushCandidateActor(GetActor(65));
    PushCandidateActor(GetActor(66));
    PushCandidateActor(GetActor(67));
    PushCandidateActor(GetActor(68));
    PushCandidateActor(GetActor(69));
    PlaceActorsAtRandomCandidates(local_5);
    local_8 = SpawnActorCopy(GetActor(160), GetActor(50), 26064);
    sub_0035F(local_8);
    sub_0640E(GetActor(152), 0, 0);
    sub_06459(GetActor(151), GetActor(152), 6);
    sub_0640E(GetActor(150), GetActor(151), 5);
    sub_06459(GetActor(149), GetActor(150), 4);
    sub_0640E(GetActor(148), GetActor(149), 3);
    sub_06459(GetActor(147), GetActor(148), 2);
    sub_0640E(GetActor(84), GetActor(147), 1);
    sub_06459(GetActor(85), GetActor(84), 0);
    sub_0640E(GetActor(86), GetActor(85), 6);
    sub_06459(GetActor(87), GetActor(86), 5);
    sub_0640E(GetActor(88), GetActor(87), 4);
    sub_06459(GetActor(89), GetActor(88), 3);
    sub_0640E(GetActor(90), GetActor(89), 2);
    sub_06459(GetActor(91), GetActor(90), 1);
    sub_0640E(GetActor(92), GetActor(91), 0);
    sub_06459(GetActor(93), GetActor(92), 6);
    sub_0640E(GetActor(94), GetActor(93), 5);
    sub_06459(GetActor(95), GetActor(94), 4);
    sub_0640E(GetActor(96), GetActor(95), 3);
    sub_06459(GetActor(97), GetActor(96), 2);
    sub_0640E(GetActor(98), GetActor(97), 1);
    sub_06459(GetActor(99), GetActor(98), 0);
    sub_0640E(GetActor(100), GetActor(99), 6);
    sub_06459(GetActor(101), GetActor(100), 5);
    sub_0640E(GetActor(102), GetActor(101), 4);
    sub_06459(GetActor(103), GetActor(102), 3);
    sub_0640E(GetActor(104), GetActor(103), 2);
    sub_06459(GetActor(105), GetActor(104), 1);
    sub_0640E(GetActor(106), GetActor(105), 0);
    sub_06459(GetActor(107), GetActor(106), 6);
    sub_0640E(GetActor(108), GetActor(107), 5);
    SetActorSubStateDirAndAngleAt0x48(GetActor(108), 34.5f, 27.5f, 2.0f, 34.38f);
    SetActorSubStateAnglesAt0x58(GetActor(108), 15.0f, 0.5f, 10.0f);
    sub_064A4(GetActor(109), 0, 0);
    sub_064EF(GetActor(110), GetActor(109), 6);
    sub_064A4(GetActor(111), GetActor(110), 5);
    sub_064EF(GetActor(112), GetActor(111), 4);
    sub_064A4(GetActor(113), GetActor(112), 3);
    sub_064EF(GetActor(114), GetActor(113), 2);
    sub_064A4(GetActor(115), GetActor(114), 1);
    sub_064EF(GetActor(116), GetActor(115), 0);
    sub_064A4(GetActor(117), GetActor(116), 6);
    sub_064EF(GetActor(118), GetActor(117), 5);
    sub_064A4(GetActor(119), GetActor(118), 4);
    sub_064EF(GetActor(120), GetActor(119), 3);
    sub_064A4(GetActor(121), GetActor(120), 2);
    sub_064EF(GetActor(122), GetActor(121), 1);
    sub_064A4(GetActor(123), GetActor(122), 0);
    sub_064EF(GetActor(124), GetActor(123), 6);
    sub_064A4(GetActor(125), GetActor(124), 5);
    sub_064EF(GetActor(126), GetActor(125), 4);
    sub_064A4(GetActor(127), GetActor(126), 3);
    SetActorSubStateDirAndAngleAt0x48(GetActor(127), 33.0f, 26.0f, 2.8f, 36.38f);
    SetActorSubStateAnglesAt0x58(GetActor(127), 30.0f, 0.2f, 3.0f);
    sub_0653A(GetActor(128), 0, 0);
    sub_06585(GetActor(129), GetActor(128), 6);
    sub_0653A(GetActor(130), GetActor(129), 5);
    sub_06585(GetActor(131), GetActor(130), 4);
    sub_0653A(GetActor(132), GetActor(131), 3);
    sub_06585(GetActor(133), GetActor(132), 2);
    sub_0653A(GetActor(134), GetActor(133), 1);
    sub_06585(GetActor(135), GetActor(134), 0);
    sub_0653A(GetActor(136), GetActor(135), 6);
    sub_06585(GetActor(137), GetActor(136), 5);
    sub_0653A(GetActor(138), GetActor(137), 4);
    sub_06585(GetActor(139), GetActor(138), 3);
    sub_0653A(GetActor(140), GetActor(139), 2);
    sub_06585(GetActor(141), GetActor(140), 1);
    sub_0653A(GetActor(142), GetActor(141), 0);
    sub_06585(GetActor(143), GetActor(142), 6);
    sub_0653A(GetActor(144), GetActor(143), 5);
    sub_06585(GetActor(145), GetActor(144), 4);
    sub_0653A(GetActor(146), GetActor(145), 3);
    SetActorSubStateDirAndAngleAt0x48(GetActor(146), 13.75f, 42.0f, 2.0f, 45.0f);
    SetActorSubStateAnglesAt0x58(GetActor(146), 55.0f, 0.2f, 5.0f);
    SpawnPositionedSfxActor(293, 0, 17.25f, 0, 46.5f, 4.0f, 63, 0);
    SpawnPositionedSfxActor(293, 0, 26.75f, 1.0f, 21.75f, 4.0f, 63, 0);
    SpawnPositionedSfxActor(293, 0, 37.0f, 1.75f, 26.25f, 4.0f, 63, 0);
    SpawnPositionedSfxActor(293, 0, 43.25f, 3.0f, 19.75f, 4.0f, 63, 0);
    sub_011D4(209);
    sub_011D4(210);
    sub_011D4(211);
    sub_011D4(212);
    sub_011D4(213);
    sub_011D4(214);
    sub_011D4(215);
    sub_011D4(216);
    sub_011D4(217);
    sub_011D4(218);
    sub_011D4(219);
    sub_011D4(220);
    sub_011D4(221);
    sub_011D4(222);
    sub_011D4(223);
    sub_011D4(224);
    sub_011D4(225);
    sub_011D4(226);
    sub_011D4(227);
    sub_011D4(228);
    sub_011D4(229);
    sub_011D4(372);
    sub_011D4(373);
    sub_011D4(374);
    InitLilyPad(GetActor(230), GetActor(252), 26938, 45.0f, 31.0f);
    AttachType8ControllerActor(GetActor(231), 1);
    SetLilyPadTextures(GetActor(230), GetActor(231), 256, 257, 258, 259);
    InitLilyPad(GetActor(232), GetActor(234), 27272, 35.6f, 23.3f);
    AttachType8ControllerActor(GetActor(233), 1);
    SetLilyPadTextures(GetActor(232), GetActor(233), 256, 257, 258, 259);
    InitLilyPad(GetActor(234), GetActor(230), 27605, 10.5f, 40.5f);
    AttachType8ControllerActor(GetActor(235), 1);
    SetLilyPadTextures(GetActor(234), GetActor(235), 256, 257, 258, 259);
    InitLilyPad(GetActor(252), GetActor(234), 27936, 41.0f, 57.0f);
    AttachType8ControllerActor(GetActor(253), 1);
    SetLilyPadTextures(GetActor(252), GetActor(253), 256, 257, 258, 259);
    InitSnake(GetActor(200), GetActor(236), 28962, 34.5f, 13.5f);
    InitSnake(GetActor(201), GetActor(237), 28962, 14.5f, 39.5f);
    InitSnake(GetActor(202), GetActor(238), 28962, 35.5f, 40.0f);
    InitSnake(GetActor(203), GetActor(239), 28962, 46.5f, 37.5f);
    InitSnake(GetActor(204), GetActor(240), 28962, 32.5f, 48.5f);
    InitSnake(GetActor(205), GetActor(241), 28962, 52.0f, 45.0f);
    InitSnake(GetActor(206), GetActor(242), 28962, 39.0f, 57.0f);
    InitSnake(GetActor(207), GetActor(243), 28962, 12.0f, 54.0f);
    InitSnake(GetActor(164), GetActor(187), 28962, 34.0f, 28.0f);
    InitSnake(GetActor(165), GetActor(188), 28962, 24.5f, 48.5f);
    InitSnake(GetActor(167), GetActor(190), 28962, 21.25f, 33.25f);
    InitSnake(GetActor(169), GetActor(198), 28962, 32.0f, 10.0f);
    SetActorFlags(GetActor(244), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(245), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(246), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(247), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(248), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(249), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(250), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(251), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(192), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(193), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(195), ACTOR_FLAG_TRIGGER_STANDING);
    SetActorFlags(GetActor(197), ACTOR_FLAG_TRIGGER_STANDING);
    InitActorCode1F(GetActor(260), 100);
    SetActorFlags(GetActor(260), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    InitActorCode1F(GetActor(170), 50);
    InitActorCode1F(GetActor(171), 50);
    InitActorCode1F(GetActor(172), 50);
    InitActorCode1F(GetActor(173), 50);
    InitActorCode1F(GetActor(174), 50);
    InitActorCode1F(GetActor(175), 50);
    InitActorCode1F(GetActor(176), 50);
    InitActorCode1F(GetActor(177), 50);
    InitActorCode1F(GetActor(178), 50);
    InitActorCode1F(GetActor(179), 50);
    InitActorCode1F(GetActor(180), 50);
    InitActorCode1F(GetActor(181), 50);
    InitActorCode1F(GetActor(182), 50);
    InitActorCode1F(GetActor(183), 50);
    InitActorCode1F(GetActor(184), 50);
    InitActorCode1F(GetActor(185), 50);
    InitActorCode1F(GetActor(186), 50);
    InitActorCode1F(GetActor(56), 50);
    InitActorCode1F(GetActor(57), 50);
    InitActorCode1F(GetActor(318), 50);
    InitActorCode1F(GetActor(319), 50);
    InitActorCode1F(GetActor(320), 50);
    InitActorCode1F(GetActor(321), 50);
    InitActorCode1F(GetActor(322), 50);
    InitActorCode1F(GetActor(323), 50);
    InitActorCode1F(GetActor(324), 10);
    InitActorCode1F(GetActor(325), 10);
    InitActorCode1F(GetActor(326), 10);
    InitActorCode1F(GetActor(327), 10);
    InitActorCode1F(GetActor(328), 10);
    InitActorCode1F(GetActor(329), 10);
    InitActorCode1F(GetActor(330), 50);
    InitActorCode1F(GetActor(331), 50);
    InitActorCode1F(GetActor(332), 50);
    InitActorCode1F(GetActor(333), 50);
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
    InitActorCode1F(GetActor(345), 50);
    InitActorCode1F(GetActor(346), 10);
    InitActorCode1F(GetActor(347), 10);
    InitActorCode1F(GetActor(348), 10);
    InitActorCode1F(GetActor(349), 10);
    InitActorCode1F(GetActor(350), 10);
    InitActorCode1F(GetActor(351), 10);
    InitActorCode1F(GetActor(352), 10);
    InitActorCode1F(GetActor(353), 10);
    InitActorCode1F(GetActor(354), 10);
    InitActorCode1F(GetActor(355), 10);
    InitActorCode1F(GetActor(356), 10);
    InitActorCode1F(GetActor(357), 10);
    InitActorCode1F(GetActor(358), 10);
    InitActorCode1F(GetActor(359), 50);
    InitActorCode1F(GetActor(360), 50);
    InitActorCode1F(GetActor(361), 50);
    InitActorCode1F(GetActor(362), 50);
    InitActorCode1F(GetActor(363), 50);
    InitActorCode1F(GetActor(364), 100);
    InitActorCode1F(GetActor(365), 100);
    InitActorCode1F(GetActor(153), 100);
    InitActorCode1F(GetActor(154), 100);
    InitActorCode1F(GetActor(155), 100);
    SetActorFlags(GetActor(153), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(154), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetActorFlags(GetActor(155), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    local_6 = AimZone();
    local_7 = StartZone();
    if (local_6 == 1 && local_7 == 2 || local_6 == 2 && local_7 == 1) {
        ClearActorFlags(GetActor(155), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    } else if (local_6 == 1 && local_7 == 3 || local_6 == 3 && local_7 == 1) {
        ClearActorFlags(GetActor(154), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    } else if (local_6 == 2 && local_7 == 3 || local_6 == 3 && local_7 == 2) {
        ClearActorFlags(GetActor(153), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    }
    sub_030A3();
    SpawnGimmickModels();
    InitMysterySpace(158, 263, 2.0f);
    InitMysterySpace(159, 264, 2.0f);
    InitMysterySpace(199, 265, 2.0f);
    InitMysterySpace(208, 266, 2.0f);
    sub_0073E();
    sub_0167D(GetActor(158));
    sub_0167D(GetActor(159));
    sub_0167D(GetActor(199));
    sub_0167D(GetActor(208));
    InitTargetLockState(GetActor(261), GetActor(262));
    end;
}

sub_08904() {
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

sub_0896A(arg0) {
    var local_2, local_3, local_4;
    if (arg0 >= 0) {
        SetCpuAimPoint(arg0);
        local_2 = ReadSearchTableWord(arg0, 0);
        local_3 = ReadSearchTableWord(arg0, 1);
        local_4 = ReadSearchTableWord(arg0, 2);
        AimAt(local_2, local_3, local_4);
        sub_08FD5();
    } else {
        AimAtAimTarget();
        SetCpuAimPoint(-1);
        sub_0950D();
    }
    EndCpuAim();
    return;
}

sub_089D5(arg0) {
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

sub_08A28(arg0) {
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

sub_08AF2(arg0) {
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

sub_08B3C(arg0) {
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
                if (!(!sub_089D5(local_7))) {
                    local_6 = AimDistanceXZ();
                    if (local_5 >= local_6 && sub_08F05()) {
                        local_7 = sub_08AF2(local_6) + sub_08A28(local_7);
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

sub_08C34(arg0) {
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
                    if (sub_08F05()) {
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

sub_08DB3(arg0) {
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

sub_08E7F() {
    var local_2, local_3, local_4;
    local_3 = ShotRange();
    local_4 = TargetDistanceXZ();
    if (local_3 > local_4) {
        if (local_4 * 0.5f > LandingDistanceXZ()) {
            sub_0950D();
            g_landingDistance = LandingDistanceXZ();
            if (local_4 * 0.5f < g_landingDistance) {
                if (sub_08FD5()) {
                    return 1;
                }
            }
        } else {
            local_2 = sub_08FD5();
        }
    } else {
        local_2 = 0;
    }
    return local_2;
}

sub_08F05() {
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
        sub_09346();
        local_3 = sub_091F1();
    }
    SetShotAngle(local_5);
    SetShotSpeed(local_6);
    local_2 = local_3;
    return local_2;
}

sub_08FD5() {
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
        sub_09346();
        sub_0906C();
        sub_09407();
        CloseEventMessageWidget();
    }
    CloseEventMessageWidget();
    return;
}

sub_0906C() {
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
        sub_0931E(g_landingDistance);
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
            sub_09497();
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

sub_0931E(arg0) {
    var local_2;
    local_2 = LandingToAimAngle();
    if (fabsf(local_2) >= 0.5f) {
        TurnAim(local_2);
    }
    return;
}

sub_09346() {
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

sub_09407() {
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

sub_09497() {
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

sub_0950D() {
    var local_2, local_3, local_4, local_5;
    g_aimDistance = AimDistanceXZ();
    g_landingDistance = LandingDistanceXZ();
    local_2 = g_landingDistance;
    local_4 = ShotAngle();
    do {
        local_3 = local_2;
        local_5 = local_4;
        local_4 = AddShotAngle(-1.0f);
        sub_0931E(local_2);
        SimulateShot();
        local_2 = LandingDistanceXZ();
    } while (local_2 > local_3 && local_2 < g_aimDistance);
    SetShotAngle(local_5);
    return;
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
    g_dislikedKind1 = 1004;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 18.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(10.0f);
        }
        break;
    case 1:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(10.0f);
        }
        break;
    case 2:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(10.0f);
        }
        break;
    case 3:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(10.0f);
        }
        break;
    case 4:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(10.0f);
        }
        break;
    case 5:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(10.0f);
        }
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(10.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(10.0f);
        }
        break;
    }
    sub_0896A(1 | HI);
    end;
}

event_24(arg0, arg1) {
    var local_2, local_3;
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 0;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1004;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 18.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(10.0f);
        }
        break;
    case 1:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(10.0f);
        }
        break;
    case 2:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(10.0f);
        }
        break;
    case 3:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(10.0f);
        }
        break;
    case 4:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(10.0f);
        }
        break;
    case 5:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(10.0f);
        }
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(10.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(10.0f);
        }
        break;
    }
    sub_0896A(1 | HI);
    end;
}

event_25(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.94f + RandomFloat() * 0.05f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1000;
    g_likedKind2 = 1029;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1004;
    g_dislikedKind2 = 1027;
    g_preferredDistance = 14.0f;
    sub_08904();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_08B3C(40.0f);
        break;
    case 1:
        g_preferredDistance = 14.0f;
        local_2 = sub_08B3C(30.0f);
        break;
    case 2:
        g_preferredDistance = 14.0f;
        local_2 = sub_08B3C(30.0f);
        break;
    case 3:
        g_preferredDistance = 14.0f;
        local_2 = sub_08B3C(30.0f);
        break;
    case 4:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(15.0f);
        }
        break;
    case 5:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(15.0f);
        }
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(15.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(180.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_0896A(local_2);
    end;
}

event_26(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.95f + RandomFloat() * 0.04f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1004;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_08B3C(60.0f);
        break;
    case 1:
        local_2 = sub_08B3C(50.0f);
        break;
    case 2:
        local_2 = sub_08B3C(45.0f);
        break;
    case 3:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(40.0f);
        }
        break;
    case 4:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(30.0f);
        }
        break;
    case 5:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(30.0f);
        }
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(20.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(20.0f);
        }
        break;
    }
    sub_0896A(local_2);
    end;
}

event_27(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.97f + RandomFloat() * 0.02f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 1009;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1004;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 15.0f;
        local_2 = sub_08B3C(60.0f);
        break;
    case 1:
        local_2 = sub_08B3C(20.0f);
        break;
    case 2:
        local_2 = sub_08B3C(45.0f);
        break;
    case 3:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(40.0f);
        }
        break;
    case 4:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(30.0f);
        }
        break;
    case 5:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(30.0f);
        }
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(20.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(20.0f);
        }
        break;
    }
    sub_0896A(local_2);
    end;
}

event_28(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.97f + RandomFloat() * 0.02f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 1009;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1004;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 20.0f;
        local_2 = sub_08B3C(15.0f);
        break;
    case 1:
        local_2 = sub_08B3C(20.0f);
        break;
    case 2:
        local_2 = sub_08B3C(10.0f);
        break;
    case 3:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(40.0f);
        }
        break;
    case 4:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(30.0f);
        }
        break;
    case 5:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(30.0f);
        }
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(20.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(20.0f);
        }
        break;
    }
    sub_0896A(local_2);
    end;
}

event_29(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1027;
    g_likedKind2 = 1000;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1004;
    g_dislikedKind2 = 1029;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08B3C(180.0f);
        break;
    case 1:
        local_2 = sub_08B3C(180.0f);
        break;
    case 2:
        local_2 = sub_08B3C(180.0f);
        break;
    case 3:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(20.0f);
        }
        break;
    case 4:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(10.0f);
        }
        break;
    case 5:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(10.0f);
        }
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(10.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(180.0f);
        }
        break;
    }
    sub_0896A(local_2);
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
    g_dislikedKind2 = 1027;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 10 + 11);
        local_2 = sub_08B3C(50.0f);
        break;
    case 1:
        local_2 = sub_08C34(30.0f);
        break;
    case 2:
        local_2 = sub_08B3C(30.0f);
        break;
    case 3:
        local_2 = sub_08B3C(30.0f);
        break;
    case 4:
        local_2 = sub_08B3C(30.0f);
        break;
    case 5:
        local_2 = sub_08B3C(30.0f);
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(30.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(30.0f);
        }
        break;
    }
    sub_0896A(local_2);
    end;
}

event_31(arg0, arg1) {
    var local_2, local_3;
    SetCpuPowerTarget(0.85f + RandomFloat() * 0.14f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 0;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 0;
    g_dislikedKind2 = 0;
    g_preferredDistance = 12.0f;
    sub_08904();
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 4 + 8);
        SetCpuPowerTarget(0.92f + RandomFloat() * 0.03f);
        local_2 = sub_08B3C(120.0f);
        break;
    case 1:
        SetCpuPowerTarget(0.95f);
        local_2 = sub_08B3C(60.0f);
        break;
    case 2:
        SetCpuPowerTarget(0.85f);
        local_2 = sub_08B3C(45.0f);
        break;
    case 3:
        local_2 = sub_08B3C(30.0f);
        break;
    case 4:
        local_2 = sub_08DB3(20.0f);
        break;
    case 5:
        local_2 = sub_08DB3(10.0f);
        break;
    case 6:
        local_2 = sub_08DB3(10.0f);
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(180.0f);
        }
        break;
    }
    sub_0896A(local_2);
    end;
}

event_32(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.9f + RandomFloat() * 0.09f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1011;
    g_likedKind2 = 1029;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1000;
    g_dislikedKind2 = 1004;
    g_preferredDistance = 0;
    sub_08904();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 2.0f;
        local_2 = sub_08B3C(90.0f);
        break;
    case 1:
        g_preferredDistance = 5.0f;
        local_2 = sub_08B3C(45.0f);
        break;
    case 2:
        g_preferredDistance = 5.0f;
        local_2 = sub_08B3C(30.0f);
        break;
    case 3:
        g_preferredDistance = 0;
        local_2 = sub_08DB3(30.0f);
        break;
    case 4:
        local_2 = sub_08B3C(30.0f);
        break;
    case 5:
        local_2 = sub_08B3C(30.0f);
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(30.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(20.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_0896A(local_2);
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
    g_dislikedKind1 = 1029;
    g_dislikedKind2 = 0;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08B3C(180.0f);
        break;
    case 1:
        local_2 = sub_08B3C(180.0f);
        break;
    case 2:
        local_2 = sub_08B3C(180.0f);
        break;
    case 3:
        local_2 = sub_08DB3(20.0f);
        break;
    case 4:
        local_2 = sub_08DB3(10.0f);
        break;
    case 5:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(10.0f);
        }
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(10.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(180.0f);
        }
        break;
    }
    sub_0896A(local_2);
    end;
}

event_34(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.95f + RandomFloat() * 0.04f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1004;
    g_likedKind2 = 1029;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1004;
    g_dislikedKind2 = 1000;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
        g_preferredDistance = 25.0f;
        local_2 = sub_08B3C(60.0f);
        break;
    case 1:
        SetCpuPowerTarget(0.85f + RandomFloat() * 0.06f);
        local_2 = sub_08B3C(50.0f);
        break;
    case 2:
        SetCpuPowerTarget(0.82f + RandomFloat() * 0.17f);
        local_2 = sub_08B3C(45.0f);
        break;
    case 3:
        local_2 = sub_08B3C(40.0f);
        break;
    case 4:
        local_2 = sub_08B3C(30.0f);
        break;
    case 5:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(30.0f);
        }
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(20.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(20.0f);
        }
        break;
    }
    sub_0896A(local_2);
    end;
}

event_35(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.94f + RandomFloat() * 0.05f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1000;
    g_likedKind2 = 1029;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1004;
    g_dislikedKind2 = 1027;
    g_preferredDistance = 14.0f;
    sub_08904();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_08B3C(40.0f);
        break;
    case 1:
        g_preferredDistance = 14.0f;
        local_2 = sub_08B3C(30.0f);
        break;
    case 2:
        g_preferredDistance = 14.0f;
        local_2 = sub_08B3C(30.0f);
        break;
    case 3:
        g_preferredDistance = 14.0f;
        local_2 = sub_08B3C(30.0f);
        break;
    case 4:
        local_2 = sub_08B3C(15.0f);
        break;
    case 5:
        local_2 = sub_08B3C(15.0f);
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(15.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(180.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_0896A(local_2);
    end;
}

event_36(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.98f + RandomFloat() * 0.01f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 0;
    g_likedKind2 = 1000;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 0;
    g_dislikedKind2 = 1029;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08B3C(45.0f);
        break;
    case 1:
        local_2 = sub_08B3C(30.0f);
        break;
    case 2:
        local_2 = sub_08B3C(30.0f);
        break;
    case 3:
        local_2 = sub_08DB3(30.0f);
        break;
    case 4:
        local_2 = sub_08DB3(30.0f);
        break;
    case 5:
        local_2 = sub_08DB3(30.0f);
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(10.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(180.0f);
        }
        break;
    }
    sub_0896A(local_2);
    end;
}

event_37(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.96f + RandomFloat() * 0.03f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1009;
    g_likedKind2 = 1000;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1020;
    g_dislikedKind2 = 1027;
    g_preferredDistance = 20.0f;
    sub_08904();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 20.0f;
        local_2 = sub_08B3C(80.0f);
        break;
    case 1:
        g_preferredDistance = 14.0f;
        local_2 = sub_08B3C(30.0f);
        break;
    case 2:
        g_preferredDistance = 14.0f;
        local_2 = sub_08B3C(30.0f);
        break;
    case 3:
        g_preferredDistance = 14.0f;
        local_2 = sub_08B3C(30.0f);
        break;
    case 4:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(15.0f);
        }
        break;
    case 5:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(15.0f);
        }
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(15.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(180.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_0896A(local_2);
    end;
}

event_38(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.9f + RandomFloat() * 0.09f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1029;
    g_likedKind2 = 1000;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1004;
    g_dislikedKind2 = 1027;
    g_preferredDistance = 14.0f;
    sub_08904();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_08B3C(40.0f);
        break;
    case 1:
        g_preferredDistance = 14.0f;
        local_2 = sub_08B3C(30.0f);
        break;
    case 2:
        g_preferredDistance = 14.0f;
        local_2 = sub_08B3C(30.0f);
        break;
    case 3:
        g_preferredDistance = 14.0f;
        local_2 = sub_08B3C(30.0f);
        break;
    case 4:
        local_2 = sub_08B3C(15.0f);
        break;
    case 5:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(15.0f);
        }
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(15.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(15.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_0896A(local_2);
    end;
}

event_39(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.99f + RandomFloat() * 0);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1027;
    g_likedKind2 = 1000;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1004;
    g_dislikedKind2 = 1029;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08B3C(180.0f);
        break;
    case 1:
        local_2 = sub_08B3C(180.0f);
        break;
    case 2:
        local_2 = sub_08B3C(180.0f);
        break;
    case 3:
        local_2 = sub_08B3C(30.0f);
        break;
    case 4:
        local_2 = sub_08B3C(30.0f);
        break;
    case 5:
        local_2 = sub_08B3C(30.0f);
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(30.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(30.0f);
        }
        break;
    }
    sub_0896A(local_2);
    end;
}

event_40(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(0);
    SetCpuPowerTarget(0.97f + RandomFloat() * 0.02f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1000;
    g_likedKind2 = 1009;
    g_likedKind3 = 1029;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1004;
    g_dislikedKind2 = 1027;
    g_preferredDistance = 20.0f;
    sub_08904();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        SetCpuPowerTarget(0.99f);
        g_preferredDistance = 10.0f;
        local_2 = sub_08B3C(60.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_08B3C(40.0f);
        break;
    case 2:
        local_2 = sub_08B3C(20.0f);
        break;
    case 3:
        local_2 = sub_08B3C(10.0f);
        break;
    case 4:
        local_2 = sub_08B3C(10.0f);
        break;
    case 5:
        local_2 = sub_08B3C(10.0f);
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(10.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(180.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_0896A(local_2);
    end;
}

event_41(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.97f + RandomFloat() * 0.02f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1000;
    g_likedKind2 = 1009;
    g_likedKind3 = 1029;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1004;
    g_dislikedKind2 = 1027;
    g_preferredDistance = 20.0f;
    sub_08904();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        SetCpuPowerTarget(0.99f);
        g_preferredDistance = 10.0f;
        local_2 = sub_08B3C(60.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_08B3C(40.0f);
        break;
    case 2:
        local_2 = sub_08B3C(20.0f);
        break;
    case 3:
        local_2 = sub_08B3C(10.0f);
        break;
    case 4:
        local_2 = sub_08B3C(10.0f);
        break;
    case 5:
        local_2 = sub_08B3C(10.0f);
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(10.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(180.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_0896A(local_2);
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
    g_dislikedKind1 = 1027;
    g_dislikedKind2 = 1029;
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08B3C(180.0f);
        break;
    case 1:
        local_2 = sub_08B3C(10.0f);
        break;
    case 2:
        local_2 = sub_08B3C(10.0f);
        break;
    case 3:
        local_2 = sub_08DB3(20.0f);
        break;
    case 4:
        local_2 = sub_08DB3(10.0f);
        break;
    case 5:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(10.0f);
        }
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(10.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(180.0f);
        }
        break;
    }
    sub_0896A(local_2);
    end;
}

event_43(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.94f + RandomFloat() * 0.05f);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1000;
    g_likedKind2 = 1029;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1004;
    g_dislikedKind2 = 1027;
    g_preferredDistance = 14.0f;
    sub_08904();
    g_targetKind = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 16 + 5);
        local_2 = sub_08B3C(40.0f);
        break;
    case 1:
        g_preferredDistance = 14.0f;
        local_2 = sub_08B3C(30.0f);
        break;
    case 2:
        g_preferredDistance = 14.0f;
        local_2 = sub_08B3C(30.0f);
        break;
    case 3:
        g_preferredDistance = 14.0f;
        local_2 = sub_08B3C(30.0f);
        break;
    case 4:
        local_2 = sub_08B3C(15.0f);
        break;
    case 5:
        local_2 = sub_08B3C(15.0f);
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(15.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(180.0f);
        }
        break;
    }
    if (g_targetKind == 49) {
        SetCpuPowerTarget(0.9f);
    }
    sub_0896A(local_2);
    end;
}

event_44(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.99f + RandomFloat() * 0);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1027;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1004;
    g_dislikedKind2 = 1029;
    g_preferredDistance = 20.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08B3C(180.0f);
        break;
    case 1:
        g_preferredDistance = 0;
        local_2 = sub_08B3C(180.0f);
        break;
    case 2:
        local_2 = sub_08B3C(180.0f);
        break;
    case 3:
        local_2 = sub_08B3C(30.0f);
        break;
    case 4:
        local_2 = sub_08B3C(30.0f);
        break;
    case 5:
        local_2 = sub_08B3C(30.0f);
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(30.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(30.0f);
        }
        break;
    }
    sub_0896A(local_2);
    end;
}

event_45(arg0, arg1) {
    var local_2, local_3;
    SetCpuAccuracy(100);
    SetCpuPowerTarget(0.99f + RandomFloat() * 0);
    BeginCpuAim();
    Wait(3);
    g_likedKind1 = 1000;
    g_likedKind2 = 0;
    g_likedKind3 = 0;
    g_likedKind4 = 0;
    g_dislikedKind1 = 1004;
    g_dislikedKind2 = 1029;
    g_preferredDistance = 20.0f;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = 5.0f;
        local_2 = sub_08B3C(30.0f);
        break;
    case 1:
        local_2 = sub_08B3C(60.0f);
        break;
    case 2:
        local_2 = sub_08B3C(30.0f);
        break;
    case 3:
        local_2 = sub_08B3C(30.0f);
        break;
    case 4:
        local_2 = sub_08B3C(30.0f);
        break;
    case 5:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(30.0f);
        }
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(30.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(30.0f);
        }
        break;
    }
    sub_0896A(local_2);
    end;
}

event_46(arg0, arg1) {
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
    g_preferredDistance = 0;
    local_3 = ActivePlayerField00();
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g_preferredDistance = (float)(Random() % 10 + 11);
        local_2 = sub_08B3C(50.0f);
        break;
    case 1:
        g_preferredDistance = 15.0f;
        local_2 = sub_08C34(30.0f);
        break;
    case 2:
        local_2 = sub_08B3C(30.0f);
        break;
    case 3:
        local_2 = sub_08B3C(30.0f);
        break;
    case 4:
        local_2 = sub_08B3C(30.0f);
        break;
    case 5:
        local_2 = sub_08B3C(30.0f);
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(30.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(30.0f);
        }
        break;
    }
    sub_0896A(local_2);
    end;
}

sub_0B66F() {
    var local_2, local_3, local_4, local_5, local_6, local_7;
    local_4 = PlayerCount();
    local_6 = AimZone();
    local_7 = StartZone();
    if (local_7 == 1 && local_6 == 2) {
        g_aimPointTable = 77;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case 0:
                    local_5 = 39719;
                    break;
                case 1:
                    local_5 = 40057;
                    break;
                case 2:
                    local_5 = 40727;
                    break;
                case 3:
                    local_5 = 38977;
                    break;
                case 4:
                    local_5 = 38977;
                    break;
                case 5:
                    local_5 = 39719;
                    break;
                case 6:
                    local_5 = 40727;
                    break;
                case 7:
                    local_5 = 40727;
                    break;
                case 8:
                    local_5 = 39719;
                    break;
                case 9:
                    local_5 = 38977;
                    break;
                case 10:
                    local_5 = 38977;
                    break;
                case 11:
                    local_5 = 40727;
                    break;
                case 12:
                    local_5 = 39719;
                    break;
                case 13:
                    local_5 = 39719;
                    break;
                case 14:
                    local_5 = 40727;
                    break;
                case 15:
                    local_5 = 38977;
                    break;
                case 16:
                    local_5 = 38977;
                    break;
                case 17:
                    local_5 = 40727;
                    break;
                case 18:
                    local_5 = 39719;
                    break;
                case 19:
                    local_5 = 40727;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 1 && local_6 == 3) {
        g_aimPointTable = 78;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case 0:
                    local_5 = 39367;
                    break;
                case 1:
                    local_5 = 39367;
                    break;
                case 2:
                    local_5 = 40727;
                    break;
                case 3:
                    local_5 = 41437;
                    break;
                case 4:
                    local_5 = 39367;
                    break;
                case 5:
                    local_5 = 41437;
                    break;
                case 6:
                    local_5 = 39367;
                    break;
                case 7:
                    local_5 = 40727;
                    break;
                case 8:
                    local_5 = 40727;
                    break;
                case 9:
                    local_5 = 41437;
                    break;
                case 10:
                    local_5 = 39367;
                    break;
                case 11:
                    local_5 = 40727;
                    break;
                case 12:
                    local_5 = 40727;
                    break;
                case 13:
                    local_5 = 39367;
                    break;
                case 14:
                    local_5 = 40727;
                    break;
                case 15:
                    local_5 = 40727;
                    break;
                case 16:
                    local_5 = 39367;
                    break;
                case 17:
                    local_5 = 39367;
                    break;
                case 18:
                    local_5 = 39367;
                    break;
                case 19:
                    local_5 = 40727;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 2 && local_6 == 1) {
        g_aimPointTable = 79;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case 0:
                    local_5 = 42115;
                    break;
                case 1:
                    local_5 = 42115;
                    break;
                case 2:
                    local_5 = 40727;
                    break;
                case 3:
                    local_5 = 40727;
                    break;
                case 4:
                    local_5 = 42115;
                    break;
                case 5:
                    local_5 = 41058;
                    break;
                case 6:
                    local_5 = 40727;
                    break;
                case 7:
                    local_5 = 40727;
                    break;
                case 8:
                    local_5 = 40727;
                    break;
                case 9:
                    local_5 = 42115;
                    break;
                case 10:
                    local_5 = 42115;
                    break;
                case 11:
                    local_5 = 40727;
                    break;
                case 12:
                    local_5 = 42115;
                    break;
                case 13:
                    local_5 = 42115;
                    break;
                case 14:
                    local_5 = 43243;
                    break;
                case 15:
                    local_5 = 40727;
                    break;
                case 16:
                    local_5 = 42115;
                    break;
                case 17:
                    local_5 = 43243;
                    break;
                case 18:
                    local_5 = 42115;
                    break;
                case 19:
                    local_5 = 40727;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 2 && local_6 == 3) {
        g_aimPointTable = 80;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case 0:
                    local_5 = 39367;
                    break;
                case 1:
                    local_5 = 39367;
                    break;
                case 2:
                    local_5 = 40727;
                    break;
                case 3:
                    local_5 = 43619;
                    break;
                case 4:
                    local_5 = 39367;
                    break;
                case 5:
                    local_5 = 44002;
                    break;
                case 6:
                    local_5 = 40727;
                    break;
                case 7:
                    local_5 = 40727;
                    break;
                case 8:
                    local_5 = 39367;
                    break;
                case 9:
                    local_5 = 39367;
                    break;
                case 10:
                    local_5 = 43619;
                    break;
                case 11:
                    local_5 = 40727;
                    break;
                case 12:
                    local_5 = 40727;
                    break;
                case 13:
                    local_5 = 43619;
                    break;
                case 14:
                    local_5 = 44002;
                    break;
                case 15:
                    local_5 = 44002;
                    break;
                case 16:
                    local_5 = 43619;
                    break;
                case 17:
                    local_5 = 43619;
                    break;
                case 18:
                    local_5 = 39367;
                    break;
                case 19:
                    local_5 = 40727;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 3 && local_6 == 1) {
        g_aimPointTable = 81;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case 0:
                    local_5 = 39367;
                    break;
                case 1:
                    local_5 = 39367;
                    break;
                case 2:
                    local_5 = 40727;
                    break;
                case 3:
                    local_5 = 44312;
                    break;
                case 4:
                    local_5 = 40727;
                    break;
                case 5:
                    local_5 = 39367;
                    break;
                case 6:
                    local_5 = 44312;
                    break;
                case 7:
                    local_5 = 40727;
                    break;
                case 8:
                    local_5 = 44672;
                    break;
                case 9:
                    local_5 = 39367;
                    break;
                case 10:
                    local_5 = 40727;
                    break;
                case 11:
                    local_5 = 40727;
                    break;
                case 12:
                    local_5 = 39367;
                    break;
                case 13:
                    local_5 = 44312;
                    break;
                case 14:
                    local_5 = 39367;
                    break;
                case 15:
                    local_5 = 44312;
                    break;
                case 16:
                    local_5 = 44672;
                    break;
                case 17:
                    local_5 = 40727;
                    break;
                case 18:
                    local_5 = 39367;
                    break;
                case 19:
                    local_5 = 40727;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    } else {
        g_aimPointTable = 82;
        local_2 = 0;
        while (local_2 < local_4) {
            if (PlayerIsCpu(local_2)) {
                local_3 = PlayerCharacterKind(local_2);
                switch (local_3) {
                case 0:
                    local_5 = 39367;
                    break;
                case 1:
                    local_5 = 39367;
                    break;
                case 2:
                    local_5 = 46366;
                    break;
                case 3:
                    local_5 = 39367;
                    break;
                case 4:
                    local_5 = 46042;
                    break;
                case 5:
                    local_5 = 46366;
                    break;
                case 6:
                    local_5 = 39367;
                    break;
                case 7:
                    local_5 = 46366;
                    break;
                case 8:
                    local_5 = 46042;
                    break;
                case 9:
                    local_5 = 39367;
                    break;
                case 10:
                    local_5 = 46366;
                    break;
                case 11:
                    local_5 = 46366;
                    break;
                case 12:
                    local_5 = 39367;
                    break;
                case 13:
                    local_5 = 46042;
                    break;
                case 14:
                    local_5 = 45032;
                    break;
                case 15:
                    local_5 = 46366;
                    break;
                case 16:
                    local_5 = 39367;
                    break;
                case 17:
                    local_5 = 45726;
                    break;
                case 18:
                    local_5 = 39367;
                    break;
                case 19:
                    local_5 = 46366;
                    break;
                }
                SetPlayerField88(local_2, local_5);
            }
            local_2 += 1;
        }
    }
    return;
}
