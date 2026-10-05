// space1.db: 35 events, 33 subroutines (tools/kerovm_decompile.py)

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
            sub_05377();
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

sub_02B4B(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = GetLevelDataValue(5, 0);
    local_3 = UpdateLevelTallySoundAndCounter(38, arg1);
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

sub_05211() {
    var local_2, local_3, local_4, local_5;
    local_2 = GetLevelDataValue(10, 0);
    local_3 = GetLevelDataValue(4, 0);
    local_4 = GetLevelDataValue(17, 0);
    local_5 = GetLevelDataValue(18, 0);
    switch (local_2) {
    case 1:
        SetVec3FieldViaIndirectPtr0x38(local_3, 32.0f, 0.75f, 60.75f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 32.0f, 0.75f, 60.75f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 32.0f, 0.75f, 60.75f);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 3.5f, 0.75f, 32.05f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 3.5f, 0.75f, 32.05f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 3.5f, 0.75f, 32.05f);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 56.84f, 0.75f, 17.48f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 56.84f, 0.75f, 17.48f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 56.84f, 0.75f, 17.48f);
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
        ForwardAxisAngleToSceneRotation(0.012f, 0.994f, -0.102f, 3.154f);
        SetVecXYZ(31.94f, 1.21f, 63.65f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 31.94f, 1.21f, 63.65f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 31.94f, 1.21f, 63.65f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 31.94f, 1.21f, 63.65f);
        }
        break;
    case 2:
        ForwardAxisAngleToSceneRotation(-0.114f, -0.998f, 0.098f, 1.592f);
        SetVecXYZ(0.2f, 1.29f, 32.05f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 0.2f, 1.29f, 32.05f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 0.2f, 1.29f, 32.05f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 0.2f, 1.29f, 32.05f);
        }
        break;
    case 3:
        ForwardAxisAngleToSceneRotation(-0.173f, 0.977f, -0.119f, 1.063f);
        SetVecXYZ(59.7f, 1.33f, 15.97f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 59.7f, 1.33f, 15.97f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 59.7f, 1.33f, 15.97f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 59.7f, 1.33f, 15.97f);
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
        switch (local_17) {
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
        switch (local_17) {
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
        switch (local_17) {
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
        switch (local_17) {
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
    local_3 = ForwardCurrentPlayerIndex();
    switch (arg0) {
    case 0:
        break;
    case 1:
        sub_028DC(0, 1);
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
        ForwardActorPoolValue(1);
        SetGameContextByte0x2F0(11);
        SetCornerShotBase(arg0);
        SetCornerShotCorner(-1);
        ForwardActorVecAndFloatToField0x300Group(arg0, 0);
        ForwardActorPair();
        break;
    case 2:
        ForwardActorPoolValue(0);
        ForwardActorPair();
        break;
    case 3:
        break;
    case 5:
        sub_02B4B(arg0, 0);
        SetActorFlagsAndField0x18(15);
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
        SetActorFlagsAndField0x18(30);
        break;
    case 6:
        sub_02B4B(arg0, 1);
        SetActorFlagsAndField0x18(15);
        SetBitFlagOnIndirectPtr1(GetActor(127), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(162), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(163), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(164), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(165), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(166), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(167), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(168), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(169), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(170), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(171), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(172), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(173), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(174), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(175), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(176), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(177), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(178), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(179), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(180), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(181), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(182), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(183), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(184), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(213), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(214), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(215), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(216), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(217), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(218), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(219), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(220), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(221), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(222), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(223), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(224), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(225), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(226), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(227), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(228), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(229), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(230), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(231), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(232), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(233), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(236), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(237), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(240), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(241), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(244), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(245), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(248), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(249), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(252), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(253), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(254), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(257), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(258), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(259), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(260), 64 | 0x20000000);
        SetActorFlagsAndField0x18(30);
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

event_9(arg0, arg1) {
    TryPickUpItem(GetActor(131), GetLevelDataValue(5, 0));
    end;
}

event_10(arg0, arg1) {
    TryPickUpItem(GetActor(132), GetLevelDataValue(5, 0));
    end;
}

event_11(arg0, arg1) {
    TryPickUpItem(GetActor(133), GetLevelDataValue(5, 0));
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
    InitActorCollisionShapeAndLevelExitCallback(50, ForwardFloatAdd(2.0f, 0.05f), 3.9f);
    InitActorCollisionShapeAndLevelExitCallback(51, ForwardFloatAdd(2.0f, 0.05f), 3.9f);
    InitActorCollisionShapeAndLevelExitCallback(52, ForwardFloatAdd(2.0f, 0.05f), 3.9f);
    InitActorCollisionShapeAndLevelExitCallback(53, ForwardFloatAdd(2.0f, 0.05f), 3.9f);
    InitActorCollisionShapeAndLevelExitCallback(54, ForwardFloatAdd(2.0f, 0.05f), 3.9f);
    local_4 = SetResultToSmallRandom() % 2 + 1;
    LoadPickedActors(211, local_4);
    if (local_4 == 1) {
        SetBitFlagOnIndirectPtr1(GetActor(212), 64 | 0x20000000);
    }
    PushCandidateActor(GetActor(50));
    PushCandidateActor(GetActor(51));
    PushCandidateActor(GetActor(52));
    PushCandidateActor(GetActor(53));
    PushCandidateActor(GetActor(54));
    PlaceActorsAtRandomCandidates(local_4);
    SetActorExtraDataField0x1CPacked(GetActor(55), 50);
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
    SetActorExtraDataField0x1CPacked(GetActor(76), 50);
    SetActorExtraDataField0x1CPacked(GetActor(77), 50);
    SetActorExtraDataField0x1CPacked(GetActor(78), 50);
    SetActorExtraDataField0x1CPacked(GetActor(79), 50);
    SetActorExtraDataField0x1CPacked(GetActor(80), 50);
    SetActorExtraDataField0x1CPacked(GetActor(81), 50);
    SetActorExtraDataField0x1CPacked(GetActor(82), 50);
    SetActorExtraDataField0x1CPacked(GetActor(83), 50);
    SetActorExtraDataField0x1CPacked(GetActor(84), 50);
    SetActorExtraDataField0x1CPacked(GetActor(85), 50);
    SetActorExtraDataField0x1CPacked(GetActor(86), 50);
    SetActorExtraDataField0x1CPacked(GetActor(87), 50);
    SetActorExtraDataField0x1CPacked(GetActor(88), 50);
    SetActorExtraDataField0x1CPacked(GetActor(89), 50);
    SetActorExtraDataField0x1CPacked(GetActor(90), 50);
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
    SetActorExtraDataField0x1CPacked(GetActor(127), 100);
    SetActorExtraDataBitFlag0x1F(GetActor(127));
    SetBitFlagOnIndirectPtr1(GetActor(127), 64 | 0x20000000);
    SetActorExtraDataField0x1CPacked(GetActor(162), 100);
    SetActorExtraDataField0x1CPacked(GetActor(163), 100);
    SetActorExtraDataField0x1CPacked(GetActor(164), 100);
    SetActorExtraDataField0x1CPacked(GetActor(165), 100);
    SetActorExtraDataField0x1CPacked(GetActor(166), 100);
    SetActorExtraDataField0x1CPacked(GetActor(167), 100);
    SetActorExtraDataField0x1CPacked(GetActor(168), 100);
    SetActorExtraDataField0x1CPacked(GetActor(169), 100);
    SetActorExtraDataField0x1CPacked(GetActor(170), 100);
    SetActorExtraDataField0x1CPacked(GetActor(171), 100);
    SetActorExtraDataField0x1CPacked(GetActor(172), 100);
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
    SetActorExtraDataField0x1CPacked(GetActor(228), 50);
    SetActorExtraDataField0x1CPacked(GetActor(229), 50);
    SetActorExtraDataField0x1CPacked(GetActor(230), 50);
    SetActorExtraDataField0x1CPacked(GetActor(231), 50);
    SetActorExtraDataField0x1CPacked(GetActor(232), 50);
    SetActorExtraDataField0x1CPacked(GetActor(233), 50);
    SetActorExtraDataField0x1CPacked(GetActor(236), 50);
    SetActorExtraDataField0x1CPacked(GetActor(237), 50);
    SetActorExtraDataField0x1CPacked(GetActor(240), 50);
    SetActorExtraDataField0x1CPacked(GetActor(241), 50);
    SetActorExtraDataField0x1CPacked(GetActor(244), 50);
    SetActorExtraDataField0x1CPacked(GetActor(245), 50);
    SetActorExtraDataField0x1CPacked(GetActor(248), 50);
    SetActorExtraDataField0x1CPacked(GetActor(249), 50);
    SetActorExtraDataField0x1CPacked(GetActor(252), 50);
    SetActorExtraDataField0x1CPacked(GetActor(253), 50);
    SetActorExtraDataField0x1CPacked(GetActor(254), 50);
    SetActorExtraDataField0x1CPacked(GetActor(257), 50);
    SetActorExtraDataField0x1CPacked(GetActor(258), 50);
    SetActorExtraDataField0x1CPacked(GetActor(259), 50);
    SetActorExtraDataField0x1CPacked(GetActor(260), 50);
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
    SetBitFlagOnIndirectPtr1(GetActor(162), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(163), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(164), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(165), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(166), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(167), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(168), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(169), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(170), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(171), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(172), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(173), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(174), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(175), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(176), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(177), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(178), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(179), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(180), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(181), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(182), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(183), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(184), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(213), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(214), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(215), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(216), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(217), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(218), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(219), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(220), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(221), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(222), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(223), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(224), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(225), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(226), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(227), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(228), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(229), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(230), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(231), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(232), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(233), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(236), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(237), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(240), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(241), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(244), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(245), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(248), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(249), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(252), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(253), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(254), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(257), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(258), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(259), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(260), 64 | 0x20000000);
    SetActorExtraDataField0x1CPacked(GetActor(149), 100);
    SetActorExtraDataField0x1CPacked(GetActor(150), 100);
    SetActorExtraDataField0x1CPacked(GetActor(151), 100);
    SetBitFlagOnIndirectPtr1(GetActor(149), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(150), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(151), 64 | 0x20000000);
    local_2 = GetLevelDataValue(10, 0);
    local_3 = GetLevelDataValue(9, 0);
    if (local_2 == 1 && local_3 == 2 || local_2 == 2 && local_3 == 1) {
        ClearBitFlagOnIndirectPtr1(GetActor(151), 64 | 0x20000000);
    } else if (local_2 == 1 && local_3 == 3 || local_2 == 3 && local_3 == 1) {
        ClearBitFlagOnIndirectPtr1(GetActor(150), 64 | 0x20000000);
    } else if (local_2 == 2 && local_3 == 3 || local_2 == 3 && local_3 == 2) {
        ClearBitFlagOnIndirectPtr1(GetActor(149), 64 | 0x20000000);
    }
    ForwardSpawnParams5(GetActor(156), GetActor(159), 24689, 40.0f, 40.0f);
    SetActorExtraDataFloatField0x68(GetActor(156), 0.5f);
    SetLilyPadLaunch(GetActor(156), 2.5f, 73.0f);
    SetActorSubStateAnglesAt0x6C(GetActor(156), 3.0f, 0.3f, 3.0f);
    AttachType8ControllerActor(GetActor(157), 1);
    SetLilyPadTextures(GetActor(156), GetActor(157), 152, 153, 154, 155);
    ForwardSpawnParams5(GetActor(159), GetActor(156), 25024, 25.5f, 27.5f);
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

sub_082DB(arg0) {
    var local_2, local_3, local_4;
    if (arg0 >= 0) {
        DispatchLevelDataField(24, arg0);
        local_2 = ForwardLevelDataParams3(arg0, 0);
        local_3 = ForwardLevelDataParams3(arg0, 1);
        local_4 = ForwardLevelDataParams3(arg0, 2);
        ForwardVec3(local_2, local_3, local_4);
        sub_08946();
    } else {
        ForwardVec3FromLevelData();
        DispatchLevelDataField(24, -1);
        sub_08E7E();
    }
    DispatchLevelDataField(20, 0);
    return;
}

sub_08346(arg0) {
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

sub_08399(arg0) {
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

sub_08463(arg0) {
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

sub_084AD(arg0) {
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
                if (!(!sub_08346(local_7))) {
                    local_6 = DispatchLevelDataField(9, 0);
                    if (local_5 >= local_6 && sub_08876()) {
                        local_7 = sub_08463(local_6) + sub_08399(local_7);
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

sub_085A5(arg0) {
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
                    if (sub_08876()) {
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

sub_08724(arg0) {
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

sub_087F0() {
    var local_2, local_3, local_4;
    local_3 = DispatchLevelDataField(18, 0);
    local_4 = DispatchLevelDataField(15, 0);
    if (local_3 > local_4) {
        if (ForwardFloatMul(local_4, 0.5f) > DispatchLevelDataField(12, 0)) {
            sub_08E7E();
            g[4101] = DispatchLevelDataField(12, 0);
            if (ForwardFloatMul(local_4, 0.5f) < g[4101]) {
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
        sub_08CB7();
        local_3 = sub_08B62();
    }
    DispatchLevelDataField(4, local_5);
    DispatchLevelDataField(5, local_6);
    local_2 = local_3;
    return local_2;
}

sub_08946() {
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
        sub_08C8F(g[4101]);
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
            sub_08E08();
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

sub_08C8F(arg0) {
    var local_2;
    local_2 = DispatchLevelDataField(0, 0);
    if (fabsf(local_2) >= 0.5f) {
        DispatchLevelDataField(6, local_2);
    }
    return;
}

sub_08CB7() {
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

sub_08D78() {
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

sub_08E08() {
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
            goto L08E72;
        }
        if (local_2 < g[4097]) {
            goto L08E72;
        }
        local_3 += 1;
    } while (local_3 < 30);
    local_5 = local_6;
L08E72:
    DispatchLevelDataField(4, local_5);
    return;
}

sub_08E7E() {
    var local_2, local_3, local_4, local_5;
    g[4097] = DispatchLevelDataField(9, 0);
    g[4101] = DispatchLevelDataField(12, 0);
    local_2 = g[4101];
    local_4 = DispatchLevelDataField(1, 0);
    do {
        local_3 = local_2;
        local_5 = local_4;
        local_4 = DispatchLevelDataField(7, -1.0f);
        sub_08C8F(local_2);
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
    g[4106] = 1020;
    g[4107] = 1011;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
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
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1015;
    g[4103] = 1000;
    g[4104] = 1005;
    g[4105] = 1029;
    g[4106] = 1020;
    g[4107] = 1011;
    g[4108] = 0;
    sub_08275();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_084AD(90.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_084AD(50.0f);
        break;
    case 2:
        g[4108] = 0;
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
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_082DB(local_2);
    end;
}

event_16(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 1011;
    g[4104] = 1020;
    g[4105] = 1030;
    g[4106] = 1000;
    g[4107] = 0;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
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
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1007;
    g[4103] = 1029;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1015;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_084AD(90.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_084AD(60.0f);
        break;
    case 2:
        g[4108] = 0;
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
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 1011;
    g[4104] = 1020;
    g[4105] = 1030;
    g[4106] = 1000;
    g[4107] = 0;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_084AD(90.0f);
        break;
    case 1:
        local_2 = sub_084AD(45.0f);
        break;
    case 2:
        g[4108] = 20.0f;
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
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 1027;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 10 + 11);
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
    sub_08275();
    local_3 = GetLevelDataValue(11, 0);
    if (local_3 >= 2) {
        if (GetLevelDataValue(13, arg0) + 700 < g[4110]) {
            ForwardArraySlotField0x9C(arg0, 36608);
            sub_08F00(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 10 + 4);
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
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1028;
    g[4103] = 1029;
    g[4104] = 1020;
    g[4105] = 1015;
    g[4106] = 1011;
    g[4107] = 0;
    g[4108] = 0;
    sub_08275();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_084AD(180.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_084AD(30.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_084AD(20.0f);
        break;
    case 3:
        g[4108] = 0;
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
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_082DB(local_2);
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
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 1029;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 0;
    g[4107] = 0;
    g[4108] = 0;
    sub_08275();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_084AD(180.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_084AD(90.0f);
        break;
    case 2:
        g[4108] = 0;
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
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_082DB(local_2);
    end;
}

event_24(arg0, arg1) {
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
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 1011;
    g[4104] = 1020;
    g[4105] = 1030;
    g[4106] = 1000;
    g[4107] = 0;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_084AD(90.0f);
        break;
    case 1:
        g[4108] = 20.0f;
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
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1007;
    g[4103] = 1029;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1027;
    g[4107] = 1020;
    g[4108] = 0;
    sub_08275();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_084AD(180.0f);
        break;
    case 1:
        g[4108] = 18.0f;
        local_2 = sub_084AD(90.0f);
        break;
    case 2:
        g[4108] = 18.0f;
        local_2 = sub_084AD(90.0f);
        break;
    case 3:
        g[4108] = 18.0f;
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
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_082DB(local_2);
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
    g[4106] = 1006;
    g[4107] = 1007;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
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
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 1007;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1011;
    g[4108] = 0;
    sub_08275();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_084AD(50.0f);
        break;
    case 1:
        DispatchLevelDataField(30, ForwardFloatAdd(0.6f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.15f)));
        g[4108] = 0;
        local_2 = sub_084AD(60.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_084AD(1.0f);
        break;
    case 3:
        g[4108] = 0;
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
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_082DB(local_2);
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
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1000;
    g[4103] = 1031;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1002;
    g[4107] = 1004;
    g[4108] = 0;
    sub_08275();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_084AD(90.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_084AD(90.0f);
        break;
    case 2:
        g[4108] = 0;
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
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_082DB(local_2);
    end;
}

event_31(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1027;
    g[4107] = 1029;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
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
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 1011;
    g[4104] = 1020;
    g[4105] = 1030;
    g[4106] = 1000;
    g[4107] = 0;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
        g[4108] = 20.0f;
        local_2 = sub_084AD(90.0f);
        break;
    case 1:
        local_2 = sub_084AD(45.0f);
        break;
    case 2:
        g[4108] = 20.0f;
        local_2 = sub_084AD(60.0f);
        break;
    case 3:
        DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
        g[4108] = 20.0f;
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
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1004;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1027;
    g[4107] = 1029;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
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
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 1027;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_4 = SetResultToSmallRandom() % 10 + 1;
        if (local_4 < 4) {
            g[4108] = 0;
        } else {
            g[4108] = 20.0f;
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
    local_4 = GetLevelDataValue(14, 0);
    local_6 = GetLevelDataValue(10, 0);
    local_7 = GetLevelDataValue(9, 0);
    if (local_7 == 1 && local_6 == 2) {
        g[4112] = 71;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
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
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 1 && local_6 == 3) {
        g[4112] = 72;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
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
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 2 && local_6 == 1) {
        g[4112] = 73;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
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
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 2 && local_6 == 3) {
        g[4112] = 74;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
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
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 3 && local_6 == 1) {
        g[4112] = 75;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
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
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else {
        g[4112] = 76;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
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
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    }
    return;
}
