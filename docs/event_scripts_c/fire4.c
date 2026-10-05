// fire4.db: 34 events, 32 subroutines (tools/kerovm_decompile.py)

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
            sub_05476();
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

sub_05310() {
    var local_2, local_3, local_4, local_5;
    local_2 = GetLevelDataValue(10, 0);
    local_3 = GetLevelDataValue(4, 0);
    local_4 = GetLevelDataValue(17, 0);
    local_5 = GetLevelDataValue(18, 0);
    switch (local_2) {
    case 1:
        SetVec3FieldViaIndirectPtr0x38(local_3, 10.54f, 2.45f, 57.95f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 10.54f, 2.45f, 57.95f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 10.54f, 2.45f, 57.95f);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 83.0f, 1.8f, 50.5f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 83.0f, 1.8f, 50.5f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 83.0f, 1.8f, 50.5f);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 23.7f, 0.35f, 97.92f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 23.7f, 0.35f, 97.92f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 23.7f, 0.35f, 97.92f);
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

sub_05476() {
    var local_2, local_3, local_4, local_5, local_6, local_7, local_8, local_9, local_10, local_11, local_12, local_13, local_14, local_15, local_16;
    sub_05310();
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
        ForwardAxisAngleToSceneRotation(-0.131f, -0.985f, 0.106f, 1.555f);
        SetVecXYZ(7.56f, 3.24f, 57.85f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 7.56f, 3.24f, 57.85f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 7.56f, 3.24f, 57.85f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 7.56f, 3.24f, 57.85f);
        }
        break;
    case 2:
        ForwardAxisAngleToSceneRotation(-0.232f, 0.952f, -0.191f, 1.132f);
        SetVecXYZ(86.59f, 3.44f, 49.01f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 86.59f, 3.44f, 49.01f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 86.59f, 3.44f, 49.01f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 86.59f, 3.44f, 49.01f);
        }
        break;
    case 3:
        ForwardAxisAngleToSceneRotation(-0.119f, -0.983f, 0.133f, 1.985f);
        SetVecXYZ(20.67f, 1.37f, 99.28f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 21.1f, 1.32f, 99.0f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 21.1f, 1.32f, 99.0f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 21.1f, 1.32f, 99.0f);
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
            ForwardThreeValuesWithSelf(12706, local_7, local_6);
            break;
        case 1:
            ForwardThreeValuesWithSelf(13790, local_7, local_6);
            break;
        case 2:
            ForwardThreeValuesWithSelf(15175, local_7, local_6);
            break;
        case 3:
            ForwardThreeValuesWithSelf(12984, local_7, local_6);
            break;
        case 4:
            ForwardThreeValuesWithSelf(13387, local_7, local_6);
            break;
        case 7:
            ForwardThreeValuesWithSelf(14109, local_7, local_6);
            break;
        case 8:
            ForwardThreeValuesWithSelf(14316, local_7, local_6);
            break;
        case 5:
            ForwardThreeValuesWithSelf(14523, local_7, local_6);
            break;
        case 6:
            ForwardThreeValuesWithSelf(14849, local_7, local_6);
            break;
        case 9:
            ForwardThreeValuesWithSelf(15389, local_7, local_6);
            break;
        case 10:
            ForwardThreeValuesWithSelf(15849, local_7, local_6);
            if (local_11) {
                ForwardThreeValuesWithSelf(15849, local_11, 0);
            }
            if (local_12) {
                ForwardThreeValuesWithSelf(15849, local_12, 0);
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
            ForwardThreeValuesWithSelf(16033, local_7, local_6);
            break;
        case 18:
            ForwardThreeValuesWithSelf(16324, local_7, local_6);
            break;
        case 19:
            ForwardThreeValuesWithSelf(16496, local_7, local_6);
            break;
        }
    } else if (local_14 == 7) {
        switch (local_16) {
        case 0:
            ForwardThreeValuesWithSelf(12763, local_7, local_6);
            break;
        case 1:
            ForwardThreeValuesWithSelf(13889, local_7, local_6);
            break;
        case 2:
            ForwardThreeValuesWithSelf(15260, local_7, local_6);
            break;
        case 3:
            ForwardThreeValuesWithSelf(13125, local_7, local_6);
            break;
        case 4:
            ForwardThreeValuesWithSelf(13528, local_7, local_6);
            break;
        case 7:
            ForwardThreeValuesWithSelf(14166, local_7, local_6);
            break;
        case 8:
            ForwardThreeValuesWithSelf(14373, local_7, local_6);
            break;
        case 5:
            ForwardThreeValuesWithSelf(14622, local_7, local_6);
            break;
        case 6:
            ForwardThreeValuesWithSelf(14948, local_7, local_6);
            break;
        case 9:
            ForwardThreeValuesWithSelf(15446, local_7, local_6);
            break;
        case 10:
            ForwardThreeValuesWithSelf(15673, local_7, local_6);
            if (local_11) {
                ForwardThreeValuesWithSelf(15896, local_11, 0);
            }
            if (local_12) {
                ForwardThreeValuesWithSelf(15896, local_12, 0);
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
            ForwardThreeValuesWithSelf(16132, local_7, local_6);
            break;
        case 18:
            ForwardThreeValuesWithSelf(16367, local_7, local_6);
            break;
        case 19:
            ForwardThreeValuesWithSelf(16560, local_7, local_6);
            break;
        }
    } else if (local_14 == 9) {
        switch (local_16) {
        case 0:
            ForwardThreeValuesWithSelf(12841, local_7, local_6);
            break;
        case 1:
            ForwardThreeValuesWithSelf(13946, local_7, local_6);
            break;
        case 2:
            ForwardThreeValuesWithSelf(15275, local_7, local_6);
            break;
        case 3:
            ForwardThreeValuesWithSelf(13266, local_7, local_6);
            break;
        case 4:
            ForwardThreeValuesWithSelf(13669, local_7, local_6);
            break;
        case 7:
            ForwardThreeValuesWithSelf(14223, local_7, local_6);
            break;
        case 8:
            ForwardThreeValuesWithSelf(14430, local_7, local_6);
            break;
        case 5:
            ForwardThreeValuesWithSelf(14700, local_7, local_6);
            break;
        case 6:
            ForwardThreeValuesWithSelf(15026, local_7, local_6);
            break;
        case 9:
            ForwardThreeValuesWithSelf(15503, local_7, local_6);
            break;
        case 10:
            ForwardThreeValuesWithSelf(15733, local_7, local_6);
            if (local_11) {
                ForwardThreeValuesWithSelf(15943, local_11, 0);
            }
            if (local_12) {
                ForwardThreeValuesWithSelf(15943, local_12, 0);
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
            ForwardThreeValuesWithSelf(16189, local_7, local_6);
            break;
        case 18:
            ForwardThreeValuesWithSelf(16410, local_7, local_6);
            break;
        case 19:
            ForwardThreeValuesWithSelf(16603, local_7, local_6);
            break;
        }
    } else if (local_14 == 10) {
        switch (local_16) {
        case 0:
            ForwardThreeValuesWithSelf(12898, local_7, local_6);
            break;
        case 1:
            ForwardThreeValuesWithSelf(14045, local_7, local_6);
            break;
        case 2:
            ForwardThreeValuesWithSelf(15332, local_7, local_6);
            break;
        case 3:
            ForwardThreeValuesWithSelf(13323, local_7, local_6);
            break;
        case 4:
            ForwardThreeValuesWithSelf(13726, local_7, local_6);
            break;
        case 7:
            ForwardThreeValuesWithSelf(14280, local_7, local_6);
            break;
        case 8:
            ForwardThreeValuesWithSelf(14487, local_7, local_6);
            break;
        case 5:
            ForwardThreeValuesWithSelf(14771, local_7, local_6);
            break;
        case 6:
            ForwardThreeValuesWithSelf(15097, local_7, local_6);
            break;
        case 9:
            ForwardThreeValuesWithSelf(15560, local_7, local_6);
            break;
        case 10:
            ForwardThreeValuesWithSelf(15793, local_7, local_6);
            if (local_11) {
                ForwardThreeValuesWithSelf(15990, local_11, 0);
            }
            if (local_12) {
                ForwardThreeValuesWithSelf(15990, local_12, 0);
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
            ForwardThreeValuesWithSelf(16246, local_7, local_6);
            break;
        case 18:
            ForwardThreeValuesWithSelf(16453, local_7, local_6);
            break;
        case 19:
            ForwardThreeValuesWithSelf(16646, local_7, local_6);
            break;
        }
    } else {
        switch (local_16) {
        case 0:
            ForwardThreeValuesWithSelf(12941, local_7, local_6);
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
        sub_03025(0, 0);
        break;
    }
    end;
}

event_2(arg0, arg1) {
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

event_5(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(209));
    end;
}

event_6(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(211));
    end;
}

event_7(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(268));
    end;
}

event_8(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(269));
    end;
}

event_9(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(270));
    end;
}

event_10(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(271));
    end;
}

event_11(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(272));
    end;
}

event_12(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(280));
    end;
}

event_13(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(281));
    end;
}

event_14(arg0, arg1) {
    var local_4, local_5, local_6;
    if (CheckMusicEnabled()) {
        DispatchOneArgByFlag1(13, 1);
    }
    SetLevelDataField0x85F8(69);
    sub_02284();
    SetSkyDomePosition(50.0f, 0, 60.0f);
    sub_0A00B();
    QueueActorSpawnA(GetActor(10), 70);
    QueueActorSpawnA(GetActor(11), 70);
    QueueActorSpawnA(GetActor(12), 70);
    QueueActorSpawnA(GetActor(13), 70);
    QueueActorSpawnA(GetActor(14), 70);
    QueueActorSpawnA(GetActor(15), 70);
    QueueActorSpawnA(GetActor(16), 70);
    QueueActorSpawnA(GetActor(17), 70);
    QueueActorSpawnA(GetActor(18), 70);
    QueueActorSpawnA(GetActor(19), 70);
    QueueActorSpawnA(GetActor(20), 70);
    QueueActorSpawnA(GetActor(21), 70);
    InitSmushy(GetActor(54), 61, 24860);
    InitSmushy(GetActor(55), 61, 24860);
    InitSmushy(GetActor(56), 61, 24860);
    InitSmushy(GetActor(58), 61, 24860);
    InitSmushy(GetActor(59), 61, 24860);
    InitSmushy(GetActor(60), 61, 24860);
    InitSmushy(GetActor(61), 61, 24860);
    InitSmushy(GetActor(63), 61, 24860);
    InitSmushy(GetActor(109), 61, 24860);
    InitSmushy(GetActor(110), 61, 24860);
    InitSmushy(GetActor(111), 61, 24860);
    InitSmushy(GetActor(112), 61, 24860);
    InitSmushy(GetActor(198), 61, 24860);
    InitSmushy(GetActor(199), 61, 24860);
    InitSmushy(GetActor(261), 61, 24860);
    InitSmushy(GetActor(262), 61, 24860);
    SetActorExtraDataField0x1CPacked(GetActor(64), 10);
    SetActorExtraDataField0x1CPacked(GetActor(65), 10);
    SetActorExtraDataField0x1CPacked(GetActor(66), 10);
    SetActorExtraDataField0x1CPacked(GetActor(67), 10);
    SetActorExtraDataField0x1CPacked(GetActor(68), 10);
    SetActorExtraDataField0x1CPacked(GetActor(69), 10);
    SetActorExtraDataField0x1CPacked(GetActor(70), 10);
    SetActorExtraDataField0x1CPacked(GetActor(71), 10);
    SetActorExtraDataField0x1CPacked(GetActor(72), 10);
    SetActorExtraDataField0x1CPacked(GetActor(73), 10);
    SetActorExtraDataField0x1CPacked(GetActor(74), 10);
    SetActorExtraDataField0x1CPacked(GetActor(75), 10);
    SetActorExtraDataField0x1CPacked(GetActor(76), 10);
    SetActorExtraDataField0x1CPacked(GetActor(77), 10);
    SetActorExtraDataField0x1CPacked(GetActor(78), 10);
    SetActorExtraDataField0x1CPacked(GetActor(79), 10);
    SetActorExtraDataField0x1CPacked(GetActor(80), 10);
    SetActorExtraDataField0x1CPacked(GetActor(246), 10);
    SetActorExtraDataField0x1CPacked(GetActor(247), 10);
    SetActorExtraDataField0x1CPacked(GetActor(248), 10);
    SetActorExtraDataField0x1CPacked(GetActor(249), 10);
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
    SetActorExtraDataField0x1CPacked(GetActor(130), 50);
    SetActorExtraDataField0x1CPacked(GetActor(131), 50);
    SetActorExtraDataField0x1CPacked(GetActor(132), 50);
    SetActorExtraDataField0x1CPacked(GetActor(133), 50);
    SetActorExtraDataField0x1CPacked(GetActor(134), 50);
    SetActorExtraDataField0x1CPacked(GetActor(135), 50);
    SetActorExtraDataField0x1CPacked(GetActor(136), 50);
    SetActorExtraDataField0x1CPacked(GetActor(137), 50);
    SetActorExtraDataField0x1CPacked(GetActor(138), 50);
    SetActorExtraDataField0x1CPacked(GetActor(139), 50);
    SetActorExtraDataField0x1CPacked(GetActor(140), 50);
    SetActorExtraDataField0x1CPacked(GetActor(141), 50);
    SetActorExtraDataField0x1CPacked(GetActor(142), 50);
    SetActorExtraDataField0x1CPacked(GetActor(143), 50);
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
    SetActorExtraDataField0x1CPacked(GetActor(178), 50);
    SetActorExtraDataField0x1CPacked(GetActor(191), 50);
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
    SetActorExtraDataField0x1CPacked(GetActor(179), 100);
    SetActorExtraDataField0x1CPacked(GetActor(180), 100);
    SetActorExtraDataField0x1CPacked(GetActor(181), 100);
    SetActorExtraDataField0x1CPacked(GetActor(182), 100);
    SetActorExtraDataField0x1CPacked(GetActor(183), 100);
    SetActorExtraDataField0x1CPacked(GetActor(184), 100);
    SetActorExtraDataField0x1CPacked(GetActor(185), 100);
    SetActorExtraDataField0x1CPacked(GetActor(186), 100);
    SetActorExtraDataField0x1CPacked(GetActor(187), 100);
    SetActorExtraDataField0x1CPacked(GetActor(188), 100);
    SetActorExtraDataField0x1CPacked(GetActor(189), 100);
    SetActorExtraDataField0x1CPacked(GetActor(190), 100);
    SetActorExtraDataField0x1CPacked(GetActor(192), 100);
    SetActorExtraDataField0x1CPacked(GetActor(193), 100);
    SetActorExtraDataField0x1CPacked(GetActor(194), 100);
    SetActorExtraDataField0x1CPacked(GetActor(195), 100);
    SetActorExtraDataField0x1CPacked(GetActor(196), 100);
    SetActorExtraDataField0x1CPacked(GetActor(197), 100);
    SetActorExtraDataField0x1CPacked(GetActor(250), 100);
    SetActorExtraDataField0x1CPacked(GetActor(284), 50);
    SetActorExtraDataField0x1CPacked(GetActor(285), 50);
    SetActorExtraDataField0x1CPacked(GetActor(286), 50);
    SetActorExtraDataField0x1CPacked(GetActor(287), 50);
    SetActorExtraDataField0x1CPacked(GetActor(288), 50);
    SetActorExtraDataField0x1CPacked(GetActor(295), 100);
    SetActorExtraDataField0x1CPacked(GetActor(127), 100);
    SetActorExtraDataField0x1CPacked(GetActor(128), 100);
    SetActorExtraDataField0x1CPacked(GetActor(129), 100);
    SetBitFlagOnIndirectPtr1(GetActor(127), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(128), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(129), 64 | 0x20000000);
    local_5 = GetLevelDataValue(10, 0);
    local_6 = GetLevelDataValue(9, 0);
    if (local_5 == 1 && local_6 == 2 || local_5 == 2 && local_6 == 1) {
        ClearBitFlagOnIndirectPtr1(GetActor(129), 64 | 0x20000000);
    } else if (local_5 == 1 && local_6 == 3 || local_5 == 3 && local_6 == 1) {
        ClearBitFlagOnIndirectPtr1(GetActor(128), 64 | 0x20000000);
    } else if (local_5 == 2 && local_6 == 3 || local_5 == 3 && local_6 == 2) {
        ClearBitFlagOnIndirectPtr1(GetActor(127), 64 | 0x20000000);
    }
    InitActorCollisionShapeAndLevelExitCallback(94, ForwardFloatAdd(2.0f, 0.05f), 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(95, ForwardFloatAdd(2.0f, 0.05f), 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(96, ForwardFloatAdd(2.0f, 0.05f), 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(97, ForwardFloatAdd(2.0f, 0.05f), 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(99, ForwardFloatAdd(2.0f, 0.05f), 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(100, ForwardFloatAdd(2.0f, 0.05f), 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(101, ForwardFloatAdd(2.0f, 0.05f), 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(102, ForwardFloatAdd(2.0f, 0.05f), 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(103, ForwardFloatAdd(2.0f, 0.05f), 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(104, ForwardFloatAdd(2.0f, 0.05f), 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(105, ForwardFloatAdd(2.0f, 0.05f), 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(113, ForwardFloatAdd(2.0f, 0.05f), 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(114, ForwardFloatAdd(2.0f, 0.05f), 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(115, ForwardFloatAdd(2.0f, 0.05f), 5.2f);
    InitActorCollisionShapeAndLevelExitCallback(116, ForwardFloatAdd(2.0f, 0.05f), 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(117, ForwardFloatAdd(2.0f, 0.05f), 6.3f);
    InitActorCollisionShapeAndLevelExitCallback(118, ForwardFloatAdd(2.0f, 0.05f), 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(119, ForwardFloatAdd(2.0f, 0.05f), 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(120, ForwardFloatAdd(2.0f, 0.05f), 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(121, ForwardFloatAdd(2.0f, 0.05f), 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(122, ForwardFloatAdd(2.0f, 0.05f), 5.9f);
    InitActorCollisionShapeAndLevelExitCallback(123, ForwardFloatAdd(2.0f, 0.05f), 5.8f);
    InitActorCollisionShapeAndLevelExitCallback(124, ForwardFloatAdd(2.0f, 0.05f), 5.8f);
    local_4 = SetResultToSmallRandom() % 2 + 1;
    LoadPickedActors(125, local_4);
    if (local_4 == 1) {
        SetBitFlagOnIndirectPtr1(GetActor(126), 64 | 0x20000000);
    }
    PushCandidateActor(GetActor(94));
    PushCandidateActor(GetActor(95));
    PushCandidateActor(GetActor(96));
    PushCandidateActor(GetActor(97));
    PushCandidateActor(GetActor(99));
    PushCandidateActor(GetActor(100));
    PushCandidateActor(GetActor(101));
    PushCandidateActor(GetActor(102));
    PushCandidateActor(GetActor(104));
    PushCandidateActor(GetActor(113));
    PushCandidateActor(GetActor(115));
    PushCandidateActor(GetActor(117));
    PushCandidateActor(GetActor(119));
    PushCandidateActor(GetActor(121));
    PushCandidateActor(GetActor(123));
    PlaceActorsAtRandomCandidates(local_4);
    InitFly(200, 0, 0);
    sub_011D4(201);
    sub_011D4(202);
    sub_011D4(203);
    sub_011D4(204);
    sub_011D4(205);
    sub_011D4(251);
    sub_011D4(252);
    sub_011D4(253);
    sub_011D4(254);
    sub_011D4(255);
    sub_011D4(260);
    sub_011D4(289);
    sub_011D4(290);
    sub_011D4(291);
    sub_011D4(292);
    sub_011D4(293);
    sub_011D4(294);
    SetBitFlagOnIndirectPtr1(GetActor(208), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(210), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(263), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(264), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(265), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(266), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(267), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(282), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(283), 8192);
    ForwardSpawnParams1(GetActor(206), GetActor(209), 26109, 13.0f, 58.0f);
    ForwardSpawnParams1(GetActor(207), GetActor(211), 26109, 73.0f, 35.0f);
    ForwardSpawnParams1(GetActor(273), GetActor(268), 26109, 23.0f, 66.0f);
    ForwardSpawnParams1(GetActor(274), GetActor(269), 26109, 49.0f, 89.0f);
    ForwardSpawnParams1(GetActor(275), GetActor(270), 26109, 77.0f, 86.0f);
    ForwardSpawnParams1(GetActor(276), GetActor(271), 26109, 78.0f, 99.0f);
    ForwardSpawnParams1(GetActor(277), GetActor(272), 26109, 86.0f, 96.0f);
    ForwardSpawnParams1(GetActor(278), GetActor(280), 26109, 81.0f, 52.0f);
    ForwardSpawnParams1(GetActor(279), GetActor(281), 26109, 67.0f, 95.0f);
    end;
}

sub_078D2() {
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

sub_07938(arg0) {
    var local_2, local_3, local_4;
    if (arg0 >= 0) {
        DispatchLevelDataField(24, arg0);
        local_2 = ForwardLevelDataParams3(arg0, 0);
        local_3 = ForwardLevelDataParams3(arg0, 1);
        local_4 = ForwardLevelDataParams3(arg0, 2);
        ForwardVec3(local_2, local_3, local_4);
        sub_07FA3();
    } else {
        ForwardVec3FromLevelData();
        DispatchLevelDataField(24, -1);
        sub_084DB();
    }
    DispatchLevelDataField(20, 0);
    return;
}

sub_079A3(arg0) {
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

sub_079F6(arg0) {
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

sub_07AC0(arg0) {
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

sub_07B0A(arg0) {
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
                if (!(!sub_079A3(local_7))) {
                    local_6 = DispatchLevelDataField(9, 0);
                    if (local_5 >= local_6 && sub_07ED3()) {
                        local_7 = sub_07AC0(local_6) + sub_079F6(local_7);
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

sub_07C02(arg0) {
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
                    if (sub_07ED3()) {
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

sub_07D81(arg0) {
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

sub_07E4D() {
    var local_2, local_3, local_4;
    local_3 = DispatchLevelDataField(18, 0);
    local_4 = DispatchLevelDataField(15, 0);
    if (local_3 > local_4) {
        if (ForwardFloatMul(local_4, 0.5f) > DispatchLevelDataField(12, 0)) {
            sub_084DB();
            g[4101] = DispatchLevelDataField(12, 0);
            if (ForwardFloatMul(local_4, 0.5f) < g[4101]) {
                if (sub_07FA3()) {
                    return 1;
                }
            }
        } else {
            local_2 = sub_07FA3();
        }
    } else {
        local_2 = 0;
    }
    return local_2;
}

sub_07ED3() {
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
        sub_08314();
        local_3 = sub_081BF();
    }
    DispatchLevelDataField(4, local_5);
    DispatchLevelDataField(5, local_6);
    local_2 = local_3;
    return local_2;
}

sub_07FA3() {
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
        sub_08314();
        sub_0803A();
        sub_083D5();
        CloseEventMessageWidget();
    }
    CloseEventMessageWidget();
    return;
}

sub_0803A() {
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
        sub_082EC(g[4101]);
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
            sub_08465();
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

sub_082EC(arg0) {
    var local_2;
    local_2 = DispatchLevelDataField(0, 0);
    if (fabsf(local_2) >= 0.5f) {
        DispatchLevelDataField(6, local_2);
    }
    return;
}

sub_08314() {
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

sub_083D5() {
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

sub_08465() {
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
            goto L084CF;
        }
        if (local_2 < g[4097]) {
            goto L084CF;
        }
        local_3 += 1;
    } while (local_3 < 30);
    local_5 = local_6;
L084CF:
    DispatchLevelDataField(4, local_5);
    return;
}

sub_084DB() {
    var local_2, local_3, local_4, local_5;
    g[4097] = DispatchLevelDataField(9, 0);
    g[4101] = DispatchLevelDataField(12, 0);
    local_2 = g[4101];
    local_4 = DispatchLevelDataField(1, 0);
    do {
        local_3 = local_2;
        local_5 = local_4;
        local_4 = DispatchLevelDataField(7, -1.0f);
        sub_082EC(local_2);
        DispatchLevelDataField(21, 0);
        local_2 = DispatchLevelDataField(12, 0);
    } while (local_2 > local_3 && local_2 < g[4097]);
    DispatchLevelDataField(4, local_5);
    return;
}

event_15(arg0, arg1) {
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
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(10.0f);
        }
        break;
    case 1:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(10.0f);
        }
        break;
    case 2:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(10.0f);
        }
        break;
    case 3:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(10.0f);
        }
        break;
    case 4:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(10.0f);
        }
        break;
    case 5:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(10.0f);
        }
        break;
    case 6:
        if (!sub_07E4D()) {
            local_2 = sub_07D81(10.0f);
        }
        break;
    case 7:
        if (!sub_07E4D()) {
            local_2 = sub_07D81(10.0f);
        }
        break;
    }
    sub_07938(1 | HI);
    end;
}

event_16(arg0, arg1) {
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
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(10.0f);
        }
        break;
    case 1:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(10.0f);
        }
        break;
    case 2:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(10.0f);
        }
        break;
    case 3:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(10.0f);
        }
        break;
    case 4:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(10.0f);
        }
        break;
    case 5:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(10.0f);
        }
        break;
    case 6:
        if (!sub_07E4D()) {
            local_2 = sub_07D81(10.0f);
        }
        break;
    case 7:
        if (!sub_07E4D()) {
            local_2 = sub_07D81(10.0f);
        }
        break;
    }
    sub_07938(1 | HI);
    end;
}

event_17(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1004;
    g[4103] = 1000;
    g[4104] = 1008;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1020;
    g[4108] = 0;
    sub_078D2();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 4 + 16);
        local_2 = sub_07B0A(180.0f);
        break;
    case 1:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(180.0f);
        }
        break;
    case 2:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(180.0f);
        }
        break;
    case 3:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    case 4:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(10.0f);
        }
        break;
    case 5:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(10.0f);
        }
        break;
    case 6:
        if (!sub_07E4D()) {
            local_2 = sub_07D81(10.0f);
        }
        break;
    case 7:
        if (!sub_07E4D()) {
            local_2 = sub_07D81(180.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_07938(local_2);
    end;
}

event_18(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1000;
    g[4103] = 0;
    g[4104] = 1008;
    g[4105] = 0;
    g[4106] = 1004;
    g[4107] = 0;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_07B0A(10.0f);
        break;
    case 1:
        local_2 = sub_07B0A(60.0f);
        break;
    case 2:
        local_2 = sub_07B0A(45.0f);
        break;
    case 3:
        local_2 = sub_07B0A(30.0f);
        break;
    case 4:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    case 5:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    case 6:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    case 7:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    }
    sub_07938(local_2);
    end;
}

event_19(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1008;
    g[4103] = 1004;
    g[4104] = 1000;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1020;
    g[4108] = 0;
    sub_078D2();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 6.0f;
        local_2 = sub_07B0A(180.0f);
        break;
    case 1:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(180.0f);
        }
        break;
    case 2:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(180.0f);
        }
        break;
    case 3:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    case 4:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    case 5:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    case 6:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    case 7:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(15.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_07938(local_2);
    end;
}

event_20(arg0, arg1) {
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
        local_2 = sub_07B0A(90.0f);
        break;
    case 1:
        if (!sub_07E4D()) {
            local_2 = sub_07C02(45.0f);
        }
        break;
    case 2:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(45.0f);
        }
        break;
    case 3:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    case 4:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    case 5:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    case 6:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    case 7:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    }
    sub_07938(local_2);
    end;
}

event_21(arg0, arg1) {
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
    sub_078D2();
    local_3 = GetLevelDataValue(11, 0);
    if (local_3 >= 2) {
        if (GetLevelDataValue(13, arg0) + 700 < g[4110]) {
            ForwardArraySlotField0x9C(arg0, 34141);
            sub_0855D(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 10 + 4);
        local_2 = sub_07B0A(90.0f);
        break;
    case 1:
        local_2 = sub_07B0A(60.0f);
        break;
    case 2:
        local_2 = sub_07B0A(45.0f);
        break;
    case 3:
        local_2 = sub_07B0A(30.0f);
        break;
    case 4:
        if (!sub_07E4D()) {
            local_2 = sub_07D81(20.0f);
        }
        break;
    case 5:
        if (!sub_07E4D()) {
            local_2 = sub_07D81(10.0f);
        }
        break;
    case 6:
        if (!sub_07E4D()) {
            local_2 = sub_07D81(10.0f);
        }
        break;
    case 7:
        if (!sub_07E4D()) {
            local_2 = sub_07D81(180.0f);
        }
        break;
    }
    sub_07938(local_2);
    end;
}

event_22(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1000;
    g[4103] = 1029;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1020;
    g[4108] = 0;
    sub_078D2();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_07B0A(60.0f);
        break;
    case 1:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(45.0f);
        }
        break;
    case 2:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    case 3:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    case 4:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    case 5:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    case 6:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    case 7:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_07938(local_2);
    end;
}

event_23(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1011;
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
        local_2 = sub_07B0A(180.0f);
        break;
    case 1:
        local_2 = sub_07B0A(30.0f);
        break;
    case 2:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    case 3:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    case 4:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    case 5:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    case 6:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    case 7:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    }
    sub_07938(local_2);
    end;
}

event_24(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 1000;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1011;
    g[4107] = 0;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        DispatchLevelDataField(30, ForwardFloatAdd(0.93f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
        local_2 = sub_07B0A(180.0f);
        break;
    case 1:
        local_2 = sub_07B0A(90.0f);
        break;
    case 2:
        DispatchLevelDataField(30, 0.99f);
        local_2 = sub_07B0A(60.0f);
        break;
    case 3:
        g[4108] = 10.0f;
        local_2 = sub_07B0A(45.0f);
        break;
    case 4:
        local_2 = sub_07B0A(45.0f);
        break;
    case 5:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(45.0f);
        }
        break;
    case 6:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(45.0f);
        }
        break;
    case 7:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    }
    sub_07938(local_2);
    end;
}

event_25(arg0, arg1) {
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
    g[4107] = 1008;
    g[4108] = 14.0f;
    sub_078D2();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 20.0f;
        local_2 = sub_07B0A(180.0f);
        break;
    case 1:
        g[4108] = 20.0f;
        local_2 = sub_07B0A(20.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_07B0A(10.0f);
        break;
    case 3:
        g[4108] = 14.0f;
        local_2 = sub_07B0A(10.0f);
        break;
    case 4:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(10.0f);
        }
        break;
    case 5:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(10.0f);
        }
        break;
    case 6:
        if (!sub_07E4D()) {
            local_2 = sub_07D81(10.0f);
        }
        break;
    case 7:
        if (!sub_07E4D()) {
            local_2 = sub_07D81(180.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_07938(local_2);
    end;
}

event_26(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1011;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1004;
    g[4107] = 1020;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_07B0A(180.0f);
        break;
    case 1:
        local_2 = sub_07B0A(30.0f);
        break;
    case 2:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    case 3:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    case 4:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    case 5:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    case 6:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    case 7:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    }
    sub_07938(local_2);
    end;
}

event_27(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.95f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1004;
    g[4103] = 1008;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 49;
    g[4108] = 14.0f;
    sub_078D2();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_07B0A(40.0f);
        break;
    case 1:
        g[4108] = 4.0f;
        local_2 = sub_07B0A(45.0f);
        break;
    case 2:
        g[4108] = 14.0f;
        local_2 = sub_07B0A(30.0f);
        break;
    case 3:
        g[4108] = 14.0f;
        local_2 = sub_07B0A(30.0f);
        break;
    case 4:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(15.0f);
        }
        break;
    case 5:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(15.0f);
        }
        break;
    case 6:
        if (!sub_07E4D()) {
            local_2 = sub_07D81(15.0f);
        }
        break;
    case 7:
        if (!sub_07E4D()) {
            local_2 = sub_07D81(180.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_07938(local_2);
    end;
}

event_28(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1000;
    g[4103] = 1029;
    g[4104] = 1008;
    g[4105] = 0;
    g[4106] = 1004;
    g[4107] = 1020;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_07B0A(180.0f);
        break;
    case 1:
        local_2 = sub_07B0A(30.0f);
        break;
    case 2:
        DispatchLevelDataField(30, 0.96f);
        local_2 = sub_07B0A(30.0f);
        break;
    case 3:
        local_2 = sub_07B0A(30.0f);
        break;
    case 4:
        local_2 = sub_07B0A(30.0f);
        break;
    case 5:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    case 6:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    case 7:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    }
    sub_07938(local_2);
    end;
}

event_29(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.99f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1007;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1008;
    g[4108] = 0;
    sub_078D2();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_07B0A(180.0f);
        break;
    case 1:
        g[4108] = 2.0f;
        local_2 = sub_07B0A(180.0f);
        break;
    case 2:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    case 3:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    case 4:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    case 5:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    case 6:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(15.0f);
        }
        break;
    case 7:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(15.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_07938(local_2);
    end;
}

event_30(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1008;
    g[4103] = 1000;
    g[4104] = 1029;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 0;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_07B0A(180.0f);
        break;
    case 1:
        local_2 = sub_07B0A(20.0f);
        break;
    case 2:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(45.0f);
        }
        break;
    case 3:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(45.0f);
        }
        break;
    case 4:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(45.0f);
        }
        break;
    case 5:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(45.0f);
        }
        break;
    case 6:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(45.0f);
        }
        break;
    case 7:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(45.0f);
        }
        break;
    }
    sub_07938(local_2);
    end;
}

event_31(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 1008;
    g[4104] = 1000;
    g[4105] = 0;
    g[4106] = 0;
    g[4107] = 0;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4102] = 1008;
        g[4103] = 1000;
        g[4104] = 1029;
        local_2 = sub_07B0A(180.0f);
        break;
    case 1:
        local_2 = sub_07B0A(90.0f);
        break;
    case 2:
        local_2 = sub_07B0A(60.0f);
        break;
    case 3:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(45.0f);
        }
        break;
    case 4:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(45.0f);
        }
        break;
    case 5:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(45.0f);
        }
        break;
    case 6:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(45.0f);
        }
        break;
    case 7:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    }
    sub_07938(local_2);
    end;
}

event_32(arg0, arg1) {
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
    sub_078D2();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_07B0A(45.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_07B0A(180.0f);
        break;
    case 2:
        g[4108] = 5.0f;
        local_2 = sub_07B0A(15.0f);
        break;
    case 3:
        g[4108] = 0;
        local_2 = sub_07B0A(15.0f);
        break;
    case 4:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(15.0f);
        }
        break;
    case 5:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(15.0f);
        }
        break;
    case 6:
        if (!sub_07E4D()) {
            local_2 = sub_07D81(15.0f);
        }
        break;
    case 7:
        if (!sub_07E4D()) {
            local_2 = sub_07D81(180.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_07938(local_2);
    end;
}

event_33(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1000;
    g[4103] = 1029;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 0;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_07B0A(90.0f);
        break;
    case 1:
        local_2 = sub_07B0A(180.0f);
        break;
    case 2:
        local_2 = sub_07B0A(60.0f);
        break;
    case 3:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(30.0f);
        }
        break;
    case 4:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    case 5:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    case 6:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    case 7:
        if (!sub_07E4D()) {
            local_2 = sub_07B0A(20.0f);
        }
        break;
    }
    sub_07938(local_2);
    end;
}

sub_0A00B() {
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
                    local_5 = 34831;
                    break;
                case 1:
                    local_5 = 35553;
                    break;
                case 2:
                    local_5 = 35553;
                    break;
                case 3:
                    local_5 = 35553;
                    break;
                case 4:
                    local_5 = 34831;
                    break;
                case 5:
                    local_5 = 34831;
                    break;
                case 6:
                    local_5 = 35553;
                    break;
                case 7:
                    local_5 = 35931;
                    break;
                case 8:
                    local_5 = 35931;
                    break;
                case 9:
                    local_5 = 35553;
                    break;
                case 10:
                    local_5 = 34831;
                    break;
                case 11:
                    local_5 = 34831;
                    break;
                case 12:
                    local_5 = 35553;
                    break;
                case 13:
                    local_5 = 35931;
                    break;
                case 14:
                    local_5 = 35931;
                    break;
                case 15:
                    local_5 = 34831;
                    break;
                case 16:
                    local_5 = 35553;
                    break;
                case 17:
                    local_5 = 35553;
                    break;
                case 18:
                    local_5 = 34831;
                    break;
                case 19:
                    local_5 = 35553;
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
                    local_5 = 37400;
                    break;
                case 1:
                    local_5 = 37400;
                    break;
                case 2:
                    local_5 = 37061;
                    break;
                case 3:
                    local_5 = 36684;
                    break;
                case 4:
                    local_5 = 37061;
                    break;
                case 5:
                    local_5 = 36684;
                    break;
                case 6:
                    local_5 = 37061;
                    break;
                case 7:
                    local_5 = 37061;
                    break;
                case 8:
                    local_5 = 36684;
                    break;
                case 9:
                    local_5 = 36684;
                    break;
                case 10:
                    local_5 = 37061;
                    break;
                case 11:
                    local_5 = 37061;
                    break;
                case 12:
                    local_5 = 37400;
                    break;
                case 13:
                    local_5 = 37061;
                    break;
                case 14:
                    local_5 = 36684;
                    break;
                case 15:
                    local_5 = 36684;
                    break;
                case 16:
                    local_5 = 37061;
                    break;
                case 17:
                    local_5 = 37400;
                    break;
                case 18:
                    local_5 = 37400;
                    break;
                case 19:
                    local_5 = 37061;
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
                    local_5 = 37774;
                    break;
                case 1:
                    local_5 = 37774;
                    break;
                case 2:
                    local_5 = 38149;
                    break;
                case 3:
                    local_5 = 37774;
                    break;
                case 4:
                    local_5 = 38149;
                    break;
                case 5:
                    local_5 = 37774;
                    break;
                case 6:
                    local_5 = 38149;
                    break;
                case 7:
                    local_5 = 35931;
                    break;
                case 8:
                    local_5 = 35931;
                    break;
                case 9:
                    local_5 = 38149;
                    break;
                case 10:
                    local_5 = 37774;
                    break;
                case 11:
                    local_5 = 38149;
                    break;
                case 12:
                    local_5 = 37774;
                    break;
                case 13:
                    local_5 = 37774;
                    break;
                case 14:
                    local_5 = 37774;
                    break;
                case 15:
                    local_5 = 38149;
                    break;
                case 16:
                    local_5 = 37774;
                    break;
                case 17:
                    local_5 = 38149;
                    break;
                case 18:
                    local_5 = 37774;
                    break;
                case 19:
                    local_5 = 38149;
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
                    local_5 = 38877;
                    break;
                case 1:
                    local_5 = 38877;
                    break;
                case 2:
                    local_5 = 38877;
                    break;
                case 3:
                    local_5 = 38877;
                    break;
                case 4:
                    local_5 = 38877;
                    break;
                case 5:
                    local_5 = 38877;
                    break;
                case 6:
                    local_5 = 38877;
                    break;
                case 7:
                    local_5 = 38488;
                    break;
                case 8:
                    local_5 = 35223;
                    break;
                case 9:
                    local_5 = 38877;
                    break;
                case 10:
                    local_5 = 38877;
                    break;
                case 11:
                    local_5 = 38877;
                    break;
                case 12:
                    local_5 = 38877;
                    break;
                case 13:
                    local_5 = 35223;
                    break;
                case 14:
                    local_5 = 35223;
                    break;
                case 15:
                    local_5 = 38877;
                    break;
                case 16:
                    local_5 = 38877;
                    break;
                case 17:
                    local_5 = 38877;
                    break;
                case 18:
                    local_5 = 38877;
                    break;
                case 19:
                    local_5 = 38877;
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
                    local_5 = 39920;
                    break;
                case 1:
                    local_5 = 39581;
                    break;
                case 18:
                    local_5 = 37774;
                    break;
                case 19:
                    local_5 = 38149;
                    break;
                case 2:
                    local_5 = 39206;
                    break;
                case 3:
                    local_5 = 39206;
                    break;
                case 4:
                    local_5 = 39581;
                    break;
                case 5:
                    local_5 = 39581;
                    break;
                case 6:
                    local_5 = 39920;
                    break;
                case 7:
                    local_5 = 39206;
                    break;
                case 8:
                    local_5 = 39206;
                    break;
                case 9:
                    local_5 = 39581;
                    break;
                case 10:
                    local_5 = 39206;
                    break;
                case 11:
                    local_5 = 39581;
                    break;
                case 12:
                    local_5 = 39920;
                    break;
                case 13:
                    local_5 = 39206;
                    break;
                case 14:
                    local_5 = 39206;
                    break;
                case 15:
                    local_5 = 39581;
                    break;
                case 16:
                    local_5 = 39206;
                    break;
                case 17:
                    local_5 = 39920;
                    break;
                case 18:
                    local_5 = 39920;
                    break;
                case 19:
                    local_5 = 39581;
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
                    local_5 = 40639;
                    break;
                case 1:
                    local_5 = 40267;
                    break;
                case 2:
                    local_5 = 40639;
                    break;
                case 3:
                    local_5 = 40639;
                    break;
                case 4:
                    local_5 = 40267;
                    break;
                case 5:
                    local_5 = 40639;
                    break;
                case 6:
                    local_5 = 40267;
                    break;
                case 7:
                    local_5 = 35223;
                    break;
                case 8:
                    local_5 = 40639;
                    break;
                case 9:
                    local_5 = 40639;
                    break;
                case 10:
                    local_5 = 40267;
                    break;
                case 11:
                    local_5 = 40639;
                    break;
                case 12:
                    local_5 = 40639;
                    break;
                case 13:
                    local_5 = 40639;
                    break;
                case 14:
                    local_5 = 35223;
                    break;
                case 15:
                    local_5 = 40639;
                    break;
                case 16:
                    local_5 = 40639;
                    break;
                case 17:
                    local_5 = 40639;
                    break;
                case 18:
                    local_5 = 40267;
                    break;
                case 19:
                    local_5 = 40639;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    }
    return;
}
