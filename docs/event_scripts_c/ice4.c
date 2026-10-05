// ice4.db: 50 events, 44 subroutines (tools/kerovm_decompile.py)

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

sub_00524(arg0, arg1) {
    var local_2, local_3;
    local_2 = FindNthActorByTypeField0x16(arg0, 5, 0);
    local_3 = FindNthActorByTypeField0x16(arg0, 5, 1);
    if (local_2) {
        ClearTaskFlags(local_2, -1, 4);
    }
    if (local_3) {
        ClearTaskFlags(local_3, 1, 4);
    }
    return;
}

sub_00568(arg0, arg1) {
    var local_2, local_3;
    local_2 = FindNthActorByTypeField0x16(arg0, 5, 0);
    local_3 = FindNthActorByTypeField0x16(arg0, 5, 1);
    if (local_2) {
        SetTaskFlags(local_2, -1, 4);
    }
    if (local_3) {
        SetTaskFlags(local_3, 1, 4);
    }
    return;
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

sub_017A0(arg0, arg1, arg2, arg3, arg4, arg5, arg6) {
    StartSceneViewDuel(arg0, arg1, arg2, arg3, arg4, arg5, arg6, 1);
    return;
}

sub_017D4(arg0, arg1, arg2, arg3, arg4, arg5, arg6) {
    StartSceneViewDuel(arg0, arg1, arg2, arg3, arg4, arg5, arg6, 0);
    return;
}

sub_01A55(arg0) {
    var local_2;
    local_2 = GetLevelDataValue(8, 0);
    if (local_2 == 0 || local_2 == 1) {
        SetGimmickSeenBits(8, 1 << arg0);
        if (GetGimmickSeenBits(8) == 3) {
            UnlockBottleCap(36);
        }
    }
    return;
}

sub_01B94(arg0) {
    var local_2;
    local_2 = GetLevelDataValue(8, 0);
    if (local_2 == 0 || local_2 == 1) {
        SetGimmickSeenBits(11, 1 << arg0);
        if (GetGimmickSeenBits(11) == 15) {
            UnlockBottleCap(37);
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
            sub_05455();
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

sub_0298E(arg0, arg1) {
    var local_2, local_3, local_4;
    local_2 = GetLevelDataValue(5, 0);
    local_3 = UpdateLevelTallySoundAndCounter(33, arg1);
    local_4 = ForwardSpawnParams3(0, 2, 0, local_3, local_2);
    ForwardSpawnParams6(local_4, 1, 1.0f, 0);
    SetVec3FieldViaIndirectPtr0x38(local_4, 0, 2.0f, 0);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 21.36f, 6.0f, 12.31f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 21.36f, 6.0f, 12.31f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 21.36f, 6.0f, 12.31f);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 60.04f, 5.3f, 55.46f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 60.04f, 5.3f, 55.46f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 60.04f, 5.3f, 55.46f);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 9.51f, 0, 55.2f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 9.51f, 0, 55.2f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 9.51f, 0, 55.2f);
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

sub_05455() {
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
        ForwardAxisAngleToSceneRotation(-0.332f, -0.939f, 0.008f, 0.828f);
        SetVecXYZ(19.13f, 7.04f, 10.15f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 19.13f, 7.04f, 10.15f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 19.13f, 7.04f, 10.15f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 19.13f, 7.04f, 10.15f);
        }
        break;
    case 2:
        ForwardAxisAngleToSceneRotation(-0.054f, 0.989f, -0.134f, 2.222f);
        SetVecXYZ(62.69f, 6.36f, 57.49f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 62.69f, 6.36f, 57.49f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 62.69f, 6.36f, 57.49f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 62.69f, 6.36f, 57.49f);
        }
        break;
    case 3:
        ForwardAxisAngleToSceneRotation(-0.123f, -0.986f, 0.107f, 1.702f);
        SetVecXYZ(6.46f, 0.89f, 55.68f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 6.46f, 0.89f, 55.68f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 6.46f, 0.89f, 55.68f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 6.46f, 0.89f, 55.68f);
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
    case 5:
        sub_0298E(0, 0);
        SetSlotByteField0x70(2);
        break;
    case 9:
        sub_02F26(0, 0);
        break;
    }
    end;
}

event_2(arg0, arg1) {
    var local_2, local_3, local_4, local_5;
    local_3 = ForwardCurrentPlayerIndex();
    local_4 = GetLevelDataValue(5, 0);
    local_5 = GetActor(100);
    switch (arg1) {
    case 1:
        SetActorFlagsAndField0x18(1);
        StartSceneView(arg0, 1, 0);
        SetGameContextByte0x2F0(0);
        ForwardActorVecAndFloatToField0x300Group(arg0, 5.5f);
        PlaceFollowViewEye(5.0f, 30.0f, 12.0f);
        ForwardActorPair();
        StartTimingCountdown(0);
        SetMessageTexCacheSlotField0x8(arg0, 1, 1, 4);
        break;
    case 2:
        SetTimingCountdownStep(0, 3);
        break;
    case 3:
        SetTimingCountdownStep(0, 2);
        SetMessageTexCacheSlotField0x8(arg0, 1, 1, 2);
        break;
    case 4:
        StartSceneView(arg0, 2, 1);
        sub_017D4(arg0, GetLevelDataValue(5, 0), 13.0f, 90.0f, 9.0f, 0.5f, 0);
        SetGameContextByte0x2F0(18);
        SetTimingCountdownStep(0, 1);
        break;
    case 5:
        SetTimingCountdownStep(0, 0);
        sub_00524(arg0, 0);
        SetActorFlagsAndField0x18(16);
        sub_00568(arg0, 0);
        break;
    case 6:
        HandOverSceneView(arg0, 1, 1);
        ForwardActorVecAndFloatToField0x300Group(GetLevelDataValue(5, 0), 0.5f);
        SetGameContextByte0x2F0(1);
        break;
    case 7:
        SetActorFlagsAndField0x18(16);
        StopTimingCountdown(0);
        local_2 = GetTimingPressError(0);
        if (GetSlotByteField0x84(local_3) == 15 || GetSlotByteField0x84(local_3) == 7) {
            sub_02883(local_5, 5);
        } else if (local_2 == 0) {
            sub_02883(local_5, 5);
        } else if (local_2 < 2) {
            sub_02883(local_5, 4);
        } else if (local_2 < 10) {
            sub_02883(local_5, 3);
        } else if (local_2 < 20) {
            sub_02883(local_5, 2);
            if (GetSlotByteField0x84(local_3) != 7) {
                SetSlotByteField0x70(5);
            }
        } else if (local_2 < 30) {
            sub_02883(local_5, 1);
            if (GetSlotByteField0x84(local_3) != 7) {
                SetSlotByteField0x70(5);
            }
        } else {
            sub_02883(local_5, 0);
            if (GetSlotByteField0x84(local_3) != 7) {
                SetSlotByteField0x70(6);
            }
        }
        ForwardActorPoolValue(0);
        ForwardActorPair();
        SetMessageTexCacheSlotField0x8(arg0, 1, 1, 0);
        sub_01A55(0);
        break;
    }
    end;
}

event_3(arg0, arg1) {
    var local_2, local_3, local_4, local_5, local_6;
    local_3 = ForwardCurrentPlayerIndex();
    local_4 = GetLevelDataValue(5, 0);
    local_5 = GetActor(101);
    local_6 = GetLevelDataValue(9, 0);
    switch (arg1) {
    case 1:
        SetActorFlagsAndField0x18(1);
        StartSceneView(arg0, 1, 0);
        SetGameContextByte0x2F0(0);
        ForwardActorVecAndFloatToField0x300Group(arg0, 5.5f);
        PlaceFollowViewEye(5.0f, 30.0f, 12.0f);
        ForwardActorPair();
        StartTimingCountdown(0);
        SetMessageTexCacheSlotField0x8(arg0, 1, 1, 4);
        break;
    case 2:
        SetTimingCountdownStep(0, 3);
        break;
    case 3:
        SetTimingCountdownStep(0, 2);
        SetMessageTexCacheSlotField0x8(arg0, 1, 1, 2);
        break;
    case 4:
        StartSceneView(arg0, 2, 0);
        sub_017D4(arg0, GetLevelDataValue(5, 0), 13.0f, 90.0f, 9.0f, 0.5f, 0);
        SetGameContextByte0x2F0(18);
        SetTimingCountdownStep(0, 1);
        break;
    case 5:
        SetTimingCountdownStep(0, 0);
        sub_00524(arg0, 0);
        SetActorFlagsAndField0x18(16);
        sub_00568(arg0, 0);
        break;
    case 6:
        HandOverSceneView(arg0, 1, 1);
        ForwardActorVecAndFloatToField0x300Group(GetLevelDataValue(5, 0), 0.5f);
        SetGameContextByte0x2F0(1);
        break;
    case 7:
        SetActorFlagsAndField0x18(16);
        StopTimingCountdown(0);
        local_2 = GetTimingPressError(0);
        if (GetSlotByteField0x84(local_3) == 15 || GetSlotByteField0x84(local_3) == 7) {
            sub_02883(local_5, 5);
        } else if (local_2 == 0) {
            sub_02883(local_5, 5);
        } else if (local_2 < 2) {
            sub_02883(local_5, 4);
        } else if (local_2 < 10) {
            sub_02883(local_5, 3);
        } else if (local_2 < 20) {
            sub_02883(local_5, 2);
            if (GetSlotByteField0x84(local_3) != 7) {
                SetSlotByteField0x70(5);
            }
        } else if (local_2 < 30) {
            sub_02883(local_5, 1);
            if (GetSlotByteField0x84(local_3) != 7) {
                SetSlotByteField0x70(5);
            }
        } else {
            sub_02883(local_5, 0);
            if (GetSlotByteField0x84(local_3) != 7) {
                SetSlotByteField0x70(6);
            }
        }
        ForwardActorPoolValue(0);
        ForwardActorPair();
        SetMessageTexCacheSlotField0x8(arg0, 1, 1, 0);
        sub_01A55(1);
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
    HitLilyPad(GetActor(54));
    end;
}

event_6(arg0, arg1) {
    HitLilyPad(GetActor(57));
    end;
}

event_7(arg0, arg1) {
    HitLilyPad(GetActor(60));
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
    switch (arg1) {
    case 0:
        StartSceneView(arg0, 1, 1);
        local_2 = GetLevelDataValue(5, 0);
        sub_017A0(arg0, local_2, 4.0f, 0, 3.0f, 0, 0);
        SetGameContextByte0x2F0(18);
        break;
    case 1:
        DispatchActorExtraDataField0x1C(arg0, 30);
        break;
    case 2:
        DispatchActorExtraDataField0x1C(arg0, 50);
        break;
    case 3:
        DispatchActorExtraDataField0x1C(arg0, 70);
        break;
    case 4:
        DispatchActorExtraDataField0x1C(arg0, 100);
        break;
    case 5:
        break;
    case 6:
        HandOverSceneView(arg0, 0, 1);
        ForwardActorPair();
        break;
    }
    end;
}

event_10(arg0, arg1) {
    switch (arg1) {
    case 0:
        break;
    case 1:
        DispatchActorExtraDataField0x1C(arg0, 10);
        break;
    case 2:
        DispatchActorExtraDataField0x1C(arg0, 30);
        break;
    case 3:
        DispatchActorExtraDataField0x1C(arg0, 50);
        break;
    case 4:
        DispatchActorExtraDataField0x1C(arg0, 70);
        break;
    case 5:
        break;
    case 6:
        break;
    }
    end;
}

event_11(arg0, arg1) {
    var local_2;
    local_2 = ForwardCurrentPlayerIndex();
    switch (arg1) {
    case 1:
        StartSceneView(arg0, 1, 1);
        SetGameContextByte0x2F0(11);
        SetCornerShotBase(arg0);
        SetCornerShotCorner(1);
        ForwardActorVecAndFloatToField0x300Group(arg0, 0);
        ForwardActorPair();
        break;
    case 2:
        StartSceneView(arg0, 2, 1);
        SetGameContextByte0x2F0(1);
        ForwardActorVecAndFloatToField0x300Group(arg0, 2.0f);
        PlaceFollowViewEye(180.0f, 0, 15.0f);
        ForwardActorPair();
        break;
    case 3:
        if (GetSlotByteField0x84(local_2) != 7) {
            SetSlotByteField0x70(4);
        }
        ForwardActorVecAndFloatToField0x300Group(GetLevelDataValue(5, 0), 0);
        ForwardActorPair();
        break;
    case 4:
        HandOverSceneView(arg0, 0, 1);
        ForwardActorPair();
        sub_01B94(0);
        break;
    }
    end;
}

event_12(arg0, arg1) {
    var local_2;
    local_2 = ForwardCurrentPlayerIndex();
    switch (arg1) {
    case 1:
        StartSceneView(arg0, 1, 1);
        SetGameContextByte0x2F0(11);
        SetCornerShotBase(arg0);
        SetCornerShotCorner(1);
        ForwardActorVecAndFloatToField0x300Group(arg0, 0);
        ForwardActorPair();
        break;
    case 2:
        StartSceneView(arg0, 2, 1);
        SetGameContextByte0x2F0(1);
        ForwardActorVecAndFloatToField0x300Group(arg0, 2.0f);
        PlaceFollowViewEye(180.0f, 0, 15.0f);
        ForwardActorPair();
        break;
    case 3:
        if (GetSlotByteField0x84(local_2) != 7) {
            SetSlotByteField0x70(4);
        }
        ForwardActorVecAndFloatToField0x300Group(GetLevelDataValue(5, 0), 0);
        ForwardActorPair();
        break;
    case 4:
        HandOverSceneView(arg0, 0, 1);
        ForwardActorPair();
        sub_01B94(1);
        break;
    }
    end;
}

event_13(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(192));
    end;
}

event_14(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(194));
    end;
}

event_15(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(196));
    end;
}

event_16(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(284));
    end;
}

event_17(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(381));
    end;
}

event_18(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(382));
    end;
}

event_19(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(383));
    end;
}

event_20(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(384));
    end;
}

event_21(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(414));
    end;
}

event_22(arg0, arg1) {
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

event_23(arg0, arg1) {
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

event_24(arg0, arg1) {
    switch (arg1) {
    case 0:
        CopySceneSlotView(1, 0);
        ForwardActorPoolValue(1);
        SetGameContextByte0x2F0(0);
        ForwardActorVecAndFloatToField0x300Group(arg0, -1.0f);
        PlaceFollowViewEye(0, 0, 3.0f);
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
        LookupAndStoreFieldPair(arg0, 4);
        break;
    case 2:
        sub_00848(arg0, 5);
        sub_02ECB(arg0, 2);
        break;
    case 3:
        RecordPlayerItemSlotOrIncrementSoundCategoryCounter(ForwardCurrentPlayerIndex(), 4);
        ForwardActorPoolValue(0);
        ForwardActorPair();
        break;
    case 4:
        break;
    }
    end;
}

sub_0766D() {
    var local_2, local_3;
    local_3 = GetActor(606);
    local_2 = ForwardAllocActor(5, local_3, -1);
    if (local_2) {
        ClearBitFlagOnIndirectPtr1(local_2, 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(local_2, 0x100000 | 0x40000);
        AllocTaskWithRateBlockAndSpawnTemplate(local_3, local_2, 0, 100, 71);
        SetTaskRadius(local_2, 0, 0.3f);
        SetTaskSpeedSpread(local_2, 0, 2.0f);
        SetTaskFlags(local_2, 0, 2048);
        AllocTaskWithRateBlockAndSpawnTemplate(local_3, local_2, 1, 100, 72);
        SetTaskRadius(local_2, 1, 0);
        SetTaskFlags(local_2, 1, 2048);
        SetTaskFlags(local_2, -1, 32);
    }
    return;
}

event_25(arg0, arg1) {
    var local_4, local_5, local_6, local_7, local_8;
    if (CheckMusicEnabled()) {
        DispatchOneArgByFlag1(3, 1);
    }
    SetLevelDataField0x85F8(70);
    sub_02185();
    SetSkyDomePosition(37.0f, -5.0f, 37.0f);
    QueueActorSpawnB(GetActor(400), 73);
    QueueActorSpawnB(GetActor(401), 73);
    QueueActorSpawnB(GetActor(402), 73);
    QueueActorSpawnB(GetActor(403), 73);
    QueueActorSpawnB(GetActor(404), 73);
    QueueActorSpawnB(GetActor(405), 73);
    QueueActorSpawnB(GetActor(406), 73);
    QueueActorSpawnB(GetActor(407), 73);
    QueueActorSpawnB(GetActor(408), 73);
    QueueActorSpawnB(GetActor(409), 73);
    QueueActorSpawnB(GetActor(410), 73);
    QueueActorSpawnB(GetActor(411), 73);
    QueueActorSpawnB(GetActor(412), 73);
    QueueActorSpawnB(GetActor(11), 74);
    QueueActorSpawnB(GetActor(12), 74);
    QueueActorSpawnB(GetActor(13), 74);
    QueueActorSpawnB(GetActor(14), 74);
    QueueActorSpawnB(GetActor(15), 74);
    QueueActorSpawnB(GetActor(16), 74);
    QueueActorSpawnB(GetActor(17), 74);
    QueueActorSpawnB(GetActor(18), 74);
    QueueActorSpawnB(GetActor(19), 74);
    QueueActorSpawnB(GetActor(20), 74);
    sub_08DCF();
    sub_0766D();
    sub_0BB2F();
    ForwardVoidCallToResetSpawnParamRecordCluster();
    ForwardTwoValuesSwitch1(0, 0, 1.5f);
    ForwardTwoValuesSwitch1(0, 1, 1.1562f);
    ForwardTwoValuesSwitch1(0, 2, 0.812475f);
    ForwardTwoValuesSwitch1(0, 3, 0.46875f);
    SetActorExtraDataField0x1CPacked(GetActor(69), 50);
    ForwardLookupToSetCurrentActorContext(69);
    ForwardActorSoundEventFromSlot(70);
    ForwardActorSoundEventFromSlot(71);
    ForwardActorSoundEventFromSlot(72);
    ForwardActorSoundEventFromSlot(73);
    ForwardActorSoundEventFromSlot(74);
    ForwardActorSoundEventFromSlot(123);
    ForwardActorSoundEventFromSlot(125);
    ForwardActorSoundEventFromSlot(126);
    ForwardActorSoundEventFromSlot(127);
    ForwardActorSoundEventFromSlot(128);
    ForwardActorSoundEventFromSlot(130);
    ForwardActorSoundEventFromSlot(131);
    ForwardActorSoundEventFromSlot(132);
    ForwardActorSoundEventFromSlot(133);
    ForwardActorSoundEventFromSlot(134);
    ForwardActorSoundEventFromSlot(135);
    ForwardActorSoundEventFromSlot(136);
    ForwardActorSoundEventFromSlot(137);
    ForwardActorSoundEventFromSlot(138);
    ForwardActorSoundEventFromSlot(139);
    ForwardActorSoundEventFromSlot(140);
    ForwardActorSoundEventFromSlot(201);
    ForwardActorSoundEventFromSlot(202);
    ForwardActorSoundEventFromSlot(203);
    ForwardActorSoundEventFromSlot(204);
    ForwardActorSoundEventFromSlot(205);
    ForwardActorSoundEventFromSlot(206);
    ForwardActorSoundEventFromSlot(207);
    ForwardActorSoundEventFromSlot(208);
    ForwardActorSoundEventFromSlot(227);
    InitActorCollisionShapeAndLevelExitCallback(50, ForwardFloatAdd(3.01f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(51, ForwardFloatAdd(3.01f, 0.05f), 6.5f);
    InitActorCollisionShapeAndLevelExitCallback(52, ForwardFloatAdd(3.01f, 0.05f), 5.5f);
    InitActorCollisionShapeAndLevelExitCallback(53, ForwardFloatAdd(3.01f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(171, ForwardFloatAdd(2.01f, 0.05f), 6.5f);
    InitActorCollisionShapeAndLevelExitCallback(218, ForwardFloatAdd(2.01f, 0.05f), 7.0f);
    ForwardSpawnParams5(GetActor(54), GetActor(57), 26144, 48.0f, 31.0f);
    AttachType8ControllerActor(GetActor(55), 1);
    ForwardSpawnParams5(GetActor(57), GetActor(60), 26474, 36.0f, 54.5f);
    AttachType8ControllerActor(GetActor(58), 1);
    ForwardSpawnParams5(GetActor(60), GetActor(54), 26807, 25.0f, 34.0f);
    AttachType8ControllerActor(GetActor(61), 1);
    SetActorExtraDataFloatField0x68(GetActor(54), 0.9f);
    SetLilyPadTextures(GetActor(54), GetActor(55), 112, 113, 114, 115);
    SetActorExtraDataFloatField0x68(GetActor(57), 0.9f);
    SetLilyPadTextures(GetActor(57), GetActor(58), 112, 113, 114, 115);
    SetActorExtraDataFloatField0x68(GetActor(60), 0.9f);
    SetLilyPadTextures(GetActor(60), GetActor(61), 112, 113, 114, 115);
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
    SetActorExtraDataField0x1CPacked(GetActor(169), 100);
    SetActorExtraDataField0x1CPacked(GetActor(170), 100);
    SetActorExtraDataField0x1CPacked(GetActor(219), 50);
    SetActorExtraDataField0x1CPacked(GetActor(220), 50);
    SetActorExtraDataField0x1CPacked(GetActor(221), 50);
    SetActorExtraDataField0x1CPacked(GetActor(222), 50);
    SetActorExtraDataField0x1CPacked(GetActor(223), 50);
    SetActorExtraDataField0x1CPacked(GetActor(224), 50);
    SetActorExtraDataField0x1CPacked(GetActor(225), 50);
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
    SetActorExtraDataField0x1CPacked(GetActor(241), 10);
    SetActorExtraDataField0x1CPacked(GetActor(242), 10);
    SetActorExtraDataField0x1CPacked(GetActor(243), 10);
    SetActorExtraDataField0x1CPacked(GetActor(244), 50);
    SetActorExtraDataField0x1CPacked(GetActor(245), 10);
    SetActorExtraDataField0x1CPacked(GetActor(246), 50);
    SetActorExtraDataField0x1CPacked(GetActor(247), 50);
    SetActorExtraDataField0x1CPacked(GetActor(248), 50);
    SetActorExtraDataField0x1CPacked(GetActor(249), 50);
    SetActorExtraDataField0x1CPacked(GetActor(250), 50);
    SetActorExtraDataField0x1CPacked(GetActor(251), 50);
    SetActorExtraDataField0x1CPacked(GetActor(252), 50);
    SetActorExtraDataField0x1CPacked(GetActor(253), 50);
    SetActorExtraDataField0x1CPacked(GetActor(254), 50);
    SetActorExtraDataField0x1CPacked(GetActor(255), 50);
    SetActorExtraDataField0x1CPacked(GetActor(256), 50);
    SetActorExtraDataField0x1CPacked(GetActor(257), 50);
    SetActorExtraDataField0x1CPacked(GetActor(259), 200);
    SetActorExtraDataField0x1CPacked(GetActor(260), 200);
    SetActorExtraDataField0x1CPacked(GetActor(261), 50);
    SetActorExtraDataField0x1CPacked(GetActor(262), 50);
    SetActorExtraDataField0x1CPacked(GetActor(263), 50);
    SetActorExtraDataField0x1CPacked(GetActor(264), 50);
    SetActorExtraDataField0x1CPacked(GetActor(265), 50);
    SetActorExtraDataField0x1CPacked(GetActor(266), 10);
    SetActorExtraDataField0x1CPacked(GetActor(267), 10);
    SetActorExtraDataField0x1CPacked(GetActor(268), 10);
    SetActorExtraDataField0x1CPacked(GetActor(269), 10);
    SetActorExtraDataField0x1CPacked(GetActor(270), 10);
    SetActorExtraDataField0x1CPacked(GetActor(271), 10);
    SetActorExtraDataField0x1CPacked(GetActor(272), 10);
    SetActorExtraDataField0x1CPacked(GetActor(273), 10);
    SetActorExtraDataField0x1CPacked(GetActor(274), 50);
    SetActorExtraDataField0x1CPacked(GetActor(285), 10);
    SetActorExtraDataField0x1CPacked(GetActor(286), 10);
    SetActorExtraDataField0x1CPacked(GetActor(287), 10);
    SetActorExtraDataField0x1CPacked(GetActor(288), 10);
    SetActorExtraDataField0x1CPacked(GetActor(289), 10);
    SetActorExtraDataField0x1CPacked(GetActor(290), 10);
    SetActorExtraDataField0x1CPacked(GetActor(291), 10);
    SetActorExtraDataField0x1CPacked(GetActor(292), 10);
    SetActorExtraDataField0x1CPacked(GetActor(293), 10);
    SetActorExtraDataField0x1CPacked(GetActor(294), 10);
    SetActorExtraDataField0x1CPacked(GetActor(295), 10);
    SetActorExtraDataField0x1CPacked(GetActor(296), 10);
    SetActorExtraDataField0x1CPacked(GetActor(318), 10);
    SetActorExtraDataField0x1CPacked(GetActor(319), 10);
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
    SetActorExtraDataField0x1CPacked(GetActor(351), 50);
    SetActorExtraDataField0x1CPacked(GetActor(352), 50);
    SetActorExtraDataField0x1CPacked(GetActor(353), 50);
    SetActorExtraDataField0x1CPacked(GetActor(354), 50);
    SetActorExtraDataField0x1CPacked(GetActor(355), 50);
    SetActorExtraDataField0x1CPacked(GetActor(356), 50);
    SetActorExtraDataField0x1CPacked(GetActor(357), 50);
    SetActorExtraDataField0x1CPacked(GetActor(358), 50);
    SetActorExtraDataField0x1CPacked(GetActor(359), 50);
    SetActorExtraDataField0x1CPacked(GetActor(360), 50);
    SetActorExtraDataField0x1CPacked(GetActor(361), 50);
    SetActorExtraDataField0x1CPacked(GetActor(362), 100);
    SetActorExtraDataField0x1CPacked(GetActor(373), 50);
    SetActorExtraDataField0x1CPacked(GetActor(374), 10);
    SetActorExtraDataField0x1CPacked(GetActor(375), 10);
    SetActorExtraDataField0x1CPacked(GetActor(376), 10);
    SetActorExtraDataField0x1CPacked(GetActor(76), 100);
    SetActorExtraDataField0x1CPacked(GetActor(77), 50);
    SetActorExtraDataField0x1CPacked(GetActor(78), 50);
    SetActorExtraDataField0x1CPacked(GetActor(79), 50);
    SetActorExtraDataField0x1CPacked(GetActor(80), 10);
    SetActorExtraDataField0x1CPacked(GetActor(81), 10);
    SetActorExtraDataField0x1CPacked(GetActor(82), 10);
    SetActorExtraDataField0x1CPacked(GetActor(83), 10);
    SetActorExtraDataField0x1CPacked(GetActor(63), 100);
    SetActorExtraDataField0x1CPacked(GetActor(64), 100);
    SetActorExtraDataField0x1CPacked(GetActor(65), 100);
    SetBitFlagOnIndirectPtr1(GetActor(63), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(64), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(65), 64 | 0x20000000);
    local_6 = GetLevelDataValue(10, 0);
    local_7 = GetLevelDataValue(9, 0);
    if (local_6 == 1 && local_7 == 2 || local_6 == 2 && local_7 == 1) {
        ClearBitFlagOnIndirectPtr1(GetActor(65), 64 | 0x20000000);
    } else if (local_6 == 1 && local_7 == 3 || local_6 == 3 && local_7 == 1) {
        ClearBitFlagOnIndirectPtr1(GetActor(64), 64 | 0x20000000);
    } else if (local_6 == 2 && local_7 == 3 || local_6 == 3 && local_7 == 2) {
        ClearBitFlagOnIndirectPtr1(GetActor(63), 64 | 0x20000000);
    }
    local_8 = SpawnFrozo(100);
    sub_0035F(GetActor(100));
    SetActorExtraDataField0x1CPacked(GetActor(119), 100);
    SetActorExtraDataBitFlag0x1F(GetActor(119));
    SetBitFlagOnIndirectPtr1(GetActor(119), 64 | 0x20000000);
    SpawnFrozo(101);
    sub_0035F(GetActor(101));
    SetActorExtraDataField0x1CPacked(GetActor(116), 100);
    SetActorExtraDataField0x1CPacked(GetActor(117), 100);
    SetActorExtraDataField0x1CPacked(GetActor(118), 100);
    SetActorExtraDataBitFlag0x1F(GetActor(116));
    SetActorExtraDataBitFlag0x1F(GetActor(117));
    SetActorExtraDataBitFlag0x1F(GetActor(118));
    SetBitFlagOnIndirectPtr1(GetActor(116), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(117), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(118), 64 | 0x20000000);
    SetActorExtraDataField0x1CPacked(GetActor(258), 100);
    SetBitFlagOnIndirectPtr1(GetActor(258), 64 | 0x20000000);
    local_7 = GetLevelDataValue(9, 0);
    if (local_7 == 2) {
        RotateAndNormalizeBaseVectorsAndSetFlag1(GetActor(101), 1, 90.0f);
        ClearBitFlagOnIndirectPtr1(GetActor(258), 64 | 0x20000000);
    } else if (local_7 == 3) {
        RotateAndNormalizeBaseVectorsAndSetFlag1(GetActor(101), 1, -90.0f);
    } else {
        RotateAndNormalizeBaseVectorsAndSetFlag1(GetActor(101), 1, 180.0f);
    }
    local_4 = ForwardTwoLookupsWithOffsetAndResult1(102, 103);
    SpawnMarkerDecalSlot(GetActor(103), 1.5f);
    StoreIndexedRingEntryAndField(local_4, 0, 1.5f, 1);
    StoreIndexedRingEntryAndField(local_4, 1, 1.0f, 4);
    StoreIndexedRingEntryAndField(local_4, 2, 0.5f, 7);
    ForwardIntVec3Float1(local_4, 11.0f, 10.0f, 60.0f, 1.5f);
    ForwardIntVec3Float1(local_4, 20.0f, 11.0f, 58.0f, 2.26f);
    ForwardIntVec3Float1(local_4, 40.0f, 13.0f, 65.0f, 2.0f);
    ForwardIntVec3Float1(local_4, 53.0f, 15.0f, 72.0f, 2.0f);
    ForwardIntVec3Float1(local_4, 62.5f, 16.0f, 57.0f, 2.2f);
    ForwardIntVec3Float1(local_4, 58.0f, 18.0f, 46.0f, 1.5f);
    ForwardIntVec3Float1(local_4, 44.0f, 18.0f, 38.0f, 2.0f);
    ForwardIntVec3Float1(local_4, 32.0f, 20.0f, 30.0f, 2.5f);
    ForwardIntVec3Float1(local_4, 23.0f, 20.0f, 19.0f, 1.5f);
    ForwardIntVec3Float1(local_4, 11.0f, 20.0f, 12.0f, 1.5f);
    ForwardIntVec3Float2(local_4, 6.0f, 15.2f, 43.0f, 2.0f);
    ForwardIntVec3Float2(local_4, 9.0f, 16.0f, 47.0f, 2.0f);
    ForwardIntVec3Float2(local_4, 13.0f, 15.3f, 43.0f, 2.0f);
    ForwardIntVec3Float2(local_4, 11.5f, 14.4f, 40.0f, 2.0f);
    ForwardIntVec3Float2(local_4, 7.5f, 15.0f, 40.0f, 2.0f);
    local_5 = ForwardTwoLookupsWithOffsetAndResult1(173, 172);
    SpawnMarkerDecalSlot(GetActor(172), 1.5f);
    StoreIndexedRingEntryAndField(local_5, 0, 1.5f, 1);
    StoreIndexedRingEntryAndField(local_5, 1, 1.0f, 3);
    StoreIndexedRingEntryAndField(local_5, 2, 0.5f, 5);
    ForwardIntVec3Float1(local_5, 56.0f, 10.0f, 47.0f, 2.0f);
    ForwardIntVec3Float1(local_5, 35.8f, 12.0f, 50.5f, 2.5f);
    ForwardIntVec3Float1(local_5, 16.0f, 14.0f, 55.0f, 2.0f);
    ForwardIntVec3Float1(local_5, 15.0f, 18.0f, 31.0f, 2.0f);
    ForwardIntVec3Float1(local_5, 17.0f, 20.0f, 23.0f, 1.6f);
    ForwardIntVec3Float1(local_5, 25.5f, 20.0f, 16.0f, 1.8f);
    ForwardIntVec3Float1(local_5, 33.0f, 20.0f, 8.0f, 2.0f);
    ForwardIntVec3Float1(local_5, 40.0f, 20.0f, 2.0f, 2.0f);
    ForwardIntVec3Float2(local_5, 61.0f, 15.2f, 36.0f, 2.0f);
    ForwardIntVec3Float2(local_5, 59.0f, 16.0f, 40.0f, 2.0f);
    ForwardIntVec3Float2(local_5, 63.0f, 15.3f, 42.0f, 2.0f);
    ForwardIntVec3Float2(local_5, 66.0f, 14.4f, 40.0f, 2.0f);
    ForwardIntVec3Float2(local_5, 64.0f, 15.0f, 36.0f, 2.0f);
    InitCloud(GetActor(174), 27949, 2, GetActor(174), GetActor(175), GetActor(176));
    SpawnScaledActorCopy(GetActor(174), GetActor(177), 61);
    InitActorLink(GetActor(416), GetActor(417));
    SetBitFlagOnIndirectPtr1(GetActor(193), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(195), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(197), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(283), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(377), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(378), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(379), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(380), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(415), 8192);
    ForwardSpawnParams1(GetActor(189), GetActor(192), 28738, 32.0f, 20.0f);
    ForwardSpawnParams1(GetActor(190), GetActor(194), 28738, 37.0f, 32.0f);
    ForwardSpawnParams1(GetActor(191), GetActor(196), 28738, 12.0f, 55.0f);
    ForwardSpawnParams1(GetActor(282), GetActor(284), 28738, 32.7f, 46.2f);
    ForwardSpawnParams1(GetActor(385), GetActor(381), 28738, 49.0f, 29.0f);
    ForwardSpawnParams1(GetActor(386), GetActor(382), 28738, 65.0f, 58.5f);
    ForwardSpawnParams1(GetActor(387), GetActor(383), 28738, 55.0f, 63.0f);
    ForwardSpawnParams1(GetActor(388), GetActor(384), 28738, 6.0f, 47.0f);
    ForwardSpawnParams1(GetActor(413), GetActor(414), 28738, 17.0f, 47.0f);
    sub_011D4(198);
    sub_011D4(199);
    sub_011D4(200);
    sub_011D4(226);
    InitFly(275, 0, 0);
    sub_011D4(276);
    sub_011D4(277);
    sub_011D4(280);
    sub_011D4(281);
    sub_011D4(363);
    sub_011D4(364);
    sub_011D4(365);
    sub_011D4(366);
    sub_011D4(367);
    sub_011D4(368);
    sub_011D4(369);
    sub_011D4(370);
    sub_011D4(371);
    sub_011D4(372);
    sub_011D4(84);
    sub_030A3();
    SpawnGimmickModels();
    InitMysterySpace(209, 389, 2.0f);
    InitMysterySpace(210, 390, 2.0f);
    InitMysterySpace(211, 391, 2.0f);
    InitMysterySpace(213, 392, 1.0f);
    InitMysterySpace(214, 393, 2.0f);
    InitMysterySpace(215, 394, 1.0f);
    InitMysterySpace(216, 395, 1.0f);
    InitMysterySpace(212, 396, 2.0f);
    InitMysterySpace(75, 397, 2.0f);
    sub_0073E();
    sub_0167D(GetActor(209));
    sub_0167D(GetActor(210));
    sub_0167D(GetActor(211));
    sub_0167D(GetActor(213));
    sub_0167D(GetActor(214));
    sub_0167D(GetActor(215));
    sub_0167D(GetActor(216));
    sub_0167D(GetActor(212));
    sub_0167D(GetActor(75));
    end;
}

sub_08DCF() {
    var local_2, local_3;
    local_3 = GetActor(21);
    if (local_3) {
        local_2 = AllocRenderSlotEntry(0, 23, -1);
        SetActorSubStateWord0x0(local_2, local_3);
        SetActorSubStateVec2AndClearFlags(local_2, 0, -0.2f);
        ScatterTreeTextureOffsets(local_2, 0, 0.5f);
    }
    return;
}

sub_08E17() {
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

sub_08E7D(arg0) {
    var local_2, local_3, local_4;
    if (arg0 >= 0) {
        DispatchLevelDataField(24, arg0);
        local_2 = ForwardLevelDataParams3(arg0, 0);
        local_3 = ForwardLevelDataParams3(arg0, 1);
        local_4 = ForwardLevelDataParams3(arg0, 2);
        ForwardVec3(local_2, local_3, local_4);
        sub_094E8();
    } else {
        ForwardVec3FromLevelData();
        DispatchLevelDataField(24, -1);
        sub_09A20();
    }
    DispatchLevelDataField(20, 0);
    return;
}

sub_08EE8(arg0) {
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

sub_08F3B(arg0) {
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

sub_09005(arg0) {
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

sub_0904F(arg0) {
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
                if (!(!sub_08EE8(local_7))) {
                    local_6 = DispatchLevelDataField(9, 0);
                    if (local_5 >= local_6 && sub_09418()) {
                        local_7 = sub_09005(local_6) + sub_08F3B(local_7);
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

sub_09147(arg0) {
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
                    if (sub_09418()) {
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

sub_092C6(arg0) {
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

sub_09392() {
    var local_2, local_3, local_4;
    local_3 = DispatchLevelDataField(18, 0);
    local_4 = DispatchLevelDataField(15, 0);
    if (local_3 > local_4) {
        if (ForwardFloatMul(local_4, 0.5f) > DispatchLevelDataField(12, 0)) {
            sub_09A20();
            g[4101] = DispatchLevelDataField(12, 0);
            if (ForwardFloatMul(local_4, 0.5f) < g[4101]) {
                if (sub_094E8()) {
                    return 1;
                }
            }
        } else {
            local_2 = sub_094E8();
        }
    } else {
        local_2 = 0;
    }
    return local_2;
}

sub_09418() {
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
        sub_09859();
        local_3 = sub_09704();
    }
    DispatchLevelDataField(4, local_5);
    DispatchLevelDataField(5, local_6);
    local_2 = local_3;
    return local_2;
}

sub_094E8() {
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
        sub_09859();
        sub_0957F();
        sub_0991A();
        CloseEventMessageWidget();
    }
    CloseEventMessageWidget();
    return;
}

sub_0957F() {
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
        sub_09831(g[4101]);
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
            sub_099AA();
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

sub_09831(arg0) {
    var local_2;
    local_2 = DispatchLevelDataField(0, 0);
    if (fabsf(local_2) >= 0.5f) {
        DispatchLevelDataField(6, local_2);
    }
    return;
}

sub_09859() {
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

sub_0991A() {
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

sub_099AA() {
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
            goto L09A14;
        }
        if (local_2 < g[4097]) {
            goto L09A14;
        }
        local_3 += 1;
    } while (local_3 < 30);
    local_5 = local_6;
L09A14:
    DispatchLevelDataField(4, local_5);
    return;
}

sub_09A20() {
    var local_2, local_3, local_4, local_5;
    g[4097] = DispatchLevelDataField(9, 0);
    g[4101] = DispatchLevelDataField(12, 0);
    local_2 = g[4101];
    local_4 = DispatchLevelDataField(1, 0);
    do {
        local_3 = local_2;
        local_5 = local_4;
        local_4 = DispatchLevelDataField(7, -1.0f);
        sub_09831(local_2);
        DispatchLevelDataField(21, 0);
        local_2 = DispatchLevelDataField(12, 0);
    } while (local_2 > local_3 && local_2 < g[4097]);
    DispatchLevelDataField(4, local_5);
    return;
}

event_26(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1029;
    g[4107] = 0;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_09392()) {
            local_2 = sub_0904F(10.0f);
        }
        break;
    case 1:
        if (!sub_09392()) {
            local_2 = sub_0904F(10.0f);
        }
        break;
    case 2:
        if (!sub_09392()) {
            local_2 = sub_0904F(10.0f);
        }
        break;
    case 3:
        if (!sub_09392()) {
            local_2 = sub_0904F(10.0f);
        }
        break;
    case 4:
        if (!sub_09392()) {
            local_2 = sub_0904F(10.0f);
        }
        break;
    case 5:
        if (!sub_09392()) {
            local_2 = sub_0904F(10.0f);
        }
        break;
    case 6:
        if (!sub_09392()) {
            local_2 = sub_092C6(10.0f);
        }
        break;
    case 7:
        if (!sub_09392()) {
            local_2 = sub_092C6(10.0f);
        }
        break;
    }
    sub_08E7D(1 | HI);
    end;
}

event_27(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1007;
    g[4107] = 1006;
    g[4108] = 18.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_09392()) {
            local_2 = sub_0904F(10.0f);
        }
        break;
    case 1:
        if (!sub_09392()) {
            local_2 = sub_0904F(10.0f);
        }
        break;
    case 2:
        if (!sub_09392()) {
            local_2 = sub_0904F(10.0f);
        }
        break;
    case 3:
        if (!sub_09392()) {
            local_2 = sub_0904F(10.0f);
        }
        break;
    case 4:
        if (!sub_09392()) {
            local_2 = sub_0904F(10.0f);
        }
        break;
    case 5:
        if (!sub_09392()) {
            local_2 = sub_0904F(10.0f);
        }
        break;
    case 6:
        if (!sub_09392()) {
            local_2 = sub_092C6(10.0f);
        }
        break;
    case 7:
        if (!sub_09392()) {
            local_2 = sub_092C6(10.0f);
        }
        break;
    }
    sub_08E7D(1 | HI);
    end;
}

event_28(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 1004;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 1027;
    g[4108] = 0;
    sub_08E17();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_0904F(180.0f);
        break;
    case 1:
        DispatchLevelDataField(30, 0.96f);
        g[4108] = 0;
        local_2 = sub_0904F(45.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_0904F(90.0f);
        break;
    case 3:
        DispatchLevelDataField(30, ForwardFloatAdd(0.85f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
        g[4108] = 0;
        local_2 = sub_0904F(90.0f);
        break;
    case 4:
        DispatchLevelDataField(30, 0.99f);
        g[4108] = 20.0f;
        local_2 = sub_0904F(60.0f);
        break;
    case 5:
        local_2 = sub_0904F(10.0f);
        break;
    case 6:
        DispatchLevelDataField(30, 0.98f);
        local_2 = sub_0904F(10.0f);
        break;
    case 7:
        local_2 = sub_0904F(10.0f);
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08E7D(local_2);
    end;
}

event_29(arg0, arg1) {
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
    g[4107] = 1020;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 10.0f;
        local_2 = sub_0904F(60.0f);
        break;
    case 1:
        local_2 = sub_09147(30.0f);
        break;
    case 2:
        local_2 = sub_0904F(30.0f);
        break;
    case 3:
        local_2 = sub_0904F(30.0f);
        break;
    case 4:
        local_2 = sub_0904F(30.0f);
        break;
    case 5:
        local_2 = sub_0904F(30.0f);
        break;
    case 6:
        if (!sub_09392()) {
            local_2 = sub_0904F(30.0f);
        }
        break;
    case 7:
        if (!sub_09392()) {
            local_2 = sub_0904F(30.0f);
        }
        break;
    }
    sub_08E7D(local_2);
    end;
}

event_30(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1031;
    g[4103] = 1029;
    g[4104] = 1016;
    g[4105] = 1030;
    g[4106] = 1000;
    g[4107] = 1020;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_0904F(50.0f);
        break;
    case 1:
        local_2 = sub_0904F(45.0f);
        break;
    case 2:
        local_2 = sub_0904F(45.0f);
        break;
    case 3:
        local_2 = sub_0904F(30.0f);
        break;
    case 4:
        local_2 = sub_0904F(30.0f);
        break;
    case 5:
        local_2 = sub_0904F(20.0f);
        break;
    case 6:
        local_2 = sub_0904F(20.0f);
        break;
    case 7:
        if (!sub_09392()) {
            local_2 = sub_0904F(20.0f);
        }
        break;
    }
    sub_08E7D(local_2);
    end;
}

event_31(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1031;
    g[4103] = 1029;
    g[4104] = 1016;
    g[4105] = 1030;
    g[4106] = 1000;
    g[4107] = 1020;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_0904F(50.0f);
        break;
    case 1:
        DispatchLevelDataField(30, 0.99f);
        local_2 = sub_0904F(45.0f);
        break;
    case 2:
        DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
        local_2 = sub_0904F(10.0f);
        break;
    case 3:
        local_2 = sub_0904F(10.0f);
        break;
    case 4:
        local_2 = sub_0904F(10.0f);
        break;
    case 5:
        local_2 = sub_0904F(60.0f);
        break;
    case 6:
        local_2 = sub_0904F(20.0f);
        break;
    case 7:
        if (!sub_09392()) {
            local_2 = sub_0904F(20.0f);
        }
        break;
    }
    sub_08E7D(local_2);
    end;
}

event_32(arg0, arg1) {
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
        local_2 = sub_0904F(80.0f);
        break;
    case 1:
        local_2 = sub_0904F(180.0f);
        break;
    case 2:
        local_2 = sub_0904F(180.0f);
        break;
    case 3:
        local_2 = sub_092C6(20.0f);
        break;
    case 4:
        local_2 = sub_092C6(10.0f);
        break;
    case 5:
        local_2 = sub_092C6(10.0f);
        break;
    case 6:
        local_2 = sub_092C6(10.0f);
        break;
    case 7:
        if (!sub_09392()) {
            local_2 = sub_092C6(180.0f);
        }
        break;
    }
    sub_08E7D(local_2);
    end;
}

event_33(arg0, arg1) {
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
    g[4107] = 1020;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 10 + 11);
        local_2 = sub_0904F(60.0f);
        break;
    case 1:
        local_2 = sub_09147(30.0f);
        break;
    case 2:
        local_2 = sub_0904F(30.0f);
        break;
    case 3:
        local_2 = sub_0904F(30.0f);
        break;
    case 4:
        local_2 = sub_0904F(30.0f);
        break;
    case 5:
        local_2 = sub_0904F(30.0f);
        break;
    case 6:
        local_2 = sub_0904F(30.0f);
        break;
    case 7:
        if (!sub_09392()) {
            local_2 = sub_0904F(30.0f);
        }
        break;
    }
    sub_08E7D(local_2);
    end;
}

event_34(arg0, arg1) {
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
    sub_08E17();
    local_3 = GetLevelDataValue(11, 0);
    if (local_3 >= 2) {
        if (GetLevelDataValue(13, arg0) + 700 < g[4110]) {
            ForwardArraySlotField0x9C(arg0, 39586);
            sub_09AA2(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 10 + 4);
        local_2 = sub_0904F(90.0f);
        break;
    case 1:
        local_2 = sub_0904F(60.0f);
        break;
    case 2:
        local_2 = sub_0904F(45.0f);
        break;
    case 3:
        local_2 = sub_0904F(30.0f);
        break;
    case 4:
        local_2 = sub_092C6(20.0f);
        break;
    case 5:
        local_2 = sub_092C6(10.0f);
        break;
    case 6:
        if (!sub_09392()) {
            local_2 = sub_092C6(10.0f);
        }
        break;
    case 7:
        if (!sub_09392()) {
            local_2 = sub_092C6(180.0f);
        }
        break;
    }
    sub_08E7D(local_2);
    end;
}

event_35(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1031;
    g[4107] = 1000;
    g[4108] = 0;
    sub_08E17();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_0904F(40.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_0904F(30.0f);
        break;
    case 2:
        g[4108] = 18.0f;
        local_2 = sub_0904F(40.0f);
        break;
    case 3:
        g[4108] = 0;
        local_2 = sub_0904F(30.0f);
        break;
    case 4:
        local_2 = sub_0904F(10.0f);
        break;
    case 5:
        local_2 = sub_0904F(10.0f);
        break;
    case 6:
        local_2 = sub_092C6(10.0f);
        break;
    case 7:
        if (!sub_09392()) {
            local_2 = sub_092C6(10.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08E7D(local_2);
    end;
}

event_36(arg0, arg1) {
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
        local_2 = sub_0904F(45.0f);
        break;
    case 1:
        g[4108] = 10.0f;
        local_2 = sub_0904F(30.0f);
        break;
    case 2:
        local_2 = sub_0904F(45.0f);
        break;
    case 3:
        local_2 = sub_092C6(20.0f);
        break;
    case 4:
        local_2 = sub_092C6(10.0f);
        break;
    case 5:
        local_2 = sub_092C6(10.0f);
        break;
    case 6:
        local_2 = sub_092C6(10.0f);
        break;
    case 7:
        if (!sub_09392()) {
            local_2 = sub_092C6(180.0f);
        }
        break;
    }
    sub_08E7D(local_2);
    end;
}

event_37(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1031;
    g[4103] = 1016;
    g[4104] = 1000;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 0;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_0904F(60.0f);
        break;
    case 1:
        if (!sub_09392()) {
            DispatchLevelDataField(30, ForwardFloatAdd(0.95f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.04f)));
            g[4108] = 0;
            local_2 = sub_09147(30.0f);
        }
        break;
    case 2:
        if (!sub_09392()) {
            local_2 = sub_0904F(30.0f);
        }
        break;
    case 3:
        if (!sub_09392()) {
            local_2 = sub_0904F(30.0f);
        }
        break;
    case 4:
        local_2 = sub_0904F(30.0f);
        break;
    case 5:
        local_2 = sub_0904F(30.0f);
        break;
    case 6:
        if (!sub_09392()) {
            local_2 = sub_0904F(30.0f);
        }
        break;
    case 7:
        if (!sub_09392()) {
            local_2 = sub_0904F(30.0f);
        }
        break;
    }
    sub_08E7D(local_2);
    end;
}

event_38(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1031;
    g[4103] = 1029;
    g[4104] = 1016;
    g[4105] = 1030;
    g[4106] = 1000;
    g[4107] = 1020;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_0904F(180.0f);
        break;
    case 1:
        DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
        local_2 = sub_0904F(60.0f);
        break;
    case 2:
        local_2 = sub_0904F(45.0f);
        break;
    case 3:
        local_2 = sub_0904F(30.0f);
        break;
    case 4:
        local_2 = sub_0904F(30.0f);
        break;
    case 5:
        local_2 = sub_0904F(20.0f);
        break;
    case 6:
        if (!sub_09392()) {
            local_2 = sub_0904F(20.0f);
        }
        break;
    case 7:
        if (!sub_09392()) {
            local_2 = sub_0904F(20.0f);
        }
        break;
    }
    sub_08E7D(local_2);
    end;
}

event_39(arg0, arg1) {
    var local_2, local_3, local_4;
    local_4 = SetResultToSmallRandom() % 2;
    if (local_4 == 0) {
        DispatchLevelDataField(32, 100);
    } else {
        DispatchLevelDataField(32, 70);
    }
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1030;
    g[4103] = 1029;
    g[4104] = 1000;
    g[4105] = 1016;
    g[4106] = 1020;
    g[4107] = 0;
    g[4108] = 10.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        DispatchLevelDataField(30, ForwardFloatAdd(0.9f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
        local_2 = sub_0904F(45.0f);
        break;
    case 1:
        DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
        local_2 = sub_0904F(60.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_0904F(45.0f);
        break;
    case 3:
        local_2 = sub_0904F(30.0f);
        break;
    case 4:
        local_2 = sub_0904F(30.0f);
        break;
    case 5:
        local_2 = sub_0904F(20.0f);
        break;
    case 6:
        if (!sub_09392()) {
            local_2 = sub_0904F(20.0f);
        }
        break;
    case 7:
        if (!sub_09392()) {
            local_2 = sub_0904F(20.0f);
        }
        break;
    }
    sub_08E7D(local_2);
    end;
}

event_40(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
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
    sub_08E17();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    if (local_3 >= 2) {
        if (GetLevelDataValue(13, arg0) + 700 < g[4110]) {
            ForwardArraySlotField0x9C(arg0, 39586);
            sub_09AA2(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_0904F(40.0f);
        break;
    case 1:
        g[4108] = 14.0f;
        local_2 = sub_0904F(30.0f);
        break;
    case 2:
        g[4108] = 14.0f;
        local_2 = sub_0904F(30.0f);
        break;
    case 3:
        g[4108] = 14.0f;
        local_2 = sub_0904F(30.0f);
        break;
    case 4:
        local_2 = sub_0904F(15.0f);
        break;
    case 5:
        local_2 = sub_0904F(15.0f);
        break;
    case 6:
        if (!sub_09392()) {
            local_2 = sub_092C6(15.0f);
        }
        break;
    case 7:
        if (!sub_09392()) {
            local_2 = sub_092C6(180.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08E7D(local_2);
    end;
}

event_41(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.95f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1005;
    g[4103] = 1016;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 1027;
    g[4108] = 0;
    sub_08E17();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_0904F(180.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_0904F(30.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_0904F(45.0f);
        break;
    case 3:
        local_2 = sub_0904F(10.0f);
        break;
    case 4:
        local_2 = sub_0904F(10.0f);
        break;
    case 5:
        local_2 = sub_0904F(10.0f);
        break;
    case 6:
        if (!sub_09392()) {
            local_2 = sub_092C6(10.0f);
        }
        break;
    case 7:
        if (!sub_09392()) {
            local_2 = sub_092C6(10.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08E7D(local_2);
    end;
}

event_42(arg0, arg1) {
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
        local_2 = sub_0904F(180.0f);
        break;
    case 1:
        local_2 = sub_0904F(180.0f);
        break;
    case 2:
        local_2 = sub_0904F(180.0f);
        break;
    case 3:
        local_2 = sub_092C6(20.0f);
        break;
    case 4:
        local_2 = sub_092C6(10.0f);
        break;
    case 5:
        local_2 = sub_092C6(10.0f);
        break;
    case 6:
        if (!sub_09392()) {
            local_2 = sub_092C6(10.0f);
        }
        break;
    case 7:
        if (!sub_09392()) {
            local_2 = sub_092C6(180.0f);
        }
        break;
    }
    sub_08E7D(local_2);
    end;
}

event_43(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1031;
    g[4103] = 1016;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 1020;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 10 + 11);
        local_2 = sub_0904F(90.0f);
        break;
    case 1:
        local_2 = sub_09147(30.0f);
        break;
    case 2:
        local_2 = sub_0904F(30.0f);
        break;
    case 3:
        local_2 = sub_0904F(30.0f);
        break;
    case 4:
        local_2 = sub_0904F(30.0f);
        break;
    case 5:
        local_2 = sub_0904F(30.0f);
        break;
    case 6:
        if (!sub_09392()) {
            local_2 = sub_0904F(30.0f);
        }
        break;
    case 7:
        if (!sub_09392()) {
            local_2 = sub_0904F(30.0f);
        }
        break;
    }
    sub_08E7D(local_2);
    end;
}

event_44(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1031;
    g[4103] = 1020;
    g[4104] = 1016;
    g[4105] = 1029;
    g[4106] = 1000;
    g[4107] = 0;
    g[4108] = 0;
    sub_08E17();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_0904F(90.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_0904F(40.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_0904F(30.0f);
        break;
    case 3:
        g[4108] = 0;
        local_2 = sub_0904F(30.0f);
        break;
    case 4:
        local_2 = sub_0904F(20.0f);
        break;
    case 5:
        local_2 = sub_0904F(20.0f);
        break;
    case 6:
        if (!sub_09392()) {
            local_2 = sub_092C6(20.0f);
        }
        break;
    case 7:
        if (!sub_09392()) {
            local_2 = sub_092C6(15.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08E7D(local_2);
    end;
}

event_45(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1000;
    g[4103] = 1016;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1007;
    g[4107] = 1006;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_0904F(45.0f);
        break;
    case 1:
        local_2 = sub_0904F(90.0f);
        break;
    case 2:
        local_2 = sub_0904F(60.0f);
        break;
    case 3:
        local_2 = sub_092C6(45.0f);
        break;
    case 4:
        local_2 = sub_092C6(45.0f);
        break;
    case 5:
        local_2 = sub_092C6(45.0f);
        break;
    case 6:
        if (!sub_09392()) {
            local_2 = sub_092C6(45.0f);
        }
        break;
    case 7:
        if (!sub_09392()) {
            local_2 = sub_092C6(45.0f);
        }
        break;
    }
    sub_08E7D(local_2);
    end;
}

event_46(arg0, arg1) {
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
    g[4107] = 1028;
    g[4108] = 0;
    sub_08E17();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_0904F(90.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_0904F(45.0f);
        break;
    case 2:
        local_2 = sub_0904F(30.0f);
        break;
    case 3:
        local_2 = sub_0904F(30.0f);
        break;
    case 4:
        local_2 = sub_0904F(20.0f);
        break;
    case 5:
        local_2 = sub_0904F(20.0f);
        break;
    case 6:
        if (!sub_09392()) {
            local_2 = sub_0904F(15.0f);
        }
        break;
    case 7:
        if (!sub_09392()) {
            local_2 = sub_0904F(15.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08E7D(local_2);
    end;
}

event_47(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1031;
    g[4103] = 1029;
    g[4104] = 1030;
    g[4105] = 1000;
    g[4106] = 1020;
    g[4107] = 0;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_0904F(30.0f);
        break;
    case 1:
        local_2 = sub_0904F(45.0f);
        break;
    case 2:
        local_2 = sub_0904F(90.0f);
        break;
    case 3:
        local_2 = sub_0904F(30.0f);
        break;
    case 4:
        if (!sub_09392()) {
            local_2 = sub_0904F(30.0f);
        }
        break;
    case 5:
        local_2 = sub_0904F(30.0f);
        break;
    case 6:
        local_2 = sub_0904F(30.0f);
        break;
    case 7:
        if (!sub_09392()) {
            local_2 = sub_0904F(20.0f);
        }
        break;
    }
    sub_08E7D(local_2);
    end;
}

event_48(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.99f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1004;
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
        local_2 = sub_0904F(180.0f);
        break;
    case 1:
        local_2 = sub_0904F(90.0f);
        break;
    case 2:
        local_2 = sub_0904F(30.0f);
        break;
    case 3:
        local_2 = sub_0904F(20.0f);
        break;
    case 4:
        local_2 = sub_0904F(20.0f);
        break;
    case 5:
        local_2 = sub_0904F(15.0f);
        break;
    case 6:
        local_2 = sub_0904F(15.0f);
        break;
    case 7:
        if (!sub_09392()) {
            local_2 = sub_0904F(15.0f);
        }
        break;
    }
    sub_08E7D(local_2);
    end;
}

event_49(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1031;
    g[4103] = 1000;
    g[4104] = 1020;
    g[4105] = 0;
    g[4106] = 1029;
    g[4107] = 0;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_0904F(60.0f);
        break;
    case 1:
        local_2 = sub_09147(90.0f);
        break;
    case 2:
        g[4108] = 5.0f;
        local_2 = sub_0904F(90.0f);
        break;
    case 3:
        g[4108] = 3.0f;
        local_2 = sub_0904F(45.0f);
        break;
    case 4:
        local_2 = sub_0904F(30.0f);
        break;
    case 5:
        local_2 = sub_0904F(30.0f);
        break;
    case 6:
        if (!sub_09392()) {
            local_2 = sub_0904F(30.0f);
        }
        break;
    case 7:
        if (!sub_09392()) {
            local_2 = sub_0904F(30.0f);
        }
        break;
    }
    sub_08E7D(local_2);
    end;
}

sub_0BB2F() {
    var local_2, local_3, local_4, local_5, local_6, local_7;
    local_4 = GetLevelDataValue(14, 0);
    local_6 = GetLevelDataValue(10, 0);
    local_7 = GetLevelDataValue(9, 0);
    if (local_7 == 1 && local_6 == 2) {
        g[4112] = 75;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
                switch (local_3) {
                case 0:
                    local_5 = 41338;
                    break;
                case 1:
                    local_5 = 41338;
                    break;
                case 2:
                    local_5 = 40696;
                    break;
                case 3:
                    local_5 = 40696;
                    break;
                case 4:
                    local_5 = 40275;
                    break;
                case 5:
                    local_5 = 41338;
                    break;
                case 6:
                    local_5 = 40696;
                    break;
                case 7:
                    local_5 = 40696;
                    break;
                case 8:
                    local_5 = 40275;
                    break;
                case 9:
                    local_5 = 40275;
                    break;
                case 10:
                    local_5 = 40275;
                    break;
                case 11:
                    local_5 = 41338;
                    break;
                case 12:
                    local_5 = 40275;
                    break;
                case 13:
                    local_5 = 40275;
                    break;
                case 14:
                    local_5 = 40696;
                    break;
                case 15:
                    local_5 = 41338;
                    break;
                case 16:
                    local_5 = 40696;
                    break;
                case 17:
                    local_5 = 40275;
                    break;
                case 18:
                    local_5 = 41338;
                    break;
                case 19:
                    local_5 = 40696;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 1 && local_6 == 3) {
        g[4112] = 76;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
                switch (local_3) {
                case 0:
                    local_5 = 42714;
                    break;
                case 1:
                    local_5 = 43065;
                    break;
                case 2:
                    local_5 = 42714;
                    break;
                case 3:
                    local_5 = 42017;
                    break;
                case 4:
                    local_5 = 42714;
                    break;
                case 5:
                    local_5 = 42714;
                    break;
                case 6:
                    local_5 = 42017;
                    break;
                case 7:
                    local_5 = 43065;
                    break;
                case 8:
                    local_5 = 42714;
                    break;
                case 9:
                    local_5 = 42714;
                    break;
                case 10:
                    local_5 = 43065;
                    break;
                case 11:
                    local_5 = 42017;
                    break;
                case 12:
                    local_5 = 42714;
                    break;
                case 13:
                    local_5 = 42714;
                    break;
                case 14:
                    local_5 = 43065;
                    break;
                case 15:
                    local_5 = 42017;
                    break;
                case 16:
                    local_5 = 42714;
                    break;
                case 17:
                    local_5 = 42017;
                    break;
                case 18:
                    local_5 = 42017;
                    break;
                case 19:
                    local_5 = 43065;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 2 && local_6 == 1) {
        g[4112] = 77;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
                switch (local_3) {
                case 0:
                    local_5 = 44102;
                    break;
                case 1:
                    local_5 = 44102;
                    break;
                case 2:
                    local_5 = 43375;
                    break;
                case 3:
                    local_5 = 43752;
                    break;
                case 4:
                    local_5 = 44102;
                    break;
                case 5:
                    local_5 = 44102;
                    break;
                case 6:
                    local_5 = 43375;
                    break;
                case 7:
                    local_5 = 43375;
                    break;
                case 8:
                    local_5 = 44102;
                    break;
                case 9:
                    local_5 = 44102;
                    break;
                case 10:
                    local_5 = 43375;
                    break;
                case 11:
                    local_5 = 43375;
                    break;
                case 12:
                    local_5 = 44102;
                    break;
                case 13:
                    local_5 = 44102;
                    break;
                case 14:
                    local_5 = 43752;
                    break;
                case 15:
                    local_5 = 43375;
                    break;
                case 16:
                    local_5 = 44102;
                    break;
                case 17:
                    local_5 = 43752;
                    break;
                case 18:
                    local_5 = 44102;
                    break;
                case 19:
                    local_5 = 43752;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 2 && local_6 == 3) {
        g[4112] = 78;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
                switch (local_3) {
                case 0:
                    local_5 = 41014;
                    break;
                case 1:
                    local_5 = 41014;
                    break;
                case 2:
                    local_5 = 45614;
                    break;
                case 3:
                    local_5 = 44950;
                    break;
                case 4:
                    local_5 = 45614;
                    break;
                case 5:
                    local_5 = 44950;
                    break;
                case 6:
                    local_5 = 41014;
                    break;
                case 7:
                    local_5 = 45614;
                    break;
                case 8:
                    local_5 = 44950;
                    break;
                case 9:
                    local_5 = 44950;
                    break;
                case 10:
                    local_5 = 41014;
                    break;
                case 11:
                    local_5 = 45614;
                    break;
                case 12:
                    local_5 = 44950;
                    break;
                case 13:
                    local_5 = 45614;
                    break;
                case 14:
                    local_5 = 41014;
                    break;
                case 15:
                    local_5 = 44950;
                    break;
                case 16:
                    local_5 = 41014;
                    break;
                case 17:
                    local_5 = 45614;
                    break;
                case 18:
                    local_5 = 45614;
                    break;
                case 19:
                    local_5 = 41014;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 3 && local_6 == 1) {
        g[4112] = 79;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
                switch (local_3) {
                case 0:
                    local_5 = 41014;
                    break;
                case 1:
                    local_5 = 46303;
                    break;
                case 2:
                    local_5 = 45946;
                    break;
                case 3:
                    local_5 = 41014;
                    break;
                case 4:
                    local_5 = 45946;
                    break;
                case 5:
                    local_5 = 45946;
                    break;
                case 6:
                    local_5 = 41014;
                    break;
                case 7:
                    local_5 = 41014;
                    break;
                case 8:
                    local_5 = 45946;
                    break;
                case 9:
                    local_5 = 45946;
                    break;
                case 10:
                    local_5 = 41014;
                    break;
                case 11:
                    local_5 = 45946;
                    break;
                case 12:
                    local_5 = 46303;
                    break;
                case 13:
                    local_5 = 41014;
                    break;
                case 14:
                    local_5 = 46303;
                    break;
                case 15:
                    local_5 = 45946;
                    break;
                case 16:
                    local_5 = 41014;
                    break;
                case 17:
                    local_5 = 45946;
                    break;
                case 18:
                    local_5 = 41014;
                    break;
                case 19:
                    local_5 = 45946;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else {
        g[4112] = 80;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
                switch (local_3) {
                case 0:
                    local_5 = 46961;
                    break;
                case 1:
                    local_5 = 47595;
                    break;
                case 2:
                    local_5 = 47292;
                    break;
                case 3:
                    local_5 = 46961;
                    break;
                case 4:
                    local_5 = 47595;
                    break;
                case 5:
                    local_5 = 46961;
                    break;
                case 6:
                    local_5 = 47292;
                    break;
                case 7:
                    local_5 = 47292;
                    break;
                case 8:
                    local_5 = 47292;
                    break;
                case 9:
                    local_5 = 46961;
                    break;
                case 10:
                    local_5 = 47292;
                    break;
                case 11:
                    local_5 = 46961;
                    break;
                case 12:
                    local_5 = 46961;
                    break;
                case 13:
                    local_5 = 47595;
                    break;
                case 14:
                    local_5 = 46961;
                    break;
                case 15:
                    local_5 = 46961;
                    break;
                case 16:
                    local_5 = 47595;
                    break;
                case 17:
                    local_5 = 47292;
                    break;
                case 18:
                    local_5 = 46961;
                    break;
                case 19:
                    local_5 = 47292;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    }
    return;
}
