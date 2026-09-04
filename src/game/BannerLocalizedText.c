/* Real localized 2-line text table, 6 records of 64 bytes each
 * (.data:0x8016956C-0x801696EC), found via a raw ASCII-string scan of the
 * former unclaimed auto_05_80164714_data span (no existing decompiled code
 * references it yet, so the exact runtime consumer is unconfirmed - named
 * descriptively from its own content). Each record is a real fixed-width
 * pair: a 32-byte space-padded game-name line followed by a 32-byte
 * space-padded tagline, both real localized text - CONFIRMED not guessed,
 * this is the literal retail byte content:
 *   0: Japanese (Shift-JIS, full-width katakana - not reproduced literally
 *      in this comment to avoid a raw-Unicode-vs-Shift-JIS mismatch that
 *      trips sjiswrap's own encoding check) reading "Kero Kero King CX"
 *      in romaji - the game's real Japanese title and the origin of this
 *      whole project's own "Kero" nickname - plus a tagline reading
 *      roughly "kaeru tobashite kaeru in!" ("flick the frog, Frog-in!")
 *   1: English "Ribbit King" / "Did you Frolf today?"
 *   2: Spanish "Ribbit King" / "?Has jugado hoy al Frolf?" (real byte is a
 *      Latin-1 inverted question mark, 0xBF, written as \xbf below - not
 *      reproduced literally in this comment for the same sjiswrap reason)
 *   3-5: "Ribbit King" / "Shot a frog to Frog-In!" - CONFIRMED byte-for-
 *      byte identical retail content for all 3 remaining language slots
 *      (French/German/Italian by this project's own established EFIGS
 *      language order), i.e. these 3 locales genuinely ship an
 *      untranslated English fallback string here in the real retail ROM -
 *      not a gap in this port.
 * Referenced by game/sweep_data/sweep_data_801696EC.c's own
 * `lbl_801696EC[6]` pointer array (a real relocation-confirmed table of
 * pointers to these exact 6 records, found the same way). */

#include <dolphin/types.h>

char lbl_8016956C[64] =
    "\x83" "P\x83" "\x8d" "\x83" "P\x83" "\x8d" "\x83" "L\x83" "\x93" "\x83" "O\x82" "c\x82" "w\x81" "@\x81" "@\x81"
    "@\x81" "@\x81" "@\x81" "@\x81" "@\x83" "J\x83" "G\x83" "\x8b" "\x82" "\xc6" "\x82" "\xce" "\x82" "\xb5" "\x82"
    "\xc4" "\x83" "J\x83" "G\x83" "\x8b" "\x83" "C\x83" "\x93" "\x81" "I\x81" "@\x81" "@\x81" "@";

char lbl_801695AC[64] =
    "Ribbit King                     Did you Frolf today?            ";

char lbl_801695EC[64] =
    "Ribbit King                     \xbfHas jugado hoy al Frolf?       ";

char lbl_8016962C[64] =
    "Ribbit King                     Shot a frog to Frog-In!         ";

char lbl_8016966C[64] =
    "Ribbit King                     Shot a frog to Frog-In!         ";

char lbl_801696AC[64] =
    "Ribbit King                     Shot a frog to Frog-In!         ";
