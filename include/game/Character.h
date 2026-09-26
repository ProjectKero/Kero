#ifndef GAME_CHARACTER_H
#define GAME_CHARACTER_H

#include <dolphin/types.h>

/* A playable character, as indexed by g_characterModelParts. Characters
 * with two entries have two versions whose difference is not known yet;
 * the suffixes follow their model codes (a_pan1.msf / a_pan2.msf). */
typedef enum Character {
    CHARACTER_SCOOTER = 0,          /* Puripuri, "puri" */
    CHARACTER_PICWICK = 1,          /* Basket-kun, "bask" */
    CHARACTER_SLUGGY = 2,           /* Nurupon, "nulp" */
    CHARACTER_PAN_PAN_1 = 3,        /* Peipei, "pan1" */
    CHARACTER_PAN_PAN_2 = 4,        /* "pan2" */
    CHARACTER_TIPPI_1 = 5,          /* Princess Tippi / Daruhime, "him1" */
    CHARACTER_TIPPI_2 = 6,          /* "him2" */
    CHARACTER_LUNK_1 = 7,           /* Gorugonzora, "iwa1" */
    CHARACTER_LUNK_2 = 8,           /* "iwa2" */
    CHARACTER_PAPPY = 9,            /* one seed alone, "tan1" */
    CHARACTER_PEPE_PAPPY_PAPOO = 10, /* Gu-Choki-Pa: three seeds stacked, "tany"/"tanb"/"tanr" */
    CHARACTER_WADDLELOT_1 = 11,     /* Sir Waddlelot / Penginrobo, "pen1" */
    CHARACTER_WADDLELOT_2 = 12,     /* "pen2" */
    CHARACTER_SPARKY_WHOOSH_1 = 13, /* Pochi & Tama, "tam1" + "poch" */
    CHARACTER_SPARKY_WHOOSH_2 = 14, /* "tam2" + "poch" */
    CHARACTER_KOSMO_1 = 15,         /* Adamusuki, "adm1" */
    CHARACTER_KOSMO_2 = 16,         /* "adm2" */
    CHARACTER_GUMBAH_GOO = 17,      /* Gashapon Mukku, the first campaign's boss, "boss" */
    CHARACTER_KING_HIPPITY_HOP = 18, /* Osama, "king" */
    CHARACTER_CAPTAIN_OINKA = 19,   /* Buchin (the PS2 version's replacement for the King), "booc" */
    CHARACTER_COUNT = 20
} Character;

#endif
