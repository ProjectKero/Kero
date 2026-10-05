// ice2.db: 43 events, 35 subroutines (tools/kerovm_decompile.py)

sub_00001(arg0) {
    var local_2, local_3, local_4;
    local_3 = ForwardAllocActor(5, arg0, 1 | HI);
    if (local_3) {
        SetVec3FieldViaIndirectPtr0x38(local_3, 0, 1.0f, 0);
        local_4 = AllocRenderSlotEntry(arg0, 9, 0);
        if (!local_4) {
            ForwardPoolFieldToReleaseNode(local_3);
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
            ClearBitFlagOnIndirectPtr1(local_3, 64 | 0x20000000);
            SetBitFlagOnIndirectPtr1(local_3, 0x100000);
            SetParticleRotateHook(local_3, 1);
        }
    }
    local_2 = local_3;
    return local_2;
}

sub_007C5(arg0, arg1, arg2) {
    var local_2;
    if (arg0) {
        local_2 = ForwardAllocActor(5, arg0, -1);
        if (local_2) {
            ClearBitFlagOnIndirectPtr1(local_2, 64 | 0x20000000);
            ForwardParams3_4(arg0, local_2, 0);
            if (arg1 == 1) {
                StepTrailPool(local_2, 0, 4, 21);
            } else {
                StepTrailPool(local_2, 0, 4, 22);
            }
            SetActorFlagsAndField0x18(60);
            SetActorFlagsAndField0x18(1);
            SetActorFlagsAndField0x18(45);
            ForwardPoolFieldToReleaseNode(local_2);
        } else {
            SetActorFlagsAndField0x18(45);
        }
    }
    return;
}

sub_00848(arg0, arg1) {
    var local_2;
    local_2 = ForwardValueToDestField0x10_19(0);
    if (local_2) {
        ClearTaskFlags(local_2, -1, 4);
        SetActorFlagsAndField0x18(1);
        SetTaskFlags(local_2, 0, 4);
        SetTaskFlags(local_2, 2, 4);
        SetTaskFlags(local_2, 3, 4);
        SetActorFlagsAndField0x18(90);
        SetTaskFlags(local_2, -1, 4);
    }
    return;
}

sub_0121C(arg0) {
    var local_2, local_3;
    local_2 = 0;
    local_3 = FindNthActorByTypeField0x16(arg0, 5, local_2);
    while (local_3) {
        SetBitFlagOnIndirectPtr1(local_3, 64 | 0x20000000);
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
    SetBitFlagOnIndirectPtr1(arg0, 0x20000000);
    local_4 = GetActor(7);
    local_11 = FindNthActorByTypeField0x16(local_4, 5, 1);
    if (local_11) {
        SetBitFlagOnIndirectPtr1(local_11, 64);
    }
    SetLevelSubState6();
    SetMusicStreamVolumeRamp(62, 500);
    PlayUISound(336);
    SetActorFlagsAndField0x18(10);
    local_12 = ForwardCurrentPlayerIndex();
    while (GetLevelDataValue(1, 0) == 6) {
        SetActorFlagsAndField0x18(1);
        local_3 = GetLevelDataValue(2, 0);
        switch (local_3) {
        case 2:
            ForwardActorPoolValue(1);
            SetGameContextByte0x2F0(0);
            ForwardActorVecAndFloatToField0x300Group(local_4, 0);
            PlaceFollowViewEye(0, 5.0f, 4.0f);
            ForwardActorPair();
            StartSceneLightFade(0, 1.0f, 0.2f, 0.01f);
            StartSceneLightFade(1, 1.0f, 0.2f, 0.01f);
            StartSceneLightFade(2, 1.0f, 0.2f, 0.01f);
            local_5 = ForwardAllocActor(5, local_4, -1);
            local_6 = AllocRenderSlotEntry(local_4, 11, 0);
            ClearBitFlagOnIndirectPtr1(local_5, 64);
            SetActorSubStateWord0x0(local_6, local_5);
            SetActorExtraDataVec3Field0x18(local_6, 0, 1.0f, 0);
            SetActorExtraDataRotationMatrix3x3Fields(local_6, 1, 0);
            StepTrailPool(local_5, 1, 3, 49);
            SetTaskFlags(local_5, 1, 32);
            SetActorFlagsAndField0x18(5);
            local_7 = ForwardAllocActor(5, local_4, -1);
            local_8 = AllocRenderSlotEntry(local_4, 11, 0);
            ClearBitFlagOnIndirectPtr1(local_7, 64);
            SetActorSubStateWord0x0(local_8, local_7);
            SetActorExtraDataVec3Field0x18(local_8, 0, -1.3f, 0);
            SetActorExtraDataRotationMatrix3x3Fields(local_8, 1, 0);
            StepTrailPool(local_7, 0, 4, 51);
            StepTrailPool(local_7, 1, 4, 52);
            StepTrailPool(local_7, 2, 4, 53);
            SetActorFlagsAndField0x18(5);
            if (GetLevelDataValue(11, local_12) == 0) {
                PlayUISound(371);
            } else {
                PlayUISound(370);
            }
            SetActorFlagsAndField0x18(15);
            SetTaskFlags(local_5, 1, 4);
            SetActorFlagsAndField0x18(40);
            local_9 = ForwardAllocActor(5, local_4, -1);
            local_10 = AllocRenderSlotEntry(local_4, 11, 0);
            ClearBitFlagOnIndirectPtr1(local_9, 64);
            SetActorSubStateWord0x0(local_10, local_9);
            SetActorExtraDataVec3Field0x18(local_10, 0, 1.0f, 0);
            SetActorExtraDataRotationMatrix3x3Fields(local_10, 1, 0);
            AllocTaskAndApplySpawnTemplateInlineQuantized1(local_9, 1, 150, 56, 19);
            SetActorFlagsAndField0x18(5);
            StepTrailPool(local_9, 0, 2, 54);
            StepTrailPool(local_5, 2, 2, 50);
            SetTaskFlags(local_5, 2, 32);
            SetActorFlagsAndField0x18(5);
            AllocTaskAndApplySpawnTemplateInline1(local_5, 3, 2, 55);
            SetActorFlagsAndField0x18(5);
            SetTaskFlags(local_5, 3, 4);
            SetActorFlagsAndField0x18(15);
            SetTaskFlags(local_9, 1, 4);
            SetActorFlagsAndField0x18(10);
            SetTaskFlags(local_9, -1, 4);
            RestoreSceneLightColor(0);
            RestoreSceneLightColor(1);
            RestoreSceneLightColor(2);
            StartSceneLightFade(0, 0.2f, 1.0f, 0.01f);
            StartSceneLightFade(1, 0.2f, 1.0f, 0.01f);
            StartSceneLightFade(2, 0.2f, 1.0f, 0.01f);
            SetLevelDataFlagByte(3);
            local_2 = 0;
            break;
        case 3:
            local_2 += 1;
            SetLevelDataFlagByte(4);
            break;
        case 4:
            sub_054F7();
            SetMusicStreamVolumeRamp(127, 500);
            SetLevelSubState4();
            break;
        }
    }
    ForwardPoolFieldToReleaseNode(local_5);
    ForwardPoolFieldToReleaseNode(local_6);
    ForwardPoolFieldToReleaseNode(local_7);
    ForwardPoolFieldToReleaseNode(local_8);
    ForwardPoolFieldToReleaseNode(local_9);
    ForwardPoolFieldToReleaseNode(local_10);
    ClearBitFlagOnIndirectPtr1(local_11, 64);
    ClearBitFlagOnIndirectPtr1(arg0, 0x20000000);
    return;
}

sub_0222A() {
    var local_2, local_4, local_5, local_6;
    local_2 = GetLevelDataValue(10, 0);
    if (local_2 > 0) {
        local_4 = GetActor(7);
        RelinkActorPoolNode(local_4, 0);
        AddStatePositionOffsetToTarget(local_4, 0, 1.0f, 0);
        local_5 = ForwardAllocActor(5, local_4, -1);
        if (local_5) {
            AllocTaskAndApplySpawnTemplateInlineQuantized1(local_5, 0, 64, 59, 9);
            SetTaskFlags(local_5, 0, 32 | 1024);
            ForwardThreeValues1(local_5, 0, GetActor(9));
            ClearBitFlagOnIndirectPtr1(local_5, 64);
            local_6 = AllocRenderSlotEntry(local_4, 11, 0);
            SetActorSubStateWord0x0(local_6, local_5);
            SetActorExtraDataVec3Field0x18(local_6, 0, 1.0f, 0);
            SetActorExtraDataRotationMatrix3x3Fields(local_6, 1, 0);
        }
        ClearBitFlagOnIndirectPtr1(local_4, 64);
        local_5 = AllocRenderSlotEntry(local_4, 20, 0);
        ForwardActorExtraDataAngle0x14FromDegrees(local_5, 30.0f);
        local_4 = ForwardAllocActor(5, 0, -1);
        AddStatePositionOffsetToTarget(local_4, 0, -0.1f, 0);
        ClearBitFlagOnIndirectPtr1(local_4, 64);
        SetBitFlagOnIndirectPtr1(local_4, 0x40000);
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
    local_3 = ForwardSpawnParams3(0, 2, 0, local_2, arg0);
    ForwardSpawnParams6(local_3, 1, 3.0f, 0);
    AddToLevelTally(local_2);
    return;
}

sub_023C2(arg0, arg1) {
    var local_2, local_3, local_4;
    local_4 = GetLevelDataValue(5, 0);
    local_2 = UpdateLevelTallySoundAndCounter(3, arg1);
    local_3 = ForwardSpawnParams3(0, 2, 0, local_2, local_4);
    ForwardSpawnParams6(local_3, 1, 3.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_3, 0, 0.5f, 0);
    AddToLevelTally(local_2);
    return;
}

sub_028CF(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = GetLevelDataValue(5, 0);
    local_3 = UpdateLevelTallySoundAndCounter(43, arg1);
    local_4 = ForwardSpawnParams3(0, 2, 0, local_3, local_2);
    ForwardSpawnParams6(local_4, 1, 3.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_4, 0, 1.0f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_02981(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = GetLevelDataValue(5, 0);
    local_3 = UpdateLevelTallySoundAndCounter(41, arg1);
    local_4 = ForwardSpawnParams3(0, 2, 0, local_3, local_2);
    ForwardSpawnParams6(local_4, 1, 2.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_4, 0, 0.5f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_02F70(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = GetLevelDataValue(5, 0);
    local_3 = UpdateLevelTallySoundAndCounter(46, arg1);
    local_4 = ForwardSpawnParams3(0, 2, 0, local_3, arg0);
    ForwardSpawnParams6(local_4, 1, 3.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_4, 0, 0.8f, -0.5f);
    AddToLevelTally(local_3);
    return;
}

sub_02FCB(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = GetLevelDataValue(5, 0);
    local_3 = UpdateLevelTallySoundAndCounter(47, arg1);
    local_4 = ForwardSpawnParams3(0, 2, 0, local_3, local_2);
    ForwardSpawnParams6(local_4, 1, 1.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_4, 0, 0.5f, 0);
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
    local_2 = GetLevelDataValue(10, 0);
    local_3 = GetLevelDataValue(4, 0);
    local_4 = GetLevelDataValue(17, 0);
    local_5 = GetLevelDataValue(18, 0);
    switch (local_2) {
    case 1:
        SetVec3FieldViaIndirectPtr0x38(local_3, 63.23f, 0, 7.81f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 63.23f, 0, 7.81f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 63.23f, 0, 7.81f);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 71.61f, 3.2f, 51.42f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 71.61f, 3.2f, 51.42f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 71.61f, 3.2f, 51.42f);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 7.88f, 0, 35.27f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 7.88f, 0, 35.27f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 7.88f, 0, 35.27f);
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
    local_15 = GetLevelDataValue(11, 0);
    local_16 = GetLevelDataValue(10, 0);
    local_2 = 0;
    local_3 = 0;
    local_4 = 0;
    local_9 = ForwardCurrentPlayerIndex();
    local_7 = GetLevelDataValue(4, 0);
    local_11 = GetLevelDataValue(17, 0);
    local_12 = GetLevelDataValue(18, 0);
    local_17 = GetLevelDataValue(6, local_9);
    local_8 = GetLevelDataValue(13, local_9);
    local_5 = GetLevelDataValue(11, local_9);
    if (local_5 == 0) {
        local_14 = 8;
    } else {
        local_10 = GetLevelDataValue(14, 0);
        while (local_2 < local_10) {
            if (local_2 != local_9) {
                if (GetLevelDataValue(12, local_2)) {
                    local_13 = GetLevelDataValue(13, local_2);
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
    ClearBitFlagOnIndirectPtr1(local_7, 64 | 0x20000000);
    if (local_11) {
        ClearBitFlagOnIndirectPtr1(local_11, 64 | 0x20000000);
    }
    if (local_12) {
        ClearBitFlagOnIndirectPtr1(local_12, 64 | 0x20000000);
    }
    ForwardActorPoolValue(1);
    SetGameContextByte0x2F0(4);
    switch (local_16) {
    case 1:
        ForwardAxisAngleToSceneRotation(-0.404f, 0.902f, -0.144f, 0.581f);
        SetVecXYZ(64.61f, 0.81f, 5.48f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 64.61f, 0.81f, 5.48f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 64.61f, 0.81f, 5.48f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 64.61f, 0.81f, 5.48f);
        }
        break;
    case 2:
        ForwardAxisAngleToSceneRotation(-0.016f, 0.995f, -0.091f, 2.358f);
        SetVecXYZ(73.71f, 4.28f, 53.63f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 73.71f, 4.28f, 53.63f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 73.71f, 4.28f, 53.63f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 73.71f, 4.28f, 53.63f);
        }
        break;
    case 3:
        ForwardAxisAngleToSceneRotation(-0.09f, -0.993f, 0.075f, 1.785f);
        SetVecXYZ(4.63f, 1.01f, 36.12f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 4.63f, 1.01f, 36.12f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 4.63f, 1.01f, 36.12f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 4.63f, 1.01f, 36.12f);
        }
        break;
    }
    SwapActorField0x17(local_7, 7);
    SetActorExtraDataFlagBit0x40000000(local_7, local_14);
    if (local_11) {
        SwapActorField0x17(local_11, 7);
        SetActorExtraDataFlagBit0x40000000(local_11, local_14);
    }
    if (local_12) {
        SwapActorField0x17(local_12, 7);
        SetActorExtraDataFlagBit0x40000000(local_12, local_14);
    }
    if (local_17 == 18) {
        ForwardThreeValues(local_7, 5, 0);
    } else if (local_17 == 19) {
        ForwardThreeValues(local_7, 6, 0);
    }
    local_6 = 0;
    if (local_14 == 8) {
        switch (local_17) {
        case 0:
            ForwardThreeValuesWithSelf(12841, local_7, local_6);
            break;
        case 1:
            ForwardThreeValuesWithSelf(13925, local_7, local_6);
            break;
        case 2:
            ForwardThreeValuesWithSelf(15310, local_7, local_6);
            break;
        case 3:
            ForwardThreeValuesWithSelf(13119, local_7, local_6);
            break;
        case 4:
            ForwardThreeValuesWithSelf(13522, local_7, local_6);
            break;
        case 7:
            ForwardThreeValuesWithSelf(14244, local_7, local_6);
            break;
        case 8:
            ForwardThreeValuesWithSelf(14451, local_7, local_6);
            break;
        case 5:
            ForwardThreeValuesWithSelf(14658, local_7, local_6);
            break;
        case 6:
            ForwardThreeValuesWithSelf(14984, local_7, local_6);
            break;
        case 9:
            ForwardThreeValuesWithSelf(15524, local_7, local_6);
            break;
        case 10:
            ForwardThreeValuesWithSelf(15748, local_7, local_6);
            if (local_11) {
                ForwardThreeValuesWithSelf(15984, local_11, 0);
            }
            if (local_12) {
                ForwardThreeValuesWithSelf(15984, local_12, 0);
            }
            break;
        case 15:
            InvokeSoundFnWithCriticalSectionCategory0x40(local_6 + 126, 100);
            break;
        case 16:
            InvokeSoundFnWithCriticalSectionCategory0x40(local_6 + 126, 100);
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
            ForwardThreeValuesWithSelf(16168, local_7, local_6);
            break;
        case 18:
            ForwardThreeValuesWithSelf(16459, local_7, local_6);
            break;
        case 19:
            ForwardThreeValuesWithSelf(16631, local_7, local_6);
            break;
        }
    } else if (local_14 == 7) {
        switch (local_17) {
        case 0:
            ForwardThreeValuesWithSelf(12898, local_7, local_6);
            break;
        case 1:
            ForwardThreeValuesWithSelf(14024, local_7, local_6);
            break;
        case 2:
            ForwardThreeValuesWithSelf(15395, local_7, local_6);
            break;
        case 3:
            ForwardThreeValuesWithSelf(13260, local_7, local_6);
            break;
        case 4:
            ForwardThreeValuesWithSelf(13663, local_7, local_6);
            break;
        case 7:
            ForwardThreeValuesWithSelf(14301, local_7, local_6);
            break;
        case 8:
            ForwardThreeValuesWithSelf(14508, local_7, local_6);
            break;
        case 5:
            ForwardThreeValuesWithSelf(14757, local_7, local_6);
            break;
        case 6:
            ForwardThreeValuesWithSelf(15083, local_7, local_6);
            break;
        case 9:
            ForwardThreeValuesWithSelf(15581, local_7, local_6);
            break;
        case 10:
            ForwardThreeValuesWithSelf(15808, local_7, local_6);
            if (local_11) {
                ForwardThreeValuesWithSelf(16031, local_11, 0);
            }
            if (local_12) {
                ForwardThreeValuesWithSelf(16031, local_12, 0);
            }
            break;
        case 15:
            InvokeSoundFnWithCriticalSectionCategory0x40(local_6 + 127, 100);
            break;
        case 16:
            InvokeSoundFnWithCriticalSectionCategory0x40(local_6 + 127, 100);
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
            ForwardThreeValuesWithSelf(16267, local_7, local_6);
            break;
        case 18:
            ForwardThreeValuesWithSelf(16502, local_7, local_6);
            break;
        case 19:
            ForwardThreeValuesWithSelf(16695, local_7, local_6);
            break;
        }
    } else if (local_14 == 9) {
        switch (local_17) {
        case 0:
            ForwardThreeValuesWithSelf(12976, local_7, local_6);
            break;
        case 1:
            ForwardThreeValuesWithSelf(14081, local_7, local_6);
            break;
        case 2:
            ForwardThreeValuesWithSelf(15410, local_7, local_6);
            break;
        case 3:
            ForwardThreeValuesWithSelf(13401, local_7, local_6);
            break;
        case 4:
            ForwardThreeValuesWithSelf(13804, local_7, local_6);
            break;
        case 7:
            ForwardThreeValuesWithSelf(14358, local_7, local_6);
            break;
        case 8:
            ForwardThreeValuesWithSelf(14565, local_7, local_6);
            break;
        case 5:
            ForwardThreeValuesWithSelf(14835, local_7, local_6);
            break;
        case 6:
            ForwardThreeValuesWithSelf(15161, local_7, local_6);
            break;
        case 9:
            ForwardThreeValuesWithSelf(15638, local_7, local_6);
            break;
        case 10:
            ForwardThreeValuesWithSelf(15868, local_7, local_6);
            if (local_11) {
                ForwardThreeValuesWithSelf(16078, local_11, 0);
            }
            if (local_12) {
                ForwardThreeValuesWithSelf(16078, local_12, 0);
            }
            break;
        case 15:
            InvokeSoundFnWithCriticalSectionCategory0x40(local_6 + 128, 100);
            break;
        case 16:
            InvokeSoundFnWithCriticalSectionCategory0x40(local_6 + 128, 100);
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
            ForwardThreeValuesWithSelf(16324, local_7, local_6);
            break;
        case 18:
            ForwardThreeValuesWithSelf(16545, local_7, local_6);
            break;
        case 19:
            ForwardThreeValuesWithSelf(16738, local_7, local_6);
            break;
        }
    } else if (local_14 == 10) {
        switch (local_17) {
        case 0:
            ForwardThreeValuesWithSelf(13033, local_7, local_6);
            break;
        case 1:
            ForwardThreeValuesWithSelf(14180, local_7, local_6);
            break;
        case 2:
            ForwardThreeValuesWithSelf(15467, local_7, local_6);
            break;
        case 3:
            ForwardThreeValuesWithSelf(13458, local_7, local_6);
            break;
        case 4:
            ForwardThreeValuesWithSelf(13861, local_7, local_6);
            break;
        case 7:
            ForwardThreeValuesWithSelf(14415, local_7, local_6);
            break;
        case 8:
            ForwardThreeValuesWithSelf(14622, local_7, local_6);
            break;
        case 5:
            ForwardThreeValuesWithSelf(14906, local_7, local_6);
            break;
        case 6:
            ForwardThreeValuesWithSelf(15232, local_7, local_6);
            break;
        case 9:
            ForwardThreeValuesWithSelf(15695, local_7, local_6);
            break;
        case 10:
            ForwardThreeValuesWithSelf(15928, local_7, local_6);
            if (local_11) {
                ForwardThreeValuesWithSelf(16125, local_11, 0);
            }
            if (local_12) {
                ForwardThreeValuesWithSelf(16125, local_12, 0);
            }
            break;
        case 15:
            InvokeSoundFnWithCriticalSectionCategory0x40(local_6 + 129, 100);
            break;
        case 16:
            InvokeSoundFnWithCriticalSectionCategory0x40(local_6 + 129, 100);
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
            ForwardThreeValuesWithSelf(16381, local_7, local_6);
            break;
        case 18:
            ForwardThreeValuesWithSelf(16588, local_7, local_6);
            break;
        case 19:
            ForwardThreeValuesWithSelf(16781, local_7, local_6);
            break;
        }
    } else {
        switch (local_17) {
        case 0:
            ForwardThreeValuesWithSelf(13076, local_7, local_6);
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
        SetActorFlagsAndField0x18(1);
    }
    SetActorFlagsAndField0x18(20);
    ForwardVoidCallToRecordPlayerTurn();
    SetActorFlagsAndField0x18(2);
    SwapActorField0x17(local_7, 1);
    if (local_11) {
        SwapActorField0x17(local_11, 1);
    }
    if (local_12) {
        SwapActorField0x17(local_12, 1);
    }
    return;
}

event_0(arg0, arg1) {
    var local_3, local_4;
    local_4 = GetLevelDataValue(11, 0);
    if (local_4 < 9) {
        local_3 = GetLevelDataValue(0, 0);
        AddToLevelTally(local_3);
    } else {
        local_3 = 0;
    }
    ForwardSetActorFlag0x40Field0x16();
    sub_01E73(arg0);
    end;
}

event_1(arg0, arg1) {
    var local_2, local_3;
    local_3 = ForwardCurrentPlayerIndex();
    switch (arg0) {
    case 0:
        break;
    case 1:
        sub_02981(0, 0);
        local_2 = GetLevelDataValue(7, 0);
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
        local_2 = ForwardValueToDestField0x10_15(arg0);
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
        local_2 = GetLevelDataValue(5, 0);
        sub_017A0(arg0, local_2, 4.0f, 0, 3.0f, 0, 0);
        SetGameContextByte0x2F0(18);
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
        ForwardActorPair();
        break;
    }
    end;
}

event_11(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(213));
    end;
}

event_12(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(214));
    end;
}

event_13(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(215));
    end;
}

event_14(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(216));
    end;
}

event_15(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(217));
    end;
}

event_16(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(356));
    end;
}

event_17(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(362));
    end;
}

event_18(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(232));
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
        sub_016E0(GetLevelDataValue(5, 0), arg0, 2.0f, 75.0f, 0.6f, 0.7f);
        SetGameContextByte0x2F0(18);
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
        SetActorFlagsAndField0x18(10);
        HandOverSceneView(arg0, 0, 1);
        ForwardActorPair();
        break;
    }
    end;
}

event_20(arg0, arg1) {
    var local_2, local_4, local_5, local_6, local_7;
    local_7 = GetLevelDataValue(7, 0);
    switch (arg1) {
    case 0:
        CopySceneSlotView(1, 0);
        ForwardActorPoolValue(1);
        SetGameContextByte0x2F0(0);
        ForwardActorVecAndFloatToField0x300Group(arg0, -1.0f);
        PlaceFollowViewEye(0, 0, 4.0f);
        ForwardActorVecAndFloatToField0x300Group(GetLevelDataValue(5, 0), 0);
        ForwardActorPair();
        sub_007C5(arg0, GetActorExtraDataFloatField0x2C(arg0), 1);
        CopySceneSlotView(2, 1);
        ForwardActorPoolValue(2);
        SetGameContextByte0x2F0(4);
        ForwardActorVecAndFloatToField0x300Group(arg0, 0.5f);
        PlaceFollowViewEye(0, -15.0f, 3.0f);
        ForwardActorPair();
        break;
    case 1:
        local_4 = ForwardCurrentPlayerIndex();
        if (GetSlotByteField0x84(local_4) == 17 || local_7 == 2) {
            local_6 = SetResultToSmallRandom() % 10 + 1;
            if (local_6 < 4) {
                local_2 = sub_03214(2);
            } else {
                local_2 = sub_03214(1);
            }
        } else if (local_7 == 1 || local_7 == 3 || local_7 == 13) {
            local_6 = SetResultToSmallRandom() % 10 + 1;
            if (local_6 < 3) {
                local_2 = sub_03214(2);
            } else if (local_6 < 9) {
                local_2 = sub_03214(1);
            } else {
                local_2 = sub_03214(0);
            }
        } else if (local_7 == 12) {
            local_6 = SetResultToSmallRandom() % 10 + 1;
            if (local_6 < 5) {
                local_2 = sub_03214(1);
            } else {
                local_2 = sub_03214(0);
            }
        } else {
            local_6 = SetResultToSmallRandom() % 10 + 1;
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
        local_2 = ForwardValueToDestField0x10_14(arg0);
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
        RecordPlayerItemSlotOrIncrementSoundCategoryCounter(ForwardCurrentPlayerIndex(), ForwardValueToDestField0x10_14(arg0));
        ForwardActorPoolValue(0);
        ForwardActorPair();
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
    ForwardTwoValuesSwitch1(0, 0, 1.8f);
    ForwardTwoValuesSwitch1(0, 1, 1.38834f);
    ForwardTwoValuesSwitch1(0, 2, 0.97497f);
    ForwardTwoValuesSwitch1(0, 3, 0.5625f);
    SetActorExtraDataField0x1CPacked(GetActor(168), 50);
    ForwardLookupToSetCurrentActorContext(168);
    ForwardActorSoundEventFromSlot(115);
    ForwardActorSoundEventFromSlot(116);
    ForwardActorSoundEventFromSlot(117);
    ForwardActorSoundEventFromSlot(152);
    ForwardActorSoundEventFromSlot(153);
    ForwardActorSoundEventFromSlot(154);
    ForwardActorSoundEventFromSlot(155);
    ForwardActorSoundEventFromSlot(156);
    ForwardActorSoundEventFromSlot(157);
    ForwardActorSoundEventFromSlot(158);
    ForwardActorSoundEventFromSlot(159);
    ForwardActorSoundEventFromSlot(160);
    ForwardActorSoundEventFromSlot(161);
    ForwardActorSoundEventFromSlot(162);
    ForwardActorSoundEventFromSlot(163);
    ForwardActorSoundEventFromSlot(164);
    ForwardActorSoundEventFromSlot(165);
    ForwardActorSoundEventFromSlot(166);
    ForwardActorSoundEventFromSlot(151);
    ForwardActorSoundEventFromSlot(179);
    ForwardActorSoundEventFromSlot(223);
    ForwardActorSoundEventFromSlot(224);
    ForwardActorSoundEventFromSlot(225);
    ForwardActorSoundEventFromSlot(226);
    ForwardActorSoundEventFromSlot(227);
    ForwardActorSoundEventFromSlot(228);
    ForwardActorSoundEventFromSlot(229);
    InitBlizzardMonster(GetActor(70), 61, 25255);
    sub_00001(GetActor(70));
    AddActorCode1CLaunch(GetActor(70), 58.0f, 37.0f, 2.5f, 40.0f);
    InitBlizzardMonster(GetActor(71), 61, 25602);
    sub_00001(GetActor(71));
    AddActorCode1CLaunch(GetActor(71), 41.5f, 34.0f, 3.5f, 40.0f);
    InitBlizzardMonster(GetActor(72), 61, 25948);
    sub_00001(GetActor(72));
    AddActorCode1CLaunch(GetActor(72), 50.0f, 22.0f, 2.5f, 40.0f);
    SetActorExtraDataField0x1CPacked(GetActor(73), 50);
    SetActorExtraDataField0x1CPacked(GetActor(74), 100);
    SetActorExtraDataField0x1CPacked(GetActor(75), 50);
    SetActorExtraDataField0x1CPacked(GetActor(76), 50);
    SetActorExtraDataField0x1CPacked(GetActor(77), 50);
    SetActorExtraDataField0x1CPacked(GetActor(125), 50);
    SetActorExtraDataField0x1CPacked(GetActor(126), 50);
    SetActorExtraDataField0x1CPacked(GetActor(127), 50);
    SetActorExtraDataField0x1CPacked(GetActor(128), 50);
    SetActorExtraDataField0x1CPacked(GetActor(129), 50);
    SetActorExtraDataField0x1CPacked(GetActor(130), 50);
    SetActorExtraDataField0x1CPacked(GetActor(131), 50);
    SetActorExtraDataField0x1CPacked(GetActor(132), 50);
    SetActorExtraDataField0x1CPacked(GetActor(133), 50);
    SetActorExtraDataField0x1CPacked(GetActor(134), 50);
    SetActorExtraDataField0x1CPacked(GetActor(135), 50);
    SetActorExtraDataField0x1CPacked(GetActor(136), 100);
    SetActorExtraDataField0x1CPacked(GetActor(137), 50);
    SetActorExtraDataField0x1CPacked(GetActor(169), 100);
    SetActorExtraDataField0x1CPacked(GetActor(173), 50);
    SetActorExtraDataField0x1CPacked(GetActor(174), 50);
    SetActorExtraDataField0x1CPacked(GetActor(175), 50);
    SetActorExtraDataField0x1CPacked(GetActor(176), 10);
    SetActorExtraDataField0x1CPacked(GetActor(177), 50);
    SetActorExtraDataField0x1CPacked(GetActor(178), 50);
    SetActorExtraDataField0x1CPacked(GetActor(236), 50);
    SetActorExtraDataField0x1CPacked(GetActor(237), 100);
    SetActorExtraDataField0x1CPacked(GetActor(238), 50);
    SetActorExtraDataField0x1CPacked(GetActor(239), 50);
    SetActorExtraDataField0x1CPacked(GetActor(240), 50);
    SetActorExtraDataField0x1CPacked(GetActor(241), 50);
    SetActorExtraDataField0x1CPacked(GetActor(242), 50);
    SetActorExtraDataField0x1CPacked(GetActor(243), 100);
    SetActorExtraDataField0x1CPacked(GetActor(244), 50);
    SetActorExtraDataField0x1CPacked(GetActor(245), 100);
    SetActorExtraDataField0x1CPacked(GetActor(246), 100);
    SetActorExtraDataField0x1CPacked(GetActor(247), 50);
    SetActorExtraDataField0x1CPacked(GetActor(248), 50);
    SetActorExtraDataField0x1CPacked(GetActor(249), 50);
    SetActorExtraDataField0x1CPacked(GetActor(250), 50);
    SetActorExtraDataField0x1CPacked(GetActor(251), 50);
    SetActorExtraDataField0x1CPacked(GetActor(255), 10);
    SetActorExtraDataField0x1CPacked(GetActor(256), 50);
    SetActorExtraDataField0x1CPacked(GetActor(257), 50);
    SetActorExtraDataField0x1CPacked(GetActor(258), 50);
    SetActorExtraDataField0x1CPacked(GetActor(259), 50);
    SetActorExtraDataField0x1CPacked(GetActor(261), 50);
    SetActorExtraDataField0x1CPacked(GetActor(262), 10);
    SetActorExtraDataField0x1CPacked(GetActor(263), 10);
    SetActorExtraDataField0x1CPacked(GetActor(264), 10);
    SetActorExtraDataField0x1CPacked(GetActor(265), 10);
    SetActorExtraDataField0x1CPacked(GetActor(266), 10);
    SetActorExtraDataField0x1CPacked(GetActor(267), 10);
    SetActorExtraDataField0x1CPacked(GetActor(268), 10);
    SetActorExtraDataField0x1CPacked(GetActor(269), 50);
    SetActorExtraDataField0x1CPacked(GetActor(270), 50);
    SetActorExtraDataField0x1CPacked(GetActor(271), 50);
    SetActorExtraDataField0x1CPacked(GetActor(272), 50);
    SetActorExtraDataField0x1CPacked(GetActor(275), 50);
    SetActorExtraDataField0x1CPacked(GetActor(276), 10);
    SetActorExtraDataField0x1CPacked(GetActor(277), 10);
    SetActorExtraDataField0x1CPacked(GetActor(278), 10);
    SetActorExtraDataField0x1CPacked(GetActor(279), 10);
    SetActorExtraDataField0x1CPacked(GetActor(281), 10);
    SetActorExtraDataField0x1CPacked(GetActor(282), 10);
    SetActorExtraDataField0x1CPacked(GetActor(283), 100);
    SetActorExtraDataField0x1CPacked(GetActor(284), 100);
    SetActorExtraDataField0x1CPacked(GetActor(285), 50);
    SetActorExtraDataField0x1CPacked(GetActor(286), 50);
    SetActorExtraDataField0x1CPacked(GetActor(287), 50);
    SetActorExtraDataField0x1CPacked(GetActor(288), 50);
    SetActorExtraDataField0x1CPacked(GetActor(289), 50);
    SetActorExtraDataField0x1CPacked(GetActor(290), 50);
    SetActorExtraDataField0x1CPacked(GetActor(291), 50);
    SetActorExtraDataField0x1CPacked(GetActor(292), 50);
    SetActorExtraDataField0x1CPacked(GetActor(293), 50);
    SetActorExtraDataField0x1CPacked(GetActor(294), 50);
    SetActorExtraDataField0x1CPacked(GetActor(295), 50);
    SetActorExtraDataField0x1CPacked(GetActor(296), 50);
    SetActorExtraDataField0x1CPacked(GetActor(318), 50);
    SetActorExtraDataField0x1CPacked(GetActor(319), 50);
    SetActorExtraDataField0x1CPacked(GetActor(320), 50);
    SetActorExtraDataField0x1CPacked(GetActor(321), 50);
    SetActorExtraDataField0x1CPacked(GetActor(322), 50);
    SetActorExtraDataField0x1CPacked(GetActor(323), 50);
    SetActorExtraDataField0x1CPacked(GetActor(324), 50);
    SetActorExtraDataField0x1CPacked(GetActor(325), 50);
    SetActorExtraDataField0x1CPacked(GetActor(326), 50);
    SetActorExtraDataField0x1CPacked(GetActor(327), 50);
    SetActorExtraDataField0x1CPacked(GetActor(328), 50);
    SetActorExtraDataField0x1CPacked(GetActor(329), 50);
    SetActorExtraDataField0x1CPacked(GetActor(330), 50);
    SetActorExtraDataField0x1CPacked(GetActor(331), 50);
    SetActorExtraDataField0x1CPacked(GetActor(332), 50);
    SetActorExtraDataField0x1CPacked(GetActor(333), 100);
    SetActorExtraDataField0x1CPacked(GetActor(334), 50);
    SetActorExtraDataField0x1CPacked(GetActor(335), 50);
    SetActorExtraDataField0x1CPacked(GetActor(336), 50);
    SetActorExtraDataField0x1CPacked(GetActor(337), 50);
    SetActorExtraDataField0x1CPacked(GetActor(338), 50);
    SetActorExtraDataField0x1CPacked(GetActor(339), 50);
    SetActorExtraDataField0x1CPacked(GetActor(340), 50);
    SetActorExtraDataField0x1CPacked(GetActor(341), 50);
    SetActorExtraDataField0x1CPacked(GetActor(342), 50);
    SetActorExtraDataField0x1CPacked(GetActor(343), 50);
    SetActorExtraDataField0x1CPacked(GetActor(344), 50);
    SetActorExtraDataField0x1CPacked(GetActor(345), 10);
    SetActorExtraDataField0x1CPacked(GetActor(346), 10);
    SetActorExtraDataField0x1CPacked(GetActor(347), 10);
    SetActorExtraDataField0x1CPacked(GetActor(348), 10);
    SetActorExtraDataField0x1CPacked(GetActor(358), 50);
    SetActorExtraDataField0x1CPacked(GetActor(359), 50);
    SetActorExtraDataField0x1CPacked(GetActor(234), 50);
    SetActorExtraDataField0x1CPacked(GetActor(235), 50);
    SetActorExtraDataField0x1CPacked(GetActor(252), 100);
    SetActorExtraDataField0x1CPacked(GetActor(253), 100);
    SetActorExtraDataField0x1CPacked(GetActor(254), 100);
    SetBitFlagOnIndirectPtr1(GetActor(252), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(253), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(254), 64 | 0x20000000);
    local_5 = GetLevelDataValue(10, 0);
    local_6 = GetLevelDataValue(9, 0);
    if (local_5 == 1 && local_6 == 2 || local_5 == 2 && local_6 == 1) {
        ClearBitFlagOnIndirectPtr1(GetActor(254), 64 | 0x20000000);
    } else if (local_5 == 1 && local_6 == 3 || local_5 == 3 && local_6 == 1) {
        ClearBitFlagOnIndirectPtr1(GetActor(253), 64 | 0x20000000);
    } else if (local_5 == 2 && local_6 == 3 || local_5 == 3 && local_6 == 2) {
        ClearBitFlagOnIndirectPtr1(GetActor(252), 64 | 0x20000000);
    }
    InitActorCollisionShapeAndLevelExitCallback(78, ForwardFloatAdd(3.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(79, ForwardFloatAdd(3.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(80, ForwardFloatAdd(3.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(81, ForwardFloatAdd(3.0f, 0.05f), 5.5f);
    InitActorCollisionShapeAndLevelExitCallback(82, ForwardFloatAdd(3.0f, 0.05f), 5.7f);
    InitActorCollisionShapeAndLevelExitCallback(83, ForwardFloatAdd(3.01f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(84, ForwardFloatAdd(3.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(124, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    ForwardSpawnParams5(GetActor(85), GetActor(88), 26515, 42.0f, 31.0f);
    AttachType8ControllerActor(GetActor(86), 1);
    SetLilyPadLaunch(GetActor(85), 1.8f, 68.755f);
    SetLilyPadTextures(GetActor(85), GetActor(86), 204, 205, 206, 207);
    ForwardSpawnParams5(GetActor(88), GetActor(85), 26848, 40.0f, 52.0f);
    AttachType8ControllerActor(GetActor(89), 1);
    SetLilyPadLaunch(GetActor(88), 1.8f, 68.755f);
    SetLilyPadTextures(GetActor(88), GetActor(89), 204, 205, 206, 207);
    ForwardSpawnParams5(GetActor(91), GetActor(94), 27181, 46.0f, 6.0f);
    AttachType8ControllerActor(GetActor(92), 1);
    SetLilyPadLaunch(GetActor(91), 1.8f, 68.755f);
    SetLilyPadTextures(GetActor(91), GetActor(92), 204, 205, 206, 207);
    ForwardSpawnParams5(GetActor(94), GetActor(91), 27513, 43.0f, 23.0f);
    AttachType8ControllerActor(GetActor(95), 1);
    SetLilyPadLaunch(GetActor(94), 1.8f, 68.755f);
    SetLilyPadTextures(GetActor(94), GetActor(95), 204, 205, 206, 207);
    ForwardSpawnParams5(GetActor(97), GetActor(120), 27846, 85.0f, 17.0f);
    AttachType8ControllerActor(GetActor(98), 1);
    SetLilyPadLaunch(GetActor(97), 1.8f, 68.755f);
    SetLilyPadTextures(GetActor(97), GetActor(98), 204, 205, 206, 207);
    ForwardSpawnParams5(GetActor(120), GetActor(97), 28179, 48.0f, 28.0f);
    AttachType8ControllerActor(GetActor(121), 1);
    SetLilyPadLaunch(GetActor(120), 1.8f, 68.755f);
    SetLilyPadTextures(GetActor(120), GetActor(121), 204, 205, 206, 207);
    InitCloud(GetActor(138), 28512, 0, GetActor(138), GetActor(139), GetActor(140));
    InitCloud(GetActor(360), 28512, 0, GetActor(360), GetActor(139), GetActor(140));
    SetBitFlagOnIndirectPtr1(GetActor(218), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(219), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(220), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(221), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(222), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(357), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(361), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(231), 8192);
    ForwardSpawnParams1(GetActor(208), GetActor(213), 28918, 23.0f, 26.0f);
    ForwardSpawnParams1(GetActor(209), GetActor(214), 28918, 62.0f, 10.0f);
    ForwardSpawnParams1(GetActor(210), GetActor(215), 28918, 10.0f, 35.0f);
    ForwardSpawnParams1(GetActor(211), GetActor(216), 28918, 38.0f, 43.0f);
    ForwardSpawnParams1(GetActor(212), GetActor(217), 28918, 44.25f, 35.25f);
    ForwardSpawnParams1(GetActor(355), GetActor(356), 28918, 71.0f, 57.0f);
    ForwardSpawnParams1(GetActor(363), GetActor(362), 28918, 3.0f, 38.0f);
    ForwardSpawnParams1(GetActor(233), GetActor(232), 28918, 51.0f, 26.0f);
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
    local_3 = GetLevelDataValue(14, 0);
    g[4111] = 1 | HI;
    g[4110] = 0;
    local_2 = 0;
    while (local_2 < local_3) {
        if (!GetLevelDataValue(16, local_2)) {
            local_4 = GetLevelDataValue(13, GetLevelDataValue(6, local_2));
            if (local_4 > g[4110]) {
                g[4110] = local_4;
                g[4111] = local_2;
            }
        }
        local_2 += 1;
    }
    return;
}

sub_08794(arg0) {
    var local_2, local_3, local_4;
    if (arg0 >= 0) {
        DispatchLevelDataField(24, arg0);
        local_2 = ForwardLevelDataParams3(arg0, 0);
        local_3 = ForwardLevelDataParams3(arg0, 1);
        local_4 = ForwardLevelDataParams3(arg0, 2);
        ForwardVec3(local_2, local_3, local_4);
        sub_08DFF();
    } else {
        ForwardVec3FromLevelData();
        DispatchLevelDataField(24, -1);
        sub_09337();
    }
    DispatchLevelDataField(20, 0);
    return;
}

sub_087FF(arg0) {
    var local_2, local_3;
    if (arg0 > 0 && arg0 < 1000) {
        local_3 = GetActor(arg0);
        if (CopyIndirectFieldOrZero1(local_3) & (0x20000000 | 64)) {
            return 0;
        }
        if (ForwardActorField0x16(local_3) != 12) {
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
        g[4109] = 0;
        local_2 = 0;
    } else {
        if (arg0 < 1000) {
            local_3 = GetActor(arg0);
            if (CopyIndirectFieldOrZero1(local_3) & (0x20000000 | 64)) {
                return 0;
            }
            if (ForwardActorField0x16(local_3) != 12) {
                return 0;
            }
            arg0 = ForwardActorField0x17(local_3);
        }
        g[4109] = arg0;
        if (arg0 == g[4102]) {
            local_2 = 80;
        } else if (arg0 == g[4103]) {
            local_2 = 60;
        } else if (arg0 == g[4104]) {
            local_2 = 40;
        } else if (arg0 == g[4105]) {
            local_2 = 20;
        } else if (arg0 == g[4106]) {
            local_2 = -20;
        } else if (arg0 == g[4107]) {
            local_2 = -40;
        } else {
            local_2 = 10;
        }
    }
    return local_2;
}

sub_0891C(arg0) {
    var local_2, local_3;
    if (g[4108] == 0) {
        local_2 = 0;
    } else {
        local_3 = fabsf(ForwardFloatSub(g[4108], arg0));
        if (local_3 > 20.0f) {
            local_2 = 0;
        } else {
            local_2 = 40 - ForwardFloatToIntCast(local_3) * 2;
        }
    }
    return local_2;
}

sub_08966(arg0) {
    var local_2, local_3, local_4, local_5, local_6, local_7, local_8, local_9, local_10, local_11, local_12;
    local_4 = 1 | HI;
    local_11 = 0;
    local_5 = DispatchLevelDataField(18, 0);
    local_3 = StartTableSearch(g[4112], 4, arg0, local_5);
    if (local_3) {
        do {
            local_3 -= 1;
            if (!(local_3 == DispatchLevelDataField(26, 0))) {
                local_8 = ForwardLevelDataParams3(local_3, 0);
                local_9 = ForwardLevelDataParams3(local_3, 1);
                local_10 = ForwardLevelDataParams3(local_3, 2);
                ForwardVec3(local_8, local_9, local_10);
                local_7 = ForwardLevelDataParams3(local_3, 3);
                if (!(!sub_087FF(local_7))) {
                    local_6 = DispatchLevelDataField(9, 0);
                    if (local_5 >= local_6 && sub_08D2F()) {
                        local_7 = sub_0891C(local_6) + sub_08852(local_7);
                        if (local_7 > local_11) {
                            local_11 = local_7;
                            local_4 = local_3;
                            local_12 = g[4109];
                        }
                    }
                }
            }
            local_3 = ForwardLevelDataParams2();
        } while (local_3);
    }
    g[4109] = local_12;
    local_2 = local_4;
    return local_2;
}

sub_08A5E(arg0) {
    var local_2, local_3, local_4, local_5, local_6, local_7, local_8, local_9, local_10;
    local_4 = 1 | HI;
    local_5 = 0;
    local_6 = DispatchLevelDataField(18, 0);
    local_3 = StartTableSearch(g[4112], 4, arg0, local_6);
    if (local_3) {
        do {
            local_3 -= 1;
            if (!(local_3 == DispatchLevelDataField(26, 0))) {
                local_8 = ForwardLevelDataParams3(local_3, 0);
                local_9 = ForwardLevelDataParams3(local_3, 1);
                local_10 = ForwardLevelDataParams3(local_3, 2);
                ForwardVec3(local_8, local_9, local_10);
                local_7 = DispatchLevelDataField(9, 0);
                if (local_6 >= local_7 && local_7 > local_5) {
                    if (sub_08D2F()) {
                        local_4 = local_3;
                        local_5 = local_7;
                    }
                }
            }
            local_3 = ForwardLevelDataParams2();
        } while (local_3);
    }
    local_2 = local_4;
    return local_2;
}

sub_08BDD(arg0) {
    var local_2, local_3, local_4, local_5, local_6, local_7, local_8, local_9, local_10;
    local_4 = 1 | HI;
    local_6 = DispatchLevelDataField(18, 0);
    local_5 = 99999.9f;
    local_3 = StartTableSearch(g[4112], 4, arg0, local_6);
    if (local_3) {
        do {
            local_3 -= 1;
            if (!(local_3 == DispatchLevelDataField(26, 0))) {
                local_8 = ForwardLevelDataParams3(local_3, 0);
                local_9 = ForwardLevelDataParams3(local_3, 1);
                local_10 = ForwardLevelDataParams3(local_3, 2);
                ForwardVec3(local_8, local_9, local_10);
                local_7 = DispatchLevelDataField(9, 0);
                if (local_6 >= local_7) {
                    local_7 = DispatchLevelDataField(27, 0);
                    if (local_7 < local_5) {
                        local_4 = local_3;
                        local_5 = local_7;
                    }
                }
            }
            local_3 = ForwardLevelDataParams2();
        } while (local_3);
    }
    local_2 = local_4;
    return local_2;
}

sub_08CA9() {
    var local_2, local_3, local_4;
    local_3 = DispatchLevelDataField(18, 0);
    local_4 = DispatchLevelDataField(15, 0);
    if (local_3 > local_4) {
        if (ForwardFloatMul(local_4, 0.5f) > DispatchLevelDataField(12, 0)) {
            sub_09337();
            g[4101] = DispatchLevelDataField(12, 0);
            if (ForwardFloatMul(local_4, 0.5f) < g[4101]) {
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
    local_5 = DispatchLevelDataField(1, 0);
    local_6 = DispatchLevelDataField(2, 0);
    g[4097] = DispatchLevelDataField(9, 0);
    g[4098] = DispatchLevelDataField(10, 0);
    g[4099] = DispatchLevelDataField(11, 0);
    local_4 = DispatchLevelDataField(9, 0);
    DispatchLevelDataField(22, local_4);
    DispatchLevelDataField(21, 0);
    g[4097] = DispatchLevelDataField(9, 0);
    g[4101] = DispatchLevelDataField(12, 0);
    g[4100] = ForwardFloatSub(g[4101], g[4097]);
    local_3 = 1;
    if (fabsf(g[4100]) > 0.2f) {
        sub_09170();
        local_3 = sub_0901B();
    }
    DispatchLevelDataField(4, local_5);
    DispatchLevelDataField(5, local_6);
    local_2 = local_3;
    return local_2;
}

sub_08DFF() {
    var local_2;
    g[4097] = DispatchLevelDataField(9, 0);
    g[4098] = DispatchLevelDataField(10, 0);
    g[4099] = DispatchLevelDataField(11, 0);
    local_2 = DispatchLevelDataField(9, 0);
    DispatchLevelDataField(22, local_2);
    DispatchLevelDataField(21, 0);
    g[4097] = DispatchLevelDataField(9, 0);
    g[4101] = DispatchLevelDataField(12, 0);
    g[4100] = ForwardFloatSub(g[4101], g[4097]);
    if (fabsf(g[4100]) > 0.25f) {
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
    local_10 = g[4101];
    local_4 = DispatchLevelDataField(2, 0);
    local_7 = 0.25f;
    local_11 = 0;
    local_6 = 0;
    local_5 = fabsf(ForwardFloatSub(g[4101], g[4097]));
    local_9 = g[4101] < g[4097];
    local_3 = 0;
    do {
        local_8 = local_9;
        if (local_8) {
            if (!DispatchLevelDataField(8, local_7)) {
                local_7 = ForwardFloatMul(local_7, 0.5f);
                local_11 += 1;
                if (local_11 > 3) {
                    DispatchLevelDataField(21, 0);
                    return 0;
                }
            } else {
                local_11 = 0;
            }
        } else {
            DispatchLevelDataField(8, local_7 | HI);
            local_11 = 0;
        }
        sub_09148(g[4101]);
        DispatchLevelDataField(21, 0);
        g[4101] = DispatchLevelDataField(12, 0);
        g[4100] = fabsf(ForwardFloatSub(g[4101], g[4097]));
        if (g[4100] < 0.1f) {
            return 1;
        }
        if (fabsf(ForwardFloatSub(local_5, g[4100])) < 0.01f) {
            if (local_6 > 2) {
                return 1;
            }
            DispatchLevelDataField(5, local_4);
            g[4101] = local_10;
            return 0;
        }
        local_5 = g[4100];
        local_9 = g[4101] < g[4097];
        if (local_8 != local_9) {
            local_7 = ForwardFloatMul(local_7, 0.5f);
            local_6 += 1;
        }
        if (!local_9) {
            sub_092C1();
        }
        g[4101] = DispatchLevelDataField(12, 0);
        local_3 += 1;
    } while (local_3 < 60);
    if (local_10 < g[4101]) {
        DispatchLevelDataField(5, local_4);
        g[4101] = local_10;
    }
    local_2 = 0;
    return local_2;
}

sub_09148(arg0) {
    var local_2;
    local_2 = DispatchLevelDataField(0, 0);
    if (fabsf(local_2) >= 0.5f) {
        DispatchLevelDataField(6, local_2);
    }
    return;
}

sub_09170() {
    var local_2, local_3, local_4, local_5, local_6, local_7;
    local_3 = DispatchLevelDataField(18, 0);
    if (local_3 > g[4101]) {
        if (ForwardFloatMul(local_3, 0.5f) > g[4101]) {
            local_7 = 0;
            local_3 = g[4101];
            local_5 = DispatchLevelDataField(1, 0);
            do {
                if (local_7 == 0) {
                    local_4 = local_3;
                    local_6 = local_5;
                }
                local_5 = DispatchLevelDataField(7, -2.0f);
                DispatchLevelDataField(21, 0);
                local_3 = DispatchLevelDataField(12, 0);
                if (local_3 >= local_4) {
                    local_7 = 0;
                } else {
                    local_7 += 1;
                }
            } while (local_3 >= local_4 || local_7 > 3);
            DispatchLevelDataField(4, local_6);
            DispatchLevelDataField(21, 0);
            g[4101] = DispatchLevelDataField(12, 0);
        }
    }
    return local_2;
}

sub_09231() {
    var local_2, local_3, local_4, local_5;
    g[4097] = DispatchLevelDataField(9, 0);
    g[4101] = DispatchLevelDataField(12, 0);
    local_2 = DispatchLevelDataField(1, 0);
    local_3 = fabsf(ForwardFloatSub(g[4101], g[4097]));
    do {
        local_5 = local_2;
        local_2 = DispatchLevelDataField(7, -1.0f);
        DispatchLevelDataField(21, 0);
        g[4101] = DispatchLevelDataField(12, 0);
        local_4 = fabsf(ForwardFloatSub(g[4101], g[4097]));
    } while (local_3 >= local_4);
    DispatchLevelDataField(4, local_5);
    return;
}

sub_092C1() {
    var local_2, local_3, local_4, local_5, local_6;
    local_4 = DispatchLevelDataField(1, 0);
    local_6 = local_4;
    local_3 = 0;
    do {
        local_5 = local_4;
        local_4 = DispatchLevelDataField(7, -1.0f);
        DispatchLevelDataField(21, 0);
        local_2 = DispatchLevelDataField(12, 0);
        if (local_2 >= g[4101]) {
            goto L0932B;
        }
        if (local_2 < g[4097]) {
            goto L0932B;
        }
        local_3 += 1;
    } while (local_3 < 30);
    local_5 = local_6;
L0932B:
    DispatchLevelDataField(4, local_5);
    return;
}

sub_09337() {
    var local_2, local_3, local_4, local_5;
    g[4097] = DispatchLevelDataField(9, 0);
    g[4101] = DispatchLevelDataField(12, 0);
    local_2 = g[4101];
    local_4 = DispatchLevelDataField(1, 0);
    do {
        local_3 = local_2;
        local_5 = local_4;
        local_4 = DispatchLevelDataField(7, -1.0f);
        sub_09148(local_2);
        DispatchLevelDataField(21, 0);
        local_2 = DispatchLevelDataField(12, 0);
    } while (local_2 > local_3 && local_2 < g[4097]);
    DispatchLevelDataField(4, local_5);
    return;
}

event_22(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1005;
    g[4107] = 1020;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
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
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1007;
    g[4107] = 1006;
    g[4108] = 18.0f;
    local_3 = GetLevelDataValue(11, 0);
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
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 1029;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 1020;
    g[4108] = 0;
    sub_0872E();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_08966(60.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_08966(20.0f);
        break;
    case 2:
        g[4108] = 0;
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
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08794(local_2);
    end;
}

event_25(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 1016;
    g[4104] = 1030;
    g[4105] = 0;
    g[4106] = 1018;
    g[4107] = 1000;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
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
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1004;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 1029;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08966(80.0f);
        break;
    case 1:
        g[4108] = 10.0f;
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
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1018;
    g[4107] = 0;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 10 + 11);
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
    DispatchLevelDataField(30, ForwardFloatAdd(0.75f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.24f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 0;
    g[4107] = 0;
    g[4108] = 12.0f;
    sub_0872E();
    local_3 = GetLevelDataValue(11, 0);
    if (local_3 >= 2) {
        if (GetLevelDataValue(13, arg0) + 700 < g[4110]) {
            ForwardArraySlotField0x9C(arg0, 37817);
            sub_093B9(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 10 + 4);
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
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 1016;
    g[4104] = 1029;
    g[4105] = 0;
    g[4106] = 1018;
    g[4107] = 1000;
    g[4108] = 0;
    sub_0872E();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 10.0f;
        local_2 = sub_08966(180.0f);
        break;
    case 1:
        g[4108] = 0;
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
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08794(local_2);
    end;
}

event_30(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1006;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1007;
    g[4107] = 1002;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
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
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1016;
    g[4103] = 1029;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1018;
    g[4107] = 1027;
    g[4108] = 0;
    sub_0872E();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_08966(45.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_08966(40.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_08966(30.0f);
        break;
    case 3:
        g[4108] = 0;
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
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08794(local_2);
    end;
}

event_32(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1016;
    g[4107] = 1018;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08966(160.0f);
        break;
    case 1:
        local_2 = sub_08966(30.0f);
        break;
    case 2:
        g[4108] = 10.0f;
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
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1004;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1018;
    g[4107] = 0;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 20.0f;
        local_2 = sub_08966(60.0f);
        break;
    case 1:
        g[4108] = 14.0f;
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
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1016;
    g[4103] = 1027;
    g[4104] = 1029;
    g[4105] = 0;
    g[4106] = 1018;
    g[4107] = 1000;
    g[4108] = 0;
    sub_0872E();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_08966(90.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_08966(90.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_08966(90.0f);
        break;
    case 3:
        g[4108] = 0;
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
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08794(local_2);
    end;
}

event_35(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1027;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1006;
    g[4107] = 1007;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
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
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 1016;
    g[4104] = 1030;
    g[4105] = 0;
    g[4106] = 1018;
    g[4107] = 1000;
    g[4108] = 10.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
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
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.88f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.11f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 1016;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 1029;
    g[4108] = 0;
    sub_0872E();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_08966(30.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_08966(30.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_08966(30.0f);
        break;
    case 3:
        g[4108] = 0;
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
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08794(local_2);
    end;
}

event_38(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1000;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1007;
    g[4107] = 1006;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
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
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 1016;
    g[4104] = 1030;
    g[4105] = 0;
    g[4106] = 1018;
    g[4107] = 1000;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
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
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.95f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.04f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 1000;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1018;
    g[4107] = 0;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 10 + 5);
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
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 1029;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1028;
    g[4108] = 0;
    sub_0872E();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_08966(30.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_08966(45.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_08966(45.0f);
        break;
    case 3:
        g[4108] = 0;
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
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08794(local_2);
    end;
}

event_42(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1200;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1027;
    g[4107] = 1029;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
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
    local_4 = GetLevelDataValue(14, 0);
    local_6 = GetLevelDataValue(10, 0);
    local_7 = GetLevelDataValue(9, 0);
    if (local_7 == 1 && local_6 == 2) {
        g[4112] = 72;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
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
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 1 && local_6 == 3) {
        g[4112] = 73;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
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
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 2 && local_6 == 1) {
        g[4112] = 74;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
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
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 2 && local_6 == 3) {
        g[4112] = 75;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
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
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 3 && local_6 == 1) {
        g[4112] = 76;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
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
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else {
        g[4112] = 77;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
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
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    }
    return;
}
