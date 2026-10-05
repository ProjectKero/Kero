// city5.db: 68 events, 36 subroutines (tools/kerovm_decompile.py)

sub_008A5(arg0, arg1) {
    var local_2, local_3;
    local_2 = ForwardAllocActor(5, arg0, 1 | HI);
    if (local_2) {
        local_3 = AllocRenderSlotEntry(arg0, 9, 0);
        if (!local_3) {
            ForwardPoolFieldToReleaseNode(local_2);
            local_2 = 0;
        } else {
            SetBitFlagOnIndirectPtr1(local_2, 0x100000);
            ClearBitFlagOnIndirectPtr1(local_2, 64);
            SetActorSubStateWord0x0(local_3, local_2);
            SetActorExtraDataVec3Field0x18(local_3, 0, 1.2f, 0);
            AllocTaskAndApplySpawnTemplateInline1(local_2, 0, 1, 25);
            SetTaskFlags(local_2, 0, 32);
            AllocTaskAndApplyExtendedSpawnFields2(local_2, 1, 64, 23, GetActor(632));
            SetTaskCone(0, local_2, 1, 1.0f);
            SetTaskFlags(local_2, 1, 2048 | 32);
            AllocTaskAndApplyExtendedSpawnFields2(local_2, 2, 5, 24, GetActor(638));
            SetTaskFlags(local_2, 2, 2048 | 32);
            SetActorFlagsAndField0x18(2);
            SetTaskFlags(local_2, 0, 4);
            SetActorFlagsAndField0x18(10);
            SetTaskFlags(local_2, -1, 4);
            SetActorFlagsAndField0x18(120);
            ForwardPoolFieldToReleaseNode(local_3);
            ForwardPoolFieldToReleaseNode(local_2);
        }
    }
    return;
}

sub_00CD2(arg0, arg1) {
    var local_2, local_3;
    local_2 = ForwardAllocActor(5, arg0, 1 | HI);
    if (local_2) {
        local_3 = AllocRenderSlotEntry(arg0, 9, 0);
        if (!local_3) {
            ForwardPoolFieldToReleaseNode(local_2);
            local_2 = 0;
        } else {
            SetBitFlagOnIndirectPtr1(local_2, 0x100000);
            ClearBitFlagOnIndirectPtr1(local_2, 64);
            SetActorSubStateWord0x0(local_3, local_2);
            SetActorExtraDataVec3Field0x18(local_3, 0, 0, 0);
            AllocTaskAndApplyExtendedSpawnFields2(local_2, 0, 25, 37, GetActor(27));
            AllocTaskAndApplyExtendedSpawnFields2(local_2, 1, 20, 38, GetActor(27));
            SetTaskCone(0, local_2, 1, 1.5f);
            SetTaskFlags(local_2, 1, 2048 | 1024);
            SetTaskFlags(local_2, -1, 32);
            SetTaskAngleField0x78AndCallbackField0x14(local_2, 0, 60.0f);
            SetTaskAngleField0x78AndCallbackField0x14(local_2, 1, 30.0f);
            SetActorFlagsAndField0x18(10);
            SetTaskFlags(local_2, -1, 4);
            SetActorFlagsAndField0x18(120);
            ForwardPoolFieldToReleaseNode(local_3);
            ForwardPoolFieldToReleaseNode(local_2);
        }
    }
    return;
}

sub_00DD3(arg0) {
    var local_2, local_3;
    local_3 = ForwardAllocActor(5, arg0, -1);
    if (local_3) {
        AllocTaskAndApplySpawnTemplateInline1(local_3, 0, 3, 39);
        ClearBitFlagOnIndirectPtr1(local_3, 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(local_3, 0x100000);
        SetTaskAngleField0x78AndCallbackField0x14(local_3, 0, 60.0f);
        AccumulateVec3Field0x38(local_3, arg0, 0, -0.2f, 0);
        SetTaskFlags(local_3, -1, 32);
    }
    local_2 = local_3;
    return local_2;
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

sub_01752(arg0, arg1, arg2, arg3, arg4, arg5, arg6) {
    StartSceneViewDuel(arg0, arg1, arg2, arg3, arg4, arg5, arg6, 1);
    return;
}

sub_01CC0(arg0) {
    var local_2;
    local_2 = GetLevelDataValue(8, 0);
    if (local_2 == 0 || local_2 == 1) {
        SetGimmickSeenBits(15, 1 << arg0);
        if (GetGimmickSeenBits(15) == 15) {
            UnlockBottleCap(34);
        }
    }
    return;
}

sub_01DCE(arg0) {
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
            sub_05374();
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

sub_02185() {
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

sub_022E1(arg0, arg1) {
    var local_2, local_3;
    local_2 = UpdateLevelTallySoundAndCounter(1, arg1);
    local_3 = ForwardSpawnParams3(0, 2, 0, local_2, arg0);
    ForwardSpawnParams6(local_3, 1, 3.0f, 0);
    AddToLevelTally(local_2);
    return;
}

sub_02376(arg0, arg1) {
    var local_2, local_3, local_4;
    local_4 = GetLevelDataValue(5, 0);
    local_2 = UpdateLevelTallySoundAndCounter(5, arg1);
    local_3 = ForwardSpawnParams3(0, 2, 0, local_2, local_4);
    ForwardSpawnParams6(local_3, 1, 3.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_3, 0, 0.5f, 0);
    AddToLevelTally(local_2);
    return;
}

sub_0282A(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = GetLevelDataValue(5, 0);
    local_3 = UpdateLevelTallySoundAndCounter(43, arg1);
    local_4 = ForwardSpawnParams3(0, 2, 0, local_3, local_2);
    ForwardSpawnParams6(local_4, 1, 3.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_4, 0, 1.0f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_028DC(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = GetLevelDataValue(5, 0);
    local_3 = UpdateLevelTallySoundAndCounter(41, arg1);
    local_4 = ForwardSpawnParams3(0, 2, 0, local_3, local_2);
    ForwardSpawnParams6(local_4, 1, 2.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_4, 0, 0.5f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_02BFD(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = GetLevelDataValue(5, 0);
    local_3 = UpdateLevelTallySoundAndCounter(45, arg1);
    local_4 = ForwardSpawnParams3(0, 2, 0, local_3, local_2);
    ForwardSpawnParams6(local_4, 1, 3.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_4, 0, 1.0f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_02F26(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = GetLevelDataValue(5, 0);
    local_3 = UpdateLevelTallySoundAndCounter(47, arg1);
    local_4 = ForwardSpawnParams3(0, 2, 0, local_3, local_2);
    ForwardSpawnParams6(local_4, 1, 1.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_4, 0, 0.5f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_02F7F(arg0, arg1) {
    var local_2;
    local_2 = UpdateLevelTallySoundAndCounter(25, arg1);
    AddToLevelTally(local_2);
    return;
}

sub_02FF1(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = GetLevelDataValue(5, 0);
    local_3 = UpdateLevelTallySoundAndCounter(24, arg1);
    local_4 = ForwardSpawnParams3(0, 2, 0, local_3, local_2);
    ForwardSpawnParams6(local_4, 1, 3.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_4, 0, 1.0f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_05211() {
    var local_2, local_3, local_4, local_5;
    local_2 = GetLevelDataValue(10, 0);
    local_3 = GetLevelDataValue(4, 0);
    local_4 = GetLevelDataValue(17, 0);
    local_5 = GetLevelDataValue(18, 0);
    switch (local_2) {
    case 1:
        SetVec3FieldViaIndirectPtr0x38(local_3, 21.2f, 0, 7.58f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 21.2f, 0, 7.58f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 21.2f, 0, 7.58f);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 66.7f, 6.5f, 71.82f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 66.7f, 6.5f, 71.82f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 66.7f, 6.5f, 71.82f);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 18.47f, 4.5f, 71.97f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 18.47f, 4.5f, 71.97f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 18.47f, 4.5f, 71.97f);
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

sub_05374() {
    var local_2, local_3, local_4, local_5, local_6, local_7, local_8, local_9, local_10, local_11, local_12, local_13, local_14, local_15, local_16;
    sub_05211();
    local_15 = GetLevelDataValue(10, 0);
    local_2 = 0;
    local_3 = 0;
    local_4 = 0;
    local_9 = ForwardCurrentPlayerIndex();
    local_7 = GetLevelDataValue(4, 0);
    local_11 = GetLevelDataValue(17, 0);
    local_12 = GetLevelDataValue(18, 0);
    local_16 = GetLevelDataValue(6, local_9);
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
            if (local_16 == 0 || local_16 == 13 || local_16 == 14) {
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
    switch (local_15) {
    case 1:
        ForwardAxisAngleToSceneRotation(-0.439f, 0.882f, -0.166f, 0.528f);
        SetVecXYZ(22.47f, 0.87f, 5.06f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 22.47f, 0.87f, 5.06f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 22.47f, 0.87f, 5.06f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 22.47f, 0.87f, 5.06f);
        }
        break;
    case 2:
        ForwardAxisAngleToSceneRotation(-0.038f, 0.992f, -0.115f, 2.375f);
        SetVecXYZ(68.77f, 7.24f, 73.86f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 68.77f, 7.24f, 73.86f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 68.77f, 7.24f, 73.86f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 68.77f, 7.24f, 73.86f);
        }
        break;
    case 3:
        ForwardAxisAngleToSceneRotation(0.054f, 0.99f, -0.125f, 3.741f);
        SetVecXYZ(16.85f, 5.47f, 74.58f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 16.85f, 5.47f, 74.58f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 16.85f, 5.47f, 74.58f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 16.85f, 5.47f, 74.58f);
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
    if (local_16 == 18) {
        ForwardThreeValues(local_7, 5, 0);
    } else if (local_16 == 19) {
        ForwardThreeValues(local_7, 6, 0);
    }
    local_6 = 0;
    if (local_14 == 8) {
        switch (local_16) {
        case 0:
            ForwardThreeValuesWithSelf(12451, local_7, local_6);
            break;
        case 1:
            ForwardThreeValuesWithSelf(13535, local_7, local_6);
            break;
        case 2:
            ForwardThreeValuesWithSelf(14920, local_7, local_6);
            break;
        case 3:
            ForwardThreeValuesWithSelf(12729, local_7, local_6);
            break;
        case 4:
            ForwardThreeValuesWithSelf(13132, local_7, local_6);
            break;
        case 7:
            ForwardThreeValuesWithSelf(13854, local_7, local_6);
            break;
        case 8:
            ForwardThreeValuesWithSelf(14061, local_7, local_6);
            break;
        case 5:
            ForwardThreeValuesWithSelf(14268, local_7, local_6);
            break;
        case 6:
            ForwardThreeValuesWithSelf(14594, local_7, local_6);
            break;
        case 9:
            ForwardThreeValuesWithSelf(15134, local_7, local_6);
            break;
        case 10:
            ForwardThreeValuesWithSelf(15358, local_7, local_6);
            if (local_11) {
                ForwardThreeValuesWithSelf(15594, local_11, 0);
            }
            if (local_12) {
                ForwardThreeValuesWithSelf(15594, local_12, 0);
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
            ForwardThreeValuesWithSelf(15778, local_7, local_6);
            break;
        case 18:
            ForwardThreeValuesWithSelf(16069, local_7, local_6);
            break;
        case 19:
            ForwardThreeValuesWithSelf(16241, local_7, local_6);
            break;
        }
    } else if (local_14 == 7) {
        switch (local_16) {
        case 0:
            ForwardThreeValuesWithSelf(12508, local_7, local_6);
            break;
        case 1:
            ForwardThreeValuesWithSelf(13634, local_7, local_6);
            break;
        case 2:
            ForwardThreeValuesWithSelf(15005, local_7, local_6);
            break;
        case 3:
            ForwardThreeValuesWithSelf(12870, local_7, local_6);
            break;
        case 4:
            ForwardThreeValuesWithSelf(13273, local_7, local_6);
            break;
        case 7:
            ForwardThreeValuesWithSelf(13911, local_7, local_6);
            break;
        case 8:
            ForwardThreeValuesWithSelf(14118, local_7, local_6);
            break;
        case 5:
            ForwardThreeValuesWithSelf(14367, local_7, local_6);
            break;
        case 6:
            ForwardThreeValuesWithSelf(14693, local_7, local_6);
            break;
        case 9:
            ForwardThreeValuesWithSelf(15191, local_7, local_6);
            break;
        case 10:
            ForwardThreeValuesWithSelf(15418, local_7, local_6);
            if (local_11) {
                ForwardThreeValuesWithSelf(15641, local_11, 0);
            }
            if (local_12) {
                ForwardThreeValuesWithSelf(15641, local_12, 0);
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
            ForwardThreeValuesWithSelf(15877, local_7, local_6);
            break;
        case 18:
            ForwardThreeValuesWithSelf(16112, local_7, local_6);
            break;
        case 19:
            ForwardThreeValuesWithSelf(16305, local_7, local_6);
            break;
        }
    } else if (local_14 == 9) {
        switch (local_16) {
        case 0:
            ForwardThreeValuesWithSelf(12586, local_7, local_6);
            break;
        case 1:
            ForwardThreeValuesWithSelf(13691, local_7, local_6);
            break;
        case 2:
            ForwardThreeValuesWithSelf(15020, local_7, local_6);
            break;
        case 3:
            ForwardThreeValuesWithSelf(13011, local_7, local_6);
            break;
        case 4:
            ForwardThreeValuesWithSelf(13414, local_7, local_6);
            break;
        case 7:
            ForwardThreeValuesWithSelf(13968, local_7, local_6);
            break;
        case 8:
            ForwardThreeValuesWithSelf(14175, local_7, local_6);
            break;
        case 5:
            ForwardThreeValuesWithSelf(14445, local_7, local_6);
            break;
        case 6:
            ForwardThreeValuesWithSelf(14771, local_7, local_6);
            break;
        case 9:
            ForwardThreeValuesWithSelf(15248, local_7, local_6);
            break;
        case 10:
            ForwardThreeValuesWithSelf(15478, local_7, local_6);
            if (local_11) {
                ForwardThreeValuesWithSelf(15688, local_11, 0);
            }
            if (local_12) {
                ForwardThreeValuesWithSelf(15688, local_12, 0);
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
            ForwardThreeValuesWithSelf(15934, local_7, local_6);
            break;
        case 18:
            ForwardThreeValuesWithSelf(16155, local_7, local_6);
            break;
        case 19:
            ForwardThreeValuesWithSelf(16348, local_7, local_6);
            break;
        }
    } else if (local_14 == 10) {
        switch (local_16) {
        case 0:
            ForwardThreeValuesWithSelf(12643, local_7, local_6);
            break;
        case 1:
            ForwardThreeValuesWithSelf(13790, local_7, local_6);
            break;
        case 2:
            ForwardThreeValuesWithSelf(15077, local_7, local_6);
            break;
        case 3:
            ForwardThreeValuesWithSelf(13068, local_7, local_6);
            break;
        case 4:
            ForwardThreeValuesWithSelf(13471, local_7, local_6);
            break;
        case 7:
            ForwardThreeValuesWithSelf(14025, local_7, local_6);
            break;
        case 8:
            ForwardThreeValuesWithSelf(14232, local_7, local_6);
            break;
        case 5:
            ForwardThreeValuesWithSelf(14516, local_7, local_6);
            break;
        case 6:
            ForwardThreeValuesWithSelf(14842, local_7, local_6);
            break;
        case 9:
            ForwardThreeValuesWithSelf(15305, local_7, local_6);
            break;
        case 10:
            ForwardThreeValuesWithSelf(15538, local_7, local_6);
            if (local_11) {
                ForwardThreeValuesWithSelf(15735, local_11, 0);
            }
            if (local_12) {
                ForwardThreeValuesWithSelf(15735, local_12, 0);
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
            ForwardThreeValuesWithSelf(15991, local_7, local_6);
            break;
        case 18:
            ForwardThreeValuesWithSelf(16198, local_7, local_6);
            break;
        case 19:
            ForwardThreeValuesWithSelf(16391, local_7, local_6);
            break;
        }
    } else {
        switch (local_16) {
        case 0:
            ForwardThreeValuesWithSelf(12686, local_7, local_6);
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
    sub_01DCE(arg0);
    end;
}

event_1(arg0, arg1) {
    var local_2, local_3;
    local_2 = ForwardCurrentPlayerIndex();
    switch (arg0) {
    case 0:
        break;
    case 1:
        sub_028DC(0, 0);
        local_3 = GetLevelDataValue(7, 0);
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
    var local_3, local_4;
    local_3 = ForwardCurrentPlayerIndex();
    switch (arg1) {
    case 1:
        break;
    case 2:
        ForwardParams3_1(GetActor(50), GetLevelDataValue(5, 0), 1.0f);
        local_4 = GetLevelDataValue(7, 0);
        if (local_4 == 7) {
            SetSlotByteField0x70(0);
        } else if (local_4 == 9 || local_4 == 11 || local_4 == 12) {
            SetSlotByteField0x70(1);
        } else if (GetSlotByteField0x84(local_3) != 7) {
            SetSlotByteField0x70(5);
        }
        SetActorFlagsAndField0x18(30);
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

event_3(arg0, arg1) {
    switch (arg1) {
    case 1:
        break;
    case 2:
        CopySceneSlotView(1, 0);
        ForwardActorPoolValue(1);
        SetGameContextByte0x2F0(4);
        SetScenePositionFromRotatedOffset(GetLevelDataValue(5, 0), 90.0f, 5.0f, 2.5f);
        break;
    case 3:
        SetGameContextByte0x2F0(1);
        break;
    case 4:
        SetGameContextByte0x2F0(1);
        break;
    case 5:
        ForwardActorPoolValue(0);
        ForwardActorPair();
        break;
    }
    end;
}

event_4(arg0, arg1) {
    switch (arg1) {
    case 1:
        sub_01CC0(0);
        break;
    case 6:
        break;
    case 7:
        CopySceneSlotView(1, 0);
        ForwardActorPoolValue(1);
        SetGameContextByte0x2F0(4);
        SetScenePositionFromRotatedOffset(GetLevelDataValue(5, 0), 90.0f, 7.5f, 2.5f);
        break;
    case 2:
        CopySceneSlotView(1, 0);
        ForwardActorPoolValue(1);
        SetGameContextByte0x2F0(4);
        SetScenePositionFromRotatedOffset(GetLevelDataValue(5, 0), 90.0f, 5.0f, 2.5f);
        break;
    case 3:
        SetGameContextByte0x2F0(1);
        break;
    case 4:
        SetGameContextByte0x2F0(1);
        break;
    case 5:
        ForwardActorPoolValue(0);
        ForwardActorPair();
        break;
    }
    end;
}

event_5(arg0, arg1) {
    switch (arg1) {
    case 1:
        sub_01CC0(1);
        break;
    case 6:
        break;
    case 7:
        CopySceneSlotView(1, 0);
        ForwardActorPoolValue(1);
        SetGameContextByte0x2F0(4);
        SetScenePositionFromRotatedOffset(GetLevelDataValue(5, 0), 90.0f, 7.5f, 2.5f);
        break;
    case 2:
        CopySceneSlotView(1, 0);
        ForwardActorPoolValue(1);
        SetGameContextByte0x2F0(4);
        SetScenePositionFromRotatedOffset(GetLevelDataValue(5, 0), 90.0f, 5.0f, 2.5f);
        break;
    case 3:
        SetGameContextByte0x2F0(1);
        break;
    case 4:
        SetGameContextByte0x2F0(1);
        break;
    case 5:
        ForwardActorPoolValue(0);
        ForwardActorPair();
        break;
    }
    end;
}

event_6(arg0, arg1) {
    switch (arg1) {
    case 1:
        sub_01CC0(2);
        break;
    case 6:
        break;
    case 7:
        CopySceneSlotView(1, 0);
        ForwardActorPoolValue(1);
        SetGameContextByte0x2F0(4);
        SetScenePositionFromRotatedOffset(GetLevelDataValue(5, 0), 90.0f, 7.5f, 2.5f);
        break;
    case 2:
        CopySceneSlotView(1, 0);
        ForwardActorPoolValue(1);
        SetGameContextByte0x2F0(4);
        SetScenePositionFromRotatedOffset(GetLevelDataValue(5, 0), 90.0f, 5.0f, 2.5f);
        break;
    case 3:
        SetGameContextByte0x2F0(1);
        break;
    case 4:
        SetGameContextByte0x2F0(1);
        break;
    case 5:
        ForwardActorPoolValue(0);
        ForwardActorPair();
        break;
    }
    end;
}

event_7(arg0, arg1) {
    switch (arg1) {
    case 1:
        sub_01CC0(3);
        break;
    case 6:
        break;
    case 7:
        CopySceneSlotView(1, 0);
        ForwardActorPoolValue(1);
        SetGameContextByte0x2F0(4);
        SetScenePositionFromRotatedOffset(GetLevelDataValue(5, 0), 90.0f, 7.5f, 2.5f);
        break;
    case 2:
        CopySceneSlotView(1, 0);
        ForwardActorPoolValue(1);
        SetGameContextByte0x2F0(4);
        SetScenePositionFromRotatedOffset(GetLevelDataValue(5, 0), 90.0f, 5.0f, 2.5f);
        break;
    case 3:
        SetGameContextByte0x2F0(1);
        break;
    case 4:
        SetGameContextByte0x2F0(1);
        break;
    case 5:
        ForwardActorPoolValue(0);
        ForwardActorPair();
        break;
    }
    end;
}

event_8(arg0, arg1) {
    var local_4, local_5, local_6;
    local_6 = ForwardCurrentPlayerIndex();
    local_5 = GetLevelDataValue(5, 0);
    switch (arg1) {
    case 1:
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
        SetActorFlagsAndField0x18(27);
        sub_008A5(arg0, 10);
        break;
    case 6:
        SetTimingCountdownStep(0, 0);
        break;
    case 7:
        local_4 = GetTimingPressError(0);
        SetActorFlagsAndField0x18(16);
        StopTimingCountdown(0);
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
        break;
    }
    end;
}

event_9(arg0, arg1) {
    AddToLevelTally(arg1);
    end;
}

event_10(arg0, arg1) {
    var local_2, local_3, local_4, local_5, local_6, local_7, local_8, local_9, local_10, local_11, local_12, local_13, local_14;
    local_3 = ForwardCurrentPlayerIndex();
    local_4 = GetLevelDataValue(5, 0);
    local_5 = ForwardActorField0x1ABits(arg0);
    switch (arg1) {
    case 0:
        StartSceneView(arg0, 1, 1);
        sub_01752(arg0, GetLevelDataValue(5, 0), 4.0f, 90.0f, 2.0f, 5.0f, 0);
        SetGameContextByte0x2F0(18);
        SetActorFlagsAndField0x18(60);
        break;
    case 1:
        StartSceneView(arg0, 2, 1);
        sub_01752(arg0, GetLevelDataValue(5, 0), 4.0f, 90.0f, 2.0f, 1.4f, 0);
        SetGameContextByte0x2F0(18);
        StartTimingCountdown(0);
        SetTimingCountdownStep(0, 3);
        break;
    case 2:
        SetTimingCountdownStep(0, 2);
        break;
    case 3:
        SetTimingCountdownStep(0, 1);
        SetActorFlagsAndField0x18(25);
        sub_00CD2(arg0, 0);
        break;
    case 4:
        SetTimingCountdownStep(0, 0);
        break;
    case 5:
        HandOverSceneView(arg0, 0, 1);
        SetGameContextByte0x2F0(4);
        ForwardActorVecAndFloatToField0x300Group(GetLevelDataValue(5, 0), 0);
        ForwardActorPair();
        SetActorFlagsAndField0x18(16);
        StopTimingCountdown(0);
        break;
    case 6:
        if (local_5 == 94) {
            local_6 = 20.0f;
            local_7 = 18.5f;
            local_8 = 17.0f;
            local_9 = 15.5f;
            local_10 = 14.0f;
            local_11 = 12.5f;
            local_12 = 11.0f;
            local_13 = 9.5f;
            local_14 = 8.0f;
        } else if (local_5 == 93) {
            local_6 = 17.0f;
            local_7 = 16.0f;
            local_8 = 15.0f;
            local_9 = 14.0f;
            local_10 = 13.0f;
            local_11 = 12.0f;
            local_12 = 11.0f;
            local_13 = 10.0f;
            local_14 = 9.0f;
        } else if (local_5 == 95) {
            local_6 = 17.5f;
            local_7 = 16.5f;
            local_8 = 15.5f;
            local_9 = 14.5f;
            local_10 = 13.5f;
            local_11 = 12.5f;
            local_12 = 11.5f;
            local_13 = 10.5f;
            local_14 = 9.5f;
        } else if (local_5 == 96) {
            local_6 = 25.0f;
            local_7 = 24.0f;
            local_8 = 23.0f;
            local_9 = 22.0f;
            local_10 = 21.0f;
            local_11 = 20.0f;
            local_12 = 19.0f;
            local_13 = 18.0f;
            local_14 = 17.0f;
        } else if (local_5 == 97) {
            local_6 = 20.0f;
            local_7 = 19.0f;
            local_8 = 18.0f;
            local_9 = 17.0f;
            local_10 = 16.0f;
            local_11 = 15.0f;
            local_12 = 14.0f;
            local_13 = 13.0f;
            local_14 = 12.0f;
        } else if (local_5 == 98) {
            local_6 = 15.0f;
            local_7 = 13.9f;
            local_8 = 12.8f;
            local_9 = 11.7f;
            local_10 = 10.6f;
            local_11 = 9.5f;
            local_12 = 8.4f;
            local_13 = 7.3f;
            local_14 = 6.2f;
        } else if (local_5 == 155) {
            local_6 = 11.5f;
            local_7 = 10.5f;
            local_8 = 9.5f;
            local_9 = 8.5f;
            local_10 = 7.0f;
            local_11 = 5.0f;
            local_12 = 4.0f;
            local_13 = 3.0f;
            local_14 = 2.0f;
        } else if (local_5 == 156) {
            local_6 = 15.7f;
            local_7 = 14.5f;
            local_8 = 13.2f;
            local_9 = 12.0f;
            local_10 = 10.7f;
            local_11 = 9.6f;
            local_12 = 8.4f;
            local_13 = 7.1f;
            local_14 = 5.8f;
        } else {
            local_6 = 20.0f;
            local_7 = 18.5f;
            local_8 = 17.0f;
            local_9 = 15.5f;
            local_10 = 14.0f;
            local_11 = 12.5f;
            local_12 = 11.0f;
            local_13 = 9.5f;
            local_14 = 8.0f;
        }
        local_2 = GetTimingPressError(0);
        if (GetSlotByteField0x84(local_3) == 15 || GetSlotByteField0x84(local_3) == 7) {
            SetCannonRange(arg0, local_6);
        } else if (local_2 == 0) {
            SetCannonRange(arg0, local_6);
        } else if (local_2 < 3) {
            SetCannonRange(arg0, local_7);
        } else if (local_2 < 7) {
            SetCannonRange(arg0, local_8);
        } else if (local_2 < 11) {
            SetCannonRange(arg0, local_9);
        } else if (local_2 < 15) {
            SetCannonRange(arg0, local_10);
        } else if (local_2 < 19) {
            SetCannonRange(arg0, local_11);
        } else if (local_2 < 23) {
            SetCannonRange(arg0, local_12);
            if (GetSlotByteField0x84(local_3) != 7) {
                SetSlotByteField0x70(5);
            }
        } else if (local_2 < 27) {
            SetCannonRange(arg0, local_13);
            if (GetSlotByteField0x84(local_3) != 7) {
                SetSlotByteField0x70(5);
            }
        } else {
            SetCannonRange(arg0, local_14);
            if (GetSlotByteField0x84(local_3) != 7) {
                SetSlotByteField0x70(6);
            }
        }
        break;
    case 7:
        CopySceneSlotView(1, 0);
        ForwardActorPoolValue(1);
        SetGameContextByte0x2F0(1);
        ForwardActorVecAndFloatToField0x300Group(GetLevelDataValue(5, 0), 0);
        PlaceFollowViewEye(180.0f, 0, 0);
        ForwardActorPair();
        sub_02F7F(arg0, 0);
        break;
    case 8:
        ForwardActorPoolValue(0);
        ForwardActorPair();
        break;
    }
    end;
}

event_11(arg0, arg1) {
    sub_02BFD(arg1, 0);
    end;
}

event_12(arg0, arg1) {
    sub_02BFD(arg1, 0);
    end;
}

event_13(arg0, arg1) {
    sub_02BFD(arg1, 0);
    end;
}

event_14(arg0, arg1) {
    sub_02BFD(arg1, 0);
    end;
}

event_15(arg0, arg1) {
    sub_02BFD(arg1, 0);
    end;
}

event_16(arg0, arg1) {
    sub_02BFD(arg1, 0);
    end;
}

event_17(arg0, arg1) {
    sub_02BFD(arg1, 0);
    end;
}

event_18(arg0, arg1) {
    sub_02BFD(arg1, 0);
    end;
}

event_19(arg0, arg1) {
    sub_02BFD(arg1, 0);
    end;
}

event_20(arg0, arg1) {
    sub_02BFD(arg1, 0);
    end;
}

event_21(arg0, arg1) {
    sub_02BFD(arg1, 0);
    end;
}

event_22(arg0, arg1) {
    sub_02BFD(arg1, 0);
    end;
}

event_23(arg0, arg1) {
    sub_02BFD(arg1, 0);
    end;
}

event_24(arg0, arg1) {
    sub_02BFD(arg1, 0);
    end;
}

event_25(arg0, arg1) {
    sub_02BFD(arg1, 0);
    end;
}

event_26(arg0, arg1) {
    sub_02BFD(arg1, 0);
    end;
}

event_27(arg0, arg1) {
    sub_02BFD(arg1, 0);
    end;
}

event_28(arg0, arg1) {
    sub_02BFD(arg1, 0);
    end;
}

event_29(arg0, arg1) {
    sub_02BFD(arg1, 0);
    end;
}

event_30(arg0, arg1) {
    sub_02BFD(arg1, 0);
    end;
}

event_31(arg0, arg1) {
    sub_02BFD(arg1, 0);
    end;
}

event_32(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(329));
    end;
}

event_33(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(330));
    end;
}

event_34(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(331));
    end;
}

event_35(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(332));
    end;
}

event_36(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(333));
    end;
}

event_37(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(334));
    end;
}

event_38(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(335));
    end;
}

event_39(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(336));
    end;
}

event_40(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(337));
    end;
}

event_41(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(338));
    end;
}

event_42(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(339));
    end;
}

event_43(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(436));
    end;
}

event_44(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(458));
    end;
}

event_45(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(459));
    end;
}

event_46(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(460));
    end;
}

event_47(arg0, arg1) {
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
        SetActorFlagsAndField0x18(10);
        HandOverSceneView(arg0, 0, 1);
        ForwardActorPair();
        break;
    }
    end;
}

event_48(arg0, arg1) {
    var local_4, local_5, local_6;
    if (CheckMusicEnabled()) {
        DispatchOneArgByFlag1(11, 1);
    }
    SetLevelDataField0x85F8(68);
    sub_02185();
    SetSkyDomePosition(40.0f, -10.0f, 45.0f);
    sub_0B541();
    ForwardFlagsToChain(GetActor(606), GetActor(607));
    SetActorField0x17AndExtraDataShortField0x56(53, ForwardFloatAdd(3.0f, 0.05f), 5.4f);
    SetActorField0x17AndExtraDataShortField0x56(54, ForwardFloatAdd(3.0f, 0.05f), 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(55, ForwardFloatAdd(3.0f, 0.05f), 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(56, ForwardFloatAdd(3.0f, 0.05f), 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(57, ForwardFloatAdd(3.0f, 0.05f), 6.3f);
    SetActorField0x17AndExtraDataShortField0x56(58, ForwardFloatAdd(3.0f, 0.05f), 6.0f);
    SetActorField0x17AndExtraDataShortField0x56(148, ForwardFloatAdd(3.0f, 0.05f), 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(149, ForwardFloatAdd(3.0f, 0.05f), 5.5f);
    SetActorField0x17AndExtraDataShortField0x56(150, ForwardFloatAdd(3.0f, 0.05f), 6.0f);
    SetActorField0x17AndExtraDataShortField0x56(151, ForwardFloatAdd(3.0f, 0.05f), 5.8f);
    SetActorField0x17AndExtraDataShortField0x56(152, ForwardFloatAdd(3.0f, 0.05f), 5.8f);
    SetActorField0x17AndExtraDataShortField0x56(153, ForwardFloatAdd(3.0f, 0.05f), 5.0f);
    InitActorLink(GetActor(50), GetActor(51));
    SetActorExtraDataField0x1CPacked(GetActor(351), 50);
    SetActorExtraDataField0x1CPacked(GetActor(352), 50);
    SetActorExtraDataField0x1CPacked(GetActor(353), 50);
    SetActorExtraDataField0x1CPacked(GetActor(354), 50);
    SetActorExtraDataField0x1CPacked(GetActor(355), 50);
    SetActorExtraDataField0x1CPacked(GetActor(356), 50);
    SetActorExtraDataField0x1CPacked(GetActor(357), 50);
    SetActorExtraDataField0x1CPacked(GetActor(358), 50);
    SetActorExtraDataField0x1CPacked(GetActor(359), 50);
    SetActorExtraDataField0x1CPacked(GetActor(360), 50);
    SetActorExtraDataField0x1CPacked(GetActor(361), 50);
    SetActorExtraDataField0x1CPacked(GetActor(362), 50);
    SetActorExtraDataField0x1CPacked(GetActor(363), 50);
    SetActorExtraDataField0x1CPacked(GetActor(364), 50);
    SetActorExtraDataField0x1CPacked(GetActor(365), 50);
    SetActorExtraDataField0x1CPacked(GetActor(366), 50);
    SetActorExtraDataField0x1CPacked(GetActor(367), 50);
    SetActorExtraDataField0x1CPacked(GetActor(368), 50);
    SetActorExtraDataField0x1CPacked(GetActor(369), 50);
    SetActorExtraDataField0x1CPacked(GetActor(370), 50);
    SetActorExtraDataField0x1CPacked(GetActor(371), 50);
    SetActorExtraDataField0x1CPacked(GetActor(372), 50);
    SetActorExtraDataField0x1CPacked(GetActor(373), 50);
    SetActorExtraDataField0x1CPacked(GetActor(374), 50);
    SetActorExtraDataField0x1CPacked(GetActor(375), 50);
    SetActorExtraDataField0x1CPacked(GetActor(376), 50);
    SetActorExtraDataField0x1CPacked(GetActor(377), 50);
    SetActorExtraDataField0x1CPacked(GetActor(378), 50);
    SetActorExtraDataField0x1CPacked(GetActor(379), 50);
    SetActorExtraDataField0x1CPacked(GetActor(380), 50);
    SetActorExtraDataField0x1CPacked(GetActor(381), 50);
    SetActorExtraDataField0x1CPacked(GetActor(382), 50);
    SetActorExtraDataField0x1CPacked(GetActor(383), 50);
    SetActorExtraDataField0x1CPacked(GetActor(384), 50);
    SetActorExtraDataField0x1CPacked(GetActor(385), 50);
    SetActorExtraDataField0x1CPacked(GetActor(386), 50);
    SetActorExtraDataField0x1CPacked(GetActor(387), 50);
    SetActorExtraDataField0x1CPacked(GetActor(388), 50);
    SetActorExtraDataField0x1CPacked(GetActor(389), 50);
    SetActorExtraDataField0x1CPacked(GetActor(390), 50);
    SetActorExtraDataField0x1CPacked(GetActor(391), 50);
    SetActorExtraDataField0x1CPacked(GetActor(392), 50);
    SetActorExtraDataField0x1CPacked(GetActor(393), 50);
    SetActorExtraDataField0x1CPacked(GetActor(394), 50);
    SetActorExtraDataField0x1CPacked(GetActor(395), 50);
    SetActorExtraDataField0x1CPacked(GetActor(396), 50);
    SetActorExtraDataField0x1CPacked(GetActor(397), 50);
    SetActorExtraDataField0x1CPacked(GetActor(398), 50);
    SetActorExtraDataField0x1CPacked(GetActor(399), 50);
    SetActorExtraDataField0x1CPacked(GetActor(400), 50);
    SetActorExtraDataField0x1CPacked(GetActor(401), 50);
    SetActorExtraDataField0x1CPacked(GetActor(402), 50);
    SetActorExtraDataField0x1CPacked(GetActor(403), 50);
    SetActorExtraDataField0x1CPacked(GetActor(404), 50);
    SetActorExtraDataField0x1CPacked(GetActor(405), 50);
    SetActorExtraDataField0x1CPacked(GetActor(406), 100);
    SetActorExtraDataField0x1CPacked(GetActor(434), 50);
    SetActorExtraDataField0x1CPacked(GetActor(438), 10);
    SetActorExtraDataField0x1CPacked(GetActor(439), 10);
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
    SetActorExtraDataField0x1CPacked(GetActor(450), 10);
    SetActorExtraDataField0x1CPacked(GetActor(451), 10);
    SetActorExtraDataField0x1CPacked(GetActor(452), 10);
    SetActorExtraDataField0x1CPacked(GetActor(453), 10);
    InitBomb(GetActor(74), 3.0f);
    InitBomb(GetActor(205), 3.0f);
    InitBomb(GetActor(222), 3.0f);
    InitBomb(GetActor(239), 3.0f);
    SetFiveFloatGlobalFields(35.0f, 3.5f, -20.0f, 2.5f, 1.5f);
    InitBubbleTower(59, 60, 73, 74, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 72, 99);
    InitBubbleTower(190, 191, 204, 205, 192, 193, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 206);
    InitBubbleTower(207, 208, 221, 222, 209, 210, 211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 223);
    InitBubbleTower(224, 225, 238, 239, 226, 227, 228, 229, 230, 231, 232, 233, 234, 235, 236, 237, 240);
    SetActorExtraDataShortField0x1C(GetActor(67), 100);
    SetActorExtraDataShortField0x1C(GetActor(68), 70);
    SetActorExtraDataShortField0x1C(GetActor(69), 100);
    SetActorExtraDataShortField0x1C(GetActor(70), 90);
    SetActorExtraDataShortField0x1C(GetActor(71), 100);
    SetActorExtraDataShortField0x1C(GetActor(72), 50);
    SetActorExtraDataShortField0x1C(GetActor(198), 100);
    SetActorExtraDataShortField0x1C(GetActor(199), 70);
    SetActorExtraDataShortField0x1C(GetActor(200), 100);
    SetActorExtraDataShortField0x1C(GetActor(201), 90);
    SetActorExtraDataShortField0x1C(GetActor(202), 100);
    SetActorExtraDataShortField0x1C(GetActor(203), 50);
    SetActorExtraDataShortField0x1C(GetActor(215), 100);
    SetActorExtraDataShortField0x1C(GetActor(216), 70);
    SetActorExtraDataShortField0x1C(GetActor(217), 100);
    SetActorExtraDataShortField0x1C(GetActor(218), 90);
    SetActorExtraDataShortField0x1C(GetActor(219), 100);
    SetActorExtraDataShortField0x1C(GetActor(220), 50);
    SetActorExtraDataShortField0x1C(GetActor(232), 100);
    SetActorExtraDataShortField0x1C(GetActor(233), 70);
    SetActorExtraDataShortField0x1C(GetActor(234), 100);
    SetActorExtraDataShortField0x1C(GetActor(235), 90);
    SetActorExtraDataShortField0x1C(GetActor(236), 100);
    SetActorExtraDataShortField0x1C(GetActor(237), 50);
    SetActorExtraDataField0x1CPacked(GetActor(75), 10);
    SetActorExtraDataField0x1CPacked(GetActor(76), 10);
    SetActorExtraDataField0x1CPacked(GetActor(77), 10);
    SetActorExtraDataField0x1CPacked(GetActor(100), 10);
    SetActorExtraDataField0x1CPacked(GetActor(101), 10);
    SetActorExtraDataField0x1CPacked(GetActor(102), 10);
    SetActorExtraDataField0x1CPacked(GetActor(103), 10);
    SetActorExtraDataField0x1CPacked(GetActor(104), 10);
    SetActorExtraDataField0x1CPacked(GetActor(105), 10);
    SetActorExtraDataField0x1CPacked(GetActor(106), 10);
    SetActorExtraDataField0x1CPacked(GetActor(107), 50);
    SetActorExtraDataField0x1CPacked(GetActor(78), 10);
    SetActorExtraDataField0x1CPacked(GetActor(79), 10);
    SetActorExtraDataField0x1CPacked(GetActor(80), 10);
    SetActorExtraDataField0x1CPacked(GetActor(108), 10);
    SetActorExtraDataField0x1CPacked(GetActor(109), 10);
    SetActorExtraDataField0x1CPacked(GetActor(110), 10);
    SetActorExtraDataField0x1CPacked(GetActor(111), 10);
    SetActorExtraDataField0x1CPacked(GetActor(112), 10);
    SetActorExtraDataField0x1CPacked(GetActor(113), 10);
    SetActorExtraDataField0x1CPacked(GetActor(114), 10);
    SetActorExtraDataField0x1CPacked(GetActor(115), 50);
    SetActorExtraDataField0x1CPacked(GetActor(81), 10);
    SetActorExtraDataField0x1CPacked(GetActor(82), 10);
    SetActorExtraDataField0x1CPacked(GetActor(83), 10);
    SetActorExtraDataField0x1CPacked(GetActor(116), 10);
    SetActorExtraDataField0x1CPacked(GetActor(117), 10);
    SetActorExtraDataField0x1CPacked(GetActor(118), 10);
    SetActorExtraDataField0x1CPacked(GetActor(119), 10);
    SetActorExtraDataField0x1CPacked(GetActor(120), 10);
    SetActorExtraDataField0x1CPacked(GetActor(121), 10);
    SetActorExtraDataField0x1CPacked(GetActor(122), 10);
    SetActorExtraDataField0x1CPacked(GetActor(123), 50);
    SetActorExtraDataField0x1CPacked(GetActor(84), 10);
    SetActorExtraDataField0x1CPacked(GetActor(85), 10);
    SetActorExtraDataField0x1CPacked(GetActor(86), 10);
    SetActorExtraDataField0x1CPacked(GetActor(124), 10);
    SetActorExtraDataField0x1CPacked(GetActor(125), 10);
    SetActorExtraDataField0x1CPacked(GetActor(126), 10);
    SetActorExtraDataField0x1CPacked(GetActor(127), 10);
    SetActorExtraDataField0x1CPacked(GetActor(128), 10);
    SetActorExtraDataField0x1CPacked(GetActor(129), 10);
    SetActorExtraDataField0x1CPacked(GetActor(130), 10);
    SetActorExtraDataField0x1CPacked(GetActor(131), 50);
    SetActorExtraDataField0x1CPacked(GetActor(87), 10);
    SetActorExtraDataField0x1CPacked(GetActor(88), 10);
    SetActorExtraDataField0x1CPacked(GetActor(89), 10);
    SetActorExtraDataField0x1CPacked(GetActor(132), 10);
    SetActorExtraDataField0x1CPacked(GetActor(133), 10);
    SetActorExtraDataField0x1CPacked(GetActor(134), 10);
    SetActorExtraDataField0x1CPacked(GetActor(135), 10);
    SetActorExtraDataField0x1CPacked(GetActor(136), 10);
    SetActorExtraDataField0x1CPacked(GetActor(137), 10);
    SetActorExtraDataField0x1CPacked(GetActor(138), 10);
    SetActorExtraDataField0x1CPacked(GetActor(139), 50);
    SetActorExtraDataField0x1CPacked(GetActor(90), 10);
    SetActorExtraDataField0x1CPacked(GetActor(91), 10);
    SetActorExtraDataField0x1CPacked(GetActor(92), 10);
    SetActorExtraDataField0x1CPacked(GetActor(140), 10);
    SetActorExtraDataField0x1CPacked(GetActor(141), 10);
    SetActorExtraDataField0x1CPacked(GetActor(142), 10);
    SetActorExtraDataField0x1CPacked(GetActor(143), 10);
    SetActorExtraDataField0x1CPacked(GetActor(144), 10);
    SetActorExtraDataField0x1CPacked(GetActor(145), 10);
    SetActorExtraDataField0x1CPacked(GetActor(146), 10);
    SetActorExtraDataField0x1CPacked(GetActor(147), 50);
    SetActorExtraDataField0x1CPacked(GetActor(157), 10);
    SetActorExtraDataField0x1CPacked(GetActor(158), 10);
    SetActorExtraDataField0x1CPacked(GetActor(159), 10);
    SetActorExtraDataField0x1CPacked(GetActor(160), 10);
    SetActorExtraDataField0x1CPacked(GetActor(161), 10);
    SetActorExtraDataField0x1CPacked(GetActor(162), 10);
    SetActorExtraDataField0x1CPacked(GetActor(163), 10);
    SetActorExtraDataField0x1CPacked(GetActor(164), 10);
    SetActorExtraDataField0x1CPacked(GetActor(165), 10);
    SetActorExtraDataField0x1CPacked(GetActor(166), 10);
    SetActorExtraDataField0x1CPacked(GetActor(167), 50);
    SetActorExtraDataField0x1CPacked(GetActor(168), 10);
    SetActorExtraDataField0x1CPacked(GetActor(169), 10);
    SetActorExtraDataField0x1CPacked(GetActor(170), 10);
    SetActorExtraDataField0x1CPacked(GetActor(171), 10);
    SetActorExtraDataField0x1CPacked(GetActor(172), 10);
    SetActorExtraDataField0x1CPacked(GetActor(173), 10);
    SetActorExtraDataField0x1CPacked(GetActor(174), 10);
    SetActorExtraDataField0x1CPacked(GetActor(175), 10);
    SetActorExtraDataField0x1CPacked(GetActor(176), 10);
    SetActorExtraDataField0x1CPacked(GetActor(177), 10);
    SetActorExtraDataField0x1CPacked(GetActor(178), 50);
    SetActorExtraDataField0x1CPacked(GetActor(179), 10);
    SetActorExtraDataField0x1CPacked(GetActor(180), 10);
    SetActorExtraDataField0x1CPacked(GetActor(181), 10);
    SetActorExtraDataField0x1CPacked(GetActor(182), 10);
    SetActorExtraDataField0x1CPacked(GetActor(183), 10);
    SetActorExtraDataField0x1CPacked(GetActor(184), 10);
    SetActorExtraDataField0x1CPacked(GetActor(185), 10);
    SetActorExtraDataField0x1CPacked(GetActor(186), 10);
    SetActorExtraDataField0x1CPacked(GetActor(187), 10);
    SetActorExtraDataField0x1CPacked(GetActor(188), 10);
    SetActorExtraDataField0x1CPacked(GetActor(189), 50);
    SetActorExtraDataField0x1CPacked(GetActor(242), 10);
    SetActorExtraDataField0x1CPacked(GetActor(243), 10);
    SetActorExtraDataField0x1CPacked(GetActor(244), 10);
    SetActorExtraDataField0x1CPacked(GetActor(245), 10);
    SetActorExtraDataField0x1CPacked(GetActor(246), 10);
    SetActorExtraDataField0x1CPacked(GetActor(247), 10);
    SetActorExtraDataField0x1CPacked(GetActor(248), 10);
    SetActorExtraDataField0x1CPacked(GetActor(249), 10);
    SetActorExtraDataField0x1CPacked(GetActor(250), 10);
    SetActorExtraDataField0x1CPacked(GetActor(251), 10);
    SetActorExtraDataField0x1CPacked(GetActor(252), 50);
    SetActorExtraDataField0x1CPacked(GetActor(268), 50);
    SetActorExtraDataField0x1CPacked(GetActor(269), 50);
    SetActorExtraDataField0x1CPacked(GetActor(270), 50);
    SetActorExtraDataField0x1CPacked(GetActor(271), 50);
    SetActorExtraDataField0x1CPacked(GetActor(272), 50);
    SetActorExtraDataField0x1CPacked(GetActor(273), 50);
    SetActorExtraDataField0x1CPacked(GetActor(274), 50);
    SetActorExtraDataField0x1CPacked(GetActor(275), 50);
    SetActorExtraDataField0x1CPacked(GetActor(276), 50);
    SetActorExtraDataField0x1CPacked(GetActor(277), 50);
    SetActorExtraDataField0x1CPacked(GetActor(278), 50);
    SetActorExtraDataField0x1CPacked(GetActor(279), 50);
    SetActorExtraDataField0x1CPacked(GetActor(280), 50);
    SetActorExtraDataField0x1CPacked(GetActor(281), 50);
    SetActorExtraDataField0x1CPacked(GetActor(282), 50);
    SetActorExtraDataField0x1CPacked(GetActor(283), 50);
    SetActorExtraDataField0x1CPacked(GetActor(284), 50);
    SetActorExtraDataField0x1CPacked(GetActor(285), 50);
    SetActorExtraDataField0x1CPacked(GetActor(286), 50);
    local_4 = InitActorCode3B(GetActor(93), 2.0f, 175, 69);
    sub_00DD3(GetActor(93));
    AddCannonPart(local_4, GetActor(75), 6.0f);
    AddCannonPart(local_4, GetActor(76), 7.0f);
    AddCannonPart(local_4, GetActor(77), 8.0f);
    AddCannonPart(local_4, GetActor(100), 9.0f);
    AddCannonPart(local_4, GetActor(101), 10.0f);
    AddCannonPart(local_4, GetActor(102), 11.0f);
    AddCannonPart(local_4, GetActor(103), 12.0f);
    AddCannonPart(local_4, GetActor(104), 13.0f);
    AddCannonPart(local_4, GetActor(105), 14.0f);
    AddCannonPart(local_4, GetActor(106), 15.0f);
    AddCannonPart(local_4, GetActor(107), 16.0f);
    local_4 = InitActorCode3B(GetActor(94), 2.0f, 46, 60);
    sub_00DD3(GetActor(94));
    AddCannonPart(local_4, GetActor(78), 4.0f);
    AddCannonPart(local_4, GetActor(79), 5.5f);
    AddCannonPart(local_4, GetActor(80), 7.0f);
    AddCannonPart(local_4, GetActor(108), 8.5f);
    AddCannonPart(local_4, GetActor(109), 10.0f);
    AddCannonPart(local_4, GetActor(110), 11.5f);
    AddCannonPart(local_4, GetActor(111), 13.0f);
    AddCannonPart(local_4, GetActor(112), 14.5f);
    AddCannonPart(local_4, GetActor(113), 16.0f);
    AddCannonPart(local_4, GetActor(114), 17.5f);
    AddCannonPart(local_4, GetActor(115), 19.0f);
    local_4 = InitActorCode3B(GetActor(95), 2.0f, 260, 60);
    sub_00DD3(GetActor(95));
    AddCannonPart(local_4, GetActor(81), 6.5f);
    AddCannonPart(local_4, GetActor(82), 7.5f);
    AddCannonPart(local_4, GetActor(83), 8.5f);
    AddCannonPart(local_4, GetActor(116), 9.5f);
    AddCannonPart(local_4, GetActor(117), 10.5f);
    AddCannonPart(local_4, GetActor(118), 11.5f);
    AddCannonPart(local_4, GetActor(119), 12.5f);
    AddCannonPart(local_4, GetActor(120), 13.5f);
    AddCannonPart(local_4, GetActor(121), 14.5f);
    AddCannonPart(local_4, GetActor(122), 15.5f);
    AddCannonPart(local_4, GetActor(123), 16.5f);
    local_4 = InitActorCode3B(GetActor(96), 2.0f, 326, 47);
    sub_00DD3(GetActor(96));
    AddCannonPart(local_4, GetActor(84), 13.0f);
    AddCannonPart(local_4, GetActor(85), 14.0f);
    AddCannonPart(local_4, GetActor(86), 15.0f);
    AddCannonPart(local_4, GetActor(124), 16.0f);
    AddCannonPart(local_4, GetActor(125), 17.0f);
    AddCannonPart(local_4, GetActor(126), 18.0f);
    AddCannonPart(local_4, GetActor(127), 19.0f);
    AddCannonPart(local_4, GetActor(128), 20.0f);
    AddCannonPart(local_4, GetActor(129), 21.0f);
    AddCannonPart(local_4, GetActor(130), 22.0f);
    AddCannonPart(local_4, GetActor(131), 23.0f);
    local_4 = InitActorCode3B(GetActor(97), 2.0f, 2, 60);
    sub_00DD3(GetActor(97));
    AddCannonPart(local_4, GetActor(87), 9.0f);
    AddCannonPart(local_4, GetActor(88), 10.0f);
    AddCannonPart(local_4, GetActor(89), 11.0f);
    AddCannonPart(local_4, GetActor(132), 12.0f);
    AddCannonPart(local_4, GetActor(133), 13.0f);
    AddCannonPart(local_4, GetActor(134), 14.0f);
    AddCannonPart(local_4, GetActor(135), 15.0f);
    AddCannonPart(local_4, GetActor(136), 16.0f);
    AddCannonPart(local_4, GetActor(137), 17.0f);
    AddCannonPart(local_4, GetActor(138), 18.0f);
    AddCannonPart(local_4, GetActor(139), 19.0f);
    local_4 = InitActorCode3B(GetActor(98), 2.0f, 193, 72);
    sub_00DD3(GetActor(98));
    AddCannonPart(local_4, GetActor(90), 3.0f);
    AddCannonPart(local_4, GetActor(91), 4.1f);
    AddCannonPart(local_4, GetActor(92), 5.2f);
    AddCannonPart(local_4, GetActor(140), 6.3f);
    AddCannonPart(local_4, GetActor(141), 7.4f);
    AddCannonPart(local_4, GetActor(142), 8.5f);
    AddCannonPart(local_4, GetActor(143), 9.6f);
    AddCannonPart(local_4, GetActor(144), 10.7f);
    AddCannonPart(local_4, GetActor(145), 11.8f);
    AddCannonPart(local_4, GetActor(146), 12.9f);
    AddCannonPart(local_4, GetActor(147), 14.0f);
    local_4 = InitActorCode3B(GetActor(154), 2.0f, 225, 60);
    sub_00DD3(GetActor(154));
    AddCannonPart(local_4, GetActor(157), 4.0f);
    AddCannonPart(local_4, GetActor(158), 5.5f);
    AddCannonPart(local_4, GetActor(159), 7.0f);
    AddCannonPart(local_4, GetActor(160), 8.5f);
    AddCannonPart(local_4, GetActor(161), 10.0f);
    AddCannonPart(local_4, GetActor(162), 11.5f);
    AddCannonPart(local_4, GetActor(163), 13.0f);
    AddCannonPart(local_4, GetActor(164), 14.5f);
    AddCannonPart(local_4, GetActor(165), 16.0f);
    AddCannonPart(local_4, GetActor(166), 17.5f);
    AddCannonPart(local_4, GetActor(167), 19.0f);
    local_4 = InitActorCode3B(GetActor(155), 2.0f, 165, 88);
    sub_00DD3(GetActor(155));
    AddCannonPart(local_4, GetActor(168), 0.5f);
    AddCannonPart(local_4, GetActor(169), 1.5f);
    AddCannonPart(local_4, GetActor(170), 2.5f);
    AddCannonPart(local_4, GetActor(171), 3.5f);
    AddCannonPart(local_4, GetActor(172), 4.5f);
    AddCannonPart(local_4, GetActor(173), 5.5f);
    AddCannonPart(local_4, GetActor(174), 6.5f);
    AddCannonPart(local_4, GetActor(175), 7.5f);
    AddCannonPart(local_4, GetActor(176), 8.5f);
    AddCannonPart(local_4, GetActor(177), 9.5f);
    AddCannonPart(local_4, GetActor(178), 10.5f);
    local_4 = InitActorCode3B(GetActor(156), 2.0f, 309, 85);
    sub_00DD3(GetActor(156));
    AddCannonPart(local_4, GetActor(179), 1.0f);
    AddCannonPart(local_4, GetActor(180), 2.1f);
    AddCannonPart(local_4, GetActor(181), 3.2f);
    AddCannonPart(local_4, GetActor(182), 4.6f);
    AddCannonPart(local_4, GetActor(183), 5.9f);
    AddCannonPart(local_4, GetActor(184), 7.1f);
    AddCannonPart(local_4, GetActor(185), 8.3f);
    AddCannonPart(local_4, GetActor(186), 9.5f);
    AddCannonPart(local_4, GetActor(187), 10.7f);
    AddCannonPart(local_4, GetActor(188), 12.0f);
    AddCannonPart(local_4, GetActor(189), 13.2f);
    local_4 = InitActorCode3B(GetActor(241), 2.0f, 36, 60);
    sub_00DD3(GetActor(241));
    AddCannonPart(local_4, GetActor(242), 4.0f);
    AddCannonPart(local_4, GetActor(243), 5.5f);
    AddCannonPart(local_4, GetActor(244), 7.0f);
    AddCannonPart(local_4, GetActor(245), 8.5f);
    AddCannonPart(local_4, GetActor(246), 10.0f);
    AddCannonPart(local_4, GetActor(247), 11.5f);
    AddCannonPart(local_4, GetActor(248), 13.0f);
    AddCannonPart(local_4, GetActor(249), 14.5f);
    AddCannonPart(local_4, GetActor(250), 16.0f);
    AddCannonPart(local_4, GetActor(251), 17.5f);
    AddCannonPart(local_4, GetActor(252), 19.0f);
    SetBitFlagOnIndirectPtr1(GetActor(253), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(254), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(255), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(256), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(257), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(258), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(259), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(260), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(261), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(262), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(263), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(264), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(287), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(288), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(289), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(290), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(291), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(292), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(293), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(294), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(295), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(296), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(464), 8192);
    SetActorExtraDataField0x1CPacked(GetActor(265), 100);
    SetActorExtraDataField0x1CPacked(GetActor(266), 100);
    SetActorExtraDataField0x1CPacked(GetActor(267), 100);
    SetBitFlagOnIndirectPtr1(GetActor(265), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(266), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(267), 64 | 0x20000000);
    local_5 = GetLevelDataValue(10, 0);
    local_6 = GetLevelDataValue(9, 0);
    if (local_5 == 1 && local_6 == 2 || local_5 == 2 && local_6 == 1) {
        ClearBitFlagOnIndirectPtr1(GetActor(267), 64 | 0x20000000);
    } else if (local_5 == 1 && local_6 == 3 || local_5 == 3 && local_6 == 1) {
        ClearBitFlagOnIndirectPtr1(GetActor(266), 64 | 0x20000000);
    } else if (local_5 == 2 && local_6 == 3 || local_5 == 3 && local_6 == 2) {
        ClearBitFlagOnIndirectPtr1(GetActor(265), 64 | 0x20000000);
    }
    SetBitFlagOnIndirectPtr1(GetActor(340), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(341), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(342), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(343), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(344), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(345), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(346), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(347), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(348), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(349), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(350), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(437), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(461), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(462), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(463), 8192);
    ForwardSpawnParams1(GetActor(318), GetActor(329), 27598, 56.0f, 66.0f);
    ForwardSpawnParams1(GetActor(319), GetActor(330), 27598, 56.0f, 37.0f);
    ForwardSpawnParams1(GetActor(320), GetActor(331), 27598, 46.0f, 44.0f);
    ForwardSpawnParams1(GetActor(321), GetActor(332), 27598, 37.5f, 31.5f);
    ForwardSpawnParams1(GetActor(322), GetActor(333), 27598, 38.0f, 70.0f);
    ForwardSpawnParams1(GetActor(323), GetActor(334), 27598, 28.0f, 67.0f);
    ForwardSpawnParams1(GetActor(324), GetActor(335), 27598, 27.0f, 66.0f);
    ForwardSpawnParams1(GetActor(325), GetActor(336), 27598, 18.0f, 39.0f);
    ForwardSpawnParams1(GetActor(326), GetActor(337), 27598, 14.0f, 29.0f);
    ForwardSpawnParams1(GetActor(327), GetActor(338), 27598, 12.0f, 20.0f);
    ForwardSpawnParams1(GetActor(328), GetActor(339), 27598, 11.5f, 9.5f);
    ForwardSpawnParams1(GetActor(435), GetActor(436), 27598, 20.0f, 81.0f);
    ForwardSpawnParams1(GetActor(455), GetActor(458), 27598, 72.0f, 73.0f);
    ForwardSpawnParams1(GetActor(456), GetActor(459), 27598, 14.0f, 50.0f);
    ForwardSpawnParams1(GetActor(457), GetActor(460), 27598, 38.0f, 8.5f);
    sub_011D4(407);
    sub_011D4(408);
    sub_011D4(409);
    sub_011D4(410);
    sub_011D4(411);
    sub_011D4(412);
    sub_011D4(413);
    sub_011D4(414);
    sub_011D4(415);
    sub_011D4(416);
    sub_011D4(417);
    sub_011D4(418);
    sub_011D4(419);
    sub_011D4(420);
    sub_011D4(421);
    sub_011D4(422);
    sub_011D4(423);
    sub_011D4(424);
    sub_011D4(425);
    sub_011D4(426);
    sub_011D4(427);
    sub_011D4(428);
    sub_011D4(429);
    sub_011D4(430);
    sub_011D4(431);
    sub_011D4(432);
    sub_011D4(433);
    sub_011D4(454);
    end;
}

sub_08F51() {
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

sub_08FB7(arg0) {
    var local_2, local_3, local_4;
    if (arg0 >= 0) {
        DispatchLevelDataField(24, arg0);
        local_2 = ForwardLevelDataParams3(arg0, 0);
        local_3 = ForwardLevelDataParams3(arg0, 1);
        local_4 = ForwardLevelDataParams3(arg0, 2);
        ForwardVec3(local_2, local_3, local_4);
        sub_09622();
    } else {
        ForwardVec3FromLevelData();
        DispatchLevelDataField(24, -1);
        sub_09B5A();
    }
    DispatchLevelDataField(20, 0);
    return;
}

sub_09022(arg0) {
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

sub_09075(arg0) {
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

sub_0913F(arg0) {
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

sub_09189(arg0) {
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
                if (!(!sub_09022(local_7))) {
                    local_6 = DispatchLevelDataField(9, 0);
                    if (local_5 >= local_6 && sub_09552()) {
                        local_7 = sub_0913F(local_6) + sub_09075(local_7);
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

sub_09400(arg0) {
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

sub_094CC() {
    var local_2, local_3, local_4;
    local_3 = DispatchLevelDataField(18, 0);
    local_4 = DispatchLevelDataField(15, 0);
    if (local_3 > local_4) {
        if (ForwardFloatMul(local_4, 0.5f) > DispatchLevelDataField(12, 0)) {
            sub_09B5A();
            g[4101] = DispatchLevelDataField(12, 0);
            if (ForwardFloatMul(local_4, 0.5f) < g[4101]) {
                if (sub_09622()) {
                    return 1;
                }
            }
        } else {
            local_2 = sub_09622();
        }
    } else {
        local_2 = 0;
    }
    return local_2;
}

sub_09552() {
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
        sub_09993();
        local_3 = sub_0983E();
    }
    DispatchLevelDataField(4, local_5);
    DispatchLevelDataField(5, local_6);
    local_2 = local_3;
    return local_2;
}

sub_09622() {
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
        sub_09993();
        sub_096B9();
        sub_09A54();
        CloseEventMessageWidget();
    }
    CloseEventMessageWidget();
    return;
}

sub_096B9() {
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
        sub_0996B(g[4101]);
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
            sub_09AE4();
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

sub_0996B(arg0) {
    var local_2;
    local_2 = DispatchLevelDataField(0, 0);
    if (fabsf(local_2) >= 0.5f) {
        DispatchLevelDataField(6, local_2);
    }
    return;
}

sub_09993() {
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

sub_09A54() {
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

sub_09AE4() {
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
            goto L09B4E;
        }
        if (local_2 < g[4097]) {
            goto L09B4E;
        }
        local_3 += 1;
    } while (local_3 < 30);
    local_5 = local_6;
L09B4E:
    DispatchLevelDataField(4, local_5);
    return;
}

sub_09B5A() {
    var local_2, local_3, local_4, local_5;
    g[4097] = DispatchLevelDataField(9, 0);
    g[4101] = DispatchLevelDataField(12, 0);
    local_2 = g[4101];
    local_4 = DispatchLevelDataField(1, 0);
    do {
        local_3 = local_2;
        local_5 = local_4;
        local_4 = DispatchLevelDataField(7, -1.0f);
        sub_0996B(local_2);
        DispatchLevelDataField(21, 0);
        local_2 = DispatchLevelDataField(12, 0);
    } while (local_2 > local_3 && local_2 < g[4097]);
    DispatchLevelDataField(4, local_5);
    return;
}

event_49(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1011;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_094CC()) {
            local_2 = sub_09189(10.0f);
        }
        break;
    case 1:
        if (!sub_094CC()) {
            local_2 = sub_09189(10.0f);
        }
        break;
    case 2:
        if (!sub_094CC()) {
            local_2 = sub_09189(10.0f);
        }
        break;
    case 3:
        if (!sub_094CC()) {
            local_2 = sub_09189(10.0f);
        }
        break;
    case 4:
        if (!sub_094CC()) {
            local_2 = sub_09189(10.0f);
        }
        break;
    case 5:
        if (!sub_094CC()) {
            local_2 = sub_09189(10.0f);
        }
        break;
    case 6:
        if (!sub_094CC()) {
            local_2 = sub_09400(10.0f);
        }
        break;
    case 7:
        if (!sub_094CC()) {
            local_2 = sub_09400(10.0f);
        }
        break;
    }
    sub_08FB7(1 | HI);
    end;
}

event_50(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1011;
    g[4108] = 18.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_094CC()) {
            local_2 = sub_09189(10.0f);
        }
        break;
    case 1:
        if (!sub_094CC()) {
            local_2 = sub_09189(10.0f);
        }
        break;
    case 2:
        if (!sub_094CC()) {
            local_2 = sub_09189(10.0f);
        }
        break;
    case 3:
        if (!sub_094CC()) {
            local_2 = sub_09189(10.0f);
        }
        break;
    case 4:
        if (!sub_094CC()) {
            local_2 = sub_09189(10.0f);
        }
        break;
    case 5:
        if (!sub_094CC()) {
            local_2 = sub_09189(10.0f);
        }
        break;
    case 6:
        if (!sub_094CC()) {
            local_2 = sub_09400(10.0f);
        }
        break;
    case 7:
        if (!sub_094CC()) {
            local_2 = sub_09400(10.0f);
        }
        break;
    }
    sub_08FB7(1 | HI);
    end;
}

event_51(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1029;
    g[4107] = 0;
    g[4108] = 0;
    sub_08F51();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_09189(90.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_09189(30.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_09189(30.0f);
        break;
    case 3:
        if (!sub_094CC()) {
            local_2 = sub_09189(20.0f);
        }
        break;
    case 4:
        if (!sub_094CC()) {
            local_2 = sub_09189(20.0f);
        }
        break;
    case 5:
        if (!sub_094CC()) {
            local_2 = sub_09189(20.0f);
        }
        break;
    case 6:
        if (!sub_094CC()) {
            local_2 = sub_09189(20.0f);
        }
        break;
    case 7:
        if (!sub_094CC()) {
            local_2 = sub_09189(15.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08FB7(local_2);
    end;
}

event_52(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 90);
    DispatchLevelDataField(30, ForwardFloatAdd(0.95f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.04f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 1013;
    g[4104] = 1000;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1005;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_09189(180.0f);
        break;
    case 1:
        local_2 = sub_09189(90.0f);
        break;
    case 2:
        local_2 = sub_09189(45.0f);
        break;
    case 3:
        if (!sub_094CC()) {
            local_2 = sub_09189(45.0f);
        }
        break;
    case 4:
        if (!sub_094CC()) {
            local_2 = sub_09189(45.0f);
        }
        break;
    case 5:
        if (!sub_094CC()) {
            local_2 = sub_09189(40.0f);
        }
        break;
    case 6:
        if (!sub_094CC()) {
            local_2 = sub_09189(30.0f);
        }
        break;
    case 7:
        if (!sub_094CC()) {
            local_2 = sub_09189(30.0f);
        }
        break;
    }
    sub_08FB7(local_2);
    end;
}

event_53(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 90);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1013;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 0;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_09189(180.0f);
        break;
    case 1:
        local_2 = sub_09189(180.0f);
        break;
    case 2:
        local_2 = sub_09189(180.0f);
        break;
    case 3:
        if (!sub_094CC()) {
            local_2 = sub_09400(20.0f);
        }
        break;
    case 4:
        if (!sub_094CC()) {
            local_2 = sub_09400(10.0f);
        }
        break;
    case 5:
        if (!sub_094CC()) {
            local_2 = sub_09400(10.0f);
        }
        break;
    case 6:
        if (!sub_094CC()) {
            local_2 = sub_09400(10.0f);
        }
        break;
    case 7:
        if (!sub_094CC()) {
            local_2 = sub_09400(180.0f);
        }
        break;
    }
    sub_08FB7(local_2);
    end;
}

event_54(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 90);
    DispatchLevelDataField(30, ForwardFloatAdd(0.95f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.04f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1013;
    g[4103] = 1000;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1029;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_09189(90.0f);
        break;
    case 1:
        local_2 = sub_09189(45.0f);
        break;
    case 2:
        local_2 = sub_09189(45.0f);
        break;
    case 3:
        if (!sub_094CC()) {
            local_2 = sub_09189(45.0f);
        }
        break;
    case 4:
        if (!sub_094CC()) {
            local_2 = sub_09189(45.0f);
        }
        break;
    case 5:
        if (!sub_094CC()) {
            local_2 = sub_09189(45.0f);
        }
        break;
    case 6:
        if (!sub_094CC()) {
            local_2 = sub_09189(45.0f);
        }
        break;
    case 7:
        if (!sub_094CC()) {
            local_2 = sub_09189(45.0f);
        }
        break;
    }
    sub_08FB7(local_2);
    end;
}

event_55(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1013;
    g[4103] = 1013;
    g[4104] = 1000;
    g[4105] = 1029;
    g[4106] = 0;
    g[4107] = 0;
    g[4108] = 0;
    sub_08F51();
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_09189(180.0f);
        break;
    case 1:
        local_2 = sub_09189(90.0f);
        break;
    case 2:
        local_2 = sub_09189(60.0f);
        break;
    case 3:
        if (!sub_094CC()) {
            local_2 = sub_09189(45.0f);
        }
        break;
    case 4:
        if (!sub_094CC()) {
            local_2 = sub_09189(20.0f);
        }
        break;
    case 5:
        if (!sub_094CC()) {
            local_2 = sub_09189(15.0f);
        }
        break;
    case 6:
        if (!sub_094CC()) {
            local_2 = sub_09189(15.0f);
        }
        break;
    case 7:
        if (!sub_094CC()) {
            local_2 = sub_09189(15.0f);
        }
        break;
    }
    sub_08FB7(local_2);
    end;
}

event_56(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 90);
    DispatchLevelDataField(30, ForwardFloatAdd(0.95f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.04f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 1000;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1029;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 20.0f;
        local_2 = sub_09189(240.0f);
        break;
    case 1:
        local_2 = sub_09189(45.0f);
        break;
    case 2:
        local_2 = sub_09189(45.0f);
        break;
    case 3:
        if (!sub_094CC()) {
            local_2 = sub_09189(45.0f);
        }
        break;
    case 4:
        if (!sub_094CC()) {
            local_2 = sub_09189(45.0f);
        }
        break;
    case 5:
        if (!sub_094CC()) {
            local_2 = sub_09189(45.0f);
        }
        break;
    case 6:
        if (!sub_094CC()) {
            local_2 = sub_09189(45.0f);
        }
        break;
    case 7:
        if (!sub_094CC()) {
            local_2 = sub_09189(45.0f);
        }
        break;
    }
    sub_08FB7(local_2);
    end;
}

event_57(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 85);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1029;
    g[4107] = 0;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_09189(90.0f);
        break;
    case 1:
        local_2 = sub_09189(180.0f);
        break;
    case 2:
        if (!sub_094CC()) {
            local_2 = sub_09189(30.0f);
        }
        break;
    case 3:
        if (!sub_094CC()) {
            local_2 = sub_09189(20.0f);
        }
        break;
    case 4:
        if (!sub_094CC()) {
            local_2 = sub_09189(20.0f);
        }
        break;
    case 5:
        if (!sub_094CC()) {
            local_2 = sub_09189(20.0f);
        }
        break;
    case 6:
        if (!sub_094CC()) {
            local_2 = sub_09189(20.0f);
        }
        break;
    case 7:
        if (!sub_094CC()) {
            local_2 = sub_09189(20.0f);
        }
        break;
    }
    sub_08FB7(local_2);
    end;
}

event_58(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 1029;
    g[4104] = 1000;
    g[4105] = 0;
    g[4106] = 1012;
    g[4107] = 1013;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_09189(30.0f);
        break;
    case 1:
        local_2 = sub_09189(90.0f);
        break;
    case 2:
        local_2 = sub_09189(45.0f);
        break;
    case 3:
        if (!sub_094CC()) {
            local_2 = sub_09400(20.0f);
        }
        break;
    case 4:
        if (!sub_094CC()) {
            local_2 = sub_09400(10.0f);
        }
        break;
    case 5:
        if (!sub_094CC()) {
            local_2 = sub_09400(10.0f);
        }
        break;
    case 6:
        if (!sub_094CC()) {
            local_2 = sub_09400(10.0f);
        }
        break;
    case 7:
        if (!sub_094CC()) {
            local_2 = sub_09400(180.0f);
        }
        break;
    }
    sub_08FB7(local_2);
    end;
}

event_59(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1007;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1013;
    g[4107] = 1000;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_09189(180.0f);
        break;
    case 1:
        local_2 = sub_09189(45.0f);
        break;
    case 2:
        local_2 = sub_09189(45.0f);
        break;
    case 3:
        if (!sub_094CC()) {
            local_2 = sub_09189(45.0f);
        }
        break;
    case 4:
        if (!sub_094CC()) {
            local_2 = sub_09189(30.0f);
        }
        break;
    case 5:
        if (!sub_094CC()) {
            local_2 = sub_09189(15.0f);
        }
        break;
    case 6:
        if (!sub_094CC()) {
            local_2 = sub_09189(15.0f);
        }
        break;
    case 7:
        if (!sub_094CC()) {
            local_2 = sub_09189(10.0f);
        }
        break;
    }
    sub_08FB7(local_2);
    end;
}

event_60(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1013;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 0;
    g[4107] = 0;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_09189(180.0f);
        break;
    case 1:
        local_2 = sub_09189(180.0f);
        break;
    case 2:
        local_2 = sub_09189(180.0f);
        break;
    case 3:
        if (!sub_094CC()) {
            local_2 = sub_09400(20.0f);
        }
        break;
    case 4:
        if (!sub_094CC()) {
            local_2 = sub_09400(10.0f);
        }
        break;
    case 5:
        if (!sub_094CC()) {
            local_2 = sub_09400(10.0f);
        }
        break;
    case 6:
        if (!sub_094CC()) {
            local_2 = sub_09400(10.0f);
        }
        break;
    case 7:
        if (!sub_094CC()) {
            local_2 = sub_09400(180.0f);
        }
        break;
    }
    sub_08FB7(local_2);
    end;
}

event_61(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1004;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1013;
    g[4107] = 1031;
    g[4108] = 10.0f;
    sub_08F51();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_09189(180.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_09189(60.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_09189(60.0f);
        break;
    case 3:
        g[4108] = 0;
        local_2 = sub_09189(30.0f);
        break;
    case 4:
        if (!sub_094CC()) {
            local_2 = sub_09189(30.0f);
        }
        break;
    case 5:
        if (!sub_094CC()) {
            local_2 = sub_09189(20.0f);
        }
        break;
    case 6:
        if (!sub_094CC()) {
            local_2 = sub_09189(20.0f);
        }
        break;
    case 7:
        if (!sub_094CC()) {
            local_2 = sub_09189(20.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08FB7(local_2);
    end;
}

event_62(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 1013;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1006;
    g[4107] = 1029;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_09189(60.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_09189(90.0f);
        break;
    case 2:
        local_2 = sub_09189(180.0f);
        break;
    case 3:
        if (!sub_094CC()) {
            local_2 = sub_09400(20.0f);
        }
        break;
    case 4:
        if (!sub_094CC()) {
            local_2 = sub_09400(10.0f);
        }
        break;
    case 5:
        if (!sub_094CC()) {
            local_2 = sub_09400(10.0f);
        }
        break;
    case 6:
        if (!sub_094CC()) {
            local_2 = sub_09400(10.0f);
        }
        break;
    case 7:
        if (!sub_094CC()) {
            local_2 = sub_09400(180.0f);
        }
        break;
    }
    sub_08FB7(local_2);
    end;
}

event_63(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 90);
    DispatchLevelDataField(30, ForwardFloatAdd(0.95f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.04f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1009;
    g[4103] = 1013;
    g[4104] = 1000;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1029;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_09189(90.0f);
        break;
    case 1:
        local_2 = sub_09189(180.0f);
        break;
    case 2:
        local_2 = sub_09189(20.0f);
        break;
    case 3:
        if (!sub_094CC()) {
            local_2 = sub_09189(45.0f);
        }
        break;
    case 4:
        if (!sub_094CC()) {
            local_2 = sub_09189(45.0f);
        }
        break;
    case 5:
        if (!sub_094CC()) {
            local_2 = sub_09189(45.0f);
        }
        break;
    case 6:
        if (!sub_094CC()) {
            local_2 = sub_09189(45.0f);
        }
        break;
    case 7:
        if (!sub_094CC()) {
            local_2 = sub_09189(45.0f);
        }
        break;
    }
    sub_08FB7(local_2);
    end;
}

event_64(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1013;
    g[4103] = 1000;
    g[4104] = 1029;
    g[4105] = 0;
    g[4106] = 0;
    g[4107] = 0;
    g[4108] = 0;
    sub_08F51();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_09189(180.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_09189(180.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_09189(90.0f);
        break;
    case 3:
        g[4108] = 0;
        local_2 = sub_09189(60.0f);
        break;
    case 4:
        if (!sub_094CC()) {
            local_2 = sub_09189(40.0f);
        }
        break;
    case 5:
        if (!sub_094CC()) {
            local_2 = sub_09189(30.0f);
        }
        break;
    case 6:
        if (!sub_094CC()) {
            local_2 = sub_09189(10.0f);
        }
        break;
    case 7:
        if (!sub_094CC()) {
            local_2 = sub_09189(10.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08FB7(local_2);
    end;
}

event_65(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 1000;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1013;
    g[4107] = 1006;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_09189(90.0f);
        break;
    case 1:
        local_2 = sub_09189(90.0f);
        break;
    case 2:
        local_2 = sub_09189(60.0f);
        break;
    case 3:
        local_2 = sub_09400(45.0f);
        break;
    case 4:
        local_2 = sub_09400(30.0f);
        break;
    case 5:
        local_2 = sub_09400(30.0f);
        break;
    case 6:
        local_2 = sub_09400(30.0f);
        break;
    case 7:
        local_2 = sub_09400(30.0f);
        break;
    }
    sub_08FB7(local_2);
    end;
}

event_66(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 90);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1029;
    g[4107] = 0;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_09189(45.0f);
        break;
    case 1:
        local_2 = sub_09189(45.0f);
        break;
    case 2:
        local_2 = sub_09189(45.0f);
        break;
    case 3:
        if (!sub_094CC()) {
            local_2 = sub_09189(30.0f);
        }
        break;
    case 4:
        if (!sub_094CC()) {
            local_2 = sub_09189(30.0f);
        }
        break;
    case 5:
        if (!sub_094CC()) {
            local_2 = sub_09189(30.0f);
        }
        break;
    case 6:
        if (!sub_094CC()) {
            local_2 = sub_09189(30.0f);
        }
        break;
    case 7:
        if (!sub_094CC()) {
            local_2 = sub_09189(30.0f);
        }
        break;
    }
    sub_08FB7(local_2);
    end;
}

event_67(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1013;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1027;
    g[4107] = 0;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_09189(180.0f);
        break;
    case 1:
        local_2 = sub_09189(180.0f);
        break;
    case 2:
        local_2 = sub_09189(180.0f);
        break;
    case 3:
        if (!sub_094CC()) {
            local_2 = sub_09400(20.0f);
        }
        break;
    case 4:
        if (!sub_094CC()) {
            local_2 = sub_09400(10.0f);
        }
        break;
    case 5:
        if (!sub_094CC()) {
            local_2 = sub_09400(10.0f);
        }
        break;
    case 6:
        if (!sub_094CC()) {
            local_2 = sub_09400(10.0f);
        }
        break;
    case 7:
        if (!sub_094CC()) {
            local_2 = sub_09400(180.0f);
        }
        break;
    }
    sub_08FB7(local_2);
    end;
}

sub_0B541() {
    var local_2, local_3, local_4, local_5, local_6, local_7;
    local_4 = GetLevelDataValue(14, 0);
    local_6 = GetLevelDataValue(10, 0);
    local_7 = GetLevelDataValue(9, 0);
    if (local_7 == 1 && local_6 == 2) {
        g[4112] = 69;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
                switch (local_3) {
                case 0:
                    local_5 = 40962;
                    break;
                case 1:
                    local_5 = 40962;
                    break;
                case 2:
                    local_5 = 41646;
                    break;
                case 3:
                    local_5 = 41646;
                    break;
                case 4:
                    local_5 = 40962;
                    break;
                case 5:
                    local_5 = 40589;
                    break;
                case 6:
                    local_5 = 41646;
                    break;
                case 7:
                    local_5 = 41646;
                    break;
                case 8:
                    local_5 = 40589;
                    break;
                case 9:
                    local_5 = 41646;
                    break;
                case 10:
                    local_5 = 40962;
                    break;
                case 11:
                    local_5 = 41646;
                    break;
                case 12:
                    local_5 = 40589;
                    break;
                case 13:
                    local_5 = 40589;
                    break;
                case 14:
                    local_5 = 41646;
                    break;
                case 15:
                    local_5 = 40962;
                    break;
                case 16:
                    local_5 = 40589;
                    break;
                case 17:
                    local_5 = 40589;
                    break;
                case 18:
                    local_5 = 40962;
                    break;
                case 19:
                    local_5 = 41646;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 1 && local_6 == 3) {
        g[4112] = 70;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
                switch (local_3) {
                case 0:
                    local_5 = 41646;
                    break;
                case 1:
                    local_5 = 43010;
                    break;
                case 2:
                    local_5 = 41646;
                    break;
                case 3:
                    local_5 = 42328;
                    break;
                case 4:
                    local_5 = 41646;
                    break;
                case 5:
                    local_5 = 42666;
                    break;
                case 6:
                    local_5 = 42666;
                    break;
                case 7:
                    local_5 = 41646;
                    break;
                case 8:
                    local_5 = 41646;
                    break;
                case 9:
                    local_5 = 43010;
                    break;
                case 10:
                    local_5 = 41646;
                    break;
                case 11:
                    local_5 = 41646;
                    break;
                case 12:
                    local_5 = 42666;
                    break;
                case 13:
                    local_5 = 41646;
                    break;
                case 14:
                    local_5 = 42666;
                    break;
                case 15:
                    local_5 = 41646;
                    break;
                case 16:
                    local_5 = 42666;
                    break;
                case 17:
                    local_5 = 42328;
                    break;
                case 18:
                    local_5 = 42666;
                    break;
                case 19:
                    local_5 = 41646;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 2 && local_6 == 1) {
        g[4112] = 71;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
                switch (local_3) {
                case 0:
                    local_5 = 40962;
                    break;
                case 1:
                    local_5 = 40962;
                    break;
                case 2:
                    local_5 = 41646;
                    break;
                case 3:
                    local_5 = 41646;
                    break;
                case 4:
                    local_5 = 43343;
                    break;
                case 5:
                    local_5 = 43343;
                    break;
                case 6:
                    local_5 = 40962;
                    break;
                case 7:
                    local_5 = 40962;
                    break;
                case 8:
                    local_5 = 41646;
                    break;
                case 9:
                    local_5 = 41646;
                    break;
                case 10:
                    local_5 = 43343;
                    break;
                case 11:
                    local_5 = 43343;
                    break;
                case 12:
                    local_5 = 40962;
                    break;
                case 13:
                    local_5 = 41646;
                    break;
                case 14:
                    local_5 = 43343;
                    break;
                case 15:
                    local_5 = 40962;
                    break;
                case 16:
                    local_5 = 43343;
                    break;
                case 17:
                    local_5 = 41646;
                    break;
                case 18:
                    local_5 = 40962;
                    break;
                case 19:
                    local_5 = 41646;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 2 && local_6 == 3) {
        g[4112] = 72;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
                switch (local_3) {
                case 0:
                    local_5 = 44007;
                    break;
                case 1:
                    local_5 = 44374;
                    break;
                case 2:
                    local_5 = 44712;
                    break;
                case 3:
                    local_5 = 44712;
                    break;
                case 4:
                    local_5 = 44374;
                    break;
                case 5:
                    local_5 = 44007;
                    break;
                case 6:
                    local_5 = 44712;
                    break;
                case 7:
                    local_5 = 44712;
                    break;
                case 8:
                    local_5 = 44712;
                    break;
                case 9:
                    local_5 = 44007;
                    break;
                case 10:
                    local_5 = 44374;
                    break;
                case 11:
                    local_5 = 44712;
                    break;
                case 12:
                    local_5 = 44712;
                    break;
                case 13:
                    local_5 = 44712;
                    break;
                case 14:
                    local_5 = 44374;
                    break;
                case 15:
                    local_5 = 44712;
                    break;
                case 16:
                    local_5 = 44374;
                    break;
                case 17:
                    local_5 = 44374;
                    break;
                case 18:
                    local_5 = 44007;
                    break;
                case 19:
                    local_5 = 41314;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 3 && local_6 == 1) {
        g[4112] = 73;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
                switch (local_3) {
                case 0:
                    local_5 = 40962;
                    break;
                case 1:
                    local_5 = 45435;
                    break;
                case 2:
                    local_5 = 41646;
                    break;
                case 3:
                    local_5 = 41646;
                    break;
                case 4:
                    local_5 = 40962;
                    break;
                case 5:
                    local_5 = 40962;
                    break;
                case 6:
                    local_5 = 41646;
                    break;
                case 7:
                    local_5 = 41646;
                    break;
                case 8:
                    local_5 = 40962;
                    break;
                case 9:
                    local_5 = 45435;
                    break;
                case 10:
                    local_5 = 41646;
                    break;
                case 11:
                    local_5 = 41646;
                    break;
                case 12:
                    local_5 = 40962;
                    break;
                case 13:
                    local_5 = 41646;
                    break;
                case 14:
                    local_5 = 40962;
                    break;
                case 15:
                    local_5 = 45435;
                    break;
                case 16:
                    local_5 = 41646;
                    break;
                case 17:
                    local_5 = 41646;
                    break;
                case 18:
                    local_5 = 40962;
                    break;
                case 19:
                    local_5 = 41646;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else {
        g[4112] = 74;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
                switch (local_3) {
                case 0:
                    local_5 = 40962;
                    break;
                case 1:
                    local_5 = 40962;
                    break;
                case 2:
                    local_5 = 41646;
                    break;
                case 3:
                    local_5 = 41646;
                    break;
                case 4:
                    local_5 = 45737;
                    break;
                case 5:
                    local_5 = 40962;
                    break;
                case 6:
                    local_5 = 45737;
                    break;
                case 7:
                    local_5 = 41646;
                    break;
                case 8:
                    local_5 = 45737;
                    break;
                case 9:
                    local_5 = 40962;
                    break;
                case 10:
                    local_5 = 45737;
                    break;
                case 11:
                    local_5 = 41646;
                    break;
                case 12:
                    local_5 = 40962;
                    break;
                case 13:
                    local_5 = 45737;
                    break;
                case 14:
                    local_5 = 41646;
                    break;
                case 15:
                    local_5 = 40962;
                    break;
                case 16:
                    local_5 = 45737;
                    break;
                case 17:
                    local_5 = 45737;
                    break;
                case 18:
                    local_5 = 40962;
                    break;
                case 19:
                    local_5 = 41646;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    }
    return;
}
