#ifndef GAME_CHARACTER_H
#define GAME_CHARACTER_H

#include <dolphin/types.h>

/* A playable character, as indexed by g_characterModelParts, which lists the
 * one to three model files ("a_<code>.msf") spawned for it; the first is the
 * primary actor. Most opponents are fought twice, with a slightly different
 * model for the second battle: _1 is the first, _2 the rematch (the
 * suffixes follow their model codes). */
typedef enum Character {
    CHARACTER_SCOOTER = 0,            /* プリプリ Puripuri, "puri" */
    CHARACTER_PICWICK = 1,            /* バスケットくん Basuketto-kun, "bask" */
    CHARACTER_SLUGGY = 2,             /* ぬるぽん Nurupon, "nulp" */
    CHARACTER_PAN_PAN_1 = 3,          /* ペイペイ Peipei, "pan1" */
    CHARACTER_PAN_PAN_2 = 4,          /* "pan2" */
    CHARACTER_TIPPI_1 = 5,            /* Princess Tippi, ダル姫 Daruhime, "him1" */
    CHARACTER_TIPPI_2 = 6,            /* "him2" */
    CHARACTER_LUNK_1 = 7,             /* ゴルゴンゾーラ Gorugonzōra, "iwa1" (岩 iwa, rock) */
    CHARACTER_LUNK_2 = 8,             /* "iwa2" */
    CHARACTER_PAPPY = 9,              /* one seed alone, "tan1" (種 tane, seed) */
    CHARACTER_PEPE_PAPPY_PAPOO = 10,  /* グー・チョキ・パー Gū·Choki·Pā: three seeds stacked, "tany"/"tanb"/"tanr" */
    CHARACTER_WADDLELOT_1 = 11,       /* Sir Waddlelot, ペンギンロボ Penginrobo, "pen1" */
    CHARACTER_WADDLELOT_2 = 12,       /* "pen2" */
    CHARACTER_SPARKY_WHOOSH_1 = 13,   /* ポチ&タマ Pochi & Tama, "tam1" + "poch" */
    CHARACTER_SPARKY_WHOOSH_2 = 14,   /* "tam2" + "poch" */
    CHARACTER_KOSMO_1 = 15,           /* アダムスキ Adamusuki, "adm1" */
    CHARACTER_KOSMO_2 = 16,           /* "adm2" */
    CHARACTER_GUMBAH_GOO = 17,        /* ガシャポン・ムック Gashapon Mukku, the first campaign's boss, "boss" */
    CHARACTER_KING_HIPPITY_HOP = 18,  /* 王様 Ōsama, "king" */
    CHARACTER_CAPTAIN_OINKA = 19,     /* ブーチン Būchin (the PS2 version's replacement for the King), "booc" */
    CHARACTER_COUNT = 20
} Character;

#endif
