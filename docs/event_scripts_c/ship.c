// ship.db: 7 events, 4 subroutines (tools/kerovm_decompile.py)

sub_005DD() {
    var local_2, local_3, local_4, local_5;
    local_2 = AllocAnimationNode(GetActor(500), 8, 0);
    local_3 = AllocAnimationNode(GetActor(500), 8, 0);
    local_4 = GetActor(73);
    local_5 = GetActor(76);
    SetActorFlags(local_4, ACTOR_FLAG_DYNAMIC);
    SetActorFlags(local_5, ACTOR_FLAG_DYNAMIC);
    SetAnimationTarget(local_2, local_4);
    SetAnimationTarget(local_3, local_5);
    SetSnapAnimationVertices(local_2, 4, 3, 2);
    SetSnapAnimationVertices(local_3, 0, 1, 2);
    return;
}

sub_00669() {
    var local_2, local_3, local_4, local_5;
    local_2 = AllocAnimationNode(GetActor(501), 8, 0);
    local_3 = AllocAnimationNode(GetActor(501), 8, 0);
    local_4 = GetActor(73);
    local_5 = GetActor(76);
    SetAnimationTarget(local_2, local_4);
    SetAnimationTarget(local_3, local_5);
    SetSnapAnimationVertices(local_2, 4, 3, 2);
    SetSnapAnimationVertices(local_3, 0, 1, 2);
    return;
}

sub_006DF() {
    var local_2, local_3;
    local_2 = AllocAnimationNode(GetActor(502), 8, 0);
    local_3 = GetActor(74);
    SetAnimationTarget(local_2, local_3);
    SetSnapAnimationVertices(local_2, 0, 1, 2);
    return;
}

sub_0071C() {
    var local_2, local_3, local_4, local_5, local_6, local_7;
    local_2 = AllocAnimationNode(GetActor(400), 8, 0);
    local_3 = AllocAnimationNode(GetActor(400), 8, 0);
    local_4 = AllocAnimationNode(GetActor(400), 8, 0);
    local_5 = GetActor(72);
    local_6 = GetActor(71);
    local_7 = GetActor(75);
    SetAnimationTarget(local_2, local_5);
    SetAnimationTarget(local_3, local_6);
    SetAnimationTarget(local_4, local_7);
    SetSnapAnimationVertices(local_2, 0, 1, 2);
    SetSnapAnimationVertices(local_3, 0, 1, 2);
    SetSnapAnimationVertices(local_4, 3, 4, 5);
    return;
}

event_0(arg0, arg1) {
    var local_2;
    if (SetResultToGameStateIndex() != 3) {
        end_event();
    }
    sub_0071C();
    sub_006DF();
    local_2 = GetSaveSlotValue(1);
    SetAnimChannelNodeFlag(1, 0, 0);
    SetAnimChannelNodeFlag(2, 6, 0);
    if (local_2 & 1 << HUB_COURSE_HYPNOTRON_PAN_PAN_2 && !(SetResultToUnlockMask() & UNLOCK_MASK_MOVIE_20)) {
        SetActorFlags(GetActor(502), ACTOR_FLAG_DISABLED);
    }
    if (local_2 & 1 << HUB_COURSE_HYPNOTRON_GUMBAH_GOO) {
        SetActorFlags(GetActor(500), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        g[36] = GetActor(501);
        sub_00669();
    } else {
        SetActorFlags(GetActor(501), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        g[36] = GetActor(500);
        sub_005DD();
    }
    if (GetSaveSlotValue(0) == 0 && !(SetResultToUnlockMask() & UNLOCK_MASK_INTRO_MOVIE)) {
        ApplyUnlockMask(UNLOCK_MASK_INTRO_MOVIE);
        PlayWorldHubMovie(2);
        while (IsWorldHubMoviePlaying() == 1) {
            Wait(1);
        }
        SetScreenFadeOverlayColors(2, 255, 255, 0.1f);
        SetEventFlag(20);
        RequestCourseSelectTransitionOut(3, 0);
        Wait(1);
        end_event();
    } else if (local_2 & 1 << HUB_COURSE_FROSTICLE_WADDLELOT_2 && !(SetResultToUnlockMask() & UNLOCK_MASK_MOVIE_21)) {
        ApplyUnlockMask(UNLOCK_MASK_MOVIE_21);
        PlayWorldHubMovie(21);
        while (IsWorldHubMoviePlaying() == 1) {
            Wait(1);
        }
        SetScreenFadeOverlayColors(2, 255, 255, 0.1f);
        SetEventFlag(20);
        RequestCourseSelectTransitionOut(3, 0);
        Wait(1);
        end_event();
    } else if (local_2 & 1 << HUB_COURSE_HYPNOTRON_GUMBAH_GOO && !(SetResultToUnlockMask() & UNLOCK_MASK_SECRET_1)) {
        ApplyUnlockMask(UNLOCK_MASK_SECRET_1);
        PlayWorldHubMovie(1);
        while (IsWorldHubMoviePlaying() == 1) {
            Wait(1);
        }
        GiveFrogEgg(12);
        PlayWorldHubMovie(28);
        while (IsWorldHubMoviePlaying() == 1) {
            Wait(1);
        }
        SetScreenFadeOverlayColors(2, 255, 255, 0.1f);
        SetEventFlag(21);
        RequestGameStateTransition(7);
        end_event();
    } else if (local_2 & 1 << HUB_COURSE_RIBBETOPIA_SPARKY_WHOOSH_2 && !(SetResultToUnlockMask() & UNLOCK_MASK_KING)) {
        ApplyUnlockMask(UNLOCK_MASK_KING);
        PlayWorldHubMovie(19);
        while (IsWorldHubMoviePlaying() == 1) {
            Wait(1);
        }
        PlayWorldHubMovie(29);
        while (IsWorldHubMoviePlaying() == 1) {
            Wait(1);
        }
        SetScreenFadeOverlayColors(2, 255, 255, 0.1f);
        SetEventFlag(22);
        RequestGameStateTransition(7);
        end_event();
    } else if (SetResultToPrevGameStateIndex() == 7) {
        SetEventFlag(20);
        RequestCourseSelectTransitionOut(3, 0);
        end_event();
    }
    if (GetSaveSlotValue(0) == 14 && !(SetResultToUnlockMask() & UNLOCK_MASK_ALL_RIVALS)) {
        ApplyUnlockMask(UNLOCK_MASK_ALL_RIVALS);
        PlayWorldHubMovie(17);
        while (IsWorldHubMoviePlaying() == 1) {
            Wait(1);
        }
        SetScreenFadeOverlayColors(2, 255, 255, 0.1f);
        InitSecondGrowState(1);
        while (!GetGrowStateProgressComplete()) {
            Wait(1);
        }
    }
    if (CheckMusicEnabled()) {
        AmbientSoundChannelIfEnabled(4);
    }
    end;
}

event_1(arg0, arg1) {
    var local_2;
    local_2 = GetSaveSlotValue(1);
    if (local_2 & 1 << HUB_COURSE_HYPNOTRON_PAN_PAN_2 && !(SetResultToUnlockMask() & UNLOCK_MASK_MOVIE_20)) {
        ApplyUnlockMask(UNLOCK_MASK_MOVIE_20);
        PlayWorldHubMovie(20);
        while (IsWorldHubMoviePlaying() == 1) {
            Wait(1);
        }
        ClearActorFlags(GetActor(502), ACTOR_FLAG_DISABLED);
        InitSecondGrowState(1);
        while (!GetGrowStateProgressComplete()) {
            Wait(1);
        }
        if (CheckMusicEnabled()) {
            AmbientSoundChannelIfEnabled(4);
        }
        end_event();
    }
    end;
}

event_2(arg0, arg1) {
    if (arg0 == 0) {
        g[0] = arg1 + 1;
    }
    end;
}

event_3(arg0, arg1) {
    BeginBlockingEvent();
    g[0] = -1;
    OpenWorldHubHintMenu();
    while (g[0] == -1) {
        Wait(1);
    }
    switch (g[0]) {
    case 1:
        SetActorSubtype(g[36], 7);
        SwitchAnimAndLoop(g[36], 5);
        SetModelPendingAnim(g[36], 6);
        while (GetActorAnimIndex(g[36]) != 6) {
            Wait(1);
        }
        InitSecondGrowState(2);
        while (!GetGrowStateProgressComplete()) {
            Wait(1);
        }
        RequestPicwickTransition();
        break;
    case 2:
        RequestCourseSelectTransitionOut(2, 0);
        break;
    case 3:
        RequestCourseSelectTransitionOut(5, 0);
        break;
    case 4:
        SetEventFlag(23);
        RequestCourseSelectTransitionOut(2, 0);
        break;
    }
    end;
}

event_4(arg0, arg1) {
    RequestGashaponTransition();
    end;
}

event_5(arg0, arg1) {
    RequestShopTransition();
    end;
}

event_6(arg0, arg1) {
    var local_3;
    SetSfxVolume(0, 200);
    local_3 = 0;
    AdvanceCourseSelectPhase(1, local_3);
    while (GetSelectScreenPhase() != 7 && GetSelectScreenPhase() != 8) {
        Wait(1);
    }
    SetSfxVolume(127, 500);
    end;
}
