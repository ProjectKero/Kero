// fr_award.db: 1 events, 143 subroutines (39 script starts, 98 orphan functions); 19849 code words, 19849 emitted (15 unreachable) (tools/kerovm_decompile.py)
/* script resources the code names (GetKeroResource index: name; users)
 *     1  TABLE_1; event_0
 *    31  TABLE_31; event_0
 *    36  TABLE_36; event_0
 *    37  TABLE_37; event_0
 *    38  TABLE_38; event_0
 *    39  TABLE_39; event_0
 */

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

goal_scooter_very_happy_reaction(arg0, arg1) {  // 005DD
    PlayUISound(arg1 + 196);
    Wait(13);
    SetShapePrimitiveTexture(arg0, 5, 0, 2);
    Wait(68);
    SetShapePrimitiveTexture(arg0, 5, 0, 1);
    end_event();
    return;
}

goal_scooter_happy_reaction(arg0, arg1) {  // 00616
    PlayUISound(arg1 + 197);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 5, 0, 3);
    Wait(15);
    SetShapePrimitiveTexture(arg0, 5, 0, 2);
    Wait(39);
    SetShapePrimitiveTexture(arg0, 5, 0, 1);
    end_event();
    return;
}

goal_scooter_good_reaction(arg0, arg1) {  // 00664
    PlayUISound(arg1 + 198);
    Wait(23);
    SetShapePrimitiveTexture(arg0, 5, 0, 3);
    Wait(35);
    SetShapePrimitiveTexture(arg0, 5, 0, 1);
    end_event();
    return;
}

goal_scooter_bad_reaction(arg0, arg1) {  // 0069D
    PlayUISound(arg1 + 199);
    Wait(6);
    SetShapePrimitiveTexture(arg0, 5, 0, 4);
    Wait(129);
    end_event();
    return;
}

goal_scooter_very_bad_reaction(arg0, arg1) {  // 006C8
    PlayUISound(arg1 + 200);
    Wait(7);
    SetShapePrimitiveTexture(arg0, 5, 0, 5);
    Wait(139);
    end_event();
    return;
}

goal_pan_pan_1_very_happy_reaction(arg0, arg1) {  // 006F3
    PlayUISound(arg1 + 173);
    Wait(3);
    SetShapePrimitiveTexture(arg0, 5, 1, 3);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 5, 1, 8);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 5, 1, 5);
    Wait(18);
    SetShapePrimitiveTexture(arg0, 5, 1, 2);
    Wait(38);
    SetShapePrimitiveTexture(arg0, 5, 1, 4);
    Wait(19);
    SetShapePrimitiveTexture(arg0, 5, 1, 1);
    end_event();
    return;
}

goal_pan_pan_1_happy_reaction(arg0, arg1) {  // 00780
    PlayUISound(arg1 + 174);
    Wait(3);
    SetShapePrimitiveTexture(arg0, 5, 1, 3);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 5, 1, 8);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 5, 1, 5);
    Wait(18);
    SetShapePrimitiveTexture(arg0, 5, 1, 2);
    Wait(25);
    SetShapePrimitiveTexture(arg0, 5, 1, 4);
    Wait(19);
    SetShapePrimitiveTexture(arg0, 5, 1, 1);
    end_event();
    return;
}

goal_pan_pan_1_good_reaction(arg0, arg1) {  // 0080D
    PlayUISound(arg1 + 175);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 5, 1, 5);
    Wait(18);
    SetShapePrimitiveTexture(arg0, 5, 1, 1);
    end_event();
    return;
}

goal_pan_pan_1_bad_reaction(arg0, arg1) {  // 00846
    PlayUISound(arg1 + 176);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 5, 1, 7);
    Wait(44);
    SetShapePrimitiveTexture(arg0, 5, 1, 8);
    Wait(34);
    end_event();
    return;
}

goal_pan_pan_2_very_happy_reaction(arg0, arg1) {  // 00886
    PlayUISound(arg1 + 173);
    Wait(3);
    SetShapePrimitiveTexture(arg0, 3, 0, 3);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 3, 0, 5);
    Wait(18);
    SetShapePrimitiveTexture(arg0, 3, 0, 2);
    Wait(38);
    SetShapePrimitiveTexture(arg0, 3, 0, 4);
    Wait(19);
    SetShapePrimitiveTexture(arg0, 3, 0, 1);
    end_event();
    return;
}

goal_pan_pan_2_happy_reaction(arg0, arg1) {  // 00913
    PlayUISound(arg1 + 174);
    Wait(3);
    SetShapePrimitiveTexture(arg0, 3, 0, 3);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 3, 0, 5);
    Wait(18);
    SetShapePrimitiveTexture(arg0, 3, 0, 2);
    Wait(25);
    SetShapePrimitiveTexture(arg0, 3, 0, 4);
    Wait(19);
    SetShapePrimitiveTexture(arg0, 3, 0, 1);
    end_event();
    return;
}

goal_pan_pan_2_good_reaction(arg0, arg1) {  // 009A0
    PlayUISound(arg1 + 175);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 3, 0, 5);
    Wait(18);
    SetShapePrimitiveTexture(arg0, 3, 0, 1);
    end_event();
    return;
}

goal_pan_pan_2_bad_reaction(arg0, arg1) {  // 009D9
    PlayUISound(arg1 + 176);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    Wait(44);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(34);
    end_event();
    return;
}

goal_picwick_very_happy_reaction(arg0, arg1) {  // 00A19
    PlayUISound(arg1 + 182);
    Wait(3);
    SetShapePrimitiveTexture(arg0, 5, 0, 2);
    Wait(23);
    SetShapePrimitiveTexture(arg0, 5, 0, 3);
    Wait(43);
    SetShapePrimitiveTexture(arg0, 5, 0, 2);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 5, 0, 0);
    end_event();
    return;
}

goal_picwick_happy_reaction(arg0, arg1) {  // 00A7C
    PlayUISound(arg1 + 183);
    Wait(3);
    SetShapePrimitiveTexture(arg0, 5, 0, 2);
    Wait(51);
    SetShapePrimitiveTexture(arg0, 5, 0, 0);
    end_event();
    return;
}

goal_picwick_good_reaction(arg0, arg1) {  // 00AB5
    PlayUISound(arg1 + 184);
    Wait(3);
    SetShapePrimitiveTexture(arg0, 5, 0, 10);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 5, 0, 1);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 5, 0, 12);
    Wait(27);
    SetShapePrimitiveTexture(arg0, 5, 0, 0);
    end_event();
    return;
}

goal_picwick_bad_reaction(arg0, arg1) {  // 00B18
    PlayUISound(arg1 + 185);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 5, 0, 4);
    Wait(19);
    SetShapePrimitiveTexture(arg0, 5, 0, 5);
    Wait(17);
    end_event();
    return;
}

goal_lunk_1_very_happy_reaction(arg0, arg1) {  // 00B58
    PlayUISound(arg1 + 135);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(52);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

goal_lunk_1_happy_reaction(arg0, arg1) {  // 00B91
    PlayUISound(arg1 + 136);
    Wait(15);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(44);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

goal_lunk_1_good_reaction(arg0, arg1) {  // 00BCA
    PlayUISound(arg1 + 137);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

goal_lunk_1_bad_reaction(arg0, arg1) {  // 00C03
    PlayUISound(arg1 + 138);
    Wait(26);
    SetShapePrimitiveTexture(arg0, 0, 0, 3);
    end_event();
    return;
}

goal_lunk_2_very_happy_reaction(arg0, arg1) {  // 00C27
    PlayUISound(arg1 + 135);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(52);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

goal_lunk_2_happy_reaction(arg0, arg1) {  // 00C60
    PlayUISound(arg1 + 136);
    Wait(15);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(44);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

goal_lunk_2_good_reaction(arg0, arg1) {  // 00C99
    PlayUISound(arg1 + 137);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

goal_lunk_2_bad_reaction(arg0, arg1) {  // 00CD2
    PlayUISound(arg1 + 138);
    Wait(26);
    SetShapePrimitiveTexture(arg0, 0, 0, 3);
    end_event();
    return;
}

goal_tippi_1_very_happy_reaction(arg0, arg1) {  // 00CF6
    PlayUISound(arg1 + 163);
    Wait(17);
    SetShapePrimitiveTexture(arg0, 2, 0, 2);
    Wait(41);
    SetShapePrimitiveTexture(arg0, 2, 0, 3);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 2, 0, 4);
    Wait(144);
    SetShapePrimitiveTexture(arg0, 2, 0, 1);
    end_event();
    return;
}

goal_tippi_1_happy_reaction(arg0, arg1) {  // 00D59
    PlayUISound(arg1 + 164);
    Wait(4);
    SetShapePrimitiveTexture(arg0, 2, 0, 5);
    Wait(47);
    SetShapePrimitiveTexture(arg0, 2, 0, 6);
    Wait(29);
    SetShapePrimitiveTexture(arg0, 2, 0, 1);
    end_event();
    return;
}

goal_tippi_1_good_reaction(arg0, arg1) {  // 00DA7
    PlayUISound(arg1 + 165);
    SetShapePrimitiveTexture(arg0, 2, 0, 7);
    Wait(32);
    SetShapePrimitiveTexture(arg0, 2, 0, 13);
    Wait(31);
    SetShapePrimitiveTexture(arg0, 2, 0, 1);
    end_event();
    return;
}

goal_tippi_1_bad_reaction(arg0, arg1) {  // 00DEE
    PlayUISound(arg1 + 166);
    Wait(2);
    SetShapePrimitiveTexture(arg0, 2, 0, 2);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 2, 0, 8);
    Wait(48);
    SetShapePrimitiveTexture(arg0, 2, 0, 9);
    end_event();
    return;
}

goal_tippi_2_very_happy_reaction(arg0, arg1) {  // 00E3C
    PlayUISound(arg1 + 163);
    Wait(17);
    SetShapePrimitiveTexture(arg0, 2, 0, 2);
    Wait(41);
    SetShapePrimitiveTexture(arg0, 2, 0, 3);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 2, 0, 4);
    Wait(144);
    SetShapePrimitiveTexture(arg0, 2, 0, 1);
    end_event();
    return;
}

goal_tippi_2_happy_reaction(arg0, arg1) {  // 00E9F
    PlayUISound(arg1 + 164);
    Wait(4);
    SetShapePrimitiveTexture(arg0, 2, 0, 5);
    Wait(47);
    SetShapePrimitiveTexture(arg0, 2, 0, 6);
    Wait(29);
    SetShapePrimitiveTexture(arg0, 2, 0, 1);
    end_event();
    return;
}

goal_tippi_2_good_reaction(arg0, arg1) {  // 00EED
    PlayUISound(arg1 + 165);
    SetShapePrimitiveTexture(arg0, 2, 0, 7);
    Wait(32);
    SetShapePrimitiveTexture(arg0, 2, 0, 13);
    Wait(31);
    SetShapePrimitiveTexture(arg0, 2, 0, 1);
    end_event();
    return;
}

goal_tippi_2_bad_reaction(arg0, arg1) {  // 00F34
    PlayUISound(arg1 + 166);
    Wait(2);
    SetShapePrimitiveTexture(arg0, 2, 0, 2);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 2, 0, 8);
    Wait(48);
    SetShapePrimitiveTexture(arg0, 2, 0, 9);
    end_event();
    return;
}

goal_sluggy_very_happy_reaction(arg0, arg1) {  // 00F82
    PlayUISound(arg1 + 84);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 3, 1, 1);
    Wait(16);
    SetShapePrimitiveTexture(arg0, 3, 1, 0);
    Wait(45);
    SetShapePrimitiveTexture(arg0, 3, 1, 1);
    Wait(12);
    end_event();
    return;
}

goal_sluggy_happy_reaction(arg0) {  // 00FD7
    PlayUISound(arg0 + 85);
    end_event();
    return;
}

goal_sluggy_good_reaction(arg0, arg1) {  // 00FE6
    PlayUISound(arg1 + 86);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 3, 1, 1);
    Wait(10);
    SetShapePrimitiveTexture(arg0, 3, 1, 0);
    end_event();
    return;
}

goal_sluggy_bad_reaction(arg0, arg1) {  // 0101F
    PlayUISound(arg1 + 87);
    Wait(19);
    SetShapePrimitiveTexture(arg0, 3, 1, 1);
    Wait(111);
    SetShapePrimitiveTexture(arg0, 3, 1, 0);
    end_event();
    return;
}

goal_pappy_very_happy_reaction(arg0, arg1) {  // 01058
    PlayUISound(arg1 + 154);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(50);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

goal_pappy_happy_reaction(arg0, arg1) {  // 01091
    PlayUISound(arg1 + 155);
    Wait(6);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

goal_pappy_good_reaction(arg0, arg1) {  // 010CA
    PlayUISound(arg1 + 156);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

goal_pappy_bad_reaction(arg0, arg1) {  // 01103
    PlayUISound(arg1 + 157);
    Wait(25);
    SetActorShapeHidden(arg0, 6, 1);
    Wait(50);
    SetActorShapeHidden(arg0, 6, 0);
    end_event();
    return;
}

goal_pepe_pappy_papoo_very_happy_reaction(arg0, arg1) {  // 01138
    StartSfx(arg1 + 145, 90);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(50);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

goal_pepe_pappy_papoo_happy_reaction(arg0, arg1) {  // 01174
    StartSfx(arg1 + 146, 90);
    Wait(6);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

goal_pepe_pappy_papoo_good_reaction(arg0, arg1) {  // 011B0
    StartSfx(arg1 + 147, 90);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

goal_pepe_pappy_papoo_bad_reaction(arg0, arg1) {  // 011EC
    StartSfx(arg1 + 148, 90);
    Wait(25);
    SetActorShapeHidden(arg0, 6, 1);
    Wait(45);
    SetActorShapeHidden(arg0, 6, 0);
    end_event();
    return;
}

goal_pepe_pappy_papoo_very_happy_reaction_models_2_3(arg0, arg1) {  // 01224
    Wait(1);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(50);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

goal_pepe_pappy_papoo_happy_reaction_models_2_3(arg0, arg1) {  // 01253
    Wait(6);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

goal_pepe_pappy_papoo_good_reaction_models_2_3(arg0, arg1) {  // 01282
    Wait(5);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

goal_pepe_pappy_papoo_bad_reaction_models_2_3(arg0, arg1) {  // 012B1
    Wait(25);
    SetActorShapeHidden(arg0, 6, 1);
    Wait(45);
    SetActorShapeHidden(arg0, 6, 0);
    end_event();
    return;
}

goal_gumbah_goo_very_happy_reaction(arg0, arg1) {  // 012DC
    PlayUISound(arg1 + 93);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 0, 0, 6);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 0, 0, 6);
    Wait(20);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

goal_gumbah_goo_happy_reaction(arg0, arg1) {  // 0133F
    PlayUISound(arg1 + 94);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 0, 0, 7);
    Wait(15);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

goal_gumbah_goo_good_reaction(arg0, arg1) {  // 01378
    PlayUISound(arg1 + 95);
    Wait(4);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    Wait(45);
    SetShapePrimitiveTexture(arg0, 0, 0, 0);
    end_event();
    return;
}

goal_gumbah_goo_bad_reaction(arg0, arg1) {  // 013B1
    PlayUISound(arg1 + 96);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 0, 0, 6);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 0, 0, 5);
    Wait(60);
    SetShapePrimitiveTexture(arg0, 0, 0, 0);
    end_event();
    return;
}

goal_king_hippity_hop_very_happy_reaction(arg0, arg1) {  // 013FF
    PlayUISound(arg1 + 12);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 3, 0, 2);
    Wait(135);
    end_event();
    return;
}

goal_king_hippity_hop_happy_reaction(arg0, arg1) {  // 0142A
    PlayUISound(arg1 + 13);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 3, 0, 3);
    Wait(151);
    end_event();
    return;
}

goal_king_hippity_hop_good_reaction(arg0, arg1) {  // 01455
    PlayUISound(arg1 + 14);
    Wait(24);
    SetShapePrimitiveTexture(arg0, 3, 0, 4);
    Wait(111);
    end_event();
    return;
}

goal_king_hippity_hop_bad_reaction(arg0, arg1) {  // 01480
    PlayUISound(arg1 + 15);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 3, 0, 5);
    Wait(474);
    end_event();
    return;
}

goal_captain_oinka_very_happy_reaction(arg0, arg1) {  // 014AB
    PlayUISound(arg1 + 4);
    Wait(6);
    SetShapePrimitiveTexture(arg0, 0, 0, 3);
    Wait(59);
    SetShapePrimitiveTexture(arg0, 0, 0, 4);
    Wait(80);
    end_event();
    return;
}

goal_captain_oinka_happy_reaction(arg0, arg1) {  // 014EB
    PlayUISound(arg1 + 5);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 0, 0, 4);
    Wait(145);
    end_event();
    return;
}

goal_captain_oinka_good_reaction(arg0, arg1) {  // 01516
    PlayUISound(arg1 + 6);
    Wait(11);
    SetShapePrimitiveTexture(arg0, 0, 0, 4);
    Wait(168);
    end_event();
    return;
}

goal_captain_oinka_bad_reaction(arg0, arg1) {  // 01541
    PlayUISound(arg1 + 7);
    Wait(6);
    SetShapePrimitiveTexture(arg0, 0, 0, 3);
    Wait(157);
    SetShapePrimitiveTexture(arg0, 0, 0, 6);
    Wait(162);
    end_event();
    return;
}

scooter_blink_loop(arg0, arg1) {  // 01581
    var local_2;
L01583:
    local_2 = Random() % 2;
    Wait(60);
    SetShapePrimitiveTexture(arg0, 5, 0, 12);
    Wait(4);
    SetShapePrimitiveTexture(arg0, 5, 0, 1);
    if (local_2 == 0) {
        Wait(90);
    } else {
        Wait(60);
    }
    goto L01583;
}

/* unreachable:
  015D1  0x0020  OpRestoreFrame
  015D2  0x0018  OpReturn
*/

results_scooter_very_happy_reaction(arg0, arg1) {  // 015D3
    PlayUISound(arg1 + 196);
    Wait(13);
    SetShapePrimitiveTexture(arg0, 5, 0, 2);
    Wait(68);
    SetShapePrimitiveTexture(arg0, 5, 0, 1);
    end_event();
    return;
}

results_scooter_happy_reaction(arg0, arg1) {  // 0160C
    PlayUISound(arg1 + 197);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 5, 0, 3);
    Wait(15);
    SetShapePrimitiveTexture(arg0, 5, 0, 2);
    Wait(39);
    SetShapePrimitiveTexture(arg0, 5, 0, 1);
    end_event();
    return;
}

results_scooter_good_reaction(arg0, arg1) {  // 0165A
    PlayUISound(arg1 + 198);
    Wait(23);
    SetShapePrimitiveTexture(arg0, 5, 0, 3);
    Wait(35);
    SetShapePrimitiveTexture(arg0, 5, 0, 1);
    end_event();
    return;
}

results_scooter_bad_reaction(arg0, arg1) {  // 01693
    PlayUISound(arg1 + 199);
    Wait(6);
    SetShapePrimitiveTexture(arg0, 5, 0, 4);
    Wait(129);
    SetShapePrimitiveTexture(arg0, 5, 0, 1);
    end_event();
    return;
}

results_scooter_very_bad_reaction(arg0, arg1) {  // 016CC
    PlayUISound(arg1 + 199);
    Wait(7);
    SetShapePrimitiveTexture(arg0, 5, 0, 5);
    Wait(139);
    SetShapePrimitiveTexture(arg0, 5, 0, 1);
    end_event();
    return;
}

results_pan_pan_1_very_happy_reaction(arg0, arg1) {  // 01705
    PlayUISound(arg1 + 173);
    Wait(3);
    SetShapePrimitiveTexture(arg0, 5, 1, 3);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 5, 1, 8);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 5, 1, 5);
    Wait(18);
    SetShapePrimitiveTexture(arg0, 5, 1, 2);
    Wait(38);
    SetShapePrimitiveTexture(arg0, 5, 1, 4);
    Wait(19);
    SetShapePrimitiveTexture(arg0, 5, 1, 1);
    end_event();
    return;
}

results_pan_pan_1_happy_reaction(arg0, arg1) {  // 01792
    PlayUISound(arg1 + 174);
    Wait(3);
    SetShapePrimitiveTexture(arg0, 5, 1, 3);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 5, 1, 8);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 5, 1, 5);
    Wait(18);
    SetShapePrimitiveTexture(arg0, 5, 1, 2);
    Wait(25);
    SetShapePrimitiveTexture(arg0, 5, 1, 4);
    Wait(19);
    SetShapePrimitiveTexture(arg0, 5, 1, 1);
    end_event();
    return;
}

results_pan_pan_1_good_reaction(arg0, arg1) {  // 0181F
    PlayUISound(arg1 + 175);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 5, 1, 5);
    Wait(18);
    SetShapePrimitiveTexture(arg0, 5, 1, 1);
    end_event();
    return;
}

results_pan_pan_1_bad_reaction(arg0, arg1) {  // 01858
    PlayUISound(arg1 + 176);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 5, 1, 7);
    Wait(44);
    SetShapePrimitiveTexture(arg0, 5, 1, 8);
    Wait(34);
    SetShapePrimitiveTexture(arg0, 5, 1, 1);
    end_event();
    return;
}

results_pan_pan_2_very_happy_reaction(arg0, arg1) {  // 018A6
    PlayUISound(arg1 + 173);
    Wait(3);
    SetShapePrimitiveTexture(arg0, 3, 0, 3);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 3, 0, 5);
    Wait(18);
    SetShapePrimitiveTexture(arg0, 3, 0, 2);
    Wait(38);
    SetShapePrimitiveTexture(arg0, 3, 0, 4);
    Wait(19);
    SetShapePrimitiveTexture(arg0, 3, 0, 1);
    end_event();
    return;
}

results_pan_pan_2_happy_reaction(arg0, arg1) {  // 01933
    PlayUISound(arg1 + 174);
    Wait(3);
    SetShapePrimitiveTexture(arg0, 3, 0, 3);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 3, 0, 5);
    Wait(18);
    SetShapePrimitiveTexture(arg0, 3, 0, 2);
    Wait(25);
    SetShapePrimitiveTexture(arg0, 3, 0, 4);
    Wait(19);
    SetShapePrimitiveTexture(arg0, 3, 0, 1);
    end_event();
    return;
}

results_pan_pan_2_good_reaction(arg0, arg1) {  // 019C0
    PlayUISound(arg1 + 175);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 3, 0, 5);
    Wait(18);
    SetShapePrimitiveTexture(arg0, 3, 0, 1);
    end_event();
    return;
}

results_pan_pan_2_bad_reaction(arg0, arg1) {  // 019F9
    PlayUISound(arg1 + 176);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    Wait(44);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(34);
    SetShapePrimitiveTexture(arg0, 3, 0, 1);
    end_event();
    return;
}

results_picwick_very_happy_reaction(arg0, arg1) {  // 01A47
    PlayUISound(arg1 + 182);
    Wait(3);
    SetShapePrimitiveTexture(arg0, 5, 0, 2);
    Wait(23);
    SetShapePrimitiveTexture(arg0, 5, 0, 3);
    Wait(43);
    SetShapePrimitiveTexture(arg0, 5, 0, 2);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 5, 0, 0);
    end_event();
    return;
}

results_picwick_happy_reaction(arg0, arg1) {  // 01AAA
    PlayUISound(arg1 + 183);
    Wait(3);
    SetShapePrimitiveTexture(arg0, 5, 0, 2);
    Wait(51);
    SetShapePrimitiveTexture(arg0, 5, 0, 0);
    end_event();
    return;
}

results_picwick_good_reaction(arg0, arg1) {  // 01AE3
    PlayUISound(arg1 + 184);
    Wait(3);
    SetShapePrimitiveTexture(arg0, 5, 0, 10);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 5, 0, 1);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 5, 0, 12);
    Wait(27);
    SetShapePrimitiveTexture(arg0, 5, 0, 0);
    end_event();
    return;
}

results_picwick_bad_reaction(arg0, arg1) {  // 01B46
    PlayUISound(arg1 + 185);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 5, 0, 4);
    Wait(19);
    SetShapePrimitiveTexture(arg0, 5, 0, 5);
    Wait(17);
    SetShapePrimitiveTexture(arg0, 5, 0, 6);
    end_event();
    return;
}

results_lunk_1_very_happy_reaction(arg0, arg1) {  // 01B94
    PlayUISound(arg1 + 135);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(52);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

results_lunk_1_happy_reaction(arg0, arg1) {  // 01BCD
    PlayUISound(arg1 + 136);
    Wait(15);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(44);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

results_lunk_1_good_reaction(arg0, arg1) {  // 01C06
    PlayUISound(arg1 + 137);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

results_lunk_1_bad_reaction(arg0, arg1) {  // 01C3F
    PlayUISound(arg1 + 138);
    Wait(26);
    SetShapePrimitiveTexture(arg0, 0, 0, 3);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

results_lunk_2_very_happy_reaction(arg0, arg1) {  // 01C78
    PlayUISound(arg1 + 135);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(52);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

results_lunk_2_happy_reaction(arg0, arg1) {  // 01CB1
    PlayUISound(arg1 + 136);
    Wait(15);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(44);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

results_lunk_2_good_reaction(arg0, arg1) {  // 01CEA
    PlayUISound(arg1 + 137);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

results_lunk_2_bad_reaction(arg0, arg1) {  // 01D23
    PlayUISound(arg1 + 138);
    Wait(26);
    SetShapePrimitiveTexture(arg0, 0, 0, 3);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    end_event();
    return;
}

results_tippi_1_very_happy_reaction(arg0, arg1) {  // 01D5C
    PlayUISound(arg1 + 163);
    Wait(17);
    SetShapePrimitiveTexture(arg0, 2, 0, 2);
    Wait(41);
    SetShapePrimitiveTexture(arg0, 2, 0, 3);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 2, 0, 4);
    Wait(144);
    SetShapePrimitiveTexture(arg0, 2, 0, 1);
    end_event();
    return;
}

results_tippi_1_happy_reaction(arg0, arg1) {  // 01DBF
    PlayUISound(arg1 + 164);
    Wait(4);
    SetShapePrimitiveTexture(arg0, 2, 0, 5);
    Wait(47);
    SetShapePrimitiveTexture(arg0, 2, 0, 6);
    Wait(29);
    SetShapePrimitiveTexture(arg0, 2, 0, 1);
    end_event();
    return;
}

results_tippi_1_good_reaction(arg0, arg1) {  // 01E0D
    PlayUISound(arg1 + 165);
    SetShapePrimitiveTexture(arg0, 2, 0, 7);
    Wait(32);
    SetShapePrimitiveTexture(arg0, 2, 0, 13);
    Wait(31);
    SetShapePrimitiveTexture(arg0, 2, 0, 1);
    end_event();
    return;
}

results_tippi_1_bad_reaction(arg0, arg1) {  // 01E54
    PlayUISound(arg1 + 166);
    Wait(2);
    SetShapePrimitiveTexture(arg0, 2, 0, 2);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 2, 0, 8);
    Wait(48);
    SetShapePrimitiveTexture(arg0, 2, 0, 9);
    end_event();
    return;
}

results_tippi_2_very_happy_reaction(arg0, arg1) {  // 01EA2
    PlayUISound(arg1 + 163);
    Wait(17);
    SetShapePrimitiveTexture(arg0, 2, 0, 2);
    Wait(41);
    SetShapePrimitiveTexture(arg0, 2, 0, 3);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 2, 0, 4);
    Wait(144);
    SetShapePrimitiveTexture(arg0, 2, 0, 1);
    end_event();
    return;
}

results_tippi_2_happy_reaction(arg0, arg1) {  // 01F05
    PlayUISound(arg1 + 164);
    Wait(4);
    SetShapePrimitiveTexture(arg0, 2, 0, 5);
    Wait(47);
    SetShapePrimitiveTexture(arg0, 2, 0, 6);
    Wait(29);
    SetShapePrimitiveTexture(arg0, 2, 0, 1);
    end_event();
    return;
}

results_tippi_2_good_reaction(arg0, arg1) {  // 01F53
    PlayUISound(arg1 + 165);
    SetShapePrimitiveTexture(arg0, 2, 0, 7);
    Wait(32);
    SetShapePrimitiveTexture(arg0, 2, 0, 13);
    Wait(31);
    SetShapePrimitiveTexture(arg0, 2, 0, 1);
    end_event();
    return;
}

results_tippi_2_bad_reaction(arg0, arg1) {  // 01F9A
    PlayUISound(arg1 + 166);
    Wait(2);
    SetShapePrimitiveTexture(arg0, 2, 0, 2);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 2, 0, 8);
    Wait(48);
    SetShapePrimitiveTexture(arg0, 2, 0, 9);
    end_event();
    return;
}

results_sluggy_very_happy_reaction(arg0, arg1) {  // 01FE8
    PlayUISound(arg1 + 84);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 3, 1, 1);
    Wait(16);
    SetShapePrimitiveTexture(arg0, 3, 1, 0);
    Wait(45);
    SetShapePrimitiveTexture(arg0, 3, 1, 1);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 3, 1, 0);
    end_event();
    return;
}

results_sluggy_happy_reaction(arg0, arg1) {  // 0204B
    PlayUISound(arg1 + 85);
    end_event();
    return;
}

results_sluggy_good_reaction(arg0, arg1) {  // 0205A
    PlayUISound(arg1 + 86);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 3, 1, 1);
    Wait(10);
    SetShapePrimitiveTexture(arg0, 3, 1, 0);
    end_event();
    return;
}

results_sluggy_bad_reaction(arg0, arg1) {  // 02093
    PlayUISound(arg1 + 87);
    Wait(19);
    SetShapePrimitiveTexture(arg0, 3, 1, 1);
    Wait(111);
    SetShapePrimitiveTexture(arg0, 3, 1, 0);
    end_event();
    return;
}

results_pappy_very_happy_reaction(arg0, arg1) {  // 020CC
    PlayUISound(arg1 + 154);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(50);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

results_pappy_happy_reaction(arg0, arg1) {  // 02105
    PlayUISound(arg1 + 155);
    Wait(6);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

results_pappy_good_reaction(arg0, arg1) {  // 0213E
    PlayUISound(arg1 + 156);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 3, 0, 8);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 3, 0, 7);
    end_event();
    return;
}

results_pappy_bad_reaction(arg0, arg1) {  // 02177
    PlayUISound(arg1 + 157);
    Wait(25);
    SetActorShapeHidden(arg0, 6, 1);
    Wait(45);
    SetActorShapeHidden(arg0, 6, 0);
    end_event();
    return;
}

results_pepe_pappy_papoo_very_happy_reaction(arg0, arg1) {  // 021AC
    var results_character_part = GetResultsCharacterPart(arg0, 0);
    var results_character_part_2 = GetResultsCharacterPart(arg0, 1);
    var results_character_part_3 = GetResultsCharacterPart(arg0, 2);
    PlayUISound(arg1 + 145);
    Wait(1);
    SetShapePrimitiveTexture(results_character_part, 3, 0, 8);
    SetShapePrimitiveTexture(results_character_part_2, 3, 0, 8);
    SetShapePrimitiveTexture(results_character_part_3, 3, 0, 8);
    Wait(50);
    SetShapePrimitiveTexture(results_character_part, 3, 0, 7);
    SetShapePrimitiveTexture(results_character_part_2, 3, 0, 7);
    SetShapePrimitiveTexture(results_character_part_3, 3, 0, 7);
    end_event();
    return;
}

results_pepe_pappy_papoo_happy_reaction(arg0, arg1) {  // 02247
    var results_character_part = GetResultsCharacterPart(arg0, 0);
    var results_character_part_2 = GetResultsCharacterPart(arg0, 1);
    var results_character_part_3 = GetResultsCharacterPart(arg0, 2);
    PlayUISound(arg1 + 146);
    Wait(6);
    SetShapePrimitiveTexture(results_character_part, 3, 0, 8);
    SetShapePrimitiveTexture(results_character_part_2, 3, 0, 8);
    SetShapePrimitiveTexture(results_character_part_3, 3, 0, 8);
    Wait(40);
    SetShapePrimitiveTexture(results_character_part, 3, 0, 7);
    SetShapePrimitiveTexture(results_character_part_2, 3, 0, 7);
    SetShapePrimitiveTexture(results_character_part_3, 3, 0, 7);
    end_event();
    return;
}

results_pepe_pappy_papoo_good_reaction(arg0, arg1) {  // 022E2
    var results_character_part = GetResultsCharacterPart(arg0, 0);
    var results_character_part_2 = GetResultsCharacterPart(arg0, 1);
    var results_character_part_3 = GetResultsCharacterPart(arg0, 2);
    PlayUISound(arg1 + 147);
    Wait(5);
    SetShapePrimitiveTexture(results_character_part, 3, 0, 8);
    SetShapePrimitiveTexture(results_character_part_2, 3, 0, 8);
    SetShapePrimitiveTexture(results_character_part_3, 3, 0, 8);
    Wait(30);
    SetShapePrimitiveTexture(results_character_part, 3, 0, 7);
    SetShapePrimitiveTexture(results_character_part_2, 3, 0, 7);
    SetShapePrimitiveTexture(results_character_part_3, 3, 0, 7);
    end_event();
    return;
}

results_pepe_pappy_papoo_bad_reaction(arg0, arg1) {  // 0237D
    var results_character_part = GetResultsCharacterPart(arg0, 0);
    var results_character_part_2 = GetResultsCharacterPart(arg0, 1);
    var results_character_part_3 = GetResultsCharacterPart(arg0, 2);
    PlayUISound(arg1 + 148);
    Wait(25);
    SetActorShapeHidden(results_character_part, 6, 1);
    SetActorShapeHidden(results_character_part_2, 6, 1);
    SetActorShapeHidden(results_character_part_3, 6, 1);
    Wait(45);
    SetActorShapeHidden(results_character_part, 6, 0);
    SetActorShapeHidden(results_character_part_2, 6, 0);
    SetActorShapeHidden(results_character_part_3, 6, 0);
    end_event();
    return;
}

results_gumbah_goo_very_happy_reaction(arg0, arg1) {  // 0240C
    PlayUISound(arg1 + 93);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 0, 0, 6);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    Wait(30);
    SetShapePrimitiveTexture(arg0, 0, 0, 6);
    Wait(20);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    Wait(98);
    SetShapePrimitiveTexture(arg0, 0, 0, 0);
    end_event();
    return;
}

results_gumbah_goo_happy_reaction(arg0, arg1) {  // 02484
    PlayUISound(arg1 + 94);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 0, 0, 7);
    Wait(15);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    Wait(155);
    SetShapePrimitiveTexture(arg0, 0, 0, 0);
    end_event();
    return;
}

results_gumbah_goo_good_reaction(arg0, arg1) {  // 024D2
    PlayUISound(arg1 + 95);
    Wait(4);
    SetShapePrimitiveTexture(arg0, 0, 0, 1);
    Wait(45);
    SetShapePrimitiveTexture(arg0, 0, 0, 0);
    end_event();
    return;
}

results_gumbah_goo_bad_reaction(arg0, arg1) {  // 0250B
    PlayUISound(arg1 + 96);
    Wait(1);
    SetShapePrimitiveTexture(arg0, 0, 0, 6);
    Wait(40);
    SetShapePrimitiveTexture(arg0, 0, 0, 5);
    Wait(60);
    SetShapePrimitiveTexture(arg0, 0, 0, 0);
    end_event();
    return;
}

results_king_hippity_hop_very_happy_reaction(arg0, arg1) {  // 02559
    PlayUISound(arg1 + 12);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 3, 0, 2);
    Wait(135);
    SetShapePrimitiveTexture(arg0, 3, 0, 1);
    end_event();
    return;
}

results_king_hippity_hop_happy_reaction(arg0, arg1) {  // 02592
    PlayUISound(arg1 + 13);
    Wait(5);
    SetShapePrimitiveTexture(arg0, 3, 0, 3);
    Wait(151);
    SetShapePrimitiveTexture(arg0, 3, 0, 1);
    end_event();
    return;
}

results_king_hippity_hop_good_reaction(arg0, arg1) {  // 025CB
    PlayUISound(arg1 + 14);
    Wait(24);
    SetShapePrimitiveTexture(arg0, 3, 0, 4);
    Wait(111);
    SetShapePrimitiveTexture(arg0, 3, 0, 1);
    end_event();
    return;
}

results_king_hippity_hop_bad_reaction(arg0, arg1) {  // 02604
    PlayUISound(arg1 + 15);
    Wait(9);
    SetShapePrimitiveTexture(arg0, 3, 0, 5);
    Wait(474);
    SetShapePrimitiveTexture(arg0, 3, 0, 1);
    end_event();
    return;
}

results_captain_oinka_very_happy_reaction(arg0, arg1) {  // 0263D
    PlayUISound(arg1 + 4);
    Wait(6);
    SetShapePrimitiveTexture(arg0, 0, 0, 3);
    Wait(59);
    SetShapePrimitiveTexture(arg0, 0, 0, 4);
    Wait(80);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    end_event();
    return;
}

results_captain_oinka_happy_reaction(arg0, arg1) {  // 0268B
    PlayUISound(arg1 + 5);
    Wait(12);
    SetShapePrimitiveTexture(arg0, 0, 0, 4);
    Wait(145);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    end_event();
    return;
}

results_captain_oinka_good_reaction(arg0, arg1) {  // 026C4
    PlayUISound(arg1 + 6);
    Wait(11);
    SetShapePrimitiveTexture(arg0, 0, 0, 4);
    Wait(168);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    end_event();
    return;
}

results_captain_oinka_bad_reaction(arg0, arg1) {  // 026FD
    PlayUISound(arg1 + 7);
    Wait(6);
    SetShapePrimitiveTexture(arg0, 0, 0, 3);
    Wait(157);
    SetShapePrimitiveTexture(arg0, 0, 0, 6);
    Wait(162);
    SetShapePrimitiveTexture(arg0, 0, 0, 2);
    end_event();
    return;
}

wait_for_message_and_confirm(arg0) {  // 0274B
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
  02796  0x0016  OpJumpRelative -> L027B6
*/

sub_027BC(arg0, arg1) {
    SetModelPendingAnim(arg0, arg1);
    while (GetActorAnimIndex(arg0) != arg1) {
        Wait(1);
    }
    SetModelPendingAnim(arg0, AWARD_SLUGGY_ANIM_STAND_N);
    while (GetActorAnimIndex(arg0) != AWARD_SLUGGY_ANIM_STAND_N) {
        Wait(1);
    }
    return;
}

event_0(arg0, arg1) {
    var animation_node, results_character_part_2, local_6, results_character_part_3, local_8, local_9, local_10, results_value, model_kind, model_kind_2, language;
    BeginBlockingEvent();
    if (CheckMusicEnabled()) {
        AmbientSoundChannelIfEnabled(9);
    }
    SetCameraFov(35.0f);
    SetCameraEye(0, 1.2f, -16.5f);
    var results_character_part = GetResultsCharacterPart(0, 0);
    SwitchAnimAndLoop(results_character_part, AWARD_SLUGGY_ANIM_STAND_N);
    var local_3 = 1;
    var results_character_part_4 = 0;
    do {
        results_character_part_4 = GetResultsCharacterPart(0 + local_3, 0);
        if (results_character_part_4 != 0) {
            model_kind = GetModelKind(results_character_part_4);
            if (model_kind == CHARACTER_PAPPY || model_kind == CHARACTER_PEPE_PAPPY_PAPOO) {
                SetActorShapeHidden(results_character_part_4, 6, 0);
            }
            if (model_kind == CHARACTER_SLUGGY && GetResultsValue(0) >= 3) {
                SetActorShapeHidden(results_character_part_4, 6, 1);
            }
            if (model_kind == CHARACTER_CAPTAIN_OINKA) {
                SetShapePrimitiveTexture(results_character_part_4, 0, 0, 2);
            }
        }
        local_3 += 1;
    } while (local_3 < 3);
    local_3 = 0;
    if (GetResultsValue(0) >= 3) {
        SetActorFlags(results_character_part, ACTOR_FLAG_HIDDEN);
    }
    while (!IsFadeDone()) {
        Wait(1);
    }
    if (GetResultsValue(0) == 1) {
        animation_node = AllocAnimationNode(results_character_part, 6, 0);
        PlayUISoundAndShowLocalizedMessage(23, 45, 46, 47, 48, 49);
        Wait(90);
        SetResultsPhase(3);
        PlayUISoundAndShowLocalizedMessage(24, 50, 51, 52, 53, 54);
        while (!GetResultsValue(1)) {
            Wait(1);
        }
        SwitchAnimAndLoop(results_character_part, AWARD_SLUGGY_ANIM_WIN_RIGHT_IN);
        SetModelPendingAnim(results_character_part, AWARD_SLUGGY_ANIM_WIN_RIGHT);
        PlayUISoundAndShowLocalizedMessage(25, 55, 56, 57, 58, 59);
        Wait(30);
        sub_027BC(results_character_part, AWARD_SLUGGY_ANIM_WIN_RIGHT_OUT);
        Wait(30);
        PlayUISoundAndShowLocalizedMessage(39, 60, 61, 62, 63, 64);
        Wait(60);
        SetScreenFadeOverlayColors(2, 0, 255, 1.0f);
        while (!IsFadeDone()) {
            Wait(1);
        }
    } else if (GetResultsValue(6) == 4 || GetResultsValue(6) == 5) {
        animation_node = AllocAnimationNode(results_character_part, 6, 0);
        PlayUISoundAndShowLocalizedMessage(23, 65, 46, 47, 48, 49);
        Wait(90);
        local_3 = GetResultsValue(3);
        if (local_3 < 0) {
            SwitchAnimAndLoop(results_character_part, AWARD_SLUGGY_ANIM_DRAW_IN);
            SetModelPendingAnim(results_character_part, AWARD_SLUGGY_ANIM_DRAW);
            PlayUISoundAndShowLocalizedMessage(32, 66, 67, 68, 69, 70);
            Wait(120);
            sub_027BC(results_character_part, AWARD_SLUGGY_ANIM_DRAW_OUT);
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
                SwitchAnimAndLoop(results_character_part, AWARD_SLUGGY_ANIM_WIN_RIGHT_IN);
                SetModelPendingAnim(results_character_part, AWARD_SLUGGY_ANIM_WIN_RIGHT);
            } else {
                SwitchAnimAndLoop(results_character_part, AWARD_SLUGGY_ANIM_WIN_LEFT_IN);
                SetModelPendingAnim(results_character_part, AWARD_SLUGGY_ANIM_WIN_LEFT);
            }
            results_character_part_3 = GetResultsCharacterPart(local_3 + 1, 0);
            model_kind = GetModelKind(results_character_part_3);
            local_8 = 0;
            switch (model_kind) {
            case CHARACTER_SCOOTER:
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_VERY_HAPPY);
                StartScript(results_scooter_very_happy_reaction, results_character_part_3, local_8);
                break;
            case CHARACTER_PICWICK:
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_VERY_HAPPY);
                StartScript(results_picwick_very_happy_reaction, results_character_part_3, local_8);
                break;
            case CHARACTER_SLUGGY:
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_HAPPY);
                StartScript(results_sluggy_happy_reaction, results_character_part_3, local_8);
                break;
            case CHARACTER_PAN_PAN_1:
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_VERY_HAPPY);
                StartScript(results_pan_pan_1_very_happy_reaction, results_character_part_3, local_8);
                break;
            case CHARACTER_PAN_PAN_2:
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_VERY_HAPPY);
                StartScript(results_pan_pan_2_very_happy_reaction, results_character_part_3, local_8);
                break;
            case CHARACTER_LUNK_1:
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_VERY_HAPPY);
                StartScript(results_lunk_1_very_happy_reaction, results_character_part_3, local_8);
                break;
            case CHARACTER_LUNK_2:
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_VERY_HAPPY);
                StartScript(results_lunk_2_very_happy_reaction, results_character_part_3, local_8);
                break;
            case CHARACTER_TIPPI_1:
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_VERY_HAPPY);
                StartScript(results_tippi_1_very_happy_reaction, results_character_part_3, local_8);
                break;
            case CHARACTER_TIPPI_2:
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_VERY_HAPPY);
                StartScript(results_tippi_2_very_happy_reaction, results_character_part_3, local_8);
                break;
            case CHARACTER_PAPPY:
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_VERY_HAPPY);
                StartScript(results_pappy_very_happy_reaction, results_character_part_3, local_8);
                break;
            case CHARACTER_PEPE_PAPPY_PAPOO:
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_VERY_HAPPY);
                StartScript(results_pepe_pappy_papoo_very_happy_reaction, local_3 + 1, local_8);
                break;
            case CHARACTER_KOSMO_1:
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_VERY_HAPPY);
                StartSfx(local_8 + 126, 100);
                break;
            case CHARACTER_KOSMO_2:
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_VERY_HAPPY);
                StartSfx(local_8 + 126, 100);
                break;
            case CHARACTER_SPARKY_WHOOSH_1:
                PlayUISound(local_8 + 104);
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_VERY_HAPPY);
                break;
            case CHARACTER_SPARKY_WHOOSH_2:
                PlayUISound(local_8 + 104);
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_VERY_HAPPY);
                break;
            case CHARACTER_WADDLELOT_1:
                PlayUISound(local_8 + 116);
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_HAPPY);
                break;
            case CHARACTER_WADDLELOT_2:
                PlayUISound(local_8 + 116);
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_HAPPY);
                break;
            case CHARACTER_GUMBAH_GOO:
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_HAPPY);
                StartScript(results_gumbah_goo_happy_reaction, results_character_part_3, local_8);
                break;
            case CHARACTER_KING_HIPPITY_HOP:
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_HAPPY);
                StartScript(results_king_hippity_hop_happy_reaction, results_character_part_3, local_8);
                break;
            case CHARACTER_CAPTAIN_OINKA:
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_HAPPY);
                StartScript(results_captain_oinka_happy_reaction, results_character_part_3, local_8);
                break;
            }
            SetModelPendingAnim(results_character_part_3, AWARD_ANIM_STAND);
            Wait(30);
            local_10 = GetResultsCharacterPart((local_3 == 0) + 1, 0);
            model_kind_2 = GetModelKind(local_10);
            if (local_3 == 0) {
                local_8 = 1;
            } else {
                local_8 = 0;
            }
            local_8 = 0;
            switch (model_kind_2) {
            case CHARACTER_SCOOTER:
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                StartScript(results_scooter_bad_reaction, local_10, local_8);
                SetModelPendingAnim(local_10, AWARD_ANIM_STAND);
                break;
            case CHARACTER_PICWICK:
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                StartScript(results_picwick_bad_reaction, local_10, local_8);
                SetModelPendingAnim(local_10, AWARD_ANIM_STAND);
                break;
            case CHARACTER_SLUGGY:
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                StartScript(results_sluggy_bad_reaction, local_10, local_8);
                SetModelPendingAnim(local_10, AWARD_ANIM_STAND);
                break;
            case CHARACTER_PAN_PAN_1:
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                StartScript(results_pan_pan_1_bad_reaction, local_10, local_8);
                SetModelPendingAnim(local_10, AWARD_ANIM_BAD_LOOP);
                break;
            case CHARACTER_PAN_PAN_2:
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                StartScript(results_pan_pan_2_bad_reaction, local_10, local_8);
                SetModelPendingAnim(local_10, AWARD_ANIM_BAD_LOOP);
                break;
            case CHARACTER_LUNK_1:
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                StartScript(results_lunk_1_bad_reaction, local_10, local_8);
                SetModelPendingAnim(local_10, AWARD_ANIM_STAND);
                break;
            case CHARACTER_LUNK_2:
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                StartScript(results_lunk_2_bad_reaction, local_10, local_8);
                SetModelPendingAnim(local_10, AWARD_ANIM_STAND);
                break;
            case CHARACTER_TIPPI_1:
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                StartScript(results_tippi_1_bad_reaction, local_10, local_8);
                SetModelPendingAnim(local_10, AWARD_ANIM_BAD_LOOP);
                break;
            case CHARACTER_TIPPI_2:
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                StartScript(results_tippi_2_bad_reaction, local_10, local_8);
                SetModelPendingAnim(local_10, AWARD_ANIM_BAD_LOOP);
                break;
            case CHARACTER_PAPPY:
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                StartScript(results_pappy_bad_reaction, local_10, local_8);
                SetModelPendingAnim(local_10, AWARD_ANIM_STAND);
                break;
            case CHARACTER_PEPE_PAPPY_PAPOO:
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                StartScript(results_pepe_pappy_papoo_bad_reaction, (local_3 == 0) + 1, local_8);
                SetModelPendingAnim(local_10, AWARD_ANIM_STAND);
                break;
            case CHARACTER_KOSMO_1:
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                StartSfx(local_8 + 129, 100);
                SetModelPendingAnim(local_10, AWARD_ANIM_BAD_LOOP);
                break;
            case CHARACTER_KOSMO_2:
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                StartSfx(local_8 + 129, 100);
                SetModelPendingAnim(local_10, AWARD_ANIM_BAD_LOOP);
                break;
            case CHARACTER_SPARKY_WHOOSH_1:
                PlayUISound(local_8 + 107);
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                SetModelPendingAnim(local_10, AWARD_ANIM_BAD_LOOP);
                break;
            case CHARACTER_SPARKY_WHOOSH_2:
                PlayUISound(local_8 + 107);
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                SetModelPendingAnim(local_10, AWARD_ANIM_BAD_LOOP);
                break;
            case CHARACTER_WADDLELOT_1:
                PlayUISound(local_8 + 117);
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                SetModelPendingAnim(local_10, AWARD_ANIM_BAD_LOOP);
                break;
            case CHARACTER_WADDLELOT_2:
                PlayUISound(local_8 + 117);
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                SetModelPendingAnim(local_10, AWARD_ANIM_BAD_LOOP);
                break;
            case CHARACTER_GUMBAH_GOO:
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                StartScript(results_gumbah_goo_bad_reaction, local_10, local_8);
                SetModelPendingAnim(local_10, AWARD_ANIM_STAND);
                break;
            case CHARACTER_KING_HIPPITY_HOP:
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                StartScript(results_king_hippity_hop_bad_reaction, local_10, local_8);
                SetModelPendingAnim(local_10, AWARD_ANIM_BAD_LOOP);
                break;
            case CHARACTER_CAPTAIN_OINKA:
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                StartScript(results_captain_oinka_bad_reaction, local_10, local_8);
                SetModelPendingAnim(local_10, AWARD_ANIM_STAND);
                break;
            }
            Wait(120);
            if (local_3 == 0) {
                sub_027BC(results_character_part, AWARD_SLUGGY_ANIM_WIN_RIGHT_OUT);
            } else {
                sub_027BC(results_character_part, AWARD_SLUGGY_ANIM_WIN_LEFT_OUT);
            }
        }
        SetAmbientSoundChannelVolume(127, 1000);
        PlayUISound(39);
        Wait(60);
        SetScreenFadeOverlayColors(2, 0, 255, 1.0f);
        while (!IsFadeDone()) {
            Wait(1);
        }
    } else if (GetResultsValue(0) > 1) {
        animation_node = AllocAnimationNode(results_character_part, 6, 0);
        PlayUISoundAndShowLocalizedMessage(23, 81, 46, 47, 48, 49);
        Wait(90);
        SetResultsPhase(3);
        PlayUISoundAndShowLocalizedMessage(24, 50, 51, 82, 83, 54);
        while (!GetResultsValue(1)) {
            Wait(1);
        }
        SwitchAnimAndLoop(results_character_part, AWARD_SLUGGY_ANIM_WIN_RIGHT_IN);
        SetModelPendingAnim(results_character_part, AWARD_SLUGGY_ANIM_WIN_RIGHT);
        PlayUISoundAndShowLocalizedMessage(25, 84, 56, 57, 58, 59);
        Wait(30);
        sub_027BC(results_character_part, AWARD_SLUGGY_ANIM_WIN_RIGHT_OUT);
        Wait(30);
        PlayUISoundAndShowLocalizedMessage(26, 85, 86, 87, 88, 89);
        results_character_part_2 = GetResultsCharacterPart(6, 0);
        SwitchAnimAndHold(results_character_part_2, 0);
        ClearActorFlags(results_character_part_2, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        Wait(15);
        PlayUISound(16);
        while (!(GetModelFlags(results_character_part_2) & MODEL_ANIM_DONE)) {
            Wait(1);
        }
        local_3 = GetResultsValue(2);
        local_6 = local_3 >> 16;
        local_3 &= 65535;
        PlayUISoundAndShowLocalizedMessage(27, 90, 91, 92, 93, 94);
        CreateResultsWidget(224, 80, 30, 2);
        StartTurnAnimationByAxisAngle(animation_node, 0.5f, 1, -45.0f);
        SwitchAnimAndLoop(results_character_part, AWARD_SLUGGY_ANIM_WIN_RIGHT_IN);
        SetModelPendingAnim(results_character_part, AWARD_SLUGGY_ANIM_WIN_RIGHT);
        SetResultsWidgetText(1, 0, GetScriptResourceEntry(TABLE_1, local_3 + GetLanguage() * 5));
        Wait(60);
        StartTurnAnimationByAxisAngle(animation_node, 0.5f, 1, 45.0f);
        sub_027BC(results_character_part, AWARD_SLUGGY_ANIM_WIN_RIGHT_OUT);
        PlayUISoundAndShowLocalizedMessage(28, 95, 96, 97, 98, 99);
        Wait(60);
        PlayUISoundAndShowLocalizedMessage(29, 100, 101, 102, 103, 104);
        StartTurnAnimationByAxisAngle(animation_node, 0.5f, 1, 45.0f);
        SwitchAnimAndLoop(results_character_part, AWARD_SLUGGY_ANIM_WIN_LEFT_IN);
        SetModelPendingAnim(results_character_part, AWARD_SLUGGY_ANIM_WIN_LEFT);
        language = GetLanguage();
        switch (language) {
        case 1:
            SetResultsWidgetText(3, 1, GetScriptResourceEntry(TABLE_31, local_3));
            break;
        case 2:
            SetResultsWidgetText(3, 1, GetScriptResourceEntry(TABLE_36, local_3));
            break;
        case 4:
            SetResultsWidgetText(3, 1, GetScriptResourceEntry(TABLE_38, local_3));
            break;
        case 5:
            SetResultsWidgetText(3, 1, GetScriptResourceEntry(TABLE_39, local_3));
            break;
        case 3:
            SetResultsWidgetText(3, 1, GetScriptResourceEntry(TABLE_37, local_3));
            break;
        }
        Wait(60);
        StartTurnAnimationByAxisAngle(animation_node, 0.5f, 1, -45.0f);
        sub_027BC(results_character_part, AWARD_SLUGGY_ANIM_WIN_LEFT_OUT);
        PlayUISoundAndShowLocalizedMessage(30, 105, 106, 107, 108, 109);
        Wait(60);
        SetActorFlags(results_character_part_2, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
        FreeResultsWidget();
        SetResultsPhase(4);
        if (local_6 == 0) {
            SwitchAnimAndLoop(results_character_part, AWARD_SLUGGY_ANIM_WIN_RIGHT_IN);
            SetModelPendingAnim(results_character_part, AWARD_SLUGGY_ANIM_WIN_RIGHT);
        } else {
            SwitchAnimAndLoop(results_character_part, AWARD_SLUGGY_ANIM_WIN_LEFT_IN);
            SetModelPendingAnim(results_character_part, AWARD_SLUGGY_ANIM_WIN_LEFT);
        }
        PlayUISoundAndShowLocalizedMessage(31, 110, 111, 112, 113, 114);
        Wait(10);
        results_character_part_3 = GetResultsCharacterPart(local_6 + 1, 0);
        SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_HAPPY);
        SetModelPendingAnim(results_character_part_3, AWARD_ANIM_STAND);
        model_kind = GetModelKind(results_character_part_3);
        local_8 = 0;
        switch (model_kind) {
        case CHARACTER_SCOOTER:
            StartScript(results_scooter_happy_reaction, results_character_part_3, local_8);
            break;
        case CHARACTER_PICWICK:
            StartScript(results_picwick_happy_reaction, results_character_part_3, local_8);
            break;
        case CHARACTER_SLUGGY:
            StartScript(results_sluggy_happy_reaction, results_character_part_3, local_8);
            break;
        case CHARACTER_PAN_PAN_1:
            StartScript(results_pan_pan_1_happy_reaction, results_character_part_3, local_8);
            break;
        case CHARACTER_PAN_PAN_2:
            StartScript(results_pan_pan_2_happy_reaction, results_character_part_3, local_8);
            break;
        case CHARACTER_LUNK_1:
            StartScript(results_lunk_1_happy_reaction, results_character_part_3, local_8);
            break;
        case CHARACTER_LUNK_2:
            StartScript(results_lunk_2_happy_reaction, results_character_part_3, local_8);
            break;
        case CHARACTER_TIPPI_1:
            StartScript(results_tippi_1_happy_reaction, results_character_part_3, local_8);
            break;
        case CHARACTER_TIPPI_2:
            StartScript(results_tippi_2_happy_reaction, results_character_part_3, local_8);
            break;
        case CHARACTER_PAPPY:
            StartScript(results_pappy_happy_reaction, results_character_part_3, local_8);
            break;
        case CHARACTER_PEPE_PAPPY_PAPOO:
            StartScript(results_pepe_pappy_papoo_happy_reaction, local_6 + 1, local_8);
            break;
        case CHARACTER_KOSMO_1:
            StartSfx(local_8 + 127, 100);
            break;
        case CHARACTER_KOSMO_2:
            StartSfx(local_8 + 127, 100);
            break;
        case CHARACTER_SPARKY_WHOOSH_1:
            PlayUISound(local_8 + 105);
            break;
        case CHARACTER_SPARKY_WHOOSH_2:
            PlayUISound(local_8 + 105);
            break;
        case CHARACTER_WADDLELOT_1:
            PlayUISound(local_8 + 116);
            break;
        case CHARACTER_WADDLELOT_2:
            PlayUISound(local_8 + 116);
            break;
        case CHARACTER_GUMBAH_GOO:
            StartScript(results_gumbah_goo_happy_reaction, results_character_part_3, local_8);
            break;
        case CHARACTER_KING_HIPPITY_HOP:
            StartScript(results_king_hippity_hop_happy_reaction, results_character_part_3, local_8);
            break;
        case CHARACTER_CAPTAIN_OINKA:
            StartScript(results_captain_oinka_happy_reaction, results_character_part_3, local_8);
            break;
        }
        Wait(10);
        PlayUISound(62);
        Wait(50);
        if (local_6 == 0) {
            sub_027BC(results_character_part, AWARD_SLUGGY_ANIM_WIN_RIGHT_OUT);
        } else {
            sub_027BC(results_character_part, AWARD_SLUGGY_ANIM_WIN_LEFT_OUT);
        }
        local_3 = GetResultsValue(3);
        if (local_3 < 0) {
            SwitchAnimAndLoop(results_character_part, AWARD_SLUGGY_ANIM_DRAW_IN);
            SetModelPendingAnim(results_character_part, AWARD_SLUGGY_ANIM_DRAW);
            PlayUISoundAndShowLocalizedMessage(32, 66, 67, 68, 69, 70);
            Wait(120);
            sub_027BC(results_character_part, AWARD_SLUGGY_ANIM_DRAW_OUT);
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
                SwitchAnimAndLoop(results_character_part, AWARD_SLUGGY_ANIM_WIN_RIGHT_IN);
                SetModelPendingAnim(results_character_part, AWARD_SLUGGY_ANIM_WIN_RIGHT);
            } else {
                SwitchAnimAndLoop(results_character_part, AWARD_SLUGGY_ANIM_WIN_LEFT_IN);
                SetModelPendingAnim(results_character_part, AWARD_SLUGGY_ANIM_WIN_LEFT);
            }
            results_character_part_3 = GetResultsCharacterPart(g[0], 0);
            model_kind = GetModelKind(results_character_part_3);
            local_8 = 0;
            switch (model_kind) {
            case CHARACTER_SCOOTER:
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_VERY_HAPPY);
                StartScript(results_scooter_very_happy_reaction, results_character_part_3, local_8);
                break;
            case CHARACTER_PICWICK:
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_VERY_HAPPY);
                StartScript(results_picwick_very_happy_reaction, results_character_part_3, local_8);
                break;
            case CHARACTER_SLUGGY:
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_HAPPY);
                StartScript(results_sluggy_happy_reaction, results_character_part_3, local_8);
                break;
            case CHARACTER_PAN_PAN_1:
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_VERY_HAPPY);
                StartScript(results_pan_pan_1_very_happy_reaction, results_character_part_3, local_8);
                break;
            case CHARACTER_PAN_PAN_2:
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_VERY_HAPPY);
                StartScript(results_pan_pan_2_very_happy_reaction, results_character_part_3, local_8);
                break;
            case CHARACTER_LUNK_1:
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_VERY_HAPPY);
                StartScript(results_lunk_1_very_happy_reaction, results_character_part_3, local_8);
                break;
            case CHARACTER_LUNK_2:
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_VERY_HAPPY);
                StartScript(results_lunk_2_very_happy_reaction, results_character_part_3, local_8);
                break;
            case CHARACTER_TIPPI_1:
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_VERY_HAPPY);
                StartScript(results_tippi_1_very_happy_reaction, results_character_part_3, local_8);
                break;
            case CHARACTER_TIPPI_2:
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_VERY_HAPPY);
                StartScript(results_tippi_2_very_happy_reaction, results_character_part_3, local_8);
                break;
            case CHARACTER_PAPPY:
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_VERY_HAPPY);
                StartScript(results_pappy_very_happy_reaction, results_character_part_3, local_8);
                break;
            case CHARACTER_PEPE_PAPPY_PAPOO:
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_VERY_HAPPY);
                StartScript(results_pepe_pappy_papoo_very_happy_reaction, local_3 + 1, local_8);
                break;
            case CHARACTER_KOSMO_1:
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_VERY_HAPPY);
                StartSfx(local_8 + 126, 100);
                break;
            case CHARACTER_KOSMO_2:
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_VERY_HAPPY);
                StartSfx(local_8 + 126, 100);
                break;
            case CHARACTER_SPARKY_WHOOSH_1:
                PlayUISound(local_8 + 104);
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_VERY_HAPPY);
                break;
            case CHARACTER_SPARKY_WHOOSH_2:
                PlayUISound(local_8 + 104);
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_VERY_HAPPY);
                break;
            case CHARACTER_WADDLELOT_1:
                PlayUISound(local_8 + 116);
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_HAPPY);
                break;
            case CHARACTER_WADDLELOT_2:
                PlayUISound(local_8 + 116);
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_HAPPY);
                break;
            case CHARACTER_GUMBAH_GOO:
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_HAPPY);
                StartScript(results_gumbah_goo_happy_reaction, results_character_part_3, local_8);
                break;
            case CHARACTER_KING_HIPPITY_HOP:
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_HAPPY);
                StartScript(results_king_hippity_hop_happy_reaction, results_character_part_3, local_8);
                break;
            case CHARACTER_CAPTAIN_OINKA:
                SwitchAnimAndLoop(results_character_part_3, AWARD_ANIM_HAPPY);
                StartScript(results_captain_oinka_happy_reaction, results_character_part_3, local_8);
                break;
            }
            SetModelPendingAnim(results_character_part_3, AWARD_ANIM_STAND);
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
            model_kind_2 = GetModelKind(local_10);
            switch (model_kind_2) {
            case CHARACTER_SCOOTER:
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                StartScript(results_scooter_bad_reaction, local_10, local_8);
                SetModelPendingAnim(local_10, AWARD_ANIM_STAND);
                break;
            case CHARACTER_PICWICK:
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                StartScript(results_picwick_bad_reaction, local_10, local_8);
                SetModelPendingAnim(local_10, AWARD_ANIM_STAND);
                break;
            case CHARACTER_SLUGGY:
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                StartScript(results_sluggy_bad_reaction, local_10, local_8);
                SetModelPendingAnim(local_10, AWARD_ANIM_STAND);
                break;
            case CHARACTER_PAN_PAN_1:
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                StartScript(results_pan_pan_1_bad_reaction, local_10, local_8);
                SetModelPendingAnim(local_10, 5);
                break;
            case CHARACTER_PAN_PAN_2:
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                StartScript(results_pan_pan_2_bad_reaction, local_10, local_8);
                SetModelPendingAnim(local_10, 5);
                break;
            case CHARACTER_LUNK_1:
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                StartScript(results_lunk_1_bad_reaction, local_10, local_8);
                SetModelPendingAnim(local_10, AWARD_ANIM_STAND);
                break;
            case CHARACTER_LUNK_2:
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                StartScript(results_lunk_2_bad_reaction, local_10, local_8);
                SetModelPendingAnim(local_10, AWARD_ANIM_STAND);
                break;
            case CHARACTER_TIPPI_1:
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                StartScript(results_tippi_1_bad_reaction, local_10, local_8);
                SetModelPendingAnim(local_10, 5);
                break;
            case CHARACTER_TIPPI_2:
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                StartScript(results_tippi_2_bad_reaction, local_10, local_8);
                SetModelPendingAnim(local_10, 5);
                break;
            case CHARACTER_PAPPY:
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                StartScript(results_pappy_bad_reaction, local_10, local_8);
                SetModelPendingAnim(local_10, AWARD_ANIM_STAND);
                break;
            case CHARACTER_PEPE_PAPPY_PAPOO:
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                StartScript(results_pepe_pappy_papoo_bad_reaction, (local_3 == 0) + 1, local_8);
                SetModelPendingAnim(local_10, AWARD_ANIM_STAND);
                break;
            case CHARACTER_KOSMO_1:
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                StartSfx(local_8 + 129, 100);
                SetModelPendingAnim(local_10, 5);
                break;
            case CHARACTER_KOSMO_2:
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                StartSfx(local_8 + 129, 100);
                SetModelPendingAnim(local_10, 5);
                break;
            case CHARACTER_SPARKY_WHOOSH_1:
                PlayUISound(local_8 + 107);
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                SetModelPendingAnim(local_10, 5);
                break;
            case CHARACTER_SPARKY_WHOOSH_2:
                PlayUISound(local_8 + 107);
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                SetModelPendingAnim(local_10, 5);
                break;
            case CHARACTER_WADDLELOT_1:
                PlayUISound(local_8 + 117);
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                SetModelPendingAnim(local_10, 5);
                break;
            case CHARACTER_WADDLELOT_2:
                PlayUISound(local_8 + 117);
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                SetModelPendingAnim(local_10, 5);
                break;
            case CHARACTER_GUMBAH_GOO:
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                StartScript(results_gumbah_goo_bad_reaction, local_10, local_8);
                SetModelPendingAnim(local_10, AWARD_ANIM_STAND);
                break;
            case CHARACTER_KING_HIPPITY_HOP:
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                StartScript(results_king_hippity_hop_bad_reaction, local_10, local_8);
                SetModelPendingAnim(local_10, 5);
                break;
            case CHARACTER_CAPTAIN_OINKA:
                SwitchAnimAndLoop(local_10, AWARD_ANIM_BAD);
                StartScript(results_captain_oinka_bad_reaction, local_10, local_8);
                SetModelPendingAnim(local_10, AWARD_ANIM_STAND);
                break;
            }
            Wait(120);
            if (local_3 == 0) {
                sub_027BC(results_character_part, AWARD_SLUGGY_ANIM_WIN_RIGHT_OUT);
            } else {
                sub_027BC(results_character_part, AWARD_SLUGGY_ANIM_WIN_LEFT_OUT);
            }
            AssignResultsPlaceBanners(0);
        }
        SetAmbientSoundChannelVolume(127, 1000);
        results_value = GetResultsValue(4);
        if (results_value) {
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
            SwitchAnimAndLoop(results_character_part, AWARD_SLUGGY_ANIM_DRAW_IN);
            SetModelPendingAnim(results_character_part, AWARD_SLUGGY_ANIM_DRAW);
            Wait(60);
            sub_027BC(results_character_part, AWARD_SLUGGY_ANIM_DRAW_OUT);
            if (local_3 < 0) {
                PlayUISoundAndShowLocalizedMessage(38, 130, 131, 132, 133, 134);
            } else {
                PlayUISoundAndShowLocalizedMessage(39, 135, 61, 136, 63, 64);
            }
            Wait(60);
            SetScreenFadeOverlayColors(2, 0, 255, 1.0f);
            while (!IsFadeDone()) {
                Wait(1);
            }
            if (results_value == 1 && local_9 == 1) {
                local_10 = GetModelKind(local_10);
                GrowFrogs();
                switch (local_10) {
                case CHARACTER_SCOOTER:
                    break;
                case CHARACTER_LUNK_1:
                    UnlockBottleCap(12);
                    if (!(GetUnlockMask() & 1 << 6)) {
                        sub_03FEF();
                    }
                    break;
                case CHARACTER_PEPE_PAPPY_PAPOO:
                    UnlockBottleCap(15);
                    if (!(GetUnlockMask() & 1 << 9)) {
                        ApplyUnlockMask(UNLOCK_MASK_OFFER_LAVATRON_PEPE_PAPPY_PAPOO);
                        sub_04281();
                    }
                    break;
                case CHARACTER_SPARKY_WHOOSH_2:
                    UnlockBottleCap(11);
                    if (!(GetUnlockMask() & 1 << 12)) {
                        ApplyUnlockMask(UNLOCK_MASK_OFFER_HINTS_AND_CLUES);
                        sub_04567();
                    }
                    break;
                case CHARACTER_PAN_PAN_2:
                    if (!(GetUnlockMask() & 1 << 16)) {
                        sub_0481B();
                    }
                    break;
                case CHARACTER_KOSMO_2:
                    sub_04AE9();
                    break;
                }
            }
        } else {
            PlayUISound(39);
            Wait(60);
            SetScreenFadeOverlayColors(2, 0, 255, 1.0f);
            while (!IsFadeDone()) {
                Wait(1);
            }
        }
    } else {
        Wait(30);
    }
    SetResultsPhase(2);
    end;
}

sub_03FEF() {
    var local_2, results_value;
    if (CheckMusicEnabled()) {
        AmbientSoundChannelIfEnabled(11);
    }
    SetResultsPhase(6);
    PlayStreamTrackAndShowMessage(0, 0);
    var local_5 = GetResultsValue(3);
    PreloadMusicTrack(60);
    Wait(10);
    var results_character_part = GetResultsCharacterPart(local_5 + 1, 0);
    SetActorPos(results_character_part, 0, 0, 0);
    OrActorExtraDataFlagBits(results_character_part, 0x4000000);
    var results_character_part_2 = GetResultsCharacterPart(!local_5 + 1, 0);
    SetActorPos(results_character_part_2, 0, 0, 0);
    OrActorExtraDataFlagBits(results_character_part_2, 0x4000000);
    local_5 = GetResultsCharacterPart(5, 0);
    ClearActorFlags(local_5, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetCameraMode(0);
    SetCameraEye(-5.4072f, 0.9905f, -14.514f);
    SetCameraAxisAngle(0, 0, 0, 0);
    SetCameraFov(15.5f);
    SwitchAnimAndLoop(results_character_part, ANIM_INDEX_SECOND_SKELETON | 0);
    SetModelPendingAnim(results_character_part, ANIM_INDEX_SECOND_SKELETON | 1);
    StartScript(scooter_blink_loop, results_character_part, 0);
    SwitchAnimAndLoop(results_character_part_2, ANIM_INDEX_SECOND_SKELETON | 0);
    SetModelPendingAnim(results_character_part_2, ANIM_INDEX_SECOND_SKELETON | 1);
    SwitchAnimAndLoop(local_5, 0);
    SetModelPendingAnim(local_5, 1);
    StartWipeFade(1);
    Wait(30);
    PlayStreamTrackAndShowLocalizedMessage(60, 137, 138, 139, 140, 141);
    Wait(180);
    PlayStreamTrackAndShowLocalizedMessage(0, 142, 143, 144, 145, 146);
L0414E:
    SetResultsPhaseStep(2);
    Wait(1);
    do {
        Wait(1);
        results_value = GetResultsValue(5);
    } while (results_value + 2 == 0);
    if (results_value == 0) {
        if (TrySpendResultsMoney(3000)) {
            SwitchAnimAndHold(results_character_part, ANIM_INDEX_SECOND_SKELETON | 2);
            SwitchAnimAndHold(results_character_part_2, ANIM_INDEX_SECOND_SKELETON | 2);
            SwitchAnimAndHold(local_5, 2);
            PlayUISoundAndShowLocalizedMessage(40, 147, 148, 149, 150, 151);
            Wait(73);
            PlayUISoundAndShowLocalizedMessage(49, 152, 153, 154, 155, 156);
            GiveFrogEgg(5);
            ApplyUnlockMask(UNLOCK_MASK_EGG_LIL_LUNK);
            SetResultsPhase(7);
            Wait(120);
            return 1;
        }
        PlayStreamTrackAndShowLocalizedMessage(0, 157, 158, 159, 160, 161);
    } else if (results_value == 1) {
        PlayUISoundAndShowLocalizedMessage(41, 162, 163, 164, 165, 166);
        SwitchAnimAndHold(results_character_part, ANIM_INDEX_SECOND_SKELETON | 3);
        SwitchAnimAndHold(results_character_part_2, ANIM_INDEX_SECOND_SKELETON | 3);
        SwitchAnimAndHold(local_5, 3);
        Wait(73);
        PlayUISoundAndShowLocalizedMessage(48, 167, 168, 169, 170, 171);
        Wait(30);
    } else {
        goto L0414E;
    }
    Wait(120);
    local_2 = 0;
    return local_2;
}

/* unreachable:
  041FA  0x0016  OpJumpRelative -> L0420E
*/

sub_04281() {
    var local_2, results_value;
    if (CheckMusicEnabled()) {
        AmbientSoundChannelIfEnabled(11);
    }
    SetResultsPhase(6);
    PlayStreamTrackAndShowMessage(0, 0);
    var local_5 = GetResultsValue(3);
    var results_character_part = GetResultsCharacterPart(local_5 + 1, 0);
    SetActorPos(results_character_part, 0, 0, 0);
    OrActorExtraDataFlagBits(results_character_part, 0x4000000);
    var results_character_part_2 = GetResultsCharacterPart(!local_5 + 1, 0);
    SetActorPos(results_character_part_2, 0, 0, 0);
    OrActorExtraDataFlagBits(results_character_part_2, 0x4000000);
    local_5 = GetResultsCharacterPart(5, 0);
    ClearActorFlags(local_5, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetCameraMode(0);
    SetCameraEye(-5.5232f, 0.8905f, -18.54f);
    SetCameraAxisAngle(-1.0f, -0.55f, 0, 0.025f);
    SetCameraFov(15.5f);
    SwitchAnimAndLoop(results_character_part, ANIM_INDEX_SECOND_SKELETON | 0);
    SetModelPendingAnim(results_character_part, ANIM_INDEX_SECOND_SKELETON | 1);
    StartScript(scooter_blink_loop, results_character_part, 0);
    SwitchAnimAndLoop(results_character_part_2, ANIM_INDEX_SECOND_SKELETON | 0);
    SetModelPendingAnim(results_character_part_2, ANIM_INDEX_SECOND_SKELETON | 1);
    SwitchAnimAndLoop(local_5, 0);
    SetModelPendingAnim(local_5, 1);
    PreloadMusicTrack(60);
    StartWipeFade(1);
    Wait(45);
    PlayStreamTrackAndShowLocalizedMessage(47, 172, 173, 174, 175, 176);
    Wait(120);
    PlayStreamTrackAndShowLocalizedMessage(0, 177, 178, 179, 180, 181);
L043DE:
    SetResultsPhaseStep(2);
    Wait(1);
    do {
        Wait(1);
        results_value = GetResultsValue(5);
    } while (results_value + 2 == 0);
    if (results_value == 0) {
        if (TrySpendResultsMoney(100)) {
            AddItemToInventory(18);
            SwitchAnimAndHold(results_character_part, ANIM_INDEX_SECOND_SKELETON | 2);
            SwitchAnimAndHold(results_character_part_2, ANIM_INDEX_SECOND_SKELETON | 2);
            SwitchAnimAndHold(local_5, 2);
            PlayUISoundAndShowLocalizedMessage(40, 182, 183, 184, 150, 151);
            Wait(60);
            PlayUISoundAndShowLocalizedMessage(47, 185, 186, 187, 188, 189);
            SetResultsPhase(7);
            Wait(120);
            return 1;
        }
        AddItemToInventory(18);
        PlayUISoundAndShowLocalizedMessage(41, 190, 191, 164, 192, 166);
        SwitchAnimAndHold(results_character_part, ANIM_INDEX_SECOND_SKELETON | 3);
        SwitchAnimAndHold(results_character_part_2, ANIM_INDEX_SECOND_SKELETON | 3);
        SwitchAnimAndHold(local_5, 3);
        Wait(60);
        Wait(91);
        PlayUISoundAndShowLocalizedMessage(46, 193, 194, 195, 196, 197);
    } else if (results_value == 1) {
        AddItemToInventory(18);
        PlayUISoundAndShowLocalizedMessage(41, 198, 199, 164, 200, 166);
        SwitchAnimAndHold(results_character_part, ANIM_INDEX_SECOND_SKELETON | 3);
        SwitchAnimAndHold(results_character_part_2, ANIM_INDEX_SECOND_SKELETON | 3);
        SwitchAnimAndHold(local_5, 3);
        Wait(60);
        PlayUISoundAndShowLocalizedMessage(45, 201, 202, 203, 204, 205);
        Wait(91);
        PlayUISoundAndShowLocalizedMessage(46, 193, 194, 195, 206, 197);
    } else {
        goto L043DE;
    }
    Wait(120);
    local_2 = 0;
    return local_2;
}

/* unreachable:
  04480  0x0016  OpJumpRelative -> L044DB
*/

sub_04567() {
    var local_2, results_value;
    if (CheckMusicEnabled()) {
        AmbientSoundChannelIfEnabled(11);
    }
    SetResultsPhase(6);
    PlayStreamTrackAndShowMessage(0, 0);
    var local_5 = GetResultsValue(3);
    var results_character_part = GetResultsCharacterPart(local_5 + 1, 0);
    SetActorPos(results_character_part, 0, 0, 0);
    OrActorExtraDataFlagBits(results_character_part, 0x4000000);
    var results_character_part_2 = GetResultsCharacterPart(!local_5 + 1, 0);
    SetActorPos(results_character_part_2, 0, 0, 0);
    OrActorExtraDataFlagBits(results_character_part_2, 0x4000000);
    local_5 = GetResultsCharacterPart(5, 0);
    ClearActorFlags(local_5, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetCameraMode(0);
    SetCameraEye(-5.5232f, 0.8905f, -14.014f);
    SetCameraAxisAngle(0, 0, 0, 0);
    SetCameraFov(15.5f);
    SwitchAnimAndLoop(results_character_part, ANIM_INDEX_SECOND_SKELETON | 0);
    SetModelPendingAnim(results_character_part, ANIM_INDEX_SECOND_SKELETON | 1);
    StartScript(scooter_blink_loop, results_character_part, 0);
    SwitchAnimAndLoop(results_character_part_2, ANIM_INDEX_SECOND_SKELETON | 0);
    SetModelPendingAnim(results_character_part_2, ANIM_INDEX_SECOND_SKELETON | 1);
    SwitchAnimAndLoop(local_5, 0);
    SetModelPendingAnim(local_5, 1);
    PreloadMusicTrack(44);
    StartWipeFade(1);
    Wait(20);
    PlayStreamTrackAndShowLocalizedMessage(44, 207, 208, 209, 210, 211);
    Wait(80);
    PlayStreamTrackAndShowLocalizedMessage(45, 212, 213, 214, 215, 216);
    Wait(70);
    if (GetLanguage() != 1) {
        PlayStreamTrackAndShowLocalizedMessage(0, 217, 218, 219, 220, 221);
    }
    Wait(90);
    if (GetLanguage() != 1) {
        PlayStreamTrackAndShowLocalizedMessage(0, 222, 223, 224, 225, 226);
    }
    Wait(120);
    PlayStreamTrackAndShowLocalizedMessage(0, 227, 228, 229, 230, 231);
L0471E:
    SetResultsPhaseStep(3);
    Wait(1);
    do {
        Wait(1);
        results_value = GetResultsValue(5);
    } while (results_value + 2 == 0);
    if (results_value == 0) {
        SwitchAnimAndHold(results_character_part, ANIM_INDEX_SECOND_SKELETON | 2);
        SwitchAnimAndHold(results_character_part_2, ANIM_INDEX_SECOND_SKELETON | 2);
        SwitchAnimAndLoop(local_5, 2);
        PlayUISoundAndShowLocalizedMessage(40, 232, 233, 234, 150, 151);
        Wait(55);
        PlayUISoundAndShowLocalizedMessage(61, 235, 236, 237, 238, 239);
        SetResultsPhase(7);
        Wait(120);
        local_2 = 1;
    } else {
        if (results_value == 1) {
            PlayUISoundAndShowLocalizedMessage(41, 240, 241, 164, 242, 166);
            SwitchAnimAndHold(results_character_part, ANIM_INDEX_SECOND_SKELETON | 3);
            SwitchAnimAndHold(results_character_part_2, ANIM_INDEX_SECOND_SKELETON | 3);
            SwitchAnimAndHold(local_5, 3);
            Wait(60);
            PlayUISoundAndShowLocalizedMessage(60, 243, 244, 245, 246, 247);
        } else {
            goto L0471E;
        }
        Wait(120);
        local_2 = 0;
    }
    return local_2;
}

/* unreachable:
  047AF  0x0016  OpJumpRelative -> L04807
*/

sub_0481B() {
    var local_2, results_value;
    if (CheckMusicEnabled()) {
        AmbientSoundChannelIfEnabled(11);
    }
    SetResultsPhase(6);
    PlayStreamTrackAndShowMessage(0, 0);
    var local_5 = GetResultsValue(3);
    var results_character_part = GetResultsCharacterPart(local_5 + 1, 0);
    SetActorPos(results_character_part, 0, 0, 0);
    OrActorExtraDataFlagBits(results_character_part, 0x4000000);
    var results_character_part_2 = GetResultsCharacterPart(!local_5 + 1, 0);
    SetActorPos(results_character_part_2, 0, 0, 0);
    OrActorExtraDataFlagBits(results_character_part_2, 0x4000000);
    SetShapePrimitiveTexture(results_character_part_2, 3, 0, 1);
    local_5 = GetResultsCharacterPart(5, 0);
    ClearActorFlags(local_5, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetCameraMode(0);
    SetCameraEye(-5.5232f, 0.8905f, -14.014f);
    SetCameraAxisAngle(0, 0, 0, 0);
    SetCameraFov(15.5f);
    SwitchAnimAndLoop(results_character_part, ANIM_INDEX_SECOND_SKELETON | 0);
    SetModelPendingAnim(results_character_part, ANIM_INDEX_SECOND_SKELETON | 1);
    StartScript(scooter_blink_loop, results_character_part, 0);
    SwitchAnimAndLoop(results_character_part_2, ANIM_INDEX_SECOND_SKELETON | 0);
    SetModelPendingAnim(results_character_part_2, ANIM_INDEX_SECOND_SKELETON | 1);
    SwitchAnimAndLoop(local_5, 0);
    SetModelPendingAnim(local_5, 1);
    PreloadMusicTrack(60);
    StartWipeFade(1);
    Wait(60);
    PlayStreamTrackAndShowLocalizedMessage(62, 248, 249, 250, 251, 252);
    Wait(90);
    if (GetLanguage() != 1) {
        PlayStreamTrackAndShowLocalizedMessage(0, 253, 254, 255, 256, 257);
    }
    Wait(60);
    PlayStreamTrackAndShowLocalizedMessage(0, 258, 259, 260, 261, 262);
L049A4:
    SetResultsPhaseStep(2);
    Wait(1);
    do {
        Wait(1);
        results_value = GetResultsValue(5);
    } while (results_value + 2 == 0);
    if (results_value == 0) {
        if (TrySpendResultsMoney(6250)) {
            GiveFrogEgg(3);
            ApplyUnlockMask(UNLOCK_MASK_EGG_POUNCER);
            SwitchAnimAndHold(results_character_part, ANIM_INDEX_SECOND_SKELETON | 2);
            SwitchAnimAndHold(results_character_part_2, ANIM_INDEX_SECOND_SKELETON | 2);
            SwitchAnimAndHold(local_5, 2);
            PlayUISoundAndShowLocalizedMessage(40, 263, 264, 265, 150, 151);
            Wait(40);
            PlayUISoundAndShowLocalizedMessage(42, 266, 267, 268, 269, 270);
            Wait(55);
            PlayUISoundAndShowLocalizedMessage(44, 271, 272, 273, 274, 275);
            SetResultsPhase(7);
            Wait(90);
            return 1;
        }
        PlayStreamTrackAndShowLocalizedMessage(0, 276, 158, 159, 160, 277);
    } else if (results_value == 1) {
        PlayUISoundAndShowLocalizedMessage(41, 162, 278, 164, 279, 166);
        SwitchAnimAndHold(results_character_part, ANIM_INDEX_SECOND_SKELETON | 3);
        SwitchAnimAndHold(results_character_part_2, ANIM_INDEX_SECOND_SKELETON | 3);
        SwitchAnimAndHold(local_5, 3);
        Wait(60);
        PlayUISoundAndShowLocalizedMessage(43, 280, 281, 282, 283, 284);
    } else {
        goto L049A4;
    }
    Wait(90);
    local_2 = 0;
    return local_2;
}

/* unreachable:
  04A69  0x0016  OpJumpRelative -> L04A7D
*/

sub_04AE9() {
    var local_2, results_value;
    if (CheckMusicEnabled()) {
        AmbientSoundChannelIfEnabled(11);
    }
    SetResultsPhase(6);
    PlayStreamTrackAndShowMessage(0, 0);
    var local_5 = GetResultsValue(3);
    PreloadMusicTrack(46);
    Wait(10);
    PlayStreamTrackAndShowMessage(46, 0);
    Wait(30);
    var results_character_part = GetResultsCharacterPart(local_5 + 1, 0);
    SetActorPos(results_character_part, 0, 0, 0);
    OrActorExtraDataFlagBits(results_character_part, 0x4000000);
    var results_character_part_2 = GetResultsCharacterPart(!local_5 + 1, 0);
    SetActorPos(results_character_part_2, 0, 0, 0);
    OrActorExtraDataFlagBits(results_character_part_2, 0x4000000);
    local_5 = GetResultsCharacterPart(5, 0);
    ClearActorFlags(local_5, ACTOR_FLAG_HIDDEN | ACTOR_FLAG_DISABLED);
    SetCameraMode(0);
    SetCameraEye(-5.5232f, 0.8905f, -14.014f);
    SetCameraAxisAngle(0, 0, 0, 0);
    SetCameraFov(15.5f);
    SwitchAnimAndLoop(results_character_part, ANIM_INDEX_SECOND_SKELETON | 0);
    SetModelPendingAnim(results_character_part, ANIM_INDEX_SECOND_SKELETON | 1);
    StartScript(scooter_blink_loop, results_character_part, 0);
    SwitchAnimAndLoop(results_character_part_2, ANIM_INDEX_SECOND_SKELETON | 0);
    SetModelPendingAnim(results_character_part_2, ANIM_INDEX_SECOND_SKELETON | 1);
    SwitchAnimAndLoop(local_5, 0);
    SetModelPendingAnim(local_5, 1);
    StartWipeFade(1);
    Wait(60);
    PlayStreamTrackAndShowLocalizedMessage(0, 285, 286, 287, 288, 289);
    Wait(90);
    PlayStreamTrackAndShowLocalizedMessage(0, 290, 291, 292, 293, 294);
L04C59:
    SetResultsPhaseStep(2);
    Wait(1);
    do {
        Wait(1);
        results_value = GetResultsValue(5);
    } while (results_value + 2 == 0);
    if (results_value == 0) {
        if (TrySpendResultsMoney(2000)) {
            AddItemToInventory(4);
            SwitchAnimAndHold(results_character_part, ANIM_INDEX_SECOND_SKELETON | 2);
            SwitchAnimAndHold(results_character_part_2, ANIM_INDEX_SECOND_SKELETON | 2);
            SwitchAnimAndHold(local_5, 2);
            PlayUISoundAndShowLocalizedMessage(40, 295, 296, 297, 150, 151);
            Wait(90);
            PlayUISound(54);
            PlayStreamTrackAndShowLocalizedMessage(0, 298, 299, 300, 301, 302);
            SetResultsPhase(7);
            Wait(120);
            return 1;
        }
        PlayStreamTrackAndShowLocalizedMessage(0, 303, 158, 159, 160, 304);
    } else if (results_value == 1) {
        PlayUISoundAndShowLocalizedMessage(41, 162, 305, 164, 306, 166);
        SwitchAnimAndHold(results_character_part, ANIM_INDEX_SECOND_SKELETON | 3);
        SwitchAnimAndHold(results_character_part_2, ANIM_INDEX_SECOND_SKELETON | 3);
        SwitchAnimAndHold(local_5, 3);
        Wait(75);
        PlayUISound(55);
        PlayStreamTrackAndShowLocalizedMessage(0, 307, 308, 309, 307, 310);
    } else {
        goto L04C59;
    }
    Wait(120);
    local_2 = 0;
    return local_2;
}

/* unreachable:
  04D02  0x0016  OpJumpRelative -> L04D16
*/
