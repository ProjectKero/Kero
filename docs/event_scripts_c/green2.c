// green2.db: 47 events, 34 subroutines (tools/kerovm_decompile.py)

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
        SetVec3FieldViaIndirectPtr0x38(local_3, 32.5f, 4.0f, 7.6f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 32.5f, 4.0f, 7.6f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 32.5f, 4.0f, 7.6f);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 54.7f, 3.5f, 45.89f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 54.7f, 3.5f, 45.89f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 54.7f, 3.5f, 45.89f);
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
        SetVec3FieldViaIndirectPtr0x38(local_3, 10.1f, 1.3f, 56.07f);
        if (local_4) {
            SetVec3FieldViaIndirectPtr0x38(local_4, 10.1f, 1.3f, 56.07f);
        }
        if (local_5) {
            SetVec3FieldViaIndirectPtr0x38(local_5, 10.1f, 1.3f, 56.07f);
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
        ForwardAxisAngleToSceneRotation(-0.867f, 0.495f, -0.048f, 0.258f);
        SetVecXYZ(32.66f, 4.68f, 4.84f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 32.66f, 4.68f, 4.84f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 32.66f, 4.68f, 4.84f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 32.66f, 4.68f, 4.84f);
        }
        break;
    case 2:
        ForwardAxisAngleToSceneRotation(-0.066f, 0.988f, -0.133f, 1.893f);
        SetVecXYZ(57.26f, 4.34f, 46.67f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 57.26f, 4.34f, 46.67f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 57.26f, 4.34f, 46.67f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 57.26f, 4.34f, 46.67f);
        }
        break;
    case 3:
        ForwardAxisAngleToSceneRotation(0.043f, 0.991f, -0.122f, 3.874f);
        SetVecXYZ(8.32f, 2.15f, 58.03f);
        ApplyVec3AndFixedAxisToBaseFields1(local_7, 8.32f, 2.15f, 58.03f);
        if (local_11) {
            ApplyVec3AndFixedAxisToBaseFields1(local_11, 8.32f, 2.15f, 58.03f);
        }
        if (local_12) {
            ApplyVec3AndFixedAxisToBaseFields1(local_12, 8.32f, 2.15f, 58.03f);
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

event_4(arg0, arg1) {
    HitLilyPad(GetActor(230));
    end;
}

event_5(arg0, arg1) {
    HitLilyPad(GetActor(232));
    end;
}

event_6(arg0, arg1) {
    HitLilyPad(GetActor(234));
    end;
}

event_7(arg0, arg1) {
    HitLilyPad(GetActor(252));
    end;
}

event_8(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(236));
    end;
}

event_9(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(237));
    end;
}

event_10(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(238));
    end;
}

event_11(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(239));
    end;
}

event_12(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(240));
    end;
}

event_13(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(241));
    end;
}

event_14(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(242));
    end;
}

event_15(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(243));
    end;
}

event_16(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(187));
    end;
}

event_17(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(188));
    end;
}

event_18(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(190));
    end;
}

event_19(arg0, arg1) {
    CheckAndMarkSlotFlag(GetActor(198));
    end;
}

event_20(arg0, arg1) {
    AddToLevelTally(arg1);
    end;
}

event_21(arg0, arg1) {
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

event_22(arg0, arg1) {
    var local_5, local_6, local_7, local_8;
    if (CheckMusicEnabled()) {
        DispatchOneArgByFlag1(0, 1);
    }
    SetLevelDataField0x85F8(75);
    sub_02F47();
    SetSkyDomePosition(30.0f, 0, 33.0f);
    sub_0B66F();
    ForwardFlagsToChain(GetActor(600), GetActor(601));
    ForwardFlagsToChain(GetActor(604), GetActor(605));
    ClearBitFlagInRecordArray1(0);
    QueueActorSpawnB(GetActor(10), 76);
    QueueActorSpawnB(GetActor(11), 76);
    QueueActorSpawnB(GetActor(12), 76);
    QueueActorSpawnB(GetActor(13), 76);
    QueueActorSpawnB(GetActor(14), 76);
    QueueActorSpawnB(GetActor(15), 76);
    QueueActorSpawnB(GetActor(16), 76);
    QueueActorSpawnB(GetActor(17), 76);
    QueueActorSpawnB(GetActor(18), 76);
    InitCloud(GetActor(51), 28269, 1, GetActor(51), GetActor(52), GetActor(53));
    sub_00292(GetActor(51));
    InitCloud(GetActor(55), 28269, 1, GetActor(55), GetActor(52), GetActor(53));
    sub_00292(GetActor(55));
    InitActorCollisionShapeAndLevelExitCallback(61, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(62, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(63, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(64, ForwardFloatAdd(2.0f, 0.05f), 5.3f);
    InitActorCollisionShapeAndLevelExitCallback(65, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(66, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(67, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(68, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    InitActorCollisionShapeAndLevelExitCallback(69, ForwardFloatAdd(2.0f, 0.05f), 5.0f);
    local_5 = SetResultToSmallRandom() % 2 + 1;
    LoadPickedActors(58, local_5);
    if (local_5 == 1) {
        SetBitFlagOnIndirectPtr1(GetActor(59), 64 | 0x20000000);
    }
    PushCandidateActor(GetActor(61));
    PushCandidateActor(GetActor(62));
    PushCandidateActor(GetActor(63));
    PushCandidateActor(GetActor(64));
    PushCandidateActor(GetActor(65));
    PushCandidateActor(GetActor(66));
    PushCandidateActor(GetActor(67));
    PushCandidateActor(GetActor(68));
    PushCandidateActor(GetActor(69));
    PlaceActorsAtRandomCandidates(local_5);
    local_8 = SpawnActorCopy(GetActor(160), GetActor(50), 26064);
    sub_0035F(local_8);
    sub_0640E(GetActor(152), 0, 0);
    sub_06459(GetActor(151), GetActor(152), 6);
    sub_0640E(GetActor(150), GetActor(151), 5);
    sub_06459(GetActor(149), GetActor(150), 4);
    sub_0640E(GetActor(148), GetActor(149), 3);
    sub_06459(GetActor(147), GetActor(148), 2);
    sub_0640E(GetActor(84), GetActor(147), 1);
    sub_06459(GetActor(85), GetActor(84), 0);
    sub_0640E(GetActor(86), GetActor(85), 6);
    sub_06459(GetActor(87), GetActor(86), 5);
    sub_0640E(GetActor(88), GetActor(87), 4);
    sub_06459(GetActor(89), GetActor(88), 3);
    sub_0640E(GetActor(90), GetActor(89), 2);
    sub_06459(GetActor(91), GetActor(90), 1);
    sub_0640E(GetActor(92), GetActor(91), 0);
    sub_06459(GetActor(93), GetActor(92), 6);
    sub_0640E(GetActor(94), GetActor(93), 5);
    sub_06459(GetActor(95), GetActor(94), 4);
    sub_0640E(GetActor(96), GetActor(95), 3);
    sub_06459(GetActor(97), GetActor(96), 2);
    sub_0640E(GetActor(98), GetActor(97), 1);
    sub_06459(GetActor(99), GetActor(98), 0);
    sub_0640E(GetActor(100), GetActor(99), 6);
    sub_06459(GetActor(101), GetActor(100), 5);
    sub_0640E(GetActor(102), GetActor(101), 4);
    sub_06459(GetActor(103), GetActor(102), 3);
    sub_0640E(GetActor(104), GetActor(103), 2);
    sub_06459(GetActor(105), GetActor(104), 1);
    sub_0640E(GetActor(106), GetActor(105), 0);
    sub_06459(GetActor(107), GetActor(106), 6);
    sub_0640E(GetActor(108), GetActor(107), 5);
    SetActorSubStateDirAndAngleAt0x48(GetActor(108), 34.5f, 27.5f, 2.0f, 34.38f);
    SetActorSubStateAnglesAt0x58(GetActor(108), 15.0f, 0.5f, 10.0f);
    sub_064A4(GetActor(109), 0, 0);
    sub_064EF(GetActor(110), GetActor(109), 6);
    sub_064A4(GetActor(111), GetActor(110), 5);
    sub_064EF(GetActor(112), GetActor(111), 4);
    sub_064A4(GetActor(113), GetActor(112), 3);
    sub_064EF(GetActor(114), GetActor(113), 2);
    sub_064A4(GetActor(115), GetActor(114), 1);
    sub_064EF(GetActor(116), GetActor(115), 0);
    sub_064A4(GetActor(117), GetActor(116), 6);
    sub_064EF(GetActor(118), GetActor(117), 5);
    sub_064A4(GetActor(119), GetActor(118), 4);
    sub_064EF(GetActor(120), GetActor(119), 3);
    sub_064A4(GetActor(121), GetActor(120), 2);
    sub_064EF(GetActor(122), GetActor(121), 1);
    sub_064A4(GetActor(123), GetActor(122), 0);
    sub_064EF(GetActor(124), GetActor(123), 6);
    sub_064A4(GetActor(125), GetActor(124), 5);
    sub_064EF(GetActor(126), GetActor(125), 4);
    sub_064A4(GetActor(127), GetActor(126), 3);
    SetActorSubStateDirAndAngleAt0x48(GetActor(127), 33.0f, 26.0f, 2.8f, 36.38f);
    SetActorSubStateAnglesAt0x58(GetActor(127), 30.0f, 0.2f, 3.0f);
    sub_0653A(GetActor(128), 0, 0);
    sub_06585(GetActor(129), GetActor(128), 6);
    sub_0653A(GetActor(130), GetActor(129), 5);
    sub_06585(GetActor(131), GetActor(130), 4);
    sub_0653A(GetActor(132), GetActor(131), 3);
    sub_06585(GetActor(133), GetActor(132), 2);
    sub_0653A(GetActor(134), GetActor(133), 1);
    sub_06585(GetActor(135), GetActor(134), 0);
    sub_0653A(GetActor(136), GetActor(135), 6);
    sub_06585(GetActor(137), GetActor(136), 5);
    sub_0653A(GetActor(138), GetActor(137), 4);
    sub_06585(GetActor(139), GetActor(138), 3);
    sub_0653A(GetActor(140), GetActor(139), 2);
    sub_06585(GetActor(141), GetActor(140), 1);
    sub_0653A(GetActor(142), GetActor(141), 0);
    sub_06585(GetActor(143), GetActor(142), 6);
    sub_0653A(GetActor(144), GetActor(143), 5);
    sub_06585(GetActor(145), GetActor(144), 4);
    sub_0653A(GetActor(146), GetActor(145), 3);
    SetActorSubStateDirAndAngleAt0x48(GetActor(146), 13.75f, 42.0f, 2.0f, 45.0f);
    SetActorSubStateAnglesAt0x58(GetActor(146), 55.0f, 0.2f, 5.0f);
    SpawnActorExtended2(293, 0, 17.25f, 0, 46.5f, 4.0f, 63, 0);
    SpawnActorExtended2(293, 0, 26.75f, 1.0f, 21.75f, 4.0f, 63, 0);
    SpawnActorExtended2(293, 0, 37.0f, 1.75f, 26.25f, 4.0f, 63, 0);
    SpawnActorExtended2(293, 0, 43.25f, 3.0f, 19.75f, 4.0f, 63, 0);
    sub_011D4(209);
    sub_011D4(210);
    sub_011D4(211);
    sub_011D4(212);
    sub_011D4(213);
    sub_011D4(214);
    sub_011D4(215);
    sub_011D4(216);
    sub_011D4(217);
    sub_011D4(218);
    sub_011D4(219);
    sub_011D4(220);
    sub_011D4(221);
    sub_011D4(222);
    sub_011D4(223);
    sub_011D4(224);
    sub_011D4(225);
    sub_011D4(226);
    sub_011D4(227);
    sub_011D4(228);
    sub_011D4(229);
    sub_011D4(372);
    sub_011D4(373);
    sub_011D4(374);
    ForwardSpawnParams5(GetActor(230), GetActor(252), 26938, 45.0f, 31.0f);
    AttachType8ControllerActor(GetActor(231), 1);
    SetLilyPadTextures(GetActor(230), GetActor(231), 256, 257, 258, 259);
    ForwardSpawnParams5(GetActor(232), GetActor(234), 27272, 35.6f, 23.3f);
    AttachType8ControllerActor(GetActor(233), 1);
    SetLilyPadTextures(GetActor(232), GetActor(233), 256, 257, 258, 259);
    ForwardSpawnParams5(GetActor(234), GetActor(230), 27605, 10.5f, 40.5f);
    AttachType8ControllerActor(GetActor(235), 1);
    SetLilyPadTextures(GetActor(234), GetActor(235), 256, 257, 258, 259);
    ForwardSpawnParams5(GetActor(252), GetActor(234), 27936, 41.0f, 57.0f);
    AttachType8ControllerActor(GetActor(253), 1);
    SetLilyPadTextures(GetActor(252), GetActor(253), 256, 257, 258, 259);
    ForwardSpawnParams1(GetActor(200), GetActor(236), 28962, 34.5f, 13.5f);
    ForwardSpawnParams1(GetActor(201), GetActor(237), 28962, 14.5f, 39.5f);
    ForwardSpawnParams1(GetActor(202), GetActor(238), 28962, 35.5f, 40.0f);
    ForwardSpawnParams1(GetActor(203), GetActor(239), 28962, 46.5f, 37.5f);
    ForwardSpawnParams1(GetActor(204), GetActor(240), 28962, 32.5f, 48.5f);
    ForwardSpawnParams1(GetActor(205), GetActor(241), 28962, 52.0f, 45.0f);
    ForwardSpawnParams1(GetActor(206), GetActor(242), 28962, 39.0f, 57.0f);
    ForwardSpawnParams1(GetActor(207), GetActor(243), 28962, 12.0f, 54.0f);
    ForwardSpawnParams1(GetActor(164), GetActor(187), 28962, 34.0f, 28.0f);
    ForwardSpawnParams1(GetActor(165), GetActor(188), 28962, 24.5f, 48.5f);
    ForwardSpawnParams1(GetActor(167), GetActor(190), 28962, 21.25f, 33.25f);
    ForwardSpawnParams1(GetActor(169), GetActor(198), 28962, 32.0f, 10.0f);
    SetBitFlagOnIndirectPtr1(GetActor(244), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(245), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(246), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(247), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(248), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(249), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(250), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(251), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(192), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(193), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(195), 8192);
    SetBitFlagOnIndirectPtr1(GetActor(197), 8192);
    SetActorExtraDataField0x1CPacked(GetActor(260), 100);
    SetBitFlagOnIndirectPtr1(GetActor(260), 64 | 0x20000000);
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
    SetActorExtraDataField0x1CPacked(GetActor(180), 50);
    SetActorExtraDataField0x1CPacked(GetActor(181), 50);
    SetActorExtraDataField0x1CPacked(GetActor(182), 50);
    SetActorExtraDataField0x1CPacked(GetActor(183), 50);
    SetActorExtraDataField0x1CPacked(GetActor(184), 50);
    SetActorExtraDataField0x1CPacked(GetActor(185), 50);
    SetActorExtraDataField0x1CPacked(GetActor(186), 50);
    SetActorExtraDataField0x1CPacked(GetActor(56), 50);
    SetActorExtraDataField0x1CPacked(GetActor(57), 50);
    SetActorExtraDataField0x1CPacked(GetActor(318), 50);
    SetActorExtraDataField0x1CPacked(GetActor(319), 50);
    SetActorExtraDataField0x1CPacked(GetActor(320), 50);
    SetActorExtraDataField0x1CPacked(GetActor(321), 50);
    SetActorExtraDataField0x1CPacked(GetActor(322), 50);
    SetActorExtraDataField0x1CPacked(GetActor(323), 50);
    SetActorExtraDataField0x1CPacked(GetActor(324), 10);
    SetActorExtraDataField0x1CPacked(GetActor(325), 10);
    SetActorExtraDataField0x1CPacked(GetActor(326), 10);
    SetActorExtraDataField0x1CPacked(GetActor(327), 10);
    SetActorExtraDataField0x1CPacked(GetActor(328), 10);
    SetActorExtraDataField0x1CPacked(GetActor(329), 10);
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
    SetActorExtraDataField0x1CPacked(GetActor(346), 10);
    SetActorExtraDataField0x1CPacked(GetActor(347), 10);
    SetActorExtraDataField0x1CPacked(GetActor(348), 10);
    SetActorExtraDataField0x1CPacked(GetActor(349), 10);
    SetActorExtraDataField0x1CPacked(GetActor(350), 10);
    SetActorExtraDataField0x1CPacked(GetActor(351), 10);
    SetActorExtraDataField0x1CPacked(GetActor(352), 10);
    SetActorExtraDataField0x1CPacked(GetActor(353), 10);
    SetActorExtraDataField0x1CPacked(GetActor(354), 10);
    SetActorExtraDataField0x1CPacked(GetActor(355), 10);
    SetActorExtraDataField0x1CPacked(GetActor(356), 10);
    SetActorExtraDataField0x1CPacked(GetActor(357), 10);
    SetActorExtraDataField0x1CPacked(GetActor(358), 10);
    SetActorExtraDataField0x1CPacked(GetActor(359), 50);
    SetActorExtraDataField0x1CPacked(GetActor(360), 50);
    SetActorExtraDataField0x1CPacked(GetActor(361), 50);
    SetActorExtraDataField0x1CPacked(GetActor(362), 50);
    SetActorExtraDataField0x1CPacked(GetActor(363), 50);
    SetActorExtraDataField0x1CPacked(GetActor(364), 100);
    SetActorExtraDataField0x1CPacked(GetActor(365), 100);
    SetActorExtraDataField0x1CPacked(GetActor(153), 100);
    SetActorExtraDataField0x1CPacked(GetActor(154), 100);
    SetActorExtraDataField0x1CPacked(GetActor(155), 100);
    SetBitFlagOnIndirectPtr1(GetActor(153), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(154), 64 | 0x20000000);
    SetBitFlagOnIndirectPtr1(GetActor(155), 64 | 0x20000000);
    local_6 = GetLevelDataValue(10, 0);
    local_7 = GetLevelDataValue(9, 0);
    if (local_6 == 1 && local_7 == 2 || local_6 == 2 && local_7 == 1) {
        ClearBitFlagOnIndirectPtr1(GetActor(155), 64 | 0x20000000);
    } else if (local_6 == 1 && local_7 == 3 || local_6 == 3 && local_7 == 1) {
        ClearBitFlagOnIndirectPtr1(GetActor(154), 64 | 0x20000000);
    } else if (local_6 == 2 && local_7 == 3 || local_6 == 3 && local_7 == 2) {
        ClearBitFlagOnIndirectPtr1(GetActor(153), 64 | 0x20000000);
    }
    sub_030A3();
    SpawnGimmickModels();
    InitMysterySpace(158, 263, 2.0f);
    InitMysterySpace(159, 264, 2.0f);
    InitMysterySpace(199, 265, 2.0f);
    InitMysterySpace(208, 266, 2.0f);
    sub_0073E();
    sub_0167D(GetActor(158));
    sub_0167D(GetActor(159));
    sub_0167D(GetActor(199));
    sub_0167D(GetActor(208));
    InitTargetLockState(GetActor(261), GetActor(262));
    end;
}

sub_08904() {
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

sub_0896A(arg0) {
    var local_2, local_3, local_4;
    if (arg0 >= 0) {
        DispatchLevelDataField(24, arg0);
        local_2 = ForwardLevelDataParams3(arg0, 0);
        local_3 = ForwardLevelDataParams3(arg0, 1);
        local_4 = ForwardLevelDataParams3(arg0, 2);
        ForwardVec3(local_2, local_3, local_4);
        sub_08FD5();
    } else {
        ForwardVec3FromLevelData();
        DispatchLevelDataField(24, -1);
        sub_0950D();
    }
    DispatchLevelDataField(20, 0);
    return;
}

sub_089D5(arg0) {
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

sub_08A28(arg0) {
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

sub_08AF2(arg0) {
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

sub_08B3C(arg0) {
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
                if (!(!sub_089D5(local_7))) {
                    local_6 = DispatchLevelDataField(9, 0);
                    if (local_5 >= local_6 && sub_08F05()) {
                        local_7 = sub_08AF2(local_6) + sub_08A28(local_7);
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

sub_08C34(arg0) {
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
                    if (sub_08F05()) {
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

sub_08DB3(arg0) {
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

sub_08E7F() {
    var local_2, local_3, local_4;
    local_3 = DispatchLevelDataField(18, 0);
    local_4 = DispatchLevelDataField(15, 0);
    if (local_3 > local_4) {
        if (ForwardFloatMul(local_4, 0.5f) > DispatchLevelDataField(12, 0)) {
            sub_0950D();
            g[4101] = DispatchLevelDataField(12, 0);
            if (ForwardFloatMul(local_4, 0.5f) < g[4101]) {
                if (sub_08FD5()) {
                    return 1;
                }
            }
        } else {
            local_2 = sub_08FD5();
        }
    } else {
        local_2 = 0;
    }
    return local_2;
}

sub_08F05() {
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
        sub_09346();
        local_3 = sub_091F1();
    }
    DispatchLevelDataField(4, local_5);
    DispatchLevelDataField(5, local_6);
    local_2 = local_3;
    return local_2;
}

sub_08FD5() {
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
        sub_09346();
        sub_0906C();
        sub_09407();
        CloseEventMessageWidget();
    }
    CloseEventMessageWidget();
    return;
}

sub_0906C() {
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
        sub_0931E(g[4101]);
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
            sub_09497();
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

sub_0931E(arg0) {
    var local_2;
    local_2 = DispatchLevelDataField(0, 0);
    if (fabsf(local_2) >= 0.5f) {
        DispatchLevelDataField(6, local_2);
    }
    return;
}

sub_09346() {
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

sub_09407() {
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

sub_09497() {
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
            goto L09501;
        }
        if (local_2 < g[4097]) {
            goto L09501;
        }
        local_3 += 1;
    } while (local_3 < 30);
    local_5 = local_6;
L09501:
    DispatchLevelDataField(4, local_5);
    return;
}

sub_0950D() {
    var local_2, local_3, local_4, local_5;
    g[4097] = DispatchLevelDataField(9, 0);
    g[4101] = DispatchLevelDataField(12, 0);
    local_2 = g[4101];
    local_4 = DispatchLevelDataField(1, 0);
    do {
        local_3 = local_2;
        local_5 = local_4;
        local_4 = DispatchLevelDataField(7, -1.0f);
        sub_0931E(local_2);
        DispatchLevelDataField(21, 0);
        local_2 = DispatchLevelDataField(12, 0);
    } while (local_2 > local_3 && local_2 < g[4097]);
    DispatchLevelDataField(4, local_5);
    return;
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
    g[4106] = 1004;
    g[4107] = 1000;
    g[4108] = 18.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(10.0f);
        }
        break;
    case 1:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(10.0f);
        }
        break;
    case 2:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(10.0f);
        }
        break;
    case 3:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(10.0f);
        }
        break;
    case 4:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(10.0f);
        }
        break;
    case 5:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(10.0f);
        }
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(10.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(10.0f);
        }
        break;
    }
    sub_0896A(1 | HI);
    end;
}

event_24(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1004;
    g[4107] = 1000;
    g[4108] = 18.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(10.0f);
        }
        break;
    case 1:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(10.0f);
        }
        break;
    case 2:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(10.0f);
        }
        break;
    case 3:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(10.0f);
        }
        break;
    case 4:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(10.0f);
        }
        break;
    case 5:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(10.0f);
        }
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(10.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(10.0f);
        }
        break;
    }
    sub_0896A(1 | HI);
    end;
}

event_25(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.94f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.05f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1000;
    g[4103] = 1029;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1004;
    g[4107] = 1027;
    g[4108] = 14.0f;
    sub_08904();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_08B3C(40.0f);
        break;
    case 1:
        g[4108] = 14.0f;
        local_2 = sub_08B3C(30.0f);
        break;
    case 2:
        g[4108] = 14.0f;
        local_2 = sub_08B3C(30.0f);
        break;
    case 3:
        g[4108] = 14.0f;
        local_2 = sub_08B3C(30.0f);
        break;
    case 4:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(15.0f);
        }
        break;
    case 5:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(15.0f);
        }
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(15.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(180.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_0896A(local_2);
    end;
}

event_26(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.95f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.04f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1004;
    g[4107] = 1000;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_08B3C(60.0f);
        break;
    case 1:
        local_2 = sub_08B3C(50.0f);
        break;
    case 2:
        local_2 = sub_08B3C(45.0f);
        break;
    case 3:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(40.0f);
        }
        break;
    case 4:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(30.0f);
        }
        break;
    case 5:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(30.0f);
        }
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(20.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(20.0f);
        }
        break;
    }
    sub_0896A(local_2);
    end;
}

event_27(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 1009;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1004;
    g[4107] = 1000;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 15.0f;
        local_2 = sub_08B3C(60.0f);
        break;
    case 1:
        local_2 = sub_08B3C(20.0f);
        break;
    case 2:
        local_2 = sub_08B3C(45.0f);
        break;
    case 3:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(40.0f);
        }
        break;
    case 4:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(30.0f);
        }
        break;
    case 5:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(30.0f);
        }
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(20.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(20.0f);
        }
        break;
    }
    sub_0896A(local_2);
    end;
}

event_28(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 1009;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1004;
    g[4107] = 1000;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 20.0f;
        local_2 = sub_08B3C(15.0f);
        break;
    case 1:
        local_2 = sub_08B3C(20.0f);
        break;
    case 2:
        local_2 = sub_08B3C(10.0f);
        break;
    case 3:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(40.0f);
        }
        break;
    case 4:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(30.0f);
        }
        break;
    case 5:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(30.0f);
        }
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(20.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(20.0f);
        }
        break;
    }
    sub_0896A(local_2);
    end;
}

event_29(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1027;
    g[4103] = 1000;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1004;
    g[4107] = 1029;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08B3C(180.0f);
        break;
    case 1:
        local_2 = sub_08B3C(180.0f);
        break;
    case 2:
        local_2 = sub_08B3C(180.0f);
        break;
    case 3:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(20.0f);
        }
        break;
    case 4:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(10.0f);
        }
        break;
    case 5:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(10.0f);
        }
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(10.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(180.0f);
        }
        break;
    }
    sub_0896A(local_2);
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
    g[4107] = 1027;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 10 + 11);
        local_2 = sub_08B3C(50.0f);
        break;
    case 1:
        local_2 = sub_08C34(30.0f);
        break;
    case 2:
        local_2 = sub_08B3C(30.0f);
        break;
    case 3:
        local_2 = sub_08B3C(30.0f);
        break;
    case 4:
        local_2 = sub_08B3C(30.0f);
        break;
    case 5:
        local_2 = sub_08B3C(30.0f);
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(30.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(30.0f);
        }
        break;
    }
    sub_0896A(local_2);
    end;
}

event_31(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(30, ForwardFloatAdd(0.85f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.14f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 0;
    g[4107] = 0;
    g[4108] = 12.0f;
    sub_08904();
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 4 + 8);
        DispatchLevelDataField(30, ForwardFloatAdd(0.92f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
        local_2 = sub_08B3C(120.0f);
        break;
    case 1:
        DispatchLevelDataField(30, 0.95f);
        local_2 = sub_08B3C(60.0f);
        break;
    case 2:
        DispatchLevelDataField(30, 0.85f);
        local_2 = sub_08B3C(45.0f);
        break;
    case 3:
        local_2 = sub_08B3C(30.0f);
        break;
    case 4:
        local_2 = sub_08DB3(20.0f);
        break;
    case 5:
        local_2 = sub_08DB3(10.0f);
        break;
    case 6:
        local_2 = sub_08DB3(10.0f);
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(180.0f);
        }
        break;
    }
    sub_0896A(local_2);
    end;
}

event_32(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.9f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.09f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1011;
    g[4103] = 1029;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1000;
    g[4107] = 1004;
    g[4108] = 0;
    sub_08904();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 2.0f;
        local_2 = sub_08B3C(90.0f);
        break;
    case 1:
        g[4108] = 5.0f;
        local_2 = sub_08B3C(45.0f);
        break;
    case 2:
        g[4108] = 5.0f;
        local_2 = sub_08B3C(30.0f);
        break;
    case 3:
        g[4108] = 0;
        local_2 = sub_08DB3(30.0f);
        break;
    case 4:
        local_2 = sub_08B3C(30.0f);
        break;
    case 5:
        local_2 = sub_08B3C(30.0f);
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(30.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(20.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_0896A(local_2);
    end;
}

event_33(arg0, arg1) {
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
    g[4107] = 0;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08B3C(180.0f);
        break;
    case 1:
        local_2 = sub_08B3C(180.0f);
        break;
    case 2:
        local_2 = sub_08B3C(180.0f);
        break;
    case 3:
        local_2 = sub_08DB3(20.0f);
        break;
    case 4:
        local_2 = sub_08DB3(10.0f);
        break;
    case 5:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(10.0f);
        }
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(10.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(180.0f);
        }
        break;
    }
    sub_0896A(local_2);
    end;
}

event_34(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.95f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.04f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1004;
    g[4103] = 1029;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1004;
    g[4107] = 1000;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
        g[4108] = 25.0f;
        local_2 = sub_08B3C(60.0f);
        break;
    case 1:
        DispatchLevelDataField(30, ForwardFloatAdd(0.85f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.06f)));
        local_2 = sub_08B3C(50.0f);
        break;
    case 2:
        DispatchLevelDataField(30, ForwardFloatAdd(0.82f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.17f)));
        local_2 = sub_08B3C(45.0f);
        break;
    case 3:
        local_2 = sub_08B3C(40.0f);
        break;
    case 4:
        local_2 = sub_08B3C(30.0f);
        break;
    case 5:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(30.0f);
        }
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(20.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(20.0f);
        }
        break;
    }
    sub_0896A(local_2);
    end;
}

event_35(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.94f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.05f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1000;
    g[4103] = 1029;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1004;
    g[4107] = 1027;
    g[4108] = 14.0f;
    sub_08904();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_08B3C(40.0f);
        break;
    case 1:
        g[4108] = 14.0f;
        local_2 = sub_08B3C(30.0f);
        break;
    case 2:
        g[4108] = 14.0f;
        local_2 = sub_08B3C(30.0f);
        break;
    case 3:
        g[4108] = 14.0f;
        local_2 = sub_08B3C(30.0f);
        break;
    case 4:
        local_2 = sub_08B3C(15.0f);
        break;
    case 5:
        local_2 = sub_08B3C(15.0f);
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(15.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(180.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_0896A(local_2);
    end;
}

event_36(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.98f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.01f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 0;
    g[4103] = 1000;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 0;
    g[4107] = 1029;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08B3C(45.0f);
        break;
    case 1:
        local_2 = sub_08B3C(30.0f);
        break;
    case 2:
        local_2 = sub_08B3C(30.0f);
        break;
    case 3:
        local_2 = sub_08DB3(30.0f);
        break;
    case 4:
        local_2 = sub_08DB3(30.0f);
        break;
    case 5:
        local_2 = sub_08DB3(30.0f);
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(10.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(180.0f);
        }
        break;
    }
    sub_0896A(local_2);
    end;
}

event_37(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.96f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.03f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1009;
    g[4103] = 1000;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1020;
    g[4107] = 1027;
    g[4108] = 20.0f;
    sub_08904();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 20.0f;
        local_2 = sub_08B3C(80.0f);
        break;
    case 1:
        g[4108] = 14.0f;
        local_2 = sub_08B3C(30.0f);
        break;
    case 2:
        g[4108] = 14.0f;
        local_2 = sub_08B3C(30.0f);
        break;
    case 3:
        g[4108] = 14.0f;
        local_2 = sub_08B3C(30.0f);
        break;
    case 4:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(15.0f);
        }
        break;
    case 5:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(15.0f);
        }
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(15.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(180.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_0896A(local_2);
    end;
}

event_38(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.9f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.09f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1029;
    g[4103] = 1000;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1004;
    g[4107] = 1027;
    g[4108] = 14.0f;
    sub_08904();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_08B3C(40.0f);
        break;
    case 1:
        g[4108] = 14.0f;
        local_2 = sub_08B3C(30.0f);
        break;
    case 2:
        g[4108] = 14.0f;
        local_2 = sub_08B3C(30.0f);
        break;
    case 3:
        g[4108] = 14.0f;
        local_2 = sub_08B3C(30.0f);
        break;
    case 4:
        local_2 = sub_08B3C(15.0f);
        break;
    case 5:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(15.0f);
        }
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(15.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(15.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_0896A(local_2);
    end;
}

event_39(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.99f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1027;
    g[4103] = 1000;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1004;
    g[4107] = 1029;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08B3C(180.0f);
        break;
    case 1:
        local_2 = sub_08B3C(180.0f);
        break;
    case 2:
        local_2 = sub_08B3C(180.0f);
        break;
    case 3:
        local_2 = sub_08B3C(30.0f);
        break;
    case 4:
        local_2 = sub_08B3C(30.0f);
        break;
    case 5:
        local_2 = sub_08B3C(30.0f);
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(30.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(30.0f);
        }
        break;
    }
    sub_0896A(local_2);
    end;
}

event_40(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 0);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1000;
    g[4103] = 1009;
    g[4104] = 1029;
    g[4105] = 0;
    g[4106] = 1004;
    g[4107] = 1027;
    g[4108] = 20.0f;
    sub_08904();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        DispatchLevelDataField(30, 0.99f);
        g[4108] = 10.0f;
        local_2 = sub_08B3C(60.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_08B3C(40.0f);
        break;
    case 2:
        local_2 = sub_08B3C(20.0f);
        break;
    case 3:
        local_2 = sub_08B3C(10.0f);
        break;
    case 4:
        local_2 = sub_08B3C(10.0f);
        break;
    case 5:
        local_2 = sub_08B3C(10.0f);
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(10.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(180.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_0896A(local_2);
    end;
}

event_41(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.97f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.02f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1000;
    g[4103] = 1009;
    g[4104] = 1029;
    g[4105] = 0;
    g[4106] = 1004;
    g[4107] = 1027;
    g[4108] = 20.0f;
    sub_08904();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        DispatchLevelDataField(30, 0.99f);
        g[4108] = 10.0f;
        local_2 = sub_08B3C(60.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_08B3C(40.0f);
        break;
    case 2:
        local_2 = sub_08B3C(20.0f);
        break;
    case 3:
        local_2 = sub_08B3C(10.0f);
        break;
    case 4:
        local_2 = sub_08B3C(10.0f);
        break;
    case 5:
        local_2 = sub_08B3C(10.0f);
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(10.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(180.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_0896A(local_2);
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
    g[4106] = 1027;
    g[4107] = 1029;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08B3C(180.0f);
        break;
    case 1:
        local_2 = sub_08B3C(10.0f);
        break;
    case 2:
        local_2 = sub_08B3C(10.0f);
        break;
    case 3:
        local_2 = sub_08DB3(20.0f);
        break;
    case 4:
        local_2 = sub_08DB3(10.0f);
        break;
    case 5:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(10.0f);
        }
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(10.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(180.0f);
        }
        break;
    }
    sub_0896A(local_2);
    end;
}

event_43(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.94f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0.05f)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1000;
    g[4103] = 1029;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1004;
    g[4107] = 1027;
    g[4108] = 14.0f;
    sub_08904();
    g[4109] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 16 + 5);
        local_2 = sub_08B3C(40.0f);
        break;
    case 1:
        g[4108] = 14.0f;
        local_2 = sub_08B3C(30.0f);
        break;
    case 2:
        g[4108] = 14.0f;
        local_2 = sub_08B3C(30.0f);
        break;
    case 3:
        g[4108] = 14.0f;
        local_2 = sub_08B3C(30.0f);
        break;
    case 4:
        local_2 = sub_08B3C(15.0f);
        break;
    case 5:
        local_2 = sub_08B3C(15.0f);
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(15.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(180.0f);
        }
        break;
    }
    if (g[4109] == 49) {
        DispatchLevelDataField(30, 0.9f);
    }
    sub_0896A(local_2);
    end;
}

event_44(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.99f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1027;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1004;
    g[4107] = 1029;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        local_2 = sub_08B3C(180.0f);
        break;
    case 1:
        g[4108] = 0;
        local_2 = sub_08B3C(180.0f);
        break;
    case 2:
        local_2 = sub_08B3C(180.0f);
        break;
    case 3:
        local_2 = sub_08B3C(30.0f);
        break;
    case 4:
        local_2 = sub_08B3C(30.0f);
        break;
    case 5:
        local_2 = sub_08B3C(30.0f);
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(30.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(30.0f);
        }
        break;
    }
    sub_0896A(local_2);
    end;
}

event_45(arg0, arg1) {
    var local_2, local_3;
    DispatchLevelDataField(32, 100);
    DispatchLevelDataField(30, ForwardFloatAdd(0.99f, ForwardFloatMul(DispatchLevelDataField(31, 0), 0)));
    DispatchLevelDataField(19, 0);
    SetActorFlagsAndField0x18(3);
    g[4102] = 1000;
    g[4103] = 0;
    g[4104] = 0;
    g[4105] = 0;
    g[4106] = 1004;
    g[4107] = 1029;
    g[4108] = 20.0f;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = 5.0f;
        local_2 = sub_08B3C(30.0f);
        break;
    case 1:
        local_2 = sub_08B3C(60.0f);
        break;
    case 2:
        local_2 = sub_08B3C(30.0f);
        break;
    case 3:
        local_2 = sub_08B3C(30.0f);
        break;
    case 4:
        local_2 = sub_08B3C(30.0f);
        break;
    case 5:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(30.0f);
        }
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(30.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(30.0f);
        }
        break;
    }
    sub_0896A(local_2);
    end;
}

event_46(arg0, arg1) {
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
    g[4107] = 1027;
    g[4108] = 0;
    local_3 = GetLevelDataValue(11, 0);
    local_2 = 1 | HI;
    switch (local_3) {
    case 0:
        g[4108] = SetSlotScaleFromIndex(SetResultToSmallRandom() % 10 + 11);
        local_2 = sub_08B3C(50.0f);
        break;
    case 1:
        g[4108] = 15.0f;
        local_2 = sub_08C34(30.0f);
        break;
    case 2:
        local_2 = sub_08B3C(30.0f);
        break;
    case 3:
        local_2 = sub_08B3C(30.0f);
        break;
    case 4:
        local_2 = sub_08B3C(30.0f);
        break;
    case 5:
        local_2 = sub_08B3C(30.0f);
        break;
    case 6:
        if (!sub_08E7F()) {
            local_2 = sub_08B3C(30.0f);
        }
        break;
    case 7:
        if (!sub_08E7F()) {
            local_2 = sub_08DB3(30.0f);
        }
        break;
    }
    sub_0896A(local_2);
    end;
}

sub_0B66F() {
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
                    local_5 = 39719;
                    break;
                case 1:
                    local_5 = 40057;
                    break;
                case 2:
                    local_5 = 40727;
                    break;
                case 3:
                    local_5 = 38977;
                    break;
                case 4:
                    local_5 = 38977;
                    break;
                case 5:
                    local_5 = 39719;
                    break;
                case 6:
                    local_5 = 40727;
                    break;
                case 7:
                    local_5 = 40727;
                    break;
                case 8:
                    local_5 = 39719;
                    break;
                case 9:
                    local_5 = 38977;
                    break;
                case 10:
                    local_5 = 38977;
                    break;
                case 11:
                    local_5 = 40727;
                    break;
                case 12:
                    local_5 = 39719;
                    break;
                case 13:
                    local_5 = 39719;
                    break;
                case 14:
                    local_5 = 40727;
                    break;
                case 15:
                    local_5 = 38977;
                    break;
                case 16:
                    local_5 = 38977;
                    break;
                case 17:
                    local_5 = 40727;
                    break;
                case 18:
                    local_5 = 39719;
                    break;
                case 19:
                    local_5 = 40727;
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
                    local_5 = 39367;
                    break;
                case 1:
                    local_5 = 39367;
                    break;
                case 2:
                    local_5 = 40727;
                    break;
                case 3:
                    local_5 = 41437;
                    break;
                case 4:
                    local_5 = 39367;
                    break;
                case 5:
                    local_5 = 41437;
                    break;
                case 6:
                    local_5 = 39367;
                    break;
                case 7:
                    local_5 = 40727;
                    break;
                case 8:
                    local_5 = 40727;
                    break;
                case 9:
                    local_5 = 41437;
                    break;
                case 10:
                    local_5 = 39367;
                    break;
                case 11:
                    local_5 = 40727;
                    break;
                case 12:
                    local_5 = 40727;
                    break;
                case 13:
                    local_5 = 39367;
                    break;
                case 14:
                    local_5 = 40727;
                    break;
                case 15:
                    local_5 = 40727;
                    break;
                case 16:
                    local_5 = 39367;
                    break;
                case 17:
                    local_5 = 39367;
                    break;
                case 18:
                    local_5 = 39367;
                    break;
                case 19:
                    local_5 = 40727;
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
                    local_5 = 42115;
                    break;
                case 1:
                    local_5 = 42115;
                    break;
                case 2:
                    local_5 = 40727;
                    break;
                case 3:
                    local_5 = 40727;
                    break;
                case 4:
                    local_5 = 42115;
                    break;
                case 5:
                    local_5 = 41058;
                    break;
                case 6:
                    local_5 = 40727;
                    break;
                case 7:
                    local_5 = 40727;
                    break;
                case 8:
                    local_5 = 40727;
                    break;
                case 9:
                    local_5 = 42115;
                    break;
                case 10:
                    local_5 = 42115;
                    break;
                case 11:
                    local_5 = 40727;
                    break;
                case 12:
                    local_5 = 42115;
                    break;
                case 13:
                    local_5 = 42115;
                    break;
                case 14:
                    local_5 = 43243;
                    break;
                case 15:
                    local_5 = 40727;
                    break;
                case 16:
                    local_5 = 42115;
                    break;
                case 17:
                    local_5 = 43243;
                    break;
                case 18:
                    local_5 = 42115;
                    break;
                case 19:
                    local_5 = 40727;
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
                    local_5 = 39367;
                    break;
                case 1:
                    local_5 = 39367;
                    break;
                case 2:
                    local_5 = 40727;
                    break;
                case 3:
                    local_5 = 43619;
                    break;
                case 4:
                    local_5 = 39367;
                    break;
                case 5:
                    local_5 = 44002;
                    break;
                case 6:
                    local_5 = 40727;
                    break;
                case 7:
                    local_5 = 40727;
                    break;
                case 8:
                    local_5 = 39367;
                    break;
                case 9:
                    local_5 = 39367;
                    break;
                case 10:
                    local_5 = 43619;
                    break;
                case 11:
                    local_5 = 40727;
                    break;
                case 12:
                    local_5 = 40727;
                    break;
                case 13:
                    local_5 = 43619;
                    break;
                case 14:
                    local_5 = 44002;
                    break;
                case 15:
                    local_5 = 44002;
                    break;
                case 16:
                    local_5 = 43619;
                    break;
                case 17:
                    local_5 = 43619;
                    break;
                case 18:
                    local_5 = 39367;
                    break;
                case 19:
                    local_5 = 40727;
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
                    local_5 = 39367;
                    break;
                case 1:
                    local_5 = 39367;
                    break;
                case 2:
                    local_5 = 40727;
                    break;
                case 3:
                    local_5 = 44312;
                    break;
                case 4:
                    local_5 = 40727;
                    break;
                case 5:
                    local_5 = 39367;
                    break;
                case 6:
                    local_5 = 44312;
                    break;
                case 7:
                    local_5 = 40727;
                    break;
                case 8:
                    local_5 = 44672;
                    break;
                case 9:
                    local_5 = 39367;
                    break;
                case 10:
                    local_5 = 40727;
                    break;
                case 11:
                    local_5 = 40727;
                    break;
                case 12:
                    local_5 = 39367;
                    break;
                case 13:
                    local_5 = 44312;
                    break;
                case 14:
                    local_5 = 39367;
                    break;
                case 15:
                    local_5 = 44312;
                    break;
                case 16:
                    local_5 = 44672;
                    break;
                case 17:
                    local_5 = 40727;
                    break;
                case 18:
                    local_5 = 39367;
                    break;
                case 19:
                    local_5 = 40727;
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
                    local_5 = 39367;
                    break;
                case 1:
                    local_5 = 39367;
                    break;
                case 2:
                    local_5 = 46366;
                    break;
                case 3:
                    local_5 = 39367;
                    break;
                case 4:
                    local_5 = 46042;
                    break;
                case 5:
                    local_5 = 46366;
                    break;
                case 6:
                    local_5 = 39367;
                    break;
                case 7:
                    local_5 = 46366;
                    break;
                case 8:
                    local_5 = 46042;
                    break;
                case 9:
                    local_5 = 39367;
                    break;
                case 10:
                    local_5 = 46366;
                    break;
                case 11:
                    local_5 = 46366;
                    break;
                case 12:
                    local_5 = 39367;
                    break;
                case 13:
                    local_5 = 46042;
                    break;
                case 14:
                    local_5 = 45032;
                    break;
                case 15:
                    local_5 = 46366;
                    break;
                case 16:
                    local_5 = 39367;
                    break;
                case 17:
                    local_5 = 45726;
                    break;
                case 18:
                    local_5 = 39367;
                    break;
                case 19:
                    local_5 = 46366;
                    break;
                }
                ForwardArraySlotField0x9C(local_2, local_5);
            }
            local_2 += 1;
        }
    }
    return;
}
