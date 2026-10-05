// city4.db: 52 events, 40 subroutines (tools/kerovm_decompile.py)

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

sub_0140F(arg0, arg1, arg2, arg3, arg4) {
    ForwardFiveLookupsTwoFloats1(arg0, arg1, 0.3f, arg2, arg3, arg4, 0.3f);
    return;
}

sub_016E0(arg0, arg1, arg2, arg3, arg4, arg5) {
    StartSceneViewDuel(arg0, arg1, arg2, arg3, arg4, 0, arg5, 1);
    return;
}

sub_01B94(arg0) {
    var local_2;
    local_2 = GetLevelDataValue(8, 0);
    if (local_2 == 0 || local_2 == 1) {
        if (arg0 < 15) {
            SetGimmickSeenBits(9, 1 << arg0);
        } else if (arg0 >= 15) {
            arg0 = arg0 - 5;
            SetGimmickSeenBits(0, 1 << arg0);
        }
        if (GetGimmickSeenBits(9) == 32767 && GetGimmickSeenBits(0) & 1 << 15 && GetGimmickSeenBits(0) & 1 << 14 && GetGimmickSeenBits(0) & 1 << 13 && GetGimmickSeenBits(0) & 1 << 12 && GetGimmickSeenBits(0) & 1 << 11 && GetGimmickSeenBits(0) & 1 << 10) {
            UnlockBottleCap(38);
        }
    }
    return;
}

sub_01ECD(arg0, arg1) {
    var local_2, local_3;
    local_2 = UpdateLevelTallySoundAndCounter(1, arg1);
    local_3 = ForwardSpawnParams3(0, 2, 0, local_2, arg0);
    ForwardSpawnParams6(local_3, 1, 3.0f, 0);
    AddToLevelTally(local_2);
    return;
}

sub_01F62(arg0, arg1) {
    var local_2, local_3, local_4;
    local_4 = GetLevelDataValue(5, 0);
    local_2 = UpdateLevelTallySoundAndCounter(5, arg1);
    local_3 = ForwardSpawnParams3(0, 2, 0, local_2, local_4);
    ForwardSpawnParams6(local_3, 1, 3.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_3, 0, 0.5f, 0);
    AddToLevelTally(local_2);
    return;
}

sub_02416(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = GetLevelDataValue(5, 0);
    local_3 = UpdateLevelTallySoundAndCounter(43, arg1);
    local_4 = ForwardSpawnParams3(0, 2, 0, local_3, local_2);
    ForwardSpawnParams6(local_4, 1, 3.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_4, 0, 1.0f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_024C8(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = GetLevelDataValue(5, 0);
    local_3 = UpdateLevelTallySoundAndCounter(41, arg1);
    local_4 = ForwardSpawnParams3(0, 2, 0, local_3, local_2);
    ForwardSpawnParams6(local_4, 1, 2.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_4, 0, 0.5f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_0262C(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = GetLevelDataValue(5, 0);
    local_3 = UpdateLevelTallySoundAndCounter(7, arg1);
    local_4 = ForwardSpawnParams3(0, 2, 0, local_3, local_2);
    ForwardSpawnParams6(local_4, 1, 1.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_4, 0, 1.0f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_02737(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = GetLevelDataValue(5, 0);
    local_3 = UpdateLevelTallySoundAndCounter(38, arg1);
    local_4 = ForwardSpawnParams3(0, 2, 0, local_3, local_2);
    ForwardSpawnParams6(local_4, 1, 3.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_4, 0, 1.0f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_02790(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = GetLevelDataValue(5, 0);
    local_3 = UpdateLevelTallySoundAndCounter(22, arg1);
    local_4 = ForwardSpawnParams3(0, 2, 0, local_3, local_2);
    ForwardSpawnParams6(local_4, 1, 3.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_4, 0, 1.0f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_02B12(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = GetLevelDataValue(5, 0);
    local_3 = UpdateLevelTallySoundAndCounter(47, arg1);
    local_4 = ForwardSpawnParams3(0, 2, 0, local_3, local_2);
    ForwardSpawnParams6(local_4, 1, 1.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_4, 0, 0.5f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_02BDD(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = GetLevelDataValue(5, 0);
    local_3 = UpdateLevelTallySoundAndCounter(24, arg1);
    local_4 = ForwardSpawnParams3(0, 2, 0, local_3, local_2);
    ForwardSpawnParams6(local_4, 1, 3.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_4, 0, 1.0f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_02C8F(arg0) {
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
            sub_054F8();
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

sub_03046() {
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

sub_05392() {
    var local_2, local_3, local_4, local_5;
    local_2 = GetLevelDataValue(10, 0);
    local_3 = GetLevelDataValue(4, 0);
    local_4 = GetLevelDataValue(17, 0);
    local_5 = GetLevelDataValue(18, 0);
    switch (local_2) {
    case 1:
        SetVec3FieldViaIndirectPtr0x38(local_3, 25.92f, 4.0f, 12.71f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 25.92f, 4.0f, 12.71f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 25.92f, 4.0f, 12.71f);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 77.5f, 7.0f, 33.0f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 77.5f, 7.0f, 33.0f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 77.5f, 7.0f, 33.0f);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 17.33f, 10.0f, 60.7f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 17.33f, 10.0f, 60.7f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 17.33f, 10.0f, 60.7f);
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

sub_054F8() {
    var local_2, local_3, local_4, local_5, local_6, local_7, local_8, local_9, local_10, local_11, local_12, local_13, local_14, local_15, local_16;
    sub_05392();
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
        ForwardAxisAngleToSceneRotation(-0.426f, -0.904f, 0.005f, 0.546f);
        SetVecXYZ(24.14f, 4.85f, 9.79f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 24.14f, 4.85f, 9.79f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 24.14f, 4.85f, 9.79f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 24.14f, 4.85f, 9.79f);
        }
        break;
    case 2:
        ForwardAxisAngleToSceneRotation(-0.102f, 0.985f, -0.133f, 1.577f);
        SetVecXYZ(80.89f, 7.92f, 32.93f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 80.89f, 7.92f, 32.93f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 80.89f, 7.92f, 32.93f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 80.89f, 7.92f, 32.93f);
        }
        break;
    case 3:
        ForwardAxisAngleToSceneRotation(0.082f, 0.99f, -0.112f, 3.931f);
        SetVecXYZ(15.24f, 10.85f, 62.72f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 15.24f, 10.85f, 62.72f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 15.24f, 10.85f, 62.72f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 15.24f, 10.85f, 62.72f);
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
            ForwardThreeValuesWithSelf(15613, local_7, local_6);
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
    sub_02C8F(arg0);
    end;
}

event_1(arg0, arg1) {
    var local_2, local_3;
    local_2 = ForwardCurrentPlayerIndex();
    switch (arg0) {
    case 0:
        break;
    case 1:
        sub_024C8(0, 0);
        local_3 = GetLevelDataValue(7, 0);
        if (local_3 == 7 || local_3 == 10 || local_3 == 14) {
            SetSlotByteField0x70(2);
        } else if (local_3 == 1 || local_3 == 9 || local_3 == 11 || local_3 == 12) {
            SetSlotByteField0x70(3);
        } else {
            SetSlotByteField0x70(4);
        }
        break;
    case 2:
        sub_02416(0, 0);
        if (GetSlotByteField0x84(local_2) != 7 || local_3 != 11 || local_3 != 12) {
            SetSlotByteField0x70(4);
        }
        break;
    case 3:
        sub_0262C(0, 0);
        break;
    case 9:
        sub_02B12(0, 0);
        break;
    }
    end;
}

event_2(arg0, arg1) {
    var local_2;
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ForwardActorPoolValue(1);
        SetGameContextByte0x2F0(4);
        local_2 = GetLevelDataValue(5, 0);
        ForwardActorVecAndFloatToField0x300Group(local_2, 0);
        SetScenePositionFromRotatedOffset(local_2, 0, 4.0f, 7.0f);
        ForwardActorPair();
        break;
    case 2:
        break;
    case 3:
        sub_02790(arg0, 0);
        SetGameContextByte0x2F0(1);
        break;
    case 4:
        ForwardActorPoolValue(0);
        ForwardActorPair();
        break;
    }
    end;
}

event_3(arg0, arg1) {
    var local_3, local_4;
    local_3 = ForwardCurrentPlayerIndex();
    switch (arg1) {
    case 1:
        break;
    case 2:
        ForwardParams3_1(GetActor(64), GetLevelDataValue(5, 0), 1.0f);
        local_4 = GetLevelDataValue(7, 0);
        if (local_4 == 7) {
            SetSlotByteField0x70(0);
        } else if (local_4 == 9 || local_4 == 11 || local_4 == 12) {
            SetSlotByteField0x70(1);
        } else if (GetSlotByteField0x84(local_3) != 7) {
            SetSlotByteField0x70(5);
        }
        SetActorFlagsAndField0x18(90);
        break;
    case 3:
        break;
    case 4:
        sub_01F62(arg0, 0);
        break;
    case 5:
        sub_01F62(arg0, 1);
        break;
    case 6:
        break;
    }
    end;
}

event_4(arg0, arg1) {
    AddToLevelTally(arg1);
    end;
}

event_5(arg0, arg1) {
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
        sub_02737(arg0, 0);
        SetActorFlagsAndField0x18(15);
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(363));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(364));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(365));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(366));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(367));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(368));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(369));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(370));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(560));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(561));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(562));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(563));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(564));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(565));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(566));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(567));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(568));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(569));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(570));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(571));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(572));
        SetActorFlagsAndField0x18(30);
        break;
    case 6:
        sub_02737(arg0, 1);
        SetActorFlagsAndField0x18(15);
        SetBitFlagOnIndirectPtr1(GetActor(363), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(364), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(365), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(366), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(367), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(368), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(369), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(370), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(560), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(561), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(562), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(563), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(564), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(565), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(566), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(567), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(568), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(569), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(570), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(571), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(572), 64 | 0x20000000);
        SetActorFlagsAndField0x18(30);
        break;
    }
    end;
}

event_6(arg0, arg1) {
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
            sub_01ECD(arg0, 0);
        } else if (local_2 == 1) {
            SetSlotByteField0x70(1);
            sub_01ECD(arg0, 1);
            sub_0121C(arg0);
        } else if (local_2 == 2) {
            SetSlotByteField0x70(7);
            sub_0121C(arg0);
            sub_01ECD(arg0, 2);
        }
        SetActorFlagsAndField0x18(10);
        HandOverSceneView(arg0, 0, 1);
        ForwardActorPair();
        break;
    }
    end;
}

event_7(arg0, arg1) {
    var local_4, local_5, local_6, local_7, local_8, local_9, local_10, local_11, local_12;
    local_6 = ForwardCurrentPlayerIndex();
    local_5 = GetLevelDataValue(5, 0);
    local_7 = ForwardActorField0x1ABits(arg0);
    switch (arg1) {
    case 1:
        if (local_7 == 410) {
            local_8 = 576;
            local_10 = 320.0f;
            local_11 = 330.0f;
            local_12 = 5.5f;
        } else if (local_7 == 411) {
            local_8 = 577;
            local_10 = 310.0f;
            local_11 = 330.0f;
            local_12 = 7.0f;
        } else if (local_7 == 412) {
            local_8 = 578;
            local_10 = 90.0f;
            local_11 = 323.0f;
            local_12 = 6.0f;
        } else if (local_7 == 413) {
            local_8 = 579;
            local_10 = 45.0f;
            local_11 = 330.0f;
            local_12 = 6.0f;
        } else if (local_7 == 414) {
            local_8 = 580;
            local_10 = 150.0f;
            local_11 = 330.0f;
            local_12 = 6.0f;
        }
        SetBitFlagOnIndirectPtr1(GetActor(local_8), 0x20000000);
        StartSceneView(arg0, 1, 0);
        ForwardActorVecAndFloatToField0x300Group(arg0, 0);
        PlaceFollowViewEye(local_10, local_11, local_12);
        SetGameContextByte0x2F0(4);
        ForwardActorPair();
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
        SetActorFlagsAndField0x18(16);
        StopTimingCountdown(0);
        local_4 = GetTimingPressError(0);
        if (GetSlotByteField0x84(local_6) == 15 || GetSlotByteField0x84(local_6) == 7) {
            sub_02BDD(arg0, 5);
        } else if (local_4 == 0) {
            sub_02BDD(arg0, 5);
        } else if (local_4 < 2) {
            sub_02BDD(arg0, 4);
        } else if (local_4 < 10) {
            sub_02BDD(arg0, 3);
        } else if (local_4 < 20) {
            sub_02BDD(arg0, 2);
            if (GetSlotByteField0x84(local_6) != 7) {
                SetSlotByteField0x70(5);
            }
        } else if (local_4 < 30) {
            sub_02BDD(arg0, 1);
            if (GetSlotByteField0x84(local_6) != 7) {
                SetSlotByteField0x70(5);
            }
        } else {
            sub_02BDD(arg0, 0);
            if (GetSlotByteField0x84(local_6) != 7) {
                SetSlotByteField0x70(6);
            }
        }
        if (local_7 == 410) {
            local_9 = 555;
            sub_01B94(16);
        } else if (local_7 == 411) {
            local_9 = 556;
            sub_01B94(17);
        } else if (local_7 == 412) {
            local_9 = 557;
            sub_01B94(18);
        } else if (local_7 == 413) {
            local_9 = 558;
            sub_01B94(19);
        } else if (local_7 == 414) {
            local_9 = 559;
            sub_01B94(20);
        }
        ClearBitFlagOnIndirectPtr1(GetActor(local_9), 64 | 0x20000000);
        HandOverSceneView(arg0, 0, 1);
        ForwardActorPair();
        break;
    }
    end;
}

event_8(arg0, arg1) {
    TryPickUpItem(GetActor(248), GetLevelDataValue(5, 0));
    end;
}

event_9(arg0, arg1) {
    TryPickUpItem(GetActor(249), GetLevelDataValue(5, 0));
    end;
}

event_10(arg0, arg1) {
    TryPickUpItem(GetActor(250), GetLevelDataValue(5, 0));
    end;
}

event_11(arg0, arg1) {
    TryPickUpItem(GetActor(251), GetLevelDataValue(5, 0));
    end;
}

event_12(arg0, arg1) {
    TryPickUpItem(GetActor(252), GetLevelDataValue(5, 0));
    end;
}

event_13(arg0, arg1) {
    TryPickUpItem(GetActor(253), GetLevelDataValue(5, 0));
    end;
}

event_14(arg0, arg1) {
    TryPickUpItem(GetActor(254), GetLevelDataValue(5, 0));
    end;
}

event_15(arg0, arg1) {
    TryPickUpItem(GetActor(372), GetLevelDataValue(5, 0));
    end;
}

event_16(arg0, arg1) {
    TryPickUpItem(GetActor(397), GetLevelDataValue(5, 0));
    end;
}

event_17(arg0, arg1) {
    TryPickUpItem(GetActor(398), GetLevelDataValue(5, 0));
    end;
}

event_18(arg0, arg1) {
    TryPickUpItem(GetActor(399), GetLevelDataValue(5, 0));
    end;
}

event_19(arg0, arg1) {
    TryPickUpItem(GetActor(400), GetLevelDataValue(5, 0));
    end;
}

event_20(arg0, arg1) {
    TryPickUpItem(GetActor(401), GetLevelDataValue(5, 0));
    end;
}

event_21(arg0, arg1) {
    TryPickUpItem(GetActor(402), GetLevelDataValue(5, 0));
    end;
}

event_22(arg0, arg1) {
    TryPickUpItem(GetActor(403), GetLevelDataValue(5, 0));
    end;
}

event_23(arg0, arg1) {
    TryPickUpItem(GetActor(404), GetLevelDataValue(5, 0));
    end;
}

event_24(arg0, arg1) {
    TryPickUpItem(GetActor(405), GetLevelDataValue(5, 0));
    end;
}

event_25(arg0, arg1) {
    TryPickUpItem(GetActor(406), GetLevelDataValue(5, 0));
    end;
}

event_26(arg0, arg1) {
    TryPickUpItem(GetActor(407), GetLevelDataValue(5, 0));
    end;
}

event_27(arg0, arg1) {
    TryPickUpItem(GetActor(408), GetLevelDataValue(5, 0));
    end;
}

event_28(arg0, arg1) {
    TryPickUpItem(GetActor(409), GetLevelDataValue(5, 0));
    end;
}

event_29(arg0, arg1) {
    var local_4, local_5;
    if (CheckMusicEnabled()) {
        DispatchOneArgByFlag1(11, 1);
    }
    SetLevelDataField0x85F8(68);
    sub_03046();
    SetSkyDomePosition(40.0f, 0, 38.0f);
    sub_0AA2A();
    ForwardFlagsToChain(GetActor(606), GetActor(607));
    sub_07E24();
    SetActorExtraDataField0x1CPacked(GetActor(415), 50);
    SetActorExtraDataField0x1CPacked(GetActor(416), 50);
    SetActorExtraDataField0x1CPacked(GetActor(417), 50);
    SetActorExtraDataField0x1CPacked(GetActor(418), 50);
    SetActorExtraDataField0x1CPacked(GetActor(419), 50);
    SetActorExtraDataField0x1CPacked(GetActor(420), 50);
    SetActorExtraDataField0x1CPacked(GetActor(421), 10);
    SetActorExtraDataField0x1CPacked(GetActor(422), 50);
    SetActorExtraDataField0x1CPacked(GetActor(423), 50);
    SetActorExtraDataField0x1CPacked(GetActor(424), 50);
    SetActorExtraDataField0x1CPacked(GetActor(425), 50);
    SetActorExtraDataField0x1CPacked(GetActor(426), 50);
    SetActorExtraDataField0x1CPacked(GetActor(427), 50);
    SetActorExtraDataField0x1CPacked(GetActor(428), 50);
    SetActorExtraDataField0x1CPacked(GetActor(429), 50);
    SetActorExtraDataField0x1CPacked(GetActor(434), 10);
    SetActorExtraDataField0x1CPacked(GetActor(435), 10);
    SetActorExtraDataField0x1CPacked(GetActor(436), 10);
    SetActorExtraDataField0x1CPacked(GetActor(437), 10);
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
    SetActorExtraDataField0x1CPacked(GetActor(452), 50);
    SetActorExtraDataField0x1CPacked(GetActor(453), 50);
    SetActorExtraDataField0x1CPacked(GetActor(454), 50);
    SetActorExtraDataField0x1CPacked(GetActor(455), 50);
    SetActorExtraDataField0x1CPacked(GetActor(456), 50);
    SetActorExtraDataField0x1CPacked(GetActor(457), 50);
    SetActorExtraDataField0x1CPacked(GetActor(458), 50);
    SetActorExtraDataField0x1CPacked(GetActor(459), 50);
    SetActorExtraDataField0x1CPacked(GetActor(460), 50);
    SetActorExtraDataField0x1CPacked(GetActor(461), 50);
    SetActorExtraDataField0x1CPacked(GetActor(462), 10);
    SetActorExtraDataField0x1CPacked(GetActor(463), 10);
    SetActorExtraDataField0x1CPacked(GetActor(464), 10);
    SetActorExtraDataField0x1CPacked(GetActor(465), 10);
    SetActorExtraDataField0x1CPacked(GetActor(466), 10);
    SetActorExtraDataField0x1CPacked(GetActor(467), 10);
    SetActorExtraDataField0x1CPacked(GetActor(468), 10);
    SetActorExtraDataField0x1CPacked(GetActor(469), 10);
    SetActorExtraDataField0x1CPacked(GetActor(470), 10);
    SetActorExtraDataField0x1CPacked(GetActor(471), 10);
    SetActorExtraDataField0x1CPacked(GetActor(472), 10);
    SetActorExtraDataField0x1CPacked(GetActor(473), 10);
    SetActorExtraDataField0x1CPacked(GetActor(480), 50);
    SetActorExtraDataField0x1CPacked(GetActor(481), 50);
    SetActorExtraDataField0x1CPacked(GetActor(482), 50);
    SetActorExtraDataField0x1CPacked(GetActor(483), 50);
    SetActorExtraDataField0x1CPacked(GetActor(484), 50);
    SetActorExtraDataField0x1CPacked(GetActor(485), 50);
    SetActorExtraDataField0x1CPacked(GetActor(486), 50);
    SetActorExtraDataField0x1CPacked(GetActor(487), 50);
    SetActorExtraDataField0x1CPacked(GetActor(488), 50);
    SetActorExtraDataField0x1CPacked(GetActor(489), 50);
    SetActorExtraDataField0x1CPacked(GetActor(490), 50);
    SetActorExtraDataField0x1CPacked(GetActor(491), 50);
    SetActorExtraDataField0x1CPacked(GetActor(492), 50);
    SetActorExtraDataField0x1CPacked(GetActor(494), 50);
    SetActorExtraDataField0x1CPacked(GetActor(495), 50);
    SetActorExtraDataField0x1CPacked(GetActor(496), 50);
    SetActorExtraDataField0x1CPacked(GetActor(497), 50);
    SetActorExtraDataField0x1CPacked(GetActor(498), 50);
    SetActorExtraDataField0x1CPacked(GetActor(499), 50);
    SetActorExtraDataField0x1CPacked(GetActor(500), 50);
    SetActorExtraDataField0x1CPacked(GetActor(501), 50);
    SetActorExtraDataField0x1CPacked(GetActor(502), 50);
    SetActorExtraDataField0x1CPacked(GetActor(503), 50);
    SetActorExtraDataField0x1CPacked(GetActor(504), 50);
    SetActorExtraDataField0x1CPacked(GetActor(505), 50);
    SetActorExtraDataField0x1CPacked(GetActor(506), 50);
    SetActorExtraDataField0x1CPacked(GetActor(507), 50);
    SetActorExtraDataField0x1CPacked(GetActor(508), 50);
    SetActorExtraDataField0x1CPacked(GetActor(509), 50);
    SetActorExtraDataField0x1CPacked(GetActor(510), 50);
    SetActorExtraDataField0x1CPacked(GetActor(511), 50);
    SetActorExtraDataField0x1CPacked(GetActor(512), 50);
    SetActorExtraDataField0x1CPacked(GetActor(513), 50);
    SetActorExtraDataField0x1CPacked(GetActor(514), 50);
    SetActorExtraDataField0x1CPacked(GetActor(515), 50);
    SetActorExtraDataField0x1CPacked(GetActor(516), 50);
    SetActorExtraDataField0x1CPacked(GetActor(517), 50);
    SetActorExtraDataField0x1CPacked(GetActor(518), 50);
    SetActorExtraDataField0x1CPacked(GetActor(519), 50);
    SetActorExtraDataField0x1CPacked(GetActor(520), 50);
    SetActorExtraDataField0x1CPacked(GetActor(521), 50);
    SetActorExtraDataField0x1CPacked(GetActor(522), 50);
    SetActorExtraDataField0x1CPacked(GetActor(523), 50);
    SetActorExtraDataField0x1CPacked(GetActor(524), 50);
    SetActorExtraDataField0x1CPacked(GetActor(525), 50);
    SetActorExtraDataField0x1CPacked(GetActor(526), 50);
    SetActorExtraDataField0x1CPacked(GetActor(527), 50);
    SetActorExtraDataField0x1CPacked(GetActor(528), 50);
    SetActorExtraDataField0x1CPacked(GetActor(529), 50);
    SetActorExtraDataField0x1CPacked(GetActor(530), 50);
    SetActorExtraDataField0x1CPacked(GetActor(531), 50);
    SetActorExtraDataField0x1CPacked(GetActor(532), 50);
    SetActorExtraDataField0x1CPacked(GetActor(533), 50);
    SetActorExtraDataField0x1CPacked(GetActor(534), 50);
    SetActorExtraDataField0x1CPacked(GetActor(535), 50);
    SetActorExtraDataField0x1CPacked(GetActor(536), 50);
    SetActorExtraDataField0x1CPacked(GetActor(537), 50);
    SetActorExtraDataField0x1CPacked(GetActor(538), 50);
    SetActorExtraDataField0x1CPacked(GetActor(539), 50);
    SetActorExtraDataField0x1CPacked(GetActor(540), 50);
    SetActorExtraDataField0x1CPacked(GetActor(541), 50);
    SetActorExtraDataField0x1CPacked(GetActor(542), 50);
    SetActorExtraDataField0x1CPacked(GetActor(543), 50);
    SetActorExtraDataField0x1CPacked(GetActor(544), 50);
    SetActorExtraDataField0x1CPacked(GetActor(545), 50);
    SetActorExtraDataField0x1CPacked(GetActor(546), 50);
    SetActorExtraDataField0x1CPacked(GetActor(547), 50);
    SetActorExtraDataField0x1CPacked(GetActor(548), 50);
    SetActorExtraDataField0x1CPacked(GetActor(549), 100);
    SetActorExtraDataField0x1CPacked(GetActor(550), 100);
    SetActorExtraDataField0x1CPacked(GetActor(551), 100);
    SetActorExtraDataField0x1CPacked(GetActor(552), 100);
    SetActorExtraDataField0x1CPacked(GetActor(553), 100);
    SetActorExtraDataField0x1CPacked(GetActor(554), 100);
    SetActorExtraDataField0x1CPacked(GetActor(555), 100);
    SetActorExtraDataField0x1CPacked(GetActor(556), 100);
    SetActorExtraDataField0x1CPacked(GetActor(557), 100);
    SetActorExtraDataField0x1CPacked(GetActor(558), 100);
    SetActorExtraDataField0x1CPacked(GetActor(559), 100);
    SetBitFlagOnIndirectPtr1(GetActor(555), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(556), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(557), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(558), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(559), 64 | 0x20000000);
    SetActorExtraDataField0x1CPacked(GetActor(363), 100);
    SetActorExtraDataField0x1CPacked(GetActor(364), 100);
    SetActorExtraDataField0x1CPacked(GetActor(365), 100);
    SetActorExtraDataField0x1CPacked(GetActor(366), 100);
    SetActorExtraDataField0x1CPacked(GetActor(367), 100);
    SetActorExtraDataField0x1CPacked(GetActor(368), 100);
    SetActorExtraDataField0x1CPacked(GetActor(369), 100);
    SetActorExtraDataField0x1CPacked(GetActor(370), 100);
    SetActorExtraDataField0x1CPacked(GetActor(560), 100);
    SetActorExtraDataField0x1CPacked(GetActor(561), 100);
    SetActorExtraDataField0x1CPacked(GetActor(562), 100);
    SetActorExtraDataField0x1CPacked(GetActor(563), 100);
    SetActorExtraDataField0x1CPacked(GetActor(564), 100);
    SetActorExtraDataField0x1CPacked(GetActor(565), 100);
    SetActorExtraDataField0x1CPacked(GetActor(566), 100);
    SetActorExtraDataField0x1CPacked(GetActor(567), 100);
    SetActorExtraDataField0x1CPacked(GetActor(568), 100);
    SetActorExtraDataField0x1CPacked(GetActor(569), 100);
    SetActorExtraDataField0x1CPacked(GetActor(570), 100);
    SetActorExtraDataField0x1CPacked(GetActor(571), 100);
    SetActorExtraDataField0x1CPacked(GetActor(572), 100);
    SetActorExtraDataBitFlag0x1F(GetActor(363));
    SetActorExtraDataBitFlag0x1F(GetActor(364));
    SetActorExtraDataBitFlag0x1F(GetActor(365));
    SetActorExtraDataBitFlag0x1F(GetActor(366));
    SetActorExtraDataBitFlag0x1F(GetActor(367));
    SetActorExtraDataBitFlag0x1F(GetActor(368));
    SetActorExtraDataBitFlag0x1F(GetActor(369));
    SetActorExtraDataBitFlag0x1F(GetActor(370));
    SetActorExtraDataBitFlag0x1F(GetActor(560));
    SetActorExtraDataBitFlag0x1F(GetActor(561));
    SetActorExtraDataBitFlag0x1F(GetActor(562));
    SetActorExtraDataBitFlag0x1F(GetActor(563));
    SetActorExtraDataBitFlag0x1F(GetActor(564));
    SetActorExtraDataBitFlag0x1F(GetActor(565));
    SetActorExtraDataBitFlag0x1F(GetActor(566));
    SetActorExtraDataBitFlag0x1F(GetActor(567));
    SetActorExtraDataBitFlag0x1F(GetActor(568));
    SetActorExtraDataBitFlag0x1F(GetActor(569));
    SetActorExtraDataBitFlag0x1F(GetActor(570));
    SetActorExtraDataBitFlag0x1F(GetActor(571));
    SetActorExtraDataBitFlag0x1F(GetActor(572));
    SetBitFlagOnIndirectPtr1(GetActor(363), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(364), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(365), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(366), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(367), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(368), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(369), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(370), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(560), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(561), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(562), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(563), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(564), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(565), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(566), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(567), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(568), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(569), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(570), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(571), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(572), 64 | 0x20000000);
    ResetLinkedActorList(GetActor(255), GetActor(256), GetActor(241), GetActor(248));
    InitActorCode37Link(GetActor(241), GetActor(248));
    InitActorCode37Link(GetActor(242), GetActor(249));
    InitActorCode37Link(GetActor(243), GetActor(250));
    InitActorCode37Link(GetActor(244), GetActor(251));
    InitActorCode37Link(GetActor(245), GetActor(252));
    InitActorCode37Link(GetActor(246), GetActor(253));
    InitActorCode37Link(GetActor(247), GetActor(254));
    InitActorCode37Link(GetActor(371), GetActor(372));
    InitActorCode37Link(GetActor(384), GetActor(397));
    InitActorCode37Link(GetActor(385), GetActor(398));
    InitActorCode37Link(GetActor(386), GetActor(399));
    InitActorCode37Link(GetActor(387), GetActor(400));
    InitActorCode37Link(GetActor(388), GetActor(401));
    InitActorCode37Link(GetActor(389), GetActor(402));
    InitActorCode37Link(GetActor(390), GetActor(403));
    InitActorCode37Link(GetActor(391), GetActor(404));
    InitActorCode37Link(GetActor(392), GetActor(405));
    InitActorCode37Link(GetActor(393), GetActor(406));
    InitActorCode37Link(GetActor(394), GetActor(407));
    InitActorCode37Link(GetActor(395), GetActor(408));
    InitActorCode37Link(GetActor(396), GetActor(409));
    sub_0140F(50, 59, 51, 57, 58);
    ForwardThreeLookupsOneFloatClampNegative2(0, 50, 51, 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(60, ForwardFloatAdd(3.0f, 0.05f), 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(61, ForwardFloatAdd(1.5f, 0.05f), 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(62, ForwardFloatAdd(3.0f, 0.05f), 6.2f);
    SetActorField0x17AndExtraDataShortField0x56(63, ForwardFloatAdd(3.0f, 0.05f), 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(257, ForwardFloatAdd(3.0f, 0.05f), 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(258, ForwardFloatAdd(3.0f, 0.05f), 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(259, ForwardFloatAdd(3.0f, 0.05f), 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(260, ForwardFloatAdd(3.0f, 0.05f), 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(261, ForwardFloatAdd(3.0f, 0.05f), 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(373, ForwardFloatAdd(3.0f, 0.05f), 5.0f);
    InitActorLink(GetActor(64), GetActor(65));
    sub_011D4(374);
    sub_011D4(375);
    sub_011D4(376);
    sub_011D4(377);
    sub_011D4(378);
    sub_011D4(379);
    sub_011D4(380);
    sub_011D4(381);
    sub_011D4(382);
    sub_011D4(383);
    sub_011D4(581);
    sub_011D4(582);
    InitBomb(GetActor(410), 3.0f);
    InitBomb(GetActor(411), 3.0f);
    InitBomb(GetActor(412), 3.0f);
    InitBomb(GetActor(413), 3.0f);
    InitBomb(GetActor(414), 3.0f);
    SetActorExtraDataField0x1CPacked(GetActor(573), 100);
    SetActorExtraDataField0x1CPacked(GetActor(574), 100);
    SetActorExtraDataField0x1CPacked(GetActor(575), 100);
    SetBitFlagOnIndirectPtr1(GetActor(573), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(574), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(575), 64 | 0x20000000);
    local_4 = GetLevelDataValue(10, 0);
    local_5 = GetLevelDataValue(9, 0);
    if (local_4 == 1 && local_5 == 2 || local_4 == 2 && local_5 == 1) {
        ClearBitFlagOnIndirectPtr1(GetActor(575), 64 | 0x20000000);
    } else if (local_4 == 1 && local_5 == 3 || local_4 == 3 && local_5 == 1) {
        ClearBitFlagOnIndirectPtr1(GetActor(574), 64 | 0x20000000);
    } else if (local_4 == 2 && local_5 == 3 || local_4 == 3 && local_5 == 2) {
        ClearBitFlagOnIndirectPtr1(GetActor(573), 64 | 0x20000000);
    }
    end;
}

sub_07E24() {
    var local_2, local_3, local_4;
    local_3 = GetActor(66);
    if (local_3) {
        local_4 = AllocRenderSlotEntry(0, 23, -1);
        if (local_4) {
            SetActorSubStateWord0x0(local_4, local_3);
            SetActorSubStateVec2AndClearFlags(local_4, 0, -1.0f);
        }
    }
    local_4 = AllocRenderSlotEntry(0, 24, -1);
    if (local_4) {
        SetActorExtraDataNegatedXYAndWord0x10(local_4, 0, -1.0f, 1);
        local_2 = 0;
        while (local_2 < 173) {
            ForwardActorExtraDataPtrEvent(local_4, GetActor(local_2 + 67));
            local_2 += 2;
        }
    }
    return;
}

sub_07EAD() {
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

sub_07F13(arg0) {
    var local_2, local_3, local_4;
    if (arg0 >= 0) {
        DispatchLevelDataField(24, arg0);
        local_2 = ForwardLevelDataParams3(arg0, 0);
        local_3 = ForwardLevelDataParams3(arg0, 1);
        local_4 = ForwardLevelDataParams3(arg0, 2);
        ForwardVec3(local_2, local_3, local_4);
        sub_0857E();
    } else {
        ForwardVec3FromLevelData();
        DispatchLevelDataField(24, -1);
        sub_08AB6();
    }
    DispatchLevelDataField(20, 0);
    return;
}

sub_07F7E(arg0) {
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

sub_07FD1(arg0) {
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

sub_0809B(arg0) {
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

sub_080E5(arg0) {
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
                if (!(!sub_07F7E(local_7))) {
                    local_6 = DispatchLevelDataField(9, 0);
                    if (local_5 >= local_6 && sub_084AE()) {
                        local_7 = sub_0809B(local_6) + sub_07FD1(local_7);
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

sub_081DD(arg0) {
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
                    if (sub_084AE()) {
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

sub_0835C(arg0) {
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

sub_08428() {
    var local_2, local_3, local_4;
    local_3 = DispatchLevelDataField(18, 0);
    local_4 = DispatchLevelDataField(15, 0);
    if (local_3 > local_4) {
        if (ForwardFloatMul(local_4, 0.5f) > DispatchLevelDataField(12, 0)) {
            sub_08AB6();
            g[4101] = DispatchLevelDataField(12, 0);
            if (ForwardFloatMul(local_4, 0.5f) < g[4101]) {
                if (sub_0857E()) {
                    return 1;
                }
            }
        } else {
            local_2 = sub_0857E();
        }
    } else {
        local_2 = 0;
    }
    return local_2;
}

sub_084AE() {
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
        sub_088EF();
        local_3 = sub_0879A();
    }
    DispatchLevelDataField(4, local_5);
    DispatchLevelDataField(5, local_6);
    local_2 = local_3;
    return local_2;
}

sub_0857E() {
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
        sub_088EF();
        sub_08615();
        sub_089B0();
        CloseEventMessageWidget();
    }
    CloseEventMessageWidget();
    return;
}

sub_08615() {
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
        sub_088C7(g[4101]);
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
            sub_08A40();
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

sub_088C7(arg0) {
    var local_2;
    local_2 = DispatchLevelDataField(0, 0);
    if (fabsf(local_2) >= 0.5f) {
        DispatchLevelDataField(6, local_2);
    }
    return;
}

sub_088EF() {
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

sub_089B0() {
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

sub_08A40() {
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
            goto L08AAA;
        }
        if (local_2 < g[4097]) {
            goto L08AAA;
        }
        local_3 += 1;
    } while (local_3 < 30);
    local_5 = local_6;
L08AAA:
    DispatchLevelDataField(4, local_5);
    return;
}

sub_08AB6() {
    var local_2, local_3, local_4, local_5;
    g[4097] = DispatchLevelDataField(9, 0);
    g[4101] = DispatchLevelDataField(12, 0);
    local_2 = g[4101];
    local_4 = DispatchLevelDataField(1, 0);
    do {
        local_3 = local_2;
        local_5 = local_4;
        local_4 = DispatchLevelDataField(7, -1.0f);
        sub_088C7(local_2);
        DispatchLevelDataField(21, 0);
        local_2 = DispatchLevelDataField(12, 0);
    } while (local_2 > local_3 && local_2 < g[4097]);
    DispatchLevelDataField(4, local_5);
    return;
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
    g[4106] = 1020;
    g[4107] = 1011;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_08428()) {
            local_2 = sub_080E5(10.0f);
        }
        break;
    case 1:
        if (!sub_08428()) {
            local_2 = sub_080E5(10.0f);
        }
        break;
    case 2:
        if (!sub_08428()) {
            local_2 = sub_080E5(10.0f);
        }
        break;
    case 3:
        if (!sub_08428()) {
            local_2 = sub_080E5(10.0f);
        }
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_080E5(10.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(10.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_0835C(10.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_0835C(10.0f);
        }
        break;
    }
    sub_07F13(1 | HI);
    end;
}

event_31(arg0, arg1) {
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
        if (!sub_08428()) {
            local_2 = sub_080E5(10.0f);
        }
        break;
    case 1:
        if (!sub_08428()) {
            local_2 = sub_080E5(10.0f);
        }
        break;
    case 2:
        if (!sub_08428()) {
            local_2 = sub_080E5(10.0f);
        }
        break;
    case 3:
        if (!sub_08428()) {
            local_2 = sub_080E5(10.0f);
        }
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_080E5(10.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(10.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_0835C(10.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_0835C(10.0f);
        }
        break;
    }
    sub_07F13(1 | HI);
    end;
}

event_32(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1019;
    g[4103] = 1031;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1029;
    g[4107] = 1028;
    g[4108] = 0;
    sub_07EAD();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_080E5(45.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_080E5(30.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_080E5(20.0f);
        break;
    case 3:
        if (!sub_08428()) {
            local_2 = sub_080E5(20.0f);
        }
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_080E5(15.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(15.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_0835C(15.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_0835C(15.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_07F13(local_2);
    end;
}

event_33(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 0;
    g[4104] = 1031;
    g[4105] = 0;
    g[4106] = 0;
    g[4107] = 0;
    g[4108] = 14.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_081DD(90.0f);
        break;
    case 1:
        if (!sub_08428()) {
            local_2 = sub_080E5(90.0f);
        }
        break;
    case 2:
        if (!sub_08428()) {
            local_2 = sub_080E5(180.0f);
        }
        break;
    case 3:
        if (!sub_08428()) {
            local_2 = sub_080E5(90.0f);
        }
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_080E5(90.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(180.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_080E5(90.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_080E5(180.0f);
        }
        break;
    }
    sub_07F13(local_2);
    end;
}

event_34(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 0;
    g[4104] = 1031;
    g[4105] = 0;
    g[4106] = 1019;
    g[4107] = 1028;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_080E5(45.0f);
        break;
    case 1:
        local_2 = sub_080E5(60.0f);
        break;
    case 2:
        local_2 = sub_080E5(30.0f);
        break;
    case 3:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    }
    sub_07F13(local_2);
    end;
}

event_35(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 0;
    g[4104] = 1031;
    g[4105] = 0;
    g[4106] = 1019;
    g[4107] = 1028;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4102] = 1000;
        g[4108] = 20.0f;
        local_2 = sub_080E5(270.0f);
        break;
    case 1:
        g[4108] = 20.0f;
        local_2 = sub_080E5(270.0f);
        DispatchLevelDataField(30, ForwardFloatAdd(0.8f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
        break;
    case 2:
        local_2 = sub_080E5(20.0f);
        DispatchLevelDataField(30, ForwardFloatAdd(0.5f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
        break;
    case 3:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    }
    sub_07F13(local_2);
    end;
}

event_36(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 0;
    g[4104] = 1031;
    g[4105] = 0;
    g[4106] = 0;
    g[4107] = 0;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 10 + 11);
        local_2 = sub_080E5(90.0f);
        break;
    case 1:
        if (!sub_08428()) {
            local_2 = sub_081DD(90.0f);
        }
        break;
    case 2:
        if (!sub_08428()) {
            local_2 = sub_080E5(180.0f);
        }
        break;
    case 3:
        if (!sub_08428()) {
            local_2 = sub_080E5(90.0f);
        }
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_080E5(90.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(180.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_080E5(90.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_080E5(180.0f);
        }
        break;
    }
    sub_07F13(local_2);
    end;
}

event_37(arg0, arg1) {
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
    sub_07EAD();
    local_3 = GetLevelDataValue(11, 0);
    if (local_3 >= 2) {
        if (GetLevelDataValue(13, arg0) + 700 < g[4110]) {
            ForwardArraySlotField0x9C(arg0, 35640);
            sub_08B38(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 10 + 4);
        local_2 = sub_080E5(90.0f);
        break;
    case 1:
        local_2 = sub_080E5(60.0f);
        break;
    case 2:
        local_2 = sub_080E5(45.0f);
        break;
    case 3:
        local_2 = sub_080E5(30.0f);
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_0835C(20.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_0835C(10.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_0835C(10.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_0835C(180.0f);
        }
        break;
    }
    sub_07F13(local_2);
    end;
}

event_38(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 0;
    g[4104] = 1031;
    g[4105] = 0;
    g[4106] = 1028;
    g[4107] = 1011;
    g[4108] = 0;
    sub_07EAD();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 4.0f;
        local_2 = sub_080E5(40.0f);
        break;
    case 1:
        DispatchLevelDataField(30, 0.9f);
        g[4108] = 18.0f;
        local_2 = sub_080E5(100.0f);
        break;
    case 2:
        DispatchLevelDataField(30, 0.99f);
        g[4108] = 0;
        local_2 = sub_080E5(20.0f);
        break;
    case 3:
        if (!sub_08428()) {
            local_2 = sub_080E5(20.0f);
        }
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_080E5(10.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(10.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_080E5(10.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_080E5(10.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_07F13(local_2);
    end;
}

event_39(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1015;
    g[4103] = 0;
    g[4104] = 1031;
    g[4105] = 0;
    g[4106] = 1029;
    g[4107] = 1011;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_080E5(90.0f);
        break;
    case 1:
        local_2 = sub_080E5(200.0f);
        break;
    case 2:
        DispatchLevelDataField(30, 0.98f);
        local_2 = sub_080E5(10.0f);
        break;
    case 3:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_080E5(20.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(20.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_080E5(20.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_080E5(20.0f);
        }
        break;
    }
    sub_07F13(local_2);
    end;
}

event_40(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1011;
    g[4108] = 0;
    sub_07EAD();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_080E5(90.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_080E5(90.0f);
        break;
    case 2:
        if (!sub_08428()) {
            local_2 = sub_080E5(45.0f);
        }
        break;
    case 3:
        if (!sub_08428()) {
            local_2 = sub_080E5(20.0f);
        }
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_080E5(15.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(15.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_080E5(15.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_080E5(10.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_07F13(local_2);
    end;
}

event_41(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1004;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1005;
    g[4107] = 1011;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_080E5(90.0f);
        break;
    case 1:
        local_2 = sub_080E5(90.0f);
        break;
    case 2:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 3:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_080E5(20.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_080E5(20.0f);
        }
        break;
    }
    sub_07F13(local_2);
    end;
}

event_42(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, 0.99f);
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1005;
    g[4107] = 1011;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_080E5(160.0f);
        break;
    case 1:
        local_2 = sub_080E5(90.0f);
        break;
    case 2:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 3:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_080E5(20.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_080E5(20.0f);
        }
        break;
    }
    sub_07F13(local_2);
    end;
}

event_43(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.99f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1011;
    g[4103] = 1031;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 1020;
    g[4108] = 0;
    sub_07EAD();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_080E5(90.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_080E5(90.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_080E5(90.0f);
        break;
    case 3:
        g[4108] = 0;
        local_2 = sub_080E5(90.0f);
        break;
    case 4:
        DispatchLevelDataField(30, 0.96f);
        local_2 = sub_080E5(20.0f);
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_07F13(local_2);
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
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1011;
    g[4107] = 1015;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        DispatchLevelDataField(30, 0.98f);
        local_2 = sub_080E5(90.0f);
        break;
    case 1:
        local_2 = sub_080E5(120.0f);
        break;
    case 2:
        local_2 = sub_080E5(30.0f);
        break;
    case 3:
        local_2 = sub_080E5(1.0f);
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    }
    sub_07F13(local_2);
    end;
}

event_45(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1011;
    g[4107] = 1015;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        DispatchLevelDataField(30, 0.92f);
        local_2 = sub_080E5(120.0f);
        break;
    case 1:
        g[4108] = 20.0f;
        local_2 = sub_080E5(120.0f);
        break;
    case 2:
        DispatchLevelDataField(30, 0.97f);
        local_2 = sub_080E5(90.0f);
        break;
    case 3:
        g[4108] = 10.0f;
        local_2 = sub_080E5(200.0f);
        break;
    case 4:
        local_2 = sub_080E5(1.0f);
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    }
    sub_07F13(local_2);
    end;
}

event_46(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1011;
    g[4103] = 0;
    g[4104] = 1031;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 1002;
    g[4108] = 0;
    sub_07EAD();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_080E5(90.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_080E5(90.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_080E5(90.0f);
        break;
    case 3:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_080E5(20.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(20.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_080E5(20.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_080E5(20.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_07F13(local_2);
    end;
}

event_47(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1004;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1011;
    g[4107] = 1002;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_080E5(40.0f);
        break;
    case 1:
        local_2 = sub_080E5(90.0f);
        break;
    case 2:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 3:
        if (!sub_08428()) {
            local_2 = sub_080E5(45.0f);
        }
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_080E5(20.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(20.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_080E5(20.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_080E5(20.0f);
        }
        break;
    }
    sub_07F13(local_2);
    end;
}

event_48(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 0;
    g[4104] = 1031;
    g[4105] = 0;
    g[4106] = 0;
    g[4107] = 0;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 10 + 11);
        local_2 = sub_080E5(90.0f);
        break;
    case 1:
        if (!sub_08428()) {
            local_2 = sub_081DD(90.0f);
        }
        break;
    case 2:
        local_2 = sub_080E5(60.0f);
        break;
    case 3:
        if (!sub_08428()) {
            local_2 = sub_080E5(90.0f);
        }
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_080E5(90.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(180.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_080E5(90.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_080E5(180.0f);
        }
        break;
    }
    sub_07F13(local_2);
    end;
}

event_49(arg0, arg1) {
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
    sub_07EAD();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_080E5(90.0f);
        break;
    case 1:
        DispatchLevelDataField(30, 0.98f);
        g[4108] = 0;
        local_2 = sub_080E5(90.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_080E5(30.0f);
        break;
    case 3:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_080E5(45.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(45.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_0835C(45.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_0835C(45.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_07F13(local_2);
    end;
}

event_50(arg0, arg1) {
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
    g[4107] = 1011;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 20.0f;
        local_2 = sub_080E5(180.0f);
        break;
    case 1:
        g[4108] = 10.0f;
        local_2 = sub_080E5(180.0f);
        break;
    case 2:
        g[4108] = 10.0f;
        local_2 = sub_080E5(30.0f);
        break;
    case 3:
        g[4108] = 10.0f;
        local_2 = sub_080E5(20.0f);
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    }
    sub_07F13(local_2);
    end;
}

event_51(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1015;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 1011;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_080E5(90.0f);
        break;
    case 1:
        DispatchLevelDataField(30, ForwardFloatAdd(0.9f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
        local_2 = sub_080E5(50.0f);
        break;
    case 2:
        local_2 = sub_080E5(50.0f);
        break;
    case 3:
        local_2 = sub_080E5(30.0f);
        break;
    case 4:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 5:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 6:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    case 7:
        if (!sub_08428()) {
            local_2 = sub_080E5(30.0f);
        }
        break;
    }
    sub_07F13(local_2);
    end;
}

sub_0AA2A() {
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
                    local_5 = 37386;
                    break;
                case 1:
                    local_5 = 36329;
                    break;
                case 2:
                    local_5 = 37054;
                    break;
                case 3:
                    local_5 = 37054;
                    break;
                case 4:
                    local_5 = 36329;
                    break;
                case 5:
                    local_5 = 36329;
                    break;
                case 6:
                    local_5 = 37054;
                    break;
                case 7:
                    local_5 = 37054;
                    break;
                case 8:
                    local_5 = 37386;
                    break;
                case 9:
                    local_5 = 36329;
                    break;
                case 10:
                    local_5 = 37054;
                    break;
                case 11:
                    local_5 = 36329;
                    break;
                case 12:
                    local_5 = 37386;
                    break;
                case 13:
                    local_5 = 37054;
                    break;
                case 14:
                    local_5 = 37054;
                    break;
                case 15:
                    local_5 = 36329;
                    break;
                case 16:
                    local_5 = 37054;
                    break;
                case 17:
                    local_5 = 37386;
                    break;
                case 18:
                    local_5 = 37386;
                    break;
                case 19:
                    local_5 = 37054;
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
                    local_5 = 38566;
                    break;
                case 1:
                    local_5 = 38963;
                    break;
                case 2:
                    local_5 = 38566;
                    break;
                case 3:
                    local_5 = 38566;
                    break;
                case 4:
                    local_5 = 38963;
                    break;
                case 5:
                    local_5 = 38963;
                    break;
                case 6:
                    local_5 = 38566;
                    break;
                case 7:
                    local_5 = 38566;
                    break;
                case 8:
                    local_5 = 38963;
                    break;
                case 9:
                    local_5 = 38963;
                    break;
                case 10:
                    local_5 = 38566;
                    break;
                case 11:
                    local_5 = 38566;
                    break;
                case 12:
                    local_5 = 38963;
                    break;
                case 13:
                    local_5 = 38963;
                    break;
                case 14:
                    local_5 = 38566;
                    break;
                case 15:
                    local_5 = 38566;
                    break;
                case 16:
                    local_5 = 38963;
                    break;
                case 17:
                    local_5 = 38963;
                    break;
                case 18:
                    local_5 = 38566;
                    break;
                case 19:
                    local_5 = 38963;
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
                    local_5 = 39681;
                    break;
                case 1:
                    local_5 = 39681;
                    break;
                case 2:
                    local_5 = 40020;
                    break;
                case 3:
                    local_5 = 39306;
                    break;
                case 4:
                    local_5 = 39681;
                    break;
                case 5:
                    local_5 = 39681;
                    break;
                case 6:
                    local_5 = 39306;
                    break;
                case 7:
                    local_5 = 39306;
                    break;
                case 8:
                    local_5 = 40020;
                    break;
                case 9:
                    local_5 = 39681;
                    break;
                case 10:
                    local_5 = 39306;
                    break;
                case 11:
                    local_5 = 39306;
                    break;
                case 12:
                    local_5 = 40020;
                    break;
                case 13:
                    local_5 = 39306;
                    break;
                case 14:
                    local_5 = 39681;
                    break;
                case 15:
                    local_5 = 39306;
                    break;
                case 16:
                    local_5 = 40020;
                    break;
                case 17:
                    local_5 = 39681;
                    break;
                case 18:
                    local_5 = 39681;
                    break;
                case 19:
                    local_5 = 40020;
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
                    local_5 = 40705;
                    break;
                case 1:
                    local_5 = 40705;
                    break;
                case 2:
                    local_5 = 41041;
                    break;
                case 3:
                    local_5 = 40331;
                    break;
                case 4:
                    local_5 = 40705;
                    break;
                case 5:
                    local_5 = 41041;
                    break;
                case 6:
                    local_5 = 40331;
                    break;
                case 7:
                    local_5 = 40331;
                    break;
                case 8:
                    local_5 = 40705;
                    break;
                case 9:
                    local_5 = 40705;
                    break;
                case 10:
                    local_5 = 40331;
                    break;
                case 11:
                    local_5 = 41041;
                    break;
                case 12:
                    local_5 = 40705;
                    break;
                case 13:
                    local_5 = 40705;
                    break;
                case 14:
                    local_5 = 40331;
                    break;
                case 15:
                    local_5 = 41041;
                    break;
                case 16:
                    local_5 = 40705;
                    break;
                case 17:
                    local_5 = 40705;
                    break;
                case 18:
                    local_5 = 40705;
                    break;
                case 19:
                    local_5 = 41041;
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
                    local_5 = 41393;
                    break;
                case 1:
                    local_5 = 41393;
                    break;
                case 2:
                    local_5 = 42105;
                    break;
                case 3:
                    local_5 = 41766;
                    break;
                case 4:
                    local_5 = 41393;
                    break;
                case 5:
                    local_5 = 41393;
                    break;
                case 6:
                    local_5 = 41766;
                    break;
                case 7:
                    local_5 = 41766;
                    break;
                case 8:
                    local_5 = 42105;
                    break;
                case 9:
                    local_5 = 41393;
                    break;
                case 10:
                    local_5 = 41766;
                    break;
                case 11:
                    local_5 = 41766;
                    break;
                case 12:
                    local_5 = 41393;
                    break;
                case 13:
                    local_5 = 41766;
                    break;
                case 14:
                    local_5 = 41393;
                    break;
                case 15:
                    local_5 = 37813;
                    break;
                case 16:
                    local_5 = 41393;
                    break;
                case 17:
                    local_5 = 41766;
                    break;
                case 18:
                    local_5 = 41393;
                    break;
                case 19:
                    local_5 = 42105;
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
                    local_5 = 42465;
                    break;
                case 1:
                    local_5 = 42465;
                    break;
                case 2:
                    local_5 = 43198;
                    break;
                case 3:
                    local_5 = 43198;
                    break;
                case 4:
                    local_5 = 42465;
                    break;
                case 5:
                    local_5 = 42465;
                    break;
                case 6:
                    local_5 = 43198;
                    break;
                case 7:
                    local_5 = 43198;
                    break;
                case 8:
                    local_5 = 42465;
                    break;
                case 9:
                    local_5 = 43198;
                    break;
                case 10:
                    local_5 = 42465;
                    break;
                case 11:
                    local_5 = 42465;
                    break;
                case 12:
                    local_5 = 43198;
                    break;
                case 13:
                    local_5 = 43198;
                    break;
                case 14:
                    local_5 = 42465;
                    break;
                case 15:
                    local_5 = 43198;
                    break;
                case 16:
                    local_5 = 42465;
                    break;
                case 17:
                    local_5 = 43198;
                    break;
                case 18:
                    local_5 = 42465;
                    break;
                case 19:
                    local_5 = 43198;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    }
    return;
}
