// green3.db: 43 events, 42 subroutines (tools/kerovm_decompile.py)

sub_00292(arg0) {
    var local_2, local_3, local_4;
    SpawnPositionedSfxEmitterActor(356, arg0, 0, -10.0f, 0, 30.0f);
    local_3 = ForwardAllocActor(5, arg0, 1 | HI);
    if (local_3) {
        local_4 = AllocRenderSlotEntry(arg0, 9, 0);
        if (!local_4) {
            ForwardPoolFieldToReleaseNode(local_3);
            local_3 = 0;
        } else {
            SetActorSubStateWord0x0(local_4, local_3);
            AllocTaskAndApplySpawnTemplateInline1(local_3, 0, 256, 5);
            SetTaskSpeedSpread(local_3, 0, 0.05f);
            SetTaskSizeSpread(local_3, 0, 0.05f);
            ClearBitFlagOnIndirectPtr1(local_3, 64 | 0x20000000);
            SetBitFlagOnIndirectPtr1(local_3, 0x100000);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 9.51f, 0.4f, 62.0f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 9.51f, 0.4f, 62.0f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 9.51f, 0.4f, 62.0f);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 59.25f, 5.0f, 18.5f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 59.25f, 5.0f, 18.5f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 59.25f, 5.0f, 18.5f);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 23.0f, 7.6f, 4.4f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 23.0f, 7.6f, 4.4f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 23.0f, 7.6f, 4.4f);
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
        ForwardAxisAngleToSceneRotation(-0.096f, -0.992f, 0.073f, 1.98f);
        SetVecXYZ(6.37f, 1.08f, 63.44f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 6.37f, 1.08f, 63.44f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 6.37f, 1.08f, 63.44f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 6.37f, 1.08f, 63.44f);
        }
        break;
    case 2:
        ForwardAxisAngleToSceneRotation(-0.165f, 0.979f, -0.111f, 0.862f);
        SetVecXYZ(62.15f, 4.82f, 16.31f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 62.15f, 4.82f, 16.31f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 62.15f, 4.82f, 16.31f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 62.15f, 4.82f, 16.31f);
        }
        break;
    case 3:
        ForwardAxisAngleToSceneRotation(-0.849f, -0.506f, -0.146f, 0.196f);
        SetVecXYZ(22.33f, 8.17f, 0.58f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 22.33f, 8.17f, 0.58f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 22.33f, 8.17f, 0.58f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 22.33f, 8.17f, 0.58f);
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
    case 6:
        sub_024D4(0, 0);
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
    CheckAndMarkSlotFlag(GetActor(50));
    end;
}

event_4(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(52));
    end;
}

event_5(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(74));
    end;
}

event_6(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(75));
    end;
}

event_7(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(53));
    end;
}

event_8(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(51));
    end;
}

event_9(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(202));
    end;
}

event_10(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(249));
    end;
}

event_11(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(340));
    end;
}

event_12(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(339));
    end;
}

event_13(arg0, arg1) {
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
        sub_018A5(0);
        break;
    case 11:
        StartTimedSequence(GetActor(325), arg0, 0, 0, 0.5f);
        sub_01009(GetActor(325), 1);
        break;
    }
    end;
}

event_14(arg0, arg1) {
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
        sub_018A5(1);
        break;
    case 11:
        StartTimedSequence(GetActor(325), arg0, 0, 0, 0.5f);
        sub_01009(GetActor(325), 1);
        break;
    }
    end;
}

event_15(arg0, arg1) {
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

event_16(arg0, arg1) {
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

event_17(arg0, arg1) {
    HitLilyPad(GetActor(182));
    end;
}

event_18(arg0, arg1) {
    HitLilyPad(GetActor(185));
    end;
}

event_19(arg0, arg1) {
    HitLilyPad(GetActor(188));
    end;
}

event_20(arg0, arg1) {
    HitLilyPad(GetActor(191));
    end;
}

event_21(arg0, arg1) {
    HitLilyPad(GetActor(194));
    end;
}

event_22(arg0, arg1) {
    HitLilyPad(GetActor(205));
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

sub_077A1() {
    QueueActorSpawnB(GetActor(22), 76);
    QueueActorSpawnB(GetActor(21), 76);
    QueueActorSpawnB(GetActor(17), 77);
    QueueActorSpawnB(GetActor(18), 77);
    QueueActorSpawnB(GetActor(10), 75);
    QueueActorSpawnB(GetActor(11), 75);
    QueueActorSpawnB(GetActor(12), 75);
    QueueActorSpawnB(GetActor(13), 75);
    QueueActorSpawnB(GetActor(14), 75);
    QueueActorSpawnB(GetActor(15), 75);
    QueueActorSpawnB(GetActor(16), 75);
    return;
}

sub_07855() {
    var local_2, local_3;
    local_3 = GetActor(349);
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
    local_3 = GetActor(350);
    local_2 = ForwardAllocActor(5, local_3, -1);
    if (local_2) {
        ClearBitFlagOnIndirectPtr1(local_2, 64 | 0x20000000);
        SetBitFlagOnIndirectPtr1(local_2, 0x100000 | 0x40000);
        AllocTaskWithRateBlockAndSpawnTemplate(local_3, local_2, 0, 30, 73);
        SetTaskRadius(local_2, 0, 0.1f);
        SetTaskSpeedSpread(local_2, 0, 2.0f);
        SetTaskFlags(local_2, 0, 2048);
        AllocTaskWithRateBlockAndSpawnTemplate(local_3, local_2, 1, 30, 74);
        SetTaskRadius(local_2, 1, 0);
        SetTaskFlags(local_2, 1, 2048);
        SetTaskFlags(local_2, -1, 32);
    }
    return;
}

event_24(arg0, arg1) {
    var local_3, local_4, local_5, local_9, local_10, local_11;
    if (CheckMusicEnabled()) {
        DispatchOneArgByFlag1(1, 1);
    }
    SetLevelDataField0x85F8(70);
    sub_02F47();
    SetSkyDomePosition(30.0f, 0, 33.0f);
    sub_077A1();
    sub_07855();
    sub_0B0EB();
    ForwardFlagsToChain(GetActor(600), GetActor(601));
    ForwardFlagsToChain(GetActor(602), GetActor(603));
    ForwardFlagsToChain(GetActor(604), GetActor(605));
    SetActorExtraDataField0x1CPacked(GetActor(141), 100);
    SetActorExtraDataField0x1CPacked(GetActor(142), 100);
    SetActorExtraDataField0x1CPacked(GetActor(143), 100);
    SetActorExtraDataField0x1CPacked(GetActor(144), 100);
    SetActorExtraDataField0x1CPacked(GetActor(145), 100);
    SetActorExtraDataField0x1CPacked(GetActor(146), 10);
    SetActorExtraDataField0x1CPacked(GetActor(147), 10);
    SetActorExtraDataField0x1CPacked(GetActor(148), 10);
    SetActorExtraDataField0x1CPacked(GetActor(149), 10);
    SetActorExtraDataField0x1CPacked(GetActor(150), 10);
    SetActorExtraDataField0x1CPacked(GetActor(151), 10);
    SetActorExtraDataField0x1CPacked(GetActor(152), 10);
    SetActorExtraDataField0x1CPacked(GetActor(153), 10);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(154), 10);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(155), 10);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(156), 10);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(157), 10);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(158), 10);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(159), 10);
    SetActorExtraDataField0x1CPacked(GetActor(160), 10);
    SetActorExtraDataField0x1CPacked(GetActor(161), 10);
    SetActorExtraDataField0x1CPacked(GetActor(162), 10);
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
    SetActorExtraDataField0x1CPacked(GetActor(213), 50);
    SetActorExtraDataField0x1CPacked(GetActor(214), 50);
    SetActorExtraDataField0x1CPacked(GetActor(215), 50);
    SetActorExtraDataField0x1CPacked(GetActor(216), 50);
    SetActorExtraDataField0x1CPacked(GetActor(220), 50);
    SetActorExtraDataField0x1CPacked(GetActor(221), 50);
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
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(242), 50);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(243), 50);
    ApplyActorFlagAndSetExtraDataShortField0x1C(GetActor(244), 50);
    SetActorExtraDataField0x1CPacked(GetActor(245), 100);
    SetActorExtraDataField0x1CPacked(GetActor(246), 200);
    SetActorExtraDataField0x1CPacked(GetActor(247), 200);
    SetActorExtraDataField0x1CPacked(GetActor(343), 50);
    InitActorCollisionShapeAndLevelExitCallback(57, ForwardFloatAdd(1.5f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(58, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(59, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(60, ForwardFloatAdd(4.0f, 0.05f), 6.0f);
    InitActorCollisionShapeAndLevelExitCallback(61, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(62, ForwardFloatAdd(4.0f, 0.05f), 6.0f);
    InitActorCollisionShapeAndLevelExitCallback(63, ForwardFloatAdd(2.0f, 0.05f), 6.0f);
    InitActorCollisionShapeAndLevelExitCallback(64, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(65, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(66, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(67, ForwardFloatAdd(3.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(68, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(69, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(181, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(97, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    local_9 = SetResultToSmallRandom() % 2 + 1;
    LoadPickedActors(108, local_9);
    if (local_9 == 1) {
        SetBitFlagOnIndirectPtr1(GetActor(109), 64 | 0x20000000);
    }
    PushCandidateActor(GetActor(57));
    PushCandidateActor(GetActor(58));
    PushCandidateActor(GetActor(59));
    PushCandidateActor(GetActor(60));
    PushCandidateActor(GetActor(61));
    PushCandidateActor(GetActor(62));
    PushCandidateActor(GetActor(63));
    PushCandidateActor(GetActor(64));
    PushCandidateActor(GetActor(65));
    PushCandidateActor(GetActor(66));
    PushCandidateActor(GetActor(67));
    PushCandidateActor(GetActor(68));
    PushCandidateActor(GetActor(69));
    PushCandidateActor(GetActor(181));
    PushCandidateActor(GetActor(97));
    PlaceActorsAtRandomCandidates(local_9);
    SetBitFlagOnIndirectPtr1(GetActor(55), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(56), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(77), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(79), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(80), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(81), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(201), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(250), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(341), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(342), 8192);
    ForwardSpawnParams1(GetActor(102), GetActor(50), 24871, 29.0f, 13.75f);
    ForwardSpawnParams1(GetActor(98), GetActor(51), 24871, 23.0f, 15.0f);
    ForwardSpawnParams1(GetActor(103), GetActor(52), 24871, 39.0f, 27.0f);
    ForwardSpawnParams1(GetActor(99), GetActor(53), 24871, 28.0f, 20.0f);
    ForwardSpawnParams1(GetActor(101), GetActor(74), 24871, 48.0f, 28.0f);
    ForwardSpawnParams1(GetActor(106), GetActor(75), 24871, 4.0f, 36.0f);
    ForwardSpawnParams1(GetActor(208), GetActor(202), 24871, 12.0f, 61.0f);
    ForwardSpawnParams1(GetActor(248), GetActor(249), 24871, 8.5f, 27.5f);
    ForwardSpawnParams1(GetActor(337), GetActor(339), 24871, 27.0f, 42.5f);
    ForwardSpawnParams1(GetActor(338), GetActor(340), 24871, 19.0f, 38.0f);
    InitCloud(GetActor(70), 26492, 1, GetActor(70), GetActor(71), GetActor(72));
    sub_00292(GetActor(70));
    InitCloud(GetActor(83), 26914, 2, GetActor(83), GetActor(84), GetActor(85));
    SpawnScaledActorCopy(GetActor(83), GetActor(86), 61);
    InitActorLink(GetActor(351), GetActor(352));
    InitCloud(GetActor(210), 27703, 0, GetActor(210), GetActor(211), GetActor(212));
    InitCloud(GetActor(336), 27703, 0, GetActor(336), GetActor(211), GetActor(212));
    local_3 = SpawnSalamanderController(GetActor(105));
    ForwardSlotGroundPosition(local_3, 1, 32.0f, 25.0f);
    ForwardSlotGroundPosition(local_3, 2, 33.2f, 25.5f);
    AppendToFieldArray(local_3, GetActor(154));
    AppendToFieldArray(local_3, GetActor(155));
    AppendToFieldArray(local_3, GetActor(156));
    local_4 = SpawnSalamanderController(GetActor(107));
    ForwardSlotGroundPosition(local_4, 1, 12.5f, 22.0f);
    ForwardSlotGroundPosition(local_4, 2, 12.2f, 22.0f);
    AppendToFieldArray(local_4, GetActor(175));
    AppendToFieldArray(local_4, GetActor(159));
    local_5 = ForwardValueToDestField0x10_11(GetActor(325));
    AppendActorCode40Record(local_5, GetActor(325), 0, 0xFFFF80);
    AppendActorCode40Record(local_5, GetActor(326), 2, 0xFFFFFF);
    AppendActorCode40Record(local_5, GetActor(327), 2, 0xFFFFFF);
    AppendActorCode40Record(local_5, GetActor(328), 3, 0xFFFFFF);
    AppendActorCode40Record(local_5, GetActor(329), 4, 0xFFFFA0);
    AppendActorCode40Record(local_5, GetActor(330), 5, 0xFFFF50);
    AppendToFieldArray(local_4, GetActor(157));
    AppendToFieldArray(local_4, GetActor(158));
    sub_011D4(110);
    sub_011D4(111);
    sub_011D4(112);
    sub_011D4(113);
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
    sub_011D4(130);
    sub_011D4(131);
    sub_011D4(132);
    sub_011D4(133);
    sub_011D4(134);
    sub_011D4(135);
    sub_011D4(136);
    sub_011D4(290);
    sub_011D4(291);
    sub_011D4(292);
    sub_011D4(293);
    sub_011D4(294);
    sub_011D4(295);
    sub_011D4(331);
    sub_011D4(332);
    sub_011D4(333);
    sub_011D4(334);
    sub_011D4(335);
    sub_011D4(344);
    SetActorExtraDataField0x1CPacked(GetActor(138), 100);
    SetActorExtraDataField0x1CPacked(GetActor(139), 100);
    SetActorExtraDataField0x1CPacked(GetActor(140), 100);
    SetBitFlagOnIndirectPtr1(GetActor(138), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(139), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(140), 64 | 0x20000000);
    local_10 = GetLevelDataValue(10, 0);
    local_11 = GetLevelDataValue(9, 0);
    if (local_10 == 1 && local_11 == 2 || local_10 == 2 && local_11 == 1) {
        ClearBitFlagOnIndirectPtr1(GetActor(140), 64 | 0x20000000);
    } else if (local_10 == 1 && local_11 == 3 || local_10 == 3 && local_11 == 1) {
        ClearBitFlagOnIndirectPtr1(GetActor(139), 64 | 0x20000000);
    } else if (local_10 == 2 && local_11 == 3 || local_10 == 3 && local_11 == 2) {
        ClearBitFlagOnIndirectPtr1(GetActor(138), 64 | 0x20000000);
    }
    sub_030A3();
    SpawnGimmickModels();
    InitMysterySpace(178, 318, 1.0f);
    InitMysterySpace(179, 319, 2.0f);
    InitMysterySpace(180, 320, 2.0f);
    InitMysterySpace(217, 321, 2.0f);
    InitMysterySpace(218, 322, 1.0f);
    InitMysterySpace(219, 323, 1.0f);
    InitMysterySpace(296, 324, 2.0f);
    InitMysterySpace(345, 346, 2.0f);
    sub_0073E();
    sub_0167D(GetActor(178));
    sub_0167D(GetActor(179));
    sub_0167D(GetActor(180));
    sub_0167D(GetActor(217));
    sub_0167D(GetActor(218));
    sub_0167D(GetActor(219));
    sub_0167D(GetActor(296));
    sub_0167D(GetActor(345));
    ForwardSpawnParams5(GetActor(182), GetActor(185), 28016, 31.0f, 64.0f);
    ForwardSpawnParams5(GetActor(185), GetActor(182), 28348, 4.0f, 47.0f);
    AttachType8ControllerActor(GetActor(183), 1);
    AttachType8ControllerActor(GetActor(186), 1);
    SetActorExtraDataFloatField0x68(GetActor(182), 0.7f);
    SetActorExtraDataFloatField0x68(GetActor(185), 0.7f);
    SetLilyPadTextures(GetActor(182), GetActor(183), 197, 199, 199, 200);
    SetLilyPadTextures(GetActor(185), GetActor(186), 197, 199, 199, 200);
    ForwardSpawnParams5(GetActor(188), GetActor(191), 28680, 57.8f, 20.1f);
    SetActorExtraDataFloatField0x68(GetActor(188), 0.7f);
    SetLilyPadLaunch(GetActor(188), 2.7f, 73.0f);
    SetActorSubStateAnglesAt0x6C(GetActor(188), 10.0f, 0.5f, 3.0f);
    AttachType8ControllerActor(GetActor(189), 1);
    SetLilyPadTextures(GetActor(188), GetActor(189), 197, 199, 199, 200);
    ForwardSpawnParams5(GetActor(191), GetActor(188), 29013, 41.0f, 33.0f);
    AttachType8ControllerActor(GetActor(192), 1);
    SetActorExtraDataFloatField0x68(GetActor(191), 0.7f);
    SetLilyPadTextures(GetActor(191), GetActor(192), 197, 199, 199, 200);
    ForwardSpawnParams5(GetActor(194), GetActor(191), 29347, 57.8f, 20.1f);
    SetActorExtraDataFloatField0x68(GetActor(194), 0.7f);
    SetLilyPadLaunch(GetActor(194), 2.7f, 73.0f);
    SetActorSubStateAnglesAt0x6C(GetActor(194), 10.0f, 0.5f, 3.0f);
    AttachType8ControllerActor(GetActor(195), 1);
    SetLilyPadTextures(GetActor(194), GetActor(195), 197, 199, 199, 200);
    ForwardSpawnParams5(GetActor(205), GetActor(188), 29679, 16.0f, 13.0f);
    AttachType8ControllerActor(GetActor(206), 1);
    SetActorExtraDataFloatField0x68(GetActor(205), 0.7f);
    SetLilyPadTextures(GetActor(205), GetActor(206), 197, 199, 199, 200);
    InitTargetLockState(GetActor(269), GetActor(271));
    InitTargetLockState(GetActor(270), GetActor(271));
    end;
}

sub_08A6F() {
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

sub_08AD5(arg0) {
    var local_2, local_3, local_4;
    if (arg0 >= 0) {
        DispatchLevelDataField(24, arg0);
        local_2 = ForwardLevelDataParams3(arg0, 0);
        local_3 = ForwardLevelDataParams3(arg0, 1);
        local_4 = ForwardLevelDataParams3(arg0, 2);
        ForwardVec3(local_2, local_3, local_4);
        sub_09140();
    } else {
        ForwardVec3FromLevelData();
        DispatchLevelDataField(24, -1);
        sub_09678();
    }
    DispatchLevelDataField(20, 0);
    return;
}

sub_08B40(arg0) {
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

sub_08B93(arg0) {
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

sub_08C5D(arg0) {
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

sub_08CA7(arg0) {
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
                if (!(!sub_08B40(local_7))) {
                    local_6 = DispatchLevelDataField(9, 0);
                    if (local_5 >= local_6 && sub_09070()) {
                        local_7 = sub_08C5D(local_6) + sub_08B93(local_7);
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

sub_08D9F(arg0) {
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
                    if (sub_09070()) {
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

sub_08F1E(arg0) {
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

sub_08FEA() {
    var local_2, local_3, local_4;
    local_3 = DispatchLevelDataField(18, 0);
    local_4 = DispatchLevelDataField(15, 0);
    if (local_3 > local_4) {
        if (ForwardFloatMul(local_4, 0.5f) > DispatchLevelDataField(12, 0)) {
            sub_09678();
            g[4101] = DispatchLevelDataField(12, 0);
            if (ForwardFloatMul(local_4, 0.5f) < g[4101]) {
                if (sub_09140()) {
                    return 1;
                }
            }
        } else {
            local_2 = sub_09140();
        }
    } else {
        local_2 = 0;
    }
    return local_2;
}

sub_09070() {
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
        sub_094B1();
        local_3 = sub_0935C();
    }
    DispatchLevelDataField(4, local_5);
    DispatchLevelDataField(5, local_6);
    local_2 = local_3;
    return local_2;
}

sub_09140() {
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
        sub_094B1();
        sub_091D7();
        sub_09572();
        CloseEventMessageWidget();
    }
    CloseEventMessageWidget();
    return;
}

sub_091D7() {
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
        sub_09489(g[4101]);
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
            sub_09602();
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

sub_09489(arg0) {
    var local_2;
    local_2 = DispatchLevelDataField(0, 0);
    if (fabsf(local_2) >= 0.5f) {
        DispatchLevelDataField(6, local_2);
    }
    return;
}

sub_094B1() {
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

sub_09572() {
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

sub_09602() {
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
            goto L0966C;
        }
        if (local_2 < g[4097]) {
            goto L0966C;
        }
        local_3 += 1;
    } while (local_3 < 30);
    local_5 = local_6;
L0966C:
    DispatchLevelDataField(4, local_5);
    return;
}

sub_09678() {
    var local_2, local_3, local_4, local_5;
    g[4097] = DispatchLevelDataField(9, 0);
    g[4101] = DispatchLevelDataField(12, 0);
    local_2 = g[4101];
    local_4 = DispatchLevelDataField(1, 0);
    do {
        local_3 = local_2;
        local_5 = local_4;
        local_4 = DispatchLevelDataField(7, -1.0f);
        sub_09489(local_2);
        DispatchLevelDataField(21, 0);
        local_2 = DispatchLevelDataField(12, 0);
    } while (local_2 > local_3 && local_2 < g[4097]);
    DispatchLevelDataField(4, local_5);
    return;
}

event_25(arg0, arg1) {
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
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(10.0f);
        }
        break;
    case 1:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(10.0f);
        }
        break;
    case 2:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(10.0f);
        }
        break;
    case 3:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(10.0f);
        }
        break;
    case 4:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(10.0f);
        }
        break;
    case 5:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(10.0f);
        }
        break;
    case 6:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 7:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    }
    sub_08AD5(1 | HI);
    end;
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
    g[4106] = 1005;
    g[4107] = 1000;
    g[4108] = 18.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(10.0f);
        }
        break;
    case 1:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(10.0f);
        }
        break;
    case 2:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(10.0f);
        }
        break;
    case 3:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(10.0f);
        }
        break;
    case 4:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(10.0f);
        }
        break;
    case 5:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(10.0f);
        }
        break;
    case 6:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 7:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    }
    sub_08AD5(1 | HI);
    end;
}

event_27(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.9f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.09f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1000;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1027;
    g[4107] = 1028;
    g[4108] = 14.0f;
    sub_08A6F();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    if (local_3 >= 2) {
        if (GetLevelDataValue(13, arg0) + 700 < g[4110]) {
            ForwardArraySlotField0x9C(arg0, 38650);
            sub_096FA(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_08CA7(40.0f);
        break;
    case 1:
        g[4108] = 14.0f;
        local_2 = sub_08CA7(30.0f);
        break;
    case 2:
        g[4108] = 14.0f;
        local_2 = sub_08CA7(30.0f);
        break;
    case 3:
        g[4108] = 14.0f;
        local_2 = sub_08CA7(30.0f);
        break;
    case 4:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(15.0f);
        }
        break;
    case 5:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(15.0f);
        }
        break;
    case 6:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(15.0f);
        }
        break;
    case 7:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(180.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08AD5(local_2);
    end;
}

event_28(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1027;
    g[4107] = 1000;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_08CA7(50.0f);
        break;
    case 1:
        local_2 = sub_08CA7(45.0f);
        break;
    case 2:
        local_2 = sub_08CA7(40.0f);
        break;
    case 3:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(40.0f);
        }
        break;
    case 4:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(30.0f);
        }
        break;
    case 5:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(30.0f);
        }
        break;
    case 6:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(20.0f);
        }
        break;
    case 7:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(20.0f);
        }
        break;
    }
    sub_08AD5(local_2);
    end;
}

event_29(arg0, arg1) {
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
        local_2 = sub_08CA7(60.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_08CA7(30.0f);
        break;
    case 2:
        local_2 = sub_08CA7(30.0f);
        break;
    case 3:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(20.0f);
        }
        break;
    case 4:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 5:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 6:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 7:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(180.0f);
        }
        break;
    }
    sub_08AD5(local_2);
    end;
}

event_30(arg0, arg1) {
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
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 10 + 11);
        local_2 = sub_08CA7(45.0f);
        break;
    case 1:
        if (!sub_08FEA()) {
            local_2 = sub_08D9F(30.0f);
        }
        break;
    case 2:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(30.0f);
        }
        break;
    case 3:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(30.0f);
        }
        break;
    case 4:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(30.0f);
        }
        break;
    case 5:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(30.0f);
        }
        break;
    case 6:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(30.0f);
        }
        break;
    case 7:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(30.0f);
        }
        break;
    }
    sub_08AD5(local_2);
    end;
}

event_31(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(30, ForwardFloatAdd(0.75f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.24f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1200;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 0;
    g[4107] = 0;
    g[4108] = 12.0f;
    sub_08A6F();
    local_3 = GetLevelDataValue(11, 0);
    if (local_3 >= 2) {
        if (GetLevelDataValue(13, arg0) + 700 < g[4110]) {
            ForwardArraySlotField0x9C(arg0, 38650);
            sub_096FA(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 10 + 4);
        local_2 = sub_08CA7(90.0f);
        break;
    case 1:
        local_2 = sub_08CA7(60.0f);
        break;
    case 2:
        local_2 = sub_08CA7(45.0f);
        break;
    case 3:
        local_2 = sub_08CA7(30.0f);
        break;
    case 4:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(20.0f);
        }
        break;
    case 5:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 6:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 7:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(180.0f);
        }
        break;
    }
    sub_08AD5(local_2);
    end;
}

event_32(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1000;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1004;
    g[4107] = 1027;
    g[4108] = 20.0f;
    sub_08A6F();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    if (local_3 >= 2) {
        if (GetLevelDataValue(13, arg0) + 700 < g[4110]) {
            ForwardArraySlotField0x9C(arg0, 38650);
            sub_096FA(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 4.16f + 5);
        local_2 = sub_08CA7(15.0f);
        break;
    case 1:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(10.0f);
        }
        break;
    case 2:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(10.0f);
        }
        break;
    case 3:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(10.0f);
        }
        break;
    case 4:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(10.0f);
        }
        break;
    case 5:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(10.0f);
        }
        break;
    case 6:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(10.0f);
        }
        break;
    case 7:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(180.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08AD5(local_2);
    end;
}

event_33(arg0, arg1) {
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
    g[4107] = 1028;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08CA7(30.0f);
        break;
    case 1:
        local_2 = sub_08CA7(180.0f);
        break;
    case 2:
        local_2 = sub_08CA7(180.0f);
        break;
    case 3:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(20.0f);
        }
        break;
    case 4:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 5:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 6:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 7:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(180.0f);
        }
        break;
    }
    sub_08AD5(local_2);
    end;
}

event_34(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.9f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.09f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1027;
    g[4107] = 1000;
    g[4108] = 14.0f;
    sub_08A6F();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_08CA7(45.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_08CA7(40.0f);
        break;
    case 2:
        g[4108] = 0;
        local_2 = sub_08CA7(30.0f);
        break;
    case 3:
        g[4108] = 0;
        local_2 = sub_08CA7(30.0f);
        break;
    case 4:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(30.0f);
        }
        break;
    case 5:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(15.0f);
        }
        break;
    case 6:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(15.0f);
        }
        break;
    case 7:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(180.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08AD5(local_2);
    end;
}

event_35(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1000;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1200;
    g[4107] = 1027;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08CA7(20.0f);
        break;
    case 1:
        local_2 = sub_08CA7(45.0f);
        break;
    case 2:
        local_2 = sub_08CA7(45.0f);
        break;
    case 3:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(20.0f);
        }
        break;
    case 4:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 5:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 6:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 7:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(180.0f);
        }
        break;
    }
    sub_08AD5(local_2);
    end;
}

event_36(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.94f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.05f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1000;
    g[4103] = 1029;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1027;
    g[4107] = 1028;
    g[4108] = 14.0f;
    sub_08A6F();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    if (local_3 >= 2) {
        if (GetLevelDataValue(13, arg0) + 700 < g[4110]) {
            ForwardArraySlotField0x9C(arg0, 38650);
            sub_096FA(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_08CA7(40.0f);
        break;
    case 1:
        g[4108] = 14.0f;
        local_2 = sub_08CA7(30.0f);
        break;
    case 2:
        g[4108] = 14.0f;
        local_2 = sub_08CA7(30.0f);
        break;
    case 3:
        g[4108] = 14.0f;
        local_2 = sub_08CA7(30.0f);
        break;
    case 4:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(15.0f);
        }
        break;
    case 5:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(15.0f);
        }
        break;
    case 6:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(15.0f);
        }
        break;
    case 7:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(180.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08AD5(local_2);
    end;
}

event_37(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1020;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1200;
    g[4107] = 1027;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08CA7(180.0f);
        break;
    case 1:
        local_2 = sub_08CA7(180.0f);
        break;
    case 2:
        local_2 = sub_08CA7(180.0f);
        break;
    case 3:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(20.0f);
        }
        break;
    case 4:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 5:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 6:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 7:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(180.0f);
        }
        break;
    }
    sub_08AD5(local_2);
    end;
}

event_38(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1011;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1200;
    g[4107] = 1027;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08CA7(45.0f);
        break;
    case 1:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(20.0f);
        }
        break;
    case 2:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(20.0f);
        }
        break;
    case 3:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(20.0f);
        }
        break;
    case 4:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(10.0f);
        }
        break;
    case 5:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 6:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 7:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(180.0f);
        }
        break;
    }
    sub_08AD5(local_2);
    end;
}

event_39(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.99f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1027;
    g[4107] = 1028;
    g[4108] = 0;
    sub_08A6F();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 0;
        local_2 = sub_08CA7(1.0f);
        break;
    case 1:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(15.0f);
        }
        break;
    case 2:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(15.0f);
        }
        break;
    case 3:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(15.0f);
        }
        break;
    case 4:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(15.0f);
        }
        break;
    case 5:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(15.0f);
        }
        break;
    case 6:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(15.0f);
        }
        break;
    case 7:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(180.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08AD5(local_2);
    end;
}

event_40(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1020;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1027;
    g[4107] = 1028;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08CA7(15.0f);
        break;
    case 1:
        local_2 = sub_08CA7(15.0f);
        break;
    case 2:
        local_2 = sub_08CA7(15.0f);
        break;
    case 3:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(20.0f);
        }
        break;
    case 4:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(20.0f);
        }
        break;
    case 5:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(20.0f);
        }
        break;
    case 6:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(20.0f);
        }
        break;
    case 7:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(20.0f);
        }
        break;
    }
    sub_08AD5(local_2);
    end;
}

event_41(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.9f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.09f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1000;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1027;
    g[4107] = 1028;
    g[4108] = 14.0f;
    sub_08A6F();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    if (local_3 >= 2) {
        if (GetLevelDataValue(13, arg0) + 700 < g[4110]) {
            ForwardArraySlotField0x9C(arg0, 38650);
            sub_096FA(arg0, arg1);
            end_event();
        }
    }
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_08CA7(40.0f);
        break;
    case 1:
        g[4108] = 14.0f;
        local_2 = sub_08CA7(30.0f);
        break;
    case 2:
        g[4108] = 14.0f;
        local_2 = sub_08CA7(30.0f);
        break;
    case 3:
        g[4108] = 14.0f;
        local_2 = sub_08CA7(30.0f);
        break;
    case 4:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(15.0f);
        }
        break;
    case 5:
        if (!sub_08FEA()) {
            local_2 = sub_08CA7(15.0f);
        }
        break;
    case 6:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(15.0f);
        }
        break;
    case 7:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(180.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_08AD5(local_2);
    end;
}

event_42(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1000;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1200;
    g[4107] = 1027;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08CA7(180.0f);
        break;
    case 1:
        local_2 = sub_08CA7(180.0f);
        break;
    case 2:
        local_2 = sub_08CA7(180.0f);
        break;
    case 3:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(20.0f);
        }
        break;
    case 4:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 5:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 6:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(10.0f);
        }
        break;
    case 7:
        if (!sub_08FEA()) {
            local_2 = sub_08F1E(180.0f);
        }
        break;
    }
    sub_08AD5(local_2);
    end;
}

sub_0B0EB() {
    var local_2, local_3, local_4, local_5, local_6, local_7;
    local_4 = GetLevelDataValue(14, 0);
    local_6 = GetLevelDataValue(10, 0);
    local_7 = GetLevelDataValue(9, 0);
    if (local_7 == 1 && local_6 == 2) {
        g[4112] = 78;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
                switch (local_3) {
                case 0:
                    local_5 = 39777;
                    break;
                case 1:
                    local_5 = 40129;
                    break;
                case 2:
                    local_5 = 40467;
                    break;
                case 3:
                    local_5 = 39777;
                    break;
                case 4:
                    local_5 = 40467;
                    break;
                case 5:
                    local_5 = 39777;
                    break;
                case 6:
                    local_5 = 40129;
                    break;
                case 7:
                    local_5 = 40467;
                    break;
                case 8:
                    local_5 = 39777;
                    break;
                case 9:
                    local_5 = 39777;
                    break;
                case 10:
                    local_5 = 40467;
                    break;
                case 11:
                    local_5 = 40467;
                    break;
                case 12:
                    local_5 = 40129;
                    break;
                case 13:
                    local_5 = 40467;
                    break;
                case 14:
                    local_5 = 40129;
                    break;
                case 15:
                    local_5 = 40467;
                    break;
                case 16:
                    local_5 = 39777;
                    break;
                case 17:
                    local_5 = 40467;
                    break;
                case 18:
                    local_5 = 39777;
                    break;
                case 19:
                    local_5 = 40129;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 1 && local_6 == 3) {
        g[4112] = 79;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
                switch (local_3) {
                case 0:
                    local_5 = 39777;
                    break;
                case 1:
                    local_5 = 39777;
                    break;
                case 2:
                    local_5 = 40467;
                    break;
                case 3:
                    local_5 = 41220;
                    break;
                case 4:
                    local_5 = 39777;
                    break;
                case 5:
                    local_5 = 41220;
                    break;
                case 6:
                    local_5 = 40467;
                    break;
                case 7:
                    local_5 = 40467;
                    break;
                case 8:
                    local_5 = 41220;
                    break;
                case 9:
                    local_5 = 40467;
                    break;
                case 10:
                    local_5 = 39777;
                    break;
                case 11:
                    local_5 = 40467;
                    break;
                case 12:
                    local_5 = 39777;
                    break;
                case 13:
                    local_5 = 39777;
                    break;
                case 14:
                    local_5 = 41220;
                    break;
                case 15:
                    local_5 = 40467;
                    break;
                case 16:
                    local_5 = 39777;
                    break;
                case 17:
                    local_5 = 41220;
                    break;
                case 18:
                    local_5 = 39777;
                    break;
                case 19:
                    local_5 = 41220;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 2 && local_6 == 1) {
        g[4112] = 80;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
                switch (local_3) {
                case 0:
                    local_5 = 39777;
                    break;
                case 1:
                    local_5 = 39777;
                    break;
                case 2:
                    local_5 = 40467;
                    break;
                case 3:
                    local_5 = 41993;
                    break;
                case 4:
                    local_5 = 39777;
                    break;
                case 5:
                    local_5 = 39777;
                    break;
                case 6:
                    local_5 = 41993;
                    break;
                case 7:
                    local_5 = 40467;
                    break;
                case 8:
                    local_5 = 40467;
                    break;
                case 9:
                    local_5 = 41993;
                    break;
                case 10:
                    local_5 = 39777;
                    break;
                case 11:
                    local_5 = 40467;
                    break;
                case 12:
                    local_5 = 40467;
                    break;
                case 13:
                    local_5 = 40467;
                    break;
                case 14:
                    local_5 = 39777;
                    break;
                case 15:
                    local_5 = 39777;
                    break;
                case 16:
                    local_5 = 41993;
                    break;
                case 17:
                    local_5 = 40467;
                    break;
                case 18:
                    local_5 = 39777;
                    break;
                case 19:
                    local_5 = 41993;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 2 && local_6 == 3) {
        g[4112] = 81;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
                switch (local_3) {
                case 0:
                    local_5 = 39777;
                    break;
                case 1:
                    local_5 = 39777;
                    break;
                case 2:
                    local_5 = 40467;
                    break;
                case 3:
                    local_5 = 42698;
                    break;
                case 4:
                    local_5 = 39777;
                    break;
                case 5:
                    local_5 = 40467;
                    break;
                case 6:
                    local_5 = 43468;
                    break;
                case 7:
                    local_5 = 40467;
                    break;
                case 8:
                    local_5 = 39777;
                    break;
                case 9:
                    local_5 = 43468;
                    break;
                case 10:
                    local_5 = 39777;
                    break;
                case 11:
                    local_5 = 40467;
                    break;
                case 12:
                    local_5 = 43135;
                    break;
                case 13:
                    local_5 = 43135;
                    break;
                case 14:
                    local_5 = 40467;
                    break;
                case 15:
                    local_5 = 42698;
                    break;
                case 16:
                    local_5 = 39777;
                    break;
                case 17:
                    local_5 = 43135;
                    break;
                case 18:
                    local_5 = 39777;
                    break;
                case 19:
                    local_5 = 43135;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else if (local_7 == 3 && local_6 == 1) {
        g[4112] = 82;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
                switch (local_3) {
                case 0:
                    local_5 = 39777;
                    break;
                case 1:
                    local_5 = 39777;
                    break;
                case 2:
                    local_5 = 40467;
                    break;
                case 3:
                    local_5 = 44190;
                    break;
                case 4:
                    local_5 = 40467;
                    break;
                case 5:
                    local_5 = 39777;
                    break;
                case 6:
                    local_5 = 40467;
                    break;
                case 7:
                    local_5 = 43814;
                    break;
                case 8:
                    local_5 = 40467;
                    break;
                case 9:
                    local_5 = 43814;
                    break;
                case 10:
                    local_5 = 39777;
                    break;
                case 11:
                    local_5 = 40467;
                    break;
                case 12:
                    local_5 = 39777;
                    break;
                case 13:
                    local_5 = 43814;
                    break;
                case 14:
                    local_5 = 39777;
                    break;
                case 15:
                    local_5 = 44190;
                    break;
                case 16:
                    local_5 = 40467;
                    break;
                case 17:
                    local_5 = 43814;
                    break;
                case 18:
                    local_5 = 39777;
                    break;
                case 19:
                    local_5 = 44190;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    } else {
        g[4112] = 83;
        local_2 = 0;
        while (local_2 < local_4) {
            if (GetLevelDataValue(16, local_2)) {
                local_3 = GetLevelDataValue(6, local_2);
                switch (local_3) {
                case 0:
                    local_5 = 39777;
                    break;
                case 1:
                    local_5 = 39777;
                    break;
                case 2:
                    local_5 = 40467;
                    break;
                case 3:
                    local_5 = 44522;
                    break;
                case 4:
                    local_5 = 40467;
                    break;
                case 5:
                    local_5 = 40467;
                    break;
                case 6:
                    local_5 = 44522;
                    break;
                case 7:
                    local_5 = 40467;
                    break;
                case 8:
                    local_5 = 39777;
                    break;
                case 9:
                    local_5 = 39777;
                    break;
                case 10:
                    local_5 = 44959;
                    break;
                case 11:
                    local_5 = 40467;
                    break;
                case 12:
                    local_5 = 39777;
                    break;
                case 13:
                    local_5 = 44959;
                    break;
                case 14:
                    local_5 = 44959;
                    break;
                case 15:
                    local_5 = 39777;
                    break;
                case 16:
                    local_5 = 44522;
                    break;
                case 17:
                    local_5 = 44959;
                    break;
                case 18:
                    local_5 = 39777;
                    break;
                case 19:
                    local_5 = 44522;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    }
    return;
}
