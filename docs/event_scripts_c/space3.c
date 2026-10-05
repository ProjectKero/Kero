// space3.db: 63 events, 44 subroutines (tools/kerovm_decompile.py)

sub_0073E() {
    var local_2, local_3;
    local_3 = ForwardValueToDestField0x10_19(0);
    if (local_3) {
        SetBitFlagOnIndirectPtr1(local_3, 0x100000);
        AllocTaskAndApplySpawnTemplateInline1(local_3, 0, 2, 17);
        StepTrailPool(local_3, 1, 2, 19);
        AllocTaskAndApplySpawnTemplateInline1(local_3, 2, 2, 18);
        AllocTaskAndApplySpawnTemplate(local_3, 3, 10, 20, GetActor(27));
        SetTaskAngleField0x78AndCallbackField0x14(local_3, 3, 60.0f);
        SetTaskFlags(local_3, 3, 2048);
        SetTaskFlags(local_3, -1, 4);
    }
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

sub_00B29(arg0) {
    var local_2, local_3;
    local_3 = ForwardAllocActor(5, arg0, -1);
    if (local_3) {
        SetBitFlagOnIndirectPtr1(local_3, 0x100000);
        ClearBitFlagOnIndirectPtr1(local_3, 64);
        AllocTaskAndApplyExtendedSpawnFields2(local_3, 0, 10, 31, GetActor(631));
        SetChannelBitField0x102(local_3, 0, 2);
    }
    local_2 = local_3;
    return local_2;
}

sub_01108(arg0, arg1) {
    var local_2, local_3, local_4;
    local_3 = ForwardAllocActor(5, arg0, -1);
    if (local_3) {
        local_4 = AllocRenderSlotEntry(arg0, 9, 0);
        if (!local_4) {
            ForwardPoolFieldToReleaseNode(local_3);
            local_3 = 0;
        } else {
            SetActorSubStateWord0x0(local_4, local_3);
            SetActorExtraDataVec3Field0x18(local_4, 0, 0, 0);
            SetBitFlagOnIndirectPtr1(local_3, 0x100000);
            ClearBitFlagOnIndirectPtr1(local_3, 64 | 0x20000000);
            AllocTaskAndApplyExtendedSpawnFields2(local_3, 0, 8, 48, GetActor(638));
            SetTaskCone(0, local_3, 0, 1.2f);
            SetTaskFlags(local_3, 0, 2048 | 32);
            SetActorFlagsAndField0x18(10);
            SetTaskFlags(local_3, -1, 4);
            SetActorFlagsAndField0x18(120);
            ForwardPoolFieldToReleaseNode(local_4);
            ForwardPoolFieldToReleaseNode(local_3);
        }
    }
    return local_2;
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

sub_0163F(arg0, arg1) {
    ForwardVoidCallToResetTimedEventLog();
    ForwardTwoLookupsScaledFloat1(arg0 + 0, arg1 + 0, 15);
    ForwardTwoLookupsScaledFloat1(arg0 + 1, arg1 + 1, 15);
    ForwardTwoLookupsScaledFloat1(arg0 + 2, arg1 + 2, 15);
    return;
}

sub_0168B(arg0) {
    SetActorExtraDataByteField0x23AndSubState(arg0, 2);
    return;
}

sub_016E0(arg0, arg1, arg2, arg3, arg4, arg5) {
    StartSceneViewDuel(arg0, arg1, arg2, arg3, arg4, 0, arg5, 1);
    return;
}

sub_01915(arg0) {
    var local_2;
    local_2 = GetLevelDataValue(8, 0);
    if (local_2 == 0 || local_2 == 1) {
        SetGimmickSeenBits(3, 1 << arg0);
        if (GetGimmickSeenBits(3) == 15) {
            UnlockBottleCap(27);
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

sub_02CAF(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = GetLevelDataValue(5, 0);
    local_3 = UpdateLevelTallySoundAndCounter(30, arg1);
    local_4 = ForwardSpawnParams3(0, 2, 0, local_3, local_2);
    ForwardSpawnParams6(local_4, 1, 1.5f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_4, 0, 1.0f, 0);
    AddToLevelTally(local_3);
    return;
}

sub_02D08(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = GetLevelDataValue(5, 0);
    local_3 = UpdateLevelTallySoundAndCounter(14, arg1);
    local_4 = ForwardSpawnParams3(0, 2, 0, local_3, local_2);
    ForwardSpawnParams6(local_4, 1, 2.0f, 0);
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

sub_030A3() {
    ClearWeightedRollTables();
    AddWeightedRollOutcome(0, 1, 34);
    AddWeightedRollOutcome(0, 2, 33);
    AddWeightedRollOutcome(0, 3, 33);
    AddWeightedRollOutcome(1, 5, 10);
    AddWeightedRollOutcome(1, 7, 10);
    AddWeightedRollOutcome(1, 8, 10);
    AddWeightedRollOutcome(1, 9, 10);
    AddWeightedRollOutcome(1, 10, 10);
    AddWeightedRollOutcome(1, 11, 10);
    AddWeightedRollOutcome(1, 12, 10);
    AddWeightedRollOutcome(1, 13, 10);
    AddWeightedRollOutcome(1, 14, 10);
    AddWeightedRollOutcome(1, 16, 10);
    AddWeightedRollOutcome(2, 4, 33);
    AddWeightedRollOutcome(2, 6, 33);
    AddWeightedRollOutcome(2, 15, 34);
    Empty348();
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 44.52f, 0, 4.57f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 44.52f, 0, 4.57f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 44.52f, 0, 4.57f);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 0.52f, -1.0f, 29.97f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 0.52f, -1.0f, 29.97f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 0.52f, -1.0f, 29.97f);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 45.0f, 7.0f, 69.27f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 45.0f, 7.0f, 69.27f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 45.0f, 7.0f, 69.27f);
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
    var local_2, local_3, local_4, local_5, local_6, local_7, local_8, local_9, local_10, local_11, local_12, local_13, local_14, local_15, local_16, local_17;
    sub_052F2();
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
        ForwardAxisAngleToSceneRotation(-0.75f, -0.658f, -0.053f, 0.307f);
        SetVecXYZ(43.75f, 0.9f, 1.08f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 43.75f, 0.9f, 1.08f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 43.75f, 0.9f, 1.08f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 43.75f, 0.9f, 1.08f);
        }
        break;
    case 2:
        ForwardAxisAngleToSceneRotation(-0.15f, -0.984f, 0.087f, 1.37f);
        SetVecXYZ(-2.96f, -0.14f, 29.21f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, -2.96f, -0.14f, 29.21f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, -2.96f, -0.14f, 29.21f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, -2.96f, -0.14f, 29.21f);
        }
        break;
    case 3:
        ForwardAxisAngleToSceneRotation(-0.001f, 0.992f, -0.122f, 2.947f);
        SetVecXYZ(45.47f, 7.73f, 71.87f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 45.47f, 7.73f, 71.87f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 45.47f, 7.73f, 71.87f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 45.47f, 7.73f, 71.87f);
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
        switch (local_17) {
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
        switch (local_17) {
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
        switch (local_17) {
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
        switch (local_17) {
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
    case 7:
        sub_02A99(0, 0);
        break;
    }
    end;
}

event_2(arg0, arg1) {
    var local_2, local_4, local_5, local_6;
    local_2 = GetLevelDataValue(5, 0);
    local_4 = GetActor(50);
    local_5 = ForwardCurrentPlayerIndex();
    local_6 = GetLevelDataValue(8, 0);
    switch (arg1) {
    case 0:
        CopySceneSlotView(1, 0);
        ForwardActorPoolValue(1);
        SetGameContextByte0x2F0(0);
        ForwardAxisAngleToSceneRotation(0, 1.0f, 0, 3.26f);
        SetVecXYZ(39.51f, 0.87f, 44.67f);
        ForwardActorVecAndFloatToField0x300Group(GetActor(100), 0.2f);
        ForwardActorPair();
        break;
    case 1:
        SetActorFlagsAndField0x18(150);
        StartCameraTransition(2.0f, 39.51f, 0.87f, 44.67f, 40.0f, 9.0f, 39.0f);
        break;
    case 2:
        CopySceneSlotView(2, 1);
        ForwardActorPoolValue(2);
        ForwardAxisAngleToSceneRotation(0.08f, 0.95f, -0.3f, 3.6f);
        SetVecXYZ(36.5f, 11.91f, 46.27f);
        ForwardActorVecAndFloatToField0x300Group(GetActor(100), 6.0f);
        ForwardActorPair();
        break;
    case 3:
        SetGameContextByte0x2F0(1);
        ForwardActorVecAndFloatToField0x300Group(local_2, 0);
        break;
    case 4:
        sub_02CAF(arg0, 0);
        ForwardArraySlotField0x94(local_5, 4);
        break;
    case 5:
        CopySceneSlotView(1, 0);
        ForwardActorPoolValue(1);
        SetGameContextByte0x2F0(0);
        ForwardAxisAngleToSceneRotation(0, 1.0f, 0, 3.7799f);
        SetVecXYZ(22.51f, 11.585f, 67.5934f);
        ForwardActorPair();
        ToggleGameSystemFlag0x400(1);
        break;
    case 6:
        sub_02CAF(arg0, 1);
        if (GetSlotByteField0x84(local_5) != 7) {
            SetSlotByteField0x70(6);
        }
        sub_00B83(GetActor(50), 1, GetActor(289), GetActor(290));
        break;
    case 7:
        ClearBitFlagOnIndirectPtr1(GetActor(251), 64);
        SpawnMarkerDecalSlot(GetActor(251), 2.0f);
        SetActorFlagsAndField0x18(15);
        ForwardIndexToHelper(arg0);
        ToggleGameSystemFlag0x400(0);
        ForwardActorPoolValue(0);
        ForwardActorPair();
        if (local_6 == 0 || local_6 == 1) {
            UnlockBottleCap(33);
        }
        SetActorFlagsAndField0x18(15);
        ClearBitFlagOnIndirectPtr1(GetActor(80), 64 | 0x20000000);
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
    local_2 = GetLevelDataValue(5, 0);
    switch (arg1) {
    case 0:
        CopySceneSlotView(1, 0);
        ForwardActorPoolValue(1);
        SetGameContextByte0x2F0(0);
        ForwardAxisAngleToSceneRotation(-0.42f, -0.9f, 0.09f, 0.84f);
        SetVecXYZ(53.65f, 8.4f, 33.0f);
        ForwardActorVecAndFloatToField0x300Group(arg0, 0);
        ForwardActorPair();
        break;
    case 1:
        SetActorFlagsAndField0x18(60);
        StartCameraTransition(1.5f, 53.65f, 8.4f, 33.0f, 11.0f, 12.0f, 50.0f);
        SetActorFlagsAndField0x18(15);
        break;
    case 2:
        CopySceneSlotView(0, 2);
        ForwardActorPoolValue(0);
        SetGameContextByte0x2F0(0);
        ForwardAxisAngleToSceneRotation(-0.42f, -0.9f, 0.09f, 0.84f);
        SetVecXYZ(53.65f, 8.4f, 33.0f);
        ForwardActorVecAndFloatToField0x300Group(arg0, 0);
        ForwardActorPair();
        break;
    case 5:
        sub_01108(arg0, 1);
        break;
    case 3:
        SetActorFlagsAndField0x18(25);
        SetGameContextByte0x2F0(1);
        ForwardActorVecAndFloatToField0x300Group(local_2, 0);
        sub_02D08(arg0, 0);
        SetSlotByteField0x70(4);
        break;
    case 4:
        sub_01915(2);
        break;
    }
    end;
}

event_5(arg0, arg1) {
    var local_2;
    local_2 = GetLevelDataValue(5, 0);
    switch (arg1) {
    case 0:
        CopySceneSlotView(1, 0);
        ForwardActorPoolValue(1);
        ForwardAxisAngleToSceneRotation(-0.49f, -0.87f, 0.1f, 0.64f);
        ForwardAxisAngleToSceneRotation(-0.55345f, 0.77112f, -0.31477f, 0.87741f);
        SetVecXYZ(12.8f, 15.9f, 41.23f);
        SetGameContextByte0x2F0(0);
        ForwardActorVecAndFloatToField0x300Group(arg0, 0);
        ForwardActorPair();
        break;
    case 1:
        SetActorFlagsAndField0x18(60);
        StartCameraTransition(1.5f, 12.8f, 15.9f, 41.23f, 60.0f, 5.0f, 40.0f);
        SetActorFlagsAndField0x18(15);
        break;
    case 5:
        sub_01108(arg0, 1);
        break;
    case 2:
        CopySceneSlotView(0, 2);
        ForwardActorPoolValue(0);
        SetGameContextByte0x2F0(0);
        ForwardAxisAngleToSceneRotation(-0.55345f, 0.77112f, -0.31477f, 0.87741f);
        SetVecXYZ(12.8f, 15.9f, 41.23f);
        ForwardActorVecAndFloatToField0x300Group(arg0, 0);
        ForwardActorPair();
        break;
    case 3:
        SetActorFlagsAndField0x18(25);
        SetGameContextByte0x2F0(1);
        ForwardActorVecAndFloatToField0x300Group(local_2, 0);
        sub_02D08(arg0, 0);
        SetSlotByteField0x70(4);
        break;
    case 4:
        sub_01915(3);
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

event_7(arg0, arg1) {
    var local_2;
    switch (arg1) {
    case 5:
        break;
    case 1:
        local_2 = ForwardValueToDestField0x10_15(arg0);
        if (local_2 == 0) {
            sub_0231D(arg0, 0);
        } else if (local_2 == 1) {
            sub_0231D(arg0, 1);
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

event_8(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(185));
    end;
}

event_9(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(186));
    end;
}

event_10(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(187));
    end;
}

event_11(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(199));
    end;
}

event_12(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(270));
    end;
}

event_13(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(285));
    end;
}

event_14(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(286));
    end;
}

event_15(arg0, arg1) {
    var local_2;
    local_2 = ForwardActorField0x1ABits(arg0);
    SetSharedFloatField0x8(8.0f);
    SetSharedFloatField0x4(0);
    switch (arg1) {
    case 1:
        CopySceneSlotView(1, 0);
        ForwardActorPoolValue(1);
        if (local_2 == 220) {
            SetGameContextByte0x2F0(4);
            SetVecXYZ(45.0f, 5.0f, 31.0f);
        } else if (local_2 == 213) {
            SetGameContextByte0x2F0(4);
            SetVecXYZ(34.5f, 6.0f, 45.5f);
        } else {
            SetGameContextByte0x2F0(11);
            SetCornerShotBase(arg0);
            SetCornerShotCorner(-1);
        }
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
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(81));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(82));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(83));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(84));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(85));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(86));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(88));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(89));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(91));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(92));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(93));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(94));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(95));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(96));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(97));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(98));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(99));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(155));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(156));
        SetActorFlagsAndField0x18(30);
        break;
    case 6:
        sub_02B4B(arg0, 1);
        SetActorFlagsAndField0x18(15);
        SetBitFlagOnIndirectPtr1(GetActor(81), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(82), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(83), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(84), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(85), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(86), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(88), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(89), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(91), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(92), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(93), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(94), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(95), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(96), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(97), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(98), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(99), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(155), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(156), 64 | 0x20000000);
        SetActorFlagsAndField0x18(30);
        break;
    }
    end;
}

event_16(arg0, arg1) {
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

event_17(arg0, arg1) {
    TryPickUpItem(GetActor(202), GetLevelDataValue(5, 0));
    end;
}

event_18(arg0, arg1) {
    TryPickUpItem(GetActor(203), GetLevelDataValue(5, 0));
    end;
}

event_19(arg0, arg1) {
    TryPickUpItem(GetActor(204), GetLevelDataValue(5, 0));
    end;
}

event_20(arg0, arg1) {
    TryPickUpItem(GetActor(205), GetLevelDataValue(5, 0));
    end;
}

event_21(arg0, arg1) {
    TryPickUpItem(GetActor(206), GetLevelDataValue(5, 0));
    end;
}

event_22(arg0, arg1) {
    TryPickUpItem(GetActor(207), GetLevelDataValue(5, 0));
    end;
}

event_23(arg0, arg1) {
    TryPickUpItem(GetActor(208), GetLevelDataValue(5, 0));
    end;
}

event_24(arg0, arg1) {
    TryPickUpItem(GetActor(209), GetLevelDataValue(5, 0));
    end;
}

event_25(arg0, arg1) {
    TryPickUpItem(GetActor(210), GetLevelDataValue(5, 0));
    end;
}

event_26(arg0, arg1) {
    TryPickUpItem(GetActor(211), GetLevelDataValue(5, 0));
    end;
}

event_27(arg0, arg1) {
    TryPickUpItem(GetActor(212), GetLevelDataValue(5, 0));
    end;
}

event_28(arg0, arg1) {
    TryPickUpItem(GetActor(213), GetLevelDataValue(5, 0));
    end;
}

event_29(arg0, arg1) {
    TryPickUpItem(GetActor(214), GetLevelDataValue(5, 0));
    end;
}

event_30(arg0, arg1) {
    TryPickUpItem(GetActor(215), GetLevelDataValue(5, 0));
    end;
}

event_31(arg0, arg1) {
    TryPickUpItem(GetActor(216), GetLevelDataValue(5, 0));
    end;
}

event_32(arg0, arg1) {
    TryPickUpItem(GetActor(217), GetLevelDataValue(5, 0));
    end;
}

event_33(arg0, arg1) {
    TryPickUpItem(GetActor(218), GetLevelDataValue(5, 0));
    end;
}

event_34(arg0, arg1) {
    TryPickUpItem(GetActor(219), GetLevelDataValue(5, 0));
    end;
}

event_35(arg0, arg1) {
    TryPickUpItem(GetActor(220), GetLevelDataValue(5, 0));
    end;
}

event_36(arg0, arg1) {
    var local_4, local_5, local_6, local_7, local_8;
    if (CheckMusicEnabled()) {
        DispatchOneArgByFlag1(12, 1);
    }
    SetLevelDataField0x85F8(69);
    sub_02185();
    SetSkyDomePosition(40.0f, 0, 38.0f);
    QueueActorSpawnB(GetActor(10), 70);
    QueueActorSpawnB(GetActor(11), 70);
    QueueActorSpawnB(GetActor(12), 70);
    QueueActorSpawnB(GetActor(13), 70);
    QueueActorSpawnB(GetActor(14), 70);
    QueueActorSpawnB(GetActor(15), 70);
    QueueActorSpawnB(GetActor(16), 70);
    sub_0B800();
    local_7 = InitSwitch(100, 50, 51, 66);
    local_8 = sub_00B29(local_7);
    SetActorExtraDataIntField0x74(local_7, local_8);
    ForwardParams3_3(local_7, 225, 2.5f);
    SetBitFlagOnIndirectPtr1(GetActor(251), 64);
    sub_0163F(52, 55);
    InitBlackHolePair(58, 59, 60, 61, 62, 63);
    SetBlackHoleLaunchSpeed(GetActor(58), 2.15f);
    SetBlackHoleLaunchSpeed(GetActor(61), 1.0f);
    InitSlimy(GetActor(75), 61, 26032);
    InitSlimy(GetActor(76), 61, 26619);
    SetActorExtraDataFloatField0x78(GetActor(75), 3.1f);
    SetActorExtraDataFloatField0x78(GetActor(76), 3.1f);
    ForwardSpawnParams(GetActor(75), 34.5f, 35.0f, 3.0f, 60.0f, 0, 0, 0);
    ForwardSpawnParams(GetActor(76), 49.0f, 42.0f, 2.9f, 60.0f, 0, 0, 0);
    SetActorExtraDataField0x1CPacked(GetActor(80), 100);
    SetBitFlagOnIndirectPtr1(GetActor(80), 64 | 0x20000000);
    SetActorExtraDataField0x1CPacked(GetActor(81), 100);
    SetActorExtraDataField0x1CPacked(GetActor(82), 100);
    SetActorExtraDataField0x1CPacked(GetActor(83), 100);
    SetActorExtraDataField0x1CPacked(GetActor(84), 100);
    SetActorExtraDataField0x1CPacked(GetActor(85), 100);
    SetActorExtraDataField0x1CPacked(GetActor(86), 100);
    SetActorExtraDataField0x1CPacked(GetActor(88), 100);
    SetActorExtraDataField0x1CPacked(GetActor(89), 100);
    SetActorExtraDataField0x1CPacked(GetActor(91), 100);
    SetActorExtraDataField0x1CPacked(GetActor(92), 100);
    SetActorExtraDataField0x1CPacked(GetActor(93), 100);
    SetActorExtraDataField0x1CPacked(GetActor(94), 100);
    SetActorExtraDataField0x1CPacked(GetActor(95), 100);
    SetActorExtraDataField0x1CPacked(GetActor(96), 100);
    SetActorExtraDataField0x1CPacked(GetActor(97), 100);
    SetActorExtraDataField0x1CPacked(GetActor(98), 100);
    SetActorExtraDataField0x1CPacked(GetActor(99), 100);
    SetActorExtraDataField0x1CPacked(GetActor(155), 100);
    SetActorExtraDataField0x1CPacked(GetActor(156), 100);
    SetActorExtraDataBitFlag0x1F(GetActor(81));
    SetActorExtraDataBitFlag0x1F(GetActor(82));
    SetActorExtraDataBitFlag0x1F(GetActor(83));
    SetActorExtraDataBitFlag0x1F(GetActor(84));
    SetActorExtraDataBitFlag0x1F(GetActor(85));
    SetActorExtraDataBitFlag0x1F(GetActor(86));
    SetActorExtraDataBitFlag0x1F(GetActor(88));
    SetActorExtraDataBitFlag0x1F(GetActor(89));
    SetActorExtraDataBitFlag0x1F(GetActor(91));
    SetActorExtraDataBitFlag0x1F(GetActor(92));
    SetActorExtraDataBitFlag0x1F(GetActor(93));
    SetActorExtraDataBitFlag0x1F(GetActor(94));
    SetActorExtraDataBitFlag0x1F(GetActor(95));
    SetActorExtraDataBitFlag0x1F(GetActor(96));
    SetActorExtraDataBitFlag0x1F(GetActor(97));
    SetActorExtraDataBitFlag0x1F(GetActor(98));
    SetActorExtraDataBitFlag0x1F(GetActor(99));
    SetActorExtraDataBitFlag0x1F(GetActor(155));
    SetActorExtraDataBitFlag0x1F(GetActor(156));
    SetBitFlagOnIndirectPtr1(GetActor(81), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(82), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(83), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(84), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(85), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(86), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(88), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(89), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(91), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(92), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(93), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(94), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(95), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(96), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(97), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(98), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(99), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(155), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(156), 64 | 0x20000000);
    SetActorExtraDataField0x1CPacked(GetActor(87), 200);
    SetActorExtraDataField0x1CPacked(GetActor(106), 10);
    SetActorExtraDataField0x1CPacked(GetActor(107), 100);
    SetActorExtraDataField0x1CPacked(GetActor(108), 100);
    SetActorExtraDataField0x1CPacked(GetActor(109), 10);
    SetActorExtraDataField0x1CPacked(GetActor(110), 100);
    SetActorExtraDataField0x1CPacked(GetActor(111), 100);
    SetActorExtraDataField0x1CPacked(GetActor(112), 10);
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
    SetActorExtraDataField0x1CPacked(GetActor(135), 50);
    SetActorExtraDataField0x1CPacked(GetActor(136), 50);
    SetActorExtraDataField0x1CPacked(GetActor(159), 50);
    SetActorExtraDataField0x1CPacked(GetActor(160), 50);
    SetActorExtraDataField0x1CPacked(GetActor(161), 50);
    SetActorExtraDataField0x1CPacked(GetActor(162), 50);
    SetActorExtraDataField0x1CPacked(GetActor(163), 50);
    SetActorExtraDataField0x1CPacked(GetActor(164), 50);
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
    SetActorExtraDataField0x1CPacked(GetActor(179), 50);
    SetActorExtraDataField0x1CPacked(GetActor(256), 50);
    SetActorExtraDataField0x1CPacked(GetActor(257), 50);
    SetActorExtraDataField0x1CPacked(GetActor(258), 50);
    SetActorExtraDataField0x1CPacked(GetActor(259), 50);
    SetActorExtraDataField0x1CPacked(GetActor(77), 100);
    SetActorExtraDataField0x1CPacked(GetActor(78), 100);
    SetActorExtraDataField0x1CPacked(GetActor(79), 100);
    SetBitFlagOnIndirectPtr1(GetActor(77), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(78), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(79), 64 | 0x20000000);
    local_5 = GetLevelDataValue(10, 0);
    local_6 = GetLevelDataValue(9, 0);
    if (local_5 == 1 && local_6 == 2 || local_5 == 2 && local_6 == 1) {
        ClearBitFlagOnIndirectPtr1(GetActor(79), 64 | 0x20000000);
    } else if (local_5 == 1 && local_6 == 3 || local_5 == 3 && local_6 == 1) {
        ClearBitFlagOnIndirectPtr1(GetActor(78), 64 | 0x20000000);
    } else if (local_5 == 2 && local_6 == 3 || local_5 == 3 && local_6 == 2) {
        ClearBitFlagOnIndirectPtr1(GetActor(77), 64 | 0x20000000);
    }
    ConfigureActorFromCtx(GetActor(68), 1.7f, 5.0f, 0.25f);
    ConfigureActorFromCtx(GetActor(69), 1.7f, 5.0f, 0.25f);
    InitActorCollisionShapeAndLevelExitCallback(137, ForwardFloatAdd(2.0f, 0.05f), 4.2f);
    InitActorCollisionShapeAndLevelExitCallback(138, ForwardFloatAdd(2.0f, 0.05f), 3.7f);
    InitActorCollisionShapeAndLevelExitCallback(139, ForwardFloatAdd(2.0f, 0.05f), 3.9f);
    InitActorCollisionShapeAndLevelExitCallback(140, ForwardFloatAdd(2.0f, 0.05f), 4.0f);
    InitActorCollisionShapeAndLevelExitCallback(141, ForwardFloatAdd(2.0f, 0.05f), 4.0f);
    InitActorCollisionShapeAndLevelExitCallback(142, ForwardFloatAdd(2.0f, 0.05f), 3.9f);
    InitActorCollisionShapeAndLevelExitCallback(143, ForwardFloatAdd(1.5f, 0.05f), 3.2f);
    InitActorCollisionShapeAndLevelExitCallback(144, ForwardFloatAdd(2.0f, 0.05f), 3.5f);
    InitActorCollisionShapeAndLevelExitCallback(145, ForwardFloatAdd(2.0f, 0.05f), 4.1f);
    InitActorCollisionShapeAndLevelExitCallback(154, ForwardFloatAdd(1.5f, 0.05f), 3.2f);
    InitActorCollisionShapeAndLevelExitCallback(157, ForwardFloatAdd(2.0f, 0.05f), 4.1f);
    InitActorCollisionShapeAndLevelExitCallback(158, ForwardFloatAdd(1.5f, 0.05f), 4.0f);
    InitActorCollisionShapeAndLevelExitCallback(191, ForwardFloatAdd(1.5f, 0.05f), 4.0f);
    InitActorCollisionShapeAndLevelExitCallback(192, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(193, ForwardFloatAdd(1.5f, 0.05f), 4.2f);
    local_4 = SetResultToSmallRandom() % 2 + 1;
    LoadPickedActors(64, local_4);
    if (local_4 == 1) {
        SetBitFlagOnIndirectPtr1(GetActor(65), 64 | 0x20000000);
    }
    PushCandidateActor(GetActor(140));
    PushCandidateActor(GetActor(141));
    PushCandidateActor(GetActor(192));
    PushCandidateActor(GetActor(193));
    PlaceActorsAtRandomCandidates(local_4);
    sub_030A3();
    SpawnGimmickModels();
    InitMysterySpace(146, 240, 2.0f);
    InitMysterySpace(147, 241, 1.0f);
    InitMysterySpace(148, 242, 2.0f);
    InitMysterySpace(149, 243, 2.0f);
    InitMysterySpace(150, 244, 2.0f);
    InitMysterySpace(151, 245, 2.0f);
    InitMysterySpace(152, 246, 2.0f);
    InitMysterySpace(153, 247, 2.0f);
    InitMysterySpace(194, 248, 2.0f);
    InitMysterySpace(195, 249, 2.0f);
    InitMysterySpace(196, 250, 2.0f);
    InitMysterySpace(277, 278, 2.0f);
    sub_0073E();
    sub_0168B(GetActor(146));
    sub_0168B(GetActor(147));
    sub_0168B(GetActor(148));
    sub_0168B(GetActor(149));
    sub_0168B(GetActor(150));
    sub_0168B(GetActor(151));
    sub_0168B(GetActor(152));
    sub_0168B(GetActor(153));
    sub_0168B(GetActor(194));
    sub_0168B(GetActor(195));
    sub_0168B(GetActor(196));
    sub_0168B(GetActor(277));
    SetBitFlagOnIndirectPtr1(GetActor(188), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(189), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(190), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(200), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(271), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(287), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(288), 8192);
    ForwardSpawnParams1(GetActor(182), GetActor(185), 27919, 40.0f, 45.0f);
    ForwardSpawnParams1(GetActor(183), GetActor(186), 27919, 40.5f, 61.5f);
    ForwardSpawnParams1(GetActor(184), GetActor(187), 27919, 43.0f, 58.0f);
    ForwardSpawnParams1(GetActor(198), GetActor(199), 27919, 45.0f, 39.0f);
    ForwardSpawnParams1(GetActor(269), GetActor(270), 27919, 59.0f, 30.0f);
    ForwardSpawnParams1(GetActor(283), GetActor(285), 27919, 49.0f, 30.5f);
    ForwardSpawnParams1(GetActor(284), GetActor(286), 27919, 27.5f, 40.0f);
    SetActorExtraDataFloatFields0x3CAnd0x40(GetActor(185), 1.3f, -45.0f);
    SetActorExtraDataFloatFields0x3CAnd0x40(GetActor(186), 1.7f, -45.0f);
    SetActorExtraDataFloatFields0x3CAnd0x40(GetActor(187), 1.9f, -45.0f);
    SetActorExtraDataFloatFields0x3CAnd0x40(GetActor(199), 1.5f, -45.0f);
    SetActorExtraDataFloatFields0x3CAnd0x40(GetActor(270), 1.9f, -45.0f);
    SetActorExtraDataFloatFields0x3CAnd0x40(GetActor(285), 1.9f, -45.0f);
    SetActorExtraDataFloatFields0x3CAnd0x40(GetActor(286), 1.5f, -45.0f);
    ResetLinkedActorList(GetActor(201), GetActor(202), GetActor(221), GetActor(202));
    InitActorCode37Link(GetActor(221), GetActor(202));
    InitActorCode37Link(GetActor(222), GetActor(203));
    InitActorCode37Link(GetActor(223), GetActor(204));
    InitActorCode37Link(GetActor(224), GetActor(205));
    InitActorCode37Link(GetActor(225), GetActor(206));
    InitActorCode37Link(GetActor(226), GetActor(207));
    InitActorCode37Link(GetActor(227), GetActor(208));
    InitActorCode37Link(GetActor(228), GetActor(209));
    InitActorCode37Link(GetActor(229), GetActor(210));
    InitActorCode37Link(GetActor(230), GetActor(211));
    InitActorCode37Link(GetActor(231), GetActor(212));
    InitActorCode37Link(GetActor(232), GetActor(213));
    InitActorCode37Link(GetActor(233), GetActor(214));
    InitActorCode37Link(GetActor(234), GetActor(215));
    InitActorCode37Link(GetActor(235), GetActor(216));
    InitActorCode37Link(GetActor(236), GetActor(217));
    InitActorCode37Link(GetActor(237), GetActor(218));
    InitActorCode37Link(GetActor(238), GetActor(219));
    InitActorCode37Link(GetActor(239), GetActor(220));
    sub_011D4(272);
    InitFly(273, 0, 0);
    sub_011D4(275);
    sub_011D4(276);
    sub_011D4(279);
    sub_011D4(280);
    sub_011D4(281);
    sub_011D4(282);
    end;
}

sub_086B5() {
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

sub_0871B(arg0) {
    var local_2, local_3, local_4;
    if (arg0 >= 0) {
        DispatchLevelDataField(24, arg0);
        local_2 = ForwardLevelDataParams3(arg0, 0);
        local_3 = ForwardLevelDataParams3(arg0, 1);
        local_4 = ForwardLevelDataParams3(arg0, 2);
        ForwardVec3(local_2, local_3, local_4);
        sub_08D86();
    } else {
        ForwardVec3FromLevelData();
        DispatchLevelDataField(24, -1);
        sub_092BE();
    }
    DispatchLevelDataField(20, 0);
    return;
}

sub_08786(arg0) {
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

sub_087D9(arg0) {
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

sub_088A3(arg0) {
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

sub_088ED(arg0) {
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
                if (!(!sub_08786(local_7))) {
                    local_6 = DispatchLevelDataField(9, 0);
                    if (local_5 >= local_6 && sub_08CB6()) {
                        local_7 = sub_088A3(local_6) + sub_087D9(local_7);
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

sub_089E5(arg0) {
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
                    if (sub_08CB6()) {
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

sub_08B64(arg0) {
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

sub_08C30() {
    var local_2, local_3, local_4;
    local_3 = DispatchLevelDataField(18, 0);
    local_4 = DispatchLevelDataField(15, 0);
    if (local_3 > local_4) {
        if (ForwardFloatMul(local_4, 0.5f) > DispatchLevelDataField(12, 0)) {
            sub_092BE();
            g[4101] = DispatchLevelDataField(12, 0);
            if (ForwardFloatMul(local_4, 0.5f) < g[4101]) {
                if (sub_08D86()) {
                    return 1;
                }
            }
        } else {
            local_2 = sub_08D86();
        }
    } else {
        local_2 = 0;
    }
    return local_2;
}

sub_08CB6() {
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
        sub_090F7();
        local_3 = sub_08FA2();
    }
    DispatchLevelDataField(4, local_5);
    DispatchLevelDataField(5, local_6);
    local_2 = local_3;
    return local_2;
}

sub_08D86() {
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
        sub_090F7();
        sub_08E1D();
        sub_091B8();
        CloseEventMessageWidget();
    }
    CloseEventMessageWidget();
    return;
}

sub_08E1D() {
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
        sub_090CF(g[4101]);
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
            sub_09248();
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

sub_090CF(arg0) {
    var local_2;
    local_2 = DispatchLevelDataField(0, 0);
    if (fabsf(local_2) >= 0.5f) {
        DispatchLevelDataField(6, local_2);
    }
    return;
}

sub_090F7() {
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

sub_091B8() {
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

sub_09248() {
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
            goto L092B2;
        }
        if (local_2 < g[4097]) {
            goto L092B2;
        }
        local_3 += 1;
    } while (local_3 < 30);
    local_5 = local_6;
L092B2:
    DispatchLevelDataField(4, local_5);
    return;
}

sub_092BE() {
    var local_2, local_3, local_4, local_5;
    g[4097] = DispatchLevelDataField(9, 0);
    g[4101] = DispatchLevelDataField(12, 0);
    local_2 = g[4101];
    local_4 = DispatchLevelDataField(1, 0);
    do {
        local_3 = local_2;
        local_5 = local_4;
        local_4 = DispatchLevelDataField(7, -1.0f);
        sub_090CF(local_2);
        DispatchLevelDataField(21, 0);
        local_2 = DispatchLevelDataField(12, 0);
    } while (local_2 > local_3 && local_2 < g[4097]);
    DispatchLevelDataField(4, local_5);
    return;
}

event_37(arg0, arg1) {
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
        if (!sub_08C30()) {
            local_2 = sub_088ED(10.0f);
        }
        break;
    case 1:
        if (!sub_08C30()) {
            local_2 = sub_088ED(10.0f);
        }
        break;
    case 2:
        if (!sub_08C30()) {
            local_2 = sub_088ED(10.0f);
        }
        break;
    case 3:
        if (!sub_08C30()) {
            local_2 = sub_088ED(10.0f);
        }
        break;
    case 4:
        if (!sub_08C30()) {
            local_2 = sub_088ED(10.0f);
        }
        break;
    case 5:
        if (!sub_08C30()) {
            local_2 = sub_088ED(10.0f);
        }
        break;
    case 6:
        if (!sub_08C30()) {
            local_2 = sub_08B64(10.0f);
        }
        break;
    case 7:
        if (!sub_08C30()) {
            local_2 = sub_08B64(10.0f);
        }
        break;
    }
    sub_0871B(1 | HI);
    end;
}

event_38(arg0, arg1) {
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
        if (!sub_08C30()) {
            local_2 = sub_088ED(10.0f);
        }
        break;
    case 1:
        if (!sub_08C30()) {
            local_2 = sub_088ED(10.0f);
        }
        break;
    case 2:
        if (!sub_08C30()) {
            local_2 = sub_088ED(10.0f);
        }
        break;
    case 3:
        if (!sub_08C30()) {
            local_2 = sub_088ED(10.0f);
        }
        break;
    case 4:
        if (!sub_08C30()) {
            local_2 = sub_088ED(10.0f);
        }
        break;
    case 5:
        if (!sub_08C30()) {
            local_2 = sub_088ED(10.0f);
        }
        break;
    case 6:
        if (!sub_08C30()) {
            local_2 = sub_08B64(10.0f);
        }
        break;
    case 7:
        if (!sub_08C30()) {
            local_2 = sub_08B64(10.0f);
        }
        break;
    }
    sub_0871B(1 | HI);
    end;
}

event_39(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.94f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 1015;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1000;
    g[4108] = 0;
    sub_086B5();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        DispatchLevelDataField(30, 0.93f);
        g[4108] = 0;
        local_2 = sub_088ED(180.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_088ED(90.0f);
        break;
    case 2:
        DispatchLevelDataField(30, ForwardFloatAdd(0.9f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
        g[4108] = 10.0f;
        local_2 = sub_088ED(45.0f);
        break;
    case 3:
        local_2 = sub_088ED(45.0f);
        break;
    case 4:
        local_2 = sub_088ED(30.0f);
        break;
    case 5:
        local_2 = sub_088ED(30.0f);
        break;
    case 6:
        local_2 = sub_08B64(15.0f);
        break;
    case 7:
        local_2 = sub_08B64(15.0f);
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_0871B(local_2);
    end;
}

event_40(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 1025;
    g[4104] = 1015;
    g[4105] = 1030;
    g[4106] = 1020;
    g[4107] = 1000;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_088ED(90.0f);
        break;
    case 1:
        DispatchLevelDataField(30, ForwardFloatAdd(0.9f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
        g[4108] = 10.0f;
        local_2 = sub_088ED(45.0f);
        break;
    case 2:
        g[4108] = 10.0f;
        local_2 = sub_088ED(45.0f);
        break;
    case 3:
        DispatchLevelDataField(30, ForwardFloatAdd(0.86f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
        g[4108] = 10.0f;
        local_2 = sub_088ED(45.0f);
        break;
    case 4:
        g[4108] = 10.0f;
        if (!sub_08C30()) {
            local_2 = sub_088ED(45.0f);
        }
        break;
    case 5:
        g[4108] = 10.0f;
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    case 6:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    case 7:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_0871B(local_2);
    end;
}

event_41(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 1025;
    g[4104] = 1015;
    g[4105] = 1030;
    g[4106] = 1020;
    g[4107] = 1000;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_088ED(90.0f);
        break;
    case 1:
        local_2 = sub_088ED(45.0f);
        break;
    case 2:
        local_2 = sub_088ED(45.0f);
        break;
    case 3:
        local_2 = sub_088ED(45.0f);
        break;
    case 4:
        if (!sub_08C30()) {
            local_2 = sub_088ED(45.0f);
        }
        break;
    case 5:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    case 6:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    case 7:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_0871B(local_2);
    end;
}

event_42(arg0, arg1) {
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
        local_2 = sub_088ED(80.0f);
        break;
    case 1:
        local_2 = sub_088ED(180.0f);
        break;
    case 2:
        local_2 = sub_088ED(180.0f);
        break;
    case 3:
        if (!sub_08C30()) {
            local_2 = sub_08B64(20.0f);
        }
        break;
    case 4:
        if (!sub_08C30()) {
            local_2 = sub_08B64(10.0f);
        }
        break;
    case 5:
        if (!sub_08C30()) {
            local_2 = sub_08B64(10.0f);
        }
        break;
    case 6:
        if (!sub_08C30()) {
            local_2 = sub_08B64(10.0f);
        }
        break;
    case 7:
        if (!sub_08C30()) {
            local_2 = sub_08B64(180.0f);
        }
        break;
    }
    sub_0871B(local_2);
    end;
}

event_43(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 0;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 10 + 11);
        local_2 = sub_088ED(50.0f);
        break;
    case 1:
        if (!sub_08C30()) {
            local_2 = sub_089E5(30.0f);
        }
        break;
    case 2:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    case 3:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    case 4:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    case 5:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    case 6:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    case 7:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    }
    sub_0871B(local_2);
    end;
}

event_44(arg0, arg1) {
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
    sub_086B5();
    local_3 = GetLevelDataValue(11, 0);
    if (local_3 >= 2) {
        if (GetLevelDataValue(13, arg0) + 700 < g[4110]) {
            ForwardArraySlotField0x9C(arg0, 37696);
            sub_09340(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 10 + 4);
        local_2 = sub_088ED(90.0f);
        break;
    case 1:
        local_2 = sub_088ED(60.0f);
        break;
    case 2:
        local_2 = sub_088ED(45.0f);
        break;
    case 3:
        local_2 = sub_088ED(30.0f);
        break;
    case 4:
        if (!sub_08C30()) {
            local_2 = sub_08B64(20.0f);
        }
        break;
    case 5:
        if (!sub_08C30()) {
            local_2 = sub_08B64(10.0f);
        }
        break;
    case 6:
        if (!sub_08C30()) {
            local_2 = sub_08B64(10.0f);
        }
        break;
    case 7:
        if (!sub_08C30()) {
            local_2 = sub_08B64(180.0f);
        }
        break;
    }
    sub_0871B(local_2);
    end;
}

event_45(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1025;
    g[4103] = 1029;
    g[4104] = 1015;
    g[4105] = 1030;
    g[4106] = 1020;
    g[4107] = 1000;
    g[4108] = 0;
    sub_086B5();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_088ED(60.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_088ED(60.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_088ED(180.0f);
        break;
    case 3:
        g[4108] = 3.0f;
        local_2 = sub_088ED(180.0f);
        break;
    case 4:
        local_2 = sub_088ED(1.0f);
        break;
    case 5:
        local_2 = sub_088ED(1.0f);
        break;
    case 6:
        local_2 = sub_088ED(1.0f);
        break;
    case 7:
        local_2 = sub_088ED(1.0f);
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_0871B(local_2);
    end;
}

event_46(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1011;
    g[4103] = 1029;
    g[4104] = 1015;
    g[4105] = 1030;
    g[4106] = 1020;
    g[4107] = 1000;
    g[4108] = 0;
    sub_086B5();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        DispatchLevelDataField(30, 0.99f);
        g[4108] = 0;
        local_2 = sub_088ED(60.0f);
        break;
    case 1:
        DispatchLevelDataField(30, ForwardFloatAdd(0.95f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.04f)));
        g[4108] = 10.0f;
        local_2 = sub_088ED(140.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_088ED(45.0f);
        break;
    case 3:
        local_2 = sub_088ED(180.0f);
        break;
    case 4:
        local_2 = sub_088ED(180.0f);
        break;
    case 5:
        DispatchLevelDataField(30, 0.99f);
        local_2 = sub_088ED(1.0f);
        break;
    case 6:
        DispatchLevelDataField(30, 0.99f);
        local_2 = sub_088ED(1.0f);
        break;
    case 7:
        DispatchLevelDataField(30, 0.99f);
        local_2 = sub_088ED(1.0f);
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_0871B(local_2);
    end;
}

event_47(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1004;
    g[4103] = 1011;
    g[4104] = 1015;
    g[4105] = 1030;
    g[4106] = 1020;
    g[4107] = 1000;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 25.0f;
        local_2 = sub_088ED(60.0f);
        break;
    case 1:
        local_2 = sub_088ED(60.0f);
        break;
    case 2:
        local_2 = sub_088ED(30.0f);
        break;
    case 3:
        g[4108] = 0;
        local_2 = sub_088ED(180.0f);
        break;
    case 4:
        g[4108] = 0;
        local_2 = sub_088ED(1.0f);
        break;
    case 5:
        g[4108] = 0;
        local_2 = sub_088ED(1.0f);
        break;
    case 6:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    case 7:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    }
    sub_0871B(local_2);
    end;
}

event_48(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.99f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1000;
    g[4108] = 0;
    sub_086B5();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_088ED(90.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_088ED(20.0f);
        break;
    case 2:
        if (!sub_08C30()) {
            local_2 = sub_088ED(20.0f);
        }
        break;
    case 3:
        if (!sub_08C30()) {
            local_2 = sub_088ED(15.0f);
        }
        break;
    case 4:
        if (!sub_08C30()) {
            local_2 = sub_088ED(15.0f);
        }
        break;
    case 5:
        if (!sub_08C30()) {
            local_2 = sub_088ED(15.0f);
        }
        break;
    case 6:
        if (!sub_08C30()) {
            local_2 = sub_088ED(15.0f);
        }
        break;
    case 7:
        if (!sub_08C30()) {
            local_2 = sub_088ED(10.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_0871B(local_2);
    end;
}

event_49(arg0, arg1) {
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
        local_2 = sub_088ED(80.0f);
        break;
    case 1:
        local_2 = sub_088ED(180.0f);
        break;
    case 2:
        local_2 = sub_088ED(180.0f);
        break;
    case 3:
        if (!sub_08C30()) {
            local_2 = sub_08B64(20.0f);
        }
        break;
    case 4:
        if (!sub_08C30()) {
            local_2 = sub_08B64(10.0f);
        }
        break;
    case 5:
        if (!sub_08C30()) {
            local_2 = sub_08B64(10.0f);
        }
        break;
    case 6:
        if (!sub_08C30()) {
            local_2 = sub_08B64(10.0f);
        }
        break;
    case 7:
        if (!sub_08C30()) {
            local_2 = sub_08B64(180.0f);
        }
        break;
    }
    sub_0871B(local_2);
    end;
}

event_50(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 1025;
    g[4104] = 1015;
    g[4105] = 1030;
    g[4106] = 1020;
    g[4107] = 1000;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 20.0f;
        local_2 = sub_088ED(90.0f);
        break;
    case 1:
        g[4108] = 20.0f;
        local_2 = sub_088ED(30.0f);
        break;
    case 2:
        g[4108] = 10.0f;
        local_2 = sub_088ED(90.0f);
        break;
    case 3:
        local_2 = sub_088ED(30.0f);
        break;
    case 4:
        if (!sub_08C30()) {
            local_2 = sub_088ED(45.0f);
        }
        break;
    case 5:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    case 6:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    case 7:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_0871B(local_2);
    end;
}

event_51(arg0, arg1) {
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
    g[4107] = 1020;
    g[4108] = 0;
    sub_086B5();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_088ED(90.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_088ED(180.0f);
        break;
    case 2:
        local_2 = sub_088ED(180.0f);
        break;
    case 3:
        local_2 = sub_088ED(1.0f);
        break;
    case 4:
        local_2 = sub_088ED(1.0f);
        break;
    case 5:
        local_2 = sub_088ED(1.0f);
        break;
    case 6:
        local_2 = sub_088ED(1.0f);
        break;
    case 7:
        local_2 = sub_088ED(1.0f);
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_0871B(local_2);
    end;
}

event_52(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1004;
    g[4103] = 1005;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 1020;
    g[4108] = 0;
    sub_086B5();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_088ED(90.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_088ED(90.0f);
        break;
    case 2:
        local_2 = sub_088ED(180.0f);
        break;
    case 3:
        local_2 = sub_088ED(1.0f);
        break;
    case 4:
        local_2 = sub_088ED(1.0f);
        break;
    case 5:
        local_2 = sub_088ED(1.0f);
        break;
    case 6:
        local_2 = sub_088ED(1.0f);
        break;
    case 7:
        local_2 = sub_088ED(1.0f);
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_0871B(local_2);
    end;
}

event_53(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 1025;
    g[4104] = 1015;
    g[4105] = 1030;
    g[4106] = 1020;
    g[4107] = 1000;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_088ED(90.0f);
        break;
    case 1:
        DispatchLevelDataField(30, ForwardFloatAdd(0.92f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
        local_2 = sub_088ED(45.0f);
        break;
    case 2:
        local_2 = sub_088ED(45.0f);
        break;
    case 3:
        local_2 = sub_088ED(180.0f);
        break;
    case 4:
        local_2 = sub_088ED(1.0f);
        break;
    case 5:
        local_2 = sub_088ED(1.0f);
        break;
    case 6:
        local_2 = sub_088ED(1.0f);
        break;
    case 7:
        local_2 = sub_088ED(1.0f);
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_0871B(local_2);
    end;
}

event_54(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 1025;
    g[4104] = 1015;
    g[4105] = 1030;
    g[4106] = 1020;
    g[4107] = 1000;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_088ED(90.0f);
        break;
    case 1:
        DispatchLevelDataField(30, 0.9f);
        local_2 = sub_088ED(45.0f);
        break;
    case 2:
        local_2 = sub_088ED(45.0f);
        break;
    case 3:
        local_2 = sub_088ED(180.0f);
        break;
    case 4:
        local_2 = sub_088ED(1.0f);
        break;
    case 5:
        local_2 = sub_088ED(1.0f);
        break;
    case 6:
        local_2 = sub_088ED(1.0f);
        break;
    case 7:
        local_2 = sub_088ED(1.0f);
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_0871B(local_2);
    end;
}

event_55(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 1005;
    g[4106] = 1020;
    g[4107] = 0;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_088ED(60.0f);
        break;
    case 1:
        g[4108] = 15.0f;
        local_2 = sub_088ED(120.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_088ED(60.0f);
        break;
    case 3:
        g[4108] = 0;
        local_2 = sub_088ED(1.0f);
        break;
    case 4:
        g[4108] = 0;
        local_2 = sub_088ED(1.0f);
        break;
    case 5:
        g[4108] = 0;
        local_2 = sub_088ED(1.0f);
        break;
    case 6:
        g[4108] = 0;
        local_2 = sub_088ED(1.0f);
        break;
    case 7:
        g[4108] = 0;
        local_2 = sub_088ED(1.0f);
        break;
    }
    sub_0871B(local_2);
    end;
}

event_56(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1015;
    g[4107] = 1029;
    g[4108] = 0;
    sub_086B5();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_088ED(180.0f);
        break;
    case 1:
        g[4108] = 5.0f;
        local_2 = sub_088ED(90.0f);
        break;
    case 2:
        g[4108] = 2.0f;
        local_2 = sub_088ED(90.0f);
        break;
    case 3:
        if (!sub_08C30()) {
            local_2 = sub_088ED(45.0f);
        }
        break;
    case 4:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    case 5:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    case 6:
        if (!sub_08C30()) {
            local_2 = sub_088ED(1.0f);
        }
        break;
    case 7:
        if (!sub_08C30()) {
            local_2 = sub_088ED(1.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_0871B(local_2);
    end;
}

event_57(arg0, arg1) {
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
    g[4107] = 1030;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_088ED(30.0f);
        break;
    case 1:
        local_2 = sub_088ED(30.0f);
        break;
    case 2:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    case 3:
        if (!sub_08C30()) {
            local_2 = sub_088ED(25.0f);
        }
        break;
    case 4:
        if (!sub_08C30()) {
            local_2 = sub_088ED(25.0f);
        }
        break;
    case 5:
        if (!sub_08C30()) {
            local_2 = sub_088ED(20.0f);
        }
        break;
    case 6:
        if (!sub_08C30()) {
            local_2 = sub_088ED(20.0f);
        }
        break;
    case 7:
        if (!sub_08C30()) {
            local_2 = sub_088ED(20.0f);
        }
        break;
    }
    sub_0871B(local_2);
    end;
}

event_58(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1007;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1000;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_088ED(30.0f);
        break;
    case 1:
        local_2 = sub_088ED(30.0f);
        break;
    case 2:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    case 3:
        if (!sub_08C30()) {
            local_2 = sub_088ED(25.0f);
        }
        break;
    case 4:
        if (!sub_08C30()) {
            local_2 = sub_088ED(25.0f);
        }
        break;
    case 5:
        if (!sub_08C30()) {
            local_2 = sub_088ED(20.0f);
        }
        break;
    case 6:
        if (!sub_08C30()) {
            local_2 = sub_088ED(20.0f);
        }
        break;
    case 7:
        if (!sub_08C30()) {
            local_2 = sub_088ED(20.0f);
        }
        break;
    }
    sub_0871B(local_2);
    end;
}

event_59(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1020;
    g[4103] = 1015;
    g[4104] = 1029;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 1025;
    g[4108] = 0;
    sub_086B5();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_088ED(90.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_088ED(90.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_088ED(180.0f);
        break;
    case 3:
        g[4108] = 18.0f;
        local_2 = sub_088ED(15.0f);
        break;
    case 4:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    case 5:
        if (!sub_08C30()) {
            local_2 = sub_088ED(20.0f);
        }
        break;
    case 6:
        if (!sub_08C30()) {
            local_2 = sub_088ED(15.0f);
        }
        break;
    case 7:
        if (!sub_08C30()) {
            local_2 = sub_088ED(15.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_0871B(local_2);
    end;
}

event_60(arg0, arg1) {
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
        local_2 = sub_088ED(180.0f);
        break;
    case 1:
        local_2 = sub_088ED(180.0f);
        break;
    case 2:
        local_2 = sub_088ED(180.0f);
        break;
    case 3:
        if (!sub_08C30()) {
            local_2 = sub_08B64(20.0f);
        }
        break;
    case 4:
        if (!sub_08C30()) {
            local_2 = sub_08B64(10.0f);
        }
        break;
    case 5:
        if (!sub_08C30()) {
            local_2 = sub_08B64(10.0f);
        }
        break;
    case 6:
        if (!sub_08C30()) {
            local_2 = sub_08B64(10.0f);
        }
        break;
    case 7:
        if (!sub_08C30()) {
            local_2 = sub_08B64(180.0f);
        }
        break;
    }
    sub_0871B(local_2);
    end;
}

event_61(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 1025;
    g[4104] = 1015;
    g[4105] = 1030;
    g[4106] = 1020;
    g[4107] = 1000;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_088ED(90.0f);
        break;
    case 1:
        local_2 = sub_088ED(45.0f);
        break;
    case 2:
        DispatchLevelDataField(30, ForwardFloatAdd(0.94f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
        local_2 = sub_088ED(45.0f);
        break;
    case 3:
        local_2 = sub_088ED(45.0f);
        break;
    case 4:
        if (!sub_08C30()) {
            local_2 = sub_088ED(45.0f);
        }
        break;
    case 5:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    case 6:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    case 7:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_0871B(local_2);
    end;
}

event_62(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 0;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(5.0f);
        local_2 = sub_088ED(50.0f);
        break;
    case 1:
        DispatchLevelDataField(30, ForwardFloatAdd(0.9f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.08f)));
        local_2 = sub_089E5(30.0f);
        break;
    case 2:
        DispatchLevelDataField(30, ForwardFloatAdd(0.9f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.08f)));
        local_2 = sub_088ED(30.0f);
        break;
    case 3:
        local_2 = sub_088ED(30.0f);
        break;
    case 4:
        local_2 = sub_088ED(30.0f);
        break;
    case 5:
        local_2 = sub_088ED(30.0f);
        break;
    case 6:
        local_2 = sub_088ED(30.0f);
        break;
    case 7:
        if (!sub_08C30()) {
            local_2 = sub_088ED(30.0f);
        }
        break;
    }
    sub_0871B(local_2);
    end;
}

sub_0B800() {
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
                    local_5 = 38773;
                    break;
                case 1:
                    local_5 = 38773;
                    break;
                case 2:
                    local_5 = 39940;
                    break;
                case 3:
                    local_5 = 38385;
                    break;
                case 4:
                    local_5 = 38385;
                    break;
                case 5:
                    local_5 = 39940;
                    break;
                case 6:
                    local_5 = 38385;
                    break;
                case 7:
                    local_5 = 38773;
                    break;
                case 8:
                    local_5 = 39940;
                    break;
                case 9:
                    local_5 = 38385;
                    break;
                case 10:
                    local_5 = 38773;
                    break;
                case 11:
                    local_5 = 38773;
                    break;
                case 12:
                    local_5 = 38385;
                    break;
                case 13:
                    local_5 = 39940;
                    break;
                case 14:
                    local_5 = 38773;
                    break;
                case 15:
                    local_5 = 38773;
                    break;
                case 16:
                    local_5 = 39940;
                    break;
                case 17:
                    local_5 = 38773;
                    break;
                case 18:
                    local_5 = 38773;
                    break;
                case 19:
                    local_5 = 39940;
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
                    local_5 = 40693;
                    break;
                case 1:
                    local_5 = 40693;
                    break;
                case 2:
                    local_5 = 41459;
                    break;
                case 3:
                    local_5 = 40693;
                    break;
                case 4:
                    local_5 = 41459;
                    break;
                case 5:
                    local_5 = 40693;
                    break;
                case 6:
                    local_5 = 41037;
                    break;
                case 7:
                    local_5 = 41037;
                    break;
                case 8:
                    local_5 = 41459;
                    break;
                case 9:
                    local_5 = 40693;
                    break;
                case 10:
                    local_5 = 41037;
                    break;
                case 11:
                    local_5 = 41037;
                    break;
                case 12:
                    local_5 = 40693;
                    break;
                case 13:
                    local_5 = 41459;
                    break;
                case 14:
                    local_5 = 41037;
                    break;
                case 15:
                    local_5 = 41037;
                    break;
                case 16:
                    local_5 = 41037;
                    break;
                case 17:
                    local_5 = 41037;
                    break;
                case 18:
                    local_5 = 40693;
                    break;
                case 19:
                    local_5 = 41459;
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
                    local_5 = 42499;
                    break;
                case 1:
                    local_5 = 42499;
                    break;
                case 2:
                    local_5 = 39940;
                    break;
                case 3:
                    local_5 = 39940;
                    break;
                case 4:
                    local_5 = 41792;
                    break;
                case 5:
                    local_5 = 42499;
                    break;
                case 6:
                    local_5 = 39940;
                    break;
                case 7:
                    local_5 = 41792;
                    break;
                case 8:
                    local_5 = 39940;
                    break;
                case 9:
                    local_5 = 42499;
                    break;
                case 10:
                    local_5 = 41792;
                    break;
                case 11:
                    local_5 = 39940;
                    break;
                case 12:
                    local_5 = 41792;
                    break;
                case 13:
                    local_5 = 39940;
                    break;
                case 14:
                    local_5 = 42499;
                    break;
                case 15:
                    local_5 = 41792;
                    break;
                case 16:
                    local_5 = 42499;
                    break;
                case 17:
                    local_5 = 39940;
                    break;
                case 18:
                    local_5 = 42499;
                    break;
                case 19:
                    local_5 = 39940;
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
                    local_5 = 43526;
                    break;
                case 1:
                    local_5 = 43880;
                    break;
                case 2:
                    local_5 = 44206;
                    break;
                case 3:
                    local_5 = 42860;
                    break;
                case 4:
                    local_5 = 43526;
                    break;
                case 5:
                    local_5 = 43880;
                    break;
                case 6:
                    local_5 = 42860;
                    break;
                case 7:
                    local_5 = 44206;
                    break;
                case 8:
                    local_5 = 44206;
                    break;
                case 9:
                    local_5 = 43880;
                    break;
                case 10:
                    local_5 = 43880;
                    break;
                case 11:
                    local_5 = 44206;
                    break;
                case 12:
                    local_5 = 44206;
                    break;
                case 13:
                    local_5 = 43193;
                    break;
                case 14:
                    local_5 = 43193;
                    break;
                case 15:
                    local_5 = 43193;
                    break;
                case 16:
                    local_5 = 42860;
                    break;
                case 17:
                    local_5 = 43193;
                    break;
                case 18:
                    local_5 = 43880;
                    break;
                case 19:
                    local_5 = 43193;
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
                    local_5 = 44540;
                    break;
                case 1:
                    local_5 = 44915;
                    break;
                case 2:
                    local_5 = 45259;
                    break;
                case 3:
                    local_5 = 44540;
                    break;
                case 4:
                    local_5 = 45259;
                    break;
                case 5:
                    local_5 = 44915;
                    break;
                case 6:
                    local_5 = 44540;
                    break;
                case 7:
                    local_5 = 45259;
                    break;
                case 8:
                    local_5 = 44915;
                    break;
                case 9:
                    local_5 = 44540;
                    break;
                case 10:
                    local_5 = 44915;
                    break;
                case 11:
                    local_5 = 45259;
                    break;
                case 12:
                    local_5 = 44915;
                    break;
                case 13:
                    local_5 = 44540;
                    break;
                case 14:
                    local_5 = 44915;
                    break;
                case 15:
                    local_5 = 44540;
                    break;
                case 16:
                    local_5 = 44915;
                    break;
                case 17:
                    local_5 = 45259;
                    break;
                case 18:
                    local_5 = 44915;
                    break;
                case 19:
                    local_5 = 45259;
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
                    local_5 = 46307;
                    break;
                case 1:
                    local_5 = 46307;
                    break;
                case 2:
                    local_5 = 46709;
                    break;
                case 3:
                    local_5 = 46709;
                    break;
                case 4:
                    local_5 = 45603;
                    break;
                case 5:
                    local_5 = 46307;
                    break;
                case 6:
                    local_5 = 46709;
                    break;
                case 7:
                    local_5 = 46709;
                    break;
                case 8:
                    local_5 = 45603;
                    break;
                case 9:
                    local_5 = 46307;
                    break;
                case 10:
                    local_5 = 46709;
                    break;
                case 11:
                    local_5 = 46709;
                    break;
                case 12:
                    local_5 = 45603;
                    break;
                case 13:
                    local_5 = 45603;
                    break;
                case 14:
                    local_5 = 46709;
                    break;
                case 15:
                    local_5 = 46307;
                    break;
                case 16:
                    local_5 = 46307;
                    break;
                case 17:
                    local_5 = 45603;
                    break;
                case 18:
                    local_5 = 46307;
                    break;
                case 19:
                    local_5 = 46709;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    }
    return;
}
