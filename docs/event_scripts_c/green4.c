// green4.db: 52 events, 36 subroutines (tools/kerovm_decompile.py)

sub_0035F(arg0) {
    var local_2, local_3, local_4, local_5, local_6;
    local_3 = ForwardAllocActor(5, arg0, 1 | HI);
    local_5 = ForwardAllocActor(5, arg0, 1 | HI);
    if (local_3 && local_5) {
        local_4 = AllocRenderSlotEntry(arg0, 9, 0);
        local_6 = AllocRenderSlotEntry(arg0, 9, 0);
        if (!(local_4 && local_6)) {
            ForwardPoolFieldToReleaseNode(local_3);
            ForwardPoolFieldToReleaseNode(local_5);
            local_3 = 0;
            local_5 = 0;
        } else {
            ClearBitFlagOnIndirectPtr1(local_3, 64 | 0x20000000);
            SetBitFlagOnIndirectPtr1(local_3, 0x100000);
            SetActorSubStateWord0x0(local_4, local_3);
            SetActorExtraDataVec3Field0x18(local_4, 0, 0.4f, 5.0f);
            AllocTaskAndApplyExtendedSpawnFields2(local_3, 2, 15, 11, GetActor(27));
            SetTaskAngleField0x78AndCallbackField0x14(local_3, 2, 60.0f);
            AllocTaskAndApplySpawnTemplateInline1(local_3, 3, 10, 12);
            SetTaskRadius(local_3, 3, 3.0f);
            SetTaskFlags(local_3, -1, 4);
            ClearBitFlagOnIndirectPtr1(local_5, 0x100000 | 64);
            SetActorSubStateWord0x0(local_6, local_5);
            SetActorExtraDataVec3Field0x18(local_6, 0, 0.5f, 5.0f);
            AllocTaskAndApplySpawnTemplateInline1(local_5, 0, 5, 8);
            SetTaskRadius(local_5, 0, 1.0f);
            SetTaskFlags(local_5, 0, 4);
            AllocTaskAndApplyExtendedSpawnFields2(local_5, 1, 20, 13, GetActor(27));
            SetTaskRadius(local_5, 1, 1.7f);
            SetTaskAngleField0x78AndCallbackField0x14(local_3, 1, 60.0f);
            SetTaskFlags(local_5, 1, 1024);
            SetTaskFlags(local_5, -1, 4);
        }
    }
    local_2 = local_3;
    return local_2;
}

sub_01009(arg0, arg1) {
    var local_2, local_3;
    local_2 = ForwardAllocActor(5, arg0, -1);
    if (local_2) {
        local_3 = AllocRenderSlotEntry(arg0, 9, 0);
        if (!local_3) {
            ForwardPoolFieldToReleaseNode(local_2);
            local_2 = 0;
        } else {
            SetActorSubStateWord0x0(local_3, local_2);
            SetActorExtraDataVec3Field0x18(local_3, 0, 0, 0.4f);
            SetBitFlagOnIndirectPtr1(local_2, 0x100000);
            ClearBitFlagOnIndirectPtr1(local_2, 64 | 0x20000000);
            AllocTaskAndApplySpawnTemplateInline1(local_2, 0, 512, 45);
            SetTaskRadius(local_2, 0, 0.2f);
            SetTaskColorSpread(local_2, 0, 0.1f, 0.1f, 0.2f, 0.1f);
            SetTaskFlags(local_2, 0, 32 | 2048);
            AllocTaskAndApplySpawnTemplateInline1(local_2, 1, 512, 46);
            SetTaskFlags(local_2, 1, 32 | 1024);
            SetTaskRadius(local_2, 1, 0.2f);
            SetActorFlagsAndField0x18(20);
            SetTaskFlags(local_2, -1, 4);
            SetActorFlagsAndField0x18(60);
            ForwardPoolFieldToReleaseNode(local_3);
            ForwardPoolFieldToReleaseNode(local_2);
        }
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

sub_018A5(arg0) {
    var local_2;
    local_2 = GetLevelDataValue(8, 0);
    if (local_2 == 0 || local_2 == 1) {
        SetGimmickSeenBits(2, 1 << arg0);
        if (GetGimmickSeenBits(2) & 1 << 0 && GetGimmickSeenBits(2) & 1 << 1 && GetGimmickSeenBits(2) & 1 << 2 && GetGimmickSeenBits(2) & 1 << 3) {
            UnlockBottleCap(23);
        }
    }
    return;
}

sub_01B54(arg0) {
    var local_2;
    local_2 = GetLevelDataValue(8, 0);
    if (local_2 == 0 || local_2 == 1) {
        SetGimmickSeenBits(10, 1 << arg0);
        if (GetGimmickSeenBits(10) == 3) {
            UnlockBottleCap(21);
        }
    }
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

sub_02422(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = GetLevelDataValue(5, 0);
    local_3 = UpdateLevelTallySoundAndCounter(32, arg1);
    local_4 = ForwardSpawnParams3(0, 2, 0, local_3, local_2);
    ForwardSpawnParams6(local_4, 1, 1.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_4, 0, 1.0f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_024D4(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = GetLevelDataValue(5, 0);
    local_3 = UpdateLevelTallySoundAndCounter(15, arg1);
    local_4 = ForwardSpawnParams3(0, 2, 0, local_3, local_2);
    ForwardSpawnParams6(local_4, 1, 1.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_4, 0, 1.0f, 0);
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

sub_05211() {
    var local_2, local_3, local_4, local_5;
    local_2 = GetLevelDataValue(10, 0);
    local_3 = GetLevelDataValue(4, 0);
    local_4 = GetLevelDataValue(17, 0);
    local_5 = GetLevelDataValue(18, 0);
    switch (local_2) {
    case 1:
        SetVec3FieldViaIndirectPtr0x38(local_3, 15.3f, 1.2f, 60.7f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 15.3f, 1.2f, 60.7f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 15.3f, 1.2f, 60.7f);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 65.5f, 0, 23.5f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 65.5f, 0, 23.5f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 65.5f, 0, 23.5f);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 74.16f, 13.0f, 84.34f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 74.16f, 13.0f, 84.34f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 74.16f, 13.0f, 84.34f);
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
        ForwardAxisAngleToSceneRotation(0.031f, 0.994f, -0.103f, 3.568f);
        SetVecXYZ(14.64f, 1.91f, 64.17f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 14.64f, 1.91f, 64.17f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 14.64f, 1.91f, 64.17f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 14.64f, 1.91f, 64.17f);
        }
        break;
    case 2:
        ForwardAxisAngleToSceneRotation(-0.666f, 0.739f, -0.096f, 0.307f);
        SetVecXYZ(66.2f, 0.63f, 19.81f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 66.2f, 0.63f, 19.81f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 66.2f, 0.63f, 19.81f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 66.2f, 0.63f, 19.81f);
        }
        break;
    case 3:
        ForwardAxisAngleToSceneRotation(-0.027f, 0.992f, -0.122f, 2.61f);
        SetVecXYZ(75.69f, 13.7f, 86.53f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 75.69f, 13.7f, 86.53f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 75.69f, 13.7f, 86.53f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 75.69f, 13.7f, 86.53f);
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
    case 4:
        sub_02422(0, 0);
        break;
    case 6:
        sub_024D4(0, 0);
        break;
    case 9:
        sub_02A13(0, 0);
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
            sub_01E0A(arg0, 0);
        } else if (local_2 == 1) {
            sub_01E0A(arg0, 1);
        }
        break;
    case 4:
        break;
    }
    end;
}

event_3(arg0, arg1) {
    switch (arg1) {
    case 1:
        break;
    case 2:
        break;
    case 3:
        sub_01EBC(arg0, 0);
        break;
    case 4:
        break;
    }
    end;
}

event_4(arg0, arg1) {
    var local_2, local_3;
    switch (arg1) {
    case 1:
        sub_01B54(0);
        StartSceneView(arg0, 1, 1);
        local_2 = GetLevelDataValue(5, 0);
        SetGameContextByte0x2F0(0);
        ForwardActorVecAndFloatToField0x300Group(local_2, 0);
        SetVecXYZ(35.0f, 5.0f, 32.0f);
        ForwardActorPair();
        break;
    case 2:
        break;
    case 11:
        StartSceneView(arg0, 2, 1);
        local_2 = GetLevelDataValue(5, 0);
        SetGameContextByte0x2F0(6);
        ForwardActorVecAndFloatToField0x300Group(arg0, 0);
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
        StartSceneView(arg0, 3, 1);
        SetGameContextByte0x2F0(1);
        local_2 = GetLevelDataValue(5, 0);
        HandOverSceneView(arg0, 0, 0);
        ForwardActorVecAndFloatToField0x300Group(local_2, 0);
        ForwardActorPair();
        local_3 = ForwardCurrentPlayerIndex();
        if (GetSlotByteField0x84(local_3) != 7) {
            SetSlotByteField0x70(4);
        }
        break;
    case 10:
        break;
    }
    end;
}

event_5(arg0, arg1) {
    var local_2, local_3;
    switch (arg1) {
    case 1:
        sub_01B54(1);
        StartSceneView(arg0, 1, 1);
        SetGameContextByte0x2F0(0);
        ForwardAxisAngleToSceneRotation(-0.81f, -0.59f, 0.01f, 0.43f);
        SetVecXYZ(78.91f, 6.29f, 42.32f);
        break;
    case 2:
        break;
    case 11:
        StartSceneView(arg0, 2, 1);
        local_2 = GetLevelDataValue(5, 0);
        SetGameContextByte0x2F0(6);
        ForwardActorVecAndFloatToField0x300Group(arg0, 0);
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
        StartSceneView(arg0, 3, 1);
        SetGameContextByte0x2F0(4);
        local_2 = GetLevelDataValue(5, 0);
        HandOverSceneView(arg0, 0, 0);
        ForwardActorVecAndFloatToField0x300Group(local_2, 0);
        ForwardActorPair();
        local_3 = ForwardCurrentPlayerIndex();
        if (GetSlotByteField0x84(local_3) != 7) {
            SetSlotByteField0x70(4);
        }
        break;
    case 10:
        break;
    }
    end;
}

event_6(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(109));
    end;
}

event_7(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(110));
    end;
}

event_8(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(111));
    end;
}

event_9(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(112));
    end;
}

event_10(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(113));
    end;
}

event_11(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(114));
    end;
}

event_12(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(115));
    end;
}

event_13(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(116));
    end;
}

event_14(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(117));
    end;
}

event_15(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(239));
    end;
}

event_16(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(353));
    end;
}

event_17(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(355));
    end;
}

event_18(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(360));
    end;
}

event_19(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(361));
    end;
}

event_20(arg0, arg1) {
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

event_21(arg0, arg1) {
    var local_2, local_3;
    local_3 = ForwardCurrentPlayerIndex();
    local_2 = GetLevelDataValue(5, 0);
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ForwardActorPoolValue(1);
        SetGameContextByte0x2F0(1);
        ForwardActorVecAndFloatToField0x300Group(arg0, 0);
        PlaceFollowViewEye(-15.0f, -30.0f, 4.5f);
        ForwardActorPair();
        break;
    case 2:
        break;
    case 3:
        break;
    case 4:
        ForwardActorVecAndFloatToField0x300Group(arg0, 0);
        if (GetSlotByteField0x84(local_3) != 7) {
            SetSlotByteField0x70(5);
        }
        break;
    case 5:
        break;
    case 6:
        break;
    case 7:
        break;
    case 8:
        CopySceneSlotView(2, 1);
        ForwardActorPoolValue(2);
        SetGameContextByte0x2F0(0);
        ForwardActorVecAndFloatToField0x300Group(arg0, 0);
        PlaceFollowViewEye(-30.0f, -30.0f, 4.0f);
        ForwardActorPair();
        break;
    case 9:
        CopySceneSlotView(0, 2);
        ForwardActorPoolValue(0);
        SetGameContextByte0x2F0(1);
        ForwardActorVecAndFloatToField0x300Group(GetLevelDataValue(5, 0), 0);
        break;
    case 10:
        CopySceneSlotView(0, 2);
        ForwardActorPoolValue(0);
        SetGameContextByte0x2F0(1);
        ForwardActorVecAndFloatToField0x300Group(GetLevelDataValue(5, 0), 0);
        sub_018A5(2);
        break;
    case 11:
        StartTimedSequence(GetActor(370), arg0, 0, 0, 0.5f);
        sub_01009(GetActor(370), 1);
        break;
    }
    end;
}

event_22(arg0, arg1) {
    var local_2, local_3;
    local_3 = ForwardCurrentPlayerIndex();
    local_2 = GetLevelDataValue(5, 0);
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ForwardActorPoolValue(1);
        SetGameContextByte0x2F0(1);
        ForwardActorVecAndFloatToField0x300Group(arg0, 0);
        PlaceFollowViewEye(-15.0f, -30.0f, 4.5f);
        ForwardActorPair();
        break;
    case 2:
        break;
    case 3:
        break;
    case 4:
        ForwardActorVecAndFloatToField0x300Group(arg0, 0);
        if (GetSlotByteField0x84(local_3) != 7) {
            SetSlotByteField0x70(5);
        }
        break;
    case 5:
        break;
    case 6:
        break;
    case 7:
        break;
    case 8:
        CopySceneSlotView(1, 2);
        ForwardActorPoolValue(1);
        SetGameContextByte0x2F0(0);
        ForwardActorVecAndFloatToField0x300Group(arg0, 0);
        PlaceFollowViewEye(-30.0f, -30.0f, 4.0f);
        ForwardActorPair();
        break;
    case 9:
        CopySceneSlotView(0, 2);
        ForwardActorPoolValue(0);
        SetGameContextByte0x2F0(1);
        ForwardActorVecAndFloatToField0x300Group(GetLevelDataValue(5, 0), 0);
        break;
    case 10:
        CopySceneSlotView(0, 1);
        ForwardActorPoolValue(0);
        SetGameContextByte0x2F0(1);
        ForwardActorVecAndFloatToField0x300Group(GetLevelDataValue(5, 0), 0);
        sub_018A5(3);
        break;
    case 11:
        StartTimedSequence(GetActor(370), arg0, 0, 0, 0.5f);
        sub_01009(GetActor(370), 1);
        break;
    }
    end;
}

event_23(arg0, arg1) {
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
            sub_01DCE(arg0, 1);
            sub_0121C(arg0);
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

event_24(arg0, arg1) {
    HitLilyPad(GetActor(262));
    end;
}

event_25(arg0, arg1) {
    HitLilyPad(GetActor(265));
    end;
}

event_26(arg0, arg1) {
    HitLilyPad(GetActor(268));
    end;
}

event_27(arg0, arg1) {
    var local_2, local_3, local_5, local_6, local_10, local_11, local_12, local_13, local_14, local_15;
    if (CheckMusicEnabled()) {
        DispatchOneArgByFlag1(1, 1);
    }
    SetLevelDataField0x85F8(68);
    sub_02F47();
    SetSkyDomePosition(51.0f, -10.0f, 51.0f);
    sub_0B789();
    ForwardFlagsToChain(GetActor(600), GetActor(601));
    ForwardFlagsToChain(GetActor(602), GetActor(603));
    ForwardFlagsToChain(GetActor(604), GetActor(605));
    ClearBitFlagInRecordArray1(0);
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
    SetActorExtraDataField0x1CPacked(GetActor(65), 10);
    SetActorExtraDataField0x1CPacked(GetActor(66), 10);
    SetActorExtraDataField0x1CPacked(GetActor(67), 10);
    SetActorExtraDataField0x1CPacked(GetActor(68), 10);
    SetActorExtraDataField0x1CPacked(GetActor(69), 10);
    SetActorExtraDataField0x1CPacked(GetActor(72), 10);
    SetActorExtraDataField0x1CPacked(GetActor(73), 10);
    SetActorExtraDataField0x1CPacked(GetActor(74), 10);
    SetActorExtraDataField0x1CPacked(GetActor(75), 10);
    SetActorExtraDataField0x1CPacked(GetActor(76), 10);
    SetActorExtraDataField0x1CPacked(GetActor(77), 10);
    SetActorExtraDataField0x1CPacked(GetActor(78), 10);
    SetActorExtraDataField0x1CPacked(GetActor(79), 10);
    SetActorExtraDataField0x1CPacked(GetActor(80), 10);
    SetActorExtraDataField0x1CPacked(GetActor(81), 10);
    SetActorExtraDataField0x1CPacked(GetActor(82), 10);
    SetActorExtraDataField0x1CPacked(GetActor(83), 10);
    SetActorExtraDataField0x1CPacked(GetActor(84), 10);
    SetActorExtraDataField0x1CPacked(GetActor(85), 10);
    SetActorExtraDataField0x1CPacked(GetActor(86), 10);
    SetActorExtraDataField0x1CPacked(GetActor(87), 10);
    SetActorExtraDataField0x1CPacked(GetActor(88), 10);
    SetActorExtraDataField0x1CPacked(GetActor(89), 10);
    SetActorExtraDataField0x1CPacked(GetActor(90), 10);
    SetActorExtraDataField0x1CPacked(GetActor(91), 10);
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
    SetActorExtraDataField0x1CPacked(GetActor(212), 10);
    SetActorExtraDataField0x1CPacked(GetActor(213), 10);
    SetActorExtraDataField0x1CPacked(GetActor(214), 10);
    SetActorExtraDataField0x1CPacked(GetActor(215), 10);
    SetActorExtraDataField0x1CPacked(GetActor(216), 10);
    SetActorExtraDataField0x1CPacked(GetActor(217), 10);
    SetActorExtraDataField0x1CPacked(GetActor(218), 10);
    SetActorExtraDataField0x1CPacked(GetActor(219), 10);
    SetActorExtraDataField0x1CPacked(GetActor(220), 10);
    SetActorExtraDataField0x1CPacked(GetActor(221), 10);
    SetActorExtraDataField0x1CPacked(GetActor(222), 10);
    SetActorExtraDataField0x1CPacked(GetActor(223), 10);
    SetActorExtraDataField0x1CPacked(GetActor(224), 10);
    SetActorExtraDataField0x1CPacked(GetActor(225), 10);
    SetActorExtraDataField0x1CPacked(GetActor(226), 10);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(231), 50);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(275), 50);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(276), 50);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(277), 50);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(278), 50);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(279), 50);
    SetActorExtraDataField0x1CPacked(GetActor(280), 10);
    SetActorExtraDataField0x1CPacked(GetActor(281), 50);
    SetActorExtraDataField0x1CPacked(GetActor(282), 10);
    SetActorExtraDataField0x1CPacked(GetActor(283), 50);
    SetActorExtraDataField0x1CPacked(GetActor(284), 50);
    SetActorExtraDataField0x1CPacked(GetActor(285), 50);
    SetActorExtraDataField0x1CPacked(GetActor(286), 50);
    SetActorExtraDataField0x1CPacked(GetActor(287), 10);
    SetActorExtraDataField0x1CPacked(GetActor(288), 50);
    SetActorExtraDataField0x1CPacked(GetActor(289), 10);
    SetActorExtraDataField0x1CPacked(GetActor(290), 50);
    SetActorExtraDataField0x1CPacked(GetActor(291), 50);
    SetActorExtraDataField0x1CPacked(GetActor(292), 50);
    SetActorExtraDataField0x1CPacked(GetActor(293), 50);
    SetActorExtraDataField0x1CPacked(GetActor(294), 50);
    SetActorExtraDataField0x1CPacked(GetActor(295), 50);
    SetActorExtraDataField0x1CPacked(GetActor(296), 50);
    SetActorExtraDataField0x1CPacked(GetActor(318), 50);
    SetActorExtraDataField0x1CPacked(GetActor(319), 50);
    SetActorExtraDataField0x1CPacked(GetActor(320), 10);
    SetActorExtraDataField0x1CPacked(GetActor(321), 10);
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
    SetActorExtraDataField0x1CPacked(GetActor(333), 50);
    SetActorExtraDataField0x1CPacked(GetActor(334), 50);
    SetActorExtraDataField0x1CPacked(GetActor(335), 50);
    SetActorExtraDataField0x1CPacked(GetActor(336), 50);
    SetActorExtraDataField0x1CPacked(GetActor(337), 100);
    SetActorExtraDataField0x1CPacked(GetActor(338), 100);
    SetActorExtraDataField0x1CPacked(GetActor(339), 100);
    SetActorExtraDataField0x1CPacked(GetActor(340), 100);
    SetActorExtraDataField0x1CPacked(GetActor(341), 100);
    SetActorExtraDataField0x1CPacked(GetActor(342), 100);
    SetActorExtraDataField0x1CPacked(GetActor(343), 100);
    SetActorExtraDataField0x1CPacked(GetActor(344), 100);
    SetActorExtraDataField0x1CPacked(GetActor(345), 100);
    SetActorExtraDataField0x1CPacked(GetActor(346), 100);
    SetActorExtraDataField0x1CPacked(GetActor(232), 100);
    SetActorExtraDataField0x1CPacked(GetActor(233), 100);
    SetActorExtraDataField0x1CPacked(GetActor(234), 100);
    SetActorExtraDataField0x1CPacked(GetActor(235), 100);
    SetActorExtraDataField0x1CPacked(GetActor(236), 100);
    SetActorExtraDataField0x1CPacked(GetActor(240), 100);
    SetActorExtraDataField0x1CPacked(GetActor(241), 100);
    SetActorExtraDataField0x1CPacked(GetActor(242), 100);
    SetActorExtraDataField0x1CPacked(GetActor(243), 100);
    SetActorExtraDataField0x1CPacked(GetActor(364), 100);
    SetActorExtraDataField0x1CPacked(GetActor(365), 100);
    InitActorCollisionShapeAndLevelExitCallback(50, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(51, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(52, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(53, ForwardFloatAdd(3.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(54, ForwardFloatAdd(3.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(55, ForwardFloatAdd(3.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(56, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(57, ForwardFloatAdd(2.0f, 0.05f), 6.5f);
    InitActorCollisionShapeAndLevelExitCallback(58, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(59, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(61, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(60, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(260, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    local_10 = 1;
    LoadPickedActors(103, local_10);
    if (local_10 == 1) {
        SetBitFlagOnIndirectPtr1(GetActor(104), 64 | 0x20000000);
    }
    PushCandidateActor(GetActor(50));
    PushCandidateActor(GetActor(51));
    PushCandidateActor(GetActor(52));
    PushCandidateActor(GetActor(53));
    PushCandidateActor(GetActor(54));
    PushCandidateActor(GetActor(55));
    PushCandidateActor(GetActor(56));
    PushCandidateActor(GetActor(57));
    PushCandidateActor(GetActor(58));
    PushCandidateActor(GetActor(59));
    PushCandidateActor(GetActor(60));
    PushCandidateActor(GetActor(260));
    PlaceActorsAtRandomCandidates(local_10);
    local_2 = InitDinoBird(100, 70);
    ForwardIntVec3Float4(local_2, 48.0f, 15.0f, 44.0f, 5.0f);
    ForwardIntVec3Float4(local_2, 73.0f, 18.0f, 66.0f, 3.0f);
    ForwardIntVec3Float4(local_2, 97.0f, 18.0f, 85.5f, 3.2f);
    ForwardIntVec3Float4(local_2, 70.2f, 22.0f, 100.0f, 3.0f);
    ForwardIntVec3Float4(local_2, 69.0f, 21.0f, 91.0f, 3.0f);
    ForwardIntVec3Float4(local_2, 79.0f, 20.0f, 57.0f, 5.0f);
    AppendActorExtraDataIntArray0x22C(local_2, GetActor(280));
    AppendActorExtraDataIntArray0x22C(local_2, GetActor(287));
    AppendActorExtraDataIntArray0x22C(local_2, GetActor(282));
    ForwardIntVec3Float3(local_2, 25.0f, 15.2f, 25.0f, 2.0f);
    ForwardIntVec3Float3(local_2, 20.0f, 16.0f, 29.0f, 2.0f);
    ForwardIntVec3Float3(local_2, 22.0f, 15.3f, 37.0f, 2.0f);
    ForwardIntVec3Float3(local_2, 28.0f, 14.4f, 36.0f, 2.0f);
    ForwardIntVec3Float3(local_2, 29.0f, 15.0f, 29.0f, 2.0f);
    SetAndAppendActorExtraDataByte0x25And0x28(local_2, 2);
    SetAndAppendActorExtraDataByte0x25And0x28(local_2, 3);
    SetAndAppendActorExtraDataByte0x25And0x28(local_2, 5);
    local_3 = InitDinoBird(101, 71);
    ForwardIntVec3Float4(local_3, 78.0f, 15.0f, 61.0f, 3.0f);
    ForwardIntVec3Float4(local_3, 74.0f, 15.0f, 68.0f, 3.0f);
    ForwardIntVec3Float4(local_3, 57.0f, 16.0f, 78.0f, 3.0f);
    ForwardIntVec3Float4(local_3, 68.0f, 17.0f, 99.0f, 3.0f);
    ForwardIntVec3Float4(local_3, 77.0f, 19.0f, 96.5f, 2.0f);
    ForwardIntVec3Float4(local_3, 76.5f, 19.0f, 89.0f, 3.0f);
    ForwardIntVec3Float4(local_3, 69.0f, 17.0f, 73.0f, 5.0f);
    AppendActorExtraDataIntArray0x22C(local_3, GetActor(320));
    AppendActorExtraDataIntArray0x22C(local_3, GetActor(289));
    AppendActorExtraDataIntArray0x22C(local_3, GetActor(321));
    ForwardIntVec3Float3(local_3, 83.0f, 12.8f, 56.0f, 2.0f);
    ForwardIntVec3Float3(local_3, 87.0f, 13.0f, 52.0f, 2.0f);
    ForwardIntVec3Float3(local_3, 85.0f, 13.3f, 47.0f, 2.0f);
    ForwardIntVec3Float3(local_3, 81.0f, 12.8f, 46.0f, 2.0f);
    ForwardIntVec3Float3(local_3, 78.0f, 13.0f, 51.0f, 2.0f);
    SetAndAppendActorExtraDataByte0x25And0x28(local_3, 3);
    SetAndAppendActorExtraDataByte0x25And0x28(local_3, 5);
    SetAndAppendActorExtraDataByte0x25And0x28(local_3, 6);
    SetBitFlagOnIndirectPtr1(GetActor(118), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(119), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(120), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(121), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(122), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(123), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(124), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(125), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(126), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(238), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(352), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(354), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(362), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(363), 8192);
    ForwardSpawnParams1(GetActor(127), GetActor(109), 25348, 17.0f, 59.0f);
    ForwardSpawnParams1(GetActor(128), GetActor(110), 25348, 17.0f, 59.0f);
    ForwardSpawnParams1(GetActor(129), GetActor(111), 25348, 17.0f, 59.0f);
    ForwardSpawnParams1(GetActor(130), GetActor(112), 25348, 25.0f, 79.0f);
    ForwardSpawnParams1(GetActor(131), GetActor(113), 25348, 38.0f, 60.0f);
    ForwardSpawnParams1(GetActor(132), GetActor(114), 25348, 46.5f, 61.0f);
    ForwardSpawnParams1(GetActor(133), GetActor(115), 25348, 68.5f, 61.4f);
    ForwardSpawnParams1(GetActor(134), GetActor(116), 25348, 62.2f, 78.7f);
    ForwardSpawnParams1(GetActor(135), GetActor(117), 25348, 63.0f, 82.0f);
    ForwardSpawnParams1(GetActor(237), GetActor(239), 25348, 46.0f, 79.0f);
    ForwardSpawnParams1(GetActor(356), GetActor(353), 25348, 46.5f, 62.5f);
    ForwardSpawnParams1(GetActor(357), GetActor(355), 25348, 69.0f, 47.0f);
    ForwardSpawnParams1(GetActor(358), GetActor(360), 25348, 29.5f, 44.0f);
    ForwardSpawnParams1(GetActor(359), GetActor(361), 25348, 42.0f, 9.0f);
    ForwardRenderSlotMotionFromSlot(252, 4.0f, 15.0f, 0.5f, 0.2f);
    ForwardRenderSlotMotionFromSlot(253, 4.0f, 15.0f, 0.5f, 0.2f);
    ForwardRenderSlotMotionFromSlot(254, 5.2f, 15.0f, 0.5f, 0.2f);
    ForwardRenderSlotMotionFromSlot(255, 4.6f, 15.0f, 0.4f, 0.1f);
    ForwardRenderSlotMotionFromSlot(256, 4.7f, 15.0f, 0.4f, 0.1f);
    ForwardRenderSlotMotionFromSlot(257, 5.6f, 15.0f, 0.5f, 0.2f);
    ForwardRenderSlotMotionFromSlot(258, 5.2f, 15.0f, 0.5f, 0.2f);
    ForwardRenderSlotMotionFromSlot(259, 6.0f, 15.0f, 0.5f, 0.2f);
    ForwardRenderSlotMotionFromSlot(261, 5.0f, 15.0f, 0.5f, 0.2f);
    local_14 = SpawnActorCopy(GetActor(105), GetActor(93), 25941);
    sub_0035F(local_14);
    local_15 = SpawnActorCopy(GetActor(92), GetActor(94), 26552);
    sub_0035F(local_15);
    SetActorExtraDataField0x1CPacked(GetActor(347), 100);
    SetActorExtraDataField0x1CPacked(GetActor(348), 100);
    SetBitFlagOnIndirectPtr1(GetActor(347), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(348), 64 | 0x20000000);
    SetActorExtraDataField0x1CPacked(GetActor(62), 100);
    SetActorExtraDataField0x1CPacked(GetActor(63), 100);
    SetActorExtraDataField0x1CPacked(GetActor(64), 100);
    SetBitFlagOnIndirectPtr1(GetActor(62), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(63), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(64), 64 | 0x20000000);
    local_12 = GetLevelDataValue(10, 0);
    local_13 = GetLevelDataValue(9, 0);
    if (local_12 == 1 && local_13 == 2 || local_12 == 2 && local_13 == 1) {
        ClearBitFlagOnIndirectPtr1(GetActor(64), 64 | 0x20000000);
    } else if (local_12 == 1 && local_13 == 3 || local_12 == 3 && local_13 == 1) {
        ClearBitFlagOnIndirectPtr1(GetActor(63), 64 | 0x20000000);
    } else if (local_12 == 2 && local_13 == 3 || local_12 == 3 && local_13 == 2) {
        ClearBitFlagOnIndirectPtr1(GetActor(62), 64 | 0x20000000);
    }
    local_5 = SpawnSalamanderController(GetActor(102));
    ForwardSlotGroundPosition(local_5, 1, 44.0f, 14.5f);
    ForwardSlotGroundPosition(local_5, 2, 44.0f, 14.5f);
    AppendToFieldArray(local_5, GetActor(69));
    AppendToFieldArray(local_5, GetActor(72));
    AppendToFieldArray(local_5, GetActor(77));
    local_6 = SpawnSalamanderController(GetActor(95));
    ForwardSlotGroundPosition(local_6, 1, 31.2f, 30.9f);
    ForwardSlotGroundPosition(local_6, 2, 31.2f, 30.9f);
    AppendToFieldArray(local_6, GetActor(65));
    AppendToFieldArray(local_6, GetActor(72));
    local_11 = ForwardValueToDestField0x10_11(GetActor(370));
    AppendActorCode40Record(local_11, GetActor(370), 0, 0xFFFF80);
    AppendActorCode40Record(local_11, GetActor(371), 2, 0xFFFFFF);
    AppendActorCode40Record(local_11, GetActor(372), 2, 0xFFFFFF);
    AppendActorCode40Record(local_11, GetActor(373), 3, 0xFFFFFF);
    AppendActorCode40Record(local_11, GetActor(374), 4, 0xFFFFA0);
    AppendActorCode40Record(local_11, GetActor(375), 5, 0xFFFF50);
    sub_011D4(140);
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
    sub_011D4(152);
    sub_011D4(153);
    sub_011D4(154);
    sub_011D4(155);
    sub_011D4(156);
    sub_011D4(157);
    sub_011D4(158);
    sub_011D4(159);
    sub_011D4(160);
    sub_011D4(161);
    sub_011D4(162);
    sub_011D4(163);
    sub_011D4(164);
    sub_011D4(165);
    sub_011D4(166);
    sub_011D4(167);
    sub_011D4(168);
    sub_011D4(169);
    sub_011D4(170);
    sub_011D4(171);
    sub_011D4(172);
    sub_011D4(173);
    sub_011D4(174);
    sub_011D4(175);
    sub_011D4(176);
    sub_011D4(99);
    sub_011D4(349);
    sub_011D4(350);
    sub_011D4(351);
    sub_011D4(366);
    ForwardSpawnParams5(GetActor(262), GetActor(265), 28317, 44.0f, 38.0f);
    SetActorExtraDataFloatField0x68(GetActor(262), 0.7f);
    SetLilyPadLaunch(GetActor(262), 3.0f, 74.0f);
    SetActorSubStateAnglesAt0x6C(GetActor(262), 10.0f, 1.0f, 4.5f);
    AttachType8ControllerActor(GetActor(263), 1);
    SetLilyPadTextures(GetActor(262), GetActor(263), 271, 272, 273, 274);
    ForwardSpawnParams5(GetActor(265), GetActor(262), 28650, 32.0f, 67.5f);
    SetActorExtraDataFloatField0x68(GetActor(265), 0.7f);
    SetLilyPadLaunch(GetActor(265), 3.0f, 74.0f);
    SetActorSubStateAnglesAt0x6C(GetActor(265), 10.0f, 1.0f, 2.0f);
    AttachType8ControllerActor(GetActor(266), 1);
    SetLilyPadTextures(GetActor(265), GetActor(266), 271, 272, 273, 274);
    ForwardSpawnParams5(GetActor(268), GetActor(265), 28986, 44.0f, 38.0f);
    SetActorExtraDataFloatField0x68(GetActor(268), 0.7f);
    SetLilyPadLaunch(GetActor(268), 3.0f, 74.0f);
    SetActorSubStateAnglesAt0x6C(GetActor(268), 10.0f, 1.0f, 4.5f);
    AttachType8ControllerActor(GetActor(269), 1);
    SetLilyPadTextures(GetActor(268), GetActor(269), 271, 272, 273, 274);
    InitCloud(GetActor(367), 29319, 1, GetActor(367), GetActor(368), GetActor(369));
    sub_00292(GetActor(367));
    end;
}

sub_089FE() {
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

sub_08A64(arg0) {
    var local_2, local_3, local_4;
    if (arg0 >= 0) {
        DispatchLevelDataField(24, arg0);
        local_2 = ForwardLevelDataParams3(arg0, 0);
        local_3 = ForwardLevelDataParams3(arg0, 1);
        local_4 = ForwardLevelDataParams3(arg0, 2);
        ForwardVec3(local_2, local_3, local_4);
        sub_090CF();
    } else {
        ForwardVec3FromLevelData();
        DispatchLevelDataField(24, -1);
        sub_09607();
    }
    DispatchLevelDataField(20, 0);
    return;
}

sub_08ACF(arg0) {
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

sub_08B22(arg0) {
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

sub_08BEC(arg0) {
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

sub_08C36(arg0) {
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
                if (!(!sub_08ACF(local_7))) {
                    local_6 = DispatchLevelDataField(9, 0);
                    if (local_5 >= local_6 && sub_08FFF()) {
                        local_7 = sub_08BEC(local_6) + sub_08B22(local_7);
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

sub_08D2E(arg0) {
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
                    if (sub_08FFF()) {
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

sub_08EAD(arg0) {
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

sub_08F79() {
    var local_2, local_3, local_4;
    local_3 = DispatchLevelDataField(18, 0);
    local_4 = DispatchLevelDataField(15, 0);
    if (local_3 > local_4) {
        if (ForwardFloatMul(local_4, 0.5f) > DispatchLevelDataField(12, 0)) {
            sub_09607();
            g[4101] = DispatchLevelDataField(12, 0);
            if (ForwardFloatMul(local_4, 0.5f) < g[4101]) {
                if (sub_090CF()) {
                    return 1;
                }
            }
        } else {
            local_2 = sub_090CF();
        }
    } else {
        local_2 = 0;
    }
    return local_2;
}

sub_08FFF() {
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
        sub_09440();
        local_3 = sub_092EB();
    }
    DispatchLevelDataField(4, local_5);
    DispatchLevelDataField(5, local_6);
    local_2 = local_3;
    return local_2;
}

sub_090CF() {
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
        sub_09440();
        sub_09166();
        sub_09501();
        CloseEventMessageWidget();
    }
    CloseEventMessageWidget();
    return;
}

sub_09166() {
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
        sub_09418(g[4101]);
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
            sub_09591();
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

sub_09418(arg0) {
    var local_2;
    local_2 = DispatchLevelDataField(0, 0);
    if (fabsf(local_2) >= 0.5f) {
        DispatchLevelDataField(6, local_2);
    }
    return;
}

sub_09440() {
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

sub_09501() {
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

sub_09591() {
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
            goto L095FB;
        }
        if (local_2 < g[4097]) {
            goto L095FB;
        }
        local_3 += 1;
    } while (local_3 < 30);
    local_5 = local_6;
L095FB:
    DispatchLevelDataField(4, local_5);
    return;
}

sub_09607() {
    var local_2, local_3, local_4, local_5;
    g[4097] = DispatchLevelDataField(9, 0);
    g[4101] = DispatchLevelDataField(12, 0);
    local_2 = g[4101];
    local_4 = DispatchLevelDataField(1, 0);
    do {
        local_3 = local_2;
        local_5 = local_4;
        local_4 = DispatchLevelDataField(7, -1.0f);
        sub_09418(local_2);
        DispatchLevelDataField(21, 0);
        local_2 = DispatchLevelDataField(12, 0);
    } while (local_2 > local_3 && local_2 < g[4097]);
    DispatchLevelDataField(4, local_5);
    return;
}

event_28(arg0, arg1) {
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
        if (!sub_08F79()) {
            local_2 = sub_08C36(10.0f);
        }
        break;
    case 1:
        if (!sub_08F79()) {
            local_2 = sub_08C36(10.0f);
        }
        break;
    case 2:
        if (!sub_08F79()) {
            local_2 = sub_08C36(10.0f);
        }
        break;
    case 3:
        if (!sub_08F79()) {
            local_2 = sub_08C36(10.0f);
        }
        break;
    case 4:
        if (!sub_08F79()) {
            local_2 = sub_08C36(10.0f);
        }
        break;
    case 5:
        if (!sub_08F79()) {
            local_2 = sub_08C36(10.0f);
        }
        break;
    case 6:
        if (!sub_08F79()) {
            local_2 = sub_08EAD(10.0f);
        }
        break;
    case 7:
        if (!sub_08F79()) {
            local_2 = sub_08EAD(10.0f);
        }
        break;
    }
    sub_08A64(1 | HI);
    end;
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
    g[4107] = 1000;
    g[4108] = 18.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_08F79()) {
            local_2 = sub_08C36(10.0f);
        }
        break;
    case 1:
        if (!sub_08F79()) {
            local_2 = sub_08C36(10.0f);
        }
        break;
    case 2:
        if (!sub_08F79()) {
            local_2 = sub_08C36(10.0f);
        }
        break;
    case 3:
        if (!sub_08F79()) {
            local_2 = sub_08C36(10.0f);
        }
        break;
    case 4:
        if (!sub_08F79()) {
            local_2 = sub_08C36(10.0f);
        }
        break;
    case 5:
        if (!sub_08F79()) {
            local_2 = sub_08C36(10.0f);
        }
        break;
    case 6:
        if (!sub_08F79()) {
            local_2 = sub_08EAD(10.0f);
        }
        break;
    case 7:
        if (!sub_08F79()) {
            local_2 = sub_08EAD(10.0f);
        }
        break;
    }
    sub_08A64(1 | HI);
    end;
}

event_30(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1000;
    g[4103] = 1200;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1005;
    g[4107] = 1027;
    g[4108] = 0;
    sub_089FE();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_08C36(30.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_08C36(45.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_08C36(30.0f);
        break;
    case 3:
        g[4108] = 0;
        local_2 = sub_08C36(30.0f);
        break;
    case 4:
        if (!sub_08F79()) {
            local_2 = sub_08C36(15.0f);
        }
        break;
    case 5:
        if (!sub_08F79()) {
            local_2 = sub_08C36(15.0f);
        }
        break;
    case 6:
        if (!sub_08F79()) {
            local_2 = sub_08C36(15.0f);
        }
        break;
    case 7:
        if (!sub_08F79()) {
            local_2 = sub_08C36(10.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08A64(local_2);
    end;
}

event_31(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1031;
    g[4103] = 1029;
    g[4104] = 1028;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 1200;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_08C36(45.0f);
        break;
    case 1:
        local_2 = sub_08C36(45.0f);
        break;
    case 2:
        local_2 = sub_08C36(45.0f);
        break;
    case 3:
        if (!sub_08F79()) {
            local_2 = sub_08C36(30.0f);
        }
        break;
    case 4:
        if (!sub_08F79()) {
            local_2 = sub_08C36(30.0f);
        }
        break;
    case 5:
        if (!sub_08F79()) {
            local_2 = sub_08C36(30.0f);
        }
        break;
    case 6:
        if (!sub_08F79()) {
            local_2 = sub_08C36(30.0f);
        }
        break;
    case 7:
        if (!sub_08F79()) {
            local_2 = sub_08C36(20.0f);
        }
        break;
    }
    sub_08A64(local_2);
    end;
}

event_32(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1031;
    g[4103] = 1029;
    g[4104] = 1004;
    g[4105] = 1028;
    g[4106] = 1000;
    g[4107] = 1200;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_08C36(45.0f);
        break;
    case 1:
        local_2 = sub_08C36(200.0f);
        break;
    case 2:
        local_2 = sub_08C36(45.0f);
        break;
    case 3:
        if (!sub_08F79()) {
            local_2 = sub_08C36(30.0f);
        }
        break;
    case 4:
        if (!sub_08F79()) {
            local_2 = sub_08C36(30.0f);
        }
        break;
    case 5:
        if (!sub_08F79()) {
            local_2 = sub_08C36(30.0f);
        }
        break;
    case 6:
        if (!sub_08F79()) {
            local_2 = sub_08C36(30.0f);
        }
        break;
    case 7:
        if (!sub_08F79()) {
            local_2 = sub_08C36(20.0f);
        }
        break;
    }
    sub_08A64(local_2);
    end;
}

event_33(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1200;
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
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_08C36(90.0f);
        break;
    case 1:
        local_2 = sub_08C36(30.0f);
        break;
    case 2:
        local_2 = sub_08C36(20.0f);
        break;
    case 3:
        if (!sub_08F79()) {
            local_2 = sub_08C36(20.0f);
        }
        break;
    case 4:
        if (!sub_08F79()) {
            local_2 = sub_08C36(15.0f);
        }
        break;
    case 5:
        if (!sub_08F79()) {
            local_2 = sub_08C36(15.0f);
        }
        break;
    case 6:
        if (!sub_08F79()) {
            local_2 = sub_08C36(15.0f);
        }
        break;
    case 7:
        if (!sub_08F79()) {
            local_2 = sub_08C36(10.0f);
        }
        break;
    }
    sub_08A64(local_2);
    end;
}

event_34(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1031;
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
        local_2 = sub_08C36(40.0f);
        break;
    case 1:
        local_2 = sub_08D2E(30.0f);
        break;
    case 2:
        local_2 = sub_08C36(30.0f);
        break;
    case 3:
        local_2 = sub_08C36(30.0f);
        break;
    case 4:
        local_2 = sub_08C36(30.0f);
        break;
    case 5:
        if (!sub_08F79()) {
            local_2 = sub_08C36(30.0f);
        }
        break;
    case 6:
        if (!sub_08F79()) {
            local_2 = sub_08C36(30.0f);
        }
        break;
    case 7:
        if (!sub_08F79()) {
            local_2 = sub_08C36(30.0f);
        }
        break;
    }
    sub_08A64(local_2);
    end;
}

event_35(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1007;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 0;
    g[4108] = 0;
    sub_089FE();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_08C36(45.0f);
        break;
    case 1:
        local_2 = sub_08C36(90.0f);
        break;
    case 2:
        local_2 = sub_08C36(90.0f);
        break;
    case 3:
        if (!sub_08F79()) {
            local_2 = sub_08C36(20.0f);
        }
        break;
    case 4:
        if (!sub_08F79()) {
            local_2 = sub_08C36(15.0f);
        }
        break;
    case 5:
        if (!sub_08F79()) {
            local_2 = sub_08C36(15.0f);
        }
        break;
    case 6:
        if (!sub_08F79()) {
            local_2 = sub_08EAD(15.0f);
        }
        break;
    case 7:
        if (!sub_08F79()) {
            local_2 = sub_08EAD(15.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08A64(local_2);
    end;
}

event_36(arg0, arg1) {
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
    sub_089FE();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    if (local_3 >= 2) {
        if (GetLevelDataValue(13, arg0) + 700 < g[4110]) {
            ForwardArraySlotField0x9C(arg0, 38537);
            sub_09689(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_08C36(40.0f);
        break;
    case 1:
        g[4108] = 14.0f;
        local_2 = sub_08C36(30.0f);
        break;
    case 2:
        g[4108] = 14.0f;
        local_2 = sub_08C36(30.0f);
        break;
    case 3:
        g[4108] = 14.0f;
        local_2 = sub_08C36(30.0f);
        break;
    case 4:
        if (!sub_08F79()) {
            local_2 = sub_08C36(15.0f);
        }
        break;
    case 5:
        if (!sub_08F79()) {
            local_2 = sub_08C36(15.0f);
        }
        break;
    case 6:
        if (!sub_08F79()) {
            local_2 = sub_08EAD(15.0f);
        }
        break;
    case 7:
        if (!sub_08F79()) {
            local_2 = sub_08EAD(180.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08A64(local_2);
    end;
}

event_37(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1031;
    g[4103] = 1029;
    g[4104] = 1028;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 1200;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 20.0f;
        local_2 = sub_08C36(45.0f);
        DispatchLevelDataField(30, 0.99f);
        break;
    case 1:
        local_2 = sub_08C36(90.0f);
        break;
    case 2:
        g[4108] = 15.0f;
        local_2 = sub_08C36(45.0f);
        break;
    case 3:
        DispatchLevelDataField(30, 0.95f);
        g[4108] = 10.0f;
        local_2 = sub_08C36(30.0f);
        break;
    case 4:
        DispatchLevelDataField(30, 0.97f);
        g[4108] = 10.0f;
        local_2 = sub_08C36(40.0f);
        break;
    case 5:
        local_2 = sub_08C36(30.0f);
        break;
    case 6:
        local_2 = sub_08C36(30.0f);
        break;
    case 7:
        local_2 = sub_08C36(5.0f);
        break;
    }
    sub_08A64(local_2);
    end;
}

event_38(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1009;
    g[4103] = 0;
    g[4104] = 1031;
    g[4105] = 0;
    g[4106] = 1027;
    g[4107] = 1005;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08C36(180.0f);
        break;
    case 1:
        local_2 = sub_08C36(30.0f);
        break;
    case 2:
        local_2 = sub_08C36(180.0f);
        break;
    case 3:
        g[4108] = 0;
        local_2 = sub_08C36(180.0f);
        break;
    case 4:
        DispatchLevelDataField(30, 0.99f);
        local_2 = sub_08C36(10.0f);
        break;
    case 5:
        g[4108] = 5.0f;
        local_2 = sub_08C36(30.0f);
        break;
    case 6:
        if (!sub_08F79()) {
            local_2 = sub_08C36(30.0f);
        }
        break;
    case 7:
        if (!sub_08F79()) {
            local_2 = sub_08C36(30.0f);
        }
        break;
    }
    sub_08A64(local_2);
    end;
}

event_39(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1004;
    g[4103] = 1031;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 1005;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 10.0f;
        local_2 = sub_08C36(40.0f);
        break;
    case 1:
        local_2 = sub_08C36(60.0f);
        break;
    case 2:
        local_2 = sub_08C36(30.0f);
        break;
    case 3:
        local_2 = sub_08C36(30.0f);
        break;
    case 4:
        local_2 = sub_08C36(30.0f);
        break;
    case 5:
        if (!sub_08F79()) {
            local_2 = sub_08C36(30.0f);
        }
        break;
    case 6:
        if (!sub_08F79()) {
            local_2 = sub_08C36(30.0f);
        }
        break;
    case 7:
        if (!sub_08F79()) {
            local_2 = sub_08C36(30.0f);
        }
        break;
    }
    sub_08A64(local_2);
    end;
}

event_40(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.9f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.09f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1004;
    g[4103] = 1029;
    g[4104] = 1000;
    g[4105] = 0;
    g[4106] = 1027;
    g[4107] = 1005;
    g[4108] = 14.0f;
    sub_089FE();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_08C36(40.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_08C36(30.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_08EAD(30.0f);
        break;
    case 3:
        g[4108] = 0;
        local_2 = sub_08C36(30.0f);
        break;
    case 4:
        if (!sub_08F79()) {
            local_2 = sub_08C36(15.0f);
        }
        break;
    case 5:
        if (!sub_08F79()) {
            local_2 = sub_08C36(15.0f);
        }
        break;
    case 6:
        if (!sub_08F79()) {
            local_2 = sub_08EAD(15.0f);
        }
        break;
    case 7:
        if (!sub_08F79()) {
            local_2 = sub_08EAD(180.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08A64(local_2);
    end;
}

event_41(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1200;
    g[4103] = 1000;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1027;
    g[4107] = 1005;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08C36(180.0f);
        break;
    case 1:
        local_2 = sub_08C36(180.0f);
        break;
    case 2:
        local_2 = sub_08C36(180.0f);
        break;
    case 3:
        if (!sub_08F79()) {
            local_2 = sub_08EAD(20.0f);
        }
        break;
    case 4:
        if (!sub_08F79()) {
            local_2 = sub_08EAD(10.0f);
        }
        break;
    case 5:
        if (!sub_08F79()) {
            local_2 = sub_08EAD(10.0f);
        }
        break;
    case 6:
        if (!sub_08F79()) {
            local_2 = sub_08EAD(10.0f);
        }
        break;
    case 7:
        if (!sub_08F79()) {
            local_2 = sub_08EAD(180.0f);
        }
        break;
    }
    sub_08A64(local_2);
    end;
}

event_42(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1004;
    g[4103] = 1000;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1005;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 10.0f;
        local_2 = sub_08C36(160.0f);
        break;
    case 1:
        local_2 = sub_08D2E(30.0f);
        break;
    case 2:
        local_2 = sub_08C36(30.0f);
        break;
    case 3:
        if (!sub_08F79()) {
            local_2 = sub_08C36(30.0f);
        }
        break;
    case 4:
        if (!sub_08F79()) {
            local_2 = sub_08C36(30.0f);
        }
        break;
    case 5:
        if (!sub_08F79()) {
            local_2 = sub_08C36(30.0f);
        }
        break;
    case 6:
        if (!sub_08F79()) {
            local_2 = sub_08C36(30.0f);
        }
        break;
    case 7:
        if (!sub_08F79()) {
            local_2 = sub_08C36(30.0f);
        }
        break;
    }
    sub_08A64(local_2);
    end;
}

event_43(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1011;
    g[4103] = 1031;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1027;
    g[4107] = 0;
    g[4108] = 0;
    sub_089FE();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 4 + 16);
        local_2 = sub_08C36(90.0f);
        break;
    case 1:
        if (!sub_08F79()) {
            local_2 = sub_08C36(90.0f);
        }
        break;
    case 2:
        if (!sub_08F79()) {
            local_2 = sub_08C36(90.0f);
        }
        break;
    case 3:
        if (!sub_08F79()) {
            local_2 = sub_08C36(20.0f);
        }
        break;
    case 4:
        if (!sub_08F79()) {
            local_2 = sub_08C36(15.0f);
        }
        break;
    case 5:
        if (!sub_08F79()) {
            local_2 = sub_08C36(15.0f);
        }
        break;
    case 6:
        if (!sub_08F79()) {
            local_2 = sub_08EAD(15.0f);
        }
        break;
    case 7:
        if (!sub_08F79()) {
            local_2 = sub_08EAD(15.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08A64(local_2);
    end;
}

event_44(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1004;
    g[4103] = 0;
    g[4104] = 1031;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 1020;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08C36(90.0f);
        break;
    case 1:
        local_2 = sub_08C36(60.0f);
        break;
    case 2:
        local_2 = sub_08C36(60.0f);
        break;
    case 3:
        local_2 = sub_08C36(30.0f);
        break;
    case 4:
        local_2 = sub_08C36(45.0f);
        break;
    case 5:
        local_2 = sub_08C36(30.0f);
        break;
    case 6:
        local_2 = sub_08C36(30.0f);
        break;
    case 7:
        if (!sub_08F79()) {
            local_2 = sub_08C36(30.0f);
        }
        break;
    }
    sub_08A64(local_2);
    end;
}

event_45(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.99f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1007;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1029;
    g[4107] = 1028;
    g[4108] = 0;
    sub_089FE();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_08C36(30.0f);
        break;
    case 1:
        g[4108] = 14.0f;
        local_2 = sub_08C36(30.0f);
        break;
    case 2:
        g[4108] = 14.0f;
        local_2 = sub_08C36(30.0f);
        break;
    case 3:
        g[4108] = 14.0f;
        local_2 = sub_08C36(30.0f);
        break;
    case 4:
        if (!sub_08F79()) {
            local_2 = sub_08C36(15.0f);
        }
        break;
    case 5:
        if (!sub_08F79()) {
            local_2 = sub_08C36(15.0f);
        }
        break;
    case 6:
        if (!sub_08F79()) {
            local_2 = sub_08EAD(15.0f);
        }
        break;
    case 7:
        if (!sub_08F79()) {
            local_2 = sub_08EAD(180.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08A64(local_2);
    end;
}

event_46(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1031;
    g[4103] = 1029;
    g[4104] = 1028;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 1200;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        DispatchLevelDataField(30, 0.98f);
        g[4108] = 15.0f;
        local_2 = sub_08C36(45.0f);
        break;
    case 1:
        DispatchLevelDataField(30, 0.99f);
        local_2 = sub_08C36(45.0f);
        break;
    case 2:
        local_2 = sub_08C36(45.0f);
        break;
    case 3:
        if (!sub_08F79()) {
            local_2 = sub_08C36(30.0f);
        }
        break;
    case 4:
        if (!sub_08F79()) {
            local_2 = sub_08C36(30.0f);
        }
        break;
    case 5:
        if (!sub_08F79()) {
            local_2 = sub_08C36(30.0f);
        }
        break;
    case 6:
        if (!sub_08F79()) {
            local_2 = sub_08C36(30.0f);
        }
        break;
    case 7:
        if (!sub_08F79()) {
            local_2 = sub_08C36(20.0f);
        }
        break;
    }
    sub_08A64(local_2);
    end;
}

event_47(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1027;
    g[4103] = 1029;
    g[4104] = 1200;
    g[4105] = 0;
    g[4106] = 1005;
    g[4107] = 1000;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08C36(180.0f);
        break;
    case 1:
        local_2 = sub_08C36(20.0f);
        break;
    case 2:
        local_2 = sub_08C36(20.0f);
        break;
    case 3:
        if (!sub_08F79()) {
            local_2 = sub_08EAD(20.0f);
        }
        break;
    case 4:
        if (!sub_08F79()) {
            local_2 = sub_08EAD(10.0f);
        }
        break;
    case 5:
        if (!sub_08F79()) {
            local_2 = sub_08EAD(10.0f);
        }
        break;
    case 6:
        if (!sub_08F79()) {
            local_2 = sub_08EAD(10.0f);
        }
        break;
    case 7:
        if (!sub_08F79()) {
            local_2 = sub_08EAD(10.0f);
        }
        break;
    }
    sub_08A64(local_2);
    end;
}

event_48(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1004;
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
        g[4108] = 5.0f;
        local_2 = sub_08C36(20.0f);
        break;
    case 1:
        local_2 = sub_08D2E(30.0f);
        break;
    case 2:
        if (!sub_08F79()) {
            local_2 = sub_08C36(30.0f);
        }
        break;
    case 3:
        if (!sub_08F79()) {
            local_2 = sub_08C36(30.0f);
        }
        break;
    case 4:
        if (!sub_08F79()) {
            local_2 = sub_08C36(30.0f);
        }
        break;
    case 5:
        if (!sub_08F79()) {
            local_2 = sub_08C36(30.0f);
        }
        break;
    case 6:
        if (!sub_08F79()) {
            local_2 = sub_08C36(30.0f);
        }
        break;
    case 7:
        if (!sub_08F79()) {
            local_2 = sub_08C36(30.0f);
        }
        break;
    }
    sub_08A64(local_2);
    end;
}

event_49(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.94f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.05f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 1000;
    g[4104] = 1028;
    g[4105] = 0;
    g[4106] = 1027;
    g[4107] = 0;
    g[4108] = 0;
    sub_089FE();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_08C36(90.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_08C36(60.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_08C36(4.0f);
        break;
    case 3:
        if (!sub_08F79()) {
            local_2 = sub_08C36(15.0f);
        }
        break;
    case 4:
        if (!sub_08F79()) {
            local_2 = sub_08C36(15.0f);
        }
        break;
    case 5:
        if (!sub_08F79()) {
            local_2 = sub_08C36(15.0f);
        }
        break;
    case 6:
        if (!sub_08F79()) {
            local_2 = sub_08C36(15.0f);
        }
        break;
    case 7:
        if (!sub_08F79()) {
            local_2 = sub_08C36(15.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08A64(local_2);
    end;
}

event_50(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1028;
    g[4107] = 1027;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08C36(1.0f);
        break;
    case 1:
        local_2 = sub_08C36(20.0f);
        break;
    case 2:
        local_2 = sub_08C36(20.0f);
        break;
    case 3:
        if (!sub_08F79()) {
            local_2 = sub_08EAD(20.0f);
        }
        break;
    case 4:
        if (!sub_08F79()) {
            local_2 = sub_08EAD(10.0f);
        }
        break;
    case 5:
        if (!sub_08F79()) {
            local_2 = sub_08EAD(10.0f);
        }
        break;
    case 6:
        if (!sub_08F79()) {
            local_2 = sub_08EAD(10.0f);
        }
        break;
    case 7:
        if (!sub_08F79()) {
            local_2 = sub_08EAD(180.0f);
        }
        break;
    }
    sub_08A64(local_2);
    end;
}

event_51(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1031;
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
        g[4108] = 11.0f;
        local_2 = sub_08C36(40.0f);
        break;
    case 1:
        local_2 = sub_08D2E(30.0f);
        break;
    case 2:
        local_2 = sub_08C36(30.0f);
        break;
    case 3:
        local_2 = sub_08C36(30.0f);
        break;
    case 4:
        local_2 = sub_08C36(5.0f);
        break;
    case 5:
        local_2 = sub_08C36(5.0f);
        break;
    case 6:
        local_2 = sub_08C36(30.0f);
        break;
    case 7:
        if (!sub_08F79()) {
            local_2 = sub_08C36(30.0f);
        }
        break;
    }
    sub_08A64(local_2);
    end;
}

sub_0B789() {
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
                    local_5 = 39227;
                    break;
                case 1:
                    local_5 = 39227;
                    break;
                case 2:
                    local_5 = 40317;
                    break;
                case 3:
                    local_5 = 39227;
                    break;
                case 4:
                    local_5 = 40317;
                    break;
                case 5:
                    local_5 = 40317;
                    break;
                case 6:
                    local_5 = 39227;
                    break;
                case 7:
                    local_5 = 39965;
                    break;
                case 8:
                    local_5 = 40317;
                    break;
                case 9:
                    local_5 = 39227;
                    break;
                case 10:
                    local_5 = 40317;
                    break;
                case 11:
                    local_5 = 40317;
                    break;
                case 12:
                    local_5 = 39965;
                    break;
                case 13:
                    local_5 = 40317;
                    break;
                case 14:
                    local_5 = 39227;
                    break;
                case 15:
                    local_5 = 39227;
                    break;
                case 16:
                    local_5 = 39965;
                    break;
                case 17:
                    local_5 = 39965;
                    break;
                case 18:
                    local_5 = 39965;
                    break;
                case 19:
                    local_5 = 39227;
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
                    local_5 = 41807;
                    break;
                case 1:
                    local_5 = 41807;
                    break;
                case 2:
                    local_5 = 40669;
                    break;
                case 3:
                    local_5 = 40669;
                    break;
                case 4:
                    local_5 = 44932;
                    break;
                case 5:
                    local_5 = 41807;
                    break;
                case 6:
                    local_5 = 42161;
                    break;
                case 7:
                    local_5 = 42494;
                    break;
                case 8:
                    local_5 = 41807;
                    break;
                case 9:
                    local_5 = 41807;
                    break;
                case 10:
                    local_5 = 40669;
                    break;
                case 11:
                    local_5 = 40669;
                    break;
                case 12:
                    local_5 = 42161;
                    break;
                case 13:
                    local_5 = 42161;
                    break;
                case 14:
                    local_5 = 40669;
                    break;
                case 15:
                    local_5 = 41807;
                    break;
                case 16:
                    local_5 = 41807;
                    break;
                case 17:
                    local_5 = 42161;
                    break;
                case 18:
                    local_5 = 41807;
                    break;
                case 19:
                    local_5 = 42161;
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
                    local_5 = 39613;
                    break;
                case 1:
                    local_5 = 43523;
                    break;
                case 2:
                    local_5 = 40669;
                    break;
                case 3:
                    local_5 = 42818;
                    break;
                case 4:
                    local_5 = 39613;
                    break;
                case 5:
                    local_5 = 42818;
                    break;
                case 6:
                    local_5 = 39613;
                    break;
                case 7:
                    local_5 = 40669;
                    break;
                case 8:
                    local_5 = 40669;
                    break;
                case 9:
                    local_5 = 42818;
                    break;
                case 10:
                    local_5 = 39613;
                    break;
                case 11:
                    local_5 = 40669;
                    break;
                case 12:
                    local_5 = 40669;
                    break;
                case 13:
                    local_5 = 39613;
                    break;
                case 14:
                    local_5 = 42818;
                    break;
                case 15:
                    local_5 = 39613;
                    break;
                case 16:
                    local_5 = 42818;
                    break;
                case 17:
                    local_5 = 40669;
                    break;
                case 18:
                    local_5 = 39613;
                    break;
                case 19:
                    local_5 = 40669;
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
                    local_5 = 39613;
                    break;
                case 1:
                    local_5 = 44254;
                    break;
                case 2:
                    local_5 = 40669;
                    break;
                case 3:
                    local_5 = 40669;
                    break;
                case 4:
                    local_5 = 39613;
                    break;
                case 5:
                    local_5 = 44254;
                    break;
                case 6:
                    local_5 = 39613;
                    break;
                case 7:
                    local_5 = 40669;
                    break;
                case 8:
                    local_5 = 41007;
                    break;
                case 9:
                    local_5 = 39613;
                    break;
                case 10:
                    local_5 = 40669;
                    break;
                case 11:
                    local_5 = 41007;
                    break;
                case 12:
                    local_5 = 44254;
                    break;
                case 13:
                    local_5 = 44254;
                    break;
                case 14:
                    local_5 = 39613;
                    break;
                case 15:
                    local_5 = 40669;
                    break;
                case 16:
                    local_5 = 39613;
                    break;
                case 17:
                    local_5 = 41007;
                    break;
                case 18:
                    local_5 = 44254;
                    break;
                case 19:
                    local_5 = 40669;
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
                    local_5 = 44932;
                    break;
                case 1:
                    local_5 = 44932;
                    break;
                case 2:
                    local_5 = 45625;
                    break;
                case 3:
                    local_5 = 44932;
                    break;
                case 4:
                    local_5 = 45292;
                    break;
                case 5:
                    local_5 = 45625;
                    break;
                case 6:
                    local_5 = 44932;
                    break;
                case 7:
                    local_5 = 45625;
                    break;
                case 8:
                    local_5 = 45292;
                    break;
                case 9:
                    local_5 = 45625;
                    break;
                case 10:
                    local_5 = 44932;
                    break;
                case 11:
                    local_5 = 45625;
                    break;
                case 12:
                    local_5 = 45292;
                    break;
                case 13:
                    local_5 = 45292;
                    break;
                case 14:
                    local_5 = 45292;
                    break;
                case 15:
                    local_5 = 45625;
                    break;
                case 16:
                    local_5 = 44932;
                    break;
                case 17:
                    local_5 = 45292;
                    break;
                case 18:
                    local_5 = 44932;
                    break;
                case 19:
                    local_5 = 45292;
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
                    local_5 = 39613;
                    break;
                case 1:
                    local_5 = 39613;
                    break;
                case 2:
                    local_5 = 46675;
                    break;
                case 3:
                    local_5 = 46675;
                    break;
                case 4:
                    local_5 = 46343;
                    break;
                case 5:
                    local_5 = 45970;
                    break;
                case 6:
                    local_5 = 39613;
                    break;
                case 7:
                    local_5 = 46675;
                    break;
                case 8:
                    local_5 = 46675;
                    break;
                case 9:
                    local_5 = 45970;
                    break;
                case 10:
                    local_5 = 39613;
                    break;
                case 11:
                    local_5 = 46675;
                    break;
                case 12:
                    local_5 = 39613;
                    break;
                case 13:
                    local_5 = 46343;
                    break;
                case 14:
                    local_5 = 39613;
                    break;
                case 15:
                    local_5 = 45970;
                    break;
                case 16:
                    local_5 = 46675;
                    break;
                case 17:
                    local_5 = 46343;
                    break;
                case 18:
                    local_5 = 39613;
                    break;
                case 19:
                    local_5 = 46343;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    }
    return;
}
