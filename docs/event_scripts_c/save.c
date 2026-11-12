// save.db: 4 events, 1 subroutines (0 script starts, 0 orphan functions); 1440 code words, 1440 emitted (3 unreachable) (tools/kerovm_decompile.py)

/* unreachable:
  00000  0x002a  OpNop
*/

wait_for_message_and_confirm(arg0) {  // 00001
    var local_2;
    while (!IsScreenMessageFinished()) {
        Wait(1);
    }
    if (arg0 > 0) {
        while (!(GetMappedPressedButtonValue() & (SCRIPT_BUTTON_UNUSED_20 | SCRIPT_BUTTON_A))) {
            Wait(1);
            arg0 -= 1;
            if (arg0 <= 0) {
                return 0;
            }
        }
        local_2 = 1;
    } else {
        while (!(GetMappedPressedButtonValue() & (SCRIPT_BUTTON_UNUSED_20 | SCRIPT_BUTTON_A))) {
            Wait(1);
        }
        local_2 = 1;
    }
    return local_2;
}

/* unreachable:
  0004C  0x0016  OpJumpRelative -> L0006C
*/

event_0(arg0, arg1) {
    var local_2;
    g[0] = 0;
    PreloadMusicTrack(23);
    Wait(60);
    if (TestEventFlag(20)) {
        ClearEventFlag(20);
        PlayStreamTrackAndShowLocalizedMessage(23, 1, 2, 3, 4, 3);
        wait_for_message_and_confirm(90);
        PlayStreamTrackAndShowLocalizedMessage(25, 5, 6, 7, 8, 9);
        wait_for_message_and_confirm(90);
    } else if (TestEventFlag(21)) {
        sub_002CF();
        end_event();
    } else if (TestEventFlag(22)) {
        sub_00393();
        end_event();
    } else if (TestEventFlag(23)) {
        sub_00457();
        end_event();
    } else {
        local_2 = Random() % 3;
        switch (local_2) {
        case 0:
            PlayStreamTrackAndShowLocalizedMessage(22, 10, 11, 12, 13, 14);
            break;
        case 1:
            PlayStreamTrackAndShowLocalizedMessage(23, 15, 16, 17, 18, 17);
            break;
        case 2:
            PlayStreamTrackAndShowLocalizedMessage(26, 19, 20, 21, 22, 23);
            break;
        }
        wait_for_message_and_confirm(90);
L00162:
        if (Random() & 1) {
            PlayStreamTrackAndShowLocalizedMessage(24, 24, 25, 26, 27, 28);
        } else {
            PlayStreamTrackAndShowLocalizedMessage(25, 5, 29, 30, 8, 9);
        }
        wait_for_message_and_confirm(90);
    }
    g[0] = 1;
    do {
        Wait(1);
    } while (g[0] == 1);
    if (g_aimDistance == 1) {
        g[0] = 20;
        do {
            Wait(1);
        } while (g[0] == 20);
        if (g_aimDistance == 0) {
            goto L00162;
        }
        if (g_aimDistance == 2) {
            goto L00162;
        }
        if (g_aimDistance == 1) {
            if (Random() & 1) {
                PlayStreamTrackAndShowLocalizedMessage(31, 31, 32, 33, 34, 35);
            } else {
                PlayStreamTrackAndShowLocalizedMessage(32, 36, 37, 38, 39, 40);
            }
            wait_for_message_and_confirm(90);
        }
    } else {
        if (Random() & 1) {
            PlayStreamTrackAndShowLocalizedMessage(29, 41, 42, 43, 44, 45);
        } else {
            PlayStreamTrackAndShowLocalizedMessage(30, 46, 47, 48, 49, 50);
        }
        wait_for_message_and_confirm(90);
    }
    if (Random() & 1) {
        PlayStreamTrackAndShowLocalizedMessage(33, 51, 52, 53, 54, 55);
    } else {
        PlayStreamTrackAndShowLocalizedMessage(34, 56, 57, 58, 59, 60);
    }
    wait_for_message_and_confirm(90);
    g[0] = 3;
    do {
        Wait(1);
    } while (g[0] == 3);
    if (g_aimDistance == 1) {
        PlayStreamTrackAndShowLocalizedMessage(0, 61, 62, 63, 64, 65);
    } else {
        PlayStreamTrackAndShowLocalizedMessage(0, 66, 67, 68, 69, 70);
    }
    wait_for_message_and_confirm(90);
    g[0] = 5;
    end;
}

event_1(arg0, arg1) {
    g[0] = 0;
    ClearEventFlag(21);
    PlayStreamTrackAndShowLocalizedMessage(66, 71, 72, 73, 74, 75);
    wait_for_message_and_confirm(90);
L002F6:
    PlayStreamTrackAndShowLocalizedMessage(67, 76, 77, 78, 79, 80);
    wait_for_message_and_confirm(90);
    g[0] = 1;
    do {
        Wait(1);
    } while (g[0] == 1);
    if (g_aimDistance == 1) {
        g[0] = 20;
        do {
            Wait(1);
        } while (g[0] == 20);
        if (g_aimDistance == 0) {
            goto L002F6;
        }
        if (g_aimDistance == 2) {
            goto L002F6;
        }
        if (g_aimDistance == 1) {
            PlayStreamTrackAndShowLocalizedMessage(0, 81, 82, 83, 84, 85);
            wait_for_message_and_confirm(90);
        }
    } else {
        PlayStreamTrackAndShowLocalizedMessage(0, 86, 87, 88, 89, 90);
        wait_for_message_and_confirm(90);
    }
    g_aimDistance = 1;
    g[0] = 5;
    end_event();
    end;
}

event_2(arg0, arg1) {
    g[0] = 0;
    ClearEventFlag(22);
    PlayStreamTrackAndShowLocalizedMessage(70, 91, 92, 93, 94, 95);
    wait_for_message_and_confirm(120);
L003BA:
    PlayStreamTrackAndShowLocalizedMessage(71, 96, 97, 98, 99, 100);
    wait_for_message_and_confirm(90);
    g[0] = 1;
    do {
        Wait(1);
    } while (g[0] == 1);
    if (g_aimDistance == 1) {
        g[0] = 20;
        do {
            Wait(1);
        } while (g[0] == 20);
        if (g_aimDistance == 0) {
            goto L003BA;
        }
        if (g_aimDistance == 2) {
            goto L003BA;
        }
        if (g_aimDistance == 1) {
            PlayStreamTrackAndShowLocalizedMessage(0, 101, 102, 103, 104, 105);
            wait_for_message_and_confirm(90);
        }
    } else {
        PlayStreamTrackAndShowLocalizedMessage(0, 106, 107, 108, 109, 110);
        wait_for_message_and_confirm(90);
    }
    g_aimDistance = 1;
    g[0] = 5;
    end_event();
    end;
}

event_3(arg0, arg1) {
    var local_2;
    g[0] = 0;
    ClearEventFlag(23);
    local_2 = Random() % 3;
    switch (local_2) {
    case 0:
        PlayStreamTrackAndShowLocalizedMessage(22, 10, 11, 12, 13, 14);
        break;
    case 1:
        PlayStreamTrackAndShowLocalizedMessage(23, 15, 16, 17, 17, 17);
        break;
    case 2:
        PlayStreamTrackAndShowLocalizedMessage(26, 19, 20, 111, 22, 23);
        break;
    }
    wait_for_message_and_confirm(90);
L004CD:
    if (Random() & 1) {
        PlayStreamTrackAndShowLocalizedMessage(24, 24, 25, 26, 27, 28);
    } else {
        PlayStreamTrackAndShowLocalizedMessage(25, 5, 29, 30, 8, 9);
    }
    wait_for_message_and_confirm(90);
    g[0] = 1;
    do {
        Wait(1);
    } while (g[0] == 1);
    if (g_aimDistance == 1) {
        g[0] = 20;
        do {
            Wait(1);
        } while (g[0] == 20);
        if (g_aimDistance == 0) {
            goto L004CD;
        }
        if (g_aimDistance == 2) {
            goto L004CD;
        }
        if (g_aimDistance == 1) {
            PlayStreamTrackAndShowLocalizedMessage(39, 112, 113, 112, 112, 112);
            wait_for_message_and_confirm(90);
        }
    } else {
        PlayStreamTrackAndShowLocalizedMessage(40, 114, 115, 116, 117, 116);
        wait_for_message_and_confirm(90);
    }
    PlayStreamTrackAndShowLocalizedMessage(35, 118, 62, 63, 64, 65);
    wait_for_message_and_confirm(90);
    g_aimDistance = 1;
    g[0] = 5;
    end_event();
    end;
}
