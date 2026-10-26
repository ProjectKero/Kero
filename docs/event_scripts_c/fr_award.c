// fr_award.db: 1 events, 1 subroutines (tools/kerovm_decompile.py)

sub_027BC(arg0, arg1) {
    SetRenderSlotPendingAnim(arg0, arg1);
    while (GetActorAnimIndex(arg0) != arg1) {
        Wait(1);
    }
    SetRenderSlotPendingAnim(arg0, 5);
    while (GetActorAnimIndex(arg0) != 5) {
        Wait(1);
    }
    return;
}

event_0(arg0, arg1) {
    var local_2, local_3, local_4, local_5, local_6, local_7, local_8, local_9, local_10, local_11, local_12, local_13, local_14, local_15;
    BeginBlockingEvent();
    if (CheckMusicEnabled()) {
        AmbientSoundChannelIfEnabled(9);
    }
    SetCameraFov(35.0f);
    SetVecXYZ(0, 1.2f, -16.5f);
    local_4 = GetResultsCharacterPart(0, 0);
    SwitchAnimAndLoop(local_4, 5);
    local_3 = 1;
    local_14 = 0;
    do {
        local_14 = GetResultsCharacterPart(0 + local_3, 0);
        if (local_14 != 0) {
            local_12 = GetRenderSlotModelKind(local_14);
            if (local_12 == 9 || local_12 == 10) {
                SetActorAnimChannelNodeFlag(local_14, 6, 0);
            }
            if (local_12 == 2 && GetResultsValue(0) >= 3) {
                SetActorAnimChannelNodeFlag(local_14, 6, 1);
            }
            if (local_12 == 19) {
                SetShapePrimitiveTexture(local_14, 0, 0, 2);
            }
        }
        local_3 += 1;
    } while (local_3 < 3);
    local_3 = 0;
    if (GetResultsValue(0) >= 3) {
        SetActorFlags(local_4, ACTOR_FLAG_HIDDEN);
    }
    while (!GetGrowStateProgressComplete()) {
        Wait(1);
    }
    if (GetResultsValue(0) == 1) {
        local_2 = AllocRenderSlotEntry(local_4, 6, 0);
        PlayUISoundAndShowLocalizedMessage(23, 45, 46, 47, 48, 49);
        Wait(90);
        SetResultsPhase(3);
        PlayUISoundAndShowLocalizedMessage(24, 50, 51, 52, 53, 54);
        while (!GetResultsValue(1)) {
            Wait(1);
        }
        SwitchAnimAndLoop(local_4, 6);
        SetRenderSlotPendingAnim(local_4, 7);
        PlayUISoundAndShowLocalizedMessage(25, 55, 56, 57, 58, 59);
        Wait(30);
        sub_027BC(local_4, 8);
        Wait(30);
        PlayUISoundAndShowLocalizedMessage(39, 60, 61, 62, 63, 64);
        Wait(60);
        SetScreenFadeOverlayColors(2, 0, 255, 1.0f);
        while (!GetGrowStateProgressComplete()) {
            Wait(1);
        }
    } else if (GetResultsValue(6) == 4 || GetResultsValue(6) == 5) {
        local_2 = AllocRenderSlotEntry(local_4, 6, 0);
        PlayUISoundAndShowLocalizedMessage(23, 65, 46, 47, 48, 49);
        Wait(90);
        local_3 = GetResultsValue(3);
        if (local_3 < 0) {
            SwitchAnimAndLoop(local_4, 12);
            SetRenderSlotPendingAnim(local_4, 13);
            PlayUISoundAndShowLocalizedMessage(32, 66, 67, 68, 69, 70);
            Wait(120);
            sub_027BC(local_4, 14);
        } else {
            PlayUISoundAndShowLocalizedMessage(33, 71, 72, 73, 74, 75);
            Wait(90);
            PlayUISoundAndShowLocalizedMessage(34, 76, 77, 78, 79, 80);
            Wait(10);
            SetAmbientSoundChannelVolume(1, 0);
            PlayUISound(22);
            Wait(1);
            AssignResultsPlaceBanners(1);
            if (local_3 == 0) {
                SwitchAnimAndLoop(local_4, 6);
                SetRenderSlotPendingAnim(local_4, 7);
            } else {
                SwitchAnimAndLoop(local_4, 9);
                SetRenderSlotPendingAnim(local_4, 10);
            }
            local_7 = GetResultsCharacterPart(local_3 + 1, 0);
            local_12 = GetRenderSlotModelKind(local_7);
            local_8 = 0;
            switch (local_12) {
            case 0:
                SwitchAnimAndLoop(local_7, 1);
                StartScript(5587, local_7, local_8);
                break;
            case 1:
                SwitchAnimAndLoop(local_7, 1);
                StartScript(6727, local_7, local_8);
                break;
            case 2:
                SwitchAnimAndLoop(local_7, 2);
                StartScript(8267, local_7, local_8);
                break;
            case 3:
                SwitchAnimAndLoop(local_7, 1);
                StartScript(5893, local_7, local_8);
                break;
            case 4:
                SwitchAnimAndLoop(local_7, 1);
                StartScript(6310, local_7, local_8);
                break;
            case 7:
                SwitchAnimAndLoop(local_7, 1);
                StartScript(7060, local_7, local_8);
                break;
            case 8:
                SwitchAnimAndLoop(local_7, 1);
                StartScript(7288, local_7, local_8);
                break;
            case 5:
                SwitchAnimAndLoop(local_7, 1);
                StartScript(7516, local_7, local_8);
                break;
            case 6:
                SwitchAnimAndLoop(local_7, 1);
                StartScript(7842, local_7, local_8);
                break;
            case 9:
                SwitchAnimAndLoop(local_7, 1);
                StartScript(8396, local_7, local_8);
                break;
            case 10:
                SwitchAnimAndLoop(local_7, 1);
                StartScript(8620, local_3 + 1, local_8);
                break;
            case 15:
                SwitchAnimAndLoop(local_7, 1);
                StartSfx(local_8 + 126, 100);
                break;
            case 16:
                SwitchAnimAndLoop(local_7, 1);
                StartSfx(local_8 + 126, 100);
                break;
            case 13:
                PlayUISound(local_8 + 104);
                SwitchAnimAndLoop(local_7, 1);
                break;
            case 14:
                PlayUISound(local_8 + 104);
                SwitchAnimAndLoop(local_7, 1);
                break;
            case 11:
                PlayUISound(local_8 + 116);
                SwitchAnimAndLoop(local_7, 2);
                break;
            case 12:
                PlayUISound(local_8 + 116);
                SwitchAnimAndLoop(local_7, 2);
                break;
            case 17:
                SwitchAnimAndLoop(local_7, 2);
                StartScript(9348, local_7, local_8);
                break;
            case 18:
                SwitchAnimAndLoop(local_7, 2);
                StartScript(9618, local_7, local_8);
                break;
            case 19:
                SwitchAnimAndLoop(local_7, 2);
                StartScript(9867, local_7, local_8);
                break;
            }
            SetRenderSlotPendingAnim(local_7, 0);
            Wait(30);
            local_10 = GetResultsCharacterPart((local_3 == 0) + 1, 0);
            local_13 = GetRenderSlotModelKind(local_10);
            if (local_3 == 0) {
                local_8 = 1;
            } else {
                local_8 = 0;
            }
            local_8 = 0;
            switch (local_13) {
            case 0:
                SwitchAnimAndLoop(local_10, 3);
                StartScript(5779, local_10, local_8);
                SetRenderSlotPendingAnim(local_10, 0);
                break;
            case 1:
                SwitchAnimAndLoop(local_10, 3);
                StartScript(6982, local_10, local_8);
                SetRenderSlotPendingAnim(local_10, 0);
                break;
            case 2:
                SwitchAnimAndLoop(local_10, 3);
                StartScript(8339, local_10, local_8);
                SetRenderSlotPendingAnim(local_10, 0);
                break;
            case 3:
                SwitchAnimAndLoop(local_10, 3);
                StartScript(6232, local_10, local_8);
                SetRenderSlotPendingAnim(local_10, 5);
                break;
            case 4:
                SwitchAnimAndLoop(local_10, 3);
                StartScript(6649, local_10, local_8);
                SetRenderSlotPendingAnim(local_10, 5);
                break;
            case 7:
                SwitchAnimAndLoop(local_10, 3);
                StartScript(7231, local_10, local_8);
                SetRenderSlotPendingAnim(local_10, 0);
                break;
            case 8:
                SwitchAnimAndLoop(local_10, 3);
                StartScript(7459, local_10, local_8);
                SetRenderSlotPendingAnim(local_10, 0);
                break;
            case 5:
                SwitchAnimAndLoop(local_10, 3);
                StartScript(7764, local_10, local_8);
                SetRenderSlotPendingAnim(local_10, 5);
                break;
            case 6:
                SwitchAnimAndLoop(local_10, 3);
                StartScript(8090, local_10, local_8);
                SetRenderSlotPendingAnim(local_10, 5);
                break;
            case 9:
                SwitchAnimAndLoop(local_10, 3);
                StartScript(8567, local_10, local_8);
                SetRenderSlotPendingAnim(local_10, 0);
                break;
            case 10:
                SwitchAnimAndLoop(local_10, 3);
                StartScript(9085, (local_3 == 0) + 1, local_8);
                SetRenderSlotPendingAnim(local_10, 0);
                break;
            case 15:
                SwitchAnimAndLoop(local_10, 3);
                StartSfx(local_8 + 129, 100);
                SetRenderSlotPendingAnim(local_10, 5);
                break;
            case 16:
                SwitchAnimAndLoop(local_10, 3);
                StartSfx(local_8 + 129, 100);
                SetRenderSlotPendingAnim(local_10, 5);
                break;
            case 13:
                PlayUISound(local_8 + 107);
                SwitchAnimAndLoop(local_10, 3);
                SetRenderSlotPendingAnim(local_10, 5);
                break;
            case 14:
                PlayUISound(local_8 + 107);
                SwitchAnimAndLoop(local_10, 3);
                SetRenderSlotPendingAnim(local_10, 5);
                break;
            case 11:
                PlayUISound(local_8 + 117);
                SwitchAnimAndLoop(local_10, 3);
                SetRenderSlotPendingAnim(local_10, 5);
                break;
            case 12:
                PlayUISound(local_8 + 117);
                SwitchAnimAndLoop(local_10, 3);
                SetRenderSlotPendingAnim(local_10, 5);
                break;
            case 17:
                SwitchAnimAndLoop(local_10, 3);
                StartScript(9483, local_10, local_8);
                SetRenderSlotPendingAnim(local_10, 0);
                break;
            case 18:
                SwitchAnimAndLoop(local_10, 3);
                StartScript(9732, local_10, local_8);
                SetRenderSlotPendingAnim(local_10, 5);
                break;
            case 19:
                SwitchAnimAndLoop(local_10, 3);
                StartScript(9981, local_10, local_8);
                SetRenderSlotPendingAnim(local_10, 0);
                break;
            }
            Wait(120);
            if (local_3 == 0) {
                sub_027BC(local_4, 8);
            } else {
                sub_027BC(local_4, 11);
            }
        }
        SetAmbientSoundChannelVolume(127, 1000);
        PlayUISound(39);
        Wait(60);
        SetScreenFadeOverlayColors(2, 0, 255, 1.0f);
        while (!GetGrowStateProgressComplete()) {
            Wait(1);
        }
    } else if (GetResultsValue(0) > 1) {
        local_2 = AllocRenderSlotEntry(local_4, 6, 0);
        PlayUISoundAndShowLocalizedMessage(23, 81, 46, 47, 48, 49);
        Wait(90);
        SetResultsPhase(3);
        PlayUISoundAndShowLocalizedMessage(24, 50, 51, 82, 83, 54);
        while (!GetResultsValue(1)) {
            Wait(1);
        }
        SwitchAnimAndLoop(local_4, 6);
        SetRenderSlotPendingAnim(local_4, 7);
        PlayUISoundAndShowLocalizedMessage(25, 84, 56, 57, 58, 59);
        Wait(30);
        sub_027BC(local_4, 8);
        Wait(30);
        PlayUISoundAndShowLocalizedMessage(26, 85, 86, 87, 88, 89);
        local_5 = GetResultsCharacterPart(6, 0);
        SwitchAnimAndHold(local_5, 0);
        ClearActorFlags(local_5, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        Wait(15);
        PlayUISound(16);
        while (!(GetRenderSlotFlags(local_5) & 0x80000000)) {
            Wait(1);
        }
        local_3 = GetResultsValue(2);
        local_6 = local_3 >> 16;
        local_3 &= 65535;
        PlayUISoundAndShowLocalizedMessage(27, 90, 91, 92, 93, 94);
        CreateResultsWidget(224, 80, 30, 2);
        StartTurnAnimationByAxisAngle(local_2, 0.5f, 1, -45.0f);
        SwitchAnimAndLoop(local_4, 6);
        SetRenderSlotPendingAnim(local_4, 7);
        SetResultsWidgetText(1, 0, GetResolvedOffsetArrayElementPlusOne(1, local_3 + SetResultToCurrentLanguage() * 5));
        Wait(60);
        StartTurnAnimationByAxisAngle(local_2, 0.5f, 1, 45.0f);
        sub_027BC(local_4, 8);
        PlayUISoundAndShowLocalizedMessage(28, 95, 96, 97, 98, 99);
        Wait(60);
        PlayUISoundAndShowLocalizedMessage(29, 100, 101, 102, 103, 104);
        StartTurnAnimationByAxisAngle(local_2, 0.5f, 1, 45.0f);
        SwitchAnimAndLoop(local_4, 9);
        SetRenderSlotPendingAnim(local_4, 10);
        local_15 = SetResultToCurrentLanguage();
        switch (local_15) {
        case 1:
            SetResultsWidgetText(3, 1, GetResolvedOffsetArrayElementPlusOne(31, local_3));
            break;
        case 2:
            SetResultsWidgetText(3, 1, GetResolvedOffsetArrayElementPlusOne(36, local_3));
            break;
        case 4:
            SetResultsWidgetText(3, 1, GetResolvedOffsetArrayElementPlusOne(38, local_3));
            break;
        case 5:
            SetResultsWidgetText(3, 1, GetResolvedOffsetArrayElementPlusOne(39, local_3));
            break;
        case 3:
            SetResultsWidgetText(3, 1, GetResolvedOffsetArrayElementPlusOne(37, local_3));
            break;
        }
        Wait(60);
        StartTurnAnimationByAxisAngle(local_2, 0.5f, 1, -45.0f);
        sub_027BC(local_4, 11);
        PlayUISoundAndShowLocalizedMessage(30, 105, 106, 107, 108, 109);
        Wait(60);
        SetActorFlags(local_5, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        FreeResultsWidget();
        SetResultsPhase(4);
        if (local_6 == 0) {
            SwitchAnimAndLoop(local_4, 6);
            SetRenderSlotPendingAnim(local_4, 7);
        } else {
            SwitchAnimAndLoop(local_4, 9);
            SetRenderSlotPendingAnim(local_4, 10);
        }
        PlayUISoundAndShowLocalizedMessage(31, 110, 111, 112, 113, 114);
        Wait(10);
        local_7 = GetResultsCharacterPart(local_6 + 1, 0);
        SwitchAnimAndLoop(local_7, 2);
        SetRenderSlotPendingAnim(local_7, 0);
        local_12 = GetRenderSlotModelKind(local_7);
        local_8 = 0;
        switch (local_12) {
        case 0:
            StartScript(5644, local_7, local_8);
            break;
        case 1:
            StartScript(6826, local_7, local_8);
            break;
        case 2:
            StartScript(8267, local_7, local_8);
            break;
        case 3:
            StartScript(6034, local_7, local_8);
            break;
        case 4:
            StartScript(6451, local_7, local_8);
            break;
        case 7:
            StartScript(7117, local_7, local_8);
            break;
        case 8:
            StartScript(7345, local_7, local_8);
            break;
        case 5:
            StartScript(7615, local_7, local_8);
            break;
        case 6:
            StartScript(7941, local_7, local_8);
            break;
        case 9:
            StartScript(8453, local_7, local_8);
            break;
        case 10:
            StartScript(8775, local_6 + 1, local_8);
            break;
        case 15:
            StartSfx(local_8 + 127, 100);
            break;
        case 16:
            StartSfx(local_8 + 127, 100);
            break;
        case 13:
            PlayUISound(local_8 + 105);
            break;
        case 14:
            PlayUISound(local_8 + 105);
            break;
        case 11:
            PlayUISound(local_8 + 116);
            break;
        case 12:
            PlayUISound(local_8 + 116);
            break;
        case 17:
            StartScript(9348, local_7, local_8);
            break;
        case 18:
            StartScript(9618, local_7, local_8);
            break;
        case 19:
            StartScript(9867, local_7, local_8);
            break;
        }
        Wait(10);
        PlayUISound(62);
        Wait(50);
        if (local_6 == 0) {
            sub_027BC(local_4, 8);
        } else {
            sub_027BC(local_4, 11);
        }
        local_3 = GetResultsValue(3);
        if (local_3 < 0) {
            SwitchAnimAndLoop(local_4, 12);
            SetRenderSlotPendingAnim(local_4, 13);
            PlayUISoundAndShowLocalizedMessage(32, 66, 67, 68, 69, 70);
            Wait(120);
            sub_027BC(local_4, 14);
        } else {
            PlayUISoundAndShowLocalizedMessage(33, 71, 72, 73, 74, 75);
            Wait(90);
            PlayUISoundAndShowLocalizedMessage(34, 76, 77, 78, 79, 80);
            Wait(10);
            SetAmbientSoundChannelVolume(1, 0);
            PlayUISound(22);
            Wait(1);
            AssignResultsPlaceBanners(1);
            if (local_3 == 0) {
                SwitchAnimAndLoop(local_4, 6);
                SetRenderSlotPendingAnim(local_4, 7);
            } else {
                SwitchAnimAndLoop(local_4, 9);
                SetRenderSlotPendingAnim(local_4, 10);
            }
            local_7 = GetResultsCharacterPart(g[0], 0);
            local_12 = GetRenderSlotModelKind(local_7);
            local_8 = 0;
            switch (local_12) {
            case 0:
                SwitchAnimAndLoop(local_7, 1);
                StartScript(5587, local_7, local_8);
                break;
            case 1:
                SwitchAnimAndLoop(local_7, 1);
                StartScript(6727, local_7, local_8);
                break;
            case 2:
                SwitchAnimAndLoop(local_7, 2);
                StartScript(8267, local_7, local_8);
                break;
            case 3:
                SwitchAnimAndLoop(local_7, 1);
                StartScript(5893, local_7, local_8);
                break;
            case 4:
                SwitchAnimAndLoop(local_7, 1);
                StartScript(6310, local_7, local_8);
                break;
            case 7:
                SwitchAnimAndLoop(local_7, 1);
                StartScript(7060, local_7, local_8);
                break;
            case 8:
                SwitchAnimAndLoop(local_7, 1);
                StartScript(7288, local_7, local_8);
                break;
            case 5:
                SwitchAnimAndLoop(local_7, 1);
                StartScript(7516, local_7, local_8);
                break;
            case 6:
                SwitchAnimAndLoop(local_7, 1);
                StartScript(7842, local_7, local_8);
                break;
            case 9:
                SwitchAnimAndLoop(local_7, 1);
                StartScript(8396, local_7, local_8);
                break;
            case 10:
                SwitchAnimAndLoop(local_7, 1);
                StartScript(8620, local_3 + 1, local_8);
                break;
            case 15:
                SwitchAnimAndLoop(local_7, 1);
                StartSfx(local_8 + 126, 100);
                break;
            case 16:
                SwitchAnimAndLoop(local_7, 1);
                StartSfx(local_8 + 126, 100);
                break;
            case 13:
                PlayUISound(local_8 + 104);
                SwitchAnimAndLoop(local_7, 1);
                break;
            case 14:
                PlayUISound(local_8 + 104);
                SwitchAnimAndLoop(local_7, 1);
                break;
            case 11:
                PlayUISound(local_8 + 116);
                SwitchAnimAndLoop(local_7, 2);
                break;
            case 12:
                PlayUISound(local_8 + 116);
                SwitchAnimAndLoop(local_7, 2);
                break;
            case 17:
                SwitchAnimAndLoop(local_7, 2);
                StartScript(9348, local_7, local_8);
                break;
            case 18:
                SwitchAnimAndLoop(local_7, 2);
                StartScript(9618, local_7, local_8);
                break;
            case 19:
                SwitchAnimAndLoop(local_7, 2);
                StartScript(9867, local_7, local_8);
                break;
            }
            SetRenderSlotPendingAnim(local_7, 0);
            Wait(30);
            if (GetResultsValue(0) == 2) {
                local_8 = 0;
                local_10 = GetResultsCharacterPart(g_aimDistance, 0);
            } else if (GetResultsValue(0) == 3) {
                local_8 = 0;
                local_10 = GetResultsCharacterPart(g_aimDistanceFromFrog, 0);
            } else {
                local_8 = 0;
                local_10 = GetResultsCharacterPart(g_aimHeight, 0);
            }
            local_13 = GetRenderSlotModelKind(local_10);
            switch (local_13) {
            case 0:
                SwitchAnimAndLoop(local_10, 3);
                StartScript(5779, local_10, local_8);
                SetRenderSlotPendingAnim(local_10, 0);
                break;
            case 1:
                SwitchAnimAndLoop(local_10, 3);
                StartScript(6982, local_10, local_8);
                SetRenderSlotPendingAnim(local_10, 0);
                break;
            case 2:
                SwitchAnimAndLoop(local_10, 3);
                StartScript(8339, local_10, local_8);
                SetRenderSlotPendingAnim(local_10, 0);
                break;
            case 3:
                SwitchAnimAndLoop(local_10, 3);
                StartScript(6232, local_10, local_8);
                SetRenderSlotPendingAnim(local_10, 5);
                break;
            case 4:
                SwitchAnimAndLoop(local_10, 3);
                StartScript(6649, local_10, local_8);
                SetRenderSlotPendingAnim(local_10, 5);
                break;
            case 7:
                SwitchAnimAndLoop(local_10, 3);
                StartScript(7231, local_10, local_8);
                SetRenderSlotPendingAnim(local_10, 0);
                break;
            case 8:
                SwitchAnimAndLoop(local_10, 3);
                StartScript(7459, local_10, local_8);
                SetRenderSlotPendingAnim(local_10, 0);
                break;
            case 5:
                SwitchAnimAndLoop(local_10, 3);
                StartScript(7764, local_10, local_8);
                SetRenderSlotPendingAnim(local_10, 5);
                break;
            case 6:
                SwitchAnimAndLoop(local_10, 3);
                StartScript(8090, local_10, local_8);
                SetRenderSlotPendingAnim(local_10, 5);
                break;
            case 9:
                SwitchAnimAndLoop(local_10, 3);
                StartScript(8567, local_10, local_8);
                SetRenderSlotPendingAnim(local_10, 0);
                break;
            case 10:
                SwitchAnimAndLoop(local_10, 3);
                StartScript(9085, (local_3 == 0) + 1, local_8);
                SetRenderSlotPendingAnim(local_10, 0);
                break;
            case 15:
                SwitchAnimAndLoop(local_10, 3);
                StartSfx(local_8 + 129, 100);
                SetRenderSlotPendingAnim(local_10, 5);
                break;
            case 16:
                SwitchAnimAndLoop(local_10, 3);
                StartSfx(local_8 + 129, 100);
                SetRenderSlotPendingAnim(local_10, 5);
                break;
            case 13:
                PlayUISound(local_8 + 107);
                SwitchAnimAndLoop(local_10, 3);
                SetRenderSlotPendingAnim(local_10, 5);
                break;
            case 14:
                PlayUISound(local_8 + 107);
                SwitchAnimAndLoop(local_10, 3);
                SetRenderSlotPendingAnim(local_10, 5);
                break;
            case 11:
                PlayUISound(local_8 + 117);
                SwitchAnimAndLoop(local_10, 3);
                SetRenderSlotPendingAnim(local_10, 5);
                break;
            case 12:
                PlayUISound(local_8 + 117);
                SwitchAnimAndLoop(local_10, 3);
                SetRenderSlotPendingAnim(local_10, 5);
                break;
            case 17:
                SwitchAnimAndLoop(local_10, 3);
                StartScript(9483, local_10, local_8);
                SetRenderSlotPendingAnim(local_10, 0);
                break;
            case 18:
                SwitchAnimAndLoop(local_10, 3);
                StartScript(9732, local_10, local_8);
                SetRenderSlotPendingAnim(local_10, 5);
                break;
            case 19:
                SwitchAnimAndLoop(local_10, 3);
                StartScript(9981, local_10, local_8);
                SetRenderSlotPendingAnim(local_10, 0);
                break;
            }
            Wait(120);
            if (local_3 == 0) {
                sub_027BC(local_4, 8);
            } else {
                sub_027BC(local_4, 11);
            }
            AssignResultsPlaceBanners(0);
        }
        SetAmbientSoundChannelVolume(127, 1000);
        local_11 = GetResultsValue(4);
        if (local_11) {
            PlayUISoundAndShowLocalizedMessage(35, 115, 116, 117, 118, 119);
            Wait(45);
            local_3 = GetResultsValue(3);
            if (local_3 < 0) {
                PlayUISoundAndShowLocalizedMessage(36, 120, 121, 122, 123, 124);
                local_9 = 0;
            } else {
                PlayUISoundAndShowLocalizedMessage(37, 125, 126, 127, 128, 129);
                SetResultsPhase(5);
                local_9 = 1;
            }
            SwitchAnimAndLoop(local_4, 12);
            SetRenderSlotPendingAnim(local_4, 13);
            Wait(60);
            sub_027BC(local_4, 14);
            if (local_3 < 0) {
                PlayUISoundAndShowLocalizedMessage(38, 130, 131, 132, 133, 134);
            } else {
                PlayUISoundAndShowLocalizedMessage(39, 135, 61, 136, 63, 64);
            }
            Wait(60);
            SetScreenFadeOverlayColors(2, 0, 255, 1.0f);
            while (!GetGrowStateProgressComplete()) {
                Wait(1);
            }
            if (local_11 == 1 && local_9 == 1) {
                local_10 = GetRenderSlotModelKind(local_10);
                GrowFrogs();
                switch (local_10) {
                case 0:
                    break;
                case 7:
                    UnlockBottleCap(12);
                    if (!(SetResultToUnlockMask() & 1 << 6)) {
                        sub_03FEF();
                    }
                    break;
                case 10:
                    UnlockBottleCap(15);
                    if (!(SetResultToUnlockMask() & 1 << 9)) {
                        ApplyUnlockMask(1 << 9);
                        sub_04281();
                    }
                    break;
                case 14:
                    UnlockBottleCap(11);
                    if (!(SetResultToUnlockMask() & 1 << 12)) {
                        ApplyUnlockMask(1 << 12);
                        sub_04567();
                    }
                    break;
                case 4:
                    if (!(SetResultToUnlockMask() & 1 << 16)) {
                        sub_0481B();
                    }
                    break;
                case 16:
                    sub_04AE9();
                    break;
                }
            }
        } else {
            PlayUISound(39);
            Wait(60);
            SetScreenFadeOverlayColors(2, 0, 255, 1.0f);
            while (!GetGrowStateProgressComplete()) {
                Wait(1);
            }
        }
    } else {
        Wait(30);
    }
    SetResultsPhase(2);
    end;
}
