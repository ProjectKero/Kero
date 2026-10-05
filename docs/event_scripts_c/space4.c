// space4.db: 28 events, 29 subroutines (tools/kerovm_decompile.py)

sub_017BA(arg0, arg1, arg2, arg3, arg4, arg5, arg6) {
    StartSceneViewDuel(arg1, arg0, arg2, arg3, arg4, arg5, arg6, 0);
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

sub_02A99(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = GetLevelDataValue(5, 0);
    local_3 = UpdateLevelTallySoundAndCounter(10, arg1);
    local_4 = ForwardSpawnParams3(0, 2, 0, local_3, local_2);
    ForwardSpawnParams6(local_4, 1, 1.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_4, 0, 2.0f, 0);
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

sub_02F98(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = GetLevelDataValue(5, 0);
    local_3 = UpdateLevelTallySoundAndCounter(23, arg1);
    local_4 = ForwardSpawnParams3(0, 2, 0, local_3, local_2);
    ForwardSpawnParams6(local_4, 1, 3.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_4, 0, 1.0f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_0304A(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = GetLevelDataValue(5, 0);
    local_3 = UpdateLevelTallySoundAndCounter(24, 1);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 33.33f, 10.0f, 18.5f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 33.33f, 10.0f, 18.5f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 33.33f, 10.0f, 18.5f);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 82.42f, 20.0f, 45.0f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 82.42f, 20.0f, 45.0f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 82.42f, 20.0f, 45.0f);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 18.35f, 27.0f, 66.85f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 18.35f, 27.0f, 66.85f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 18.35f, 27.0f, 66.85f);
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
        ForwardAxisAngleToSceneRotation(-0.308f, -0.944f, 0.108f, 0.913f);
        SetVecXYZ(30.34f, 11.3f, 16.1f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 30.34f, 11.3f, 16.1f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 30.34f, 11.3f, 16.1f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 30.34f, 11.3f, 16.1f);
        }
        break;
    case 2:
        ForwardAxisAngleToSceneRotation(-0.113f, 0.984f, -0.13f, 1.59f);
        SetVecXYZ(86.34f, 21.09f, 45.01f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 86.34f, 21.09f, 45.01f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 86.34f, 21.09f, 45.01f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 86.34f, 21.09f, 45.01f);
        }
        break;
    case 3:
        ForwardAxisAngleToSceneRotation(0.061f, 0.989f, -0.133f, 3.875f);
        SetVecXYZ(15.84f, 28.24f, 69.56f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 15.84f, 28.24f, 69.56f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 15.84f, 28.24f, 69.56f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 15.84f, 28.24f, 69.56f);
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
    case 7:
        sub_02A99(0, 0);
        break;
    }
    end;
}

event_2(arg0, arg1) {
    switch (arg1) {
    case 0:
        CopySceneSlotView(1, 0);
        ForwardActorPoolValue(1);
        SetGameContextByte0x2F0(4);
        SetScenePositionFromRotatedOffset(GetLevelDataValue(5, 0), 0, 10.0f, 5.0f);
        break;
    case 1:
        break;
    case 2:
        SetGameContextByte0x2F0(1);
        break;
    case 3:
        ForwardActorPoolValue(0);
        ForwardActorPair();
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
        local_2 = GetLevelDataValue(5, 0);
        StartSceneView(arg0, 1, 0);
        sub_017BA(arg0, local_2, 4.0f, 0, 5.0f, 0, 0);
        SetGameContextByte0x2F0(18);
        SetGameContextByte0x38D(1);
        sub_02F98(arg0, 0);
        break;
    case 1:
        HandOverSceneView(arg0, 0, 1);
        SetGameContextByte0x38D(0);
        ForwardActorPair();
        break;
    case 2:
        break;
    case 3:
        break;
    }
    end;
}

event_5(arg0, arg1) {
    var local_2, local_3, local_4, local_5;
    local_5 = arg1;
    if (0 == local_5) {
        local_3 = 0;
        local_2 = GetLevelDataValue(5, 0);
        local_4 = GetActor(232);
        if (local_3 == 0) {
            if (IsInLocalBox(arg0, -2.5f, 0, -1.0f, 1.0f, -1.0f, 1.0f, local_2)) {
                local_3 = 100;
            }
        }
        if (local_3 == 0) {
            if (IsInLocalBox(arg0, -2.5f, 0, -1.75f, 1.75f, -1.75f, 1.75f, local_2)) {
                local_3 = 30;
            }
        }
        if (local_3 == 0) {
            if (IsInLocalBox(arg0, -2.5f, 0, -2.4375f, 2.4375f, -2.4375f, 2.4375f, local_2)) {
                local_3 = 70;
            }
        }
        if (local_3 == 0) {
            if (IsInLocalBox(arg0, 2.5f, 0, -1.0f, 1.0f, -1.0f, 1.0f, local_2)) {
                local_3 = 100;
            }
        }
        if (local_3 == 0) {
            if (IsInLocalBox(arg0, 2.5f, 0, -1.75f, 1.75f, -1.75f, 1.75f, local_2)) {
                local_3 = 30;
            }
        }
        if (local_3 == 0) {
            if (IsInLocalBox(arg0, 2.5f, 0, -2.4375f, 2.4375f, -2.4375f, 2.4375f, local_2)) {
                local_3 = 70;
            }
        }
        if (local_3 == 0) {
            sub_0304A(arg0, 2);
        } else {
            SetActorExtraDataShortField0x1C(local_4, local_3);
            SetActorCode41Catcher(arg0, local_4);
        }
    }
    end;
}

event_6(arg0, arg1) {
    var local_2, local_3, local_4, local_5;
    local_5 = arg1;
    if (0 == local_5) {
        local_3 = 0;
        local_2 = GetLevelDataValue(5, 0);
        local_4 = GetActor(232);
        if (local_3 == 0) {
            if (IsInLocalBox(arg0, -2.5f, 0, -0.7014f, 0.7014f, -0.7014f, 0.7014f, local_2)) {
                local_3 = 100;
            }
        }
        if (local_3 == 0) {
            if (IsInLocalBox(arg0, -2.5f, 0, -1.5f, 1.5f, -1.5f, 1.5f, local_2)) {
                local_3 = 70;
            }
        }
        if (local_3 == 0) {
            if (IsInLocalBox(arg0, -2.5f, 0, -2.4375f, 2.4375f, -2.4375f, 2.4375f, local_2)) {
                local_3 = 50;
            }
        }
        if (local_3 == 0) {
            if (IsInLocalBox(arg0, 2.5f, 0, -0.7014f, 0.7014f, -0.7014f, 0.7014f, local_2)) {
                local_3 = 100;
            }
        }
        if (local_3 == 0) {
            if (IsInLocalBox(arg0, 2.5f, 0, -1.5f, 1.5f, -1.5f, 1.5f, local_2)) {
                local_3 = 70;
            }
        }
        if (local_3 == 0) {
            if (IsInLocalBox(arg0, 2.5f, 0, -2.4375f, 2.4375f, -2.4375f, 2.4375f, local_2)) {
                local_3 = 50;
            }
        }
        if (local_3 == 0) {
            local_3 = 30;
        }
        SetActorExtraDataShortField0x1C(local_4, local_3);
        SetActorCode41Catcher(arg0, local_4);
    }
    end;
}

event_7(arg0, arg1) {
    var local_2, local_3, local_4, local_5;
    local_5 = arg1;
    if (0 == local_5) {
        local_3 = 0;
        local_2 = GetLevelDataValue(5, 0);
        local_4 = GetActor(232);
        if (IsInLocalRadius(arg0, 0, 0, 1.1875f, local_2)) {
            local_3 = 100;
        }
        if (local_3 == 0) {
            if (IsInLocalRadius(arg0, 0, 0, 1.9375f, local_2)) {
                local_3 = 30;
            }
        }
        if (local_3 == 0) {
            if (IsInLocalRadius(arg0, 0, 0, 2.875f, local_2)) {
                local_3 = 70;
            }
        }
        if (local_3 == 0) {
            sub_0304A(arg0, 2);
        } else {
            SetActorExtraDataShortField0x1C(local_4, local_3);
            SetActorCode41Catcher(arg0, local_4);
        }
    }
    end;
}

event_8(arg0, arg1) {
    var local_2, local_3, local_4, local_5;
    local_5 = arg1;
    if (0 == local_5) {
        local_3 = 0;
        local_2 = GetLevelDataValue(5, 0);
        local_4 = GetActor(232);
        if (IsInLocalRadius(arg0, 0, 0, 1.5f, local_2)) {
            local_3 = 30;
        }
        if (local_3 == 0) {
            if (IsInLocalRadius(arg0, 0, 0, 2.75f, local_2)) {
                local_3 = 50;
            }
        }
        if (local_3 == 0) {
            local_3 = 70;
        }
        SetActorExtraDataShortField0x1C(local_4, local_3);
        SetActorCode41Catcher(arg0, local_4);
    }
    end;
}

event_9(arg0, arg1) {
    var local_2, local_3, local_4, local_5, local_6;
    local_5 = 0;
    local_6 = arg1;
    if (0 == local_6) {
        local_3 = 0;
        local_2 = GetLevelDataValue(5, 0);
        local_4 = GetActor(232);
        if (IsInLocalRadius(arg0, 0, 0, 1.125f, local_2)) {
            local_3 = 100;
        }
        if (local_3 == 0) {
            if (IsInLocalRadius(arg0, 0, 0, 2.083f, local_2)) {
                local_3 = 30;
            }
        }
        if (local_3 == 0) {
            if (IsInLocalRadius(arg0, 0, 0, 3.041f, local_2)) {
                local_3 = 70;
            }
        }
        if (local_3 == 0) {
            if (IsInLocalRadius(arg0, 0, 0, 4.0f, local_2)) {
                local_3 = 50;
            }
        }
        if (local_3 == 0) {
            if (IsInLocalBox(arg0, -7.0f, 0, -1.28f, 1.28f, -1.28f, 1.28f, local_2)) {
                local_3 = 50;
            }
        }
        if (local_3 == 0) {
            if (IsInLocalBox(arg0, -7.0f, 0, -2.245f, 2.245f, -2.245f, 2.245f, local_2)) {
                local_3 = 30;
            }
        }
        if (local_3 == 0) {
            if (IsInLocalBox(arg0, -7.0f, 0, -3.1f, 3.1f, -3.1f, 3.1f, local_2)) {
                local_3 = 70;
            }
        }
        if (local_3 == 0) {
            if (IsInLocalBox(arg0, 7.0f, 0, -1.28f, 1.28f, -1.28f, 1.28f, local_2)) {
                local_3 = 50;
            }
        }
        if (local_3 == 0) {
            if (IsInLocalBox(arg0, 7.0f, 0, -2.245f, 2.245f, -2.245f, 2.245f, local_2)) {
                local_3 = 30;
            }
        }
        if (local_3 == 0) {
            if (IsInLocalBox(arg0, 7.0f, 0, -3.1f, 3.1f, -3.1f, 3.1f, local_2)) {
                local_3 = 70;
            }
        }
        if (local_3 == 0) {
            local_3 = 0;
            local_5 = 1;
        }
        SetActorExtraDataShortField0x1C(local_4, local_3);
        if (local_5) {
            local_4 = 0;
        }
        SetActorCode41Catcher(arg0, local_4);
    }
    end;
}

event_10(arg0, arg1) {
    var local_4, local_5, local_6;
    if (CheckMusicEnabled()) {
        DispatchOneArgByFlag1(9, 1);
    }
    SetLevelDataFloatField0x8600(60.0f);
    SetLevelDataField0x85F8(68);
    sub_02185();
    SetSkyDomePosition(45.0f, -5.0f, 45.0f);
    sub_095CB();
    ConfigureActorFromCtx(GetActor(60), 1.2f, 4.0f, 0.5f);
    ConfigureActorFromCtx(GetActor(61), 1.2f, 4.0f, 0.5f);
    ConfigureActorFromCtx(GetActor(62), 1.2f, 4.0f, 0.5f);
    SetActorExtraDataField0x1CPacked(GetActor(53), 100);
    SetActorExtraDataField0x1CPacked(GetActor(54), 100);
    SetActorExtraDataField0x1CPacked(GetActor(55), 100);
    SetBitFlagOnIndirectPtr1(GetActor(53), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(54), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(55), 64 | 0x20000000);
    SetActorExtraDataField0x1CPacked(GetActor(73), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(74), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(75), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(76), 32771);
    SetActorExtraDataField0x1CPacked(GetActor(77), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(78), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(79), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(80), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(81), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(82), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(83), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(84), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(85), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(86), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(87), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(88), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(89), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(90), 32771);
    SetActorExtraDataField0x1CPacked(GetActor(91), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(92), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(93), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(94), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(95), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(96), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(97), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(98), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(99), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(100), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(101), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(102), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(103), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(104), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(105), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(106), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(107), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(108), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(109), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(110), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(111), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(112), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(113), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(114), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(115), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(116), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(117), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(118), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(119), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(120), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(121), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(122), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(123), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(124), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(125), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(126), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(127), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(128), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(129), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(130), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(131), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(132), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(133), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(134), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(135), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(136), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(137), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(138), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(139), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(140), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(141), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(142), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(143), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(144), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(145), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(146), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(147), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(148), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(149), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(150), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(151), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(152), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(153), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(154), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(155), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(156), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(157), 32771);
    SetActorExtraDataField0x1CPacked(GetActor(158), 32771);
    SetActorExtraDataField0x1CPacked(GetActor(159), 32771);
    SetActorExtraDataField0x1CPacked(GetActor(160), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(161), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(162), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(163), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(164), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(165), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(166), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(167), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(168), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(169), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(170), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(171), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(172), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(173), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(174), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(175), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(176), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(177), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(178), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(179), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(180), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(181), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(182), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(183), 32770);
    SetActorExtraDataField0x1CPacked(GetActor(184), 32770);
    local_4 = GetLevelDataValue(10, 0);
    local_5 = GetLevelDataValue(9, 0);
    if (local_4 == 1 && local_5 == 2 || local_4 == 2 && local_5 == 1) {
        ClearBitFlagOnIndirectPtr1(GetActor(55), 64 | 0x20000000);
    } else if (local_4 == 1 && local_5 == 3 || local_4 == 3 && local_5 == 1) {
        ClearBitFlagOnIndirectPtr1(GetActor(54), 64 | 0x20000000);
    } else if (local_4 == 2 && local_5 == 3 || local_4 == 3 && local_5 == 2) {
        ClearBitFlagOnIndirectPtr1(GetActor(53), 64 | 0x20000000);
    }
    local_6 = InitActorCode3A(GetActor(70), 50, 2.5f, 11.5f);
    AppendPositionHistory(local_6, 58.0f, 30.0f, 34.0f);
    local_6 = InitActorCode3A(GetActor(71), 200, 2.5f, 16.5f);
    AppendPositionHistory(local_6, 49.0f, 43.0f, 69.0f);
    local_6 = InitActorCode3A(GetActor(72), 110, 2.5f, 16.5f);
    AppendPositionHistory(local_6, 13.5f, 43.0f, 44.0f);
    SetActorExtraDataField0x1CPacked(GetActor(232), 30);
    InitActorCode41(GetActor(200), 0);
    InitActorCode41(GetActor(201), 0);
    InitActorCode41(GetActor(202), 0);
    InitActorCode41(GetActor(203), 0);
    InitActorCode41(GetActor(204), 0);
    InitActorCode41(GetActor(205), 1);
    InitActorCode41(GetActor(206), 1);
    InitActorCode41(GetActor(207), 1);
    InitActorCode41(GetActor(208), 1);
    InitActorCode41(GetActor(209), 1);
    InitActorCode41(GetActor(210), 1);
    InitActorCode41(GetActor(211), 1);
    InitActorCode41(GetActor(212), 2);
    InitActorCode41(GetActor(213), 2);
    InitActorCode41(GetActor(214), 2);
    InitActorCode41(GetActor(215), 2);
    InitActorCode41(GetActor(216), 2);
    InitActorCode41(GetActor(217), 2);
    InitActorCode41(GetActor(218), 2);
    InitActorCode41(GetActor(219), 2);
    InitActorCode41(GetActor(220), 2);
    InitActorCode41(GetActor(221), 2);
    InitActorCode41(GetActor(222), 3);
    InitActorCode41(GetActor(223), 3);
    InitActorCode41(GetActor(224), 3);
    InitActorCode41(GetActor(225), 3);
    InitActorCode41(GetActor(226), 3);
    InitActorCode41(GetActor(227), 3);
    InitActorCode41(GetActor(228), 3);
    InitActorCode41(GetActor(229), 4);
    InitActorCode41(GetActor(230), 4);
    InitActorCode41(GetActor(231), 4);
    end;
}

sub_07264() {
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

sub_072CA(arg0) {
    var local_2, local_3, local_4;
    if (arg0 >= 0) {
        DispatchLevelDataField(24, arg0);
        local_2 = ForwardLevelDataParams3(arg0, 0);
        local_3 = ForwardLevelDataParams3(arg0, 1);
        local_4 = ForwardLevelDataParams3(arg0, 2);
        ForwardVec3(local_2, local_3, local_4);
        sub_07935();
    } else {
        ForwardVec3FromLevelData();
        DispatchLevelDataField(24, -1);
        sub_07E6D();
    }
    DispatchLevelDataField(20, 0);
    return;
}

sub_07335(arg0) {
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

sub_07388(arg0) {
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

sub_07452(arg0) {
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

sub_0749C(arg0) {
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
                if (!(!sub_07335(local_7))) {
                    local_6 = DispatchLevelDataField(9, 0);
                    if (local_5 >= local_6 && sub_07865()) {
                        local_7 = sub_07452(local_6) + sub_07388(local_7);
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

sub_07594(arg0) {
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
                    if (sub_07865()) {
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

sub_07713(arg0) {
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

sub_077DF() {
    var local_2, local_3, local_4;
    local_3 = DispatchLevelDataField(18, 0);
    local_4 = DispatchLevelDataField(15, 0);
    if (local_3 > local_4) {
        if (ForwardFloatMul(local_4, 0.5f) > DispatchLevelDataField(12, 0)) {
            sub_07E6D();
            g[4101] = DispatchLevelDataField(12, 0);
            if (ForwardFloatMul(local_4, 0.5f) < g[4101]) {
                if (sub_07935()) {
                    return 1;
                }
            }
        } else {
            local_2 = sub_07935();
        }
    } else {
        local_2 = 0;
    }
    return local_2;
}

sub_07865() {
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
        sub_07CA6();
        local_3 = sub_07B51();
    }
    DispatchLevelDataField(4, local_5);
    DispatchLevelDataField(5, local_6);
    local_2 = local_3;
    return local_2;
}

sub_07935() {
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
        sub_07CA6();
        sub_079CC();
        sub_07D67();
        CloseEventMessageWidget();
    }
    CloseEventMessageWidget();
    return;
}

sub_079CC() {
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
        sub_07C7E(g[4101]);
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
            sub_07DF7();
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

sub_07C7E(arg0) {
    var local_2;
    local_2 = DispatchLevelDataField(0, 0);
    if (fabsf(local_2) >= 0.5f) {
        DispatchLevelDataField(6, local_2);
    }
    return;
}

sub_07CA6() {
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

sub_07D67() {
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

sub_07DF7() {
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
            goto L07E61;
        }
        if (local_2 < g[4097]) {
            goto L07E61;
        }
        local_3 += 1;
    } while (local_3 < 30);
    local_5 = local_6;
L07E61:
    DispatchLevelDataField(4, local_5);
    return;
}

sub_07E6D() {
    var local_2, local_3, local_4, local_5;
    g[4097] = DispatchLevelDataField(9, 0);
    g[4101] = DispatchLevelDataField(12, 0);
    local_2 = g[4101];
    local_4 = DispatchLevelDataField(1, 0);
    do {
        local_3 = local_2;
        local_5 = local_4;
        local_4 = DispatchLevelDataField(7, -1.0f);
        sub_07C7E(local_2);
        DispatchLevelDataField(21, 0);
        local_2 = DispatchLevelDataField(12, 0);
    } while (local_2 > local_3 && local_2 < g[4097]);
    DispatchLevelDataField(4, local_5);
    return;
}

event_11(arg0, arg1) {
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
        if (!sub_077DF()) {
            local_2 = sub_0749C(10.0f);
        }
        break;
    case 1:
        if (!sub_077DF()) {
            local_2 = sub_0749C(10.0f);
        }
        break;
    case 2:
        if (!sub_077DF()) {
            local_2 = sub_0749C(10.0f);
        }
        break;
    case 3:
        if (!sub_077DF()) {
            local_2 = sub_0749C(10.0f);
        }
        break;
    case 4:
        if (!sub_077DF()) {
            local_2 = sub_0749C(10.0f);
        }
        break;
    case 5:
        if (!sub_077DF()) {
            local_2 = sub_0749C(10.0f);
        }
        break;
    case 6:
        if (!sub_077DF()) {
            local_2 = sub_07713(10.0f);
        }
        break;
    case 7:
        if (!sub_077DF()) {
            local_2 = sub_07713(10.0f);
        }
        break;
    }
    sub_072CA(1 | HI);
    end;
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
    g[4106] = 1020;
    g[4107] = 1011;
    g[4108] = 18.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_077DF()) {
            local_2 = sub_0749C(10.0f);
        }
        break;
    case 1:
        if (!sub_077DF()) {
            local_2 = sub_0749C(10.0f);
        }
        break;
    case 2:
        if (!sub_077DF()) {
            local_2 = sub_0749C(10.0f);
        }
        break;
    case 3:
        if (!sub_077DF()) {
            local_2 = sub_0749C(10.0f);
        }
        break;
    case 4:
        if (!sub_077DF()) {
            local_2 = sub_0749C(10.0f);
        }
        break;
    case 5:
        if (!sub_077DF()) {
            local_2 = sub_0749C(10.0f);
        }
        break;
    case 6:
        if (!sub_077DF()) {
            local_2 = sub_07713(10.0f);
        }
        break;
    case 7:
        if (!sub_077DF()) {
            local_2 = sub_07713(10.0f);
        }
        break;
    }
    sub_072CA(1 | HI);
    end;
}

event_13(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1029;
    g[4107] = 1028;
    g[4108] = 0;
    sub_07264();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_0749C(90.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_0749C(90.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_0749C(20.0f);
        break;
    case 3:
        local_2 = sub_0749C(20.0f);
        break;
    case 4:
        if (!sub_077DF()) {
            local_2 = sub_0749C(20.0f);
        }
        break;
    case 5:
        if (!sub_077DF()) {
            local_2 = sub_0749C(15.0f);
        }
        break;
    case 6:
        if (!sub_077DF()) {
            local_2 = sub_07713(15.0f);
        }
        break;
    case 7:
        if (!sub_077DF()) {
            local_2 = sub_07713(15.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_072CA(local_2);
    end;
}

event_14(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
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
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_0749C(90.0f);
        break;
    case 1:
        local_2 = sub_0749C(90.0f);
        break;
    case 2:
        local_2 = sub_0749C(45.0f);
        break;
    case 3:
        if (!sub_077DF()) {
            local_2 = sub_07713(30.0f);
        }
        break;
    case 4:
        if (!sub_077DF()) {
            local_2 = sub_07713(20.0f);
        }
        break;
    case 5:
        if (!sub_077DF()) {
            local_2 = sub_07713(10.0f);
        }
        break;
    case 6:
        if (!sub_077DF()) {
            local_2 = sub_07713(10.0f);
        }
        break;
    case 7:
        if (!sub_077DF()) {
            local_2 = sub_07713(180.0f);
        }
        break;
    }
    sub_072CA(local_2);
    end;
}

event_15(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1004;
    g[4103] = 1005;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1029;
    g[4107] = 1028;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_0749C(20.0f);
        break;
    case 1:
        g[4108] = 10.0f;
        local_2 = sub_0749C(180.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_0749C(90.0f);
        break;
    case 3:
        g[4108] = 0;
        local_2 = sub_0749C(20.0f);
        break;
    case 4:
        if (!sub_077DF()) {
            local_2 = sub_07713(10.0f);
        }
        break;
    case 5:
        if (!sub_077DF()) {
            local_2 = sub_07713(10.0f);
        }
        break;
    case 6:
        if (!sub_077DF()) {
            local_2 = sub_07713(10.0f);
        }
        break;
    case 7:
        if (!sub_077DF()) {
            local_2 = sub_07713(180.0f);
        }
        break;
    }
    sub_072CA(local_2);
    end;
}

event_16(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.95f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.04f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1007;
    g[4107] = 1006;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_077DF()) {
            local_2 = sub_07594(15.0f);
        }
        break;
    case 1:
        if (!sub_077DF()) {
            local_2 = sub_07594(10.0f);
        }
        break;
    case 2:
        if (!sub_077DF()) {
            local_2 = sub_0749C(10.0f);
        }
        break;
    case 3:
        if (!sub_077DF()) {
            local_2 = sub_0749C(10.0f);
        }
        break;
    case 4:
        if (!sub_077DF()) {
            local_2 = sub_0749C(10.0f);
        }
        break;
    case 5:
        if (!sub_077DF()) {
            local_2 = sub_0749C(10.0f);
        }
        break;
    case 6:
        if (!sub_077DF()) {
            local_2 = sub_07713(10.0f);
        }
        break;
    case 7:
        if (!sub_077DF()) {
            local_2 = sub_07713(180.0f);
        }
        break;
    }
    sub_072CA(local_2);
    end;
}

event_17(arg0, arg1) {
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
    sub_07264();
    local_3 = GetLevelDataValue(11, 0);
    if (local_3 >= 2) {
        if (GetLevelDataValue(13, arg0) + 700 < g[4110]) {
            ForwardArraySlotField0x9C(arg0, 32495);
            sub_07EEF(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 10 + 4);
        local_2 = sub_0749C(90.0f);
        break;
    case 1:
        local_2 = sub_0749C(60.0f);
        break;
    case 2:
        local_2 = sub_0749C(45.0f);
        break;
    case 3:
        local_2 = sub_0749C(30.0f);
        break;
    case 4:
        if (!sub_077DF()) {
            local_2 = sub_07713(20.0f);
        }
        break;
    case 5:
        if (!sub_077DF()) {
            local_2 = sub_07713(10.0f);
        }
        break;
    case 6:
        if (!sub_077DF()) {
            local_2 = sub_07713(10.0f);
        }
        break;
    case 7:
        if (!sub_077DF()) {
            local_2 = sub_07713(180.0f);
        }
        break;
    }
    sub_072CA(local_2);
    end;
}

event_18(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1011;
    g[4103] = 1021;
    g[4104] = 1029;
    g[4105] = 0;
    g[4106] = 1030;
    g[4107] = 0;
    g[4108] = 0;
    sub_07264();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_0749C(180.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_0749C(180.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_0749C(45.0f);
        break;
    case 3:
        g[4108] = 0;
        local_2 = sub_0749C(180.0f);
        break;
    case 4:
        local_2 = sub_0749C(5.0f);
        break;
    case 5:
        local_2 = sub_0749C(1.0f);
        break;
    case 6:
        local_2 = sub_0749C(1.0f);
        break;
    case 7:
        local_2 = sub_0749C(1.0f);
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_072CA(local_2);
    end;
}

event_19(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1004;
    g[4103] = 1011;
    g[4104] = 1021;
    g[4105] = 1029;
    g[4106] = 1030;
    g[4107] = 0;
    g[4108] = 0;
    sub_07264();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_0749C(180.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_0749C(180.0f);
        break;
    case 2:
        g[4108] = 30.0f;
        local_2 = sub_0749C(60.0f);
        break;
    case 3:
        g[4108] = 0;
        local_2 = sub_0749C(180.0f);
        break;
    case 4:
        local_2 = sub_0749C(5.0f);
        break;
    case 5:
        local_2 = sub_0749C(1.0f);
        break;
    case 6:
        local_2 = sub_0749C(1.0f);
        break;
    case 7:
        local_2 = sub_0749C(1.0f);
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_072CA(local_2);
    end;
}

event_20(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.95f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.04f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 1030;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1021;
    g[4107] = 0;
    g[4108] = 0;
    sub_07264();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_0749C(90.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_0749C(45.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_0749C(90.0f);
        break;
    case 3:
        local_2 = sub_0749C(45.0f);
        break;
    case 4:
        local_2 = sub_0749C(30.0f);
        break;
    case 5:
        local_2 = sub_0749C(30.0f);
        break;
    case 6:
        local_2 = sub_07713(15.0f);
        break;
    case 7:
        local_2 = sub_07713(10.0f);
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_072CA(local_2);
    end;
}

event_21(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1004;
    g[4103] = 0;
    g[4104] = 1029;
    g[4105] = 1030;
    g[4106] = 1000;
    g[4107] = 0;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 10.0f;
        local_2 = sub_0749C(140.0f);
        break;
    case 1:
        g[4108] = 5.0f;
        local_2 = sub_0749C(210.0f);
        break;
    case 2:
        local_2 = sub_0749C(60.0f);
        break;
    case 3:
        local_2 = sub_07713(20.0f);
        break;
    case 4:
        local_2 = sub_07713(10.0f);
        break;
    case 5:
        local_2 = sub_07713(1.0f);
        break;
    case 6:
        local_2 = sub_07713(1.0f);
        break;
    case 7:
        local_2 = sub_07713(180.0f);
        break;
    }
    sub_072CA(local_2);
    end;
}

event_22(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1004;
    g[4103] = 1029;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1011;
    g[4107] = 0;
    g[4108] = 0;
    sub_07264();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_0749C(45.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_0749C(30.0f);
        break;
    case 2:
        g[4108] = 20.0f;
        local_2 = sub_0749C(90.0f);
        break;
    case 3:
        g[4108] = 20.0f;
        local_2 = sub_0749C(1.0f);
        break;
    case 4:
        local_2 = sub_0749C(20.0f);
        break;
    case 5:
        local_2 = sub_0749C(180.0f);
        break;
    case 6:
        local_2 = sub_0749C(180.0f);
        break;
    case 7:
        local_2 = sub_0749C(10.0f);
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_072CA(local_2);
    end;
}

event_23(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1007;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1004;
    g[4107] = 1011;
    g[4108] = 0;
    sub_07264();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_0749C(1.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_0749C(90.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_0749C(90.0f);
        break;
    case 3:
        g[4108] = 0;
        local_2 = sub_0749C(1.0f);
        break;
    case 4:
        local_2 = sub_0749C(1.0f);
        break;
    case 5:
        local_2 = sub_0749C(1.0f);
        break;
    case 6:
        local_2 = sub_0749C(1.0f);
        break;
    case 7:
        local_2 = sub_0749C(1.0f);
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_072CA(local_2);
    end;
}

event_24(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1021;
    g[4103] = 1016;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 1029;
    g[4108] = 0;
    sub_07264();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_0749C(90.0f);
        break;
    case 1:
        local_2 = sub_0749C(30.0f);
        break;
    case 2:
        local_2 = sub_0749C(30.0f);
        break;
    case 3:
        local_2 = sub_0749C(1.0f);
        break;
    case 4:
        local_2 = sub_0749C(1.0f);
        break;
    case 5:
        local_2 = sub_0749C(1.0f);
        break;
    case 6:
        local_2 = sub_0749C(1.0f);
        break;
    case 7:
        local_2 = sub_0749C(1.0f);
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_072CA(local_2);
    end;
}

event_25(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1004;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1029;
    g[4107] = 1021;
    g[4108] = 25.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_0749C(40.0f);
        break;
    case 1:
        local_2 = sub_0749C(10.0f);
        break;
    case 2:
        local_2 = sub_0749C(10.0f);
        break;
    case 3:
        local_2 = sub_07713(20.0f);
        break;
    case 4:
        local_2 = sub_07713(10.0f);
        break;
    case 5:
        local_2 = sub_07713(10.0f);
        break;
    case 6:
        local_2 = sub_07713(10.0f);
        break;
    case 7:
        local_2 = sub_07713(180.0f);
        break;
    }
    sub_072CA(local_2);
    end;
}

event_26(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 1004;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1029;
    g[4107] = 0;
    g[4108] = 0;
    sub_07264();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 7.0f;
        local_2 = sub_0749C(90.0f);
        break;
    case 1:
        g[4108] = 10.0f;
        local_2 = sub_0749C(180.0f);
        break;
    case 2:
        DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
        local_2 = sub_0749C(60.0f);
        break;
    case 3:
        DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
        local_2 = sub_0749C(1.0f);
        break;
    case 4:
        local_2 = sub_0749C(1.0f);
        break;
    case 5:
        local_2 = sub_0749C(1.0f);
        break;
    case 6:
        local_2 = sub_0749C(1.0f);
        break;
    case 7:
        local_2 = sub_0749C(1.0f);
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_072CA(local_2);
    end;
}

event_27(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1007;
    g[4103] = 0;
    g[4104] = 1005;
    g[4105] = 0;
    g[4106] = 1027;
    g[4107] = 1029;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_0749C(180.0f);
        break;
    case 1:
        local_2 = sub_0749C(30.0f);
        break;
    case 2:
        local_2 = sub_0749C(30.0f);
        break;
    case 3:
        local_2 = sub_07713(20.0f);
        break;
    case 4:
        local_2 = sub_07713(10.0f);
        break;
    case 5:
        local_2 = sub_07713(10.0f);
        break;
    case 6:
        local_2 = sub_07713(10.0f);
        break;
    case 7:
        local_2 = sub_07713(180.0f);
        break;
    }
    sub_072CA(local_2);
    end;
}

sub_095CB() {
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
                    local_5 = 33184;
                    break;
                case 1:
                    local_5 = 33902;
                    break;
                case 2:
                    local_5 = 33184;
                    break;
                case 3:
                    local_5 = 33184;
                    break;
                case 4:
                    local_5 = 33184;
                    break;
                case 5:
                    local_5 = 33902;
                    break;
                case 6:
                    local_5 = 33184;
                    break;
                case 7:
                    local_5 = 33184;
                    break;
                case 8:
                    local_5 = 33184;
                    break;
                case 9:
                    local_5 = 33902;
                    break;
                case 10:
                    local_5 = 33184;
                    break;
                case 11:
                    local_5 = 33184;
                    break;
                case 12:
                    local_5 = 33184;
                    break;
                case 13:
                    local_5 = 33184;
                    break;
                case 14:
                    local_5 = 33184;
                    break;
                case 15:
                    local_5 = 33902;
                    break;
                case 16:
                    local_5 = 33184;
                    break;
                case 17:
                    local_5 = 33184;
                    break;
                case 18:
                    local_5 = 33902;
                    break;
                case 19:
                    local_5 = 33184;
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
                    local_5 = 34988;
                    break;
                case 1:
                    local_5 = 34988;
                    break;
                case 2:
                    local_5 = 35331;
                    break;
                case 3:
                    local_5 = 34988;
                    break;
                case 4:
                    local_5 = 34988;
                    break;
                case 5:
                    local_5 = 34988;
                    break;
                case 6:
                    local_5 = 35331;
                    break;
                case 7:
                    local_5 = 34988;
                    break;
                case 8:
                    local_5 = 34988;
                    break;
                case 9:
                    local_5 = 34988;
                    break;
                case 10:
                    local_5 = 34988;
                    break;
                case 11:
                    local_5 = 34988;
                    break;
                case 12:
                    local_5 = 35331;
                    break;
                case 13:
                    local_5 = 34988;
                    break;
                case 14:
                    local_5 = 35331;
                    break;
                case 15:
                    local_5 = 34988;
                    break;
                case 16:
                    local_5 = 35331;
                    break;
                case 17:
                    local_5 = 34988;
                    break;
                case 18:
                    local_5 = 35331;
                    break;
                case 19:
                    local_5 = 34988;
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
                    local_5 = 35675;
                    break;
                case 1:
                    local_5 = 35675;
                    break;
                case 2:
                    local_5 = 36013;
                    break;
                case 3:
                    local_5 = 35675;
                    break;
                case 4:
                    local_5 = 35675;
                    break;
                case 5:
                    local_5 = 35675;
                    break;
                case 6:
                    local_5 = 36013;
                    break;
                case 7:
                    local_5 = 35675;
                    break;
                case 8:
                    local_5 = 35675;
                    break;
                case 9:
                    local_5 = 35675;
                    break;
                case 10:
                    local_5 = 35675;
                    break;
                case 11:
                    local_5 = 35675;
                    break;
                case 12:
                    local_5 = 36013;
                    break;
                case 13:
                    local_5 = 35675;
                    break;
                case 14:
                    local_5 = 36013;
                    break;
                case 15:
                    local_5 = 35675;
                    break;
                case 16:
                    local_5 = 35675;
                    break;
                case 17:
                    local_5 = 36013;
                    break;
                case 18:
                    local_5 = 36013;
                    break;
                case 19:
                    local_5 = 35675;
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
                    local_5 = 36668;
                    break;
                case 1:
                    local_5 = 36668;
                    break;
                case 2:
                    local_5 = 36668;
                    break;
                case 3:
                    local_5 = 36668;
                    break;
                case 4:
                    local_5 = 36323;
                    break;
                case 5:
                    local_5 = 36668;
                    break;
                case 6:
                    local_5 = 36668;
                    break;
                case 7:
                    local_5 = 36668;
                    break;
                case 8:
                    local_5 = 36668;
                    break;
                case 9:
                    local_5 = 36668;
                    break;
                case 10:
                    local_5 = 36323;
                    break;
                case 11:
                    local_5 = 36668;
                    break;
                case 12:
                    local_5 = 36668;
                    break;
                case 13:
                    local_5 = 36668;
                    break;
                case 14:
                    local_5 = 36668;
                    break;
                case 15:
                    local_5 = 36668;
                    break;
                case 16:
                    local_5 = 36323;
                    break;
                case 17:
                    local_5 = 36323;
                    break;
                case 18:
                    local_5 = 36668;
                    break;
                case 19:
                    local_5 = 36323;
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
                    local_5 = 37011;
                    break;
                case 1:
                    local_5 = 37011;
                    break;
                case 2:
                    local_5 = 37339;
                    break;
                case 3:
                    local_5 = 37339;
                    break;
                case 4:
                    local_5 = 37011;
                    break;
                case 5:
                    local_5 = 37339;
                    break;
                case 6:
                    local_5 = 37011;
                    break;
                case 7:
                    local_5 = 37011;
                    break;
                case 8:
                    local_5 = 37011;
                    break;
                case 9:
                    local_5 = 37339;
                    break;
                case 10:
                    local_5 = 37011;
                    break;
                case 11:
                    local_5 = 37011;
                    break;
                case 12:
                    local_5 = 37011;
                    break;
                case 13:
                    local_5 = 37011;
                    break;
                case 14:
                    local_5 = 37011;
                    break;
                case 15:
                    local_5 = 37339;
                    break;
                case 16:
                    local_5 = 37011;
                    break;
                case 17:
                    local_5 = 37011;
                    break;
                case 18:
                    local_5 = 37339;
                    break;
                case 19:
                    local_5 = 37011;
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
                    local_5 = 37637;
                    break;
                case 1:
                    local_5 = 37637;
                    break;
                case 2:
                    local_5 = 38050;
                    break;
                case 3:
                    local_5 = 37637;
                    break;
                case 4:
                    local_5 = 37637;
                    break;
                case 5:
                    local_5 = 37637;
                    break;
                case 6:
                    local_5 = 37637;
                    break;
                case 7:
                    local_5 = 38050;
                    break;
                case 8:
                    local_5 = 37637;
                    break;
                case 9:
                    local_5 = 38050;
                    break;
                case 10:
                    local_5 = 37637;
                    break;
                case 11:
                    local_5 = 38050;
                    break;
                case 12:
                    local_5 = 37637;
                    break;
                case 13:
                    local_5 = 37637;
                    break;
                case 14:
                    local_5 = 37637;
                    break;
                case 15:
                    local_5 = 38050;
                    break;
                case 16:
                    local_5 = 37637;
                    break;
                case 17:
                    local_5 = 37637;
                    break;
                case 18:
                    local_5 = 37637;
                    break;
                case 19:
                    local_5 = 38050;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    }
    return;
}
