// fire2.db: 32 events, 35 subroutines (tools/kerovm_decompile.py)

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

sub_009BD(arg0) {
    var local_2, local_3, local_4;
    local_3 = ForwardAllocActor(5, arg0, 1 | HI);
    if (local_3) {
        local_4 = AllocRenderSlotEntry(arg0, 9, 0);
        if (!local_4) {
            ForwardPoolFieldToReleaseNode(local_3);
            local_3 = 0;
        } else {
            SetBitFlagOnIndirectPtr1(local_3, 0x100000);
            ClearBitFlagOnIndirectPtr1(local_3, 64);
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
    local_3 = ForwardAllocActor(5, arg0, 1 | HI);
    if (local_3) {
        local_4 = AllocRenderSlotEntry(arg0, 9, 0);
        if (!local_4) {
            ForwardPoolFieldToReleaseNode(local_3);
            local_3 = 0;
        } else {
            SetBitFlagOnIndirectPtr1(local_3, 0x100000);
            ClearBitFlagOnIndirectPtr1(local_3, 64);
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
    InitFly(arg0, 3, SetResultToSmallRandom() % 1);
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
            sub_05458();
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 22.91f, 0.5f, 14.6f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 22.91f, 0.5f, 14.6f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 22.91f, 0.5f, 14.6f);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 78.78f, 1.1f, 45.23f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 78.78f, 1.1f, 45.23f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 78.78f, 1.1f, 45.23f);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 21.15f, 1.5f, 80.59f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 21.15f, 1.5f, 80.59f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 21.15f, 1.5f, 80.59f);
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
        ForwardAxisAngleToSceneRotation(-0.983f, -0.136f, -0.114f, 0.259f);
        SetVecXYZ(22.73f, 1.94f, 11.5f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 22.73f, 1.94f, 11.5f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 22.73f, 1.94f, 11.5f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 22.73f, 1.94f, 11.5f);
        }
        break;
    case 2:
        ForwardAxisAngleToSceneRotation(-0.334f, 0.925f, -0.176f, 0.862f);
        SetVecXYZ(81.09f, 2.46f, 43.02f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 81.09f, 2.46f, 43.02f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 81.09f, 2.46f, 43.02f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 81.09f, 2.46f, 43.02f);
        }
        break;
    case 3:
        ForwardAxisAngleToSceneRotation(0.086f, 0.989f, -0.118f, 4.088f);
        SetVecXYZ(18.57f, 2.43f, 82.16f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 18.57f, 2.43f, 82.16f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 18.57f, 2.43f, 82.16f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 18.57f, 2.43f, 82.16f);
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
    case 9:
        sub_02F26(0, 0);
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

event_3(arg0, arg1) {
    AddToLevelTally(arg1);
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

event_5(arg0, arg1) {
    HitLilyPad(GetActor(126));
    end;
}

event_6(arg0, arg1) {
    HitLilyPad(GetActor(128));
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
    CheckAndMarkSlotFlag(GetActor(141));
    end;
}

event_9(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(142));
    end;
}

event_10(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(144));
    end;
}

event_11(arg0, arg1) {
    var local_4, local_5, local_6;
    if (CheckMusicEnabled()) {
        DispatchOneArgByFlag1(6, 1);
    }
    SetLevelDataField0x85F8(68);
    sub_02185();
    SetSkyDomePosition(44.0f, 0, 44.0f);
    sub_0A507();
    QueueActorSpawnB(GetActor(10), 69);
    ForwardFlagsToChain(GetActor(600), GetActor(601));
    InitActorCollisionShapeAndLevelExitCallback(50, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(51, ForwardFloatAdd(2.0f, 0.05f), 6.8f);
    InitActorCollisionShapeAndLevelExitCallback(52, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(53, ForwardFloatAdd(2.0f, 0.05f), 5.5f);
    InitActorCollisionShapeAndLevelExitCallback(54, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(89, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(90, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(118, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(119, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(120, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    local_4 = SetResultToSmallRandom() % 2 + 1;
    LoadPickedActors(116, local_4);
    if (local_4 == 1) {
        SetBitFlagOnIndirectPtr1(GetActor(117), 64 | 0x20000000);
    }
    PushCandidateActor(GetActor(50));
    PushCandidateActor(GetActor(51));
    PushCandidateActor(GetActor(52));
    PushCandidateActor(GetActor(53));
    PushCandidateActor(GetActor(54));
    PushCandidateActor(GetActor(89));
    PushCandidateActor(GetActor(90));
    PushCandidateActor(GetActor(118));
    PushCandidateActor(GetActor(119));
    PushCandidateActor(GetActor(120));
    PlaceActorsAtRandomCandidates(local_4);
    SetActorExtraDataField0x1CPacked(GetActor(152), 10);
    SetActorExtraDataField0x1CPacked(GetActor(153), 10);
    SetActorExtraDataField0x1CPacked(GetActor(154), 10);
    SetActorExtraDataField0x1CPacked(GetActor(155), 10);
    SetActorExtraDataField0x1CPacked(GetActor(156), 10);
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
    SetActorExtraDataField0x1CPacked(GetActor(167), 10);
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
    SetActorExtraDataField0x1CPacked(GetActor(178), 10);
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
    SetActorExtraDataField0x1CPacked(GetActor(189), 10);
    SetActorExtraDataField0x1CPacked(GetActor(190), 10);
    SetActorExtraDataField0x1CPacked(GetActor(191), 10);
    SetActorExtraDataField0x1CPacked(GetActor(192), 10);
    SetActorExtraDataField0x1CPacked(GetActor(193), 10);
    SetActorExtraDataField0x1CPacked(GetActor(194), 10);
    SetActorExtraDataField0x1CPacked(GetActor(195), 10);
    SetActorExtraDataField0x1CPacked(GetActor(196), 10);
    SetActorExtraDataField0x1CPacked(GetActor(197), 10);
    SetActorExtraDataField0x1CPacked(GetActor(198), 10);
    SetActorExtraDataField0x1CPacked(GetActor(199), 10);
    SetActorExtraDataField0x1CPacked(GetActor(200), 10);
    SetActorExtraDataField0x1CPacked(GetActor(201), 10);
    SetActorExtraDataField0x1CPacked(GetActor(202), 10);
    SetActorExtraDataField0x1CPacked(GetActor(203), 10);
    SetActorExtraDataField0x1CPacked(GetActor(204), 10);
    SetActorExtraDataField0x1CPacked(GetActor(205), 10);
    SetActorExtraDataField0x1CPacked(GetActor(206), 10);
    SetActorExtraDataField0x1CPacked(GetActor(207), 10);
    SetActorExtraDataField0x1CPacked(GetActor(208), 10);
    SetActorExtraDataField0x1CPacked(GetActor(209), 10);
    SetActorExtraDataField0x1CPacked(GetActor(210), 10);
    SetActorExtraDataField0x1CPacked(GetActor(211), 10);
    SetActorExtraDataField0x1CPacked(GetActor(56), 10);
    SetActorExtraDataField0x1CPacked(GetActor(57), 10);
    SetActorExtraDataField0x1CPacked(GetActor(61), 10);
    SetActorExtraDataField0x1CPacked(GetActor(82), 10);
    SetActorExtraDataField0x1CPacked(GetActor(79), 10);
    SetActorExtraDataField0x1CPacked(GetActor(70), 10);
    SetActorExtraDataField0x1CPacked(GetActor(228), 10);
    SetActorExtraDataField0x1CPacked(GetActor(229), 10);
    SetActorExtraDataField0x1CPacked(GetActor(230), 10);
    SetActorExtraDataField0x1CPacked(GetActor(231), 10);
    SetActorExtraDataField0x1CPacked(GetActor(232), 10);
    SetActorExtraDataField0x1CPacked(GetActor(295), 10);
    SetActorExtraDataField0x1CPacked(GetActor(296), 10);
    SetActorExtraDataField0x1CPacked(GetActor(318), 10);
    SetActorExtraDataField0x1CPacked(GetActor(319), 10);
    SetActorExtraDataField0x1CPacked(GetActor(320), 10);
    SetActorExtraDataField0x1CPacked(GetActor(321), 10);
    SetActorExtraDataField0x1CPacked(GetActor(322), 10);
    SetActorExtraDataField0x1CPacked(GetActor(323), 10);
    SetActorExtraDataField0x1CPacked(GetActor(324), 10);
    SetActorExtraDataField0x1CPacked(GetActor(325), 10);
    SetActorExtraDataField0x1CPacked(GetActor(326), 10);
    SetActorExtraDataField0x1CPacked(GetActor(327), 10);
    SetActorExtraDataField0x1CPacked(GetActor(328), 10);
    SetActorExtraDataField0x1CPacked(GetActor(329), 10);
    SetActorExtraDataField0x1CPacked(GetActor(330), 10);
    SetActorExtraDataField0x1CPacked(GetActor(331), 10);
    SetActorExtraDataField0x1CPacked(GetActor(332), 10);
    SetActorExtraDataField0x1CPacked(GetActor(333), 10);
    SetActorExtraDataField0x1CPacked(GetActor(334), 10);
    SetActorExtraDataField0x1CPacked(GetActor(335), 10);
    SetActorExtraDataField0x1CPacked(GetActor(336), 10);
    SetActorExtraDataField0x1CPacked(GetActor(337), 10);
    SetActorExtraDataField0x1CPacked(GetActor(338), 10);
    SetActorExtraDataField0x1CPacked(GetActor(339), 10);
    SetActorExtraDataField0x1CPacked(GetActor(55), 50);
    SetActorExtraDataField0x1CPacked(GetActor(58), 50);
    SetActorExtraDataField0x1CPacked(GetActor(59), 50);
    SetActorExtraDataField0x1CPacked(GetActor(60), 50);
    SetActorExtraDataField0x1CPacked(GetActor(62), 50);
    SetActorExtraDataField0x1CPacked(GetActor(63), 50);
    SetActorExtraDataField0x1CPacked(GetActor(64), 50);
    SetActorExtraDataField0x1CPacked(GetActor(65), 50);
    SetActorExtraDataField0x1CPacked(GetActor(66), 50);
    SetActorExtraDataField0x1CPacked(GetActor(67), 50);
    SetActorExtraDataField0x1CPacked(GetActor(68), 50);
    SetActorExtraDataField0x1CPacked(GetActor(69), 50);
    SetActorExtraDataField0x1CPacked(GetActor(80), 50);
    SetActorExtraDataField0x1CPacked(GetActor(81), 50);
    SetActorExtraDataField0x1CPacked(GetActor(83), 50);
    SetActorExtraDataField0x1CPacked(GetActor(84), 50);
    SetActorExtraDataField0x1CPacked(GetActor(85), 50);
    SetActorExtraDataField0x1CPacked(GetActor(86), 50);
    SetActorExtraDataField0x1CPacked(GetActor(87), 50);
    SetActorExtraDataField0x1CPacked(GetActor(88), 50);
    SetActorExtraDataField0x1CPacked(GetActor(91), 50);
    SetActorExtraDataField0x1CPacked(GetActor(92), 50);
    SetActorExtraDataField0x1CPacked(GetActor(93), 50);
    SetActorExtraDataField0x1CPacked(GetActor(94), 50);
    SetActorExtraDataField0x1CPacked(GetActor(95), 50);
    SetActorExtraDataField0x1CPacked(GetActor(96), 50);
    SetActorExtraDataField0x1CPacked(GetActor(97), 50);
    SetActorExtraDataField0x1CPacked(GetActor(98), 50);
    SetActorExtraDataField0x1CPacked(GetActor(99), 50);
    SetActorExtraDataField0x1CPacked(GetActor(100), 50);
    SetActorExtraDataField0x1CPacked(GetActor(101), 50);
    SetActorExtraDataField0x1CPacked(GetActor(102), 50);
    SetActorExtraDataField0x1CPacked(GetActor(103), 50);
    SetActorExtraDataField0x1CPacked(GetActor(104), 50);
    SetActorExtraDataField0x1CPacked(GetActor(105), 50);
    SetActorExtraDataField0x1CPacked(GetActor(106), 50);
    SetActorExtraDataField0x1CPacked(GetActor(107), 50);
    SetActorExtraDataField0x1CPacked(GetActor(108), 50);
    SetActorExtraDataField0x1CPacked(GetActor(109), 50);
    SetActorExtraDataField0x1CPacked(GetActor(110), 50);
    SetActorExtraDataField0x1CPacked(GetActor(101), 50);
    SetActorExtraDataField0x1CPacked(GetActor(102), 50);
    SetActorExtraDataField0x1CPacked(GetActor(103), 50);
    SetActorExtraDataField0x1CPacked(GetActor(104), 50);
    SetActorExtraDataField0x1CPacked(GetActor(105), 50);
    SetActorExtraDataField0x1CPacked(GetActor(106), 50);
    SetActorExtraDataField0x1CPacked(GetActor(107), 50);
    SetActorExtraDataField0x1CPacked(GetActor(108), 50);
    SetActorExtraDataField0x1CPacked(GetActor(109), 50);
    SetActorExtraDataField0x1CPacked(GetActor(110), 50);
    SetActorExtraDataField0x1CPacked(GetActor(111), 50);
    SetActorExtraDataField0x1CPacked(GetActor(129), 50);
    SetActorExtraDataField0x1CPacked(GetActor(130), 50);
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
    SetActorExtraDataField0x1CPacked(GetActor(224), 50);
    SetActorExtraDataField0x1CPacked(GetActor(225), 50);
    SetActorExtraDataField0x1CPacked(GetActor(226), 50);
    SetActorExtraDataField0x1CPacked(GetActor(227), 50);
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
    SetActorExtraDataField0x1CPacked(GetActor(254), 50);
    SetActorExtraDataField0x1CPacked(GetActor(255), 50);
    SetActorExtraDataField0x1CPacked(GetActor(256), 50);
    SetActorExtraDataField0x1CPacked(GetActor(257), 50);
    SetActorExtraDataField0x1CPacked(GetActor(258), 50);
    SetActorExtraDataField0x1CPacked(GetActor(259), 50);
    SetActorExtraDataField0x1CPacked(GetActor(263), 50);
    SetActorExtraDataField0x1CPacked(GetActor(264), 50);
    SetActorExtraDataField0x1CPacked(GetActor(265), 50);
    SetActorExtraDataField0x1CPacked(GetActor(266), 50);
    SetActorExtraDataField0x1CPacked(GetActor(267), 50);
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
    SetActorExtraDataField0x1CPacked(GetActor(287), 50);
    SetActorExtraDataField0x1CPacked(GetActor(288), 50);
    SetActorExtraDataField0x1CPacked(GetActor(289), 50);
    SetActorExtraDataField0x1CPacked(GetActor(290), 50);
    SetActorExtraDataField0x1CPacked(GetActor(291), 50);
    SetActorExtraDataField0x1CPacked(GetActor(292), 50);
    SetActorExtraDataField0x1CPacked(GetActor(293), 50);
    SetActorExtraDataField0x1CPacked(GetActor(294), 50);
    SetActorExtraDataField0x1CPacked(GetActor(112), 100);
    SetActorExtraDataField0x1CPacked(GetActor(260), 100);
    SetActorExtraDataField0x1CPacked(GetActor(261), 100);
    SetActorExtraDataField0x1CPacked(GetActor(262), 100);
    SetActorExtraDataField0x1CPacked(GetActor(149), 100);
    SetActorExtraDataField0x1CPacked(GetActor(150), 100);
    SetActorExtraDataField0x1CPacked(GetActor(151), 100);
    SetBitFlagOnIndirectPtr1(GetActor(149), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(150), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(151), 64 | 0x20000000);
    local_5 = GetLevelDataValue(10, 0);
    local_6 = GetLevelDataValue(9, 0);
    if (local_5 == 1 && local_6 == 2 || local_5 == 2 && local_6 == 1) {
        ClearBitFlagOnIndirectPtr1(GetActor(151), 64 | 0x20000000);
    } else if (local_5 == 1 && local_6 == 3 || local_5 == 3 && local_6 == 1) {
        ClearBitFlagOnIndirectPtr1(GetActor(150), 64 | 0x20000000);
    } else if (local_5 == 2 && local_6 == 3 || local_5 == 3 && local_6 == 2) {
        ClearBitFlagOnIndirectPtr1(GetActor(149), 64 | 0x20000000);
    }
    InitCloud(GetActor(71), 24846, 0, GetActor(71), GetActor(72), GetActor(73));
    sub_011D4(74);
    sub_011D4(75);
    sub_011D4(76);
    sub_011D4(77);
    sub_011D4(78);
    sub_011D4(113);
    sub_011D4(114);
    sub_011D4(115);
    sub_011D4(340);
    sub_011D4(341);
    ForwardSpawnParams5(GetActor(126), GetActor(128), 25245, 41.5f, 29.0f);
    ForwardSpawnParams5(GetActor(128), GetActor(126), 25566, 52.0f, 66.0f);
    AttachType8ControllerActor(GetActor(125), 1);
    AttachType8ControllerActor(GetActor(127), 1);
    SetLilyPadLaunch(GetActor(126), 2.0f, 45.0f);
    SetLilyPadLaunch(GetActor(128), 2.0f, 45.0f);
    SetLilyPadTextures(GetActor(126), GetActor(125), 121, 122, 123, 124);
    SetLilyPadTextures(GetActor(128), GetActor(127), 121, 122, 123, 124);
    sub_030A3();
    SpawnGimmickModels();
    InitMysterySpace(131, 342, 2.0f);
    InitMysterySpace(132, 343, 2.0f);
    InitMysterySpace(133, 344, 2.0f);
    InitMysterySpace(134, 345, 2.0f);
    InitMysterySpace(135, 346, 2.0f);
    InitMysterySpace(136, 347, 2.0f);
    sub_0073E();
    SetBitFlagOnIndirectPtr1(GetActor(145), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(146), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(148), 8192);
    ForwardSpawnParams1(GetActor(137), GetActor(141), 26506, 23.0f, 79.0f);
    ForwardSpawnParams1(GetActor(138), GetActor(142), 26506, 43.5f, 65.5f);
    ForwardSpawnParams1(GetActor(140), GetActor(144), 26506, 76.5f, 54.5f);
    end;
}

sub_07C75() {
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

sub_07CDB(arg0) {
    var local_2, local_3, local_4;
    if (arg0 >= 0) {
        DispatchLevelDataField(24, arg0);
        local_2 = ForwardLevelDataParams3(arg0, 0);
        local_3 = ForwardLevelDataParams3(arg0, 1);
        local_4 = ForwardLevelDataParams3(arg0, 2);
        ForwardVec3(local_2, local_3, local_4);
        sub_08346();
    } else {
        ForwardVec3FromLevelData();
        DispatchLevelDataField(24, -1);
        sub_0887E();
    }
    DispatchLevelDataField(20, 0);
    return;
}

sub_07D46(arg0) {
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

sub_07D99(arg0) {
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

sub_07E63(arg0) {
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

sub_07EAD(arg0) {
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
                if (!(!sub_07D46(local_7))) {
                    local_6 = DispatchLevelDataField(9, 0);
                    if (local_5 >= local_6 && sub_08276()) {
                        local_7 = sub_07E63(local_6) + sub_07D99(local_7);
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

sub_07FA5(arg0) {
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
                    if (sub_08276()) {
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

sub_081F0() {
    var local_2, local_3, local_4;
    local_3 = DispatchLevelDataField(18, 0);
    local_4 = DispatchLevelDataField(15, 0);
    if (local_3 > local_4) {
        if (ForwardFloatMul(local_4, 0.5f) > DispatchLevelDataField(12, 0)) {
            sub_0887E();
            g[4101] = DispatchLevelDataField(12, 0);
            if (ForwardFloatMul(local_4, 0.5f) < g[4101]) {
                if (sub_08346()) {
                    return 1;
                }
            }
        } else {
            local_2 = sub_08346();
        }
    } else {
        local_2 = 0;
    }
    return local_2;
}

sub_08276() {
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
        sub_086B7();
        local_3 = sub_08562();
    }
    DispatchLevelDataField(4, local_5);
    DispatchLevelDataField(5, local_6);
    local_2 = local_3;
    return local_2;
}

sub_08346() {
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
        sub_086B7();
        sub_083DD();
        sub_08778();
        CloseEventMessageWidget();
    }
    CloseEventMessageWidget();
    return;
}

sub_083DD() {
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
        sub_0868F(g[4101]);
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
            sub_08808();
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

sub_0868F(arg0) {
    var local_2;
    local_2 = DispatchLevelDataField(0, 0);
    if (fabsf(local_2) >= 0.5f) {
        DispatchLevelDataField(6, local_2);
    }
    return;
}

sub_086B7() {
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

sub_08778() {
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

sub_08808() {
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
            goto L08872;
        }
        if (local_2 < g[4097]) {
            goto L08872;
        }
        local_3 += 1;
    } while (local_3 < 30);
    local_5 = local_6;
L08872:
    DispatchLevelDataField(4, local_5);
    return;
}

sub_0887E() {
    var local_2, local_3, local_4, local_5;
    g[4097] = DispatchLevelDataField(9, 0);
    g[4101] = DispatchLevelDataField(12, 0);
    local_2 = g[4101];
    local_4 = DispatchLevelDataField(1, 0);
    do {
        local_3 = local_2;
        local_5 = local_4;
        local_4 = DispatchLevelDataField(7, -1.0f);
        sub_0868F(local_2);
        DispatchLevelDataField(21, 0);
        local_2 = DispatchLevelDataField(12, 0);
    } while (local_2 > local_3 && local_2 < g[4097]);
    DispatchLevelDataField(4, local_5);
    return;
}

event_12(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1027;
    g[4107] = 1028;
    g[4108] = 18.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 1:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 2:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 3:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 4:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 5:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 6:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 7:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    }
    sub_07CDB(1 | HI);
    end;
}

event_13(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1027;
    g[4107] = 1028;
    g[4108] = 18.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 1:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 2:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 3:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 4:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 5:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 6:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 7:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    }
    sub_07CDB(1 | HI);
    end;
}

event_14(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1000;
    g[4103] = 1029;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1027;
    g[4107] = 0;
    g[4108] = 14.0f;
    sub_07C75();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_07EAD(40.0f);
        break;
    case 1:
        g[4108] = 14.0f;
        local_2 = sub_07EAD(30.0f);
        break;
    case 2:
        g[4108] = 14.0f;
        local_2 = sub_07EAD(30.0f);
        break;
    case 3:
        g[4108] = 14.0f;
        local_2 = sub_07EAD(30.0f);
        break;
    case 4:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(15.0f);
        }
        break;
    case 5:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(15.0f);
        }
        break;
    case 6:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(15.0f);
        }
        break;
    case 7:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(15.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_07CDB(local_2);
    end;
}

event_15(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 1028;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1027;
    g[4107] = 0;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_07EAD(60.0f);
        break;
    case 1:
        local_2 = sub_07EAD(45.0f);
        break;
    case 2:
        local_2 = sub_07EAD(45.0f);
        break;
    case 3:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(45.0f);
        }
        break;
    case 4:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(30.0f);
        }
        break;
    case 5:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(30.0f);
        }
        break;
    case 6:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(30.0f);
        }
        break;
    case 7:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(20.0f);
        }
        break;
    }
    sub_07CDB(local_2);
    end;
}

event_16(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 31;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_07EAD(180.0f);
        break;
    case 1:
        local_2 = sub_07EAD(180.0f);
        break;
    case 2:
        local_2 = sub_07EAD(180.0f);
        break;
    case 3:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(20.0f);
        }
        break;
    case 4:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 5:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 6:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 7:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(180.0f);
        }
        break;
    }
    sub_07CDB(local_2);
    end;
}

event_17(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 0;
    g[4107] = 0;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 10 + 11);
        local_2 = sub_07EAD(50.0f);
        break;
    case 1:
        if (!sub_081F0()) {
            local_2 = sub_07FA5(30.0f);
        }
        break;
    case 2:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(30.0f);
        }
        break;
    case 3:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(30.0f);
        }
        break;
    case 4:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(30.0f);
        }
        break;
    case 5:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(30.0f);
        }
        break;
    case 6:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(30.0f);
        }
        break;
    case 7:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(30.0f);
        }
        break;
    }
    sub_07CDB(local_2);
    end;
}

event_18(arg0, arg1) {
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
    sub_07C75();
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 10 + 4);
        local_2 = sub_07EAD(90.0f);
        break;
    case 1:
        local_2 = sub_07EAD(60.0f);
        break;
    case 2:
        local_2 = sub_07EAD(45.0f);
        break;
    case 3:
        local_2 = sub_07EAD(30.0f);
        break;
    case 4:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(20.0f);
        }
        break;
    case 5:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 6:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 7:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(15.0f);
        }
        break;
    }
    sub_07CDB(local_2);
    end;
}

event_19(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.95f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.04f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1011;
    g[4103] = 1000;
    g[4104] = 1029;
    g[4105] = 0;
    g[4106] = 1027;
    g[4107] = 0;
    g[4108] = 14.0f;
    sub_07C75();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_07EAD(45.0f);
        break;
    case 1:
        g[4108] = 14.0f;
        local_2 = sub_07EAD(30.0f);
        break;
    case 2:
        g[4108] = 14.0f;
        local_2 = sub_07EAD(30.0f);
        break;
    case 3:
        g[4108] = 14.0f;
        local_2 = sub_07EAD(30.0f);
        break;
    case 4:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(15.0f);
        }
        break;
    case 5:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(15.0f);
        }
        break;
    case 6:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(15.0f);
        }
        break;
    case 7:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(15.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_07CDB(local_2);
    end;
}

event_20(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 31;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_07EAD(180.0f);
        break;
    case 1:
        local_2 = sub_07EAD(180.0f);
        break;
    case 2:
        local_2 = sub_07EAD(180.0f);
        break;
    case 3:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(20.0f);
        }
        break;
    case 4:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 5:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 6:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 7:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(180.0f);
        }
        break;
    }
    sub_07CDB(local_2);
    end;
}

event_21(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 1028;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1027;
    g[4107] = 0;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_07EAD(60.0f);
        break;
    case 1:
        local_2 = sub_07EAD(120.0f);
        break;
    case 2:
        local_2 = sub_07EAD(45.0f);
        break;
    case 3:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(45.0f);
        }
        break;
    case 4:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(30.0f);
        }
        break;
    case 5:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(30.0f);
        }
        break;
    case 6:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(30.0f);
        }
        break;
    case 7:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(20.0f);
        }
        break;
    }
    sub_07CDB(local_2);
    end;
}

event_22(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1027;
    g[4103] = 1000;
    g[4104] = 1029;
    g[4105] = 1028;
    g[4106] = 1030;
    g[4107] = 0;
    g[4108] = 0;
    sub_07C75();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_07EAD(90.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_07EAD(180.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_07EAD(50.0f);
        break;
    case 3:
        g[4108] = 0;
        local_2 = sub_07EAD(45.0f);
        break;
    case 4:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(20.0f);
        }
        break;
    case 5:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(20.0f);
        }
        break;
    case 6:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(15.0f);
        }
        break;
    case 7:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(15.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_07CDB(local_2);
    end;
}

event_23(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 31;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_07EAD(180.0f);
        break;
    case 1:
        local_2 = sub_07EAD(180.0f);
        break;
    case 2:
        local_2 = sub_07EAD(180.0f);
        break;
    case 3:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(20.0f);
        }
        break;
    case 4:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 5:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 6:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 7:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(180.0f);
        }
        break;
    }
    sub_07CDB(local_2);
    end;
}

event_24(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.93f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.06f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 1028;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1027;
    g[4107] = 0;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        DispatchLevelDataField(30, ForwardFloatAdd(0.9f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.09f)));
        local_2 = sub_07EAD(60.0f);
        break;
    case 1:
        local_2 = sub_07EAD(45.0f);
        break;
    case 2:
        local_2 = sub_07EAD(45.0f);
        break;
    case 3:
        g[4108] = 10.0f;
        local_2 = sub_07EAD(1.0f);
        break;
    case 4:
        local_2 = sub_07EAD(30.0f);
        break;
    case 5:
        local_2 = sub_07EAD(30.0f);
        break;
    case 6:
        local_2 = sub_07EAD(30.0f);
        break;
    case 7:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(20.0f);
        }
        break;
    }
    sub_07CDB(local_2);
    end;
}

event_25(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 0;
    g[4107] = 0;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 10 + 11);
        local_2 = sub_07EAD(50.0f);
        break;
    case 1:
        local_2 = sub_07FA5(30.0f);
        break;
    case 2:
        local_2 = sub_07EAD(30.0f);
        break;
    case 3:
        local_2 = sub_07EAD(5.0f);
        break;
    case 4:
        local_2 = sub_07EAD(30.0f);
        break;
    case 5:
        local_2 = sub_07EAD(30.0f);
        break;
    case 6:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(30.0f);
        }
        break;
    case 7:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(30.0f);
        }
        break;
    }
    sub_07CDB(local_2);
    end;
}

event_26(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.95f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.04f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1000;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1027;
    g[4107] = 1028;
    g[4108] = 20.0f;
    sub_07C75();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    if (local_3 >= 2) {
        if (GetLevelDataValue(13, arg0) + 700 < g[4110]) {
            ForwardArraySlotField0x9C(arg0, 35072);
            sub_08900(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 4 + 16);
        local_2 = sub_07EAD(15.0f);
        break;
    case 1:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 2:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 3:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 4:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 5:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 6:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 7:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(180.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_07CDB(local_2);
    end;
}

event_27(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1027;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1005;
    g[4107] = 31;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_07EAD(180.0f);
        break;
    case 1:
        local_2 = sub_07EAD(180.0f);
        break;
    case 2:
        local_2 = sub_07EAD(180.0f);
        break;
    case 3:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(20.0f);
        }
        break;
    case 4:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 5:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 6:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 7:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(180.0f);
        }
        break;
    }
    sub_07CDB(local_2);
    end;
}

event_28(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1000;
    g[4103] = 1029;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1027;
    g[4107] = 0;
    g[4108] = 0;
    sub_07C75();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_07EAD(30.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_07EAD(1.0f);
        break;
    case 2:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(30.0f);
        }
        break;
    case 3:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(30.0f);
        }
        break;
    case 4:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(15.0f);
        }
        break;
    case 5:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(15.0f);
        }
        break;
    case 6:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(15.0f);
        }
        break;
    case 7:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_07CDB(local_2);
    end;
}

event_29(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 31;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_07EAD(180.0f);
        break;
    case 1:
        local_2 = sub_07EAD(180.0f);
        break;
    case 2:
        local_2 = sub_07EAD(180.0f);
        break;
    case 3:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(20.0f);
        }
        break;
    case 4:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 5:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 6:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(10.0f);
        }
        break;
    case 7:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(180.0f);
        }
        break;
    }
    sub_07CDB(local_2);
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
    g[4106] = 1027;
    g[4107] = 0;
    g[4108] = 14.0f;
    sub_07C75();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    if (local_3 >= 2) {
        if (GetLevelDataValue(13, arg0) + 700 < g[4110]) {
            ForwardArraySlotField0x9C(arg0, 35072);
            sub_08900(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_07EAD(40.0f);
        break;
    case 1:
        g[4108] = 14.0f;
        local_2 = sub_07EAD(30.0f);
        break;
    case 2:
        g[4108] = 14.0f;
        local_2 = sub_07EAD(30.0f);
        break;
    case 3:
        g[4108] = 14.0f;
        local_2 = sub_07EAD(30.0f);
        break;
    case 4:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(15.0f);
        }
        break;
    case 5:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(15.0f);
        }
        break;
    case 6:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(15.0f);
        }
        break;
    case 7:
        if (!sub_081F0()) {
            local_2 = sub_07EAD(180.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_07CDB(local_2);
    end;
}

event_31(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.95f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.04f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 31;
    g[4108] = 12.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_07EAD(180.0f);
        break;
    case 1:
        local_2 = sub_07EAD(120.0f);
        break;
    case 2:
        local_2 = sub_07EAD(60.0f);
        break;
    case 3:
        g[4108] = 20.0f;
        local_2 = sub_07EAD(20.0f);
        break;
    case 4:
        local_2 = sub_07EAD(10.0f);
        break;
    case 5:
        local_2 = sub_07EAD(10.0f);
        break;
    case 6:
        local_2 = sub_07EAD(10.0f);
        break;
    case 7:
        local_2 = sub_07EAD(180.0f);
        break;
    }
    sub_07CDB(local_2);
    end;
}

sub_0A507() {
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
                    local_5 = 36152;
                    break;
                case 1:
                    local_5 = 36152;
                    break;
                case 2:
                    local_5 = 36876;
                    break;
                case 3:
                    local_5 = 35762;
                    break;
                case 4:
                    local_5 = 36876;
                    break;
                case 5:
                    local_5 = 36152;
                    break;
                case 6:
                    local_5 = 35762;
                    break;
                case 7:
                    local_5 = 36876;
                    break;
                case 8:
                    local_5 = 36152;
                    break;
                case 9:
                    local_5 = 36152;
                    break;
                case 10:
                    local_5 = 35762;
                    break;
                case 11:
                    local_5 = 36876;
                    break;
                case 12:
                    local_5 = 36876;
                    break;
                case 13:
                    local_5 = 35762;
                    break;
                case 14:
                    local_5 = 35762;
                    break;
                case 15:
                    local_5 = 36876;
                    break;
                case 16:
                    local_5 = 36152;
                    break;
                case 17:
                    local_5 = 35762;
                    break;
                case 18:
                    local_5 = 36152;
                    break;
                case 19:
                    local_5 = 36876;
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
                    local_5 = 38290;
                    break;
                case 1:
                    local_5 = 38290;
                    break;
                case 2:
                    local_5 = 36876;
                    break;
                case 3:
                    local_5 = 37582;
                    break;
                case 4:
                    local_5 = 36876;
                    break;
                case 5:
                    local_5 = 38290;
                    break;
                case 6:
                    local_5 = 37582;
                    break;
                case 7:
                    local_5 = 36876;
                    break;
                case 8:
                    local_5 = 37582;
                    break;
                case 9:
                    local_5 = 38290;
                    break;
                case 10:
                    local_5 = 37582;
                    break;
                case 11:
                    local_5 = 36876;
                    break;
                case 12:
                    local_5 = 38290;
                    break;
                case 13:
                    local_5 = 36876;
                    break;
                case 14:
                    local_5 = 37582;
                    break;
                case 15:
                    local_5 = 38290;
                    break;
                case 16:
                    local_5 = 37582;
                    break;
                case 17:
                    local_5 = 36876;
                    break;
                case 18:
                    local_5 = 38290;
                    break;
                case 19:
                    local_5 = 36876;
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
                    local_5 = 39346;
                    break;
                case 1:
                    local_5 = 39346;
                    break;
                case 2:
                    local_5 = 39695;
                    break;
                case 3:
                    local_5 = 39695;
                    break;
                case 4:
                    local_5 = 39346;
                    break;
                case 5:
                    local_5 = 39346;
                    break;
                case 6:
                    local_5 = 39695;
                    break;
                case 7:
                    local_5 = 38642;
                    break;
                case 8:
                    local_5 = 39695;
                    break;
                case 9:
                    local_5 = 39346;
                    break;
                case 10:
                    local_5 = 38642;
                    break;
                case 11:
                    local_5 = 39695;
                    break;
                case 12:
                    local_5 = 39346;
                    break;
                case 13:
                    local_5 = 38642;
                    break;
                case 14:
                    local_5 = 39695;
                    break;
                case 15:
                    local_5 = 39346;
                    break;
                case 16:
                    local_5 = 38642;
                    break;
                case 17:
                    local_5 = 38642;
                    break;
                case 18:
                    local_5 = 39695;
                    break;
                case 19:
                    local_5 = 38642;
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
                    local_5 = 36152;
                    break;
                case 1:
                    local_5 = 36152;
                    break;
                case 2:
                    local_5 = 36876;
                    break;
                case 3:
                    local_5 = 40027;
                    break;
                case 4:
                    local_5 = 36876;
                    break;
                case 5:
                    local_5 = 40027;
                    break;
                case 6:
                    local_5 = 36152;
                    break;
                case 7:
                    local_5 = 40027;
                    break;
                case 8:
                    local_5 = 36876;
                    break;
                case 9:
                    local_5 = 36152;
                    break;
                case 10:
                    local_5 = 40027;
                    break;
                case 11:
                    local_5 = 36876;
                    break;
                case 12:
                    local_5 = 36152;
                    break;
                case 13:
                    local_5 = 36876;
                    break;
                case 14:
                    local_5 = 36876;
                    break;
                case 15:
                    local_5 = 36152;
                    break;
                case 16:
                    local_5 = 40027;
                    break;
                case 17:
                    local_5 = 36876;
                    break;
                case 18:
                    local_5 = 36152;
                    break;
                case 19:
                    local_5 = 36876;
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
                    local_5 = 36152;
                    break;
                case 1:
                    local_5 = 36152;
                    break;
                case 2:
                    local_5 = 36876;
                    break;
                case 3:
                    local_5 = 36876;
                    break;
                case 4:
                    local_5 = 40799;
                    break;
                case 5:
                    local_5 = 36152;
                    break;
                case 6:
                    local_5 = 36876;
                    break;
                case 7:
                    local_5 = 40799;
                    break;
                case 8:
                    local_5 = 36876;
                    break;
                case 9:
                    local_5 = 36152;
                    break;
                case 10:
                    local_5 = 36876;
                    break;
                case 11:
                    local_5 = 36876;
                    break;
                case 12:
                    local_5 = 40799;
                    break;
                case 13:
                    local_5 = 40799;
                    break;
                case 14:
                    local_5 = 36876;
                    break;
                case 15:
                    local_5 = 36152;
                    break;
                case 16:
                    local_5 = 40799;
                    break;
                case 17:
                    local_5 = 40799;
                    break;
                case 18:
                    local_5 = 36152;
                    break;
                case 19:
                    local_5 = 36876;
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
                    local_5 = 41943;
                    break;
                case 1:
                    local_5 = 36152;
                    break;
                case 2:
                    local_5 = 36876;
                    break;
                case 3:
                    local_5 = 36876;
                    break;
                case 4:
                    local_5 = 36152;
                    break;
                case 5:
                    local_5 = 36876;
                    break;
                case 6:
                    local_5 = 41943;
                    break;
                case 7:
                    local_5 = 36152;
                    break;
                case 8:
                    local_5 = 36876;
                    break;
                case 9:
                    local_5 = 36152;
                    break;
                case 10:
                    local_5 = 36152;
                    break;
                case 11:
                    local_5 = 36876;
                    break;
                case 12:
                    local_5 = 36152;
                    break;
                case 13:
                    local_5 = 36876;
                    break;
                case 14:
                    local_5 = 41943;
                    break;
                case 15:
                    local_5 = 36876;
                    break;
                case 16:
                    local_5 = 36152;
                    break;
                case 17:
                    local_5 = 41943;
                    break;
                case 18:
                    local_5 = 36876;
                    break;
                case 19:
                    local_5 = 41943;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    }
    return;
}
