// city1.db: 31 events, 38 subroutines (tools/kerovm_decompile.py)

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

sub_016E0(arg0, arg1, arg2, arg3, arg4, arg5) {
    StartSceneViewDuel(arg0, arg1, arg2, arg3, arg4, 0, arg5, 1);
    return;
}

sub_0171E(arg0, arg1, arg2, arg3, arg4, arg5, arg6) {
    StartSceneViewDuel(arg0, arg1, arg2, arg3, arg4, arg5, arg6, 0);
    return;
}

sub_017F2(arg0) {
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
            sub_0537A();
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

sub_01BA9() {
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

sub_01FA8(arg0) {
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 5.98f, 1.0f, 5.99f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 5.98f, 1.0f, 5.99f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 5.98f, 1.0f, 5.99f);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 20.43f, -3.0f, 40.78f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 20.43f, -3.0f, 40.78f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 20.43f, -3.0f, 40.78f);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 54.25f, 4.0f, 49.25f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 54.25f, 4.0f, 49.25f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 54.25f, 4.0f, 49.25f);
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

sub_0537A() {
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
        ForwardAxisAngleToSceneRotation(-0.233f, -0.97f, 0.064f, 0.817f);
        SetVecXYZ(3.28f, 1.77f, 3.4f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 3.28f, 1.77f, 3.4f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 3.28f, 1.77f, 3.4f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 3.28f, 1.77f, 3.4f);
        }
        break;
    case 2:
        ForwardAxisAngleToSceneRotation(-0.127f, 0.974f, -0.182f, 1.876f);
        SetVecXYZ(23.62f, -1.29f, 41.61f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 23.62f, -1.29f, 41.61f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 23.62f, -1.29f, 41.61f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 23.62f, -1.29f, 41.61f);
        }
        break;
    case 3:
        ForwardAxisAngleToSceneRotation(-0.046f, 0.992f, -0.112f, 2.193f);
        SetVecXYZ(56.58f, 4.73f, 51.23f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 56.58f, 4.73f, 51.23f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 56.58f, 4.73f, 51.23f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 56.58f, 4.73f, 51.23f);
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
    sub_017F2(arg0);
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
    var local_4, local_5, local_6, local_7, local_8, local_9, local_10, local_11, local_12, local_13, local_14;
    local_6 = ForwardCurrentPlayerIndex();
    local_5 = GetLevelDataValue(5, 0);
    local_8 = ForwardActorField0x1ABits(arg0);
    switch (arg1) {
    case 1:
        if (local_8 == 50) {
            local_7 = 270;
            local_10 = 4.3f;
            local_11 = 190.0f;
            local_12 = 4.0f;
            local_13 = 0.5f;
            local_14 = 0;
        } else if (local_8 == 51) {
            local_7 = 271;
            local_10 = 4.7f;
            local_11 = 190.0f;
            local_12 = 0.8f;
            local_13 = 0.8f;
            local_14 = 0.2f;
        } else if (local_8 == 52) {
            local_7 = 272;
            local_11 = 80.0f;
            local_12 = 330.0f;
            local_10 = 6.0f;
        } else if (local_8 == 53) {
            local_7 = 273;
            local_10 = 5.0f;
            local_11 = 190.0f;
            local_12 = 2.3f;
            local_13 = 0.8f;
            local_14 = 0;
        } else if (local_8 == 54) {
            local_7 = 274;
            local_10 = 6.0f;
            local_11 = 190.0f;
            local_12 = 0.8f;
            local_13 = 0.8f;
            local_14 = 0;
        } else if (local_8 == 55) {
            local_7 = 275;
            local_10 = 6.0f;
            local_11 = 190.0f;
            local_12 = 0.8f;
            local_13 = 0.8f;
            local_14 = 0;
        } else if (local_8 == 56) {
            local_7 = 276;
            local_10 = 6.0f;
            local_11 = 190.0f;
            local_12 = 0.8f;
            local_13 = 0.8f;
            local_14 = 0;
        } else if (local_8 == 57) {
            local_7 = 277;
            local_10 = 6.0f;
            local_11 = 190.0f;
            local_12 = 0.8f;
            local_13 = 0.8f;
            local_14 = 0;
        } else if (local_8 == 58) {
            local_7 = 278;
            local_10 = 5.0f;
            local_11 = 190.0f;
            local_12 = 3.3f;
            local_13 = 0.8f;
            local_14 = 0;
        } else if (local_8 == 59) {
            local_7 = 279;
            local_11 = 245.0f;
            local_12 = 330.0f;
            local_10 = 6.0f;
        } else if (local_8 == 60) {
            local_7 = 280;
            local_10 = 6.0f;
            local_11 = 190.0f;
            local_12 = 1.5f;
            local_13 = 0.8f;
            local_14 = 0;
        } else if (local_8 == 61) {
            local_7 = 281;
            local_10 = 5.5f;
            local_11 = 190.0f;
            local_12 = 0.8f;
            local_13 = 0.8f;
            local_14 = 0;
        } else if (local_8 == 62) {
            local_7 = 282;
            local_10 = 6.0f;
            local_11 = 190.0f;
            local_12 = 0.8f;
            local_13 = 0.8f;
            local_14 = 0;
        } else if (local_8 == 63) {
            local_7 = 283;
            local_11 = 225.0f;
            local_12 = 330.0f;
            local_10 = 6.0f;
        } else if (local_8 == 64) {
            local_7 = 284;
            local_10 = 6.0f;
            local_11 = 190.0f;
            local_12 = 0.8f;
            local_13 = 0.8f;
            local_14 = 0;
        } else if (local_8 == 149) {
            local_7 = 285;
            local_10 = 6.0f;
            local_11 = 190.0f;
            local_12 = 0.8f;
            local_13 = 0.8f;
            local_14 = 0;
        }
        SetBitFlagOnIndirectPtr1(GetActor(local_7), 0x20000000);
        StartSceneView(arg0, 1, 0);
        if (local_8 == 52 || local_8 == 59 || local_8 == 63) {
            ForwardActorVecAndFloatToField0x300Group(arg0, 0);
            PlaceFollowViewEye(local_11, local_12, local_10);
            SetGameContextByte0x2F0(4);
            ForwardActorPair();
        } else {
            sub_0171E(arg0, GetLevelDataValue(5, 0), local_10, local_11, local_12, local_13, local_14);
            SetGameContextByte0x2F0(18);
        }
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
        if (local_8 == 50) {
            local_9 = 241;
            sub_01FA8(0);
        } else if (local_8 == 51) {
            local_9 = 242;
            sub_01FA8(1);
        } else if (local_8 == 52) {
            local_9 = 243;
            sub_01FA8(2);
        } else if (local_8 == 53) {
            local_9 = 244;
            sub_01FA8(3);
        } else if (local_8 == 54) {
            local_9 = 245;
            sub_01FA8(4);
        } else if (local_8 == 55) {
            local_9 = 246;
            sub_01FA8(5);
        } else if (local_8 == 56) {
            local_9 = 247;
            sub_01FA8(6);
        } else if (local_8 == 57) {
            local_9 = 248;
            sub_01FA8(7);
        } else if (local_8 == 58) {
            local_9 = 249;
            sub_01FA8(8);
        } else if (local_8 == 59) {
            local_9 = 250;
            sub_01FA8(9);
        } else if (local_8 == 60) {
            local_9 = 251;
            sub_01FA8(10);
        } else if (local_8 == 61) {
            local_9 = 252;
            sub_01FA8(11);
        } else if (local_8 == 62) {
            local_9 = 253;
            sub_01FA8(12);
        } else if (local_8 == 63) {
            local_9 = 254;
            sub_01FA8(13);
        } else if (local_8 == 64) {
            local_9 = 255;
            sub_01FA8(14);
        } else if (local_8 == 149) {
            local_9 = 152;
            sub_01FA8(15);
        }
        ClearBitFlagOnIndirectPtr1(GetActor(local_9), 64 | 0x20000000);
        SetActorFlagsAndField0x18(3);
        HandOverSceneView(arg0, 0, 1);
        ForwardActorPair();
        break;
    }
    end;
}

event_3(arg0, arg1) {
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

event_4(arg0, arg1) {
    var local_3, local_4;
    local_3 = ForwardCurrentPlayerIndex();
    switch (arg1) {
    case 1:
        break;
    case 2:
        ForwardParams3_1(GetActor(98), GetLevelDataValue(5, 0), 1.0f);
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

event_6(arg0, arg1) {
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
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(177));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(178));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(179));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(180));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(181));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(182));
        SetActorFlagsAndField0x18(30);
        break;
    case 6:
        sub_02B4B(arg0, 1);
        SetActorFlagsAndField0x18(15);
        SetBitFlagOnIndirectPtr1(GetActor(177), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(178), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(179), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(180), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(181), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(182), 64 | 0x20000000);
        SetActorFlagsAndField0x18(30);
        break;
    }
    end;
}

event_7(arg0, arg1) {
    TryPickUpItem(GetActor(262), GetLevelDataValue(5, 0));
    end;
}

event_8(arg0, arg1) {
    TryPickUpItem(GetActor(263), GetLevelDataValue(5, 0));
    end;
}

event_9(arg0, arg1) {
    TryPickUpItem(GetActor(264), GetLevelDataValue(5, 0));
    end;
}

event_10(arg0, arg1) {
    TryPickUpItem(GetActor(265), GetLevelDataValue(5, 0));
    end;
}

event_11(arg0, arg1) {
    TryPickUpItem(GetActor(266), GetLevelDataValue(5, 0));
    end;
}

event_12(arg0, arg1) {
    TryPickUpItem(GetActor(267), GetLevelDataValue(5, 0));
    end;
}

event_13(arg0, arg1) {
    var local_3, local_4;
    if (CheckMusicEnabled()) {
        DispatchOneArgByFlag1(7, 1);
    }
    SetLevelDataField0x85F8(68);
    sub_01BA9();
    SetSkyDomePosition(20.0f, 0, 20.0f);
    sub_09DFA();
    ForwardFlagsToChain(GetActor(606), GetActor(607));
    ForwardFlagsToChain(GetActor(608), GetActor(609));
    sub_078E0();
    InitBomb(GetActor(50), 3.0f);
    InitBomb(GetActor(51), 3.0f);
    InitBomb(GetActor(52), 3.0f);
    InitBomb(GetActor(53), 3.0f);
    InitBomb(GetActor(54), 3.0f);
    InitBomb(GetActor(55), 3.0f);
    InitBomb(GetActor(56), 3.0f);
    InitBomb(GetActor(57), 3.0f);
    InitBomb(GetActor(58), 3.0f);
    InitBomb(GetActor(59), 3.0f);
    InitBomb(GetActor(60), 3.0f);
    InitBomb(GetActor(61), 3.0f);
    InitBomb(GetActor(62), 3.0f);
    InitBomb(GetActor(63), 3.0f);
    InitBomb(GetActor(64), 3.0f);
    InitBomb(GetActor(149), 3.0f);
    SetActorField0x17AndExtraDataShortField0x56(80, ForwardFloatAdd(1.5f, 0.05f), 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(81, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(83, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(84, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(85, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(86, ForwardFloatAdd(1.51f, 0.05f), 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(87, ForwardFloatAdd(1.5f, 0.05f), 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(88, ForwardFloatAdd(1.5f, 0.05f), 5.0f);
    InitActorLink(GetActor(98), GetActor(99));
    sub_011D4(114);
    sub_011D4(115);
    sub_011D4(116);
    sub_011D4(117);
    sub_011D4(118);
    sub_011D4(119);
    sub_011D4(120);
    sub_011D4(121);
    sub_011D4(122);
    sub_011D4(123);
    sub_011D4(124);
    sub_011D4(125);
    sub_011D4(126);
    sub_011D4(127);
    sub_011D4(128);
    sub_011D4(129);
    sub_011D4(130);
    sub_011D4(131);
    sub_011D4(132);
    sub_011D4(133);
    sub_011D4(134);
    sub_011D4(135);
    sub_011D4(136);
    sub_011D4(137);
    sub_011D4(138);
    sub_011D4(139);
    sub_011D4(140);
    sub_011D4(141);
    sub_011D4(142);
    sub_011D4(143);
    sub_011D4(144);
    sub_011D4(145);
    sub_011D4(146);
    sub_011D4(147);
    sub_011D4(148);
    SetActorExtraDataField0x1CPacked(GetActor(150), 50);
    SetActorExtraDataField0x1CPacked(GetActor(151), 50);
    SetActorExtraDataField0x1CPacked(GetActor(153), 50);
    SetActorExtraDataField0x1CPacked(GetActor(155), 10);
    SetActorExtraDataField0x1CPacked(GetActor(156), 10);
    SetActorExtraDataField0x1CPacked(GetActor(157), 10);
    SetActorExtraDataField0x1CPacked(GetActor(158), 10);
    SetActorExtraDataField0x1CPacked(GetActor(159), 50);
    SetActorExtraDataField0x1CPacked(GetActor(160), 50);
    SetActorExtraDataField0x1CPacked(GetActor(161), 50);
    SetActorExtraDataField0x1CPacked(GetActor(163), 50);
    SetActorExtraDataField0x1CPacked(GetActor(165), 50);
    SetActorExtraDataField0x1CPacked(GetActor(166), 50);
    SetActorExtraDataField0x1CPacked(GetActor(167), 50);
    SetActorExtraDataField0x1CPacked(GetActor(168), 50);
    SetActorExtraDataField0x1CPacked(GetActor(169), 50);
    SetActorExtraDataField0x1CPacked(GetActor(170), 50);
    SetActorExtraDataField0x1CPacked(GetActor(171), 50);
    SetActorExtraDataField0x1CPacked(GetActor(172), 50);
    SetActorExtraDataField0x1CPacked(GetActor(173), 200);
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
    SetActorExtraDataField0x1CPacked(GetActor(89), 10);
    SetActorExtraDataField0x1CPacked(GetActor(90), 10);
    SetActorExtraDataField0x1CPacked(GetActor(91), 10);
    SetActorExtraDataField0x1CPacked(GetActor(92), 10);
    SetActorExtraDataField0x1CPacked(GetActor(93), 10);
    SetActorExtraDataField0x1CPacked(GetActor(94), 10);
    SetActorExtraDataField0x1CPacked(GetActor(95), 10);
    SetActorExtraDataField0x1CPacked(GetActor(96), 10);
    SetActorExtraDataField0x1CPacked(GetActor(97), 10);
    SetActorExtraDataField0x1CPacked(GetActor(100), 10);
    SetActorExtraDataField0x1CPacked(GetActor(101), 10);
    SetActorExtraDataField0x1CPacked(GetActor(102), 10);
    SetActorExtraDataField0x1CPacked(GetActor(103), 10);
    SetActorExtraDataField0x1CPacked(GetActor(104), 10);
    SetActorExtraDataField0x1CPacked(GetActor(105), 10);
    SetActorExtraDataField0x1CPacked(GetActor(106), 10);
    SetActorExtraDataField0x1CPacked(GetActor(107), 10);
    SetActorExtraDataField0x1CPacked(GetActor(108), 10);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(109), 50);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(110), 50);
    SetActorExtraDataField0x1CPacked(GetActor(111), 50);
    SetActorExtraDataField0x1CPacked(GetActor(112), 50);
    SetActorExtraDataField0x1CPacked(GetActor(113), 50);
    SetActorExtraDataField0x1CPacked(GetActor(241), 100);
    SetActorExtraDataField0x1CPacked(GetActor(242), 100);
    SetActorExtraDataField0x1CPacked(GetActor(243), 100);
    SetActorExtraDataField0x1CPacked(GetActor(244), 100);
    SetActorExtraDataField0x1CPacked(GetActor(245), 100);
    SetActorExtraDataField0x1CPacked(GetActor(246), 100);
    SetActorExtraDataField0x1CPacked(GetActor(247), 100);
    SetActorExtraDataField0x1CPacked(GetActor(248), 100);
    SetActorExtraDataField0x1CPacked(GetActor(249), 100);
    SetActorExtraDataField0x1CPacked(GetActor(250), 100);
    SetActorExtraDataField0x1CPacked(GetActor(251), 100);
    SetActorExtraDataField0x1CPacked(GetActor(252), 100);
    SetActorExtraDataField0x1CPacked(GetActor(253), 100);
    SetActorExtraDataField0x1CPacked(GetActor(254), 100);
    SetActorExtraDataField0x1CPacked(GetActor(255), 100);
    SetActorExtraDataField0x1CPacked(GetActor(152), 100);
    SetBitFlagOnIndirectPtr1(GetActor(241), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(242), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(243), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(244), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(245), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(246), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(247), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(248), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(249), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(250), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(251), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(252), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(253), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(254), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(255), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(152), 64 | 0x20000000);
    SetActorExtraDataField0x1CPacked(GetActor(177), 100);
    SetActorExtraDataField0x1CPacked(GetActor(178), 100);
    SetActorExtraDataField0x1CPacked(GetActor(179), 100);
    SetActorExtraDataField0x1CPacked(GetActor(180), 100);
    SetActorExtraDataField0x1CPacked(GetActor(181), 100);
    SetActorExtraDataField0x1CPacked(GetActor(182), 100);
    SetActorExtraDataBitFlag0x1F(GetActor(177));
    SetActorExtraDataBitFlag0x1F(GetActor(178));
    SetActorExtraDataBitFlag0x1F(GetActor(179));
    SetActorExtraDataBitFlag0x1F(GetActor(180));
    SetActorExtraDataBitFlag0x1F(GetActor(181));
    SetActorExtraDataBitFlag0x1F(GetActor(182));
    SetBitFlagOnIndirectPtr1(GetActor(177), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(178), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(179), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(180), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(181), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(182), 64 | 0x20000000);
    SetActorExtraDataField0x1CPacked(GetActor(154), 100);
    SetActorExtraDataField0x1CPacked(GetActor(162), 100);
    SetActorExtraDataField0x1CPacked(GetActor(164), 100);
    SetBitFlagOnIndirectPtr1(GetActor(154), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(162), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(164), 64 | 0x20000000);
    local_3 = GetLevelDataValue(10, 0);
    local_4 = GetLevelDataValue(9, 0);
    if (local_3 == 1 && local_4 == 2 || local_3 == 2 && local_4 == 1) {
        ClearBitFlagOnIndirectPtr1(GetActor(164), 64 | 0x20000000);
    } else if (local_3 == 1 && local_4 == 3 || local_3 == 3 && local_4 == 1) {
        ClearBitFlagOnIndirectPtr1(GetActor(162), 64 | 0x20000000);
    } else if (local_3 == 2 && local_4 == 3 || local_3 == 3 && local_4 == 2) {
        ClearBitFlagOnIndirectPtr1(GetActor(154), 64 | 0x20000000);
    }
    InitCloud(GetActor(174), 26539, 0, GetActor(174), GetActor(175), GetActor(176));
    ResetLinkedActorList(GetActor(268), GetActor(269), GetActor(256), GetActor(262));
    InitActorCode37Link(GetActor(256), GetActor(262));
    InitActorCode37Link(GetActor(257), GetActor(263));
    InitActorCode37Link(GetActor(258), GetActor(264));
    InitActorCode37Link(GetActor(259), GetActor(265));
    InitActorCode37Link(GetActor(260), GetActor(266));
    InitActorCode37Link(GetActor(261), GetActor(267));
    end;
}

sub_078E0() {
    var local_2, local_3;
    QueueActorSpawnB(GetActor(10), 72);
    QueueActorSpawnB(GetActor(11), 71);
    QueueActorSpawnB(GetActor(12), 72);
    QueueActorSpawnB(GetActor(13), 72);
    QueueActorSpawnB(GetActor(14), 72);
    local_3 = GetActor(15);
    local_2 = ForwardAllocActor(5, local_3, -1);
    if (local_2) {
        ClearBitFlagOnIndirectPtr1(local_2, 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(local_2, 0x100000 | 0x40000);
        AllocTaskWithRateBlockAndSpawnTemplate(local_3, local_2, 0, 100, 69);
        SetTaskRadius(local_2, 0, 0.3f);
        SetTaskSpeedSpread(local_2, 0, 2.0f);
        SetTaskFlags(local_2, 0, 2048);
        AllocTaskWithRateBlockAndSpawnTemplate(local_3, local_2, 1, 100, 70);
        SetTaskRadius(local_2, 1, 0);
        SetTaskFlags(local_2, 1, 2048);
        SetTaskFlags(local_2, -1, 32);
    }
    return;
}

sub_079DA() {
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

sub_07A40(arg0) {
    var local_2, local_3, local_4;
    if (arg0 >= 0) {
        DispatchLevelDataField(24, arg0);
        local_2 = ForwardLevelDataParams3(arg0, 0);
        local_3 = ForwardLevelDataParams3(arg0, 1);
        local_4 = ForwardLevelDataParams3(arg0, 2);
        ForwardVec3(local_2, local_3, local_4);
        sub_080AB();
    } else {
        ForwardVec3FromLevelData();
        DispatchLevelDataField(24, -1);
        sub_085E3();
    }
    DispatchLevelDataField(20, 0);
    return;
}

sub_07AAB(arg0) {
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

sub_07AFE(arg0) {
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

sub_07BC8(arg0) {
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

sub_07C12(arg0) {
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
                if (!(!sub_07AAB(local_7))) {
                    local_6 = DispatchLevelDataField(9, 0);
                    if (local_5 >= local_6 && sub_07FDB()) {
                        local_7 = sub_07BC8(local_6) + sub_07AFE(local_7);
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

sub_07D0A(arg0) {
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
                    if (sub_07FDB()) {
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

sub_07E89(arg0) {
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

sub_07F55() {
    var local_2, local_3, local_4;
    local_3 = DispatchLevelDataField(18, 0);
    local_4 = DispatchLevelDataField(15, 0);
    if (local_3 > local_4) {
        if (ForwardFloatMul(local_4, 0.5f) > DispatchLevelDataField(12, 0)) {
            sub_085E3();
            g[4101] = DispatchLevelDataField(12, 0);
            if (ForwardFloatMul(local_4, 0.5f) < g[4101]) {
                if (sub_080AB()) {
                    return 1;
                }
            }
        } else {
            local_2 = sub_080AB();
        }
    } else {
        local_2 = 0;
    }
    return local_2;
}

sub_07FDB() {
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
        sub_0841C();
        local_3 = sub_082C7();
    }
    DispatchLevelDataField(4, local_5);
    DispatchLevelDataField(5, local_6);
    local_2 = local_3;
    return local_2;
}

sub_080AB() {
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
        sub_0841C();
        sub_08142();
        sub_084DD();
        CloseEventMessageWidget();
    }
    CloseEventMessageWidget();
    return;
}

sub_08142() {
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
        sub_083F4(g[4101]);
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
            sub_0856D();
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

sub_083F4(arg0) {
    var local_2;
    local_2 = DispatchLevelDataField(0, 0);
    if (fabsf(local_2) >= 0.5f) {
        DispatchLevelDataField(6, local_2);
    }
    return;
}

sub_0841C() {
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

sub_084DD() {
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

sub_0856D() {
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
            goto L085D7;
        }
        if (local_2 < g[4097]) {
            goto L085D7;
        }
        local_3 += 1;
    } while (local_3 < 30);
    local_5 = local_6;
L085D7:
    DispatchLevelDataField(4, local_5);
    return;
}

sub_085E3() {
    var local_2, local_3, local_4, local_5;
    g[4097] = DispatchLevelDataField(9, 0);
    g[4101] = DispatchLevelDataField(12, 0);
    local_2 = g[4101];
    local_4 = DispatchLevelDataField(1, 0);
    do {
        local_3 = local_2;
        local_5 = local_4;
        local_4 = DispatchLevelDataField(7, -1.0f);
        sub_083F4(local_2);
        DispatchLevelDataField(21, 0);
        local_2 = DispatchLevelDataField(12, 0);
    } while (local_2 > local_3 && local_2 < g[4097]);
    DispatchLevelDataField(4, local_5);
    return;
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
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    case 1:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    case 2:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    case 3:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    case 4:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    case 5:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    case 6:
        if (!sub_07F55()) {
            local_2 = sub_07E89(10.0f);
        }
        break;
    case 7:
        if (!sub_07F55()) {
            local_2 = sub_07E89(10.0f);
        }
        break;
    }
    sub_07A40(1 | HI);
    end;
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
    g[4107] = 1011;
    g[4108] = 18.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    case 1:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    case 2:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    case 3:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    case 4:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    case 5:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    case 6:
        if (!sub_07F55()) {
            local_2 = sub_07E89(10.0f);
        }
        break;
    case 7:
        if (!sub_07F55()) {
            local_2 = sub_07E89(10.0f);
        }
        break;
    }
    sub_07A40(1 | HI);
    end;
}

event_16(arg0, arg1) {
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
    sub_079DA();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_07C12(60.0f);
        break;
    case 1:
        g[4108] = 14.0f;
        local_2 = sub_07C12(45.0f);
        break;
    case 2:
        g[4108] = 14.0f;
        local_2 = sub_07C12(45.0f);
        break;
    case 3:
        g[4108] = 14.0f;
        local_2 = sub_07C12(30.0f);
        break;
    case 4:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    case 5:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    case 6:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    case 7:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_07A40(local_2);
    end;
}

event_17(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.04f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1015;
    g[4103] = 1029;
    g[4104] = 1028;
    g[4105] = 0;
    g[4106] = 1011;
    g[4107] = 1000;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_07C12(45.0f);
        break;
    case 1:
        local_2 = sub_07C12(40.0f);
        break;
    case 2:
        local_2 = sub_07C12(40.0f);
        break;
    case 3:
        if (!sub_07F55()) {
            local_2 = sub_07C12(30.0f);
        }
        break;
    case 4:
        if (!sub_07F55()) {
            local_2 = sub_07C12(30.0f);
        }
        break;
    case 5:
        if (!sub_07F55()) {
            local_2 = sub_07C12(30.0f);
        }
        break;
    case 6:
        if (!sub_07F55()) {
            local_2 = sub_07C12(30.0f);
        }
        break;
    case 7:
        if (!sub_07F55()) {
            local_2 = sub_07C12(20.0f);
        }
        break;
    }
    sub_07A40(local_2);
    end;
}

event_18(arg0, arg1) {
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
        local_2 = sub_07C12(80.0f);
        break;
    case 1:
        local_2 = sub_07C12(180.0f);
        break;
    case 2:
        local_2 = sub_07C12(180.0f);
        break;
    case 3:
        if (!sub_07F55()) {
            local_2 = sub_07E89(20.0f);
        }
        break;
    case 4:
        if (!sub_07F55()) {
            local_2 = sub_07E89(10.0f);
        }
        break;
    case 5:
        if (!sub_07F55()) {
            local_2 = sub_07E89(10.0f);
        }
        break;
    case 6:
        if (!sub_07F55()) {
            local_2 = sub_07E89(10.0f);
        }
        break;
    case 7:
        if (!sub_07F55()) {
            local_2 = sub_07E89(180.0f);
        }
        break;
    }
    sub_07A40(local_2);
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
    g[4106] = 1011;
    g[4107] = 1028;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 10 + 11);
        local_2 = sub_07C12(40.0f);
        break;
    case 1:
        if (!sub_07F55()) {
            local_2 = sub_07D0A(30.0f);
        }
        break;
    case 2:
        if (!sub_07F55()) {
            local_2 = sub_07C12(30.0f);
        }
        break;
    case 3:
        if (!sub_07F55()) {
            local_2 = sub_07C12(30.0f);
        }
        break;
    case 4:
        if (!sub_07F55()) {
            local_2 = sub_07C12(30.0f);
        }
        break;
    case 5:
        if (!sub_07F55()) {
            local_2 = sub_07C12(30.0f);
        }
        break;
    case 6:
        if (!sub_07F55()) {
            local_2 = sub_07C12(30.0f);
        }
        break;
    case 7:
        if (!sub_07F55()) {
            local_2 = sub_07C12(30.0f);
        }
        break;
    }
    sub_07A40(local_2);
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
    sub_079DA();
    local_3 = GetLevelDataValue(11, 0);
    if (local_3 >= 2) {
        if (GetLevelDataValue(13, arg0) + 700 < g[4110]) {
            ForwardArraySlotField0x9C(arg0, 34405);
            sub_08665(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 10 + 4);
        local_2 = sub_07C12(90.0f);
        break;
    case 1:
        local_2 = sub_07C12(60.0f);
        break;
    case 2:
        local_2 = sub_07C12(45.0f);
        break;
    case 3:
        local_2 = sub_07C12(30.0f);
        break;
    case 4:
        if (!sub_07F55()) {
            local_2 = sub_07E89(20.0f);
        }
        break;
    case 5:
        if (!sub_07F55()) {
            local_2 = sub_07E89(10.0f);
        }
        break;
    case 6:
        if (!sub_07F55()) {
            local_2 = sub_07E89(10.0f);
        }
        break;
    case 7:
        if (!sub_07F55()) {
            local_2 = sub_07E89(180.0f);
        }
        break;
    }
    sub_07A40(local_2);
    end;
}

event_21(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1028;
    g[4103] = 1031;
    g[4104] = 1020;
    g[4105] = 1015;
    g[4106] = 1011;
    g[4107] = 0;
    g[4108] = 0;
    sub_079DA();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_07C12(180.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_07C12(150.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_07C12(90.0f);
        break;
    case 3:
        g[4108] = 0;
        local_2 = sub_07C12(20.0f);
        break;
    case 4:
        if (!sub_07F55()) {
            local_2 = sub_07C12(20.0f);
        }
        break;
    case 5:
        if (!sub_07F55()) {
            local_2 = sub_07C12(15.0f);
        }
        break;
    case 6:
        if (!sub_07F55()) {
            local_2 = sub_07C12(15.0f);
        }
        break;
    case 7:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_07A40(local_2);
    end;
}

event_22(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.99f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 1004;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1011;
    g[4107] = 1015;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_07C12(90.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_07C12(90.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_07C12(90.0f);
        break;
    case 3:
        g[4108] = 0;
        local_2 = sub_07C12(90.0f);
        break;
    case 4:
        if (!sub_07F55()) {
            local_2 = sub_07C12(20.0f);
        }
        break;
    case 5:
        if (!sub_07F55()) {
            local_2 = sub_07C12(20.0f);
        }
        break;
    case 6:
        if (!sub_07F55()) {
            local_2 = sub_07C12(20.0f);
        }
        break;
    case 7:
        if (!sub_07F55()) {
            local_2 = sub_07C12(15.0f);
        }
        break;
    }
    sub_07A40(local_2);
    end;
}

event_23(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.95f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.04f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1000;
    g[4103] = 1029;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1007;
    g[4107] = 1027;
    g[4108] = 14.0f;
    sub_079DA();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_07C12(40.0f);
        break;
    case 1:
        g[4108] = 14.0f;
        local_2 = sub_07C12(30.0f);
        break;
    case 2:
        g[4108] = 14.0f;
        local_2 = sub_07C12(30.0f);
        break;
    case 3:
        g[4108] = 14.0f;
        local_2 = sub_07C12(30.0f);
        break;
    case 4:
        if (!sub_07F55()) {
            local_2 = sub_07C12(15.0f);
        }
        break;
    case 5:
        if (!sub_07F55()) {
            local_2 = sub_07C12(15.0f);
        }
        break;
    case 6:
        if (!sub_07F55()) {
            local_2 = sub_07C12(15.0f);
        }
        break;
    case 7:
        if (!sub_07F55()) {
            local_2 = sub_07C12(180.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_07A40(local_2);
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
        local_2 = sub_07C12(80.0f);
        break;
    case 1:
        local_2 = sub_07C12(180.0f);
        break;
    case 2:
        local_2 = sub_07C12(180.0f);
        break;
    case 3:
        if (!sub_07F55()) {
            local_2 = sub_07E89(20.0f);
        }
        break;
    case 4:
        if (!sub_07F55()) {
            local_2 = sub_07E89(10.0f);
        }
        break;
    case 5:
        if (!sub_07F55()) {
            local_2 = sub_07E89(10.0f);
        }
        break;
    case 6:
        if (!sub_07F55()) {
            local_2 = sub_07E89(10.0f);
        }
        break;
    case 7:
        if (!sub_07F55()) {
            local_2 = sub_07E89(180.0f);
        }
        break;
    }
    sub_07A40(local_2);
    end;
}

event_25(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1015;
    g[4103] = 1029;
    g[4104] = 1000;
    g[4105] = 0;
    g[4106] = 1028;
    g[4107] = 1011;
    g[4108] = 0;
    sub_079DA();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_07C12(60.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_07C12(45.0f);
        break;
    case 2:
        if (!sub_07F55()) {
            local_2 = sub_07C12(20.0f);
        }
        break;
    case 3:
        if (!sub_07F55()) {
            local_2 = sub_07C12(20.0f);
        }
        break;
    case 4:
        if (!sub_07F55()) {
            local_2 = sub_07C12(15.0f);
        }
        break;
    case 5:
        if (!sub_07F55()) {
            local_2 = sub_07C12(15.0f);
        }
        break;
    case 6:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    case 7:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_07A40(local_2);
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
        local_2 = sub_07C12(180.0f);
        break;
    case 1:
        local_2 = sub_07C12(180.0f);
        break;
    case 2:
        local_2 = sub_07C12(180.0f);
        break;
    case 3:
        if (!sub_07F55()) {
            local_2 = sub_07E89(20.0f);
        }
        break;
    case 4:
        if (!sub_07F55()) {
            local_2 = sub_07E89(10.0f);
        }
        break;
    case 5:
        if (!sub_07F55()) {
            local_2 = sub_07E89(10.0f);
        }
        break;
    case 6:
        if (!sub_07F55()) {
            local_2 = sub_07E89(10.0f);
        }
        break;
    case 7:
        if (!sub_07F55()) {
            local_2 = sub_07E89(180.0f);
        }
        break;
    }
    sub_07A40(local_2);
    end;
}

event_27(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 90);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1004;
    g[4103] = 1029;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 0;
    g[4108] = 0;
    sub_079DA();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_07C12(180.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_07C12(320.0f);
        break;
    case 2:
        local_2 = sub_07C12(45.0f);
        break;
    case 3:
        local_2 = sub_07C12(45.0f);
        break;
    case 4:
        local_2 = sub_07C12(30.0f);
        break;
    case 5:
        if (!sub_07F55()) {
            local_2 = sub_07C12(20.0f);
        }
        break;
    case 6:
        if (!sub_07F55()) {
            local_2 = sub_07C12(20.0f);
        }
        break;
    case 7:
        if (!sub_07F55()) {
            local_2 = sub_07C12(20.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_07A40(local_2);
    end;
}

event_28(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1015;
    g[4103] = 1030;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1029;
    g[4107] = 1011;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_07C12(90.0f);
        break;
    case 1:
        local_2 = sub_07C12(90.0f);
        break;
    case 2:
        local_2 = sub_07C12(90.0f);
        break;
    case 3:
        if (!sub_07F55()) {
            local_2 = sub_07C12(45.0f);
        }
        break;
    case 4:
        if (!sub_07F55()) {
            local_2 = sub_07C12(45.0f);
        }
        break;
    case 5:
        if (!sub_07F55()) {
            local_2 = sub_07C12(30.0f);
        }
        break;
    case 6:
        if (!sub_07F55()) {
            local_2 = sub_07C12(15.0f);
        }
        break;
    case 7:
        if (!sub_07F55()) {
            local_2 = sub_07C12(15.0f);
        }
        break;
    }
    sub_07A40(local_2);
    end;
}

event_29(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 1015;
    g[4104] = 1029;
    g[4105] = 0;
    g[4106] = 1011;
    g[4107] = 0;
    g[4108] = 0;
    sub_079DA();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 5.0f;
        local_2 = sub_07C12(180.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_07C12(30.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_07C12(20.0f);
        break;
    case 3:
        g[4108] = 0;
        local_2 = sub_07C12(20.0f);
        break;
    case 4:
        if (!sub_07F55()) {
            local_2 = sub_07C12(15.0f);
        }
        break;
    case 5:
        if (!sub_07F55()) {
            local_2 = sub_07C12(15.0f);
        }
        break;
    case 6:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    case 7:
        if (!sub_07F55()) {
            local_2 = sub_07C12(10.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_07A40(local_2);
    end;
}

event_30(arg0, arg1) {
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
        local_2 = sub_07C12(180.0f);
        break;
    case 1:
        local_2 = sub_07C12(180.0f);
        break;
    case 2:
        local_2 = sub_07C12(180.0f);
        break;
    case 3:
        if (!sub_07F55()) {
            local_2 = sub_07E89(20.0f);
        }
        break;
    case 4:
        if (!sub_07F55()) {
            local_2 = sub_07E89(10.0f);
        }
        break;
    case 5:
        if (!sub_07F55()) {
            local_2 = sub_07E89(10.0f);
        }
        break;
    case 6:
        if (!sub_07F55()) {
            local_2 = sub_07E89(10.0f);
        }
        break;
    case 7:
        if (!sub_07F55()) {
            local_2 = sub_07E89(180.0f);
        }
        break;
    }
    sub_07A40(local_2);
    end;
}

sub_09DFA() {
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
                    local_5 = 35468;
                    break;
                case 1:
                    local_5 = 35468;
                    break;
                case 2:
                    local_5 = 36153;
                    break;
                case 3:
                    local_5 = 35094;
                    break;
                case 4:
                    local_5 = 35468;
                    break;
                case 5:
                    local_5 = 35468;
                    break;
                case 6:
                    local_5 = 36153;
                    break;
                case 7:
                    local_5 = 36153;
                    break;
                case 8:
                    local_5 = 35468;
                    break;
                case 9:
                    local_5 = 35468;
                    break;
                case 10:
                    local_5 = 36153;
                    break;
                case 11:
                    local_5 = 36153;
                    break;
                case 12:
                    local_5 = 35468;
                    break;
                case 13:
                    local_5 = 35468;
                    break;
                case 14:
                    local_5 = 35094;
                    break;
                case 15:
                    local_5 = 36153;
                    break;
                case 16:
                    local_5 = 35468;
                    break;
                case 17:
                    local_5 = 35094;
                    break;
                case 18:
                    local_5 = 35468;
                    break;
                case 19:
                    local_5 = 36153;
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
                    local_5 = 35468;
                    break;
                case 1:
                    local_5 = 35468;
                    break;
                case 2:
                    local_5 = 36153;
                    break;
                case 3:
                    local_5 = 36906;
                    break;
                case 4:
                    local_5 = 36153;
                    break;
                case 5:
                    local_5 = 35468;
                    break;
                case 6:
                    local_5 = 37277;
                    break;
                case 7:
                    local_5 = 36153;
                    break;
                case 8:
                    local_5 = 36906;
                    break;
                case 9:
                    local_5 = 35468;
                    break;
                case 10:
                    local_5 = 37277;
                    break;
                case 11:
                    local_5 = 36906;
                    break;
                case 12:
                    local_5 = 36153;
                    break;
                case 13:
                    local_5 = 37277;
                    break;
                case 14:
                    local_5 = 35468;
                    break;
                case 15:
                    local_5 = 37277;
                    break;
                case 16:
                    local_5 = 37277;
                    break;
                case 17:
                    local_5 = 36153;
                    break;
                case 18:
                    local_5 = 35468;
                    break;
                case 19:
                    local_5 = 36153;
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
                    local_5 = 35468;
                    break;
                case 1:
                    local_5 = 35468;
                    break;
                case 2:
                    local_5 = 37621;
                    break;
                case 3:
                    local_5 = 36153;
                    break;
                case 4:
                    local_5 = 35468;
                    break;
                case 5:
                    local_5 = 35468;
                    break;
                case 6:
                    local_5 = 36153;
                    break;
                case 7:
                    local_5 = 36153;
                    break;
                case 8:
                    local_5 = 35468;
                    break;
                case 9:
                    local_5 = 35468;
                    break;
                case 10:
                    local_5 = 36153;
                    break;
                case 11:
                    local_5 = 36153;
                    break;
                case 12:
                    local_5 = 35468;
                    break;
                case 13:
                    local_5 = 35468;
                    break;
                case 14:
                    local_5 = 37621;
                    break;
                case 15:
                    local_5 = 36153;
                    break;
                case 16:
                    local_5 = 35468;
                    break;
                case 17:
                    local_5 = 37621;
                    break;
                case 18:
                    local_5 = 35468;
                    break;
                case 19:
                    local_5 = 36153;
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
                    local_5 = 35468;
                    break;
                case 1:
                    local_5 = 35468;
                    break;
                case 2:
                    local_5 = 36153;
                    break;
                case 3:
                    local_5 = 38344;
                    break;
                case 4:
                    local_5 = 36153;
                    break;
                case 5:
                    local_5 = 38344;
                    break;
                case 6:
                    local_5 = 38344;
                    break;
                case 7:
                    local_5 = 35468;
                    break;
                case 8:
                    local_5 = 36153;
                    break;
                case 9:
                    local_5 = 35468;
                    break;
                case 10:
                    local_5 = 38344;
                    break;
                case 11:
                    local_5 = 36153;
                    break;
                case 12:
                    local_5 = 35468;
                    break;
                case 13:
                    local_5 = 36153;
                    break;
                case 14:
                    local_5 = 38344;
                    break;
                case 15:
                    local_5 = 38344;
                    break;
                case 16:
                    local_5 = 35468;
                    break;
                case 17:
                    local_5 = 36153;
                    break;
                case 18:
                    local_5 = 35468;
                    break;
                case 19:
                    local_5 = 36153;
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
                    local_5 = 35468;
                    break;
                case 1:
                    local_5 = 35468;
                    break;
                case 2:
                    local_5 = 36153;
                    break;
                case 3:
                    local_5 = 36153;
                    break;
                case 4:
                    local_5 = 39052;
                    break;
                case 5:
                    local_5 = 39052;
                    break;
                case 6:
                    local_5 = 35468;
                    break;
                case 7:
                    local_5 = 39052;
                    break;
                case 8:
                    local_5 = 36153;
                    break;
                case 9:
                    local_5 = 39052;
                    break;
                case 10:
                    local_5 = 35468;
                    break;
                case 11:
                    local_5 = 39052;
                    break;
                case 12:
                    local_5 = 36153;
                    break;
                case 13:
                    local_5 = 39052;
                    break;
                case 14:
                    local_5 = 35468;
                    break;
                case 15:
                    local_5 = 36153;
                    break;
                case 16:
                    local_5 = 39052;
                    break;
                case 17:
                    local_5 = 39052;
                    break;
                case 18:
                    local_5 = 35468;
                    break;
                case 19:
                    local_5 = 36153;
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
                    local_5 = 39738;
                    break;
                case 1:
                    local_5 = 35468;
                    break;
                case 2:
                    local_5 = 36153;
                    break;
                case 3:
                    local_5 = 39738;
                    break;
                case 4:
                    local_5 = 35468;
                    break;
                case 5:
                    local_5 = 39738;
                    break;
                case 6:
                    local_5 = 36153;
                    break;
                case 7:
                    local_5 = 36153;
                    break;
                case 8:
                    local_5 = 35468;
                    break;
                case 9:
                    local_5 = 35468;
                    break;
                case 10:
                    local_5 = 36153;
                    break;
                case 11:
                    local_5 = 39738;
                    break;
                case 12:
                    local_5 = 36153;
                    break;
                case 13:
                    local_5 = 36153;
                    break;
                case 14:
                    local_5 = 35468;
                    break;
                case 15:
                    local_5 = 35468;
                    break;
                case 16:
                    local_5 = 39738;
                    break;
                case 17:
                    local_5 = 36153;
                    break;
                case 18:
                    local_5 = 35468;
                    break;
                case 19:
                    local_5 = 36153;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    }
    return;
}
