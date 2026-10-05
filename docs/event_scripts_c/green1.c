// green1.db: 42 events, 37 subroutines (tools/kerovm_decompile.py)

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

sub_01DCE(arg0, arg1) {
    var local_2, local_3;
    local_2 = UpdateLevelTallySoundAndCounter(1, arg1);
    local_3 = ForwardSpawnParams3(0, 2, 0, local_2, arg0);
    ForwardSpawnParams6(local_3, 1, 3.0f, 0);
    AddToLevelTally(local_2);
    return;
}

sub_01E0A(arg0, arg1) {
    var local_2, local_3, local_4;
    local_4 = GetLevelDataValue(5, 0);
    local_2 = UpdateLevelTallySoundAndCounter(3, arg1);
    local_3 = ForwardSpawnParams3(0, 2, 0, local_2, local_4);
    ForwardSpawnParams6(local_3, 1, 3.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_3, 0, 0.5f, 0);
    AddToLevelTally(local_2);
    return;
}

sub_01EBC(arg0, arg1) {
    var local_2, local_3;
    local_2 = UpdateLevelTallySoundAndCounter(21, arg1);
    local_3 = ForwardSpawnParams3(0, 2, 0, local_2, arg0);
    ForwardSpawnParams6(local_3, 1, 3.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_3, 0, 1.5f, 0);
    AddToLevelTally(local_2);
    return;
}

sub_02317(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = GetLevelDataValue(5, 0);
    local_3 = UpdateLevelTallySoundAndCounter(43, arg1);
    local_4 = ForwardSpawnParams3(0, 2, 0, local_3, local_2);
    ForwardSpawnParams6(local_4, 1, 3.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_4, 0, 1.0f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_023C9(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = GetLevelDataValue(5, 0);
    local_3 = UpdateLevelTallySoundAndCounter(41, arg1);
    local_4 = ForwardSpawnParams3(0, 2, 0, local_3, local_2);
    ForwardSpawnParams6(local_4, 1, 2.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_4, 0, 0.5f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_029B8(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = GetLevelDataValue(5, 0);
    local_3 = UpdateLevelTallySoundAndCounter(46, arg1);
    local_4 = ForwardSpawnParams3(0, 2, 0, local_3, arg0);
    ForwardSpawnParams6(local_4, 1, 3.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_4, 0, 0.8f, -0.5f);
    AddToLevelTally(local_3);
    return;
}

sub_02A13(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = GetLevelDataValue(5, 0);
    local_3 = UpdateLevelTallySoundAndCounter(47, arg1);
    local_4 = ForwardSpawnParams3(0, 2, 0, local_3, local_2);
    ForwardSpawnParams6(local_4, 1, 1.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_4, 0, 0.5f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_02B90(arg0) {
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

sub_02F47() {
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 28.5f, 6.0f, 45.2f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 28.5f, 6.0f, 45.2f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 28.5f, 6.0f, 45.2f);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 52.4f, 1.5f, 27.0f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 52.4f, 1.5f, 27.0f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 52.4f, 1.5f, 27.0f);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 9.6f, 1.3f, 12.5f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 9.6f, 1.3f, 12.5f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 9.6f, 1.3f, 12.5f);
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
    local_4 = 0;
    local_5 = 0;
    local_9 = ForwardCurrentPlayerIndex();
    local_7 = GetLevelDataValue(4, 0);
    local_11 = GetLevelDataValue(17, 0);
    local_12 = GetLevelDataValue(18, 0);
    local_16 = GetLevelDataValue(6, local_9);
    local_8 = GetLevelDataValue(13, local_9);
    local_6 = GetLevelDataValue(11, local_9);
    if (local_6 == 0) {
        local_14 = 8;
    } else {
        local_10 = GetLevelDataValue(14, 0);
        while (local_2 < local_10) {
            if (local_2 != local_9) {
                if (GetLevelDataValue(12, local_2)) {
                    local_13 = GetLevelDataValue(13, local_2);
                    if (local_8 < local_13) {
                        local_4 = 1;
                    } else if (local_8 == local_13 && local_4 != 1) {
                        local_4 = 2;
                    }
                } else {
                    local_5 += 1;
                }
            }
            local_2 += 1;
        }
        if (local_10 - 1 == local_5) {
            local_14 = 9;
        } else if (local_4 == 2) {
            local_14 = 9;
        } else if (local_4 == 1) {
            if (local_16 == 0 || local_16 == 13 || local_16 == 14) {
                local_14 = 11;
            } else {
                local_14 = 10;
            }
        } else if (local_4 == 0) {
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
        ForwardAxisAngleToSceneRotation(-0.39f, -0.919f, 0.055f, 0.577f);
        SetVecXYZ(26.88f, 6.88f, 42.76f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 26.88f, 6.88f, 42.76f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 26.88f, 6.88f, 42.76f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 26.88f, 6.88f, 42.76f);
        }
        break;
    case 2:
        ForwardAxisAngleToSceneRotation(-0.065f, 0.991f, -0.112f, 1.762f);
        SetVecXYZ(55.69f, 2.16f, 27.03f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 55.69f, 2.16f, 27.03f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 55.69f, 2.16f, 27.03f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 55.69f, 2.16f, 27.03f);
        }
        break;
    case 3:
        ForwardAxisAngleToSceneRotation(-0.113f, -0.998f, 0.102f, 1.729f);
        SetVecXYZ(6.76f, 2.04f, 12.79f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 6.76f, 2.04f, 12.79f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 6.76f, 2.04f, 12.79f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 6.76f, 2.04f, 12.79f);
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
    local_3 = 0;
    if (local_14 == 8) {
        switch (local_16) {
        case 0:
            ForwardThreeValuesWithSelf(12676, local_7, local_3);
            break;
        case 1:
            ForwardThreeValuesWithSelf(13760, local_7, local_3);
            break;
        case 2:
            ForwardThreeValuesWithSelf(15145, local_7, local_3);
            break;
        case 3:
            ForwardThreeValuesWithSelf(12954, local_7, local_3);
            break;
        case 4:
            ForwardThreeValuesWithSelf(13357, local_7, local_3);
            break;
        case 7:
            ForwardThreeValuesWithSelf(14079, local_7, local_3);
            break;
        case 8:
            ForwardThreeValuesWithSelf(14286, local_7, local_3);
            break;
        case 5:
            ForwardThreeValuesWithSelf(14493, local_7, local_3);
            break;
        case 6:
            ForwardThreeValuesWithSelf(14819, local_7, local_3);
            break;
        case 9:
            ForwardThreeValuesWithSelf(15359, local_7, local_3);
            break;
        case 10:
            ForwardThreeValuesWithSelf(15583, local_7, local_3);
            if (local_11) {
                ForwardThreeValuesWithSelf(15819, local_11, 0);
            }
            if (local_12) {
                ForwardThreeValuesWithSelf(15819, local_12, 0);
            }
            break;
        case 15:
            InvokeSoundFnWithCriticalSectionCategory0x40(local_3 + 126, 100);
            break;
        case 16:
            InvokeSoundFnWithCriticalSectionCategory0x40(local_3 + 126, 100);
            break;
        case 11:
            PlayUISound(local_3 + 115);
            break;
        case 12:
            PlayUISound(local_3 + 115);
            break;
        case 13:
            PlayUISound(local_3 + 104);
            break;
        case 14:
            PlayUISound(local_3 + 104);
            break;
        case 17:
            ForwardThreeValuesWithSelf(16003, local_7, local_3);
            break;
        case 18:
            ForwardThreeValuesWithSelf(16294, local_7, local_3);
            break;
        case 19:
            ForwardThreeValuesWithSelf(16466, local_7, local_3);
            break;
        }
    } else if (local_14 == 7) {
        switch (local_16) {
        case 0:
            ForwardThreeValuesWithSelf(12733, local_7, local_3);
            break;
        case 1:
            ForwardThreeValuesWithSelf(13859, local_7, local_3);
            break;
        case 2:
            ForwardThreeValuesWithSelf(15230, local_7, local_3);
            break;
        case 3:
            ForwardThreeValuesWithSelf(13095, local_7, local_3);
            break;
        case 4:
            ForwardThreeValuesWithSelf(13498, local_7, local_3);
            break;
        case 7:
            ForwardThreeValuesWithSelf(14136, local_7, local_3);
            break;
        case 8:
            ForwardThreeValuesWithSelf(14343, local_7, local_3);
            break;
        case 5:
            ForwardThreeValuesWithSelf(14592, local_7, local_3);
            break;
        case 6:
            ForwardThreeValuesWithSelf(14918, local_7, local_3);
            break;
        case 9:
            ForwardThreeValuesWithSelf(15416, local_7, local_3);
            break;
        case 10:
            ForwardThreeValuesWithSelf(15643, local_7, local_3);
            if (local_11) {
                ForwardThreeValuesWithSelf(15866, local_11, 0);
            }
            if (local_12) {
                ForwardThreeValuesWithSelf(15866, local_12, 0);
            }
            break;
        case 15:
            InvokeSoundFnWithCriticalSectionCategory0x40(local_3 + 127, 100);
            break;
        case 16:
            InvokeSoundFnWithCriticalSectionCategory0x40(local_3 + 127, 100);
            break;
        case 11:
            PlayUISound(local_3 + 116);
            break;
        case 12:
            PlayUISound(local_3 + 116);
            break;
        case 13:
            PlayUISound(local_3 + 105);
            break;
        case 14:
            PlayUISound(local_3 + 105);
            break;
        case 17:
            ForwardThreeValuesWithSelf(16102, local_7, local_3);
            break;
        case 18:
            ForwardThreeValuesWithSelf(16337, local_7, local_3);
            break;
        case 19:
            ForwardThreeValuesWithSelf(16530, local_7, local_3);
            break;
        }
    } else if (local_14 == 9) {
        switch (local_16) {
        case 0:
            ForwardThreeValuesWithSelf(12811, local_7, local_3);
            break;
        case 1:
            ForwardThreeValuesWithSelf(13916, local_7, local_3);
            break;
        case 2:
            ForwardThreeValuesWithSelf(15245, local_7, local_3);
            break;
        case 3:
            ForwardThreeValuesWithSelf(13236, local_7, local_3);
            break;
        case 4:
            ForwardThreeValuesWithSelf(13639, local_7, local_3);
            break;
        case 7:
            ForwardThreeValuesWithSelf(14193, local_7, local_3);
            break;
        case 8:
            ForwardThreeValuesWithSelf(14400, local_7, local_3);
            break;
        case 5:
            ForwardThreeValuesWithSelf(14670, local_7, local_3);
            break;
        case 6:
            ForwardThreeValuesWithSelf(14996, local_7, local_3);
            break;
        case 9:
            ForwardThreeValuesWithSelf(15473, local_7, local_3);
            break;
        case 10:
            ForwardThreeValuesWithSelf(15703, local_7, local_3);
            if (local_11) {
                ForwardThreeValuesWithSelf(15913, local_11, 0);
            }
            if (local_12) {
                ForwardThreeValuesWithSelf(15913, local_12, 0);
            }
            break;
        case 15:
            InvokeSoundFnWithCriticalSectionCategory0x40(local_3 + 128, 100);
            break;
        case 16:
            InvokeSoundFnWithCriticalSectionCategory0x40(local_3 + 128, 100);
            break;
        case 11:
            PlayUISound(local_3 + 120);
            break;
        case 12:
            PlayUISound(local_3 + 120);
            break;
        case 13:
            PlayUISound(local_3 + 106);
            break;
        case 14:
            PlayUISound(local_3 + 106);
            break;
        case 17:
            ForwardThreeValuesWithSelf(16159, local_7, local_3);
            break;
        case 18:
            ForwardThreeValuesWithSelf(16380, local_7, local_3);
            break;
        case 19:
            ForwardThreeValuesWithSelf(16573, local_7, local_3);
            break;
        }
    } else if (local_14 == 10) {
        switch (local_16) {
        case 0:
            ForwardThreeValuesWithSelf(12868, local_7, local_3);
            break;
        case 1:
            ForwardThreeValuesWithSelf(14015, local_7, local_3);
            break;
        case 2:
            ForwardThreeValuesWithSelf(15302, local_7, local_3);
            break;
        case 3:
            ForwardThreeValuesWithSelf(13293, local_7, local_3);
            break;
        case 4:
            ForwardThreeValuesWithSelf(13696, local_7, local_3);
            break;
        case 7:
            ForwardThreeValuesWithSelf(14250, local_7, local_3);
            break;
        case 8:
            ForwardThreeValuesWithSelf(14457, local_7, local_3);
            break;
        case 5:
            ForwardThreeValuesWithSelf(14741, local_7, local_3);
            break;
        case 6:
            ForwardThreeValuesWithSelf(15067, local_7, local_3);
            break;
        case 9:
            ForwardThreeValuesWithSelf(15530, local_7, local_3);
            break;
        case 10:
            ForwardThreeValuesWithSelf(15763, local_7, local_3);
            if (local_11) {
                ForwardThreeValuesWithSelf(15960, local_11, 0);
            }
            if (local_12) {
                ForwardThreeValuesWithSelf(15960, local_12, 0);
            }
            break;
        case 15:
            InvokeSoundFnWithCriticalSectionCategory0x40(local_3 + 129, 100);
            break;
        case 16:
            InvokeSoundFnWithCriticalSectionCategory0x40(local_3 + 129, 100);
            break;
        case 11:
            PlayUISound(local_3 + 117);
            break;
        case 12:
            PlayUISound(local_3 + 117);
            break;
        case 13:
            PlayUISound(local_3 + 107);
            break;
        case 14:
            PlayUISound(local_3 + 107);
            break;
        case 17:
            ForwardThreeValuesWithSelf(16216, local_7, local_3);
            break;
        case 18:
            ForwardThreeValuesWithSelf(16423, local_7, local_3);
            break;
        case 19:
            ForwardThreeValuesWithSelf(16616, local_7, local_3);
            break;
        }
    } else {
        switch (local_16) {
        case 0:
            ForwardThreeValuesWithSelf(12911, local_7, local_3);
            break;
        case 13:
            PlayUISound(local_3 + 108);
            break;
        case 14:
            PlayUISound(local_3 + 108);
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
    sub_02B90(arg0);
    end;
}

event_1(arg0, arg1) {
    var local_2, local_3;
    local_2 = ForwardCurrentPlayerIndex();
    switch (arg0) {
    case 0:
        break;
    case 1:
        sub_023C9(0, 0);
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
    AddToLevelTally(arg1);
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
        sub_016E0(GetLevelDataValue(5, 0), arg0, 2.0f, 75.0f, 0.6f, 0.7f);
        SetGameContextByte0x2F0(18);
        break;
    case 2:
        if (local_2 == 0) {
            SetSlotByteField0x70(2);
            sub_01DCE(arg0, 0);
        } else if (local_2 == 1) {
            SetSlotByteField0x70(1);
            sub_0121C(arg0);
            sub_01DCE(arg0, 1);
        } else if (local_2 == 2) {
            SetSlotByteField0x70(7);
            sub_0121C(arg0);
            sub_01DCE(arg0, 2);
        }
        SetActorFlagsAndField0x18(10);
        HandOverSceneView(arg0, 0, 1);
        ForwardActorPair();
        break;
    }
    end;
}

event_4(arg0, arg1) {
    var local_2;
    switch (arg1) {
    case 5:
        break;
    case 1:
        local_2 = ForwardValueToDestField0x10_15(arg0);
        if (local_2 == 0) {
            sub_01E0A(arg0, 0);
        } else if (local_2 == 1) {
            sub_01E0A(arg0, 1);
        }
        break;
    case 2:
        break;
    case 3:
        break;
    case 4:
        break;
    }
    end;
}

event_5(arg0, arg1) {
    var local_4;
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ForwardActorPoolValue(1);
        SetGameContextByte0x2F0(4);
        local_4 = GetLevelDataValue(5, 0);
        ForwardAxisAngleToSceneRotation(-0.27f, -0.86f, 0.42f, 1.8f);
        SetVecXYZ(23.17f, 4.46f, 10.11f);
        ForwardActorVecAndFloatToField0x300Group(local_4, 0);
        ForwardActorPair();
        break;
    case 2:
        break;
    case 3:
        sub_01EBC(arg0, 0);
        ForwardActorPoolValue(0);
        ForwardActorPair();
        break;
    case 4:
        break;
    }
    end;
}

event_6(arg0, arg1) {
    var local_4;
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ForwardActorPoolValue(1);
        SetGameContextByte0x2F0(4);
        local_4 = GetLevelDataValue(5, 0);
        ForwardAxisAngleToSceneRotation(0.28f, 0.69f, -0.66f, 3.77f);
        SetVecXYZ(30.0f, 7.68f, 6.52f);
        ForwardActorVecAndFloatToField0x300Group(local_4, 0);
        ForwardActorPair();
        break;
    case 2:
        break;
    case 3:
        sub_01EBC(arg0, 0);
        ForwardActorPoolValue(0);
        ForwardActorPair();
        break;
    case 4:
        break;
    }
    end;
}

event_7(arg0, arg1) {
    HitLilyPad(GetActor(195));
    end;
}

event_8(arg0, arg1) {
    HitLilyPad(GetActor(196));
    end;
}

event_9(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(140));
    end;
}

event_10(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(141));
    end;
}

event_11(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(142));
    end;
}

event_12(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(143));
    end;
}

event_13(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(144));
    end;
}

event_14(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(344));
    end;
}

event_15(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(345));
    end;
}

event_16(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(346));
    end;
}

event_17(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(347));
    end;
}

event_18(arg0, arg1) {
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
        sub_029B8(arg0, local_5);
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

event_19(arg0, arg1) {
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
        PlaceFollowViewEye(-60.0f, -15.0f, 3.0f);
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
        sub_029B8(arg0, local_5);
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

event_20(arg0, arg1) {
    var local_2;
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ForwardActorPoolValue(1);
        SetGameContextByte0x2F0(0);
        ForwardAxisAngleToSceneRotation(-0.66f, -0.72f, 0.18f, 1.29f);
        SetVecXYZ(35.32f, 9.63f, 44.4f);
        break;
    case 2:
        break;
    case 11:
        CopySceneSlotView(2, 1);
        ForwardActorPoolValue(2);
        SetGameContextByte0x2F0(6);
        ForwardActorVecAndFloatToField0x300Group(arg0, 0);
        ForwardAxisAngleToSceneRotation(-0.66f, -0.72f, 0.18f, 1.29f);
        SetVecXYZ(35.32f, 9.63f, 44.4f);
        break;
    case 3:
        break;
    case 4:
        break;
    case 5:
        break;
    case 6:
        break;
    case 7:
        break;
    case 8:
        break;
    case 9:
        SetActorFlagsAndField0x18(30);
        SetGameContextByte0x2F0(0);
        CopySceneSlotView(3, 2);
        ForwardActorPoolValue(3);
        SetGameContextByte0x2F0(4);
        local_2 = GetLevelDataValue(5, 0);
        ForwardAxisAngleToSceneRotation(0.92f, -0.35f, 0.09f, 0.41f);
        SetVecXYZ(35.43f, 1.85f, 34.05f);
        ForwardActorVecAndFloatToField0x300Group(local_2, 0);
        ForwardActorPair();
        break;
    case 10:
        SetActorFlagsAndField0x18(30);
        ForwardActorPoolValue(0);
        ForwardActorPair();
        break;
    }
    end;
}

event_21(arg0, arg1) {
    var local_7, local_8, local_9, local_10;
    if (CheckMusicEnabled()) {
        DispatchOneArgByFlag1(0, 1);
    }
    SetLevelDataField0x85F8(75);
    sub_02F47();
    sub_07BF0();
    SetSkyDomePosition(30.0f, 0, 25.0f);
    sub_0A57A();
    ForwardFlagsToChain(GetActor(600), GetActor(601));
    ForwardFlagsToChain(GetActor(602), GetActor(603));
    ForwardFlagsToChain(GetActor(604), GetActor(605));
    ClearBitFlagInRecordArray1(0);
    InitActorCollisionShapeAndLevelExitCallback(60, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(61, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(62, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(63, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(64, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(59, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    local_7 = SetResultToSmallRandom() % 2 + 1;
    LoadPickedActors(57, local_7);
    if (local_7 == 1) {
        SetBitFlagOnIndirectPtr1(GetActor(58), 64 | 0x20000000);
    }
    PushCandidateActor(GetActor(60));
    PushCandidateActor(GetActor(61));
    PushCandidateActor(GetActor(62));
    PushCandidateActor(GetActor(63));
    PushCandidateActor(GetActor(64));
    PushCandidateActor(GetActor(59));
    PlaceActorsAtRandomCandidates(local_7);
    ForwardSpawnParams5(GetActor(195), GetActor(196), 26159, 38.0f, 15.0f);
    AttachType8ControllerActor(GetActor(67), 1);
    SetLilyPadTextures(GetActor(195), GetActor(67), 110, 111, 112, 113);
    ForwardSpawnParams5(GetActor(196), GetActor(195), 26480, 28.0f, 25.0f);
    AttachType8ControllerActor(GetActor(68), 1);
    SetLilyPadTextures(GetActor(196), GetActor(68), 110, 111, 112, 113);
    sub_011D4(173);
    sub_011D4(174);
    sub_011D4(175);
    sub_011D4(176);
    sub_011D4(177);
    sub_011D4(178);
    sub_011D4(180);
    sub_011D4(182);
    sub_011D4(183);
    sub_011D4(184);
    sub_011D4(185);
    sub_011D4(186);
    sub_011D4(187);
    sub_011D4(189);
    sub_011D4(190);
    sub_011D4(191);
    sub_011D4(192);
    sub_011D4(193);
    sub_011D4(329);
    sub_011D4(330);
    sub_011D4(331);
    sub_011D4(333);
    sub_011D4(335);
    ForwardRenderSlotMotionFromSlot(50, 4.0f, 15.0f, 0.4f, 0.1f);
    InitCloud(GetActor(90), 25355, 0, GetActor(90), GetActor(91), GetActor(92));
    sub_030A3();
    SpawnGimmickModels();
    InitMysterySpace(69, 351, 1.0f);
    InitMysterySpace(80, 350, 1.0f);
    InitMysterySpace(86, 348, 1.0f);
    sub_0073E();
    sub_0167D(GetActor(69));
    sub_0167D(GetActor(80));
    sub_0167D(GetActor(86));
    local_10 = SpawnActorCopy(GetActor(100), GetActor(98), 24746);
    sub_0035F(local_10);
    SetBitFlagOnIndirectPtr1(GetActor(145), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(146), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(147), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(148), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(149), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(340), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(341), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(342), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(343), 8192);
    ForwardSpawnParams1(GetActor(102), GetActor(140), 26831, 30.0f, 48.0f);
    ForwardSpawnParams1(GetActor(103), GetActor(141), 26831, 14.25f, 26.5f);
    ForwardSpawnParams1(GetActor(104), GetActor(142), 26831, 50.0f, 26.0f);
    ForwardSpawnParams1(GetActor(105), GetActor(143), 26831, 13.0f, 12.0f);
    ForwardSpawnParams1(GetActor(106), GetActor(144), 26831, 19.5f, 23.5f);
    ForwardSpawnParams1(GetActor(336), GetActor(344), 26831, 41.25f, 38.25f);
    ForwardSpawnParams1(GetActor(337), GetActor(345), 26831, 23.0f, 30.5f);
    ForwardSpawnParams1(GetActor(338), GetActor(346), 26831, 30.0f, 48.0f);
    ForwardSpawnParams1(GetActor(339), GetActor(347), 26831, 44.0f, 25.0f);
    SetActorExtraDataFloatFields0x3CAnd0x40(GetActor(140), 3.0f, -45.0f);
    SetActorExtraDataFloatFields0x3CAnd0x40(GetActor(141), 3.0f, -45.0f);
    SetActorExtraDataFloatFields0x3CAnd0x40(GetActor(142), 3.0f, -45.0f);
    SetActorExtraDataFloatFields0x3CAnd0x40(GetActor(143), 3.0f, -45.0f);
    SetActorExtraDataFloatFields0x3CAnd0x40(GetActor(144), 3.0f, -45.0f);
    SetActorExtraDataFloatFields0x3CAnd0x40(GetActor(344), 3.0f, -45.0f);
    SetActorExtraDataFloatFields0x3CAnd0x40(GetActor(345), 3.0f, -45.0f);
    SetActorExtraDataFloatFields0x3CAnd0x40(GetActor(346), 3.0f, -45.0f);
    SetActorExtraDataFloatFields0x3CAnd0x40(GetActor(347), 3.0f, -45.0f);
    SetActorExtraDataField0x1CPacked(GetActor(150), 10);
    SetActorExtraDataField0x1CPacked(GetActor(151), 10);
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
    SetActorExtraDataField0x1CPacked(GetActor(240), 100);
    SetActorExtraDataField0x1CPacked(GetActor(241), 100);
    SetActorExtraDataField0x1CPacked(GetActor(242), 100);
    SetBitFlagOnIndirectPtr1(GetActor(241), 64 | 0x20000000);
    SetActorExtraDataField0x1CPacked(GetActor(54), 100);
    SetActorExtraDataField0x1CPacked(GetActor(55), 100);
    SetActorExtraDataField0x1CPacked(GetActor(56), 100);
    SetBitFlagOnIndirectPtr1(GetActor(54), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(55), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(56), 64 | 0x20000000);
    local_8 = GetLevelDataValue(10, 0);
    local_9 = GetLevelDataValue(9, 0);
    if (local_8 == 1 && local_9 == 2 || local_8 == 2 && local_9 == 1) {
        ClearBitFlagOnIndirectPtr1(GetActor(56), 64 | 0x20000000);
    } else if (local_8 == 1 && local_9 == 3 || local_8 == 3 && local_9 == 1) {
        ClearBitFlagOnIndirectPtr1(GetActor(55), 64 | 0x20000000);
    } else if (local_8 == 2 && local_9 == 3 || local_8 == 3 && local_9 == 2) {
        ClearBitFlagOnIndirectPtr1(GetActor(54), 64 | 0x20000000);
    }
    end;
}

sub_07BF0() {
    QueueActorSpawnB(GetActor(10), 76);
    QueueActorSpawnB(GetActor(11), 76);
    QueueActorSpawnB(GetActor(12), 76);
    QueueActorSpawnB(GetActor(13), 76);
    QueueActorSpawnB(GetActor(14), 76);
    QueueActorSpawnB(GetActor(15), 76);
    return;
}

sub_07C54() {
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

sub_07CBA(arg0) {
    var local_2, local_3, local_4;
    if (arg0 >= 0) {
        DispatchLevelDataField(24, arg0);
        local_2 = ForwardLevelDataParams3(arg0, 0);
        local_3 = ForwardLevelDataParams3(arg0, 1);
        local_4 = ForwardLevelDataParams3(arg0, 2);
        ForwardVec3(local_2, local_3, local_4);
        sub_08325();
    } else {
        ForwardVec3FromLevelData();
        DispatchLevelDataField(24, -1);
        sub_0885D();
    }
    DispatchLevelDataField(20, 0);
    return;
}

sub_07D25(arg0) {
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

sub_07D78(arg0) {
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

sub_07E42(arg0) {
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

sub_07E8C(arg0) {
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
                if (!(!sub_07D25(local_7))) {
                    local_6 = DispatchLevelDataField(9, 0);
                    if (local_5 >= local_6 && sub_08255()) {
                        local_7 = sub_07E42(local_6) + sub_07D78(local_7);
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

sub_08103(arg0) {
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

sub_081CF() {
    var local_2, local_3, local_4;
    local_3 = DispatchLevelDataField(18, 0);
    local_4 = DispatchLevelDataField(15, 0);
    if (local_3 > local_4) {
        if (ForwardFloatMul(local_4, 0.5f) > DispatchLevelDataField(12, 0)) {
            sub_0885D();
            g[4101] = DispatchLevelDataField(12, 0);
            if (ForwardFloatMul(local_4, 0.5f) < g[4101]) {
                if (sub_08325()) {
                    return 1;
                }
            }
        } else {
            local_2 = sub_08325();
        }
    } else {
        local_2 = 0;
    }
    return local_2;
}

sub_08255() {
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
        sub_08696();
        local_3 = sub_08541();
    }
    DispatchLevelDataField(4, local_5);
    DispatchLevelDataField(5, local_6);
    local_2 = local_3;
    return local_2;
}

sub_08325() {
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
        sub_08696();
        sub_083BC();
        sub_08757();
        CloseEventMessageWidget();
    }
    CloseEventMessageWidget();
    return;
}

sub_083BC() {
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
        sub_0866E(g[4101]);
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
            sub_087E7();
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

sub_0866E(arg0) {
    var local_2;
    local_2 = DispatchLevelDataField(0, 0);
    if (fabsf(local_2) >= 0.5f) {
        DispatchLevelDataField(6, local_2);
    }
    return;
}

sub_08696() {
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

sub_08757() {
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

sub_087E7() {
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
            goto L08851;
        }
        if (local_2 < g[4097]) {
            goto L08851;
        }
        local_3 += 1;
    } while (local_3 < 30);
    local_5 = local_6;
L08851:
    DispatchLevelDataField(4, local_5);
    return;
}

sub_0885D() {
    var local_2, local_3, local_4, local_5;
    g[4097] = DispatchLevelDataField(9, 0);
    g[4101] = DispatchLevelDataField(12, 0);
    local_2 = g[4101];
    local_4 = DispatchLevelDataField(1, 0);
    do {
        local_3 = local_2;
        local_5 = local_4;
        local_4 = DispatchLevelDataField(7, -1.0f);
        sub_0866E(local_2);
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
    g[4107] = 1000;
    g[4108] = 18.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(10.0f);
        }
        break;
    case 1:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(10.0f);
        }
        break;
    case 2:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(10.0f);
        }
        break;
    case 3:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(10.0f);
        }
        break;
    case 4:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(10.0f);
        }
        break;
    case 5:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(10.0f);
        }
        break;
    case 6:
        if (!sub_081CF()) {
            local_2 = sub_08103(10.0f);
        }
        break;
    case 7:
        if (!sub_081CF()) {
            local_2 = sub_08103(10.0f);
        }
        break;
    }
    sub_07CBA(1 | HI);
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
    g[4106] = 1005;
    g[4107] = 1000;
    g[4108] = 18.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(10.0f);
        }
        break;
    case 1:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(10.0f);
        }
        break;
    case 2:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(10.0f);
        }
        break;
    case 3:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(10.0f);
        }
        break;
    case 4:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(10.0f);
        }
        break;
    case 5:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(10.0f);
        }
        break;
    case 6:
        if (!sub_081CF()) {
            local_2 = sub_08103(10.0f);
        }
        break;
    case 7:
        if (!sub_081CF()) {
            local_2 = sub_08103(10.0f);
        }
        break;
    }
    sub_07CBA(1 | HI);
    end;
}

event_24(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.8f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.18f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1011;
    g[4103] = 1029;
    g[4104] = 1000;
    g[4105] = 0;
    g[4106] = 1005;
    g[4107] = 1027;
    g[4108] = 0;
    sub_07C54();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 7 + 13);
        local_2 = sub_07E8C(60.0f);
        break;
    case 1:
        g[4108] = 8.0f;
        local_2 = sub_07E8C(45.0f);
        break;
    case 2:
        g[4108] = 10.0f;
        local_2 = sub_07E8C(90.0f);
        break;
    case 3:
        g[4108] = 4.0f;
        local_2 = sub_07E8C(30.0f);
        break;
    case 4:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(15.0f);
        }
        break;
    case 5:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(15.0f);
        }
        break;
    case 6:
        if (!sub_081CF()) {
            local_2 = sub_08103(15.0f);
        }
        break;
    case 7:
        if (!sub_081CF()) {
            local_2 = sub_08103(180.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_07CBA(local_2);
    end;
}

event_25(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.9f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.09f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1004;
    g[4103] = 1029;
    g[4104] = 1000;
    g[4105] = 0;
    g[4106] = 1005;
    g[4107] = 1027;
    g[4108] = 0;
    sub_07C54();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 5.0f;
        local_2 = sub_07E8C(160.0f);
        break;
    case 1:
        g[4108] = 20.0f;
        local_2 = sub_07E8C(100.0f);
        break;
    case 2:
        local_2 = sub_07E8C(15.0f);
        break;
    case 3:
        g[4108] = 4.0f;
        local_2 = sub_07E8C(30.0f);
        break;
    case 4:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(15.0f);
        }
        break;
    case 5:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(15.0f);
        }
        break;
    case 6:
        if (!sub_081CF()) {
            local_2 = sub_08103(15.0f);
        }
        break;
    case 7:
        if (!sub_081CF()) {
            local_2 = sub_08103(180.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_07CBA(local_2);
    end;
}

event_26(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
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
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_07E8C(50.0f);
        break;
    case 1:
        local_2 = sub_07E8C(45.0f);
        break;
    case 2:
        local_2 = sub_07E8C(45.0f);
        break;
    case 3:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(30.0f);
        }
        break;
    case 4:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(25.0f);
        }
        break;
    case 5:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(20.0f);
        }
        break;
    case 6:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(15.0f);
        }
        break;
    case 7:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(10.0f);
        }
        break;
    }
    sub_07CBA(local_2);
    end;
}

event_27(arg0, arg1) {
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
    g[4107] = 1029;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_07E8C(180.0f);
        break;
    case 1:
        local_2 = sub_07E8C(180.0f);
        break;
    case 2:
        local_2 = sub_07E8C(180.0f);
        break;
    case 3:
        if (!sub_081CF()) {
            local_2 = sub_08103(20.0f);
        }
        break;
    case 4:
        if (!sub_081CF()) {
            local_2 = sub_08103(10.0f);
        }
        break;
    case 5:
        if (!sub_081CF()) {
            local_2 = sub_08103(10.0f);
        }
        break;
    case 6:
        if (!sub_081CF()) {
            local_2 = sub_08103(10.0f);
        }
        break;
    case 7:
        if (!sub_081CF()) {
            local_2 = sub_08103(180.0f);
        }
        break;
    }
    sub_07CBA(local_2);
    end;
}

event_28(arg0, arg1) {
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
    g[4107] = 1005;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 10 + 11);
        local_2 = sub_07E8C(50.0f);
        break;
    case 1:
        if (!sub_081CF()) {
            local_2 = sub_08103(30.0f);
        }
        break;
    case 2:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(30.0f);
        }
        break;
    case 3:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(30.0f);
        }
        break;
    case 4:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(30.0f);
        }
        break;
    case 5:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(30.0f);
        }
        break;
    case 6:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(30.0f);
        }
        break;
    case 7:
        if (!sub_081CF()) {
            local_2 = sub_08103(30.0f);
        }
        break;
    }
    sub_07CBA(local_2);
    end;
}

event_29(arg0, arg1) {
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
    sub_07C54();
    local_3 = GetLevelDataValue(11, 0);
    if (local_3 >= 2) {
        if (GetLevelDataValue(13, arg0) + 700 < g[4110]) {
            ForwardArraySlotField0x9C(arg0, 35039);
            sub_088DF(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 10 + 4);
        local_2 = sub_07E8C(90.0f);
        break;
    case 1:
        local_2 = sub_07E8C(60.0f);
        break;
    case 2:
        local_2 = sub_07E8C(45.0f);
        break;
    case 3:
        local_2 = sub_07E8C(30.0f);
        break;
    case 4:
        if (!sub_081CF()) {
            local_2 = sub_08103(20.0f);
        }
        break;
    case 5:
        if (!sub_081CF()) {
            local_2 = sub_08103(10.0f);
        }
        break;
    case 6:
        if (!sub_081CF()) {
            local_2 = sub_08103(10.0f);
        }
        break;
    case 7:
        if (!sub_081CF()) {
            local_2 = sub_08103(180.0f);
        }
        break;
    }
    sub_07CBA(local_2);
    end;
}

event_30(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.99f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1011;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1000;
    g[4108] = 0;
    sub_07C54();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_07E8C(40.0f);
        break;
    case 1:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(15.0f);
        }
        break;
    case 2:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(15.0f);
        }
        break;
    case 3:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(15.0f);
        }
        break;
    case 4:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(15.0f);
        }
        break;
    case 5:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(15.0f);
        }
        break;
    case 6:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(15.0f);
        }
        break;
    case 7:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(15.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_07CBA(local_2);
    end;
}

event_31(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1020;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1029;
    g[4107] = 1028;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_07E8C(10.0f);
        break;
    case 1:
        local_2 = sub_07E8C(180.0f);
        break;
    case 2:
        local_2 = sub_07E8C(180.0f);
        break;
    case 3:
        if (!sub_081CF()) {
            local_2 = sub_08103(20.0f);
        }
        break;
    case 4:
        if (!sub_081CF()) {
            local_2 = sub_08103(10.0f);
        }
        break;
    case 5:
        if (!sub_081CF()) {
            local_2 = sub_08103(10.0f);
        }
        break;
    case 6:
        if (!sub_081CF()) {
            local_2 = sub_08103(10.0f);
        }
        break;
    case 7:
        if (!sub_081CF()) {
            local_2 = sub_08103(180.0f);
        }
        break;
    }
    sub_07CBA(local_2);
    end;
}

event_32(arg0, arg1) {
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
    g[4107] = 1028;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 20.0f;
        local_2 = sub_07E8C(180.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_07E8C(90.0f);
        break;
    case 2:
        g[4108] = 20.0f;
        local_2 = sub_07E8C(60.0f);
        break;
    case 3:
        local_2 = sub_08103(20.0f);
        break;
    case 4:
        local_2 = sub_08103(20.0f);
        break;
    case 5:
        if (!sub_081CF()) {
            local_2 = sub_08103(10.0f);
        }
        break;
    case 6:
        if (!sub_081CF()) {
            local_2 = sub_08103(10.0f);
        }
        break;
    case 7:
        if (!sub_081CF()) {
            local_2 = sub_08103(180.0f);
        }
        break;
    }
    sub_07CBA(local_2);
    end;
}

event_33(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.9f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.09f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 1000;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1005;
    g[4107] = 1027;
    g[4108] = 14.0f;
    sub_07C54();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    if (local_3 >= 2) {
        if (GetLevelDataValue(13, arg0) + 700 < g[4110]) {
            ForwardArraySlotField0x9C(arg0, 35039);
            sub_088DF(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_07E8C(40.0f);
        break;
    case 1:
        g[4108] = 14.0f;
        local_2 = sub_07E8C(30.0f);
        break;
    case 2:
        g[4108] = 14.0f;
        local_2 = sub_07E8C(30.0f);
        break;
    case 3:
        g[4108] = 14.0f;
        local_2 = sub_07E8C(30.0f);
        break;
    case 4:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(15.0f);
        }
        break;
    case 5:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(15.0f);
        }
        break;
    case 6:
        if (!sub_081CF()) {
            local_2 = sub_08103(15.0f);
        }
        break;
    case 7:
        if (!sub_081CF()) {
            local_2 = sub_08103(180.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_07CBA(local_2);
    end;
}

event_34(arg0, arg1) {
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
    g[4107] = 1029;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_07E8C(180.0f);
        break;
    case 1:
        local_2 = sub_07E8C(90.0f);
        break;
    case 2:
        local_2 = sub_07E8C(90.0f);
        break;
    case 3:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(30.0f);
        }
        break;
    case 4:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(20.0f);
        }
        break;
    case 5:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(20.0f);
        }
        break;
    case 6:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(20.0f);
        }
        break;
    case 7:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(15.0f);
        }
        break;
    }
    sub_07CBA(local_2);
    end;
}

event_35(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.9f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.09f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 1000;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1005;
    g[4107] = 1027;
    g[4108] = 14.0f;
    sub_07C54();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    if (local_3 >= 2) {
        if (GetLevelDataValue(13, arg0) + 700 < g[4110]) {
            ForwardArraySlotField0x9C(arg0, 35039);
            sub_088DF(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_07E8C(40.0f);
        break;
    case 1:
        g[4108] = 14.0f;
        local_2 = sub_07E8C(30.0f);
        break;
    case 2:
        g[4108] = 14.0f;
        local_2 = sub_07E8C(30.0f);
        break;
    case 3:
        g[4108] = 14.0f;
        local_2 = sub_07E8C(30.0f);
        break;
    case 4:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(15.0f);
        }
        break;
    case 5:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(15.0f);
        }
        break;
    case 6:
        if (!sub_081CF()) {
            local_2 = sub_08103(15.0f);
        }
        break;
    case 7:
        if (!sub_081CF()) {
            local_2 = sub_08103(180.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_07CBA(local_2);
    end;
}

event_36(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1004;
    g[4103] = 0;
    g[4104] = 1029;
    g[4105] = 0;
    g[4106] = 1005;
    g[4107] = 1011;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 15.0f;
        local_2 = sub_07E8C(200.0f);
        break;
    case 1:
        g[4108] = 7.0f;
        local_2 = sub_07E8C(220.0f);
        break;
    case 2:
        g[4108] = 20.0f;
        local_2 = sub_07E8C(60.0f);
        break;
    case 3:
        local_2 = sub_07E8C(30.0f);
        break;
    case 4:
        if (!sub_081CF()) {
            local_2 = sub_08103(10.0f);
        }
        break;
    case 5:
        if (!sub_081CF()) {
            local_2 = sub_08103(10.0f);
        }
        break;
    case 6:
        if (!sub_081CF()) {
            local_2 = sub_08103(10.0f);
        }
        break;
    case 7:
        if (!sub_081CF()) {
            local_2 = sub_08103(180.0f);
        }
        break;
    }
    sub_07CBA(local_2);
    end;
}

event_37(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.94f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.05f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 1000;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1005;
    g[4107] = 1027;
    g[4108] = 14.0f;
    sub_07C54();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    if (local_3 >= 2) {
        if (GetLevelDataValue(13, arg0) + 700 < g[4110]) {
            ForwardArraySlotField0x9C(arg0, 35039);
            sub_088DF(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_07E8C(90.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_07E8C(180.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_07E8C(90.0f);
        break;
    case 3:
        g[4108] = 0;
        local_2 = sub_07E8C(30.0f);
        break;
    case 4:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(15.0f);
        }
        break;
    case 5:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(15.0f);
        }
        break;
    case 6:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(15.0f);
        }
        break;
    case 7:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(15.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_07CBA(local_2);
    end;
}

event_38(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1011;
    g[4103] = 1029;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1027;
    g[4107] = 0;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_07E8C(180.0f);
        break;
    case 1:
        local_2 = sub_07E8C(90.0f);
        break;
    case 2:
        local_2 = sub_07E8C(45.0f);
        break;
    case 3:
        if (!sub_081CF()) {
            local_2 = sub_08103(30.0f);
        }
        break;
    case 4:
        if (!sub_081CF()) {
            local_2 = sub_08103(30.0f);
        }
        break;
    case 5:
        if (!sub_081CF()) {
            local_2 = sub_08103(10.0f);
        }
        break;
    case 6:
        if (!sub_081CF()) {
            local_2 = sub_08103(10.0f);
        }
        break;
    case 7:
        if (!sub_081CF()) {
            local_2 = sub_08103(180.0f);
        }
        break;
    }
    sub_07CBA(local_2);
    end;
}

event_39(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 1005;
    g[4108] = 20.0f;
    sub_07C54();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    if (local_3 >= 2) {
        if (GetLevelDataValue(13, arg0) + 700 < g[4110]) {
            ForwardArraySlotField0x9C(arg0, 35039);
            sub_088DF(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 4 + 16);
        local_2 = sub_07E8C(15.0f);
        break;
    case 1:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(10.0f);
        }
        break;
    case 2:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(10.0f);
        }
        break;
    case 3:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(10.0f);
        }
        break;
    case 4:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(10.0f);
        }
        break;
    case 5:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(10.0f);
        }
        break;
    case 6:
        if (!sub_081CF()) {
            local_2 = sub_08103(10.0f);
        }
        break;
    case 7:
        if (!sub_081CF()) {
            local_2 = sub_08103(180.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_07CBA(local_2);
    end;
}

event_40(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1000;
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
        local_2 = sub_07E8C(45.0f);
        break;
    case 1:
        local_2 = sub_07E8C(30.0f);
        break;
    case 2:
        local_2 = sub_07E8C(30.0f);
        break;
    case 3:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(20.0f);
        }
        break;
    case 4:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(10.0f);
        }
        break;
    case 5:
        if (!sub_081CF()) {
            local_2 = sub_08103(10.0f);
        }
        break;
    case 6:
        if (!sub_081CF()) {
            local_2 = sub_08103(10.0f);
        }
        break;
    case 7:
        if (!sub_081CF()) {
            local_2 = sub_08103(180.0f);
        }
        break;
    }
    sub_07CBA(local_2);
    end;
}

event_41(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1004;
    g[4103] = 0;
    g[4104] = 1029;
    g[4105] = 0;
    g[4106] = 1005;
    g[4107] = 1000;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 20.0f;
        local_2 = sub_07E8C(140.0f);
        break;
    case 1:
        g[4108] = 20.0f;
        local_2 = sub_07E8C(60.0f);
        break;
    case 2:
        g[4108] = 20.0f;
        local_2 = sub_07E8C(45.0f);
        break;
    case 3:
        local_2 = sub_07E8C(20.0f);
        break;
    case 4:
        local_2 = sub_07E8C(45.0f);
        break;
    case 5:
        if (!sub_081CF()) {
            local_2 = sub_07E8C(45.0f);
        }
        break;
    case 6:
        local_2 = sub_07E8C(60.0f);
        break;
    case 7:
        local_2 = sub_07E8C(60.0f);
        break;
    }
    sub_07CBA(local_2);
    end;
}

sub_0A57A() {
    var local_2, local_3, local_4, local_5, local_6, local_7;
    local_4 = GetLevelDataValue(14, 0);
    local_6 = GetLevelDataValue(10, 0);
    local_7 = GetLevelDataValue(9, 0);
    if (local_7 == 1 && local_6 == 2) {
        g[4112] = 77;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
                switch (local_3) {
                case 0:
                    local_5 = 36118;
                    break;
                case 1:
                    local_5 = 36487;
                    break;
                case 2:
                    local_5 = 37172;
                    break;
                case 3:
                    local_5 = 35729;
                    break;
                case 4:
                    local_5 = 35729;
                    break;
                case 5:
                    local_5 = 35729;
                    break;
                case 6:
                    local_5 = 36118;
                    break;
                case 7:
                    local_5 = 37172;
                    break;
                case 8:
                    local_5 = 37172;
                    break;
                case 9:
                    local_5 = 36487;
                    break;
                case 10:
                    local_5 = 36487;
                    break;
                case 11:
                    local_5 = 37172;
                    break;
                case 12:
                    local_5 = 37172;
                    break;
                case 13:
                    local_5 = 36487;
                    break;
                case 14:
                    local_5 = 36487;
                    break;
                case 15:
                    local_5 = 36118;
                    break;
                case 16:
                    local_5 = 35729;
                    break;
                case 17:
                    local_5 = 37172;
                    break;
                case 18:
                    local_5 = 36487;
                    break;
                case 19:
                    local_5 = 37172;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 1 && local_6 == 3) {
        g[4112] = 78;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
                switch (local_3) {
                case 0:
                    local_5 = 36487;
                    break;
                case 1:
                    local_5 = 38632;
                    break;
                case 2:
                    local_5 = 37172;
                    break;
                case 3:
                    local_5 = 38300;
                    break;
                case 4:
                    local_5 = 38300;
                    break;
                case 5:
                    local_5 = 38632;
                    break;
                case 6:
                    local_5 = 38300;
                    break;
                case 7:
                    local_5 = 37172;
                    break;
                case 8:
                    local_5 = 37172;
                    break;
                case 9:
                    local_5 = 36487;
                    break;
                case 10:
                    local_5 = 38632;
                    break;
                case 11:
                    local_5 = 37172;
                    break;
                case 12:
                    local_5 = 37172;
                    break;
                case 13:
                    local_5 = 37924;
                    break;
                case 14:
                    local_5 = 37924;
                    break;
                case 15:
                    local_5 = 38632;
                    break;
                case 16:
                    local_5 = 38300;
                    break;
                case 17:
                    local_5 = 37924;
                    break;
                case 18:
                    local_5 = 38300;
                    break;
                case 19:
                    local_5 = 37924;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 2 && local_6 == 1) {
        g[4112] = 79;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
                switch (local_3) {
                case 0:
                    local_5 = 37172;
                    break;
                case 1:
                    local_5 = 36487;
                    break;
                case 2:
                    local_5 = 37172;
                    break;
                case 3:
                    local_5 = 36487;
                    break;
                case 4:
                    local_5 = 36487;
                    break;
                case 5:
                    local_5 = 36487;
                    break;
                case 6:
                    local_5 = 39404;
                    break;
                case 7:
                    local_5 = 37172;
                    break;
                case 8:
                    local_5 = 37172;
                    break;
                case 9:
                    local_5 = 36487;
                    break;
                case 10:
                    local_5 = 39404;
                    break;
                case 11:
                    local_5 = 37172;
                    break;
                case 12:
                    local_5 = 37172;
                    break;
                case 13:
                    local_5 = 39404;
                    break;
                case 14:
                    local_5 = 39404;
                    break;
                case 15:
                    local_5 = 36487;
                    break;
                case 16:
                    local_5 = 36487;
                    break;
                case 17:
                    local_5 = 39404;
                    break;
                case 18:
                    local_5 = 39404;
                    break;
                case 19:
                    local_5 = 37172;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 2 && local_6 == 3) {
        g[4112] = 80;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
                switch (local_3) {
                case 0:
                    local_5 = 40174;
                    break;
                case 1:
                    local_5 = 36487;
                    break;
                case 2:
                    local_5 = 37172;
                    break;
                case 3:
                    local_5 = 36487;
                    break;
                case 4:
                    local_5 = 36487;
                    break;
                case 5:
                    local_5 = 36487;
                    break;
                case 6:
                    local_5 = 40174;
                    break;
                case 7:
                    local_5 = 37172;
                    break;
                case 8:
                    local_5 = 37172;
                    break;
                case 9:
                    local_5 = 36487;
                    break;
                case 10:
                    local_5 = 37172;
                    break;
                case 11:
                    local_5 = 37172;
                    break;
                case 12:
                    local_5 = 37172;
                    break;
                case 13:
                    local_5 = 36487;
                    break;
                case 14:
                    local_5 = 40174;
                    break;
                case 15:
                    local_5 = 36487;
                    break;
                case 16:
                    local_5 = 36487;
                    break;
                case 17:
                    local_5 = 40174;
                    break;
                case 18:
                    local_5 = 37172;
                    break;
                case 19:
                    local_5 = 37172;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 3 && local_6 == 1) {
        g[4112] = 81;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
                switch (local_3) {
                case 0:
                    local_5 = 36487;
                    break;
                case 1:
                    local_5 = 36487;
                    break;
                case 2:
                    local_5 = 37172;
                    break;
                case 3:
                    local_5 = 40517;
                    break;
                case 4:
                    local_5 = 40517;
                    break;
                case 5:
                    local_5 = 36487;
                    break;
                case 6:
                    local_5 = 37172;
                    break;
                case 7:
                    local_5 = 37172;
                    break;
                case 8:
                    local_5 = 37172;
                    break;
                case 9:
                    local_5 = 40517;
                    break;
                case 10:
                    local_5 = 40517;
                    break;
                case 11:
                    local_5 = 37172;
                    break;
                case 12:
                    local_5 = 37172;
                    break;
                case 13:
                    local_5 = 36487;
                    break;
                case 14:
                    local_5 = 37172;
                    break;
                case 15:
                    local_5 = 36487;
                    break;
                case 16:
                    local_5 = 37172;
                    break;
                case 17:
                    local_5 = 36487;
                    break;
                case 18:
                    local_5 = 36487;
                    break;
                case 19:
                    local_5 = 37172;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else {
        g[4112] = 82;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
                switch (local_3) {
                case 0:
                    local_5 = 42040;
                    break;
                case 1:
                    local_5 = 42040;
                    break;
                case 2:
                    local_5 = 37172;
                    break;
                case 3:
                    local_5 = 42040;
                    break;
                case 4:
                    local_5 = 42040;
                    break;
                case 5:
                    local_5 = 42040;
                    break;
                case 6:
                    local_5 = 37172;
                    break;
                case 7:
                    local_5 = 37172;
                    break;
                case 8:
                    local_5 = 41268;
                    break;
                case 9:
                    local_5 = 37172;
                    break;
                case 10:
                    local_5 = 37172;
                    break;
                case 11:
                    local_5 = 41268;
                    break;
                case 12:
                    local_5 = 41268;
                    break;
                case 13:
                    local_5 = 41268;
                    break;
                case 14:
                    local_5 = 37172;
                    break;
                case 15:
                    local_5 = 42040;
                    break;
                case 16:
                    local_5 = 37172;
                    break;
                case 17:
                    local_5 = 41268;
                    break;
                case 18:
                    local_5 = 42040;
                    break;
                case 19:
                    local_5 = 41268;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    }
    return;
}
