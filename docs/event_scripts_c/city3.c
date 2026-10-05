// city3.db: 62 events, 42 subroutines (tools/kerovm_decompile.py)

sub_005AC(arg0, arg1) {
    var local_2, local_3, local_4;
    local_3 = ForwardAllocActor(5, arg0, -1);
    if (local_3) {
        local_4 = AllocRenderSlotEntry(arg0, 9, 0);
        SetActorExtraDataVec3Field0x18(local_4, 0, 0.6f, -1.0f);
        if (!local_4) {
            ForwardPoolFieldToReleaseNode(local_3);
            local_3 = 0;
        } else {
            ClearBitFlagOnIndirectPtr1(local_3, 64 | 0x20000000);
            SetBitFlagOnIndirectPtr1(local_3, 0x100000);
            SetActorSubStateWord0x0(local_4, local_3);
            AllocTaskAndApplyExtendedSpawnFields2(local_3, 0, 25, 14, GetActor(638));
            SetTaskFlags(local_3, -1, 32);
            SetActorFlagsAndField0x18(30);
            SetTaskFlags(local_3, -1, 4);
            SetActorFlagsAndField0x18(150);
            ForwardPoolFieldToReleaseNode(local_4);
            ForwardPoolFieldToReleaseNode(local_3);
        }
    }
    local_2 = local_3;
    return local_2;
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

sub_01955(arg0) {
    var local_2;
    local_2 = GetLevelDataValue(8, 0);
    if (local_2 == 0 || local_2 == 1) {
        SetGimmickSeenBits(4, 1 << arg0);
        if (GetGimmickSeenBits(4) == 511) {
            UnlockBottleCap(22);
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

sub_02A40(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = GetLevelDataValue(5, 0);
    local_3 = UpdateLevelTallySoundAndCounter(7, arg1);
    local_4 = ForwardSpawnParams3(0, 2, 0, local_3, local_2);
    ForwardSpawnParams6(local_4, 1, 1.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_4, 0, 1.0f, 0);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 10.72f, 4.0f, 78.05f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 10.72f, 4.0f, 78.05f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 10.72f, 4.0f, 78.05f);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 71.37f, 3.0f, 50.79f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 71.37f, 3.0f, 50.79f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 71.37f, 3.0f, 50.79f);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 34.0f, 0.5f, 13.5f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 34.0f, 0.5f, 13.5f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 34.0f, 0.5f, 13.5f);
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
        ForwardAxisAngleToSceneRotation(0.049f, 0.992f, -0.117f, 3.764f);
        SetVecXYZ(8.67f, 4.87f, 80.59f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 8.67f, 4.87f, 80.59f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 8.67f, 4.87f, 80.59f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 8.67f, 4.87f, 80.59f);
        }
        break;
    case 2:
        ForwardAxisAngleToSceneRotation(-0.062f, 0.991f, -0.111f, 1.931f);
        SetVecXYZ(74.12f, 3.66f, 51.87f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 74.12f, 3.66f, 51.87f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 74.12f, 3.66f, 51.87f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 74.12f, 3.66f, 51.87f);
        }
        break;
    case 3:
        ForwardAxisAngleToSceneRotation(-0.795f, -0.605f, -0.023f, 0.275f);
        SetVecXYZ(34.03f, 1.25f, 10.4f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 34.03f, 1.25f, 10.4f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 34.03f, 1.25f, 10.4f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 34.03f, 1.25f, 10.4f);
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
    local_2 = ForwardCurrentPlayerIndex();
    switch (arg0) {
    case 0:
        if (TestBitFlagInRecordArray1(15)) {
            ClearBitFlagOnIndirectPtr1(GetActor(451), 0x20000000);
            ClearBitFlagOnIndirectPtr1(GetActor(371), 0x20000000);
            ClearBitFlagInRecordArray1(15);
            end_event();
        }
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
    case 3:
        sub_02A40(0, 0);
        break;
    case 9:
        sub_02F26(0, 0);
        break;
    }
    end;
}

event_2(arg0, arg1) {
    SetBitFlagInRecordArray1(15);
    SetBitFlagOnIndirectPtr1(GetActor(451), 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(371), 0x20000000);
    end_event();
    end;
}

event_3(arg0, arg1) {
    ClearBitFlagInRecordArray1(15);
    ClearBitFlagOnIndirectPtr1(GetActor(451), 0x20000000);
    ClearBitFlagOnIndirectPtr1(GetActor(371), 0x20000000);
    end_event();
    end;
}

event_4(arg0, arg1) {
    var local_2, local_4, local_5, local_7;
    local_5 = ForwardCurrentPlayerIndex();
    local_7 = ForwardActorField0x1ABits(arg0);
    local_2 = GetLevelDataValue(5, 0);
    switch (arg1) {
    case 1:
        if (local_7 == 58) {
            SetBitFlagOnIndirectPtr1(GetActor(444), 0x20000000);
        } else if (local_7 == 50) {
            SetBitFlagOnIndirectPtr1(GetActor(445), 0x20000000);
        } else if (local_7 == 52) {
            SetBitFlagOnIndirectPtr1(GetActor(446), 0x20000000);
        } else if (local_7 == 54) {
            SetBitFlagOnIndirectPtr1(GetActor(447), 0x20000000);
        } else if (local_7 == 56) {
            SetBitFlagOnIndirectPtr1(GetActor(448), 0x20000000);
        } else if (local_7 == 250) {
            SetBitFlagOnIndirectPtr1(GetActor(449), 0x20000000);
        } else if (local_7 == 369) {
            SetBitFlagOnIndirectPtr1(GetActor(450), 0x20000000);
        } else if (local_7 == 371) {
            SetBitFlagOnIndirectPtr1(GetActor(451), 0x20000000);
        } else if (local_7 == 394) {
            SetBitFlagOnIndirectPtr1(GetActor(452), 0x20000000);
        }
        CopySceneSlotView(1, 0);
        ForwardActorPoolValue(1);
        SetGameContextByte0x2F0(0);
        ForwardActorVecAndFloatToField0x300Group(arg0, 0.5f);
        PlaceFollowViewEye(0, -15.0f, 6.0f);
        ForwardActorPair();
        break;
    case 2:
        break;
    case 3:
        StartTimingCountdown(0);
        break;
    case 6:
        SetTimingCountdownStep(0, 3);
        break;
    case 7:
        SetTimingCountdownStep(0, 2);
        break;
    case 8:
        SetTimingCountdownStep(0, 1);
        SetActorFlagsAndField0x18(35);
        sub_005AC(arg0, 1);
        break;
    case 9:
        SetTimingCountdownStep(0, 0);
        break;
    case 4:
        SetActorFlagsAndField0x18(16);
        StopTimingCountdown(0);
        local_4 = GetTimingPressError(0);
        if (GetSlotByteField0x84(local_5) == 15 || GetSlotByteField0x84(local_5) == 7) {
            sub_02883(arg0, 5);
        } else if (local_4 == 0) {
            sub_02883(arg0, 5);
        } else if (local_4 < 2) {
            sub_02883(arg0, 4);
        } else if (local_4 < 10) {
            sub_02883(arg0, 3);
        } else if (local_4 < 20) {
            sub_02883(arg0, 2);
            if (GetSlotByteField0x84(local_5) != 7) {
                SetSlotByteField0x70(5);
            }
        } else if (local_4 < 30) {
            sub_02883(arg0, 1);
            if (GetSlotByteField0x84(local_5) != 7) {
                SetSlotByteField0x70(5);
            }
        } else {
            sub_02883(arg0, 0);
            if (GetSlotByteField0x84(local_5) != 7) {
                SetSlotByteField0x70(6);
            }
        }
        break;
    case 5:
        local_2 = GetLevelDataValue(5, 0);
        ForwardActorPoolValue(0);
        SetGameContextByte0x2F0(1);
        ForwardActorVecAndFloatToField0x300Group(local_2, 0);
        ForwardActorPair();
        if (local_7 == 58) {
            ClearBitFlagOnIndirectPtr1(GetActor(444), 0x20000000);
            sub_01955(0);
        } else if (local_7 == 50) {
            ClearBitFlagOnIndirectPtr1(GetActor(445), 0x20000000);
            sub_01955(1);
        } else if (local_7 == 52) {
            ClearBitFlagOnIndirectPtr1(GetActor(446), 0x20000000);
            sub_01955(2);
        } else if (local_7 == 54) {
            ClearBitFlagOnIndirectPtr1(GetActor(447), 0x20000000);
            sub_01955(3);
        } else if (local_7 == 56) {
            ClearBitFlagOnIndirectPtr1(GetActor(448), 0x20000000);
            sub_01955(4);
        } else if (local_7 == 250) {
            ClearBitFlagOnIndirectPtr1(GetActor(449), 0x20000000);
            sub_01955(5);
        } else if (local_7 == 369) {
            ClearBitFlagOnIndirectPtr1(GetActor(450), 0x20000000);
            sub_01955(6);
        } else if (local_7 == 371) {
            ClearBitFlagOnIndirectPtr1(GetActor(451), 0x20000000);
            sub_01955(7);
        } else if (local_7 == 394) {
            ClearBitFlagOnIndirectPtr1(GetActor(452), 0x20000000);
            sub_01955(8);
        }
        break;
    }
    end;
}

event_5(arg0, arg1) {
    var local_3, local_4;
    local_3 = ForwardCurrentPlayerIndex();
    switch (arg1) {
    case 1:
        break;
    case 2:
        ForwardParams3_1(GetActor(90), GetLevelDataValue(5, 0), 1.0f);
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

event_6(arg0, arg1) {
    var local_2;
    local_2 = ForwardActorField0x1ABits(arg0);
    SetSharedFloatField0x8(8.0f);
    SetSharedFloatField0x4(0);
    switch (arg1) {
    case 1:
        if (TestBitFlagInRecordArray1(0)) {
            CopySceneSlotView(1, 0);
            ForwardActorPoolValue(1);
            SetGameContextByte0x2F0(11);
            SetCornerShotBase(arg0);
            SetCornerShotCorner(-1);
            ForwardActorVecAndFloatToField0x300Group(arg0, 0);
            ForwardActorPair();
        } else {
            SetBitFlagInRecordArray1(0);
            CopySceneSlotView(1, 0);
            ForwardActorPoolValue(1);
            SetGameContextByte0x2F0(0);
            if (local_2 == 95 || local_2 == 136 || local_2 == 141 || local_2 == 416) {
                ForwardAxisAngleToSceneRotation(-0.19891f, -0.96053f, 0.19448f, 1.60154f);
                SetVecXYZ(12.02f, 16.46f, 83.37f);
            } else if (local_2 == 129 || local_2 == 130 || local_2 == 131 || local_2 == 132) {
                ForwardAxisAngleToSceneRotation(-0.54622f, 0.79416f, -0.26639f, 0.92569f);
                SetVecXYZ(31.43f, 19.54f, 55.32f);
            } else if (local_2 == 147 || local_2 == 219 || local_2 == 247 || local_2 == 413) {
                ForwardAxisAngleToSceneRotation(-0.98726f, -0.15796f, -0.01931f, 0.63189f);
                SetVecXYZ(60.16f, 27.73f, 11.78f);
            } else if (local_2 == 223 || local_2 == 224 || local_2 == 225 || local_2 == 411) {
                ForwardAxisAngleToSceneRotation(0.1205f, 0.95159f, -0.28276f, 3.94629f);
                SetVecXYZ(22.45f, 31.2f, 46.86f);
            } else {
                CopySceneSlotView(2, 1);
                ForwardActorPoolValue(2);
                SetGameContextByte0x2F0(11);
                SetCornerShotBase(arg0);
                SetCornerShotCorner(-1);
            }
            ForwardActorVecAndFloatToField0x300Group(arg0, 0);
            ForwardActorPair();
        }
        break;
    case 2:
        ForwardActorPoolValue(0);
        ForwardActorPair();
        break;
    case 3:
        break;
    case 5:
        sub_02B4B(arg0, 0);
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(65));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(66));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(67));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(68));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(69));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(70));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(71));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(72));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(73));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(74));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(206));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(207));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(208));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(209));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(210));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(211));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(204));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(205));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(203));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(248));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(249));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(96));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(97));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(349));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(350));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(351));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(352));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(353));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(354));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(355));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(88));
        break;
    case 6:
        sub_02B4B(arg0, 1);
        SetBitFlagOnIndirectPtr1(GetActor(65), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(66), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(67), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(68), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(69), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(70), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(71), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(72), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(73), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(74), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(206), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(207), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(208), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(209), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(210), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(211), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(204), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(205), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(203), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(248), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(249), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(96), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(97), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(349), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(350), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(351), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(352), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(353), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(354), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(355), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(88), 64 | 0x20000000);
        break;
    }
    end;
}

event_7(arg0, arg1) {
    var local_2, local_4, local_5, local_6, local_7, local_8, local_9;
    local_9 = GetLevelDataValue(7, 0);
    local_7 = ForwardActorField0x1ABits(arg0);
    switch (local_7) {
    case 0:
        local_6 = 0;
        break;
    case 112:
        local_6 = GetActor(106);
        SetBitFlagOnIndirectPtr1(GetActor(420), 0x20000000);
        ClearBitFlagOnIndirectPtr1(GetActor(421), 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(116), 64 | 0x20000000);
        break;
    case 113:
        local_6 = GetActor(107);
        SetBitFlagOnIndirectPtr1(GetActor(422), 0x20000000);
        ClearBitFlagOnIndirectPtr1(GetActor(423), 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(117), 64 | 0x20000000);
        break;
    case 114:
        local_6 = GetActor(108);
        SetBitFlagOnIndirectPtr1(GetActor(424), 0x20000000);
        ClearBitFlagOnIndirectPtr1(GetActor(425), 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(118), 64 | 0x20000000);
        break;
    case 115:
        local_6 = GetActor(109);
        SetBitFlagOnIndirectPtr1(GetActor(426), 0x20000000);
        ClearBitFlagOnIndirectPtr1(GetActor(427), 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(119), 64 | 0x20000000);
        break;
    case 256:
        local_6 = GetActor(252);
        SetBitFlagOnIndirectPtr1(GetActor(428), 0x20000000);
        ClearBitFlagOnIndirectPtr1(GetActor(429), 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(260), 64 | 0x20000000);
        break;
    case 257:
        local_6 = GetActor(253);
        SetBitFlagOnIndirectPtr1(GetActor(430), 0x20000000);
        ClearBitFlagOnIndirectPtr1(GetActor(431), 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(261), 64 | 0x20000000);
        break;
    case 258:
        local_6 = GetActor(254);
        SetBitFlagOnIndirectPtr1(GetActor(432), 0x20000000);
        ClearBitFlagOnIndirectPtr1(GetActor(433), 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(262), 64 | 0x20000000);
        break;
    case 392:
        local_6 = GetActor(419);
        SetBitFlagOnIndirectPtr1(GetActor(434), 0x20000000);
        ClearBitFlagOnIndirectPtr1(GetActor(435), 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(393), 64 | 0x20000000);
        break;
    }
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
        PlaceFollowViewEye(0, -15.0f, 5.0f);
        ForwardActorPair();
        break;
    case 1:
        local_4 = ForwardCurrentPlayerIndex();
        if (GetSlotByteField0x84(local_4) == 17 || local_9 == 2) {
            local_8 = SetResultToSmallRandom() % 10 + 1;
            if (local_8 < 4) {
                local_2 = sub_0316F(2);
            } else {
                local_2 = sub_0316F(1);
            }
        } else if (local_9 == 1 || local_9 == 3 || local_9 == 13) {
            local_8 = SetResultToSmallRandom() % 10 + 1;
            if (local_8 < 3) {
                local_2 = sub_0316F(2);
            } else if (local_8 < 9) {
                local_2 = sub_0316F(1);
            } else {
                local_2 = sub_0316F(0);
            }
        } else if (local_9 == 12) {
            local_8 = SetResultToSmallRandom() % 10 + 1;
            if (local_8 < 5) {
                local_2 = sub_0316F(1);
            } else {
                local_2 = sub_0316F(0);
            }
        } else {
            local_8 = SetResultToSmallRandom() % 10 + 1;
            if (local_8 < 2) {
                local_2 = sub_0316F(2);
            } else if (local_8 < 7) {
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
        StartTurningActor(local_6);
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

event_9(arg0, arg1) {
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

event_10(arg0, arg1) {
    TryPickUpItem(GetActor(93), GetLevelDataValue(5, 0));
    end;
}

event_11(arg0, arg1) {
    TryPickUpItem(GetActor(95), GetLevelDataValue(5, 0));
    end;
}

event_12(arg0, arg1) {
    TryPickUpItem(GetActor(129), GetLevelDataValue(5, 0));
    end;
}

event_13(arg0, arg1) {
    TryPickUpItem(GetActor(130), GetLevelDataValue(5, 0));
    end;
}

event_14(arg0, arg1) {
    TryPickUpItem(GetActor(131), GetLevelDataValue(5, 0));
    end;
}

event_15(arg0, arg1) {
    TryPickUpItem(GetActor(132), GetLevelDataValue(5, 0));
    end;
}

event_16(arg0, arg1) {
    TryPickUpItem(GetActor(133), GetLevelDataValue(5, 0));
    end;
}

event_17(arg0, arg1) {
    TryPickUpItem(GetActor(134), GetLevelDataValue(5, 0));
    end;
}

event_18(arg0, arg1) {
    TryPickUpItem(GetActor(135), GetLevelDataValue(5, 0));
    end;
}

event_19(arg0, arg1) {
    TryPickUpItem(GetActor(136), GetLevelDataValue(5, 0));
    end;
}

event_20(arg0, arg1) {
    TryPickUpItem(GetActor(137), GetLevelDataValue(5, 0));
    end;
}

event_21(arg0, arg1) {
    TryPickUpItem(GetActor(141), GetLevelDataValue(5, 0));
    end;
}

event_22(arg0, arg1) {
    TryPickUpItem(GetActor(143), GetLevelDataValue(5, 0));
    end;
}

event_23(arg0, arg1) {
    TryPickUpItem(GetActor(145), GetLevelDataValue(5, 0));
    end;
}

event_24(arg0, arg1) {
    TryPickUpItem(GetActor(147), GetLevelDataValue(5, 0));
    end;
}

event_25(arg0, arg1) {
    TryPickUpItem(GetActor(219), GetLevelDataValue(5, 0));
    end;
}

event_26(arg0, arg1) {
    TryPickUpItem(GetActor(220), GetLevelDataValue(5, 0));
    end;
}

event_27(arg0, arg1) {
    TryPickUpItem(GetActor(221), GetLevelDataValue(5, 0));
    end;
}

event_28(arg0, arg1) {
    TryPickUpItem(GetActor(222), GetLevelDataValue(5, 0));
    end;
}

event_29(arg0, arg1) {
    TryPickUpItem(GetActor(223), GetLevelDataValue(5, 0));
    end;
}

event_30(arg0, arg1) {
    TryPickUpItem(GetActor(224), GetLevelDataValue(5, 0));
    end;
}

event_31(arg0, arg1) {
    TryPickUpItem(GetActor(225), GetLevelDataValue(5, 0));
    end;
}

event_32(arg0, arg1) {
    TryPickUpItem(GetActor(245), GetLevelDataValue(5, 0));
    end;
}

event_33(arg0, arg1) {
    TryPickUpItem(GetActor(247), GetLevelDataValue(5, 0));
    end;
}

event_34(arg0, arg1) {
    TryPickUpItem(GetActor(410), GetLevelDataValue(5, 0));
    end;
}

event_35(arg0, arg1) {
    TryPickUpItem(GetActor(411), GetLevelDataValue(5, 0));
    end;
}

event_36(arg0, arg1) {
    TryPickUpItem(GetActor(412), GetLevelDataValue(5, 0));
    end;
}

event_37(arg0, arg1) {
    TryPickUpItem(GetActor(413), GetLevelDataValue(5, 0));
    end;
}

event_38(arg0, arg1) {
    TryPickUpItem(GetActor(414), GetLevelDataValue(5, 0));
    end;
}

event_39(arg0, arg1) {
    TryPickUpItem(GetActor(415), GetLevelDataValue(5, 0));
    end;
}

event_40(arg0, arg1) {
    TryPickUpItem(GetActor(416), GetLevelDataValue(5, 0));
    end;
}

event_41(arg0, arg1) {
    var local_6, local_7;
    if (CheckMusicEnabled()) {
        DispatchOneArgByFlag1(7, 1);
    }
    SetLevelDataField0x85F8(69);
    sub_02185();
    SetSkyDomePosition(36.0f, -10.0f, 45.0f);
    sub_0B5D1();
    ForwardFlagsToChain(GetActor(606), GetActor(607));
    ForwardFlagsToChain(GetActor(610), GetActor(611));
    ClearBitFlagInRecordArray1(0);
    sub_08D0F();
    QueueActorSpawnB(GetActor(10), 62);
    QueueActorSpawnB(GetActor(11), 62);
    QueueActorSpawnB(GetActor(12), 62);
    SetActorField0x17AndExtraDataShortField0x56(60, ForwardFloatAdd(2.0f, 0.05f), 6.5f);
    SetActorField0x17AndExtraDataShortField0x56(61, ForwardFloatAdd(3.0f, 0.05f), 6.5f);
    SetActorField0x17AndExtraDataShortField0x56(62, ForwardFloatAdd(3.0f, 0.05f), 6.7f);
    SetActorField0x17AndExtraDataShortField0x56(63, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(64, ForwardFloatAdd(2.0f, 0.05f), 6.3f);
    SetActorField0x17AndExtraDataShortField0x56(239, ForwardFloatAdd(2.0f, 0.05f), 5.8f);
    SetActorField0x17AndExtraDataShortField0x56(241, ForwardFloatAdd(3.0f, 0.05f), 6.5f);
    SetActorField0x17AndExtraDataShortField0x56(242, ForwardFloatAdd(3.0f, 0.05f), 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(243, ForwardFloatAdd(2.0f, 0.05f), 6.5f);
    SetActorField0x17AndExtraDataShortField0x56(226, ForwardFloatAdd(2.0f, 0.05f), 5.8f);
    SetActorField0x17AndExtraDataShortField0x56(227, ForwardFloatAdd(3.0f, 0.05f), 6.5f);
    SetActorField0x17AndExtraDataShortField0x56(228, ForwardFloatAdd(2.0f, 0.05f), 6.7f);
    SetActorField0x17AndExtraDataShortField0x56(229, ForwardFloatAdd(2.0f, 0.05f), 6.0f);
    SetActorField0x17AndExtraDataShortField0x56(230, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(231, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(196, ForwardFloatAdd(2.0f, 0.05f), 5.7f);
    SetActorField0x17AndExtraDataShortField0x56(197, ForwardFloatAdd(3.0f, 0.05f), 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(198, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(199, ForwardFloatAdd(2.0f, 0.05f), 6.3f);
    SetActorField0x17AndExtraDataShortField0x56(86, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(98, ForwardFloatAdd(2.0f, 0.05f), 6.8f);
    SetActorField0x17AndExtraDataShortField0x56(87, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    SetActorField0x17AndExtraDataShortField0x56(99, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorLink(GetActor(90), GetActor(91));
    SetActorExtraDataField0x1CPacked(GetActor(148), 50);
    SetActorExtraDataField0x1CPacked(GetActor(149), 50);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(150), 50);
    SetActorExtraDataField0x1CPacked(GetActor(151), 50);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(152), 50);
    SetActorExtraDataField0x1CPacked(GetActor(153), 50);
    SetActorExtraDataField0x1CPacked(GetActor(154), 50);
    SetActorExtraDataField0x1CPacked(GetActor(155), 50);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(156), 50);
    SetActorExtraDataField0x1CPacked(GetActor(157), 50);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(158), 50);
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
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(169), 50);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(170), 50);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(171), 50);
    SetActorExtraDataField0x1CPacked(GetActor(172), 50);
    SetActorExtraDataField0x1CPacked(GetActor(173), 50);
    SetActorExtraDataField0x1CPacked(GetActor(174), 50);
    SetActorExtraDataField0x1CPacked(GetActor(175), 50);
    SetActorExtraDataField0x1CPacked(GetActor(176), 50);
    SetActorExtraDataField0x1CPacked(GetActor(266), 10);
    SetActorExtraDataField0x1CPacked(GetActor(267), 10);
    SetActorExtraDataField0x1CPacked(GetActor(268), 10);
    SetActorExtraDataField0x1CPacked(GetActor(269), 10);
    SetActorExtraDataField0x1CPacked(GetActor(270), 10);
    SetActorExtraDataField0x1CPacked(GetActor(271), 10);
    SetActorExtraDataField0x1CPacked(GetActor(272), 10);
    SetActorExtraDataField0x1CPacked(GetActor(273), 10);
    SetActorExtraDataField0x1CPacked(GetActor(274), 10);
    SetActorExtraDataField0x1CPacked(GetActor(275), 10);
    SetActorExtraDataField0x1CPacked(GetActor(276), 50);
    SetActorExtraDataField0x1CPacked(GetActor(277), 50);
    SetActorExtraDataField0x1CPacked(GetActor(279), 50);
    SetActorExtraDataField0x1CPacked(GetActor(280), 50);
    SetActorExtraDataField0x1CPacked(GetActor(281), 10);
    SetActorExtraDataField0x1CPacked(GetActor(282), 50);
    SetActorExtraDataField0x1CPacked(GetActor(283), 50);
    SetActorExtraDataField0x1CPacked(GetActor(284), 50);
    SetActorExtraDataField0x1CPacked(GetActor(285), 50);
    SetActorExtraDataField0x1CPacked(GetActor(286), 50);
    SetActorExtraDataField0x1CPacked(GetActor(287), 50);
    SetActorExtraDataField0x1CPacked(GetActor(288), 50);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(289), 50);
    SetActorExtraDataField0x1CPacked(GetActor(362), 50);
    SetActorExtraDataField0x1CPacked(GetActor(363), 50);
    SetActorExtraDataField0x1CPacked(GetActor(364), 50);
    SetActorExtraDataField0x1CPacked(GetActor(365), 50);
    SetActorExtraDataField0x1CPacked(GetActor(366), 50);
    SetActorExtraDataField0x1CPacked(GetActor(367), 50);
    SetActorExtraDataField0x1CPacked(GetActor(368), 50);
    SetActorExtraDataField0x1CPacked(GetActor(318), 50);
    SetActorExtraDataField0x1CPacked(GetActor(319), 10);
    SetActorExtraDataField0x1CPacked(GetActor(320), 10);
    SetActorExtraDataField0x1CPacked(GetActor(321), 10);
    SetActorExtraDataField0x1CPacked(GetActor(322), 50);
    SetActorExtraDataField0x1CPacked(GetActor(323), 50);
    SetActorExtraDataField0x1CPacked(GetActor(324), 50);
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
    SetActorExtraDataField0x1CPacked(GetActor(340), 10);
    SetActorExtraDataField0x1CPacked(GetActor(341), 10);
    SetActorExtraDataField0x1CPacked(GetActor(342), 10);
    SetActorExtraDataField0x1CPacked(GetActor(343), 10);
    SetActorExtraDataField0x1CPacked(GetActor(344), 10);
    SetActorExtraDataField0x1CPacked(GetActor(345), 10);
    SetActorExtraDataField0x1CPacked(GetActor(346), 10);
    SetActorExtraDataField0x1CPacked(GetActor(347), 10);
    SetActorExtraDataField0x1CPacked(GetActor(348), 10);
    SetActorExtraDataField0x1CPacked(GetActor(359), 10);
    SetActorExtraDataField0x1CPacked(GetActor(360), 10);
    SetActorExtraDataField0x1CPacked(GetActor(361), 10);
    SetActorExtraDataField0x1CPacked(GetActor(373), 50);
    SetActorExtraDataField0x1CPacked(GetActor(374), 50);
    SetActorExtraDataField0x1CPacked(GetActor(375), 50);
    SetActorExtraDataField0x1CPacked(GetActor(376), 50);
    SetActorExtraDataField0x1CPacked(GetActor(377), 10);
    SetActorExtraDataField0x1CPacked(GetActor(378), 10);
    SetActorExtraDataField0x1CPacked(GetActor(379), 10);
    SetActorExtraDataField0x1CPacked(GetActor(380), 10);
    SetActorExtraDataField0x1CPacked(GetActor(381), 10);
    SetActorExtraDataField0x1CPacked(GetActor(382), 10);
    SetActorExtraDataField0x1CPacked(GetActor(383), 10);
    SetActorExtraDataField0x1CPacked(GetActor(384), 10);
    SetActorExtraDataField0x1CPacked(GetActor(385), 10);
    SetActorExtraDataField0x1CPacked(GetActor(386), 10);
    SetActorExtraDataField0x1CPacked(GetActor(387), 50);
    SetActorExtraDataField0x1CPacked(GetActor(388), 50);
    SetActorExtraDataField0x1CPacked(GetActor(389), 50);
    SetActorExtraDataField0x1CPacked(GetActor(390), 50);
    SetActorExtraDataField0x1CPacked(GetActor(391), 50);
    SetActorExtraDataField0x1CPacked(GetActor(396), 10);
    SetActorExtraDataField0x1CPacked(GetActor(397), 10);
    SetActorExtraDataField0x1CPacked(GetActor(398), 10);
    SetActorExtraDataField0x1CPacked(GetActor(399), 10);
    SetActorExtraDataField0x1CPacked(GetActor(400), 10);
    SetActorExtraDataField0x1CPacked(GetActor(401), 10);
    SetActorExtraDataField0x1CPacked(GetActor(402), 10);
    SetActorExtraDataField0x1CPacked(GetActor(403), 10);
    SetActorExtraDataField0x1CPacked(GetActor(404), 10);
    SetActorExtraDataField0x1CPacked(GetActor(405), 10);
    SetActorExtraDataField0x1CPacked(GetActor(406), 10);
    SetActorExtraDataField0x1CPacked(GetActor(407), 10);
    SetActorExtraDataField0x1CPacked(GetActor(408), 50);
    SetActorExtraDataField0x1CPacked(GetActor(409), 50);
    SetActorExtraDataField0x1CPacked(GetActor(417), 50);
    SetActorExtraDataField0x1CPacked(GetActor(418), 50);
    SetActorExtraDataField0x1CPacked(GetActor(65), 100);
    SetActorExtraDataField0x1CPacked(GetActor(66), 100);
    SetActorExtraDataField0x1CPacked(GetActor(67), 100);
    SetActorExtraDataField0x1CPacked(GetActor(68), 100);
    SetActorExtraDataField0x1CPacked(GetActor(69), 100);
    SetActorExtraDataField0x1CPacked(GetActor(70), 100);
    SetActorExtraDataField0x1CPacked(GetActor(71), 100);
    SetActorExtraDataField0x1CPacked(GetActor(72), 100);
    SetActorExtraDataField0x1CPacked(GetActor(73), 100);
    SetActorExtraDataField0x1CPacked(GetActor(74), 100);
    SetActorExtraDataField0x1CPacked(GetActor(206), 100);
    SetActorExtraDataField0x1CPacked(GetActor(207), 100);
    SetActorExtraDataField0x1CPacked(GetActor(208), 100);
    SetActorExtraDataField0x1CPacked(GetActor(209), 100);
    SetActorExtraDataField0x1CPacked(GetActor(210), 100);
    SetActorExtraDataField0x1CPacked(GetActor(211), 100);
    SetActorExtraDataField0x1CPacked(GetActor(204), 100);
    SetActorExtraDataField0x1CPacked(GetActor(205), 100);
    SetActorExtraDataField0x1CPacked(GetActor(203), 100);
    SetActorExtraDataField0x1CPacked(GetActor(248), 100);
    SetActorExtraDataField0x1CPacked(GetActor(249), 100);
    SetActorExtraDataField0x1CPacked(GetActor(96), 100);
    SetActorExtraDataField0x1CPacked(GetActor(97), 100);
    SetActorExtraDataField0x1CPacked(GetActor(349), 100);
    SetActorExtraDataField0x1CPacked(GetActor(350), 100);
    SetActorExtraDataField0x1CPacked(GetActor(351), 100);
    SetActorExtraDataField0x1CPacked(GetActor(352), 100);
    SetActorExtraDataField0x1CPacked(GetActor(353), 100);
    SetActorExtraDataField0x1CPacked(GetActor(354), 100);
    SetActorExtraDataField0x1CPacked(GetActor(355), 100);
    SetActorExtraDataField0x1CPacked(GetActor(88), 100);
    SetActorExtraDataBitFlag0x1F(GetActor(65));
    SetActorExtraDataBitFlag0x1F(GetActor(66));
    SetActorExtraDataBitFlag0x1F(GetActor(67));
    SetActorExtraDataBitFlag0x1F(GetActor(68));
    SetActorExtraDataBitFlag0x1F(GetActor(69));
    SetActorExtraDataBitFlag0x1F(GetActor(70));
    SetActorExtraDataBitFlag0x1F(GetActor(71));
    SetActorExtraDataBitFlag0x1F(GetActor(72));
    SetActorExtraDataBitFlag0x1F(GetActor(73));
    SetActorExtraDataBitFlag0x1F(GetActor(74));
    SetActorExtraDataBitFlag0x1F(GetActor(206));
    SetActorExtraDataBitFlag0x1F(GetActor(207));
    SetActorExtraDataBitFlag0x1F(GetActor(208));
    SetActorExtraDataBitFlag0x1F(GetActor(209));
    SetActorExtraDataBitFlag0x1F(GetActor(210));
    SetActorExtraDataBitFlag0x1F(GetActor(211));
    SetActorExtraDataBitFlag0x1F(GetActor(204));
    SetActorExtraDataBitFlag0x1F(GetActor(205));
    SetActorExtraDataBitFlag0x1F(GetActor(203));
    SetActorExtraDataBitFlag0x1F(GetActor(248));
    SetActorExtraDataBitFlag0x1F(GetActor(249));
    SetActorExtraDataBitFlag0x1F(GetActor(96));
    SetActorExtraDataBitFlag0x1F(GetActor(97));
    SetActorExtraDataBitFlag0x1F(GetActor(349));
    SetActorExtraDataBitFlag0x1F(GetActor(350));
    SetActorExtraDataBitFlag0x1F(GetActor(351));
    SetActorExtraDataBitFlag0x1F(GetActor(352));
    SetActorExtraDataBitFlag0x1F(GetActor(353));
    SetActorExtraDataBitFlag0x1F(GetActor(354));
    SetActorExtraDataBitFlag0x1F(GetActor(355));
    SetActorExtraDataBitFlag0x1F(GetActor(88));
    SetBitFlagOnIndirectPtr1(GetActor(65), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(66), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(67), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(68), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(69), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(70), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(71), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(72), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(73), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(74), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(206), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(207), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(208), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(209), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(210), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(211), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(204), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(205), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(203), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(248), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(249), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(96), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(97), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(349), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(350), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(351), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(352), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(353), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(354), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(355), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(88), 64 | 0x20000000);
    sub_011D4(177);
    sub_011D4(178);
    sub_011D4(179);
    sub_011D4(180);
    sub_011D4(181);
    sub_011D4(182);
    sub_011D4(183);
    sub_011D4(184);
    sub_011D4(185);
    sub_011D4(186);
    sub_011D4(187);
    sub_011D4(188);
    sub_011D4(189);
    sub_011D4(190);
    sub_011D4(191);
    sub_011D4(192);
    sub_011D4(193);
    sub_011D4(194);
    sub_011D4(195);
    sub_011D4(232);
    sub_011D4(233);
    sub_011D4(234);
    sub_011D4(235);
    sub_011D4(236);
    sub_011D4(237);
    sub_011D4(356);
    sub_011D4(357);
    sub_011D4(358);
    InitFly(89, 0, 0);
    sub_011D4(453);
    sub_01261(100, 110);
    sub_013A5(100, 200);
    InitFrogLauncher(50, 51, 60.0f, 51.5f);
    InitFrogLauncher(52, 53, 12.0f, 9.5f);
    InitFrogLauncher(54, 55, 19.5f, 59.0f);
    InitFrogLauncher(56, 57, 11.5f, 64.5f);
    InitFrogLauncher(58, 59, 36.0f, 21.5f);
    InitFrogLauncher(250, 251, 65.75f, 50.0f);
    InitFrogLauncher(369, 370, 64.3f, 14.6f);
    InitFrogLauncher(371, 372, 25.3f, 62.9f);
    InitFrogLauncher(394, 395, 34.8f, 16.1f);
    ResetLinkedActorList(GetActor(138), GetActor(139), GetActor(120), GetActor(129));
    InitActorCode37Link(GetActor(92), GetActor(93));
    InitActorCode37Link(GetActor(94), GetActor(95));
    InitActorCode37Link(GetActor(120), GetActor(129));
    InitActorCode37Link(GetActor(121), GetActor(130));
    InitActorCode37Link(GetActor(123), GetActor(131));
    InitActorCode37Link(GetActor(122), GetActor(132));
    InitActorCode37Link(GetActor(124), GetActor(133));
    InitActorCode37Link(GetActor(125), GetActor(134));
    InitActorCode37Link(GetActor(126), GetActor(135));
    InitActorCode37Link(GetActor(127), GetActor(136));
    InitActorCode37Link(GetActor(128), GetActor(137));
    InitActorCode37Link(GetActor(140), GetActor(141));
    InitActorCode37Link(GetActor(142), GetActor(143));
    InitActorCode37Link(GetActor(144), GetActor(145));
    InitActorCode37Link(GetActor(146), GetActor(147));
    InitActorCode37Link(GetActor(212), GetActor(219));
    InitActorCode37Link(GetActor(213), GetActor(220));
    InitActorCode37Link(GetActor(214), GetActor(221));
    InitActorCode37Link(GetActor(215), GetActor(222));
    InitActorCode37Link(GetActor(216), GetActor(223));
    InitActorCode37Link(GetActor(217), GetActor(224));
    InitActorCode37Link(GetActor(218), GetActor(225));
    InitActorCode37Link(GetActor(244), GetActor(245));
    InitActorCode37Link(GetActor(246), GetActor(247));
    InitActorCode37Link(GetActor(290), GetActor(410));
    InitActorCode37Link(GetActor(291), GetActor(411));
    InitActorCode37Link(GetActor(292), GetActor(412));
    InitActorCode37Link(GetActor(293), GetActor(413));
    InitActorCode37Link(GetActor(294), GetActor(414));
    InitActorCode37Link(GetActor(295), GetActor(415));
    InitActorCode37Link(GetActor(296), GetActor(416));
    sub_030A3();
    SpawnGimmickModels();
    InitMysterySpace(112, 436, 2.0f);
    InitMysterySpace(113, 437, 2.0f);
    InitMysterySpace(114, 438, 2.0f);
    InitMysterySpace(115, 439, 2.0f);
    InitMysterySpace(256, 440, 2.0f);
    InitMysterySpace(257, 441, 1.0f);
    InitMysterySpace(258, 442, 2.0f);
    InitMysterySpace(392, 443, 2.0f);
    sub_0073E();
    InitTurningActor(GetActor(106));
    InitTurningActor(GetActor(107));
    InitTurningActor(GetActor(108));
    InitTurningActor(GetActor(109));
    InitTurningActor(GetActor(252));
    InitTurningActor(GetActor(253));
    InitTurningActor(GetActor(254));
    InitTurningActor(GetActor(419));
    SetBitFlagOnIndirectPtr1(GetActor(421), 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(423), 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(425), 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(427), 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(429), 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(431), 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(433), 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(435), 0x20000000);
    SetActorExtraDataField0x1CPacked(GetActor(263), 100);
    SetActorExtraDataField0x1CPacked(GetActor(264), 100);
    SetActorExtraDataField0x1CPacked(GetActor(265), 100);
    SetBitFlagOnIndirectPtr1(GetActor(263), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(264), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(265), 64 | 0x20000000);
    local_6 = GetLevelDataValue(10, 0);
    local_7 = GetLevelDataValue(9, 0);
    if (local_6 == 1 && local_7 == 2 || local_6 == 2 && local_7 == 1) {
        ClearBitFlagOnIndirectPtr1(GetActor(265), 64 | 0x20000000);
    } else if (local_6 == 1 && local_7 == 3 || local_6 == 3 && local_7 == 1) {
        ClearBitFlagOnIndirectPtr1(GetActor(264), 64 | 0x20000000);
    } else if (local_6 == 2 && local_7 == 3 || local_6 == 3 && local_7 == 2) {
        ClearBitFlagOnIndirectPtr1(GetActor(263), 64 | 0x20000000);
    }
    end;
}

sub_08D0F() {
    var local_2, local_3, local_4;
    local_3 = GetActor(20);
    if (local_3) {
        local_4 = AllocRenderSlotEntry(0, 23, -1);
        if (local_4) {
            SetActorSubStateWord0x0(local_4, local_3);
            SetActorSubStateVec2AndClearFlags(local_4, 0, 1.0f);
        }
    }
    local_4 = AllocRenderSlotEntry(0, 24, -1);
    if (local_4) {
        SetActorExtraDataNegatedXYAndWord0x10(local_4, 0, 1.0f, 43);
        local_2 = 0;
        while (local_2 < 11) {
            ForwardActorExtraDataPtrEvent(local_4, GetActor(local_2 + 32));
            local_2 += 1;
        }
    }
    return;
}

sub_08D96() {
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

sub_08DFC(arg0) {
    var local_2, local_3, local_4;
    if (arg0 >= 0) {
        DispatchLevelDataField(24, arg0);
        local_2 = ForwardLevelDataParams3(arg0, 0);
        local_3 = ForwardLevelDataParams3(arg0, 1);
        local_4 = ForwardLevelDataParams3(arg0, 2);
        ForwardVec3(local_2, local_3, local_4);
        sub_09467();
    } else {
        ForwardVec3FromLevelData();
        DispatchLevelDataField(24, -1);
        sub_0999F();
    }
    DispatchLevelDataField(20, 0);
    return;
}

sub_08E67(arg0) {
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

sub_08EBA(arg0) {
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

sub_08F84(arg0) {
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

sub_08FCE(arg0) {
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
                if (!(!sub_08E67(local_7))) {
                    local_6 = DispatchLevelDataField(9, 0);
                    if (local_5 >= local_6 && sub_09397()) {
                        local_7 = sub_08F84(local_6) + sub_08EBA(local_7);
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

sub_090C6(arg0) {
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
                    if (sub_09397()) {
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

sub_09245(arg0) {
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

sub_09311() {
    var local_2, local_3, local_4;
    local_3 = DispatchLevelDataField(18, 0);
    local_4 = DispatchLevelDataField(15, 0);
    if (local_3 > local_4) {
        if (ForwardFloatMul(local_4, 0.5f) > DispatchLevelDataField(12, 0)) {
            sub_0999F();
            g[4101] = DispatchLevelDataField(12, 0);
            if (ForwardFloatMul(local_4, 0.5f) < g[4101]) {
                if (sub_09467()) {
                    return 1;
                }
            }
        } else {
            local_2 = sub_09467();
        }
    } else {
        local_2 = 0;
    }
    return local_2;
}

sub_09397() {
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
        sub_097D8();
        local_3 = sub_09683();
    }
    DispatchLevelDataField(4, local_5);
    DispatchLevelDataField(5, local_6);
    local_2 = local_3;
    return local_2;
}

sub_09467() {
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
        sub_097D8();
        sub_094FE();
        sub_09899();
        CloseEventMessageWidget();
    }
    CloseEventMessageWidget();
    return;
}

sub_094FE() {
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
        sub_097B0(g[4101]);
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
            sub_09929();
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

sub_097B0(arg0) {
    var local_2;
    local_2 = DispatchLevelDataField(0, 0);
    if (fabsf(local_2) >= 0.5f) {
        DispatchLevelDataField(6, local_2);
    }
    return;
}

sub_097D8() {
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

sub_09899() {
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

sub_09929() {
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
            goto L09993;
        }
        if (local_2 < g[4097]) {
            goto L09993;
        }
        local_3 += 1;
    } while (local_3 < 30);
    local_5 = local_6;
L09993:
    DispatchLevelDataField(4, local_5);
    return;
}

sub_0999F() {
    var local_2, local_3, local_4, local_5;
    g[4097] = DispatchLevelDataField(9, 0);
    g[4101] = DispatchLevelDataField(12, 0);
    local_2 = g[4101];
    local_4 = DispatchLevelDataField(1, 0);
    do {
        local_3 = local_2;
        local_5 = local_4;
        local_4 = DispatchLevelDataField(7, -1.0f);
        sub_097B0(local_2);
        DispatchLevelDataField(21, 0);
        local_2 = DispatchLevelDataField(12, 0);
    } while (local_2 > local_3 && local_2 < g[4097]);
    DispatchLevelDataField(4, local_5);
    return;
}

event_42(arg0, arg1) {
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
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    case 1:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    case 2:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    case 3:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    case 4:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    case 5:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    case 6:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    case 7:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    }
    sub_08DFC(1 | HI);
    end;
}

event_43(arg0, arg1) {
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
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    case 1:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    case 2:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    case 3:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    case 4:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    case 5:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    case 6:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    case 7:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    }
    sub_08DFC(1 | HI);
    end;
}

event_44(arg0, arg1) {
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
    sub_08D96();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_08FCE(60.0f);
        break;
    case 1:
        g[4108] = 14.0f;
        local_2 = sub_08FCE(45.0f);
        break;
    case 2:
        g[4108] = 14.0f;
        local_2 = sub_08FCE(45.0f);
        break;
    case 3:
        g[4108] = 14.0f;
        local_2 = sub_08FCE(30.0f);
        break;
    case 4:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    case 5:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    case 6:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    case 7:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08DFC(local_2);
    end;
}

event_45(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1004;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1010;
    g[4107] = 0;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 20.0f;
        DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
        local_2 = sub_08FCE(60.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_090C6(60.0f);
        break;
    case 2:
        g[4108] = 20.0f;
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 3:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 4:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 5:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 6:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 7:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    }
    sub_08DFC(local_2);
    end;
}

event_46(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 1015;
    g[4104] = 1030;
    g[4105] = 0;
    g[4106] = 1010;
    g[4107] = 1000;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_08FCE(45.0f);
        break;
    case 1:
        local_2 = sub_08FCE(45.0f);
        break;
    case 2:
        local_2 = sub_08FCE(40.0f);
        break;
    case 3:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 4:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 5:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 6:
        if (!sub_09311()) {
            local_2 = sub_08FCE(20.0f);
        }
        break;
    case 7:
        if (!sub_09311()) {
            local_2 = sub_08FCE(20.0f);
        }
        break;
    }
    sub_08DFC(local_2);
    end;
}

event_47(arg0, arg1) {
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
        local_2 = sub_08FCE(180.0f);
        break;
    case 1:
        local_2 = sub_08FCE(80.0f);
        break;
    case 2:
        local_2 = sub_08FCE(60.0f);
        break;
    case 3:
        if (!sub_09311()) {
            local_2 = sub_09245(20.0f);
        }
        break;
    case 4:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    case 5:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    case 6:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    case 7:
        if (!sub_09311()) {
            local_2 = sub_09245(180.0f);
        }
        break;
    }
    sub_08DFC(local_2);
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
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1010;
    g[4107] = 0;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 10 + 11);
        local_2 = sub_08FCE(40.0f);
        break;
    case 1:
        if (!sub_09311()) {
            local_2 = sub_090C6(30.0f);
        }
        break;
    case 2:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 3:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 4:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 5:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 6:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 7:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    }
    sub_08DFC(local_2);
    end;
}

event_49(arg0, arg1) {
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
    sub_08D96();
    local_3 = GetLevelDataValue(11, 0);
    if (local_3 >= 2) {
        if (GetLevelDataValue(13, arg0) + 700 < g[4110]) {
            ForwardArraySlotField0x9C(arg0, 39457);
            sub_09A21(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 10 + 4);
        local_2 = sub_08FCE(90.0f);
        break;
    case 1:
        local_2 = sub_08FCE(60.0f);
        break;
    case 2:
        local_2 = sub_08FCE(45.0f);
        break;
    case 3:
        local_2 = sub_08FCE(30.0f);
        break;
    case 4:
        if (!sub_09311()) {
            local_2 = sub_09245(20.0f);
        }
        break;
    case 5:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    case 6:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    case 7:
        if (!sub_09311()) {
            local_2 = sub_09245(180.0f);
        }
        break;
    }
    sub_08DFC(local_2);
    end;
}

event_50(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1010;
    g[4103] = 1015;
    g[4104] = 1029;
    g[4105] = 1000;
    g[4106] = 1028;
    g[4107] = 0;
    g[4108] = 0;
    sub_08D96();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_08FCE(180.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_08FCE(90.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_08FCE(90.0f);
        break;
    case 3:
        g[4108] = 0;
        local_2 = sub_08FCE(45.0f);
        break;
    case 4:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 5:
        if (!sub_09311()) {
            local_2 = sub_08FCE(20.0f);
        }
        break;
    case 6:
        if (!sub_09311()) {
            local_2 = sub_08FCE(20.0f);
        }
        break;
    case 7:
        if (!sub_09311()) {
            local_2 = sub_08FCE(20.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08DFC(local_2);
    end;
}

event_51(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.99f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1011;
    g[4103] = 1004;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1013;
    g[4107] = 1000;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08FCE(60.0f);
        break;
    case 1:
        local_2 = sub_08FCE(60.0f);
        break;
    case 2:
        local_2 = sub_08FCE(10.0f);
        break;
    case 3:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 4:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 5:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 6:
        if (!sub_09311()) {
            local_2 = sub_08FCE(20.0f);
        }
        break;
    case 7:
        if (!sub_09311()) {
            local_2 = sub_08FCE(15.0f);
        }
        break;
    }
    if (g[4109] == 1015) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08DFC(local_2);
    end;
}

event_52(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.99f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1027;
    g[4103] = 1029;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1013;
    g[4107] = 1000;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08FCE(60.0f);
        break;
    case 1:
        local_2 = sub_08FCE(60.0f);
        break;
    case 2:
        local_2 = sub_08FCE(30.0f);
        break;
    case 3:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 4:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 5:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 6:
        if (!sub_09311()) {
            local_2 = sub_08FCE(20.0f);
        }
        break;
    case 7:
        if (!sub_09311()) {
            local_2 = sub_08FCE(15.0f);
        }
        break;
    }
    if (g[4109] == 1015) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08DFC(local_2);
    end;
}

event_53(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 0;
    g[4104] = 1029;
    g[4105] = 0;
    g[4106] = 1015;
    g[4107] = 1019;
    g[4108] = 0;
    sub_08D96();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_08FCE(90.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_08FCE(45.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_08FCE(45.0f);
        break;
    case 3:
        if (!sub_09311()) {
            local_2 = sub_08FCE(45.0f);
        }
        break;
    case 4:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 5:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 6:
        if (!sub_09311()) {
            local_2 = sub_08FCE(15.0f);
        }
        break;
    case 7:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08DFC(local_2);
    end;
}

event_54(arg0, arg1) {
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
        local_2 = sub_08FCE(80.0f);
        break;
    case 1:
        local_2 = sub_08FCE(180.0f);
        break;
    case 2:
        local_2 = sub_08FCE(180.0f);
        break;
    case 3:
        if (!sub_09311()) {
            local_2 = sub_09245(20.0f);
        }
        break;
    case 4:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    case 5:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    case 6:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    case 7:
        if (!sub_09311()) {
            local_2 = sub_09245(180.0f);
        }
        break;
    }
    sub_08DFC(local_2);
    end;
}

event_55(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.99f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1015;
    g[4103] = 1029;
    g[4104] = 1030;
    g[4105] = 0;
    g[4106] = 1010;
    g[4107] = 0;
    g[4108] = 0;
    sub_08D96();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_08FCE(180.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_08FCE(45.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_08FCE(30.0f);
        break;
    case 3:
        if (!sub_09311()) {
            local_2 = sub_08FCE(5.0f);
        }
        break;
    case 4:
        if (!sub_09311()) {
            local_2 = sub_08FCE(20.0f);
        }
        break;
    case 5:
        if (!sub_09311()) {
            local_2 = sub_08FCE(15.0f);
        }
        break;
    case 6:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    case 7:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08DFC(local_2);
    end;
}

event_56(arg0, arg1) {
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
        local_2 = sub_08FCE(180.0f);
        break;
    case 1:
        local_2 = sub_08FCE(180.0f);
        break;
    case 2:
        local_2 = sub_08FCE(180.0f);
        break;
    case 3:
        if (!sub_09311()) {
            local_2 = sub_09245(20.0f);
        }
        break;
    case 4:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    case 5:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    case 6:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    case 7:
        if (!sub_09311()) {
            local_2 = sub_09245(180.0f);
        }
        break;
    }
    sub_08DFC(local_2);
    end;
}

event_57(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 1030;
    g[4104] = 1015;
    g[4105] = 0;
    g[4106] = 1010;
    g[4107] = 0;
    g[4108] = 0;
    sub_08D96();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_08FCE(90.0f);
        break;
    case 1:
        g[4108] = 14.0f;
        local_2 = sub_08FCE(45.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_08FCE(40.0f);
        break;
    case 3:
        g[4108] = 0;
        local_2 = sub_08FCE(30.0f);
        break;
    case 4:
        if (!sub_09311()) {
            local_2 = sub_08FCE(45.0f);
        }
        break;
    case 5:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    case 6:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    case 7:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08DFC(local_2);
    end;
}

event_58(arg0, arg1) {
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
        local_2 = sub_08FCE(180.0f);
        break;
    case 1:
        local_2 = sub_08FCE(180.0f);
        break;
    case 2:
        local_2 = sub_08FCE(180.0f);
        break;
    case 3:
        if (!sub_09311()) {
            local_2 = sub_09245(20.0f);
        }
        break;
    case 4:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    case 5:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    case 6:
        if (!sub_09311()) {
            local_2 = sub_09245(10.0f);
        }
        break;
    case 7:
        if (!sub_09311()) {
            local_2 = sub_09245(180.0f);
        }
        break;
    }
    sub_08DFC(local_2);
    end;
}

event_59(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 1004;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1010;
    g[4107] = 0;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 5.0f;
        local_2 = sub_08FCE(40.0f);
        break;
    case 1:
        if (!sub_09311()) {
            local_2 = sub_090C6(30.0f);
        }
        break;
    case 2:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 3:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 4:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 5:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 6:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    case 7:
        if (!sub_09311()) {
            local_2 = sub_08FCE(30.0f);
        }
        break;
    }
    sub_08DFC(local_2);
    end;
}

event_60(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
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
    sub_08D96();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_08FCE(60.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_08FCE(45.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_08FCE(30.0f);
        break;
    case 3:
        g[4108] = 0;
        local_2 = sub_08FCE(30.0f);
        break;
    case 4:
        local_2 = sub_08FCE(20.0f);
        break;
    case 5:
        local_2 = sub_08FCE(90.0f);
        break;
    case 6:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    case 7:
        if (!sub_09311()) {
            local_2 = sub_08FCE(10.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08DFC(local_2);
    end;
}

event_61(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 1000;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1027;
    g[4107] = 1029;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08FCE(180.0f);
        break;
    case 1:
        local_2 = sub_08FCE(60.0f);
        break;
    case 2:
        local_2 = sub_08FCE(60.0f);
        break;
    case 3:
        local_2 = sub_09245(60.0f);
        break;
    case 4:
        local_2 = sub_09245(40.0f);
        break;
    case 5:
        local_2 = sub_09245(30.0f);
        break;
    case 6:
        local_2 = sub_09245(30.0f);
        break;
    case 7:
        local_2 = sub_09245(180.0f);
        break;
    }
    sub_08DFC(local_2);
    end;
}

sub_0B5D1() {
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
                    local_5 = 40916;
                    break;
                case 1:
                    local_5 = 41268;
                    break;
                case 2:
                    local_5 = 40520;
                    break;
                case 3:
                    local_5 = 40520;
                    break;
                case 4:
                    local_5 = 40916;
                    break;
                case 5:
                    local_5 = 40916;
                    break;
                case 6:
                    local_5 = 40520;
                    break;
                case 7:
                    local_5 = 40520;
                    break;
                case 8:
                    local_5 = 40916;
                    break;
                case 9:
                    local_5 = 40916;
                    break;
                case 10:
                    local_5 = 40520;
                    break;
                case 11:
                    local_5 = 40520;
                    break;
                case 12:
                    local_5 = 40916;
                    break;
                case 13:
                    local_5 = 40916;
                    break;
                case 14:
                    local_5 = 41268;
                    break;
                case 15:
                    local_5 = 40520;
                    break;
                case 16:
                    local_5 = 40916;
                    break;
                case 17:
                    local_5 = 41268;
                    break;
                case 18:
                    local_5 = 40916;
                    break;
                case 19:
                    local_5 = 41268;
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
                    local_5 = 40916;
                    break;
                case 1:
                    local_5 = 40916;
                    break;
                case 2:
                    local_5 = 41601;
                    break;
                case 3:
                    local_5 = 42354;
                    break;
                case 4:
                    local_5 = 40916;
                    break;
                case 5:
                    local_5 = 41601;
                    break;
                case 6:
                    local_5 = 42354;
                    break;
                case 7:
                    local_5 = 42725;
                    break;
                case 8:
                    local_5 = 41601;
                    break;
                case 9:
                    local_5 = 40916;
                    break;
                case 10:
                    local_5 = 42354;
                    break;
                case 11:
                    local_5 = 40916;
                    break;
                case 12:
                    local_5 = 41601;
                    break;
                case 13:
                    local_5 = 42725;
                    break;
                case 14:
                    local_5 = 41601;
                    break;
                case 15:
                    local_5 = 40916;
                    break;
                case 16:
                    local_5 = 42354;
                    break;
                case 17:
                    local_5 = 42725;
                    break;
                case 18:
                    local_5 = 40916;
                    break;
                case 19:
                    local_5 = 42725;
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
                    local_5 = 40916;
                    break;
                case 1:
                    local_5 = 40916;
                    break;
                case 2:
                    local_5 = 41601;
                    break;
                case 3:
                    local_5 = 43423;
                    break;
                case 4:
                    local_5 = 41601;
                    break;
                case 5:
                    local_5 = 40916;
                    break;
                case 6:
                    local_5 = 43423;
                    break;
                case 7:
                    local_5 = 41601;
                    break;
                case 8:
                    local_5 = 40916;
                    break;
                case 9:
                    local_5 = 40916;
                    break;
                case 10:
                    local_5 = 41601;
                    break;
                case 11:
                    local_5 = 43423;
                    break;
                case 12:
                    local_5 = 43423;
                    break;
                case 13:
                    local_5 = 41601;
                    break;
                case 14:
                    local_5 = 40916;
                    break;
                case 15:
                    local_5 = 43423;
                    break;
                case 16:
                    local_5 = 40916;
                    break;
                case 17:
                    local_5 = 41601;
                    break;
                case 18:
                    local_5 = 40916;
                    break;
                case 19:
                    local_5 = 41601;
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
                    local_5 = 40916;
                    break;
                case 1:
                    local_5 = 40916;
                    break;
                case 2:
                    local_5 = 41601;
                    break;
                case 3:
                    local_5 = 41601;
                    break;
                case 4:
                    local_5 = 44129;
                    break;
                case 5:
                    local_5 = 40916;
                    break;
                case 6:
                    local_5 = 41601;
                    break;
                case 7:
                    local_5 = 41601;
                    break;
                case 8:
                    local_5 = 44129;
                    break;
                case 9:
                    local_5 = 40916;
                    break;
                case 10:
                    local_5 = 44129;
                    break;
                case 11:
                    local_5 = 41601;
                    break;
                case 12:
                    local_5 = 40916;
                    break;
                case 13:
                    local_5 = 41601;
                    break;
                case 14:
                    local_5 = 40916;
                    break;
                case 15:
                    local_5 = 44129;
                    break;
                case 16:
                    local_5 = 44129;
                    break;
                case 17:
                    local_5 = 41601;
                    break;
                case 18:
                    local_5 = 40916;
                    break;
                case 19:
                    local_5 = 41601;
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
                    local_5 = 40916;
                    break;
                case 1:
                    local_5 = 40916;
                    break;
                case 2:
                    local_5 = 41601;
                    break;
                case 3:
                    local_5 = 44834;
                    break;
                case 4:
                    local_5 = 41601;
                    break;
                case 5:
                    local_5 = 44834;
                    break;
                case 6:
                    local_5 = 44834;
                    break;
                case 7:
                    local_5 = 40916;
                    break;
                case 8:
                    local_5 = 41601;
                    break;
                case 9:
                    local_5 = 44834;
                    break;
                case 10:
                    local_5 = 40916;
                    break;
                case 11:
                    local_5 = 41601;
                    break;
                case 12:
                    local_5 = 40916;
                    break;
                case 13:
                    local_5 = 41601;
                    break;
                case 14:
                    local_5 = 40916;
                    break;
                case 15:
                    local_5 = 44834;
                    break;
                case 16:
                    local_5 = 40916;
                    break;
                case 17:
                    local_5 = 41601;
                    break;
                case 18:
                    local_5 = 40916;
                    break;
                case 19:
                    local_5 = 41601;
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
                    local_5 = 40916;
                    break;
                case 1:
                    local_5 = 46248;
                    break;
                case 2:
                    local_5 = 45538;
                    break;
                case 3:
                    local_5 = 45538;
                    break;
                case 4:
                    local_5 = 40916;
                    break;
                case 5:
                    local_5 = 40916;
                    break;
                case 6:
                    local_5 = 45538;
                    break;
                case 7:
                    local_5 = 45538;
                    break;
                case 8:
                    local_5 = 40916;
                    break;
                case 9:
                    local_5 = 40916;
                    break;
                case 10:
                    local_5 = 45538;
                    break;
                case 11:
                    local_5 = 45538;
                    break;
                case 12:
                    local_5 = 46248;
                    break;
                case 13:
                    local_5 = 40916;
                    break;
                case 14:
                    local_5 = 45538;
                    break;
                case 15:
                    local_5 = 45538;
                    break;
                case 16:
                    local_5 = 46248;
                    break;
                case 17:
                    local_5 = 45538;
                    break;
                case 18:
                    local_5 = 40916;
                    break;
                case 19:
                    local_5 = 46248;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    }
    return;
}
