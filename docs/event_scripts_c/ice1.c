// ice1.db: 33 events, 37 subroutines (tools/kerovm_decompile.py)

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

sub_017A0(arg0, arg1, arg2, arg3, arg4, arg5, arg6) {
    StartSceneViewDuel(arg0, arg1, arg2, arg3, arg4, arg5, arg6, 1);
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
            sub_05557();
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 11.12f, 2.5f, 5.485f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 11.12f, 2.5f, 5.485f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 11.12f, 2.5f, 5.485f);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 59.42f, 1.0f, 12.21f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 59.42f, 1.0f, 12.21f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 59.42f, 1.0f, 12.21f);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 6.7f, 3.0f, 43.23f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 6.7f, 3.0f, 43.23f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 6.7f, 3.0f, 43.23f);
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
    local_10 = GetLevelDataValue(4, 0);
    local_2 = GetLevelDataValue(11, 0);
    local_3 = GetLevelDataValue(10, 0);
    local_5 = 0;
    local_6 = 0;
    local_7 = 0;
    local_12 = ForwardCurrentPlayerIndex();
    local_10 = GetLevelDataValue(4, 0);
    local_14 = GetLevelDataValue(17, 0);
    local_15 = GetLevelDataValue(18, 0);
    local_18 = GetLevelDataValue(6, local_12);
    local_11 = GetLevelDataValue(13, local_12);
    local_8 = GetLevelDataValue(11, local_12);
    if (local_8 == 0) {
        local_17 = 8;
    } else {
        local_13 = GetLevelDataValue(14, 0);
        while (local_5 < local_13) {
            if (local_5 != local_12) {
                if (GetLevelDataValue(12, local_5)) {
                    local_16 = GetLevelDataValue(13, local_5);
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
    ClearBitFlagOnIndirectPtr1(local_10, 64 | 0x20000000);
    if (local_14) {
        ClearBitFlagOnIndirectPtr1(local_14, 64 | 0x20000000);
    }
    if (local_15) {
        ClearBitFlagOnIndirectPtr1(local_15, 64 | 0x20000000);
    }
    ForwardActorPoolValue(1);
    SetGameContextByte0x2F0(4);
    switch (local_3) {
    case 1:
        ForwardAxisAngleToSceneRotation(0.652f, -0.748f, -0.117f, 0.259f);
        SetVecXYZ(10.42f, 3.15f, 2.39f);
        ApplyVec3AndFixedAxisToBaseFields1(local_10, 10.42f, 3.15f, 2.39f);
        if (local_14) {
            ApplyVec3AndFixedAxisToBaseFields1(local_14, 10.42f, 3.15f, 2.39f);
        }
        if (local_15) {
            ApplyVec3AndFixedAxisToBaseFields1(local_15, 10.42f, 3.15f, 2.39f);
        }
        break;
    case 2:
        ForwardAxisAngleToSceneRotation(0.022f, 0.999f, 0.017f, 1.307f);
        SetVecXYZ(62.55f, 1.91f, 11.39f);
        ApplyVec3AndFixedAxisToBaseFields1(local_10, 62.55f, 1.91f, 11.39f);
        if (local_14) {
            ApplyVec3AndFixedAxisToBaseFields1(local_14, 62.55f, 1.91f, 11.39f);
        }
        if (local_15) {
            ApplyVec3AndFixedAxisToBaseFields1(local_15, 62.55f, 1.91f, 11.39f);
        }
        break;
    case 3:
        ForwardAxisAngleToSceneRotation(0.034f, 0.997f, -0.067f, 3.718f);
        SetVecXYZ(5.08f, 3.77f, 45.47f);
        ApplyVec3AndFixedAxisToBaseFields1(local_10, 5.08f, 3.77f, 45.47f);
        if (local_14) {
            ApplyVec3AndFixedAxisToBaseFields1(local_14, 5.08f, 3.77f, 45.47f);
        }
        if (local_15) {
            ApplyVec3AndFixedAxisToBaseFields1(local_15, 5.08f, 3.77f, 45.47f);
        }
        break;
    }
    SwapActorField0x17(local_10, 7);
    SetActorExtraDataFlagBit0x40000000(local_10, local_17);
    if (local_14) {
        SwapActorField0x17(local_14, 7);
        SetActorExtraDataFlagBit0x40000000(local_14, local_17);
    }
    if (local_15) {
        SwapActorField0x17(local_15, 7);
        SetActorExtraDataFlagBit0x40000000(local_15, local_17);
    }
    if (local_18 == 18) {
        ForwardThreeValues(local_10, 5, 0);
    } else if (local_18 == 19) {
        ForwardThreeValues(local_10, 6, 0);
    }
    local_9 = 0;
    if (local_17 == 8) {
        switch (local_18) {
        case 0:
            ForwardThreeValuesWithSelf(12931, local_10, local_9);
            break;
        case 1:
            ForwardThreeValuesWithSelf(14015, local_10, local_9);
            break;
        case 2:
            ForwardThreeValuesWithSelf(15400, local_10, local_9);
            break;
        case 3:
            ForwardThreeValuesWithSelf(13209, local_10, local_9);
            break;
        case 4:
            ForwardThreeValuesWithSelf(13612, local_10, local_9);
            break;
        case 7:
            ForwardThreeValuesWithSelf(14334, local_10, local_9);
            break;
        case 8:
            ForwardThreeValuesWithSelf(14541, local_10, local_9);
            break;
        case 5:
            ForwardThreeValuesWithSelf(14748, local_10, local_9);
            break;
        case 6:
            ForwardThreeValuesWithSelf(15074, local_10, local_9);
            break;
        case 9:
            ForwardThreeValuesWithSelf(15614, local_10, local_9);
            break;
        case 10:
            ForwardThreeValuesWithSelf(15838, local_10, local_9);
            if (local_14) {
                ForwardThreeValuesWithSelf(16074, local_14, 0);
            }
            if (local_15) {
                ForwardThreeValuesWithSelf(16074, local_15, 0);
            }
            break;
        case 15:
            InvokeSoundFnWithCriticalSectionCategory0x40(local_9 + 126, 100);
            break;
        case 16:
            InvokeSoundFnWithCriticalSectionCategory0x40(local_9 + 126, 100);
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
            ForwardThreeValuesWithSelf(16258, local_10, local_9);
            break;
        case 18:
            ForwardThreeValuesWithSelf(16549, local_10, local_9);
            break;
        case 19:
            ForwardThreeValuesWithSelf(16721, local_10, local_9);
            break;
        }
    } else if (local_17 == 7) {
        switch (local_18) {
        case 0:
            ForwardThreeValuesWithSelf(12988, local_10, local_9);
            break;
        case 1:
            ForwardThreeValuesWithSelf(14114, local_10, local_9);
            break;
        case 2:
            ForwardThreeValuesWithSelf(15485, local_10, local_9);
            break;
        case 3:
            ForwardThreeValuesWithSelf(13350, local_10, local_9);
            break;
        case 4:
            ForwardThreeValuesWithSelf(13753, local_10, local_9);
            break;
        case 7:
            ForwardThreeValuesWithSelf(14391, local_10, local_9);
            break;
        case 8:
            ForwardThreeValuesWithSelf(14598, local_10, local_9);
            break;
        case 5:
            ForwardThreeValuesWithSelf(14847, local_10, local_9);
            break;
        case 6:
            ForwardThreeValuesWithSelf(15173, local_10, local_9);
            break;
        case 9:
            ForwardThreeValuesWithSelf(15671, local_10, local_9);
            break;
        case 10:
            ForwardThreeValuesWithSelf(15898, local_10, local_9);
            if (local_14) {
                ForwardThreeValuesWithSelf(16121, local_14, 0);
            }
            if (local_15) {
                ForwardThreeValuesWithSelf(16121, local_15, 0);
            }
            break;
        case 15:
            InvokeSoundFnWithCriticalSectionCategory0x40(local_9 + 127, 100);
            break;
        case 16:
            InvokeSoundFnWithCriticalSectionCategory0x40(local_9 + 127, 100);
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
            ForwardThreeValuesWithSelf(16357, local_10, local_9);
            break;
        case 18:
            ForwardThreeValuesWithSelf(16592, local_10, local_9);
            break;
        case 19:
            ForwardThreeValuesWithSelf(16785, local_10, local_9);
            break;
        }
    } else if (local_17 == 9) {
        switch (local_18) {
        case 0:
            ForwardThreeValuesWithSelf(13066, local_10, local_9);
            break;
        case 1:
            ForwardThreeValuesWithSelf(14171, local_10, local_9);
            break;
        case 2:
            ForwardThreeValuesWithSelf(15500, local_10, local_9);
            break;
        case 3:
            ForwardThreeValuesWithSelf(13491, local_10, local_9);
            break;
        case 4:
            ForwardThreeValuesWithSelf(13894, local_10, local_9);
            break;
        case 7:
            ForwardThreeValuesWithSelf(14448, local_10, local_9);
            break;
        case 8:
            ForwardThreeValuesWithSelf(14655, local_10, local_9);
            break;
        case 5:
            ForwardThreeValuesWithSelf(14925, local_10, local_9);
            break;
        case 6:
            ForwardThreeValuesWithSelf(15251, local_10, local_9);
            break;
        case 9:
            ForwardThreeValuesWithSelf(15728, local_10, local_9);
            break;
        case 10:
            ForwardThreeValuesWithSelf(15958, local_10, local_9);
            if (local_14) {
                ForwardThreeValuesWithSelf(16168, local_14, 0);
            }
            if (local_15) {
                ForwardThreeValuesWithSelf(16168, local_15, 0);
            }
            break;
        case 15:
            InvokeSoundFnWithCriticalSectionCategory0x40(local_9 + 128, 100);
            break;
        case 16:
            InvokeSoundFnWithCriticalSectionCategory0x40(local_9 + 128, 100);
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
            ForwardThreeValuesWithSelf(16414, local_10, local_9);
            break;
        case 18:
            ForwardThreeValuesWithSelf(16635, local_10, local_9);
            break;
        case 19:
            ForwardThreeValuesWithSelf(16828, local_10, local_9);
            break;
        }
    } else if (local_17 == 10) {
        switch (local_18) {
        case 0:
            ForwardThreeValuesWithSelf(13123, local_10, local_9);
            break;
        case 1:
            ForwardThreeValuesWithSelf(14270, local_10, local_9);
            break;
        case 2:
            ForwardThreeValuesWithSelf(15557, local_10, local_9);
            break;
        case 3:
            ForwardThreeValuesWithSelf(13548, local_10, local_9);
            break;
        case 4:
            ForwardThreeValuesWithSelf(13951, local_10, local_9);
            break;
        case 7:
            ForwardThreeValuesWithSelf(14505, local_10, local_9);
            break;
        case 8:
            ForwardThreeValuesWithSelf(14712, local_10, local_9);
            break;
        case 5:
            ForwardThreeValuesWithSelf(14996, local_10, local_9);
            break;
        case 6:
            ForwardThreeValuesWithSelf(15322, local_10, local_9);
            break;
        case 9:
            ForwardThreeValuesWithSelf(15785, local_10, local_9);
            break;
        case 10:
            ForwardThreeValuesWithSelf(16018, local_10, local_9);
            if (local_14) {
                ForwardThreeValuesWithSelf(16215, local_14, 0);
            }
            if (local_15) {
                ForwardThreeValuesWithSelf(16215, local_15, 0);
            }
            break;
        case 15:
            InvokeSoundFnWithCriticalSectionCategory0x40(local_9 + 129, 100);
            break;
        case 16:
            InvokeSoundFnWithCriticalSectionCategory0x40(local_9 + 129, 100);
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
            ForwardThreeValuesWithSelf(16471, local_10, local_9);
            break;
        case 18:
            ForwardThreeValuesWithSelf(16678, local_10, local_9);
            break;
        case 19:
            ForwardThreeValuesWithSelf(16871, local_10, local_9);
            break;
        }
    } else {
        switch (local_18) {
        case 0:
            ForwardThreeValuesWithSelf(13166, local_10, local_9);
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
        SetActorFlagsAndField0x18(1);
    }
    SetActorFlagsAndField0x18(20);
    ForwardVoidCallToRecordPlayerTurn();
    SetActorFlagsAndField0x18(2);
    SwapActorField0x17(local_10, 1);
    if (local_14) {
        SwapActorField0x17(local_14, 1);
    }
    if (local_15) {
        SwapActorField0x17(local_15, 1);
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

event_6(arg0, arg1) {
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

event_7(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(149));
    end;
}

event_8(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(150));
    end;
}

event_9(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(151));
    end;
}

event_10(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(152));
    end;
}

event_11(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(154));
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
    ForwardTwoValuesSwitch1(0, 0, 1.5f);
    ForwardTwoValuesSwitch1(0, 1, 1.1562f);
    ForwardTwoValuesSwitch1(0, 2, 0.812475f);
    ForwardTwoValuesSwitch1(0, 3, 0.46875f);
    SetActorExtraDataField0x1CPacked(GetActor(76), 50);
    ForwardLookupToSetCurrentActorContext(76);
    ForwardActorSoundEventFromSlot(77);
    ForwardActorSoundEventFromSlot(78);
    ForwardActorSoundEventFromSlot(79);
    ForwardActorSoundEventFromSlot(82);
    ForwardActorSoundEventFromSlot(83);
    ForwardActorSoundEventFromSlot(84);
    ForwardActorSoundEventFromSlot(85);
    ForwardActorSoundEventFromSlot(86);
    ForwardActorSoundEventFromSlot(87);
    ForwardActorSoundEventFromSlot(88);
    ForwardActorSoundEventFromSlot(89);
    ForwardActorSoundEventFromSlot(90);
    ForwardActorSoundEventFromSlot(91);
    ForwardActorSoundEventFromSlot(92);
    ForwardActorSoundEventFromSlot(93);
    ForwardActorSoundEventFromSlot(94);
    ForwardActorSoundEventFromSlot(100);
    InitActorCollisionShapeAndLevelExitCallback(51, ForwardFloatAdd(1.5f, 0.05f), 3.8f);
    InitActorCollisionShapeAndLevelExitCallback(52, ForwardFloatAdd(1.5f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(53, ForwardFloatAdd(1.5f, 0.05f), 6.3f);
    InitActorCollisionShapeAndLevelExitCallback(55, ForwardFloatAdd(1.5f, 0.05f), 4.5f);
    SetActorExtraDataField0x1CPacked(GetActor(56), 50);
    SetActorExtraDataField0x1CPacked(GetActor(57), 50);
    SetActorExtraDataField0x1CPacked(GetActor(58), 50);
    SetActorExtraDataField0x1CPacked(GetActor(59), 50);
    SetActorExtraDataField0x1CPacked(GetActor(60), 50);
    SetActorExtraDataField0x1CPacked(GetActor(61), 50);
    SetActorExtraDataField0x1CPacked(GetActor(62), 50);
    SetActorExtraDataField0x1CPacked(GetActor(63), 50);
    SetActorExtraDataField0x1CPacked(GetActor(64), 50);
    SetActorExtraDataField0x1CPacked(GetActor(65), 50);
    SetActorExtraDataField0x1CPacked(GetActor(66), 50);
    SetActorExtraDataField0x1CPacked(GetActor(67), 50);
    SetActorExtraDataField0x1CPacked(GetActor(68), 50);
    SetActorExtraDataField0x1CPacked(GetActor(69), 50);
    SetActorExtraDataField0x1CPacked(GetActor(70), 50);
    SetActorExtraDataField0x1CPacked(GetActor(71), 50);
    SetActorExtraDataField0x1CPacked(GetActor(72), 50);
    SetActorExtraDataField0x1CPacked(GetActor(73), 50);
    SetActorExtraDataField0x1CPacked(GetActor(74), 50);
    SetActorExtraDataField0x1CPacked(GetActor(75), 50);
    SetActorExtraDataField0x1CPacked(GetActor(95), 50);
    SetActorExtraDataField0x1CPacked(GetActor(96), 50);
    SetActorExtraDataField0x1CPacked(GetActor(97), 50);
    SetActorExtraDataField0x1CPacked(GetActor(98), 50);
    SetActorExtraDataField0x1CPacked(GetActor(99), 50);
    SetActorExtraDataField0x1CPacked(GetActor(104), 50);
    SetActorExtraDataField0x1CPacked(GetActor(105), 50);
    SetActorExtraDataField0x1CPacked(GetActor(106), 50);
    SetActorExtraDataField0x1CPacked(GetActor(107), 50);
    SetActorExtraDataField0x1CPacked(GetActor(108), 50);
    SetActorExtraDataField0x1CPacked(GetActor(109), 50);
    SetActorExtraDataField0x1CPacked(GetActor(110), 50);
    SetActorExtraDataField0x1CPacked(GetActor(111), 50);
    SetActorExtraDataField0x1CPacked(GetActor(112), 50);
    SetActorExtraDataField0x1CPacked(GetActor(113), 50);
    SetActorExtraDataField0x1CPacked(GetActor(114), 50);
    SetActorExtraDataField0x1CPacked(GetActor(115), 50);
    SetActorExtraDataField0x1CPacked(GetActor(116), 50);
    SetActorExtraDataField0x1CPacked(GetActor(117), 50);
    SetActorExtraDataField0x1CPacked(GetActor(118), 50);
    SetActorExtraDataField0x1CPacked(GetActor(119), 50);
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
    SetActorExtraDataField0x1CPacked(GetActor(130), 50);
    SetActorExtraDataField0x1CPacked(GetActor(131), 50);
    SetActorExtraDataField0x1CPacked(GetActor(132), 50);
    SetActorExtraDataField0x1CPacked(GetActor(133), 50);
    SetActorExtraDataField0x1CPacked(GetActor(134), 50);
    SetActorExtraDataField0x1CPacked(GetActor(163), 50);
    SetActorExtraDataField0x1CPacked(GetActor(164), 10);
    SetActorExtraDataField0x1CPacked(GetActor(165), 10);
    SetActorExtraDataField0x1CPacked(GetActor(166), 10);
    SetActorExtraDataField0x1CPacked(GetActor(167), 10);
    SetActorExtraDataField0x1CPacked(GetActor(101), 100);
    SetActorExtraDataField0x1CPacked(GetActor(102), 100);
    SetActorExtraDataField0x1CPacked(GetActor(103), 100);
    SetBitFlagOnIndirectPtr1(GetActor(101), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(102), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(103), 64 | 0x20000000);
    local_4 = GetLevelDataValue(10, 0);
    local_5 = GetLevelDataValue(9, 0);
    if (local_4 == 1 && local_5 == 2 || local_4 == 2 && local_5 == 1) {
        ClearBitFlagOnIndirectPtr1(GetActor(103), 64 | 0x20000000);
    } else if (local_4 == 1 && local_5 == 3 || local_4 == 3 && local_5 == 1) {
        ClearBitFlagOnIndirectPtr1(GetActor(102), 64 | 0x20000000);
    } else if (local_4 == 2 && local_5 == 3 || local_4 == 3 && local_5 == 2) {
        ClearBitFlagOnIndirectPtr1(GetActor(101), 64 | 0x20000000);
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
    SetBitFlagOnIndirectPtr1(GetActor(162), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(144), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(145), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(146), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(148), 8192);
    ForwardSpawnParams1(GetActor(156), GetActor(149), 26213, 8.7f, 10.2f);
    ForwardSpawnParams1(GetActor(157), GetActor(150), 26213, 19.0f, 26.5f);
    ForwardSpawnParams1(GetActor(158), GetActor(151), 26213, 8.0f, 41.0f);
    ForwardSpawnParams1(GetActor(159), GetActor(152), 26213, 34.0f, 31.5f);
    ForwardSpawnParams1(GetActor(161), GetActor(154), 26213, 57.0f, 13.0f);
    end;
}

sub_07095() {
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

sub_070FB(arg0) {
    var local_2, local_3, local_4;
    if (arg0 >= 0) {
        DispatchLevelDataField(24, arg0);
        local_2 = ForwardLevelDataParams3(arg0, 0);
        local_3 = ForwardLevelDataParams3(arg0, 1);
        local_4 = ForwardLevelDataParams3(arg0, 2);
        ForwardVec3(local_2, local_3, local_4);
        sub_07766();
    } else {
        ForwardVec3FromLevelData();
        DispatchLevelDataField(24, -1);
        sub_07C9E();
    }
    DispatchLevelDataField(20, 0);
    return;
}

sub_07166(arg0) {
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

sub_071B9(arg0) {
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

sub_07283(arg0) {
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

sub_072CD(arg0) {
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
                if (!(!sub_07166(local_7))) {
                    local_6 = DispatchLevelDataField(9, 0);
                    if (local_5 >= local_6 && sub_07696()) {
                        local_7 = sub_07283(local_6) + sub_071B9(local_7);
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

sub_073C5(arg0) {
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
                    if (sub_07696()) {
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

sub_07544(arg0) {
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

sub_07610() {
    var local_2, local_3, local_4;
    local_3 = DispatchLevelDataField(18, 0);
    local_4 = DispatchLevelDataField(15, 0);
    if (local_3 > local_4) {
        if (ForwardFloatMul(local_4, 0.5f) > DispatchLevelDataField(12, 0)) {
            sub_07C9E();
            g[4101] = DispatchLevelDataField(12, 0);
            if (ForwardFloatMul(local_4, 0.5f) < g[4101]) {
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
        sub_07AD7();
        local_3 = sub_07982();
    }
    DispatchLevelDataField(4, local_5);
    DispatchLevelDataField(5, local_6);
    local_2 = local_3;
    return local_2;
}

sub_07766() {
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
        sub_07AAF(g[4101]);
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
            sub_07C28();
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

sub_07AAF(arg0) {
    var local_2;
    local_2 = DispatchLevelDataField(0, 0);
    if (fabsf(local_2) >= 0.5f) {
        DispatchLevelDataField(6, local_2);
    }
    return;
}

sub_07AD7() {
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

sub_07B98() {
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

sub_07C28() {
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
            goto L07C92;
        }
        if (local_2 < g[4097]) {
            goto L07C92;
        }
        local_3 += 1;
    } while (local_3 < 30);
    local_5 = local_6;
L07C92:
    DispatchLevelDataField(4, local_5);
    return;
}

sub_07C9E() {
    var local_2, local_3, local_4, local_5;
    g[4097] = DispatchLevelDataField(9, 0);
    g[4101] = DispatchLevelDataField(12, 0);
    local_2 = g[4101];
    local_4 = DispatchLevelDataField(1, 0);
    do {
        local_3 = local_2;
        local_5 = local_4;
        local_4 = DispatchLevelDataField(7, -1.0f);
        sub_07AAF(local_2);
        DispatchLevelDataField(21, 0);
        local_2 = DispatchLevelDataField(12, 0);
    } while (local_2 > local_3 && local_2 < g[4097]);
    DispatchLevelDataField(4, local_5);
    return;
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
    g[4106] = 1029;
    g[4107] = 0;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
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
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 1029;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1028;
    g[4107] = 1020;
    g[4108] = 0;
    sub_07095();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_072CD(60.0f);
        break;
    case 1:
        g[4108] = 14.0f;
        local_2 = sub_072CD(45.0f);
        DispatchLevelDataField(30, ForwardFloatAdd(0.92f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
        break;
    case 2:
        g[4108] = 14.0f;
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
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_070FB(local_2);
    end;
}

event_16(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1016;
    g[4103] = 1029;
    g[4104] = 1030;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 1028;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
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
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1007;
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
    sub_07095();
    local_3 = GetLevelDataValue(11, 0);
    if (local_3 >= 2) {
        if (GetLevelDataValue(13, arg0) + 700 < g[4110]) {
            ForwardArraySlotField0x9C(arg0, 32032);
            sub_07D20(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 10 + 4);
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
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1016;
    g[4103] = 1029;
    g[4104] = 1030;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 1028;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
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
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.91f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.08f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1000;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1007;
    g[4107] = 0;
    g[4108] = 20.0f;
    sub_07095();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 4 + 16);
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
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_070FB(local_2);
    end;
}

event_22(arg0, arg1) {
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
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1016;
    g[4107] = 1027;
    g[4108] = 0;
    sub_07095();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_072CD(90.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_072CD(30.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_072CD(30.0f);
        break;
    case 3:
        g[4108] = 0;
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
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_070FB(local_2);
    end;
}

event_24(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1007;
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
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 1016;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 0;
    g[4107] = 0;
    g[4108] = 0;
    sub_07095();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_072CD(30.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_072CD(30.0f);
        break;
    case 2:
        g[4108] = 0;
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
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_070FB(local_2);
    end;
}

event_26(arg0, arg1) {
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
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1016;
    g[4103] = 1029;
    g[4104] = 1030;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 1028;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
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
        DispatchLevelDataField(30, ForwardFloatAdd(0.92f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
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
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.9f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.08f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 1000;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1028;
    g[4108] = 0;
    sub_07095();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 3.0f;
        local_2 = sub_072CD(40.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_072CD(40.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_072CD(40.0f);
        break;
    case 3:
        g[4108] = 0;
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
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_070FB(local_2);
    end;
}

event_29(arg0, arg1) {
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
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 1029;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1028;
    g[4108] = 0;
    sub_07095();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_072CD(60.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_072CD(45.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_072CD(30.0f);
        break;
    case 3:
        g[4108] = 0;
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
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_070FB(local_2);
    end;
}

event_31(arg0, arg1) {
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
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1016;
    g[4103] = 1029;
    g[4104] = 1030;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 1028;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 18.0f;
        local_2 = sub_072CD(90.0f);
        break;
    case 1:
        local_2 = sub_072CD(90.0f);
        break;
    case 2:
        local_2 = sub_072CD(60.0f);
        break;
    case 3:
        DispatchLevelDataField(30, ForwardFloatAdd(0.95f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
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
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    }
    return;
}
