// ship.db: 7 events, 21 subroutines (0 script starts, 17 orphan functions); 3190 code words, 3190 emitted (1 unreachable) (tools/kerovm_decompile.py)

/* unreachable:
  00000  0x002a  OpNop
*/

mark_slimy_seen(arg0) {  // 00001
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(0, 1 << arg0);
        if (GetGimmickSeenBits(0) & 1 << 0 && GetGimmickSeenBits(0) & 1 << 1) {
            UnlockBottleCap(29);
        }
    }
    return;
}

mark_tiny_tee_seen(arg0) {  // 00053
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(1, 1 << arg0);
        if (GetGimmickSeenBits(1) & 1 << 0 && GetGimmickSeenBits(1) & 1 << 1 && GetGimmickSeenBits(1) & 1 << 2) {
            UnlockBottleCap(25);
        }
    }
    return;
}

mark_salamander_seen(arg0) {  // 000B4
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(2, 1 << arg0);
        if (GetGimmickSeenBits(2) & 1 << 0 && GetGimmickSeenBits(2) & 1 << 1 && GetGimmickSeenBits(2) & 1 << 2 && GetGimmickSeenBits(2) & 1 << 3) {
            UnlockBottleCap(23);
        }
    }
    return;
}

mark_black_hole_seen(arg0) {  // 00124
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(3, 1 << arg0);
        if (GetGimmickSeenBits(3) == 15) {
            UnlockBottleCap(27);
        }
    }
    return;
}

mark_frog_launcher_seen(arg0) {  // 00164
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(4, 1 << arg0);
        if (GetGimmickSeenBits(4) == 511) {
            UnlockBottleCap(22);
        }
    }
    return;
}

mark_blizzard_monster_seen(arg0) {  // 001A4
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(5, 1 << arg0);
        if (GetGimmickSeenBits(5) == 7) {
            UnlockBottleCap(24);
        }
    }
    return;
}

mark_chomp_seen(arg0) {  // 001E4
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(6, 1 << arg0);
        if (GetGimmickSeenBits(6) == 255) {
            UnlockBottleCap(26);
        }
    }
    return;
}

mark_woolly_seen(arg0) {  // 00224
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(7, 1 << arg0);
        if (GetGimmickSeenBits(7) == 15) {
            UnlockBottleCap(28);
        }
    }
    return;
}

mark_frozo_seen(arg0) {  // 00264
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(8, 1 << arg0);
        if (GetGimmickSeenBits(8) == 3) {
            UnlockBottleCap(36);
        }
    }
    return;
}

mark_bomb_seen(arg0) {  // 002A4
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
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

mark_dino_bird_seen(arg0) {  // 00363
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(10, 1 << arg0);
        if (GetGimmickSeenBits(10) == 3) {
            UnlockBottleCap(21);
        }
    }
    return;
}

mark_flying_whale_seen(arg0) {  // 003A3
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(11, 1 << arg0);
        if (GetGimmickSeenBits(11) == 15) {
            UnlockBottleCap(37);
        }
    }
    return;
}

mark_smushy_seen(arg0) {  // 003E3
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        if (arg0 < 15) {
            SetGimmickSeenBits(12, 1 << arg0);
        } else if (arg0 == 15) {
            SetGimmickSeenBits(2, 1 << arg0);
        }
        if (GetGimmickSeenBits(12) == 32767 && GetGimmickSeenBits(2) & 1 << 15) {
            UnlockBottleCap(32);
        }
    }
    return;
}

mark_clod_seen(arg0) {  // 0044F
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(13, 1 << arg0);
        if (GetGimmickSeenBits(13) == 3) {
            UnlockBottleCap(39);
        }
    }
    return;
}

mark_bubble_ghost_seen(arg0) {  // 0048F
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(14, 1 << arg0);
        if (GetGimmickSeenBits(14) == 127) {
            UnlockBottleCap(31);
        }
    }
    return;
}

mark_bubble_tower_seen(arg0) {  // 004CF
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        SetGimmickSeenBits(15, 1 << arg0);
        if (GetGimmickSeenBits(15) == 15) {
            UnlockBottleCap(34);
        }
    }
    return;
}

mark_cloud_seen(arg0) {  // 0050F
    var level_mode = LevelMode();
    if (level_mode == LEVEL_MODE_SOLO || level_mode == LEVEL_MODE_CHAMPION) {
        if (arg0 < 15) {
            SetGimmickSeenBits(16, 1 << arg0);
        } else if (arg0 >= 15) {
            arg0 = arg0 - 6;
            SetGimmickSeenBits(1, 1 << arg0);
        }
        if (GetGimmickSeenBits(16) == 32767 && GetGimmickSeenBits(1) & 1 << 15 && GetGimmickSeenBits(1) & 1 << 14 && GetGimmickSeenBits(1) & 1 << 13 && GetGimmickSeenBits(1) & 1 << 12 && GetGimmickSeenBits(1) & 1 << 11 && GetGimmickSeenBits(1) & 1 << 10 && GetGimmickSeenBits(1) & 1 << 9) {
            UnlockBottleCap(35);
        }
    }
    return;
}

sub_005DD() {
    var animation_node = AllocAnimationNode(GetActor(500), 8, 0);
    var animation_node_2 = AllocAnimationNode(GetActor(500), 8, 0);
    var actor = GetActor(73);
    var actor_2 = GetActor(76);
    SetActorFlags(actor, ACTOR_FLAG_DYNAMIC);
    SetActorFlags(actor_2, ACTOR_FLAG_DYNAMIC);
    SetAnimationTarget(animation_node, actor);
    SetAnimationTarget(animation_node_2, actor_2);
    SetSnapAnimationVertices(animation_node, 4, 3, 2);
    SetSnapAnimationVertices(animation_node_2, 0, 1, 2);
    return;
}

sub_00669() {
    var animation_node = AllocAnimationNode(GetActor(501), 8, 0);
    var animation_node_2 = AllocAnimationNode(GetActor(501), 8, 0);
    var actor = GetActor(73);
    var actor_2 = GetActor(76);
    SetAnimationTarget(animation_node, actor);
    SetAnimationTarget(animation_node_2, actor_2);
    SetSnapAnimationVertices(animation_node, 4, 3, 2);
    SetSnapAnimationVertices(animation_node_2, 0, 1, 2);
    return;
}

sub_006DF() {
    var animation_node = AllocAnimationNode(GetActor(502), 8, 0);
    var actor = GetActor(74);
    SetAnimationTarget(animation_node, actor);
    SetSnapAnimationVertices(animation_node, 0, 1, 2);
    return;
}

sub_0071C() {
    var animation_node = AllocAnimationNode(GetActor(400), 8, 0);
    var animation_node_2 = AllocAnimationNode(GetActor(400), 8, 0);
    var animation_node_3 = AllocAnimationNode(GetActor(400), 8, 0);
    var actor = GetActor(72);
    var actor_2 = GetActor(71);
    var actor_3 = GetActor(75);
    SetAnimationTarget(animation_node, actor);
    SetAnimationTarget(animation_node_2, actor_2);
    SetAnimationTarget(animation_node_3, actor_3);
    SetSnapAnimationVertices(animation_node, 0, 1, 2);
    SetSnapAnimationVertices(animation_node_2, 0, 1, 2);
    SetSnapAnimationVertices(animation_node_3, 3, 4, 5);
    return;
}

event_0(arg0, arg1) {
    if (GetGameStateIndex() != 3) {
        end_event();
    }
    sub_0071C();
    sub_006DF();
    var save_slot_value = GetSaveSlotValue(1);
    SetWorldHubShapeHidden(1, 0, 0);
    SetWorldHubShapeHidden(2, 6, 0);
    if (save_slot_value & 1 << HUB_COURSE_HYPNOTRON_PAN_PAN_2 && !(GetUnlockMask() & 1 << 1)) {
        SetActorFlags(GetActor(502), ACTOR_FLAG_DISABLED);
    }
    if (save_slot_value & 1 << HUB_COURSE_HYPNOTRON_GUMBAH_GOO) {
        SetActorFlags(GetActor(500), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        g[36] = GetActor(501);
        sub_00669();
    } else {
        SetActorFlags(GetActor(501), ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        g[36] = GetActor(500);
        sub_005DD();
    }
    if (GetSaveSlotValue(0) == 0 && !(GetUnlockMask() & 1 << 0)) {
        ApplyUnlockMask(UNLOCK_MASK_INTRO_MOVIE);
        PlayWorldHubMovie(2);
        while (IsWorldHubMoviePlaying() == 1) {
            Wait(1);
        }
        SetScreenFadeOverlayColors(2, 255, 255, 0.1f);
        SetEventFlag(20);
        RequestWorldHubTransitionOut(3, 0);
        Wait(1);
        end_event();
    } else if (save_slot_value & 1 << HUB_COURSE_FROSTICLE_WADDLELOT_2 && !(GetUnlockMask() & 1 << 2)) {
        ApplyUnlockMask(UNLOCK_MASK_MOVIE_21);
        PlayWorldHubMovie(21);
        while (IsWorldHubMoviePlaying() == 1) {
            Wait(1);
        }
        SetScreenFadeOverlayColors(2, 255, 255, 0.1f);
        SetEventFlag(20);
        RequestWorldHubTransitionOut(3, 0);
        Wait(1);
        end_event();
    } else if (save_slot_value & 1 << HUB_COURSE_HYPNOTRON_GUMBAH_GOO && !(GetUnlockMask() & 1 << 4)) {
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
        LoadStage(7);
        end_event();
    } else if (save_slot_value & 1 << HUB_COURSE_RIBBETOPIA_SPARKY_WHOOSH_2 && !(GetUnlockMask() & 1 << 5)) {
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
        LoadStage(7);
        end_event();
    } else if (GetPrevGameStateIndex() == 7) {
        SetEventFlag(20);
        RequestWorldHubTransitionOut(3, 0);
        end_event();
    }
    if (GetSaveSlotValue(0) == 14 && !(GetUnlockMask() & 1 << 3)) {
        ApplyUnlockMask(UNLOCK_MASK_ALL_RIVALS);
        PlayWorldHubMovie(17);
        while (IsWorldHubMoviePlaying() == 1) {
            Wait(1);
        }
        SetScreenFadeOverlayColors(2, 255, 255, 0.1f);
        StartWipeFade(1);
        while (!IsFadeDone()) {
            Wait(1);
        }
    }
    if (CheckMusicEnabled()) {
        AmbientSoundChannelIfEnabled(4);
    }
    end;
}

event_1(arg0, arg1) {
    var save_slot_value = GetSaveSlotValue(1);
    if (save_slot_value & 1 << HUB_COURSE_HYPNOTRON_PAN_PAN_2 && !(GetUnlockMask() & 1 << 1)) {
        ApplyUnlockMask(UNLOCK_MASK_MOVIE_20);
        PlayWorldHubMovie(20);
        while (IsWorldHubMoviePlaying() == 1) {
            Wait(1);
        }
        ClearActorFlags(GetActor(502), ACTOR_FLAG_DISABLED);
        StartWipeFade(1);
        while (!IsFadeDone()) {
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
    OpenWorldHubMenu();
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
        StartWipeFade(2);
        while (!IsFadeDone()) {
            Wait(1);
        }
        RequestPicwickTransition();
        break;
    case 2:
        RequestWorldHubTransitionOut(2, 0);
        break;
    case 3:
        RequestWorldHubTransitionOut(5, 0);
        break;
    case 4:
        SetEventFlag(23);
        RequestWorldHubTransitionOut(2, 0);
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
    SetSfxVolume(0, 200);
    var local_3 = 0;
    TiltWorldHubPlanet(1, local_3);
    while (GetSelectScreenPhase() != 7 && GetSelectScreenPhase() != 8) {
        Wait(1);
    }
    SetSfxVolume(127, 500);
    end;
}
