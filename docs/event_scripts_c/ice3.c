// ice3.db: 50 events, 41 subroutines (tools/kerovm_decompile.py)

sub_0073E() {
    var local_2, local_3;
    local_3 = ForwardValueToDestField0x10_19(0);
    if (local_3) {
        SetBitFlagOnIndirectPtr1(local_3, 0x100000);
        AllocTaskAndApplySpawnTemplateInline1(local_3, 0, 2, 17);
        StepTrailPool(local_3, 1, 2, 19);
        AllocTaskAndApplySpawnTemplateInline1(local_3, 2, 2, 18);
        AllocTaskAndApplySpawnTemplate(local_3, 3, 10, 20, GetActor(27));
        SetTaskAngleField0x78AndCallbackField0x14(local_3, 3, 60.0f);
        SetTaskFlags(local_3, 3, 2048);
        SetTaskFlags(local_3, -1, 4);
    }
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

sub_0167D(arg0) {
    SetActorExtraDataByteField0x23AndSubState(arg0, 1);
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

sub_01C93(arg0) {
    var local_2;
    local_2 = GetLevelDataValue(8, 0);
    if (local_2 == 0 || local_2 == 1) {
        SetGimmickSeenBits(11, 1 << arg0);
        if (GetGimmickSeenBits(11) == 15) {
            UnlockBottleCap(37);
        }
    }
    return;
}

sub_01ECD(arg0) {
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
            sub_05551();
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

sub_02284() {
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

sub_023E0(arg0, arg1) {
    var local_2, local_3;
    local_2 = UpdateLevelTallySoundAndCounter(1, arg1);
    local_3 = ForwardSpawnParams3(0, 2, 0, local_2, arg0);
    ForwardSpawnParams6(local_3, 1, 3.0f, 0);
    AddToLevelTally(local_2);
    return;
}

sub_0241C(arg0, arg1) {
    var local_2, local_3, local_4;
    local_4 = GetLevelDataValue(5, 0);
    local_2 = UpdateLevelTallySoundAndCounter(3, arg1);
    local_3 = ForwardSpawnParams3(0, 2, 0, local_2, local_4);
    ForwardSpawnParams6(local_3, 1, 3.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_3, 0, 0.5f, 0);
    AddToLevelTally(local_2);
    return;
}

sub_02929(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = GetLevelDataValue(5, 0);
    local_3 = UpdateLevelTallySoundAndCounter(43, arg1);
    local_4 = ForwardSpawnParams3(0, 2, 0, local_3, local_2);
    ForwardSpawnParams6(local_4, 1, 3.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_4, 0, 1.0f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_029DB(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = GetLevelDataValue(5, 0);
    local_3 = UpdateLevelTallySoundAndCounter(41, arg1);
    local_4 = ForwardSpawnParams3(0, 2, 0, local_3, local_2);
    ForwardSpawnParams6(local_4, 1, 2.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_4, 0, 0.5f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_02A8D(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = GetLevelDataValue(5, 0);
    local_3 = UpdateLevelTallySoundAndCounter(33, arg1);
    local_4 = ForwardSpawnParams3(0, 2, 0, local_3, local_2);
    ForwardSpawnParams6(local_4, 1, 1.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_4, 0, 2.0f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_02BF1(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = GetLevelDataValue(5, 0);
    local_3 = UpdateLevelTallySoundAndCounter(9, arg1);
    local_4 = ForwardSpawnParams3(0, 2, 0, local_3, local_2);
    ForwardSpawnParams6(local_4, 1, 1.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_4, 0, 1.0f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_02FCA(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = GetLevelDataValue(5, 0);
    local_3 = UpdateLevelTallySoundAndCounter(46, arg1);
    local_4 = ForwardSpawnParams3(0, 2, 0, local_3, arg0);
    ForwardSpawnParams6(local_4, 1, 3.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_4, 0, 0.8f, -0.5f);
    AddToLevelTally(local_3);
    return;
}

sub_03025(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = GetLevelDataValue(5, 0);
    local_3 = UpdateLevelTallySoundAndCounter(47, arg1);
    local_4 = ForwardSpawnParams3(0, 2, 0, local_3, local_2);
    ForwardSpawnParams6(local_4, 1, 1.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_4, 0, 0.5f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_031A2() {
    ClearWeightedRollTables();
    AddWeightedRollOutcome(0, 1, 34);
    AddWeightedRollOutcome(0, 2, 33);
    AddWeightedRollOutcome(0, 3, 33);
    AddWeightedRollOutcome(1, 5, 10);
    AddWeightedRollOutcome(1, 7, 10);
    AddWeightedRollOutcome(1, 8, 10);
    AddWeightedRollOutcome(1, 9, 10);
    AddWeightedRollOutcome(1, 10, 10);
    AddWeightedRollOutcome(1, 11, 10);
    AddWeightedRollOutcome(1, 12, 10);
    AddWeightedRollOutcome(1, 13, 10);
    AddWeightedRollOutcome(1, 14, 10);
    AddWeightedRollOutcome(1, 16, 10);
    AddWeightedRollOutcome(2, 4, 33);
    AddWeightedRollOutcome(2, 6, 33);
    AddWeightedRollOutcome(2, 15, 34);
    Empty348();
    return;
}

sub_0326E(arg0) {
    var local_2;
    local_2 = RollWeightedTable(arg0);
    return local_2;
}

sub_053F1() {
    var local_2, local_3, local_4, local_5;
    local_2 = GetLevelDataValue(10, 0);
    local_3 = GetLevelDataValue(4, 0);
    local_4 = GetLevelDataValue(17, 0);
    local_5 = GetLevelDataValue(18, 0);
    switch (local_2) {
    case 1:
        SetVec3FieldViaIndirectPtr0x38(local_3, 21.88f, 0, 9.015f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 21.88f, 0, 9.015f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 21.88f, 0, 9.015f);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 58.65f, 8.5f, 47.42f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 58.65f, 8.5f, 47.42f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 58.65f, 8.5f, 47.42f);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 17.25f, 0, 67.25f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 17.25f, 0, 67.25f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 17.25f, 0, 67.25f);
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

sub_05551() {
    var local_2, local_3, local_4, local_5, local_6, local_7, local_8, local_9, local_10, local_11, local_12, local_13, local_14, local_15, local_16, local_17;
    sub_053F1();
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
        ForwardAxisAngleToSceneRotation(-0.79f, 0.55f, -0.268f, 0.297f);
        SetVecXYZ(22.44f, 0.98f, 5.5f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 22.44f, 0.98f, 5.5f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 22.44f, 0.98f, 5.5f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 22.44f, 0.98f, 5.5f);
        }
        break;
    case 2:
        ForwardAxisAngleToSceneRotation(-0.029f, 0.991f, -0.124f, 2.507f);
        SetVecXYZ(60.41f, 9.41f, 50.06f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 60.41f, 9.41f, 50.06f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 60.41f, 9.41f, 50.06f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 60.41f, 9.41f, 50.06f);
        }
        break;
    case 3:
        ForwardAxisAngleToSceneRotation(-0.006f, 0.992f, -0.122f, 2.815f);
        SetVecXYZ(18.23f, 0.81f, 70.04f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 18.23f, 0.81f, 70.04f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 18.23f, 0.81f, 70.04f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 18.23f, 0.81f, 70.04f);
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
            ForwardThreeValuesWithSelf(12931, local_7, local_6);
            break;
        case 1:
            ForwardThreeValuesWithSelf(14015, local_7, local_6);
            break;
        case 2:
            ForwardThreeValuesWithSelf(15400, local_7, local_6);
            break;
        case 3:
            ForwardThreeValuesWithSelf(13209, local_7, local_6);
            break;
        case 4:
            ForwardThreeValuesWithSelf(13612, local_7, local_6);
            break;
        case 7:
            ForwardThreeValuesWithSelf(14334, local_7, local_6);
            break;
        case 8:
            ForwardThreeValuesWithSelf(14541, local_7, local_6);
            break;
        case 5:
            ForwardThreeValuesWithSelf(14748, local_7, local_6);
            break;
        case 6:
            ForwardThreeValuesWithSelf(15074, local_7, local_6);
            break;
        case 9:
            ForwardThreeValuesWithSelf(15614, local_7, local_6);
            break;
        case 10:
            ForwardThreeValuesWithSelf(15838, local_7, local_6);
            if (local_11) {
                ForwardThreeValuesWithSelf(16074, local_11, 0);
            }
            if (local_12) {
                ForwardThreeValuesWithSelf(16074, local_12, 0);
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
            ForwardThreeValuesWithSelf(16258, local_7, local_6);
            break;
        case 18:
            ForwardThreeValuesWithSelf(16549, local_7, local_6);
            break;
        case 19:
            ForwardThreeValuesWithSelf(16721, local_7, local_6);
            break;
        }
    } else if (local_14 == 7) {
        switch (local_17) {
        case 0:
            ForwardThreeValuesWithSelf(12988, local_7, local_6);
            break;
        case 1:
            ForwardThreeValuesWithSelf(14114, local_7, local_6);
            break;
        case 2:
            ForwardThreeValuesWithSelf(15485, local_7, local_6);
            break;
        case 3:
            ForwardThreeValuesWithSelf(13350, local_7, local_6);
            break;
        case 4:
            ForwardThreeValuesWithSelf(13753, local_7, local_6);
            break;
        case 7:
            ForwardThreeValuesWithSelf(14391, local_7, local_6);
            break;
        case 8:
            ForwardThreeValuesWithSelf(14598, local_7, local_6);
            break;
        case 5:
            ForwardThreeValuesWithSelf(14847, local_7, local_6);
            break;
        case 6:
            ForwardThreeValuesWithSelf(15173, local_7, local_6);
            break;
        case 9:
            ForwardThreeValuesWithSelf(15671, local_7, local_6);
            break;
        case 10:
            ForwardThreeValuesWithSelf(15898, local_7, local_6);
            if (local_11) {
                ForwardThreeValuesWithSelf(16121, local_11, 0);
            }
            if (local_12) {
                ForwardThreeValuesWithSelf(16121, local_12, 0);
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
            ForwardThreeValuesWithSelf(16357, local_7, local_6);
            break;
        case 18:
            ForwardThreeValuesWithSelf(16592, local_7, local_6);
            break;
        case 19:
            ForwardThreeValuesWithSelf(16785, local_7, local_6);
            break;
        }
    } else if (local_14 == 9) {
        switch (local_17) {
        case 0:
            ForwardThreeValuesWithSelf(13066, local_7, local_6);
            break;
        case 1:
            ForwardThreeValuesWithSelf(14171, local_7, local_6);
            break;
        case 2:
            ForwardThreeValuesWithSelf(15500, local_7, local_6);
            break;
        case 3:
            ForwardThreeValuesWithSelf(13491, local_7, local_6);
            break;
        case 4:
            ForwardThreeValuesWithSelf(13894, local_7, local_6);
            break;
        case 7:
            ForwardThreeValuesWithSelf(14448, local_7, local_6);
            break;
        case 8:
            ForwardThreeValuesWithSelf(14655, local_7, local_6);
            break;
        case 5:
            ForwardThreeValuesWithSelf(14925, local_7, local_6);
            break;
        case 6:
            ForwardThreeValuesWithSelf(15251, local_7, local_6);
            break;
        case 9:
            ForwardThreeValuesWithSelf(15728, local_7, local_6);
            break;
        case 10:
            ForwardThreeValuesWithSelf(15958, local_7, local_6);
            if (local_11) {
                ForwardThreeValuesWithSelf(16168, local_11, 0);
            }
            if (local_12) {
                ForwardThreeValuesWithSelf(16168, local_12, 0);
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
            ForwardThreeValuesWithSelf(16414, local_7, local_6);
            break;
        case 18:
            ForwardThreeValuesWithSelf(16635, local_7, local_6);
            break;
        case 19:
            ForwardThreeValuesWithSelf(16828, local_7, local_6);
            break;
        }
    } else if (local_14 == 10) {
        switch (local_17) {
        case 0:
            ForwardThreeValuesWithSelf(13123, local_7, local_6);
            break;
        case 1:
            ForwardThreeValuesWithSelf(14270, local_7, local_6);
            break;
        case 2:
            ForwardThreeValuesWithSelf(15557, local_7, local_6);
            break;
        case 3:
            ForwardThreeValuesWithSelf(13548, local_7, local_6);
            break;
        case 4:
            ForwardThreeValuesWithSelf(13951, local_7, local_6);
            break;
        case 7:
            ForwardThreeValuesWithSelf(14505, local_7, local_6);
            break;
        case 8:
            ForwardThreeValuesWithSelf(14712, local_7, local_6);
            break;
        case 5:
            ForwardThreeValuesWithSelf(14996, local_7, local_6);
            break;
        case 6:
            ForwardThreeValuesWithSelf(15322, local_7, local_6);
            break;
        case 9:
            ForwardThreeValuesWithSelf(15785, local_7, local_6);
            break;
        case 10:
            ForwardThreeValuesWithSelf(16018, local_7, local_6);
            if (local_11) {
                ForwardThreeValuesWithSelf(16215, local_11, 0);
            }
            if (local_12) {
                ForwardThreeValuesWithSelf(16215, local_12, 0);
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
            ForwardThreeValuesWithSelf(16471, local_7, local_6);
            break;
        case 18:
            ForwardThreeValuesWithSelf(16678, local_7, local_6);
            break;
        case 19:
            ForwardThreeValuesWithSelf(16871, local_7, local_6);
            break;
        }
    } else {
        switch (local_17) {
        case 0:
            ForwardThreeValuesWithSelf(13166, local_7, local_6);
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
    sub_01ECD(arg0);
    end;
}

event_1(arg0, arg1) {
    var local_2, local_3;
    local_3 = ForwardCurrentPlayerIndex();
    switch (arg0) {
    case 0:
        break;
    case 1:
        sub_029DB(0, 0);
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
        sub_02929(0, 0);
        if (GetSlotByteField0x84(local_3) != 7 || local_2 != 11 || local_2 != 12) {
            SetSlotByteField0x70(4);
        }
        break;
    case 5:
        sub_02A8D(0, 0);
        SetSlotByteField0x70(4);
        break;
    case 3:
        sub_02BF1(0, 0);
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
        local_2 = ForwardValueToDestField0x10_15(arg0);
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

event_5(arg0, arg1) {
    switch (arg1) {
    case 0:
        break;
    case 1:
        DispatchActorExtraDataField0x1C(arg0, 70);
        break;
    case 2:
        DispatchActorExtraDataField0x1C(arg0, 100);
        break;
    case 3:
        DispatchActorExtraDataField0x1C(arg0, 100);
        break;
    case 4:
        DispatchActorExtraDataField0x1C(arg0, 100);
        break;
    case 5:
        break;
    case 6:
        break;
    }
    end;
}

event_6(arg0, arg1) {
    HitLilyPad(GetActor(89));
    end;
}

event_7(arg0, arg1) {
    HitLilyPad(GetActor(92));
    end;
}

event_8(arg0, arg1) {
    HitLilyPad(GetActor(95));
    end;
}

event_9(arg0, arg1) {
    HitLilyPad(GetActor(98));
    end;
}

event_10(arg0, arg1) {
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
                local_2 = sub_0326E(2);
            } else {
                local_2 = sub_0326E(1);
            }
        } else if (local_7 == 1 || local_7 == 3 || local_7 == 13) {
            local_6 = SetResultToSmallRandom() % 10 + 1;
            if (local_6 < 3) {
                local_2 = sub_0326E(2);
            } else if (local_6 < 9) {
                local_2 = sub_0326E(1);
            } else {
                local_2 = sub_0326E(0);
            }
        } else if (local_7 == 12) {
            local_6 = SetResultToSmallRandom() % 10 + 1;
            if (local_6 < 5) {
                local_2 = sub_0326E(1);
            } else {
                local_2 = sub_0326E(0);
            }
        } else {
            local_6 = SetResultToSmallRandom() % 10 + 1;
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
        local_2 = ForwardValueToDestField0x10_14(arg0);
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
        RecordPlayerItemSlotOrIncrementSoundCategoryCounter(ForwardCurrentPlayerIndex(), ForwardValueToDestField0x10_14(arg0));
        ForwardActorPoolValue(0);
        ForwardActorPair();
        break;
    case 4:
        break;
    }
    end;
}

event_11(arg0, arg1) {
    var local_2;
    local_2 = ForwardCurrentPlayerIndex();
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ForwardActorPoolValue(1);
        SetGameContextByte0x2F0(11);
        SetCornerShotBase(arg0);
        SetCornerShotCorner(1);
        ForwardActorVecAndFloatToField0x300Group(arg0, 0);
        ForwardActorPair();
        break;
    case 2:
        CopySceneSlotView(2, 1);
        ForwardActorPoolValue(2);
        SetGameContextByte0x2F0(1);
        ForwardActorVecAndFloatToField0x300Group(arg0, 2.0f);
        PlaceFollowViewEye(180.0f, 0, 15.0f);
        ForwardActorPair();
        break;
    case 3:
        if (GetSlotByteField0x84(local_2) != 7) {
            SetSlotByteField0x70(4);
        }
        ForwardActorVecAndFloatToField0x300Group(GetLevelDataValue(5, 0), 0);
        ForwardActorPair();
        break;
    case 4:
        ForwardActorPoolValue(0);
        ForwardActorPair();
        sub_01C93(2);
        break;
    }
    end;
}

event_12(arg0, arg1) {
    var local_2;
    local_2 = ForwardCurrentPlayerIndex();
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ForwardActorPoolValue(1);
        SetGameContextByte0x2F0(11);
        SetCornerShotBase(arg0);
        SetCornerShotCorner(1);
        ForwardActorVecAndFloatToField0x300Group(arg0, 0);
        ForwardActorPair();
        break;
    case 2:
        CopySceneSlotView(2, 1);
        ForwardActorPoolValue(2);
        SetGameContextByte0x2F0(1);
        ForwardActorVecAndFloatToField0x300Group(arg0, 2.0f);
        PlaceFollowViewEye(180.0f, 0, 15.0f);
        ForwardActorPair();
        break;
    case 3:
        if (GetSlotByteField0x84(local_2) != 7) {
            SetSlotByteField0x70(4);
        }
        ForwardActorVecAndFloatToField0x300Group(GetLevelDataValue(5, 0), 0);
        ForwardActorPair();
        break;
    case 4:
        ForwardActorPoolValue(0);
        ForwardActorPair();
        sub_01C93(3);
        break;
    }
    end;
}

event_13(arg0, arg1) {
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
        SetActorFlagsAndField0x18(10);
        HandOverSceneView(arg0, 0, 1);
        ForwardActorPair();
        break;
    }
    end;
}

event_14(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(374));
    end;
}

event_15(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(375));
    end;
}

event_16(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(376));
    end;
}

event_17(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(377));
    end;
}

event_18(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(378));
    end;
}

event_19(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(379));
    end;
}

event_20(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(380));
    end;
}

event_21(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(381));
    end;
}

event_22(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(382));
    end;
}

event_23(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(383));
    end;
}

event_24(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(384));
    end;
}

event_25(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(261));
    end;
}

event_26(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(437));
    end;
}

event_27(arg0, arg1) {
    UnlockBottleCap(30);
    end;
}

event_28(arg0, arg1) {
    var local_4, local_5, local_6, local_7;
    if (CheckMusicEnabled()) {
        DispatchOneArgByFlag1(2, 1);
    }
    SetLevelDataField0x85F8(68);
    sub_02284();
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
    SetSkyDomePosition(37.0f, 0, 37.0f);
    sub_08620();
    SetSceneSlotAndMaskField0x10(0, GetActor(40));
    sub_0B00E();
    ForwardVoidCallToResetSpawnParamRecordCluster();
    ForwardTwoValuesSwitch1(0, 0, 1.0f);
    ForwardTwoValuesSwitch1(0, 1, 0.7708f);
    ForwardTwoValuesSwitch1(0, 2, 0.54165f);
    ForwardTwoValuesSwitch1(0, 3, 0.3125f);
    ForwardTwoValuesSwitch1(1, 0, 2.0f);
    ForwardTwoValuesSwitch1(1, 1, 1.5416f);
    ForwardTwoValuesSwitch1(1, 2, 1.0833f);
    ForwardTwoValuesSwitch1(1, 3, 0.625f);
    SetActorExtraDataField0x1CPacked(GetActor(67), 50);
    ForwardLookupToSetCurrentActorContext(67);
    ForwardActorSoundEventFromSlot(59);
    ForwardActorSoundEventFromSlot(60);
    ForwardActorSoundEventFromSlot(61);
    ForwardActorSoundEventFromSlot(62);
    ForwardActorSoundEventFromSlot(63);
    ForwardActorSoundEventFromSlot(64);
    ForwardActorSoundEventFromSlot(65);
    ForwardActorSoundEventFromSlot(69);
    ForwardActorSoundEventFromSlot(70);
    ForwardActorSoundEventFromSlot(73);
    ForwardActorSoundEventFromSlot(78);
    ForwardActorSoundEventFromSlot(79);
    ForwardActorSoundEventFromSlot(80);
    ForwardActorSoundEventFromSlot(81);
    ForwardActorSoundEventFromSlot(86);
    ForwardActorSoundEventFromSlot(58);
    ForwardActorSoundEventFromSlot(66);
    ForwardActorSoundEventFromSlot(68);
    ForwardActorSoundEventFromSlot(71);
    ForwardActorSoundEventFromSlot(74);
    ForwardActorSoundEventFromSlot(75);
    ForwardActorSoundEventFromSlot(76);
    ForwardActorSoundEventFromSlot(77);
    ForwardActorSoundEventFromSlot(82);
    ForwardActorSoundEventFromSlot(83);
    ForwardActorSoundEventFromSlot(84);
    ForwardActorSoundEventFromSlot(85);
    ForwardActorSoundEventFromSlot(137);
    ForwardActorSoundEventFromSlot(138);
    ForwardActorSoundEventFromSlot(139);
    ForwardActorSoundEventFromSlot(141);
    ForwardActorSoundEventFromSlot(142);
    ForwardActorSoundEventFromSlot(224);
    ForwardActorSoundEventFromSlot(227);
    ForwardActorSoundEventFromSlot(228);
    ForwardActorSoundEventFromSlot(229);
    SetActorExtraDataByteField0x27(GetActor(58), 1);
    SetActorExtraDataByteField0x27(GetActor(66), 1);
    SetActorExtraDataByteField0x27(GetActor(68), 1);
    SetActorExtraDataByteField0x27(GetActor(71), 1);
    SetActorExtraDataByteField0x27(GetActor(74), 1);
    SetActorExtraDataByteField0x27(GetActor(75), 1);
    SetActorExtraDataByteField0x27(GetActor(76), 1);
    SetActorExtraDataByteField0x27(GetActor(77), 1);
    SetActorExtraDataByteField0x27(GetActor(82), 1);
    SetActorExtraDataByteField0x27(GetActor(83), 1);
    SetActorExtraDataByteField0x27(GetActor(84), 1);
    SetActorExtraDataByteField0x27(GetActor(85), 1);
    SetActorExtraDataByteField0x27(GetActor(137), 1);
    SetActorExtraDataByteField0x27(GetActor(138), 1);
    SetActorExtraDataByteField0x27(GetActor(139), 1);
    SetActorExtraDataByteField0x27(GetActor(141), 1);
    SetActorExtraDataByteField0x27(GetActor(142), 1);
    SetActorExtraDataByteField0x27(GetActor(224), 1);
    SetActorExtraDataByteField0x27(GetActor(227), 1);
    SetActorExtraDataByteField0x27(GetActor(228), 1);
    SetActorExtraDataByteField0x27(GetActor(229), 1);
    InitActorCollisionShapeAndLevelExitCallback(50, ForwardFloatAdd(3.01f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(51, ForwardFloatAdd(3.01f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(52, ForwardFloatAdd(3.01f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(88, ForwardFloatAdd(3.01f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(130, ForwardFloatAdd(2.01f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(131, ForwardFloatAdd(2.01f, 0.05f), 5.0f);
    ForwardSpawnParams5(GetActor(89), GetActor(95), 25520, 52.0f, 7.0f);
    AttachType8ControllerActor(GetActor(90), 1);
    SetLilyPadTextures(GetActor(89), GetActor(90), 101, 102, 103, 104);
    ForwardSpawnParams5(GetActor(95), GetActor(98), 26186, 47.0f, 67.0f);
    AttachType8ControllerActor(GetActor(96), 1);
    SetLilyPadTextures(GetActor(95), GetActor(96), 101, 102, 103, 104);
    ForwardSpawnParams5(GetActor(92), GetActor(95), 25853, 52.0f, 7.0f);
    AttachType8ControllerActor(GetActor(93), 1);
    SetLilyPadTextures(GetActor(92), GetActor(93), 101, 102, 103, 104);
    ForwardSpawnParams5(GetActor(98), GetActor(89), 26519, 9.0f, 28.0f);
    AttachType8ControllerActor(GetActor(99), 1);
    SetLilyPadTextures(GetActor(98), GetActor(99), 101, 102, 103, 104);
    sub_031A2();
    SpawnGimmickModels();
    InitMysterySpace(106, 413, 1.0f);
    InitMysterySpace(108, 414, 2.0f);
    InitMysterySpace(109, 415, 2.0f);
    InitMysterySpace(110, 416, 2.0f);
    InitMysterySpace(111, 417, 2.0f);
    InitMysterySpace(112, 418, 2.0f);
    InitMysterySpace(113, 419, 2.0f);
    InitMysterySpace(114, 420, 2.0f);
    InitMysterySpace(115, 421, 2.0f);
    InitMysterySpace(116, 422, 2.0f);
    InitMysterySpace(117, 423, 2.0f);
    InitMysterySpace(248, 424, 2.0f);
    InitMysterySpace(250, 425, 2.0f);
    InitMysterySpace(251, 426, 2.0f);
    InitMysterySpace(252, 427, 2.0f);
    InitMysterySpace(253, 428, 2.0f);
    InitMysterySpace(254, 429, 1.0f);
    InitMysterySpace(255, 430, 2.0f);
    InitMysterySpace(256, 431, 2.0f);
    InitMysterySpace(257, 432, 1.0f);
    sub_0073E();
    sub_0167D(GetActor(106));
    sub_0167D(GetActor(108));
    sub_0167D(GetActor(109));
    sub_0167D(GetActor(110));
    sub_0167D(GetActor(111));
    sub_0167D(GetActor(112));
    sub_0167D(GetActor(113));
    sub_0167D(GetActor(114));
    sub_0167D(GetActor(115));
    sub_0167D(GetActor(116));
    sub_0167D(GetActor(117));
    sub_0167D(GetActor(248));
    sub_0167D(GetActor(250));
    sub_0167D(GetActor(251));
    sub_0167D(GetActor(252));
    sub_0167D(GetActor(253));
    sub_0167D(GetActor(254));
    sub_0167D(GetActor(255));
    sub_0167D(GetActor(256));
    sub_0167D(GetActor(257));
    local_4 = ForwardTwoLookupsWithOffsetAndResult1(105, 87);
    SpawnMarkerDecalSlot(GetActor(87), 1.5f);
    StoreIndexedRingEntryAndField(local_4, 0, 1.5f, 5);
    StoreIndexedRingEntryAndField(local_4, 1, 1.0f, 5);
    StoreIndexedRingEntryAndField(local_4, 2, 0.5f, 5);
    ForwardIntVec3Float1(local_4, 57.0f, 12.0f, 61.0f, 3.0f);
    ForwardIntVec3Float1(local_4, 34.0f, 14.0f, 73.0f, 3.0f);
    ForwardIntVec3Float1(local_4, 12.0f, 17.0f, 69.0f, 3.0f);
    ForwardIntVec3Float1(local_4, 15.0f, 18.0f, 59.0f, 1.5f);
    ForwardIntVec3Float1(local_4, 22.5f, 19.0f, 55.0f, 1.0f);
    ForwardIntVec3Float1(local_4, 29.5f, 20.0f, 50.5f, 1.0f);
    ForwardIntVec3Float1(local_4, 37.0f, 20.0f, 45.5f, 1.0f);
    ForwardIntVec3Float1(local_4, 41.5f, 20.0f, 40.0f, 1.0f);
    ForwardIntVec3Float2(local_4, 60.75f, 15.2f, 16.25f, 2.0f);
    ForwardIntVec3Float2(local_4, 64.65f, 16.0f, 15.25f, 2.0f);
    ForwardIntVec3Float2(local_4, 65.95f, 15.3f, 10.95f, 2.0f);
    ForwardIntVec3Float2(local_4, 61.95f, 14.4f, 8.95f, 2.0f);
    ForwardIntVec3Float2(local_4, 58.25f, 15.0f, 14.95f, 2.0f);
    local_5 = ForwardTwoLookupsWithOffsetAndResult1(118, 119);
    SpawnMarkerDecalSlot(GetActor(119), 1.5f);
    StoreIndexedRingEntryAndField(local_5, 0, 1.5f, 6);
    StoreIndexedRingEntryAndField(local_5, 1, 1.0f, 6);
    StoreIndexedRingEntryAndField(local_5, 2, 0.5f, 6);
    ForwardIntVec3Float1(local_5, 53.0f, 12.0f, 14.0f, 3.2f);
    ForwardIntVec3Float1(local_5, 33.0f, 14.0f, 21.0f, 3.2f);
    ForwardIntVec3Float1(local_5, 8.0f, 16.0f, 34.0f, 2.5f);
    ForwardIntVec3Float1(local_5, 0, 18.0f, 31.0f, 2.5f);
    ForwardIntVec3Float1(local_5, 5.5f, 20.0f, 22.5f, 2.0f);
    ForwardIntVec3Float1(local_5, 22.75f, 20.0f, 35.75f, 2.0f);
    ForwardIntVec3Float1(local_5, 29.5f, 20.0f, 43.5f, 2.0f);
    ForwardIntVec3Float1(local_5, 44.0f, 20.0f, 58.0f, 1.0f);
    ForwardIntVec3Float1(local_5, 56.5f, 20.0f, 71.0f, 1.0f);
    ForwardIntVec3Float2(local_5, 63.0f, 15.2f, 60.5f, 2.0f);
    ForwardIntVec3Float2(local_5, 66.9f, 16.0f, 59.5f, 2.0f);
    ForwardIntVec3Float2(local_5, 68.2f, 15.3f, 55.2f, 2.0f);
    ForwardIntVec3Float2(local_5, 64.2f, 14.4f, 53.2f, 2.0f);
    ForwardIntVec3Float2(local_5, 60.5f, 15.0f, 59.2f, 2.0f);
    SetActorExtraDataField0x1CPacked(GetActor(120), 50);
    SetActorExtraDataField0x1CPacked(GetActor(121), 50);
    SetActorExtraDataField0x1CPacked(GetActor(122), 50);
    SetActorExtraDataField0x1CPacked(GetActor(123), 50);
    SetActorExtraDataField0x1CPacked(GetActor(124), 50);
    SetActorExtraDataField0x1CPacked(GetActor(125), 50);
    SetActorExtraDataField0x1CPacked(GetActor(126), 50);
    SetActorExtraDataField0x1CPacked(GetActor(127), 50);
    SetActorExtraDataField0x1CPacked(GetActor(128), 50);
    SetActorExtraDataField0x1CPacked(GetActor(129), 50);
    SetActorExtraDataField0x1CPacked(GetActor(143), 100);
    SetActorExtraDataField0x1CPacked(GetActor(144), 50);
    SetActorExtraDataField0x1CPacked(GetActor(145), 50);
    SetActorExtraDataField0x1CPacked(GetActor(146), 50);
    SetActorExtraDataField0x1CPacked(GetActor(147), 50);
    SetActorExtraDataField0x1CPacked(GetActor(148), 50);
    SetActorExtraDataField0x1CPacked(GetActor(149), 50);
    SetActorExtraDataField0x1CPacked(GetActor(150), 50);
    SetActorExtraDataField0x1CPacked(GetActor(151), 50);
    SetActorExtraDataField0x1CPacked(GetActor(152), 50);
    SetActorExtraDataField0x1CPacked(GetActor(153), 50);
    SetActorExtraDataField0x1CPacked(GetActor(154), 50);
    SetActorExtraDataField0x1CPacked(GetActor(155), 50);
    SetActorExtraDataField0x1CPacked(GetActor(156), 50);
    SetActorExtraDataField0x1CPacked(GetActor(157), 50);
    SetActorExtraDataField0x1CPacked(GetActor(158), 50);
    SetActorExtraDataField0x1CPacked(GetActor(159), 50);
    SetActorExtraDataField0x1CPacked(GetActor(160), 50);
    SetActorExtraDataField0x1CPacked(GetActor(161), 50);
    SetActorExtraDataField0x1CPacked(GetActor(162), 50);
    SetActorExtraDataField0x1CPacked(GetActor(163), 50);
    SetActorExtraDataField0x1CPacked(GetActor(164), 50);
    SetActorExtraDataField0x1CPacked(GetActor(165), 50);
    SetActorExtraDataField0x1CPacked(GetActor(166), 50);
    SetActorExtraDataField0x1CPacked(GetActor(167), 50);
    SetActorExtraDataField0x1CPacked(GetActor(168), 50);
    SetActorExtraDataField0x1CPacked(GetActor(169), 50);
    SetActorExtraDataField0x1CPacked(GetActor(170), 50);
    SetActorExtraDataField0x1CPacked(GetActor(171), 50);
    SetActorExtraDataField0x1CPacked(GetActor(172), 50);
    SetActorExtraDataField0x1CPacked(GetActor(173), 50);
    SetActorExtraDataField0x1CPacked(GetActor(174), 50);
    SetActorExtraDataField0x1CPacked(GetActor(175), 50);
    SetActorExtraDataField0x1CPacked(GetActor(176), 50);
    SetActorExtraDataField0x1CPacked(GetActor(177), 50);
    SetActorExtraDataField0x1CPacked(GetActor(178), 100);
    SetActorExtraDataField0x1CPacked(GetActor(179), 100);
    SetActorExtraDataField0x1CPacked(GetActor(180), 100);
    SetActorExtraDataField0x1CPacked(GetActor(181), 50);
    SetActorExtraDataField0x1CPacked(GetActor(182), 50);
    SetActorExtraDataField0x1CPacked(GetActor(183), 50);
    SetActorExtraDataField0x1CPacked(GetActor(184), 50);
    SetActorExtraDataField0x1CPacked(GetActor(185), 50);
    SetActorExtraDataField0x1CPacked(GetActor(186), 50);
    SetActorExtraDataField0x1CPacked(GetActor(188), 50);
    SetActorExtraDataField0x1CPacked(GetActor(189), 50);
    SetActorExtraDataField0x1CPacked(GetActor(190), 50);
    SetActorExtraDataField0x1CPacked(GetActor(191), 50);
    SetActorExtraDataField0x1CPacked(GetActor(194), 50);
    SetActorExtraDataField0x1CPacked(GetActor(195), 50);
    SetActorExtraDataField0x1CPacked(GetActor(196), 50);
    SetActorExtraDataField0x1CPacked(GetActor(197), 50);
    SetActorExtraDataField0x1CPacked(GetActor(198), 50);
    SetActorExtraDataField0x1CPacked(GetActor(199), 50);
    SetActorExtraDataField0x1CPacked(GetActor(200), 50);
    SetActorExtraDataField0x1CPacked(GetActor(201), 50);
    SetActorExtraDataField0x1CPacked(GetActor(202), 50);
    SetActorExtraDataField0x1CPacked(GetActor(203), 50);
    SetActorExtraDataField0x1CPacked(GetActor(204), 50);
    SetActorExtraDataField0x1CPacked(GetActor(205), 50);
    SetActorExtraDataField0x1CPacked(GetActor(210), 50);
    SetActorExtraDataField0x1CPacked(GetActor(211), 50);
    SetActorExtraDataField0x1CPacked(GetActor(212), 50);
    SetActorExtraDataField0x1CPacked(GetActor(213), 50);
    SetActorExtraDataField0x1CPacked(GetActor(214), 50);
    SetActorExtraDataField0x1CPacked(GetActor(215), 50);
    SetActorExtraDataField0x1CPacked(GetActor(216), 50);
    SetActorExtraDataField0x1CPacked(GetActor(217), 50);
    SetActorExtraDataField0x1CPacked(GetActor(218), 50);
    SetActorExtraDataField0x1CPacked(GetActor(219), 50);
    SetActorExtraDataField0x1CPacked(GetActor(220), 50);
    SetActorExtraDataField0x1CPacked(GetActor(221), 50);
    SetActorExtraDataField0x1CPacked(GetActor(222), 50);
    SetActorExtraDataField0x1CPacked(GetActor(223), 50);
    SetActorExtraDataField0x1CPacked(GetActor(247), 100);
    SetActorExtraDataField0x1CPacked(GetActor(396), 50);
    SetActorExtraDataField0x1CPacked(GetActor(397), 50);
    SetActorExtraDataField0x1CPacked(GetActor(398), 50);
    SetActorExtraDataField0x1CPacked(GetActor(399), 50);
    SetActorExtraDataField0x1CPacked(GetActor(400), 10);
    SetActorExtraDataField0x1CPacked(GetActor(401), 10);
    SetActorExtraDataField0x1CPacked(GetActor(402), 50);
    SetActorExtraDataField0x1CPacked(GetActor(403), 50);
    SetActorExtraDataField0x1CPacked(GetActor(404), 10);
    SetActorExtraDataField0x1CPacked(GetActor(405), 10);
    SetActorExtraDataField0x1CPacked(GetActor(406), 10);
    SetActorExtraDataField0x1CPacked(GetActor(407), 10);
    SetActorExtraDataField0x1CPacked(GetActor(408), 10);
    SetActorExtraDataField0x1CPacked(GetActor(409), 10);
    SetActorExtraDataField0x1CPacked(GetActor(410), 50);
    SetActorExtraDataField0x1CPacked(GetActor(411), 50);
    SetActorExtraDataField0x1CPacked(GetActor(412), 10);
    SetActorExtraDataField0x1CPacked(GetActor(263), 50);
    SetActorExtraDataField0x1CPacked(GetActor(264), 10);
    SetActorExtraDataField0x1CPacked(GetActor(265), 10);
    SetActorExtraDataField0x1CPacked(GetActor(266), 10);
    SetActorExtraDataField0x1CPacked(GetActor(440), 10);
    SetActorExtraDataField0x1CPacked(GetActor(441), 10);
    SetActorExtraDataField0x1CPacked(GetActor(442), 10);
    SetActorExtraDataField0x1CPacked(GetActor(443), 10);
    SetActorExtraDataField0x1CPacked(GetActor(444), 10);
    SetActorExtraDataField0x1CPacked(GetActor(445), 10);
    SetActorExtraDataField0x1CPacked(GetActor(446), 10);
    SetActorExtraDataField0x1CPacked(GetActor(447), 10);
    SetActorExtraDataField0x1CPacked(GetActor(448), 10);
    SetActorExtraDataField0x1CPacked(GetActor(449), 10);
    SetActorExtraDataField0x1CPacked(GetActor(450), 100);
    SetActorExtraDataField0x1CPacked(GetActor(207), 100);
    SetActorExtraDataField0x1CPacked(GetActor(208), 100);
    SetActorExtraDataField0x1CPacked(GetActor(209), 100);
    SetBitFlagOnIndirectPtr1(GetActor(207), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(208), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(209), 64 | 0x20000000);
    local_6 = GetLevelDataValue(10, 0);
    local_7 = GetLevelDataValue(9, 0);
    if (local_6 == 1 && local_7 == 2 || local_6 == 2 && local_7 == 1) {
        ClearBitFlagOnIndirectPtr1(GetActor(209), 64 | 0x20000000);
    } else if (local_6 == 1 && local_7 == 3 || local_6 == 3 && local_7 == 1) {
        ClearBitFlagOnIndirectPtr1(GetActor(208), 64 | 0x20000000);
    } else if (local_6 == 2 && local_7 == 3 || local_6 == 3 && local_7 == 2) {
        ClearBitFlagOnIndirectPtr1(GetActor(207), 64 | 0x20000000);
    }
    sub_011D4(132);
    sub_011D4(133);
    sub_011D4(134);
    sub_011D4(135);
    sub_011D4(136);
    sub_011D4(230);
    sub_011D4(231);
    sub_011D4(232);
    sub_011D4(233);
    sub_011D4(234);
    sub_011D4(235);
    sub_011D4(236);
    sub_011D4(237);
    sub_011D4(238);
    sub_011D4(239);
    sub_011D4(240);
    sub_011D4(241);
    sub_011D4(242);
    sub_011D4(243);
    sub_011D4(244);
    sub_011D4(245);
    sub_011D4(246);
    InitFly(258, 0, 0);
    sub_011D4(258);
    sub_011D4(259);
    sub_011D4(433);
    sub_011D4(434);
    sub_011D4(435);
    sub_011D4(439);
    sub_011D4(451);
    sub_011D4(452);
    SetBitFlagOnIndirectPtr1(GetActor(385), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(386), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(387), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(388), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(389), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(390), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(391), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(392), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(393), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(394), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(395), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(260), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(436), 8192);
    ForwardSpawnParams1(GetActor(363), GetActor(374), 28122, 28.0f, 7.0f);
    ForwardSpawnParams1(GetActor(364), GetActor(375), 28122, 20.0f, 19.0f);
    ForwardSpawnParams1(GetActor(365), GetActor(376), 28122, 11.0f, 42.5f);
    ForwardSpawnParams1(GetActor(366), GetActor(377), 28122, 47.5f, 70.0f);
    ForwardSpawnParams1(GetActor(367), GetActor(378), 28122, 11.0f, 42.5f);
    ForwardSpawnParams1(GetActor(368), GetActor(379), 28122, 75.0f, 52.0f);
    ForwardSpawnParams1(GetActor(369), GetActor(380), 28122, 8.0f, 62.0f);
    ForwardSpawnParams1(GetActor(370), GetActor(381), 28122, 16.5f, 65.0f);
    ForwardSpawnParams1(GetActor(371), GetActor(382), 28122, 72.0f, 37.0f);
    ForwardSpawnParams1(GetActor(372), GetActor(383), 28122, 71.0f, 49.5f);
    ForwardSpawnParams1(GetActor(373), GetActor(384), 28122, 72.0f, 41.0f);
    ForwardSpawnParams1(GetActor(262), GetActor(261), 28122, 49.0f, 63.0f);
    ForwardSpawnParams1(GetActor(438), GetActor(437), 28122, 21.0f, 19.0f);
    SpawnMarkerDecalSlot(GetActor(453), 1.0f);
    SetBitFlagOnIndirectPtr1(GetActor(454), 8192);
    end;
}

sub_08620() {
    var local_3, local_4;
    local_3 = GetActor(53);
    if (local_3) {
        local_4 = AllocRenderSlotEntry(0, 23, -1);
        if (local_4) {
            SetActorSubStateWord0x0(local_4, local_3);
            SetActorSubStateVec2AndClearFlags(local_4, 0, 1.0f);
        }
    }
    local_4 = AllocRenderSlotEntry(0, 24, -1);
    if (local_4) {
        SetActorExtraDataNegatedXYAndWord0x10(local_4, 0, 1.0f, 2);
        ForwardActorExtraDataPtrEvent(local_4, GetActor(54));
        ForwardActorExtraDataPtrEvent(local_4, GetActor(55));
    }
    return;
}

sub_086A1() {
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

sub_08707(arg0) {
    var local_2, local_3, local_4;
    if (arg0 >= 0) {
        DispatchLevelDataField(24, arg0);
        local_2 = ForwardLevelDataParams3(arg0, 0);
        local_3 = ForwardLevelDataParams3(arg0, 1);
        local_4 = ForwardLevelDataParams3(arg0, 2);
        ForwardVec3(local_2, local_3, local_4);
        sub_08D72();
    } else {
        ForwardVec3FromLevelData();
        DispatchLevelDataField(24, -1);
        sub_092AA();
    }
    DispatchLevelDataField(20, 0);
    return;
}

sub_08772(arg0) {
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

sub_087C5(arg0) {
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

sub_0888F(arg0) {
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

sub_088D9(arg0) {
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
                if (!(!sub_08772(local_7))) {
                    local_6 = DispatchLevelDataField(9, 0);
                    if (local_5 >= local_6 && sub_08CA2()) {
                        local_7 = sub_0888F(local_6) + sub_087C5(local_7);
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

sub_089D1(arg0) {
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
                    if (sub_08CA2()) {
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

sub_08B50(arg0) {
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

sub_08C1C() {
    var local_2, local_3, local_4;
    local_3 = DispatchLevelDataField(18, 0);
    local_4 = DispatchLevelDataField(15, 0);
    if (local_3 > local_4) {
        if (ForwardFloatMul(local_4, 0.5f) > DispatchLevelDataField(12, 0)) {
            sub_092AA();
            g[4101] = DispatchLevelDataField(12, 0);
            if (ForwardFloatMul(local_4, 0.5f) < g[4101]) {
                if (sub_08D72()) {
                    return 1;
                }
            }
        } else {
            local_2 = sub_08D72();
        }
    } else {
        local_2 = 0;
    }
    return local_2;
}

sub_08CA2() {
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
        sub_090E3();
        local_3 = sub_08F8E();
    }
    DispatchLevelDataField(4, local_5);
    DispatchLevelDataField(5, local_6);
    local_2 = local_3;
    return local_2;
}

sub_08D72() {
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
        sub_090E3();
        sub_08E09();
        sub_091A4();
        CloseEventMessageWidget();
    }
    CloseEventMessageWidget();
    return;
}

sub_08E09() {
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
        sub_090BB(g[4101]);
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
            sub_09234();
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

sub_090BB(arg0) {
    var local_2;
    local_2 = DispatchLevelDataField(0, 0);
    if (fabsf(local_2) >= 0.5f) {
        DispatchLevelDataField(6, local_2);
    }
    return;
}

sub_090E3() {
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

sub_091A4() {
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

sub_09234() {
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
            goto L0929E;
        }
        if (local_2 < g[4097]) {
            goto L0929E;
        }
        local_3 += 1;
    } while (local_3 < 30);
    local_5 = local_6;
L0929E:
    DispatchLevelDataField(4, local_5);
    return;
}

sub_092AA() {
    var local_2, local_3, local_4, local_5;
    g[4097] = DispatchLevelDataField(9, 0);
    g[4101] = DispatchLevelDataField(12, 0);
    local_2 = g[4101];
    local_4 = DispatchLevelDataField(1, 0);
    do {
        local_3 = local_2;
        local_5 = local_4;
        local_4 = DispatchLevelDataField(7, -1.0f);
        sub_090BB(local_2);
        DispatchLevelDataField(21, 0);
        local_2 = DispatchLevelDataField(12, 0);
    } while (local_2 > local_3 && local_2 < g[4097]);
    DispatchLevelDataField(4, local_5);
    return;
}

event_29(arg0, arg1) {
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
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 1:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 2:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 3:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 4:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 5:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 6:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(10.0f);
        }
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(10.0f);
        }
        break;
    }
    sub_08707(1 | HI);
    end;
}

event_30(arg0, arg1) {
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
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 1:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 2:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 3:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 4:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 5:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 6:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(10.0f);
        }
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(10.0f);
        }
        break;
    }
    sub_08707(1 | HI);
    end;
}

event_31(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    local_3 = GetLevelDataValue(11, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 1029;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1016;
    g[4108] = 0;
    sub_086A1();
    g[4109] = 0;
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_088D9(60.0f);
        DispatchLevelDataField(30, 0.98f);
        break;
    case 1:
        g[4108] = 4.0f;
        local_2 = sub_088D9(90.0f);
        DispatchLevelDataField(30, 0.92f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_088D9(60.0f);
        break;
    case 3:
        g[4108] = 0;
        local_2 = sub_088D9(60.0f);
        break;
    case 4:
        local_2 = sub_088D9(30.0f);
        break;
    case 5:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(30.0f);
        }
        break;
    case 6:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(45.0f);
        }
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08707(local_2);
    end;
}

event_32(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 1016;
    g[4104] = 1030;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 0;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_088D9(45.0f);
        break;
    case 1:
        local_2 = sub_088D9(45.0f);
        break;
    case 2:
        local_2 = sub_088D9(45.0f);
        break;
    case 3:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(30.0f);
        }
        break;
    case 4:
        local_2 = sub_088D9(30.0f);
        break;
    case 5:
        local_2 = sub_088D9(30.0f);
        break;
    case 6:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(20.0f);
        }
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(20.0f);
        }
        break;
    }
    sub_08707(local_2);
    end;
}

event_33(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1020;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 1029;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_088D9(90.0f);
        break;
    case 1:
        local_2 = sub_088D9(30.0f);
        break;
    case 2:
        DispatchLevelDataField(30, ForwardFloatAdd(0.9f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.05f)));
        local_2 = sub_088D9(20.0f);
        break;
    case 3:
        local_2 = sub_088D9(20.0f);
        break;
    case 4:
        local_2 = sub_088D9(20.0f);
        break;
    case 5:
        local_2 = sub_088D9(20.0f);
        break;
    case 6:
        local_2 = sub_088D9(20.0f);
        break;
    case 7:
        local_2 = sub_088D9(20.0f);
        break;
    }
    sub_08707(local_2);
    end;
}

event_34(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    local_3 = GetLevelDataValue(11, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1016;
    g[4103] = 1029;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1000;
    g[4108] = 0;
    sub_086A1();
    g[4109] = 0;
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_088D9(60.0f);
        break;
    case 1:
        g[4108] = 20.0f;
        local_2 = sub_088D9(45.0f);
        break;
    case 2:
        g[4108] = 20.0f;
        local_2 = sub_088D9(45.0f);
        break;
    case 3:
        g[4108] = 20.0f;
        local_2 = sub_088D9(45.0f);
        break;
    case 4:
        DispatchLevelDataField(30, 0.99f);
        local_2 = sub_088D9(60.0f);
        break;
    case 5:
        local_2 = sub_088D9(1.0f);
        break;
    case 6:
        local_2 = sub_088D9(45.0f);
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08707(local_2);
    end;
}

event_35(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 0;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 10 + 11);
        local_2 = sub_088D9(90.0f);
        break;
    case 1:
        local_2 = sub_089D1(30.0f);
        break;
    case 2:
        local_2 = sub_088D9(30.0f);
        break;
    case 3:
        local_2 = sub_088D9(30.0f);
        break;
    case 4:
        local_2 = sub_088D9(30.0f);
        break;
    case 5:
        local_2 = sub_088D9(30.0f);
        break;
    case 6:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(30.0f);
        }
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(30.0f);
        }
        break;
    }
    sub_08707(local_2);
    end;
}

event_36(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(30, ForwardFloatAdd(0.99f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1031;
    g[4103] = 1016;
    g[4104] = 1029;
    g[4105] = 0;
    g[4106] = 1005;
    g[4107] = 1020;
    g[4108] = 0;
    sub_086A1();
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 10 + 4);
        local_2 = sub_088D9(90.0f);
        break;
    case 1:
        g[4108] = 18.0f;
        local_2 = sub_088D9(45.0f);
        break;
    case 2:
        g[4108] = 18.0f;
        local_2 = sub_088D9(60.0f);
        break;
    case 3:
        local_2 = sub_088D9(45.0f);
        break;
    case 4:
        local_2 = sub_088D9(45.0f);
        break;
    case 5:
        local_2 = sub_088D9(90.0f);
        break;
    case 6:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(90.0f);
        }
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(45.0f);
        }
        break;
    }
    sub_08707(local_2);
    end;
}

event_37(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 0;
    g[4108] = 0;
    sub_086A1();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_088D9(20.0f);
        break;
    case 1:
        g[4108] = 2.0f;
        local_2 = sub_088D9(10.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_088D9(20.0f);
        break;
    case 3:
        g[4108] = 0;
        local_2 = sub_088D9(10.0f);
        break;
    case 4:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 5:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 6:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(10.0f);
        }
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(10.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08707(local_2);
    end;
}

event_38(arg0, arg1) {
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
        local_2 = sub_088D9(45.0f);
        break;
    case 1:
        local_2 = sub_088D9(45.0f);
        break;
    case 2:
        local_2 = sub_088D9(45.0f);
        break;
    case 3:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(20.0f);
        }
        break;
    case 4:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(10.0f);
        }
        break;
    case 5:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(10.0f);
        }
        break;
    case 6:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(10.0f);
        }
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(180.0f);
        }
        break;
    }
    sub_08707(local_2);
    end;
}

event_39(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.8f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.17f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 1016;
    g[4104] = 1029;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1027;
    g[4108] = 0;
    sub_086A1();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_088D9(90.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_088D9(180.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_088D9(30.0f);
        break;
    case 3:
        g[4108] = 0;
        local_2 = sub_088D9(20.0f);
        break;
    case 4:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(15.0f);
        }
        break;
    case 5:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(15.0f);
        }
        break;
    case 6:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(15.0f);
        }
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(15.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08707(local_2);
    end;
}

event_40(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.93f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1007;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1005;
    g[4107] = 1020;
    g[4108] = 0;
    sub_086A1();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_088D9(90.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_088D9(180.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_088D9(45.0f);
        break;
    case 3:
        g[4108] = 0;
        local_2 = sub_088D9(45.0f);
        break;
    case 4:
        local_2 = sub_088D9(45.0f);
        break;
    case 5:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(15.0f);
        }
        break;
    case 6:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(15.0f);
        }
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(15.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08707(local_2);
    end;
}

event_41(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 0;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 20.0f;
        local_2 = sub_088D9(90.0f);
        break;
    case 1:
        if (!sub_08C1C()) {
            local_2 = sub_089D1(30.0f);
        }
        break;
    case 2:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(30.0f);
        }
        break;
    case 3:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(30.0f);
        }
        break;
    case 4:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(30.0f);
        }
        break;
    case 5:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(30.0f);
        }
        break;
    case 6:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(30.0f);
        }
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(30.0f);
        }
        break;
    }
    sub_08707(local_2);
    end;
}

event_42(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.95f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.04f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 1016;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 1027;
    g[4108] = 0;
    sub_086A1();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    if (local_3 >= 2) {
        if (GetLevelDataValue(13, arg0) + 700 < g[4110]) {
            ForwardArraySlotField0x9C(arg0, 37676);
            sub_0932C(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_088D9(40.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_088D9(45.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_088D9(45.0f);
        break;
    case 3:
        g[4108] = 14.0f;
        local_2 = sub_088D9(30.0f);
        break;
    case 4:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 5:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 6:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(10.0f);
        }
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(10.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08707(local_2);
    end;
}

event_43(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 1020;
    g[4104] = 1029;
    g[4105] = 0;
    g[4106] = 1006;
    g[4107] = 1007;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 20.0f;
        local_2 = sub_088D9(180.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_088D9(180.0f);
        break;
    case 2:
        local_2 = sub_088D9(60.0f);
        break;
    case 3:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(45.0f);
        }
        break;
    case 4:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(45.0f);
        }
        break;
    case 5:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(45.0f);
        }
        break;
    case 6:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(45.0f);
        }
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(45.0f);
        }
        break;
    }
    sub_08707(local_2);
    end;
}

event_44(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 1029;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 1016;
    g[4108] = 0;
    sub_086A1();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_088D9(90.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_088D9(45.0f);
        break;
    case 2:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(30.0f);
        }
        break;
    case 3:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(15.0f);
        }
        break;
    case 4:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 5:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 6:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08707(local_2);
    end;
}

event_45(arg0, arg1) {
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
        local_2 = sub_088D9(180.0f);
        break;
    case 1:
        local_2 = sub_088D9(180.0f);
        break;
    case 2:
        local_2 = sub_088D9(180.0f);
        break;
    case 3:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(20.0f);
        }
        break;
    case 4:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(10.0f);
        }
        break;
    case 5:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(10.0f);
        }
        break;
    case 6:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(10.0f);
        }
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(180.0f);
        }
        break;
    }
    sub_08707(local_2);
    end;
}

event_46(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 1016;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 1020;
    g[4108] = 0;
    sub_086A1();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_088D9(90.0f);
        break;
    case 1:
        g[4108] = 20.0f;
        local_2 = sub_088D9(180.0f);
        break;
    case 2:
        g[4108] = 20.0f;
        local_2 = sub_088D9(45.0f);
        break;
    case 3:
        g[4108] = 0;
        local_2 = sub_088D9(30.0f);
        break;
    case 4:
        local_2 = sub_088D9(20.0f);
        break;
    case 5:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(10.0f);
        }
        break;
    case 6:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(10.0f);
        }
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_08B50(10.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08707(local_2);
    end;
}

event_47(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1011;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1005;
    g[4107] = 1000;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_088D9(90.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_088D9(90.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_088D9(45.0f);
        break;
    case 3:
        g[4108] = 2.0f;
        local_2 = sub_088D9(45.0f);
        break;
    case 4:
        g[4108] = 2.0f;
        local_2 = sub_088D9(45.0f);
        break;
    case 5:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(15.0f);
        }
        break;
    case 6:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(15.0f);
        }
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(15.0f);
        }
        break;
    }
    sub_08707(local_2);
    end;
}

event_48(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 1016;
    g[4104] = 1030;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 0;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 10.0f;
        local_2 = sub_088D9(45.0f);
        break;
    case 1:
        local_2 = sub_088D9(45.0f);
        break;
    case 2:
        local_2 = sub_088D9(45.0f);
        break;
    case 3:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(30.0f);
        }
        break;
    case 4:
        local_2 = sub_088D9(30.0f);
        break;
    case 5:
        local_2 = sub_088D9(30.0f);
        break;
    case 6:
        local_2 = sub_088D9(20.0f);
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(20.0f);
        }
        break;
    }
    sub_08707(local_2);
    end;
}

event_49(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 0;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 10.0f;
        local_2 = sub_088D9(90.0f);
        break;
    case 1:
        local_2 = sub_089D1(60.0f);
        break;
    case 2:
        g[4108] = 10.0f;
        local_2 = sub_088D9(15.0f);
        break;
    case 3:
        local_2 = sub_088D9(1.0f);
        break;
    case 4:
        local_2 = sub_088D9(1.0f);
        break;
    case 5:
        local_2 = sub_088D9(30.0f);
        break;
    case 6:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(30.0f);
        }
        break;
    case 7:
        if (!sub_08C1C()) {
            local_2 = sub_088D9(30.0f);
        }
        break;
    }
    sub_08707(local_2);
    end;
}

sub_0B00E() {
    var local_2, local_3, local_4, local_5, local_6, local_7;
    local_4 = GetLevelDataValue(14, 0);
    local_6 = GetLevelDataValue(10, 0);
    local_7 = GetLevelDataValue(9, 0);
    if (local_7 == 1 && local_6 == 2) {
        g[4112] = 70;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
                switch (local_3) {
                case 0:
                    local_5 = 38365;
                    break;
                case 1:
                    local_5 = 39090;
                    break;
                case 2:
                    local_5 = 39426;
                    break;
                case 3:
                    local_5 = 38365;
                    break;
                case 4:
                    local_5 = 39090;
                    break;
                case 5:
                    local_5 = 39090;
                    break;
                case 6:
                    local_5 = 38365;
                    break;
                case 7:
                    local_5 = 39426;
                    break;
                case 8:
                    local_5 = 39090;
                    break;
                case 9:
                    local_5 = 39090;
                    break;
                case 10:
                    local_5 = 38365;
                    break;
                case 11:
                    local_5 = 38365;
                    break;
                case 12:
                    local_5 = 39090;
                    break;
                case 13:
                    local_5 = 39090;
                    break;
                case 14:
                    local_5 = 39426;
                    break;
                case 15:
                    local_5 = 38365;
                    break;
                case 16:
                    local_5 = 39090;
                    break;
                case 17:
                    local_5 = 39426;
                    break;
                case 18:
                    local_5 = 38365;
                    break;
                case 19:
                    local_5 = 39090;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 1 && local_6 == 3) {
        g[4112] = 71;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
                switch (local_3) {
                case 0:
                    local_5 = 38752;
                    break;
                case 1:
                    local_5 = 38752;
                    break;
                case 2:
                    local_5 = 39790;
                    break;
                case 3:
                    local_5 = 39790;
                    break;
                case 4:
                    local_5 = 38752;
                    break;
                case 5:
                    local_5 = 38752;
                    break;
                case 6:
                    local_5 = 40457;
                    break;
                case 7:
                    local_5 = 39790;
                    break;
                case 8:
                    local_5 = 39790;
                    break;
                case 9:
                    local_5 = 40457;
                    break;
                case 10:
                    local_5 = 38752;
                    break;
                case 11:
                    local_5 = 38752;
                    break;
                case 12:
                    local_5 = 40457;
                    break;
                case 13:
                    local_5 = 40457;
                    break;
                case 14:
                    local_5 = 40457;
                    break;
                case 15:
                    local_5 = 39790;
                    break;
                case 16:
                    local_5 = 38752;
                    break;
                case 17:
                    local_5 = 40457;
                    break;
                case 18:
                    local_5 = 38752;
                    break;
                case 19:
                    local_5 = 40457;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 2 && local_6 == 1) {
        g[4112] = 72;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
                switch (local_3) {
                case 0:
                    local_5 = 38752;
                    break;
                case 1:
                    local_5 = 38752;
                    break;
                case 2:
                    local_5 = 41896;
                    break;
                case 3:
                    local_5 = 41161;
                    break;
                case 4:
                    local_5 = 41896;
                    break;
                case 5:
                    local_5 = 41532;
                    break;
                case 6:
                    local_5 = 41161;
                    break;
                case 7:
                    local_5 = 38752;
                    break;
                case 8:
                    local_5 = 41896;
                    break;
                case 9:
                    local_5 = 38752;
                    break;
                case 10:
                    local_5 = 41161;
                    break;
                case 11:
                    local_5 = 41896;
                    break;
                case 12:
                    local_5 = 38752;
                    break;
                case 13:
                    local_5 = 41896;
                    break;
                case 14:
                    local_5 = 38752;
                    break;
                case 15:
                    local_5 = 41161;
                    break;
                case 16:
                    local_5 = 41896;
                    break;
                case 17:
                    local_5 = 41896;
                    break;
                case 18:
                    local_5 = 41161;
                    break;
                case 19:
                    local_5 = 41896;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 2 && local_6 == 3) {
        g[4112] = 73;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
                switch (local_3) {
                case 0:
                    local_5 = 38752;
                    break;
                case 1:
                    local_5 = 42668;
                    break;
                case 2:
                    local_5 = 39790;
                    break;
                case 3:
                    local_5 = 38752;
                    break;
                case 4:
                    local_5 = 42668;
                    break;
                case 5:
                    local_5 = 38752;
                    break;
                case 6:
                    local_5 = 42668;
                    break;
                case 7:
                    local_5 = 39790;
                    break;
                case 8:
                    local_5 = 38752;
                    break;
                case 9:
                    local_5 = 38752;
                    break;
                case 10:
                    local_5 = 39790;
                    break;
                case 11:
                    local_5 = 39790;
                    break;
                case 12:
                    local_5 = 38752;
                    break;
                case 13:
                    local_5 = 38752;
                    break;
                case 14:
                    local_5 = 42668;
                    break;
                case 15:
                    local_5 = 39790;
                    break;
                case 16:
                    local_5 = 38752;
                    break;
                case 17:
                    local_5 = 39790;
                    break;
                case 18:
                    local_5 = 38752;
                    break;
                case 19:
                    local_5 = 39790;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 3 && local_6 == 1) {
        g[4112] = 74;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
                switch (local_3) {
                case 0:
                    local_5 = 38752;
                    break;
                case 1:
                    local_5 = 38752;
                    break;
                case 2:
                    local_5 = 39790;
                    break;
                case 3:
                    local_5 = 39790;
                    break;
                case 4:
                    local_5 = 43011;
                    break;
                case 5:
                    local_5 = 38752;
                    break;
                case 6:
                    local_5 = 43011;
                    break;
                case 7:
                    local_5 = 39790;
                    break;
                case 8:
                    local_5 = 43011;
                    break;
                case 9:
                    local_5 = 38752;
                    break;
                case 10:
                    local_5 = 39790;
                    break;
                case 11:
                    local_5 = 43011;
                    break;
                case 12:
                    local_5 = 38752;
                    break;
                case 13:
                    local_5 = 43011;
                    break;
                case 14:
                    local_5 = 39790;
                    break;
                case 15:
                    local_5 = 38752;
                    break;
                case 16:
                    local_5 = 43011;
                    break;
                case 17:
                    local_5 = 39790;
                    break;
                case 18:
                    local_5 = 38752;
                    break;
                case 19:
                    local_5 = 43011;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else {
        g[4112] = 75;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
                switch (local_3) {
                case 0:
                    local_5 = 44429;
                    break;
                case 1:
                    local_5 = 44429;
                    break;
                case 2:
                    local_5 = 44746;
                    break;
                case 3:
                    local_5 = 44084;
                    break;
                case 4:
                    local_5 = 44746;
                    break;
                case 5:
                    local_5 = 44429;
                    break;
                case 6:
                    local_5 = 44746;
                    break;
                case 7:
                    local_5 = 44084;
                    break;
                case 8:
                    local_5 = 44429;
                    break;
                case 9:
                    local_5 = 44746;
                    break;
                case 10:
                    local_5 = 44429;
                    break;
                case 11:
                    local_5 = 44084;
                    break;
                case 12:
                    local_5 = 44084;
                    break;
                case 13:
                    local_5 = 44746;
                    break;
                case 14:
                    local_5 = 44429;
                    break;
                case 15:
                    local_5 = 44084;
                    break;
                case 16:
                    local_5 = 44429;
                    break;
                case 17:
                    local_5 = 44746;
                    break;
                case 18:
                    local_5 = 44429;
                    break;
                case 19:
                    local_5 = 44084;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    }
    return;
}
