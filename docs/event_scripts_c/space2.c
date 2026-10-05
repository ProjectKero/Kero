// space2.db: 60 events, 42 subroutines (tools/kerovm_decompile.py)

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

sub_00E48(arg0, arg1, arg2) {
    var local_2, local_3, local_4;
    local_4 = InitActorCode33(ForwardValueToDestField0x10_4(arg0), arg1, 40, 0, 0.5f, 0);
    LinkAlphaFollower(local_4, arg2);
    local_2 = ForwardAllocActor(5, ForwardValueToDestField0x10_4(arg0), 1 | HI);
    if (local_2) {
        local_3 = AllocRenderSlotEntry(ForwardValueToDestField0x10_4(arg0), 9, 0);
        if (!local_3) {
            ForwardPoolFieldToReleaseNode(local_2);
            local_2 = 0;
        } else {
            SetActorSubStateWord0x0(local_3, local_2);
            SetActorExtraDataVec3Field0x18(local_3, 0, 0, 0);
            SetBitFlagOnIndirectPtr1(local_2, 0x100000);
            ClearBitFlagOnIndirectPtr1(local_2, 64 | 0x20000000);
            StepTrailPool(local_2, 2, 3, 41);
            AllocTaskAndApplyExtendedSpawnFields2(local_2, 1, 30, 42, GetActor(638));
            SetTaskCone(0, local_2, 1, 1.0f);
            SetTaskAngleField0x78AndCallbackField0x14(local_2, 1, 60.0f);
            SetTaskFlags(local_2, 1, 32 | 1024);
            SetActorFlagsAndField0x18(10);
            SetActorFlagsAndField0x18(30);
            SetTaskFlags(local_2, 1, 4);
            SetActorFlagsAndField0x18(30);
            SetTaskFlags(local_2, -1, 4);
            SetActorFlagsAndField0x18(90);
            ForwardPoolFieldToReleaseNode(local_3);
            ForwardPoolFieldToReleaseNode(local_2);
        }
    }
    return;
}

sub_00F79(arg0, arg1) {
    var local_2, local_3, local_4;
    if (arg0) {
        local_2 = ForwardAllocActor(5, arg0, -1);
        if (local_2) {
            ClearBitFlagOnIndirectPtr1(local_2, 64 | 0x20000000);
            local_3 = ForwardValueToDestField0x10_4(arg0);
            AccumulateVec3Field0x38(local_2, local_3, 0, 0.3f, 0);
            local_4 = ForwardValueToDestField0x10_5(arg0);
            if (local_4 == 1) {
                StepTrailPool(local_2, 0, 4, 43);
            } else {
                StepTrailPool(local_2, 0, 4, 44);
            }
            SetActorFlagsAndField0x18(150);
            ForwardPoolFieldToReleaseNode(local_2);
        } else {
            SetActorFlagsAndField0x18(60);
        }
    }
    return;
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

sub_0163F(arg0, arg1) {
    ForwardVoidCallToResetTimedEventLog();
    ForwardTwoLookupsScaledFloat1(arg0 + 0, arg1 + 0, 15);
    ForwardTwoLookupsScaledFloat1(arg0 + 1, arg1 + 1, 15);
    ForwardTwoLookupsScaledFloat1(arg0 + 2, arg1 + 2, 15);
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
            sub_05452();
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 42.75f, 2.0f, 15.25f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 42.75f, 2.0f, 15.25f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 42.75f, 2.0f, 15.25f);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 89.31f, 0, 60.47f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 89.31f, 0, 60.47f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 89.31f, 0, 60.47f);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 16.65f, 0, 55.36f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 16.65f, 0, 55.36f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 16.65f, 0, 55.36f);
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

sub_05452() {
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
        ForwardAxisAngleToSceneRotation(-0.57f, 0.803f, -0.17f, 0.483f);
        SetVecXYZ(43.67f, 1.89f, 12.88f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 43.67f, 1.89f, 12.88f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 43.67f, 1.89f, 12.88f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 43.67f, 1.89f, 12.88f);
        }
        break;
    case 2:
        ForwardAxisAngleToSceneRotation(-0.078f, 0.984f, -0.156f, 1.968f);
        SetVecXYZ(92.11f, 0.85f, 61.63f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 92.11f, 0.85f, 61.63f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 92.11f, 0.85f, 61.63f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 92.11f, 0.85f, 61.63f);
        }
        break;
    case 3:
        ForwardAxisAngleToSceneRotation(-0.121f, -0.983f, 0.131f, 1.754f);
        SetVecXYZ(13.25f, 0.76f, 55.81f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 13.25f, 0.76f, 55.81f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 13.25f, 0.76f, 55.81f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 13.25f, 0.76f, 55.81f);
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
    }
    end;
}

event_2(arg0, arg1) {
    var local_2, local_3, local_4;
    local_3 = ForwardCurrentPlayerIndex();
    local_4 = GetLevelDataValue(5, 0);
    switch (arg1) {
    case 0:
        CopySceneSlotView(1, 0);
        StartSceneView(arg0, 1, 0);
        SetGameContextByte0x2F0(0);
        ForwardActorVecAndFloatToField0x300Group(GetLevelDataValue(5, 0), 0);
        PlaceFollowViewEye(0, -50.0f, 12.0f);
        ForwardActorPair();
        StartSceneViewShake(1, 0.3f, 0.3f, -4.0f);
        SetGameContextByte0x2F0(12);
        sub_00F79(arg0, 1);
        break;
    case 1:
        StartTimingCountdown(0);
        SetTimingCountdownStep(0, 3);
        break;
    case 2:
        SetTimingCountdownStep(0, 2);
        break;
    case 3:
        SetTimingCountdownStep(0, 1);
        SetActorFlagsAndField0x18(28);
        sub_00E48(arg0, GetActor(398), GetActor(397));
        break;
    case 4:
        SetTimingCountdownStep(0, 0);
        StartSceneViewShake(0, 0.5f, 2.5f, 0.4f);
        SetGameContextByte0x2F0(12);
        SetActorFlagsAndField0x18(15);
        break;
    case 5:
        SetActorFlagsAndField0x18(16);
        StopTimingCountdown(0);
        local_2 = GetTimingPressError(0);
        if (GetSlotByteField0x84(local_3) == 15 || GetSlotByteField0x84(local_3) == 7) {
            sub_02883(arg0, 5);
        } else if (local_2 == 0) {
            sub_02883(arg0, 5);
        } else if (local_2 < 2) {
            sub_02883(arg0, 4);
        } else if (local_2 < 10) {
            sub_02883(arg0, 3);
        } else if (local_2 < 20) {
            sub_02883(arg0, 2);
            if (GetSlotByteField0x84(local_3) != 7) {
                SetSlotByteField0x70(5);
            }
        } else if (local_2 < 30) {
            sub_02883(arg0, 1);
            if (GetSlotByteField0x84(local_3) != 7) {
                SetSlotByteField0x70(5);
            }
        } else {
            sub_02883(arg0, 0);
            if (GetSlotByteField0x84(local_3) != 7) {
                SetSlotByteField0x70(6);
            }
        }
        SetActorFlagsAndField0x18(45);
        break;
    case 6:
        HandOverSceneView(arg0, 0, 1);
        ForwardActorPair();
        break;
    }
    end;
}

event_3(arg0, arg1) {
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

event_4(arg0, arg1) {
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

event_5(arg0, arg1) {
    var local_2;
    switch (arg1) {
    case 0:
        StartSceneView(arg0, 1, 0);
        SetGameContextByte0x2F0(1);
        ForwardActorVecAndFloatToField0x300Group(GetLevelDataValue(5, 0), 0);
        PlaceFollowViewEye(180.0f, -15.0f, 1.0f);
        ForwardActorPair();
        local_2 = ForwardCurrentPlayerIndex();
        if (GetSlotByteField0x84(local_2) != 7) {
            SetSlotByteField0x70(4);
        }
        break;
    case 1:
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(148));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(149));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(150));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(151));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(152));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(153));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(154));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(111));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(112));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(113));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(243));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(245));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(247));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(250));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(251));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(253));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(254));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(256));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(257));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(259));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(260));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(282));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(283));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(284));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(286));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(287));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(289));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(290));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(291));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(292));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(293));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(294));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(318));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(319));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(320));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(321));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(322));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(323));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(324));
        ResetActorCounterByte0x1EIfExtraDataFlagBitsIncomplete(GetActor(325));
        break;
    case 2:
        SetBitFlagOnIndirectPtr1(GetActor(148), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(149), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(150), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(151), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(152), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(153), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(154), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(111), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(112), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(113), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(243), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(245), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(247), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(250), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(251), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(253), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(254), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(256), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(257), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(259), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(260), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(282), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(283), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(284), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(286), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(287), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(289), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(290), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(291), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(292), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(293), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(294), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(318), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(319), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(320), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(321), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(322), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(323), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(324), 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(GetActor(325), 64 | 0x20000000);
        break;
    case 3:
        HandOverSceneView(arg0, 0, 1);
        ForwardActorPair();
        break;
    }
    end;
}

event_6(arg0, arg1) {
    var local_2;
    local_2 = GetLevelDataValue(5, 0);
    switch (arg1) {
    case 0:
        CopySceneSlotView(1, 0);
        ForwardActorPoolValue(1);
        SetGameContextByte0x2F0(4);
        SetVecXYZ(45.08f, 6.31f, 90.12f);
        ForwardActorVecAndFloatToField0x300Group(local_2, 0);
        ForwardActorPair();
        break;
    case 1:
        SetActorFlagsAndField0x18(60);
        StartCameraTransition(1.5f, 45.08f, 6.31f, 90.12f, 33.0f, 6.0f, 26.5f);
        SetActorFlagsAndField0x18(15);
        break;
    case 2:
        CopySceneSlotView(0, 2);
        ForwardActorPoolValue(0);
        SetGameContextByte0x2F0(0);
        ForwardAxisAngleToSceneRotation(-0.2f, 0.97f, -0.09f, 0.48f);
        SetVecXYZ(51.21f, 6.86f, 85.65f);
        ForwardActorVecAndFloatToField0x300Group(local_2, 0);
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
        sub_01915(0);
        break;
    }
    end;
}

event_7(arg0, arg1) {
    var local_2;
    local_2 = GetLevelDataValue(5, 0);
    switch (arg1) {
    case 0:
        CopySceneSlotView(1, 0);
        ForwardActorPoolValue(1);
        SetGameContextByte0x2F0(4);
        SetVecXYZ(26.83f, 6.78f, 28.68f);
        ForwardActorVecAndFloatToField0x300Group(local_2, 0);
        ForwardActorPair();
        break;
    case 1:
        SetActorFlagsAndField0x18(60);
        StartCameraTransition(1.5f, 26.83f, 6.78f, 28.68f, 46.7f, 6.0f, 95.8f);
        SetActorFlagsAndField0x18(15);
        break;
    case 2:
        CopySceneSlotView(0, 2);
        ForwardActorPoolValue(0);
        SetGameContextByte0x2F0(0);
        ForwardAxisAngleToSceneRotation(-0.06f, -0.99f, 0.04f, 1.54f);
        SetVecXYZ(24.24f, 7.2f, 26.46f);
        ForwardActorVecAndFloatToField0x300Group(local_2, 0);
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
        sub_01915(1);
        break;
    }
    end;
}

event_8(arg0, arg1) {
    HitLilyPad(GetActor(171));
    end;
}

event_9(arg0, arg1) {
    HitLilyPad(GetActor(174));
    end;
}

event_10(arg0, arg1) {
    HitLilyPad(GetActor(184));
    end;
}

event_11(arg0, arg1) {
    HitLilyPad(GetActor(187));
    end;
}

event_12(arg0, arg1) {
    HitLilyPad(GetActor(190));
    end;
}

event_13(arg0, arg1) {
    HitLilyPad(GetActor(193));
    end;
}

event_14(arg0, arg1) {
    HitLilyPad(GetActor(196));
    end;
}

event_15(arg0, arg1) {
    HitLilyPad(GetActor(199));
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
    CheckAndMarkSlotFlag(GetActor(209));
    end;
}

event_18(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(210));
    end;
}

event_19(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(211));
    end;
}

event_20(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(212));
    end;
}

event_21(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(213));
    end;
}

event_22(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(214));
    end;
}

event_23(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(215));
    end;
}

event_24(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(273));
    end;
}

event_25(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(274));
    end;
}

event_26(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(276));
    end;
}

event_27(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(380));
    end;
}

event_28(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(382));
    end;
}

event_29(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(384));
    end;
}

event_30(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(386));
    end;
}

event_31(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(406));
    end;
}

event_32(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(410));
    end;
}

event_33(arg0, arg1) {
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

event_34(arg0, arg1) {
    var local_4, local_5, local_6, local_7;
    if (CheckMusicEnabled()) {
        DispatchOneArgByFlag1(8, 1);
    }
    SetLevelDataField0x85F8(68);
    sub_0CB97();
    sub_02185();
    SetSkyDomePosition(47.0f, 0, 47.0f);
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
    SetActorExtraDataField0x1CPacked(GetActor(91), 100);
    SetActorExtraDataField0x1CPacked(GetActor(92), 50);
    SetActorExtraDataField0x1CPacked(GetActor(93), 50);
    SetActorExtraDataField0x1CPacked(GetActor(94), 50);
    SetActorExtraDataField0x1CPacked(GetActor(95), 50);
    SetActorExtraDataField0x1CPacked(GetActor(96), 100);
    SetActorExtraDataField0x1CPacked(GetActor(97), 50);
    SetActorExtraDataField0x1CPacked(GetActor(98), 50);
    SetActorExtraDataField0x1CPacked(GetActor(99), 50);
    SetActorExtraDataField0x1CPacked(GetActor(100), 50);
    SetActorExtraDataField0x1CPacked(GetActor(101), 50);
    SetActorExtraDataField0x1CPacked(GetActor(102), 50);
    SetActorExtraDataField0x1CPacked(GetActor(103), 50);
    SetActorExtraDataField0x1CPacked(GetActor(104), 50);
    SetActorExtraDataField0x1CPacked(GetActor(105), 100);
    SetActorExtraDataField0x1CPacked(GetActor(106), 50);
    SetActorExtraDataField0x1CPacked(GetActor(107), 50);
    SetActorExtraDataField0x1CPacked(GetActor(108), 50);
    SetActorExtraDataField0x1CPacked(GetActor(109), 50);
    SetActorExtraDataField0x1CPacked(GetActor(242), 100);
    SetActorExtraDataField0x1CPacked(GetActor(244), 100);
    SetActorExtraDataField0x1CPacked(GetActor(246), 100);
    SetActorExtraDataField0x1CPacked(GetActor(248), 100);
    SetActorExtraDataField0x1CPacked(GetActor(249), 100);
    SetActorExtraDataField0x1CPacked(GetActor(252), 100);
    SetActorExtraDataField0x1CPacked(GetActor(255), 100);
    SetActorExtraDataField0x1CPacked(GetActor(258), 100);
    SetActorExtraDataField0x1CPacked(GetActor(261), 100);
    SetActorExtraDataField0x1CPacked(GetActor(243), 100);
    SetActorExtraDataField0x1CPacked(GetActor(245), 100);
    SetActorExtraDataField0x1CPacked(GetActor(247), 100);
    SetActorExtraDataField0x1CPacked(GetActor(250), 100);
    SetActorExtraDataField0x1CPacked(GetActor(251), 100);
    SetActorExtraDataField0x1CPacked(GetActor(253), 100);
    SetActorExtraDataField0x1CPacked(GetActor(254), 100);
    SetActorExtraDataField0x1CPacked(GetActor(256), 100);
    SetActorExtraDataField0x1CPacked(GetActor(257), 100);
    SetActorExtraDataField0x1CPacked(GetActor(259), 100);
    SetActorExtraDataField0x1CPacked(GetActor(260), 100);
    SetActorExtraDataField0x1CPacked(GetActor(262), 50);
    SetActorExtraDataField0x1CPacked(GetActor(281), 100);
    SetActorExtraDataField0x1CPacked(GetActor(285), 100);
    SetActorExtraDataField0x1CPacked(GetActor(288), 100);
    SetActorExtraDataField0x1CPacked(GetActor(295), 100);
    SetActorExtraDataField0x1CPacked(GetActor(326), 100);
    SetActorExtraDataField0x1CPacked(GetActor(327), 100);
    SetActorExtraDataField0x1CPacked(GetActor(328), 100);
    SetActorExtraDataField0x1CPacked(GetActor(329), 100);
    SetActorExtraDataField0x1CPacked(GetActor(330), 50);
    SetActorExtraDataField0x1CPacked(GetActor(331), 50);
    SetActorExtraDataField0x1CPacked(GetActor(332), 50);
    SetActorExtraDataField0x1CPacked(GetActor(333), 50);
    SetActorExtraDataField0x1CPacked(GetActor(334), 50);
    SetActorExtraDataField0x1CPacked(GetActor(335), 50);
    SetActorExtraDataField0x1CPacked(GetActor(336), 50);
    SetActorExtraDataField0x1CPacked(GetActor(337), 50);
    SetActorExtraDataField0x1CPacked(GetActor(338), 50);
    SetActorExtraDataField0x1CPacked(GetActor(339), 50);
    SetActorExtraDataField0x1CPacked(GetActor(340), 50);
    SetActorExtraDataField0x1CPacked(GetActor(341), 50);
    SetActorExtraDataField0x1CPacked(GetActor(342), 50);
    SetActorExtraDataField0x1CPacked(GetActor(343), 50);
    SetActorExtraDataField0x1CPacked(GetActor(344), 50);
    SetActorExtraDataField0x1CPacked(GetActor(345), 50);
    SetActorExtraDataField0x1CPacked(GetActor(346), 50);
    SetActorExtraDataField0x1CPacked(GetActor(347), 50);
    SetActorExtraDataField0x1CPacked(GetActor(348), 50);
    SetActorExtraDataField0x1CPacked(GetActor(349), 50);
    SetActorExtraDataField0x1CPacked(GetActor(350), 50);
    SetActorExtraDataField0x1CPacked(GetActor(351), 10);
    SetActorExtraDataField0x1CPacked(GetActor(352), 10);
    SetActorExtraDataField0x1CPacked(GetActor(353), 10);
    SetActorExtraDataField0x1CPacked(GetActor(354), 10);
    SetActorExtraDataField0x1CPacked(GetActor(355), 10);
    SetActorExtraDataField0x1CPacked(GetActor(356), 10);
    SetActorExtraDataField0x1CPacked(GetActor(357), 10);
    SetActorExtraDataField0x1CPacked(GetActor(358), 10);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(399), 50);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(400), 50);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(401), 50);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(402), 50);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(403), 50);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(404), 50);
    SetActorExtraDataField0x1CPacked(GetActor(111), 100);
    SetActorExtraDataField0x1CPacked(GetActor(112), 100);
    SetActorExtraDataField0x1CPacked(GetActor(113), 100);
    SetActorExtraDataField0x1CPacked(GetActor(148), 100);
    SetActorExtraDataField0x1CPacked(GetActor(149), 100);
    SetActorExtraDataField0x1CPacked(GetActor(150), 100);
    SetActorExtraDataField0x1CPacked(GetActor(151), 100);
    SetActorExtraDataField0x1CPacked(GetActor(152), 100);
    SetActorExtraDataField0x1CPacked(GetActor(153), 100);
    SetActorExtraDataField0x1CPacked(GetActor(154), 100);
    SetActorExtraDataField0x1CPacked(GetActor(243), 100);
    SetActorExtraDataField0x1CPacked(GetActor(245), 100);
    SetActorExtraDataField0x1CPacked(GetActor(247), 100);
    SetActorExtraDataField0x1CPacked(GetActor(250), 100);
    SetActorExtraDataField0x1CPacked(GetActor(251), 100);
    SetActorExtraDataField0x1CPacked(GetActor(253), 100);
    SetActorExtraDataField0x1CPacked(GetActor(254), 100);
    SetActorExtraDataField0x1CPacked(GetActor(256), 100);
    SetActorExtraDataField0x1CPacked(GetActor(257), 100);
    SetActorExtraDataField0x1CPacked(GetActor(259), 100);
    SetActorExtraDataField0x1CPacked(GetActor(260), 100);
    SetActorExtraDataField0x1CPacked(GetActor(282), 100);
    SetActorExtraDataField0x1CPacked(GetActor(283), 100);
    SetActorExtraDataField0x1CPacked(GetActor(284), 100);
    SetActorExtraDataField0x1CPacked(GetActor(286), 100);
    SetActorExtraDataField0x1CPacked(GetActor(287), 100);
    SetActorExtraDataField0x1CPacked(GetActor(289), 100);
    SetActorExtraDataField0x1CPacked(GetActor(290), 100);
    SetActorExtraDataField0x1CPacked(GetActor(291), 100);
    SetActorExtraDataField0x1CPacked(GetActor(292), 100);
    SetActorExtraDataField0x1CPacked(GetActor(293), 100);
    SetActorExtraDataField0x1CPacked(GetActor(294), 100);
    SetActorExtraDataField0x1CPacked(GetActor(318), 100);
    SetActorExtraDataField0x1CPacked(GetActor(319), 100);
    SetActorExtraDataField0x1CPacked(GetActor(320), 100);
    SetActorExtraDataField0x1CPacked(GetActor(321), 100);
    SetActorExtraDataField0x1CPacked(GetActor(322), 100);
    SetActorExtraDataField0x1CPacked(GetActor(323), 100);
    SetActorExtraDataField0x1CPacked(GetActor(324), 100);
    SetActorExtraDataField0x1CPacked(GetActor(325), 100);
    SetActorExtraDataBitFlag0x1F(GetActor(148));
    SetActorExtraDataBitFlag0x1F(GetActor(149));
    SetActorExtraDataBitFlag0x1F(GetActor(150));
    SetActorExtraDataBitFlag0x1F(GetActor(151));
    SetActorExtraDataBitFlag0x1F(GetActor(152));
    SetActorExtraDataBitFlag0x1F(GetActor(153));
    SetActorExtraDataBitFlag0x1F(GetActor(154));
    SetActorExtraDataBitFlag0x1F(GetActor(111));
    SetActorExtraDataBitFlag0x1F(GetActor(112));
    SetActorExtraDataBitFlag0x1F(GetActor(113));
    SetActorExtraDataBitFlag0x1F(GetActor(243));
    SetActorExtraDataBitFlag0x1F(GetActor(245));
    SetActorExtraDataBitFlag0x1F(GetActor(247));
    SetActorExtraDataBitFlag0x1F(GetActor(250));
    SetActorExtraDataBitFlag0x1F(GetActor(251));
    SetActorExtraDataBitFlag0x1F(GetActor(253));
    SetActorExtraDataBitFlag0x1F(GetActor(254));
    SetActorExtraDataBitFlag0x1F(GetActor(256));
    SetActorExtraDataBitFlag0x1F(GetActor(257));
    SetActorExtraDataBitFlag0x1F(GetActor(259));
    SetActorExtraDataBitFlag0x1F(GetActor(260));
    SetActorExtraDataBitFlag0x1F(GetActor(282));
    SetActorExtraDataBitFlag0x1F(GetActor(283));
    SetActorExtraDataBitFlag0x1F(GetActor(284));
    SetActorExtraDataBitFlag0x1F(GetActor(286));
    SetActorExtraDataBitFlag0x1F(GetActor(287));
    SetActorExtraDataBitFlag0x1F(GetActor(289));
    SetActorExtraDataBitFlag0x1F(GetActor(290));
    SetActorExtraDataBitFlag0x1F(GetActor(291));
    SetActorExtraDataBitFlag0x1F(GetActor(292));
    SetActorExtraDataBitFlag0x1F(GetActor(293));
    SetActorExtraDataBitFlag0x1F(GetActor(294));
    SetActorExtraDataBitFlag0x1F(GetActor(318));
    SetActorExtraDataBitFlag0x1F(GetActor(319));
    SetActorExtraDataBitFlag0x1F(GetActor(320));
    SetActorExtraDataBitFlag0x1F(GetActor(321));
    SetActorExtraDataBitFlag0x1F(GetActor(322));
    SetActorExtraDataBitFlag0x1F(GetActor(323));
    SetActorExtraDataBitFlag0x1F(GetActor(324));
    SetActorExtraDataBitFlag0x1F(GetActor(325));
    SetBitFlagOnIndirectPtr1(GetActor(111), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(112), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(113), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(148), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(149), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(150), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(151), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(152), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(153), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(154), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(243), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(245), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(247), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(250), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(251), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(253), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(254), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(256), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(257), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(259), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(260), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(282), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(283), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(284), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(286), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(287), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(289), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(290), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(291), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(292), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(293), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(294), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(318), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(319), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(320), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(321), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(322), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(323), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(324), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(325), 64 | 0x20000000);
    SetActorExtraDataField0x1CPacked(GetActor(228), 100);
    SetActorExtraDataField0x1CPacked(GetActor(229), 100);
    SetActorExtraDataField0x1CPacked(GetActor(230), 100);
    SetBitFlagOnIndirectPtr1(GetActor(228), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(229), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(230), 64 | 0x20000000);
    local_4 = GetLevelDataValue(10, 0);
    local_5 = GetLevelDataValue(9, 0);
    if (local_4 == 1 && local_5 == 2 || local_4 == 2 && local_5 == 1) {
        ClearBitFlagOnIndirectPtr1(GetActor(230), 64 | 0x20000000);
    } else if (local_4 == 1 && local_5 == 3 || local_4 == 3 && local_5 == 1) {
        ClearBitFlagOnIndirectPtr1(GetActor(229), 64 | 0x20000000);
    } else if (local_4 == 2 && local_5 == 3 || local_4 == 3 && local_5 == 2) {
        ClearBitFlagOnIndirectPtr1(GetActor(228), 64 | 0x20000000);
    }
    InitActorCollisionShapeAndLevelExitCallback(72, ForwardFloatAdd(1.5f, 0.05f), 4.0f);
    InitActorCollisionShapeAndLevelExitCallback(73, ForwardFloatAdd(1.5f, 0.05f), 4.0f);
    InitActorCollisionShapeAndLevelExitCallback(74, ForwardFloatAdd(1.5f, 0.05f), 4.0f);
    InitActorCollisionShapeAndLevelExitCallback(75, ForwardFloatAdd(1.5f, 0.05f), 4.0f);
    InitActorCollisionShapeAndLevelExitCallback(76, ForwardFloatAdd(1.5f, 0.05f), 4.3f);
    InitActorCollisionShapeAndLevelExitCallback(121, ForwardFloatAdd(2.0f, 0.05f), 4.6f);
    InitActorCollisionShapeAndLevelExitCallback(122, ForwardFloatAdd(1.5f, 0.05f), 4.0f);
    InitActorCollisionShapeAndLevelExitCallback(123, ForwardFloatAdd(1.5f, 0.05f), 3.9f);
    InitActorCollisionShapeAndLevelExitCallback(124, ForwardFloatAdd(2.0f, 0.05f), 4.0f);
    InitActorCollisionShapeAndLevelExitCallback(125, ForwardFloatAdd(1.5f, 0.05f), 3.6f);
    InitActorCollisionShapeAndLevelExitCallback(126, ForwardFloatAdd(1.5f, 0.05f), 3.9f);
    InitActorCollisionShapeAndLevelExitCallback(127, ForwardFloatAdd(2.0f, 0.05f), 2.5f);
    InitActorCollisionShapeAndLevelExitCallback(128, ForwardFloatAdd(1.5f, 0.05f), 3.6f);
    InitActorCollisionShapeAndLevelExitCallback(129, ForwardFloatAdd(2.0f, 0.05f), 3.9f);
    InitActorCollisionShapeAndLevelExitCallback(130, ForwardFloatAdd(3.0f, 0.05f), 4.0f);
    InitActorCollisionShapeAndLevelExitCallback(131, ForwardFloatAdd(1.5f, 0.05f), 3.9f);
    InitActorCollisionShapeAndLevelExitCallback(132, ForwardFloatAdd(1.5f, 0.05f), 4.0f);
    InitActorCollisionShapeAndLevelExitCallback(133, ForwardFloatAdd(1.45f, 0.05f), 3.5f);
    InitActorCollisionShapeAndLevelExitCallback(134, ForwardFloatAdd(1.5f, 0.05f), 4.1f);
    InitActorCollisionShapeAndLevelExitCallback(135, ForwardFloatAdd(1.5f, 0.05f), 4.0f);
    InitActorCollisionShapeAndLevelExitCallback(136, ForwardFloatAdd(1.5f, 0.05f), 4.0f);
    InitActorCollisionShapeAndLevelExitCallback(137, ForwardFloatAdd(1.5f, 0.05f), 4.0f);
    InitActorCollisionShapeAndLevelExitCallback(138, ForwardFloatAdd(1.5f, 0.05f), 4.0f);
    InitActorCollisionShapeAndLevelExitCallback(139, ForwardFloatAdd(1.5f, 0.05f), 3.4f);
    InitActorCollisionShapeAndLevelExitCallback(140, ForwardFloatAdd(1.5f, 0.05f), 4.0f);
    InitActorCollisionShapeAndLevelExitCallback(223, ForwardFloatAdd(1.5f, 0.05f), 3.5f);
    local_6 = SetResultToSmallRandom() % 2 + 1;
    LoadPickedActors(377, local_6);
    if (local_6 == 1) {
        SetBitFlagOnIndirectPtr1(GetActor(378), 64 | 0x20000000);
    }
    PushCandidateActor(GetActor(72));
    PushCandidateActor(GetActor(73));
    PushCandidateActor(GetActor(74));
    PushCandidateActor(GetActor(75));
    PushCandidateActor(GetActor(76));
    PushCandidateActor(GetActor(121));
    PushCandidateActor(GetActor(122));
    PushCandidateActor(GetActor(123));
    PushCandidateActor(GetActor(124));
    PushCandidateActor(GetActor(125));
    PushCandidateActor(GetActor(126));
    PushCandidateActor(GetActor(127));
    PushCandidateActor(GetActor(128));
    PushCandidateActor(GetActor(129));
    PushCandidateActor(GetActor(130));
    PushCandidateActor(GetActor(131));
    PushCandidateActor(GetActor(132));
    PushCandidateActor(GetActor(133));
    PushCandidateActor(GetActor(134));
    PushCandidateActor(GetActor(135));
    PushCandidateActor(GetActor(136));
    PushCandidateActor(GetActor(137));
    PushCandidateActor(GetActor(138));
    PushCandidateActor(GetActor(139));
    PushCandidateActor(GetActor(140));
    PushCandidateActor(GetActor(223));
    PlaceActorsAtRandomCandidates(local_6);
    InitActorCode2D(50, 51, 2.0f);
    InitActorCode2D(52, 53, 2.0f);
    InitActorCode2D(54, 55, 2.0f);
    InitActorCode2D(56, 57, 2.0f);
    local_7 = InitActorCode2D(58, 59, 1.5f);
    ForwardParams3_5(local_7, 80, 2.8f);
    InitActorCode2D(60, 61, 2.0f);
    InitActorCode2D(62, 63, 1.5f);
    InitActorCode2D(64, 65, 1.5f);
    InitActorCode2D(68, 69, 2.0f);
    InitActorCode2D(70, 71, 1.5f);
    InitActorCode2D(117, 118, 1.5f);
    InitActorCode2D(120, 119, 1.5f);
    ClearActorCode35Set();
    InitActorCode35(GetActor(114));
    InitActorCode35(GetActor(115));
    InitActorCode35(GetActor(116));
    InitActorCode35(GetActor(141));
    InitActorCode35(GetActor(142));
    InitActorCode35(GetActor(143));
    InitActorCode35(GetActor(144));
    InitActorCode35(GetActor(145));
    InitActorCode35(GetActor(146));
    InitActorCode35(GetActor(147));
    InitActorCode35(GetActor(231));
    InitActorCode35(GetActor(232));
    InitActorCode35(GetActor(233));
    InitActorCode35(GetActor(234));
    InitActorCode35(GetActor(235));
    InitActorCode35(GetActor(236));
    InitActorCode35(GetActor(237));
    InitActorCode35(GetActor(238));
    InitActorCode35(GetActor(239));
    InitActorCode35(GetActor(240));
    InitActorCode35(GetActor(241));
    InitActorCode35(GetActor(296));
    InitActorCode35(GetActor(359));
    InitActorCode35(GetActor(360));
    InitActorCode35(GetActor(361));
    InitActorCode35(GetActor(362));
    InitActorCode35(GetActor(363));
    InitActorCode35(GetActor(364));
    InitActorCode35(GetActor(365));
    InitActorCode35(GetActor(366));
    InitActorCode35(GetActor(367));
    InitActorCode35(GetActor(368));
    InitActorCode35(GetActor(369));
    InitActorCode35(GetActor(370));
    InitActorCode35(GetActor(371));
    InitActorCode35(GetActor(372));
    InitActorCode35(GetActor(373));
    InitActorCode35(GetActor(374));
    InitActorCode35(GetActor(375));
    InitActorCode35(GetActor(376));
    sub_0163F(155, 158);
    InitBlackHolePair(161, 162, 163, 164, 165, 166);
    SetBlackHoleLaunchSpeed(GetActor(161), 2.5f);
    SetBlackHoleLaunchSpeed(GetActor(164), 3.4f);
    ForwardSpawnParams5(GetActor(171), GetActor(174), 27686, 49.2f, 44.5f);
    SetActorExtraDataFloatField0x68(GetActor(171), 0.5f);
    SetLilyPadLaunch(GetActor(171), 2.7f, 73.0f);
    SetActorSubStateAnglesAt0x6C(GetActor(171), 5.0f, 0.2f, 0.5f);
    AttachType8ControllerActor(GetActor(172), 1);
    SetLilyPadTextures(GetActor(171), GetActor(172), 167, 168, 169, 170);
    ForwardSpawnParams5(GetActor(174), GetActor(171), 28017, 16.6f, 71.5f);
    SetActorExtraDataFloatField0x68(GetActor(174), 0.5f);
    SetLilyPadLaunch(GetActor(174), 2.8f, 73.0f);
    AttachType8ControllerActor(GetActor(175), 1);
    SetLilyPadTextures(GetActor(174), GetActor(175), 167, 168, 169, 170);
    ForwardSpawnParams5(GetActor(184), GetActor(187), 28349, 39.0f, 42.5f);
    SetActorExtraDataFloatField0x68(GetActor(184), 0.5f);
    SetLilyPadLaunch(GetActor(184), 2.5f, 73.0f);
    SetActorSubStateAnglesAt0x6C(GetActor(184), 0.1f, 0.2f, 0.2f);
    AttachType8ControllerActor(GetActor(185), 1);
    SetLilyPadTextures(GetActor(184), GetActor(185), 167, 168, 169, 170);
    ForwardSpawnParams5(GetActor(187), GetActor(184), 28681, 17.0f, 23.0f);
    SetActorExtraDataFloatField0x68(GetActor(187), 0.5f);
    SetLilyPadLaunch(GetActor(187), 2.3f, 71.0f);
    SetActorSubStateAnglesAt0x6C(GetActor(187), 0.1f, 0.1f, 0.1f);
    AttachType8ControllerActor(GetActor(188), 1);
    SetLilyPadTextures(GetActor(187), GetActor(188), 167, 168, 169, 170);
    ForwardSpawnParams5(GetActor(190), GetActor(193), 29013, 53.0f, 63.7f);
    SetActorExtraDataFloatField0x68(GetActor(190), 0.5f);
    SetLilyPadLaunch(GetActor(190), 2.4f, 72.0f);
    SetActorSubStateAnglesAt0x6C(GetActor(190), 0.1f, 0.2f, 0.2f);
    AttachType8ControllerActor(GetActor(191), 1);
    SetLilyPadTextures(GetActor(190), GetActor(191), 167, 168, 169, 170);
    ForwardSpawnParams5(GetActor(193), GetActor(190), 29345, 69.0f, 73.0f);
    SetActorExtraDataFloatField0x68(GetActor(193), 0.5f);
    SetLilyPadLaunch(GetActor(193), 2.5f, 73.0f);
    SetActorSubStateAnglesAt0x6C(GetActor(193), 0.1f, 0.2f, 0.2f);
    AttachType8ControllerActor(GetActor(194), 1);
    SetLilyPadTextures(GetActor(193), GetActor(194), 167, 168, 169, 170);
    ForwardSpawnParams5(GetActor(196), GetActor(199), 29677, 59.5f, 79.5f);
    SetActorExtraDataFloatField0x68(GetActor(196), 0.5f);
    SetLilyPadLaunch(GetActor(196), 2.5f, 73.0f);
    SetActorSubStateAnglesAt0x6C(GetActor(196), 0.1f, 0.2f, 0.2f);
    AttachType8ControllerActor(GetActor(197), 1);
    SetLilyPadTextures(GetActor(196), GetActor(197), 167, 168, 169, 170);
    ForwardSpawnParams5(GetActor(199), GetActor(196), 30009, 63.5f, 9.5f);
    SetActorExtraDataFloatField0x68(GetActor(199), 0.5f);
    SetLilyPadLaunch(GetActor(199), 2.5f, 73.0f);
    SetActorSubStateAnglesAt0x6C(GetActor(199), 0.1f, 0.2f, 0.2f);
    AttachType8ControllerActor(GetActor(200), 1);
    SetLilyPadTextures(GetActor(199), GetActor(200), 167, 168, 169, 170);
    sub_011D4(110);
    sub_011D4(177);
    sub_011D4(178);
    sub_011D4(179);
    sub_011D4(180);
    sub_011D4(181);
    sub_011D4(182);
    InitFly(183, 0, 0);
    sub_011D4(183);
    sub_011D4(264);
    sub_011D4(265);
    sub_011D4(266);
    sub_011D4(267);
    sub_011D4(268);
    sub_011D4(227);
    sub_011D4(391);
    sub_011D4(392);
    sub_011D4(408);
    SetBitFlagOnIndirectPtr1(GetActor(216), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(217), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(218), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(219), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(220), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(221), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(222), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(277), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(278), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(279), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(280), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(379), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(381), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(383), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(385), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(407), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(411), 8192);
    ForwardSpawnParams1(GetActor(202), GetActor(209), 30842, 26.0f, 22.0f);
    ForwardSpawnParams1(GetActor(203), GetActor(210), 30842, 33.8f, 7.5f);
    ForwardSpawnParams1(GetActor(204), GetActor(211), 30842, 55.8f, 4.0f);
    ForwardSpawnParams1(GetActor(205), GetActor(212), 30842, 45.8f, 42.0f);
    ForwardSpawnParams1(GetActor(206), GetActor(213), 30842, 69.0f, 39.0f);
    ForwardSpawnParams1(GetActor(207), GetActor(214), 30842, 33.0f, 26.0f);
    ForwardSpawnParams1(GetActor(208), GetActor(215), 30842, 86.5f, 40.5f);
    ForwardSpawnParams1(GetActor(269), GetActor(273), 30842, 75.75f, 53.5f);
    ForwardSpawnParams1(GetActor(270), GetActor(274), 30842, 80.5f, 29.0f);
    ForwardSpawnParams1(GetActor(272), GetActor(276), 30842, 48.0f, 61.25f);
    ForwardSpawnParams1(GetActor(387), GetActor(380), 30842, 26.0f, 36.0f);
    ForwardSpawnParams1(GetActor(388), GetActor(382), 30842, 5.0f, 43.0f);
    ForwardSpawnParams1(GetActor(389), GetActor(384), 30842, 67.0f, 33.0f);
    ForwardSpawnParams1(GetActor(390), GetActor(386), 30842, 76.0f, 28.0f);
    ForwardSpawnParams1(GetActor(405), GetActor(406), 30842, 63.0f, 72.0f);
    ForwardSpawnParams1(GetActor(409), GetActor(410), 30842, 34.5f, 14.5f);
    SetActorExtraDataFloatFields0x3CAnd0x40(GetActor(215), 1.8f, -45.0f);
    SetActorExtraDataFloatFields0x3CAnd0x40(GetActor(273), 2.0f, -45.0f);
    SetActorExtraDataFloatFields0x3CAnd0x40(GetActor(274), 2.0f, -45.0f);
    SetActorExtraDataFloatFields0x3CAnd0x40(GetActor(276), 2.0f, -45.0f);
    SetActorExtraDataFloatFields0x3CAnd0x40(GetActor(386), 2.0f, -45.0f);
    SetActorExtraDataFloatFields0x3CAnd0x40(GetActor(410), 1.8f, -45.0f);
    sub_030A3();
    SpawnGimmickModels();
    InitMysterySpace(224, 394, 2.0f);
    InitMysterySpace(225, 395, 2.0f);
    InitMysterySpace(226, 396, 2.0f);
    InitMysterySpace(263, 393, 1.0f);
    sub_0073E();
    sub_0168B(GetActor(224));
    sub_0168B(GetActor(225));
    sub_0168B(GetActor(226));
    sub_0168B(GetActor(263));
    end;
}

sub_09B93() {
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

sub_09BF9(arg0) {
    var local_2, local_3, local_4;
    if (arg0 >= 0) {
        DispatchLevelDataField(24, arg0);
        local_2 = ForwardLevelDataParams3(arg0, 0);
        local_3 = ForwardLevelDataParams3(arg0, 1);
        local_4 = ForwardLevelDataParams3(arg0, 2);
        ForwardVec3(local_2, local_3, local_4);
        sub_0A264();
    } else {
        ForwardVec3FromLevelData();
        DispatchLevelDataField(24, -1);
        sub_0A79C();
    }
    DispatchLevelDataField(20, 0);
    return;
}

sub_09C64(arg0) {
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

sub_09CB7(arg0) {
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

sub_09D81(arg0) {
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

sub_09DCB(arg0) {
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
                if (!(!sub_09C64(local_7))) {
                    local_6 = DispatchLevelDataField(9, 0);
                    if (local_5 >= local_6 && sub_0A194()) {
                        local_7 = sub_09D81(local_6) + sub_09CB7(local_7);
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

sub_0A042(arg0) {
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

sub_0A10E() {
    var local_2, local_3, local_4;
    local_3 = DispatchLevelDataField(18, 0);
    local_4 = DispatchLevelDataField(15, 0);
    if (local_3 > local_4) {
        if (ForwardFloatMul(local_4, 0.5f) > DispatchLevelDataField(12, 0)) {
            sub_0A79C();
            g[4101] = DispatchLevelDataField(12, 0);
            if (ForwardFloatMul(local_4, 0.5f) < g[4101]) {
                if (sub_0A264()) {
                    return 1;
                }
            }
        } else {
            local_2 = sub_0A264();
        }
    } else {
        local_2 = 0;
    }
    return local_2;
}

sub_0A194() {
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
        sub_0A5D5();
        local_3 = sub_0A480();
    }
    DispatchLevelDataField(4, local_5);
    DispatchLevelDataField(5, local_6);
    local_2 = local_3;
    return local_2;
}

sub_0A264() {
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
        sub_0A5D5();
        sub_0A2FB();
        sub_0A696();
        CloseEventMessageWidget();
    }
    CloseEventMessageWidget();
    return;
}

sub_0A2FB() {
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
        sub_0A5AD(g[4101]);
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
            sub_0A726();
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

sub_0A5AD(arg0) {
    var local_2;
    local_2 = DispatchLevelDataField(0, 0);
    if (fabsf(local_2) >= 0.5f) {
        DispatchLevelDataField(6, local_2);
    }
    return;
}

sub_0A5D5() {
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

sub_0A696() {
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

sub_0A726() {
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
            goto L0A790;
        }
        if (local_2 < g[4097]) {
            goto L0A790;
        }
        local_3 += 1;
    } while (local_3 < 30);
    local_5 = local_6;
L0A790:
    DispatchLevelDataField(4, local_5);
    return;
}

sub_0A79C() {
    var local_2, local_3, local_4, local_5;
    g[4097] = DispatchLevelDataField(9, 0);
    g[4101] = DispatchLevelDataField(12, 0);
    local_2 = g[4101];
    local_4 = DispatchLevelDataField(1, 0);
    do {
        local_3 = local_2;
        local_5 = local_4;
        local_4 = DispatchLevelDataField(7, -1.0f);
        sub_0A5AD(local_2);
        DispatchLevelDataField(21, 0);
        local_2 = DispatchLevelDataField(12, 0);
    } while (local_2 > local_3 && local_2 < g[4097]);
    DispatchLevelDataField(4, local_5);
    return;
}

event_35(arg0, arg1) {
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
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(10.0f);
        }
        break;
    case 1:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(10.0f);
        }
        break;
    case 2:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(10.0f);
        }
        break;
    case 3:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(10.0f);
        }
        break;
    case 4:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(10.0f);
        }
        break;
    case 5:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(10.0f);
        }
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    }
    sub_09BF9(1 | HI);
    end;
}

event_36(arg0, arg1) {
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
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(10.0f);
        }
        break;
    case 1:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(10.0f);
        }
        break;
    case 2:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(10.0f);
        }
        break;
    case 3:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(10.0f);
        }
        break;
    case 4:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(10.0f);
        }
        break;
    case 5:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(10.0f);
        }
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    }
    sub_09BF9(1 | HI);
    end;
}

event_37(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1007;
    g[4103] = 1029;
    g[4104] = 1000;
    g[4105] = 1200;
    g[4106] = 1020;
    g[4107] = 1024;
    g[4108] = 0;
    sub_09B93();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 18.0f;
        DispatchLevelDataField(30, ForwardFloatAdd(0.92f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
        local_2 = sub_09DCB(30.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_09DCB(45.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_09DCB(45.0f);
        break;
    case 3:
        g[4108] = 0;
        local_2 = sub_09DCB(30.0f);
        break;
    case 4:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(20.0f);
        }
        break;
    case 5:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(20.0f);
        }
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(15.0f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(15.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_09BF9(local_2);
    end;
}

event_38(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 120);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1027;
    g[4103] = 1031;
    g[4104] = 1000;
    g[4105] = 1200;
    g[4106] = 0;
    g[4107] = 0;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_09DCB(60.0f);
        break;
    case 1:
        local_2 = sub_09DCB(200.0f);
        break;
    case 2:
        local_2 = sub_09DCB(30.0f);
        break;
    case 3:
        local_2 = sub_09DCB(30.0f);
        break;
    case 4:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 5:
        local_2 = sub_09DCB(40.0f);
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(20.0f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(20.0f);
        }
        break;
    }
    sub_09BF9(local_2);
    end;
}

event_39(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 120);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1031;
    g[4103] = 1000;
    g[4104] = 1200;
    g[4105] = 0;
    g[4106] = 0;
    g[4107] = 0;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_09DCB(60.0f);
        break;
    case 1:
        local_2 = sub_09DCB(45.0f);
        break;
    case 2:
        local_2 = sub_09DCB(45.0f);
        break;
    case 3:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 4:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 5:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(20.0f);
        }
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(20.0f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(20.0f);
        }
        break;
    }
    sub_09BF9(local_2);
    end;
}

event_40(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 120);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1031;
    g[4103] = 1000;
    g[4104] = 1200;
    g[4105] = 0;
    g[4106] = 0;
    g[4107] = 0;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_09DCB(60.0f);
        break;
    case 1:
        local_2 = sub_09DCB(45.0f);
        break;
    case 2:
        local_2 = sub_09DCB(45.0f);
        break;
    case 3:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 4:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        } else {
            DispatchLevelDataField(30, 0.9f);
        }
        break;
    case 5:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(20.0f);
        } else {
            DispatchLevelDataField(30, 0.9f);
        }
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(20.0f);
        } else {
            DispatchLevelDataField(30, 0.9f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(20.0f);
        } else {
            DispatchLevelDataField(30, 0.9f);
        }
        break;
    }
    sub_09BF9(local_2);
    end;
}

event_41(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 120);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1031;
    g[4103] = 1000;
    g[4104] = 1200;
    g[4105] = 0;
    g[4106] = 0;
    g[4107] = 0;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 5.0f;
        local_2 = sub_09DCB(60.0f);
        break;
    case 1:
        local_2 = sub_09DCB(45.0f);
        break;
    case 2:
        local_2 = sub_09DCB(45.0f);
        break;
    case 3:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 4:
        DispatchLevelDataField(30, 0.9f);
        local_2 = sub_09DCB(1.0f);
        break;
    case 5:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(20.0f);
        } else {
            DispatchLevelDataField(30, 0.9f);
        }
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(20.0f);
        } else {
            DispatchLevelDataField(30, 0.9f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(20.0f);
        } else {
            DispatchLevelDataField(30, 0.9f);
        }
        break;
    }
    sub_09BF9(local_2);
    end;
}

event_42(arg0, arg1) {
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
        local_2 = sub_09DCB(180.0f);
        break;
    case 1:
        local_2 = sub_09DCB(180.0f);
        break;
    case 2:
        local_2 = sub_09DCB(180.0f);
        break;
    case 3:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(20.0f);
        }
        break;
    case 4:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    case 5:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(180.0f);
        }
        break;
    }
    sub_09BF9(local_2);
    end;
}

event_43(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 120);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1031;
    g[4103] = 1000;
    g[4104] = 1200;
    g[4105] = 0;
    g[4106] = 0;
    g[4107] = 0;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_09DCB(5.0f);
        break;
    case 1:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(45.0f);
        }
        break;
    case 2:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(45.0f);
        }
        break;
    case 3:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 4:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 5:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    }
    sub_09BF9(local_2);
    end;
}

event_44(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 120);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1031;
    g[4103] = 1000;
    g[4104] = 1200;
    g[4105] = 0;
    g[4106] = 0;
    g[4107] = 0;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_09DCB(5.0f);
        break;
    case 1:
        local_2 = sub_09DCB(45.0f);
        break;
    case 2:
        local_2 = sub_09DCB(45.0f);
        break;
    case 3:
        local_2 = sub_09DCB(30.0f);
        break;
    case 4:
        local_2 = sub_09DCB(30.0f);
        break;
    case 5:
        local_2 = sub_09DCB(30.0f);
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    }
    sub_09BF9(local_2);
    end;
}

event_45(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 120);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1031;
    g[4103] = 1000;
    g[4104] = 1200;
    g[4105] = 0;
    g[4106] = 0;
    g[4107] = 0;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_09DCB(5.0f);
        break;
    case 1:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(45.0f);
        } else {
            DispatchLevelDataField(30, 0.9f);
        }
        break;
    case 2:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(45.0f);
        } else {
            DispatchLevelDataField(30, 0.9f);
        }
        break;
    case 3:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        } else {
            DispatchLevelDataField(30, 0.9f);
        }
        break;
    case 4:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        } else {
            DispatchLevelDataField(30, 0.9f);
        }
        break;
    case 5:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        } else {
            DispatchLevelDataField(30, 0.9f);
        }
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        } else {
            DispatchLevelDataField(30, 0.9f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        } else {
            DispatchLevelDataField(30, 0.9f);
        }
        break;
    }
    sub_09BF9(local_2);
    end;
}

event_46(arg0, arg1) {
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
    sub_09B93();
    local_3 = GetLevelDataValue(11, 0);
    if (local_3 >= 2) {
        if (GetLevelDataValue(13, arg0) + 700 < g[4110]) {
            ForwardArraySlotField0x9C(arg0, 43038);
            sub_0A81E(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 10 + 4);
        local_2 = sub_09DCB(90.0f);
        break;
    case 1:
        local_2 = sub_09DCB(60.0f);
        break;
    case 2:
        local_2 = sub_09DCB(45.0f);
        break;
    case 3:
        local_2 = sub_09DCB(30.0f);
        break;
    case 4:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(20.0f);
        }
        break;
    case 5:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(180.0f);
        }
        break;
    }
    sub_09BF9(local_2);
    end;
}

event_47(arg0, arg1) {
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
    sub_09B93();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    if (local_3 >= 2) {
        if (GetLevelDataValue(13, arg0) + 700 < g[4110]) {
            ForwardArraySlotField0x9C(arg0, 43038);
            sub_0A81E(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_09DCB(40.0f);
        break;
    case 1:
        g[4108] = 14.0f;
        local_2 = sub_09DCB(30.0f);
        break;
    case 2:
        g[4108] = 14.0f;
        local_2 = sub_09DCB(30.0f);
        break;
    case 3:
        g[4108] = 14.0f;
        local_2 = sub_09DCB(30.0f);
        break;
    case 4:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(15.0f);
        }
        break;
    case 5:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(15.0f);
        }
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(15.0f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(180.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_09BF9(local_2);
    end;
}

event_48(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1024;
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
        g[4108] = 5.0f;
        local_2 = sub_09DCB(180.0f);
        break;
    case 1:
        g[4108] = 20.0f;
        local_2 = sub_09DCB(30.0f);
        break;
    case 2:
        local_2 = sub_09DCB(60.0f);
        break;
    case 3:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(20.0f);
        }
        break;
    case 4:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    case 5:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(180.0f);
        }
        break;
    }
    sub_09BF9(local_2);
    end;
}

event_49(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 105);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 1000;
    g[4104] = 1024;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 0;
    g[4108] = 0;
    sub_09B93();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        DispatchLevelDataField(30, 0.97f);
        g[4108] = 0;
        local_2 = sub_09DCB(90.0f);
        break;
    case 1:
        DispatchLevelDataField(30, ForwardFloatAdd(0.92f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.07f)));
        local_2 = sub_09DCB(30.0f);
        break;
    case 2:
        DispatchLevelDataField(30, 0.99f);
        local_2 = sub_09DCB(45.0f);
        break;
    case 3:
        local_2 = sub_09DCB(45.0f);
        break;
    case 4:
        local_2 = sub_09DCB(45.0f);
        break;
    case 5:
        local_2 = sub_09DCB(30.0f);
        break;
    case 6:
        local_2 = sub_09DCB(30.0f);
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_09BF9(local_2);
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
    g[4107] = 1029;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_09DCB(180.0f);
        break;
    case 1:
        local_2 = sub_09DCB(180.0f);
        break;
    case 2:
        local_2 = sub_09DCB(180.0f);
        break;
    case 3:
        local_2 = sub_0A042(20.0f);
        break;
    case 4:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    case 5:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(180.0f);
        }
        break;
    }
    sub_09BF9(local_2);
    end;
}

event_51(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 120);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1031;
    g[4103] = 1000;
    g[4104] = 1200;
    g[4105] = 0;
    g[4106] = 0;
    g[4107] = 0;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        DispatchLevelDataField(30, 0.99f);
        g[4108] = 10.0f;
        local_2 = sub_09DCB(60.0f);
        break;
    case 1:
        local_2 = sub_09DCB(45.0f);
        break;
    case 2:
        local_2 = sub_09DCB(90.0f);
        break;
    case 3:
        local_2 = sub_09DCB(10.0f);
        break;
    case 4:
        local_2 = sub_09DCB(30.0f);
        break;
    case 5:
        local_2 = sub_09DCB(20.0f);
        break;
    case 6:
        local_2 = sub_09DCB(20.0f);
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(20.0f);
        }
        break;
    }
    sub_09BF9(local_2);
    end;
}

event_52(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 120);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1031;
    g[4103] = 1000;
    g[4104] = 1200;
    g[4105] = 0;
    g[4106] = 0;
    g[4107] = 0;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_09DCB(5.0f);
        break;
    case 1:
        local_2 = sub_09DCB(45.0f);
        break;
    case 2:
        g[4108] = 20.0f;
        local_2 = sub_09DCB(1.0f);
        break;
    case 3:
        local_2 = sub_09DCB(30.0f);
        break;
    case 4:
        local_2 = sub_09DCB(30.0f);
        break;
    case 5:
        local_2 = sub_09DCB(30.0f);
        break;
    case 6:
        local_2 = sub_09DCB(30.0f);
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    }
    sub_09BF9(local_2);
    end;
}

event_53(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 120);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 1031;
    g[4104] = 1000;
    g[4105] = 1024;
    g[4106] = 1027;
    g[4107] = 0;
    g[4108] = 0;
    sub_09B93();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_09DCB(180.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_09DCB(180.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_09DCB(30.0f);
        break;
    case 3:
        g[4108] = 0;
        local_2 = sub_09DCB(1.0f);
        break;
    case 4:
        local_2 = sub_09DCB(5.0f);
        break;
    case 5:
        local_2 = sub_09DCB(5.0f);
        break;
    case 6:
        local_2 = sub_09DCB(5.0f);
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_09BF9(local_2);
    end;
}

event_54(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1027;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1005;
    g[4107] = 1029;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_09DCB(180.0f);
        break;
    case 1:
        local_2 = sub_09DCB(180.0f);
        break;
    case 2:
        local_2 = sub_09DCB(180.0f);
        break;
    case 3:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(20.0f);
        }
        break;
    case 4:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    case 5:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(180.0f);
        }
        break;
    }
    sub_09BF9(local_2);
    end;
}

event_55(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 130);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 1000;
    g[4104] = 1029;
    g[4105] = 0;
    g[4106] = 0;
    g[4107] = 0;
    g[4108] = 0;
    sub_09B93();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_09DCB(180.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_09DCB(45.0f);
        break;
    case 2:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 3:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 4:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 5:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_09BF9(local_2);
    end;
}

event_56(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.99f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1007;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1005;
    g[4107] = 1000;
    g[4108] = 0;
    sub_09B93();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_09DCB(180.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_09DCB(45.0f);
        break;
    case 2:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(10.0f);
        }
        break;
    case 3:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 4:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 5:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_09BF9(local_2);
    end;
}

event_57(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 120);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1031;
    g[4103] = 1000;
    g[4104] = 1200;
    g[4105] = 0;
    g[4106] = 0;
    g[4107] = 0;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 20.0f;
        local_2 = sub_09DCB(60.0f);
        break;
    case 1:
        local_2 = sub_09DCB(45.0f);
        break;
    case 2:
        local_2 = sub_09DCB(45.0f);
        break;
    case 3:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 4:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 5:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(20.0f);
        }
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(20.0f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(20.0f);
        }
        break;
    }
    sub_09BF9(local_2);
    end;
}

event_58(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 1000;
    g[4104] = 1029;
    g[4105] = 0;
    g[4106] = 1024;
    g[4107] = 1027;
    g[4108] = 0;
    sub_09B93();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_09DCB(90.0f);
        break;
    case 1:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(20.0f);
        }
        break;
    case 2:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(45.0f);
        }
        break;
    case 3:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 4:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 5:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(30.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_09BF9(local_2);
    end;
}

event_59(arg0, arg1) {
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
        local_2 = sub_09DCB(45.0f);
        break;
    case 1:
        local_2 = sub_09DCB(30.0f);
        break;
    case 2:
        local_2 = sub_09DCB(30.0f);
        break;
    case 3:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(20.0f);
        }
        break;
    case 4:
        if (!sub_0A10E()) {
            local_2 = sub_09DCB(10.0f);
        }
        break;
    case 5:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    case 6:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(10.0f);
        }
        break;
    case 7:
        if (!sub_0A10E()) {
            local_2 = sub_0A042(180.0f);
        }
        break;
    }
    sub_09BF9(local_2);
    end;
}

sub_0CB97() {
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
                    local_5 = 44139;
                    break;
                case 1:
                    local_5 = 44139;
                    break;
                case 2:
                    local_5 = 45947;
                    break;
                case 3:
                    local_5 = 46313;
                    break;
                case 4:
                    local_5 = 43728;
                    break;
                case 5:
                    local_5 = 44139;
                    break;
                case 6:
                    local_5 = 46313;
                    break;
                case 7:
                    local_5 = 46313;
                    break;
                case 8:
                    local_5 = 43728;
                    break;
                case 9:
                    local_5 = 43728;
                    break;
                case 10:
                    local_5 = 44139;
                    break;
                case 11:
                    local_5 = 44139;
                    break;
                case 12:
                    local_5 = 43728;
                    break;
                case 13:
                    local_5 = 43728;
                    break;
                case 14:
                    local_5 = 44139;
                    break;
                case 15:
                    local_5 = 46313;
                    break;
                case 16:
                    local_5 = 44139;
                    break;
                case 17:
                    local_5 = 43728;
                    break;
                case 18:
                    local_5 = 44139;
                    break;
                case 19:
                    local_5 = 43728;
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
                    local_5 = 47924;
                    break;
                case 1:
                    local_5 = 44829;
                    break;
                case 2:
                    local_5 = 46644;
                    break;
                case 3:
                    local_5 = 46644;
                    break;
                case 4:
                    local_5 = 44829;
                    break;
                case 5:
                    local_5 = 44829;
                    break;
                case 6:
                    local_5 = 46644;
                    break;
                case 7:
                    local_5 = 47924;
                    break;
                case 8:
                    local_5 = 44829;
                    break;
                case 9:
                    local_5 = 44829;
                    break;
                case 10:
                    local_5 = 46644;
                    break;
                case 11:
                    local_5 = 46644;
                    break;
                case 12:
                    local_5 = 44829;
                    break;
                case 13:
                    local_5 = 44829;
                    break;
                case 14:
                    local_5 = 46644;
                    break;
                case 15:
                    local_5 = 46644;
                    break;
                case 16:
                    local_5 = 47924;
                    break;
                case 17:
                    local_5 = 46644;
                    break;
                case 18:
                    local_5 = 47924;
                    break;
                case 19:
                    local_5 = 46644;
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
                    local_5 = 48990;
                    break;
                case 1:
                    local_5 = 48990;
                    break;
                case 2:
                    local_5 = 49311;
                    break;
                case 3:
                    local_5 = 48268;
                    break;
                case 4:
                    local_5 = 48990;
                    break;
                case 5:
                    local_5 = 49311;
                    break;
                case 6:
                    local_5 = 48268;
                    break;
                case 7:
                    local_5 = 49311;
                    break;
                case 8:
                    local_5 = 48990;
                    break;
                case 9:
                    local_5 = 49311;
                    break;
                case 10:
                    local_5 = 48990;
                    break;
                case 11:
                    local_5 = 48268;
                    break;
                case 12:
                    local_5 = 49311;
                    break;
                case 13:
                    local_5 = 48268;
                    break;
                case 14:
                    local_5 = 48990;
                    break;
                case 15:
                    local_5 = 48990;
                    break;
                case 16:
                    local_5 = 48268;
                    break;
                case 17:
                    local_5 = 48990;
                    break;
                case 18:
                    local_5 = 48268;
                    break;
                case 19:
                    local_5 = 49311;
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
                    local_5 = 45233;
                    break;
                case 1:
                    local_5 = 45233;
                    break;
                case 2:
                    local_5 = 46644;
                    break;
                case 3:
                    local_5 = 49641;
                    break;
                case 4:
                    local_5 = 46644;
                    break;
                case 5:
                    local_5 = 45233;
                    break;
                case 6:
                    local_5 = 46644;
                    break;
                case 7:
                    local_5 = 49641;
                    break;
                case 8:
                    local_5 = 46644;
                    break;
                case 9:
                    local_5 = 45233;
                    break;
                case 10:
                    local_5 = 49641;
                    break;
                case 11:
                    local_5 = 46644;
                    break;
                case 12:
                    local_5 = 45233;
                    break;
                case 13:
                    local_5 = 46644;
                    break;
                case 14:
                    local_5 = 49641;
                    break;
                case 15:
                    local_5 = 49641;
                    break;
                case 16:
                    local_5 = 46644;
                    break;
                case 17:
                    local_5 = 49641;
                    break;
                case 18:
                    local_5 = 45233;
                    break;
                case 19:
                    local_5 = 46644;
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
                    local_5 = 44477;
                    break;
                case 1:
                    local_5 = 44477;
                    break;
                case 2:
                    local_5 = 50323;
                    break;
                case 3:
                    local_5 = 44477;
                    break;
                case 4:
                    local_5 = 50323;
                    break;
                case 5:
                    local_5 = 44477;
                    break;
                case 6:
                    local_5 = 44477;
                    break;
                case 7:
                    local_5 = 44477;
                    break;
                case 8:
                    local_5 = 50698;
                    break;
                case 9:
                    local_5 = 50323;
                    break;
                case 10:
                    local_5 = 44477;
                    break;
                case 11:
                    local_5 = 44477;
                    break;
                case 12:
                    local_5 = 50698;
                    break;
                case 13:
                    local_5 = 44477;
                    break;
                case 14:
                    local_5 = 50323;
                    break;
                case 15:
                    local_5 = 50323;
                    break;
                case 16:
                    local_5 = 51072;
                    break;
                case 17:
                    local_5 = 50323;
                    break;
                case 18:
                    local_5 = 50323;
                    break;
                case 19:
                    local_5 = 51072;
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
                    local_5 = 44477;
                    break;
                case 1:
                    local_5 = 44477;
                    break;
                case 2:
                    local_5 = 46313;
                    break;
                case 3:
                    local_5 = 46313;
                    break;
                case 4:
                    local_5 = 44477;
                    break;
                case 5:
                    local_5 = 44477;
                    break;
                case 6:
                    local_5 = 46313;
                    break;
                case 7:
                    local_5 = 51410;
                    break;
                case 8:
                    local_5 = 51410;
                    break;
                case 9:
                    local_5 = 46313;
                    break;
                case 10:
                    local_5 = 44477;
                    break;
                case 11:
                    local_5 = 46313;
                    break;
                case 12:
                    local_5 = 51410;
                    break;
                case 13:
                    local_5 = 51410;
                    break;
                case 14:
                    local_5 = 44477;
                    break;
                case 15:
                    local_5 = 46313;
                    break;
                case 16:
                    local_5 = 51410;
                    break;
                case 17:
                    local_5 = 51410;
                    break;
                case 18:
                    local_5 = 44477;
                    break;
                case 19:
                    local_5 = 51410;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    }
    return;
}
