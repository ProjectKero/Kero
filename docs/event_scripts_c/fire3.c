// fire3.db: 46 events, 38 subroutines (tools/kerovm_decompile.py)

sub_00670(arg0) {
    var local_2, local_3;
    local_3 = ForwardAllocActor(5, arg0, 1 | HI);
    if (local_3) {
        ClearBitFlagOnIndirectPtr1(local_3, 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(local_3, 0x100000);
        AllocTaskAndApplyExtendedSpawnFields2(local_3, 0, 30, 15, GetActor(28));
        SetTaskCone(0, local_3, 0, 0.7f);
        SetTaskAngleField0x78AndCallbackField0x14(local_3, 0, 60.0f);
        SetTaskFlags(local_3, -1, 1024);
        SetTaskFlags(local_3, -1, 4);
    }
    local_2 = local_3;
    return local_2;
}

sub_006F7(arg0, arg1) {
    var local_2;
    local_2 = FindNthActorByTypeField0x16(arg0, 5, 0);
    SetBitFlagOnIndirectPtr1(local_2, 64);
    ClearTaskFlags(local_2, -1, 4);
    SetActorFlagsAndField0x18(3);
    ClearBitFlagOnIndirectPtr1(local_2, 64);
    SetTaskFlags(local_2, -1, 4);
    return;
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

sub_01786(arg0, arg1, arg2, arg3, arg4, arg5, arg6) {
    StartSceneViewDuel(arg0, arg1, arg2, arg3, arg4, arg5, arg6, 1);
    return;
}

sub_01C40(arg0) {
    var local_2;
    local_2 = GetLevelDataValue(8, 0);
    if (local_2 == 0 || local_2 == 1) {
        SetGimmickSeenBits(13, 1 << arg0);
        if (GetGimmickSeenBits(13) == 3) {
            UnlockBottleCap(39);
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
            sub_05461();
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

sub_0231D(arg0, arg1) {
    var local_2, local_3, local_4;
    local_4 = GetLevelDataValue(5, 0);
    local_2 = UpdateLevelTallySoundAndCounter(3, arg1);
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

sub_02883(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = GetLevelDataValue(5, 0);
    local_3 = UpdateLevelTallySoundAndCounter(44, arg1);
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

sub_02ECB(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = GetLevelDataValue(5, 0);
    local_3 = UpdateLevelTallySoundAndCounter(46, arg1);
    local_4 = ForwardSpawnParams3(0, 2, 0, local_3, arg0);
    ForwardSpawnParams6(local_4, 1, 3.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_4, 0, 0.8f, -0.5f);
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

sub_0316F(arg0) {
    var local_2;
    local_2 = RollWeightedTable(arg0);
    return local_2;
}

sub_052F2() {
    var local_2, local_3, local_4, local_5;
    local_2 = GetLevelDataValue(10, 0);
    local_3 = GetLevelDataValue(4, 0);
    local_4 = GetLevelDataValue(17, 0);
    local_5 = GetLevelDataValue(18, 0);
    switch (local_2) {
    case 1:
        SetVec3FieldViaIndirectPtr0x38(local_3, 12.96f, -1.5f, 13.68f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 12.96f, -1.5f, 13.68f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 12.96f, -1.5f, 13.68f);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 74.98f, -1.5f, 19.9f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 74.98f, -1.5f, 19.9f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 74.98f, -1.5f, 19.9f);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 41.58f, -2.0f, 78.27f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 41.58f, -2.0f, 78.27f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 41.58f, -2.0f, 78.27f);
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

sub_05461() {
    var local_2, local_3, local_4, local_5, local_6, local_7, local_8, local_9, local_10, local_11, local_12, local_13, local_14, local_15, local_16;
    sub_052F2();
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
        ForwardAxisAngleToSceneRotation(-0.264f, -0.957f, 0.11f, 1.093f);
        SetVecXYZ(10.31f, -0.35f, 12.38f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 10.44f, -0.4f, 12.45f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 10.44f, -0.4f, 12.45f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 10.44f, -0.4f, 12.45f);
        }
        break;
    case 2:
        ForwardAxisAngleToSceneRotation(-0.19f, 0.97f, -0.147f, 1.182f);
        SetVecXYZ(78.39f, -0.37f, 18.59f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 78.39f, -0.37f, 18.59f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 78.39f, -0.37f, 18.59f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 78.39f, -0.37f, 18.59f);
        }
        break;
    case 3:
        ForwardAxisAngleToSceneRotation(0.024f, 0.991f, -0.127f, 3.262f);
        SetVecXYZ(41.35f, -1.05f, 81.44f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 41.35f, -1.05f, 81.44f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 41.35f, -1.05f, 81.44f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 41.35f, -1.05f, 81.44f);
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
            ForwardThreeValuesWithSelf(12676, local_7, local_6);
            break;
        case 1:
            ForwardThreeValuesWithSelf(13760, local_7, local_6);
            break;
        case 2:
            ForwardThreeValuesWithSelf(15145, local_7, local_6);
            break;
        case 3:
            ForwardThreeValuesWithSelf(12954, local_7, local_6);
            break;
        case 4:
            ForwardThreeValuesWithSelf(13357, local_7, local_6);
            break;
        case 7:
            ForwardThreeValuesWithSelf(14079, local_7, local_6);
            break;
        case 8:
            ForwardThreeValuesWithSelf(14286, local_7, local_6);
            break;
        case 5:
            ForwardThreeValuesWithSelf(14493, local_7, local_6);
            break;
        case 6:
            ForwardThreeValuesWithSelf(14819, local_7, local_6);
            break;
        case 9:
            ForwardThreeValuesWithSelf(15359, local_7, local_6);
            break;
        case 10:
            ForwardThreeValuesWithSelf(15583, local_7, local_6);
            if (local_11) {
                ForwardThreeValuesWithSelf(15819, local_11, 0);
            }
            if (local_12) {
                ForwardThreeValuesWithSelf(15819, local_12, 0);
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
            ForwardThreeValuesWithSelf(16003, local_7, local_6);
            break;
        case 18:
            ForwardThreeValuesWithSelf(16294, local_7, local_6);
            break;
        case 19:
            ForwardThreeValuesWithSelf(16466, local_7, local_6);
            break;
        }
    } else if (local_14 == 7) {
        switch (local_16) {
        case 0:
            ForwardThreeValuesWithSelf(12733, local_7, local_6);
            break;
        case 1:
            ForwardThreeValuesWithSelf(13859, local_7, local_6);
            break;
        case 2:
            ForwardThreeValuesWithSelf(15230, local_7, local_6);
            break;
        case 3:
            ForwardThreeValuesWithSelf(13095, local_7, local_6);
            break;
        case 4:
            ForwardThreeValuesWithSelf(13498, local_7, local_6);
            break;
        case 7:
            ForwardThreeValuesWithSelf(14136, local_7, local_6);
            break;
        case 8:
            ForwardThreeValuesWithSelf(14343, local_7, local_6);
            break;
        case 5:
            ForwardThreeValuesWithSelf(14592, local_7, local_6);
            break;
        case 6:
            ForwardThreeValuesWithSelf(14918, local_7, local_6);
            break;
        case 9:
            ForwardThreeValuesWithSelf(15416, local_7, local_6);
            break;
        case 10:
            ForwardThreeValuesWithSelf(15643, local_7, local_6);
            if (local_11) {
                ForwardThreeValuesWithSelf(15866, local_11, 0);
            }
            if (local_12) {
                ForwardThreeValuesWithSelf(15866, local_12, 0);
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
            ForwardThreeValuesWithSelf(16102, local_7, local_6);
            break;
        case 18:
            ForwardThreeValuesWithSelf(16337, local_7, local_6);
            break;
        case 19:
            ForwardThreeValuesWithSelf(16530, local_7, local_6);
            break;
        }
    } else if (local_14 == 9) {
        switch (local_16) {
        case 0:
            ForwardThreeValuesWithSelf(12811, local_7, local_6);
            break;
        case 1:
            ForwardThreeValuesWithSelf(13916, local_7, local_6);
            break;
        case 2:
            ForwardThreeValuesWithSelf(15245, local_7, local_6);
            break;
        case 3:
            ForwardThreeValuesWithSelf(13236, local_7, local_6);
            break;
        case 4:
            ForwardThreeValuesWithSelf(13639, local_7, local_6);
            break;
        case 7:
            ForwardThreeValuesWithSelf(14193, local_7, local_6);
            break;
        case 8:
            ForwardThreeValuesWithSelf(14400, local_7, local_6);
            break;
        case 5:
            ForwardThreeValuesWithSelf(14670, local_7, local_6);
            break;
        case 6:
            ForwardThreeValuesWithSelf(14996, local_7, local_6);
            break;
        case 9:
            ForwardThreeValuesWithSelf(15473, local_7, local_6);
            break;
        case 10:
            ForwardThreeValuesWithSelf(15703, local_7, local_6);
            if (local_11) {
                ForwardThreeValuesWithSelf(15913, local_11, 0);
            }
            if (local_12) {
                ForwardThreeValuesWithSelf(15913, local_12, 0);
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
            ForwardThreeValuesWithSelf(16159, local_7, local_6);
            break;
        case 18:
            ForwardThreeValuesWithSelf(16380, local_7, local_6);
            break;
        case 19:
            ForwardThreeValuesWithSelf(16573, local_7, local_6);
            break;
        }
    } else if (local_14 == 10) {
        switch (local_16) {
        case 0:
            ForwardThreeValuesWithSelf(12868, local_7, local_6);
            break;
        case 1:
            ForwardThreeValuesWithSelf(14015, local_7, local_6);
            break;
        case 2:
            ForwardThreeValuesWithSelf(15302, local_7, local_6);
            break;
        case 3:
            ForwardThreeValuesWithSelf(13293, local_7, local_6);
            break;
        case 4:
            ForwardThreeValuesWithSelf(13696, local_7, local_6);
            break;
        case 7:
            ForwardThreeValuesWithSelf(14250, local_7, local_6);
            break;
        case 8:
            ForwardThreeValuesWithSelf(14457, local_7, local_6);
            break;
        case 5:
            ForwardThreeValuesWithSelf(14741, local_7, local_6);
            break;
        case 6:
            ForwardThreeValuesWithSelf(15067, local_7, local_6);
            break;
        case 9:
            ForwardThreeValuesWithSelf(15530, local_7, local_6);
            break;
        case 10:
            ForwardThreeValuesWithSelf(15763, local_7, local_6);
            if (local_11) {
                ForwardThreeValuesWithSelf(15960, local_11, 0);
            }
            if (local_12) {
                ForwardThreeValuesWithSelf(15960, local_12, 0);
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
            ForwardThreeValuesWithSelf(16216, local_7, local_6);
            break;
        case 18:
            ForwardThreeValuesWithSelf(16423, local_7, local_6);
            break;
        case 19:
            ForwardThreeValuesWithSelf(16616, local_7, local_6);
            break;
        }
    } else {
        switch (local_16) {
        case 0:
            ForwardThreeValuesWithSelf(12911, local_7, local_6);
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
    local_3 = ForwardCurrentPlayerIndex();
    switch (arg0) {
    case 0:
        break;
    case 1:
        sub_028DC(0, 0);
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
        sub_0282A(0, 0);
        if (GetSlotByteField0x84(local_3) != 7 || local_2 != 11 || local_2 != 12) {
            SetSlotByteField0x70(4);
        }
        break;
    case 8:
        local_2 = GetLevelDataValue(7, 0);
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
        sub_02F26(0, 0);
        break;
    }
    end;
}

event_2(arg0, arg1) {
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
        local_2 = ForwardValueToDestField0x10_15(arg0);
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

event_4(arg0, arg1) {
    var local_2;
    if (arg1 < 0) {
        local_2 = GetLevelDataValue(5, 0);
        SpawnActorFromDirectionVector(local_2, arg0);
        FireActorMovementEvent(local_2, 33);
        do {
            SetActorFlagsAndField0x18(1);
        } while (ForwardExtraDataStateByte0x7A(local_2) == 33);
        SpawnActorFromDirectionVector(0, 0);
    } else {
        AddToLevelTally(arg1);
    }
    end;
}

event_5(arg0, arg1) {
    var local_2, local_3, local_4;
    local_4 = ForwardCurrentPlayerIndex();
    local_2 = GetLevelDataValue(5, 0);
    switch (arg1) {
    case 1:
        StartSceneView(arg0, 1, 1);
        SetGameContextByte0x2F0(4);
        local_2 = GetLevelDataValue(5, 0);
        ForwardAxisAngleToSceneRotation(-0.986f, -0.156f, 0.0535f, 0.405f);
        SetVecXYZ(20.5f, -2.0f, 27.0f);
        ForwardActorVecAndFloatToField0x300Group(local_2, 0);
        ForwardActorPair();
        StartTimingCountdown(0);
        break;
    case 2:
        StartSceneView(arg0, 1, 1);
        SetGameContextByte0x2F0(4);
        local_2 = GetLevelDataValue(5, 0);
        ForwardAxisAngleToSceneRotation(-0.986f, -0.156f, 0.0535f, 0.405f);
        SetVecXYZ(12.5f, -2.0f, 27.0f);
        ForwardActorVecAndFloatToField0x300Group(local_2, 0);
        ForwardActorPair();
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
        SetActorFlagsAndField0x18(28);
        StartSceneViewShake(0, 1.0f, 1.0f, 1.2f);
        SetGameContextByte0x2F0(12);
        sub_006F7(arg0, 0);
        break;
    case 6:
        SetTimingCountdownStep(0, 0);
        break;
    case 7:
        break;
    case 8:
        break;
    case 9:
        SetActorFlagsAndField0x18(20);
        local_2 = GetLevelDataValue(5, 0);
        StartSceneView(arg0, 2, 1);
        sub_01786(local_2, arg0, 4.0f, -30.0f, 0, 0, 0);
        SetGameContextByte0x2F0(18);
        break;
    case 10:
        SetActorFlagsAndField0x18(16);
        StopTimingCountdown(0);
        local_3 = GetTimingPressError(0);
        if (GetSlotByteField0x84(local_4) == 15 || GetSlotByteField0x84(local_4) == 7) {
            sub_02883(arg0, 5);
        } else if (local_3 == 0) {
            sub_02883(arg0, 5);
        } else if (local_3 < 2) {
            sub_02883(arg0, 4);
        } else if (local_3 < 10) {
            sub_02883(arg0, 3);
        } else if (local_3 < 20) {
            sub_02883(arg0, 2);
            if (GetSlotByteField0x84(local_4) != 7) {
                SetSlotByteField0x70(5);
            }
        } else if (local_3 < 30) {
            sub_02883(arg0, 1);
            if (GetSlotByteField0x84(local_4) != 7) {
                SetSlotByteField0x70(5);
            }
        } else {
            sub_02883(arg0, 0);
            if (GetSlotByteField0x84(local_4) != 7) {
                SetSlotByteField0x70(6);
            }
        }
        break;
    case 11:
        ClearBitFlagOnIndirectPtr1(GetActor(102), 64 | 0x20000000);
        break;
    case 12:
        HandOverSceneView(arg0, 0, 1);
        ForwardActorPair();
        ClearBitFlagOnIndirectPtr1(GetActor(375), 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(318), 64 | 0x20000000);
        sub_01C40(0);
        break;
    }
    end;
}

event_6(arg0, arg1) {
    var local_2, local_3, local_5;
    local_3 = ForwardCurrentPlayerIndex();
    local_2 = GetLevelDataValue(5, 0);
    switch (arg1) {
    case 1:
        StartSceneView(arg0, 1, 1);
        SetGameContextByte0x2F0(4);
        local_2 = GetLevelDataValue(5, 0);
        ForwardAxisAngleToSceneRotation(-0.275f, 0.925f, -0.263f, 1.634f);
        SetVecXYZ(61.0f, -2.0f, 22.0f);
        ForwardActorVecAndFloatToField0x300Group(local_2, 0);
        ForwardActorPair();
        StartTimingCountdown(0);
        break;
    case 2:
        StartSceneView(arg0, 1, 1);
        SetGameContextByte0x2F0(4);
        local_2 = GetLevelDataValue(5, 0);
        ForwardAxisAngleToSceneRotation(-0.275f, 0.925f, -0.263f, 1.634f);
        SetVecXYZ(61.0f, -2.0f, 14.0f);
        ForwardActorVecAndFloatToField0x300Group(local_2, 0);
        ForwardActorPair();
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
        SetActorFlagsAndField0x18(28);
        StartSceneViewShake(0, 1.0f, 1.0f, 1.2f);
        SetGameContextByte0x2F0(12);
        sub_006F7(arg0, 0);
        break;
    case 6:
        SetTimingCountdownStep(0, 0);
        break;
    case 7:
        break;
    case 8:
        break;
    case 9:
        SetActorFlagsAndField0x18(20);
        local_2 = GetLevelDataValue(5, 0);
        StartSceneView(arg0, 2, 1);
        sub_01786(local_2, arg0, 4.0f, -30.0f, 0, 0, 0);
        SetGameContextByte0x2F0(18);
        break;
    case 10:
        SetActorFlagsAndField0x18(16);
        StopTimingCountdown(0);
        local_5 = GetTimingPressError(0);
        if (GetSlotByteField0x84(local_3) == 15 || GetSlotByteField0x84(local_3) == 7) {
            sub_02883(arg0, 5);
        } else if (local_5 == 0) {
            sub_02883(arg0, 5);
        } else if (local_5 < 2) {
            sub_02883(arg0, 4);
        } else if (local_5 < 10) {
            sub_02883(arg0, 3);
        } else if (local_5 < 20) {
            sub_02883(arg0, 2);
            if (GetSlotByteField0x84(local_3) != 7) {
                SetSlotByteField0x70(5);
            }
        } else if (local_5 < 30) {
            sub_02883(arg0, 1);
            if (GetSlotByteField0x84(local_3) != 7) {
                SetSlotByteField0x70(5);
            }
        } else {
            sub_02883(arg0, 0);
            if (GetSlotByteField0x84(local_3) != 7) {
                SetSlotByteField0x70(6);
            }
        }
        break;
    case 11:
        ClearBitFlagOnIndirectPtr1(GetActor(103), 64 | 0x20000000);
        break;
    case 12:
        HandOverSceneView(arg0, 0, 1);
        ForwardActorPair();
        ClearBitFlagOnIndirectPtr1(GetActor(374), 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(294), 64 | 0x20000000);
        sub_01C40(1);
        break;
    }
    end;
}

event_7(arg0, arg1) {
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
                local_2 = sub_0316F(2);
            } else {
                local_2 = sub_0316F(1);
            }
        } else if (local_7 == 1 || local_7 == 3 || local_7 == 13) {
            local_6 = SetResultToSmallRandom() % 10 + 1;
            if (local_6 < 3) {
                local_2 = sub_0316F(2);
            } else if (local_6 < 9) {
                local_2 = sub_0316F(1);
            } else {
                local_2 = sub_0316F(0);
            }
        } else if (local_7 == 12) {
            local_6 = SetResultToSmallRandom() % 10 + 1;
            if (local_6 < 5) {
                local_2 = sub_0316F(1);
            } else {
                local_2 = sub_0316F(0);
            }
        } else {
            local_6 = SetResultToSmallRandom() % 10 + 1;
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
        local_2 = ForwardValueToDestField0x10_14(arg0);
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
        RecordPlayerItemSlotOrIncrementSoundCategoryCounter(ForwardCurrentPlayerIndex(), ForwardValueToDestField0x10_14(arg0));
        ForwardActorPoolValue(0);
        ForwardActorPair();
        break;
    case 4:
        break;
    }
    end;
}

event_8(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(357));
    end;
}

event_9(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(359));
    end;
}

event_10(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(361));
    end;
}

event_11(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(363));
    end;
}

event_12(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(365));
    end;
}

event_13(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(367));
    end;
}

event_14(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(369));
    end;
}

event_15(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(371));
    end;
}

event_16(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(373));
    end;
}

event_17(arg0, arg1) {
    var local_2, local_4, local_5, local_6, local_7;
    if (CheckMusicEnabled()) {
        DispatchOneArgByFlag1(13, 1);
    }
    SetLevelDataField0x85F8(70);
    sub_02185();
    SetSkyDomePosition(45.0f, 0, 35.0f);
    sub_0B81C();
    QueueActorSpawnA(GetActor(10), 72);
    QueueActorSpawnA(GetActor(11), 72);
    QueueActorSpawnA(GetActor(12), 72);
    QueueActorSpawnA(GetActor(13), 72);
    QueueActorSpawnA(GetActor(14), 72);
    local_2 = AllocRenderSlotEntry(0, 30, 0);
    if (local_2) {
        InitUvRotateMotion(local_2, GetActor(10), 0, 20.0f);
    }
    QueueActorSpawnB(GetActor(20), 71);
    QueueActorSpawnB(GetActor(21), 71);
    QueueActorSpawnB(GetActor(22), 71);
    InitActorCollisionShapeAndLevelExitCallback(50, ForwardFloatAdd(3.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(51, ForwardFloatAdd(3.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(52, ForwardFloatAdd(3.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(53, ForwardFloatAdd(2.0f, 0.05f), 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(54, ForwardFloatAdd(3.0f, 0.05f), 5.5f);
    InitActorCollisionShapeAndLevelExitCallback(69, ForwardFloatAdd(3.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(97, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(98, ForwardFloatAdd(1.5f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(99, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(202, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    local_5 = SetResultToSmallRandom() % 2 + 1;
    LoadPickedActors(212, local_5);
    if (local_5 == 1) {
        SetBitFlagOnIndirectPtr1(GetActor(213), 64 | 0x20000000);
    }
    PushCandidateActor(GetActor(50));
    PushCandidateActor(GetActor(51));
    PushCandidateActor(GetActor(52));
    PushCandidateActor(GetActor(53));
    PushCandidateActor(GetActor(54));
    PushCandidateActor(GetActor(69));
    PushCandidateActor(GetActor(97));
    PushCandidateActor(GetActor(98));
    PushCandidateActor(GetActor(99));
    PushCandidateActor(GetActor(202));
    PlaceActorsAtRandomCandidates(local_5);
    local_4 = InitClod(100, 13.0f, -5.5f, 33.0f, 17.0f, -5.2f, 33.0f, 21.0f, -5.5f, 33.0f);
    ForwardParams3_2(local_4, GetActor(102), 0);
    SetActorExtraDataField0x1CPacked(GetActor(102), 100);
    SetBitFlagOnIndirectPtr1(GetActor(102), 64 | 0x20000000);
    sub_00670(GetActor(100));
    local_4 = InitClod(101, 55.0f, -5.5f, 14.0f, 55.0f, -5.2f, 18.0f, 55.0f, -5.5f, 22.0f);
    ForwardParams3_2(local_4, GetActor(103), 0);
    SetActorExtraDataField0x1CPacked(GetActor(103), 100);
    SetBitFlagOnIndirectPtr1(GetActor(103), 64 | 0x20000000);
    sub_00670(GetActor(101));
    SetBitFlagOnIndirectPtr1(GetActor(374), 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(375), 0x20000000);
    InitCloud(GetActor(93), 26770, 0, GetActor(93), GetActor(94), GetActor(95));
    InitCloud(GetActor(203), 27342, 2, GetActor(203), GetActor(121), GetActor(122));
    SpawnScaledActorCopy(GetActor(203), GetActor(123), 61);
    InitActorLink(GetActor(398), GetActor(399));
    InitCloud(GetActor(204), 26920, 1, GetActor(204), GetActor(205), GetActor(206));
    sub_00292(GetActor(204));
    sub_030A3();
    SpawnGimmickModels();
    InitMysterySpace(155, 394, 2.0f);
    InitMysterySpace(156, 393, 2.0f);
    InitMysterySpace(157, 392, 2.0f);
    InitMysterySpace(158, 391, 2.0f);
    InitMysterySpace(184, 389, 2.0f);
    InitMysterySpace(185, 388, 2.0f);
    InitMysterySpace(186, 387, 2.0f);
    InitMysterySpace(187, 386, 2.0f);
    InitMysterySpace(188, 385, 2.0f);
    InitMysterySpace(189, 384, 2.0f);
    InitMysterySpace(190, 383, 2.0f);
    InitMysterySpace(191, 382, 2.0f);
    InitMysterySpace(209, 381, 2.0f);
    InitMysterySpace(380, 395, 2.0f);
    sub_0073E();
    SetActorExtraDataField0x1CPacked(GetActor(55), 10);
    SetActorExtraDataField0x1CPacked(GetActor(56), 10);
    SetActorExtraDataField0x1CPacked(GetActor(57), 10);
    SetActorExtraDataField0x1CPacked(GetActor(58), 10);
    SetActorExtraDataField0x1CPacked(GetActor(59), 10);
    SetActorExtraDataField0x1CPacked(GetActor(70), 10);
    SetActorExtraDataField0x1CPacked(GetActor(71), 10);
    SetActorExtraDataField0x1CPacked(GetActor(72), 10);
    SetActorExtraDataField0x1CPacked(GetActor(73), 10);
    SetActorExtraDataField0x1CPacked(GetActor(74), 10);
    SetActorExtraDataField0x1CPacked(GetActor(75), 10);
    SetActorExtraDataField0x1CPacked(GetActor(76), 10);
    SetActorExtraDataField0x1CPacked(GetActor(77), 10);
    SetActorExtraDataField0x1CPacked(GetActor(78), 10);
    SetActorExtraDataField0x1CPacked(GetActor(79), 50);
    SetActorExtraDataField0x1CPacked(GetActor(80), 10);
    SetActorExtraDataField0x1CPacked(GetActor(81), 10);
    SetActorExtraDataField0x1CPacked(GetActor(82), 10);
    SetActorExtraDataField0x1CPacked(GetActor(107), 10);
    SetActorExtraDataField0x1CPacked(GetActor(108), 10);
    SetActorExtraDataField0x1CPacked(GetActor(109), 10);
    SetActorExtraDataField0x1CPacked(GetActor(110), 10);
    SetActorExtraDataField0x1CPacked(GetActor(111), 10);
    SetActorExtraDataField0x1CPacked(GetActor(112), 10);
    SetActorExtraDataField0x1CPacked(GetActor(113), 10);
    SetActorExtraDataField0x1CPacked(GetActor(114), 10);
    SetActorExtraDataField0x1CPacked(GetActor(115), 10);
    SetActorExtraDataField0x1CPacked(GetActor(116), 10);
    SetActorExtraDataField0x1CPacked(GetActor(117), 10);
    SetActorExtraDataField0x1CPacked(GetActor(118), 10);
    SetActorExtraDataField0x1CPacked(GetActor(119), 10);
    SetActorExtraDataField0x1CPacked(GetActor(134), 10);
    SetActorExtraDataField0x1CPacked(GetActor(135), 10);
    SetActorExtraDataField0x1CPacked(GetActor(136), 10);
    SetActorExtraDataField0x1CPacked(GetActor(137), 10);
    SetActorExtraDataField0x1CPacked(GetActor(138), 50);
    SetActorExtraDataField0x1CPacked(GetActor(139), 50);
    SetActorExtraDataField0x1CPacked(GetActor(140), 50);
    SetActorExtraDataField0x1CPacked(GetActor(141), 50);
    SetActorExtraDataField0x1CPacked(GetActor(142), 50);
    SetActorExtraDataField0x1CPacked(GetActor(143), 50);
    SetActorExtraDataField0x1CPacked(GetActor(144), 50);
    SetActorExtraDataField0x1CPacked(GetActor(145), 50);
    SetActorExtraDataField0x1CPacked(GetActor(146), 50);
    SetActorExtraDataField0x1CPacked(GetActor(160), 50);
    SetActorExtraDataField0x1CPacked(GetActor(161), 50);
    SetActorExtraDataField0x1CPacked(GetActor(162), 50);
    SetActorExtraDataField0x1CPacked(GetActor(163), 50);
    SetActorExtraDataField0x1CPacked(GetActor(164), 50);
    SetActorExtraDataField0x1CPacked(GetActor(165), 10);
    SetActorExtraDataField0x1CPacked(GetActor(166), 50);
    SetActorExtraDataField0x1CPacked(GetActor(167), 50);
    SetActorExtraDataField0x1CPacked(GetActor(168), 50);
    SetActorExtraDataField0x1CPacked(GetActor(169), 50);
    SetActorExtraDataField0x1CPacked(GetActor(170), 50);
    SetActorExtraDataField0x1CPacked(GetActor(171), 50);
    SetActorExtraDataField0x1CPacked(GetActor(172), 50);
    SetActorExtraDataField0x1CPacked(GetActor(173), 50);
    SetActorExtraDataField0x1CPacked(GetActor(193), 50);
    SetActorExtraDataField0x1CPacked(GetActor(194), 50);
    SetActorExtraDataField0x1CPacked(GetActor(195), 50);
    SetActorExtraDataField0x1CPacked(GetActor(196), 50);
    SetActorExtraDataField0x1CPacked(GetActor(197), 50);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(198), 50);
    SetActorExtraDataField0x1CPacked(GetActor(199), 50);
    SetActorExtraDataField0x1CPacked(GetActor(200), 50);
    SetActorExtraDataField0x1CPacked(GetActor(201), 50);
    SetActorExtraDataField0x1CPacked(GetActor(210), 50);
    SetActorExtraDataField0x1CPacked(GetActor(214), 50);
    SetActorExtraDataField0x1CPacked(GetActor(215), 50);
    SetActorExtraDataField0x1CPacked(GetActor(216), 50);
    SetActorExtraDataField0x1CPacked(GetActor(217), 50);
    SetActorExtraDataField0x1CPacked(GetActor(218), 10);
    SetActorExtraDataField0x1CPacked(GetActor(219), 10);
    SetActorExtraDataField0x1CPacked(GetActor(220), 50);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(221), 50);
    SetActorExtraDataField0x1CPacked(GetActor(222), 50);
    SetActorExtraDataField0x1CPacked(GetActor(223), 50);
    SetActorExtraDataField0x1CPacked(GetActor(224), 50);
    SetActorExtraDataField0x1CPacked(GetActor(225), 50);
    SetActorExtraDataField0x1CPacked(GetActor(226), 50);
    SetActorExtraDataField0x1CPacked(GetActor(227), 50);
    SetActorExtraDataField0x1CPacked(GetActor(228), 50);
    SetActorExtraDataField0x1CPacked(GetActor(229), 50);
    SetActorExtraDataField0x1CPacked(GetActor(230), 50);
    SetActorExtraDataField0x1CPacked(GetActor(231), 50);
    SetActorExtraDataField0x1CPacked(GetActor(232), 50);
    SetActorExtraDataField0x1CPacked(GetActor(233), 50);
    SetActorExtraDataField0x1CPacked(GetActor(234), 50);
    SetActorExtraDataField0x1CPacked(GetActor(235), 50);
    SetActorExtraDataField0x1CPacked(GetActor(236), 50);
    SetActorExtraDataField0x1CPacked(GetActor(237), 50);
    SetActorExtraDataField0x1CPacked(GetActor(238), 50);
    SetActorExtraDataField0x1CPacked(GetActor(239), 50);
    SetActorExtraDataField0x1CPacked(GetActor(240), 50);
    SetActorExtraDataField0x1CPacked(GetActor(241), 50);
    SetActorExtraDataField0x1CPacked(GetActor(242), 50);
    SetActorExtraDataField0x1CPacked(GetActor(243), 50);
    SetActorExtraDataField0x1CPacked(GetActor(244), 50);
    SetActorExtraDataField0x1CPacked(GetActor(245), 50);
    SetActorExtraDataField0x1CPacked(GetActor(246), 50);
    SetActorExtraDataField0x1CPacked(GetActor(247), 50);
    SetActorExtraDataField0x1CPacked(GetActor(248), 50);
    SetActorExtraDataField0x1CPacked(GetActor(249), 50);
    SetActorExtraDataField0x1CPacked(GetActor(250), 50);
    SetActorExtraDataField0x1CPacked(GetActor(251), 50);
    SetActorExtraDataField0x1CPacked(GetActor(252), 50);
    SetActorExtraDataField0x1CPacked(GetActor(253), 50);
    SetActorExtraDataField0x1CPacked(GetActor(256), 50);
    SetActorExtraDataField0x1CPacked(GetActor(257), 50);
    SetActorExtraDataField0x1CPacked(GetActor(258), 50);
    SetActorExtraDataField0x1CPacked(GetActor(259), 50);
    SetActorExtraDataField0x1CPacked(GetActor(260), 50);
    SetActorExtraDataField0x1CPacked(GetActor(261), 50);
    SetActorExtraDataField0x1CPacked(GetActor(262), 50);
    SetActorExtraDataField0x1CPacked(GetActor(263), 50);
    SetActorExtraDataField0x1CPacked(GetActor(264), 50);
    SetActorExtraDataField0x1CPacked(GetActor(265), 50);
    SetActorExtraDataField0x1CPacked(GetActor(266), 50);
    SetActorExtraDataField0x1CPacked(GetActor(267), 50);
    SetActorExtraDataField0x1CPacked(GetActor(268), 50);
    SetActorExtraDataField0x1CPacked(GetActor(269), 50);
    SetActorExtraDataField0x1CPacked(GetActor(270), 50);
    SetActorExtraDataField0x1CPacked(GetActor(271), 50);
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
    SetActorExtraDataField0x1CPacked(GetActor(292), 50);
    SetActorExtraDataField0x1CPacked(GetActor(293), 50);
    SetActorExtraDataField0x1CPacked(GetActor(295), 50);
    SetActorExtraDataField0x1CPacked(GetActor(296), 50);
    SetActorExtraDataField0x1CPacked(GetActor(286), 100);
    SetActorExtraDataField0x1CPacked(GetActor(287), 100);
    SetActorExtraDataField0x1CPacked(GetActor(288), 100);
    SetActorExtraDataField0x1CPacked(GetActor(289), 100);
    SetActorExtraDataField0x1CPacked(GetActor(290), 50);
    SetActorExtraDataField0x1CPacked(GetActor(291), 100);
    SetActorExtraDataField0x1CPacked(GetActor(294), 50);
    SetActorExtraDataField0x1CPacked(GetActor(318), 50);
    SetActorExtraDataField0x1CPacked(GetActor(319), 100);
    SetActorExtraDataField0x1CPacked(GetActor(320), 100);
    SetActorExtraDataField0x1CPacked(GetActor(321), 100);
    SetActorExtraDataField0x1CPacked(GetActor(322), 50);
    SetActorExtraDataField0x1CPacked(GetActor(323), 100);
    SetActorExtraDataField0x1CPacked(GetActor(324), 50);
    SetActorExtraDataField0x1CPacked(GetActor(325), 100);
    SetActorExtraDataField0x1CPacked(GetActor(326), 100);
    SetActorExtraDataField0x1CPacked(GetActor(327), 100);
    SetActorExtraDataField0x1CPacked(GetActor(328), 50);
    SetActorExtraDataField0x1CPacked(GetActor(329), 100);
    SetActorExtraDataField0x1CPacked(GetActor(330), 100);
    SetActorExtraDataField0x1CPacked(GetActor(331), 100);
    SetActorExtraDataField0x1CPacked(GetActor(332), 100);
    SetActorExtraDataField0x1CPacked(GetActor(376), 10);
    SetActorExtraDataField0x1CPacked(GetActor(377), 10);
    SetActorExtraDataField0x1CPacked(GetActor(378), 10);
    SetActorExtraDataField0x1CPacked(GetActor(379), 10);
    SetActorExtraDataField0x1CPacked(GetActor(104), 100);
    SetActorExtraDataField0x1CPacked(GetActor(105), 100);
    SetActorExtraDataField0x1CPacked(GetActor(106), 100);
    SetBitFlagOnIndirectPtr1(GetActor(104), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(105), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(106), 64 | 0x20000000);
    local_6 = GetLevelDataValue(10, 0);
    local_7 = GetLevelDataValue(9, 0);
    if (local_6 == 1 && local_7 == 2 || local_6 == 2 && local_7 == 1) {
        ClearBitFlagOnIndirectPtr1(GetActor(106), 64 | 0x20000000);
    } else if (local_6 == 1 && local_7 == 3 || local_6 == 3 && local_7 == 1) {
        ClearBitFlagOnIndirectPtr1(GetActor(105), 64 | 0x20000000);
    } else if (local_6 == 2 && local_7 == 3 || local_6 == 3 && local_7 == 2) {
        ClearBitFlagOnIndirectPtr1(GetActor(104), 64 | 0x20000000);
    }
    sub_011D4(60);
    sub_011D4(61);
    sub_011D4(62);
    sub_011D4(63);
    sub_011D4(64);
    sub_011D4(65);
    sub_011D4(66);
    sub_011D4(67);
    sub_011D4(68);
    sub_011D4(83);
    sub_011D4(84);
    sub_011D4(85);
    sub_011D4(86);
    sub_011D4(87);
    sub_011D4(88);
    sub_011D4(89);
    sub_011D4(90);
    sub_011D4(91);
    sub_011D4(92);
    sub_011D4(147);
    sub_011D4(148);
    sub_011D4(149);
    sub_011D4(150);
    sub_011D4(151);
    sub_011D4(152);
    sub_011D4(153);
    sub_011D4(154);
    sub_011D4(174);
    sub_011D4(175);
    sub_011D4(176);
    sub_011D4(177);
    sub_011D4(178);
    sub_011D4(179);
    sub_011D4(180);
    sub_011D4(181);
    sub_011D4(182);
    sub_011D4(183);
    sub_011D4(192);
    sub_011D4(207);
    sub_011D4(208);
    sub_011D4(211);
    sub_011D4(333);
    sub_011D4(334);
    sub_011D4(335);
    sub_011D4(336);
    sub_011D4(337);
    sub_011D4(338);
    sub_011D4(339);
    sub_011D4(340);
    sub_011D4(341);
    sub_011D4(342);
    sub_011D4(343);
    sub_011D4(344);
    sub_011D4(345);
    sub_011D4(346);
    SetBitFlagOnIndirectPtr1(GetActor(356), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(358), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(360), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(362), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(364), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(366), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(368), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(370), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(372), 8192);
    ForwardSpawnParams1(GetActor(347), GetActor(357), 28908, 24.0f, 36.1f);
    ForwardSpawnParams1(GetActor(348), GetActor(359), 28908, 33.0f, 32.4f);
    ForwardSpawnParams1(GetActor(349), GetActor(361), 28908, 36.75f, 32.0f);
    ForwardSpawnParams1(GetActor(350), GetActor(363), 28908, 43.0f, 43.3f);
    ForwardSpawnParams1(GetActor(351), GetActor(365), 28908, 47.4f, 17.8f);
    ForwardSpawnParams1(GetActor(352), GetActor(367), 28908, 60.0f, 24.0f);
    ForwardSpawnParams1(GetActor(353), GetActor(369), 28908, 41.5f, 40.4f);
    ForwardSpawnParams1(GetActor(354), GetActor(371), 28908, 55.0f, 38.3f);
    ForwardSpawnParams1(GetActor(355), GetActor(373), 28908, 59.4f, 42.9f);
    end;
}

sub_085CE() {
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

sub_08634(arg0) {
    var local_2, local_3, local_4;
    if (arg0 >= 0) {
        DispatchLevelDataField(24, arg0);
        local_2 = ForwardLevelDataParams3(arg0, 0);
        local_3 = ForwardLevelDataParams3(arg0, 1);
        local_4 = ForwardLevelDataParams3(arg0, 2);
        ForwardVec3(local_2, local_3, local_4);
        sub_08C9F();
    } else {
        ForwardVec3FromLevelData();
        DispatchLevelDataField(24, -1);
        sub_091D7();
    }
    DispatchLevelDataField(20, 0);
    return;
}

sub_0869F(arg0) {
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

sub_086F2(arg0) {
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

sub_087BC(arg0) {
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

sub_08806(arg0) {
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
                if (!(!sub_0869F(local_7))) {
                    local_6 = DispatchLevelDataField(9, 0);
                    if (local_5 >= local_6 && sub_08BCF()) {
                        local_7 = sub_087BC(local_6) + sub_086F2(local_7);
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

sub_088FE(arg0) {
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
                    if (sub_08BCF()) {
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

sub_08A7D(arg0) {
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

sub_08B49() {
    var local_2, local_3, local_4;
    local_3 = DispatchLevelDataField(18, 0);
    local_4 = DispatchLevelDataField(15, 0);
    if (local_3 > local_4) {
        if (ForwardFloatMul(local_4, 0.5f) > DispatchLevelDataField(12, 0)) {
            sub_091D7();
            g[4101] = DispatchLevelDataField(12, 0);
            if (ForwardFloatMul(local_4, 0.5f) < g[4101]) {
                if (sub_08C9F()) {
                    return 1;
                }
            }
        } else {
            local_2 = sub_08C9F();
        }
    } else {
        local_2 = 0;
    }
    return local_2;
}

sub_08BCF() {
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
        sub_09010();
        local_3 = sub_08EBB();
    }
    DispatchLevelDataField(4, local_5);
    DispatchLevelDataField(5, local_6);
    local_2 = local_3;
    return local_2;
}

sub_08C9F() {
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
        sub_09010();
        sub_08D36();
        sub_090D1();
        CloseEventMessageWidget();
    }
    CloseEventMessageWidget();
    return;
}

sub_08D36() {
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
        sub_08FE8(g[4101]);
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
            sub_09161();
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

sub_08FE8(arg0) {
    var local_2;
    local_2 = DispatchLevelDataField(0, 0);
    if (fabsf(local_2) >= 0.5f) {
        DispatchLevelDataField(6, local_2);
    }
    return;
}

sub_09010() {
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

sub_090D1() {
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

sub_09161() {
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
            goto L091CB;
        }
        if (local_2 < g[4097]) {
            goto L091CB;
        }
        local_3 += 1;
    } while (local_3 < 30);
    local_5 = local_6;
L091CB:
    DispatchLevelDataField(4, local_5);
    return;
}

sub_091D7() {
    var local_2, local_3, local_4, local_5;
    g[4097] = DispatchLevelDataField(9, 0);
    g[4101] = DispatchLevelDataField(12, 0);
    local_2 = g[4101];
    local_4 = DispatchLevelDataField(1, 0);
    do {
        local_3 = local_2;
        local_5 = local_4;
        local_4 = DispatchLevelDataField(7, -1.0f);
        sub_08FE8(local_2);
        DispatchLevelDataField(21, 0);
        local_2 = DispatchLevelDataField(12, 0);
    } while (local_2 > local_3 && local_2 < g[4097]);
    DispatchLevelDataField(4, local_5);
    return;
}

event_18(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 49;
    g[4108] = 18.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_08B49()) {
            local_2 = sub_08806(10.0f);
        }
        break;
    case 1:
        if (!sub_08B49()) {
            local_2 = sub_08806(10.0f);
        }
        break;
    case 2:
        if (!sub_08B49()) {
            local_2 = sub_08806(10.0f);
        }
        break;
    case 3:
        if (!sub_08B49()) {
            local_2 = sub_08806(10.0f);
        }
        break;
    case 4:
        if (!sub_08B49()) {
            local_2 = sub_08806(10.0f);
        }
        break;
    case 5:
        if (!sub_08B49()) {
            local_2 = sub_08806(10.0f);
        }
        break;
    case 6:
        if (!sub_08B49()) {
            local_2 = sub_08A7D(10.0f);
        }
        break;
    case 7:
        if (!sub_08B49()) {
            local_2 = sub_08A7D(10.0f);
        }
        break;
    }
    sub_08634(1 | HI);
    end;
}

event_19(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 49;
    g[4108] = 18.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_08B49()) {
            local_2 = sub_08806(10.0f);
        }
        break;
    case 1:
        if (!sub_08B49()) {
            local_2 = sub_08806(10.0f);
        }
        break;
    case 2:
        if (!sub_08B49()) {
            local_2 = sub_08806(10.0f);
        }
        break;
    case 3:
        if (!sub_08B49()) {
            local_2 = sub_08806(10.0f);
        }
        break;
    case 4:
        if (!sub_08B49()) {
            local_2 = sub_08806(10.0f);
        }
        break;
    case 5:
        if (!sub_08B49()) {
            local_2 = sub_08806(10.0f);
        }
        break;
    case 6:
        if (!sub_08B49()) {
            local_2 = sub_08A7D(10.0f);
        }
        break;
    case 7:
        if (!sub_08B49()) {
            local_2 = sub_08A7D(10.0f);
        }
        break;
    }
    sub_08634(1 | HI);
    end;
}

event_20(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1028;
    g[4107] = 49;
    g[4108] = 0;
    sub_085CE();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_08806(40.0f);
        break;
    case 1:
        local_2 = sub_08806(45.0f);
        break;
    case 2:
        local_2 = sub_08806(45.0f);
        break;
    case 3:
        local_2 = sub_08806(30.0f);
        break;
    case 4:
        local_2 = sub_08806(20.0f);
        break;
    case 5:
        local_2 = sub_08806(20.0f);
        break;
    case 6:
        local_2 = sub_08806(15.0f);
        break;
    case 7:
        if (!sub_08B49()) {
            local_2 = sub_08806(10.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08634(local_2);
    end;
}

event_21(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 1028;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1000;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_08806(90.0f);
        break;
    case 1:
        local_2 = sub_08806(45.0f);
        break;
    case 2:
        local_2 = sub_08806(45.0f);
        break;
    case 3:
        local_2 = sub_08806(45.0f);
        break;
    case 4:
        local_2 = sub_08806(30.0f);
        break;
    case 5:
        local_2 = sub_08806(30.0f);
        break;
    case 6:
        local_2 = sub_08806(30.0f);
        break;
    case 7:
        if (!sub_08B49()) {
            local_2 = sub_08806(20.0f);
        }
        break;
    }
    sub_08634(local_2);
    end;
}

event_22(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1000;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1005;
    g[4107] = 0;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08806(45.0f);
        break;
    case 1:
        local_2 = sub_08806(30.0f);
        break;
    case 2:
        local_2 = sub_08806(20.0f);
        break;
    case 3:
        DispatchLevelDataField(30, 0.99f);
        local_2 = sub_08806(20.0f);
        break;
    case 4:
        DispatchLevelDataField(30, 0.99f);
        local_2 = sub_08806(20.0f);
        break;
    case 5:
        DispatchLevelDataField(30, 0.99f);
        local_2 = sub_08806(20.0f);
        break;
    case 6:
        if (!sub_08B49()) {
            local_2 = sub_08806(20.0f);
        }
        break;
    case 7:
        if (!sub_08B49()) {
            local_2 = sub_08806(20.0f);
        }
        break;
    }
    sub_08634(local_2);
    end;
}

event_23(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1000;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 10 + 11);
        local_2 = sub_08806(45.0f);
        break;
    case 1:
        local_2 = sub_088FE(30.0f);
        break;
    case 2:
        local_2 = sub_08806(30.0f);
        break;
    case 3:
        DispatchLevelDataField(30, 0.99f);
        local_2 = sub_08806(30.0f);
        break;
    case 4:
        DispatchLevelDataField(30, 0.99f);
        local_2 = sub_08806(1.0f);
        break;
    case 5:
        DispatchLevelDataField(30, 0.99f);
        local_2 = sub_08806(1.0f);
        break;
    case 6:
        if (!sub_08B49()) {
            local_2 = sub_08806(30.0f);
        }
        break;
    case 7:
        if (!sub_08B49()) {
            local_2 = sub_08806(30.0f);
        }
        break;
    }
    sub_08634(local_2);
    end;
}

event_24(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1000;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 10 + 11);
        local_2 = sub_08806(45.0f);
        break;
    case 1:
        local_2 = sub_088FE(30.0f);
        break;
    case 2:
        local_2 = sub_08806(30.0f);
        break;
    case 3:
        local_2 = sub_08806(30.0f);
        break;
    case 4:
        local_2 = sub_08806(30.0f);
        break;
    case 5:
        local_2 = sub_08806(30.0f);
        break;
    case 6:
        if (!sub_08B49()) {
            local_2 = sub_08806(30.0f);
        }
        break;
    case 7:
        if (!sub_08B49()) {
            local_2 = sub_08806(30.0f);
        }
        break;
    }
    sub_08634(local_2);
    end;
}

event_25(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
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
    sub_085CE();
    local_3 = GetLevelDataValue(11, 0);
    if (local_3 >= 2) {
        if (GetLevelDataValue(13, arg0) + 700 < g[4110]) {
            ForwardArraySlotField0x9C(arg0, 37465);
            sub_09259(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 10 + 4);
        local_2 = sub_08806(90.0f);
        break;
    case 1:
        local_2 = sub_08806(60.0f);
        break;
    case 2:
        local_2 = sub_08806(45.0f);
        break;
    case 3:
        local_2 = sub_08806(30.0f);
        break;
    case 4:
        local_2 = sub_08A7D(20.0f);
        break;
    case 5:
        local_2 = sub_08A7D(10.0f);
        break;
    case 6:
        local_2 = sub_08A7D(10.0f);
        break;
    case 7:
        if (!sub_08B49()) {
            local_2 = sub_08A7D(180.0f);
        }
        break;
    }
    sub_08634(local_2);
    end;
}

event_26(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 1029;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1000;
    g[4108] = 0;
    sub_085CE();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_08806(90.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_08806(30.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_08806(45.0f);
        break;
    case 3:
        g[4108] = 0;
        local_2 = sub_08806(1.0f);
        break;
    case 4:
        local_2 = sub_08806(30.0f);
        break;
    case 5:
        local_2 = sub_08806(30.0f);
        break;
    case 6:
        if (!sub_08B49()) {
            local_2 = sub_08806(15.0f);
        }
        break;
    case 7:
        if (!sub_08B49()) {
            local_2 = sub_08806(15.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08634(local_2);
    end;
}

event_27(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1020;
    g[4103] = 1000;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 49;
    g[4107] = 0;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08806(180.0f);
        break;
    case 1:
        local_2 = sub_08806(180.0f);
        break;
    case 2:
        local_2 = sub_08806(20.0f);
        break;
    case 3:
        local_2 = sub_08A7D(20.0f);
        break;
    case 4:
        local_2 = sub_08A7D(10.0f);
        break;
    case 5:
        local_2 = sub_08A7D(10.0f);
        break;
    case 6:
        local_2 = sub_08A7D(10.0f);
        break;
    case 7:
        if (!sub_08B49()) {
            local_2 = sub_08A7D(180.0f);
        }
        break;
    }
    sub_08634(local_2);
    end;
}

event_28(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1004;
    g[4103] = 0;
    g[4104] = 1029;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1009;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 22.0f;
        local_2 = sub_08806(60.0f);
        break;
    case 1:
        local_2 = sub_08806(180.0f);
        break;
    case 2:
        g[4108] = 10.0f;
        local_2 = sub_08806(45.0f);
        break;
    case 3:
        local_2 = sub_08806(10.0f);
        break;
    case 4:
        local_2 = sub_08806(30.0f);
        break;
    case 5:
        local_2 = sub_08806(30.0f);
        break;
    case 6:
        local_2 = sub_08806(30.0f);
        break;
    case 7:
        if (!sub_08B49()) {
            local_2 = sub_08806(20.0f);
        }
        break;
    }
    sub_08634(local_2);
    end;
}

event_29(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1000;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_08806(20.0f);
        break;
    case 1:
        local_2 = sub_088FE(30.0f);
        break;
    case 2:
        local_2 = sub_08806(30.0f);
        break;
    case 3:
        local_2 = sub_08806(30.0f);
        break;
    case 4:
        local_2 = sub_08806(30.0f);
        break;
    case 5:
        local_2 = sub_08806(30.0f);
        break;
    case 6:
        if (!sub_08B49()) {
            local_2 = sub_08806(30.0f);
        }
        break;
    case 7:
        if (!sub_08B49()) {
            local_2 = sub_08806(30.0f);
        }
        break;
    }
    sub_08634(local_2);
    end;
}

event_30(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.95f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.04f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1000;
    g[4103] = 1029;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 49;
    g[4108] = 14.0f;
    sub_085CE();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    if (local_3 >= 2) {
        if (GetLevelDataValue(13, arg0) + 700 < g[4110]) {
            ForwardArraySlotField0x9C(arg0, 37465);
            sub_09259(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_08806(40.0f);
        break;
    case 1:
        g[4108] = 14.0f;
        local_2 = sub_08806(30.0f);
        break;
    case 2:
        g[4108] = 14.0f;
        local_2 = sub_08806(30.0f);
        break;
    case 3:
        g[4108] = 14.0f;
        local_2 = sub_08806(30.0f);
        break;
    case 4:
        local_2 = sub_08806(15.0f);
        break;
    case 5:
        local_2 = sub_08806(15.0f);
        break;
    case 6:
        local_2 = sub_08A7D(15.0f);
        break;
    case 7:
        if (!sub_08B49()) {
            local_2 = sub_08A7D(180.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08634(local_2);
    end;
}

event_31(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 1029;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1009;
    g[4107] = 1020;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08806(180.0f);
        break;
    case 1:
        g[4108] = 10.0f;
        local_2 = sub_08806(45.0f);
        break;
    case 2:
        local_2 = sub_08806(180.0f);
        break;
    case 3:
        local_2 = sub_08A7D(20.0f);
        break;
    case 4:
        local_2 = sub_08A7D(10.0f);
        break;
    case 5:
        local_2 = sub_08A7D(10.0f);
        break;
    case 6:
        local_2 = sub_08A7D(10.0f);
        break;
    case 7:
        if (!sub_08B49()) {
            local_2 = sub_08A7D(180.0f);
        }
        break;
    }
    sub_08634(local_2);
    end;
}

event_32(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1000;
    g[4103] = 1029;
    g[4104] = 1020;
    g[4105] = 0;
    g[4106] = 1009;
    g[4107] = 0;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08806(180.0f);
        break;
    case 1:
        local_2 = sub_08806(45.0f);
        break;
    case 2:
        local_2 = sub_08806(45.0f);
        break;
    case 3:
        local_2 = sub_08A7D(180.0f);
        break;
    case 4:
        local_2 = sub_08A7D(30.0f);
        break;
    case 5:
        local_2 = sub_08A7D(10.0f);
        break;
    case 6:
        local_2 = sub_08A7D(10.0f);
        break;
    case 7:
        if (!sub_08B49()) {
            local_2 = sub_08A7D(180.0f);
        }
        break;
    }
    sub_08634(local_2);
    end;
}

event_33(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1004;
    g[4103] = 1029;
    g[4104] = 1028;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1000;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 10.0f;
        local_2 = sub_08806(90.0f);
        break;
    case 1:
        g[4108] = 10.0f;
        local_2 = sub_08806(60.0f);
        break;
    case 2:
        local_2 = sub_08806(1.0f);
        break;
    case 3:
        local_2 = sub_08806(1.0f);
        break;
    case 4:
        local_2 = sub_08806(30.0f);
        break;
    case 5:
        local_2 = sub_08806(30.0f);
        break;
    case 6:
        local_2 = sub_08806(30.0f);
        break;
    case 7:
        local_2 = sub_08806(20.0f);
        break;
    }
    sub_08634(local_2);
    end;
}

event_34(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1000;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08806(30.0f);
        break;
    case 1:
        g[4108] = 10.0f;
        local_2 = sub_088FE(40.0f);
        break;
    case 2:
        g[4108] = 10.0f;
        local_2 = sub_08806(40.0f);
        break;
    case 3:
        local_2 = sub_08806(30.0f);
        break;
    case 4:
        local_2 = sub_08806(30.0f);
        break;
    case 5:
        local_2 = sub_08806(30.0f);
        break;
    case 6:
        if (!sub_08B49()) {
            local_2 = sub_08806(30.0f);
        }
        break;
    case 7:
        if (!sub_08B49()) {
            local_2 = sub_08806(30.0f);
        }
        break;
    }
    sub_08634(local_2);
    end;
}

event_35(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1004;
    g[4103] = 1029;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1000;
    g[4108] = 14.0f;
    sub_085CE();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        DispatchLevelDataField(30, 0.97f);
        g[4108] = 20.0f;
        local_2 = sub_08806(60.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_08806(200.0f);
        break;
    case 2:
        g[4108] = 8.0f;
        local_2 = sub_08806(30.0f);
        break;
    case 3:
        g[4108] = 0;
        local_2 = sub_08806(10.0f);
        break;
    case 4:
        local_2 = sub_08806(10.0f);
        break;
    case 5:
        if (!sub_08B49()) {
            local_2 = sub_08806(15.0f);
        }
        break;
    case 6:
        if (!sub_08B49()) {
            local_2 = sub_08A7D(15.0f);
        }
        break;
    case 7:
        if (!sub_08B49()) {
            local_2 = sub_08A7D(10.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08634(local_2);
    end;
}

event_36(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 49;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1000;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08806(90.0f);
        break;
    case 1:
        local_2 = sub_08806(90.0f);
        break;
    case 2:
        local_2 = sub_08806(90.0f);
        break;
    case 3:
        local_2 = sub_08A7D(20.0f);
        break;
    case 4:
        local_2 = sub_08A7D(10.0f);
        break;
    case 5:
        local_2 = sub_08A7D(10.0f);
        break;
    case 6:
        if (!sub_08B49()) {
            local_2 = sub_08A7D(10.0f);
        }
        break;
    case 7:
        if (!sub_08B49()) {
            local_2 = sub_08A7D(180.0f);
        }
        break;
    }
    sub_08634(local_2);
    end;
}

event_37(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 1029;
    g[4104] = 1028;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1000;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_08806(90.0f);
        break;
    case 1:
        local_2 = sub_08806(45.0f);
        break;
    case 2:
        DispatchLevelDataField(30, ForwardFloatAdd(0.8f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.09f)));
        g[4108] = 10.0f;
        local_2 = sub_08806(60.0f);
        break;
    case 3:
        DispatchLevelDataField(30, ForwardFloatAdd(0.9f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
        local_2 = sub_08806(45.0f);
        break;
    case 4:
        DispatchLevelDataField(30, 0.99f);
        local_2 = sub_08806(1.0f);
        break;
    case 5:
        local_2 = sub_08806(30.0f);
        break;
    case 6:
        local_2 = sub_08806(30.0f);
        break;
    case 7:
        if (!sub_08B49()) {
            local_2 = sub_08806(20.0f);
        }
        break;
    }
    sub_08634(local_2);
    end;
}

event_38(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1000;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 15.0f;
        local_2 = sub_08806(45.0f);
        break;
    case 1:
        DispatchLevelDataField(30, ForwardFloatAdd(0.89f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
        local_2 = sub_088FE(30.0f);
        break;
    case 2:
        local_2 = sub_08806(30.0f);
        break;
    case 3:
        local_2 = sub_08806(30.0f);
        break;
    case 4:
        local_2 = sub_08806(30.0f);
        break;
    case 5:
        local_2 = sub_08806(30.0f);
        break;
    case 6:
        if (!sub_08B49()) {
            local_2 = sub_08806(30.0f);
        }
        break;
    case 7:
        if (!sub_08B49()) {
            local_2 = sub_08806(30.0f);
        }
        break;
    }
    sub_08634(local_2);
    end;
}

event_39(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.99f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1007;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1029;
    g[4108] = 0;
    sub_085CE();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_08806(45.0f);
        break;
    case 1:
        DispatchLevelDataField(30, ForwardFloatAdd(0.9f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.09f)));
        g[4108] = 0;
        local_2 = sub_08806(45.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_08806(45.0f);
        break;
    case 3:
        DispatchLevelDataField(30, 0.95f);
        g[4108] = 0;
        local_2 = sub_08806(45.0f);
        break;
    case 4:
        DispatchLevelDataField(30, 0.8f);
        local_2 = sub_08806(30.0f);
        break;
    case 5:
        local_2 = sub_08806(1.0f);
        break;
    case 6:
        local_2 = sub_08806(30.0f);
        break;
    case 7:
        if (!sub_08B49()) {
            local_2 = sub_08806(30.0f);
        }
        break;
    }
    sub_08634(local_2);
    end;
}

event_40(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1020;
    g[4103] = 1000;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1028;
    g[4107] = 1009;
    g[4108] = 18.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08806(60.0f);
        break;
    case 1:
        local_2 = sub_08806(60.0f);
        break;
    case 2:
        local_2 = sub_08806(60.0f);
        break;
    case 3:
        local_2 = sub_08A7D(20.0f);
        break;
    case 4:
        local_2 = sub_08A7D(10.0f);
        break;
    case 5:
        local_2 = sub_08A7D(10.0f);
        break;
    case 6:
        if (!sub_08B49()) {
            local_2 = sub_08A7D(10.0f);
        }
        break;
    case 7:
        if (!sub_08B49()) {
            local_2 = sub_08A7D(180.0f);
        }
        break;
    }
    sub_08634(local_2);
    end;
}

event_41(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 1030;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1000;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 15.0f;
        local_2 = sub_08806(90.0f);
        break;
    case 1:
        local_2 = sub_08806(30.0f);
        break;
    case 2:
        local_2 = sub_08806(45.0f);
        break;
    case 3:
        DispatchLevelDataField(30, 0.95f);
        g[4108] = 25.0f;
        local_2 = sub_08806(60.0f);
        break;
    case 4:
        DispatchLevelDataField(30, 0.99f);
        local_2 = sub_08806(1.0f);
        break;
    case 5:
        DispatchLevelDataField(30, 0.99f);
        local_2 = sub_08806(15.0f);
        break;
    case 6:
        if (!sub_08B49()) {
            local_2 = sub_08806(30.0f);
        }
        break;
    case 7:
        if (!sub_08B49()) {
            local_2 = sub_08806(20.0f);
        }
        break;
    }
    sub_08634(local_2);
    end;
}

event_42(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 1005;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1000;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_08806(45.0f);
        break;
    case 1:
        DispatchLevelDataField(30, 0.99f);
        local_2 = sub_088FE(30.0f);
        break;
    case 2:
        local_2 = sub_08806(30.0f);
        break;
    case 3:
        DispatchLevelDataField(30, 0.95f);
        local_2 = sub_08806(30.0f);
        break;
    case 4:
        DispatchLevelDataField(30, 0.95f);
        local_2 = sub_08806(30.0f);
        break;
    case 5:
        DispatchLevelDataField(30, 0.95f);
        local_2 = sub_08806(30.0f);
        break;
    case 6:
        local_2 = sub_08806(30.0f);
        break;
    case 7:
        if (!sub_08B49()) {
            local_2 = sub_08806(30.0f);
        }
        break;
    }
    sub_08634(local_2);
    end;
}

event_43(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1000;
    g[4103] = 1029;
    g[4104] = 1004;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 49;
    g[4108] = 0;
    sub_085CE();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_08806(180.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_08806(180.0f);
        break;
    case 2:
        DispatchLevelDataField(30, ForwardFloatAdd(0.85f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
        g[4108] = 15.0f;
        local_2 = sub_08806(30.0f);
        break;
    case 3:
        local_2 = sub_08806(30.0f);
        break;
    case 4:
        local_2 = sub_08806(30.0f);
        break;
    case 5:
        local_2 = sub_08806(20.0f);
        break;
    case 6:
        if (!sub_08B49()) {
            local_2 = sub_08806(20.0f);
        }
        break;
    case 7:
        if (!sub_08B49()) {
            local_2 = sub_08806(180.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08634(local_2);
    end;
}

event_44(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.99f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1028;
    g[4107] = 1009;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08806(180.0f);
        break;
    case 1:
        g[4108] = 18.0f;
        local_2 = sub_08806(180.0f);
        break;
    case 2:
        local_2 = sub_08806(60.0f);
        break;
    case 3:
        local_2 = sub_08806(10.0f);
        break;
    case 4:
        local_2 = sub_08806(30.0f);
        break;
    case 5:
        local_2 = sub_08806(30.0f);
        break;
    case 6:
        if (!sub_08B49()) {
            local_2 = sub_08806(20.0f);
        }
        break;
    case 7:
        if (!sub_08B49()) {
            local_2 = sub_08806(15.0f);
        }
        break;
    }
    sub_08634(local_2);
    end;
}

event_45(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 1028;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1000;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 5.0f;
        local_2 = sub_08806(90.0f);
        break;
    case 1:
        DispatchLevelDataField(30, ForwardFloatAdd(0.9f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
        local_2 = sub_08806(45.0f);
        break;
    case 2:
        local_2 = sub_08806(30.0f);
        break;
    case 3:
        local_2 = sub_08806(45.0f);
        break;
    case 4:
        local_2 = sub_08806(30.0f);
        break;
    case 5:
        local_2 = sub_08806(30.0f);
        break;
    case 6:
        if (!sub_08B49()) {
            local_2 = sub_08806(30.0f);
        }
        break;
    case 7:
        if (!sub_08B49()) {
            local_2 = sub_08806(20.0f);
        }
        break;
    }
    sub_08634(local_2);
    end;
}

sub_0B81C() {
    var local_2, local_3, local_4, local_5, local_6, local_7;
    local_4 = GetLevelDataValue(14, 0);
    local_6 = GetLevelDataValue(10, 0);
    local_7 = GetLevelDataValue(9, 0);
    if (local_7 == 1 && local_6 == 2) {
        g[4112] = 73;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
                switch (local_3) {
                case 0:
                    local_5 = 38490;
                    break;
                case 1:
                    local_5 = 38490;
                    break;
                case 2:
                    local_5 = 39158;
                    break;
                case 3:
                    local_5 = 38814;
                    break;
                case 4:
                    local_5 = 39158;
                    break;
                case 5:
                    local_5 = 38155;
                    break;
                case 6:
                    local_5 = 38490;
                    break;
                case 7:
                    local_5 = 38155;
                    break;
                case 8:
                    local_5 = 38814;
                    break;
                case 9:
                    local_5 = 38814;
                    break;
                case 10:
                    local_5 = 39158;
                    break;
                case 11:
                    local_5 = 38490;
                    break;
                case 12:
                    local_5 = 38814;
                    break;
                case 13:
                    local_5 = 38814;
                    break;
                case 14:
                    local_5 = 39158;
                    break;
                case 15:
                    local_5 = 38814;
                    break;
                case 16:
                    local_5 = 38155;
                    break;
                case 17:
                    local_5 = 38814;
                    break;
                case 18:
                    local_5 = 38155;
                    break;
                case 19:
                    local_5 = 38814;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 1 && local_6 == 3) {
        g[4112] = 74;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
                switch (local_3) {
                case 0:
                    local_5 = 40892;
                    break;
                case 1:
                    local_5 = 40892;
                    break;
                case 2:
                    local_5 = 41208;
                    break;
                case 3:
                    local_5 = 41208;
                    break;
                case 4:
                    local_5 = 40230;
                    break;
                case 5:
                    local_5 = 38490;
                    break;
                case 6:
                    local_5 = 41208;
                    break;
                case 7:
                    local_5 = 38490;
                    break;
                case 8:
                    local_5 = 41208;
                    break;
                case 9:
                    local_5 = 38490;
                    break;
                case 10:
                    local_5 = 40230;
                    break;
                case 11:
                    local_5 = 41208;
                    break;
                case 12:
                    local_5 = 40230;
                    break;
                case 13:
                    local_5 = 40230;
                    break;
                case 14:
                    local_5 = 41208;
                    break;
                case 15:
                    local_5 = 38490;
                    break;
                case 16:
                    local_5 = 40230;
                    break;
                case 17:
                    local_5 = 40230;
                    break;
                case 18:
                    local_5 = 40230;
                    break;
                case 19:
                    local_5 = 41208;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 2 && local_6 == 1) {
        g[4112] = 75;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
                switch (local_3) {
                case 0:
                    local_5 = 42555;
                    break;
                case 1:
                    local_5 = 42555;
                    break;
                case 2:
                    local_5 = 42864;
                    break;
                case 3:
                    local_5 = 42864;
                    break;
                case 4:
                    local_5 = 42555;
                    break;
                case 5:
                    local_5 = 42555;
                    break;
                case 6:
                    local_5 = 42864;
                    break;
                case 7:
                    local_5 = 42864;
                    break;
                case 8:
                    local_5 = 42251;
                    break;
                case 9:
                    local_5 = 42555;
                    break;
                case 10:
                    local_5 = 42864;
                    break;
                case 11:
                    local_5 = 42864;
                    break;
                case 12:
                    local_5 = 42555;
                    break;
                case 13:
                    local_5 = 42555;
                    break;
                case 14:
                    local_5 = 42251;
                    break;
                case 15:
                    local_5 = 42864;
                    break;
                case 16:
                    local_5 = 42555;
                    break;
                case 17:
                    local_5 = 41941;
                    break;
                case 18:
                    local_5 = 42555;
                    break;
                case 19:
                    local_5 = 42864;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 2 && local_6 == 3) {
        g[4112] = 76;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
                switch (local_3) {
                case 0:
                    local_5 = 43878;
                    break;
                case 1:
                    local_5 = 43878;
                    break;
                case 2:
                    local_5 = 44297;
                    break;
                case 3:
                    local_5 = 44297;
                    break;
                case 4:
                    local_5 = 43188;
                    break;
                case 5:
                    local_5 = 43878;
                    break;
                case 6:
                    local_5 = 44297;
                    break;
                case 7:
                    local_5 = 43188;
                    break;
                case 8:
                    local_5 = 44297;
                    break;
                case 9:
                    local_5 = 43878;
                    break;
                case 10:
                    local_5 = 44297;
                    break;
                case 11:
                    local_5 = 43878;
                    break;
                case 12:
                    local_5 = 43188;
                    break;
                case 13:
                    local_5 = 43188;
                    break;
                case 14:
                    local_5 = 43188;
                    break;
                case 15:
                    local_5 = 43878;
                    break;
                case 16:
                    local_5 = 44297;
                    break;
                case 17:
                    local_5 = 43188;
                    break;
                case 18:
                    local_5 = 43878;
                    break;
                case 19:
                    local_5 = 43188;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 3 && local_6 == 1) {
        g[4112] = 77;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
                switch (local_3) {
                case 0:
                    local_5 = 45358;
                    break;
                case 1:
                    local_5 = 45358;
                    break;
                case 2:
                    local_5 = 45714;
                    break;
                case 3:
                    local_5 = 44654;
                    break;
                case 4:
                    local_5 = 45714;
                    break;
                case 5:
                    local_5 = 44654;
                    break;
                case 6:
                    local_5 = 45358;
                    break;
                case 7:
                    local_5 = 45714;
                    break;
                case 8:
                    local_5 = 45358;
                    break;
                case 9:
                    local_5 = 44654;
                    break;
                case 10:
                    local_5 = 44654;
                    break;
                case 11:
                    local_5 = 45358;
                    break;
                case 12:
                    local_5 = 44654;
                    break;
                case 13:
                    local_5 = 45714;
                    break;
                case 14:
                    local_5 = 45358;
                    break;
                case 15:
                    local_5 = 44654;
                    break;
                case 16:
                    local_5 = 45358;
                    break;
                case 17:
                    local_5 = 45714;
                    break;
                case 18:
                    local_5 = 45358;
                    break;
                case 19:
                    local_5 = 44654;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else {
        g[4112] = 78;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
                switch (local_3) {
                case 0:
                    local_5 = 46776;
                    break;
                case 1:
                    local_5 = 46776;
                    break;
                case 2:
                    local_5 = 39523;
                    break;
                case 3:
                    local_5 = 46776;
                    break;
                case 4:
                    local_5 = 46068;
                    break;
                case 5:
                    local_5 = 39523;
                    break;
                case 6:
                    local_5 = 46776;
                    break;
                case 7:
                    local_5 = 46068;
                    break;
                case 8:
                    local_5 = 39523;
                    break;
                case 9:
                    local_5 = 39523;
                    break;
                case 10:
                    local_5 = 46776;
                    break;
                case 11:
                    local_5 = 46776;
                    break;
                case 12:
                    local_5 = 39523;
                    break;
                case 13:
                    local_5 = 46068;
                    break;
                case 14:
                    local_5 = 39523;
                    break;
                case 15:
                    local_5 = 46068;
                    break;
                case 16:
                    local_5 = 46068;
                    break;
                case 17:
                    local_5 = 46068;
                    break;
                case 18:
                    local_5 = 46776;
                    break;
                case 19:
                    local_5 = 39523;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    }
    return;
}
