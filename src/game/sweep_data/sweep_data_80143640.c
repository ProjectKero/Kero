/* Honest mechanical claim of the ENTIRE 0x80143640-0x801638C8 unclaimed
   .rodata span (131720 bytes) - the largest remaining unclaimed data blob in
   the project as of this pass. Every byte comes directly from the retail DOL
   (orig/GKREB2/sys/main.dol).

   NonMatching despite every symbol's bytes being identical: without
   `const` this compiles to .data instead of .rodata, and MWCC pads the
   odd-sized char arrays that retail packs tightly, so ~3900 of the ~5700
   symbols land at the wrong offsets (0x21EA4 bytes vs retail's 0x20288).
   Matching it needs const definitions plus packed string layout.

   REAL STRUCTURE FOUND (not a guess):

   This whole span is a genuine, densely-packed text/string data pool -
   confirmed both by content (real NUL-terminated string literals throughout:
   Italian localized dialog/planet-description text, Japanese Shift-JIS
   dialog text, and `.db`/`.cat`/`.msf`/`.adp` asset filenames) AND, far more
   importantly, by an exhaustive cross-reference sweep: 3181 DISTINCT
   addresses inside this exact span are already referenced by `extern`
   declarations in already-landed source across the project (mostly
   `extern u8 lbl_ADDR[];` message-string pointers used by scattered
   per-screen dialogue/message-table files, plus a handful of fixed-size
   numeric globals). Every one of those 3181 boundaries - not just a
   convenient few - was mechanically extracted (see tools' own scratch
   parse, not hand-picked) and used directly to size the fields below, so
   the field boundaries here are evidence-driven, not guessed strides.

   Of those 3181 confirmed addresses:
     - 3063 are open `u8 lbl_ADDR[]` string-pointer externs (element size
       unknown, i.e. "this is a string starting here") - each is sized here
       as the exact byte count up to the NEXT confirmed address (or, where
       that gap is implausibly large for a single message string, up to its
       own real NUL terminator, with the true leftover unattributed bytes
       following as their own plain filler field instead of being guessed
       into the wrong symbol).
     - 104 are `M2C_UNK` scalar externs (address-of only, e.g.
       game/sweep/sweep_800CC44C.c's real, already-landed `lbl_80167938`
       dispatch table, which takes the address of 72 of these as a
       confirmed dense table of ADPCM audio track filenames -
       "track01.adp".."track14.adp", "butin_only_*.adp", "jyujyu_*_only.adp",
       "ogs-NNN.adp", "ptb/tnb/dhb/gzk/prb-*.adp", "basuket-ufo-*.adp",
       "nurupon-*.adp", and dialogue-clip names like "01pa_talk.adp") -
       sized identically to the open-u8 case above.
     - 14 are real fixed-size NUMERIC globals with an explicit element type
       and count already declared elsewhere - given real typed values here,
       not opaque bytes:
         * kFadeColorBlackOpaque/kFadeColorBlackTransparent (s32[4] RGBA colors, game/LevelState.c)
         * lbl_801436A0/lbl_801436B0 (u32[4]/u32[8] threshold blocks,
           game/HubTransitionAwaitSaveSlotSelectLoad.c, game/OptionsLanguageSetting.c)
         * lbl_80149EE0/lbl_80149EF0/lbl_8014A290/lbl_8014A2A0 (s32[4]
           rects, same {0,0,0,0x3f800000}-shaped family as the pair above -
           more instances of the same shared screen-fade-overlay
           threshold-color idiom used by other, not-yet-identified call
           sites)
         * lbl_8014C88C (char[11] "RibbitKing", game/sweep/sweep_8009C960.c
           - the literal save-file marker string; a SECOND, unrelated copy of
           the same literal also happens to be pooled separately at this
           span's very start, offset 0x0)
         * lbl_8014CC08 (s32[3] zero vector, game/InvokeMarker.c)
         * lbl_80144568/lbl_80144574 (Vec, game/ActorEventHandlerCluster_8002AE94.c)
           - CONFIRMED via direct DOL byte read to both be the zero vector
             {0,0,0}
         * lbl_8014C9D0/lbl_8014C9DC (Vec, game/InitActorManager.c,
           game/MaybeResetActorManager.c) - CONFIRMED via direct DOL byte
           read: lbl_8014C9D0 = {0,1,0} ("up"), lbl_8014C9DC = {0,0,0}
           (zero) - the OPPOSITE assignment from what
           game/MaybeResetActorManager.c's own existing comment claimed
           (fixed there in the same pass as this file, see that file's own
           updated comment)

   game/LevelState.c's `lbl_80167518[7]` pointer table (a separate, still-
   unclaimed .data symbol) additionally points AT plain strings inside this
   span (offsets 0x31c/0x32c/0x33c/0x34c/0x35c/NULL/0x36c -
   "g_intro%s.cat"/"f_intro%s.cat"/"c_intro%s.cat"/"i_intro%s.cat"/
   "s_intro%s.cat"/(null)/"n_intro%s.cat") - noted here for a future .data
   pass that defines lbl_80167518 itself with real `const char *` element
   types. include/game/MainMenuState.h independently found the literal
   string "Erase Ribbit King save data?" at .rodata:0x80145B64 (offset
   0x2524) via raw DOL search - further confirmation this whole span is
   real UI/dialogue string data.

   Every byte NOT covered by one of the 3181 confirmed addresses above (the
   small remaining gaps between them, plus the very start/end of the span)
   is claimed as a plain byte-exact `char lbl_ADDR[N]` filler array, still
   using a real C STRING LITERAL initializer (not a numeric byte-list) since
   the actual content is genuine byte/text data throughout: a string literal
   is the semantically honest representation for this content, is trivially
   endian-safe (single-byte elements only - the byte-order concern that
   applies to numeric/pointer fields elsewhere in this project's data-claim
   work does not apply to plain char/string data), and lets a human reviewer
   read the real dialogue/filenames directly out of the source rather than a
   hex dump. */

/* SURVEY PASS (2026-09-05): structured-table candidates found while
   systematically scanning this whole span plus two sibling unclaimed-.data
   spans (the former "auto_05_80164714_data" span covering
   sweep_data_80164714.c/80166828.c/80167448.c/801696EC.c/8016A354.c, and the
   0x8016A5F8-0x80258A10 span covering sweep_data_8016A5F8.c through
   sweep_data_80257ED0.c). This followed up on 3 tables already found and
   named in an earlier pass (g_vsSetupStringTableEnglish 24-entry golf-mode-name+description
   table and lbl_8016977C 5-entry "pick a planet" table, both in
   sweep_data_801696EC.c; the 50-entry numbered "Bottle Cap" list in
   sweep_data_8024B138.c). Each candidate below is flagged for a FUTURE pass
   to actually decompile/name/type - none of these are landed yet, this is
   recon only. Locations/line numbers are as of this commit; re-grep the
   symbol name if the file has since been edited.

   IN THIS FILE (sweep_data_80143640.c):

   1. lbl_801446E0, ~lines 1560-1692 (HIGH confidence): the REAL underlying
      "pick a planet" name+description string data - 5 planet entries
      ("Ribbetopia", "Planet Lavatron", "Planet Techtron", "Planet
      Frosticle", "Hypnotron") x 6 languages (English at lbl_801446E0, then
      Spanish lbl_80144894, French lbl_80144A38, German lbl_80144BF0, Italian
      lbl_80144DC4, plus a Japanese copy). These are the actual strings that
      lbl_8016977C[language][planetIndex] (sweep_data_801696EC.c) points at -
      see the course-select lookup finding below for the confirmed reader
      code.
   2. lbl_80145094, lines ~1749-1908 (RESOLVED 2026-09-05, was HIGH-confidence
      recon): character/opponent roster short names x 6 languages - NOT the
      confirmed 8-playable-character roster (kero_character_roster_and_trophy_list:
      Scooter/Picwick/Pan-Pan/Princess Tippi/Kosmo/Sir Waddlelot/Sparky &
      Whoosh/Lunk) and NOT the 15-frog roster either, though it DOES reuse 4
      of the playable names with a bare " 2" suffix (recolor/alternate-form
      convention, like a second costume) alongside wholly new NPC-only names:
      "Pan-Pan 2", "Princess Tippi"/"Princess Tippi 2", "Pepe Pappy Papoo",
      "Sir Waddlelot"/"Sir Waddlelot 2", "Sparky&Whoosh"/"Sparky&Whoosh 2",
      "Gumbah-Goo", "King Hippity-Hop", "Captain Oinka". The real Japanese
      base names (lbl_80144F80-lbl_80145088, just above, direct DOL Shift-JIS
      read) are: puripuri/basuketto-kun/nurupon/pei-pei(+2)/daru-hime(+2)/
      gorugonzo-ra(+2)/goo-choki-pa/pengin-robo(+2)/pochi+tama(+2)/adamusuki
      (+2)/gashapon-mukku/ousama("King")/buuchin - 19 base identities, several
      with a "2" variant, i.e. an NPC/rival cast layered ON TOP of the
      playable roster, not a duplicate of it. The REAL parent "table of
      tables" was found: `g_characterNameTable[6]` in
      game/sweep_data/sweep_data_801696EC.c (one pointer per language, same
      6-language order as the neighboring `lbl_8016977C` planet table) ->
      each points at a 20-entry `void*[20]` per-language roster
      (g_characterNameTableJapanese JP / g_characterNameTableEnglish EN / g_characterNameTableSpanish ES / g_characterNameTableFrench FR
      / g_characterNameTableGerman DE / g_characterNameTableItalian IT) mixing these 19 static name
      strings with 9 (10 in the French row) runtime .bss buffer pointers
      (lbl_8029D5F8..lbl_8029D640, 8 bytes apart - almost certainly
      human-player-entered name slots for local multiplayer). REAL
      CONNECTING CODE found (both still undecompiled asm, not yet ported):
      `fn_80043EB4` (0x80043EB4, one of MaybeUpdateCourseSelectState's own
      per-frame substep handlers, `lbl_8016850C[12]` - see this file's own
      "COURSE-SELECT" writeup below) reads `g_characterNameTable[GetLanguage()]
      [charIndex]` per roster row to build on-screen tournament-bracket
      entries; `MaybeDrawScrollingNameBannerPair` (0x800A0318, already extern-declared and called
      from game/LevelStateUpdate.c's state-byte==8 draw case - see that
      file's own comment) does the identical GetLanguage() ->
      g_characterNameTable[lang][idx] lookup twice per call (2 different struct
      offsets/scroll-animation instances) and feeds each result into a
      scrolling-text draw call (0x8009a59c) - i.e. this draws an animated,
      per-language scrolling NAME BANNER for 2 on-screen entities at once,
      consistent with a Champion-mode "vs" or tournament-bracket display.
      Neither function has been ported to C in this pass (MaybeDrawScrollingNameBannerPair alone
      is ~1092 bytes/273 instructions with float scroll-offset math and 2
      draw-call sites - a real future decompile target, not attempted here);
      the data-side finding (real table + real 2 call sites) is what's new.
      The sibling `u32 lbl_8016998C[6]` (one word per language, right after
      `g_characterNameTable` in that file) is a real, still-unexplained per-language
      4-byte-per-language sequence (raw bytes 00 00 06 00 / 00 06 06 07 /
      07 05 05 08 / 00 07 07 04 / 00 05 05 06 / 05 05 ff 00 for JP/EN/ES/FR/
      DE/IT) - no accessing code or confirmed pattern found for it, left
      unnamed/unclaimed rather than guessed.
   3. kScooterBcNameJp, lines ~4272-8841 (VERY HIGH): a 50-entry numbered
      name+catchphrase+flavor-text bio-card list, repeated in FULL for SIX
      languages back to back - Japanese (~4272-4791), Italian ("#1 Scooter"
      .. "#50 La coppa di Ranolf", ~5101-5867), German (~5867-6608), English
      ("#1 Scooter" .. "#50 The Frolf Cup", ~6608-7486), Spanish
      (~7486-8163), French (~8163-8841). Overlaps in name content with the
      already-found "Bottle Cap" numbered list in sweep_data_8024B138.c
      (e.g. "Scooter") - reconcile these two before deep-diving: this may be
      the real source string pool that the Bottle Cap pointer table in the
      other span indexes into, or a related-but-distinct roster.
   4. kTheFrolfCupBcTaglineFr / kPowerFuelItemNameIt, lines ~8843-9937 (HIGH): an in-game
      item/power-up shop name+one-line-effect-description list, ~20 items x
      5 languages - "Jump-Pump", "Frog-Guard", "Slo-Mo Maker", "Super-Spring",
      "Insta-Ice", "Scuba-Frog", "De-Bouncer", "Power-Star", "Lucky Plaque",
      "Big 10 Bang" (English); Italian equivalents include "Pompa da salto",
      "Acchiappamosche", "Rallentatore", "Ghiaccio sprint".
   5. kSebastianItemNameIt area, lines ~9937-10158 (HIGH): a playable-frog roster
      name+short-bio table x multiple languages, distinct from #2 and #3 -
      "Sebastian", "Wadsworth", "Li'l Lunk"/"Piccolo Lunk", "King
      Croaky"/"Re Gracida".

   (Everything else in this file - lines ~1-1540 asset filenames, ~2648-4260
   scattered short Japanese UI/menu strings, and ~10160-18091 plain
   sequential per-language cutscene dialogue script - was checked and does
   NOT show this list/table shape; already covered by this file's main
   header comment above.)

   IN THE "auto_05_80164714_data" SPAN (sweep_data_801696EC.c /
   sweep_data_8016A354.c):

   6. A previously-unflagged 6-language family sitting right next to the
      already-named g_vsSetupStringTableEnglish: g_vsSetupStringTableJapanese (Japanese, sweep_data_801696EC.c
      lines 1478-1503), g_vsSetupStringTableEnglish (English, already named, lines
      1505-1530), g_vsSetupStringTableSpanish (Spanish, 1532-1557), g_vsSetupStringTableFrench (French,
      1559-1584), g_vsSetupStringTableGerman (German, 1586-1611), g_vsSetupStringTableItalian (Italian,
      1613-1638). All share g_vsSetupStringTableEnglish's exact 24-entry shape (options-menu
      button labels - "Select"/"Add/Remove"/"Return" - plus per-golf-mode
      rule-description help text like "The player with the highest total
      score after 4 holes wins."). HIGH confidence, byte-verified against the
      real char[] definitions in this file (sweep_data_80143640.c).
      NOTE: no "table of tables" indexing g_vsSetupStringTableEnglish and lbl_8016977C
      together was found - they are ~0x9B4 bytes apart with unrelated data
      between them and are consumed independently.
   7. lbl_8016A0A0[18], sweep_data_801696EC.c:1457-1476 (HIGH): "analog
      controller disconnected" system warning, 3-line message x languages.
   8. lbl_8016A058[12], sweep_data_801696EC.c:1433-1446 (HIGH): "Play Time"
      stat label, [text-ptr, runtime-buffer-ptr] pairs x 6 languages.
   9. lbl_8016A088[6], sweep_data_801696EC.c:1448-1455 (MEDIUM): likely a
      sibling stat label to #8; only the Japanese slot is a static string,
      others are runtime-buffer placeholders - needs translation to confirm.
   10. lbl_8016A384[6], sweep_data_8016A354.c:62-69 (MEDIUM): "Information"
       tab-label table (JP/EN "Information"/ES "Información"/IT
       "Informazioni"; FR/DE slots look like placeholders, worth a second
       look).
   11. g_stateAssetTable (g_stateAssetTable), sweep_data_80167448.c:433-486, plus
       15 sibling arrays lbl_80167518..lbl_80169560 at lines 488-1916: CONFIRMED
       structure - each slot is either a pointer to a DVD-asset filename
       format string in this file (e.g. "basket%s.db", "shop%s.db",
       "gashpong%s.db", "bocap%s.db", "awardtex%s.cat", "g_intro%s.cat" /
       "f_intro%s.cat" / "c_intro%s.cat" / "i_intro%s.cat"), a paired
       runtime-buffer pointer (lbl_8029CCxx, past-DOL .bss), or an occasional
       literal 0/float constant. Matches the g_stateAssetTable name already
       used as an extern in ShopState.c/LevelState.c/ResultsState.c - only
       the defining file itself hasn't been renamed from g_stateAssetTable yet.

   IN THE 0x8016A5F8-0x80258A10 SPAN:

   12. lbl_802572A0, sweep_data_802530E8.c lines 50-108 (top comment) and
       8458-8523 (struct+data) (HIGH, already self-documented in that file):
       a genuine "table of tables" - entries[21].langSlotPtr[4] +
       defaultLangSlotPtr[4], each pointing at one of ~90 leaf structs
       (lbl_802530E8..lbl_80257240) holding 1786 char* fields - a
       course-id x language-id indexed NPC/opponent banter table, already
       confirmed via CreateTextWindow (0x800CEC48). No raw string bytes
       live anywhere else in this 32-file span - every string-shaped
       reference here is an `extern u8 lbl_ADDR[]` pointing back into
       sweep_data_80143640.c, so no further un-flagged tables were found in
       this span itself.

   COURSE-SELECT "PICK A PLANET" LOOKUP CODE - FOUND (follow-up on an
   earlier-flagged open thread; GAME_STATE_COURSE_SELECT's own
   Maybe{Init,Update,Exit}CourseSelectState bodies in src/game/GameStates.c
   don't touch lbl_8016977C directly, but one indirect-call hop deeper does):
     - MaybeInitCourseSelectState (0x80047010, still undecompiled asm)
       references g_stateAssetTable/g_stateAssetTable directly at .text:0x80047088
       (two back-to-back asset-preload calls via fn_800AD458, second one
       passing g_courseSelectModels = g_stateAssetTable+0x100).
     - MaybeUpdateCourseSelectState (0x80046A8C) dispatches per-frame via a
       function-pointer table lbl_8016850C[3..14] (sweep_data_80167448.c
       lines 1545-1561), indexed by a byte field at the state struct's
       offset 0.
     - MaybeUpdateCourseSelectSelection (0x800451D4, size 0x6B8, one of those 12 substep
       handlers) is the real per-language planet name/description lookup -
       confirmed at 3 identical call sites (.text:0x452a8/0x45458/0x455fc):
       reads the selected planet index, calls GetLanguage (0x8002391C),
       then indexes lbl_8016977C[language][planetIndex] and passes the
       result to MaybeStoreDualSlotValue (0x800BA818).
     - A second caller of the identical
       GetLanguage -> lbl_8016977C[lang][idx] -> MaybeStoreDualSlotValue
       pattern exists in MaybeCharacterSelectPickPhase (0x80084370, size 0x620, 3 sites at
       .text:0x84418/0x84558/0x8466c). Its own caller table IS
       lbl_8029BD58 (GAME_STATE_CHARACTER_SELECT's own 2-entry phase-handler
       table, a completely different dispatch mechanism from this file's own
       course-select lbl_8016850C table - not one of the sweep files'
       not-yet-typed dispatch tables as originally guessed here).
     UPDATE 2026-09-05: all of these now have real C source - MaybeInit/
     Update/ExitCourseSelectState + MaybeUpdateCourseSelectSelection landed
     in game/CourseSelectStateInit.c/Update.c/Exit.c/MaybeUpdateCourseSelectSelection.c,
     and MaybeCharacterSelectPickPhase/MaybeCharacterSelectConfirmPhase
     landed in game/CharacterSelectState.c - none raw asm any more. 5 of
     this screen's own remaining lbl_8016850C substep handlers (indices
     1-6, substeps 5/6 sharing one function) also landed
     (MaybeUpdateCourseSelectHintMenu/HintSubmenu/HintCategoryBrowser/
     TransitionOut/PlanetTilt.c). UPDATE 2026-09-05: the last remaining
     substep, 0 (genuine inlined paired-single math), also landed as
     game/MaybeUpdateCourseSelectIdle.c (was fn_800464E8) - all 12
     lbl_8016850C[3..14] table slots now have a real C-source identity
     (phases 8-11 still just an `extern` name, not independently
     decompiled). */

#include <dolphin/types.h>
#include <dolphin/mtx.h>
#include "game/FadeColors.h"
#include "game/GashaponStateRodata.h"
#include "game/VsSetupStateRodata.h"

#pragma force_active on


char kRibbitKingSaveMagic2[11] = /* a 3rd copy of the same "RibbitKing" literal-pool string as
                                   * game/sweep_data/sweep_data_80143640.c's own kRibbitKingSaveMagic
                                   * (0x8014C8D8) and lbl_8014C88C (0x8014C88C) - see game/
                                   * UpdateCardBootLoad.c's own real usage. */
    "RibbitKing\000";

char lbl_8014364B[5] = 
    "\000\000\000\000\000";

Color4f kFadeColorBlackOpaque = {0.0f, 0.0f, 0.0f, 1.0f};

Color4f kFadeColorBlackTransparent = {0.0f, 0.0f, 0.0f, 0.0f};

char lbl_80143670[9] = 
    "capapult\000";

char lbl_80143679[7] = 
    "\000\000\000\000\000\000\000";

Color4f kFadeColorOpaqueBlack = {0.0f, 0.0f, 0.0f, 1.0f};

Color4f kFadeColorTransparentBlack = {0.0f, 0.0f, 0.0f, 0.0f};

Color4f lbl_801436A0 = {0.0f, 0.0f, 0.0f, 0.0f};

HubFadeColorAndWaits lbl_801436B0 = {
    {0.0f, 0.0f, 0.0f, 1.0f},
    {5.0f, 5.0f, 5.0f},
    {0},
};

char lbl_801436D0[12] = 
    "basket%s.db\000";

char lbl_801436DC[10] = 
    "shop%s.db\000";

char lbl_801436E6[2] = 
    "\000\000";

char lbl_801436E8[14] = 
    "gashpong%s.db\000";

char lbl_801436F6[2] = 
    "\000\000";

char lbl_801436F8[9] = 
    "vsset.db\000";

char lbl_80143701[3] = 
    "\000\000\000";

char lbl_80143704[11] = 
    "bocap%s.db\000";

char lbl_8014370F[1] = 
    "\000";

char lbl_80143710[10] = 
    "green1.db\000";

char lbl_8014371A[2] = 
    "\000\000";

char lbl_8014371C[10] = 
    "green2.db\000";

char lbl_80143726[2] = 
    "\000\000";

char lbl_80143728[10] = 
    "green3.db\000";

char lbl_80143732[2] = 
    "\000\000";

char lbl_80143734[10] = 
    "green4.db\000";

char lbl_8014373E[2] = 
    "\000\000";

char lbl_80143740[9] = 
    "fire1.db\000";

char lbl_80143749[3] = 
    "\000\000\000";

char lbl_8014374C[9] = 
    "fire2.db\000";

char lbl_80143755[3] = 
    "\000\000\000";

char lbl_80143758[9] = 
    "fire3.db\000";

char lbl_80143761[3] = 
    "\000\000\000";

char lbl_80143764[9] = 
    "fire4.db\000";

char lbl_8014376D[3] = 
    "\000\000\000";

char lbl_80143770[9] = 
    "city1.db\000";

char lbl_80143779[3] = 
    "\000\000\000";

char lbl_8014377C[9] = 
    "city5.db\000";

char lbl_80143785[3] = 
    "\000\000\000";

char lbl_80143788[9] = 
    "city3.db\000";

char lbl_80143791[3] = 
    "\000\000\000";

char lbl_80143794[9] = 
    "city4.db\000";

char lbl_8014379D[3] = 
    "\000\000\000";

char lbl_801437A0[10] = 
    "space1.db\000";

char lbl_801437AA[2] = 
    "\000\000";

char lbl_801437AC[10] = 
    "space2.db\000";

char lbl_801437B6[2] = 
    "\000\000";

char lbl_801437B8[10] = 
    "space3.db\000";

char lbl_801437C2[2] = 
    "\000\000";

char lbl_801437C4[10] = 
    "space4.db\000";

char lbl_801437CE[2] = 
    "\000\000";

char lbl_801437D0[14] = 
    "tutorial%s.db\000";

char lbl_801437DE[2] = 
    "\000\000";

char lbl_801437E0[9] = 
    "award.db\000";

char lbl_801437E9[3] = 
    "\000\000\000";

char lbl_801437EC[12] = 
    "fr_award.db\000";

char lbl_801437F8[12] = 
    "ct_award.db\000";

char lbl_80143804[12] = 
    "ic_award.db\000";

char lbl_80143810[12] = 
    "sp_award.db\000";

char lbl_8014381C[10] = 
    "ending.db\000";

char lbl_80143826[2] = 
    "\000\000";

char lbl_80143828[11] = 
    "ending2.db\000";

char lbl_80143833[1] = 
    "\000";

char lbl_80143834[14] = 
    "rk_green%s.db\000";

char lbl_80143842[2] = 
    "\000\000";

char lbl_80143844[13] = 
    "rk_fire%s.db\000";

char lbl_80143851[3] = 
    "\000\000\000";

char lbl_80143854[13] = 
    "rk_city%s.db\000";

char lbl_80143861[3] = 
    "\000\000\000";

char lbl_80143864[12] = 
    "rk_ice%s.db\000";

char lbl_80143870[14] = 
    "rk_space%s.db\000";

char lbl_8014387E[2] = 
    "\000\000";

char lbl_80143880[14] = 
    "rm_green%s.db\000";

char lbl_8014388E[2] = 
    "\000\000";

char lbl_80143890[13] = 
    "rm_fire%s.db\000";

char lbl_8014389D[3] = 
    "\000\000\000";

char lbl_801438A0[13] = 
    "rm_city%s.db\000";

char lbl_801438AD[3] = 
    "\000\000\000";

char lbl_801438B0[12] = 
    "rm_ice%s.db\000";

char lbl_801438BC[14] = 
    "rm_space%s.db\000";

char lbl_801438CA[2] = 
    "\000\000";

char lbl_801438CC[13] = 
    "modesel%s.db\000";

char lbl_801438D9[3] = 
    "\000\000\000";

char lbl_801438DC[12] = 
    "vsset2%s.db\000";

char lbl_801438E8[14] = 
    "commtex%s.cat\000";

char lbl_801438F6[2] = 
    "\000\000";

char lbl_801438F8[14] = 
    "gametex%s.cat\000";

char lbl_80143906[2] = 
    "\000\000";

char lbl_80143908[12] = 
    "title%s.cat\000";

char lbl_80143914[12] = 
    "modesel.cat\000";

char lbl_80143920[13] = 
    "mapsel%s.cat\000";

char lbl_8014392D[3] = 
    "\000\000\000";

char lbl_80143930[15] = 
    "awardtex%s.cat\000";

char lbl_8014393F[1] = 
    "\000";

char lbl_80143940[14] = 
    "loadtex%s.cat\000";

char lbl_8014394E[2] = 
    "\000\000";

char lbl_80143950[12] = 
    "savetex.cat\000";

char lbl_8014395C[14] = 
    "g_intro%s.cat\000";

char lbl_8014396A[2] = 
    "\000\000";

char lbl_8014396C[14] = 
    "f_intro%s.cat\000";

char lbl_8014397A[2] = 
    "\000\000";

char lbl_8014397C[14] = 
    "c_intro%s.cat\000";

char lbl_8014398A[2] = 
    "\000\000";

char lbl_8014398C[14] = 
    "i_intro%s.cat\000";

char lbl_8014399A[2] = 
    "\000\000";

char lbl_8014399C[14] = 
    "s_intro%s.cat\000";

char lbl_801439AA[2] = 
    "\000\000";

char lbl_801439AC[14] = 
    "n_intro%s.cat\000";

char lbl_801439BA[2] = 
    "\000\000";

char lbl_801439BC[15] = 
    "g_cintro%s.cat\000";

char lbl_801439CB[1] = 
    "\000";

char lbl_801439CC[15] = 
    "f_cintro%s.cat\000";

char lbl_801439DB[1] = 
    "\000";

char lbl_801439DC[15] = 
    "c_cintro%s.cat\000";

char lbl_801439EB[1] = 
    "\000";

char lbl_801439EC[15] = 
    "i_cintro%s.cat\000";

char lbl_801439FB[1] = 
    "\000";

char lbl_801439FC[15] = 
    "s_cintro%s.cat\000";

char lbl_80143A0B[1] = 
    "\000";

char lbl_80143A0C[11] = 
    "s_puri.msf\000";

char lbl_80143A17[1] = 
    "\000";

char lbl_80143A18[11] = 
    "s_bask.msf\000";

char lbl_80143A23[1] = 
    "\000";

char lbl_80143A24[11] = 
    "s_nulp.msf\000";

char lbl_80143A2F[1] = 
    "\000";

char lbl_80143A30[9] = 
    "pong.msf\000";

char lbl_80143A39[3] = 
    "\000\000\000";

char lbl_80143A3C[10] = 
    "items.msf\000";

char lbl_80143A46[2] = 
    "\000\000";

char lbl_80143A48[11] = 
    "s_bwba.msf\000";

char lbl_80143A53[1] = 
    "\000";

char lbl_80143A54[11] = 
    "g_puri.msf\000";

char lbl_80143A5F[1] = 
    "\000";

char lbl_80143A60[11] = 
    "g_bask.msf\000";

char lbl_80143A6B[1] = 
    "\000";

char lbl_80143A6C[11] = 
    "g_nulp.msf\000";

char lbl_80143A77[1] = 
    "\000";

char lbl_80143A78[11] = 
    "g_pan1.msf\000";

char lbl_80143A83[1] = 
    "\000";

char lbl_80143A84[11] = 
    "g_pan2.msf\000";

char lbl_80143A8F[1] = 
    "\000";

char lbl_80143A90[11] = 
    "g_him1.msf\000";

char lbl_80143A9B[1] = 
    "\000";

char lbl_80143A9C[11] = 
    "g_him2.msf\000";

char lbl_80143AA7[1] = 
    "\000";

char lbl_80143AA8[11] = 
    "g_iwa1.msf\000";

char lbl_80143AB3[1] = 
    "\000";

char lbl_80143AB4[11] = 
    "g_iwa2.msf\000";

char lbl_80143ABF[1] = 
    "\000";

char lbl_80143AC0[11] = 
    "g_tan1.msf\000";

char lbl_80143ACB[1] = 
    "\000";

char lbl_80143ACC[11] = 
    "g_tany.msf\000";

char lbl_80143AD7[1] = 
    "\000";

char lbl_80143AD8[11] = 
    "g_pen1.msf\000";

char lbl_80143AE3[1] = 
    "\000";

char lbl_80143AE4[11] = 
    "g_pen2.msf\000";

char lbl_80143AEF[1] = 
    "\000";

char lbl_80143AF0[11] = 
    "g_tam1.msf\000";

char lbl_80143AFB[1] = 
    "\000";

char lbl_80143AFC[11] = 
    "g_tam2.msf\000";

char lbl_80143B07[1] = 
    "\000";

char lbl_80143B08[11] = 
    "g_adm1.msf\000";

char lbl_80143B13[1] = 
    "\000";

char lbl_80143B14[11] = 
    "g_adm2.msf\000";

char lbl_80143B1F[1] = 
    "\000";

char lbl_80143B20[11] = 
    "g_boss.msf\000";

char lbl_80143B2B[1] = 
    "\000";

char lbl_80143B2C[11] = 
    "g_king.msf\000";

char lbl_80143B37[1] = 
    "\000";

char lbl_80143B38[11] = 
    "g_booc.msf\000";

char lbl_80143B43[1] = 
    "\000";

char lbl_80143B44[11] = 
    "g_tanb.msf\000";

char lbl_80143B4F[1] = 
    "\000";

char lbl_80143B50[11] = 
    "g_tanr.msf\000";

char lbl_80143B5B[1] = 
    "\000";

char lbl_80143B5C[11] = 
    "g_poch.msf\000";

char lbl_80143B67[1] = 
    "\000";

char lbl_80143B68[11] = 
    "a_puri.msf\000";

char lbl_80143B73[1] = 
    "\000";

char lbl_80143B74[11] = 
    "a_bask.msf\000";

char lbl_80143B7F[1] = 
    "\000";

char lbl_80143B80[11] = 
    "a_nulp.msf\000";

char lbl_80143B8B[1] = 
    "\000";

char lbl_80143B8C[11] = 
    "a_pan1.msf\000";

char lbl_80143B97[1] = 
    "\000";

char lbl_80143B98[11] = 
    "a_pan2.msf\000";

char lbl_80143BA3[1] = 
    "\000";

char lbl_80143BA4[11] = 
    "a_him1.msf\000";

char lbl_80143BAF[1] = 
    "\000";

char lbl_80143BB0[11] = 
    "a_him2.msf\000";

char lbl_80143BBB[1] = 
    "\000";

char lbl_80143BBC[11] = 
    "a_iwa1.msf\000";

char lbl_80143BC7[1] = 
    "\000";

char lbl_80143BC8[11] = 
    "a_iwa2.msf\000";

char lbl_80143BD3[1] = 
    "\000";

char lbl_80143BD4[11] = 
    "a_tan1.msf\000";

char lbl_80143BDF[1] = 
    "\000";

char lbl_80143BE0[11] = 
    "a_tany.msf\000";

char lbl_80143BEB[1] = 
    "\000";

char lbl_80143BEC[11] = 
    "a_pen1.msf\000";

char lbl_80143BF7[1] = 
    "\000";

char lbl_80143BF8[11] = 
    "a_pen2.msf\000";

char lbl_80143C03[1] = 
    "\000";

char lbl_80143C04[11] = 
    "a_tam1.msf\000";

char lbl_80143C0F[1] = 
    "\000";

char lbl_80143C10[11] = 
    "a_tam2.msf\000";

char lbl_80143C1B[1] = 
    "\000";

char lbl_80143C1C[11] = 
    "a_adm1.msf\000";

char lbl_80143C27[1] = 
    "\000";

char lbl_80143C28[11] = 
    "a_adm2.msf\000";

char lbl_80143C33[1] = 
    "\000";

char lbl_80143C34[11] = 
    "a_boss.msf\000";

char lbl_80143C3F[1] = 
    "\000";

char lbl_80143C40[11] = 
    "a_king.msf\000";

char lbl_80143C4B[1] = 
    "\000";

char lbl_80143C4C[11] = 
    "a_booc.msf\000";

char lbl_80143C57[1] = 
    "\000";

char lbl_80143C58[11] = 
    "a_tanb.msf\000";

char lbl_80143C63[1] = 
    "\000";

char lbl_80143C64[11] = 
    "a_tanr.msf\000";

char lbl_80143C6F[1] = 
    "\000";

char lbl_80143C70[11] = 
    "a_poch.msf\000";

char lbl_80143C7B[1] = 
    "\000";

char lbl_80143C7C[11] = 
    "f_puri.msf\000";

char lbl_80143C87[1] = 
    "\000";

char lbl_80143C88[11] = 
    "f_bask.msf\000";

char lbl_80143C93[1] = 
    "\000";

char lbl_80143C94[11] = 
    "f_refe.msf\000";

char lbl_80143C9F[1] = 
    "\000";

char lbl_80143CA0[11] = 
    "f_pand.msf\000";

char lbl_80143CAB[1] = 
    "\000";

char lbl_80143CAC[11] = 
    "f_hime.msf\000";

char lbl_80143CB7[1] = 
    "\000";

char lbl_80143CB8[11] = 
    "f_iwao.msf\000";

char lbl_80143CC3[1] = 
    "\000";

char lbl_80143CC4[11] = 
    "f_tane.msf\000";

char lbl_80143CCF[1] = 
    "\000";

char lbl_80143CD0[11] = 
    "f_penr.msf\000";

char lbl_80143CDB[1] = 
    "\000";

char lbl_80143CDC[11] = 
    "f_poch.msf\000";

char lbl_80143CE7[1] = 
    "\000";

char lbl_80143CE8[11] = 
    "f_adam.msf\000";

char lbl_80143CF3[1] = 
    "\000";

char lbl_80143CF4[11] = 
    "f_boss.msf\000";

char lbl_80143CFF[1] = 
    "\000";

char lbl_80143D00[11] = 
    "f_supr.msf\000";

char lbl_80143D0B[1] = 
    "\000";

char lbl_80143D0C[11] = 
    "f_kusa.msf\000";

char lbl_80143D17[1] = 
    "\000";

char lbl_80143D18[11] = 
    "f_king.msf\000";

char lbl_80143D23[1] = 
    "\000";

char lbl_80143D24[11] = 
    "f_booc.msf\000";

char lbl_80143D2F[1] = 
    "\000";

char lbl_80143D30[11] = 
    "putera.msf\000";

char lbl_80143D3B[1] = 
    "\000";

char lbl_80143D3C[11] = 
    "sansyo.msf\000";

char lbl_80143D47[1] = 
    "\000";

char lbl_80143D48[12] = 
    "g_snake.msf\000";

char lbl_80143D54[12] = 
    "mammoth.msf\000";

char lbl_80143D60[12] = 
    "snowman.msf\000";

char lbl_80143D6C[12] = 
    "bigball.msf\000";

char lbl_80143D78[11] = 
    "kujira.msf\000";

char lbl_80143D83[1] = 
    "\000";

char lbl_80143D84[13] = 
    "gm_alien.msf\000";

char lbl_80143D91[3] = 
    "\000\000\000";

char lbl_80143D94[9] = 
    "gm_alien\000";

char lbl_80143D9D[3] = 
    "\000\000\000";

char lbl_80143DA0[13] = 
    "g_spider.msf\000";

char lbl_80143DAD[3] = 
    "\000\000\000";

char lbl_80143DB0[9] = 
    "g_spider\000";

char lbl_80143DB9[3] = 
    "\000\000\000";

char lbl_80143DBC[12] = 
    "f_snake.msf\000";

char lbl_80143DC8[12] = 
    "i_snake.msf\000";

char lbl_80143DD4[13] = 
    "i_spider.msf\000";

char lbl_80143DE1[3] = 
    "\000\000\000";

char lbl_80143DE4[9] = 
    "i_spider\000";

char lbl_80143DED[3] = 
    "\000\000\000";

char lbl_80143DF0[12] = 
    "s_snake.msf\000";

char lbl_80143DFC[13] = 
    "s_spider.msf\000";

char lbl_80143E09[3] = 
    "\000\000\000";

char lbl_80143E0C[9] = 
    "s_spider\000";

char lbl_80143E15[3] = 
    "\000\000\000";

char lbl_80143E18[13] = 
    "catapult.msf\000";

char lbl_80143E25[3] = 
    "\000\000\000";

char lbl_80143E28[13] = 
    "gashpong.msf\000";

char lbl_80143E35[3] = 
    "\000\000\000";

char lbl_80143E38[9] = 
    "hand.msf\000";

char lbl_80143E41[3] = 
    "\000\000\000";

char lbl_80143E44[11] = 
    "songs.pack\000";

char lbl_80143E4F[1] = 
    "\000";

char lbl_80143E50[12] = 
    "track01.adp\000";

char lbl_80143E5C[12] = 
    "track02.adp\000";

char lbl_80143E68[12] = 
    "track03.adp\000";

char lbl_80143E74[12] = 
    "track04.adp\000";

char lbl_80143E80[12] = 
    "track05.adp\000";

char lbl_80143E8C[12] = 
    "track06.adp\000";

char lbl_80143E98[12] = 
    "track07.adp\000";

char lbl_80143EA4[12] = 
    "track08.adp\000";

char lbl_80143EB0[12] = 
    "track09.adp\000";

char lbl_80143EBC[12] = 
    "track10.adp\000";

char lbl_80143EC8[12] = 
    "track11.adp\000";

char lbl_80143ED4[12] = 
    "track12.adp\000";

char lbl_80143EE0[12] = 
    "track13.adp\000";

char lbl_80143EEC[12] = 
    "track14.adp\000";

char lbl_80143EF8[17] = 
    "butin_only_1.adp\000";

char lbl_80143F09[3] = 
    "\000\000\000";

char lbl_80143F0C[17] = 
    "butin_only_2.adp\000";

char lbl_80143F1D[3] = 
    "\000\000\000";

char lbl_80143F20[18] = 
    "jyujyu_a_only.adp\000";

char lbl_80143F32[2] = 
    "\000\000";

char lbl_80143F34[18] = 
    "jyujyu_b_only.adp\000";

char lbl_80143F46[2] = 
    "\000\000";

char lbl_80143F48[12] = 
    "ogs-011.adp\000";

char lbl_80143F54[12] = 
    "ogs-021.adp\000";

char lbl_80143F60[12] = 
    "ogs-032.adp\000";

char lbl_80143F6C[12] = 
    "ogs-042.adp\000";

char lbl_80143F78[12] = 
    "ogs-052.adp\000";

char lbl_80143F84[12] = 
    "ogs-062.adp\000";

char lbl_80143F90[12] = 
    "ogs-072.adp\000";

char lbl_80143F9C[12] = 
    "ogs-082.adp\000";

char lbl_80143FA8[12] = 
    "ogs-091.adp\000";

char lbl_80143FB4[12] = 
    "ogs-102.adp\000";

char lbl_80143FC0[12] = 
    "ogs-112.adp\000";

char lbl_80143FCC[12] = 
    "ogs-122.adp\000";

char lbl_80143FD8[12] = 
    "ogs-132.adp\000";

char lbl_80143FE4[12] = 
    "ogs-142.adp\000";

char lbl_80143FF0[12] = 
    "ogs-151.adp\000";

char lbl_80143FFC[12] = 
    "ogs-161.adp\000";

char lbl_80144008[12] = 
    "ogs-172.adp\000";

char lbl_80144014[12] = 
    "ogs-182.adp\000";

char lbl_80144020[12] = 
    "ogs-192.adp\000";

char lbl_8014402C[12] = 
    "ogs-202.adp\000";

char lbl_80144038[12] = 
    "ogs-212.adp\000";

char lbl_80144044[11] = 
    "ptb-01.adp\000";

char lbl_8014404F[1] = 
    "\000";

char lbl_80144050[11] = 
    "ptb-05.adp\000";

char lbl_8014405B[1] = 
    "\000";

char lbl_8014405C[11] = 
    "ptb-06.adp\000";

char lbl_80144067[1] = 
    "\000";

char lbl_80144068[9] = 
    "talk.adp\000";

char lbl_80144071[3] = 
    "\000\000\000";

char lbl_80144074[11] = 
    "tnb-01.adp\000";

char lbl_8014407F[1] = 
    "\000";

char lbl_80144080[19] = 
    "basuket-ufo-01.adp\000";

char lbl_80144093[1] = 
    "\000";

char lbl_80144094[19] = 
    "basuket-ufo-02.adp\000";

char lbl_801440A7[1] = 
    "\000";

char lbl_801440A8[19] = 
    "basuket-ufo-03.adp\000";

char lbl_801440BB[1] = 
    "\000";

char lbl_801440BC[19] = 
    "basuket-ufo-04.adp\000";

char lbl_801440CF[1] = 
    "\000";

char lbl_801440D0[19] = 
    "basuket-ufo-05.adp\000";

char lbl_801440E3[1] = 
    "\000";

char lbl_801440E4[15] = 
    "nurupon-10.adp\000";

char lbl_801440F3[1] = 
    "\000";

char lbl_801440F4[15] = 
    "nurupon-11.adp\000";

char lbl_80144103[1] = 
    "\000";

char lbl_80144104[15] = 
    "nurupon-12.adp\000";

char lbl_80144113[1] = 
    "\000";

char lbl_80144114[15] = 
    "nurupon-17.adp\000";

char lbl_80144123[1] = 
    "\000";

char lbl_80144124[16] = 
    "nurupon-222.adp\000";

char lbl_80144134[16] = 
    "nurupon-242.adp\000";

char lbl_80144144[11] = 
    "dhb-04.adp\000";

char lbl_8014414F[1] = 
    "\000";

char lbl_80144150[11] = 
    "gzk_01.adp\000";

char lbl_8014415B[1] = 
    "\000";

char lbl_8014415C[11] = 
    "prb-01.adp\000";

char lbl_80144167[1] = 
    "\000";

char lbl_80144168[14] = 
    "01pa_talk.adp\000";

char lbl_80144176[2] = 
    "\000\000";

char lbl_80144178[14] = 
    "02hi_talk.adp\000";

char lbl_80144186[2] = 
    "\000\000";

char lbl_80144188[15] = 
    "07ob1_talk.adp\000";

char lbl_80144197[1] = 
    "\000";

char lbl_80144198[15] = 
    "19_bo_talk.adp\000";

char lbl_801441A7[1] = 
    "\000";

char lbl_801441A8[14] = 
    "ouc_01_01.adp\000";

char lbl_801441B6[2] = 
    "\000\000";

char lbl_801441B8[14] = 
    "ouc_01_02.adp\000";

char lbl_801441C6[2] = 
    "\000\000";

char lbl_801441C8[14] = 
    "ouc_01_03.adp\000";

char lbl_801441D6[2] = 
    "\000\000";

char lbl_801441D8[14] = 
    "ouc_01_04.adp\000";

char lbl_801441E6[2] = 
    "\000\000";

char lbl_801441E8[14] = 
    "ouc_02_01.adp\000";

char lbl_801441F6[2] = 
    "\000\000";

char lbl_801441F8[14] = 
    "ouc_02_02.adp\000";

char lbl_80144206[2] = 
    "\000\000";

char lbl_80144208[14] = 
    "ouc_02_03.adp\000";

char lbl_80144216[2] = 
    "\000\000";

char lbl_80144218[14] = 
    "ouc_02_04.adp\000";

char lbl_80144226[2] = 
    "\000\000";

char lbl_80144228[14] = 
    "ouc_02_05.adp\000";

char lbl_80144236[2] = 
    "\000\000";

char lbl_80144238[14] = 
    "ouc_02_06.adp\000";

char lbl_80144246[2] = 
    "\000\000";

char lbl_80144248[16] = 
    "movie/01_en.thp\000";

char lbl_80144258[16] = 
    "movie/03_en.thp\000";

char lbl_80144268[16] = 
    "movie/02_en.thp\000";

char lbl_80144278[16] = 
    "movie/05_en.thp\000";

char lbl_80144288[16] = 
    "movie/06_en.thp\000";

char lbl_80144298[16] = 
    "movie/09_en.thp\000";

char lbl_801442A8[16] = 
    "movie/10_en.thp\000";

char lbl_801442B8[16] = 
    "movie/11_en.thp\000";

char lbl_801442C8[16] = 
    "movie/12_en.thp\000";

char lbl_801442D8[16] = 
    "movie/07_en.thp\000";

char lbl_801442E8[16] = 
    "movie/08_en.thp\000";

char lbl_801442F8[16] = 
    "movie/13_en.thp\000";

char lbl_80144308[16] = 
    "movie/14_en.thp\000";

char lbl_80144318[16] = 
    "movie/15_en.thp\000";

char lbl_80144328[16] = 
    "movie/16_en.thp\000";

char lbl_80144338[16] = 
    "movie/17_en.thp\000";

char lbl_80144348[16] = 
    "movie/18_en.thp\000";

char lbl_80144358[16] = 
    "movie/19_en.thp\000";

char lbl_80144368[16] = 
    "movie/22_en.thp\000";

char lbl_80144378[16] = 
    "movie/23_en.thp\000";

char lbl_80144388[16] = 
    "movie/20_en.thp\000";

char lbl_80144398[16] = 
    "movie/24_en.thp\000";

char lbl_801443A8[13] = 
    "movie/30.thp\000";

char lbl_801443B5[3] = 
    "\000\000\000";

char lbl_801443B8[13] = 
    "movie/31.thp\000";

char lbl_801443C5[3] = 
    "\000\000\000";

char lbl_801443C8[13] = 
    "movie/32.thp\000";

char lbl_801443D5[3] = 
    "\000\000\000";

char lbl_801443D8[13] = 
    "movie/33.thp\000";

char lbl_801443E5[3] = 
    "\000\000\000";

char lbl_801443E8[13] = 
    "movie/34.thp\000";

char lbl_801443F5[3] = 
    "\000\000\000";

char lbl_801443F8[13] = 
    "movie/35.thp\000";

char lbl_80144405[3] = 
    "\000\000\000";

char lbl_80144408[16] = 
    "movie/36_en.thp\000";

char lbl_80144418[16] = 
    "movie/37_en.thp\000";

char lbl_80144428[18] = 
    "movie/kerodp1.thp\000";

char lbl_8014443A[2] = 
    "\000\000";

char lbl_8014443C[18] = 
    "movie/kerodp7.thp\000";

char lbl_8014444E[2] = 
    "\000\000";

char lbl_80144450[10] = 
    "demo0.cat\000";

char lbl_8014445A[2] = 
    "\000\000";

char lbl_8014445C[10] = 
    "demo1.cat\000";

char lbl_80144466[2] = 
    "\000\000";

char lbl_80144468[10] = 
    "demo2.cat\000";

char lbl_80144472[2] = 
    "\000\000";

char lbl_80144474[10] = 
    "demo3.cat\000";

char lbl_8014447E[2] = 
    "\000\000";

char lbl_80144480[10] = 
    "demo4.cat\000";

char lbl_8014448A[2] = 
    "\000\000";

char lbl_8014448C[10] = 
    "demo5.cat\000";

char lbl_80144496[2] = 
    "\000\000";

char lbl_80144498[10] = 
    "demo6.cat\000";

char lbl_801444A2[2] = 
    "\000\000";

char lbl_801444A4[10] = 
    "demo7.cat\000";

char lbl_801444AE[2] = 
    "\000\000";

char lbl_801444B0[10] = 
    "demo8.cat\000";

char lbl_801444BA[2] = 
    "\000\000";

char lbl_801444BC[10] = 
    "demo9.cat\000";

char lbl_801444C6[2] = 
    "\000\000";

char lbl_801444C8[11] = 
    "demo10.cat\000";

char lbl_801444D3[1] = 
    "\000";

char lbl_801444D4[11] = 
    "demo11.cat\000";

char lbl_801444DF[1] = 
    "\000";

char lbl_801444E0[11] = 
    "demo12.cat\000";

char lbl_801444EB[1] = 
    "\000";

char lbl_801444EC[11] = 
    "demo13.cat\000";

char lbl_801444F7[1] = 
    "\000";

char lbl_801444F8[11] = 
    "demo14.cat\000";

char lbl_80144503[1] = 
    "\000";

char lbl_80144504[11] = 
    "demo15.cat\000";

char lbl_8014450F[1] = 
    "\000";

char lbl_80144510[11] = 
    "demo16.cat\000";

char lbl_8014451B[1] = 
    "\000";

char lbl_8014451C[11] = 
    "demo17.cat\000";

char lbl_80144527[1] = 
    "\000";

char lbl_80144528[11] = 
    "demo18.cat\000";

char lbl_80144533[1] = 
    "\000";

char lbl_80144534[11] = 
    "demo19.cat\000";

char lbl_8014453F[1] = 
    "\000";

char lbl_80144540[11] = 
    "demo20.cat\000";

char lbl_8014454B[1] = 
    "\000";

char lbl_8014454C[11] = 
    "demo21.cat\000";

char lbl_80144557[1] = 
    "\000";

char lbl_80144558[11] = 
    "demo22.cat\000";

char lbl_80144563[5] = 
    "\000\000\000\000\000";

Vec lbl_80144568 = {0.0f, 0.0f, 0.0f};

Vec lbl_80144574 = {0.0f, 0.0f, 0.0f};

/* ケルケロン\r\rヤシのしげった　もりのほし\rいろんなどうぶつくらしてる */
char lbl_80144580[68] = 
    "\x83P\x83\x8B\x83P\x83\x8D\x83\x93\015\015\x83\x84\x83V\x82\xCC\x82\xB5\x82\xB0\x82\xC1\x82\xBD\x81@\x82\xE0\x82\xE8\x82\xCC\x82\xD9\x82\xB5\015\x82\xA2\x82\xEB\x82\xF1\x82\xC8\x82"
    "\xC7\x82\xA4\x82\xD4\x82\xC2\x82\xAD\x82\xE7\x82\xB5\x82\xC4\x82\xE9\000\000\000";

/* ガマドラド\r\rようがんドロドロいわのほし\rおばけでるかも　こわいかも */
char lbl_801445C4[68] = 
    "\x83K\x83}\x83h\x83\x89\x83h\015\015\x82\xE6\x82\xA4\x82\xAA\x82\xF1\x83h\x83\x8D\x83h\x83\x8D\x82\xA2\x82\xED\x82\xCC\x82\xD9\x82\xB5\015\x82\xA8\x82\xCE\x82\xAF\x82\xC5\x82"
    "\xE9\x82\xA9\x82\xE0\x81@\x82\xB1\x82\xED\x82\xA2\x82\xA9\x82\xE0\000\000\000";

/* パッピンペットン\r\rビルやこうじょうならんでる\rきかいじかけの　メカのほし */
char lbl_80144608[72] = 
    "\x83p\x83" "b\x83s\x83\x93\x83y\x83" "b\x83g\x83\x93\015\015\x83r\x83\x8B\x82\xE2\x82\xB1\x82\xA4\x82\xB6\x82\xE5\x82\xA4\x82\xC8\x82\xE7\x82\xF1\x82\xC5\x82\xE9\015\x82\xAB\x82"
    "\xA9\x82\xA2\x82\xB6\x82\xA9\x82\xAF\x82\xCC\x81@\x83\x81\x83J\x82\xCC\x82\xD9\x82\xB5\000";

/* スルスノース\r\rゆきとこおりの　さむいほし\rつるつるすべってたいへんだ */
char lbl_80144650[68] = 
    "\x83X\x83\x8B\x83X\x83m\x81[\x83X\015\015\x82\xE4\x82\xAB\x82\xC6\x82\xB1\x82\xA8\x82\xE8\x82\xCC\x81@\x82\xB3\x82\xDE\x82\xA2\x82\xD9\x82\xB5\015\x82\xC2\x82\xE9\x82\xC2\x82"
    "\xE9\x82\xB7\x82\xD7\x82\xC1\x82\xC4\x82\xBD\x82\xA2\x82\xD6\x82\xF1\x82\xBE\000";

/* ヒプノモスせいだん\r\rいろんなほしが　あつまって\rふしぎなことが　おきるかも */
char lbl_80144694[76] = 
    "\x83q\x83v\x83m\x83\x82\x83X\x82\xB9\x82\xA2\x82\xBE\x82\xF1\015\015\x82\xA2\x82\xEB\x82\xF1\x82\xC8\x82\xD9\x82\xB5\x82\xAA\x81@\x82\xA0\x82\xC2\x82\xDC\x82\xC1\x82\xC4\015\x82"
    "\xD3\x82\xB5\x82\xAC\x82\xC8\x82\xB1\x82\xC6\x82\xAA\x81@\x82\xA8\x82\xAB\x82\xE9\x82\xA9\x82\xE0\000\000\000";

char lbl_801446E0[83] = 
    "Ribbetopia\015\015A planet covered with \015a forest of p"
    "alms. Home\015to many animal species.\000";

char lbl_80144733[1] = 
    "\000";

char lbl_80144734[101] = 
    "Planet Lavatron\015\015A rocky planet with lots of\015hot"
    " lava. It can be scary. \015You might run into a gh"
    "ost.\000";

char lbl_80144799[3] = 
    "\000\000\000";

char lbl_8014479C[81] = 
    "Planet Techtron\015\015A planet run by machines.\015It's "
    "full of buildings and\015factories.\000";

char lbl_801447ED[3] = 
    "\000\000\000";

char lbl_801447F0[89] = 
    "Planet Frosticle\015\015A snowy, icy planet.\015It's very"
    " slippery - a tough\015place to get around.\000";

char lbl_80144849[3] = 
    "\000\000\000";

char lbl_8014484C[72] = 
    "Hypnotron\015\015A galaxy of stars. You may\015encounter "
    "something\015amazing here.\000";

char lbl_80144894[75] = 
    "Ribbetopia\015\015Planeta cubierto de \015palmeras y habi"
    "tado por \015muchos animales.\000";

char lbl_801448DF[1] = 
    "\000";

char lbl_801448E0[97] = 
    "Planeta Lavatron\015\015Planeta rocoso, lleno de\015lava "
    "caliente. Da un poco\015de miedo por sus fantasmas."
    "\000";

char lbl_80144941[3] = 
    "\000\000\000";

char lbl_80144944[76] = 
    "Planeta Techtron\015\015Gobernado por m\341quinas.\015Lleno "
    "de edificios y\015f\341bricas.\000\000\000\000";

char lbl_80144990[92] = 
    "Planeta Frosticle\015\015Planeta de nieve y hielo.\015Cue"
    "sta andar por aqu\355 \015porque resbala mucho.\000\000\000";

char lbl_801449EC[76] = 
    "Hypnotron\015\015Galaxia de estrellas. Te\015encontrar\341s "
    "cosas\015alucinantes por aqu\355.\000";

char lbl_80144A38[92] = 
    "Ribbetopia\015\015Une plan\350te recouverte de\015palmiers. "
    "Elle abrite de\015nombreuses esp\350ces animales.\000";

char lbl_80144A94[92] = 
    "Lavatron\015\015Une plan\350te rocheuse pleine\015de lave br"
    "\373lante. On peut y\015rencontrer des fant\364mes.\000\000";

char lbl_80144AF0[92] = 
    "Techtron\015\015Une plan\350te dirig\351e par les\015machines. "
    "Elle est remplie\015d'immeubles et d'usines.\000\000\000";

char lbl_80144B4C[72] = 
    "Frosticle\015\015C'est une plan\350te tout en\015neige et en"
    " glace, tr\350s\015glissante.\000";

char lbl_80144B94[92] = 
    "Hypnotron\015\015Une galaxie d'\351toiles. Tu y\015rencontre"
    "ras peut-\352tre\015quelque chose d'incroyable.\000\000\000";

char lbl_80144BF0[88] = 
    "Ribbetopia\015\015Ein Planet, der von einem\015Palmenwald"
    " bedeckt ist.\015Heimat vieler Tierarten. \000";

char lbl_80144C48[100] = 
    "Planet Lavatron\015\015Ein steiniger Planet voller\015hei"
    "\337er Lava. Hier kann man\015gruselige Geister treffe"
    "n.\000\000";

char lbl_80144CAC[80] = 
    "Planet Techtron\015\015Ein Planet der Maschinen.\015Er is"
    "t voller Geb\344ude\015und Fabriken.\000\000";

char lbl_80144CFC[101] = 
    "Planet Frostikel\015\015Ein Schnee- und Eis-Planet.\015Es"
    " ist sehr rutschig hier,\015man kommt nur schwer vo"
    "ran.\000";

char lbl_80144D61[3] = 
    "\000\000\000";

char lbl_80144D64[93] = 
    "Hypnotron\015\015Eine Galaxie voller Sterne.\015Hier kann"
    "st du vielleicht\015etwas Besonderes entdecken.\000";

char lbl_80144DC1[3] = 
    "\000\000\000";

char lbl_80144DC4[80] = 
    "Ribbetopia\015\015Un pianeta ricoperto da\015foreste di p"
    "alme, con\015molte specie animali.\000";

char lbl_80144E14[104] = 
    "Planeta Lavatron\015\015Un pianeta roccioso ricco\015di l"
    "ava fusa. Pu\362 far paura.\015Puoi incontrare un fant"
    "asma.\000\000\000";

char lbl_80144E7C[83] = 
    "Planeta Techtron\015\015Un pianeta governato da\015macchi"
    "ne e ricco di\015edifici e fabbriche.\000";

char lbl_80144ECF[1] = 
    "\000";

char lbl_80144ED0[96] = 
    "Pianeta Geloghiaccio\015\015Un pianeta gelido, innevat"
    "o.\015Si scivola facilmente,\015muoversi \350 difficile.\000";

char lbl_80144F30[80] = 
    "Ipnotron\015\015Una galassia di stelle.\015Qui potrai tro"
    "vare qualcosa\015di straordinario.\000";

/* プリプリ */
char lbl_80144F80[12] = 
    "\x83v\x83\x8A\x83v\x83\x8A\000\000\000\000";

/* バスケットくん */
char lbl_80144F8C[16] = 
    "\x83o\x83X\x83P\x83" "b\x83g\x82\xAD\x82\xF1\000\000";

/* ぬるぽん */
char lbl_80144F9C[12] = 
    "\x82\xCA\x82\xE9\x82\xDB\x82\xF1\000\000\000\000";

/* ペイペイ */
char lbl_80144FA8[12] = 
    "\x83y\x83" "C\x83y\x83" "C\000\000\000\000";

/* ペイペイ２ */
char lbl_80144FB4[12] = 
    "\x83y\x83" "C\x83y\x83" "C\x82Q\000\000";

/* ダルひめ */
char lbl_80144FC0[12] = 
    "\x83_\x83\x8B\x82\xD0\x82\xDF\000\000\000\000";

/* ダルひめ２ */
char lbl_80144FCC[12] = 
    "\x83_\x83\x8B\x82\xD0\x82\xDF\x82Q\000\000";

/* ゴルゴンゾーラ */
char lbl_80144FD8[16] = 
    "\x83S\x83\x8B\x83S\x83\x93\x83]\x81[\x83\x89\000\000";

/* ゴルゴンゾーラ２ */
char lbl_80144FE8[20] = 
    "\x83S\x83\x8B\x83S\x83\x93\x83]\x81[\x83\x89\x82Q\000\000\000\000";

/* グー・チョキ・パー */
char lbl_80144FFC[20] = 
    "\x83O\x81[\x81" "E\x83`\x83\x87\x83L\x81" "E\x83p\x81[\000\000";

/* ペンギンロボ */
char lbl_80145010[16] = 
    "\x83y\x83\x93\x83M\x83\x93\x83\x8D\x83{\000\000\000\000";

/* ペンギンロボ２ */
char lbl_80145020[16] = 
    "\x83y\x83\x93\x83M\x83\x93\x83\x8D\x83{\x82Q\000\000";

/* ポチ＋タマ */
char lbl_80145030[12] = 
    "\x83|\x83`\x81{\x83^\x83}\000\000";

/* ポチ＋タマ２ */
char lbl_8014503C[16] = 
    "\x83|\x83`\x81{\x83^\x83}\x82Q\000\000\000\000";

/* アダムスキ */
char lbl_8014504C[12] = 
    "\x83" "A\x83_\x83\x80\x83X\x83L\000\000";

/* アダムスキ２ */
char lbl_80145058[16] = 
    "\x83" "A\x83_\x83\x80\x83X\x83L\x82Q\000\000\000\000";

/* ガシャポン・ムック */
char lbl_80145068[20] = 
    "\x83K\x83V\x83\x83\x83|\x83\x93\x81" "E\x83\x80\x83" "b\x83N\000\000";

/* おうさま */
char lbl_8014507C[12] = 
    "\x82\xA8\x82\xA4\x82\xB3\x82\xDC\000\000\000\000";

/* ブーチン */
char lbl_80145088[12] = 
    "\x83u\x81[\x83`\x83\x93\000\000\000\000";

char lbl_80145094[10] = 
    "Pan-Pan 2\000";

char lbl_8014509E[2] = 
    "\000\000";

char lbl_801450A0[15] = 
    "Princess Tippi\000";

char lbl_801450AF[1] = 
    "\000";

char lbl_801450B0[17] = 
    "Princess Tippi 2\000";

char lbl_801450C1[3] = 
    "\000\000\000";

char lbl_801450C4[17] = 
    "Pepe Pappy Papoo\000";

char lbl_801450D5[3] = 
    "\000\000\000";

char lbl_801450D8[14] = 
    "Sir Waddlelot\000";

char lbl_801450E6[2] = 
    "\000\000";

char lbl_801450E8[16] = 
    "Sir Waddlelot 2\000";

char lbl_801450F8[14] = 
    "Sparky&Whoosh\000";

char lbl_80145106[2] = 
    "\000\000";

char lbl_80145108[16] = 
    "Sparky&Whoosh 2\000";

char lbl_80145118[11] = 
    "Gumbah-Goo\000";

char lbl_80145123[1] = 
    "\000";

char lbl_80145124[17] = 
    "King Hippity-Hop\000";

char lbl_80145135[3] = 
    "\000\000\000";

char lbl_80145138[14] = 
    "Captain Oinka\000";

char lbl_80145146[2] = 
    "\000\000";

char lbl_80145148[15] = 
    "Princesa Tippi\000";

char lbl_80145157[1] = 
    "\000";

char lbl_80145158[17] = 
    "Princesa Tippi 2\000";

char lbl_80145169[3] = 
    "\000\000\000";

char lbl_8014516C[16] = 
    "Rey Hippity-Hop\000";

char lbl_8014517C[16] = 
    "Capit\341n Oinka\000\000\000";

char lbl_8014518C[16] = 
    "Princesse Tippi\000";

char lbl_8014519C[18] = 
    "Princesse Tippi 2\000";

char lbl_801451AE[2] = 
    "\000\000";

char lbl_801451B0[16] = 
    "P\351p\351 Papy Papou\000";

char lbl_801451C0[13] = 
    "Sir Dandelot\000";

char lbl_801451CD[3] = 
    "\000\000\000";

char lbl_801451D0[15] = 
    "Sir Dandelot 2\000";

char lbl_801451DF[1] = 
    "\000";

char lbl_801451E0[16] = 
    "Hippity-Hop 1er\000";

char lbl_801451F0[16] = 
    "Capitaine Oinka\000";

char lbl_80145200[17] = 
    "Prinzessin Tippi\000";

char lbl_80145211[3] = 
    "\000\000\000";

char lbl_80145214[19] = 
    "Prinzessin Tippi 2\000";

char lbl_80145227[1] = 
    "\000";

char lbl_80145228[15] = 
    "Sir Watschelot\000";

char lbl_80145237[1] = 
    "\000";

char lbl_80145238[17] = 
    "Sir Watschelot 2\000";

char lbl_80145249[3] = 
    "\000\000\000";

char lbl_8014524C[20] = 
    "K\366nig Hippety-Hop\000\000\000";

char lbl_80145260[16] = 
    "Kapit\344n Oinka\000\000\000";

char lbl_80145270[15] = 
    "Princip. Tippi\000";

char lbl_8014527F[1] = 
    "\000";

char lbl_80145280[17] = 
    "Princip. Tippi 2\000";

char lbl_80145291[3] = 
    "\000\000\000";

char lbl_80145294[11] = 
    "Re Pon-pon\000";

char lbl_8014529F[1] = 
    "\000";

char lbl_801452A0[14] = 
    "Capitan Oinka\000";

char lbl_801452AE[2] = 
    "\000\000";

/* スロットAにメモリーカードがささっていません。正しくさされているか確認してください。 */
char lbl_801452B0[84] = 
    "\x83X\x83\x8D\x83" "b\x83gA\x82\xC9\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xAA\x82\xB3\x82\xB3\x82\xC1\x82\xC4\x82\xA2\x82\xDC\x82\xB9\x82\xF1\x81" "B\x90\xB3\x82"
    "\xB5\x82\xAD\x82\xB3\x82\xB3\x82\xEA\x82\xC4\x82\xA2\x82\xE9\x82\xA9\x8Am\x94" "F\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\000";

/* スロットAのメモリーカードはデータがこわれているので初期化が必要です。初期化してもよろしいですか？ */
char lbl_80145304[100] = 
    "\x83X\x83\x8D\x83" "b\x83gA\x82\xCC\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xCD\x83" "f\x81[\x83^\x82\xAA\x82\xB1\x82\xED\x82\xEA\x82\xC4\x82\xA2\x82\xE9\x82"
    "\xCC\x82\xC5\x8F\x89\x8A\xFA\x89\xBB\x82\xAA\x95K\x97v\x82\xC5\x82\xB7\x81" "B\x8F\x89\x8A\xFA\x89\xBB\x82\xB5\x82\xC4\x82\xE0\x82\xE6\x82\xEB\x82\xB5\x82\xA2\x82\xC5\x82\xB7\x82\xA9\x81"
    "H\000\000\000";

/* スロットAのメモリーカードのケロケロキングＤＸのセーブデータはこわれています。削除してもよろしいですか？ */
char lbl_80145368[104] = 
    "\x83X\x83\x8D\x83" "b\x83gA\x82\xCC\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xCC\x83P\x83\x8D\x83P\x83\x8D\x83L\x83\x93\x83O\x82" "c\x82w\x82\xCC\x83"
    "Z\x81[\x83u\x83" "f\x81[\x83^\x82\xCD\x82\xB1\x82\xED\x82\xEA\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81" "B\x8D\xED\x8F\x9C\x82\xB5\x82\xC4\x82\xE0\x82\xE6\x82\xEB\x82\xB5\x82\xA2\x82"
    "\xC5\x82\xB7\x82\xA9\x81H\000";

/* スロットAのメモリーカードはこわれているので使用できません。 */
char lbl_801453D0[60] = 
    "\x83X\x83\x8D\x83" "b\x83gA\x82\xCC\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xCD\x82\xB1\x82\xED\x82\xEA\x82\xC4\x82\xA2\x82\xE9\x82\xCC\x82\xC5\x8Eg\x97p\x82"
    "\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x81" "B\000";

/* スロットAにはメモリーカード以外のものがささっています。 */
char lbl_8014540C[56] = 
    "\x83X\x83\x8D\x83" "b\x83gA\x82\xC9\x82\xCD\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x88\xC8\x8AO\x82\xCC\x82\xE0\x82\xCC\x82\xAA\x82\xB3\x82\xB3\x82\xC1\x82\xC4\x82"
    "\xA2\x82\xDC\x82\xB7\x81" "B\000";

/* スロットAのメモリーカードは容量不足ですセーブは２ファイル４ブロックの空きが必要です。メモリーカード内容を整理するには本体のメモリーカード画面で行なって下さい */
char lbl_80145444[160] = 
    "\x83X\x83\x8D\x83" "b\x83gA\x82\xCC\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xCD\x97" "e\x97\xCA\x95s\x91\xAB\x82\xC5\x82\xB7\x83Z\x81[\x83u\x82\xCD\x82"
    "Q\x83t\x83@\x83" "C\x83\x8B\x82S\x83u\x83\x8D\x83" "b\x83N\x82\xCC\x8B\xF3\x82\xAB\x82\xAA\x95K\x97v\x82\xC5\x82\xB7\x81" "B\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81"
    "[\x83h\x93\xE0\x97" "e\x82\xF0\x90\xAE\x97\x9D\x82\xB7\x82\xE9\x82\xC9\x82\xCD\x96{\x91\xCC\x82\xCC\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x89\xE6\x96\xCA\x82\xC5\x8D"
    "s\x82\xC8\x82\xC1\x82\xC4\x89\xBA\x82\xB3\x82\xA2\000\000\000";

/* スロットAのメモリーカードを初期化しています… */
char lbl_801454E4[48] = 
    "\x83X\x83\x8D\x83" "b\x83gA\x82\xCC\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xF0\x8F\x89\x8A\xFA\x89\xBB\x82\xB5\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81" "c\000\000\000";

/* このまま始めた場合、ゲームをセーブできません。よろしいですか？ */
char lbl_80145514[64] = 
    "\x82\xB1\x82\xCC\x82\xDC\x82\xDC\x8En\x82\xDF\x82\xBD\x8F\xEA\x8D\x87\x81" "A\x83Q\x81[\x83\x80\x82\xF0\x83Z\x81[\x83u\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x81" "B\x82\xE6"
    "\x82\xEB\x82\xB5\x82\xA2\x82\xC5\x82\xB7\x82\xA9\x81H\000\000";

/* スロットAのメモリーカードにケロケロキングＤＸのセーブデータを作成しますか？ */
char lbl_80145554[76] = 
    "\x83X\x83\x8D\x83" "b\x83gA\x82\xCC\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xC9\x83P\x83\x8D\x83P\x83\x8D\x83L\x83\x93\x83O\x82" "c\x82w\x82\xCC\x83"
    "Z\x81[\x83u\x83" "f\x81[\x83^\x82\xF0\x8D\xEC\x90\xAC\x82\xB5\x82\xDC\x82\xB7\x82\xA9\x81H\000";

/* データのセーブに失敗しました。 */
char lbl_801455A0[32] = 
    "\x83" "f\x81[\x83^\x82\xCC\x83Z\x81[\x83u\x82\xC9\x8E\xB8\x94s\x82\xB5\x82\xDC\x82\xB5\x82\xBD\x81" "B\000\000";

/* ケロケロキングＤＸのセーブデータを消去します。よろしいですか？ */
char lbl_801455C0[64] = 
    "\x83P\x83\x8D\x83P\x83\x8D\x83L\x83\x93\x83O\x82" "c\x82w\x82\xCC\x83Z\x81[\x83u\x83" "f\x81[\x83^\x82\xF0\x8F\xC1\x8B\x8E\x82\xB5\x82\xDC\x82\xB7\x81" "B\x82\xE6"
    "\x82\xEB\x82\xB5\x82\xA2\x82\xC5\x82\xB7\x82\xA9\x81H\000\000";

/* データの削除に失敗しました。 */
char lbl_80145600[32] = 
    "\x83" "f\x81[\x83^\x82\xCC\x8D\xED\x8F\x9C\x82\xC9\x8E\xB8\x94s\x82\xB5\x82\xDC\x82\xB5\x82\xBD\x81" "B\000\000\000\000";

/* スロットAのメモリーカードの初期化に失敗しました。 */
char lbl_80145620[52] = 
    "\x83X\x83\x8D\x83" "b\x83gA\x82\xCC\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xCC\x8F\x89\x8A\xFA\x89\xBB\x82\xC9\x8E\xB8\x94s\x82\xB5\x82\xDC\x82\xB5\x82\xBD\x81"
    "B\000\000\000";

/* スロットAのメモリーカードには別のケロケロキングＤＸのセーブデータがあります。上書きしてもよろしいですか？ */
char lbl_80145654[108] = 
    "\x83X\x83\x8D\x83" "b\x83gA\x82\xCC\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xC9\x82\xCD\x95\xCA\x82\xCC\x83P\x83\x8D\x83P\x83\x8D\x83L\x83\x93\x83O\x82"
    "c\x82w\x82\xCC\x83Z\x81[\x83u\x83" "f\x81[\x83^\x82\xAA\x82\xA0\x82\xE8\x82\xDC\x82\xB7\x81" "B\x8F\xE3\x8F\x91\x82\xAB\x82\xB5\x82\xC4\x82\xE0\x82\xE6\x82\xEB\x82\xB5\x82"
    "\xA2\x82\xC5\x82\xB7\x82\xA9\x81H\000\000\000";

/* データをセーブしています。メモリーカードや本体のパワーボタンにさわらないでください。 */
char lbl_801456C0[88] = 
    "\x83" "f\x81[\x83^\x82\xF0\x83Z\x81[\x83u\x82\xB5\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81" "B\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xE2\x96{\x91\xCC\x82\xCC"
    "\x83p\x83\x8F\x81[\x83{\x83^\x83\x93\x82\xC9\x82\xB3\x82\xED\x82\xE7\x82\xC8\x82\xA2\x82\xC5\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\000\000\000\000";

/* スロットAのメモリーカードにケロケロキングＤＸのデータをセーブします。よろしいですか？ */
char lbl_80145718[88] = 
    "\x83X\x83\x8D\x83" "b\x83gA\x82\xCC\x83\x81\x83\x82\x83\x8A\x81[\x83J\x81[\x83h\x82\xC9\x83P\x83\x8D\x83P\x83\x8D\x83L\x83\x93\x83O\x82" "c\x82w\x82\xCC\x83"
    "f\x81[\x83^\x82\xF0\x83Z\x81[\x83u\x82\xB5\x82\xDC\x82\xB7\x81" "B\x82\xE6\x82\xEB\x82\xB5\x82\xA2\x82\xC5\x82\xB7\x82\xA9\x81H\000\000\000";

char lbl_80145770[58] = 
    "There is no Memory Card in Slot A.\015Cannot save g"
    "ame data.\000";

char lbl_801457AA[2] = 
    "\000\000";

char lbl_801457AC[100] = 
    "The Memory Card in Slot A\015contains corrupted dat"
    "a and\015needs to be formatted.\015Do you want to form"
    "at\?\000";

char lbl_80145810[135] = 
    "The Ribbit King save file on the\015Memory Card in "
    "Slot A is corrupted.\015All previously saved data w"
    "ill be\015deleted. Do you want to delete\?\000";

char lbl_80145897[1] = 
    "\000";

char lbl_80145898[108] = 
    "The Memory Card in Slot A\015is damaged and cannot "
    "be used.\015Please insert a different Memory\015Card i"
    "nto Slot A.\000";

char lbl_80145904[92] = 
    "The device in Memory Card Slot A\015is not supporte"
    "d. Please insert a\015Memory Card into Slot A.\000";

char lbl_80145960[299] = 
    "Not enough free space on the Memory\015Card in Slot"
    " A. To save your game, at\015least 1 file and 2 blo"
    "cks and an extra\0151 file and 2 blocks are require"
    "d to\015overwrite. Existing files may be loaded\015but"
    " not overwritten. Insert another\015Memory Card int"
    "o Slot A or press the\015A Button to continue witho"
    "ut saving.\000";

char lbl_80145A8B[1] = 
    "\000";

char lbl_80145A8C[34] = 
    "Formatting Memory Card in Slot A.\000";

char lbl_80145AAE[2] = 
    "\000\000";

char lbl_80145AB0[52] = 
    "Once you start the game,\015you won't be able to sa"
    "ve.\000";

char lbl_80145AE4[77] = 
    "Do you want to save your\015Ribbit King game data o"
    "n the\015Memory Card in Slot A\?\000";

char lbl_80145B31[3] = 
    "\000\000\000";

char lbl_80145B34[45] = 
    "Save failed. Press the A Button\015to continue.\000";

char lbl_80145B61[3] = 
    "\000\000\000";

char lbl_80145B64[29] = 
    "Erase Ribbit King save data\?\000";

char lbl_80145B81[3] = 
    "\000\000\000";

char lbl_80145B84[14] = 
    "Erase failed.\000";

char lbl_80145B92[2] = 
    "\000\000";

char lbl_80145B94[66] = 
    "Format failed. Please insert a\015different Memory "
    "Card into Slot A.\000";

char lbl_80145BD6[2] = 
    "\000\000";

char lbl_80145BD8[94] = 
    "The Memory Card in Slot A contains\015other Ribbit "
    "King save data.\015Overwrite existing game file\?\000";

char lbl_80145C36[2] = 
    "\000\000";

char lbl_80145C38[81] = 
    "Saving Ribbit King game data. \015Do not touch the "
    "Memory Card\015or the POWER Button.\000";

char lbl_80145C89[3] = 
    "\000\000\000";

char lbl_80145C8C[78] = 
    "Do you wish to save the\015Ribbit King game file on"
    "to\015the Memory Card in Slot A\?\000";

char lbl_80145CDA[2] = 
    "\000\000";

char lbl_80145CDC[81] = 
    "Erasing Ribbit King game data.\015Do not touch the "
    "Memory Card\015or the POWER Button.\000";

char lbl_80145D2D[3] = 
    "\000\000\000";

char lbl_80145D30[106] = 
    "No hay ninguna Memory Card (tarjeta de\015memoria) "
    "en la Ranura A. No se pueden\015guardar los datos d"
    "el juego.\000";

char lbl_80145D9A[2] = 
    "\000\000";

char lbl_80145D9C[120] = 
    "La Memory Card (tarjeta de memoria) de\015la Ranura"
    " A contiene datos da\361ados y hay\015que formatearla."
    "\015\277Quieres formatear\?\000\000\000\000";

char lbl_80145E14[124] = 
    "El fichero de partida de Ribbit King\015de la Memor"
    "y Card (tarjeta de memoria)\015de la Ranura A est\341 "
    "da\361ada.\015\277Quieres borrarla\?\000\000";

char lbl_80145E90[88] = 
    "La Memory Card (tarjeta de memoria) de\015la Ranura"
    " A est\341 da\361ada y no puede\015utilizarse.\000\000\000";

char lbl_80145EE8[96] = 
    "El objeto insertado en la\015Ranura A no es v\341lido."
    " Inserta\015una Memory Card (tarjeta de memoria).\000\000";

char lbl_80145F48[280] = 
    "No hay espacio suficiente en la Memory\015Card (tar"
    "jeta de memoria) de la Ranura\015A. Para guardar un"
    " archivo, se necesitan\015al menos 1 archivos y 2 b"
    "loques libres.\015Para reorganizar el contenido de\015"
    "la Memory Card (tarjeta de memoria),\015ve a la pan"
    "talla Memory Card (tarjeta\015de memoria).\000";

char lbl_80146060[58] = 
    "Formateando Memory Card\015(tarjeta de memoria) en "
    "Ranura A.\000";

char lbl_8014609A[2] = 
    "\000\000";

char lbl_8014609C[52] = 
    "Una vez comenzada la partida,\015no podr\341s guardarl"
    "a.\000\000";

char lbl_801460D0[100] = 
    "\277Quieres guardar la partida de\015Ribbit King en la"
    " Memory Card\015(tarjeta de memoria) de la Ranura A"
    "\?\000\000\000";

char lbl_80146134[18] = 
    "Error al guardar.\000";

char lbl_80146146[2] = 
    "\000\000";

char lbl_80146148[40] = 
    "\277Borrar datos guardados de Ribbit King\?\000";

char lbl_80146170[17] = 
    "Error al borrar.\000";

char lbl_80146181[3] = 
    "\000\000\000";

char lbl_80146184[56] = 
    "Error al formatear la Memory Card\015(tarjeta de me"
    "moria).\000";

char lbl_801461BC[124] = 
    "La Memory Card (tarjeta de memoria) de\015la Ranura"
    " A contiene otros datos\015guardados de Ribbit King"
    ". \277Quieres\015sobrescribir\?\000\000\000\000";

char lbl_80146238[112] = 
    "Guardando datos de partida de Ribbit\015King.No toq"
    "ues ni la Memory Card \015(tarjeta de memoria) ni e"
    "l Bot\363n POWER.\000\000";

char lbl_801462A8[88] = 
    "Aucune Memory Carte (carte m\351moire)\015dans le Slot"
    " A.\015Sauvegarde des donn\351es impossible.\000\000";

char lbl_80146300[132] = 
    "La Memory Card (carte m\351moire)\015dans le Slot A co"
    "ntient des donn\351es\015corrompues et a besoin d'\352tre"
    " format\351e.\015Voulez-vous formater \?\000\000\000";

char lbl_80146384[112] = 
    "Le fichier Ribbit King sur la Memory\015Card (carte"
    " m\351moire) dans le Slot A\015est corrompu. Voulez-vo"
    "us\015l'effacer \?\000\000";

char lbl_801463F4[92] = 
    "La Memory Card (carte m\351moire)\015dans le Slot A es"
    "t endommag\351e\015et ne peut pas \352tre utilis\351e.\000\000";

char lbl_80146450[100] = 
    "L'objet ins\351r\351 dans le Slot A n'est\015pas valide. "
    "Remplacez-le par une\015Memory Card (carte m\351moire)"
    ".\000\000\000";

char lbl_801464B4[268] = 
    "Pas assez d'espace libre sur la Memory\015Card (car"
    "te m\351moire) dans le Slot A.\015Pour sauvegarder les"
    " donn\351es, 2 fichiers\015libres et 4 blocs libres so"
    "nt n\351cessaires.\015Pour g\351rer le contenu de votre M"
    "emory\015Card (carte m\351moire), utilisez l'Ecran\015Mem"
    "ory Card (carte m\351moire).\000\000\000";

char lbl_801465C0[72] = 
    "Formatage de la Memory Card (carte\015m\351moire) dans"
    " le Slot A en cours.\000\000\000\000";

char lbl_80146608[64] = 
    "Une fois la partie commenc\351e,\015vous ne pourrez pl"
    "us sauvegarder.\000";

char lbl_80146648[104] = 
    "Voulez-vous sauvegarder vos donn\351es\015de Ribbit Ki"
    "ng sur la Memory Card (carte\015m\351moire) dans le Sl"
    "ot A \?\000\000";

char lbl_801466B0[24] = 
    "Echec de la sauvegarde.\000";

char lbl_801466C8[52] = 
    "Effacer les donn\351es de sauvegarde\015de Ribbit King"
    " \?\000\000";

char lbl_801466FC[23] = 
    "Echec de l'effacement.\000";

char lbl_80146713[1] = 
    "\000";

char lbl_80146714[72] = 
    "Echec du formatage de la Memory\015Card (carte m\351mo"
    "ire) dans le Slot A.\000\000\000\000";

char lbl_8014675C[84] = 
    "La Memory Card (carte m\351moire)\015contient des donn"
    "\351es d'un autre\015jeu. Les \351craser \?\000\000\000";

char lbl_801467B0[116] = 
    "Sauvegarde des donn\351es Ribbit King\015en cours. Ne "
    "pas touchez \340 la Memory\015Card (carte m\351moire) ni "
    "au bouton\015POWER.\000\000\000\000";

char lbl_80146824[100] = 
    "Voulez-vous sauvegarder le fichier\015Ribbit King s"
    "ur la Memory Card (carte\015m\351moire) dans le Slot A"
    " \?\000\000";

char lbl_80146888[105] = 
    "Es befindet sich keine Memory Card\015(Speicherkart"
    "e) in Steckplatz A.\015Spiel kann nicht gespeichert"
    " werden.\000";

char lbl_801468F1[3] = 
    "\000\000\000";

char lbl_801468F4[104] = 
    "Die Memory Card (Speicherkarte) in\015Steckplatz A "
    "ist fehlerhaft und muss\015formatiert werden.\015Forma"
    "tieren\?\000";

char lbl_8014695C[148] = 
    "Die Ribbit King-Spielstand auf der\015Memory Card ("
    "Speicherkarte) in\015Steckplatz A ist fehlerhaft.\015D"
    "ie Datei muss gel\366scht werden.\015M\366chten Sie l\366sch"
    "en\?\000";

char lbl_801469F0[96] = 
    "Die Memory Card (Speicherkarte)\015in Steckplatz A "
    "ist besch\344digt und\015kann nicht verwendet werden.\000";

char lbl_80146A50[135] = 
    "Das Objekt in Steckplatz A wird nicht\015als Memory"
    " Card (Speicherkarte) erkannt.\015Bitte stecken Sie"
    " eine Memory Card\015(Speicherkarte) ein.\000";

char lbl_80146AD7[1] = 
    "\000";

char lbl_80146AD8[272] = 
    "Nicht gen\374gend Platz auf der Memory Card(Speiche"
    "rkarte) in Steckplatz A. Um zu\015speichern, werden"
    " 2 freie Dateien und 4\015freie Bl\366cke ben\366tigt. Bi"
    "tte rufen Sie den\015Memory Card (Speicherkarten)-B"
    "ildschirmauf, um die Inhalte Ihrer Memory\015Card ("
    "Speicherkarte) zu verwalten. \000\000\000";

char lbl_80146BE8[65] = 
    "Die Memory Card (Speicherkarte) in\015Steckplatz A "
    "wird formatiert.\000";

char lbl_80146C29[3] = 
    "\000\000\000";

char lbl_80146C2C[58] = 
    "Nach dem Spielstart kann nicht\015mehr abgespeicher"
    "t werden.\000";

char lbl_80146C66[2] = 
    "\000\000";

char lbl_80146C68[106] = 
    "Sollen die Ribbit King-Spieldaten auf\015der Memory"
    " Card (Speicherkarte) in\015Steckplatz A gespeicher"
    "t werden\?\000";

char lbl_80146CD2[2] = 
    "\000\000";

char lbl_80146CD4[22] = 
    "Speichern gescheitert\000";

char lbl_80146CEA[2] = 
    "\000\000";

char lbl_80146CEC[32] = 
    "Ribbit King-Spieldaten l\366schen\?\000";

char lbl_80146D0C[24] = 
    "L\366schen gescheitert.\000\000\000\000";

char lbl_80146D24[80] = 
    "Die Memory Card (Speicherkarte) in\015Steckplatz A "
    "konnte nicht formatiert\015werden.\000";

char lbl_80146D74[120] = 
    "Die Memory Card (Speicherkarte) in\015Steckplatz A "
    "enth\344lt andere Ribbit King-\015Spieldaten.\015Bestehen"
    "de Datei \374berschreiben\?\000";

char lbl_80146DEC[148] = 
    "Ribbit King-Spieldaten werden\015gespeichert. Bitte"
    " Memory Card\015(Speicherkarte) in Steckplatz A nic"
    "ht\015entfernen und nicht den Powerschalter\015bet\344tig"
    "en.\000";

char lbl_80146E80[104] = 
    "Soll der Ribbit King-Spielstand auf der\015Memory C"
    "ard (Speicherkarte) in\015Steckplatz A gespeichert "
    "werden\?\000";

char lbl_80146EE8[68] = 
    "Nello Slot A non \350 inserita alcuna\015Memory Card ("
    "Scheda Memoria).\000\000\000\000";

char lbl_80146F2C[115] = 
    "La Memory Card (Scheda Memoria) nello\015Slot A con"
    "tiene dati danneggiati e deve\015essere formattata."
    " Vuoi formattarla\?\000";

char lbl_80146F9F[1] = 
    "\000";

char lbl_80146FA0[142] = 
    "I dati di gioco di Ribbit King\015che vuoi caricare"
    " dalla Memory Card\015(Scheda Memoria) nello Slot A"
    " sono\015danneggiati e devono essere\015cancellati.\000";

char lbl_8014702E[2] = 
    "\000\000";

char lbl_80147030[84] = 
    "La Memory Card (Scheda Memoria) nello\015Slot A \350 d"
    "anneggiata e non pu\362 essere\015usata.\000\000";

char lbl_80147084[88] = 
    "Nello Slot A \350 inserito un altro\015oggetto. Inseri"
    "sci una Memory Card\015(Scheda Memoria).\000\000\000";

char lbl_801470DC[211] = 
    "Spazio insufficente sulla Memory Card\015(Scheda Me"
    "moria) nello Slot A.\015Servono 2 file e 4 blocchi "
    "vuoti. Per\015organizzare i dati della Memory Card\015"
    "(Scheda Memoria) utilizza lo schermo\015Memory Card"
    " (Scheda Memoria).\000";

char lbl_801471AF[1] = 
    "\000";

char lbl_801471B0[63] = 
    "Formattazione della Memory Card\015(Scheda Memoria)"
    " nello Slot A.\000";

char lbl_801471EF[1] = 
    "\000";

char lbl_801471F0[44] = 
    "Se inizierai a giocare, non potrai\015salvare.\000";

char lbl_8014721C[89] = 
    "Vuoi salvare i tuoi dati di Ribbit King\015sulla Me"
    "mory Card (Scheda Memoria)\015nello Slot A\?\000";

char lbl_80147275[3] = 
    "\000\000\000";

char lbl_80147278[21] = 
    "Salvataggio fallito.\000";

char lbl_8014728D[3] = 
    "\000\000\000";

char lbl_80147290[46] = 
    "Vuoi eliminare i dati salvati di Ribbit\015King\?\000";

char lbl_801472BE[2] = 
    "\000\000";

char lbl_801472C0[22] = 
    "Eliminazione fallita.\000";

char lbl_801472D6[2] = 
    "\000\000";

char lbl_801472D8[69] = 
    "Impossibile formattare la Memory Card\015(Scheda Me"
    "moria) nello Slot A.\000";

char lbl_8014731D[3] = 
    "\000\000\000";

char lbl_80147320[126] = 
    "La Memory Card (Scheda Memoria) nello\015Slot A con"
    "tiene altri dati salvati di\015Ribbit King. Vuoi so"
    "vrascrivere i dati\015esistenti\?\000";

char lbl_8014739E[2] = 
    "\000\000";

char lbl_801473A0[98] = 
    "Salvataggio dati di Ribbit King. Non\015toccare la "
    "Memory Card (Scheda\015Memoria) o il pulsante POWER"
    ".\000";

char lbl_80147402[2] = 
    "\000\000";

char lbl_80147404[84] = 
    "Vuoi salvare i dati di Ribbit King\015sulla Memory "
    "Card (Scheda Memoria)\015nello Slot A\?\000";

/* せんたく */
char lbl_80147458[12] = 
    "\x82\xB9\x82\xF1\x82\xBD\x82\xAD\000\000\000\000";

/* けってい */
char lbl_80147464[12] = 
    "\x82\xAF\x82\xC1\x82\xC4\x82\xA2\000\000\000\000";

/* はじめる */
char lbl_80147470[12] = 
    "\x82\xCD\x82\xB6\x82\xDF\x82\xE9\000\000\000\000";

/* せんたく／かぜのあり・なし */
char lbl_8014747C[28] = 
    "\x82\xB9\x82\xF1\x82\xBD\x82\xAD\x81^\x82\xA9\x82\xBA\x82\xCC\x82\xA0\x82\xE8\x81" "E\x82\xC8\x82\xB5\000\000";

/* へんこう */
char lbl_80147498[12] = 
    "\x82\xD6\x82\xF1\x82\xB1\x82\xA4\000\000\000\000";

/* これでＯＫ！ */
char lbl_801474A4[16] = 
    "\x82\xB1\x82\xEA\x82\xC5\x82n\x82j\x81I\000\000\000\000";

/* バスケットをひらく */
char lbl_801474B4[20] = 
    "\x83o\x83X\x83P\x83" "b\x83g\x82\xF0\x82\xD0\x82\xE7\x82\xAD\000\000";

/* おうさまにれんらく（セーブ） */
char lbl_801474C8[32] = 
    "\x82\xA8\x82\xA4\x82\xB3\x82\xDC\x82\xC9\x82\xEA\x82\xF1\x82\xE7\x82\xAD\x81i\x83Z\x81[\x83u\x81j\000\000\000\000";

/* ギャラリーをみる */
char lbl_801474E8[20] = 
    "\x83M\x83\x83\x83\x89\x83\x8A\x81[\x82\xF0\x82\xDD\x82\xE9\000\000\000\000";

/* ゲームをやめる */
char lbl_801474FC[16] = 
    "\x83Q\x81[\x83\x80\x82\xF0\x82\xE2\x82\xDF\x82\xE9\000\000";

/* ショッピング・グッズ */
char lbl_8014750C[24] = 
    "\x83V\x83\x87\x83" "b\x83s\x83\x93\x83O\x81" "E\x83O\x83" "b\x83Y\000\000\000\000";

/* セーブしておわる */
char lbl_80147524[20] = 
    "\x83Z\x81[\x83u\x82\xB5\x82\xC4\x82\xA8\x82\xED\x82\xE9\000\000\000\000";

/* セーブしないでおわる */
char lbl_80147538[24] = 
    "\x83Z\x81[\x83u\x82\xB5\x82\xC8\x82\xA2\x82\xC5\x82\xA8\x82\xED\x82\xE9\000\000\000\000";

char lbl_80147550[24] = 
    "Select - Wind / No wind\000";

char lbl_80147568[20] = 
    "Open Picwick's Menu\000";

char lbl_8014757C[29] = 
    "Contact the King (Save Game)\000";

char lbl_80147599[3] = 
    "\000\000\000";

char lbl_8014759C[13] = 
    "View Gallery\000";

char lbl_801475A9[3] = 
    "\000\000\000";

char lbl_801475AC[10] = 
    "Quit Game\000";

char lbl_801475B6[2] = 
    "\000\000";

char lbl_801475B8[14] = 
    "Save and Quit\000";

char lbl_801475C6[2] = 
    "\000\000";

char lbl_801475C8[20] = 
    "Quit without saving\000";

char lbl_801475DC[9] = 
    "Comenzar\000";

char lbl_801475E5[3] = 
    "\000\000\000";

char lbl_801475E8[28] = 
    "Selecc. / Viento \267 Sin vie.\000";

char lbl_80147604[24] = 
    "Abre el men\372 de Picwick\000";

char lbl_8014761C[21] = 
    "Ver al rey (Guardar)\000";

char lbl_80147631[3] = 
    "\000\000\000";

char lbl_80147634[12] = 
    "Ver galer\355a\000";

char lbl_80147640[10] = 
    "Abandonar\000";

char lbl_8014764A[2] = 
    "\000\000";

char lbl_8014764C[16] = 
    "Guardar y salir\000";

char lbl_8014765C[18] = 
    "Salir sin guardar\000";

char lbl_8014766E[2] = 
    "\000\000";

char lbl_80147670[12] = 
    "D\351marrer\000\000\000\000";

char lbl_8014767C[24] = 
    "Choisir / Vent \267 0 vent\000";

char lbl_80147694[12] = 
    "Termin\351 !\000\000\000";

char lbl_801476A0[26] = 
    "Ouvrir le menu de Picwick\000";

char lbl_801476BA[2] = 
    "\000\000";

char lbl_801476BC[23] = 
    "Contacter le Roi (svg)\000";

char lbl_801476D3[1] = 
    "\000";

char lbl_801476D4[15] = 
    "Quitter le jeu\000";

char lbl_801476E3[1] = 
    "\000";

char lbl_801476E4[15] = 
    "Svg et quitter\000";

char lbl_801476F3[1] = 
    "\000";

char lbl_801476F4[17] = 
    "Quitter sans svg\000";

char lbl_80147705[3] = 
    "\000\000\000";

char lbl_80147708[28] = 
    "W\344hlen / Wind \267 Kein Wind\000\000\000";

char lbl_80147724[24] = 
    "Picwicks Men\374 \366ffnen\000\000\000\000";

char lbl_8014773C[36] = 
    "Den K\366nig kontaktieren (speichern)\000\000";

char lbl_80147760[16] = 
    "Galerie ansehen\000";

char lbl_80147770[14] = 
    "Spiel beenden\000";

char lbl_8014777E[2] = 
    "\000\000";

char lbl_80147780[19] = 
    "Speichern, beenden\000";

char lbl_80147793[1] = 
    "\000";

char lbl_80147794[14] = 
    "Ohne, beenden\000";

char lbl_801477A2[2] = 
    "\000\000";

char lbl_801477A4[9] = 
    "Indietro\000";

char lbl_801477AD[3] = 
    "\000\000\000";

char lbl_801477B0[28] = 
    "Scegli / Vento \267 No vento\000\000\000";

char lbl_801477CC[24] = 
    "Apri il menu di Picwick\000";

char lbl_801477E4[23] = 
    "Contatta il Re (salva)\000";

char lbl_801477FB[1] = 
    "\000";

char lbl_801477FC[9] = 
    "Galleria\000";

char lbl_80147805[3] = 
    "\000\000\000";

char lbl_80147808[14] = 
    "Salva ed esci\000";

char lbl_80147816[2] = 
    "\000\000";

char lbl_80147818[19] = 
    "Esci senza salvare\000";

char lbl_8014782B[1] = 
    "\000";

/* おもちゃ */
char lbl_8014782C[12] = 
    "\x82\xA8\x82\xE0\x82\xBF\x82\xE1\000\000\000\000";

/* オブジェ */
char lbl_80147838[12] = 
    "\x83I\x83u\x83W\x83" "F\000\000\000\000";

/* おしゃれ */
char lbl_80147844[12] = 
    "\x82\xA8\x82\xB5\x82\xE1\x82\xEA\000\000\000\000";

/* もようがえ */
char lbl_80147850[12] = 
    "\x82\xE0\x82\xE6\x82\xA4\x82\xAA\x82\xA6\000\000";

/* プリプリケロぐるみ */
char lbl_8014785C[20] = 
    "\x83v\x83\x8A\x83v\x83\x8A\x83P\x83\x8D\x82\xAE\x82\xE9\x82\xDD\000\000";

/* プリンケロぐるみ */
char lbl_80147870[20] = 
    "\x83v\x83\x8A\x83\x93\x83P\x83\x8D\x82\xAE\x82\xE9\x82\xDD\000\000\000\000";

/* ペイペイケロぐるみ */
char lbl_80147884[20] = 
    "\x83y\x83" "C\x83y\x83" "C\x83P\x83\x8D\x82\xAE\x82\xE9\x82\xDD\000\000";

/* ピータンケロぐるみ */
char lbl_80147898[20] = 
    "\x83s\x81[\x83^\x83\x93\x83P\x83\x8D\x82\xAE\x82\xE9\x82\xDD\000\000";

/* ぬるぽんケロぐるみ */
char lbl_801478AC[20] = 
    "\x82\xCA\x82\xE9\x82\xDB\x82\xF1\x83P\x83\x8D\x82\xAE\x82\xE9\x82\xDD\000\000";

/* ぬるぴんケロぐるみ */
char lbl_801478C0[20] = 
    "\x82\xCA\x82\xE9\x82\xD2\x82\xF1\x83P\x83\x8D\x82\xAE\x82\xE9\x82\xDD\000\000";

/* ぬるぽんアヒルちゃん */
char lbl_801478D4[24] = 
    "\x82\xCA\x82\xE9\x82\xDB\x82\xF1\x83" "A\x83q\x83\x8B\x82\xBF\x82\xE1\x82\xF1\000\000\000\000";

/* ケロフハンマーエキストラ */
char lbl_801478EC[28] = 
    "\x83P\x83\x8D\x83t\x83n\x83\x93\x83}\x81[\x83G\x83L\x83X\x83g\x83\x89\000\000\000\000";

/* ケロキンスーパーDX */
char lbl_80147908[20] = 
    "\x83P\x83\x8D\x83L\x83\x93\x83X\x81[\x83p\x81[DX\000\000";

/* コロコロコミック */
char lbl_8014791C[20] = 
    "\x83R\x83\x8D\x83R\x83\x8D\x83R\x83~\x83" "b\x83N\000\000\000\000";

/* ケロフマン・ポップ */
char lbl_80147930[20] = 
    "\x83P\x83\x8D\x83t\x83}\x83\x93\x81" "E\x83|\x83" "b\x83v\000\000";

/* ケロフマスツリー */
char lbl_80147944[20] = 
    "\x83P\x83\x8D\x83t\x83}\x83X\x83" "c\x83\x8A\x81[\000\000\000\000";

/* ダルひめ・ポップ */
char lbl_80147958[20] = 
    "\x83_\x83\x8B\x82\xD0\x82\xDF\x81" "E\x83|\x83" "b\x83v\000\000\000\000";

/* ビニールふくらましヘビ */
char lbl_8014796C[24] = 
    "\x83r\x83j\x81[\x83\x8B\x82\xD3\x82\xAD\x82\xE7\x82\xDC\x82\xB5\x83w\x83r\000\000";

/* プリプリのギター */
char lbl_80147984[20] = 
    "\x83v\x83\x8A\x83v\x83\x8A\x82\xCC\x83M\x83^\x81[\000\000\000\000";

/* １００バブルぼんぼり */
char lbl_80147998[24] = 
    "\x82P\x82O\x82O\x83o\x83u\x83\x8B\x82\xDA\x82\xF1\x82\xDA\x82\xE8\000\000\000\000";

/* つりさげUFO */
char lbl_801479B0[12] = 
    "\x82\xC2\x82\xE8\x82\xB3\x82\xB0UFO\000";

/* おもちゃのウーピー */
char lbl_801479BC[20] = 
    "\x82\xA8\x82\xE0\x82\xBF\x82\xE1\x82\xCC\x83" "E\x81[\x83s\x81[\000\000";

/* マンモスカーペット */
char lbl_801479D0[20] = 
    "\x83}\x83\x93\x83\x82\x83X\x83J\x81[\x83y\x83" "b\x83g\000\000";

/* オオグチアナカーペット */
char lbl_801479E4[24] = 
    "\x83I\x83I\x83O\x83`\x83" "A\x83i\x83J\x81[\x83y\x83" "b\x83g\000\000";

/* プリプリのクリスマスキャップ */
char lbl_801479FC[32] = 
    "\x83v\x83\x8A\x83v\x83\x8A\x82\xCC\x83N\x83\x8A\x83X\x83}\x83X\x83L\x83\x83\x83" "b\x83v\000\000\000\000";

/* うんちゃんキャップ */
char lbl_80147A1C[20] = 
    "\x82\xA4\x82\xF1\x82\xBF\x82\xE1\x82\xF1\x83L\x83\x83\x83" "b\x83v\000\000";

/* バスケットのクリスマスキャップ */
char lbl_80147A30[32] = 
    "\x83o\x83X\x83P\x83" "b\x83g\x82\xCC\x83N\x83\x8A\x83X\x83}\x83X\x83L\x83\x83\x83" "b\x83v\000\000";

/* ぬるぽんのクリスマスキャップ */
char lbl_80147A50[32] = 
    "\x82\xCA\x82\xE9\x82\xDB\x82\xF1\x82\xCC\x83N\x83\x8A\x83X\x83}\x83X\x83L\x83\x83\x83" "b\x83v\000\000\000\000";

/* ハナめがね */
char lbl_80147A70[12] = 
    "\x83n\x83i\x82\xDF\x82\xAA\x82\xCB\000\000";

/* ハエステッカー */
char lbl_80147A7C[16] = 
    "\x83n\x83G\x83X\x83" "e\x83" "b\x83J\x81[\000\000";

/* カエルちゃんかべがみ */
char lbl_80147A8C[24] = 
    "\x83J\x83G\x83\x8B\x82\xBF\x82\xE1\x82\xF1\x82\xA9\x82\xD7\x82\xAA\x82\xDD\000\000\000\000";

/* グーチョキパーかべがみ */
char lbl_80147AA4[24] = 
    "\x83O\x81[\x83`\x83\x87\x83L\x83p\x81[\x82\xA9\x82\xD7\x82\xAA\x82\xDD\000\000";

/* フロッギーキャノンかべがみ */
char lbl_80147ABC[28] = 
    "\x83t\x83\x8D\x83" "b\x83M\x81[\x83L\x83\x83\x83m\x83\x93\x82\xA9\x82\xD7\x82\xAA\x82\xDD\000\000";

/* おしょうがつ・ツアー */
char lbl_80147AD8[24] = 
    "\x82\xA8\x82\xB5\x82\xE5\x82\xA4\x82\xAA\x82\xC2\x81" "E\x83" "c\x83" "A\x81[\000\000\000\000";

/* ヒプノモス・ツアー */
char lbl_80147AF0[20] = 
    "\x83q\x83v\x83m\x83\x82\x83X\x81" "E\x83" "c\x83" "A\x81[\000\000";

/* ハワイ・ツアー */
char lbl_80147B04[16] = 
    "\x83n\x83\x8F\x83" "C\x81" "E\x83" "c\x83" "A\x81[\000\000";

/* スルスノース・ツアー */
char lbl_80147B14[24] = 
    "\x83X\x83\x8B\x83X\x83m\x81[\x83X\x81" "E\x83" "c\x83" "A\x81[\000\000\000\000";

/* デバキューブ・ツアー */
char lbl_80147B2C[24] = 
    "\x83" "f\x83o\x83L\x83\x85\x81[\x83u\x81" "E\x83" "c\x83" "A\x81[\000\000\000\000";

/* サウンドのステレオ／モノラルを　きりかえます。 */
char kOptionsStereoMonoDescJp[48] = 
    "\x83T\x83" "E\x83\x93\x83h\x82\xCC\x83X\x83" "e\x83\x8C\x83I\x81^\x83\x82\x83m\x83\x89\x83\x8B\x82\xF0\x81@\x82\xAB\x82\xE8\x82\xA9\x82\xA6\x82\xDC\x82\xB7\x81" "B\000\000";

/* しんどうきのうのＯＮ／ＯＦＦを　せっていします。 */
char kOptionsRumbleDescJp[52] = 
    "\x82\xB5\x82\xF1\x82\xC7\x82\xA4\x82\xAB\x82\xCC\x82\xA4\x82\xCC\x82n\x82m\x81^\x82n\x82" "e\x82" "e\x82\xF0\x81@\x82\xB9\x82\xC1\x82\xC4\x82\xA2\x82\xB5\x82\xDC\x82\xB7\x81" "B"
    "\000\000\000\000";

char kOptionsStereoMonoDescEn[31] = 
    "Switch between Stereo and Mono\000";

char lbl_80147BC7[1] = 
    "\000";

char lbl_80147BC8[18] = 
    "Adjust BGM Volume\000";

char lbl_80147BDA[2] = 
    "\000\000";

char lbl_80147BDC[20] = 
    "Low \267 \267 \267 \267 High\000\000\000\000";

char lbl_80147BF0[28] = 
    "Adjust Sound Effects Volume\000";

char lbl_80147C0C[14] = 
    "Rumble On/Off\000";

char lbl_80147C1A[2] = 
    "\000\000";

char kOptionsStereoMonoDescEs[28] = 
    "Elegir entre mono y est\351reo\000";

char lbl_80147C38[24] = 
    "Ajustar volumen m\372sica\000\000";

char lbl_80147C50[20] = 
    "Bajo \267 \267 \267 \267 Alto\000\000\000";

char lbl_80147C64[34] = 
    "Regular volumen efectos de sonido\000";

char lbl_80147C86[2] = 
    "\000\000";

char kOptionsRumbleDescEs[16] = 
    "Vibraci\363n S\355/No\000";

char kOptionsStereoMonoDescFr[24] = 
    "Contr\364le st\351r\351o/mono\000\000\000\000";

char lbl_80147CB0[20] = 
    "R\351gler volume MdF\000\000\000";

char lbl_80147CC4[20] = 
    "Faible \267 \267 \267 \267 Fort\000";

char lbl_80147CD8[32] = 
    "R\351gler volume effets sonores\000\000\000\000";

char kOptionsRumbleDescFr[18] = 
    "Vibration Oui/Non\000";

char lbl_80147D0A[2] = 
    "\000\000";

char kOptionsStereoMonoDescDe[20] = 
    "Stereo/Mono w\344hlen\000\000";

char lbl_80147D20[28] = 
    "Musiklautst\344rke einstellen\000\000";

char lbl_80147D3C[24] = 
    "Niedrig \267 \267 \267 \267 Hoch\000\000\000\000";

char lbl_80147D54[28] = 
    "Effektlautst\344rke einstellen\000";

char kOptionsRumbleDescDe[14] = 
    "Rumble An/Aus\000";

char lbl_80147D7E[2] = 
    "\000\000";

char kOptionsStereoMonoDescIt[21] = 
    "Scegli stereo o mono\000";

char lbl_80147D95[3] = 
    "\000\000\000";

char lbl_80147D98[30] = 
    "Regola il volume della musica\000";

char lbl_80147DB6[2] = 
    "\000\000";

char lbl_80147DB8[20] = 
    "Basso \267 \267 \267 \267 Alto\000\000";

char lbl_80147DCC[31] = 
    "Regola il volume degli effetti\000";

char lbl_80147DEB[1] = 
    "\000";

char lbl_80147DEC[34] = 
    "Attiva/disattiva la funz. Rumble \000";

char lbl_80147E0E[2] = 
    "\000\000";

/* ボトルキャップゲット！ */
char lbl_80147E10[24] = 
    "\x83{\x83g\x83\x8B\x83L\x83\x83\x83" "b\x83v\x83Q\x83" "b\x83g\x81I\000\000";

char lbl_80147E28[15] = 
    "New BottleCap!\000";

char lbl_80147E37[1] = 
    "\000";

char lbl_80147E38[16] = 
    "\241Nueva chapa!\000\000\000";

char lbl_80147E48[19] = 
    "Nouvelle capsule !\000";

char lbl_80147E5B[1] = 
    "\000";

char lbl_80147E5C[20] = 
    "Neue Flaschenkrone!\000";

char lbl_80147E70[14] = 
    "Nuovo oggetto\000";

char lbl_80147E7E[2] = 
    "\000\000";

char lbl_80147E80[16] = 
    "Got a new clip!\000";

char lbl_80147E90[21] = 
    "Un nuevo video clip!\000";

char lbl_80147EA5[3] = 
    "\000\000\000";

char lbl_80147EA8[15] = 
    "Nouv BottleCap\000";

char lbl_80147EB7[1] = 
    "\000";

char lbl_80147EB8[14] = 
    "Neu BottleCap\000";

char lbl_80147EC6[2] = 
    "\000\000";

char lbl_80147EC8[14] = 
    "New BottleCap\000";

char lbl_80147ED6[2] = 
    "\000\000";

/* つづける */
char lbl_80147ED8[12] = 
    "\x82\xC2\x82\xC3\x82\xAF\x82\xE9\000\000\000\000";

char lbl_80147EE4[16] = 
    "       CONTINUE\000";

char lbl_80147EF4[16] = 
    "           QUIT\000";

char lbl_80147F04[16] = 
    "      Continuar\000";

char lbl_80147F14[16] = 
    "      Abandonar\000";

char lbl_80147F24[16] = 
    "      Continuer\000";

char lbl_80147F34[15] = 
    "       Quitter\000";

char lbl_80147F43[1] = 
    "\000";

char lbl_80147F44[15] = 
    "        Weiter\000";

char lbl_80147F53[1] = 
    "\000";

char lbl_80147F54[15] = 
    "       Beenden\000";

char lbl_80147F63[1] = 
    "\000";

char lbl_80147F64[16] = 
    "       Continua\000";

char lbl_80147F74[14] = 
    "         Esci\000";

char lbl_80147F82[2] = 
    "\000\000";

char lbl_80147F84[16] = 
    "            Yes\000";

char lbl_80147F94[16] = 
    "             No\000";

char lbl_80147FA4[20] = 
    "             S\355 \000\000\000\000";

char lbl_80147FB8[15] = 
    "            No\000";

char lbl_80147FC7[1] = 
    "\000";

char lbl_80147FC8[16] = 
    "            Oui\000";

char lbl_80147FD8[16] = 
    "            Non\000";

char lbl_80147FE8[16] = 
    "             Ja\000";

char lbl_80147FF8[17] = 
    "            Nein\000";

char lbl_80148009[3] = 
    "\000\000\000";

char lbl_8014800C[20] = 
    "             S\354 \000\000\000\000";

/* プレイじかん */
char lbl_80148020[16] = 
    "\x83v\x83\x8C\x83" "C\x82\xB6\x82\xA9\x82\xF1\000\000\000\000";

char lbl_80148030[10] = 
    "Play Time\000";

char lbl_8014803A[2] = 
    "\000\000";

char lbl_8014803C[9] = 
    "  Tiempo\000";

char lbl_80148045[3] = 
    "\000\000\000";

char lbl_80148048[13] = 
    "Temps de jeu\000";

char lbl_80148055[3] = 
    "\000\000\000";

char lbl_80148058[10] = 
    "Spielzeit\000";

char lbl_80148062[2] = 
    "\000\000";

char lbl_80148064[12] = 
    "Tempo gioco\000";

/* はじめから */
char lbl_80148070[12] = 
    "\x82\xCD\x82\xB6\x82\xDF\x82\xA9\x82\xE7\000\000";

char lbl_8014807C[47] = 
    "The analog controller in controller port %s is\000";

char lbl_801480AB[1] = 
    "\000";

char lbl_801480AC[49] = 
    "not detected. Please insert an analog controller"
    "\000";

char lbl_801480DD[3] = 
    "\000\000\000";

char lbl_801480E0[40] = 
    "and press the START button to continue.\000";

char lbl_80148108[50] = 
    "El mando del puerto de mando %s ha sido extraido"
    ".\000";

char lbl_8014813A[2] = 
    "\000\000";

char lbl_8014813C[52] = 
    "Inserta de nuevo el mando y pulsa el bot\363n START"
    "\000\000\000\000";

char lbl_80148170[16] = 
    "para continuar.\000";

char lbl_80148180[56] = 
    "La manette dans le port de manette N\260%s a \351t\351 re"
    "tir\351e. \000";

char lbl_801481B8[60] = 
    "R\351ins\351rer la manette et appuyer sur START pour c"
    "ontinuer.\000\000\000";

char lbl_801481F4[59] = 
    "Der Controller in Controller-Steckplatz %s wurde"
    " entfernt.\000";

char lbl_8014822F[1] = 
    "\000";

char lbl_80148230[60] = 
    "Bitte Controller wieder einstecken und START-Tas"
    "te dr\374cken,\000";

char lbl_8014826C[17] = 
    "um fortzufahren.\000";

char lbl_8014827D[3] = 
    "\000\000\000";

char lbl_80148280[60] = 
    "Il controller nell'ingresso controller %s e' sta"
    "to rimosso.\000";

char lbl_801482BC[63] = 
    "Ricollega il controller e premi il tasto START p"
    "er continuare.\000";

char lbl_801482FB[1] = 
    "\000";

/* せんたく\nいれる／はずす\nもどる */
char kShopPromptJp[32] = 
    "\x82\xB9\x82\xF1\x82\xBD\x82\xAD\012\x82\xA2\x82\xEA\x82\xE9\x81^\x82\xCD\x82\xB8\x82\xB7\012\x82\xE0\x82\xC7\x82\xE9\000\000";

/* ＢＧＭのおんりょうを　せっていします。\nちいさい　・・・・　おおきい */
char kOptionsBgmVolumeDescJp[68] = 
    "\x82" "a\x82" "f\x82l\x82\xCC\x82\xA8\x82\xF1\x82\xE8\x82\xE5\x82\xA4\x82\xF0\x81@\x82\xB9\x82\xC1\x82\xC4\x82\xA2\x82\xB5\x82\xDC\x82\xB7\x81" "B\012\x82\xBF\x82\xA2\x82\xB3\x82\xA2\x81"
    "@\x81" "E\x81" "E\x81" "E\x81" "E\x81@\x82\xA8\x82\xA8\x82\xAB\x82\xA2\000";

/* ＳＥのおんりょうを　せっていします。\nちいさい　・・・・　おおきい */
char kOptionsSfxVolumeDescJp[68] = 
    "\x82r\x82" "d\x82\xCC\x82\xA8\x82\xF1\x82\xE8\x82\xE5\x82\xA4\x82\xF0\x81@\x82\xB9\x82\xC1\x82\xC4\x82\xA2\x82\xB5\x82\xDC\x82\xB7\x81" "B\012\x82\xBF\x82\xA2\x82\xB3\x82\xA2\x81@\x81"
    "E\x81" "E\x81" "E\x81" "E\x81@\x82\xA8\x82\xA8\x82\xAB\x82\xA2\000\000\000";

/* へんこう\nもどる */
char kChangeReturnPromptJp[16] = 
    "\x82\xD6\x82\xF1\x82\xB1\x82\xA4\012\x82\xE0\x82\xC7\x82\xE9\000";

/* ４ホールの　トータルスコアが　いちばん\nたかかった　プレーヤーが　かちます。\n（１～４プレーヤーで　あそべます） */
char kVsRuleTotalScoreDescJp[112] = 
    "\x82S\x83z\x81[\x83\x8B\x82\xCC\x81@\x83g\x81[\x83^\x83\x8B\x83X\x83R\x83" "A\x82\xAA\x81@\x82\xA2\x82\xBF\x82\xCE\x82\xF1\012\x82\xBD\x82\xA9\x82\xA9\x82\xC1\x82"
    "\xBD\x81@\x83v\x83\x8C\x81[\x83\x84\x81[\x82\xAA\x81@\x82\xA9\x82\xBF\x82\xDC\x82\xB7\x81" "B\012\x81i\x82P\x81`\x82S\x83v\x83\x8C\x81[\x83\x84\x81[\x82\xC5"
    "\x81@\x82\xA0\x82\xBB\x82\xD7\x82\xDC\x82\xB7\x81j\000\000";

/* ホールごとのスコアで　かちまけをきめていき\nかったホールが　おおいプレーヤーがかちます。\n（２プレーヤーよう） */
char kVsRuleMostHolesDescJp[112] = 
    "\x83z\x81[\x83\x8B\x82\xB2\x82\xC6\x82\xCC\x83X\x83R\x83" "A\x82\xC5\x81@\x82\xA9\x82\xBF\x82\xDC\x82\xAF\x82\xF0\x82\xAB\x82\xDF\x82\xC4\x82\xA2\x82\xAB\012\x82\xA9\x82\xC1\x82"
    "\xBD\x83z\x81[\x83\x8B\x82\xAA\x81@\x82\xA8\x82\xA8\x82\xA2\x83v\x83\x8C\x81[\x83\x84\x81[\x82\xAA\x82\xA9\x82\xBF\x82\xDC\x82\xB7\x81" "B\012\x81i\x82Q\x83v\x83\x8C"
    "\x81[\x83\x84\x81[\x82\xE6\x82\xA4\x81j\000\000\000\000";

char kSelectOkReturnPromptJp[12] = 
    "-VSETHELP1 \000";

char kSelectAddRemoveDonePromptJp[12] = 
    "-VSETHELP2 \000";

/* おかねが　たりません */
char kNeedMoreCoinsMsgJp[24] = 
    "\x82\xA8\x82\xA9\x82\xCB\x82\xAA\x81@\x82\xBD\x82\xE8\x82\xDC\x82\xB9\x82\xF1\000\000\000\000";

/* このアイテムは　９９こ　ありますので\nこれいじょう　もてません */
char kInventoryFullMsgJp[64] = 
    "\x82\xB1\x82\xCC\x83" "A\x83" "C\x83" "e\x83\x80\x82\xCD\x81@\x82X\x82X\x82\xB1\x81@\x82\xA0\x82\xE8\x82\xDC\x82\xB7\x82\xCC\x82\xC5\012\x82\xB1\x82\xEA\x82\xA2\x82\xB6\x82\xE5\x82"
    "\xA4\x81@\x82\xE0\x82\xC4\x82\xDC\x82\xB9\x82\xF1\000\000\000";

/* せんたく\nけってい\nもどる */
char kItemGalleryHeaderPromptJp[28] = 
    "\x82\xB9\x82\xF1\x82\xBD\x82\xAD\012\x82\xAF\x82\xC1\x82\xC4\x82\xA2\012\x82\xE0\x82\xC7\x82\xE9\000\000\000\000";

/* カエルに　たべさせる */
char kItemActionFeedFrogsJp[24] = 
    "\x83J\x83G\x83\x8B\x82\xC9\x81@\x82\xBD\x82\xD7\x82\xB3\x82\xB9\x82\xE9\000\000\000\000";

/* アイテムを　つかう */
char kItemActionUseItemsJp[20] = 
    "\x83" "A\x83" "C\x83" "e\x83\x80\x82\xF0\x81@\x82\xC2\x82\xA9\x82\xA4\000\000";

/* アイテムを　はずす */
char kItemActionRemoveFromListJp[20] = 
    "\x83" "A\x83" "C\x83" "e\x83\x80\x82\xF0\x81@\x82\xCD\x82\xB8\x82\xB7\000\000";

/* アイテムを　とりかえる */
char kItemActionSwapItemsJp[24] = 
    "\x83" "A\x83" "C\x83" "e\x83\x80\x82\xF0\x81@\x82\xC6\x82\xE8\x82\xA9\x82\xA6\x82\xE9\000\000";

/* アイテムが　ありません */
char kItemActionNoItemJp[24] = 
    "\x83" "A\x83" "C\x83" "e\x83\x80\x82\xAA\x81@\x82\xA0\x82\xE8\x82\xDC\x82\xB9\x82\xF1\000\000";

/* しようちゅう */
char kFrogActionInUseJp[16] = 
    "\x82\xB5\x82\xE6\x82\xA4\x82\xBF\x82\xE3\x82\xA4\000\000\000\000";

/* カエルを　とりかえる */
char kFrogActionSwapFrogsJp[24] = 
    "\x83J\x83G\x83\x8B\x82\xF0\x81@\x82\xC6\x82\xE8\x82\xA9\x82\xA6\x82\xE9\000\000\000\000";

/* ケロフチャンピオンをめざすモードです。\n（ひとりよう） */
char kModeDescChampionJp[56] = 
    "\x83P\x83\x8D\x83t\x83`\x83\x83\x83\x93\x83s\x83I\x83\x93\x82\xF0\x82\xDF\x82\xB4\x82\xB7\x83\x82\x81[\x83h\x82\xC5\x82\xB7\x81" "B\012\x81i\x82\xD0\x82\xC6\x82\xE8\x82"
    "\xE6\x82\xA4\x81j\000\000\000";

/* キャラクターをえらんで対戦します。\n（ひとり～４にんよう） */
char kModeDescVsArenaJp[60] = 
    "\x83L\x83\x83\x83\x89\x83N\x83^\x81[\x82\xF0\x82\xA6\x82\xE7\x82\xF1\x82\xC5\x91\xCE\x90\xED\x82\xB5\x82\xDC\x82\xB7\x81" "B\012\x81i\x82\xD0\x82\xC6\x82\xE8\x81`\x82S\x82"
    "\xC9\x82\xF1\x82\xE6\x82\xA4\x81j\000\000\000";

char kModeDescSuddenDeathJp[9] = 
    "-MODEOPT\000";

char lbl_80148635[3] = 
    "\000\000\000";

char kShopPromptEn[25] = 
    "Select\012Add/Remove\012Return\000";

char lbl_80148651[3] = 
    "\000\000\000";

char kOptionsBgmVolumeDescEn[36] = 
    "Adjust BGM Volume\012Low \267 \267 \267 \267 High\000\000";

char kOptionsSfxVolumeDescEn[48] = 
    "Adjust Sound Effects Volume\012Low \267 \267 \267 \267 High\000\000\000\000";

char kOptionsRumbleDescEn[15] = 
    "Rumble On/Off \000";

char lbl_801486B7[1] = 
    "\000";

char kChangeReturnPromptEn[14] = 
    "Change\012Return\000";

char lbl_801486C6[2] = 
    "\000\000";

char kVsRuleTotalScoreDescEn[77] = 
    "The player with the highest total score\012after 4 "
    "holes wins. (1 to 4 players)\000";

char lbl_80148715[3] = 
    "\000\000\000";

char kVsRuleMostHolesDescEn[110] = 
    "After each hole, a winner is picked by high\012scor"
    "e. Whoever wins the most holes wins\012the game. (F"
    "or 2 players)\000";

char lbl_80148786[2] = 
    "\000\000";

char kSelectOkReturnPromptEn[17] = 
    "Select\012OK\012Return\000";

char lbl_80148799[3] = 
    "\000\000\000";

char kSelectAddRemoveDonePromptEn[24] = 
    "Select\012Add/Remove\012Done!\000";

char kNeedMoreCoinsMsgEn[14] = 
    "Need more C's\000";

char lbl_801487C2[2] = 
    "\000\000";

char kInventoryFullMsgEn[51] = 
    "You have 99 of these items\012and can't hold anymor"
    "e.\000";

char lbl_801487F7[1] = 
    "\000";

char kItemActionFeedFrogsEn[11] = 
    "Feed frogs\000";

char lbl_80148803[1] = 
    "\000";

char kItemActionUseItemsEn[10] = 
    "Use items\000";

char lbl_8014880E[2] = 
    "\000\000";

char kItemActionRemoveFromListEn[17] = 
    "Remove from list\000";

char lbl_80148821[3] = 
    "\000\000\000";

char kItemActionSwapItemsEn[11] = 
    "Swap items\000";

char lbl_8014882F[1] = 
    "\000";

char kFrogActionSwapFrogsEn[11] = 
    "Swap frogs\000";

char lbl_8014883B[1] = 
    "\000";

char kModeDescChampionEn[45] = 
    "Try to become the Frolf Champion!\012(1 player)\000";

char lbl_80148869[3] = 
    "\000\000\000";

char kModeDescVsArenaEn[49] = 
    "Select a character and compete.\012(1 to 4 players)"
    "\000";

char lbl_8014889D[3] = 
    "\000\000\000";

char kModeDescSuddenDeathEn[70] = 
    "Rule: The first player to win one hole\012wins the "
    "game. (Up to 4 holes)\000";

char lbl_801488E6[2] = 
    "\000\000";

char kShopPromptEs[32] = 
    "Selecc.\012A\361adir/Borrar\012Volver\000\000\000\000";

char kOptionsBgmVolumeDescEs[44] = 
    "Ajustar volumen m\372sica\012Bajo \267 \267 \267 \267 Alto\000\000\000\000";

char kOptionsSfxVolumeDescEs[52] = 
    "Regular volumen efectos de sonido\012Bajo \267 \267 \267 \267 A"
    "lto\000";

char kChangeReturnPromptEs[15] = 
    "Cambiar\012Volver\000";

char lbl_80148977[1] = 
    "\000";

char kVsRuleTotalScoreDescEs[92] = 
    "El jugador con la puntuaci\363n total m\341s alta\012tras"
    " hacer 4 hoyos gana.\012(De 1 a 4 jugadores)\000\000\000";

char kVsRuleMostHolesDescEs[104] = 
    "Tras cada hoyo, se elige al ganador con m\341s\012punt"
    "os. El que tenga\012m\341s hoyos gana. (Para 2 jugador"
    "es).\000\000\000\000";

char kSelectOkReturnPromptEs[23] = 
    "Selecc.\012Aceptar\012Volver\000";

char lbl_80148A53[1] = 
    "\000";

char kSelectAddRemoveDonePromptEs[32] = 
    "Selecc.\012A\361adir/Borrar\012\241Hecho!\000\000\000";

char kNeedMoreCoinsMsgEs[16] = 
    "Necesit. m\341s C\000\000";

char kInventoryFullMsgEs[44] = 
    "Tienes 99 objetos. No\012puedes guardar m\341s.\000\000\000";

char kItemActionFeedFrogsEs[16] = 
    "Alimentar ranas\000";

char kItemActionUseItemsEs[13] = 
    "Usar objetos\000";

char lbl_80148ACD[3] = 
    "\000\000\000";

char kItemActionRemoveFromListEs[19] = 
    "Quitar de la lista\000";

char lbl_80148AE3[1] = 
    "\000";

char kItemActionSwapItemsEs[16] = 
    "Cambiar objetos\000";

char kItemActionNoItemEs[11] = 
    "Sin objeto\000";

char lbl_80148AFF[1] = 
    "\000";

char kFrogActionSwapFrogsEs[14] = 
    "Cambiar ranas\000";

char lbl_80148B0E[2] = 
    "\000\000";

char kModeDescChampionEs[72] = 
    "En este modo, intenta convertirte en el\012Campe\363n "
    "de Frolf. (1 jugador)\000\000\000";

char kModeDescVsArenaEs[51] = 
    "Elige un personaje y compite.\012(De 1 a 4 jugadore"
    "s)\000";

char lbl_80148B8B[1] = 
    "\000";

char kModeDescSuddenDeathEs[74] = 
    "Regla: el primer jugador que haga un\012hoyo gana l"
    "a partida (Hasta 4 hoyos)\000";

char lbl_80148BD6[2] = 
    "\000\000";

char kShopPromptFr[31] = 
    "Choisir\012Ajouter/Retirer\012Retour\000";

char lbl_80148BF7[1] = 
    "\000";

char kOptionsBgmVolumeDescFr[40] = 
    "R\351gler volume MdF\012Faible \267 \267 \267 \267 Fort\000\000\000";

char kOptionsSfxVolumeDescFr[52] = 
    "R\351gler volume effets sonores\012Faible \267 \267 \267 \267 Fort"
    "\000\000\000\000";

char kChangeReturnPromptFr[15] = 
    "Changer\012Retour\000";

char lbl_80148C63[1] = 
    "\000";

char kVsRuleTotalScoreDescFr[76] = 
    "Le joueur poss\351dant le meilleur total\012apr\350s 4 tr"
    "ous gagne. (1 \340 4 joueurs)\000\000";

char kVsRuleMostHolesDescFr[124] = 
    "Apr\350s chaque trou, un vainqueur est\012d\351sign\351 selo"
    "n le score. Celui qui fait\012le plus de trous gagn"
    "e la partie. (2 joueurs)\000\000\000\000";

char kSelectOkReturnPromptFr[18] = 
    "Choisir\012OK\012Retour\000";

char lbl_80148D3E[2] = 
    "\000\000";

char kSelectAddRemoveDonePromptFr[36] = 
    "Choisir\012Ajouter/Retirer\012Termin\351 !\000\000\000";

char kNeedMoreCoinsMsgFr[15] = 
    "Il faut + de K\000";

char lbl_80148D73[1] = 
    "\000";

char kInventoryFullMsgFr[68] = 
    "Tu poss\350des 99 objets comme celui-ci\012et ne peux "
    "plus en prendre.\000\000\000\000";

char kItemActionFeedFrogsFr[20] = 
    "Nourrir grenouilles\000";

char kItemActionUseItemsFr[20] = 
    "Utiliser les objets\000";

char kItemActionRemoveFromListFr[20] = 
    "Retirer de la liste\000";

char kItemActionSwapItemsFr[20] = 
    "Echanger les objets\000";

char kFrogActionInUseFr[12] = 
    "Utilis\351 \000\000\000\000";

char kFrogActionSwapFrogsFr[21] = 
    "Echanger grenouilles\000";

char lbl_80148E29[3] = 
    "\000\000\000";

char kModeDescChampionFr[62] = 
    "Dans ce mode, essaie de devenir champion\012de Grol"
    "f. (1 joueur)\000";

char lbl_80148E6A[2] = 
    "\000\000";

char kModeDescVsArenaFr[64] = 
    "Choisis un personnage et affronte \012les autres. ("
    "1 \340 4 joueurs)\000\000";

char kModeDescSuddenDeathFr[84] = 
    "R\350gle : le premier joueur \340 remporter un trou\012ga"
    "gne la partie. (Jusqu'\340 4 trous)\000\000\000\000";

char kShopPromptDe[28] = 
    "W\344hlen\012Hinzuf./Entf.\012Zur\374ck\000";

char kOptionsBgmVolumeDescDe[48] = 
    "Musiklautst\344rke einstellen\012Niedrig \267 \267 \267 \267 Hoch\000";

char kOptionsSfxVolumeDescDe[52] = 
    "Effektlautst\344rke einstellen\012Niedrig \267 \267 \267 \267 Hoch"
    "\000\000\000\000";

char kChangeReturnPromptDe[16] = 
    "\304ndern\012Zur\374ck\000\000\000";

char kVsRuleTotalScoreDescDe[76] = 
    "Der Spieler mit den meisten\012Punkten nach 4 L\366che"
    "rn gewinnt.\012 (1-4 Spieler)\000\000";

char kVsRuleMostHolesDescDe[136] = 
    "Nach jedem Loch wird ein Gewinner\012mit den meiste"
    "n Punkten ermittelt. \012Wer die meisten L\366cher gew"
    "innt,\012gewinnt das Spiel. (2 Spieler)\000\000\000\000";

char kSelectOkReturnPromptDe[20] = 
    "W\344hlen\012OK\012Zur\374ck\000\000\000\000";

char kSelectAddRemoveDonePromptDe[32] = 
    "W\344hlen\012Hinzuf./Entf.\012Fertig!\000\000\000\000";

char kNeedMoreCoinsMsgDe[16] = 
    "Brauche mehr Cs\000";

char kInventoryFullMsgDe[68] = 
    "Du hast 99 dieser Gegenst\344nde\012und kannst nicht n"
    "och mehr tragen.\000\000\000\000";

char kItemActionFeedFrogsDe[16] = 
    "Fr\366sche f\374ttern\000";

char kItemActionUseItemsDe[20] = 
    "Gegenst\344nde nutzen\000\000";

char kItemActionRemoveFromListDe[20] = 
    "Aus Liste entfernen\000";

char kItemActionSwapItemsDe[24] = 
    "Gegenst\344nde tauschen\000\000\000\000";

char kItemActionNoItemDe[15] = 
    "Keine Gegenst.\000";

char lbl_8014914B[1] = 
    "\000";

char kFrogActionInUseDe[14] = 
    "In Verwendung\000";

char lbl_8014915A[2] = 
    "\000\000";

char kModeDescChampionDe[65] = 
    "Versuche in diesem Modus, Frolf-\012Champion zu wer"
    "den. (1 Spieler)\000";

char lbl_8014919D[3] = 
    "\000\000\000";

char kModeDescVsArenaDe[56] = 
    "W\344hle einen Charakter f\374r den\012Wettkampf. (1-4 Sp"
    "ieler)\000\000";

char kModeDescSuddenDeathDe[88] = 
    "Regel: Der erste Spieler, der ein\012Loch gewinnt, "
    "gewinnt das Spiel.\012(Bis zu 4 L\366cher)\000\000\000\000";

char kShopPromptIt[33] = 
    "Scegli\012Aggiungi/Rimuovi\012Indietro\000";

char lbl_80149251[3] = 
    "\000\000\000";

char kOptionsBgmVolumeDescIt[52] = 
    "Regola il volume della musica\012Basso \267 \267 \267 \267 Alto"
    "\000\000\000\000";

char kOptionsSfxVolumeDescIt[52] = 
    "Regola il volume degli effetti\012Basso \267 \267 \267 \267 Alt"
    "o\000\000\000";

char kOptionsRumbleDescIt[33] = 
    "Attiva/disattiva la funz. Rumble\000";

char lbl_801492DD[3] = 
    "\000\000\000";

char kChangeReturnPromptIt[16] = 
    "Cambia\012Indietro\000";

char kVsRuleTotalScoreDescIt[76] = 
    "Vince il giocatore con il punteggio pi\371 alto\012dop"
    "o 4 buche (1-4 giocatori).\000\000";

char kVsRuleMostHolesDescIt[80] = 
    "Ogni buca \350 aggiudicata ai punti. Vince\012chi ha f"
    "atto pi\371 buche (2 giocatori).\000\000\000";

char kSelectOkReturnPromptIt[19] = 
    "Scegli\012OK\012Indietro\000";

char lbl_8014939F[1] = 
    "\000";

char kSelectAddRemoveDonePromptIt[31] = 
    "Scegli\012Aggiungi/Rimuovi\012Fatto!\000";

char lbl_801493BF[1] = 
    "\000";

char kNeedMoreCoinsMsgIt[16] = 
    "Servono altri C\000";

char kInventoryFullMsgIt[41] = 
    "Hai 99 oggetti e non\012puoi tenerne altri.\000";

char lbl_801493F9[3] = 
    "\000\000\000";

char kItemActionFeedFrogsIt[14] = 
    "Sfama le rane\000";

char lbl_8014940A[2] = 
    "\000\000";

char kItemActionUseItemsIt[12] = 
    "Usa oggetti\000";

char kItemActionRemoveFromListIt[20] = 
    "Elimina dall'elenco\000";

char kItemActionSwapItemsIt[15] = 
    "Cambia oggetti\000";

char lbl_8014943B[1] = 
    "\000";

char kItemActionNoItemIt[11] = 
    "No oggetto\000";

char lbl_80149447[1] = 
    "\000";

char kFrogActionSwapFrogsIt[12] = 
    "Cambia rane\000";

char kModeDescChampionIt[76] = 
    "In questa modalit\340 cerchi di diventare\012il campio"
    "ne di Ranolf (1 giocatore).\000";

char kModeDescVsArenaIt[53] = 
    "Seleziona un personaggio e gareggia\012(1-4 giocato"
    "ri).\000";

char lbl_801494D5[3] = 
    "\000\000\000";

char kModeDescSuddenDeathIt[88] = 
    "Regola: si aggiudica la partita il primo\012giocato"
    "re che vince una buca (fino a\0124 buche).\000";

/* メニュー */
char lbl_80149530[12] = 
    "\x83\x81\x83j\x83\x85\x81[\000\000\000\000";

char lbl_8014953C[27] = 
    "Text Displayed in English.\000";

char lbl_80149557[1] = 
    "\000";

char lbl_80149558[28] = 
    "Texto mostrado en espa\361ol.\000\000";

char lbl_80149574[28] = 
    "Texte affich\351 en fran\347ais.\000\000";

char lbl_80149590[31] = 
    "Text wird in Deutsch angezeigt\000";

char lbl_801495AF[1] = 
    "\000";

char lbl_801495B0[32] = 
    "Testo visualizzato in italiano.\000";

/* かわない */
char lbl_801495D0[12] = 
    "\x82\xA9\x82\xED\x82\xC8\x82\xA2\000\000\000\000";

/* いらない */
char lbl_801495DC[12] = 
    "\x82\xA2\x82\xE7\x82\xC8\x82\xA2\000\000\000\000";

/* おしらせ */
char lbl_801495E8[12] = 
    "\x82\xA8\x82\xB5\x82\xE7\x82\xB9\000\000\000\000";

char lbl_801495F4[12] = 
    "Information\000";

char lbl_80149600[12] = 
    "Informaci\363n\000";

char lbl_8014960C[13] = 
    "Informazioni\000";

char lbl_80149619[3] = 
    "\000\000\000";

/* ディスクカバーが開いています。 */
char lbl_8014961C[32] = 
    "\x83" "f\x83" "B\x83X\x83N\x83J\x83o\x81[\x82\xAA\x8AJ\x82\xA2\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81" "B\000\000";

/* ゲームを続ける場合はディスクカバーを閉じてください。 */
char lbl_8014963C[56] = 
    "\x83Q\x81[\x83\x80\x82\xF0\x91\xB1\x82\xAF\x82\xE9\x8F\xEA\x8D\x87\x82\xCD\x83" "f\x83" "B\x83X\x83N\x83J\x83o\x81[\x82\xF0\x95\xC2\x82\xB6\x82\xC4\x82\xAD\x82\xBE\x82\xB3"
    "\x82\xA2\x81" "B\000\000\000\000";

/* ケロケロキングＤＸのディスクをセットしてください。 */
char lbl_80149674[52] = 
    "\x83P\x83\x8D\x83P\x83\x8D\x83L\x83\x93\x83O\x82" "c\x82w\x82\xCC\x83" "f\x83" "B\x83X\x83N\x82\xF0\x83Z\x83" "b\x83g\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2"
    "\x81" "B\000\000";

/* ディスクを読めませんでした。 */
char lbl_801496A8[32] = 
    "\x83" "f\x83" "B\x83X\x83N\x82\xF0\x93\xC7\x82\xDF\x82\xDC\x82\xB9\x82\xF1\x82\xC5\x82\xB5\x82\xBD\x81" "B\000\000\000\000";

/* 詳しくは本体の取り扱い説明書をお読みください。 */
char lbl_801496C8[48] = 
    "\x8F\xDA\x82\xB5\x82\xAD\x82\xCD\x96{\x91\xCC\x82\xCC\x8E\xE6\x82\xE8\x88\xB5\x82\xA2\x90\xE0\x96\xBE\x8F\x91\x82\xF0\x82\xA8\x93\xC7\x82\xDD\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\000\000";

/* エラーが発生しました。本体のパワーボタンを押して */
char lbl_801496F8[52] = 
    "\x83G\x83\x89\x81[\x82\xAA\x94\xAD\x90\xB6\x82\xB5\x82\xDC\x82\xB5\x82\xBD\x81" "B\x96{\x91\xCC\x82\xCC\x83p\x83\x8F\x81[\x83{\x83^\x83\x93\x82\xF0\x89\x9F\x82\xB5\x82\xC4"
    "\000\000\000\000";

/* 電源をOFFにし、本体の取扱説明書の指示に従ってください。 */
char lbl_8014972C[56] = 
    "\x93" "d\x8C\xB9\x82\xF0OFF\x82\xC9\x82\xB5\x81" "A\x96{\x91\xCC\x82\xCC\x8E\xE6\x88\xB5\x90\xE0\x96\xBE\x8F\x91\x82\xCC\x8Ew\x8E\xA6\x82\xC9\x8F]\x82\xC1\x82\xC4\x82\xAD\x82"
    "\xBE\x82\xB3\x82\xA2\x81" "B\000";

char lbl_80149764[24] = 
    "The Disc Cover is open.\000";

char lbl_8014977C[34] = 
    "If you want to continue the game,\000";

char lbl_8014979E[2] = 
    "\000\000";

char lbl_801497A0[29] = 
    "please close the Disc Cover.\000";

char lbl_801497BD[3] = 
    "\000\000\000";

char lbl_801497C0[30] = 
    "Please insert the Ribbit King\000";

char lbl_801497DE[2] = 
    "\000\000";

char lbl_801497E0[11] = 
    "Game Disc.\000";

char lbl_801497EB[1] = 
    "\000";

char lbl_801497EC[33] = 
    "This is not the Ribbit King Game\000";

char lbl_8014980D[3] = 
    "\000\000\000";

char lbl_80149810[36] = 
    "Disc. Please insert the Ribbit King\000";

char lbl_80149834[33] = 
    "The Game Disc could not be read.\000";

char lbl_80149855[3] = 
    "\000\000\000";

char lbl_80149858[34] = 
    "Please read the Nintendo GameCube\000";

char lbl_8014987A[2] = 
    "\000\000";

char lbl_8014987C[30] = 
    "Instruction Booklet for more \000";

char lbl_8014989A[2] = 
    "\000\000";

char lbl_8014989C[13] = 
    "information.\000";

char lbl_801498A9[3] = 
    "\000\000\000";

char lbl_801498AC[23] = 
    "An error has occurred.\000";

char lbl_801498C3[1] = 
    "\000";

char lbl_801498C4[37] = 
    "Turn the power off and refer to the \000";

char lbl_801498E9[3] = 
    "\000\000\000";

char lbl_801498EC[30] = 
    "Nintendo GameCube Instruction\000";

char lbl_8014990A[2] = 
    "\000\000";

char lbl_8014990C[34] = 
    "Booklet for further instructions.\000";

char lbl_8014992E[2] = 
    "\000\000";

char lbl_80149930[24] = 
    "La tapa est\341 abierta.\000\000\000";

char lbl_80149948[27] = 
    "Si quieres seguir jugando,\000";

char lbl_80149963[1] = 
    "\000";

char lbl_80149964[22] = 
    "debes cerrar la tapa.\000";

char lbl_8014997A[2] = 
    "\000\000";

char lbl_8014997C[32] = 
    "Coloca el disco de Ribbit King.\000";

char lbl_8014999C[27] = 
    "No se puede leer el disco.\000";

char lbl_801499B7[1] = 
    "\000";

char lbl_801499B8[39] = 
    "Consulta el manual de instrucciones de\000";

char lbl_801499DF[1] = 
    "\000";

char lbl_801499E0[36] = 
    "NINTENDO GAMECUBE para obtener m\341s \000";

char lbl_80149A04[16] = 
    "informaci\363n.\000\000\000\000";

char lbl_80149A14[26] = 
    "Se ha producido un error.\000";

char lbl_80149A2E[2] = 
    "\000\000";

char lbl_80149A30[41] = 
    "Apaga la consola y consulta el manual de\000";

char lbl_80149A59[3] = 
    "\000\000\000";

char lbl_80149A5C[40] = 
    "instrucciones de NINTENDO GAMECUBE para\000";

char lbl_80149A84[28] = 
    "obtener m\341s informaci\363n.\000\000\000\000";

char lbl_80149AA0[25] = 
    "Le couvercle est ouvert.\000";

char lbl_80149AB9[3] = 
    "\000\000\000";

char lbl_80149ABC[24] = 
    "Pour continuer \340 jouer,\000";

char lbl_80149AD4[30] = 
    "veuillez fermer le couvercle.\000";

char lbl_80149AF2[2] = 
    "\000\000";

char lbl_80149AF4[40] = 
    "Veuillez ins\351rer le disque Ribbit King.\000";

char lbl_80149B1C[32] = 
    "La lecture du disque a \351chou\351.\000\000";

char lbl_80149B3C[32] = 
    "Veuillez vous r\351f\351rer au manuel\000";

char lbl_80149B5C[33] = 
    "d'instructions NINTENDO GAMECUBE\000";

char lbl_80149B7D[3] = 
    "\000\000\000";

char lbl_80149B80[34] = 
    "pour de plus amples informations.\000";

char lbl_80149BA2[2] = 
    "\000\000";

char lbl_80149BA4[34] = 
    "Une erreur est survenue. Eteignez\000";

char lbl_80149BC6[2] = 
    "\000\000";

char lbl_80149BC8[40] = 
    "la console et r\351f\351rez-vous au manuel\000\000\000\000";

char lbl_80149BF0[32] = 
    "Der Disc-Deckel ist ge\366ffnet.\000\000\000";

char lbl_80149C10[36] = 
    "Bitte den Disc-Deckel schlie\337en,\000\000\000\000";

char lbl_80149C34[31] = 
    "um mit dem Spiel fortzufahren.\000";

char lbl_80149C53[1] = 
    "\000";

char lbl_80149C54[33] = 
    "Bitte legen Sie die Ribbit King \000";

char lbl_80149C75[3] = 
    "\000\000\000";

char lbl_80149C78[11] = 
    "-Disc ein.\000";

char lbl_80149C83[1] = 
    "\000";

char lbl_80149C84[35] = 
    "Diese Game Disc kann nicht gelesen\000";

char lbl_80149CA7[1] = 
    "\000";

char lbl_80149CA8[28] = 
    "werden. Bitte lesen Sie die\000";

char lbl_80149CC4[32] = 
    "Bedienungsanleitung, um weitere\000";

char lbl_80149CE4[27] = 
    "Informationen zu erhalten.\000";

char lbl_80149CFF[1] = 
    "\000";

char lbl_80149D00[28] = 
    "Ein Fehler ist aufgetreten.\000";

char lbl_80149D1C[119] = 
    "Bitte schalten Sie den NINTENDOGAMECUBE aus und "
    "lesen Sie dieBedienungsanleitung, um weitereInfo"
    "rmationen zu erhalten.\000";

char lbl_80149D93[1] = 
    "\000";

char lbl_80149D94[36] = 
    "Il coperchio del disco \350 aperto.\000\000\000\000";

char lbl_80149DB8[30] = 
    "Se vuoi proseguire nel gioco,\000";

char lbl_80149DD6[2] = 
    "\000\000";

char lbl_80149DD8[31] = 
    "chiudi il coperchio del disco.\000";

char lbl_80149DF7[1] = 
    "\000";

char lbl_80149DF8[28] = 
    "Inserisci il disco di gioco\000";

char lbl_80149E14[13] = 
    "Ribbit King.\000";

char lbl_80149E21[3] = 
    "\000\000\000";

char lbl_80149E24[32] = 
    "Impossibile leggere il disco di\000";

char lbl_80149E44[27] = 
    "gioco. Consulta il manuale\000";

char lbl_80149E5F[1] = 
    "\000";

char lbl_80149E60[35] = 
    "d'istruzioni del NINTENDO GAMECUBE\000";

char lbl_80149E83[1] = 
    "\000";

char lbl_80149E84[27] = 
    "per ulteriori indicazioni.\000";

char lbl_80149E9F[1] = 
    "\000";

char lbl_80149EA0[28] = 
    "Si \350 verificato un errore.\000\000";

char lbl_80149EBC[36] = 
    "Spegni (OFF) e controlla il manuale\000";

Color4f lbl_80149EE0 = {0.0f, 0.0f, 0.0f, 1.0f};

Color4f lbl_80149EF0 = {0.0f, 0.0f, 0.0f, 0.0f};

/* カエルがげんきに\rなって、\nひきょり\rがふえる */
char kFrogFuelItemDescJp[44] = 
    "\x83J\x83G\x83\x8B\x82\xAA\x82\xB0\x82\xF1\x82\xAB\x82\xC9\015\x82\xC8\x82\xC1\x82\xC4\x81" "A\012\x82\xD0\x82\xAB\x82\xE5\x82\xE8\015\x82\xAA\x82\xD3\x82\xA6\x82\xE9\000";

/* エサパワード */
char kPowerFuelItemNameJp[16] = 
    "\x83G\x83T\x83p\x83\x8F\x81[\x83h\000\000\000\000";

/* エサの２コぶん、\r\nカエルがげんき\rになる */
char kPowerFuelItemDescJp[40] = 
    "\x83G\x83T\x82\xCC\x82Q\x83R\x82\xD4\x82\xF1\x81" "A\015\012\x83J\x83G\x83\x8B\x82\xAA\x82\xB0\x82\xF1\x82\xAB\015\x82\xC9\x82\xC8\x82\xE9\000";

/* ベータケロチン */
char kBetaRibbotinItemNameJp[16] = 
    "\x83x\x81[\x83^\x83P\x83\x8D\x83`\x83\x93\000\000";

/* げんきのないとき\rにつかえば、\r\nふつうにもどせる */
char kBetaRibbotinItemDescJp[48] = 
    "\x82\xB0\x82\xF1\x82\xAB\x82\xCC\x82\xC8\x82\xA2\x82\xC6\x82\xAB\015\x82\xC9\x82\xC2\x82\xA9\x82\xA6\x82\xCE\x81" "A\015\012\x82\xD3\x82\xC2\x82\xA4\x82\xC9\x82\xE0\x82\xC7\x82\xB9\x82\xE9\000";

/* インプラント */
char kJumpPumpItemNameJp[16] = 
    "\x83" "C\x83\x93\x83v\x83\x89\x83\x93\x83g\000\000\000\000";

/* ひきょりがのびる\rけど、\nカエルが\rフラフラになる */
char kJumpPumpItemDescJp[48] = 
    "\x82\xD0\x82\xAB\x82\xE5\x82\xE8\x82\xAA\x82\xCC\x82\xD1\x82\xE9\015\x82\xAF\x82\xC7\x81" "A\012\x83J\x83G\x83\x8B\x82\xAA\015\x83t\x83\x89\x83t\x83\x89\x82\xC9\x82\xC8\x82\xE9\000";

/* いつもよりつよく\rカーブをかけられる\n */
char kWingItemDescJp[40] = 
    "\x82\xA2\x82\xC2\x82\xE0\x82\xE6\x82\xE8\x82\xC2\x82\xE6\x82\xAD\015\x83J\x81[\x83u\x82\xF0\x82\xA9\x82\xAF\x82\xE7\x82\xEA\x82\xE9\012\000\000\000\000";

/* ハエレーダー */
char kFlyDarItemNameJp[16] = 
    "\x83n\x83G\x83\x8C\x81[\x83_\x81[\000\000\000\000";

/* とおくのハエも\r\nたべられるように\rなる */
char kFlyDarItemDescJp[40] = 
    "\x82\xC6\x82\xA8\x82\xAD\x82\xCC\x83n\x83G\x82\xE0\015\012\x82\xBD\x82\xD7\x82\xE7\x82\xEA\x82\xE9\x82\xE6\x82\xA4\x82\xC9\015\x82\xC8\x82\xE9\000\000\000";

/* プロテクタ */
char kFrogGuardItemNameJp[12] = 
    "\x83v\x83\x8D\x83" "e\x83N\x83^\000\000";

/* しょうげきから\rカエルをまもる */
char kFrogGuardItemDescJp[32] = 
    "\x82\xB5\x82\xE5\x82\xA4\x82\xB0\x82\xAB\x82\xA9\x82\xE7\015\x83J\x83G\x83\x8B\x82\xF0\x82\xDC\x82\xE0\x82\xE9\000\000\000";

/* タイムスローモー */
char kSloMoMakerItemNameJp[20] = 
    "\x83^\x83" "C\x83\x80\x83X\x83\x8D\x81[\x83\x82\x81[\000\000\000\000";

/* ゲージスピードを\rゆっくりにする */
char kSloMoMakerItemDescJp[32] = 
    "\x83Q\x81[\x83W\x83X\x83s\x81[\x83h\x82\xF0\015\x82\xE4\x82\xC1\x82\xAD\x82\xE8\x82\xC9\x82\xB7\x82\xE9\000";

/* スプリング */
char kSuperSpringItemNameJp[12] = 
    "\x83X\x83v\x83\x8A\x83\x93\x83O\000\000";

/* ランがよくでる\rようになる */
char kSuperSpringItemDescJp[28] = 
    "\x83\x89\x83\x93\x82\xAA\x82\xE6\x82\xAD\x82\xC5\x82\xE9\015\x82\xE6\x82\xA4\x82\xC9\x82\xC8\x82\xE9\000\000\000";

/* マジックアイス */
char kInstaIceItemNameJp[16] = 
    "\x83}\x83W\x83" "b\x83N\x83" "A\x83" "C\x83X\000\000";

/* ようがんを\rおよげるように\rなる */
char kInstaIceItemDescJp[32] = 
    "\x82\xE6\x82\xA4\x82\xAA\x82\xF1\x82\xF0\015\x82\xA8\x82\xE6\x82\xB0\x82\xE9\x82\xE6\x82\xA4\x82\xC9\015\x82\xC8\x82\xE9\000\000";

/* ハエイラズ */
char kFlyByeItemNameJp[12] = 
    "\x83n\x83G\x83" "C\x83\x89\x83Y\000\000";

/* カエルがハエを\rたべなくなる */
char kFlyByeItemDescJp[28] = 
    "\x83J\x83G\x83\x8B\x82\xAA\x83n\x83G\x82\xF0\015\x82\xBD\x82\xD7\x82\xC8\x82\xAD\x82\xC8\x82\xE9\000";

/* ロケット */
char kFrocketItemNameJp[12] = 
    "\x83\x8D\x83P\x83" "b\x83g\000\000\000\000";

/* ひきょりがのびる\rけど、\nカエルが\rつかれてしまう */
char kFrocketItemDescJp[48] = 
    "\x82\xD0\x82\xAB\x82\xE5\x82\xE8\x82\xAA\x82\xCC\x82\xD1\x82\xE9\015\x82\xAF\x82\xC7\x81" "A\012\x83J\x83G\x83\x8B\x82\xAA\015\x82\xC2\x82\xA9\x82\xEA\x82\xC4\x82\xB5\x82\xDC\x82\xA4\000";

/* かわやみずうみに\r\nもぐれるようになる */
char kScubaFrogItemDescJp[40] = 
    "\x82\xA9\x82\xED\x82\xE2\x82\xDD\x82\xB8\x82\xA4\x82\xDD\x82\xC9\015\012\x82\xE0\x82\xAE\x82\xEA\x82\xE9\x82\xE6\x82\xA4\x82\xC9\x82\xC8\x82\xE9\000\000\000\000";

/* カエルストッパー */
char kDeBouncerItemNameJp[20] = 
    "\x83J\x83G\x83\x8B\x83X\x83g\x83" "b\x83p\x81[\000\000\000\000";

/* ランがでなくなる */
char kDeBouncerItemDescJp[20] = 
    "\x83\x89\x83\x93\x82\xAA\x82\xC5\x82\xC8\x82\xAD\x82\xC8\x82\xE9\000\000\000\000";

/* カエルがむてきに\rなる */
char kPowerStarItemDescJp[24] = 
    "\x83J\x83G\x83\x8B\x82\xAA\x82\xDE\x82\xC4\x82\xAB\x82\xC9\015\x82\xC8\x82\xE9\000\000\000";

/* おもくなって\rすべらない */
char kRockItemDescJp[24] = 
    "\x82\xA8\x82\xE0\x82\xAD\x82\xC8\x82\xC1\x82\xC4\015\x82\xB7\x82\xD7\x82\xE7\x82\xC8\x82\xA2\000";

/* だいきちふだ */
char kLuckyPlaqueItemNameJp[16] = 
    "\x82\xBE\x82\xA2\x82\xAB\x82\xBF\x82\xD3\x82\xBE\000\000\000\000";

/* うんがよくなる */
char kLuckyPlaqueItemDescJp[16] = 
    "\x82\xA4\x82\xF1\x82\xAA\x82\xE6\x82\xAD\x82\xC8\x82\xE9\000\000";

/* ×１０クラッカー */
char kBig10BangItemNameJp[20] = 
    "\x81~\x82P\x82O\x83N\x83\x89\x83" "b\x83J\x81[\000\000\000\000";

/* １０ばいのおおきさにする　ふしぎなクラッカー */
char kBig10BangItemDescJp[48] = 
    "\x82P\x82O\x82\xCE\x82\xA2\x82\xCC\x82\xA8\x82\xA8\x82\xAB\x82\xB3\x82\xC9\x82\xB7\x82\xE9\x81@\x82\xD3\x82\xB5\x82\xAC\x82\xC8\x83N\x83\x89\x83" "b\x83J\x81[\000\000\000\000";

/* セバスチャン */
char kSebastianItemNameJp[16] = 
    "\x83Z\x83o\x83X\x83`\x83\x83\x83\x93\000\000\000\000";

/* バスケットくん\rのカエル */
char kSebastianItemDescJp[24] = 
    "\x83o\x83X\x83P\x83" "b\x83g\x82\xAD\x82\xF1\015\x82\xCC\x83J\x83G\x83\x8B\000";

/* ぬるぴん */
char kSluggerItemNameJp[12] = 
    "\x82\xCA\x82\xE9\x82\xD2\x82\xF1\000\000\000\000";

/* ぬるぽんの\rカエル */
char kSluggerItemDescJp[24] = 
    "\x82\xCA\x82\xE9\x82\xDB\x82\xF1\x82\xCC\015\x83J\x83G\x83\x8B\000\000\000\000\000\000\000";

Color4f lbl_8014A290 = {0.0f, 0.0f, 0.0f, 1.0f};

Color4f lbl_8014A2A0 = {0.0f, 0.0f, 0.0f, 0.0f};

char lbl_8014A2B0[16] = 
    "\?\200\000\000\?\200\000\000\?\200\000\000\000\000\000\000";

GashaponStateRodata lbl_8014A2C0 = {
    {0},
    {0.0f, 0.0f, 0.0f, 1.0f},
    {0.0f, 0.0f, 0.0f, 0.0f},
    "gashapong\000\000\000"
};

/* おうさまにバーゲンセールで\rかってもらったプリプリのカエル */
char kSkitterFrogBioJp[60] = 
    "\x82\xA8\x82\xA4\x82\xB3\x82\xDC\x82\xC9\x83o\x81[\x83Q\x83\x93\x83Z\x81[\x83\x8B\x82\xC5\015\x82\xA9\x82\xC1\x82\xC4\x82\xE0\x82\xE7\x82\xC1\x82\xBD\x83v\x83\x8A\x83v\x83"
    "\x8A\x82\xCC\x83J\x83G\x83\x8B\000\000\000";

/* セバスチャン */
char kSebastianFrogNameJp[16] = 
    "\x83Z\x83o\x83X\x83`\x83\x83\x83\x93\000\000\000\000";

/* からだがとうであんである\rハンドクラフトフレイバーなカエル */
char kSebastianFrogBioJp[60] = 
    "\x82\xA9\x82\xE7\x82\xBE\x82\xAA\x82\xC6\x82\xA4\x82\xC5\x82\xA0\x82\xF1\x82\xC5\x82\xA0\x82\xE9\015\x83n\x83\x93\x83h\x83N\x83\x89\x83t\x83g\x83t\x83\x8C\x83" "C\x83o\x81"
    "[\x82\xC8\x83J\x83G\x83\x8B\000\000\000";

/* ぬるぴん */
char kSluggerFrogNameJp[12] = 
    "\x82\xCA\x82\xE9\x82\xD2\x82\xF1\000\000\000\000";

/* ちょうレアなぬるぽんのカエル、\rなぜだかみずはにがてなのん */
char kSluggerFrogBioJp[60] = 
    "\x82\xBF\x82\xE5\x82\xA4\x83\x8C\x83" "A\x82\xC8\x82\xCA\x82\xE9\x82\xDB\x82\xF1\x82\xCC\x83J\x83G\x83\x8B\x81" "A\015\x82\xC8\x82\xBA\x82\xBE\x82\xA9\x82\xDD\x82\xB8\x82\xCD\x82\xC9\x82"
    "\xAA\x82\xC4\x82\xC8\x82\xCC\x82\xF1\000\000\000";

/* ピータン */
char kPouncerFrogNameJp[12] = 
    "\x83s\x81[\x83^\x83\x93\000\000\000\000";

/* ちゅうごくうまれのパンダガエル、\rささのはっぱがだいスキ！ */
char kPouncerFrogBioJp[60] = 
    "\x82\xBF\x82\xE3\x82\xA4\x82\xB2\x82\xAD\x82\xA4\x82\xDC\x82\xEA\x82\xCC\x83p\x83\x93\x83_\x83K\x83G\x83\x8B\x81" "A\015\x82\xB3\x82\xB3\x82\xCC\x82\xCD\x82\xC1\x82\xCF\x82\xAA\x82"
    "\xBE\x82\xA2\x83X\x83L\x81I\000\000\000";

/* こうみえてもおんなのこ、\rすいちゅうバブルもよゆうでゲット */
char kDipsyFrogBioJp[60] = 
    "\x82\xB1\x82\xA4\x82\xDD\x82\xA6\x82\xC4\x82\xE0\x82\xA8\x82\xF1\x82\xC8\x82\xCC\x82\xB1\x81" "A\015\x82\xB7\x82\xA2\x82\xBF\x82\xE3\x82\xA4\x83o\x83u\x83\x8B\x82\xE0\x82\xE6\x82\xE4\x82"
    "\xA4\x82\xC5\x83Q\x83" "b\x83g\000\000\000";

/* ゴルゾー */
char kLilLunkFrogNameJp[12] = 
    "\x83S\x83\x8B\x83]\x81[\000\000\000\000";

/* ようがんだってへっちゃらよー、\rだってからだがいわだから！ */
char kLilLunkFrogBioJp[60] = 
    "\x82\xE6\x82\xA4\x82\xAA\x82\xF1\x82\xBE\x82\xC1\x82\xC4\x82\xD6\x82\xC1\x82\xBF\x82\xE1\x82\xE7\x82\xE6\x81[\x81" "A\015\x82\xBE\x82\xC1\x82\xC4\x82\xA9\x82\xE7\x82\xBE\x82\xAA\x82\xA2\x82"
    "\xED\x82\xBE\x82\xA9\x82\xE7\x81I\000\000\000";

/* マメキチ */
char kBinkyFrogNameJp[12] = 
    "\x83}\x83\x81\x83L\x83`\000\000\000\000";

/* からだはプチちっちゃいけど\rみずにはいればげんき１００ばい */
char kBinkyFrogBioJp[60] = 
    "\x82\xA9\x82\xE7\x82\xBE\x82\xCD\x83v\x83`\x82\xBF\x82\xC1\x82\xBF\x82\xE1\x82\xA2\x82\xAF\x82\xC7\015\x82\xDD\x82\xB8\x82\xC9\x82\xCD\x82\xA2\x82\xEA\x82\xCE\x82\xB0\x82\xF1\x82\xAB\x82"
    "P\x82O\x82O\x82\xCE\x82\xA2\000\000\000";

/* ハシノスケ */
char kWadsworthFrogNameJp[12] = 
    "\x83n\x83V\x83m\x83X\x83P\000\000";

/* ロボットでおますさかい、\rオイルやでんきはだいすきでっせー */
char kWadsworthFrogBioJp[60] = 
    "\x83\x8D\x83{\x83" "b\x83g\x82\xC5\x82\xA8\x82\xDC\x82\xB7\x82\xB3\x82\xA9\x82\xA2\x81" "A\015\x83I\x83" "C\x83\x8B\x82\xE2\x82\xC5\x82\xF1\x82\xAB\x82\xCD\x82\xBE\x82\xA2\x82\xB7\x82"
    "\xAB\x82\xC5\x82\xC1\x82\xB9\x81[\000\000\000";

/* ヒュードロ */
char kShakeyFrogNameJp[12] = 
    "\x83q\x83\x85\x81[\x83h\x83\x8D\000\000";

/* はっきりいってしんでるぞー\rだからようがんもあつくないぞー */
char kShakeyFrogBioJp[60] = 
    "\x82\xCD\x82\xC1\x82\xAB\x82\xE8\x82\xA2\x82\xC1\x82\xC4\x82\xB5\x82\xF1\x82\xC5\x82\xE9\x82\xBC\x81[\015\x82\xBE\x82\xA9\x82\xE7\x82\xE6\x82\xA4\x82\xAA\x82\xF1\x82\xE0\x82\xA0\x82\xC2\x82"
    "\xAD\x82\xC8\x82\xA2\x82\xBC\x81[\000\000\000";

/* アンテナからさつじんビームを\rだすらしい、みたことないけど */
char kAtomFrogBioJp[60] = 
    "\x83" "A\x83\x93\x83" "e\x83i\x82\xA9\x82\xE7\x82\xB3\x82\xC2\x82\xB6\x82\xF1\x83r\x81[\x83\x80\x82\xF0\015\x82\xBE\x82\xB7\x82\xE7\x82\xB5\x82\xA2\x81" "A\x82\xDD\x82\xBD\x82\xB1\x82"
    "\xC6\x82\xC8\x82\xA2\x82\xAF\x82\xC7\000\000\000";

/* ポカチン */
char kFlippyFrogNameJp[12] = 
    "\x83|\x83J\x83`\x83\x93\000\000\000\000";

/* からだがガシャポンのカプセルだ！\rよくみるとからっぽくさい */
char kFlippyFrogBioJp[60] = 
    "\x82\xA9\x82\xE7\x82\xBE\x82\xAA\x83K\x83V\x83\x83\x83|\x83\x93\x82\xCC\x83J\x83v\x83Z\x83\x8B\x82\xBE\x81I\015\x82\xE6\x82\xAD\x82\xDD\x82\xE9\x82\xC6\x82\xA9\x82\xE7\x82"
    "\xC1\x82\xDB\x82\xAD\x82\xB3\x82\xA2\000\000\000";

/* ホットナンバー１ */
char kFlyGuyFrogNameJp[20] = 
    "\x83z\x83" "b\x83g\x83i\x83\x93\x83o\x81[\x82P\000\000\000\000";

/* ブッチギリなスーパーカエル。\rスタミナぎれがしんぱいだぜ！ */
char kFlyGuyFrogBioJp[60] = 
    "\x83u\x83" "b\x83`\x83M\x83\x8A\x82\xC8\x83X\x81[\x83p\x81[\x83J\x83G\x83\x8B\x81" "B\015\x83X\x83^\x83~\x83i\x82\xAC\x82\xEA\x82\xAA\x82\xB5\x82\xF1\x82"
    "\xCF\x82\xA2\x82\xBE\x82\xBA\x81I\000\000\000";

/* クサッテン */
char kScrappyFrogNameJp[12] = 
    "\x83N\x83T\x83" "b\x83" "e\x83\x93\000\000";

/* ちょっとくさってます、ゾンビ\rですから。ろっこつみえてます */
char kScrappyFrogBioJp[60] = 
    "\x82\xBF\x82\xE5\x82\xC1\x82\xC6\x82\xAD\x82\xB3\x82\xC1\x82\xC4\x82\xDC\x82\xB7\x81" "A\x83]\x83\x93\x83r\015\x82\xC5\x82\xB7\x82\xA9\x82\xE7\x81" "B\x82\xEB\x82\xC1\x82\xB1\x82\xC2\x82"
    "\xDD\x82\xA6\x82\xC4\x82\xDC\x82\xB7\000\000\000";

/* アンドリュー */
char kKingCroakyFrogNameJp[16] = 
    "\x83" "A\x83\x93\x83h\x83\x8A\x83\x85\x81[\000\000\000\000";

/* ロイヤルマジェスティーなカエルの\rきぞく・・といえましょう */
char kKingCroakyFrogBioJp[60] = 
    "\x83\x8D\x83" "C\x83\x84\x83\x8B\x83}\x83W\x83" "F\x83X\x83" "e\x83" "B\x81[\x82\xC8\x83J\x83G\x83\x8B\x82\xCC\015\x82\xAB\x82\xBC\x82\xAD\x81" "E\x81" "E\x82\xC6\x82\xA2\x82"
    "\xA6\x82\xDC\x82\xB5\x82\xE5\x82\xA4\000\000\000";

/* ブーチョン */
char kPigStyFrogNameJp[12] = 
    "\x83u\x81[\x83`\x83\x87\x83\x93\000\000";

/* ブタじゃないよカエルだよ、\rカエルじゃないよブーチョンさ。 */
char kPigStyFrogBioJp[64] = 
    "\x83u\x83^\x82\xB6\x82\xE1\x82\xC8\x82\xA2\x82\xE6\x83J\x83G\x83\x8B\x82\xBE\x82\xE6\x81" "A\015\x83J\x83G\x83\x8B\x82\xB6\x82\xE1\x82\xC8\x82\xA2\x82\xE6\x83u\x81[\x83"
    "`\x83\x87\x83\x93\x82\xB3\x81" "B\000\000\000\000\000\000\000";

Color4f kFadeColorBlackOpaqueScorecard = {0.0f, 0.0f, 0.0f, 1.0f};

Color4f kFadeColorBlackTransparentScorecard = {0.0f, 0.0f, 0.0f, 0.0f};

VsSetupStateRodata lbl_8014A740 = {
    {0},
    {0.0f, 0.0f, 0.0f, 1.0f},
    {0.0f, 0.0f, 0.0f, 0.0f},
    "\202S\203z\201[\203\213\202\314\201@\203g\201[\203^\203\213\203X\203R\203A\202\252\201@\202\242\202\277\202\316\202\361\012\202\275\202\251\202\251\202\301\202\275\201@\203v\203\214\201[\203\204\201[\202\252\201@\202\251\202\277\202\334\202\267\201B\012\201i\202P\201`\202S\203v\203\214\201[\203\204\201[\202\305\201@\202\240\202\273\202\327\202\334\202\267\201j\000\000",
    "\203z\201[\203\213\202\262\202\306\202\314\203X\203R\203A\202\305\201@\202\251\202\277\202\334\202\257\202\360\202\253\202\337\202\304\202\242\202\253\012\202\251\202\301\202\275\203z\201[\203\213\202\252\201@\202\250\202\250\202\242\203v\203\214\201[\203\204\201[\202\252\202\251\202\277\202\334\202\267\201B\012\201i\202Q\203v\203\214\201[\203\204\201[\202\346\202\244\201j\000\000\000\000",
    "\202b\202n\202l\203L\203\203\203\211\203N\203^\201[\202\276\202\257\202\305\202\315\201@\202\240\202\273\202\327\202\334\202\271\202\361\201B\012\203v\203\214\201[\203\204\201|\202\360\201@\202\320\202\306\202\350\202\242\202\266\202\345\202\244\201@\202\355\202\350\202\240\202\304\202\304\012\202\255\202\276\202\263\202\242\201B\000\000\000\000\000\000"
};

char lbl_8014A8B0[16] = 
    "\000\000\000\000\000\000\000\000\000\000\000\000\?\200\000\000";

char lbl_8014A8C0[16] = 
    "\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000";

/* ケロフチャンピオンをめざすモードです。\r（ひとりよう） */
char lbl_8014A8D0[56] = 
    "\x83P\x83\x8D\x83t\x83`\x83\x83\x83\x93\x83s\x83I\x83\x93\x82\xF0\x82\xDF\x82\xB4\x82\xB7\x83\x82\x81[\x83h\x82\xC5\x82\xB7\x81" "B\015\x81i\x82\xD0\x82\xC6\x82\xE8\x82"
    "\xE6\x82\xA4\x81j\000\000\000";

/* キャラクターをえらんで対戦します。\r（ひとり～４にんよう） */
char lbl_8014A908[60] = 
    "\x83L\x83\x83\x83\x89\x83N\x83^\x81[\x82\xF0\x82\xA6\x82\xE7\x82\xF1\x82\xC5\x91\xCE\x90\xED\x82\xB5\x82\xDC\x82\xB7\x81" "B\015\x81i\x82\xD0\x82\xC6\x82\xE8\x81`\x82S\x82"
    "\xC9\x82\xF1\x82\xE6\x82\xA4\x81j\000\000\000";

/* いろいろな設定をします。 */
char lbl_8014A944[28] = 
    "\x82\xA2\x82\xEB\x82\xA2\x82\xEB\x82\xC8\x90\xDD\x92\xE8\x82\xF0\x82\xB5\x82\xDC\x82\xB7\x81" "B\000\000\000\000";

char lbl_8014A960[16] = 
    "\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000";

char lbl_8014A970[16] = 
    "\000\000\000\000\000\000\000\000\000\000\000\000\?\200\000\000";

char lbl_8014A980[16] = 
    "\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000";

char lbl_8014A990[16] = 
    "\000\000\000\000\000\000\000\000\000\000\000\000\?\200\000\000";

Color4f lbl_8014A9A0 = {0.0f, 0.0f, 0.0f, 1.0f};

Color4f lbl_8014A9B0 = {0.0f, 0.0f, 0.0f, 0.0f};

Color4f lbl_8014A9C0 = {0.0f, 0.0f, 0.0f, 0.0f};

Color4f lbl_8014A9D0 = {0.0f, 0.0f, 0.0f, 1.0f};

Color4f lbl_8014A9E0 = {0.0f, 0.0f, 0.0f, 1.0f};

Color4f lbl_8014A9F0 = {0.0f, 0.0f, 0.0f, 0.0f};

char lbl_8014AA00[16] = 
    "\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000";

char lbl_8014AA10[16] = 
    "\000\000\000\000\000\000\000\000\000\000\000\000\?\200\000\000";

/* #1  プリプリ */
char kScooterBcNameJp[16] = 
    "#1  \x83v\x83\x8A\x83v\x83\x8A\000\000\000\000";

/* ラビットビットせいのピンチをすくえ！ */
char kScooterBcTaglineJp[40] = 
    "\x83\x89\x83r\x83" "b\x83g\x83r\x83" "b\x83g\x82\xB9\x82\xA2\x82\xCC\x83s\x83\x93\x83`\x82\xF0\x82\xB7\x82\xAD\x82\xA6\x81I\000\000\000\000";

/* ラビットビットせいにすむ\rだいくさんのしょうねん\rケロケロキングはこのぼくだ！ */
char kScooterBcDescJp[80] = 
    "\x83\x89\x83r\x83" "b\x83g\x83r\x83" "b\x83g\x82\xB9\x82\xA2\x82\xC9\x82\xB7\x82\xDE\015\x82\xBE\x82\xA2\x82\xAD\x82\xB3\x82\xF1\x82\xCC\x82\xB5\x82\xE5\x82\xA4\x82\xCB\x82\xF1\015"
    "\x83P\x83\x8D\x83P\x83\x8D\x83L\x83\x93\x83O\x82\xCD\x82\xB1\x82\xCC\x82\xDA\x82\xAD\x82\xBE\x81I\000\000\000\000";

/* #2  バスケットくん */
char kPicwickBcNameJp[20] = 
    "#2  \x83o\x83X\x83P\x83" "b\x83g\x82\xAD\x82\xF1\000\000";

/* すべてのコースでしょうぶするですケット！ */
char kPicwickBcTaglineJp[44] = 
    "\x82\xB7\x82\xD7\x82\xC4\x82\xCC\x83R\x81[\x83X\x82\xC5\x82\xB5\x82\xE5\x82\xA4\x82\xD4\x82\xB7\x82\xE9\x82\xC5\x82\xB7\x83P\x83" "b\x83g\x81I\000\000\000\000";

/* ラビットおうがかってくれた\rプリプリのケロフのコーチ\r・・・で、おせわがかり。 */
char kPicwickBcDescJp[80] = 
    "\x83\x89\x83r\x83" "b\x83g\x82\xA8\x82\xA4\x82\xAA\x82\xA9\x82\xC1\x82\xC4\x82\xAD\x82\xEA\x82\xBD\015\x83v\x83\x8A\x83v\x83\x8A\x82\xCC\x83P\x83\x8D\x83t\x82\xCC\x83R\x81"
    "[\x83`\015\x81" "E\x81" "E\x81" "E\x82\xC5\x81" "A\x82\xA8\x82\xB9\x82\xED\x82\xAA\x82\xA9\x82\xE8\x81" "B\000\000\000\000";

/* #3  ペイペイ */
char kPanPan1BcNameJp[16] = 
    "#3  \x83y\x83" "C\x83y\x83" "C\000\000\000\000";

/* アチョッ！たおせるものなら、たおしてみるアル！ */
char kPanPan1BcTaglineJp[48] = 
    "\x83" "A\x83`\x83\x87\x83" "b\x81I\x82\xBD\x82\xA8\x82\xB9\x82\xE9\x82\xE0\x82\xCC\x82\xC8\x82\xE7\x81" "A\x82\xBD\x82\xA8\x82\xB5\x82\xC4\x82\xDD\x82\xE9\x83" "A\x83\x8B\x81I\000\000";

/* プーアールせいからきた\rカンフー・ケロファー\rあたまもかるいが、みもかるい。 */
char kPanPan1BcDescJp[76] = 
    "\x83v\x81[\x83" "A\x81[\x83\x8B\x82\xB9\x82\xA2\x82\xA9\x82\xE7\x82\xAB\x82\xBD\015\x83J\x83\x93\x83t\x81[\x81" "E\x83P\x83\x8D\x83t\x83@\x81[\015\x82\xA0\x82\xBD"
    "\x82\xDC\x82\xE0\x82\xA9\x82\xE9\x82\xA2\x82\xAA\x81" "A\x82\xDD\x82\xE0\x82\xA9\x82\xE9\x82\xA2\x81" "B\000\000";

/* #4  ペイペイ */
char kPanPan2BcNameJp[16] = 
    "#4  \x83y\x83" "C\x83y\x83" "C\000\000\000\000";

/* リベンジアル！まえよりかなり、てごわいアルよ！ */
char kPanPan2BcTaglineJp[48] = 
    "\x83\x8A\x83x\x83\x93\x83W\x83" "A\x83\x8B\x81I\x82\xDC\x82\xA6\x82\xE6\x82\xE8\x82\xA9\x82\xC8\x82\xE8\x81" "A\x82\xC4\x82\xB2\x82\xED\x82\xA2\x83" "A\x83\x8B\x82\xE6\x81I\000\000";

/* げんしじだいから、しんかした\rスペースパンダ・・・ってゆーか\rうちゅうふく、きただけ・・・。 */
char kPanPan2BcDescJp[92] = 
    "\x82\xB0\x82\xF1\x82\xB5\x82\xB6\x82\xBE\x82\xA2\x82\xA9\x82\xE7\x81" "A\x82\xB5\x82\xF1\x82\xA9\x82\xB5\x82\xBD\015\x83X\x83y\x81[\x83X\x83p\x83\x93\x83_\x81" "E\x81" "E\x81"
    "E\x82\xC1\x82\xC4\x82\xE4\x81[\x82\xA9\015\x82\xA4\x82\xBF\x82\xE3\x82\xA4\x82\xD3\x82\xAD\x81" "A\x82\xAB\x82\xBD\x82\xBE\x82\xAF\x81" "E\x81" "E\x81" "E\x81" "B\000\000";

/* #5  ダルひめ */
char kPrincessTippi1BcNameJp[16] = 
    "#5  \x83_\x83\x8B\x82\xD0\x82\xDF\000\000\000\000";

/* あたまクラクラ～…なアタシをたおせる？ */
char kPrincessTippi1BcTaglineJp[40] = 
    "\x82\xA0\x82\xBD\x82\xDC\x83N\x83\x89\x83N\x83\x89\x81`\x81" "c\x82\xC8\x83" "A\x83^\x83V\x82\xF0\x82\xBD\x82\xA8\x82\xB9\x82\xE9\x81H\000\000";

/* ほんみょう、アナスタシア・ダルー\rサンダルせいのおひめさま。\rチョーていけつあつ。 */
char kPrincessTippi1BcDescJp[84] = 
    "\x82\xD9\x82\xF1\x82\xDD\x82\xE5\x82\xA4\x81" "A\x83" "A\x83i\x83X\x83^\x83V\x83" "A\x81" "E\x83_\x83\x8B\x81[\015\x83T\x83\x93\x83_\x83\x8B\x82\xB9\x82\xA2\x82\xCC\x82"
    "\xA8\x82\xD0\x82\xDF\x82\xB3\x82\xDC\x81" "B\015\x83`\x83\x87\x81[\x82\xC4\x82\xA2\x82\xAF\x82\xC2\x82\xA0\x82\xC2\x81" "B\000\000\000\000";

/* #6  ダルひめ */
char kPrincessTippi2BcNameJp[16] = 
    "#6  \x83_\x83\x8B\x82\xD0\x82\xDF\000\000\000\000";

/* とくいわざは、たちくらみスーパーショットよ！ */
char kPrincessTippi2BcTaglineJp[48] = 
    "\x82\xC6\x82\xAD\x82\xA2\x82\xED\x82\xB4\x82\xCD\x81" "A\x82\xBD\x82\xBF\x82\xAD\x82\xE7\x82\xDD\x83X\x81[\x83p\x81[\x83V\x83\x87\x83" "b\x83g\x82\xE6\x81I\000\000\000\000";

/* あたまにかぶってるのは\rフィッシュ。\rダルひめのおめつけやく。 */
char kPrincessTippi2BcDescJp[64] = 
    "\x82\xA0\x82\xBD\x82\xDC\x82\xC9\x82\xA9\x82\xD4\x82\xC1\x82\xC4\x82\xE9\x82\xCC\x82\xCD\015\x83t\x83" "B\x83" "b\x83V\x83\x85\x81" "B\015\x83_\x83\x8B\x82\xD0\x82\xDF\x82\xCC\x82\xA8"
    "\x82\xDF\x82\xC2\x82\xAF\x82\xE2\x82\xAD\x81" "B\000\000\000\000";

/* #7  アダムスキ */
char kKosmo1BcNameJp[16] = 
    "#7  \x83" "A\x83_\x83\x80\x83X\x83L\000\000";

/* こうせんじゅうが、おきにいり！ビビビビビ！ */
char kKosmo1BcTaglineJp[44] = 
    "\x82\xB1\x82\xA4\x82\xB9\x82\xF1\x82\xB6\x82\xE3\x82\xA4\x82\xAA\x81" "A\x82\xA8\x82\xAB\x82\xC9\x82\xA2\x82\xE8\x81I\x83r\x83r\x83r\x83r\x83r\x81I\000\000";

/* エリア２１せいうんからやってきた\rはじめてあったひとは\rとりあえず、じゅうでうってみる。 */
char kKosmo1BcDescJp[88] = 
    "\x83G\x83\x8A\x83" "A\x82Q\x82P\x82\xB9\x82\xA2\x82\xA4\x82\xF1\x82\xA9\x82\xE7\x82\xE2\x82\xC1\x82\xC4\x82\xAB\x82\xBD\015\x82\xCD\x82\xB6\x82\xDF\x82\xC4\x82\xA0\x82\xC1\x82\xBD\x82"
    "\xD0\x82\xC6\x82\xCD\015\x82\xC6\x82\xE8\x82\xA0\x82\xA6\x82\xB8\x81" "A\x82\xB6\x82\xE3\x82\xA4\x82\xC5\x82\xA4\x82\xC1\x82\xC4\x82\xDD\x82\xE9\x81" "B\000\000";

/* #8  アダムスキ */
char kKosmo2BcNameJp[16] = 
    "#8  \x83" "A\x83_\x83\x80\x83X\x83L\000\000";

/* アロハでキメた、イキなヤツ！ウクレレ、ポロ～ン。 */
char kKosmo2BcTaglineJp[52] = 
    "\x83" "A\x83\x8D\x83n\x82\xC5\x83L\x83\x81\x82\xBD\x81" "A\x83" "C\x83L\x82\xC8\x83\x84\x83" "c\x81I\x83" "E\x83N\x83\x8C\x83\x8C\x81" "A\x83|\x83\x8D\x81`\x83\x93\x81" "B"
    "\000\000\000\000";

/* オシャレにめざめたアダムスキ\rただいまカノジョぼしゅうちゅう。\r */
char kKosmo2BcDescJp[64] = 
    "\x83I\x83V\x83\x83\x83\x8C\x82\xC9\x82\xDF\x82\xB4\x82\xDF\x82\xBD\x83" "A\x83_\x83\x80\x83X\x83L\015\x82\xBD\x82\xBE\x82\xA2\x82\xDC\x83J\x83m\x83W\x83\x87\x82\xDA\x82"
    "\xB5\x82\xE3\x82\xA4\x82\xBF\x82\xE3\x82\xA4\x81" "B\015\000\000";

/* #9  ペンギンロボ */
char kSirWaddlelot1BcNameJp[20] = 
    "#9  \x83y\x83\x93\x83M\x83\x93\x83\x8D\x83{\000\000\000\000";

/* ロボットだけどすぐとまる。だってゼンマイじかけだもん。 */
char kSirWaddlelot1BcTaglineJp[56] = 
    "\x83\x8D\x83{\x83" "b\x83g\x82\xBE\x82\xAF\x82\xC7\x82\xB7\x82\xAE\x82\xC6\x82\xDC\x82\xE9\x81" "B\x82\xBE\x82\xC1\x82\xC4\x83[\x83\x93\x83}\x83" "C\x82\xB6\x82\xA9\x82\xAF\x82\xBE"
    "\x82\xE0\x82\xF1\x81" "B\000\000";

/* クリオネがつくった\rペンギンがたロボット\rスパナハンマーモデル。 */
char kSirWaddlelot1BcDescJp[64] = 
    "\x83N\x83\x8A\x83I\x83l\x82\xAA\x82\xC2\x82\xAD\x82\xC1\x82\xBD\015\x83y\x83\x93\x83M\x83\x93\x82\xAA\x82\xBD\x83\x8D\x83{\x83" "b\x83g\015\x83X\x83p\x83i\x83n"
    "\x83\x93\x83}\x81[\x83\x82\x83" "f\x83\x8B\x81" "B\000\000";

/* #10  ペンギンロボ */
char kSirWaddlelot2BcNameJp[20] = 
    "#10  \x83y\x83\x93\x83M\x83\x93\x83\x8D\x83{\000\000\000";

/* ゼンマイは、やさしくまいてね、おれるから…。 */
char kSirWaddlelot2BcTaglineJp[48] = 
    "\x83[\x83\x93\x83}\x83" "C\x82\xCD\x81" "A\x82\xE2\x82\xB3\x82\xB5\x82\xAD\x82\xDC\x82\xA2\x82\xC4\x82\xCB\x81" "A\x82\xA8\x82\xEA\x82\xE9\x82\xA9\x82\xE7\x81" "c\x81" "B\000\000\000\000";

/* ペンギンだけど、およげない\rだって、およぐとサビちゃうの。\rサカナハンマーモデル。 */
char kSirWaddlelot2BcDescJp[84] = 
    "\x83y\x83\x93\x83M\x83\x93\x82\xBE\x82\xAF\x82\xC7\x81" "A\x82\xA8\x82\xE6\x82\xB0\x82\xC8\x82\xA2\015\x82\xBE\x82\xC1\x82\xC4\x81" "A\x82\xA8\x82\xE6\x82\xAE\x82\xC6\x83T\x83r\x82"
    "\xBF\x82\xE1\x82\xA4\x82\xCC\x81" "B\015\x83T\x83J\x83i\x83n\x83\x93\x83}\x81[\x83\x82\x83" "f\x83\x8B\x81" "B\000\000\000\000";

/* #11  ポチ＆タマ */
char kSparkyWhoosh1BcNameJp[16] = 
    "#11  \x83|\x83`\x81\x95\x83^\x83}\000";

/* ゲームいのち！…だけど、いのちはもってない…。 */
char kSparkyWhoosh1BcTaglineJp[48] = 
    "\x83Q\x81[\x83\x80\x82\xA2\x82\xCC\x82\xBF\x81I\x81" "c\x82\xBE\x82\xAF\x82\xC7\x81" "A\x82\xA2\x82\xCC\x82\xBF\x82\xCD\x82\xE0\x82\xC1\x82\xC4\x82\xC8\x82\xA2\x81" "c\x81" "B\000\000";

/* まかいのゲーマーケロファーコンビ\rポチはアクションけい、\rタマはRPGけいがとくい。 */
char kSparkyWhoosh1BcDescJp[80] = 
    "\x82\xDC\x82\xA9\x82\xA2\x82\xCC\x83Q\x81[\x83}\x81[\x83P\x83\x8D\x83t\x83@\x81[\x83R\x83\x93\x83r\015\x83|\x83`\x82\xCD\x83" "A\x83N\x83V\x83\x87\x83"
    "\x93\x82\xAF\x82\xA2\x81" "A\015\x83^\x83}\x82\xCDRPG\x82\xAF\x82\xA2\x82\xAA\x82\xC6\x82\xAD\x82\xA2\x81" "B\000";

/* #12  ポチ＆タマ */
char kSparkyWhoosh2BcNameJp[16] = 
    "#12  \x83|\x83`\x81\x95\x83^\x83}\000";

/* ゲームがなくちゃしんじゃうよ…って、もうしんでるって。 */
char kSparkyWhoosh2BcTaglineJp[56] = 
    "\x83Q\x81[\x83\x80\x82\xAA\x82\xC8\x82\xAD\x82\xBF\x82\xE1\x82\xB5\x82\xF1\x82\xB6\x82\xE1\x82\xA4\x82\xE6\x81" "c\x82\xC1\x82\xC4\x81" "A\x82\xE0\x82\xA4\x82\xB5\x82\xF1\x82\xC5\x82\xE9"
    "\x82\xC1\x82\xC4\x81" "B\000\000";

/* ゲームしながらケロフをするのは\rタイヘンなので、ケロフのゲームが\rでるのをまちのぞんでいる。 */
char kSparkyWhoosh2BcDescJp[92] = 
    "\x83Q\x81[\x83\x80\x82\xB5\x82\xC8\x82\xAA\x82\xE7\x83P\x83\x8D\x83t\x82\xF0\x82\xB7\x82\xE9\x82\xCC\x82\xCD\015\x83^\x83" "C\x83w\x83\x93\x82\xC8\x82\xCC\x82\xC5\x81" "A\x83"
    "P\x83\x8D\x83t\x82\xCC\x83Q\x81[\x83\x80\x82\xAA\015\x82\xC5\x82\xE9\x82\xCC\x82\xF0\x82\xDC\x82\xBF\x82\xCC\x82\xBC\x82\xF1\x82\xC5\x82\xA2\x82\xE9\x81" "B\000\000";

/* #13  ゴルゴンゾーラ */
char kLunk1BcNameJp[20] = 
    "#13  \x83S\x83\x8B\x83S\x83\x93\x83]\x81[\x83\x89\000";

/* ひとを、おどかすのがしゅみです…おどろいて！ */
char kLunk1BcTaglineJp[48] = 
    "\x82\xD0\x82\xC6\x82\xF0\x81" "A\x82\xA8\x82\xC7\x82\xA9\x82\xB7\x82\xCC\x82\xAA\x82\xB5\x82\xE3\x82\xDD\x82\xC5\x82\xB7\x81" "c\x82\xA8\x82\xC7\x82\xEB\x82\xA2\x82\xC4\x81I\000\000\000\000";

/* ロケンロールせいからきた\rイワでできてるイワオトコ\rきはやさしくて、ちからもち！ */
char kLunk1BcDescJp[80] = 
    "\x83\x8D\x83P\x83\x93\x83\x8D\x81[\x83\x8B\x82\xB9\x82\xA2\x82\xA9\x82\xE7\x82\xAB\x82\xBD\015\x83" "C\x83\x8F\x82\xC5\x82\xC5\x82\xAB\x82\xC4\x82\xE9\x83" "C\x83\x8F\x83I\x83g\x83"
    "R\015\x82\xAB\x82\xCD\x82\xE2\x82\xB3\x82\xB5\x82\xAD\x82\xC4\x81" "A\x82\xBF\x82\xA9\x82\xE7\x82\xE0\x82\xBF\x81I\000\000";

/* #14  ゴルゴンゾーラ */
char kLunk2BcNameJp[20] = 
    "#14  \x83S\x83\x8B\x83S\x83\x93\x83]\x81[\x83\x89\000";

/* へんそうしてでも、おどかします…おねがい、おどろいて。 */
char kLunk2BcTaglineJp[56] = 
    "\x82\xD6\x82\xF1\x82\xBB\x82\xA4\x82\xB5\x82\xC4\x82\xC5\x82\xE0\x81" "A\x82\xA8\x82\xC7\x82\xA9\x82\xB5\x82\xDC\x82\xB7\x81" "c\x82\xA8\x82\xCB\x82\xAA\x82\xA2\x81" "A\x82\xA8\x82\xC7\x82\xEB"
    "\x82\xA2\x82\xC4\x81" "B\000\000";

/* みためはごっついけど\rしゅみは、あみぐるみづくり\rさいきん、かたこりになやんでる。 */
char kLunk2BcDescJp[84] = 
    "\x82\xDD\x82\xBD\x82\xDF\x82\xCD\x82\xB2\x82\xC1\x82\xC2\x82\xA2\x82\xAF\x82\xC7\015\x82\xB5\x82\xE3\x82\xDD\x82\xCD\x81" "A\x82\xA0\x82\xDD\x82\xAE\x82\xE9\x82\xDD\x82\xC3\x82\xAD\x82\xE8\015"
    "\x82\xB3\x82\xA2\x82\xAB\x82\xF1\x81" "A\x82\xA9\x82\xBD\x82\xB1\x82\xE8\x82\xC9\x82\xC8\x82\xE2\x82\xF1\x82\xC5\x82\xE9\x81" "B\000\000\000\000";

/* #15  チョキ */
char kPappyBcNameJp[12] = 
    "#15  \x83`\x83\x87\x83L\000";

/* １０ばいに、おおきくしても、まだちいさい。 */
char kPappyBcTaglineJp[44] = 
    "\x82P\x82O\x82\xCE\x82\xA2\x82\xC9\x81" "A\x82\xA8\x82\xA8\x82\xAB\x82\xAD\x82\xB5\x82\xC4\x82\xE0\x81" "A\x82\xDC\x82\xBE\x82\xBF\x82\xA2\x82\xB3\x82\xA2\x81" "B\000\000";

/* ケルケロンせいにはえる\rジャカジャカプラントのたね\rくちはわるいが、きまえはいい！ */
char kPappyBcDescJp[84] = 
    "\x83P\x83\x8B\x83P\x83\x8D\x83\x93\x82\xB9\x82\xA2\x82\xC9\x82\xCD\x82\xA6\x82\xE9\015\x83W\x83\x83\x83J\x83W\x83\x83\x83J\x83v\x83\x89\x83\x93\x83g\x82\xCC\x82\xBD\x82"
    "\xCB\015\x82\xAD\x82\xBF\x82\xCD\x82\xED\x82\xE9\x82\xA2\x82\xAA\x81" "A\x82\xAB\x82\xDC\x82\xA6\x82\xCD\x82\xA2\x82\xA2\x81I\000\000\000\000";

/* #16  グー・チョキ・パー */
char kPepePappyPapooBcNameJp[24] = 
    "#16  \x83O\x81[\x81" "E\x83`\x83\x87\x83L\x81" "E\x83p\x81[\000";

/* ３しょくそろうと、てごわいぞー！ */
char kPepePappyPapooBcTaglineJp[36] = 
    "\x82R\x82\xB5\x82\xE5\x82\xAD\x82\xBB\x82\xEB\x82\xA4\x82\xC6\x81" "A\x82\xC4\x82\xB2\x82\xED\x82\xA2\x82\xBC\x81[\x81I\000\000\000\000";

/* たね３きょうだい\rあかいのが、じなんのパーで\rあおいのが、さんなんのグー。 */
char kPepePappyPapooBcDescJp[76] = 
    "\x82\xBD\x82\xCB\x82R\x82\xAB\x82\xE5\x82\xA4\x82\xBE\x82\xA2\015\x82\xA0\x82\xA9\x82\xA2\x82\xCC\x82\xAA\x81" "A\x82\xB6\x82\xC8\x82\xF1\x82\xCC\x83p\x81[\x82\xC5\015\x82\xA0\x82\xA8"
    "\x82\xA2\x82\xCC\x82\xAA\x81" "A\x82\xB3\x82\xF1\x82\xC8\x82\xF1\x82\xCC\x83O\x81[\x81" "B\000\000\000\000";

/* #17  ガシャポン・ムック */
char kGumbahGooBcNameJp[24] = 
    "#17  \x83K\x83V\x83\x83\x83|\x83\x93\x81" "E\x83\x80\x83" "b\x83N\000";

/* オレさまがケロケロキングだ！しょうたいはヒ・ミ・ツ！ */
char kGumbahGooBcTaglineJp[56] = 
    "\x83I\x83\x8C\x82\xB3\x82\xDC\x82\xAA\x83P\x83\x8D\x83P\x83\x8D\x83L\x83\x93\x83O\x82\xBE\x81I\x82\xB5\x82\xE5\x82\xA4\x82\xBD\x82\xA2\x82\xCD\x83q\x81" "E\x83~\x81" "E"
    "\x83" "c\x81I\000\000\000\000";

/* ケロフトーナメントのくろまく\rケロフがむちゃくちゃつよいのは\rどんどんアイテムだせるから？？ */
char kGumbahGooBcDescJp[92] = 
    "\x83P\x83\x8D\x83t\x83g\x81[\x83i\x83\x81\x83\x93\x83g\x82\xCC\x82\xAD\x82\xEB\x82\xDC\x82\xAD\015\x83P\x83\x8D\x83t\x82\xAA\x82\xDE\x82\xBF\x82\xE1\x82\xAD\x82\xBF\x82"
    "\xE1\x82\xC2\x82\xE6\x82\xA2\x82\xCC\x82\xCD\015\x82\xC7\x82\xF1\x82\xC7\x82\xF1\x83" "A\x83" "C\x83" "e\x83\x80\x82\xBE\x82\xB9\x82\xE9\x82\xA9\x82\xE7\x81H\x81H\000\000";

/* #18  バブル */
char kBubbleBcNameJp[12] = 
    "#18  \x83o\x83u\x83\x8B\000";

/* いちばんでっかいバブルをゲットしよう！ */
char kBubbleBcTaglineJp[40] = 
    "\x82\xA2\x82\xBF\x82\xCE\x82\xF1\x82\xC5\x82\xC1\x82\xA9\x82\xA2\x83o\x83u\x83\x8B\x82\xF0\x83Q\x83" "b\x83g\x82\xB5\x82\xE6\x82\xA4\x81I\000\000";

/* セッケンせいにおおあめがふると\rブクブクうまれて、やってくる\rナゾのしゃぼんだま。 */
char kBubbleBcDescJp[84] = 
    "\x83Z\x83" "b\x83P\x83\x93\x82\xB9\x82\xA2\x82\xC9\x82\xA8\x82\xA8\x82\xA0\x82\xDF\x82\xAA\x82\xD3\x82\xE9\x82\xC6\015\x83u\x83N\x83u\x83N\x82\xA4\x82\xDC\x82\xEA\x82\xC4\x81"
    "A\x82\xE2\x82\xC1\x82\xC4\x82\xAD\x82\xE9\015\x83i\x83]\x82\xCC\x82\xB5\x82\xE1\x82\xDA\x82\xF1\x82\xBE\x82\xDC\x81" "B\000\000\000\000";

/* #19  ハエ */
char kFlyBcNameJp[12] = 
    "#19  \x83n\x83G\000\000\000";

/* カエルのごちそう、どんどんどんどんたべさせよう！ */
char kFlyBcTaglineJp[52] = 
    "\x83J\x83G\x83\x8B\x82\xCC\x82\xB2\x82\xBF\x82\xBB\x82\xA4\x81" "A\x82\xC7\x82\xF1\x82\xC7\x82\xF1\x82\xC7\x82\xF1\x82\xC7\x82\xF1\x82\xBD\x82\xD7\x82\xB3\x82\xB9\x82\xE6\x82\xA4\x81I"
    "\000\000\000\000";

/* キンとドクではおおちがい\rウンちゃんのまわりで\rハエコンボ、ゲットだ！ */
char kFlyBcDescJp[72] = 
    "\x83L\x83\x93\x82\xC6\x83h\x83N\x82\xC5\x82\xCD\x82\xA8\x82\xA8\x82\xBF\x82\xAA\x82\xA2\015\x83" "E\x83\x93\x82\xBF\x82\xE1\x82\xF1\x82\xCC\x82\xDC\x82\xED\x82\xE8\x82\xC5\015\x83n"
    "\x83G\x83R\x83\x93\x83{\x81" "A\x83Q\x83" "b\x83g\x82\xBE\x81I\000\000\000\000";

/* #20  クモ＋クモのす */
char kSpiderWebBcNameJp[20] = 
    "#20  \x83N\x83\x82\x81{\x83N\x83\x82\x82\xCC\x82\xB7\000";

/* まるでカエルのトランポリン。ピョンピョンはねさせよう。 */
char kSpiderWebBcTaglineJp[56] = 
    "\x82\xDC\x82\xE9\x82\xC5\x83J\x83G\x83\x8B\x82\xCC\x83g\x83\x89\x83\x93\x83|\x83\x8A\x83\x93\x81" "B\x83s\x83\x87\x83\x93\x83s\x83\x87\x83\x93\x82\xCD\x82\xCB\x82\xB3\x82\xB9"
    "\x82\xE6\x82\xA4\x81" "B\000\000";

/* ただのクモじゃないよ\rクモールじんっていううちゅうじん\rカエルをつかまえたがっている。 */
char kSpiderWebBcDescJp[88] = 
    "\x82\xBD\x82\xBE\x82\xCC\x83N\x83\x82\x82\xB6\x82\xE1\x82\xC8\x82\xA2\x82\xE6\015\x83N\x83\x82\x81[\x83\x8B\x82\xB6\x82\xF1\x82\xC1\x82\xC4\x82\xA2\x82\xA4\x82\xA4\x82\xBF\x82\xE3\x82"
    "\xA4\x82\xB6\x82\xF1\015\x83J\x83G\x83\x8B\x82\xF0\x82\xC2\x82\xA9\x82\xDC\x82\xA6\x82\xBD\x82\xAA\x82\xC1\x82\xC4\x82\xA2\x82\xE9\x81" "B\000\000\000\000";

/* #21  ヘビ */
char kSnakeBcNameJp[12] = 
    "#21  \x83w\x83r\000\000\000";

/* かまれても、かまれても、レバガチャでにげろ！ */
char kSnakeBcTaglineJp[48] = 
    "\x82\xA9\x82\xDC\x82\xEA\x82\xC4\x82\xE0\x81" "A\x82\xA9\x82\xDC\x82\xEA\x82\xC4\x82\xE0\x81" "A\x83\x8C\x83o\x83K\x83`\x83\x83\x82\xC5\x82\xC9\x82\xB0\x82\xEB\x81I\000\000\000\000";

/* ただのヘビじゃないよ\rしょうたいは、ヘビビせいじん\rカエルをたべたがっている。 */
char kSnakeBcDescJp[80] = 
    "\x82\xBD\x82\xBE\x82\xCC\x83w\x83r\x82\xB6\x82\xE1\x82\xC8\x82\xA2\x82\xE6\015\x82\xB5\x82\xE5\x82\xA4\x82\xBD\x82\xA2\x82\xCD\x81" "A\x83w\x83r\x83r\x82\xB9\x82\xA2\x82\xB6\x82"
    "\xF1\015\x83J\x83G\x83\x8B\x82\xF0\x82\xBD\x82\xD7\x82\xBD\x82\xAA\x82\xC1\x82\xC4\x82\xA2\x82\xE9\x81" "B\000\000\000\000";

/* #22  プテラ */
char kDinoBirdBcNameJp[12] = 
    "#22  \x83v\x83" "e\x83\x89\000";

/* おかのうえにいきたかったら、タマゴがめじるし。 */
char kDinoBirdBcTaglineJp[48] = 
    "\x82\xA8\x82\xA9\x82\xCC\x82\xA4\x82\xA6\x82\xC9\x82\xA2\x82\xAB\x82\xBD\x82\xA9\x82\xC1\x82\xBD\x82\xE7\x81" "A\x83^\x83}\x83S\x82\xAA\x82\xDF\x82\xB6\x82\xE9\x82\xB5\x81" "B\000\000";

/* おおむかしの、きょうりゅう\rクリオネがかがくのちからで\rよみがえらせた。 */
char kDinoBirdBcDescJp[72] = 
    "\x82\xA8\x82\xA8\x82\xDE\x82\xA9\x82\xB5\x82\xCC\x81" "A\x82\xAB\x82\xE5\x82\xA4\x82\xE8\x82\xE3\x82\xA4\015\x83N\x83\x8A\x83I\x83l\x82\xAA\x82\xA9\x82\xAA\x82\xAD\x82\xCC\x82\xBF\x82"
    "\xA9\x82\xE7\x82\xC5\015\x82\xE6\x82\xDD\x82\xAA\x82\xA6\x82\xE7\x82\xB9\x82\xBD\x81" "B\000\000";

/* #23  フロッギー・キャノン */
char kFrogLauncherBcNameJp[28] = 
    "#23  \x83t\x83\x8D\x83" "b\x83M\x81[\x81" "E\x83L\x83\x83\x83m\x83\x93\000\000\000";

/* パックン！ドカン！で、ひとっとび！ */
char kFrogLauncherBcTaglineJp[36] = 
    "\x83p\x83" "b\x83N\x83\x93\x81I\x83h\x83J\x83\x93\x81I\x82\xC5\x81" "A\x82\xD0\x82\xC6\x82\xC1\x82\xC6\x82\xD1\x81I\000\000";

/* パッピンペットンにいる\rおそうじロボット\rゴミはおしりから、ふっとばす！ */
char kFrogLauncherBcDescJp[72] = 
    "\x83p\x83" "b\x83s\x83\x93\x83y\x83" "b\x83g\x83\x93\x82\xC9\x82\xA2\x82\xE9\015\x82\xA8\x82\xBB\x82\xA4\x82\xB6\x83\x8D\x83{\x83" "b\x83g\015\x83S\x83~\x82\xCD\x82\xA8"
    "\x82\xB5\x82\xE8\x82\xA9\x82\xE7\x81" "A\x82\xD3\x82\xC1\x82\xC6\x82\xCE\x82\xB7\x81I\000\000";

/* #24  サンショウウオ */
char kSalamanderBcNameJp[20] = 
    "#24  \x83T\x83\x93\x83V\x83\x87\x83" "E\x83" "E\x83I\000";

/* すいちゅうから、いきなりパクッとくいつくぞ！ */
char kSalamanderBcTaglineJp[48] = 
    "\x82\xB7\x82\xA2\x82\xBF\x82\xE3\x82\xA4\x82\xA9\x82\xE7\x81" "A\x82\xA2\x82\xAB\x82\xC8\x82\xE8\x83p\x83N\x83" "b\x82\xC6\x82\xAD\x82\xA2\x82\xC2\x82\xAD\x82\xBC\x81I\000\000\000\000";

/* ケルケロンせいのいけにいる\rとりあえずカエルにくいつくけど\rおいしくないから、はきだしちゃう。 */
char kSalamanderBcDescJp[96] = 
    "\x83P\x83\x8B\x83P\x83\x8D\x83\x93\x82\xB9\x82\xA2\x82\xCC\x82\xA2\x82\xAF\x82\xC9\x82\xA2\x82\xE9\015\x82\xC6\x82\xE8\x82\xA0\x82\xA6\x82\xB8\x83J\x83G\x83\x8B\x82\xC9\x82\xAD\x82"
    "\xA2\x82\xC2\x82\xAD\x82\xAF\x82\xC7\015\x82\xA8\x82\xA2\x82\xB5\x82\xAD\x82\xC8\x82\xA2\x82\xA9\x82\xE7\x81" "A\x82\xCD\x82\xAB\x82\xBE\x82\xB5\x82\xBF\x82\xE1\x82\xA4\x81" "B\000\000\000\000";

/* #25  ブリザードン */
char kBlizzardMonsterBcNameJp[20] = 
    "#25  \x83u\x83\x8A\x83U\x81[\x83h\x83\x93\000\000\000";

/* ちかづくカエルはグルグルまわしてふっとばす！ */
char kBlizzardMonsterBcTaglineJp[48] = 
    "\x82\xBF\x82\xA9\x82\xC3\x82\xAD\x83J\x83G\x83\x8B\x82\xCD\x83O\x83\x8B\x83O\x83\x8B\x82\xDC\x82\xED\x82\xB5\x82\xC4\x82\xD3\x82\xC1\x82\xC6\x82\xCE\x82\xB7\x81I\000\000\000\000";

/* たつまきが、しんかした、いきもの\rけっこうアタマはいいらしく\rみんな、どくしょがだいすき！ */
char kBlizzardMonsterBcDescJp[92] = 
    "\x82\xBD\x82\xC2\x82\xDC\x82\xAB\x82\xAA\x81" "A\x82\xB5\x82\xF1\x82\xA9\x82\xB5\x82\xBD\x81" "A\x82\xA2\x82\xAB\x82\xE0\x82\xCC\015\x82\xAF\x82\xC1\x82\xB1\x82\xA4\x83" "A\x83^\x83}\x82"
    "\xCD\x82\xA2\x82\xA2\x82\xE7\x82\xB5\x82\xAD\015\x82\xDD\x82\xF1\x82\xC8\x81" "A\x82\xC7\x82\xAD\x82\xB5\x82\xE5\x82\xAA\x82\xBE\x82\xA2\x82\xB7\x82\xAB\x81I\000\000\000\000";

/* #26  マタマタ */
char kTinyTeesBcNameJp[16] = 
    "#26  \x83}\x83^\x83}\x83^\000\000\000";

/* ケルケロンのもりの、ふしぎないきもの。 */
char kTinyTeesBcTaglineJp[40] = 
    "\x83P\x83\x8B\x83P\x83\x8D\x83\x93\x82\xCC\x82\xE0\x82\xE8\x82\xCC\x81" "A\x82\xD3\x82\xB5\x82\xAC\x82\xC8\x82\xA2\x82\xAB\x82\xE0\x82\xCC\x81" "B\000\000";

/* どこからともなく、あつまってきて\rケルケロンのかみさまに\rならんでいのりをささげている。 */
char kTinyTeesBcDescJp[88] = 
    "\x82\xC7\x82\xB1\x82\xA9\x82\xE7\x82\xC6\x82\xE0\x82\xC8\x82\xAD\x81" "A\x82\xA0\x82\xC2\x82\xDC\x82\xC1\x82\xC4\x82\xAB\x82\xC4\015\x83P\x83\x8B\x83P\x83\x8D\x83\x93\x82\xCC\x82\xA9\x82"
    "\xDD\x82\xB3\x82\xDC\x82\xC9\015\x82\xC8\x82\xE7\x82\xF1\x82\xC5\x82\xA2\x82\xCC\x82\xE8\x82\xF0\x82\xB3\x82\xB3\x82\xB0\x82\xC4\x82\xA2\x82\xE9\x81" "B\000\000";

/* #27  オオグチアナ */
char kChompBcNameJp[20] = 
    "#27  \x83I\x83I\x83O\x83`\x83" "A\x83i\000\000\000";

/* そんなにこわがらないで、たべられてみれば？ */
char kChompBcTaglineJp[44] = 
    "\x82\xBB\x82\xF1\x82\xC8\x82\xC9\x82\xB1\x82\xED\x82\xAA\x82\xE7\x82\xC8\x82\xA2\x82\xC5\x81" "A\x82\xBD\x82\xD7\x82\xE7\x82\xEA\x82\xC4\x82\xDD\x82\xEA\x82\xCE\x81H\000\000";

/* くちびるにふれると\rパクッっとひとのみ\rでもいがいにロマンチスト。 */
char kChompBcDescJp[68] = 
    "\x82\xAD\x82\xBF\x82\xD1\x82\xE9\x82\xC9\x82\xD3\x82\xEA\x82\xE9\x82\xC6\015\x83p\x83N\x83" "b\x82\xC1\x82\xC6\x82\xD0\x82\xC6\x82\xCC\x82\xDD\015\x82\xC5\x82\xE0\x82\xA2\x82\xAA\x82\xA2"
    "\x82\xC9\x83\x8D\x83}\x83\x93\x83`\x83X\x83g\x81" "B\000\000\000\000";

/* #28  ブラックホール */
char kBlackHoleBcNameJp[20] = 
    "#28  \x83u\x83\x89\x83" "b\x83N\x83z\x81[\x83\x8B\000";

/* そばをとおっただけで、すいこまれちゃう。 */
char kBlackHoleBcTaglineJp[44] = 
    "\x82\xBB\x82\xCE\x82\xF0\x82\xC6\x82\xA8\x82\xC1\x82\xBD\x82\xBE\x82\xAF\x82\xC5\x81" "A\x82\xB7\x82\xA2\x82\xB1\x82\xDC\x82\xEA\x82\xBF\x82\xE1\x82\xA4\x81" "B\000\000\000\000";

/* なかよしふたりぐみでうかんでる\rでもそばにはちかづけないの\rおたがいのことすいこんじゃうから。 */
char kBlackHoleBcDescJp[96] = 
    "\x82\xC8\x82\xA9\x82\xE6\x82\xB5\x82\xD3\x82\xBD\x82\xE8\x82\xAE\x82\xDD\x82\xC5\x82\xA4\x82\xA9\x82\xF1\x82\xC5\x82\xE9\015\x82\xC5\x82\xE0\x82\xBB\x82\xCE\x82\xC9\x82\xCD\x82\xBF\x82\xA9\x82"
    "\xC3\x82\xAF\x82\xC8\x82\xA2\x82\xCC\015\x82\xA8\x82\xBD\x82\xAA\x82\xA2\x82\xCC\x82\xB1\x82\xC6\x82\xB7\x82\xA2\x82\xB1\x82\xF1\x82\xB6\x82\xE1\x82\xA4\x82\xA9\x82\xE7\x81" "B\000\000\000\000";

/* #29  マンモス */
char kWoollyBcNameJp[16] = 
    "#29  \x83}\x83\x93\x83\x82\x83X\000\000\000";

/* パオー！パオパオッ！パオーーーーッ！ */
char kWoollyBcTaglineJp[40] = 
    "\x83p\x83I\x81[\x81I\x83p\x83I\x83p\x83I\x83" "b\x81I\x83p\x83I\x81[\x81[\x81[\x81[\x83" "b\x81I\000\000\000\000";

/* クリオネがかがくのちからで\rよみがえらせてケルケロンせいで\rかっているおおむかしのいきもの。 */
char kWoollyBcDescJp[92] = 
    "\x83N\x83\x8A\x83I\x83l\x82\xAA\x82\xA9\x82\xAA\x82\xAD\x82\xCC\x82\xBF\x82\xA9\x82\xE7\x82\xC5\015\x82\xE6\x82\xDD\x82\xAA\x82\xA6\x82\xE7\x82\xB9\x82\xC4\x83P\x83\x8B\x83P\x83"
    "\x8D\x83\x93\x82\xB9\x82\xA2\x82\xC5\015\x82\xA9\x82\xC1\x82\xC4\x82\xA2\x82\xE9\x82\xA8\x82\xA8\x82\xDE\x82\xA9\x82\xB5\x82\xCC\x82\xA2\x82\xAB\x82\xE0\x82\xCC\x81" "B\000\000";

/* #30  うちゅうスライム */
char kSlimiesBcNameJp[24] = 
    "#30  \x82\xA4\x82\xBF\x82\xE3\x82\xA4\x83X\x83\x89\x83" "C\x83\x80\000\000\000";

/* ひらたくっても、たってても、きっとプレーのやくにたつ。 */
char kSlimiesBcTaglineJp[56] = 
    "\x82\xD0\x82\xE7\x82\xBD\x82\xAD\x82\xC1\x82\xC4\x82\xE0\x81" "A\x82\xBD\x82\xC1\x82\xC4\x82\xC4\x82\xE0\x81" "A\x82\xAB\x82\xC1\x82\xC6\x83v\x83\x8C\x81[\x82\xCC\x82\xE2\x82\xAD\x82\xC9"
    "\x82\xBD\x82\xC2\x81" "B\000\000";

/* バイオテクノロジーでつくられた\rうたっておどれるチューインガム\rたべられるのがイヤでにげだした。 */
char kSlimiesBcDescJp[96] = 
    "\x83o\x83" "C\x83I\x83" "e\x83N\x83m\x83\x8D\x83W\x81[\x82\xC5\x82\xC2\x82\xAD\x82\xE7\x82\xEA\x82\xBD\015\x82\xA4\x82\xBD\x82\xC1\x82\xC4\x82\xA8\x82\xC7\x82\xEA\x82\xE9\x83"
    "`\x83\x85\x81[\x83" "C\x83\x93\x83K\x83\x80\015\x82\xBD\x82\xD7\x82\xE7\x82\xEA\x82\xE9\x82\xCC\x82\xAA\x83" "C\x83\x84\x82\xC5\x82\xC9\x82\xB0\x82\xBE\x82\xB5\x82\xBD\x81" "B\000\000";

/* #31  クリオネ */
char kDropsieBcNameJp[16] = 
    "#31  \x83N\x83\x8A\x83I\x83l\000\000\000";

/* スルスノースのおやまのてっぺんにいってみた？ */
char kDropsieBcTaglineJp[48] = 
    "\x83X\x83\x8B\x83X\x83m\x81[\x83X\x82\xCC\x82\xA8\x82\xE2\x82\xDC\x82\xCC\x82\xC4\x82\xC1\x82\xD8\x82\xF1\x82\xC9\x82\xA2\x82\xC1\x82\xC4\x82\xDD\x82\xBD\x81H\000\000\000\000";

/* こうどな、ずのうをもったいきもの\rケルケロンせいをきょうりゅうの\rらくえんにしようとしている。 */
char kDropsieBcDescJp[96] = 
    "\x82\xB1\x82\xA4\x82\xC7\x82\xC8\x81" "A\x82\xB8\x82\xCC\x82\xA4\x82\xF0\x82\xE0\x82\xC1\x82\xBD\x82\xA2\x82\xAB\x82\xE0\x82\xCC\015\x83P\x83\x8B\x83P\x83\x8D\x83\x93\x82\xB9\x82\xA2\x82"
    "\xF0\x82\xAB\x82\xE5\x82\xA4\x82\xE8\x82\xE3\x82\xA4\x82\xCC\015\x82\xE7\x82\xAD\x82\xA6\x82\xF1\x82\xC9\x82\xB5\x82\xE6\x82\xA4\x82\xC6\x82\xB5\x82\xC4\x82\xA2\x82\xE9\x81" "B\000\000\000\000";

/* #32  バブルおばけ */
char kBubbleGhostBcNameJp[20] = 
    "#32  \x83o\x83u\x83\x8B\x82\xA8\x82\xCE\x82\xAF\000\000\000";

/* バブルでさそって、ウヒョヒョヒョヒョ！ */
char kBubbleGhostBcTaglineJp[40] = 
    "\x83o\x83u\x83\x8B\x82\xC5\x82\xB3\x82\xBB\x82\xC1\x82\xC4\x81" "A\x83" "E\x83q\x83\x87\x83q\x83\x87\x83q\x83\x87\x83q\x83\x87\x81I\000\000";

/* むかしさかえた、まぼろしの\rガマドラドおうこくの\rへいたいたちのゆうれいらしい。 */
char kBubbleGhostBcDescJp[80] = 
    "\x82\xDE\x82\xA9\x82\xB5\x82\xB3\x82\xA9\x82\xA6\x82\xBD\x81" "A\x82\xDC\x82\xDA\x82\xEB\x82\xB5\x82\xCC\015\x83K\x83}\x83h\x83\x89\x83h\x82\xA8\x82\xA4\x82\xB1\x82\xAD\x82\xCC\015"
    "\x82\xD6\x82\xA2\x82\xBD\x82\xA2\x82\xBD\x82\xBF\x82\xCC\x82\xE4\x82\xA4\x82\xEA\x82\xA2\x82\xE7\x82\xB5\x82\xA2\x81" "B\000\000";

/* #33  ヨッパライきのこ */
char kSmushyBcNameJp[24] = 
    "#33  \x83\x88\x83" "b\x83p\x83\x89\x83" "C\x82\xAB\x82\xCC\x82\xB1\000\000\000";

/* バッフンされればカエルはゴキゲン！ */
char kSmushyBcTaglineJp[36] = 
    "\x83o\x83" "b\x83t\x83\x93\x82\xB3\x82\xEA\x82\xEA\x82\xCE\x83J\x83G\x83\x8B\x82\xCD\x83S\x83L\x83Q\x83\x93\x81I\000\000";

/* もともとは、ガマドラドおうこくで\rクスリをとるためにさいばいされた\rきょだいひとつめキノコ。 */
char kSmushyBcDescJp[92] = 
    "\x82\xE0\x82\xC6\x82\xE0\x82\xC6\x82\xCD\x81" "A\x83K\x83}\x83h\x83\x89\x83h\x82\xA8\x82\xA4\x82\xB1\x82\xAD\x82\xC5\015\x83N\x83X\x83\x8A\x82\xF0\x82\xC6\x82\xE9\x82\xBD\x82"
    "\xDF\x82\xC9\x82\xB3\x82\xA2\x82\xCE\x82\xA2\x82\xB3\x82\xEA\x82\xBD\015\x82\xAB\x82\xE5\x82\xBE\x82\xA2\x82\xD0\x82\xC6\x82\xC2\x82\xDF\x83L\x83m\x83R\x81" "B\000\000";

/* #34  ＵＦＯ */
char kUFOBcNameJp[12] = 
    "#34  \x82t\x82" "e\x82n\000";

/* アヤシクひかるナゾのひこうぶったい。さわっちゃダメよ。 */
char kUFOBcTaglineJp[56] = 
    "\x83" "A\x83\x84\x83V\x83N\x82\xD0\x82\xA9\x82\xE9\x83i\x83]\x82\xCC\x82\xD0\x82\xB1\x82\xA4\x82\xD4\x82\xC1\x82\xBD\x82\xA2\x81" "B\x82\xB3\x82\xED\x82\xC1\x82\xBF\x82\xE1\x83_"
    "\x83\x81\x82\xE6\x81" "B\000\000";

/* アダムスキののるハイパーUFO\rちょうごうきんでつくられてるけど\rカエルがさわるとばくはつしちゃう。 */
char kUFOBcDescJp[96] = 
    "\x83" "A\x83_\x83\x80\x83X\x83L\x82\xCC\x82\xCC\x82\xE9\x83n\x83" "C\x83p\x81[UFO\015\x82\xBF\x82\xE5\x82\xA4\x82\xB2\x82\xA4\x82\xAB\x82\xF1\x82\xC5\x82\xC2\x82\xAD"
    "\x82\xE7\x82\xEA\x82\xC4\x82\xE9\x82\xAF\x82\xC7\015\x83J\x83G\x83\x8B\x82\xAA\x82\xB3\x82\xED\x82\xE9\x82\xC6\x82\xCE\x82\xAD\x82\xCD\x82\xC2\x82\xB5\x82\xBF\x82\xE1\x82\xA4\x81" "B\000";

/* #35  バブルタワー */
char kBubbleTowerBcNameJp[20] = 
    "#35  \x83o\x83u\x83\x8B\x83^\x83\x8F\x81[\000\000\000";

/* くるくるまわるバブル・メリーゴーランド！のってみる？ */
char kBubbleTowerBcTaglineJp[56] = 
    "\x82\xAD\x82\xE9\x82\xAD\x82\xE9\x82\xDC\x82\xED\x82\xE9\x83o\x83u\x83\x8B\x81" "E\x83\x81\x83\x8A\x81[\x83S\x81[\x83\x89\x83\x93\x83h\x81I\x82\xCC\x82\xC1\x82\xC4\x82\xDD"
    "\x82\xE9\x81H\000\000\000\000";

/* パッピンペットンをまもるために\rつくられた、うちゅうをみはる\rきょだいなレーダー・・・らしい。 */
char kBubbleTowerBcDescJp[96] = 
    "\x83p\x83" "b\x83s\x83\x93\x83y\x83" "b\x83g\x83\x93\x82\xF0\x82\xDC\x82\xE0\x82\xE9\x82\xBD\x82\xDF\x82\xC9\015\x82\xC2\x82\xAD\x82\xE7\x82\xEA\x82\xBD\x81" "A\x82\xA4\x82\xBF\x82"
    "\xE3\x82\xA4\x82\xF0\x82\xDD\x82\xCD\x82\xE9\015\x82\xAB\x82\xE5\x82\xBE\x82\xA2\x82\xC8\x83\x8C\x81[\x83_\x81[\x81" "E\x81" "E\x81" "E\x82\xE7\x82\xB5\x82\xA2\x81" "B\000\000\000\000";

/* #36  くも */
char kCloudBcNameJp[12] = 
    "#36  \x82\xAD\x82\xE0\000\000\000";

/* ふわふわうかんでジャマなやつ、カエルのてき？みかた？ */
char kCloudBcTaglineJp[56] = 
    "\x82\xD3\x82\xED\x82\xD3\x82\xED\x82\xA4\x82\xA9\x82\xF1\x82\xC5\x83W\x83\x83\x83}\x82\xC8\x82\xE2\x82\xC2\x81" "A\x83J\x83G\x83\x8B\x82\xCC\x82\xC4\x82\xAB\x81H\x82\xDD\x82\xA9"
    "\x82\xBD\x81H\000\000\000\000";

/* くもじゃないよ、クモールじんだよ\rケロフだいすきなうちゅうじん\rそらからケロフをけんぶつしてる。 */
char kCloudBcDescJp[96] = 
    "\x82\xAD\x82\xE0\x82\xB6\x82\xE1\x82\xC8\x82\xA2\x82\xE6\x81" "A\x83N\x83\x82\x81[\x83\x8B\x82\xB6\x82\xF1\x82\xBE\x82\xE6\015\x83P\x83\x8D\x83t\x82\xBE\x82\xA2\x82\xB7\x82\xAB\x82"
    "\xC8\x82\xA4\x82\xBF\x82\xE3\x82\xA4\x82\xB6\x82\xF1\015\x82\xBB\x82\xE7\x82\xA9\x82\xE7\x83P\x83\x8D\x83t\x82\xF0\x82\xAF\x82\xF1\x82\xD4\x82\xC2\x82\xB5\x82\xC4\x82\xE9\x81" "B\000\000";

/* #37  ユキオトコ */
char kFrozoBcNameJp[16] = 
    "#37  \x83\x86\x83L\x83I\x83g\x83R\000";

/* こんぼう、ひとふり、じめんがゆれる！ */
char kFrozoBcTaglineJp[40] = 
    "\x82\xB1\x82\xF1\x82\xDA\x82\xA4\x81" "A\x82\xD0\x82\xC6\x82\xD3\x82\xE8\x81" "A\x82\xB6\x82\xDF\x82\xF1\x82\xAA\x82\xE4\x82\xEA\x82\xE9\x81I\000\000\000\000";

/* スルスノースにすんでるおおおとこ\rよくクリオネコロニーをおそうので\rクリオネにきらわれている。 */
char kFrozoBcDescJp[96] = 
    "\x83X\x83\x8B\x83X\x83m\x81[\x83X\x82\xC9\x82\xB7\x82\xF1\x82\xC5\x82\xE9\x82\xA8\x82\xA8\x82\xA8\x82\xC6\x82\xB1\015\x82\xE6\x82\xAD\x83N\x83\x8A\x83I\x83l\x83R\x83"
    "\x8D\x83j\x81[\x82\xF0\x82\xA8\x82\xBB\x82\xA4\x82\xCC\x82\xC5\015\x83N\x83\x8A\x83I\x83l\x82\xC9\x82\xAB\x82\xE7\x82\xED\x82\xEA\x82\xC4\x82\xA2\x82\xE9\x81" "B\000\000\000\000";

/* #38  そらとぶクジラ */
char kFlyingWhaleBcNameJp[20] = 
    "#38  \x82\xBB\x82\xE7\x82\xC6\x82\xD4\x83N\x83W\x83\x89\000";

/* クジラマークは２しゅるい！クジラはぜんぶでなんびき？ */
char kFlyingWhaleBcTaglineJp[56] = 
    "\x83N\x83W\x83\x89\x83}\x81[\x83N\x82\xCD\x82Q\x82\xB5\x82\xE3\x82\xE9\x82\xA2\x81I\x83N\x83W\x83\x89\x82\xCD\x82\xBA\x82\xF1\x82\xD4\x82\xC5\x82\xC8\x82\xF1\x82\xD1"
    "\x82\xAB\x81H\000\000\000\000";

/* おおきなたきがあるところ\rそらとぶクジラがすんでいる\rそらのたびならおまかせください。 */
char kFlyingWhaleBcDescJp[88] = 
    "\x82\xA8\x82\xA8\x82\xAB\x82\xC8\x82\xBD\x82\xAB\x82\xAA\x82\xA0\x82\xE9\x82\xC6\x82\xB1\x82\xEB\015\x82\xBB\x82\xE7\x82\xC6\x82\xD4\x83N\x83W\x83\x89\x82\xAA\x82\xB7\x82\xF1\x82\xC5\x82"
    "\xA2\x82\xE9\015\x82\xBB\x82\xE7\x82\xCC\x82\xBD\x82\xD1\x82\xC8\x82\xE7\x82\xA8\x82\xDC\x82\xA9\x82\xB9\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81" "B\000\000\000\000";

/* #39  バクダン */
char kBombBcNameJp[16] = 
    "#39  \x83o\x83N\x83_\x83\x93\000\000\000";

/* プーッとふくれてボカンとばくはつ！ */
char kBombBcTaglineJp[36] = 
    "\x83v\x81[\x83" "b\x82\xC6\x82\xD3\x82\xAD\x82\xEA\x82\xC4\x83{\x83J\x83\x93\x82\xC6\x82\xCE\x82\xAD\x82\xCD\x82\xC2\x81I\000\000";

/* ばくだんだけどじつはロボット\rじぶんとおなじものをつくれるので\rばくはつしてもちっともへらない。 */
char kBombBcDescJp[96] = 
    "\x82\xCE\x82\xAD\x82\xBE\x82\xF1\x82\xBE\x82\xAF\x82\xC7\x82\xB6\x82\xC2\x82\xCD\x83\x8D\x83{\x83" "b\x83g\015\x82\xB6\x82\xD4\x82\xF1\x82\xC6\x82\xA8\x82\xC8\x82\xB6\x82\xE0\x82\xCC\x82"
    "\xF0\x82\xC2\x82\xAD\x82\xEA\x82\xE9\x82\xCC\x82\xC5\015\x82\xCE\x82\xAD\x82\xCD\x82\xC2\x82\xB5\x82\xC4\x82\xE0\x82\xBF\x82\xC1\x82\xC6\x82\xE0\x82\xD6\x82\xE7\x82\xC8\x82\xA2\x81" "B\000\000";

/* #40  おおだまくん */
char kClodBcNameJp[20] = 
    "#40  \x82\xA8\x82\xA8\x82\xBE\x82\xDC\x82\xAD\x82\xF1\000\000\000";

/* アヤシイくぼみに、ちかづくな！つぶされちゃうぞ！！ */
char kClodBcTaglineJp[52] = 
    "\x83" "A\x83\x84\x83V\x83" "C\x82\xAD\x82\xDA\x82\xDD\x82\xC9\x81" "A\x82\xBF\x82\xA9\x82\xC3\x82\xAD\x82\xC8\x81I\x82\xC2\x82\xD4\x82\xB3\x82\xEA\x82\xBF\x82\xE1\x82\xA4\x82\xBC\x81I"
    "\x81I\000\000";

/* みためはこんなでコワイけど\rじつは、けっこうひょうきんもの\rコンビでおバカなコントをする。 */
char kClodBcDescJp[92] = 
    "\x82\xDD\x82\xBD\x82\xDF\x82\xCD\x82\xB1\x82\xF1\x82\xC8\x82\xC5\x83R\x83\x8F\x83" "C\x82\xAF\x82\xC7\015\x82\xB6\x82\xC2\x82\xCD\x81" "A\x82\xAF\x82\xC1\x82\xB1\x82\xA4\x82\xD0\x82\xE5\x82"
    "\xA4\x82\xAB\x82\xF1\x82\xE0\x82\xCC\015\x83R\x83\x93\x83r\x82\xC5\x82\xA8\x83o\x83J\x82\xC8\x83R\x83\x93\x83g\x82\xF0\x82\xB7\x82\xE9\x81" "B\000\000\000\000";

/* #41  ぬるぽん */
char kSluggyBcNameJp[16] = 
    "#41  \x82\xCA\x82\xE9\x82\xDB\x82\xF1\000\000\000";

/* うまくなりたかったら、ひとりでれんしゅうするのよん！ */
char kSluggyBcTaglineJp[56] = 
    "\x82\xA4\x82\xDC\x82\xAD\x82\xC8\x82\xE8\x82\xBD\x82\xA9\x82\xC1\x82\xBD\x82\xE7\x81" "A\x82\xD0\x82\xC6\x82\xE8\x82\xC5\x82\xEA\x82\xF1\x82\xB5\x82\xE3\x82\xA4\x82\xB7\x82\xE9\x82\xCC\x82\xE6"
    "\x82\xF1\x81I\000\000\000\000";

/* ケロフのしんぱんで\rケロフ・ツアーのガイドさん\rなんと！こどもが３にんいるらしい。 */
char kSluggyBcDescJp[84] = 
    "\x83P\x83\x8D\x83t\x82\xCC\x82\xB5\x82\xF1\x82\xCF\x82\xF1\x82\xC5\015\x83P\x83\x8D\x83t\x81" "E\x83" "c\x83" "A\x81[\x82\xCC\x83K\x83" "C\x83h\x82\xB3\x82\xF1\015\x82\xC8"
    "\x82\xF1\x82\xC6\x81I\x82\xB1\x82\xC7\x82\xE0\x82\xAA\x82R\x82\xC9\x82\xF1\x82\xA2\x82\xE9\x82\xE7\x82\xB5\x82\xA2\x81" "B\000\000\000\000";

/* #42  おうさま */
char kKingBcNameJp[16] = 
    "#42  \x82\xA8\x82\xA4\x82\xB3\x82\xDC\000\000\000";

/* ここまでのじんせい、セーブするか～？ */
char kKingBcTaglineJp[40] = 
    "\x82\xB1\x82\xB1\x82\xDC\x82\xC5\x82\xCC\x82\xB6\x82\xF1\x82\xB9\x82\xA2\x81" "A\x83Z\x81[\x83u\x82\xB7\x82\xE9\x82\xA9\x81`\x81H\000\000\000\000";

/* ラビットビットせいのおうさま\rいげんがありそで、じつはない\rいつもなにかと、なげいている。 */
char kKingBcDescJp[92] = 
    "\x83\x89\x83r\x83" "b\x83g\x83r\x83" "b\x83g\x82\xB9\x82\xA2\x82\xCC\x82\xA8\x82\xA4\x82\xB3\x82\xDC\015\x82\xA2\x82\xB0\x82\xF1\x82\xAA\x82\xA0\x82\xE8\x82\xBB\x82\xC5\x81" "A\x82"
    "\xB6\x82\xC2\x82\xCD\x82\xC8\x82\xA2\015\x82\xA2\x82\xC2\x82\xE0\x82\xC8\x82\xC9\x82\xA9\x82\xC6\x81" "A\x82\xC8\x82\xB0\x82\xA2\x82\xC4\x82\xA2\x82\xE9\x81" "B\000\000\000\000";

/* #43  じじゅう */
char kChamberlainsBcNameJp[16] = 
    "#43  \x82\xB6\x82\xB6\x82\xE3\x82\xA4\000\000\000";

/* プリプリ、まけるがかちじゃ。クヨクヨするな！ */
char kChamberlainsBcTaglineJp[48] = 
    "\x83v\x83\x8A\x83v\x83\x8A\x81" "A\x82\xDC\x82\xAF\x82\xE9\x82\xAA\x82\xA9\x82\xBF\x82\xB6\x82\xE1\x81" "B\x83N\x83\x88\x83N\x83\x88\x82\xB7\x82\xE9\x82\xC8\x81I\000\000\000\000";

/* ラビットおうにつかえる、じじゅう\rおうさまのせわはムチャたいへん\rだけどきゅうりょうはマジやすい！ */
char kChamberlainsBcDescJp[100] = 
    "\x83\x89\x83r\x83" "b\x83g\x82\xA8\x82\xA4\x82\xC9\x82\xC2\x82\xA9\x82\xA6\x82\xE9\x81" "A\x82\xB6\x82\xB6\x82\xE3\x82\xA4\015\x82\xA8\x82\xA4\x82\xB3\x82\xDC\x82\xCC\x82\xB9\x82\xED\x82"
    "\xCD\x83\x80\x83`\x83\x83\x82\xBD\x82\xA2\x82\xD6\x82\xF1\015\x82\xBE\x82\xAF\x82\xC7\x82\xAB\x82\xE3\x82\xA4\x82\xE8\x82\xE5\x82\xA4\x82\xCD\x83}\x83W\x82\xE2\x82\xB7\x82\xA2\x81I"
    "\000\000\000\000";

/* #44  ブーチン */
char kCaptainOinkaBcNameJp[16] = 
    "#44  \x83u\x81[\x83`\x83\x93\000\000\000";

/* ケロフがうまくなるには、しあいあるのみ！ */
char kCaptainOinkaBcTaglineJp[44] = 
    "\x83P\x83\x8D\x83t\x82\xAA\x82\xA4\x82\xDC\x82\xAD\x82\xC8\x82\xE9\x82\xC9\x82\xCD\x81" "A\x82\xB5\x82\xA0\x82\xA2\x82\xA0\x82\xE9\x82\xCC\x82\xDD\x81I\000\000\000\000";

/* デバキューブせいのおうさま\rうちゅういちのあばれんぼう\rしゅみはぜんクリデータあつめ。 */
char kCaptainOinkaBcDescJp[88] = 
    "\x83" "f\x83o\x83L\x83\x85\x81[\x83u\x82\xB9\x82\xA2\x82\xCC\x82\xA8\x82\xA4\x82\xB3\x82\xDC\015\x82\xA4\x82\xBF\x82\xE3\x82\xA4\x82\xA2\x82\xBF\x82\xCC\x82\xA0\x82\xCE\x82\xEA\x82"
    "\xF1\x82\xDA\x82\xA4\015\x82\xB5\x82\xE3\x82\xDD\x82\xCD\x82\xBA\x82\xF1\x83N\x83\x8A\x83" "f\x81[\x83^\x82\xA0\x82\xC2\x82\xDF\x81" "B\000\000\000\000";

/* #45  ブーチンのぶか */
char kSnorkBcNameJp[20] = 
    "#45  \x83u\x81[\x83`\x83\x93\x82\xCC\x82\xD4\x82\xA9\000";

/* どんどんしあいして、どんどんかちすすめ！ */
char kSnorkBcTaglineJp[44] = 
    "\x82\xC7\x82\xF1\x82\xC7\x82\xF1\x82\xB5\x82\xA0\x82\xA2\x82\xB5\x82\xC4\x81" "A\x82\xC7\x82\xF1\x82\xC7\x82\xF1\x82\xA9\x82\xBF\x82\xB7\x82\xB7\x82\xDF\x81I\000\000\000\000";

/* ぜんクリデータをつくるため\rまいにちゲームをさせられている\rブーチンのぶか。ゲームはへたっぴ。 */
char kSnorkBcDescJp[96] = 
    "\x82\xBA\x82\xF1\x83N\x83\x8A\x83" "f\x81[\x83^\x82\xF0\x82\xC2\x82\xAD\x82\xE9\x82\xBD\x82\xDF\015\x82\xDC\x82\xA2\x82\xC9\x82\xBF\x83Q\x81[\x83\x80\x82\xF0\x82\xB3\x82\xB9\x82"
    "\xE7\x82\xEA\x82\xC4\x82\xA2\x82\xE9\015\x83u\x81[\x83`\x83\x93\x82\xCC\x82\xD4\x82\xA9\x81" "B\x83Q\x81[\x83\x80\x82\xCD\x82\xD6\x82\xBD\x82\xC1\x82\xD2\x81" "B\000\000\000\000";

/* #46  プリン */
char kSkitter2BcNameJp[12] = 
    "#46  \x83v\x83\x8A\x83\x93\000";

/* カエルをつかいわけるのも、ケロフのワザのひとつです。 */
char kSkitter2BcTaglineJp[56] = 
    "\x83J\x83G\x83\x8B\x82\xF0\x82\xC2\x82\xA9\x82\xA2\x82\xED\x82\xAF\x82\xE9\x82\xCC\x82\xE0\x81" "A\x83P\x83\x8D\x83t\x82\xCC\x83\x8F\x83U\x82\xCC\x82\xD0\x82\xC6\x82\xC2\x82\xC5"
    "\x82\xB7\x81" "B\000\000\000\000";

/* ラビットおうがかってくれた\rケロフセットにはいっていたカエル\rねだんはたかいほうから８ばんめ。 */
char kSkitter2BcDescJp[96] = 
    "\x83\x89\x83r\x83" "b\x83g\x82\xA8\x82\xA4\x82\xAA\x82\xA9\x82\xC1\x82\xC4\x82\xAD\x82\xEA\x82\xBD\015\x83P\x83\x8D\x83t\x83Z\x83" "b\x83g\x82\xC9\x82\xCD\x82\xA2\x82\xC1\x82"
    "\xC4\x82\xA2\x82\xBD\x83J\x83G\x83\x8B\015\x82\xCB\x82\xBE\x82\xF1\x82\xCD\x82\xBD\x82\xA9\x82\xA2\x82\xD9\x82\xA4\x82\xA9\x82\xE7\x82W\x82\xCE\x82\xF1\x82\xDF\x81" "B\000\000\000\000";

/* CONFIRMED (2026-09-05, user): the Japanese name here (Shift-JIS,
 * romanizes to "Woopee (Mk-II)") is the original working title -
 * localized to "Blaster II" everywhere else (see e.g. kBlasterIIBcNameEn
 * below) because "Woopee" reads oddly as an English spaceship name. */
/* #47  ウーピー（Mk-II） */
char kBlasterIIBcNameJp[24] =
    "#47  \x83" "E\x81[\x83s\x81[\x81iMk-II\x81j\000\000";

/* あっちこっちのほしでひとりでれんしゅうしてみましょう。 */
char kBlasterIIBcTaglineJp[56] = 
    "\x82\xA0\x82\xC1\x82\xBF\x82\xB1\x82\xC1\x82\xBF\x82\xCC\x82\xD9\x82\xB5\x82\xC5\x82\xD0\x82\xC6\x82\xE8\x82\xC5\x82\xEA\x82\xF1\x82\xB5\x82\xE3\x82\xA4\x82\xB5\x82\xC4\x82\xDD\x82\xDC\x82\xB5"
    "\x82\xE5\x82\xA4\x81" "B\000\000";

/* プリプリのじかよううちゅうせん\rひかりの２ばいのはやさでとべる\rねんりょうはおみずとおさとう。 */
char kBlasterIIBcDescJp[96] = 
    "\x83v\x83\x8A\x83v\x83\x8A\x82\xCC\x82\xB6\x82\xA9\x82\xE6\x82\xA4\x82\xA4\x82\xBF\x82\xE3\x82\xA4\x82\xB9\x82\xF1\015\x82\xD0\x82\xA9\x82\xE8\x82\xCC\x82Q\x82\xCE\x82\xA2\x82\xCC\x82"
    "\xCD\x82\xE2\x82\xB3\x82\xC5\x82\xC6\x82\xD7\x82\xE9\015\x82\xCB\x82\xF1\x82\xE8\x82\xE5\x82\xA4\x82\xCD\x82\xA8\x82\xDD\x82\xB8\x82\xC6\x82\xA8\x82\xB3\x82\xC6\x82\xA4\x81" "B\000\000\000\000";

/* #48  じどうはんばいき */
char kVendOMaticBcNameJp[24] = 
    "#48  \x82\xB6\x82\xC7\x82\xA4\x82\xCD\x82\xF1\x82\xCE\x82\xA2\x82\xAB\000\000\000";

/* まいど、おかいあげありがとうございます。 */
char kVendOMaticBcTaglineJp[44] = 
    "\x82\xDC\x82\xA2\x82\xC7\x81" "A\x82\xA8\x82\xA9\x82\xA2\x82\xA0\x82\xB0\x82\xA0\x82\xE8\x82\xAA\x82\xC6\x82\xA4\x82\xB2\x82\xB4\x82\xA2\x82\xDC\x82\xB7\x81" "B\000\000\000\000";

/* アイテムのきほんはエサとクスリ\rエサはハエのすりみでできている\r・・・とおもうとちょっとキモい。 */
char kVendOMaticBcDescJp[96] = 
    "\x83" "A\x83" "C\x83" "e\x83\x80\x82\xCC\x82\xAB\x82\xD9\x82\xF1\x82\xCD\x83G\x83T\x82\xC6\x83N\x83X\x83\x8A\015\x83G\x83T\x82\xCD\x83n\x83G\x82\xCC\x82\xB7\x82\xE8\x82"
    "\xDD\x82\xC5\x82\xC5\x82\xAB\x82\xC4\x82\xA2\x82\xE9\015\x81" "E\x81" "E\x81" "E\x82\xC6\x82\xA8\x82\xE0\x82\xA4\x82\xC6\x82\xBF\x82\xE5\x82\xC1\x82\xC6\x83L\x83\x82\x82\xA2\x81" "B\000\000";

/* #49  ケロフツアーバス */
char kFUVBcNameJp[24] = 
    "#49  \x83P\x83\x8D\x83t\x83" "c\x83" "A\x81[\x83o\x83X\000\000\000";

/* たいくつしたら、ガシャポンでもやってみて。 */
char kFUVBcTaglineJp[44] = 
    "\x82\xBD\x82\xA2\x82\xAD\x82\xC2\x82\xB5\x82\xBD\x82\xE7\x81" "A\x83K\x83V\x83\x83\x83|\x83\x93\x82\xC5\x82\xE0\x82\xE2\x82\xC1\x82\xC4\x82\xDD\x82\xC4\x81" "B\000\000";

/* ケロファーをコースまではこぶバス\rべんりなのにみんなのらないのは\rひょっとしてガイドさんのせい？ */
char kFUVBcDescJp[96] = 
    "\x83P\x83\x8D\x83t\x83@\x81[\x82\xF0\x83R\x81[\x83X\x82\xDC\x82\xC5\x82\xCD\x82\xB1\x82\xD4\x83o\x83X\015\x82\xD7\x82\xF1\x82\xE8\x82\xC8\x82\xCC\x82\xC9\x82\xDD\x82"
    "\xF1\x82\xC8\x82\xCC\x82\xE7\x82\xC8\x82\xA2\x82\xCC\x82\xCD\015\x82\xD0\x82\xE5\x82\xC1\x82\xC6\x82\xB5\x82\xC4\x83K\x83" "C\x83h\x82\xB3\x82\xF1\x82\xCC\x82\xB9\x82\xA2\x81H\000\000";

/* #50  ケロキントロフィー */
char kTheFrolfCupBcNameJp[24] = 
    "#50  \x83P\x83\x8D\x83L\x83\x93\x83g\x83\x8D\x83t\x83" "B\x81[\000";

/* ゆうしょうしょうひんはハイパーケロストンだけじゃない。 */
char kTheFrolfCupBcTaglineJp[56] = 
    "\x82\xE4\x82\xA4\x82\xB5\x82\xE5\x82\xA4\x82\xB5\x82\xE5\x82\xA4\x82\xD0\x82\xF1\x82\xCD\x83n\x83" "C\x83p\x81[\x83P\x83\x8D\x83X\x83g\x83\x93\x82\xBE\x82\xAF\x82\xB6\x82\xE1"
    "\x82\xC8\x82\xA2\x81" "B\000\000";

/* ケロストンをちりばめたトロフィー\rぬるぽんがいつもみがいていたので\rピッカピカ！じか１おくケーロ！！ */
char kTheFrolfCupBcDescJp[104] = 
    "\x83P\x83\x8D\x83X\x83g\x83\x93\x82\xF0\x82\xBF\x82\xE8\x82\xCE\x82\xDF\x82\xBD\x83g\x83\x8D\x83t\x83" "B\x81[\015\x82\xCA\x82\xE9\x82\xDB\x82\xF1\x82\xAA\x82\xA2\x82\xC2\x82"
    "\xE0\x82\xDD\x82\xAA\x82\xA2\x82\xC4\x82\xA2\x82\xBD\x82\xCC\x82\xC5\015\x83s\x83" "b\x83J\x83s\x83J\x81I\x82\xB6\x82\xA9\x82P\x82\xA8\x82\xAD\x83P\x81[\x83\x8D\x81I"
    "\x81I\000\000\000\000\000\000";

Color4f kFadeColorBlackOpaqueStrokePlay = {0.0f, 0.0f, 0.0f, 1.0f};

Color4f kFadeColorBlackTransparentStrokePlay = {0.0f, 0.0f, 0.0f, 0.0f};

/* やめますか？ */
char lbl_8014C800[16] = 
    "\x82\xE2\x82\xDF\x82\xDC\x82\xB7\x82\xA9\x81H\000\000\000\000";

Color4f kFadeColorBlackOpaqueAttractMode = {0.0f, 0.0f, 0.0f, 1.0f};

Color4f kFadeColorBlackTransparentAttractMode = {0.0f, 0.0f, 0.0f, 0.0f};

/* やめますか？ */
char lbl_8014C830[16] = 
    "\x82\xE2\x82\xDF\x82\xDC\x82\xB7\x82\xA9\x81H\000\000\000\000";

Color4f lbl_8014C840 = {0.0f, 0.0f, 0.0f, 1.0f};

Color4f lbl_8014C850 = {0.0f, 0.0f, 0.0f, 0.0f};

char lbl_8014C860[16] = 
    "\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000";

char lbl_8014C870[16] = 
    "\000\000\000\000\000\000\000\000\000\000\000\000\?\200\000\000";

char lbl_8014C880[9] = 
    "%3d:%02d\000";

char lbl_8014C889[3] = 
    "\000\000\000";

char lbl_8014C88C[11] = 
    "RibbitKing\000";

char lbl_8014C897[1] = 
    "\000";

/* Real Vec4 RGBA float color data (same class as kSaveScreenFadeColorStart/
 * End below - see that pair's own comment). Used by game/MaybeInitSaveScreenState.c
 * as the FADE-IN (kind=1) thresholds: alpha 1.0->0.0, the reverse
 * direction of kSaveScreenFadeColorStart/End's own fade-OUT (kind=2,
 * alpha 0.0->1.0) - i.e. this screen fades FROM black on entry, TO
 * black on exit, matching game/MaybeInitLoadingScreenState.c's own
 * already-documented fade-from-black convention. */
Color4f kSaveScreenFadeInColorStart = {0.0f, 0.0f, 0.0f, 1.0f}; /* {0.0f, 0.0f, 0.0f, 1.0f} */

Color4f kSaveScreenFadeInColorEnd = {0.0f, 0.0f, 0.0f, 0.0f}; /* {0.0f, 0.0f, 0.0f, 0.0f} */

/* Real Vec4 RGBA float color data (confirmed - see game/WaitAndFadeSaveScreenTransition.c's own
 * top comment and kero_lbl_80262520_grow_widget_mechanism memory: the
 * consuming screen-fade overlay lerps these as 4 real floats via paired-single ps_sub/
 * ps_madds0 math). Declared s32[4] (not f32[4]) to match
 * SetScreenFadeOverlayThresholds's own already-verified real s32*
 * parameter type - the values below are each channel's raw IEEE-754 bit
 * pattern, not integers. Previously mis-declared as char[16] "string"
 * data, which these are not. */
Color4f kSaveScreenFadeColorStart = {0.0f, 0.0f, 0.0f, 0.0f}; /* {0.0f, 0.0f, 0.0f, 0.0f} */

Color4f kSaveScreenFadeColorEnd = {0.0f, 0.0f, 0.0f, 1.0f}; /* {0.0f, 0.0f, 0.0f, 1.0f} */

char kRibbitKingSaveMagic[11] =
    "RibbitKing\000";

char lbl_8014C8E3[5] = 
    "\000\000\000\000\000";

char lbl_8014C8E8[16] = 
    "\000\000\000\000\000\000\000\000\000\000\000\000\?\200\000\000";

char lbl_8014C8F8[16] = 
    "\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000";

char lbl_8014C908[136] = 
    "Gauge_init:\012\000\000\000\000SCENELoad:\012\000load_database_addite"
    "m:\012\000GAMESys_load_player:\012\000\000\000SCENELoadFigure:mons"
    "ters[np->who-1].name\012\000\000\000end_xfer:\012\000\000\000\000\000\000";

char lbl_8014C990[16] = 
    "\000\001\002\004\005\007\010\012\013\014\020\026\027\032\000\000";

/* Real shape confirmed via fn_800A2114 (game/fn_800A2114.c): 6 (x,y) f32
   pairs indexed by GetLanguage() (0-5); every pair's two floats are
   always identical (a per-language scalar default, not independently-
   varying data). Retyped from an opaque `char[48]` - every literal below
   round-trips (Python struct.pack) to the exact original big-endian bits. */
f32 lbl_8014C9A0[12] = {
    72.0f, 72.0f,
    57.60000228881836f, 57.60000228881836f,
    50.39999771118164f, 50.39999771118164f,
    50.39999771118164f, 50.39999771118164f,
    50.39999771118164f, 50.39999771118164f,
    50.39999771118164f, 50.39999771118164f,
};

Vec lbl_8014C9D0 = {0.0f, 1.0f, 0.0f};

Vec lbl_8014C9DC = {0.0f, 0.0f, 0.0f};

char lbl_8014C9E8[22] = 
    "End of KeroKeroKingDX\000";

char lbl_8014C9FE[2] = 
    "\000\000";

Color4f kFadeColorBlackOpaqueVsArena = {0.0f, 0.0f, 0.0f, 1.0f};

Color4f kFadeColorBlackTransparentVsArena = {0.0f, 0.0f, 0.0f, 0.0f};

char lbl_8014CA20[16] = 
    "\000\000\000\000\000\000\000\000\000\000\000\000\?\200\000\000";

char lbl_8014CA30[16] = 
    "\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000";

char lbl_8014CA40[14] = 
    "(tranquility)\000";

char lbl_8014CA4E[2] = 
    "\000\000";

char lbl_8014CA50[13] = 
    "butin_only_1\000";

char lbl_8014CA5D[3] = 
    "\000\000\000";

char lbl_8014CA60[13] = 
    "butin_only_2\000";

char lbl_8014CA6D[3] = 
    "\000\000\000";

char lbl_8014CA70[14] = 
    "jyujyu_a_only\000";

char lbl_8014CA7E[2] = 
    "\000\000";

char lbl_8014CA80[14] = 
    "jyujyu_b_only\000";

char lbl_8014CA8E[2] = 
    "\000\000";

char lbl_8014CA90[15] = 
    "basuket-ufo-01\000";

char lbl_8014CA9F[1] = 
    "\000";

char lbl_8014CAA0[15] = 
    "basuket-ufo-02\000";

char lbl_8014CAAF[1] = 
    "\000";

char lbl_8014CAB0[15] = 
    "basuket-ufo-03\000";

char lbl_8014CABF[1] = 
    "\000";

char lbl_8014CAC0[15] = 
    "basuket-ufo-04\000";

char lbl_8014CACF[1] = 
    "\000";

char lbl_8014CAD0[15] = 
    "basuket-ufo-05\000";

char lbl_8014CADF[1] = 
    "\000";

char lbl_8014CAE0[11] = 
    "nurupon-10\000";

char lbl_8014CAEB[1] = 
    "\000";

char lbl_8014CAEC[11] = 
    "nurupon-11\000";

char lbl_8014CAF7[1] = 
    "\000";

char lbl_8014CAF8[11] = 
    "nurupon-12\000";

char lbl_8014CB03[1] = 
    "\000";

char lbl_8014CB04[11] = 
    "nurupon-17\000";

char lbl_8014CB0F[1] = 
    "\000";

char lbl_8014CB10[12] = 
    "nurupon-222\000";

char lbl_8014CB1C[12] = 
    "nurupon-242\000";

char lbl_8014CB28[10] = 
    "01pa_talk\000";

char lbl_8014CB32[2] = 
    "\000\000";

char lbl_8014CB34[10] = 
    "02hi_talk\000";

char lbl_8014CB3E[2] = 
    "\000\000";

char lbl_8014CB40[11] = 
    "07ob1_talk\000";

char lbl_8014CB4B[1] = 
    "\000";

char lbl_8014CB4C[11] = 
    "19_bo_talk\000";

char lbl_8014CB57[1] = 
    "\000";

char lbl_8014CB58[10] = 
    "ouc_01_01\000";

char lbl_8014CB62[2] = 
    "\000\000";

char lbl_8014CB64[10] = 
    "ouc_01_02\000";

char lbl_8014CB6E[2] = 
    "\000\000";

char lbl_8014CB70[10] = 
    "ouc_01_03\000";

char lbl_8014CB7A[2] = 
    "\000\000";

char lbl_8014CB7C[10] = 
    "ouc_01_04\000";

char lbl_8014CB86[2] = 
    "\000\000";

char lbl_8014CB88[10] = 
    "ouc_02_01\000";

char lbl_8014CB92[2] = 
    "\000\000";

char lbl_8014CB94[10] = 
    "ouc_02_02\000";

char lbl_8014CB9E[2] = 
    "\000\000";

char lbl_8014CBA0[10] = 
    "ouc_02_03\000";

char lbl_8014CBAA[2] = 
    "\000\000";

char lbl_8014CBAC[10] = 
    "ouc_02_04\000";

char lbl_8014CBB6[2] = 
    "\000\000";

char lbl_8014CBB8[10] = 
    "ouc_02_05\000";

char lbl_8014CBC2[2] = 
    "\000\000";

char lbl_8014CBC4[10] = 
    "ouc_02_06\000";

char lbl_8014CBCE[2] = 
    "\000\000";

char lbl_8014CBD0[16] = 
    "\000\000\000\000\000\000\000\000\000\000\000\000\?\200\000\000";

char lbl_8014CBE0[16] = 
    "\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000";

char lbl_8014CBF0[11] = 
    "SFX %3d:%s\000";

char lbl_8014CBFB[1] = 
    "\000";

char lbl_8014CBFC[11] = 
    "VOX %3d:%s\000";

char lbl_8014CC07[1] = 
    "\000";

s32 lbl_8014CC08[3] = {0, 0, 0};

char lbl_8014CC14[12] = 
    "\000\000\000\000\000\000\000\000\000\000\000\000";

char lbl_8014CC20[16] = 
    "\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000\000";

char kScooterBcNameIt[12] = 
    "#1  Scooter\000";

char kScooterBcTaglineIt[44] = 
    "Salva il pianeta Hippitron in difficolt\340!\000\000\000";

char kScooterBcDescIt[70] = 
    "Io, il piccolo carpentiere \015del pianeta Hippitro"
    "n, sono \015Ribbit King!\000";

char lbl_8014CCAE[2] = 
    "\000\000";

char kPicwickBcNameIt[12] = 
    "#2  Picwick\000";

char kPicwickBcTaglineIt[51] = 
    "Noi giochiamo sempre pulito. E io sono qui per t"
    "e!\000";

char lbl_8014CCEF[1] = 
    "\000";

char kPicwickBcDescIt[96] = 
    "Sono l'istruttore di Ranolf di \015Scooter! Re Pon-"
    "pon conta su \015di me perch\351 mi occupi di lui.\000\000\000\000";

char kPanPan1BcNameIt[12] = 
    "#3  Pan-Pan\000";

char kPanPan1BcTaglineIt[43] = 
    "Tah! Se pensi di potermi battere, provaci!\000";

char lbl_8014CD87[1] = 
    "\000";

char kPanPan1BcDescIt[93] = 
    "Sono un esperto di Ranolf del \015pianeta Pow-Pow. "
    "Volo come una \015farfalla e pungo come un'ape!\000";

char lbl_8014CDE5[3] = 
    "\000\000\000";

char kPanPan2BcNameIt[12] = 
    "#4  Pan-Pan\000";

char kPanPan2BcTaglineIt[44] = 
    "Ki-yah! Mi vendicher\362! Ora sono pi\371 forte!\000\000";

char kPanPan2BcDescIt[87] = 
    "Sono un super-panda mutante \015dai poteri straordi"
    "nari. Ho \015indossato una tuta spaziale.\000";

char lbl_8014CE77[1] = 
    "\000";

char kPrincessTippi1BcNameIt[22] = 
    "#5  Principessa Tippi\000";

char lbl_8014CE8E[2] = 
    "\000\000";

char kPrincessTippi1BcTaglineIt[58] = 
    "Credi di poter battere una fanciulla vertiginosa"
    " come me\?\000";

char lbl_8014CECA[2] = 
    "\000\000";

char kPrincessTippi1BcDescIt[90] = 
    "Mi chiamo Anastasia e sono la \015principessa del p"
    "ianeta Tippi \015Toenail. Ho le vertigini...\000";

char lbl_8014CF26[2] = 
    "\000\000";

char kPrincessTippi2BcNameIt[22] = 
    "#6  Principessa Tippi\000";

char lbl_8014CF3E[2] = 
    "\000\000";

char kPrincessTippi2BcTaglineIt[46] = 
    "Ammira il mio super-tiro \"Vertigine\"! Oooh...\000";

char lbl_8014CF6E[2] = 
    "\000\000";

char kPrincessTippi2BcDescIt[56] = 
    "Indossa un cappello da \015pescatore. \310 il suo \015alt"
    "er ego.\000";

char kKosmo1BcNameIt[10] = 
    "#7  Kosmo\000";

char lbl_8014CFB2[2] = 
    "\000\000";

char kKosmo1BcTaglineIt[49] = 
    "Adoro i cannoni a raggi! Rzzzzzz! Prendi questo!"
    "\000";

char lbl_8014CFE5[3] = 
    "\000\000\000";

char kKosmo1BcDescIt[88] = 
    "Viene dalla galassia Area 21. \015Quando incontra q"
    "ualcuno, come \015prima cosa spara sempre.\000";

char kKosmo2BcNameIt[10] = 
    "#8  Kosmo\000";

char lbl_8014D04A[2] = 
    "\000\000";

char kKosmo2BcTaglineIt[60] = 
    "Sono cos\354 bello quando suono l'ukelele in camici"
    "a hawaiana!\000";

char kKosmo2BcDescIt[72] = 
    "Kosmo sta molto attento alla \015moda, perch\351 sta c"
    "ercando \015una ragazza.\000\000\000";

char kSirWaddlelot1BcNameIt[18] = 
    "#9  Sir Waddlelot\000";

char lbl_8014D0E2[2] = 
    "\000\000";

char kSirWaddlelot1BcTaglineIt[56] = 
    "Sono un robot caricato a molla, cos\354 mi fermo sp"
    "esso.\000\000\000";

char kSirWaddlelot1BcDescIt[67] = 
    "Dropsie ha inventato \015questo speciale martello, "
    "\015il Sir Waddlelot.\000";

char lbl_8014D15F[1] = 
    "\000";

char kSirWaddlelot2BcNameIt[19] = 
    "#10  Sir Waddlelot\000";

char lbl_8014D173[1] = 
    "\000";

char kSirWaddlelot2BcTaglineIt[68] = 
    "Carica la mia molla con delicatezza, perch\351 potr"
    "ebbe \012rompersi...\000\000\000";

char kSirWaddlelot2BcDescIt[80] = 
    "\310 un pinguino, ma se nuota si \015arrugginisce. \310 u"
    "n modello \015di pesce martello.\000\000\000";

char kSparkyWhoosh1BcNameIt[21] = 
    "#11  Sparky e Whoosh\000";

char lbl_8014D21D[3] = 
    "\000\000\000";

char kSparkyWhoosh1BcTaglineIt[51] = 
    "I giochi sono la nostra vita! Ma non siamo vivi."
    "..\000";

char lbl_8014D253[1] = 
    "\000";

char kSparkyWhoosh1BcDescIt[109] = 
    "Duo videogiocatori dell' aldila'. \015Sparky e' un "
    "frequentatore delle sale \015giochi. Whoosh e' un a"
    "sso dei GDR.\000";

char lbl_8014D2C1[3] = 
    "\000\000\000";

char kSparkyWhoosh2BcNameIt[21] = 
    "#12  Sparky e Whoosh\000";

char lbl_8014D2D9[3] = 
    "\000\000\000";

char kSparkyWhoosh2BcTaglineIt[53] = 
    "Non possiamo vivere senza giochi, ma non siamo v"
    "ivi!\000";

char lbl_8014D311[3] = 
    "\000\000\000";

char kSparkyWhoosh2BcDescIt[84] = 
    "\310 difficile giocare a Ranolf \015e ai videogiochi i"
    "nsieme. \015Voglio giocare a Ranolf!\000\000\000";

char kLunk1BcNameIt[10] = 
    "#13  Lunk\000";

char lbl_8014D372[2] = 
    "\000\000";

char kLunk1BcTaglineIt[53] = 
    "Adoro stupire la gente. Rrrarr! Ti ho stupito, v"
    "ero\?\000";

char lbl_8014D3A9[3] = 
    "\000\000\000";

char kLunk1BcDescIt[92] = 
    "Questo grosso essere che viene \015dal pianeta Rock"
    "-N-Roll \350 forte \015ma anche molto gentile!\000\000\000\000";

char kLunk2BcNameIt[10] = 
    "#14  Lunk\000";

char lbl_8014D412[2] = 
    "\000\000";

char kLunk2BcTaglineIt[35] = 
    "Mi travesto anche, pur di stupire.\000";

char lbl_8014D437[1] = 
    "\000";

char kLunk2BcDescIt[89] = 
    "Sembra un duro, ma per hobby \015crea animali gioca"
    "ttolo. Di \015recente, ha male alle spalle.\000";

char lbl_8014D491[3] = 
    "\000\000\000";

char kPappyBcNameIt[11] = 
    "#15  Pappy\000";

char lbl_8014D49F[1] = 
    "\000";

char kPappyBcTaglineIt[52] = 
    "Sono piccolo anche quando sono 10 volte pi\371 gran"
    "de.\000";

char kPappyBcDescIt[88] = 
    "\310 un seme della pianta Yaka-Yaka \015sul pianeta Ri"
    "bbetopia. \310 \015strampalato, ma generoso. \000";

char kPepePappyPapooBcNameIt[25] = 
    "#16  Pepe, Pappy e Papoo\000";

char lbl_8014D545[3] = 
    "\000\000\000";

char kPepePappyPapooBcTaglineIt[58] = 
    "Quando ci sono tutti i tre colori, siamo piuttos"
    "to forti.\000";

char lbl_8014D582[2] = 
    "\000\000";

char kPepePappyPapooBcDescIt[88] = 
    "3 fratelli semi. Pappy \350 rosa ed \015\350 quello inter"
    "medio, Pepe \350 blu \015ed \350 il pi\371 giovane.\000";

char kGumbahGooBcNameIt[16] = 
    "#17  Gumbah-Goo\000";

char kGumbahGooBcTaglineIt[56] = 
    "Io sono Ribbit King! La mia vera identit\340 \350 segr"
    "eta!\000\000\000\000";

char kGumbahGooBcDescIt[64] = 
    "\310 cos\354 bravo a Ranolf perch\351 \015sa maneggiare tutt"
    "i gli \015oggetti\?\000";

char kBubbleBcNameIt[11] = 
    "#18  Bolla\000";

char lbl_8014D66F[1] = 
    "\000";

char kBubbleBcTaglineIt[32] = 
    "Prendiamo la bolla pi\371 grossa!\000\000";

char kBubbleBcDescIt[75] = 
    "Quando sul pianeta Sapone piove, \015queste misteri"
    "ose bolle \015diventano vive.\000";

char lbl_8014D6DB[1] = 
    "\000";

char kFlyBcNameIt[11] = 
    "#19  Mosca\000";

char lbl_8014D6E7[1] = 
    "\000";

char kFlyBcTaglineIt[48] = 
    "Le rane le adorano. Dagliene molte da mangiare!\000";

char kFlyBcDescIt[91] = 
    "Le mosche velenose e quelle \015d'oro sono diverse."
    " Presso un \015macigno fangoso valgono MOLTO!\000";

char lbl_8014D773[1] = 
    "\000";

char kSpiderWebBcNameIt[23] = 
    "#20  Ragno e Ragnatela\000";

char lbl_8014D78B[1] = 
    "\000";

char kSpiderWebBcTaglineIt[32] = 
    "\310 come un trampolino per rane.\000\000";

char kSpiderWebBcDescIt[72] = 
    "Non \350 un ragno normale: \350 un \015ragno alieno! E ad"
    "ora catturare \015le rane.\000";

char kSnakeBcNameIt[14] = 
    "#21  Serpente\000";

char lbl_8014D802[2] = 
    "\000\000";

char kSnakeBcTaglineIt[47] = 
    "Quando morde, agita la Stick C per sfuggirgli!\000";

char lbl_8014D833[1] = 
    "\000";

char kSnakeBcDescIt[44] = 
    "\310 un serpente alieno, \015mai sazio di rane.\000\000\000";

char kDinoBirdBcNameIt[18] = 
    "#22  Dino-uccello\000";

char lbl_8014D872[2] = 
    "\000\000";

char kDinoBirdBcTaglineIt[52] = 
    "Usa l'uovo come segnaposto quando scali la colli"
    "na.\000";

char kDinoBirdBcDescIt[96] = 
    "\310 un antico dinosauro, riportato \015in vita da Dro"
    "psie grazie a una \015tecnologia avanzatissima.\000\000\000\000";

char kFrogLauncherBcNameIt[17] = 
    "#23  Lancia-rane\000";

char lbl_8014D919[3] = 
    "\000\000\000";

char kFrogLauncherBcTaglineIt[31] = 
    "Mangia! Lancia! E schizza via!\000";

char lbl_8014D93B[1] = 
    "\000";

char kFrogLauncherBcDescIt[76] = 
    "\310 un robot pulitore del pianeta \015Techtron. Espel"
    "le i rifiuti dal \015retro.\000\000\000\000";

char kSalamanderBcNameIt[16] = 
    "#24  Salamandra\000";

char kSalamanderBcTaglineIt[45] = 
    "Emergo dall'acqua all'improvviso e ti mordo!\000";

char lbl_8014D9C5[3] = 
    "\000\000\000";

char kSalamanderBcDescIt[90] = 
    "Vive in uno stagno del pianeta \015Ribbetopia. Mord"
    "e le rane, poi \015le sputa. Sono indigeste!\000";

char lbl_8014DA22[2] = 
    "\000\000";

char kBlizzardMonsterBcNameIt[21] = 
    "#25  Mostro blizzard\000";

char lbl_8014DA39[3] = 
    "\000\000\000";

char kBlizzardMonsterBcTaglineIt[56] = 
    "Mi piace far turbinare le rane e scaraventarle l"
    "ontano!\000";

char kBlizzardMonsterBcDescIt[84] = 
    "Creature evolute da un tornado. \015Devono essere i"
    "ntelligenti, \015perch\351 amano leggere!\000";

char kTinyTeesBcNameIt[17] = 
    "#26  Piccoli Tee\000";

char lbl_8014DAD9[3] = 
    "\000\000\000";

char kTinyTeesBcTaglineIt[60] = 
    "Creature sorprendenti nella foresta del pianeta "
    "Ribbetopia.\000";

char kTinyTeesBcDescIt[82] = 
    "Si riuniscono e compiono un \015rito speciale per r"
    "afforzare il \015pianeta Ribbetopia.\000";

char lbl_8014DB6A[2] = 
    "\000\000";

char kChompBcNameIt[16] = 
    "#27  Divoratore\000";

char kChompBcTaglineIt[47] = 
    "Non aver paura. Coraggio, lascia che ti mangi!\000";

char lbl_8014DBAB[1] = 
    "\000";

char kChompBcDescIt[80] = 
    "Se gli sfiori le labbra, ti \015divora in un boccon"
    "e. Ma in \015fondo \350 un romantico.\000";

char kBlackHoleBcNameIt[15] = 
    "#28  Buco nero\000";

char lbl_8014DC0B[1] = 
    "\000";

char kBlackHoleBcTaglineIt[30] = 
    "Se ti avvicini, ti risucchia.\000";

char lbl_8014DC2A[2] = 
    "\000\000";

char kBlackHoleBcDescIt[76] = 
    "Due amici che fluttuano \015in aria troppo vicini p"
    "ossono \015venire risucchiati.\000";

char kWoollyBcNameIt[12] = 
    "#29  Lanuto\000";

char kWoollyBcTaglineIt[16] = 
    "PRRRAAAAHHHHHH!\000";

char kWoollyBcDescIt[88] = 
    "Dropsie ha riportato in vita \015questa antica crea"
    "tura e si \015occupa di lei su Ribbetopia.\000";

char kSlimiesBcNameIt[13] = 
    "#30  Gommina\000";

char lbl_8014DCF9[3] = 
    "\000\000\000";

char kSlimiesBcTaglineIt[44] = 
    "Ti sar\340 utile, sia sdraiato sia in piedi.\000\000\000";

char kSlimiesBcDescIt[80] = 
    "Una gomma da masticare che \015canta e balla. \310 fug"
    "gita per \015non essere masticata.\000";

char kDropsieBcNameIt[13] = 
    "#31  Dropsie\000";

char lbl_8014DD85[3] = 
    "\000\000\000";

char kDropsieBcTaglineIt[63] = 
    "Sei mai stato in cima alla montagna del pianeta "
    "\012Geloghiaccio\?\000";

char lbl_8014DDC7[1] = 
    "\000";

char kDropsieBcDescIt[96] = 
    "Una creatura super-intelligente \015decisa a trasfo"
    "rmare Ribbetopia \015in un paradiso per dinosauri.\000";

char kBubbleGhostBcNameIt[25] = 
    "#32  Spettro delle bolle\000";

char lbl_8014DE41[3] = 
    "\000\000\000";

char kBubbleGhostBcTaglineIt[46] = 
    "Uso le bollicine come esca e poi... eh eh eh!\000";

char lbl_8014DE72[2] = 
    "\000\000";

char kBubbleGhostBcDescIt[75] = 
    "Secondo le leggende, sono \015soldati dell'antico e"
    " ricco \015regno di Lavatron.\000";

char lbl_8014DEBF[1] = 
    "\000";

char kSmushyBcNameIt[12] = 
    "#33  Smushy\000";

char kSmushyBcTaglineIt[60] = 
    "Le rane si divertono a essere lanciate in alto d"
    "al suo gas!\000";

char kSmushyBcDescIt[90] = 
    "Un gigantesco fungo monocolo \015che cresce su Lava"
    "tron e viene \015usato per produrre farmaci.\000";

char lbl_8014DF62[2] = 
    "\000\000";

char kUFOBcNameIt[9] = 
    "#34  UFO\000";

char lbl_8014DF6D[3] = 
    "\000\000\000";

char kUFOBcTaglineIt[58] = 
    "Un misterioso e luminoso oggetto volante. Non lo"
    " toccare!\000";

char lbl_8014DFAA[2] = 
    "\000\000";

char kUFOBcDescIt[92] = 
    "L'UFO iperveloce di Kosmo. \310 \015fatto di un superm"
    "etallo, ma \015esplode se una rana lo tocca.\000\000\000";

char kBubbleTowerBcNameIt[20] = 
    "#35  Torre di bolle\000";

char kBubbleTowerBcTaglineIt[48] = 
    "Una veloce giostra di bolle. Vuoi un passaggio\?\000";

char kBubbleTowerBcDescIt[91] = 
    "Potrebbe essere un enorme radar \015che sorveglia l"
    "'universo e \015protegge il pianeta Techtron.\000";

char lbl_8014E0A7[1] = 
    "\000";

char kCloudBcNameIt[12] = 
    "#36  Nuvola\000";

char kCloudBcTaglineIt[45] = 
    "Fluttua e si mette di mezzo. Amica o nemica\?\000";

char lbl_8014E0E1[3] = 
    "\000\000\000";

char kCloudBcDescIt[84] = 
    "Non \350 una nuvola, bens\354 un \015alieno che ama il Ra"
    "nolf e \015segue le partite dall'alto.\000";

char kFrozoBcNameIt[11] = 
    "#37  Frozo\000";

char lbl_8014E143[1] = 
    "\000";

char kFrozoBcTaglineIt[46] = 
    "Un colpo della sua mazza fa tremare la terra!\000";

char lbl_8014E172[2] = 
    "\000\000";

char kFrozoBcDescIt[96] = 
    "I Dropsie non amano questo \015gigante del pianeta "
    "Geloghiaccio \015perch\351 attacca la loro colonia.\000\000\000";

char kFlyingWhaleBcNameIt[20] = 
    "#38  Balena volante\000";

char kFlyingWhaleBcTaglineIt[59] = 
    "2 tipi di icone di balena! Quante balene ci sono"
    " in tutto\?\000";

char lbl_8014E223[1] = 
    "\000";

char kFlyingWhaleBcDescIt[88] = 
    "La puoi trovare presso una \015grande cascata. Cont"
    "a su du lei \015se devi spostarti in volo.\000";

char kBombBcNameIt[11] = 
    "#39  Bomba\000";

char lbl_8014E287[1] = 
    "\000";

char kBombBcTaglineIt[28] = 
    "Prima compare, poi esplode!\000";

char kBombBcDescIt[80] = 
    "Non \350 solo una bomba, ma anche \015un robot. Si ric"
    "ompone dopo \015essere esplosa.\000\000\000\000";

char kClodBcNameIt[13] = 
    "#40  Macigno\000";

char lbl_8014E301[3] = 
    "\000\000\000";

char kClodBcTaglineIt[52] = 
    "Attento alle buche nel terreno! Verrai schiaccia"
    "to!\000";

char kClodBcDescIt[76] = 
    "Sembra pauroso, ma in effetti \350 \015molto buffo e p"
    "arla come un \015cabarettista.\000";

char kSluggyBcNameIt[12] = 
    "#41  Sluggy\000";

char kSluggyBcTaglineIt[44] = 
    "Allenati per diventare pi\371 bravo a Ranolf!\000\000";

char kSluggyBcDescIt[81] = 
    "Uno stranissimo arbitro e \015istruttore di Ranolf."
    " \015Incredibilmente, ha tre figli!\000";

char lbl_8014E40D[3] = 
    "\000\000\000";

char kKingBcTaglineIt[39] = 
    "Vuoi salvare la storia della tua vita\?\000";

char lbl_8014E437[1] = 
    "\000";

char kKingBcDescIt[82] = 
    "Il re del pianeta Ribbitron. \015Sembra distinto, m"
    "a si lamenta \015sempre di qualcosa!\000";

char lbl_8014E48A[2] = 
    "\000\000";

char kChamberlainsBcNameIt[17] = 
    "#43  Ciambellani\000";

char lbl_8014E49D[3] = 
    "\000\000\000";

char kChamberlainsBcTaglineIt[60] = 
    "Ricorda: a volte, perdere \350 il modo migliore per"
    " vincere.\000\000\000";

char kChamberlainsBcDescIt[73] = 
    "Sono i servitori del Re \015Pon-pon. Lavorano molto"
    " e \015vengono pagati poco!\000";

char lbl_8014E525[3] = 
    "\000\000\000";

char kCaptainOinkaBcNameIt[19] = 
    "#44  Capitan Oinka\000";

char lbl_8014E53B[1] = 
    "\000";

char kCaptainOinkaBcTaglineIt[57] = 
    "Resta nel torneo per diventare veramente bravo a"
    " Ranolf!\000";

char lbl_8014E575[3] = 
    "\000\000\000";

char kCaptainOinkaBcDescIt[93] = 
    "Il duro e potente re del pianeta \015Oinka-Tron. Co"
    "lleziona guide \015strategiche dei videogiochi.\000";

char lbl_8014E5D5[3] = 
    "\000\000\000";

char kSnorkBcNameIt[11] = 
    "#45  Snork\000";

char lbl_8014E5E3[1] = 
    "\000";

char kSnorkBcTaglineIt[42] = 
    "Continua a giocare ai giochi e a vincere!\000";

char lbl_8014E60E[2] = 
    "\000\000";

char kSnorkBcDescIt[80] = 
    "Non gioca bene, ma lo fa ogni \015giorno per raccog"
    "liere guide \015per Capitan Oinka.\000";

char kSkitter2BcNameIt[13] = 
    "#46  Skitter\000";

char lbl_8014E66D[3] = 
    "\000\000\000";

char kSkitter2BcTaglineIt[56] = 
    "A Ranolf \350 essenziale saper scegliere la rana gi"
    "usta.\000\000\000";

char kSkitter2BcDescIt[86] = 
    "Faceva parte dell'economico \015Kit di Ranolf compr"
    "ato da quel \015taccagno del Re Pon-pon.\000";

char lbl_8014E6FE[2] = 
    "\000\000";

char kBlasterIIBcNameIt[12] = 
    "#47  Luce 2\000";

char kBlasterIIBcTaglineIt[63] = 
    "Ora raggiungiamo qualche altro pianeta per allen"
    "arci da \012soli.\000";

char lbl_8014E74B[1] = 
    "\000";

char kBlasterIIBcDescIt[88] = 
    "L'astronave di Scooter. \310 due \015volte pi\371 veloce "
    "della luce e \015consuma acqua e zucchero.\000";

char kVendOMaticBcNameIt[18] = 
    "#48  Distributore\000";

char lbl_8014E7B6[2] = 
    "\000\000";

char kVendOMaticBcTaglineIt[36] = 
    "\310 sempre bello fare affari con te.\000\000";

char kVendOMaticBcDescIt[85] = 
    "I suoi oggetti sono fatti di \015farmaci ed esche r"
    "ealizzate \015con mosche. Brutto, vero\?\000";

char lbl_8014E831[3] = 
    "\000\000\000";

char kFUVBcNameIt[9] = 
    "#49  VSR\000";

char lbl_8014E83D[3] = 
    "\000\000\000";

char kFUVBcTaglineIt[70] = 
    "Se ti annoi, che ne dici di giocare con un veico"
    "lo a forma di \012bolla\?\000";

char lbl_8014E886[2] = 
    "\000\000";

char kFUVBcDescIt[92] = 
    "\310 il veicolo per i giocatori di \015Ranolf, ma ness"
    "uno lo usa. \015Forse \350 troppo strampalato\?\000\000\000\000";

char kTheFrolfCupBcNameIt[24] = 
    "#50  La coppa di Ranolf\000";

char kTheFrolfCupBcTaglineIt[48] = 
    "La Cracrite non \350 l'unica cosa che vincerai.\000\000\000\000";

char kTheFrolfCupBcDescIt[98] = 
    "Un trofeo placcato in Cracrite \015che vale 100 mil"
    "ioni di CraCra. \015Sluggy l'ha lucidato a specchio"
    ".\000";

char lbl_8014E98E[2] = 
    "\000\000";

char kScooterBcNameDe[12] = 
    "#1  Scooter\000";

char kScooterBcTaglineDe[38] = 
    "Rette Planet Hippitron aus der Krise!\000";

char lbl_8014E9C2[2] = 
    "\000\000";

char kScooterBcDescDe[85] = 
    "Ich bin der kleine Schreiner \015vom Planeten Hippi"
    "tron - \015und ich bin der Ribbit King!\000";

char lbl_8014EA19[3] = 
    "\000\000\000";

char kPicwickBcNameDe[12] = 
    "#2  Picwick\000";

char kPicwickBcTaglineDe[46] = 
    "Wir haben immer fair gespielt. Ich helfe dir!\000";

char lbl_8014EA56[2] = 
    "\000\000";

char kPicwickBcDescDe[92] = 
    "Ich bin Scooters Frolf-Trainer! \015K\366nig Hippity-H"
    "op will, dass \015ich mich um Scooter k\374mmere.\000";

char kPanPan1BcNameDe[12] = 
    "#3  Pan-Pan\000";

char kPanPan1BcTaglineDe[53] = 
    "Tahh! Glaubst du wirklich, du kannst mich schlag"
    "en\?!\000";

char lbl_8014EAF5[3] = 
    "\000\000\000";

char kPanPan1BcDescDe[81] = 
    "Ich bin Kung Fu Frolf-Experte \015vom Planeten Pow-"
    "Pow. \015Ich steche wie eine Biene!\000";

char lbl_8014EB49[3] = 
    "\000\000\000";

char kPanPan2BcNameDe[12] = 
    "#4  Pan-Pan\000";

char kPanPan2BcTaglineDe[51] = 
    "Ki-yah! Rache! Ich bin jetzt schwerer zu schlage"
    "n!\000";

char lbl_8014EB8B[1] = 
    "\000";

char kPanPan2BcDescDe[88] = 
    "Ich bin ein Mutanten-Panda \015mit Superkr\344ften! Ne"
    "in, ich \015habe blo\337 ein Raumanzug an!\000\000\000\000";

char kPrincessTippi1BcNameDe[21] = 
    "#5  Prinzessin Tippi\000";

char lbl_8014EBF9[3] = 
    "\000\000\000";

char kPrincessTippi1BcTaglineDe[37] = 
    "Du glaubst, du kannst mich schlagen\?\000";

char lbl_8014EC21[3] = 
    "\000\000\000";

char kPrincessTippi1BcDescDe[92] = 
    "Mein echter Name ist Anastasia \015Prinzessin vom P"
    "laneten Tippi. \015Ich f\374hle mich benebelt...\000\000";

char kPrincessTippi2BcNameDe[21] = 
    "#6  Prinzessin Tippi\000";

char lbl_8014EC95[3] = 
    "\000\000\000";

char kPrincessTippi2BcTaglineDe[51] = 
    "Hier mein schwindelerregender Superschlag! Oooh."
    "..\000";

char lbl_8014ECCB[1] = 
    "\000";

char kPrincessTippi2BcDescDe[64] = 
    "Sie hat einen Fischhut \015auf ihrem Kopf. \015Das ist"
    " ihr Alter Ego.\000";

char kKosmo1BcNameDe[10] = 
    "#7  Kosmo\000";

char lbl_8014ED16[2] = 
    "\000\000";

char kKosmo1BcTaglineDe[46] = 
    "Ich liebe Strahlenkanonen! Rzzzzzz! Nimm das!\000";

char lbl_8014ED46[2] = 
    "\000\000";

char kKosmo1BcDescDe[92] = 
    "Er kommt aus der Galaxie Area \01521. Er verschie\337t"
    " Strahlen, \015wenn er jemand neues trifft.\000\000\000\000";

char kKosmo2BcNameDe[10] = 
    "#8  Kosmo\000";

char lbl_8014EDAE[2] = 
    "\000\000";

char kKosmo2BcTaglineDe[44] = 
    "Mit Ukulele und Aloha-Hemd bin ich so cool!\000";

char kKosmo2BcDescDe[73] = 
    "Kosmos ist immer modisch \015gekleidet, weil er nac"
    "h \015einer Freundin sucht.\000";

char lbl_8014EE25[3] = 
    "\000\000\000";

char kSirWaddlelot1BcNameDe[19] = 
    "#9  Sir Watschelot\000";

char lbl_8014EE3B[1] = 
    "\000";

char kSirWaddlelot1BcTaglineDe[52] = 
    "Ich bin ein Aufzieh-Roboter, ich bleibe oft steh"
    "en.\000";

char kSirWaddlelot1BcDescDe[73] = 
    "Dropsie hat diesen speziellen \015Sir Watschelot-Sc"
    "hraub- \015Hammer erfunden.\000";

char lbl_8014EEB9[3] = 
    "\000\000\000";

char kSirWaddlelot2BcNameDe[20] = 
    "#10  Sir Watschelot\000";

char kSirWaddlelot2BcTaglineDe[52] = 
    "Zieh mich vorsichtig auf, sonst bricht die Feder"
    "...\000";

char kSirWaddlelot2BcDescDe[89] = 
    "Er ist ein Pinguin, aber er \015wird vom Schwimmen "
    "rostig. \015Er ist ein Fisch-Hammer-Modell.\000";

char lbl_8014EF5D[3] = 
    "\000\000\000";

char kSparkyWhoosh1BcNameDe[21] = 
    "#11  Sparky & Whoosh\000";

char lbl_8014EF75[3] = 
    "\000\000\000";

char kSparkyWhoosh1BcTaglineDe[53] = 
    "Spiele sind unser Leben! Aber wir leben gar nich"
    "t...\000";

char lbl_8014EFAD[3] = 
    "\000\000\000";

char kSparkyWhoosh1BcDescDe[78] = 
    "Spielefans aus der Unterwelt. \015Sparky mag Action"
    ", und Woosh \015ist ein RPG-Ass.\000";

char lbl_8014EFFE[2] = 
    "\000\000";

char kSparkyWhoosh2BcNameDe[21] = 
    "#12  Sparky & Whoosh\000";

char lbl_8014F015[3] = 
    "\000\000\000";

char kSparkyWhoosh2BcTaglineDe[36] = 
    "Ohne Spiele k\366nnen wir nicht leben!\000";

char kSparkyWhoosh2BcDescDe[91] = 
    "Es ist schwer, Frolf und gleich- \015zeitig am Comp"
    "uter zu spielen. \015Ich freu mich auf Frolf.\000";

char lbl_8014F097[1] = 
    "\000";

char kLunk1BcNameDe[10] = 
    "#13  Lunk\000";

char lbl_8014F0A2[2] = 
    "\000\000";

char kLunk1BcTaglineDe[53] = 
    "Ich liebe Leute zu erschrecken. Rrrarr! ...Erwis"
    "cht!\000";

char lbl_8014F0D9[3] = 
    "\000\000\000";

char kLunk1BcDescDe[72] = 
    "Der gro\337e Steintyp vom \015Planeten Rock-N-Roll \015is"
    "t stark, aber sanft.\000\000\000\000";

char kLunk2BcNameDe[10] = 
    "#14  Lunk\000";

char lbl_8014F12E[2] = 
    "\000\000";

char kLunk2BcTaglineDe[44] = 
    "Ich mich sogar verkleiden zur \334berraschung.\000";

char kLunk2BcDescDe[96] = 
    "Er sieht hart aus, aber h\344kelt \015Stofftiere als H"
    "obby. Er hat in \015letzter Zeit steife Schultern.\000";

char kPappyBcNameDe[11] = 
    "#15  Pappy\000";

char lbl_8014F1C7[1] = 
    "\000";

char kPappyBcTaglineDe[40] = 
    "10x gr\366\337er bin ich immer noch winzig.\000\000\000";

char kPappyBcDescDe[96] = 
    "Er ist ein Samen von der Yaka- \015Yaka-Pflanze auf"
    " Ribbetron. \015Er grummelt, ist aber gro\337z\374gig.\000\000\000";

char kPepePappyPapooBcNameDe[24] = 
    "#16  Pepe,Pappy & Papoo\000";

char kPepePappyPapooBcTaglineDe[52] = 
    "Wenn du alle 3 Farben hast, sind wir richtig sta"
    "rk.\000";

char kPepePappyPapooBcDescDe[96] = 
    "3 Samen-Br\374der - Der pinke \015Samen Papoois ist de"
    "r mittlere, \015der blaue Pepe ist der J\374ngste.\000\000\000\000";

char kGumbahGooBcNameDe[16] = 
    "#17  Gumbah-Goo\000";

char kGumbahGooBcTaglineDe[56] = 
    "Ich bin der Ribbit King! Meine Identit\344t ist geh"
    "eim!\000\000\000\000";

char kGumbahGooBcDescDe[60] = 
    "Ist er so gut in Frolf, weil er \015so viele Gegens"
    "t\344nde hat\?\000\000";

char kBubbleBcNameDe[11] = 
    "#18  Blase\000";

char lbl_8014F38B[1] = 
    "\000";

char kBubbleBcTaglineDe[36] = 
    "Lass uns die gr\366\337te Blase kriegen!\000\000";

char kBubbleBcDescDe[83] = 
    "Wenn es auf den Planeten Seife \015regnet, tauchen "
    "diese \015geheimnisvollen Blasen auf.\000";

char lbl_8014F403[1] = 
    "\000";

char kFlyBcNameDe[12] = 
    "#19  Fliege\000";

char kFlyBcTaglineDe[48] = 
    "Fr\366sche lieben sie. F\374ttere die Fr\366sche damit!\000\000";

char kFlyBcDescDe[96] = 
    "Gold- und Giftfliegen sind sehr \015verschieden. Um"
    "schwirren sie \015einen Erdklumpen, gibt's PUNKTE!\000";

char kSpiderWebBcNameDe[26] = 
    "#20  Spinne & Spinnennetz\000";

char lbl_8014F4BA[2] = 
    "\000\000";

char kSpiderWebBcTaglineDe[34] = 
    "Das ist wie ein Frosch-Trampolin.\000";

char lbl_8014F4DE[2] = 
    "\000\000";

char kSpiderWebBcDescDe[84] = 
    "Keine normale Spinne, sondern \015eine Alien-Spinne"
    "! Sie liebt es, \015Fr\366sche zu fangen.\000";

char kSnakeBcNameDe[14] = 
    "#21  Schlange\000";

char lbl_8014F542[2] = 
    "\000\000";

char kSnakeBcTaglineDe[52] = 
    "Nutze den C-Stick wenn er bei\337t, um zu entkommen"
    "\000\000\000\000";

char kSnakeBcDescDe[56] = 
    "Eine Alien-Schlange mit \015gro\337em Appetit auf Fr\366s"
    "che.\000\000\000\000";

char kDinoBirdBcNameDe[16] = 
    "#22  Dino-Vogel\000";

char kDinoBirdBcTaglineDe[52] = 
    "Achte auf das Ei, wenn du auf den H\374gel steigst."
    "\000\000\000\000";

char kDinoBirdBcDescDe[77] = 
    "Ein uralter Dinosaurier, den \015Dropsie durch High"
    "tech zum \015Leben erweckt hat.\000";

char lbl_8014F641[3] = 
    "\000\000\000";

char kFrogLauncherBcNameDe[18] = 
    "#23  Froschwerfer\000";

char lbl_8014F656[2] = 
    "\000\000";

char kFrogLauncherBcTaglineDe[27] = 
    "Zack! Start! Fliege davon!\000";

char lbl_8014F673[1] = 
    "\000";

char kFrogLauncherBcDescDe[80] = 
    "Ein Putzroboter vom Planeten \015Technotron. Er bl\344"
    "st M\374ll \015aus seinem Hinterteil.\000";

char kSalamanderBcNameDe[16] = 
    "#24  Salamander\000";

char kSalamanderBcTaglineDe[52] = 
    "Ich komme auf einmal aus dem Wasser und bei\337e di"
    "ch!\000";

char kSalamanderBcDescDe[100] = 
    "Aus einem T\374mpel auf Ribbetopia. \015Er bei\337t Fr\366sc"
    "he und spuckt sie \015wieder aus: sie schmecken nic"
    "ht!\000";

char kBlizzardMonsterBcNameDe[21] = 
    "#25  Blizzardmonster\000";

char lbl_8014F781[3] = 
    "\000\000\000";

char kBlizzardMonsterBcTaglineDe[52] = 
    "Ich wirbele Fr\366sche herum und schleudere sie dav"
    "on!\000";

char kBlizzardMonsterBcDescDe[96] = 
    "Diese Kreaturen haben sich aus \015Tornados entwick"
    "elt. Sie sind \015echt clever und lieben B\374cher!\000\000\000";

char kTinyTeesBcNameDe[15] = 
    "#26  Tiny Tees\000";

char lbl_8014F827[1] = 
    "\000";

char kTinyTeesBcTaglineDe[52] = 
    "Aufregende Kreaturen in Planet Ribbetopias W\344lde"
    "rn.\000";

char kTinyTeesBcDescDe[88] = 
    "Sie versammeln sich f\374r ein \015geheimes Ritual, um"
    " Planet \015Ribbetopia stark zu machen.\000\000\000\000";

char kChompBcNameDe[11] = 
    "#27  Chomp\000";

char lbl_8014F8BF[1] = 
    "\000";

char kChompBcTaglineDe[50] = 
    "Keine Angst. Komm schon - ich will dich aufessen"
    "!\000";

char lbl_8014F8F2[2] = 
    "\000\000";

char kChompBcDescDe[96] = 
    "Wenn du seine Lippen ber\374hrst, \015verschluckt er d"
    "ich in einem \015Bissen. Er ist sehr romantisch!\000\000\000";

char kBlackHoleBcNameDe[20] = 
    "#28  Schwarzes Loch\000";

char kBlackHoleBcTaglineDe[43] = 
    "Ich saug dich ein, wenn du zu nahe kommst.\000";

char lbl_8014F993[1] = 
    "\000";

char kBlackHoleBcDescDe[76] = 
    "Zwei Freunde k\366nnen eingesaugt \015werden, wenn sie"
    " zu nahe \015beieinander sind!\000";

char kWoollyBcNameDe[12] = 
    "#29  Woolly\000";

char kWoollyBcTaglineDe[16] = 
    "PRRRAAAAHHHHHH!\000";

char kWoollyBcDescDe[96] = 
    "Dropsie hat diese uralte Kreatur \015zum Leben erwe"
    "ckt und k\374mmert \015sich auf Ribbetopia um sie.\000\000\000\000";

char kSlimiesBcNameDe[13] = 
    "#30  Slimies\000";

char lbl_8014FA69[3] = 
    "\000\000\000";

char kSlimiesBcTaglineDe[46] = 
    "Dieser Typ ist liegend und stehend hilfreich.\000";

char lbl_8014FA9A[2] = 
    "\000\000";

char kSlimiesBcDescDe[90] = 
    "Singendes, tanzendes Kaugummi- \015Experiment. Es i"
    "st abgehauen, \015um nicht gekaut zu werden.\000";

char lbl_8014FAF6[2] = 
    "\000\000";

char kDropsieBcNameDe[13] = 
    "#31  Dropsie\000";

char lbl_8014FB05[3] = 
    "\000\000\000";

char kDropsieBcTaglineDe[52] = 
    "Warst du am Gipfel des Berges auf Planet Frostik"
    "el\?\000";

char kDropsieBcDescDe[90] = 
    "Eine superschlaue Kreatur, die \015Ribbetopia in ei"
    "n Dinosaurier- \015Paradies verwandeln will.\000";

char lbl_8014FB96[2] = 
    "\000\000";

char kBubbleGhostBcNameDe[17] = 
    "#32  Blasengeist\000";

char lbl_8014FBA9[3] = 
    "\000\000\000";

char kBubbleGhostBcTaglineDe[48] = 
    "Ich nutze Blasen als K\366der... hee, hee, hee!\000\000\000\000";

char kBubbleGhostBcDescDe[88] = 
    "Laut den Legenden sind sie \015Geister von Soldaten"
    " eines \015uralten Lavatron-K\366nigreichs.\000\000\000";

char kSmushyBcNameDe[12] = 
    "#33  Smushy\000";

char kSmushyBcTaglineDe[44] = 
    "Fr\366sche lieben es, auf dem Gas zu fliegen!\000\000";

char kSmushyBcDescDe[96] = 
    "Riesiger Pilz mit roten Augen, \015wurde zuerst auf"
    " Lavatron ge- \015z\374chtet, um Medizin zu machen.\000\000\000";

char kUFOBcNameDe[9] = 
    "#34  UFO\000";

char lbl_8014FCD5[3] = 
    "\000\000\000";

char kUFOBcTaglineDe[52] = 
    "Ein geheimnisvoll gl\374hendes Objekt. Nicht anfass"
    "en!\000";

char kUFOBcDescDe[84] = 
    "Kosmos HyperDrive-UFO. Das \015Supermetall explodie"
    "rt, wenn ein \015Frosch es ber\374hrt.\000\000\000\000";

char kBubbleTowerBcNameDe[16] = 
    "#35  Blasenturm\000";

char kBubbleTowerBcTaglineDe[43] = 
    "Ein Blasen-Karussell. Willst du mitfahren\?\000";

char lbl_8014FD9B[1] = 
    "\000";

char kBubbleTowerBcDescDe[96] = 
    "Vielleicht ein Riesenradar, das \015das Universum \374"
    "berwacht und \015auf Planet Technotron aufpasst.\000\000\000";

char kCloudBcNameDe[11] = 
    "#36  Wolke\000";

char lbl_8014FE07[1] = 
    "\000";

char kCloudBcTaglineDe[49] = 
    "Es treibt immer im Weg herum. Freund oder Feind\?"
    "\000";

char lbl_8014FE39[3] = 
    "\000\000\000";

char kCloudBcDescDe[93] = 
    "Es ist keine Wolke - Es ist \015ein Alien, das Frol"
    "f liebt. Er \015beobachtet Frolf von weit oben.\000";

char lbl_8014FE99[3] = 
    "\000\000\000";

char kFrozoBcNameDe[11] = 
    "#37  Frozo\000";

char lbl_8014FEA7[1] = 
    "\000";

char kFrozoBcTaglineDe[30] = 
    "Ein Schlag und die Erde bebt!\000";

char lbl_8014FEC6[2] = 
    "\000\000";

char kFrozoBcDescDe[95] = 
    "Ein Gigant aus Frostikel. Dropsie \015kann ihn nich"
    "t leiden, weil \015er immer die Kolonie angreift.\000";

char lbl_8014FF27[1] = 
    "\000";

char kFlyingWhaleBcNameDe[13] = 
    "#38  Flugwal\000";

char lbl_8014FF35[3] = 
    "\000\000\000";

char kFlyingWhaleBcTaglineDe[52] = 
    "2 Arten von Wal-Symbolen! Wie viele Wale insgesa"
    "mt\?\000";

char kFlyingWhaleBcDescDe[88] = 
    "Du findest ihn beim gro\337en \015Wasserfall. Er kann "
    "dir helfen, \015wenn du fliegen willst.\000\000\000\000";

char kBombBcNameDe[11] = 
    "#39  Bombe\000";

char lbl_8014FFCF[1] = 
    "\000";

char kBombBcTaglineDe[32] = 
    "Erst Qualm, dann die Explosion!\000";

char kBombBcDescDe[95] = 
    "Nicht nur eine Bombe, sondern \015auch ein Roboter."
    " Nach dem Knall \015baut er sich wieder zusammen.\000";

char lbl_8015004F[1] = 
    "\000";

char kClodBcNameDe[13] = 
    "#40  Klumpen\000";

char lbl_8015005D[3] = 
    "\000\000\000";

char kClodBcTaglineDe[48] = 
    "Pass auf Schlagl\366cher auf! Sonst bist du platt!\000";

char kClodBcDescDe[71] = 
    "Sieht gruselig aus, ist aber \015sehr lustig und ma"
    "cht \015die besten Witze.\000";

char lbl_801500D7[1] = 
    "\000";

char kSluggyBcNameDe[12] = 
    "#41  Sluggy\000";

char kSluggyBcTaglineDe[52] = 
    "Du brauchst \334bung, um besser im Frolf zu werden!"
    "\000\000\000\000";

char kSluggyBcDescDe[88] = 
    "Ein seltsamer Schiedsrichter \015und Frolf-Tourf\374hr"
    "er. Das \015Unglaubliche: Er hat 3 Kinder!\000";

char kKingBcNameDe[24] = 
    "#42  K\366nig Hippity-Hop\000\000";

char kKingBcTaglineDe[44] = 
    "Willst du deine Lebensgeschichte speichern\?\000";

char kKingBcDescDe[84] = 
    "K\366nig des Planeten Ribbetron. \015Er sieht w\374rdevol"
    "l aus, \015ist aber immer am jammern.\000\000";

char kChamberlainsBcNameDe[18] = 
    "#43  Chamberlains\000";

char lbl_8015021A[2] = 
    "\000\000";

char kChamberlainsBcTaglineDe[67] = 
    "Vergiss nicht - Verlieren ist manchmal der beste"
    " Weg zu \012gewinnen.\000";

char lbl_8015025F[1] = 
    "\000";

char kChamberlainsBcDescDe[80] = 
    "Das sind K\366nig Hippity-Hops \015Diener. Das ist vie"
    "l Arbeit - \015aber wenig Gehalt!\000\000";

char kCaptainOinkaBcNameDe[20] = 
    "#44  Kapit\344n Oinka\000\000";

char kCaptainOinkaBcTaglineDe[50] = 
    "Im Turnier kannst du richtig gut im Frolf werden"
    "!\000";

char lbl_801502F6[2] = 
    "\000\000";

char kCaptainOinkaBcDescDe[100] = 
    "Der wilde und harte K\366nig vom \015Planeten Oinka-Tr"
    "on. Er sammelt \015Tipps&Tricks zu Computerspielen."
    "\000\000\000\000";

char kSnorkBcNameDe[11] = 
    "#45  Snork\000";

char lbl_80150367[1] = 
    "\000";

char kSnorkBcTaglineDe[26] = 
    "Spiel weiter und gewinne!\000";

char lbl_80150382[2] = 
    "\000\000";

char kSnorkBcDescDe[92] = 
    "Er ist kein guter Spieler, \015aber er spielt, um T"
    "ipps&Tricks \015f\374r Kapit\344n Oinka zu sammeln.\000\000";

char kSkitter2BcNameDe[13] = 
    "#46  Skitter\000";

char lbl_801503ED[3] = 
    "\000\000\000";

char kSkitter2BcTaglineDe[52] = 
    "Den richtigen Frosch zu w\344hlen ist entscheidend."
    "\000\000\000\000";

char kSkitter2BcDescDe[92] = 
    "Er war Teil des billigen Frolf- \015Sets, dass der "
    "knauserige \015K\366nig Hippity-Hop gekauft hat.\000\000";

char kBlasterIIBcNameDe[16] = 
    "#47  Blaster II\000";

char kBlasterIIBcTaglineDe[52] = 
    "Lass uns zu ein paar Planeten fliegen, um zu \374be"
    "n.\000\000";

char kBlasterIIBcDescDe[90] = 
    "Scooters Raumschiff. Schneller \015als das Licht - "
    "und das mit \015Zuckerwasser als Treibstoff!\000";

char lbl_8015051E[2] = 
    "\000\000";

char kVendOMaticBcNameDe[18] = 
    "#48  Vend-o-matic\000";

char lbl_80150532[2] = 
    "\000\000";

char kVendOMaticBcTaglineDe[36] = 
    "Sch\366n, mit dir Gesch\344fte zu machen.\000";

char kVendOMaticBcDescDe[96] = 
    "Die Gegenst\344nde sind aus K\366dern \015und Medizin gem"
    "acht. Die K\366der \015sind aus Fliegen. Eklig, oder\?\000";

char kFUVBcNameDe[9] = 
    "#49  FUV\000";

char lbl_801505C1[3] = 
    "\000\000\000";

char kFUVBcTaglineDe[49] = 
    "Langeweile\? Spiel doch mit der Gumball-Maschine."
    "\000";

char lbl_801505F5[3] = 
    "\000\000\000";

char kFUVBcDescDe[94] = 
    "Bringt die Frolf-Spieler zu den \015Bahnen, aber ni"
    "emand benutzt \015es. Vielleicht ist es zu irre\?\000";

char lbl_80150656[2] = 
    "\000\000";

char kTheFrolfCupBcNameDe[19] = 
    "#50  Der Frolf Cup\000";

char lbl_8015066B[1] = 
    "\000";

char kTheFrolfCupBcTaglineDe[45] = 
    "Super-Ribbinit ist nicht der einzige Preis. \000";

char lbl_80150699[3] = 
    "\000\000\000";

char kTheFrolfCupBcDescDe[92] = 
    "Eine Ribbinit-Troph\344e, die \015100 Millionen Ribbit"
    "s wert ist. \015Sluggy hat sie poliert.\000\000\000\000\000\000\000\000";

char kScooterBcNameEn[12] = 
    "#1  Scooter\000";

char kScooterBcTaglineEn[39] = 
    "Rescue Planet Hippitron in the crunch!\000";

char lbl_8015072B[1] = 
    "\000";

char kScooterBcDescEn[75] = 
    "I'm the little carpenter\015from Planet Hippitron -"
    "\015and I AM the Ribbit King!\000";

char lbl_80150777[1] = 
    "\000";

char kPicwickBcNameEn[12] = 
    "#2  Picwick\000";

char kPicwickBcTaglineEn[46] = 
    "We'll always play fair. I've got you covered!\000";

char lbl_801507B2[2] = 
    "\000\000";

char kPicwickBcDescEn[82] = 
    "I'm Scooter's Frolf coach!\015King Hippity-Hop reli"
    "es on me\015to take care of Scooter.\000";

char lbl_80150806[2] = 
    "\000\000";

char kPanPan1BcNameEn[12] = 
    "#3  Pan-Pan\000";

char kPanPan1BcTaglineEn[47] = 
    "Tahh! If you think you can beat me - just try!\000";

char lbl_80150843[1] = 
    "\000";

char kPanPan1BcDescEn[95] = 
    "I'm a Kung-Fu Frolf expert from\015Planet Pow-Pow. "
    "I float like a\015butterfly and sting like a bee!\000";

char lbl_801508A3[1] = 
    "\000";

char kPanPan2BcNameEn[12] = 
    "#4  Pan-Pan\000";

char kPanPan2BcTaglineEn[49] = 
    "Ki-yah! Revenge is mine! I'm harder to beat now!"
    "\000";

char lbl_801508E1[3] = 
    "\000\000\000";

char kPanPan2BcDescEn[86] = 
    "I'm a mutant super-panda bear\015with amazing power"
    "s... Nah!\015I just put on a space suit.\000";

char lbl_8015093A[2] = 
    "\000\000";

char kPrincessTippi1BcNameEn[19] = 
    "#5  Princess Tippi\000";

char lbl_8015094F[1] = 
    "\000";

char kPrincessTippi1BcTaglineEn[47] = 
    "Do you think you can beat a dizzy gal like me\?\000";

char lbl_8015097F[1] = 
    "\000";

char kPrincessTippi1BcDescEn[74] = 
    "My real name's Anastasia,\015princess of Planet Tip"
    "pi\015Toenail. I feel woozy.\000";

char lbl_801509CA[2] = 
    "\000\000";

char kPrincessTippi2BcNameEn[19] = 
    "#6  Princess Tippi\000";

char lbl_801509DF[1] = 
    "\000";

char kPrincessTippi2BcTaglineEn[47] = 
    "Check out my \"Dizzy Missy\" Super Shot! Oooh...\000";

char lbl_80150A0F[1] = 
    "\000";

char kPrincessTippi2BcDescEn[58] = 
    "She's wearing a\015fish hat on her head.\015It's her a"
    "lter ego.\000";

char lbl_80150A4A[2] = 
    "\000\000";

char kKosmo1BcNameEn[10] = 
    "#7  Kosmo\000";

char lbl_80150A56[2] = 
    "\000\000";

char kKosmo1BcTaglineEn[43] = 
    "I just love a ray gun! Rzzzzzz! Take that!\000";

char lbl_80150A83[1] = 
    "\000";

char kKosmo1BcDescEn[88] = 
    "He's from the Area 21 Galaxy.\015He always shoots h"
    "is ray gun\015when he first meets someone.\000";

char kKosmo2BcNameEn[10] = 
    "#8  Kosmo\000";

char lbl_80150AE6[2] = 
    "\000\000";

char kKosmo2BcTaglineEn[52] = 
    "I'm so cool strumming my ukelele in my Aloha shi"
    "rt!\000";

char kKosmo2BcDescEn[74] = 
    "Kosmo's seriously into fashion\015now because he's "
    "looking\015for a girlfriend.\000";

char lbl_80150B66[2] = 
    "\000\000";

char kSirWaddlelot1BcNameEn[18] = 
    "#9  Sir Waddlelot\000";

char lbl_80150B7A[2] = 
    "\000\000";

char kSirWaddlelot1BcTaglineEn[45] = 
    "I'm a wind-up robot, so I stop moving a lot.\000";

char lbl_80150BA9[3] = 
    "\000\000\000";

char kSirWaddlelot1BcDescEn[60] = 
    "Dropsie invented this special\015Sir Waddlelot Span"
    "ner-Hammer.\000";

char kSirWaddlelot2BcNameEn[19] = 
    "#10  Sir Waddlelot\000";

char lbl_80150BFB[1] = 
    "\000";

char kSirWaddlelot2BcTaglineEn[51] = 
    "Please wind my spring gently, or it might break."
    "..\000";

char lbl_80150C2F[1] = 
    "\000";

char kSirWaddlelot2BcDescEn[74] = 
    "He's a penguin but he'll\015get rusty if he swims.\015"
    "He's a Fish Hammer model.\000";

char lbl_80150C7A[2] = 
    "\000\000";

char kSparkyWhoosh1BcNameEn[21] = 
    "#11  Sparky & Whoosh\000";

char lbl_80150C91[3] = 
    "\000\000\000";

char kSparkyWhoosh1BcTaglineEn[43] = 
    "Games are our life! But we're not alive...\000";

char lbl_80150CBF[1] = 
    "\000";

char kSparkyWhoosh1BcDescEn[96] = 
    "Big-time gamers from the under-\015world. Sparky's "
    "an Action game\015expert and Whoosh is an RPG ace.\000";

char kSparkyWhoosh2BcNameEn[21] = 
    "#12  Sparky & Whoosh\000";

char lbl_80150D35[3] = 
    "\000\000\000";

char kSparkyWhoosh2BcTaglineEn[51] = 
    "We can't live without games - but we're not aliv"
    "e!\000";

char lbl_80150D6B[1] = 
    "\000";

char kSparkyWhoosh2BcDescEn[87] = 
    "It's tough playing Frolf and\015videogames at the s"
    "ame time.\015Can't wait for a Frolf game!\000";

char lbl_80150DC3[1] = 
    "\000";

char kLunk1BcNameEn[10] = 
    "#13  Lunk\000";

char lbl_80150DCE[2] = 
    "\000\000";

char kLunk1BcTaglineEn[52] = 
    "Me love surprising people. Rrrarr! ...Gotcha, hu"
    "h\?!\000";

char kLunk1BcDescEn[71] = 
    "The big rock dude from\015Planet Rock-N-Roll is\015str"
    "ong but really gentle!\000";

char lbl_80150E4B[1] = 
    "\000";

char kLunk2BcNameEn[10] = 
    "#14  Lunk\000";

char lbl_80150E56[2] = 
    "\000\000";

char kLunk2BcTaglineEn[39] = 
    "Me even make disguise to surprise you.\000";

char lbl_80150E7F[1] = 
    "\000";

char kLunk2BcDescEn[89] = 
    "He looks tough, but he knits\015toy animals for fun"
    ". He's had\015sore, stiff shoulders lately.\000";

char lbl_80150ED9[3] = 
    "\000\000\000";

char kPappyBcNameEn[11] = 
    "#15  Pappy\000";

char lbl_80150EE7[1] = 
    "\000";

char kPappyBcTaglineEn[46] = 
    "I'm still tiny even when I'm 10 times bigger.\000";

char lbl_80150F16[2] = 
    "\000\000";

char kPappyBcDescEn[92] = 
    "He's a seed from the Yaka-Yaka\015plant on Planet R"
    "ibbetopia.\015He's cranky, but he's generous. \000";

char kPepePappyPapooBcNameEn[25] = 
    "#16  Pepe, Pappy & Papoo\000";

char lbl_80150F8D[3] = 
    "\000\000\000";

char kPepePappyPapooBcTaglineEn[48] = 
    "When you have all 3 colors, we're pretty tough.\000";

char kPepePappyPapooBcDescEn[93] = 
    "Three seed brothers - pink seed\015Papoo is the mid"
    "dle kid, and\015blue seed Pepe is the youngest.\000";

char lbl_8015101D[3] = 
    "\000\000\000";

char kGumbahGooBcNameEn[16] = 
    "#17  Gumbah-Goo\000";

char kGumbahGooBcTaglineEn[49] = 
    "I'm the Ribbit King! My true identity is secret!"
    "\000";

char lbl_80151061[3] = 
    "\000\000\000";

char kGumbahGooBcDescEn[65] = 
    "Is he great at Frolf because\015he can dispense all"
    " kinds of\015items\?\000";

char lbl_801510A5[3] = 
    "\000\000\000";

char kBubbleBcNameEn[12] = 
    "#18  Bubble\000";

char kBubbleBcTaglineEn[30] = 
    "Let's get the biggest bubble!\000";

char lbl_801510D2[2] = 
    "\000\000";

char kBubbleBcDescEn[88] = 
    "When it rains on Planet Soap,\015these mysterious b"
    "ubbles\015come to life, one after another.\000";

char kFlyBcNameEn[9] = 
    "#19  Fly\000";

char lbl_80151135[3] = 
    "\000\000\000";

char kFlyBcTaglineEn[49] = 
    "Frogs love them. Keep feeding them to the frogs!"
    "\000";

char lbl_80151169[3] = 
    "\000\000\000";

char kFlyBcDescEn[95] = 
    "Gold and Poison Flies are very\015different. When t"
    "hey fly around\015a dirt clod, you can score BIG!\000";

char lbl_801511CB[1] = 
    "\000";

char kSpiderWebBcNameEn[18] = 
    "#20  Spider & Web\000";

char lbl_801511DE[2] = 
    "\000\000";

char kSpiderWebBcTaglineEn[34] = 
    "It's just like a frog trampoline.\000";

char lbl_80151202[2] = 
    "\000\000";

char kSpiderWebBcDescEn[78] = 
    "He's no ordinary spider -\015he's an alien spider!\015"
    "He just loves to catch frogs.\000";

char lbl_80151252[2] = 
    "\000\000";

char kSnakeBcNameEn[11] = 
    "#21  Snake\000";

char lbl_8015125F[1] = 
    "\000";

char kSnakeBcTaglineEn[46] = 
    "When he bites, shake the C stick to get away!\000";

char lbl_8015128E[2] = 
    "\000\000";

char kSnakeBcDescEn[56] = 
    "He's an alien snake who's got\015a big appetite for"
    " frogs.\000";

char kDinoBirdBcNameEn[15] = 
    "#22  Dino-Bird\000";

char lbl_801512D7[1] = 
    "\000";

char kDinoBirdBcTaglineEn[50] = 
    "Use the egg as a landmark when climbing the hill"
    ".\000";

char lbl_8015130A[2] = 
    "\000\000";

char kDinoBirdBcDescEn[71] = 
    "He's an ancient dinosaur\015Dropsie brought to life"
    "\015with hi-tech science.\000";

char lbl_80151353[1] = 
    "\000";

char kFrogLauncherBcNameEn[19] = 
    "#23  Frog Launcher\000";

char lbl_80151367[1] = 
    "\000";

char kFrogLauncherBcTaglineEn[29] = 
    "Chomp! Launch! And fly away!\000";

char lbl_80151385[3] = 
    "\000\000\000";

char kFrogLauncherBcDescEn[78] = 
    "He's a cleaning robot on\015Planet Techtron. He blo"
    "ws\015trash out of his rear end.\000";

char lbl_801513D6[2] = 
    "\000\000";

char kSalamanderBcNameEn[16] = 
    "#24  Salamander\000";

char kSalamanderBcTaglineEn[47] = 
    "I suddenly come out of the water and bite you!\000";

char lbl_80151417[1] = 
    "\000";

char kSalamanderBcDescEn[89] = 
    "Lives in a pond on Planet\015Ribbetopia. He bites f"
    "rogs but\015spits them out. They taste bad!\000";

char lbl_80151471[3] = 
    "\000\000\000";

char kBlizzardMonsterBcNameEn[22] = 
    "#25  Blizzard Monster\000";

char lbl_8015148A[2] = 
    "\000\000";

char kBlizzardMonsterBcTaglineEn[49] = 
    "I like to spin frogs around and fling them away!"
    "\000";

char lbl_801514BD[3] = 
    "\000\000\000";

char kBlizzardMonsterBcDescEn[82] = 
    "Creatures evolved from a tor-\015nado. They must be"
    " smart\015because they love to read!\000";

char lbl_80151512[2] = 
    "\000\000";

char kTinyTeesBcNameEn[15] = 
    "#26  Tiny Tees\000";

char lbl_80151523[1] = 
    "\000";

char kTinyTeesBcTaglineEn[49] = 
    "Amazing creatures in Planet Ribbetopia's forest."
    "\000";

char lbl_80151555[3] = 
    "\000\000\000";

char kTinyTeesBcDescEn[85] = 
    "They gather together and do a\015special ritual to "
    "keep Planet\015Ribbetopia going strong.\000";

char lbl_801515AD[3] = 
    "\000\000\000";

char kChompBcNameEn[11] = 
    "#27  Chomp\000";

char lbl_801515BB[1] = 
    "\000";

char kChompBcTaglineEn[44] = 
    "Don't be scared. Go ahead - let me eat you!\000";

char kChompBcDescEn[83] = 
    "Touch his lips, and he'll\015devour you in one gulp"
    "... \015but he's a romantic at heart.\000";

char lbl_8015163B[1] = 
    "\000";

char kBlackHoleBcNameEn[16] = 
    "#28  Black Hole\000";

char kBlackHoleBcTaglineEn[37] = 
    "It'll suck you in if you go near it.\000";

char lbl_80151671[3] = 
    "\000\000\000";

char kBlackHoleBcDescEn[87] = 
    "Two friends floating together\015could get sucked i"
    "n if they're\015too close to one another.\000";

char lbl_801516CB[1] = 
    "\000";

char kWoollyBcNameEn[12] =
    "#29  Woolly\000";

/* CONFIRMED (2026-09-05, user screenshot of the real in-game Bottle Cap
 * gallery): Woolly is an elephant-shaped ancient creature/course hazard -
 * this "catchphrase" is simply a trumpeting roar, not a verbal quip (the
 * only bio card in the 50-entry roster that isn't). */
char kWoollyBcTaglineEn[16] =
    "PRRRAAAAHHHHHH!\000";

char kWoollyBcDescEn[86] = 
    "Dropsie brought this ancient\015creature to life an"
    "d cares\015for him on Planet Ribbetopia.\000";

char lbl_8015173E[2] = 
    "\000\000";

char kSlimiesBcNameEn[13] = 
    "#30  Slimies\000";

char lbl_8015174D[3] = 
    "\000\000\000";

char kSlimiesBcTaglineEn[48] = 
    "This guy is helpful, lying flat or standing up.\000";

char kSlimiesBcDescEn[85] = 
    "Singing, dancing chewing gum\015made in a lab. It r"
    "an away to\015escape getting chewed-up.\000";

char lbl_801517D5[3] = 
    "\000\000\000";

char kDropsieBcNameEn[13] = 
    "#31  Dropsie\000";

char lbl_801517E5[3] = 
    "\000\000\000";

char kDropsieBcTaglineEn[53] = 
    "Have you been to top of Planet Frosticle's mount"
    "ain\?\000";

char lbl_8015181D[3] = 
    "\000\000\000";

char kDropsieBcDescEn[83] = 
    "A super-smart creature trying\015to turn Planet Rib"
    "betopia\015into a dinosaur paradise. \000";

char lbl_80151873[1] = 
    "\000";

char kBubbleGhostBcNameEn[18] = 
    "#32  Bubble Ghost\000";

char lbl_80151886[2] = 
    "\000\000";

char kBubbleGhostBcTaglineEn[50] = 
    "I'll use bubbles as a bait and...  hee, hee, hee"
    "!\000";

char lbl_801518BA[2] = 
    "\000\000";

char kBubbleGhostBcDescEn[85] = 
    "Legend has it they're ghosts\015of soldiers from th"
    "e ancient \015wealthy Lavatron Kingdom.\000";

char lbl_80151911[3] = 
    "\000\000\000";

char kSmushyBcNameEn[12] = 
    "#33  Smushy\000";

char kSmushyBcTaglineEn[50] = 
    "Frogs get happy when they're blown up by its gas"
    "!\000";

char lbl_80151952[2] = 
    "\000\000";

char kSmushyBcDescEn[69] = 
    "Giant one-eyed mushroom\015first grown on Lavatron\015"
    "for making medicine.\000";

char lbl_80151999[3] = 
    "\000\000\000";

char kUFOBcNameEn[9] = 
    "#34  UFO\000";

char lbl_801519A5[3] = 
    "\000\000\000";

char kUFOBcTaglineEn[50] = 
    "A mysterious, glowing flying object. Don't touch"
    "!\000";

char lbl_801519DA[2] = 
    "\000\000";

char kUFOBcDescEn[92] = 
    "Kosmo's HyperDrive UFO. It's\015made of super metal"
    ", but if a\015frog touches it, it'll blow up .\000";

char kBubbleTowerBcNameEn[18] = 
    "#35  Bubble Tower\000";

char lbl_80151A4A[2] = 
    "\000\000";

char kBubbleTowerBcTaglineEn[51] = 
    "A spinning bubble carousel. Would you like a rid"
    "e\?\000";

char lbl_80151A7F[1] = 
    "\000";

char kBubbleTowerBcDescEn[84] = 
    "Might be a giant radar that\015watches over the uni"
    "verse\015and protects Planet Techtron.\000";

char kCloudBcNameEn[11] = 
    "#36  Cloud\000";

char lbl_80151ADF[1] = 
    "\000";

char kCloudBcTaglineEn[53] = 
    "It floats around and gets in the way. Friend or "
    "foe\?\000";

char lbl_80151B15[3] = 
    "\000\000\000";

char kCloudBcDescEn[94] = 
    "It's not a cloud - it's really an\015alien who love"
    "s Frolf. He's\015watching Frolf from high above.\000";

char lbl_80151B76[2] = 
    "\000\000";

char kFrozoBcNameEn[11] = 
    "#37  Frozo\000";

char lbl_80151B83[1] = 
    "\000";

char kFrozoBcTaglineEn[45] = 
    "One swing of his club makes the earth shake!\000";

char lbl_80151BB1[3] = 
    "\000\000\000";

char kFrozoBcDescEn[93] = 
    "A giant from Planet Frosticle.\015Dropsies dislike "
    "him because\015he keeps attacking their colony.\000";

char lbl_80151C11[3] = 
    "\000\000\000";

char kFlyingWhaleBcNameEn[18] = 
    "#38  Flying Whale\000";

char lbl_80151C26[2] = 
    "\000\000";

char kFlyingWhaleBcTaglineEn[48] = 
    "2 types of whale icons! How many whales in all\?\000";

char kFlyingWhaleBcDescEn[89] = 
    "You can find him living near\015a big waterfall. Co"
    "unt on him\015if you need to travel by air.\000";

char lbl_80151CB1[3] = 
    "\000\000\000";

char kBombBcNameEn[10] = 
    "#39  Bomb\000";

char lbl_80151CBE[2] = 
    "\000\000";

char kBombBcTaglineEn[41] = 
    "First it puffs up, and then it blows up!\000";

char lbl_80151CE9[3] = 
    "\000\000\000";

char kBombBcDescEn[82] = 
    "Not only a bomb, but a robot\015too. It puts itself"
    " back\015together after it blows up.\000";

char lbl_80151D3E[2] = 
    "\000\000";

char kClodBcNameEn[10] = 
    "#40  Clod\000";

char lbl_80151D4A[2] = 
    "\000\000";

char kClodBcTaglineEn[45] = 
    "Look out for pot-holes! You'll get squished!\000";

char lbl_80151D79[3] = 
    "\000\000\000";

char kClodBcDescEn[77] = 
    "It looks scary, but it's\015actually very silly and"
    " raps\015like a stand-up comic.\000";

char lbl_80151DC9[3] = 
    "\000\000\000";

char kSluggyBcNameEn[12] = 
    "#41  Sluggy\000";

char kSluggyBcTaglineEn[45] = 
    "Practice by yourself to get better at Frolf!\000";

char lbl_80151E05[3] = 
    "\000\000\000";

char kSluggyBcDescEn[83] = 
    "A very strange Frolf referee\015and tour guide. Bel"
    "ieve\015it or not, he has three kids!\000";

char lbl_80151E5B[1] = 
    "\000";

char kKingBcNameEn[10] = 
    "#42  King\000";

char lbl_80151E66[2] = 
    "\000\000";

/* CONFIRMED (2026-09-05, user): the King's own bio-card "catchphrase"
 * field, deliberately phrased as a save-game prompt - an in-character
 * joke, since saving the game is done by calling the King on your
 * in-game phone. Still an unusually meta line for a bio card, but not a
 * random non-sequitur once you know that mechanic. */
char kKingBcTaglineEn[46] =
    "Do you want to save the history of your life\?\000";

char lbl_80151E96[2] = 
    "\000\000";

char kKingBcDescEn[90] = 
    "King of Planet Hippitron. He\015may look dignified,"
    " but he's\015always whining about something!\000";

char lbl_80151EF2[2] = 
    "\000\000";

char kChamberlainsBcNameEn[18] = 
    "#43  Chamberlains\000";

char lbl_80151F06[2] = 
    "\000\000";

char kChamberlainsBcTaglineEn[52] = 
    "Remember - losing is sometimes the best way to w"
    "in.\000";

char kChamberlainsBcDescEn[82] = 
    "They're King Hippity-Hop's\015attendants. It's a lo"
    "t of work -\015with very little pay!\000";

char lbl_80151F8E[2] = 
    "\000\000";

char kCaptainOinkaBcNameEn[19] = 
    "#44  Captain Oinka\000";

char lbl_80151FA3[1] = 
    "\000";

char kCaptainOinkaBcTaglineEn[52] = 
    "Stay in the tournament to get really good at Fro"
    "lf!\000";

char kCaptainOinkaBcDescEn[89] = 
    "The rough, tough King of\015Planet Oinka-Tron. He l"
    "oves to\015collect videogame Hints & Clues.\000";

char lbl_80152031[3] = 
    "\000\000\000";

char kSnorkBcNameEn[11] = 
    "#45  Snork\000";

char lbl_8015203F[1] = 
    "\000";

char kSnorkBcTaglineEn[41] = 
    "Keep playing the games and keep winning!\000";

char lbl_80152069[3] = 
    "\000\000\000";

char kSnorkBcDescEn[84] = 
    "He's no good at games but\015plays 'em every day to"
    " get\015Hints & Clues for Capt. Oinka.\000";

char kSkitter2BcNameEn[13] = 
    "#46  Skitter\000";

char lbl_801520CD[3] = 
    "\000\000\000";

char kSkitter2BcTaglineEn[50] = 
    "Choosing the right frog for Frolf is a key skill"
    ".\000";

char lbl_80152102[2] = 
    "\000\000";

char kSkitter2BcDescEn[80] = 
    "He was part of the cheap\015Frolf Kit bought by pen"
    "ny-\015pinching King Hippity-Hop. \000";

char kBlasterIIBcNameEn[16] = 
    "#47  Blaster II\000";

char kBlasterIIBcTaglineEn[51] = 
    "Let's fly to different planets and practice alon"
    "e.\000";

char lbl_80152197[1] = 
    "\000";

char kBlasterIIBcDescEn[91] = 
    "Scooter's spaceship. It flies\015at twice the speed"
    " of light\015and uses water & sugar for fuel.\000";

char lbl_801521F3[1] = 
    "\000";

char kVendOMaticBcNameEn[18] = 
    "#48  Vend-o-matic\000";

char lbl_80152206[2] = 
    "\000\000";

char kVendOMaticBcTaglineEn[38] = 
    "Always great doing business with you.\000";

char lbl_8015222E[2] = 
    "\000\000";

char kVendOMaticBcDescEn[93] = 
    "Its items are made out of bait\015and medicine. The"
    " bait's made\015from ground flies. Gross, huh\?!\000";

char lbl_8015228D[3] = 
    "\000\000\000";

char kFUVBcNameEn[9] = 
    "#49  FUV\000";

char lbl_80152299[3] = 
    "\000\000\000";

char kFUVBcTaglineEn[51] = 
    "Maybe play with a gumball machine if you're bore"
    "d\?\000";

char lbl_801522CF[1] = 
    "\000";

char kFUVBcDescEn[89] = 
    "It takes Frolf players to the\015courses, but no on"
    "e uses it.\015Maybe the guide is too weird\?\000";

char lbl_80152329[3] = 
    "\000\000\000";

char kTheFrolfCupBcNameEn[19] = 
    "#50  The Frolf Cup\000";

char lbl_8015233F[1] = 
    "\000";

char kTheFrolfCupBcTaglineEn[47] = 
    "Super-Ribbinite isn't the only thing you win. \000";

char lbl_8015236F[1] = 
    "\000";

char kTheFrolfCupBcDescEn[85] = 
    "A Ribbinite-plated trophy,\015worth 100 million Rib"
    "bits.\015Sluggy polished it to a shine.\000";

char lbl_801523C5[3] = 
    "\000\000\000";

char kScooterBcNameEs[12] = 
    "#1  Scooter\000";

char kScooterBcTaglineEs[44] = 
    "\241Salva al Planeta Hippitron del peligro!\000\000\000\000";

char kScooterBcDescEs[72] = 
    "Soy el peque\361o carpintero \015de Hippitron. \241Y adem"
    "\341s \015SOY King Ribbit!\000\000\000\000";

char kPicwickBcNameEs[12] = 
    "#2  Picwick\000";

char kPicwickBcTaglineEs[40] = 
    "Nunca haremos trampas. \241Yo cuido de ti!\000";

char kPicwickBcDescEs[84] = 
    "Soy el entrenador de Scooter. \015El Rey Hippity-Ho"
    "p me ha pedido \015que cuide de \351l.\000\000\000\000";

char kPanPan1BcNameEs[12] = 
    "#3  Pan-Pan\000";

char kPanPan1BcTaglineEs[48] = 
    "\277Te crees que vas a poder conmigo\? \241Int\351ntalo!\000\000";

char kPanPan1BcDescEs[88] = 
    "Soy un experto en Kung-fu Frolf. \015Vengo del plan"
    "eta Pow-Pow. \015\241Soy r\341pido como un rayo!\000";

char kPanPan2BcNameEs[12] = 
    "#4  Pan-Pan\000";

char kPanPan2BcTaglineEs[56] = 
    "\241Kia! \241Me vengar\351! \241Ahora soy m\341s dif\355cil de ven"
    "cer!\000\000\000\000";

char kPanPan2BcDescEs[80] = 
    "Soy un panda mutante con s\372per \015poderes. No, es "
    "que llevo \015un traje espacial.\000\000\000";

char kPrincessTippi1BcNameEs[19] = 
    "#5  Princesa Tippi\000";

char lbl_8015260B[1] = 
    "\000";

char kPrincessTippi1BcTaglineEs[44] = 
    "\277Podr\341s con una chica tan guapa como yo\?\000\000\000\000";

char kPrincessTippi1BcDescEs[80] = 
    "Mi verdadero nombre es \015Anastasia, princesa de \015"
    "Tippy Toenail. Ay, qu\351 mareo...\000";

char kPrincessTippi2BcNameEs[19] = 
    "#6  Princesa Tippi\000";

char lbl_8015269B[1] = 
    "\000";

char kPrincessTippi2BcTaglineEs[48] = 
    "\241Mira mi s\372per-disparo \"Chica guapa\"! Oooh..\000\000\000\000";

char kPrincessTippi2BcDescEs[55] = 
    "Lleva un sombrero con \015forma de pez. Es su \015alte"
    "r ego.\000";

char lbl_80152703[1] = 
    "\000";

char kKosmo1BcNameEs[10] = 
    "#7  Kosmo\000";

char lbl_8015270E[2] = 
    "\000\000";

char kKosmo1BcTaglineEs[52] = 
    "\241Me encantan las pistolas de rayos! \241Rzzz! \241Toma"
    "!\000\000\000";

char kKosmo1BcDescEs[88] = 
    "Viene de la Galaxia \301rea 21. \015Cuando conoce a al"
    "guien, \015dispara su pistola de rayos.\000\000\000\000";

char kKosmo2BcNameEs[10] = 
    "#8  Kosmo\000";

char lbl_801527A6[2] = 
    "\000\000";

char kKosmo2BcTaglineEs[52] = 
    "\241Qu\351 guapo con mi ukelele con mi camisa hawaiana"
    "!\000\000\000";

char kKosmo2BcDescEs[56] = 
    "Kosmo va a la \372ltima \015moda porque anda \015buscando"
    " novia.\000";

char kSirWaddlelot1BcNameEs[18] = 
    "#9  Sir Waddlelot\000";

char lbl_80152826[2] = 
    "\000\000";

char kSirWaddlelot1BcTaglineEs[42] = 
    "Funciono a cuerda, por eso me paro tanto.\000";

char lbl_80152852[2] = 
    "\000\000";

char kSirWaddlelot1BcDescEs[56] = 
    "Dropsie invent\363 este martillo \015especial Sir Wadd"
    "lelot.\000\000";

char kSirWaddlelot2BcNameEs[19] = 
    "#10  Sir Waddlelot\000";

char lbl_8015289F[1] = 
    "\000";

char kSirWaddlelot2BcTaglineEs[47] = 
    "Dame cuerda con cuidado, que si no me rompo...\000";

char lbl_801528CF[1] = 
    "\000";

char kSirWaddlelot2BcDescEs[72] = 
    "Es un ping\374ino, pero se oxida \015al nadar. Es un m"
    "odelo de \015Pez martillo.\000";

char kSparkyWhoosh1BcNameEs[21] = 
    "#11  Sparky y Whoosh\000";

char lbl_8015292D[3] = 
    "\000\000\000";

char kSparkyWhoosh1BcTaglineEs[52] = 
    "\241Jugar es nuestra vida! Pero no estamos vivos..."
    "\000\000\000\000";

char kSparkyWhoosh1BcDescEs[104] = 
    "Los reyes del juego del m\341s all\341. \015Sparky es un "
    "experto en juegos de \015acci\363n, Whoosh en juegos d"
    "e rol.\000\000";

char kSparkyWhoosh2BcNameEs[21] = 
    "#12  Sparky y Whoosh\000";

char lbl_801529E1[3] = 
    "\000\000\000";

char kSparkyWhoosh2BcTaglineEs[52] = 
    "No podemos vivir sin jugar. \241Pero no estamos viv"
    "os!\000";

char kSparkyWhoosh2BcDescEs[96] = 
    "Es muy dif\355cil jugar al Frolf \015 y a los videojue"
    "gos a la vez. \015\241Qu\351 ganas de jugar al Frolf!\000\000\000\000";

char kLunk1BcNameEs[10] = 
    "#13  Lunk\000";

char lbl_80152A82[2] = 
    "\000\000";

char kLunk1BcTaglineEs[52] = 
    "Me gustan las sorpresas... \241Rrarr! Te pill\351, \277no"
    "\?\000\000\000";

char kLunk1BcDescEs[84] = 
    "Este gigantesco habitante \015del planeta Rock-N-Ro"
    "ll parece \015duro pero es muy amable.\000";

char kLunk2BcNameEs[10] = 
    "#14  Lunk\000";

char lbl_80152B16[2] = 
    "\000\000";

char kLunk2BcTaglineEs[45] = 
    " Yo, incluso, me disfrazo para sorprenderte.\000";

char lbl_80152B45[3] = 
    "\000\000\000";

char kLunk2BcDescEs[96] = 
    "Parece muy duro, pero su hobby \015es fabricar pelu"
    "ches. Sufre de \015dolor de hombros \372ltimamente.\000\000\000";

char kPappyBcNameEs[11] = 
    "#15  Pappy\000";

char lbl_80152BB3[1] = 
    "\000";

char kPappyBcTaglineEs[52] = 
    "Soy peque\361ito hasta cuando soy 10 veces m\341s gran"
    "de.\000";

char kPappyBcDescEs[86] = 
    "Es una semilla de la planta \015Yaka-Yaka de Ribbat"
    "opia. Es \015un poco raro pero generoso.\000";

char lbl_80152C3E[2] = 
    "\000\000";

char kPepePappyPapooBcNameEs[24] = 
    "#16  Pepe, Pappy, Papoo\000";

char kPepePappyPapooBcTaglineEs[46] = 
    "Cuando tienes los 3 colores, somos muy duros.\000";

char lbl_80152C86[2] = 
    "\000\000";

char kPepePappyPapooBcDescEs[80] = 
    "3 hermanos-semilla. Papoo \015(rosa) es el mediano."
    " Pepe \015(azul) es el m\341s joven.\000\000";

char kGumbahGooBcNameEs[16] = 
    "#17  Gumbah-Goo\000";

char kGumbahGooBcTaglineEs[48] = 
    "\241Soy el Ribbit King! \241Mi identidad es secreta!\000\000";

char kGumbahGooBcDescEs[68] = 
    "\277Se le da tan bien el Frolf \015porque tiene todo \015"
    "tipo de objetos\?\000\000\000\000";

char kBubbleBcNameEs[14] = 
    "#18  Burbujas\000";

char lbl_80152D6A[2] = 
    "\000\000";

char kBubbleBcTaglineEs[44] = 
    "\241A ver qui\351n hace la burbuja m\341s grande!\000\000\000\000";

char kBubbleBcDescEs[88] = 
    "Cuando llueve en el Planeta \015Jab\363n, las burbujas"
    " misteriosas \015nacen una detr\341s de otra.\000";

char kFlyBcNameEs[11] = 
    "#19  Mosca\000";

char lbl_80152DFB[1] = 
    "\000";

char kFlyBcTaglineEs[40] = 
    "\241D\341selas a las ranas, que les encantan!\000";

char kFlyBcDescEs[92] = 
    "Moscas doradas y venenosas \015son distintas. Al vo"
    "lar sobre \015una bo\361iga, dan MUCHOS puntos.\000\000\000";

char kSpiderWebBcNameEs[24] = 
    "#20  Ara\361a y telara\361a\000\000\000";

char kSpiderWebBcTaglineEs[36] = 
    "Es como un trampol\355n para ranas.\000\000\000\000";

char kSpiderWebBcDescEs[72] = 
    "No es una ara\361a cualquiera...\015\241Es alien\355gena! \015L"
    "e encanta cazar ranas.\000\000";

char kSnakeBcNameEs[15] = 
    "#21  Serpiente\000";

char lbl_80152F13[1] = 
    "\000";

char kSnakeBcTaglineEs[45] = 
    "Si te muerde, mueve el Stick C para escapar.\000";

char lbl_80152F41[3] = 
    "\000\000\000";

char kSnakeBcDescEs[44] = 
    "Serpiente extraterrestre \015que devora ranas.\000";

char kDinoBirdBcNameEs[15] = 
    "#22  Dino-Bird\000";

char lbl_80152F7F[1] = 
    "\000";

char kDinoBirdBcTaglineEs[48] = 
    "Usa el huevo como marca cuando subas la colina.\000";

char kDinoBirdBcDescEs[76] = 
    "Dinosaurio del pasado. Dropsie \015le dio vida en u"
    "n experimento \015cient\355fico.\000\000";

char kFrogLauncherBcNameEs[17] = 
    "#23  Lanzarranas\000";

char lbl_8015300D[3] = 
    "\000\000\000";

char kFrogLauncherBcTaglineEs[28] = 
    "\241Traga! \241L\341nzate! \241Y vuela!\000";

char kFrogLauncherBcDescEs[76] = 
    "Robot de limpieza del planeta \015Techtron. Echa ba"
    "sura por su \015parte trasera.\000";

char kSalamanderBcNameEs[16] = 
    "#24  Salamandra\000";

char kSalamanderBcTaglineEs[40] = 
    "\241De repente salgo del agua y te muerdo!\000";

char kSalamanderBcDescEs[91] = 
    "Vive en un lago del planeta \015Ribbetopia. Come ra"
    "nas y luego \015las escupe, porque saben mal.\000";

char lbl_8015310B[1] = 
    "\000";

char kBlizzardMonsterBcNameEs[23] = 
    "#25  Monstruo Ventisca\000";

char lbl_80153123[1] = 
    "\000";

char kBlizzardMonsterBcTaglineEs[36] = 
    "\241Me gusta lanzar a las ranas lejos!\000";

char kBlizzardMonsterBcDescEs[82] = 
    "Criaturas procedentes de un \015tornado. Deben de s"
    "er muy \015listas porque leen mucho.\000";

char lbl_8015319A[2] = 
    "\000\000";

char kTinyTeesBcNameEs[15] = 
    "#26  Mini-tees\000";

char lbl_801531AB[1] = 
    "\000";

char kTinyTeesBcTaglineEs[48] = 
    "Criaturas incre\355bles del bosque de Ribbetopia.\000\000";

char kTinyTeesBcDescEs[76] = 
    "Se re\372nen y celebran un \015ritual para preservar l"
    "a \015fuerza de Ribbetopia.\000\000\000\000";

char kChompBcNameEs[11] = 
    "#27  Chomp\000";

char lbl_80153233[1] = 
    "\000";

char kChompBcTaglineEs[44] = 
    "No tengas miedo. \241Ven que te coma un poco!\000\000";

char kChompBcDescEs[80] = 
    "Toca sus labios y te comer\341 \015de un trago. Pero e"
    "n el fondo \015es un sentimental.\000\000";

char kBlackHoleBcNameEs[19] = 
    "#28  Agujero negro\000";

char lbl_801532C3[1] = 
    "\000";

char kBlackHoleBcTaglineEs[32] = 
    "Si te acercas, te absorber\341.\000\000\000\000";

char kBlackHoleBcDescEs[72] = 
    "Dos amigos que flotan juntos \015pueden ser absorbi"
    "dos si van \015muy juntos.\000";

char kWoollyBcNameEs[12] = 
    "#29  Woolly\000";

char kWoollyBcTaglineEs[20] = 
    "\241PRRRAAAAHHHHHH!\000\000\000\000";

char kWoollyBcDescEs[88] = 
    "Dropsie le devolvi\363 la vida a \015esta criatura mil"
    "enaria y cuida \015de \351l en Ribbetopia.\000\000\000\000";

char kSlimiesBcNameEs[13] = 
    "#30  Slimies\000";

char lbl_801533B1[3] = 
    "\000\000\000";

char kSlimiesBcTaglineEs[40] = 
    "Te ser\341 de utilidad, tumbado o de pie.\000\000";

char kSlimiesBcDescEs[92] = 
    "Un chicle de laboratorio que \015canta y baila. Se "
    "escap\363 porque \015no quiere que le mastiquen.\000\000";

char kDropsieBcNameEs[13] = 
    "#31  Dropsie\000";

char lbl_80153445[3] = 
    "\000\000\000";

char kDropsieBcTaglineEs[52] = 
    "\277Has subido a la cima de la monta\361a de Frosticle"
    "\?\000\000\000";

char kDropsieBcDescEs[92] = 
    "Criatura s\372per inteligente que \015quiere convertir"
    " Ribbetopia en \015un para\355so de dinosaurios.\000\000";

char kBubbleGhostBcNameEs[22] = 
    "#32  Fantasma burbuja\000";

char lbl_801534EE[2] = 
    "\000\000";

char kBubbleGhostBcTaglineEs[38] = 
    "Uso burbujas de cebo y... Je, je, je.\000";

char lbl_80153516[2] = 
    "\000\000";

char kBubbleGhostBcDescEs[84] = 
    "Una leyenda dice que son \015espectros o soldados d"
    "el \015viejo y rico reino de Lavatron.\000";

char kSmushyBcNameEs[12] = 
    "#33  Smushy\000";

char kSmushyBcTaglineEs[51] = 
    "Las ranas se alegran cuando se hinchan con su ga"
    "s.\000";

char lbl_801535AB[1] = 
    "\000";

char kSmushyBcDescEs[76] = 
    "Champi\361\363n gigante de un ojo.\015Fue creado en Lavat"
    "ron con fines \015medicinales.\000";

char kUFOBcNameEs[10] = 
    "#34  OVNI\000";

char lbl_80153602[2] = 
    "\000\000";

char kUFOBcTaglineEs[52] = 
    "Misterioso objeto brillante que vuela. \241No toque"
    "s!\000\000";

char kUFOBcDescEs[96] = 
    "El Ovni hiperveloz de Kosmo. \015Est\341 hecho de s\372pe"
    "r metal, pero \015explotar\341 si una rana lo toca.\000\000\000";

char kBubbleTowerBcNameEs[19] = 
    "#35  Torre burbuja\000";

char lbl_801536AB[1] = 
    "\000";

char kBubbleTowerBcTaglineEs[44] = 
    "Un carrusel hecho de burbujas. \277Te subes\?\000\000\000";

char kBubbleTowerBcDescEs[84] = 
    "Podr\355a ser un radar gigante que \015vigila el unive"
    "rso y protege \015al planeta Techtron.\000";

char kCloudBcNameEs[10] = 
    "#36  Nube\000";

char lbl_80153736[2] = 
    "\000\000";

char kCloudBcTaglineEs[44] = 
    "Anda por ah\355 flotando. \277Es bueno o malo\?\000\000\000\000";

char kCloudBcDescEs[95] = 
    "No es una nube de verdad; es \015un alien al que le"
    " encanta ver \015torneos de Frolf desde el cielo.\000";

char lbl_801537C3[1] = 
    "\000";

char kFrozoBcNameEs[11] = 
    "#37  Frozo\000";

char lbl_801537CF[1] = 
    "\000";

char kFrozoBcTaglineEs[50] = 
    "Hace temblar la tierra con un solo golpe de maza"
    ".\000";

char lbl_80153802[2] = 
    "\000\000";

char kFrozoBcDescEs[94] = 
    "Gigante del Planeta Frosticle. \015A Dropsies no le"
    " gusta porque \015ataca su colonia sin descanso.\000";

char lbl_80153862[2] = 
    "\000\000";

char kFlyingWhaleBcNameEs[13] = 
    "#38  Ballena\000";

char lbl_80153871[3] = 
    "\000\000\000";

char kFlyingWhaleBcTaglineEs[56] = 
    "2 tipos de iconos de ballena. \277Cu\341ntas ballenas "
    "hay\?\000\000\000\000";

char kFlyingWhaleBcDescEs[88] = 
    "Le encontrar\341s cerca de una \015catarata. Cuenta co"
    "n \351l si \015tienes que viajar por aire.\000\000\000\000";

char kBombBcNameEs[11] = 
    "#39  Bomba\000";

char lbl_8015390F[1] = 
    "\000";

char kBombBcTaglineEs[29] = 
    "Se hincha, y luego revienta.\000";

char lbl_8015392D[3] = 
    "\000\000\000";

char kBombBcDescEs[84] = 
    "Bomba y robot, todo en uno. \015Despu\351s de explotar"
    ", sus \015piezas se juntan de nuevo.\000\000\000";

char kClodBcNameEs[12] = 
    "#40  Bo\361iga\000";

char kClodBcTaglineEs[40] = 
    "\241Cuidado con las cuevas! Te aplastar\341n.\000";

char kClodBcDescEs[92] = 
    "Da un poco de miedo, pero en \015realidad es tonto."
    " Habla sin \015parar, como un actor c\363mico.\000\000\000\000";

char kSluggyBcNameEs[12] = 
    "#41  Sluggy\000";

char kSluggyBcTaglineEs[44] = 
    "Practica t\372 solo para mejorar en el Frolf.\000\000";

char kSluggyBcDescEs[80] = 
    "Un \341rbitro de Frolf un poco \015rarito. Aunque no t"
    "e lo creas \015tiene tres hijos.\000\000\000";

char kKingBcNameEs[9] = 
    "#42  Rey\000";

char lbl_80153AA5[3] = 
    "\000\000\000";

char kKingBcTaglineEs[44] = 
    "\277Quieres guardar la historia de tu vida\?\000\000\000\000";

char kKingBcDescEs[88] = 
    "El Rey del planeta Hippitron. \015Ser\341 muy digno, p"
    "ero se pasa \015todo el d\355a quej\341ndose.\000\000\000\000";

char kChamberlainsBcNameEs[17] = 
    "#43  Chambelanes\000";

char lbl_80153B3D[3] = 
    "\000\000\000";

char kChamberlainsBcTaglineEs[50] = 
    "Recuerda que a veces perder es la mejor victoria"
    ".\000";

char lbl_80153B72[2] = 
    "\000\000";

char kChamberlainsBcDescEs[76] = 
    "Los asistentes del Rey \015Hippity-Hop. Un trabajo "
    "\015duro, y encima mal pagado.\000";

char kCaptainOinkaBcNameEs[20] = 
    "#44  Capit\341n Oinka\000\000";

char kCaptainOinkaBcTaglineEs[48] = 
    "Qu\351date en el torneo y ser\341s un gran Frolfista.\000";

char kCaptainOinkaBcDescEs[69] = 
    "El implacable Rey de \015Oinka-Tron. Colecciona \015tr"
    "ucos de videojuegos.\000";

char lbl_80153C49[3] = 
    "\000\000\000";

char kSnorkBcNameEs[11] = 
    "#45  Snork\000";

char lbl_80153C57[1] = 
    "\000";

char kSnorkBcTaglineEs[32] = 
    "\241Sigue jugando y sigue ganando!\000";

char kSnorkBcDescEs[88] = 
    "No le gusta jugar pero tiene \015que hacerlo para c"
    "onseguirle \015trucos al Capit\341n Oinka. \000\000\000";

char kSkitter2BcNameEs[13] = 
    "#46  Skitter\000";

char lbl_80153CDD[3] = 
    "\000\000\000";

char kSkitter2BcTaglineEs[52] = 
    "Elegir la rana adecuada es fundamental en el Fro"
    "lf.\000";

char kSkitter2BcDescEs[76] = 
    "Parte de un kit barato de \015Frolf que se compr\363 e"
    "l avaro \015Rey Hippity-Hop.\000\000\000";

char kBlasterIIBcNameEs[16] = 
    "#47  Blaster II\000";

char kBlasterIIBcTaglineEs[40] = 
    "Vuela a otros planetas y practica solo.\000";

char kBlasterIIBcDescEs[80] = 
    "La nave espacial de Scooter. \015Va con az\372car y ag"
    "ua, y \015es m\341s veloz que la luz.\000";

char kVendOMaticBcNameEs[18] = 
    "#48  Vend-o-matic\000";

char lbl_80153DFA[2] = 
    "\000\000";

char kVendOMaticBcTaglineEs[42] = 
    "Siempre haciendo buenos negocios contigo.\000";

char lbl_80153E26[2] = 
    "\000\000";

char kVendOMaticBcDescEs[96] = 
    "Sus objetos hechos de cebo y \015medicinas. El cebo"
    " est\341 hecho de \015moscas muertas. Qu\351 asco, \277no\?\000\000";

char kFUVBcNameEs[9] = 
    "#49  FUV\000";

char lbl_80153E91[3] = 
    "\000\000\000";

char kFUVBcTaglineEs[56] = 
    "Si te aburres puedes jugar con una m\341quina de ch"
    "icles.\000\000";

char kFUVBcDescEs[92] = 
    "Lleva a los frolfistas a los \015cursos, pero nadie"
    " lo usa. \015\277Ser\341 que el gu\355a es muy raro\?\000\000\000\000";

char kTheFrolfCupBcNameEs[19] = 
    "#50  La copa Frolf\000";

char lbl_80153F3B[1] = 
    "\000";

char kTheFrolfCupBcTaglineEs[44] = 
    "S\372per-Ribbinite no es lo \372nico que ganas.\000\000\000";

char kTheFrolfCupBcDescEs[88] = 
    "Un trofeo hecho de Ribbinite, \015de 100 millones d"
    "e Ribbits. \015Sluggy le ha sacado brillo.\000";

char kScooterBcNameFr[12] = 
    "#1  Scooter\000";

char kScooterBcTaglineFr[44] = 
    "Sauve la plan\350te Hippitron in extremis !\000\000\000\000";

char kScooterBcDescFr[84] = 
    "Je suis le petit charpentier \015de la plan\350te Hipp"
    "itron, et \015JE SUIS Ribbit King !\000\000\000\000";

char kPicwickBcNameFr[12] = 
    "#2  Picwick\000";

char kPicwickBcTaglineFr[44] = 
    "On sera toujours sympas. Je suis avec toi !\000";

char kPicwickBcDescFr[92] = 
    "Je suis l'entra\356neur de Scooter. \015Hippity-Hop co"
    "mpte sur moi \015pour prendre soin de Scooter.\000";

char kPanPan1BcNameFr[12] = 
    "#3  Pan-Pan\000";

char kPanPan1BcTaglineFr[49] = 
    "Ah ! Si tu crois que tu peux me battre, essaie !"
    "\000";

char lbl_8015411D[3] = 
    "\000\000\000";

char kPanPan1BcDescFr[92] = 
    "Je viens de la plan\350te Pow-Pow. \015Je volette comm"
    "e un papillon et \015pique comme une abeille !\000";

char kPanPan2BcNameFr[12] = 
    "#4  Pan-Pan\000";

char kPanPan2BcTaglineFr[56] = 
    "Ki-yah ! J'ai gagn\351 ! Je suis plus fort maintena"
    "nt !\000\000\000\000";

char kPanPan2BcDescFr[97] = 
    "Je suis un mutant avec plein de \015pouvoirs. Non, "
    "je rigole, j'ai \015mis une combinaison spatiale..."
    "\000";

char lbl_80154221[3] = 
    "\000\000\000";

char kPrincessTippi1BcNameFr[20] = 
    "#5  Princesse Tippi\000";

char kPrincessTippi1BcTaglineFr[52] = 
    "Tu penses pouvoir battre une \351tourdie comme moi "
    "\?\000\000\000";

char kPrincessTippi1BcDescFr[76] = 
    "Mon vrai nom est Anastasia, \015princesse de la pla"
    "n\350te Tippi \015Ongledorteil.\000\000\000";

char kPrincessTippi2BcNameFr[20] = 
    "#6  Princesse Tippi\000";

char kPrincessTippi2BcTaglineFr[48] = 
    "Regarde le Super coup \"Miss \351tourdie\" ! Oh...\000\000\000";

char kPrincessTippi2BcDescFr[68] = 
    "Elle porte un chapeau \015poisson sur la t\352te. \015C'e"
    "st son alter ego.\000\000\000";

char kKosmo1BcNameFr[10] = 
    "#7  Kosmo\000";

char lbl_8015434A[2] = 
    "\000\000";

char kKosmo1BcTaglineFr[52] = 
    "J'adore les pistolets laser ! Ziiip ! Prends \347a "
    "!\000\000\000";

char kKosmo1BcDescFr[92] = 
    "Il vient de la galaxie de la \015zone 21. Il tire t"
    "oujours son \015pistolet pour se pr\351senter.\000\000\000\000";

char kKosmo2BcNameFr[10] = 
    "#8  Kosmo\000";

char lbl_801543E6[2] = 
    "\000\000";

char kKosmo2BcTaglineFr[56] = 
    "Je suis cool avec mon banjo et ma chemise \340 fleu"
    "rs !\000\000\000\000";

char kKosmo2BcDescFr[68] = 
    "Kosmo suit la mode de tr\350s \015pr\350s depuis qu'il ch"
    "erche \015une fianc\351e.\000";

char kSirWaddlelot1BcNameFr[23] = 
    "#9  Chevalier Dandelot\000";

char lbl_8015447B[1] = 
    "\000";

char kSirWaddlelot1BcTaglineFr[56] = 
    "Je suis un robot m\351canique, \015j'adore la gymnasti"
    "que.\000\000\000\000";

char kSirWaddlelot1BcDescFr[72] = 
    "Dropsie a invent\351 ce maillet \015tournant expr\350s po"
    "ur Chevalier \015Dandelot.\000";

char kSirWaddlelot2BcNameFr[24] = 
    "#10  Chevalier Dandelot\000";

char kSirWaddlelot2BcTaglineFr[52] = 
    "Remonte doucement mon ressort, il risque de cass"
    "er.\000";

char kSirWaddlelot2BcDescFr[89] = 
    "C'est un pingouin, mais il \015va rouiller s'il nag"
    "e. Il peut \015utiliser un maillet-poisson.\000";

char lbl_801545A1[3] = 
    "\000\000\000";

char kSparkyWhoosh1BcNameFr[21] = 
    "#11  Sparky & Whoosh\000";

char lbl_801545B9[3] = 
    "\000\000\000";

char kSparkyWhoosh1BcTaglineFr[53] = 
    "Les jeux sont notre vie ! Mais on n'est pas en v"
    "ie !\000";

char lbl_801545F1[3] = 
    "\000\000\000";

char kSparkyWhoosh1BcDescFr[72] = 
    "Ce sont des fans de jeux \015vid\351o qui viennent d'u"
    "n \015monde souterrain.\000\000\000\000";

char kSparkyWhoosh2BcNameFr[21] = 
    "#12  Sparky & Whoosh\000";

char lbl_80154651[3] = 
    "\000\000\000";

char kSparkyWhoosh2BcTaglineFr[56] = 
    "Sans jeux, on meurt, mais on n'est m\352me pas en v"
    "ie !\000\000\000\000";

char kSparkyWhoosh2BcDescFr[96] = 
    "C'est dur de jouer au Grolf et \015aux jeux vid\351o e"
    "n m\352me temps. \015J'ai envie de jouer au Grolf !\000\000\000";

char kLunk1BcNameFr[10] = 
    "#13  Lunk\000";

char lbl_801546F6[2] = 
    "\000\000";

char kLunk1BcTaglineFr[53] = 
    "Moi aime faire surprise. Rrarr ! Moi t'ai eu, he"
    "in \?\000";

char lbl_8015472D[3] = 
    "\000\000\000";

char kLunk1BcDescFr[84] = 
    "Il arrive direct de la plan\350te \015Rock'n'Roll. Il "
    "est fort, mais \015aussi tr\350s gentil !\000";

char kLunk2BcNameFr[10] = 
    "#14  Lunk\000";

char lbl_8015478E[2] = 
    "\000\000";

char kLunk2BcTaglineFr[52] = 
    "Moi met des d\351guisements pour faire surprise \340 t"
    "oi.\000";

char kLunk2BcDescFr[75] = 
    "Il a l'air d'un gros dur mais \015comme passe-temps"
    ", il \015tricote des animaux.\000";

char lbl_8015480F[1] = 
    "\000";

char kPappyBcNameFr[10] = 
    "#15  Papy\000";

char lbl_8015481A[2] = 
    "\000\000";

char kPappyBcTaglineFr[52] = 
    "M\352me 10 fois plus gros, je suis toujours minuscu"
    "le.\000";

char kPappyBcDescFr[92] = 
    "C'est une graine de la plante \015Yaka-Yaka de Ribb"
    "etopia. \015Il est loufoque, mais g\351n\351reux.\000\000\000\000";

char kPepePappyPapooBcNameFr[24] = 
    "#16  P\351p\351, Papy & Papou\000";

char kPepePappyPapooBcTaglineFr[49] = 
    "Quand tu auras les 3 couleurs, on sera balaises."
    "\000";

char lbl_801548F5[3] = 
    "\000\000\000";

char kPepePappyPapooBcDescFr[92] = 
    "3 graines du m\352me fruit. Papou \015est celle du mil"
    "ieu, et la bleue, \015P\351p\351, est la plus jeune.\000";

char kGumbahGooBcNameFr[16] = 
    "#17  Gumbah-Goo\000";

char kGumbahGooBcTaglineFr[56] = 
    "C'est moi le Ribbit King, mon identit\351 est secr\350"
    "te !\000\000\000\000";

char kGumbahGooBcDescFr[84] = 
    "Est-ce qu'il est bon au Grolf \015parce qu'il distr"
    "ibue plein \015d'objets diff\351rents \?\000\000\000";

char kBubbleBcNameFr[11] = 
    "#18  Bulle\000";

char lbl_801549FB[1] = 
    "\000";

char kBubbleBcTaglineFr[42] = 
    "Il faut trouver la bulle la plus grosse !\000";

char lbl_80154A26[2] = 
    "\000\000";

char kBubbleBcDescFr[96] = 
    "Quand il pleut sur la plan\350te \015Savon, ces myst\351r"
    "ieuses bulles \015naissent l'une apr\350s l'autre.\000\000\000\000";

char kFlyBcNameFr[12] = 
    "#19  Mouche\000";

char kFlyBcTaglineFr[52] = 
    "Les grenouilles les adorent. Donnes-en leur plei"
    "n !\000";

char kFlyBcDescFr[96] = 
    "Les Mouches or et poison sont \015diff\351rentes. Pr\350s"
    " des mottes, \015elles valent beaucoup de points.\000\000";

char kSpiderWebBcNameFr[24] = 
    "#20  Araign\351e et toile\000\000";

char kSpiderWebBcTaglineFr[49] = 
    "Pour les grenouilles, c'est comme un trampoline."
    "\000";

char lbl_80154B71[3] = 
    "\000\000\000";

char kSpiderWebBcDescFr[76] = 
    "C'est une araign\351e \015extraterrestre ! Elle adore "
    "\015attraper les grenouilles.\000\000";

char kSnakeBcNameFr[13] = 
    "#21  Serpent\000";

char lbl_80154BCD[3] = 
    "\000\000\000";

char kSnakeBcTaglineFr[56] = 
    "M\352me s'il te mord, secoue le stick C pour t'enfu"
    "ir !\000\000\000\000";

char kSnakeBcDescFr[80] = 
    "C'est un serpent extraterrestre \015qui a un gros a"
    "pp\351tit pour les \015grenouilles.\000\000\000";

char kDinoBirdBcNameFr[17] = 
    "#22  Dino-oiseau\000";

char lbl_80154C69[3] = 
    "\000\000\000";

char kDinoBirdBcTaglineFr[56] = 
    "L'\?uf est un point de rep\350re en grimpant la coll"
    "ine.\000\000\000\000";

char kDinoBirdBcDescFr[72] = 
    "C'est un dinosaure que \015Dropsie a ramen\351 \340 la vi"
    "e \015gr\342ce \340 sa science.\000\000";

char kFrogLauncherBcNameFr[23] = 
    "#23  Lance-grenouilles\000";

char lbl_80154D03[1] = 
    "\000";

char kFrogLauncherBcTaglineFr[27] = 
    "Chargez ! Lancez ! Volez !\000";

char lbl_80154D1F[1] = 
    "\000";

char kFrogLauncherBcDescFr[92] = 
    "C'est un robot de nettoyage sur \015la plan\350te Tech"
    "tron. Il rejette \015les d\351chets par derri\350re.\000";

char kSalamanderBcNameFr[16] = 
    "#24  Salamandre\000";

char kSalamanderBcTaglineFr[41] = 
    "Je surgis hors de l'eau et je te mords !\000";

char lbl_80154DB5[3] = 
    "\000\000\000";

char kSalamanderBcDescFr[91] = 
    "Elle vit sur Ribbetopia. Elle \015attrape les greno"
    "uilles mais les \015recrache. C'est pas bon !\000";

char lbl_80154E13[1] = 
    "\000";

char kBlizzardMonsterBcNameFr[22] = 
    "#25  Monstre du froid\000";

char lbl_80154E2A[2] = 
    "\000\000";

char kBlizzardMonsterBcTaglineFr[53] = 
    "J'aime faire tourner les grenouilles et les lanc"
    "er !\000";

char lbl_80154E61[3] = 
    "\000\000\000";

char kBlizzardMonsterBcDescFr[96] = 
    "Cr\351atures sorties d'une tornade. \015Elles doivent "
    "\352tre instruites, \015parce qu'elles adorent lire !\000";

char kTinyTeesBcNameFr[17] = 
    "#26  Petits tees\000";

char lbl_80154ED5[3] = 
    "\000\000\000";

char kTinyTeesBcTaglineFr[52] = 
    "Des cr\351atures incroyables de la plan\350te Ribbetop"
    "ia.\000";

char kTinyTeesBcDescFr[84] = 
    "Ils organisent un rituel sp\351cial \015pour donner de"
    " la force \340 \015la plan\350te Ribbetopia.\000";

char kChompBcNameFr[11] = 
    "#27  Chomp\000";

char lbl_80154F6B[1] = 
    "\000";

char kChompBcTaglineFr[43] = 
    "N'aie pas peur, allez, laisse-toi manger !\000";

char lbl_80154F97[1] = 
    "\000";

char kChompBcDescFr[96] = 
    "Touche ses l\350vres, et il te \015d\351vorera en une bou"
    "ch\351e. C'est \015quand m\352me un grand romantique.\000\000\000\000";

char kBlackHoleBcNameFr[15] = 
    "#28  Trou noir\000";

char lbl_80155007[1] = 
    "\000";

char kBlackHoleBcTaglineFr[36] = 
    "Il t'aspirera si tu t'en approches.\000";

char kBlackHoleBcDescFr[44] = 
    "Attention \340 ne pas \015trop s'en approcher !\000\000\000";

char kWoollyBcNameFr[12] = 
    "#29  Woolly\000";

char kWoollyBcTaglineFr[16] = 
    "PRRRAAAAHHHHHH!\000";

char kWoollyBcDescFr[80] = 
    "Dropsie a invent\351 cette cr\351ature \015et s'en occupe"
    " sur la plan\350te \015Ribbetopia.\000\000\000\000";

char kSlimiesBcNameFr[12] = 
    "#30  Gluant\000";

char kSlimiesBcTaglineFr[32] = 
    "Il t'aidera, couch\351 ou debout.\000\000";

char kSlimiesBcDescFr[96] = 
    "Du chewing-gum chantant fabriqu\351 \015en laboratoire"
    ". Il s'est enfui \015pour ne pas se faire m\342cher.\000\000";

char kDropsieBcNameFr[13] = 
    "#31  Dropsie\000";

char lbl_8015515D[3] = 
    "\000\000\000";

char kDropsieBcTaglineFr[52] = 
    "Tu as \351t\351 au sommet de la montagne de Frosticle "
    "\?\000\000\000";

char kDropsieBcDescFr[84] = 
    "Une cr\351ature g\351niale qui \015essaie de faire de Rib"
    "betopia \015le paradis des dinosaures.\000";

char kBubbleGhostBcNameFr[20] = 
    "#32  Fant\364me bulle\000\000";

char kBubbleGhostBcTaglineFr[52] = 
    "J'utiliserai les bulles comme app\342t et...h\351 h\351 h"
    "\351 !\000";

char kBubbleGhostBcDescFr[88] = 
    "La l\351gende veut qu'ils soient \015des fant\364mes du v"
    "ieux et \015puissant Royaume de Lavatron.\000\000";

char kSmushyBcNameFr[12] = 
    "#33  Smushy\000";

char kSmushyBcTaglineFr[53] = 
    "Les grenouilles aiment se faire gonfler par son "
    "gaz.\000";

char lbl_801552C9[3] = 
    "\000\000\000";

char kSmushyBcDescFr[80] = 
    "Champignon cyclope g\351ant, \015cultiv\351 sur Lavatron "
    "pour \015ses vertus m\351dicinales.\000\000\000";

char kUFOBcNameFr[10] = 
    "#34  OVNI\000";

char lbl_80155326[2] = 
    "\000\000";

char kUFOBcTaglineFr[48] = 
    "Un objet volant myst\351rieux. A ne pas toucher !\000\000";

char kUFOBcDescFr[88] = 
    "Le super OVNI de Kosmo, tout en \015m\351tal, mais si "
    "une grenouille \015le touche, il explose.\000\000";

char kBubbleTowerBcNameFr[20] = 
    "#35  Tour de bulles\000";

char kBubbleTowerBcTaglineFr[48] = 
    "Un man\350ge de bulles. Tu veux faire un tour \?\000\000\000\000";

char kBubbleTowerBcDescFr[72] = 
    "Peut-\352tre un radar g\351ant \015qui observe l'univers "
    "et \015prot\350ge Techtron.\000\000\000";

char kCloudBcNameFr[11] = 
    "#36  Nuage\000";

char lbl_80155447[1] = 
    "\000";

char kCloudBcTaglineFr[52] = 
    "Il flotte et se met sur ton chemin. Ami ou ennem"
    "i \?\000";

char kCloudBcDescFr[94] = 
    "Ce n'est pas un nuage, c'est un \015extraterrestre "
    "qui adore le \015Grolf. Il le regarde d'en haut.\000";

char lbl_801554DA[2] = 
    "\000\000";

char kFrozoBcNameFr[11] = 
    "#37  Frozo\000";

char lbl_801554E7[1] = 
    "\000";

char kFrozoBcTaglineFr[46] = 
    "Un swing de son club fait trembler la terre !\000";

char lbl_80155516[2] = 
    "\000\000";

char kFrozoBcDescFr[79] = 
    "Les Dropsies ne l'aiment pas \015parce qu'il attaqu"
    "e tout le \015temps leur colonie.\000";

char lbl_80155567[1] = 
    "\000";

char kFlyingWhaleBcNameFr[21] = 
    "#38  Baleine volante\000";

char lbl_8015557D[3] = 
    "\000\000\000";

char kFlyingWhaleBcTaglineFr[49] = 
    "2 types d'icones de baleine ! Combien au total \?"
    "\000";

char lbl_801555B1[3] = 
    "\000\000\000";

char kFlyingWhaleBcDescFr[92] = 
    "Tu la trouveras pr\350s d'une \015grande chute d'eau. "
    "Compte sur \015elle pour les voyages a\351riens.\000\000";

char kBombBcNameFr[11] = 
    "#39  Bombe\000";

char lbl_8015561B[1] = 
    "\000";

char kBombBcTaglineFr[42] = 
    "D'abord elle fume, ensuite elle explose !\000";

char lbl_80155646[2] = 
    "\000\000";

char kBombBcDescFr[84] = 
    "Pas seulement une bombe, \015c'est aussi un robot. "
    "Il se \015reconstitue apr\350s explosion.\000";

char kClodBcNameFr[12] = 
    "#40  Boulet\000";

char kClodBcTaglineFr[48] = 
    "Attention aux trous ! Tu vas te faire \351craser !\000";

char kClodBcDescFr[76] = 
    "Ca fait peur, mais en fait c'est \015idiot et \347a pa"
    "sse son temps \015\340 papoter.\000\000\000";

char kSluggyBcNameFr[12] = 
    "#41  Sluggy\000";

char kSluggyBcTaglineFr[48] = 
    "Entra\356ne-toi seul pour t'am\351liorer au Grolf !\000\000\000";

char kSluggyBcDescFr[84] = 
    "Un arbitre et guide de Grolf \015tr\350s curieux. Croi"
    "s-le ou non, \015il a trois enfants !\000\000";

char kKingBcNameFr[9] = 
    "#42  Roi\000";

char lbl_801557BD[3] = 
    "\000\000\000";

char kKingBcTaglineFr[32] = 
    "Veux-tu perp\351tuer ta lign\351e \?\000\000\000";

char kKingBcDescFr[93] = 
    "Le roi de Ribbitron. Il a l'air \015majestueux, mai"
    "s il est toujours \015en train de pleurnicher !\000";

char lbl_8015583D[3] = 
    "\000\000\000";

char kChamberlainsBcNameFr[18] = 
    "#43  Chamberlains\000";

char lbl_80155852[2] = 
    "\000\000";

char kChamberlainsBcTaglineFr[48] = 
    "Perdre est parfois le meilleur moyen de gagner.\000";

char kChamberlainsBcDescFr[96] = 
    "Les assistants d'Hippity-Hop \0151er. Cela veut dir"
    "e beaucoup de \015travail et tr\350s peu d'argent !\000\000\000";

char kCaptainOinkaBcNameFr[21] = 
    "#44  Capitaine Oinka\000";

char lbl_801558F9[3] = 
    "\000\000\000";

char kCaptainOinkaBcTaglineFr[51] = 
    "Participe au tournoi pour devenir un as du Grolf"
    " !\000";

char lbl_8015592F[1] = 
    "\000";

char kCaptainOinkaBcDescFr[96] = 
    "Le s\351v\350re roi de la plan\350te \015Oinka-Tron. Il coll"
    "ectionne les \015trucs et astuces des jeux vid\351o.\000\000";

char kSnorkBcNameFr[11] = 
    "#45  Snork\000";

char lbl_8015599B[1] = 
    "\000";

char kSnorkBcTaglineFr[50] = 
    "Joue le plus possible et gagne le plus possible "
    "!\000";

char lbl_801559CE[2] = 
    "\000\000";

char kSnorkBcDescFr[96] = 
    "Il est nul aux jeux vid\351o, mais \015doit y jouer to"
    "us les jours pour \015aider le Capitaine Oinka.\000\000\000\000";

char kSkitter2BcNameFr[13] = 
    "#46  Skitter\000";

char lbl_80155A3D[3] = 
    "\000\000\000";

char kSkitter2BcTaglineFr[52] = 
    "Le choix de la bonne grenouille est d\351terminant."
    "\000\000\000\000";

char kSkitter2BcDescFr[84] = 
    "Il \351tait dans le kit de Grolf \340 \01520 centimes ach"
    "et\351 par \015Hippity-Hop 1er, le Radin.\000";

char kBlasterIIBcNameFr[16] = 
    "#47  Blaster II\000";

char kBlasterIIBcTaglineFr[56] = 
    "Allons sur diverses plan\350tes et entra\356nons-nous "
    "seuls.\000\000";

char kBlasterIIBcDescFr[100] = 
    "Le vaisseau spatial de Scooter. \015Vole \340 2 fois l"
    "a vitesse de la \015lumi\350re, marche \340 l'eau sucr\351e."
    "\000\000\000\000";

char kVendOMaticBcNameFr[19] = 
    "#48  Distrimatique\000";

char lbl_80155B87[1] = 
    "\000";

char kVendOMaticBcTaglineFr[52] = 
    "Toujours un plaisir de faire des affaires avec t"
    "oi.\000";

char kVendOMaticBcDescFr[88] = 
    "Il vend des app\342ts et des \015m\351dicaments. Les app\342"
    "ts sont en \015mouches-de-terre. Berk !\000\000\000\000";

char kFUVBcNameFr[15] = 
    "#49  Grolfette\000";

char lbl_80155C23[1] = 
    "\000";

char kFUVBcTaglineFr[52] = 
    "Joue avec une machine \340 bonbons si tu en as marr"
    "e.\000\000";

char kFUVBcDescFr[84] = 
    "Elle emm\350ne les joueurs de Grolf \015sur les parcou"
    "rs, mais personne \015ne s'en sert.\000\000\000\000";

char kTheFrolfCupBcNameFr[20] = 
    "#50  La coupe Grolf\000";

char kTheFrolfCupBcTaglineFr[47] = 
    "Tu n'y gagneras pas que de la Super-Ribbinite.\000";

char lbl_80155CEF[1] = 
    "\000";

char kTheFrolfCupBcDescFr[72] = 
    "Un troph\351e plaqu\351 Ribbinite, \015d'une valeur de 10"
    "0 millions \015de Ribbits.\000";

char kFrogFuelItemDescIt[44] = 
    "Cura le rane e \015le fa volare \015pi\371 \012lontano.\000";

char kPowerFuelItemNameIt[13] = 
    "Super-ranite\000";

char lbl_80155D71[3] = 
    "\000\000\000";

char kPowerFuelItemDescIt[42] = 
    "Raddoppia \015l'energia data \015dalla \012Ranite.\000";

char lbl_80155D9E[2] = 
    "\000\000";

char kBetaRibbotinItemNameIt[16] = 
    "Beta-batrachina\000";

char kBetaRibbotinItemDescIt[44] = 
    "Normalizza \015l'energia delle \015rane \012stanche.\000";

char kJumpPumpItemNameIt[15] = 
    "Pompa da salto\000";

char lbl_80155DEB[1] = 
    "\000";

char kJumpPumpItemDescIt[52] = 
    "Fa volare le \015rane pi\371 lontano \015ma le \012affatica."
    "\000\000\000\000";

char kWingItemDescIt[40] = 
    "Permette tiri \015pi\371 curvi del \015normale.\000\000";

char kFlyDarItemNameIt[16] = 
    "Acchiappamosche\000";

char kFlyDarItemDescIt[50] = 
    "Permette alle \015rane di prendere \015mosche \012lontane"
    ".\000";

char lbl_80155E8A[2] = 
    "\000\000";

char kFrogGuardItemNameIt[10] = 
    "Para-rane\000";

char lbl_80155E96[2] = 
    "\000\000";

char kFrogGuardItemDescIt[30] = 
    "Protegge le \015rane dagli urti.\000";

char lbl_80155EB6[2] = 
    "\000\000";

char kSloMoMakerItemNameIt[13] = 
    "Rallentatore\000";

char lbl_80155EC5[3] = 
    "\000\000\000";

char kSloMoMakerItemDescIt[33] = 
    "Rallenta \015l'indicatore \015di tiro.\000";

char lbl_80155EE9[3] = 
    "\000\000\000";

char kSuperSpringItemNameIt[12] = 
    "Super-molla\000";

char kSuperSpringItemDescIt[35] = 
    "Migliora il \015rimbalzo delle \015rane.\000";

char lbl_80155F1B[1] = 
    "\000";

char kInstaIceItemNameIt[16] = 
    "Ghiaccio sprint\000";

char kInstaIceItemDescIt[44] = 
    "Permette alle \015rane di nuotare \015nella lava.\000";

char kFlyByeItemNameIt[10] = 
    "Moscaddio\000";

char lbl_80155F62[2] = 
    "\000\000";

char kFlyByeItemDescIt[46] = 
    "Impedisce alle \015rane di mangiare \015le \012mosche.\000";

char lbl_80155F92[2] = 
    "\000\000";

char kFrocketItemNameIt[12] = 
    "Ranamissile\000";

char kScubaFrogItemNameIt[9] = 
    "Rana sub\000";

char lbl_80155FA9[3] = 
    "\000\000\000";

char kScubaFrogItemDescIt[49] = 
    "Permette alle \015rane di nuotare \015in \012fiumi/laghi."
    "\000";

char lbl_80155FDD[3] = 
    "\000\000\000";

char kDeBouncerItemNameIt[13] = 
    "Antirimbalzo\000";

char lbl_80155FED[3] = 
    "\000\000\000";

char kDeBouncerItemDescIt[33] = 
    "Smorza il \015rimbalzo delle \015rane.\000";

char lbl_80156011[3] = 
    "\000\000\000";

char kPowerStarItemNameIt[13] = 
    "Potenziatore\000";

char lbl_80156021[3] = 
    "\000\000\000";

char kPowerStarItemDescIt[28] = 
    "Rende le rane \015invincibili.\000";

char kRockItemDescIt[51] = 
    "Appesantisce le \015rane in modo che \015non \012scivolin"
    "o.\000";

char lbl_80156073[1] = 
    "\000";

char kLuckyPlaqueItemNameIt[13] = 
    "Portafortuna\000";

char lbl_80156081[3] = 
    "\000\000\000";

char kLuckyPlaqueItemDescIt[26] = 
    "Rende fortunate \015le rane.\000";

char lbl_8015609E[2] = 
    "\000\000";

char kBig10BangItemNameIt[14] = 
    "Decuplicatore\000";

char lbl_801560AE[2] = 
    "\000\000";

char kBig10BangItemDescIt[36] = 
    "Ingrandisce \01510 volte gli \015oggetti.\000";

char kSebastianItemNameIt[10] = 
    "Sebastian\000";

char lbl_801560DE[2] = 
    "\000\000";

char kSebastianItemDescIt[18] = 
    "Rana \015di Picwick.\000";

char lbl_801560F2[2] = 
    "\000\000";

char kSluggerItemDescIt[17] = 
    "Rana \015di Sluggy.\000";

char lbl_80156105[3] = 
    "\000\000\000";

char kFrogFuelItemNameDe[16] = 
    "Frosch-Treibst.\000";

char kFrogFuelItemDescDe[48] = 
    "Heilt Fr\366sche \015und l\344sst sie \015\012weiter fliegen.\000\000";

char kPowerFuelItemNameDe[17] = 
    "Power-Treibstoff\000";

char lbl_80156159[3] = 
    "\000\000\000";

char kPowerFuelItemDescDe[48] = 
    "Verdoppelt die \015Energie durch \015\012Frosch-Treibst.\000";

char kBetaRibbotinItemNameDe[14] = 
    "Beta-Ribbotin\000";

char lbl_8015619A[2] = 
    "\000\000";

char kBetaRibbotinItemDescDe[44] = 
    "Gibt m\374den \015Fr\366schen norm. \015\012Energie-Level.\000";

char kJumpPumpItemNameDe[12] = 
    "Springpumpe\000";

char kJumpPumpItemDescDe[48] = 
    "L\344sst Fr\366sche \015weiter fliegen, \015schw\344cht \012sie.\000\000";

char kWingItemDescDe[37] = 
    "Macht eine \015Kurve enger \015als normal.\000";

char lbl_80156229[3] = 
    "\000\000\000";

char kFlyDarItemDescDe[48] = 
    "Fr\366sche k\366nnen \015weit entfernte \015Fliegen \012essen.\000";

char kFrogGuardItemNameDe[13] = 
    "Frosch-Wache\000";

char lbl_80156269[3] = 
    "\000\000\000";

char kFrogGuardItemDescDe[36] = 
    "Sch\374tzt Fr\366sche \015vor dem \015Aufprall.\000";

char kSloMoMakerItemNameDe[16] = 
    "Zeitlupenmacher\000";

char kSloMoMakerItemDescDe[30] = 
    "Verlangsamt das \015Schlagmeter.\000";

char lbl_801562BE[2] = 
    "\000\000";

char kSuperSpringItemNameDe[12] = 
    "Super-Feder\000";

char kSuperSpringItemDescDe[52] = 
    "L\344sst den Frosch \015nach der Landung \015besser \012h\374pf"
    "en.\000";

char kInstaIceItemNameDe[10] = 
    "Insta-Eis\000";

char lbl_8015630A[2] = 
    "\000\000";

char kInstaIceItemDescDe[48] = 
    "Erlaubt es dem \015Frosch, in Lava \015zu \012schwimmen.\000";

char kFlyByeItemDescDe[44] = 
    "H\344lt Fr\366sche \015davon ab, \015Fliegen zu essen.\000\000";

char kFrocketItemDescDe[52] = 
    "L\344sst Fr\366sche \015weiter fliegen, \015macht sie \012m\374de."
    "\000\000\000\000";

char kScubaFrogItemNameDe[12] = 
    "Tauchfrosch\000";

char kScubaFrogItemDescDe[48] = 
    "Fr\366schen k\366nnen \015in Fl\374ssen und \015Seen \012tauchen.\000";

char kDeBouncerItemNameDe[11] = 
    "De-Bouncer\000";

char lbl_801563E3[1] = 
    "\000";

char kDeBouncerItemDescDe[48] = 
    "Der Frosch h\374pft \015nach der Landung \015\012weniger.\000\000\000";

char kPowerStarItemNameDe[11] = 
    "Power-Star\000";

char lbl_8015641F[1] = 
    "\000";

char kPowerStarItemDescDe[32] = 
    "Macht \015den Frosch \015unbesiegbar.\000";

char kRockItemDescDe[47] = 
    "Der Frosch wird \015schwerer und \015rutscht \012nicht.\000";

char lbl_8015646F[1] = 
    "\000";

char kLuckyPlaqueItemNameDe[12] = 
    "Gl\374ckstafel\000";

char kLuckyPlaqueItemDescDe[28] = 
    "Bringt dem \015Frosch Gl\374ck.\000\000\000";

char kBig10BangItemNameDe[12] = 
    "Big 10 Bang\000";

char kBig10BangItemDescDe[28] = 
    "Macht Gegenst. \01510x gr\366\337er.\000";

char kSebastianItemNameDe[10] = 
    "Sebastian\000";

char lbl_801564CA[2] = 
    "\000\000";

char kSebastianItemDescDe[16] = 
    "Picwicks Frosch\000";

char kSluggerItemDescDe[15] = 
    "Sluggys Frosch\000";

char lbl_801564EB[5] = 
    "\000\000\000\000\000";

char kFrogFuelItemNameEn[10] = 
    "Frog-Fuel\000";

char lbl_801564FA[2] = 
    "\000\000";

char kFrogFuelItemDescEn[43] = 
    "Heals frogs \015and makes \012them \015fly farther.\000";

char lbl_80156527[1] = 
    "\000";

char kPowerFuelItemNameEn[11] = 
    "Power-Fuel\000";

char lbl_80156533[1] = 
    "\000";

char kPowerFuelItemDescEn[48] = 
    "Doubles the \015energy frogs \012get \015from Frog-Fuel.\000";

/* CONFIRMED (2026-09-05, user): "Beta-Ribbotin" is a pun on "beta-
 * carotene" (a real vitamin associated with energy/vitality) - fits the
 * item's own effect below (restores tired frogs) and the same joke
 * pattern as this shop's other puns (Frog-Fuel, Jump-Pump), not leftover
 * dev/placeholder naming. */
char kBetaRibbotinItemNameEn[14] =
    "Beta-Ribbotin\000";

char lbl_80156572[2] =
    "\000\000";

char kBetaRibbotinItemDescEn[33] =
    "Returns tired \015frogs \012to normal.\000";

char lbl_80156595[3] = 
    "\000\000\000";

char kJumpPumpItemNameEn[10] = 
    "Jump-Pump\000";

char lbl_801565A2[2] = 
    "\000\000";

char kJumpPumpItemDescEn[53] = 
    "Makes frogs fly \015further \012but feel \015tired afterw"
    "ard.\000";

char lbl_801565D9[3] = 
    "\000\000\000";

char kWingItemDescEn[37] = 
    "Makes a curve \015tighter \012than \015usual.\000";

char lbl_80156601[3] = 
    "\000\000\000";

char kFlyDarItemDescEn[38] = 
    "Allows frogs \015to eat \015\012a faraway fly.\000";

char lbl_8015662A[2] = 
    "\000\000";

char kFrogGuardItemNameEn[11] = 
    "Frog-Guard\000";

char lbl_80156637[1] = 
    "\000";

char kFrogGuardItemDescEn[37] = 
    "Protects frogs \015from \012impact \015shock.\000";

char lbl_8015665D[3] = 
    "\000\000\000";

char kSloMoMakerItemNameEn[13] = 
    "Slo-Mo Maker\000";

char lbl_8015666D[3] = 
    "\000\000\000";

char kSloMoMakerItemDescEn[29] = 
    "Slows down \015the speed gauge.\000";

char lbl_8015668D[3] = 
    "\000\000\000";

char kSuperSpringItemNameEn[13] = 
    "Super-Spring\000";

char lbl_8015669D[3] = 
    "\000\000\000";

char kSuperSpringItemDescEn[42] = 
    "Makes frogs hop \015\012further after \015landing.\000";

char lbl_801566CA[2] = 
    "\000\000";

char kInstaIceItemNameEn[10] = 
    "Insta-Ice\000";

char lbl_801566D6[2] = 
    "\000\000";

char kInstaIceItemDescEn[31] = 
    "Allows frogs \015to swim in lava.\000";

char lbl_801566F7[1] = 
    "\000";

char kFlyByeItemDescEn[33] = 
    "Keeps frogs \015from eating \015flies.\000";

char lbl_80156719[3] = 
    "\000\000\000";

char kFrocketItemDescEn[53] = 
    "Makes frogs fly \015further \012but feel \015dizzy afterw"
    "ard.\000";

char lbl_80156751[3] = 
    "\000\000\000";

char kScubaFrogItemNameEn[11] = 
    "Scuba-Frog\000";

char lbl_8015675F[1] = 
    "\000";

char kScubaFrogItemDescEn[45] = 
    "Allows frogs \015to dive in \015\012rivers and lakes.\000";

char lbl_8015678D[3] = 
    "\000\000\000";

char kDeBouncerItemNameEn[11] = 
    "De-Bouncer\000";

char lbl_8015679B[1] = 
    "\000";

char kDeBouncerItemDescEn[39] = 
    "Makes frogs \015hop less \012after \015landing.\000";

char lbl_801567C3[1] = 
    "\000";

char kPowerStarItemNameEn[11] = 
    "Power-Star\000";

char lbl_801567CF[1] = 
    "\000";

char kPowerStarItemDescEn[25] = 
    "Makes frogs \015invincible.\000";

char lbl_801567E9[3] = 
    "\000\000\000";

char kRockItemDescEn[41] = 
    "Makes frogs \015so heavy \015\012they don't slip.\000";

char lbl_80156815[3] = 
    "\000\000\000";

char kLuckyPlaqueItemNameEn[13] = 
    "Lucky Plaque\000";

char lbl_80156825[3] = 
    "\000\000\000";

char kLuckyPlaqueItemDescEn[22] = 
    "Makes frogs \015luckier.\000";

char lbl_8015683E[2] = 
    "\000\000";

char kBig10BangItemNameEn[12] = 
    "Big 10 Bang\000";

char kBig10BangItemDescEn[30] = 
    "Makes items \01510 times bigger.\000";

char lbl_8015686A[2] = 
    "\000\000";

char kSebastianItemNameEn[10] = 
    "Sebastian\000";

char lbl_80156876[2] = 
    "\000\000";

char kSebastianItemDescEn[15] = 
    "Picwick's frog\000";

char lbl_80156887[1] = 
    "\000";

char kSluggerItemDescEn[14] = 
    "Sluggy's frog\000";

char lbl_80156896[2] = 
    "\000\000";

char kFrogFuelItemNameEs[10] = 
    "Frog-Fuel\000";

char lbl_801568A2[2] = 
    "\000\000";

char kFrogFuelItemDescEs[40] = 
    "Cura a las \015ranas y \012saltan \015m\341s lejos.\000";

char kPowerFuelItemDescEs[36] = 
    "Duplica energ\355a \015del \012Frog-Fuel.\000\000\000\000";

char kBetaRibbotinItemNameEs[14] = 
    "Beta-Ribbotin\000";

char lbl_801568FE[2] = 
    "\000\000";

char kBetaRibbotinItemDescEs[48] = 
    "Da a las ranas \015un nivel \012de \015energ\355a normal.\000\000\000";

char kJumpPumpItemNameEs[9] = 
    "Saltador\000";

char lbl_80156939[3] = 
    "\000\000\000";

char kJumpPumpItemDescEs[52] = 
    "Las ranas saltan \015m\341s \012pero despu\351s \015se cansan. "
    "\000\000\000\000";

char kWingItemDescEs[28] = 
    "Hace curvas \015m\341s \012cerradas.\000";

char kFlyDarItemDescEs[37] = 
    "Permite cazar \015moscas \012desde \015lejos.\000";

char lbl_801569B1[3] = 
    "\000\000\000";

char kFrogGuardItemNameEs[12] = 
    "Guardarrana\000";

char kFrogGuardItemDescEs[38] = 
    "Protege a las \015ranas de \012los \015golpes.\000";

char lbl_801569E6[2] = 
    "\000\000";

char kSloMoMakerItemNameEs[16] = 
    "C\341mara lenta\000\000\000\000";

char kSloMoMakerItemDescEs[30] = 
    "Ralentiza la \015barra de \012tiro.\000";

char lbl_80156A16[2] = 
    "\000\000";

char kSuperSpringItemNameEs[16] = 
    "S\372per-muelle\000\000\000\000";

char kSuperSpringItemDescEs[40] = 
    "Las ranas saltan \015mejor \012al \015aterrizar.\000";

char kInstaIceItemNameEs[12] = 
    "Insta-hielo\000";

char kInstaIceItemDescEs[38] = 
    "Permite a las \015ranas nadar \012en \015lava.\000";

char lbl_80156A82[2] = 
    "\000\000";

char kFlyByeItemDescEs[36] = 
    "Impide a las \015ranas comer \015\012moscas.\000";

char kFrocketItemDescEs[52] = 
    "Hace que las \015ranas salten \012m\341s \015pero las cansa."
    "\000\000\000\000";

char kScubaFrogItemNameEs[11] = 
    "Scuba-Frog\000";

char lbl_80156AE7[1] = 
    "\000";

char kScubaFrogItemDescEs[48] = 
    "Permite a las \015ranas nadar \012en \015r\355os y lagos.\000\000\000";

char kDeBouncerItemNameEs[10] = 
    "De-rebote\000";

char lbl_80156B22[2] = 
    "\000\000";

char kDeBouncerItemDescEs[34] = 
    "Las ranas saltan \015menos \012al caer.\000";

char lbl_80156B46[2] = 
    "\000\000";

char kPowerStarItemNameEs[15] = 
    "Super-estrella\000";

char lbl_80156B57[1] = 
    "\000";

char kPowerStarItemDescEs[32] = 
    "Hace invencibles \015a las \012ranas.\000";

char kRockItemDescEs[35] = 
    "Hace que las \015ranas no \015\012resbalen.\000";

char lbl_80156B9B[1] = 
    "\000";

char kLuckyPlaqueItemNameEs[16] = 
    "Placa de suerte\000";

char kLuckyPlaqueItemDescEs[24] = 
    "Da suerte a \015las ranas.\000";

char kBig10BangItemNameEs[13] = 
    "Gran 10 Bang\000";

char lbl_80156BD1[3] = 
    "\000\000\000";

char kBig10BangItemDescEs[36] = 
    "Objetos 10 \015veces m\341s \015\012grandes.\000\000\000\000";

char kSebastianItemNameEs[10] = 
    "Sebastian\000";

char lbl_80156C02[2] = 
    "\000\000";

char kSebastianItemDescEs[16] = 
    "Rana de Picwick\000";

char kSluggerItemDescEs[15] = 
    "Rana de Sluggy\000";

char lbl_80156C23[5] = 
    "\000\000\000\000\000";

char kFrogFuelItemNameFr[10] = 
    "Grenergie\000";

char lbl_80156C32[2] = 
    "\000\000";

char kFrogFuelItemDescFr[48] = 
    "Gu\351rit les \015grenouilles et \015allonge \012le vol.\000\000\000\000";

char kPowerFuelItemNameFr[16] = 
    "Super-grenergie\000";

char kPowerFuelItemDescFr[22] = 
    "Double \015la grenergie.\000";

char lbl_80156C8A[2] = 
    "\000\000";

char kBetaRibbotinItemNameFr[16] = 
    "B\352ta-Ribbotin\000\000\000";

char kBetaRibbotinItemDescFr[40] = 
    "Enl\350ve \015la fatigue \015des \012grenouilles.\000\000\000";

char kJumpPumpItemNameFr[16] = 
    "Pompe \340 saut\000\000\000\000";

char kJumpPumpItemDescFr[52] = 
    "Les grenouilles \015vont loin, mais \015sont \012ext\351nu\351e"
    "s.\000\000";

char kWingItemDescFr[23] = 
    "Resserre \015les courbes.\000";

char lbl_80156D1F[1] = 
    "\000";

char kFlyDarItemNameFr[14] = 
    "Chope-mouches\000";

char lbl_80156D2E[2] = 
    "\000\000";

char kFlyDarItemDescFr[44] = 
    "Les mouches \015\351loign\351es sont \015attrapables.\000\000\000";

char kFrogGuardItemNameFr[10] = 
    "Anti-choc\000";

char lbl_80156D66[2] = 
    "\000\000";

char kFrogGuardItemDescFr[48] = 
    "Prot\350ge les \015grenouilles du \015choc de \012l'impact.\000";

char kSloMoMakerItemNameFr[13] = 
    "Ralentisseur\000";

char lbl_80156DA5[3] = 
    "\000\000\000";

char kSloMoMakerItemDescFr[36] = 
    "Fait baisser \015la barre \015de vitesse.\000";

char kSuperSpringItemNameFr[11] = 
    "Super-saut\000";

char lbl_80156DD7[1] = 
    "\000";

char kSuperSpringItemDescFr[52] = 
    "La grenouille saute \015mieux apr\350s \015\012l'atterrissag"
    "e.\000\000";

char kInstaIceItemNameFr[10] = 
    "Pare-lave\000";

char lbl_80156E16[2] = 
    "\000\000";

char kInstaIceItemDescFr[41] = 
    "La grenouille \015peut nager \015dans la lave.\000";

char lbl_80156E41[3] = 
    "\000\000\000";

char kFlyByeItemNameFr[14] = 
    "Adieu-mouches\000";

char lbl_80156E52[2] = 
    "\000\000";

char kFlyByeItemDescFr[42] = 
    "La grenouille \015ne mangera pas \015de mouche.\000";

char lbl_80156E7E[2] = 
    "\000\000";

char kFrocketItemNameFr[10] = 
    "Groquette\000";

char lbl_80156E8A[2] = 
    "\000\000";

char kFrocketItemDescFr[52] = 
    "Les grenouilles \015vont loin, mais \015sont \012fatigu\351e"
    "s.\000\000";

char kScubaFrogItemNameFr[16] = 
    "Grenouille-tuba\000";

char kScubaFrogItemDescFr[37] = 
    "Permet \015aux grenouilles \015de plonger.\000";

char lbl_80156EF5[3] = 
    "\000\000\000";

char kDeBouncerItemNameFr[11] = 
    "Dessauteur\000";

char lbl_80156F03[1] = 
    "\000";

char kDeBouncerItemDescFr[52] = 
    "La grenouille saute \015moins apr\350s \015\012l'atterrissag"
    "e.\000\000";

char kPowerStarItemNameFr[16] = 
    "M\351ga-grenergie\000\000";

char kPowerStarItemDescFr[36] = 
    "Rend \015les grenouilles \015invincibles.\000";

char kRockItemDescFr[36] = 
    "Emp\352che la \015grenouille \015de glisser.\000";

char kLuckyPlaqueItemNameFr[17] = 
    "Plaque de chance\000";

char lbl_80156FA1[3] = 
    "\000\000\000";

char kLuckyPlaqueItemDescFr[38] = 
    "Donne \015de la chance \015aux grenouilles.\000";

char lbl_80156FCA[2] = 
    "\000\000";

char kBig10BangItemNameFr[12] = 
    "Big 10 Bang\000";

char kBig10BangItemDescFr[40] = 
    "D\351cuple \015la taille \015des grenouilles.\000\000\000\000";

char kSebastianItemNameFr[12] = 
    "S\351bastien\000\000\000";

char kSebastianItemDescFr[23] = 
    "Grenouille \015de Picwick\000";

char lbl_80157023[1] = 
    "\000";

char kSluggerItemDescFr[22] = 
    "Grenouille \015de Sluggy\000";

char lbl_8015703A[6] = 
    "\000\000\000\000\000\000";

char kSkitterFrogBioIt[56] = 
    "La rana di Scooter, acquistata a una \015svendita \012"
    "del Re.\000";

char kSebastianFrogNameIt[10] = 
    "Sebastian\000";

char lbl_80157082[2] = 
    "\000\000";

char kSebastianFrogBioIt[33] = 
    "Una rana di vimini fatta a mano.\000";

char lbl_801570A5[3] = 
    "\000\000\000";

char kSluggerFrogBioIt[52] = 
    "Chiss\340 perch\351, la rana di Sluggy odia \015\012l'acqua."
    "..\000\000";

char kPouncerFrogBioIt[56] = 
    "Questa rana nata in Cina adora le foglie \015di \012ba"
    "mb\371!\000\000\000\000";

char kDipsyFrogBioIt[60] = 
    "Non sottovalutare questa rana: \350 un \015fulmine a \012"
    "nuotare!\000\000\000\000";

char kLilLunkFrogNameIt[13] = 
    "Piccolo Lunk\000";

char lbl_8015715D[3] = 
    "\000\000\000";

char kLilLunkFrogBioIt[60] = 
    "Questa rana dalla pelle coriacea pu\362 \015\012resistere"
    " alla lava!\000";

char kBinkyFrogBioIt[52] = 
    "Questa rana \350 piccola, ma in acqua fa \015\012meravigl"
    "ie.\000";

char kWadsworthFrogNameIt[10] = 
    "Wadsworth\000";

char lbl_801571DA[2] = 
    "\000\000";

char kWadsworthFrogBioIt[56] = 
    "Questa rana meccanica adora l'olio e \015\012l'elettri"
    "cit\340!\000\000\000";

char kShakeyFrogBioIt[64] = 
    "Questa \350 una rana fantasma, quindi la \015lava \012non"
    " le fa nulla!\000\000\000";

char kAtomFrogBioIt[57] = 
    "Le sue antenne dovrebbero proiettare \015raggi. \012Ma"
    "i visti!\000";

char lbl_8015728D[3] = 
    "\000\000\000";

char kFlippyFrogBioIt[64] = 
    "Una rana capsula! Chiss\340 se dentro c'\350 \015qualcosa"
    " \012di buono...\000\000\000";

char kFlyGuyFrogBioIt[56] = 
    "Una super-rana! Meglio non esaurire \015presto \012l'e"
    "nergia!\000";

char kScrappyFrogBioIt[60] = 
    "Una rana dall'aspetto sinistro. \015A guardarla \012d\340"
    " i brividi.\000";

char kKingCroakyFrogNameIt[11] = 
    "Re Gracida\000";

char lbl_8015734F[1] = 
    "\000";

char kKingCroakyFrogBioIt[50] = 
    "Il re delle rane. Non \015occorre \012aggiungere altro"
    ".\000";

char lbl_80157382[2] = 
    "\000\000";

char kPigStyFrogBioIt[52] = 
    "Non \350 un maiale, non \350 un Oinka, \015\012che cos'\350\?\000\000\000"
    "\000\000\000\000";

char kSkitterFrogBioDe[60] = 
    "Scooters Frosch, den der K\366nig im \015\012Ausverkauf g"
    "ekauft hat.\000";

char kSebastianFrogNameDe[10] = 
    "Sebastian\000";

char lbl_801573FE[2] = 
    "\000\000";

char kSebastianFrogBioDe[31] = 
    "Ein handgemachter Korb-Frosch.\000";

char lbl_8015741F[1] = 
    "\000";

char kSluggerFrogBioDe[64] = 
    "Sluggys Frosch hasst aus irgendwelchen \015\012Gr\374nden"
    " das Wasser.\000\000\000\000";

char kPouncerFrogBioDe[56] = 
    "Dieser Frosch ist aus China und liebt \015\012Bambusbl"
    "\344tter.\000\000";

char kDipsyFrogBioDe[64] = 
    "Lass dich nicht t\344uschen! Dieser Frosch \015kann \012g"
    "ut schwimmen.\000\000\000";

char kLilLunkFrogNameDe[10] = 
    "Li'l Lunk\000";

char lbl_801574E2[2] = 
    "\000\000";

char kLilLunkFrogBioDe[64] = 
    "Der Frosch hat dank seiner z\344hen Haut \015kein \012Pro"
    "blem mit Lava!\000\000";

char kBinkyFrogBioDe[56] = 
    "Dieser Frosch ist winzig, aber im Wasser \015\012unsch"
    "lagbar.\000";

char kWadsworthFrogNameDe[10] = 
    "Wadsworth\000";

char lbl_80157566[2] = 
    "\000\000";

char kWadsworthFrogBioDe[56] = 
    "Dieser mechanische Frosch liebt \326l und \015\012Elektri"
    "zit\344t.\000\000";

char kShakeyFrogBioDe[63] = 
    "Dieser Frosch ist ein Geist, also macht \015Lava \012i"
    "hm nichts aus.\000";

char lbl_801575DF[1] = 
    "\000";

char kAtomFrogBioDe[52] = 
    "Seine F\374hler k\366nnen angeblich Strahlen \015\012aussend"
    "en.\000";

char kFlippyFrogBioDe[55] = 
    "Ein Kapsel-Frosch! Hast du was Gutes \015darin \012gef"
    "unden\?\000";

char lbl_8015764B[1] = 
    "\000";

char kFlyGuyFrogNameDe[11] = 
    "Fliegentyp\000";

char lbl_80157657[1] = 
    "\000";

char kFlyGuyFrogBioDe[48] = 
    "Ein Super-Frosch! Pass auf deine Energie \015\012auf!\000";

char kScrappyFrogBioDe[48] = 
    "Ein gruseliger Frosch\? Nicht sch\366n \015\012anzusehen.\000";

char kKingCroakyFrogNameDe[16] = 
    "K\366nig Croaky\000\000\000\000";

char kKingCroakyFrogBioDe[52] = 
    "Der K\366nig der Fr\366sche, mehr muss man \015\012nicht sag"
    "en.\000";

char kPigStyFrogBioDe[55] = 
    "Es ist kein Schwein, es ist nicht Oinka\? \015\012Was i"
    "st es\?\000";

char lbl_80157733[5] = 
    "\000\000\000\000\000";

char kSkitterFrogBioEn[62] = 
    "Scooter's frog purchased during \015a bargain \012sale"
    " by the king.\000";

char lbl_80157776[2] = 
    "\000\000";

char kSebastianFrogNameEn[10] = 
    "Sebastian\000";

char lbl_80157782[2] = 
    "\000\000";

char kSebastianFrogBioEn[37] = 
    "A hand-crafted frog \015made of wicker.\000";

char lbl_801577A9[3] = 
    "\000\000\000";

char kSluggerFrogBioEn[44] = 
    "Sluggy's frog hates water \015for some reason.\000";

char kPouncerFrogBioEn[48] = 
    "Born in China, this frog loves \015bamboo \012leaves!\000";

char kDipsyFrogBioEn[61] = 
    "Don't be fooled by this frog. \015She'll swim laps "
    "\012around you!\000";

char lbl_80157845[3] = 
    "\000\000\000";

char kLilLunkFrogNameEn[10] = 
    "Li'l Lunk\000";

char lbl_80157852[2] = 
    "\000\000";

char kLilLunkFrogBioEn[53] = 
    "This frog can handle lava \015with its tough \012exter"
    "ior!\000";

char lbl_80157889[3] = 
    "\000\000\000";

char kBinkyFrogBioEn[56] = 
    "This frog is small, but it does \015wonders in the "
    "\012water.\000";

char kWadsworthFrogNameEn[10] = 
    "Wadsworth\000";

char lbl_801578CE[2] = 
    "\000\000";

char kWadsworthFrogBioEn[50] = 
    "This mechanical frog loves \015oil and \012electricity"
    "!\000";

char lbl_80157902[2] = 
    "\000\000";

char kShakeyFrogBioEn[56] = 
    "This frog is a ghost, so lava \015won't affect \012it "
    "at all!\000";

char kAtomFrogBioEn[64] = 
    "His antennas supposedly emit \015beams, but I \012have"
    " yet to see it.\000";

char kFlippyFrogBioEn[45] = 
    "A capsule frog! \015Find anything good inside\?!\000";

char lbl_801579A9[3] = 
    "\000\000\000";

char kFlyGuyFrogBioEn[55] = 
    "A super frog! Better not \015run out of energy \012too"
    " fast!\000";

char lbl_801579E3[1] = 
    "\000";

char kScrappyFrogBioEn[57] = 
    "A creepy looking frog... \015not very pleasing \012to "
    "look at.\000";

char lbl_80157A1D[3] = 
    "\000\000\000";

char kKingCroakyFrogNameEn[12] = 
    "King Croaky\000";

char kKingCroakyFrogBioEn[31] = 
    "The king of frogs. 'Nuff said.\000";

char lbl_80157A4B[1] = 
    "\000";

char kPigStyFrogBioEn[49] = 
    "It's not a pig, it's not Oinka... \015What is it\?\?\?"
    "\000";

char lbl_80157A7D[3] = 
    "\000\000\000";

char kSkitterFrogBioEs[48] = 
    "Scooter se la compr\363 al \015Rey en unas \012rebajas.\000\000";

char kSebastianFrogNameEs[10] = 
    "Sebastian\000";

char lbl_80157ABA[2] = 
    "\000\000";

char kSebastianFrogBioEs[34] = 
    "Una rana de mimbre \015hecha a mano.\000";

char lbl_80157ADE[2] = 
    "\000\000";

char kSluggerFrogBioEs[56] = 
    "La rana de Sluggy odia el agua \015no se sabe \012por "
    "qu\351...\000\000";

char kPouncerFrogBioEs[52] = 
    "A esta rana nacida en China \015le encanta \012el bamb"
    "\372.\000\000";

char kDipsyFrogBioEs[56] = 
    "Que no te enga\361e su aspecto: \015esta rana \012nada de"
    " miedo.\000";

char kLilLunkFrogNameEs[10] = 
    "Li'l Lunk\000";

char lbl_80157B8E[2] = 
    "\000\000";

char kLilLunkFrogBioEs[40] = 
    "Su piel dura soporta \015muy bien la lava.\000";

char kBinkyFrogBioEs[48] = 
    "Ser\341 peque\361a pero hace \015maravillas en el \012agua.\000";

char kWadsworthFrogNameEs[10] = 
    "Wadsworth\000";

char lbl_80157BF2[2] = 
    "\000\000";

char kWadsworthFrogBioEs[60] = 
    "Rana mec\341nica. Le encanta \015el aceite y la \012elect"
    "ricidad.\000\000\000\000";

char kShakeyFrogBioEs[56] = 
    "Una rana fantasma. La lava \015no le hace ning\372n \012e"
    "fecto.\000\000";

char kAtomFrogBioEs[64] = 
    "En teor\355a sus antenas emiten \015rayos  pero \012esto "
    "est\341 por ver.\000\000\000";

char kFlippyFrogBioEs[40] = 
    "\241Una rana c\341psula! \015\277Qu\351 tendr\341 dentro\?\000";

char kFlyGuyFrogNameEs[12] = 
    "Chico mosca\000";

char kFlyGuyFrogBioEs[40] = 
    "El rey de las ranas. \015Ah\355 queda eso.\000\000\000\000";

char kScrappyFrogBioEs[44] = 
    "No es un cerdo  no es \015Oinka... \277Qu\351 es\?\000\000\000\000";

char kKingCroakyFrogNameEs[11] = 
    "Rey Croaky\000";

char lbl_80157D3B[1] = 
    "\000";

char kKingCroakyFrogBioEs[48] = 
    "\241Una s\372per rana! Que \015no se quede sin energ\355a.\000\000";

char kPigStyFrogBioEs[52] = 
    "Una rana muy extra\361a \015no muy bonita que \012digamos"
    ".\000\000\000";

char kSkitterFrogBioFr[64] = 
    "Grenouille de Scooter, achet\351e par le Roi \015\012pend"
    "ant les soldes.\000";

char kSebastianFrogNameFr[12] = 
    "S\351bastien\000\000\000";

char kSebastianFrogBioFr[32] = 
    "Grenouille en osier faite main.\000";

char kSluggerFrogBioFr[68] = 
    "La grenouille de Sluggy d\351teste l'eau. \015On ne \012s"
    "ait pas pourquoi.\000\000\000";

char kPouncerFrogBioFr[64] = 
    "N\351e en Chine, cette grenouille adore les \015\012feuil"
    "les de bambou !\000";

char kDipsyFrogBioFr[48] = 
    "Cette grenouille a les palmes de la \015natation !\000";

char kLilLunkFrogNameFr[11] = 
    "P'tit Lunk\000";

char lbl_80157ECB[1] = 
    "\000";

char kLilLunkFrogBioFr[60] = 
    "La duret\351 de sa peau lui permet de \015\012supporter l"
    "a lave !\000\000\000\000";

char kBinkyFrogBioFr[61] = 
    "Elle est petite, mais elle fait des \015merveilles "
    "\012dans l'eau.\000";

char lbl_80157F45[3] = 
    "\000\000\000";

char kWadsworthFrogNameFr[11] = 
    "Dandelette\000";

char lbl_80157F53[1] = 
    "\000";

char kWadsworthFrogBioFr[68] = 
    "Cette grenouille m\351canique adore le \015\012p\351trole et"
    " l'\351lectricit\351 !\000\000\000\000";

char kShakeyFrogBioFr[64] = 
    "Cette grenouille est un fant\364me, la lave \015ne \012lu"
    "i fera rien !\000\000\000";

char kAtomFrogBioFr[68] = 
    "On dit que ses antennes \351mettent des \015rayons, \012\347"
    "a reste \340 prouver.\000\000";

char kFlippyFrogBioFr[60] = 
    "Une grenouille capsule ! Y a un cadeau \340 \015\012l'int"
    "\351rieur \?\000\000\000\000";

char kFlyGuyFrogNameFr[17] = 
    "Super-grenouille\000";

char lbl_80158069[3] = 
    "\000\000\000";

char kFlyGuyFrogBioFr[68] = 
    "Une super grenouille ! Attention \340 \012sa \015consomma"
    "tion d'\351nergie !\000\000\000\000";

char kScrappyFrogBioFr[60] = 
    "Une grenouille terrifiante... pas tr\350s jolie \015\340 "
    "\012regarder.\000\000";

char kKingCroakyFrogNameFr[13] = 
    "Croa premier\000";

char lbl_801580F9[3] = 
    "\000\000\000";

char kKingCroakyFrogBioFr[38] = 
    "La reine des grenouilles, selon Nuff.\000";

char lbl_80158122[2] = 
    "\000\000";

char kPigStyFrogNameFr[9] = 
    "Pagaille\000";

char lbl_8015812D[3] = 
    "\000\000\000";

char kPigStyFrogBioFr[68] = 
    "Ce n'est pas un cochon, ce n'est \015\012pas Oinka... "
    "C'est quoi, alors \?\000";

char lbl_80158174[4] = 
    "\000\000\000\000";

char lbl_80158178[20] = 
    "\241Ah! Hola Scooter,\000\000";

char lbl_8015818C[20] = 
    " gracias por venir.\000";

char lbl_801581A0[32] = 
    "\277Necesita de mis servicios, \000\000\000\000";

char lbl_801581C0[10] = 
    "Majestad\?\000";

char lbl_801581CA[2] = 
    "\000\000";

char lbl_801581CC[28] = 
    "Pues... Ver\341s, tenemos un \000\000";

char lbl_801581E8[13] = 
    "problemilla.\000";

char lbl_801581F5[3] = 
    "\000\000\000";

char lbl_801581F8[23] = 
    "Ejem. A ver, es que...\000";

char lbl_8015820F[1] = 
    "\000";

char lbl_80158210[28] = 
    "\241Ay! \241Es el fin! \241El fin! \000\000";

char lbl_8015822C[20] = 
    "\241Estamos perdidos!\000\000";

char lbl_80158240[32] = 
    "\241Este planeta est\341 condenado!\000\000\000";

char lbl_80158260[28] = 
    "\241Tenemos los d\355as contados!\000";

char lbl_8015827C[12] = 
    "\241Majestad!\000\000";

char lbl_80158288[20] = 
    "Te ser\351 franco...\000\000\000";

char lbl_8015829C[22] = 
    "Nuestras reservas de \000";

char lbl_801582B2[2] = 
    "\000\000";

char lbl_801582B4[19] = 
    "Super-Ribbinite...\000";

char lbl_801582C7[1] = 
    "\000";

char lbl_801582C8[32] = 
    "se est\341n agotando a marchas \000\000\000\000";

char lbl_801582E8[10] = 
    "forzadas.\000";

char lbl_801582F2[2] = 
    "\000\000";

char lbl_801582F4[28] = 
    "\241Oh, no! \277Se refiere a ESE \000";

char lbl_80158310[17] = 
    "Super-Ribbinite\?\000";

char lbl_80158321[3] = 
    "\000\000\000";

char lbl_80158324[32] = 
    "La fuente de TODA la energ\355a \000\000\000";

char lbl_80158344[26] = 
    "de nuestro bello planeta.\000";

char lbl_8015835E[2] = 
    "\000\000";

char lbl_80158360[32] = 
    "Podr\355as incluso llamarla la \000\000\000\000";

char lbl_80158380[24] = 
    "\"Esencia de Hippitron\".\000";

char lbl_80158398[12] = 
    "\241Mira esto!\000";

char lbl_801583A4[28] = 
    "\241Pare! \241No quiero mirar!\000\000\000\000";

char lbl_801583C0[28] = 
    "Decidme, \277c\363mo est\341 ahora \000\000";

char lbl_801583DC[29] = 
    "el nivel de Super-Ribbinite\?\000";

char lbl_801583F9[3] = 
    "\000\000\000";

char lbl_801583FC[16] = 
    "No est\341 bien.\000\000\000";

char lbl_8015840C[24] = 
    "\241Baja y baja sin parar!\000";

char lbl_80158424[36] = 
    "\241Es un desastre! De seguir as\355, \000\000\000\000";

char lbl_80158448[16] = 
    "se agotar\341...\000\000\000";

char lbl_80158458[32] = 
    "Nuestro querido planeta estar\341 \000";

char lbl_80158478[11] = 
    "perdido...\000";

char lbl_80158483[1] = 
    "\000";

char lbl_80158484[20] = 
    "\241No! \241Qu\351 horror!\000\000\000";

char lbl_80158498[28] = 
    "Bueno, Scooter. Como ves...\000";

char lbl_801584B4[32] = 
    "la \372nica forma de salvar el \000\000\000\000";

char lbl_801584D4[14] = 
    "planeta es...\000";

char lbl_801584E2[2] = 
    "\000\000";

char lbl_801584E4[32] = 
    "Conseguir m\341s Super-Ribbinite.\000\000";

char lbl_80158504[32] = 
    "As\355 que quer\355amos pedirte un \000\000\000";

char lbl_80158524[20] = 
    "favorcillo de nada.\000";

char lbl_80158538[36] = 
    "Deja lo que est\351s haciendo y... \000\000\000\000";

char lbl_8015855C[36] = 
    "Cons\355guenos m\341s Super-Ribbinite.\000\000\000\000";

char lbl_80158580[20] = 
    "\241\277Porfa, porfa\?!\000\000\000\000";

char lbl_80158594[20] = 
    "\277Qu\351 te preocupa\?\000\000\000";

char lbl_801585A8[16] = 
    " Yo te protejo.\000";

char lbl_801585B8[29] = 
    "Es sobre el Super-Ribbinite.\000";

char lbl_801585D5[3] = 
    "\000\000\000";

char lbl_801585D8[28] = 
    "No s\351 si podr\351 conseguirlo.\000";

char lbl_801585F4[15] = 
    "Va a ser duro.\000";

char lbl_80158603[1] = 
    "\000";

char lbl_80158604[28] = 
    "SEGURO que podr\341s, Scooter.\000";

char lbl_80158620[32] = 
    "Para esta misi\363n, tienes que\000\000\000\000";

char lbl_80158640[16] = 
    "aprender frolf.\000";

char lbl_80158650[28] = 
    "Vale. D\351jalo en mis manos.\000\000";

char lbl_8015866C[20] = 
    "\241Ey! \241Aqu\355 estamos!\000";

char lbl_80158680[32] = 
    "\311ste es nuestro primer destino,\000";

char lbl_801586A0[27] = 
    "Ribbetopia. Yo te protejo.\000";

char lbl_801586BB[1] = 
    "\000";

char lbl_801586BC[16] = 
    "\241Aterricemos!\000\000\000";

char lbl_801586CC[29] = 
    "Bueno, es hora de practicar \000";

char lbl_801586E9[3] = 
    "\000\000\000";

char lbl_801586EC[10] = 
    "el Frolf.\000";

char lbl_801586F6[2] = 
    "\000\000";

char lbl_801586F8[14] = 
    "Por cierto...\000";

char lbl_80158706[2] = 
    "\000\000";

char lbl_80158708[26] = 
    "Creo que hemos aterrizado\000";

char lbl_80158722[2] = 
    "\000\000";

char lbl_80158724[26] = 
    "En el lugar equivocado...\000";

char lbl_8015873E[2] = 
    "\000\000";

char lbl_80158740[15] = 
    "Por cierto... \000";

char lbl_8015874F[1] = 
    "\000";

char lbl_80158750[20] = 
    "\277y t\372 qui\351n eres, \000\000";

char lbl_80158764[19] = 
    "si se puede saber\?\000";

char lbl_80158777[1] = 
    "\000";

char lbl_80158778[28] = 
    "\277Qui\351n, yo\? Soy un \341rbitro.\000";

char lbl_80158794[29] = 
    "En fin... Tus contrincantes \000";

char lbl_801587B1[3] = 
    "\000\000\000";

char lbl_801587B4[20] = 
    "te est\341n esperando.\000";

char lbl_801587C8[32] = 
    "\241Comencemos el Torneo de Frolf!\000";

char lbl_801587E8[16] = 
    "\277Un \341rbitro\?\000\000\000\000";

char lbl_801587F8[28] = 
    "\277Suelen ser as\355 de raritos\?\000";

char lbl_80158814[20] = 
    "No me f\355o de \351l.\000\000\000\000";

char lbl_80158828[14] = 
    "Es siniestro.\000";

char lbl_80158836[2] = 
    "\000\000";

char lbl_80158838[24] = 
    "\241Yujuuu! \241Todos al FUV!\000";

char lbl_80158850[20] = 
    "\241Venga! \241Deprisa!\000\000\000";

char lbl_80158864[24] = 
    "\241Ni hablar! M\355rale...\000\000\000";

char lbl_8015887C[20] = 
    "\241Es un t\355o raro!\000\000\000\000";

char lbl_80158890[28] = 
    "\241POR lo menos no soy una\000\000\000\000";

char lbl_801588AC[17] = 
    "cesta de picnic!\000";

char lbl_801588BD[3] = 
    "\000\000\000";

char lbl_801588C0[20] = 
    "\241AAAY! He perdido.\000\000";

char lbl_801588D4[9] = 
    "Scooter.\000";

char lbl_801588DD[3] = 
    "\000\000\000";

char lbl_801588E0[32] = 
    "Eres nuestro nuevo campe\363n. \000\000\000\000";

char lbl_80158900[22] = 
    "El nuevo Ribbit King.\000";

char lbl_80158916[2] = 
    "\000\000";

char lbl_80158918[16] = 
    "\241Ey, genial! \000\000\000";

char lbl_80158928[28] = 
    "\241Felicidades, has vencido! \000";

char lbl_80158944[23] = 
    "La copa Frolf es tuya.\000";

char lbl_8015895B[1] = 
    "\000";

char lbl_8015895C[12] = 
    "\241Bieeen!\000\000\000\000";

char lbl_80158968[32] = 
    "Scooter... \241el Super-Ribbinite!\000";

char lbl_80158988[16] = 
    "\241Ah, es verdad!\000";

char lbl_80158998[32] = 
    "Eem... Bueno, \277y d\363nde est\341 el \000";

char lbl_801589B8[38] = 
    "verdadero Premio, el Super-Ribbinite\?\000";

char lbl_801589DE[2] = 
    "\000\000";

char lbl_801589E0[20] = 
    "\241Oye, sin prisas! \000\000";

char lbl_801589F4[12] = 
    "Por aqu\355.\000\000\000";

char lbl_80158A00[20] = 
    "\241Ser\341 una broma!\000\000\000\000";

char lbl_80158A14[22] = 
    "Pues me temo que no. \000";

char lbl_80158A2A[2] = 
    "\000\000";

char lbl_80158A2C[32] = 
    "\277Insin\372as que te estoy timando\?\000";

char lbl_80158A4C[16] = 
    "\241Me ofendes!\000\000\000\000";

char lbl_80158A5C[40] = 
    "\241Pero mira! \241Si es del mismo tama\361o \000\000\000\000";

char lbl_80158A84[33] = 
    "que el dibujo de este panfleto! \000";

char lbl_80158AA5[3] = 
    "\000\000\000";

char lbl_80158AA8[28] = 
    "Tiene raz\363n, son iguales...\000";

char lbl_80158AC4[16] = 
    "\241Oh, noooooooo!\000";

char lbl_80158AD4[32] = 
    "Estamos metidos en un buen l\355o,\000";

char lbl_80158AF4[12] = 
    "Pues s\355.\000\000\000\000";

char lbl_80158B00[32] = 
    "\277Qu\351 le vamos a decir al rey\?\000\000\000";

char lbl_80158B20[36] = 
    "Pues habr\341 que decirle la verdad.\000\000\000";

char lbl_80158B44[44] = 
    "\277Vamos a salvar al Planeta Ribbitron con\000\000\000\000";

char lbl_80158B70[36] = 
    "ESTE mini-trozo de Super-Ribbinite\?\000";

char lbl_80158B94[32] = 
    "\241Imposible! Tendr\355a que ser al\000\000";

char lbl_80158BB4[32] = 
    "Menos diez veces m\341s grande.\000\000\000\000";

char lbl_80158BD4[28] = 
    "\277Has dicho \"diez veces\"\?\000\000\000\000";

char lbl_80158BF0[20] = 
    "Eso es. Diez veces.\000";

char lbl_80158C04[16] = 
    "\241\277Diez veces\?!\000\000";

char lbl_80158C14[12] = 
    "\241Ah, ya!\000\000\000\000";

char lbl_80158C20[20] = 
    "\241El Gran 10 Bang!\000\000\000";

char lbl_80158C34[28] = 
    "Tiene que estar por aqu\355...\000";

char lbl_80158C50[12] = 
    "\241Lo tengo!\000\000";

char lbl_80158C5C[25] = 
    "Una vez que lo usemos...\000";

char lbl_80158C75[3] = 
    "\000\000\000";

char lbl_80158C78[28] = 
    "\241\241\241Estaremos salvados!!!\000\000\000\000";

char lbl_80158C94[20] = 
    "\241Hurra! \241Funciona!\000\000";

char lbl_80158CA8[28] = 
    "\241Genial! \241Hay esperanzas!\000\000\000";

char lbl_80158CC4[28] = 
    "Y ahora, el \372ltimo paso.\000\000\000\000";

char lbl_80158CE0[20] = 
    "Uy... Todav\355a no.\000\000\000";

char lbl_80158CF4[36] = 
    "No deber\355as haberlo activado aqu\355.\000\000";

char lbl_80158D18[24] = 
    "\241Aaaaaaay! \241GRAN error!\000";

char lbl_80158D30[28] = 
    "\241Joooo! \241Estoy estrujado!\000\000\000";

char lbl_80158D4C[16] = 
    "No hay sitio...\000";

char lbl_80158D5C[21] = 
    "No puedo respirar...\000";

char lbl_80158D71[3] = 
    "\000\000\000";

char lbl_80158D74[28] = 
    "\241As\355 que T\332 ERES mi rival!\000\000";

char lbl_80158D90[24] = 
    "\241Yo s\351 KUNG-FU! \241Kyaaa!\000";

char lbl_80158DA8[32] = 
    "\277no \355bamos a jugar al Frolf\?\000\000\000\000";

char lbl_80158DC8[15] = 
    "Ah. Es verdad.\000";

char lbl_80158DD7[1] = 
    "\000";

char lbl_80158DD8[16] = 
    "Oye, \241espera!\000\000\000";

char lbl_80158DE8[28] = 
    "\241Por fin! Nos van a pagar.\000\000";

char lbl_80158E04[22] = 
    "Ey. Es solo un panda.\000";

char lbl_80158E1A[2] = 
    "\000\000";

char lbl_80158E1C[20] = 
    "\277\"Solo un panda\"\?\000\000\000";

char lbl_80158E30[20] = 
    " \241\311chate a temblar!\000";

char lbl_80158E44[22] = 
    "No puedo respirar... \000";

char lbl_80158E5A[2] = 
    "\000\000";

char lbl_80158E5C[16] = 
    "No hay ox\355geno.\000";

char lbl_80158E6C[16] = 
    "S\355 que lo hay.\000\000";

char lbl_80158E7C[12] = 
    "Lo sab\355a.\000\000\000";

char lbl_80158E88[24] = 
    "\277Eh\? Aqu\355 no hay nadie.\000";

char lbl_80158EA0[32] = 
    "\241Ay! \241ay! \241ay! \241ay! \241ay! \241ay!\000\000\000";

char lbl_80158EC0[24] = 
    "\241Oye! \277C\363mo te atreves \000";

char lbl_80158ED8[20] = 
    "a pisarme, canalla\?\000";

char lbl_80158EEC[28] = 
    "\277Voy a jugar con un canijo\000\000";

char lbl_80158F08[12] = 
    "como T\332\?\000\000\000\000";

char lbl_80158F14[32] = 
    "No soy canijo, soy de estatura \000";

char lbl_80158F34[36] = 
    "peque\361a. \311chame una mano, \277vale\?\000\000\000\000";

char lbl_80158F58[16] = 
    "Mira y aprende.\000";

char lbl_80158F68[28] = 
    "Esto aumenta diez veces el \000";

char lbl_80158F84[28] = 
    "tama\361o de  cualquier cosa. \000";

char lbl_80158FA0[20] = 
    "Es un Gran 10 Bang.\000";

char lbl_80158FB4[32] = 
    "\277Funcionar\355a incluso contigo\?\000\000\000";

char lbl_80158FD4[32] = 
    "Apunta hacia m\355 y disp\341ralo.\000\000\000\000";

char lbl_80158FF4[12] = 
    "Eh... \277as\355\?\000";

char lbl_80159000[10] = 
    "Eso es...\000";

char lbl_8015900A[2] = 
    "\000\000";

char lbl_8015900C[20] = 
    "Ahora soy MALOOOOO.\000";

char lbl_80159020[10] = 
    "Ey, hola.\000";

char lbl_8015902A[2] = 
    "\000\000";

char lbl_8015902C[24] = 
    "Ay, ay, ay, ay, ay, ay.\000";

char lbl_80159044[24] = 
    "\241Cuidado, Pies Grandes!\000";

char lbl_8015905C[32] = 
    "\241Otra vez! \241Siempre pisando \000\000\000\000";

char lbl_8015907C[12] = 
    "a la gente!\000";

char lbl_80159088[17] = 
    "Ay, lo siento...\000";

char lbl_80159099[3] = 
    "\000\000\000";

char lbl_8015909C[24] = 
    "\277Ah s\355\? Pues toma esto.\000";

char lbl_801590B4[20] = 
    "\277Eh\? \241Otra vez no!\000\000";

char lbl_801590C8[25] = 
    "Yo me encargo de Papoo. \000";

char lbl_801590E1[3] = 
    "\000\000\000";

char lbl_801590E4[20] = 
    "T\372 coge a Pepe. \000\000\000\000";

char lbl_801590F8[22] = 
    "Preparados, listos...\000";

char lbl_8015910E[2] = 
    "\000\000";

char lbl_80159110[20] = 
    "\241Venga, a jugar!\000\000\000\000";

char lbl_80159124[28] = 
    "\277Tres contra uno\? \241No vale!\000";

char lbl_80159140[20] = 
    "\241Qu\351 cansada estoy!\000";

char lbl_80159154[32] = 
    "vale, \277y qu\351 tal si jugamos \000\000\000\000";

char lbl_80159174[18] = 
    "un poco al Frolf\?\000";

char lbl_80159186[2] = 
    "\000\000";

char lbl_80159188[28] = 
    "Podr\355a echarme una siesta.\000\000";

char lbl_801591A4[20] = 
    "Venga, all\341 voy.\000\000\000\000";

char lbl_801591B8[16] = 
    "Ya estoy lista.\000";

char lbl_801591C8[32] = 
    "Deber\355a comer m\341s espinacas. \000\000\000";

char lbl_801591E8[20] = 
    "\241T\372 otra vez no!\000\000\000\000";

char lbl_801591FC[27] = 
    "No, no. Esta vez YO soy tu\000";

char lbl_80159217[1] = 
    "\000";

char lbl_80159218[14] = 
    "contrincante.\000";

char lbl_80159226[2] = 
    "\000\000";

char lbl_80159228[16] = 
    "\241A por todos!\000\000\000";

char lbl_80159238[36] = 
    "Te digo que vas a jugar contra M\315.\000\000";

char lbl_8015925C[32] = 
    "\241Y soy mucho m\341s duro de roer \000\000";

char lbl_8015927C[24] = 
    "que esa mu\361eca vieja!\000\000\000";

char lbl_80159294[28] = 
    "\277A qui\351n llamas \"mu\361eca\"\? \000\000";

char lbl_801592B0[36] = 
    "Estoy un poco cansada, eso es todo.\000";

char lbl_801592D4[32] = 
    "Recon\363celo, guapa: est\341s hecha \000";

char lbl_801592F4[32] = 
    "\241Grrr! \241No me hagas enfadar!\000\000\000\000";

char lbl_80159314[28] = 
    "\241Te voy a dar una torta!\000\000\000\000";

char lbl_80159330[13] = 
    "Ay... Ooh...\000";

char lbl_8015933D[3] = 
    "\000\000\000";

char lbl_80159340[10] = 
    "Me duele.\000";

char lbl_8015934A[2] = 
    "\000\000";

char lbl_8015934C[17] = 
    "Eso suena mejor.\000";

char lbl_8015935D[3] = 
    "\000\000\000";

char lbl_80159360[24] = 
    "... Aqu\355 no hay nadie.\000\000";

char lbl_80159378[12] = 
    "Qu\351 raro...\000";

char lbl_80159384[12] = 
    "\241Aaaaah!\000\000\000\000";

char lbl_80159390[12] = 
    "\277Te asust\351\?\000";

char lbl_8015939C[11] = 
    "Un poco...\000";

char lbl_801593A7[1] = 
    "\000";

char lbl_801593A8[36] = 
    "\241Era una broma! \277Listo para jugar\?\000\000";

char lbl_801593CC[36] = 
    "Eh, s\355... \241No me puedo resistir!\000\000\000\000";

char lbl_801593F0[12] = 
    "\277Eh\? \277Hola\?\000";

char lbl_801593FC[28] = 
    "Mi cuerda... Hay que darme \000";

char lbl_80159418[28] = 
    "\277Me das cuerda, por favor\?\000\000";

char lbl_80159434[12] = 
    "\277Cuerda\?\000\000\000\000";

char lbl_80159440[16] = 
    "\277As\355 est\341 bien\?\000";

char lbl_80159450[28] = 
    "\241Ah! Le has dado demasiado\000\000";

char lbl_8015946C[18] = 
    "Cuidado, voy a...\000";

char lbl_8015947E[2] = 
    "\000\000";

char lbl_80159480[20] = 
    "\241Ha vuelto a pasar!\000";

char lbl_80159494[24] = 
    "Ay\372dame... Me he vuelto\000";

char lbl_801594AC[22] = 
    " a quedar sin cuerda.\000";

char lbl_801594C2[2] = 
    "\000\000";

char lbl_801594C4[28] = 
    "\277No podr\355as darme cuerda\?\000\000\000";

char lbl_801594E0[28] = 
    "Oooh, qu\351 bien me siento. \000\000";

char lbl_801594FC[24] = 
    "\241Muchas gracias, amigo!\000";

char lbl_80159514[16] = 
    "\277Qu\351 es eso\? \000\000\000";

char lbl_80159524[20] = 
    "\277Qu\351 era ese ruido\?\000";

char lbl_80159538[20] = 
    "Eh... Nada, nada...\000";

char lbl_8015954C[28] = 
    "Qu\351 raro. Me pareci\363 o\355r \000\000\000";

char lbl_80159568[21] = 
    "Imaginaciones tuyas.\000";

char lbl_8015957D[3] = 
    "\000\000\000";

char lbl_80159580[24] = 
    "Quiz\341s necesitas unas \000\000";

char lbl_80159598[12] = 
    "vacaciones.\000";

char lbl_801595A4[32] = 
    "\241Mira! Una \"PlayBox Advanced\".\000\000";

char lbl_801595C4[16] = 
    "\277Eso qu\351 es\?\000\000\000\000";

char lbl_801595D4[28] = 
    "Una videoconsola port\341til.\000\000";

char lbl_801595F0[16] = 
    "\241Ey! \241Ey! \241Ey!\000\000";

char lbl_80159600[12] = 
    "\241Aaaaaaah!\000\000";

char lbl_8015960C[28] = 
    "\241Deja eso! Estamos jugando.\000";

char lbl_80159628[15] = 
    "Eh... Bueno...\000";

char lbl_80159637[1] = 
    "\000";

char lbl_80159638[36] = 
    "Yo soy Whoosh. Y \351ste es Sparky.\000\000\000\000";

char lbl_8015965C[31] = 
    "Somos los mejores jugadores de\000";

char lbl_8015967B[1] = 
    "\000";

char lbl_8015967C[12] = 
    "por aqu\355.\000\000\000";

char lbl_80159688[31] = 
    "Vamos a seguir con este juego \000";

char lbl_801596A7[1] = 
    "\000";

char lbl_801596A8[29] = 
    "durante el partido de Frolf.\000";

char lbl_801596C5[3] = 
    "\000\000\000";

char lbl_801596C8[32] = 
    "... Es nuestro trabajo, \277sabes\?\000";

char lbl_801596E8[32] = 
    "\277Pod\351is jugar a videojuegos Y \000\000";

char lbl_80159708[19] = 
    "al Frolf a la vez\?\000";

char lbl_8015971B[1] = 
    "\000";

char lbl_8015971C[28] = 
    "Claro que s\355... \241perdedor!\000\000";

char lbl_80159738[40] = 
    "Oye Sparky... Ens\351\361ales lo bien que \000\000\000\000";

char lbl_80159760[28] = 
    "juegas a los videojuegos...\000";

char lbl_8015977C[32] = 
    "mientras haces tu S\372per Tiro.\000\000\000";

char lbl_8015979C[38] = 
    "Je, je, je. Ya ves... Somos la bomba.\000";

char lbl_801597C2[2] = 
    "\000\000";

char lbl_801597C4[20] = 
    "Oye, \277est\341s bien\?\000\000\000";

char lbl_801597D8[29] = 
    "Vaya, desde luego que es la \000";

char lbl_801597F5[3] = 
    "\000\000\000";

char lbl_801597F8[12] = 
    "\277Qu\351 pasa\?\000\000";

char lbl_80159804[31] = 
    "Oye, menos confianzas, chaval.\000";

char lbl_80159823[1] = 
    "\000";

char lbl_80159824[32] = 
    "La \372ltima vez metimos la pata y\000";

char lbl_80159844[28] = 
    "cometimos un peque\361o error.\000";

char lbl_80159860[23] = 
    "Cosa rara en nosotros.\000";

char lbl_80159877[1] = 
    "\000";

char lbl_80159878[40] = 
    "Pero ahora s\355 que te vamos a ense\361ar\000\000\000\000";

char lbl_801598A0[16] = 
    "su S\372per Tiro.\000\000";

char lbl_801598B0[32] = 
    "\241Vale! Observa con atenci\363n y \000\000";

char lbl_801598D0[25] = 
    "aprende de los maestros.\000";

char lbl_801598E9[3] = 
    "\000\000\000";

char lbl_801598EC[31] = 
    "Mejor me quito de su camino...\000";

char lbl_8015990B[1] = 
    "\000";

char lbl_8015990C[32] = 
    "\241Venga Sparky! \241Ens\351\361anos tu \000\000\000";

char lbl_8015992C[12] = 
    "S\372per Tiro!\000";

char lbl_80159938[36] = 
    "\277Eh\? \277Qu\351 ha pasado\? \277Has vencido\000\000\000";

char lbl_8015995C[24] = 
    "al gran jefe\? \241Guau!\000\000\000\000";

char lbl_80159974[24] = 
    "No aprender\341n nunca.\000\000\000\000";

char lbl_8015998C[16] = 
    "Eso est\341 claro.\000";

char lbl_8015999C[28] = 
    "\241Eh!... \241Hola! \277qu\351 tal\?\000\000\000\000";

char lbl_801599B8[20] = 
    "Vaya, no pasa nada.\000";

char lbl_801599CC[32] = 
    "Tendr\355a que mirar hacia d\363nde \000\000";

char lbl_801599EC[12] = 
    "apunta eso.\000";

char lbl_801599F8[28] = 
    "\277De d\363nde habr\341 sacado esas\000";

char lbl_80159A14[32] = 
    "No conf\355o en \351l. Ten cuidado,\000\000\000";

char lbl_80159A34[16] = 
    "Scooter. \277Vale\?\000";

char lbl_80159A44[28] = 
    "\241No lo hagas, por favor!\000\000\000\000";

char lbl_80159A60[32] = 
    "\277Se sabr\341 alg\372n rock and roll\? \000";

char lbl_80159A80[28] = 
    "Me pregunto qui\351n ser\341 mi \000\000";

char lbl_80159A9C[16] = 
    "pr\363ximo rival.\000\000";

char lbl_80159AAC[32] = 
    "\277C\363mo\? \241\277No hay m\341s rivales\?!\000\000\000";

char lbl_80159ACC[36] = 
    "\277Qu\351\? \277Les has vencido a todos\? \000\000\000\000";

char lbl_80159AF0[29] = 
    "Eso es porque yo te protejo.\000";

char lbl_80159B0D[3] = 
    "\000\000\000";

char lbl_80159B10[22] = 
    "Y ESO quiere decir...\000";

char lbl_80159B26[2] = 
    "\000\000";

char lbl_80159B28[24] = 
    "\241que soy el campe\363n!\000\000\000\000";

char lbl_80159B40[20] = 
    "\241S\355! \241Lo consegu\355!\000\000";

char lbl_80159B54[28] = 
    "\241Has Ganado! \241Has Ganado!\000\000\000";

char lbl_80159B70[23] = 
    "Venga, coge el premio \000";

char lbl_80159B87[1] = 
    "\000";

char lbl_80159B88[18] = 
    "Super-Ribbinite. \000";

char lbl_80159B9A[2] = 
    "\000\000";

char lbl_80159B9C[28] = 
    "\241Uy! Casi se me olvidaba.\000\000\000";

char lbl_80159BB8[28] = 
    "Perdone, \277me da mi premio \000\000";

char lbl_80159BD4[28] = 
    "Super-Ribbinite, por favor\?\000";

char lbl_80159BF0[24] = 
    "\241Porfa! \241Venga, venga!\000\000";

char lbl_80159C08[12] = 
    "\241Ooh, jefe!\000";

char lbl_80159C14[16] = 
    "\241Oye, chico!\000\000\000\000";

char lbl_80159C24[16] = 
    "\241Echa el freno!\000";

char lbl_80159C34[12] = 
    "\241Aaaaaah!\000\000\000";

char lbl_80159C40[36] = 
    "No est\341 mal... Me impresiona que\000\000\000\000";

char lbl_80159C64[28] = 
    "hayas llegado hasta aqu\355...\000";

char lbl_80159C80[36] = 
    "\241Pero todav\355a no se ha terminado!\000\000\000";

char lbl_80159CA4[28] = 
    "\241Soy tu contrincante final!\000";

char lbl_80159CC0[20] = 
    "Sorprendido, \241\277eh\?!\000";

char lbl_80159CD4[32] = 
    "\277A que pensabas que no era m\341s \000";

char lbl_80159CF4[28] = 
    "que una m\341quina de chicles\?\000";

char lbl_80159D10[20] = 
    "\241Es que LO ERES!\000\000\000\000";

char lbl_80159D24[36] = 
    "Resulta que soy el patrocinador de \000";

char lbl_80159D48[38] = 
    "este torneo, el honorable Gumbah-Goo.\000";

char lbl_80159D6E[2] = 
    "\000\000";

char lbl_80159D70[38] = 
    "Para mostrarle al mundo que YO soy el\000";

char lbl_80159D96[2] = 
    "\000\000";

char lbl_80159D98[25] = 
    "verdadero rey del Frolf,\000";

char lbl_80159DB1[3] = 
    "\000\000\000";

char lbl_80159DB4[28] = 
    "el aut\351ntico Ribbit King.\000\000\000";

char lbl_80159DD0[35] = 
    "Estaba esperando a que apareciese \000";

char lbl_80159DF3[1] = 
    "\000";

char lbl_80159DF4[24] = 
    "el rival m\341s fuerte.\000\000\000\000";

char lbl_80159E0C[28] = 
    "La \372nica forma de ganar es \000";

char lbl_80159E28[20] = 
    "derrot\341ndome A M\315.\000\000";

char lbl_80159E3C[16] = 
    "\241\277Lo pillas\?!\000\000\000";

char lbl_80159E4C[24] = 
    "\241\277Me est\341s escuchando\?!\000";

char lbl_80159E64[11] = 
    "Ey, eeh...\000";

char lbl_80159E6F[1] = 
    "\000";

char lbl_80159E70[16] = 
    "Devu\351lveme eso.\000";

char lbl_80159E80[36] = 
    "\311chale un vistazo a esto, Scooter.\000\000";

char lbl_80159EA4[28] = 
    "\277Un gran torneo de Frolf\?\000\000\000";

char lbl_80159EC0[25] = 
    "A ver... El premio es...\000";

char lbl_80159ED9[3] = 
    "\000\000\000";

char lbl_80159EDC[20] = 
    "\277Super-Ribbinite\?\000\000\000";

char lbl_80159EF0[20] = 
    "As\355 es, hijo m\355o.\000\000\000";

char lbl_80159F04[28] = 
    "Y por eso es que quiero que\000";

char lbl_80159F20[25] = 
    "compitas en este torneo.\000";

char lbl_80159F39[3] = 
    "\000\000\000";

char lbl_80159F3C[20] = 
    "Ve all\355 y gana...\000\000\000";

char lbl_80159F50[36] = 
    "... tr\341ete el Super-Ribbinite y...\000\000";

char lbl_80159F74[20] = 
    "\241Salva el planeta!\000\000";

char lbl_80159F88[12] = 
    "\277Qu\351eeeeee\?\000";

char lbl_80159F94[32] = 
    "\241Pero Majestad! \241Si yo no he \000\000\000";

char lbl_80159FB4[28] = 
    "jugado al Frolf en mi vida!\000";

char lbl_80159FD0[36] = 
    "\241Ni siquiera s\351 qu\351 es el Frolf!\000\000\000\000";

char lbl_80159FF4[37] = 
    "Le das a una rana con un martillo y \000";

char lbl_8015A019[3] = 
    "\000\000\000";

char lbl_8015A01C[40] = 
    "la lanzas por el aire. \241As\355 de simple!\000\000";

char lbl_8015A044[40] = 
    "Scooter... Eres el \372nico carpintero \000\000\000\000";

char lbl_8015A06C[17] = 
    "de este planeta.\000";

char lbl_8015A07D[3] = 
    "\000\000\000";

char lbl_8015A080[32] = 
    "Recon\363celo: nadie maneja el \000\000\000\000";

char lbl_8015A0A0[24] = 
    "martillo mejor que t\372.\000\000";

char lbl_8015A0B8[36] = 
    "Y por tanto, eso te convierte en...\000";

char lbl_8015A0DC[39] = 
    "el mejor jugador de Frolf del planeta.\000";

char lbl_8015A103[1] = 
    "\000";

char lbl_8015A104[40] = 
    "Lo siento, pero... \241Nunca le he dado \000\000\000";

char lbl_8015A12C[28] = 
    "a una rana con un martillo!\000";

char lbl_8015A148[17] = 
    "No te preocupes.\000";

char lbl_8015A159[3] = 
    "\000\000\000";

char lbl_8015A15C[36] = 
    "\241Te hemos comprado el mejor kit de\000\000";

char lbl_8015A180[36] = 
    "\"C\363mo jugar al Frolf\" del universo!\000";

char lbl_8015A1A4[12] = 
    "\241Hola hola!\000";

char lbl_8015A1B0[40] = 
    "Preg\372ntame lo que quieras sobre Frolf.\000\000";

char lbl_8015A1D8[36] = 
    "\241Alteza! \277Es o no es cierto que le \000";

char lbl_8015A1FC[28] = 
    "ped\355 el mejor kit de Frolf\?\000";

char lbl_8015A218[40] = 
    "\241Uf!... Perd\363n... Es que era muy caro.\000\000";

char lbl_8015A240[28] = 
    "Y \351ste estaba de oferta.\000\000\000\000";

char lbl_8015A25C[36] = 
    "\241Miserable! \241El futuro de nuestro \000\000";

char lbl_8015A280[24] = 
    "planeta est\341 en juego!\000\000";

char lbl_8015A298[18] = 
    "Escucha, Scooter.\000";

char lbl_8015A2AA[2] = 
    "\000\000";

char lbl_8015A2AC[36] = 
    "Presta atenci\363n a lo que Pickwick \000\000";

char lbl_8015A2D0[24] = 
    "te diga; y por favor...\000";

char lbl_8015A2E8[36] = 
    "\241Tr\341enos el Super-Ribbinite cueste\000\000";

char lbl_8015A30C[15] = 
    "lo que cueste!\000";

char lbl_8015A31B[1] = 
    "\000";

char lbl_8015A31C[12] = 
    "S\355, se\361or.\000\000";

char lbl_8015A328[18] = 
    "No metas la pata.\000";

char lbl_8015A33A[2] = 
    "\000\000";

char lbl_8015A33C[12] = 
    "\241No, se\361or!\000";

char lbl_8015A348[36] = 
    "\241Ey! \241Me lo estaba diciendo a m\355!\000\000\000";

char lbl_8015A36C[20] = 
    "\241Ah! \241Es Scooter!\000\000\000";

char lbl_8015A380[25] = 
    "Gracias por venir, hijo.\000";

char lbl_8015A399[3] = 
    "\000\000\000";

char lbl_8015A39C[32] = 
    "Pues... Ver\341s, tenemos un ...\000\000\000";

char lbl_8015A3BC[20] = 
    "peque\361o problema.\000\000\000";

char lbl_8015A3D0[24] = 
    "Ejem... Bien, es que...\000";

char lbl_8015A3E8[36] = 
    "\241Ay! \241Estamos perdidos! \241Perdidos!\000\000";

char lbl_8015A40C[24] = 
    "\241Es el fin, amigo m\355o!\000\000";

char lbl_8015A424[20] = 
    "\241Desp\355dete de todo!\000";

char lbl_8015A438[12] = 
    "\241Alteza!\000\000\000\000";

char lbl_8015A444[24] = 
    "Ser\351 franco, Scooter.\000\000\000";

char lbl_8015A45C[29] = 
    "Por desgracia, una banda de \000";

char lbl_8015A479[3] = 
    "\000\000\000";

char lbl_8015A47C[30] = 
    "forajidos, los Oinka-Trons...\000";

char lbl_8015A49A[2] = 
    "\000\000";

char lbl_8015A49C[36] = 
    "est\341 invadiendo nuestro planeta.\000\000\000\000";

char lbl_8015A4C0[20] = 
    "\277Qu\351\? \277Invasores\?\000\000\000";

char lbl_8015A4D4[36] = 
    "Los Oinka-Trons est\341n intentando\000\000\000\000";

char lbl_8015A4F8[21] = 
    "hablar con nosotros.\000";

char lbl_8015A50D[3] = 
    "\000\000\000";

char lbl_8015A510[12] = 
    "\241Bueno! \000\000\000\000";

char lbl_8015A51C[36] = 
    "\277Tienes listo eso que te pedimos\?\000\000\000";

char lbl_8015A540[32] = 
    "Escucha con atenci\363n, ni se te \000";

char lbl_8015A560[24] = 
    "ocurra ignorarme a M\315,\000\000";

char lbl_8015A578[32] = 
    "al honorable Capit\341n Oinka, \000\000\000\000";

char lbl_8015A598[28] = 
    "rey del planeta Oinka-Tron.\000";

char lbl_8015A5B4[32] = 
    "Cuidado: si fallas, esto es lo \000";

char lbl_8015A5D4[16] = 
    "que ocurrir\341.\000\000\000";

char lbl_8015A5E4[12] = 
    "\277Lo coges\?\000\000";

char lbl_8015A5F0[33] = 
    "Vale. Pues si no quieres que tu \000";

char lbl_8015A611[3] = 
    "\000\000\000";

char lbl_8015A614[39] = 
    "precioso planeta vuele en mil pedazos,\000";

char lbl_8015A63B[1] = 
    "\000";

char lbl_8015A63C[34] = 
    "te recomiendo que me traigas ese \000";

char lbl_8015A65E[2] = 
    "\000\000";

char lbl_8015A660[32] = 
    "ya-sabes-qu\351 inmediatamente.\000\000\000\000";

char lbl_8015A680[36] = 
    "Es horrible. \241Horrible! \277Qu\351 vamos \000";

char lbl_8015A6A4[40] = 
    "a hacer\? Te lo dije, \241estamos perdidos!\000";

char lbl_8015A6CC[40] = 
    "Mmm... No lo pillo. \277Qu\351 es eso tan \000\000\000\000";

char lbl_8015A6F4[40] = 
    "especial que quiere el Capit\341n Oinka\?\000\000\000";

char lbl_8015A71C[28] = 
    "\277Eh\? \277La Play Box Advanced\?\000";

char lbl_8015A738[35] = 
    "No. Lo que realmente quiere es el \000";

char lbl_8015A75B[1] = 
    "\000";

char lbl_8015A75C[38] = 
    "manual completo de \"Pistas y trucos\" \000";

char lbl_8015A782[2] = 
    "\000\000";

char lbl_8015A784[40] = 
    "para el videojuego \"Mega-Zapper-Men 2\".\000";

char lbl_8015A7AC[40] = 
    "\277Qu\351\? \241\277Nos quieres invadir solo por\000\000\000\000";

char lbl_8015A7D4[38] = 
    "Scooter... Eres el mejor jugador del \000";

char lbl_8015A7FA[2] = 
    "\000\000";

char lbl_8015A7FC[9] = 
    "planeta.\000";

char lbl_8015A805[3] = 
    "\000\000\000";

char lbl_8015A808[36] = 
    "Por favor... Descubre c\363mo ganar a \000";

char lbl_8015A82C[11] = 
    "este juego\000";

char lbl_8015A837[1] = 
    "\000";

char lbl_8015A838[32] = 
    "y as\355 poder darle al Capit\341n \000\000\000";

char lbl_8015A858[36] = 
    "Oinka la gu\355a de \"Pistas y trucos\".\000";

char lbl_8015A87C[16] = 
    "Bueno, no s\351...\000";

char lbl_8015A88C[30] = 
    "Mega-Zapper es un juego muy, \000";

char lbl_8015A8AA[2] = 
    "\000\000";

char lbl_8015A8AC[16] = 
    "muy dif\355cil.\000\000\000\000";

char lbl_8015A8BC[32] = 
    "He jugado muchas veces, pero...\000";

char lbl_8015A8DC[28] = 
    "\241Noooo! \241No me digas eso!\000\000\000";

char lbl_8015A8F8[28] = 
    "\241No se preocupe, Majestad!\000\000";

char lbl_8015A914[30] = 
    "Suelo tener ideas muy buenas.\000";

char lbl_8015A932[2] = 
    "\000\000";

char lbl_8015A934[37] = 
    "Si mal no recuerdo, Sparky y Whoosh \000";

char lbl_8015A959[3] = 
    "\000\000\000";

char lbl_8015A95C[39] = 
    "tienen un manual de \"Pistas y trucos\".\000";

char lbl_8015A983[1] = 
    "\000";

char lbl_8015A984[42] = 
    "Tenemos todas las \"Pistas y trucos\" para \000";

char lbl_8015A9AE[2] = 
    "\000\000";

char lbl_8015A9B0[40] = 
    "Mega-Zapper-Men 2. \277Quieres comprarlas\?\000";

char lbl_8015A9D8[32] = 
    "No te preocupes; d\351jamelo a m\355.\000";

char lbl_8015A9F8[32] = 
    "Voy a ir all\355 y conseguirlas\000\000\000\000";

char lbl_8015AA18[12] = 
    "para usted.\000";

char lbl_8015AA24[16] = 
    "\241Estupendo! \000\000\000\000";

char lbl_8015AA34[27] = 
    "Contamos contigo, Scooter.\000";

char lbl_8015AA4F[1] = 
    "\000";

char lbl_8015AA50[20] = 
    "\241Picwick! Ven aqu\355.\000";

char lbl_8015AA64[24] = 
    "\241Oh, lo siento mucho!\000\000\000";

char lbl_8015AA7C[43] = 
    "Bueno, volvamos al entrenamiento intensivo\000";

char lbl_8015AAA7[1] = 
    "\000";

char lbl_8015AAA8[12] = 
    "de Frolf...\000";

char lbl_8015AAB4[33] = 
    "Derrotar a Sparky va a ser duro.\000";

char lbl_8015AAD5[3] = 
    "\000\000\000";

char lbl_8015AAD8[16] = 
    "\241Vamos all\341!\000\000\000\000";

char lbl_8015AAE8[24] = 
    "\241Vaya! Hemos perdido.\000\000\000";

char lbl_8015AB00[20] = 
    "\241Lo conseguimos!\000\000\000\000";

char lbl_8015AB14[16] = 
    "Esto... Perd\363n.\000";

char lbl_8015AB24[40] = 
    "Necesito una copia de \"Pistas y trucos\"\000";

char lbl_8015AB4C[24] = 
    "para Mega-Zapper-Men 2.\000";

char lbl_8015AB64[28] = 
    "\277Me puedes vender la tuya\?\000\000";

char lbl_8015AB80[32] = 
    "\277Qu\351\? \277\"Pistas y trucos\" para \000\000";

char lbl_8015ABA0[22] = 
    "Un juego tan antiguo\?\000";

char lbl_8015ABB6[2] = 
    "\000\000";

char lbl_8015ABB8[30] = 
    "Bueno... Tuvimos una copia...\000";

char lbl_8015ABD6[2] = 
    "\000\000";

char lbl_8015ABD8[29] = 
    "pero nos cansamos de ella y \000";

char lbl_8015ABF5[3] = 
    "\000\000\000";

char lbl_8015ABF8[12] = 
    "la tiramos.\000";

char lbl_8015AC04[20] = 
    "\241\277Qu\351\?! \241Oh, no!\000\000\000\000";

char lbl_8015AC18[24] = 
    "\241\277Y ahora qu\351 hacemos\?!\000";

char lbl_8015AC30[32] = 
    "\277Qu\351 no me hab\351is tra\355do las\000\000\000\000";

char lbl_8015AC50[19] = 
    "\"Pistas y trucos\"\?\000";

char lbl_8015AC63[1] = 
    "\000";

char lbl_8015AC64[30] = 
    "Mi paciencia se ha agotado...\000";

char lbl_8015AC82[2] = 
    "\000\000";

char lbl_8015AC84[36] = 
    "\241Es hora de la \"Venganza de Oinka\"!\000";

char lbl_8015ACA8[16] = 
    "\241Lo consegu\355!\000\000\000";

char lbl_8015ACB8[32] = 
    " \241Termin\351 todos los niveles!\000\000\000\000";

char lbl_8015ACD8[40] = 
    "\241Ey! Al final lo consegu\355, Scooter. \000\000\000\000";

char lbl_8015AD00[24] = 
    "Gan\351 el Mega-Zapper.\000\000\000\000";

char lbl_8015AD18[12] = 
    "\277De verdad\?\000";

char lbl_8015AD24[24] = 
    "\241S\355! Fue muy divertido.\000";

char lbl_8015AD3C[20] = 
    "\241Ey! \241Es verdad! \000\000\000";

char lbl_8015AD50[30] = 
    "Terminaste todos los niveles.\000";

char lbl_8015AD6E[2] = 
    "\000\000";

char lbl_8015AD70[28] = 
    "\241Bravo! \241Lo conseguiste! \000\000\000";

char lbl_8015AD8C[28] = 
    "Nos has salvado. Y ahora...\000";

char lbl_8015ADA8[16] = 
    "V\341monos a casa.\000";

char lbl_8015ADB8[12] = 
    "\241Caray! \000\000\000\000";

char lbl_8015ADC4[36] = 
    "Me pregunto de qu\351 IBA todo esto.\000\000\000";

char lbl_8015ADE8[36] = 
    "\277Qui\351n quiere un viejo manual de\000\000\000\000";

char lbl_8015AE0C[33] = 
    "Puede que el chico cesta juegue \000";

char lbl_8015AE2D[3] = 
    "\000\000\000";

char lbl_8015AE30[16] = 
    "mejor que yo...\000";

char lbl_8015AE40[28] = 
    "\277Qu\351\? \277Te has vuelto loco\? \000";

char lbl_8015AE5C[16] = 
    "\277Mejor que T\332\?\000\000";

char lbl_8015AE6C[12] = 
    "\241Qu\351 va!\000\000\000\000";

char lbl_8015AE78[28] = 
    "Jo, t\355o. \241Soy un PERDEDOR!\000\000";

char lbl_8015AE94[13] = 
    "El objeto...\000";

char lbl_8015AEA1[3] = 
    "\000\000\000";

char lbl_8015AEA4[14] = 
    "Lo siento... \000";

char lbl_8015AEB2[2] = 
    "\000\000";

char lbl_8015AEB4[27] = 
    "Otra vez estoy sin cuerda.\000";

char lbl_8015AECF[1] = 
    "\000";

char lbl_8015AED0[28] = 
    "Este objeto especial es... \000";

char lbl_8015AEEC[19] = 
    "Espera un momento.\000";

char lbl_8015AEFF[1] = 
    "\000";

char lbl_8015AF00[32] = 
    "\241Me has vuelto a dar demasiada\000\000";

char lbl_8015AF20[36] = 
    "cuerda! Creo que voy a.... \241Ahh!\000\000\000\000";

char lbl_8015AF44[29] = 
    "Pensabas que iba a aprender.\000";

char lbl_8015AF61[3] = 
    "\000\000\000";

char lbl_8015AF64[17] = 
    "C'est Scooter ! \000";

char lbl_8015AF75[3] = 
    "\000\000\000";

char lbl_8015AF78[20] = 
    "Merci d'\352tre venu.\000\000";

char lbl_8015AF8C[25] = 
    "Vous avez besoin de moi,\000";

char lbl_8015AFA5[3] = 
    "\000\000\000";

char lbl_8015AFA8[12] = 
    "Majest\351 \?\000\000\000";

char lbl_8015AFB4[28] = 
    "Eh bien, \340 vrai dire, on a\000\000";

char lbl_8015AFD0[20] = 
    "un petit probl\350me.\000\000";

char lbl_8015AFE4[25] = 
    "Heu, comment dire, heu, \000";

char lbl_8015AFFD[3] = 
    "\000\000\000";

char lbl_8015B000[11] = 
    "tu vois...\000";

char lbl_8015B00B[1] = 
    "\000";

char lbl_8015B00C[28] = 
    "C'est fini, tout est fini. \000";

char lbl_8015B028[21] = 
    "Nous sommes perdus !\000";

char lbl_8015B03D[3] = 
    "\000\000\000";

char lbl_8015B040[32] = 
    "Cette plan\350te va dispara\356tre !\000\000";

char lbl_8015B060[30] = 
    "Il n'y aura plus de vie ici !\000";

char lbl_8015B07E[2] = 
    "\000\000";

char lbl_8015B080[12] = 
    "Majest\351 !\000\000\000";

char lbl_8015B08C[15] = 
    "Soyons francs.\000";

char lbl_8015B09B[1] = 
    "\000";

char lbl_8015B09C[16] = 
    "Nos r\351serves de\000";

char lbl_8015B0AC[31] = 
    "fondent comme neige au soleil.\000";

char lbl_8015B0CB[1] = 
    "\000";

char lbl_8015B0CC[10] = 
    "Comment \?\000";

char lbl_8015B0D6[2] = 
    "\000\000";

char lbl_8015B0D8[34] = 
    "Tu veux dire LA Super-Ribbinite \?\000";

char lbl_8015B0FA[2] = 
    "\000\000";

char lbl_8015B0FC[32] = 
    "La source de toute \351nergie sur\000\000";

char lbl_8015B11C[24] = 
    " notre belle plan\350te.\000\000\000";

char lbl_8015B134[28] = 
    "On pourrait m\352me l'appeler\000\000";

char lbl_8015B150[23] = 
    "\"la vie de Hippitron\".\000";

char lbl_8015B167[1] = 
    "\000";

char lbl_8015B168[11] = 
    "Regardez !\000";

char lbl_8015B173[1] = 
    "\000";

char lbl_8015B174[12] = 
    "Arr\352te !\000\000\000\000";

char lbl_8015B180[28] = 
    "Je ne veux pas voir \347a ! \000\000\000";

char lbl_8015B19C[28] = 
    "Dis-moi, o\371 en est le taux \000";

char lbl_8015B1B8[32] = 
    "de Super-Ribbinite \340 pr\351sent \?\000\000";

char lbl_8015B1D8[12] = 
    "Il est bas.\000";

char lbl_8015B1E4[36] = 
    "Et il n'arr\352te pas de diminuer !\000\000\000\000";

char lbl_8015B208[36] = 
    "C'est un d\351sastre ! A ce rythme-l\340,\000";

char lbl_8015B22C[32] = 
    "nous n'en aurons bien\364t plus.\000\000\000";

char lbl_8015B24C[30] = 
    "Ce sera la fin de notre jolie\000";

char lbl_8015B26A[2] = 
    "\000\000";

char lbl_8015B26C[12] = 
    "plan\350te...\000\000";

char lbl_8015B278[32] = 
    "Arr\352te ! C'est trop affreux !\000\000\000";

char lbl_8015B298[27] = 
    "Eh bien, tu vois, Scooter,\000";

char lbl_8015B2B3[1] = 
    "\000";

char lbl_8015B2B4[28] = 
    "le seul moyen de sauver la \000";

char lbl_8015B2D0[32] = 
    "est de la r\351approvisionner en \000\000";

char lbl_8015B2F0[17] = 
    "Super-Ribbinite.\000";

char lbl_8015B301[3] = 
    "\000\000\000";

char lbl_8015B304[31] = 
    "C'est pourquoi nous avons une \000";

char lbl_8015B323[1] = 
    "\000";

char lbl_8015B324[36] = 
    "toute petite faveur \340 te demander.\000\000";

char lbl_8015B348[32] = 
    "Arr\352te ce que tu es en train \000\000\000";

char lbl_8015B368[10] = 
    "de faire,\000";

char lbl_8015B372[2] = 
    "\000\000";

char lbl_8015B374[23] = 
    "et va nous chercher de\000";

char lbl_8015B38B[1] = 
    "\000";

char lbl_8015B38C[40] = 
    "la Super-Ribbinite ! S'il te pla\356t \?!\000\000\000";

char lbl_8015B3B4[28] = 
    "Qu'est-ce qui t'inqui\350te \?\000\000";

char lbl_8015B3D0[19] = 
    "Je suis avec toi !\000";

char lbl_8015B3E3[1] = 
    "\000";

char lbl_8015B3E4[21] = 
    "La Super-Ribbinite \?\000";

char lbl_8015B3F9[3] = 
    "\000\000\000";

char lbl_8015B3FC[34] = 
    "Je ne sais pas si j'en trouverai.\000";

char lbl_8015B41E[2] = 
    "\000\000";

char lbl_8015B420[16] = 
    "Ca va \352tre dur.\000";

char lbl_8015B430[28] = 
    "Tu peux le faire, Scooter !\000";

char lbl_8015B44C[37] = 
    "Pour cette mission, il faudra que tu\000";

char lbl_8015B471[3] = 
    "\000\000\000";

char lbl_8015B474[20] = 
    "apprennes le Grolf.\000";

char lbl_8015B488[22] = 
    "Bon ! Je m'en occupe.\000";

char lbl_8015B49E[2] = 
    "\000\000";

char lbl_8015B4A0[16] = 
    "Nous voil\340 !\000\000\000\000";

char lbl_8015B4B0[44] = 
    "Notre premi\350re destination : Ribbetopia.\000\000\000\000";

char lbl_8015B4DC[15] = 
    "Atterrissons !\000";

char lbl_8015B4EB[1] = 
    "\000";

char lbl_8015B4EC[11] = 
    "D'accord !\000";

char lbl_8015B4F7[1] = 
    "\000";

char lbl_8015B4F8[33] = 
    "Et maintenant, jouons au Grolf !\000";

char lbl_8015B519[3] = 
    "\000\000\000";

char lbl_8015B51C[11] = 
    "Au fait...\000";

char lbl_8015B527[1] = 
    "\000";

char lbl_8015B528[32] = 
    "...je crois qu'on s'est tromp\351s\000";

char lbl_8015B548[12] = 
    "d'endroit !\000";

char lbl_8015B554[10] = 
    "Au fait..\000";

char lbl_8015B55E[2] = 
    "\000\000";

char lbl_8015B560[24] = 
    "Qui es-tu, exactement \?\000";

char lbl_8015B578[26] = 
    "Moi \? Un arbitre, voyons.\000";

char lbl_8015B592[2] = 
    "\000\000";

char lbl_8015B594[33] = 
    "Mais enfin, tous tes adversaires\000";

char lbl_8015B5B5[3] = 
    "\000\000\000";

char lbl_8015B5B8[14] = 
    "t'attendent !\000";

char lbl_8015B5C6[2] = 
    "\000\000";

char lbl_8015B5C8[35] = 
    "Donnons le coup d'envoi du tournoi\000";

char lbl_8015B5EB[1] = 
    "\000";

char lbl_8015B5EC[11] = 
    "de Grolf !\000";

char lbl_8015B5F7[1] = 
    "\000";

char lbl_8015B5F8[13] = 
    "Un arbitre \?\000";

char lbl_8015B605[3] = 
    "\000\000\000";

char lbl_8015B608[37] = 
    "Ils sont toujours aussi effrayants \?\000";

char lbl_8015B62D[3] = 
    "\000\000\000";

char lbl_8015B630[28] = 
    "Je ne lui fais pas vraiment\000";

char lbl_8015B64C[11] = 
    "confiance.\000";

char lbl_8015B657[1] = 
    "\000";

char lbl_8015B658[24] = 
    "Il cache quelque chose.\000";

char lbl_8015B670[25] = 
    "Tous dans la Grolfette !\000";

char lbl_8015B689[3] = 
    "\000\000\000";

char lbl_8015B68C[16] = 
    "Vite ! Filons !\000";

char lbl_8015B69C[10] = 
    "On y va \?\000";

char lbl_8015B6A6[2] = 
    "\000\000";

char lbl_8015B6A8[19] = 
    "Jamais ! Regarde !\000";

char lbl_8015B6BB[1] = 
    "\000";

char lbl_8015B6BC[17] = 
    "Il est bizarre !\000";

char lbl_8015B6CD[3] = 
    "\000\000\000";

char lbl_8015B6D0[26] = 
    "Au moins, je ne suis pas \000";

char lbl_8015B6EA[2] = 
    "\000\000";

char lbl_8015B6EC[27] = 
    "un panier de pique-nique !\000";

char lbl_8015B707[1] = 
    "\000";

char lbl_8015B708[19] = 
    "AIE ! J'ai perdu !\000";

char lbl_8015B71B[1] = 
    "\000";

char lbl_8015B71C[9] = 
    "Scooter,\000";

char lbl_8015B725[3] = 
    "\000\000\000";

char lbl_8015B728[30] = 
    "tu es notre nouveau champion,\000";

char lbl_8015B746[2] = 
    "\000\000";

char lbl_8015B748[27] = 
    "notre nouveau Ribbit King.\000";

char lbl_8015B763[1] = 
    "\000";

char lbl_8015B764[9] = 
    "Hourra !\000";

char lbl_8015B76D[3] = 
    "\000\000\000";

char lbl_8015B770[32] = 
    "F\351licitations, tu as gagn\351 !\000\000\000\000";

char lbl_8015B790[32] = 
    "La coupe de Grolf est \340 toi.\000\000\000\000";

char lbl_8015B7B0[30] = 
    "Scooter, la Super-Ribbinite !\000";

char lbl_8015B7CE[2] = 
    "\000\000";

char lbl_8015B7D0[31] = 
    "Bon, c'est quoi le vrai prix \?\000";

char lbl_8015B7EF[1] = 
    "\000";

char lbl_8015B7F0[24] = 
    "De la Super-Ribbinite \?\000";

char lbl_8015B808[11] = 
    "Du calme !\000";

char lbl_8015B813[1] = 
    "\000";

char lbl_8015B814[9] = 
    "Par ici.\000";

char lbl_8015B81D[3] = 
    "\000\000\000";

char lbl_8015B820[13] = 
    "C'est tout \?\000";

char lbl_8015B82D[3] = 
    "\000\000\000";

char lbl_8015B830[24] = 
    "C'est une plaisanterie.\000";

char lbl_8015B848[41] = 
    "Pas du tout. Tu crois que je t'arnaque \?\000";

char lbl_8015B871[3] = 
    "\000\000\000";

char lbl_8015B874[25] = 
    "Ne te moque pas de moi !\000";

char lbl_8015B88D[3] = 
    "\000\000\000";

char lbl_8015B890[24] = 
    "Mais regarde ! C'est de\000";

char lbl_8015B8A8[40] = 
    "la m\352me taille que sur cette image !\000\000\000\000";

char lbl_8015B8D0[12] = 
    "Peut-\352tre !\000";

char lbl_8015B8DC[25] = 
    "Je ne suis pas avec toi.\000";

char lbl_8015B8F5[3] = 
    "\000\000\000";

char lbl_8015B8F8[39] = 
    "On est dans de beaux draps, pas vrai \?\000";

char lbl_8015B91F[1] = 
    "\000";

char lbl_8015B920[33] = 
    "Qu'est-ce qu'on va dire au roi \?\000";

char lbl_8015B941[3] = 
    "\000\000\000";

char lbl_8015B944[36] = 
    "Il va falloir lui dire la v\351rit\351.\000\000\000";

char lbl_8015B968[25] = 
    "Est-ce qu'on peut sauver\000";

char lbl_8015B981[3] = 
    "\000\000\000";

char lbl_8015B984[24] = 
    "la plan\350te Ribbitron\000\000\000\000";

char lbl_8015B99C[27] = 
    "avec un tout petit morceau\000";

char lbl_8015B9B7[1] = 
    "\000";

char lbl_8015B9B8[32] = 
    "de Super-Ribbinite comme \347a \?\000\000\000";

char lbl_8015B9D8[38] = 
    "Jamais de la vie ! Il faut qu'il soit\000";

char lbl_8015B9FE[2] = 
    "\000\000";

char lbl_8015BA00[44] = 
    "au moins dix fois plus grand que celui-l\340.\000\000";

char lbl_8015BA2C[23] = 
    "Tu as dit \"dix fois\" \?\000";

char lbl_8015BA43[1] = 
    "\000";

char lbl_8015BA44[15] = 
    "Oui. Dix fois.\000";

char lbl_8015BA53[1] = 
    "\000";

char lbl_8015BA54[11] = 
    "Dix fois \?\000";

char lbl_8015BA5F[1] = 
    "\000";

char lbl_8015BA60[17] = 
    "Le Big 10 Bang !\000";

char lbl_8015BA71[3] = 
    "\000\000\000";

char lbl_8015BA74[32] = 
    "Il doit bien \352tre l\340-dedans.\000\000\000\000";

char lbl_8015BA94[10] = 
    "Je l'ai !\000";

char lbl_8015BA9E[2] = 
    "\000\000";

char lbl_8015BAA0[32] = 
    "Une fois qu'on l'aura utilis\351,\000\000";

char lbl_8015BAC0[20] = 
    "on sera sauv\351s !\000\000\000\000";

char lbl_8015BAD4[21] = 
    "Hourra ! Ca marche !\000";

char lbl_8015BAE9[3] = 
    "\000\000\000";

char lbl_8015BAEC[32] = 
    "Chouette ! Il y a de l'espoir !\000";

char lbl_8015BB0C[36] = 
    "Et maintenant, la derni\350re \351tape !\000\000";

char lbl_8015BB30[13] = 
    "Pas encore !\000";

char lbl_8015BB3D[3] = 
    "\000\000\000";

char lbl_8015BB40[36] = 
    "Tu n'aurais pas d\373 l'activer ici !\000\000";

char lbl_8015BB64[16] = 
    "GROSSE erreur !\000";

char lbl_8015BB74[16] = 
    "Ca m'\351crase !\000\000\000";

char lbl_8015BB84[24] = 
    "Il n'y a pas de place !\000";

char lbl_8015BB9C[26] = 
    "Je ne peux pas respirer !\000";

char lbl_8015BBB6[2] = 
    "\000\000";

char lbl_8015BBB8[33] = 
    "Alors c'est TOI mon adversaire !\000";

char lbl_8015BBD9[3] = 
    "\000\000\000";

char lbl_8015BBDC[21] = 
    "Je fais du KUNG FU !\000";

char lbl_8015BBF1[3] = 
    "\000\000\000";

char lbl_8015BBF4[26] = 
    "on ne joue pas au Grolf \?\000";

char lbl_8015BC0E[2] = 
    "\000\000";

char lbl_8015BC10[10] = 
    "Attends !\000";

char lbl_8015BC1A[2] = 
    "\000\000";

char lbl_8015BC1C[33] = 
    "Enfin ! L'heure de ma revanche !\000";

char lbl_8015BC3D[3] = 
    "\000\000\000";

char lbl_8015BC40[22] = 
    "C'est juste un panda.\000";

char lbl_8015BC56[2] = 
    "\000\000";

char lbl_8015BC58[19] = 
    "\"Juste un panda\" \?\000";

char lbl_8015BC6B[1] = 
    "\000";

char lbl_8015BC6C[22] = 
    "Tu devrais trembler !\000";

char lbl_8015BC82[2] = 
    "\000\000";

char lbl_8015BC84[25] = 
    "Je ne peux pas respirer,\000";

char lbl_8015BC9D[3] = 
    "\000\000\000";

char lbl_8015BCA0[28] = 
    "il n'y a pas d'oxyg\350ne !\000\000\000\000";

char lbl_8015BCBC[15] = 
    "Si, il y en a.\000";

char lbl_8015BCCB[1] = 
    "\000";

char lbl_8015BCCC[14] = 
    "Je le savais.\000";

char lbl_8015BCDA[2] = 
    "\000\000";

char lbl_8015BCDC[19] = 
    "Il n'y a personne.\000";

char lbl_8015BCEF[1] = 
    "\000";

char lbl_8015BCF0[35] = 
    "Comment oses-tu me marcher dessus,\000";

char lbl_8015BD13[1] = 
    "\000";

char lbl_8015BD14[10] = 
    "chameau \?\000";

char lbl_8015BD1E[2] = 
    "\000\000";

char lbl_8015BD20[38] = 
    "Je joue contre un morveux comme toi \?\000";

char lbl_8015BD46[2] = 
    "\000\000";

char lbl_8015BD48[44] = 
    "Je ne suis pas petit. Je suis \340 la taille \000\000";

char lbl_8015BD74[44] = 
    "du d\351fi. Aide-moi, maintenant, d'accord \?\000\000\000";

char lbl_8015BDA0[21] = 
    "Regarde et apprends.\000";

char lbl_8015BDB5[3] = 
    "\000\000\000";

char lbl_8015BDB8[34] = 
    "Ca rend tout dix fois plus grand.\000";

char lbl_8015BDDA[2] = 
    "\000\000";

char lbl_8015BDDC[22] = 
    "C'est un Big 10 Bang.\000";

char lbl_8015BDF2[2] = 
    "\000\000";

char lbl_8015BDF4[27] = 
    "Ca marche aussi pour toi \?\000";

char lbl_8015BE0F[1] = 
    "\000";

char lbl_8015BE10[26] = 
    "Vise-moi et actionne-le !\000";

char lbl_8015BE2A[2] = 
    "\000\000";

char lbl_8015BE2C[12] = 
    "Comme \347a \?\000\000";

char lbl_8015BE38[12] = 
    "C'est bien.\000";

char lbl_8015BE44[35] = 
    "Maintenant, je suis MECHAAAAANNT !\000";

char lbl_8015BE67[1] = 
    "\000";

char lbl_8015BE68[23] = 
    "Attention, Gros pied !\000";

char lbl_8015BE7F[1] = 
    "\000";

char lbl_8015BE80[20] = 
    "Te voil\340 encore,\000\000\000\000";

char lbl_8015BE94[28] = 
    "\340 marcher sur les gens !\000\000\000\000";

char lbl_8015BEB0[28] = 
    "Vraiment \? Alors prends \347a.\000";

char lbl_8015BECC[22] = 
    "Je m'occupe de Papou,\000";

char lbl_8015BEE2[2] = 
    "\000\000";

char lbl_8015BEE4[16] = 
    "toi de P\351p\351.\000\000\000\000";

char lbl_8015BEF4[24] = 
    "A vos marques, pr\352ts...\000";

char lbl_8015BF0C[23] = 
    "C'est l'heure du tee !\000";

char lbl_8015BF23[1] = 
    "\000";

char lbl_8015BF24[18] = 
    "Trois contre un \?\000";

char lbl_8015BF36[2] = 
    "\000\000";

char lbl_8015BF38[21] = 
    "Ce n'est pas juste !\000";

char lbl_8015BF4D[3] = 
    "\000\000\000";

char lbl_8015BF50[20] = 
    "Je suis ext\351nu\351e !\000\000";

char lbl_8015BF64[28] = 
    "on se fait un petit Grolf \?\000";

char lbl_8015BF80[34] = 
    "Je ferais bien une petite sieste.\000";

char lbl_8015BFA2[2] = 
    "\000\000";

char lbl_8015BFA4[15] = 
    "Bon, j'y vais.\000";

char lbl_8015BFB3[1] = 
    "\000";

char lbl_8015BFB4[16] = 
    "Je suis pr\352te.\000\000";

char lbl_8015BFC4[36] = 
    "Elle devrait manger ses \351pinards.\000\000\000";

char lbl_8015BFE8[17] = 
    "Pas toi encore !\000";

char lbl_8015BFF9[3] = 
    "\000\000\000";

char lbl_8015BFFC[28] = 
    "Non, je suis ton adversaire\000";

char lbl_8015C018[15] = 
    "cette fois-ci.\000";

char lbl_8015C027[1] = 
    "\000";

char lbl_8015C028[21] = 
    "Allez, c'est parti !\000";

char lbl_8015C03D[3] = 
    "\000\000\000";

char lbl_8015C040[38] = 
    "Je t'ai dit que tu jouais contre moi.\000";

char lbl_8015C066[2] = 
    "\000\000";

char lbl_8015C068[36] = 
    "Et je suis mille fois plus fort que\000";

char lbl_8015C08C[28] = 
    "cette poup\351e toute us\351e !\000\000\000";

char lbl_8015C0A8[20] = 
    "Comment \347a \"us\351e\" \?\000";

char lbl_8015C0BC[32] = 
    "Je suis surmen\351e, c'est tout !\000\000";

char lbl_8015C0DC[25] = 
    "Vois les choses en face,\000";

char lbl_8015C0F5[3] = 
    "\000\000\000";

char lbl_8015C0F8[28] = 
    "tu es une princesse \340 plat.\000";

char lbl_8015C114[24] = 
    "Arr\352te de m'\351nerver !\000\000\000";

char lbl_8015C12C[24] = 
    "Tu m\351rites une baffe !\000\000";

char lbl_8015C144[13] = 
    "Ca fait mal.\000";

char lbl_8015C151[3] = 
    "\000\000\000";

char lbl_8015C154[27] = 
    "C'est bien fait pour toi !\000";

char lbl_8015C16F[1] = 
    "\000";

char lbl_8015C170[24] = 
    "C'est vraiment bizarre.\000";

char lbl_8015C188[20] = 
    "Je t'ai fait peur \?\000";

char lbl_8015C19C[10] = 
    "Un peu...\000";

char lbl_8015C1A6[2] = 
    "\000\000";

char lbl_8015C1A8[28] = 
    "Je rigole. Pr\352t \340 jouer \?\000\000\000";

char lbl_8015C1C4[28] = 
    "Je n'ai pas pu r\351sister !\000\000\000";

char lbl_8015C1E0[10] = 
    "Bonjour \?\000";

char lbl_8015C1EA[2] = 
    "\000\000";

char lbl_8015C1EC[32] = 
    "Mon ressort n'est pas remont\351.\000\000";

char lbl_8015C20C[29] = 
    "Tu pourrais me le remonter \?\000";

char lbl_8015C229[3] = 
    "\000\000\000";

char lbl_8015C22C[14] = 
    "Ton ressort \?\000";

char lbl_8015C23A[2] = 
    "\000\000";

char lbl_8015C23C[20] = 
    "Ca va comme \347a \?\000\000\000\000";

char lbl_8015C250[24] = 
    "Tu l'as trop remont\351 !\000\000";

char lbl_8015C268[33] = 
    "Attention, je vais toucher le...\000";

char lbl_8015C289[3] = 
    "\000\000\000";

char lbl_8015C28C[9] = 
    "Encore !\000";

char lbl_8015C295[3] = 
    "\000\000\000";

char lbl_8015C298[11] = 
    "A l'aide !\000";

char lbl_8015C2A3[1] = 
    "\000";

char lbl_8015C2A4[37] = 
    "Il faut encore remonter mon ressort.\000";

char lbl_8015C2C9[3] = 
    "\000\000\000";

char lbl_8015C2CC[40] = 
    "Ca ne te d\351rangerait pas de le faire \?\000\000";

char lbl_8015C2F4[26] = 
    "Super ! Je me sens bien !\000";

char lbl_8015C30E[2] = 
    "\000\000";

char lbl_8015C310[27] = 
    "Tu es un vrai ami ! Merci.\000";

char lbl_8015C32B[1] = 
    "\000";

char lbl_8015C32C[22] = 
    "Qu'est-ce que c'est \?\000";

char lbl_8015C342[2] = 
    "\000\000";

char lbl_8015C344[24] = 
    "Quel \351tait ce bruit \?\000\000\000";

char lbl_8015C35C[26] = 
    "Heu...rien, rien du tout.\000";

char lbl_8015C376[2] = 
    "\000\000";

char lbl_8015C378[16] = 
    "C'est dr\364le,\000\000\000\000";

char lbl_8015C388[44] = 
    "j'aurais jur\351 avoir entendu quelque chose.\000\000";

char lbl_8015C3B4[27] = 
    "Tu t'imagines des choses !\000";

char lbl_8015C3CF[1] = 
    "\000";

char lbl_8015C3D0[33] = 
    "Tu devrais prendre des vacances.\000";

char lbl_8015C3F1[3] = 
    "\000\000\000";

char lbl_8015C3F4[32] = 
    "Regarde ! Une PlayBox Advance !\000";

char lbl_8015C414[30] = 
    "Une console de jeu portative.\000";

char lbl_8015C432[2] = 
    "\000\000";

char lbl_8015C434[17] = 
    "Bas les pattes !\000";

char lbl_8015C445[3] = 
    "\000\000\000";

char lbl_8015C448[26] = 
    "On est en train de jouer.\000";

char lbl_8015C462[2] = 
    "\000\000";

char lbl_8015C464[37] = 
    "Je suis Whoosh, et lui c'est Sparky.\000";

char lbl_8015C489[3] = 
    "\000\000\000";

char lbl_8015C48C[21] = 
    "On est les meilleurs\000";

char lbl_8015C4A1[3] = 
    "\000\000\000";

char lbl_8015C4A4[36] = 
    "en jeux vid\351o dans les environs.\000\000\000\000";

char lbl_8015C4C8[32] = 
    "On va continuer \340 jouer pendant\000";

char lbl_8015C4E8[23] = 
    "notre partie de Grolf.\000";

char lbl_8015C4FF[1] = 
    "\000";

char lbl_8015C500[21] = 
    "C'est notre travail.\000";

char lbl_8015C515[3] = 
    "\000\000\000";

char lbl_8015C518[36] = 
    "Vous pouvez jouer \340 des jeux vid\351o\000\000";

char lbl_8015C53C[28] = 
    "et au Grolf en m\352me temps \?\000";

char lbl_8015C558[24] = 
    "Bien s\373r ! Pauvre nul !\000";

char lbl_8015C570[31] = 
    "Sparky, montre-leur ton niveau\000";

char lbl_8015C58F[1] = 
    "\000";

char lbl_8015C590[16] = 
    "en jeux vid\351o,\000\000";

char lbl_8015C5A0[36] = 
    "pendant que tu fais ton Super coup.\000";

char lbl_8015C5C4[32] = 
    "Tu vois, on casse des briques !\000";

char lbl_8015C5E4[20] = 
    "C'est s\373r qu'il a\000\000\000";

char lbl_8015C5F8[28] = 
    "coul\351 comme une brique !\000\000\000\000";

char lbl_8015C614[10] = 
    "Ca gaze \?\000";

char lbl_8015C61E[2] = 
    "\000\000";

char lbl_8015C620[34] = 
    "Ne te prends pas pour notre pote,\000";

char lbl_8015C642[2] = 
    "\000\000";

char lbl_8015C644[40] = 
    "La derni\350re fois, on s'est embrouill\351s\000\000";

char lbl_8015C66C[32] = 
    "et on a fait une petite erreur.\000";

char lbl_8015C68C[36] = 
    "C'est tr\350s rare que \347a nous arrive.\000";

char lbl_8015C6B0[28] = 
    "Mais maintenant tu vas voir\000";

char lbl_8015C6CC[29] = 
    "le Super coup pour de vrai !\000";

char lbl_8015C6E9[3] = 
    "\000\000\000";

char lbl_8015C6EC[19] = 
    "Bon ! Regarde bien\000";

char lbl_8015C6FF[1] = 
    "\000";

char lbl_8015C700[28] = 
    "et inspire-toi des ma\356tres.\000";

char lbl_8015C71C[36] = 
    "Je n'ai pas int\351r\352t \340 le g\352ner, l\340.\000";

char lbl_8015C740[15] = 
    "Allez Sparky !\000";

char lbl_8015C74F[1] = 
    "\000";

char lbl_8015C750[29] = 
    "Montre-nous ton Super coup !\000";

char lbl_8015C76D[3] = 
    "\000\000\000";

char lbl_8015C770[35] = 
    "Tu viens de battre le Super boss !\000";

char lbl_8015C793[1] = 
    "\000";

char lbl_8015C794[30] = 
    "Ils n'apprennent jamais rien.\000";

char lbl_8015C7B2[2] = 
    "\000\000";

char lbl_8015C7B4[17] = 
    "Ca, c'est clair.\000";

char lbl_8015C7C5[3] = 
    "\000\000\000";

char lbl_8015C7C8[22] = 
    "Salut, quoi de neuf \?\000";

char lbl_8015C7DE[2] = 
    "\000\000";

char lbl_8015C7E0[28] = 
    "H\351, il ne se passe rien.\000\000\000\000";

char lbl_8015C7FC[27] = 
    "Il devrait faire attention\000";

char lbl_8015C817[1] = 
    "\000";

char lbl_8015C818[20] = 
    "avec ce truc-l\340.\000\000\000\000";

char lbl_8015C82C[36] = 
    "O\371 est-ce qu'il a trouv\351 des habits\000";

char lbl_8015C850[12] = 
    "comme \347a \?\000\000";

char lbl_8015C85C[30] = 
    "Je ne lui fais pas confiance,\000";

char lbl_8015C87A[2] = 
    "\000\000";

char lbl_8015C87C[37] = 
    "sois sur tes gardes, hein, Scooter !\000";

char lbl_8015C8A1[3] = 
    "\000\000\000";

char lbl_8015C8A4[12] = 
    "Oh, allez !\000";

char lbl_8015C8B0[28] = 
    "Je me demande s'il conna\356t\000\000";

char lbl_8015C8CC[16] = 
    "le rock'n'roll.\000";

char lbl_8015C8DC[23] = 
    "Je me demande qui sera\000";

char lbl_8015C8F3[1] = 
    "\000";

char lbl_8015C8F4[25] = 
    "mon prochain adversaire.\000";

char lbl_8015C90D[3] = 
    "\000\000\000";

char lbl_8015C910[37] = 
    "Quoi \? Il n'y a plus d'adversaires \?\000";

char lbl_8015C935[3] = 
    "\000\000\000";

char lbl_8015C938[28] = 
    "Tu as battu tout le monde \?\000";

char lbl_8015C954[36] = 
    "C'est parce que j'\351tais avec toi !\000\000";

char lbl_8015C978[20] = 
    "Ca veut dire que...\000";

char lbl_8015C98C[22] = 
    "je suis le champion !\000";

char lbl_8015C9A2[2] = 
    "\000\000";

char lbl_8015C9A4[24] = 
    "Ouais ! J'ai r\351ussi !\000\000\000";

char lbl_8015C9BC[16] = 
    "Tu as gagn\351 !\000\000\000";

char lbl_8015C9CC[32] = 
    "Va chercher ta r\351compense en\000\000\000\000";

char lbl_8015C9EC[18] = 
    "Super-Ribbinite !\000";

char lbl_8015C9FE[2] = 
    "\000\000";

char lbl_8015CA00[22] = 
    "J'ai failli oublier !\000";

char lbl_8015CA16[2] = 
    "\000\000";

char lbl_8015CA18[40] = 
    "S'il vous pla\356t, j'aimerais maintenant\000\000";

char lbl_8015CA40[44] = 
    "recevoir ma r\351compense en Super-Ribbinite !\000";

char lbl_8015CA6C[36] = 
    "S'il vous pla\356t, allez ! Allez !\000\000\000\000";

char lbl_8015CA90[15] = 
    "Salut, petit !\000";

char lbl_8015CA9F[1] = 
    "\000";

char lbl_8015CAA0[19] = 
    "Ne t'emballe pas !\000";

char lbl_8015CAB3[1] = 
    "\000";

char lbl_8015CAB4[36] = 
    "Pas mal. Je n'arrive pas \340 croire\000\000\000";

char lbl_8015CAD8[31] = 
    "que tu sois devenu aussi fort.\000";

char lbl_8015CAF7[1] = 
    "\000";

char lbl_8015CAF8[36] = 
    "Mais ce n'est pas encore termin\351 !\000\000";

char lbl_8015CB1C[35] = 
    "C'est moi ton dernier adversaire !\000";

char lbl_8015CB3F[1] = 
    "\000";

char lbl_8015CB40[16] = 
    "Surpris, hein \?\000";

char lbl_8015CB50[44] = 
    "Tu croyais que j'\351tais juste une machine\000\000\000\000";

char lbl_8015CB7C[20] = 
    "\340 bonbons, hein \?\000\000\000";

char lbl_8015CB90[30] = 
    "Oui, parce que tu en es une !\000";

char lbl_8015CBAE[2] = 
    "\000\000";

char lbl_8015CBB0[33] = 
    "C'est moi qui suis le sponsor de\000";

char lbl_8015CBD1[3] = 
    "\000\000\000";

char lbl_8015CBD4[44] = 
    "ce tournoi, le tr\350s honorable Gumbah-Goo,\000\000\000";

char lbl_8015CC00[26] = 
    "pour prouver au monde que\000";

char lbl_8015CC1A[2] = 
    "\000\000";

char lbl_8015CC1C[25] = 
    "je suis le roi du Grolf,\000";

char lbl_8015CC35[3] = 
    "\000\000\000";

char lbl_8015CC38[31] = 
    "le seul et unique Ribbit King.\000";

char lbl_8015CC57[1] = 
    "\000";

char lbl_8015CC58[41] = 
    "J'attendais juste que le meilleur joueur\000";

char lbl_8015CC81[3] = 
    "\000\000\000";

char lbl_8015CC84[36] = 
    "arrive pour l'affronter en finale !\000";

char lbl_8015CCA8[22] = 
    "Tu ne peux pas gagner\000";

char lbl_8015CCBE[2] = 
    "\000\000";

char lbl_8015CCC0[23] = 
    "si tu ne me bats pas !\000";

char lbl_8015CCD7[1] = 
    "\000";

char lbl_8015CCD8[10] = 
    "Compris \?\000";

char lbl_8015CCE2[2] = 
    "\000\000";

char lbl_8015CCE4[16] = 
    "Tu \351coutes \?\000\000\000\000";

char lbl_8015CCF4[30] = 
    "Je veux que tu me les rendes.\000";

char lbl_8015CD12[2] = 
    "\000\000";

char lbl_8015CD14[32] = 
    "Scooter, mon petit, regarde \347a.\000";

char lbl_8015CD34[28] = 
    "Un grand tournoi de Grolf \?\000";

char lbl_8015CD50[32] = 
    "Attends, la r\351compense est...\000\000\000";

char lbl_8015CD70[27] = 
    "...de la Super-Ribbinite \?\000";

char lbl_8015CD8B[1] = 
    "\000";

char lbl_8015CD8C[17] = 
    "Oui, mon petit !\000";

char lbl_8015CD9D[3] = 
    "\000\000\000";

char lbl_8015CDA0[26] = 
    "C'est pourquoi j'aimerais\000";

char lbl_8015CDBA[2] = 
    "\000\000";

char lbl_8015CDBC[32] = 
    "que tu participes \340 ce tournoi.\000";

char lbl_8015CDDC[16] = 
    "Vas-y et gagne.\000";

char lbl_8015CDEC[40] = 
    "Ram\350ne la Super-Ribbinite chez nous et,\000";

char lbl_8015CE14[20] = 
    "sauve la plan\350te !\000\000";

char lbl_8015CE28[16] = 
    "Mais, Majest\351,\000\000";

char lbl_8015CE38[44] = 
    "je n'ai jamais jou\351 au Grolf de ma vie !\000\000\000\000";

char lbl_8015CE64[36] = 
    "Je ne sais m\352me pas ce que c'est,\000\000\000";

char lbl_8015CE88[11] = 
    "le Grolf !\000";

char lbl_8015CE93[1] = 
    "\000";

char lbl_8015CE94[36] = 
    "Tu utilises un maillet pour envoyer\000";

char lbl_8015CEB8[45] = 
    "une grenouille dans les airs, c'est simple !\000";

char lbl_8015CEE5[3] = 
    "\000\000\000";

char lbl_8015CEE8[35] = 
    "Scooter, tu es le seul charpentier\000";

char lbl_8015CF0B[1] = 
    "\000";

char lbl_8015CF0C[20] = 
    "de cette plan\350te.\000\000\000";

char lbl_8015CF20[32] = 
    "Personne ne sait mieux utiliser\000";

char lbl_8015CF40[20] = 
    "un maillet que toi.\000";

char lbl_8015CF54[40] = 
    "Ce qui veut dire, que tu es forc\351ment\000\000\000";

char lbl_8015CF7C[40] = 
    "le meilleur grolfeur de cette plan\350te.\000\000";

char lbl_8015CFA4[36] = 
    "D\351sol\351, mais je n'ai jamais frapp\351\000\000";

char lbl_8015CFC8[17] = 
    "une grenouille !\000";

char lbl_8015CFD9[3] = 
    "\000\000\000";

char lbl_8015CFDC[20] = 
    "Ne t'inqui\350te pas !\000";

char lbl_8015CFF0[32] = 
    "Nous t'avons achet\351 le meilleur\000";

char lbl_8015D010[40] = 
    "\"guide complet de Grolf\" de l'univers !\000";

char lbl_8015D038[24] = 
    "Demande-moi tout ce que\000";

char lbl_8015D050[28] = 
    "tu veux au sujet du Grolf !\000";

char lbl_8015D06C[40] = 
    "Ne vous ai-je pas demand\351 d'acheter le\000\000";

char lbl_8015D094[44] = 
    "guide de Grolf de la meilleure qualit\351 \?\000\000\000\000";

char lbl_8015D0C0[28] = 
    "D\351sol\351, c'\351tait trop cher.\000\000";

char lbl_8015D0DC[28] = 
    "Celui-ci \351tait en solde.\000\000\000\000";

char lbl_8015D0F8[20] = 
    "Esp\350ce de radin !\000\000\000";

char lbl_8015D10C[40] = 
    "L'avenir de notre plan\350te en d\351pend !\000\000\000";

char lbl_8015D134[17] = 
    "Ecoute, Scooter,\000";

char lbl_8015D145[3] = 
    "\000\000\000";

char lbl_8015D148[23] = 
    "suis bien les conseils\000";

char lbl_8015D15F[1] = 
    "\000";

char lbl_8015D160[32] = 
    " de Picwick et s'il te pla\356t,\000\000\000";

char lbl_8015D180[28] = 
    "ram\350ne la Super-Ribbinite\000\000\000";

char lbl_8015D19C[24] = 
    "\340 n'importe quel prix !\000";

char lbl_8015D1B4[11] = 
    "Oui, sire.\000";

char lbl_8015D1BF[1] = 
    "\000";

char lbl_8015D1C0[16] = 
    "Ne te rate pas.\000";

char lbl_8015D1D0[14] = 
    "Pas question.\000";

char lbl_8015D1DE[2] = 
    "\000\000";

char lbl_8015D1E0[32] = 
    "H\351, c'est \340 moi qu'il parlait !\000";

char lbl_8015D200[16] = 
    "C'est Scooter !\000";

char lbl_8015D210[32] = 
    "Merci d'\352tre venu, mon petit.\000\000\000";

char lbl_8015D230[36] = 
    "Vous avez besoin de moi, Majest\351 \?\000\000";

char lbl_8015D254[28] = 
    "Eh bien... ...\340 vrai dire,\000\000";

char lbl_8015D270[32] = 
    "nous avons un petit probl\350me...\000";

char lbl_8015D290[19] = 
    "...tu vois, heu...\000";

char lbl_8015D2A3[1] = 
    "\000";

char lbl_8015D2A4[36] = 
    "Tout est fini, nous sommes perdus !\000";

char lbl_8015D2C8[25] = 
    "Tout est fini, mon ami !\000";

char lbl_8015D2E1[3] = 
    "\000\000\000";

char lbl_8015D2E4[18] = 
    "Fais tes adieux !\000";

char lbl_8015D2F6[2] = 
    "\000\000";

char lbl_8015D2F8[36] = 
    "Nous allons \352tre francs avec toi,\000\000\000";

char lbl_8015D31C[23] = 
    "Une bande de malfrats,\000";

char lbl_8015D333[1] = 
    "\000";

char lbl_8015D334[17] = 
    "les Oinka-Trons,\000";

char lbl_8015D345[3] = 
    "\000\000\000";

char lbl_8015D348[24] = 
    "sont en train d'envahir\000";

char lbl_8015D360[16] = 
    "notre plan\350te !\000";

char lbl_8015D370[26] = 
    "Quoi \? Des envahisseurs \?\000";

char lbl_8015D38A[2] = 
    "\000\000";

char lbl_8015D38C[25] = 
    "Les Oinka-Trons essaient\000";

char lbl_8015D3A5[3] = 
    "\000\000\000";

char lbl_8015D3A8[17] = 
    "de nous parler !\000";

char lbl_8015D3B9[3] = 
    "\000\000\000";

char lbl_8015D3BC[40] = 
    "Bien. Avez-vous trouv\351 la petite chose\000\000";

char lbl_8015D3E4[32] = 
    "que je vous avais demand\351e \?\000\000\000\000";

char lbl_8015D404[13] = 
    "Ecoute bien,\000";

char lbl_8015D411[3] = 
    "\000\000\000";

char lbl_8015D414[40] = 
    "n'essaie m\352me pas de m'ignorer, moi,\000\000\000\000";

char lbl_8015D43C[32] = 
    "le v\351n\351rable Capitaine Oinka,\000\000\000";

char lbl_8015D45C[32] = 
    "roi de la plan\350te Oinka-Tron.\000\000\000";

char lbl_8015D47C[28] = 
    "Attention, si tu \351choues,\000\000\000";

char lbl_8015D498[27] = 
    "voici ce qui va se passer.\000";

char lbl_8015D4B3[1] = 
    "\000";

char lbl_8015D4B4[21] = 
    "Tu vois le tableau \?\000";

char lbl_8015D4C9[3] = 
    "\000\000\000";

char lbl_8015D4CC[36] = 
    "Si tu ne veux pas que votre plan\350te\000";

char lbl_8015D4F0[27] = 
    "explose en mille morceaux,\000";

char lbl_8015D50B[1] = 
    "\000";

char lbl_8015D50C[36] = 
    "je te conseille d'aller me chercher\000";

char lbl_8015D530[29] = 
    "ce que tu sais sur-le-champ.\000";

char lbl_8015D54D[3] = 
    "\000\000\000";

char lbl_8015D550[34] = 
    "Horrible ! Qu'allons-nous faire \?\000";

char lbl_8015D572[2] = 
    "\000\000";

char lbl_8015D574[27] = 
    " Tout est fini, je le dis.\000";

char lbl_8015D58F[1] = 
    "\000";

char lbl_8015D590[38] = 
    "Je ne comprends pas. Quelle est cette\000";

char lbl_8015D5B6[2] = 
    "\000\000";

char lbl_8015D5B8[40] = 
    "chose que le Capitaine Oinka r\351clame \?\000\000";

char lbl_8015D5E0[12] = 
    "C'est \347a !\000\000";

char lbl_8015D5EC[21] = 
    "La PlayBox Advance \?\000";

char lbl_8015D601[3] = 
    "\000\000\000";

char lbl_8015D604[32] = 
    "Non. Ce qu'il cherche vraiment,\000";

char lbl_8015D624[38] = 
    "ce sont les trucs et astuces complets\000";

char lbl_8015D64A[2] = 
    "\000\000";

char lbl_8015D64C[28] = 
    "du jeu M\351ga-Zapper Men 2.\000\000\000";

char lbl_8015D668[11] = 
    "Vraiment \?\000";

char lbl_8015D673[1] = 
    "\000";

char lbl_8015D674[40] = 
    "Ils nous envahissent \340 cause de \347a \?\000\000\000\000";

char lbl_8015D69C[27] = 
    "Scooter, tu es le meilleur\000";

char lbl_8015D6B7[1] = 
    "\000";

char lbl_8015D6B8[32] = 
    "de la plan\350te aux jeux vid\351o,\000\000\000";

char lbl_8015D6D8[16] = 
    "s'il te pla\356t,\000\000";

char lbl_8015D6E8[36] = 
    "trouve le moyen de gagner \340 ce jeu,\000";

char lbl_8015D70C[31] = 
    "pour donner au Capitaine Oinka\000";

char lbl_8015D72B[1] = 
    "\000";

char lbl_8015D72C[34] = 
    "tous les tuyaux dont il a besoin.\000";

char lbl_8015D74E[2] = 
    "\000\000";

char lbl_8015D750[18] = 
    "Je ne sais pas...\000";

char lbl_8015D762[2] = 
    "\000\000";

char lbl_8015D764[28] = 
    "M\351ga-Zapper, c'est vraiment\000";

char lbl_8015D780[24] = 
    "un jeu super compliqu\351.\000";

char lbl_8015D798[36] = 
    "J'ai essay\351 tr\350s souvent, mais...\000\000\000";

char lbl_8015D7BC[28] = 
    "Non ! Ne me dis pas \347a !\000\000\000\000";

char lbl_8015D7D8[36] = 
    "Ne vous inqui\351tez pas, Majest\351 !\000\000\000\000";

char lbl_8015D7FC[36] = 
    "J'ai quand m\352me de bonnes id\351es.\000\000\000\000";

char lbl_8015D820[41] = 
    "Si je me souviens bien, Sparky et Whoosh\000";

char lbl_8015D849[3] = 
    "\000\000\000";

char lbl_8015D84C[40] = 
    "ont une collection de trucs et astuces.\000";

char lbl_8015D874[34] = 
    "On a tous les trucs et astuces de\000";

char lbl_8015D896[2] = 
    "\000\000";

char lbl_8015D898[40] = 
    "M\351ga-Zapper Men 2 ! Tu les ach\350tes \?\000\000\000\000";

char lbl_8015D8C0[26] = 
    "D'accord, je m'en occupe.\000";

char lbl_8015D8DA[2] = 
    "\000\000";

char lbl_8015D8DC[22] = 
    "J'y vais sur-le-champ\000";

char lbl_8015D8F2[2] = 
    "\000\000";

char lbl_8015D8F4[25] = 
    "et je vous le rapporte !\000";

char lbl_8015D90D[3] = 
    "\000\000\000";

char lbl_8015D910[33] = 
    "Nous comptons sur toi, Scooter !\000";

char lbl_8015D931[3] = 
    "\000\000\000";

char lbl_8015D934[20] = 
    "Picwick ! Par ici !\000";

char lbl_8015D948[20] = 
    "Je suis d\351sol\351 !\000\000\000\000";

char lbl_8015D95C[16] = 
    "Bon ! Retour \340\000\000";

char lbl_8015D96C[36] = 
    "l'entra\356nement intensif de Grolf.\000\000\000";

char lbl_8015D990[36] = 
    "Ca va \352tre dur de battre Sparky.\000\000\000\000";

char lbl_8015D9B4[11] = 
    "Allons-y !\000";

char lbl_8015D9BF[1] = 
    "\000";

char lbl_8015D9C0[22] = 
    "Oh non ! On a perdu !\000";

char lbl_8015D9D6[2] = 
    "\000\000";

char lbl_8015D9D8[16] = 
    "On a r\351ussi !\000\000\000";

char lbl_8015D9E8[13] = 
    "Excusez-moi,\000";

char lbl_8015D9F5[3] = 
    "\000\000\000";

char lbl_8015D9F8[38] = 
    "j'ai besoin d'un exemplaire des trucs\000";

char lbl_8015DA1E[2] = 
    "\000\000";

char lbl_8015DA20[36] = 
    "et astuces de M\351ga-Zapper Men 2.\000\000\000\000";

char lbl_8015DA44[36] = 
    "Vous pourriez me vendre le v\364tre \?\000\000";

char lbl_8015DA68[39] = 
    "Les trucs et astuces de ce vieux jeu \?\000";

char lbl_8015DA8F[1] = 
    "\000";

char lbl_8015DA90[32] = 
    "C'est vrai qu'on en avait un...\000";

char lbl_8015DAB0[35] = 
    "...mais on n'en avait plus besoin,\000";

char lbl_8015DAD3[1] = 
    "\000";

char lbl_8015DAD4[20] = 
    "alors on l'a jet\351.\000\000";

char lbl_8015DAE8[17] = 
    "Quoi \? Oh, non !\000";

char lbl_8015DAF9[3] = 
    "\000\000\000";

char lbl_8015DAFC[27] = 
    "Qu'est-ce qu'on va faire \?\000";

char lbl_8015DB17[1] = 
    "\000";

char lbl_8015DB18[16] = 
    "Comment \347a \?\000\000\000\000";

char lbl_8015DB28[32] = 
    "Tu n'as pas r\351ussi \340 m'apporter\000";

char lbl_8015DB48[23] = 
    "les trucs et astuces \?\000";

char lbl_8015DB5F[1] = 
    "\000";

char lbl_8015DB60[24] = 
    "Ma patience est \340 bout,\000";

char lbl_8015DB78[32] = 
    "voici l'heure de ma vengeance !\000";

char lbl_8015DB98[16] = 
    "J'ai r\351ussi !\000\000\000";

char lbl_8015DBA8[32] = 
    "J'ai pass\351 tous les niveaux !\000\000\000";

char lbl_8015DBC8[24] = 
    "J'ai r\351ussi, Scooter !\000\000";

char lbl_8015DBE0[28] = 
    "J'ai gagn\351 \340 M\351ga-Zapper.\000\000\000";

char lbl_8015DBFC[24] = 
    "Ouais ! C'\351tait cool.\000\000\000";

char lbl_8015DC14[12] = 
    "C'est vrai.\000";

char lbl_8015DC20[32] = 
    "Tu as pass\351 tous les niveaux !\000\000";

char lbl_8015DC40[24] = 
    "Super ! Tu as r\351ussi !\000\000";

char lbl_8015DC58[32] = 
    "Tu nous as sauv\351s, Picwick !\000\000\000\000";

char lbl_8015DC78[26] = 
    "Vite, rentrons chez nous.\000";

char lbl_8015DC92[2] = 
    "\000\000";

char lbl_8015DC94[27] = 
    "Tu parles d'une histoire !\000";

char lbl_8015DCAF[1] = 
    "\000";

char lbl_8015DCB0[36] = 
    "A qui \347a peut servir un vieux guide\000";

char lbl_8015DCD4[40] = 
    "de trucs et astuces, de toute fa\347on \?\000\000\000";

char lbl_8015DCFC[36] = 
    "Ce panier est peut-\352tre meilleur\000\000\000\000";

char lbl_8015DD20[24] = 
    "que moi aux jeux vid\351o.\000";

char lbl_8015DD38[22] = 
    "Quoi \? Ca ne va pas \?\000";

char lbl_8015DD4E[2] = 
    "\000\000";

char lbl_8015DD50[29] = 
    "Un meilleur joueur que toi \?\000";

char lbl_8015DD6D[3] = 
    "\000\000\000";

char lbl_8015DD70[25] = 
    "Ne te laisse pas aller !\000";

char lbl_8015DD89[3] = 
    "\000\000\000";

char lbl_8015DD8C[28] = 
    "Qu'est-ce que je suis nul !\000";

char lbl_8015DDA8[11] = 
    "L'objet...\000";

char lbl_8015DDB3[1] = 
    "\000";

char lbl_8015DDB4[36] = 
    "D\351sol\351, il faut encore me remonter.\000";

char lbl_8015DDD8[35] = 
    "Tu pourrais remonter mon ressort \?\000";

char lbl_8015DDFB[1] = 
    "\000";

char lbl_8015DDFC[24] = 
    "L'objet sp\351cial est...\000\000";

char lbl_8015DE14[20] = 
    "Attends une minute.\000";

char lbl_8015DE28[32] = 
    "Tu m'as encore trop remont\351 !\000\000\000";

char lbl_8015DE48[18] = 
    "Je vais encore...\000";

char lbl_8015DE5A[2] = 
    "\000\000";

char lbl_8015DE5C[34] = 
    " Tu pensais que je m'habituerais.\000";

char lbl_8015DE7E[2] = 
    "\000\000";

char lbl_8015DE80[20] = 
    "Ah! Scooter, danke,\000";

char lbl_8015DE94[23] = 
    "dass du gekommen bist.\000";

char lbl_8015DEAB[1] = 
    "\000";

char lbl_8015DEAC[25] = 
    "Brauchst du meine Hilfe,\000";

char lbl_8015DEC5[3] = 
    "\000\000\000";

char lbl_8015DEC8[33] = 
    "Na ja, um die Wahrheit zu sagen,\000";

char lbl_8015DEE9[3] = 
    "\000\000\000";

char lbl_8015DEEC[31] = 
    "haben wir ein kleines Problem.\000";

char lbl_8015DF0B[1] = 
    "\000";

char lbl_8015DF0C[29] = 
    "Hm, wie soll ich es sagen...\000";

char lbl_8015DF29[3] = 
    "\000\000\000";

char lbl_8015DF2C[15] = 
    "Es ist vorbei!\000";

char lbl_8015DF3B[1] = 
    "\000";

char lbl_8015DF3C[19] = 
    "Wir sind verloren!\000";

char lbl_8015DF4F[1] = 
    "\000";

char lbl_8015DF50[18] = 
    "Dieser Planet ist\000";

char lbl_8015DF62[2] = 
    "\000\000";

char lbl_8015DF64[23] = 
    "dem Untergang geweiht!\000";

char lbl_8015DF7B[1] = 
    "\000";

char lbl_8015DF7C[30] = 
    "Das Leben, wie wir es kennen,\000";

char lbl_8015DF9A[2] = 
    "\000\000";

char lbl_8015DF9C[12] = 
    "ist vorbei!\000";

char lbl_8015DFA8[12] = 
    "Majest\344t!\000\000\000";

char lbl_8015DFB4[19] = 
    "Seien wir ehrlich.\000";

char lbl_8015DFC7[1] = 
    "\000";

char lbl_8015DFC8[31] = 
    "Unser Vorrat an Super-Ribbinit\000";

char lbl_8015DFE7[1] = 
    "\000";

char lbl_8015DFE8[24] = 
    "geht schnell zur Neige.\000";

char lbl_8015E000[19] = 
    "Oh nein! Du meinst\000";

char lbl_8015E013[1] = 
    "\000";

char lbl_8015E014[20] = 
    "DAS Super-Ribbinit\?\000";

char lbl_8015E028[25] = 
    "Die Quelle aller Energie\000";

char lbl_8015E041[3] = 
    "\000\000\000";

char lbl_8015E044[32] = 
    "auf unserem sch\366nen Planeten.\000\000\000";

char lbl_8015E064[24] = 
    "Man k\366nnte sogar von\000\000\000\000";

char lbl_8015E07C[37] = 
    "der \"Essenz von Hippitron\" sprechen.\000";

char lbl_8015E0A1[3] = 
    "\000\000\000";

char lbl_8015E0A4[11] = 
    "Schau her!\000";

char lbl_8015E0AF[1] = 
    "\000";

char lbl_8015E0B0[33] = 
    "Stopp! Ich will das nicht sehen!\000";

char lbl_8015E0D1[3] = 
    "\000\000\000";

char lbl_8015E0D4[32] = 
    "Sag uns, wieviel Super-Ribbinit\000";

char lbl_8015E0F4[16] = 
    "ist noch \374brig\?\000";

char lbl_8015E104[12] = 
    "Nicht viel.\000";

char lbl_8015E110[24] = 
    "Und es sinkt und sinkt.\000";

char lbl_8015E128[30] = 
    "Eine Katastrophe! Wenn das so\000";

char lbl_8015E146[2] = 
    "\000\000";

char lbl_8015E148[31] = 
    "weiter geht, ist es bald alle!\000";

char lbl_8015E167[1] = 
    "\000";

char lbl_8015E168[24] = 
    "Unser sch\366ner Planet\000\000\000\000";

char lbl_8015E180[16] = 
    "ist verloren...\000";

char lbl_8015E190[26] = 
    "Stopp! Das ist furchtbar!\000";

char lbl_8015E1AA[2] = 
    "\000\000";

char lbl_8015E1AC[28] = 
    "Na, wie du siehst, Scooter,\000";

char lbl_8015E1C8[21] = 
    "ist der einzige Weg,\000";

char lbl_8015E1DD[3] = 
    "\000\000\000";

char lbl_8015E1E0[24] = 
    "den Planeten zu retten,\000";

char lbl_8015E1F8[24] = 
    "...neues Super-Ribbinit\000";

char lbl_8015E210[11] = 
    "zu finden.\000";

char lbl_8015E21B[1] = 
    "\000";

char lbl_8015E21C[32] = 
    "Also! Wir m\366chten dich um einen\000";

char lbl_8015E23C[31] = 
    "klitzekleinen Gefallen bitten.\000";

char lbl_8015E25B[1] = 
    "\000";

char lbl_8015E25C[29] = 
    "Lass alles stehen und liegen\000";

char lbl_8015E279[3] = 
    "\000\000\000";

char lbl_8015E27C[28] = 
    "und besorg uns Nachschub an\000";

char lbl_8015E298[27] = 
    "Super-Ribbinit! Wie bitte\?\000";

char lbl_8015E2B3[1] = 
    "\000";

char lbl_8015E2B4[22] = 
    "Was macht dir Sorgen\?\000";

char lbl_8015E2CA[2] = 
    "\000\000";

char lbl_8015E2CC[24] = 
    "- Wir passen schon auf!\000";

char lbl_8015E2E4[20] = 
    "Das Super-Ribbinit.\000";

char lbl_8015E2F8[16] = 
    "Ich wei\337 nicht,\000";

char lbl_8015E308[24] = 
    "ob ich es kriegen kann.\000";

char lbl_8015E320[15] = 
    "Das wird hart.\000";

char lbl_8015E32F[1] = 
    "\000";

char lbl_8015E330[28] = 
    "Ich wei\337, du schaffst es,\000\000\000";

char lbl_8015E34C[9] = 
    "Scooter!\000";

char lbl_8015E355[3] = 
    "\000\000\000";

char lbl_8015E358[28] = 
    "F\374r diese Mission musst du\000\000";

char lbl_8015E374[14] = 
    "Frolf lernen.\000";

char lbl_8015E382[2] = 
    "\000\000";

char lbl_8015E384[28] = 
    "Gut... \334berlass alles mir.\000\000";

char lbl_8015E3A0[13] = 
    "Wir sind da!\000";

char lbl_8015E3AD[3] = 
    "\000\000\000";

char lbl_8015E3B0[27] = 
    "Das ist unser erstes Ziel:\000";

char lbl_8015E3CB[1] = 
    "\000";

char lbl_8015E3CC[35] = 
    "Ribbetopia. Ich pass auf dich auf!\000";

char lbl_8015E3EF[1] = 
    "\000";

char lbl_8015E3F0[17] = 
    "Lass uns landen!\000";

char lbl_8015E401[3] = 
    "\000\000\000";

char lbl_8015E404[24] = 
    "Zeit, Frolf zu \374ben!\000\000\000\000";

char lbl_8015E41C[12] = 
    "\334brigens...\000";

char lbl_8015E428[21] = 
    "Ich glaube, wir sind\000";

char lbl_8015E43D[3] = 
    "\000\000\000";

char lbl_8015E440[26] = 
    "am falschen Ort gelandet.\000";

char lbl_8015E45A[2] = 
    "\000\000";

char lbl_8015E45C[15] = 
    "wer genau bist\000";

char lbl_8015E46B[1] = 
    "\000";

char lbl_8015E46C[15] = 
    "du eigentlich\?\000";

char lbl_8015E47B[1] = 
    "\000";

char lbl_8015E47C[13] = 
    "Ich\? Ich bin\000";

char lbl_8015E489[3] = 
    "\000\000\000";

char lbl_8015E48C[20] = 
    "ein Schiedsrichter.\000";

char lbl_8015E4A0[27] = 
    "Egal, deine Gegner warten!\000";

char lbl_8015E4BB[1] = 
    "\000";

char lbl_8015E4BC[27] = 
    "Lass uns das Frolf-Turnier\000";

char lbl_8015E4D7[1] = 
    "\000";

char lbl_8015E4D8[9] = 
    "starten!\000";

char lbl_8015E4E1[3] = 
    "\000\000\000";

char lbl_8015E4E4[16] = 
    "Schiedsrichter\?\000";

char lbl_8015E4F4[27] = 
    "Sind die alle so gruselig\?\000";

char lbl_8015E50F[1] = 
    "\000";

char lbl_8015E510[21] = 
    "Ich traue ihm nicht.\000";

char lbl_8015E525[3] = 
    "\000\000\000";

char lbl_8015E528[19] = 
    "Er ist unheimlich.\000";

char lbl_8015E53B[1] = 
    "\000";

char lbl_8015E53C[20] = 
    "Juhuu! Alle an Bord\000";

char lbl_8015E550[9] = 
    "des FUV!\000";

char lbl_8015E559[3] = 
    "\000\000\000";

char lbl_8015E55C[23] = 
    "Beeilung, es geht los!\000";

char lbl_8015E573[1] = 
    "\000";

char lbl_8015E574[15] = 
    "Gehen wir los\?\000";

char lbl_8015E583[1] = 
    "\000";

char lbl_8015E584[24] = 
    "Unm\366glich! Sieh mal!\000\000\000\000";

char lbl_8015E59C[13] = 
    "Er ist irre!\000";

char lbl_8015E5A9[3] = 
    "\000\000\000";

char lbl_8015E5AC[22] = 
    "Immerhin bin ich kein\000";

char lbl_8015E5C2[2] = 
    "\000\000";

char lbl_8015E5C4[14] = 
    "Picknickkorb!\000";

char lbl_8015E5D2[2] = 
    "\000\000";

char lbl_8015E5D4[26] = 
    "Ahhhh! Ich habe verloren!\000";

char lbl_8015E5EE[2] = 
    "\000\000";

char lbl_8015E5F0[28] = 
    " du bist der neue Champion!\000";

char lbl_8015E60C[24] = 
    "Der neue Ribbit-K\366nig!\000\000";

char lbl_8015E624[17] = 
    "Hey! In Ordnung!\000";

char lbl_8015E635[3] = 
    "\000\000\000";

char lbl_8015E638[30] = 
    "Gratuliere, du hast gewonnen!\000";

char lbl_8015E656[2] = 
    "\000\000";

char lbl_8015E658[28] = 
    "Der Frolf-Pokal geh\366rt dir!\000";

char lbl_8015E674[29] = 
    "Scooter, das Super-Ribbinit!\000";

char lbl_8015E691[3] = 
    "\000\000\000";

char lbl_8015E694[13] = 
    "Oh, richtig.\000";

char lbl_8015E6A1[3] = 
    "\000\000\000";

char lbl_8015E6A4[36] = 
    "\304h, also wo ist der echte Preis,\000\000\000\000";

char lbl_8015E6C8[20] = 
    "das Super-Ribbinit\?\000";

char lbl_8015E6DC[12] = 
    "Ganz ruhig!\000";

char lbl_8015E6E8[16] = 
    "Hier dr\374ben.\000\000\000\000";

char lbl_8015E6F8[15] = 
    "Das ist alles\?\000";

char lbl_8015E707[1] = 
    "\000";

char lbl_8015E708[19] = 
    "Machst du Scherze\?\000";

char lbl_8015E71B[1] = 
    "\000";

char lbl_8015E71C[32] = 
    "\334berhaupt nicht! Glaubst du,\000\000\000\000";

char lbl_8015E73C[32] = 
    "ich will dich \374bers Ohr hauen\?\000\000";

char lbl_8015E75C[22] = 
    "Beleidige mich nicht!\000";

char lbl_8015E772[2] = 
    "\000\000";

char lbl_8015E774[28] = 
    "Schau her, es hat die selbe\000";

char lbl_8015E790[32] = 
    "Gr\366\337e wie in unserer Werbung!\000\000\000";

char lbl_8015E7B0[24] = 
    "\304h, vielleicht pass ich\000";

char lbl_8015E7C8[25] = 
    "doch nicht auf dich auf.\000";

char lbl_8015E7E1[3] = 
    "\000\000\000";

char lbl_8015E7E4[29] = 
    "Wir sind in Schwierigkeiten,\000";

char lbl_8015E801[3] = 
    "\000\000\000";

char lbl_8015E804[10] = 
    "stimmt's\?\000";

char lbl_8015E80E[2] = 
    "\000\000";

char lbl_8015E810[28] = 
    "Was sagen wir dem K\366nig\?\000\000\000\000";

char lbl_8015E82C[36] = 
    "Wir m\374ssen ihm die Wahrheit sagen.\000\000";

char lbl_8015E850[35] = 
    "Kann Planet Ribbitron mit so einem\000";

char lbl_8015E873[1] = 
    "\000";

char lbl_8015E874[30] = 
    "klein bisschen Super-Ribbinit\000";

char lbl_8015E892[2] = 
    "\000\000";

char lbl_8015E894[17] = 
    "gerettet werden\?\000";

char lbl_8015E8A5[3] = 
    "\000\000\000";

char lbl_8015E8A8[27] = 
    "Keine Chance! Wir brauchen\000";

char lbl_8015E8C3[1] = 
    "\000";

char lbl_8015E8C4[18] = 
    "zehn mal so viel!\000";

char lbl_8015E8D6[2] = 
    "\000\000";

char lbl_8015E8D8[21] = 
    "Sagtest du zehn mal\?\000";

char lbl_8015E8ED[3] = 
    "\000\000\000";

char lbl_8015E8F0[19] = 
    "Richtig, zehn mal.\000";

char lbl_8015E903[1] = 
    "\000";

char lbl_8015E904[10] = 
    "Zehn mal\?\000";

char lbl_8015E90E[2] = 
    "\000\000";

char lbl_8015E910[18] = 
    "Der Big 10 Bang !\000";

char lbl_8015E922[2] = 
    "\000\000";

char lbl_8015E924[27] = 
    "Es muss hier drinnen sein.\000";

char lbl_8015E93F[1] = 
    "\000";

char lbl_8015E940[13] = 
    "Ich habe es!\000";

char lbl_8015E94D[3] = 
    "\000\000\000";

char lbl_8015E950[27] = 
    "Wenn wir das benutzen ...,\000";

char lbl_8015E96B[1] = 
    "\000";

char lbl_8015E96C[19] = 
    "sind wir gerettet!\000";

char lbl_8015E97F[1] = 
    "\000";

char lbl_8015E980[24] = 
    "Hurra! Es funktioniert!\000";

char lbl_8015E998[25] = 
    "Es gibt wieder Hoffnung!\000";

char lbl_8015E9B1[3] = 
    "\000\000\000";

char lbl_8015E9B4[26] = 
    "Jetzt der letzte Schritt!\000";

char lbl_8015E9CE[2] = 
    "\000\000";

char lbl_8015E9D0[20] = 
    "\304h - noch nicht!\000\000\000\000";

char lbl_8015E9E4[28] = 
    "Du h\344ttest es nicht hier\000\000\000\000";

char lbl_8015EA00[19] = 
    "aktivieren sollen.\000";

char lbl_8015EA13[1] = 
    "\000";

char lbl_8015EA14[16] = 
    "GROSSER Fehler!\000";

char lbl_8015EA24[21] = 
    "Waah! Ich bin platt!\000";

char lbl_8015EA39[3] = 
    "\000\000\000";

char lbl_8015EA3C[12] = 
    "Kein Platz!\000";

char lbl_8015EA48[22] = 
    "Ich kann nicht atmen!\000";

char lbl_8015EA5E[2] = 
    "\000\000";

char lbl_8015EA60[26] = 
    "DU bist also mein Gegner!\000";

char lbl_8015EA7A[2] = 
    "\000\000";

char lbl_8015EA7C[18] = 
    "Ich kann KUNG FU!\000";

char lbl_8015EA8E[2] = 
    "\000\000";

char lbl_8015EA90[30] = 
    "aber spielen wir nicht Frolf\?\000";

char lbl_8015EAAE[2] = 
    "\000\000";

char lbl_8015EAB0[18] = 
    "Oh, das stimmt...\000";

char lbl_8015EAC2[2] = 
    "\000\000";

char lbl_8015EAC4[9] = 
    "Endlich!\000";

char lbl_8015EACD[3] = 
    "\000\000\000";

char lbl_8015EAD0[25] = 
    "Die Stunde meiner Rache!\000";

char lbl_8015EAE9[3] = 
    "\000\000\000";

char lbl_8015EAEC[28] = 
    "Hey, das ist nur ein Panda.\000";

char lbl_8015EB08[15] = 
    "Nur ein Panda\?\000";

char lbl_8015EB17[1] = 
    "\000";

char lbl_8015EB18[19] = 
    "Nimm dich in Acht!\000";

char lbl_8015EB2B[1] = 
    "\000";

char lbl_8015EB2C[24] = 
    "Ich kann nicht atmen...\000";

char lbl_8015EB44[17] = 
    "kein Sauerstoff!\000";

char lbl_8015EB55[3] = 
    "\000\000\000";

char lbl_8015EB58[28] = 
    "Doch, hier gibt es welchen.\000";

char lbl_8015EB74[12] = 
    "Ich wei\337.\000\000\000";

char lbl_8015EB80[13] = 
    "Keiner hier!\000";

char lbl_8015EB8D[3] = 
    "\000\000\000";

char lbl_8015EB90[22] = 
    "Wie kannst du nur auf\000";

char lbl_8015EBA6[2] = 
    "\000\000";

char lbl_8015EBA8[18] = 
    "mich drauftreten!\000";

char lbl_8015EBBA[2] = 
    "\000\000";

char lbl_8015EBBC[23] = 
    "Ich spiele gegen DICH\?\000";

char lbl_8015EBD3[1] = 
    "\000";

char lbl_8015EBD4[44] = 
    "Ich bin nicht klein. Ich bin in der Gr\366\337e\000\000\000";

char lbl_8015EC00[39] = 
    "benachteiligt, ok\? Jetzt hilf mir mal!\000";

char lbl_8015EC27[1] = 
    "\000";

char lbl_8015EC28[21] = 
    "Sieh her und staune!\000";

char lbl_8015EC3D[3] = 
    "\000\000\000";

char lbl_8015EC40[36] = 
    "Das macht alles zehn mal gr\366\337er.\000\000\000\000";

char lbl_8015EC64[25] = 
    "Das ist ein Big 10 Bang.\000";

char lbl_8015EC7D[3] = 
    "\000\000\000";

char lbl_8015EC80[12] = 
    "Sogar dich\?\000";

char lbl_8015EC8C[31] = 
    "Ziel einfach auf mich und los!\000";

char lbl_8015ECAB[1] = 
    "\000";

char lbl_8015ECAC[10] = 
    "Sehr gut.\000";

char lbl_8015ECB6[2] = 
    "\000\000";

char lbl_8015ECB8[24] = 
    "Jetzt bin ich B\326\326\326SE!\000\000\000";

char lbl_8015ECD0[20] = 
    "Vorsicht, Gro\337fu\337!\000\000";

char lbl_8015ECE4[13] = 
    "Unglaublich,\000";

char lbl_8015ECF1[3] = 
    "\000\000\000";

char lbl_8015ECF4[25] = 
    "tritt einfach auf Leute!\000";

char lbl_8015ED0D[3] = 
    "\000\000\000";

char lbl_8015ED10[16] = 
    "Tut mir Leid...\000";

char lbl_8015ED20[24] = 
    "Ehrlich\? Dann nimm das.\000";

char lbl_8015ED38[28] = 
    "H\344\? ... Nicht schon wieder!\000";

char lbl_8015ED54[28] = 
    "Ich k\374mmere mich um Papoo.\000\000";

char lbl_8015ED70[12] = 
    "Du um Pepe.\000";

char lbl_8015ED7C[28] = 
    "Auf die Pl\344tze... fertig...\000";

char lbl_8015ED98[28] = 
    "Zeit f\374r eine Tasse Tee!\000\000\000\000";

char lbl_8015EDB4[18] = 
    "Drei gegen einen\?\000";

char lbl_8015EDC6[2] = 
    "\000\000";

char lbl_8015EDC8[16] = 
    "Das ist unfair!\000";

char lbl_8015EDD8[20] = 
    "Ich bin so m\374de!\000\000\000\000";

char lbl_8015EDEC[32] = 
    "Wie w\344r's mit ein wenig Frolf\?\000\000";

char lbl_8015EE0C[40] = 
    "Ich k\366nnte ein Schl\344fchen vertragen.\000\000\000\000";

char lbl_8015EE34[19] = 
    "Na gut, ich komme.\000";

char lbl_8015EE47[1] = 
    "\000";

char lbl_8015EE48[16] = 
    "Ich bin bereit.\000";

char lbl_8015EE58[33] = 
    "Sie sollte ihren Spinat essen...\000";

char lbl_8015EE79[3] = 
    "\000\000\000";

char lbl_8015EE7C[23] = 
    "Nicht du schon wieder!\000";

char lbl_8015EE93[1] = 
    "\000";

char lbl_8015EE94[28] = 
    "Nein, nein. Ich bin diesmal\000";

char lbl_8015EEB0[13] = 
    "dein Gegner.\000";

char lbl_8015EEBD[3] = 
    "\000\000\000";

char lbl_8015EEC0[9] = 
    "Leg los!\000";

char lbl_8015EEC9[3] = 
    "\000\000\000";

char lbl_8015EECC[34] = 
    "Ich sagte, du spielst gegen mich!\000";

char lbl_8015EEEE[2] = 
    "\000\000";

char lbl_8015EEF0[37] = 
    "Und ich bin schwerer zu schlagen als\000";

char lbl_8015EF15[3] = 
    "\000\000\000";

char lbl_8015EF18[21] = 
    "diese Vogelscheuche!\000";

char lbl_8015EF2D[3] = 
    "\000\000\000";

char lbl_8015EF30[28] = 
    "Vogelscheuche\? Ich bin blo\337\000";

char lbl_8015EF4C[28] = 
    "ein bisschen \374berarbeitet!\000\000";

char lbl_8015EF68[37] = 
    "Sieh den Tatsachen ins Auge, Kleine.\000";

char lbl_8015EF8D[3] = 
    "\000\000\000";

char lbl_8015EF90[40] = 
    "Du bist eine l\344cherliche Prinzessin.\000\000\000\000";

char lbl_8015EFB8[17] = 
    "Nerv mich nicht.\000";

char lbl_8015EFC9[3] = 
    "\000\000\000";

char lbl_8015EFCC[22] = 
    "Dir verpass ich eine!\000";

char lbl_8015EFE2[2] = 
    "\000\000";

char lbl_8015EFE4[13] = 
    "Das tut weh!\000";

char lbl_8015EFF1[3] = 
    "\000\000\000";

char lbl_8015EFF4[10] = 
    "Recht so!\000";

char lbl_8015EFFE[2] = 
    "\000\000";

char lbl_8015F000[16] = 
    "Niemand hier...\000";

char lbl_8015F010[24] = 
    "Das ist merkw\374rdig...\000\000\000";

char lbl_8015F028[25] = 
    "Hab ich euch erschreckt\?\000";

char lbl_8015F041[3] = 
    "\000\000\000";

char lbl_8015F044[14] = 
    "Ein bisschen.\000";

char lbl_8015F052[2] = 
    "\000\000";

char lbl_8015F054[35] = 
    "Nur ein Scherz. Bereit zu spielen\?\000";

char lbl_8015F077[1] = 
    "\000";

char lbl_8015F078[32] = 
    "\304h, ich kann nicht widerstehen!\000";

char lbl_8015F098[34] = 
    "Meine Feder ist nicht aufgezogen.\000";

char lbl_8015F0BA[2] = 
    "\000\000";

char lbl_8015F0BC[36] = 
    "K\366nntest du mich bitte aufziehen\?\000\000\000";

char lbl_8015F0E0[13] = 
    "Deine Feder\?\000";

char lbl_8015F0ED[3] = 
    "\000\000\000";

char lbl_8015F0F0[11] = 
    "Gut genug\?\000";

char lbl_8015F0FB[1] = 
    "\000";

char lbl_8015F0FC[36] = 
    "Ah, du hast sie zu stark angezogen!\000";

char lbl_8015F120[29] = 
    "Vorsicht, ich werde gegen...\000";

char lbl_8015F13D[3] = 
    "\000\000\000";

char lbl_8015F140[14] = 
    "Schon wieder!\000";

char lbl_8015F14E[2] = 
    "\000\000";

char lbl_8015F150[9] = 
    "Hilfe...\000";

char lbl_8015F159[3] = 
    "\000\000\000";

char lbl_8015F15C[29] = 
    "meine Feder ist wieder lose!\000";

char lbl_8015F179[3] = 
    "\000\000\000";

char lbl_8015F17C[36] = 
    "K\366nntest du sie f\374r mich aufziehen\?\000";

char lbl_8015F1A0[28] = 
    "Oh, das f\374hlt sich gut an!\000\000";

char lbl_8015F1BC[13] = 
    "Was ist das\?\000";

char lbl_8015F1C9[3] = 
    "\000\000\000";

char lbl_8015F1CC[32] = 
    "Was war das f\374r ein Ger\344usch\?\000\000\000";

char lbl_8015F1EC[24] = 
    "\304h... nichts weiter...\000\000";

char lbl_8015F204[21] = 
    "Seltsam. Ich dachte,\000";

char lbl_8015F219[3] = 
    "\000\000\000";

char lbl_8015F21C[24] = 
    "ich h\344tte etwas geh\366rt.\000";

char lbl_8015F234[28] = 
    "Das bildest du dir nur ein!\000";

char lbl_8015F250[31] = 
    "Vielleicht brauchst du Urlaub.\000";

char lbl_8015F26F[1] = 
    "\000";

char lbl_8015F270[10] = 
    "Sieh mal,\000";

char lbl_8015F27A[2] = 
    "\000\000";

char lbl_8015F27C[23] = 
    "eine PlayBox Advanced!\000";

char lbl_8015F293[1] = 
    "\000";

char lbl_8015F294[28] = 
    "Eine tragbare Spielkonsole.\000";

char lbl_8015F2B0[32] = 
    "H\344nde weg! Wir spielen gerade.\000\000";

char lbl_8015F2D0[16] = 
    "Ich bin Whoosh.\000";

char lbl_8015F2E0[21] = 
    "Und hier ist Sparky.\000";

char lbl_8015F2F5[3] = 
    "\000\000\000";

char lbl_8015F2F8[20] = 
    "Wir sind die besten\000";

char lbl_8015F30C[22] = 
    "Computerspieler hier.\000";

char lbl_8015F322[2] = 
    "\000\000";

char lbl_8015F324[28] = 
    "Wir werden w\344hrend unserer\000\000";

char lbl_8015F340[28] = 
    "Frolf-Partie weiterspielen.\000";

char lbl_8015F35C[33] = 
    "Das ist unser Job, verstehst du\?\000";

char lbl_8015F37D[3] = 
    "\000\000\000";

char lbl_8015F380[30] = 
    "Ihr spielt Computerspiele und\000";

char lbl_8015F39E[2] = 
    "\000\000";

char lbl_8015F3A0[20] = 
    "Frolf gleichzeitig\?\000";

char lbl_8015F3B4[24] = 
    "Nat\374rlich... Anf\344nger!\000\000";

char lbl_8015F3CC[25] = 
    "Hey, Sparky, zeig ihnen,\000";

char lbl_8015F3E5[3] = 
    "\000\000\000";

char lbl_8015F3E8[25] = 
    "wie du Computer spielst,\000";

char lbl_8015F401[3] = 
    "\000\000\000";

char lbl_8015F404[20] = 
    "w\344hrend du einen\000\000\000\000";

char lbl_8015F418[20] = 
    "Superschlag machst\?\000";

char lbl_8015F42C[26] = 
    "He he he. Du wirst sehen,\000";

char lbl_8015F446[2] = 
    "\000\000";

char lbl_8015F448[17] = 
    "wir sind Spitze!\000";

char lbl_8015F459[3] = 
    "\000\000\000";

char lbl_8015F45C[20] = 
    "Bist du in Ordnung\?\000";

char lbl_8015F470[15] = 
    "Na ja, das war\000";

char lbl_8015F47F[1] = 
    "\000";

char lbl_8015F480[26] = 
    "nicht sehr beeindruckend!\000";

char lbl_8015F49A[2] = 
    "\000\000";

char lbl_8015F49C[12] = 
    "Alles klar\?\000";

char lbl_8015F4A8[27] = 
    "Hey, benimm dich nicht wie\000";

char lbl_8015F4C3[1] = 
    "\000";

char lbl_8015F4C4[23] = 
    "unser Kumpel, Kleiner.\000";

char lbl_8015F4DB[1] = 
    "\000";

char lbl_8015F4DC[22] = 
    "Letztes Mal haben wir\000";

char lbl_8015F4F2[2] = 
    "\000\000";

char lbl_8015F4F4[32] = 
    "einen kleinen Fehler gemacht - \000";

char lbl_8015F514[32] = 
    "sehr ungew\366hnlich f\374r uns - \000\000\000\000";

char lbl_8015F534[24] = 
    "aber diesmal zeigen wir\000";

char lbl_8015F54C[24] = 
    "dir seinen Superschlag!\000";

char lbl_8015F564[27] = 
    "Ok, pass jetzt gut auf und\000";

char lbl_8015F57F[1] = 
    "\000";

char lbl_8015F580[24] = 
    "lerne von den Meistern.\000";

char lbl_8015F598[29] = 
    "Ich gehe besser aus dem Weg.\000";

char lbl_8015F5B5[3] = 
    "\000\000\000";

char lbl_8015F5B8[14] = 
    "Also, Sparky!\000";

char lbl_8015F5C6[2] = 
    "\000\000";

char lbl_8015F5C8[29] = 
    "Zeig uns deinen Superschlag!\000";

char lbl_8015F5E5[3] = 
    "\000\000\000";

char lbl_8015F5E8[18] = 
    "Was ist hier los\?\000";

char lbl_8015F5FA[2] = 
    "\000\000";

char lbl_8015F5FC[31] = 
    "Hast du den Boss besiegt\? Wow!\000";

char lbl_8015F61B[1] = 
    "\000";

char lbl_8015F61C[20] = 
    "Das lernen die nie!\000";

char lbl_8015F630[14] = 
    "Das ist klar.\000";

char lbl_8015F63E[2] = 
    "\000\000";

char lbl_8015F640[22] = 
    "Hi, was gibt's Neues\?\000";

char lbl_8015F656[2] = 
    "\000\000";

char lbl_8015F658[19] = 
    "Nichts besonderes.\000";

char lbl_8015F66B[1] = 
    "\000";

char lbl_8015F66C[21] = 
    "Er sollte aufpassen,\000";

char lbl_8015F681[3] = 
    "\000\000\000";

char lbl_8015F684[22] = 
    "wo er damit hinzielt!\000";

char lbl_8015F69A[2] = 
    "\000\000";

char lbl_8015F69C[36] = 
    "Wo er wohl diese Klamotten her hat\?\000";

char lbl_8015F6C0[30] = 
    "Ich traue ihm nicht, pass auf\000";

char lbl_8015F6DE[2] = 
    "\000\000";

char lbl_8015F6E0[31] = 
    "dich auf, Scooter, in Ordnung\?\000";

char lbl_8015F6FF[1] = 
    "\000";

char lbl_8015F700[13] = 
    "Nein, nicht!\000";

char lbl_8015F70D[3] = 
    "\000\000\000";

char lbl_8015F710[16] = 
    "Ich frage mich,\000";

char lbl_8015F720[26] = 
    "ob er Rock and Roll kann\?\000";

char lbl_8015F73A[2] = 
    "\000\000";

char lbl_8015F73C[36] = 
    "wer mein n\344chster Gegner sein wird.\000";

char lbl_8015F760[28] = 
    "Was\? Keine weiteren Gegner\?\000";

char lbl_8015F77C[30] = 
    "Was\? Du hast alle geschlagen\?\000";

char lbl_8015F79A[2] = 
    "\000\000";

char lbl_8015F79C[45] = 
    "Das liegt daran, dass ich auf dich aufpasse!\000";

char lbl_8015F7C9[3] = 
    "\000\000\000";

char lbl_8015F7CC[18] = 
    "Und das bedeutet,\000";

char lbl_8015F7DE[2] = 
    "\000\000";

char lbl_8015F7E0[27] = 
    "dass ich der Champion bin!\000";

char lbl_8015F7FB[1] = 
    "\000";

char lbl_8015F7FC[26] = 
    "Ja! Ich hab es geschafft!\000";

char lbl_8015F816[2] = 
    "\000\000";

char lbl_8015F818[28] = 
    "Du hast gewonnen! Gewonnen!\000";

char lbl_8015F834[14] = 
    "Jetzt hol dir\000";

char lbl_8015F842[2] = 
    "\000\000";

char lbl_8015F844[30] = 
    "die Super-Ribbinit-Belohnung!\000";

char lbl_8015F862[2] = 
    "\000\000";

char lbl_8015F864[32] = 
    "Oh, h\344tte ich fast vergessen!\000\000\000";

char lbl_8015F884[32] = 
    "Entschuldigung, ich h\344tte gerne\000";

char lbl_8015F8A4[37] = 
    "meine Belohnung, das Super-Ribbinit.\000";

char lbl_8015F8C9[3] = 
    "\000\000\000";

char lbl_8015F8CC[19] = 
    "Bitte, komm schon!\000";

char lbl_8015F8DF[1] = 
    "\000";

char lbl_8015F8E0[10] = 
    "Oh, Boss!\000";

char lbl_8015F8EA[2] = 
    "\000\000";

char lbl_8015F8EC[15] = 
    "Hallo Kleiner!\000";

char lbl_8015F8FB[1] = 
    "\000";

char lbl_8015F8FC[31] = 
    "Nicht schlecht! Beeindruckend,\000";

char lbl_8015F91B[1] = 
    "\000";

char lbl_8015F91C[32] = 
    " dass du so weit gekommen bist.\000";

char lbl_8015F93C[31] = 
    "Aber es ist noch nicht vorbei!\000";

char lbl_8015F95B[1] = 
    "\000";

char lbl_8015F95C[26] = 
    "Ich bin dein Finalgegner!\000";

char lbl_8015F976[2] = 
    "\000\000";

char lbl_8015F978[12] = 
    "\334berrascht\?\000";

char lbl_8015F984[13] = 
    "Du dachtest,\000";

char lbl_8015F991[3] = 
    "\000\000\000";

char lbl_8015F994[36] = 
    "ich w\344re blo\337 eine Maschine, was\?\000\000\000";

char lbl_8015F9B8[23] = 
    "Ja, weil du eine bist!\000";

char lbl_8015F9CF[1] = 
    "\000";

char lbl_8015F9D0[14] = 
    "Stimmt nicht!\000";

char lbl_8015F9DE[2] = 
    "\000\000";

char lbl_8015F9E0[34] = 
    "Ich bin der Sponsor des Turniers,\000";

char lbl_8015FA02[2] = 
    "\000\000";

char lbl_8015FA04[28] = 
    " der angesehene Gumbah-Goo!\000";

char lbl_8015FA20[25] = 
    "Um der Welt zu beweisen,\000";

char lbl_8015FA39[3] = 
    "\000\000\000";

char lbl_8015FA3C[36] = 
    "dass ich der K\366nig des Frolf bin,\000\000\000";

char lbl_8015FA60[28] = 
    "der einzige Ribbit-K\366nig,\000\000\000";

char lbl_8015FA7C[13] = 
    "habe ich auf\000";

char lbl_8015FA89[3] = 
    "\000\000\000";

char lbl_8015FA8C[40] = 
    "den st\344rksten Herausforderer gewartet.\000\000";

char lbl_8015FAB4[25] = 
    "Wenn du gewinnen willst,\000";

char lbl_8015FACD[3] = 
    "\000\000\000";

char lbl_8015FAD0[24] = 
    "musst du mich schlagen!\000";

char lbl_8015FAE8[9] = 
    "Kapiert\?\000";

char lbl_8015FAF1[3] = 
    "\000\000\000";

char lbl_8015FAF4[20] = 
    "H\366rst du mir zu\?\000\000\000\000";

char lbl_8015FB08[26] = 
    "Die will ich wiederhaben!\000";

char lbl_8015FB22[2] = 
    "\000\000";

char lbl_8015FB24[33] = 
    "Scooter, mein Kleiner, sieh mal.\000";

char lbl_8015FB45[3] = 
    "\000\000\000";

char lbl_8015FB48[28] = 
    "Ein gro\337es Frolf-Turnier\?\000\000\000";

char lbl_8015FB64[23] = 
    "Lass mich mal sehen...\000";

char lbl_8015FB7B[1] = 
    "\000";

char lbl_8015FB7C[21] = 
    "die Belohnung ist...\000";

char lbl_8015FB91[3] = 
    "\000\000\000";

char lbl_8015FB94[17] = 
    "Super-Ribbinit\?!\000";

char lbl_8015FBA5[3] = 
    "\000\000\000";

char lbl_8015FBA8[16] = 
    "Ja, mein Junge!\000";

char lbl_8015FBB8[23] = 
    "Und darum sollst du an\000";

char lbl_8015FBCF[1] = 
    "\000";

char lbl_8015FBD0[24] = 
    "dem Turnier teilnehmen.\000";

char lbl_8015FBE8[14] = 
    "Und gewinnen.\000";

char lbl_8015FBF6[2] = 
    "\000\000";

char lbl_8015FBF8[39] = 
    "Bring das Super-Ribbinit nach Hause...\000";

char lbl_8015FC1F[1] = 
    "\000";

char lbl_8015FC20[27] = 
    "...und rette den Planeten!\000";

char lbl_8015FC3B[1] = 
    "\000";

char lbl_8015FC3C[12] = 
    "Aber K\366nig!\000";

char lbl_8015FC48[34] = 
    "Ich habe noch nie Frolf gespielt!\000";

char lbl_8015FC6A[2] = 
    "\000\000";

char lbl_8015FC6C[36] = 
    "Ich wei\337 gar nicht, was Frolf ist!\000\000";

char lbl_8015FC90[41] = 
    "Du benutzt einen Hammer, um einen Frosch\000";

char lbl_8015FCB9[3] = 
    "\000\000\000";

char lbl_8015FCBC[44] = 
    "durch die Luft zu schie\337en. Ganz einfach!\000\000\000";

char lbl_8015FCE8[40] = 
    "Scooter, du bist der einzige Zimmermann\000";

char lbl_8015FD10[21] = 
    "auf diesem Planeten.\000";

char lbl_8015FD25[3] = 
    "\000\000\000";

char lbl_8015FD28[26] = 
    "Niemand kann einen Hammer\000";

char lbl_8015FD42[2] = 
    "\000\000";

char lbl_8015FD44[21] = 
    "so schwingen wie du.\000";

char lbl_8015FD59[3] = 
    "\000\000\000";

char lbl_8015FD5C[36] = 
    "Das hei\337t, dass du offensichtlich\000\000\000";

char lbl_8015FD80[47] = 
    "der beste Frolf-Spieler auf dem Planeten bist.\000";

char lbl_8015FDAF[1] = 
    "\000";

char lbl_8015FDB0[23] = 
    "Entschuldige, aber ich\000";

char lbl_8015FDC7[1] = 
    "\000";

char lbl_8015FDC8[39] = 
    "habe noch nie einen Frosch geschlagen!\000";

char lbl_8015FDEF[1] = 
    "\000";

char lbl_8015FDF0[23] = 
    "Mach dir keine Sorgen!\000";

char lbl_8015FE07[1] = 
    "\000";

char lbl_8015FE08[39] = 
    "Wir haben das beste \"Frolf lernen\"-Set\000";

char lbl_8015FE2F[1] = 
    "\000";

char lbl_8015FE30[24] = 
    "des Universums gekauft!\000";

char lbl_8015FE48[33] = 
    "Stell mir deine Fragen zu Frolf!\000";

char lbl_8015FE69[3] = 
    "\000\000\000";

char lbl_8015FE6C[32] = 
    "Majest\344t! Ich hatte doch um das\000";

char lbl_8015FE8C[40] = 
    "beste Frolf-Set des Universums gebeten!\000";

char lbl_8015FEB4[32] = 
    "Entschuldige, das war zu teuer.\000";

char lbl_8015FED4[30] = 
    "Aber das hier war im Angebot.\000";

char lbl_8015FEF2[2] = 
    "\000\000";

char lbl_8015FEF4[33] = 
    "Du Geizhalz! Die Zukunft unseres\000";

char lbl_8015FF15[3] = 
    "\000\000\000";

char lbl_8015FF18[28] = 
    "Planeten h\344ngt davon ab!\000\000\000\000";

char lbl_8015FF34[20] = 
    "H\366r zu, Scooter.\000\000\000\000";

char lbl_8015FF48[27] = 
    "Pass gut auf, wenn Picwick\000";

char lbl_8015FF63[1] = 
    "\000";

char lbl_8015FF64[32] = 
    "dir etwas erkl\344rt... und bitte\000\000";

char lbl_8015FF84[21] = 
    "bring auf jeden Fall\000";

char lbl_8015FF99[3] = 
    "\000\000\000";

char lbl_8015FF9C[32] = 
    "das Super-Ribbinit mit zur\374ck!\000\000";

char lbl_8015FFBC[17] = 
    "Versau es nicht!\000";

char lbl_8015FFCD[3] = 
    "\000\000\000";

char lbl_8015FFD0[13] = 
    "Keine Angst.\000";

char lbl_8015FFDD[3] = 
    "\000\000\000";

char lbl_8015FFE0[26] = 
    "Hey, er hat mich gemeint!\000";

char lbl_8015FFFA[2] = 
    "\000\000";

char lbl_8015FFFC[20] = 
    "Ah, es ist Scooter!\000";

char lbl_80160010[30] = 
    "Danke, dass du gekommen bist,\000";

char lbl_8016002E[2] = 
    "\000\000";

char lbl_80160030[12] = 
    "mein Junge.\000";

char lbl_8016003C[32] = 
    "Brauchst du meine Hilfe, K\366nig\?\000";

char lbl_8016005C[38] = 
    "Wir sind verloren! Wir sind verloren!\000";

char lbl_80160082[2] = 
    "\000\000";

char lbl_80160084[14] = 
    "Ich sage dir,\000";

char lbl_80160092[2] = 
    "\000\000";

char lbl_80160094[41] = 
    "dieser Planet ist dem Untergang geweiht!\000";

char lbl_801600BD[3] = 
    "\000\000\000";

char lbl_801600C0[31] = 
    "Das ist das Ende, mein Freund!\000";

char lbl_801600DF[1] = 
    "\000";

char lbl_801600E0[14] = 
    "Sag Lebewohl!\000";

char lbl_801600EE[2] = 
    "\000\000";

char lbl_801600F0[24] = 
    "Eine Bande von Ganoven,\000";

char lbl_80160108[17] = 
    "die Oinka-Trons,\000";

char lbl_80160119[3] = 
    "\000\000\000";

char lbl_8016011C[26] = 
    "erobern unseren Planeten!\000";

char lbl_80160136[2] = 
    "\000\000";

char lbl_80160138[15] = 
    "Was\? Eroberer\?\000";

char lbl_80160147[1] = 
    "\000";

char lbl_80160148[38] = 
    "Die Oinka-Trons wollen mit uns reden!\000";

char lbl_8016016E[2] = 
    "\000\000";

char lbl_80160170[42] = 
    "Gut! Hast du die Kleinigkeit vorbereitet,\000";

char lbl_8016019A[2] = 
    "\000\000";

char lbl_8016019C[30] = 
    "um die ich dich gebeten habe\?\000";

char lbl_801601BA[2] = 
    "\000\000";

char lbl_801601BC[40] = 
    "H\366rt jetzt gut zu, denk nicht daran,\000\000\000\000";

char lbl_801601E4[20] = 
    "mich zu ignorieren!\000";

char lbl_801601F8[40] = 
    "Ich bin der ber\374chtigte Kapit\344n Oinka,\000\000";

char lbl_80160220[32] = 
    "K\366nig des Planeten Oinka-Tron.\000\000";

char lbl_80160240[35] = 
    "Passt gut auf, wenn ihr scheitert,\000";

char lbl_80160263[1] = 
    "\000";

char lbl_80160264[20] = 
    "wird das passieren:\000";

char lbl_80160278[39] = 
    "Wenn ihr euren netten kleinen Planeten\000";

char lbl_8016029F[1] = 
    "\000";

char lbl_801602A0[31] = 
    "nicht explodieren sehen wollt,\000";

char lbl_801602BF[1] = 
    "\000";

char lbl_801602C0[23] = 
    "solltet ihr mir sofort\000";

char lbl_801602D7[1] = 
    "\000";

char lbl_801602D8[30] = 
    "ihr-wisst-schon-was besorgen.\000";

char lbl_801602F6[2] = 
    "\000\000";

char lbl_801602F8[36] = 
    "Das ist furchtbar! F\374rchterlich!\000\000\000\000";

char lbl_8016031C[39] = 
    "Was machen wir nur\? Wir sind verloren!\000";

char lbl_80160343[1] = 
    "\000";

char lbl_80160344[22] = 
    "Ich kapier das nicht.\000";

char lbl_8016035A[2] = 
    "\000\000";

char lbl_8016035C[40] = 
    "Was will Kapit\344n Oinka denn von uns\?\000\000\000\000";

char lbl_80160384[10] = 
    "Das hier!\000";

char lbl_8016038E[2] = 
    "\000\000";

char lbl_80160390[29] = 
    "Was, eine Play Box Advanced\?\000";

char lbl_801603AD[3] = 
    "\000\000\000";

char lbl_801603B0[37] = 
    "Nein, er will die komplette Sammlung\000";

char lbl_801603D5[3] = 
    "\000\000\000";

char lbl_801603D8[21] = 
    "von Tipps und Tricks\000";

char lbl_801603ED[3] = 
    "\000\000\000";

char lbl_801603F0[36] = 
    "f\374r das Spiel Mega-Zapper-Men 2.\000\000\000\000";

char lbl_80160414[32] = 
    "Bist du sicher\? Daf\374r greifen\000\000\000";

char lbl_80160434[25] = 
    "die unseren Planeten an\?\000";

char lbl_8016044D[3] = 
    "\000\000\000";

char lbl_80160450[32] = 
    "Scooter, du musst herausfinden,\000";

char lbl_80160470[30] = 
    "wie man dieses Spiel gewinnt.\000";

char lbl_8016048E[2] = 
    "\000\000";

char lbl_80160490[37] = 
    "Bitte - du musst das Spiel gewinnen,\000";

char lbl_801604B5[3] = 
    "\000\000\000";

char lbl_801604B8[24] = 
    "damit du Kapit\344n Oinka\000\000";

char lbl_801604D0[33] = 
    "die Tipps & Tricks geben kannst.\000";

char lbl_801604F1[3] = 
    "\000\000\000";

char lbl_801604F4[20] = 
    "Ich wei\337 nicht...\000\000\000";

char lbl_80160508[25] = 
    "Mega-Zapper ist wirklich\000";

char lbl_80160521[3] = 
    "\000\000\000";

char lbl_80160524[26] = 
    " ein sehr schweres Spiel.\000";

char lbl_8016053E[2] = 
    "\000\000";

char lbl_80160540[34] = 
    "Ich hab es schon so oft versucht,\000";

char lbl_80160562[2] = 
    "\000\000";

char lbl_80160564[32] = 
    "Nein. Das will ich nicht h\366ren!\000";

char lbl_80160584[20] = 
    "Keine Sorge, K\366nig!\000";

char lbl_80160598[40] = 
    "Ich habe zuf\344llig ein paar gute Ideen.\000\000";

char lbl_801605C0[32] = 
    "Wenn ich mich richtig erinnere,\000";

char lbl_801605E0[24] = 
    "haben Sparky und Whoosh\000";

char lbl_801605F8[24] = 
    "eine komplette Sammlung\000";

char lbl_80160610[28] = 
    "von Tipps & Tricks-B\374chern.\000";

char lbl_8016062C[32] = 
    "Willst du alle Tipps und Tricks\000";

char lbl_8016064C[32] = 
    "f\374r Mega-Zapper-Men 2 kaufen\?\000\000\000";

char lbl_8016066C[32] = 
    "Keine Sorge, \374berlass das mir.\000\000";

char lbl_8016068C[30] = 
    "Ich gehe und besorge sie dir!\000";

char lbl_801606AA[2] = 
    "\000\000";

char lbl_801606AC[32] = 
    "Wir z\344hlen auf dich, Scooter!\000\000\000";

char lbl_801606CC[18] = 
    "Picwick! Hierher!\000";

char lbl_801606DE[2] = 
    "\000\000";

char lbl_801606E0[20] = 
    "Es tut mir so Leid!\000";

char lbl_801606F4[21] = 
    "Also, weiter mit dem\000";

char lbl_80160709[3] = 
    "\000\000\000";

char lbl_8016070C[24] = 
    "Frolf-Intensivtraining!\000";

char lbl_80160724[23] = 
    "Es wird nicht einfach,\000";

char lbl_8016073B[1] = 
    "\000";

char lbl_8016073C[20] = 
    "Sparky zu schlagen.\000";

char lbl_80160750[12] = 
    "Los geht's!\000";

char lbl_8016075C[29] = 
    "Oh Mann! Wir haben verloren!\000";

char lbl_80160779[3] = 
    "\000\000\000";

char lbl_8016077C[24] = 
    "Wir haben es geschafft!\000";

char lbl_80160794[20] = 
    "\304h... Entschuldige,\000";

char lbl_801607A8[30] = 
    "...ich suche eine Ausgabe von\000";

char lbl_801607C6[2] = 
    "\000\000";

char lbl_801607C8[40] = 
    "\"Tipps & Tricks\" f\374r Mega-Zapper-Men 2.\000";

char lbl_801607F0[24] = 
    "Verkaufst du mir deine\?\000";

char lbl_80160808[28] = 
    "Was\? \"Tipps & Tricks\" f\374r\000\000\000";

char lbl_80160824[16] = 
    "das alte Spiel\?\000";

char lbl_80160834[9] = 
    "Na ja...\000";

char lbl_8016083D[3] = 
    "\000\000\000";

char lbl_80160840[38] = 
    "Wir hatten mal eine Ausgabe davon...,\000";

char lbl_80160866[2] = 
    "\000\000";

char lbl_80160868[34] = 
    "aber wir brauchten sie nicht mehr\000";

char lbl_8016088A[2] = 
    "\000\000";

char lbl_8016088C[30] = 
    "und haben sie weggeschmissen.\000";

char lbl_801608AA[2] = 
    "\000\000";

char lbl_801608AC[14] = 
    "Was\? Oh nein!\000";

char lbl_801608BA[2] = 
    "\000\000";

char lbl_801608BC[22] = 
    "Was machen wir jetzt\?\000";

char lbl_801608D2[2] = 
    "\000\000";

char lbl_801608D4[28] = 
    "Du hast es nicht geschafft,\000";

char lbl_801608F0[38] = 
    "mir die \"Tipps & Tricks\" zu besorgen\?\000";

char lbl_80160916[2] = 
    "\000\000";

char lbl_80160918[28] = 
    "...Meine Geduld ist am Ende\000";

char lbl_80160934[36] = 
    "...Es wird Zeit f\374r \"Oinkas Rache\"!\000";

char lbl_80160958[11] = 
    "Geschafft!\000";

char lbl_80160963[1] = 
    "\000";

char lbl_80160964[27] = 
    "Alle Levels durchgespielt!\000";

char lbl_8016097F[1] = 
    "\000";

char lbl_80160980[35] = 
    "Hey! Ich hab es endlich geschafft,\000";

char lbl_801609A3[1] = 
    "\000";

char lbl_801609A4[42] = 
    "Scooter! Ich habe Mega-Zapper geschlagen.\000";

char lbl_801609CE[2] = 
    "\000\000";

char lbl_801609D0[24] = 
    "Ja! Hat Spa\337 gemacht!\000\000\000";

char lbl_801609E8[21] = 
    "Wow! Nicht schlecht!\000";

char lbl_801609FD[3] = 
    "\000\000\000";

char lbl_80160A00[29] = 
    "Super! Du hast es geschafft!\000";

char lbl_80160A1D[3] = 
    "\000\000\000";

char lbl_80160A20[41] = 
    "Du hast uns gerettet, Picwick! Gerettet!\000";

char lbl_80160A49[3] = 
    "\000\000\000";

char lbl_80160A4C[22] = 
    "Gehen wir nach Hause.\000";

char lbl_80160A62[2] = 
    "\000\000";

char lbl_80160A64[12] = 
    "In Ordnung!\000";

char lbl_80160A70[24] = 
    "Hm, merkw\374rdige Sache!\000\000";

char lbl_80160A88[21] = 
    "Wer braucht schon so\000";

char lbl_80160A9D[3] = 
    "\000\000\000";

char lbl_80160AA0[33] = 
    "ein altes \"Tipps & Tricks\"-Buch\?\000";

char lbl_80160AC1[3] = 
    "\000\000\000";

char lbl_80160AC4[31] = 
    "Dieser Korb-Typ ist vielleicht\000";

char lbl_80160AE3[1] = 
    "\000";

char lbl_80160AE4[38] = 
    "ein besserer Computerspieler als ich.\000";

char lbl_80160B0A[2] = 
    "\000\000";

char lbl_80160B0C[32] = 
    "Was\? Spinnst du\? Besser als DU\?\000";

char lbl_80160B2C[20] = 
    "Rei\337 dich zusammen!\000";

char lbl_80160B40[29] = 
    "Oh Mann, ich bin ein Looser!\000";

char lbl_80160B5D[3] = 
    "\000\000\000";

char lbl_80160B60[18] = 
    "Der Gegenstand...\000";

char lbl_80160B72[2] = 
    "\000\000";

char lbl_80160B74[14] = 
    "Entschuldige,\000";

char lbl_80160B82[2] = 
    "\000\000";

char lbl_80160B84[26] = 
    "ich bin nicht aufgezogen.\000";

char lbl_80160B9E[2] = 
    "\000\000";

char lbl_80160BA0[13] = 
    "Meine Feder,\000";

char lbl_80160BAD[3] = 
    "\000\000\000";

char lbl_80160BB0[28] = 
    "k\366nntest du sie aufziehen\?\000\000";

char lbl_80160BCC[40] = 
    "Der spezielle Gegenstand ist... Moment.\000";

char lbl_80160BF4[41] = 
    "Du hast mich wieder zu stark aufgezogen!\000";

char lbl_80160C1D[3] = 
    "\000\000\000";

char lbl_80160C20[36] = 
    " Ich f\374rchte, ich werde... Ahhhh!\000\000\000";

char lbl_80160C44[40] = 
    "Ich werde mich da nie dran gew\366hnen.\000\000\000\000";

char lbl_80160C6C[13] = 
    "Ah, Scooter!\000";

char lbl_80160C79[3] = 
    "\000\000\000";

char lbl_80160C7C[26] = 
    "Grazie per essere venuto.\000";

char lbl_80160C96[2] = 
    "\000\000";

char lbl_80160C98[28] = 
    "Hai bisogno di me, Maest\340\?\000\000";

char lbl_80160CB4[28] = 
    "Beh... a dire la verit\340,\000\000\000\000";

char lbl_80160CD0[29] = 
    "abbiamo un piccolo problema.\000";

char lbl_80160CED[3] = 
    "\000\000\000";

char lbl_80160CF0[21] = 
    "Ahem! Beh... vedi...\000";

char lbl_80160D05[3] = 
    "\000\000\000";

char lbl_80160D08[24] = 
    "Ah! \310 finita! \310 finita!\000";

char lbl_80160D20[17] = 
    "Siamo spacciati!\000";

char lbl_80160D31[3] = 
    "\000\000\000";

char lbl_80160D34[28] = 
    "Questo pianeta \350 spacciato!\000";

char lbl_80160D50[32] = 
    "Ogni traccia di vita sparir\340!\000\000\000";

char lbl_80160D70[9] = 
    "Altezza!\000";

char lbl_80160D79[3] = 
    "\000\000\000";

char lbl_80160D7C[25] = 
    "Saremo sinceri con te...\000";

char lbl_80160D95[3] = 
    "\000\000\000";

char lbl_80160D98[29] = 
    "La nostra scorta di Cracrite\000";

char lbl_80160DB5[3] = 
    "\000\000\000";

char lbl_80160DB8[34] = 
    "si sta drammaticamente riducendo.\000";

char lbl_80160DDA[2] = 
    "\000\000";

char lbl_80160DDC[35] = 
    "Oh, no! Vuoi dire quella Cracrite\?\000";

char lbl_80160DFF[1] = 
    "\000";

char lbl_80160E00[28] = 
    "La fonte di TUTTA l'energia\000";

char lbl_80160E1C[24] = 
    "del nostro bel pianeta.\000";

char lbl_80160E34[24] = 
    "La si potrebbe chiamare\000";

char lbl_80160E4C[18] = 
    "\"Essenza vitale\".\000";

char lbl_80160E5E[2] = 
    "\000\000";

char lbl_80160E60[28] = 
    "Basta! Non voglio guardare!\000";

char lbl_80160E7C[10] = 
    "Sentiamo,\000";

char lbl_80160E86[2] = 
    "\000\000";

char lbl_80160E88[30] = 
    "quanta Cracrite resta ancora\?\000";

char lbl_80160EA6[2] = 
    "\000\000";

char lbl_80160EA8[24] = 
    "E continua a diminuire!\000";

char lbl_80160EC0[16] = 
    "\310 un disastro!\000\000";

char lbl_80160ED0[32] = 
    "Di questo passo si esaurir\340...\000\000";

char lbl_80160EF0[24] = 
    "Il nostro amato pianeta\000";

char lbl_80160F08[20] = 
    "sar\340 spacciato...\000\000\000";

char lbl_80160F1C[20] = 
    "Basta! \310 orribile!\000\000";

char lbl_80160F30[28] = 
    "Ahem! Come vedi, Scooter...\000";

char lbl_80160F4C[25] = 
    "l'unico modo per salvare\000";

char lbl_80160F65[3] = 
    "\000\000\000";

char lbl_80160F68[16] = 
    "il pianeta \350...\000";

char lbl_80160F78[34] = 
    "trovare nuove scorte di Cracrite.\000";

char lbl_80160F9A[2] = 
    "\000\000";

char lbl_80160F9C[27] = 
    "Dunque, ti chiedo di farmi\000";

char lbl_80160FB7[1] = 
    "\000";

char lbl_80160FB8[26] = 
    "un piccolo grande favore.\000";

char lbl_80160FD2[2] = 
    "\000\000";

char lbl_80160FD4[20] = 
    "Lascia perdere ci\362\000\000";

char lbl_80160FE8[19] = 
    "che stai facendo e\000";

char lbl_80160FFB[1] = 
    "\000";

char lbl_80160FFC[32] = 
    "cerca nuove scorte di Cracrite!\000";

char lbl_8016101C[16] = 
    "Chiedo scusa\?!\?\000";

char lbl_8016102C[24] = 
    "Perch\351 ti preoccupi\?\000\000\000\000";

char lbl_80161044[20] = 
    "Ho pensato a tutto.\000";

char lbl_80161058[35] = 
    "per quanto riguarda la Cracrite...\000";

char lbl_8016107B[1] = 
    "\000";

char lbl_8016107C[14] = 
    "Non saprei...\000";

char lbl_8016108A[2] = 
    "\000\000";

char lbl_8016108C[29] = 
    "non sono sicuro di trovarla.\000";

char lbl_801610A9[3] = 
    "\000\000\000";

char lbl_801610AC[16] = 
    "Sar\340 difficile.\000";

char lbl_801610BC[30] = 
    "So che puoi farcela, Scooter!\000";

char lbl_801610DA[2] = 
    "\000\000";

char lbl_801610DC[21] = 
    "Per questa missione,\000";

char lbl_801610F1[3] = 
    "\000\000\000";

char lbl_801610F4[27] = 
    "dovrai imparare il Ranolf.\000";

char lbl_8016110F[1] = 
    "\000";

char lbl_80161110[22] = 
    "Va bene, ci penso io!\000";

char lbl_80161126[2] = 
    "\000\000";

char lbl_80161128[14] = 
    "Oh, ci siamo!\000";

char lbl_80161136[2] = 
    "\000\000";

char lbl_80161138[32] = 
    "Quella \350 la nostra prima meta,\000\000";

char lbl_80161158[27] = 
    "Ribbetopia. Sai cosa fare!\000";

char lbl_80161173[1] = 
    "\000";

char lbl_80161174[17] = 
    "Atterriamo, ora!\000";

char lbl_80161185[3] = 
    "\000\000\000";

char lbl_80161188[10] = 
    "Ricevuto!\000";

char lbl_80161192[2] = 
    "\000\000";

char lbl_80161194[32] = 
    "\310 ora di allenarsi a Ranolf!\000\000\000\000";

char lbl_801611B4[15] = 
    "A proposito...\000";

char lbl_801611C3[1] = 
    "\000";

char lbl_801611C4[26] = 
    "Credo che siamo atterrati\000";

char lbl_801611DE[2] = 
    "\000\000";

char lbl_801611E0[21] = 
    "nel posto sbagliato!\000";

char lbl_801611F5[3] = 
    "\000\000\000";

char lbl_801611F8[24] = 
    "Tu chi sei esattamente\?\000";

char lbl_80161210[26] = 
    "Chi, io\? Sono un arbitro.\000";

char lbl_8016122A[2] = 
    "\000\000";

char lbl_8016122C[10] = 
    "Comunque,\000";

char lbl_80161236[2] = 
    "\000\000";

char lbl_80161238[39] = 
    "i tuoi avversari ti stanno aspettando.\000";

char lbl_8016125F[1] = 
    "\000";

char lbl_80161260[34] = 
    "Diamo inizio al torneo di Ranolf!\000";

char lbl_80161282[2] = 
    "\000\000";

char lbl_80161284[12] = 
    "Un arbitro\?\000";

char lbl_80161290[40] = 
    "Ma sono sempre cos\354 raccapriccianti\?\000\000\000\000";

char lbl_801612B8[20] = 
    "Non mi fido di lui.\000";

char lbl_801612CC[12] = 
    "\310 ambiguo.\000\000";

char lbl_801612D8[30] = 
    "Ehiii! Tutti a bordo del VSR!\000";

char lbl_801612F6[2] = 
    "\000\000";

char lbl_801612F8[16] = 
    "Forza! Andiamo!\000";

char lbl_80161308[17] = 
    "Dobbiamo andare\?\000";

char lbl_80161319[3] = 
    "\000\000\000";

char lbl_8016131C[16] = 
    "No! Guardalo...\000";

char lbl_8016132C[28] = 
    "...\350 un tipo troppo strano!\000";

char lbl_80161348[19] = 
    "Almeno io non sono\000";

char lbl_8016135B[1] = 
    "\000";

char lbl_8016135C[22] = 
    "un cestino da picnic!\000";

char lbl_80161372[2] = 
    "\000\000";

char lbl_80161374[16] = 
    "ARGH! Ho perso!\000";

char lbl_80161384[23] = 
    "sei il nuovo campione.\000";

char lbl_8016139B[1] = 
    "\000";

char lbl_8016139C[22] = 
    "Il nuovo Ribbit King.\000";

char lbl_801613B2[2] = 
    "\000\000";

char lbl_801613B4[14] = 
    "Ehi! Va bene!\000";

char lbl_801613C2[2] = 
    "\000\000";

char lbl_801613C4[28] = 
    "Congratulazioni, hai vinto.\000";

char lbl_801613E0[28] = 
    "La coppa di Ranolf \350 tua!\000\000\000";

char lbl_801613FC[9] = 
    "Va bene!\000";

char lbl_80161405[3] = 
    "\000\000\000";

char lbl_80161408[29] = 
    "Ehi, Scooter... La Cracrite!\000";

char lbl_80161425[3] = 
    "\000\000\000";

char lbl_80161428[12] = 
    "Oh! Giusto!\000";

char lbl_80161434[32] = 
    "Ehm... dov'\350 il vero premio,\000\000\000\000";

char lbl_80161454[13] = 
    "la Cracrite\?\000";

char lbl_80161461[3] = 
    "\000\000\000";

char lbl_80161464[21] = 
    "Ehi, dammi il tempo!\000";

char lbl_80161479[3] = 
    "\000\000\000";

char lbl_8016147C[12] = 
    "Tutta l\354\?!\?\000";

char lbl_80161488[18] = 
    "Vorrai scherzare!\000";

char lbl_8016149A[2] = 
    "\000\000";

char lbl_8016149C[16] = 
    "No, temo di no.\000";

char lbl_801614AC[32] = 
    "Mi stai accusando di derubarti\?\000";

char lbl_801614CC[16] = 
    "Non insultarmi!\000";

char lbl_801614DC[28] = 
    "Ma insomma! \310 grande come\000\000\000";

char lbl_801614F8[29] = 
    "la foto di questo volantino!\000";

char lbl_80161515[3] = 
    "\000\000\000";

char lbl_80161518[34] = 
    "Forse NON ti ho spiegato tutto...\000";

char lbl_8016153A[2] = 
    "\000\000";

char lbl_8016153C[12] = 
    "Oh, nooooo!\000";

char lbl_80161548[30] = 
    "Siamo proprio nei guai, vero\?\000";

char lbl_80161566[2] = 
    "\000\000";

char lbl_80161568[23] = 
    "Che cosa diremo al re\?\000";

char lbl_8016157F[1] = 
    "\000";

char lbl_80161580[12] = 
    "La verit\340.\000\000";

char lbl_8016158C[21] = 
    "Riusciremo a salvare\000";

char lbl_801615A1[3] = 
    "\000\000\000";

char lbl_801615A4[21] = 
    "il pianeta Ribbitron\000";

char lbl_801615B9[3] = 
    "\000\000\000";

char lbl_801615BC[40] = 
    "con un pezzo di Cracrite cos\354 piccolo\?\000\000";

char lbl_801615E4[20] = 
    "Non c'\350 speranza!\000\000\000";

char lbl_801615F8[38] = 
    "Ce ne vuole almeno dieci volte tanta.\000";

char lbl_8016161E[2] = 
    "\000\000";

char lbl_80161620[25] = 
    "Hai detto \"dieci volte\"\?\000";

char lbl_80161639[3] = 
    "\000\000\000";

char lbl_8016163C[20] = 
    "S\354, dieci volte.\000\000\000\000";

char lbl_80161650[15] = 
    "Dieci volte\?!\?\000";

char lbl_8016165F[1] = 
    "\000";

char lbl_80161660[12] = 
    "Fantastico!\000";

char lbl_8016166C[18] = 
    "Il decuplicatore!\000";

char lbl_8016167E[2] = 
    "\000\000";

char lbl_80161680[25] = 
    "Dev'essere qui dentro...\000";

char lbl_80161699[3] = 
    "\000\000\000";

char lbl_8016169C[21] = 
    "Dopo averla usata...\000";

char lbl_801616B1[3] = 
    "\000\000\000";

char lbl_801616B4[14] = 
    "saremo salvi!\000";

char lbl_801616C2[2] = 
    "\000\000";

char lbl_801616C4[16] = 
    "Urr\340! Funziona!\000";

char lbl_801616D4[28] = 
    " Perfetto! C'\350 speranza!\000\000\000\000";

char lbl_801616F0[23] = 
    "E ora, la fase finale!\000";

char lbl_80161707[1] = 
    "\000";

char lbl_80161708[18] = 
    "Uh... Non ancora!\000";

char lbl_8016171A[2] = 
    "\000\000";

char lbl_8016171C[28] = 
    "Non si doveva attivare qui!\000";

char lbl_80161738[20] = 
    "Oops! GRAVE errore!\000";

char lbl_8016174C[21] = 
    "Aargh! Mi schiaccia!\000";

char lbl_80161761[3] = 
    "\000\000\000";

char lbl_80161764[20] = 
    "Non c'\350 pi\371 spazio!\000";

char lbl_80161778[21] = 
    "Non posso respirare!\000";

char lbl_8016178D[3] = 
    "\000\000\000";

char lbl_80161790[26] = 
    "Sei tu il mio avversario!\000";

char lbl_801617AA[2] = 
    "\000\000";

char lbl_801617AC[26] = 
    "Conosco il kung fu! Yaaa!\000";

char lbl_801617C6[2] = 
    "\000\000";

char lbl_801617C8[33] = 
    "ma non stiamo giocando a Ranolf\?\000";

char lbl_801617E9[3] = 
    "\000\000\000";

char lbl_801617EC[12] = 
    "Oh. \310 vero!\000";

char lbl_801617F8[14] = 
    "Ehi, aspetta!\000";

char lbl_80161806[2] = 
    "\000\000";

char lbl_80161808[12] = 
    "Finalmente!\000";

char lbl_80161814[27] = 
    "Il momento della vendetta!\000";

char lbl_8016182F[1] = 
    "\000";

char lbl_80161830[24] = 
    "Ehi, \350 solo un panda.\000\000\000";

char lbl_80161848[17] = 
    "\"Solo un panda\?\"\000";

char lbl_80161859[3] = 
    "\000\000\000";

char lbl_8016185C[16] = 
    "Trema di paura!\000";

char lbl_8016186C[15] = 
    "Non respiro...\000";

char lbl_8016187B[1] = 
    "\000";

char lbl_8016187C[20] = 
    "non c'\350 ossigeno!\000\000\000";

char lbl_80161890[12] = 
    "S\354 che c'\350.\000";

char lbl_8016189C[11] = 
    "Lo sapevo.\000";

char lbl_801618A7[1] = 
    "\000";

char lbl_801618A8[28] = 
    "Eh\? Qui non c'\350 nessuno.\000\000\000\000";

char lbl_801618C4[24] = 
    "Ahi ahi ahi ahi ahiiii!\000";

char lbl_801618DC[27] = 
    "Ehi, come osi calpestarmi,\000";

char lbl_801618F7[1] = 
    "\000";

char lbl_801618F8[12] = 
    "mascalzone!\000";

char lbl_80161904[23] = 
    "Eh\? Dovrei giocare con\000";

char lbl_8016191B[1] = 
    "\000";

char lbl_8016191C[20] = 
    "un microbo come te\?\000";

char lbl_80161930[38] = 
    "Non sono piccolo, sono formato sfida.\000";

char lbl_80161956[2] = 
    "\000\000";

char lbl_80161958[24] = 
    "Ora dammi una mano, eh\?\000";

char lbl_80161970[24] = 
    "Adesso guarda e impara.\000";

char lbl_80161988[32] = 
    "Questo pu\362 ingrandire 10 volte\000\000";

char lbl_801619A8[16] = 
    "qualsiasi cosa.\000";

char lbl_801619B8[20] = 
    "\310 un decuplicatore.\000";

char lbl_801619CC[20] = 
    "Cio\350, perfino te\?\000\000\000";

char lbl_801619E0[36] = 
    "S\354, puntalo su di me e azionalo!\000\000\000\000";

char lbl_80161A04[12] = 
    "Uh... cos\354\?\000";

char lbl_80161A10[29] = 
    "Ora sono davvero pericoloso!\000";

char lbl_80161A2D[3] = 
    "\000\000\000";

char lbl_80161A30[18] = 
    "Attento, piedone!\000";

char lbl_80161A42[2] = 
    "\000\000";

char lbl_80161A44[19] = 
    "Ce l'hai per vizio\000";

char lbl_80161A57[1] = 
    "\000";

char lbl_80161A58[24] = 
    "di calpestare la gente!\000";

char lbl_80161A70[17] = 
    "Uh! Mi spiace...\000";

char lbl_80161A81[3] = 
    "\000\000\000";

char lbl_80161A84[32] = 
    "Ah, s\354\? Allora prendi questo.\000\000\000";

char lbl_80161AA4[15] = 
    "Eh\? No, basta!\000";

char lbl_80161AB3[1] = 
    "\000";

char lbl_80161AB4[23] = 
    "Io mi occupo di Papoo,\000";

char lbl_80161ACB[1] = 
    "\000";

char lbl_80161ACC[12] = 
    "tu di Pepe.\000";

char lbl_80161AD8[20] = 
    "Pronti, ai posti...\000";

char lbl_80161AEC[24] = 
    "OK, \350 ora di tirare!\000\000\000\000";

char lbl_80161B04[32] = 
    "Tre contro uno\? Non \350 giusto!\000\000\000";

char lbl_80161B24[20] = 
    "Sono cos\354 stanca...\000";

char lbl_80161B38[33] = 
    "che ne dici di giocare a Ranolf\?\000";

char lbl_80161B59[3] = 
    "\000\000\000";

char lbl_80161B5C[32] = 
    "Vorrei schiacciare un pisolino.\000";

char lbl_80161B7C[15] = 
    "OK, ci sono...\000";

char lbl_80161B8B[1] = 
    "\000";

char lbl_80161B8C[17] = 
    "Ora sono pronta.\000";

char lbl_80161B9D[3] = 
    "\000\000\000";

char lbl_80161BA0[33] = 
    "Dovrebbe mangiare gli spinaci...\000";

char lbl_80161BC1[3] = 
    "\000\000\000";

char lbl_80161BC4[13] = 
    "Ancora tu\?!\?\000";

char lbl_80161BD1[3] = 
    "\000\000\000";

char lbl_80161BD4[32] = 
    "Stavolta ti batti contro di me.\000";

char lbl_80161BF4[13] = 
    "Fatti sotto!\000";

char lbl_80161C01[3] = 
    "\000\000\000";

char lbl_80161C04[38] = 
    "Ho detto che ora giochi contro di me.\000";

char lbl_80161C2A[2] = 
    "\000\000";

char lbl_80161C2C[40] = 
    "E sono molto pi\371 difficile da battere\000\000\000";

char lbl_80161C54[23] = 
    "di questa mollacciona!\000";

char lbl_80161C6B[1] = 
    "\000";

char lbl_80161C6C[32] = 
    "Come osi chiamarmi mollacciona\?\000";

char lbl_80161C8C[22] = 
    "Sono solo affaticata!\000";

char lbl_80161CA2[2] = 
    "\000\000";

char lbl_80161CA4[21] = 
    "Ammettilo, dolcezza:\000";

char lbl_80161CB9[3] = 
    "\000\000\000";

char lbl_80161CBC[30] = 
    "sei una principessa esaurita.\000";

char lbl_80161CDA[2] = 
    "\000\000";

char lbl_80161CDC[21] = 
    "Ugh! Non insultarmi!\000";

char lbl_80161CF1[3] = 
    "\000\000\000";

char lbl_80161CF4[24] = 
    "Ti meriti uno schiaffo!\000";

char lbl_80161D0C[11] = 
    "Ahi! Oooh!\000";

char lbl_80161D17[1] = 
    "\000";

char lbl_80161D18[11] = 
    "Fa male...\000";

char lbl_80161D23[1] = 
    "\000";

char lbl_80161D24[24] = 
    "Cos\354 si usa la testa!\000\000\000";

char lbl_80161D3C[24] = 
    "Qui non c'\350 nessuno.\000\000\000\000";

char lbl_80161D54[16] = 
    "Molto strano...\000";

char lbl_80161D64[18] = 
    "Ti ho spaventato\?\000";

char lbl_80161D76[2] = 
    "\000\000";

char lbl_80161D78[16] = 
    "Pi\371 o meno...\000\000\000";

char lbl_80161D88[36] = 
    "S.... scherzavo. Allora, giochiamo\?\000";

char lbl_80161DAC[25] = 
    "non ho saputo resistere!\000";

char lbl_80161DC5[3] = 
    "\000\000\000";

char lbl_80161DC8[12] = 
    "Ehm\? Scusa\?\000";

char lbl_80161DD4[12] = 
    "La molla...\000";

char lbl_80161DE0[28] = 
    "la mia molla \350 scarica...\000\000\000";

char lbl_80161DFC[13] = 
    "Per piacere,\000";

char lbl_80161E09[3] = 
    "\000\000\000";

char lbl_80161E0C[21] = 
    "me la puoi caricare\?\000";

char lbl_80161E21[3] = 
    "\000\000\000";

char lbl_80161E24[14] = 
    "La tua molla\?\000";

char lbl_80161E32[2] = 
    "\000\000";

char lbl_80161E34[16] = 
    "Cos\354 va bene\?\000\000\000";

char lbl_80161E44[27] = 
    "Ah! L'hai caricata troppo!\000";

char lbl_80161E5F[1] = 
    "\000";

char lbl_80161E60[26] = 
    "ora finisco addosso al...\000";

char lbl_80161E7A[2] = 
    "\000\000";

char lbl_80161E7C[24] = 
    "\310 successo di nuovo!\000\000\000\000";

char lbl_80161E94[9] = 
    "Aiuto...\000";

char lbl_80161E9D[3] = 
    "\000\000\000";

char lbl_80161EA0[32] = 
    "La mia molla \350 ancora scarica.\000\000";

char lbl_80161EC0[22] = 
    "Me la ricaricheresti\?\000";

char lbl_80161ED6[2] = 
    "\000\000";

char lbl_80161ED8[17] = 
    "Oooh, che bello!\000";

char lbl_80161EE9[3] = 
    "\000\000\000";

char lbl_80161EEC[22] = 
    "Sei un amico! Grazie!\000";

char lbl_80161F02[2] = 
    "\000\000";

char lbl_80161F04[16] = 
    "Cos'\350 stato\?\000\000\000\000";

char lbl_80161F14[21] = 
    "Cos'era quel rumore\?\000";

char lbl_80161F29[3] = 
    "\000\000\000";

char lbl_80161F2C[21] = 
    "Uh... ecco... nulla,\000";

char lbl_80161F41[3] = 
    "\000\000\000";

char lbl_80161F44[15] = 
    "non era nulla.\000";

char lbl_80161F53[1] = 
    "\000";

char lbl_80161F54[11] = 
    "Che buffo,\000";

char lbl_80161F5F[1] = 
    "\000";

char lbl_80161F60[34] = 
    "credevo di aver sentito qualcosa.\000";

char lbl_80161F82[2] = 
    "\000\000";

char lbl_80161F84[24] = 
    "\310 solo immaginazione!\000\000\000";

char lbl_80161F9C[28] = 
    "Forse ti serve una vacanza.\000";

char lbl_80161FB8[29] = 
    "Guarda! Una PlayBox Advance!\000";

char lbl_80161FD5[3] = 
    "\000\000\000";

char lbl_80161FD8[39] = 
    "Una console portatile per videogiochi.\000";

char lbl_80161FFF[1] = 
    "\000";

char lbl_80162000[15] = 
    "Ehi! Ehi! Ehi!\000";

char lbl_8016200F[1] = 
    "\000";

char lbl_80162010[36] = 
    "Gi\371 le mani! Ora stiamo giocando.\000\000\000";

char lbl_80162034[15] = 
    "Uh... Va bene.\000";

char lbl_80162043[1] = 
    "\000";

char lbl_80162044[32] = 
    "Io sono Whoosh. E lui \350 Sparky.\000";

char lbl_80162064[39] = 
    "Siamo i migliori giocatori della zona.\000";

char lbl_8016208B[1] = 
    "\000";

char lbl_8016208C[40] = 
    "Giocheremo a questo gioco anche durante\000";

char lbl_801620B4[21] = 
    "il torneo di Ranolf.\000";

char lbl_801620C9[3] = 
    "\000\000\000";

char lbl_801620CC[28] = 
    "\310 il nostro lavoro, capito\?\000";

char lbl_801620E8[30] = 
    "Sapete giocare ai videogiochi\000";

char lbl_80162106[2] = 
    "\000\000";

char lbl_80162108[31] = 
    "e a Ranolf contemporaneamente\?\000";

char lbl_80162127[1] = 
    "\000";

char lbl_80162128[22] = 
    "Ma certo... perdente!\000";

char lbl_8016213E[2] = 
    "\000\000";

char lbl_80162140[21] = 
    "Sparky, fagli vedere\000";

char lbl_80162155[3] = 
    "\000\000\000";

char lbl_80162158[27] = 
    "come giochi ai videogiochi\000";

char lbl_80162173[1] = 
    "\000";

char lbl_80162174[29] = 
    "mentre esegui un super-tiro!\000";

char lbl_80162191[3] = 
    "\000\000\000";

char lbl_80162194[34] = 
    "Eh eh eh. Vedrai, siamo due assi!\000";

char lbl_801621B6[2] = 
    "\000\000";

char lbl_801621B8[17] = 
    "Ehi! Tutto bene\?\000";

char lbl_801621C9[3] = 
    "\000\000\000";

char lbl_801621CC[32] = 
    "Beh, a perdere \350 un vero asso.\000\000";

char lbl_801621EC[9] = 
    "Come va\?\000";

char lbl_801621F5[3] = 
    "\000\000\000";

char lbl_801621F8[26] = 
    "Ehi! Non prenderti troppa\000";

char lbl_80162212[2] = 
    "\000\000";

char lbl_80162214[20] = 
    "confidenza con noi!\000";

char lbl_80162228[32] = 
    "L'ultima volta ci siamo confusi\000";

char lbl_80162248[38] = 
    "e abbiamo commesso un piccolo errore,\000";

char lbl_8016226E[2] = 
    "\000\000";

char lbl_80162270[29] = 
    "cosa molto insolita per noi,\000";

char lbl_8016228D[3] = 
    "\000\000\000";

char lbl_80162290[19] = 
    "ma stavolta vedrai\000";

char lbl_801622A3[1] = 
    "\000";

char lbl_801622A4[32] = 
    "il nostro super-tiro in azione!\000";

char lbl_801622C4[33] = 
    "Va bene! Ora guarda attentamente\000";

char lbl_801622E5[3] = 
    "\000\000\000";

char lbl_801622E8[23] = 
    "e impara dai campioni.\000";

char lbl_801622FF[1] = 
    "\000";

char lbl_80162300[27] = 
    "Meglio che stia lontano...\000";

char lbl_8016231B[1] = 
    "\000";

char lbl_8016231C[32] = 
    "Ora, Sparky! Usa il super-tiro!\000";

char lbl_8016233C[28] = 
    "Eh\? Che succede\? Hai appena\000";

char lbl_80162358[33] = 
    "battuto il grande campione\? Wow!\000";

char lbl_80162379[3] = 
    "\000\000\000";

char lbl_8016237C[18] = 
    "Non imparano mai.\000";

char lbl_8016238E[2] = 
    "\000\000";

char lbl_80162390[16] = 
    "Poco ma sicuro.\000";

char lbl_801623A0[22] = 
    "Uh... Salve, come va\?\000";

char lbl_801623B6[2] = 
    "\000\000";

char lbl_801623B8[24] = 
    "Ehi, non succede nulla.\000";

char lbl_801623D0[23] = 
    "Dovrebbe stare attento\000";

char lbl_801623E7[1] = 
    "\000";

char lbl_801623E8[27] = 
    "a dove punta quell'affare.\000";

char lbl_80162403[1] = 
    "\000";

char lbl_80162404[32] = 
    "Chiss\340 dove compra i vestiti.\000\000\000";

char lbl_80162424[29] = 
    "Scooter, non mi fido di lui.\000";

char lbl_80162441[3] = 
    "\000\000\000";

char lbl_80162444[23] = 
    "Stai attento, va bene\?\000";

char lbl_8016245B[1] = 
    "\000";

char lbl_8016245C[20] = 
    "No, per favore, no!\000";

char lbl_80162470[36] = 
    "Chiss\340 se conosce il rock'n roll...\000";

char lbl_80162494[16] = 
    "Chiss\340 chi \350 il\000";

char lbl_801624A4[25] = 
    "mio prossimo avversario.\000";

char lbl_801624BD[3] = 
    "\000\000\000";

char lbl_801624C0[28] = 
    "Eh\? Niente pi\371 avversari\?\000\000\000";

char lbl_801624DC[27] = 
    "Cosa\? Hai sconfitto tutti\?\000";

char lbl_801624F7[1] = 
    "\000";

char lbl_801624F8[31] = 
    "Certo, grazie al mio supporto!\000";

char lbl_80162517[1] = 
    "\000";

char lbl_80162518[17] = 
    "Ah! Ma allora...\000";

char lbl_80162529[3] = 
    "\000\000\000";

char lbl_8016252C[18] = 
    "sono il campione!\000";

char lbl_8016253E[2] = 
    "\000\000";

char lbl_80162540[20] = 
    "S\354! Ce l'ho fatta!\000\000";

char lbl_80162554[22] = 
    "Hai vinto! Hai vinto!\000";

char lbl_8016256A[2] = 
    "\000\000";

char lbl_8016256C[35] = 
    "Ora, prendi il premio di Cracrite!\000";

char lbl_8016258F[1] = 
    "\000";

char lbl_80162590[25] = 
    "Oops! Quasi dimenticavo!\000";

char lbl_801625A9[3] = 
    "\000\000\000";

char lbl_801625AC[36] = 
    "Ehm, di grazia, ora vorrei ricevere\000";

char lbl_801625D0[27] = 
    "il mio premio di Cracrite!\000";

char lbl_801625EB[1] = 
    "\000";

char lbl_801625EC[28] = 
    "Per favore! Presto! Presto!\000";

char lbl_80162608[10] = 
    "Oh, boss!\000";

char lbl_80162612[2] = 
    "\000\000";

char lbl_80162614[14] = 
    "Ehi, ragazzo!\000";

char lbl_80162622[2] = 
    "\000\000";

char lbl_80162624[19] = 
    "Datti una calmata.\000";

char lbl_80162637[1] = 
    "\000";

char lbl_80162638[25] = 
    "Niente male. Mi stupisce\000";

char lbl_80162651[3] = 
    "\000\000\000";

char lbl_80162654[36] = 
    "che tu sia arrivato cos\354 lontano.\000\000\000";

char lbl_80162678[28] = 
    "Ma non \350 ancora finita, no!\000";

char lbl_80162694[32] = 
    "Io sono il tuo ultimo sfidante!\000";

char lbl_801626B4[20] = 
    "Sei sorpreso, vero\?\000";

char lbl_801626C8[23] = 
    "Credevi che fossi solo\000";

char lbl_801626DF[1] = 
    "\000";

char lbl_801626E0[32] = 
    "un distributore automatico, eh\?\000";

char lbl_80162700[20] = 
    "S\354, perch\351 lo sei!\000\000";

char lbl_80162714[13] = 
    "Non lo sono!\000";

char lbl_80162721[3] = 
    "\000\000\000";

char lbl_80162724[37] = 
    "Io sono lo sponsor di questo torneo,\000";

char lbl_80162749[3] = 
    "\000\000\000";

char lbl_8016274C[24] = 
    "l'Onorevole Gumbah-Goo!\000";

char lbl_80162764[35] = 
    "Per dimostrare a tutti che io sono\000";

char lbl_80162787[1] = 
    "\000";

char lbl_80162788[23] = 
    "il vero re del Ranolf,\000";

char lbl_8016279F[1] = 
    "\000";

char lbl_801627A0[31] = 
    "il solo e unico Ribbit King...\000";

char lbl_801627BF[1] = 
    "\000";

char lbl_801627C0[32] = 
    "Ho solo aspettato che emergesse\000";

char lbl_801627E0[28] = 
    "il concorrente pi\371 forte.\000\000\000";

char lbl_801627FC[40] = 
    "L'unico modo per vincere \350 battermi!\000\000\000\000";

char lbl_80162824[9] = 
    "Sentito\?\000";

char lbl_8016282D[3] = 
    "\000\000\000";

char lbl_80162830[11] = 
    "Ridammeli!\000";

char lbl_8016283B[1] = 
    "\000";

char lbl_8016283C[24] = 
    "Scooter, ragazzo mio...\000";

char lbl_80162854[12] = 
    "Guarda qui.\000";

char lbl_80162860[28] = 
    "Un grande torneo di Ranolf\?\000";

char lbl_8016287C[28] = 
    "Vediamo... Il premio \350...\000\000\000";

char lbl_80162898[12] = 
    "Cracrite\?!\?\000";

char lbl_801628A4[16] = 
    "S\354, ragazzo!\000\000\000\000";

char lbl_801628B4[20] = 
    "Ecco perch\351 voglio\000\000";

char lbl_801628C8[25] = 
    "che partecipi al torneo.\000";

char lbl_801628E1[3] = 
    "\000\000\000";

char lbl_801628E4[13] = 
    "Vai e vinci.\000";

char lbl_801628F1[3] = 
    "\000\000\000";

char lbl_801628F4[27] = 
    "Procurati la Cracrite e...\000";

char lbl_8016290F[1] = 
    "\000";

char lbl_80162910[18] = 
    "salva il pianeta!\000";

char lbl_80162922[2] = 
    "\000\000";

char lbl_80162924[9] = 
    "Coooosa\?\000";

char lbl_8016292D[3] = 
    "\000\000\000";

char lbl_80162930[32] = 
    "Ma Maest\340, non ho mai giocato\000\000\000";

char lbl_80162950[22] = 
    "a Ranolf in vita mia!\000";

char lbl_80162966[2] = 
    "\000\000";

char lbl_80162968[30] = 
    "Non so neppure che gioco sia!\000";

char lbl_80162986[2] = 
    "\000\000";

char lbl_80162988[44] = 
    "\310 semplice: si usa una specie di martello\000\000\000";

char lbl_801629B4[31] = 
    "per lanciare in aria una rana!\000";

char lbl_801629D3[1] = 
    "\000";

char lbl_801629D4[37] = 
    "Scooter, sei l'unico carpentiere del\000";

char lbl_801629F9[3] = 
    "\000\000\000";

char lbl_801629FC[16] = 
    "nostro pianeta.\000";

char lbl_80162A0C[30] = 
    "Devi ammettere che nessuno sa\000";

char lbl_80162A2A[2] = 
    "\000\000";

char lbl_80162A2C[37] = 
    "maneggiare un martello meglio di te.\000";

char lbl_80162A51[3] = 
    "\000\000\000";

char lbl_80162A54[40] = 
    "In altri termini, \350 evidente che sei\000\000\000\000";

char lbl_80162A7C[35] = 
    "il miglior Ranolfista del pianeta.\000";

char lbl_80162A9F[1] = 
    "\000";

char lbl_80162AA0[17] = 
    "Mi spiace, ma...\000";

char lbl_80162AB1[3] = 
    "\000\000\000";

char lbl_80162AB4[38] = 
    "non ho mai lanciato rane in vita mia!\000";

char lbl_80162ADA[2] = 
    "\000\000";

char lbl_80162ADC[18] = 
    "Non preoccuparti.\000";

char lbl_80162AEE[2] = 
    "\000\000";

char lbl_80162AF0[35] = 
    "Ti abbiamo comprato il miglior kit\000";

char lbl_80162B13[1] = 
    "\000";

char lbl_80162B14[38] = 
    "di giocatore di Ranolf dell'universo.\000";

char lbl_80162B3A[2] = 
    "\000\000";

char lbl_80162B3C[40] = 
    "Chiedimi tutto ci\362 che vuoi sul Ranolf!\000";

char lbl_80162B64[39] = 
    "Non ti avevo forse chiesto di comprare\000";

char lbl_80162B8B[1] = 
    "\000";

char lbl_80162B8C[38] = 
    "il miglior kit di Ranolf sul mercato\?\000";

char lbl_80162BB2[2] = 
    "\000\000";

char lbl_80162BB4[34] = 
    "Ehm... Mi spiace, costava troppo.\000";

char lbl_80162BD6[2] = 
    "\000\000";

char lbl_80162BD8[31] = 
    "Ma in vendita c'era anche lui.\000";

char lbl_80162BF7[1] = 
    "\000";

char lbl_80162BF8[32] = 
    "Brutto avaraccio! C'\350 in ballo\000\000";

char lbl_80162C18[31] = 
    "il destino del nostro pianeta!\000";

char lbl_80162C37[1] = 
    "\000";

char lbl_80162C38[16] = 
    "Senti, Scooter.\000";

char lbl_80162C48[32] = 
    "Ascolta molto attentamente ci\362\000\000";

char lbl_80162C68[37] = 
    "che Picwick ti dice. E per favore...\000";

char lbl_80162C8D[3] = 
    "\000\000\000";

char lbl_80162C90[26] = 
    "procurati quella Cracrite\000";

char lbl_80162CAA[2] = 
    "\000\000";

char lbl_80162CAC[19] = 
    "a qualsiasi costo!\000";

char lbl_80162CBF[1] = 
    "\000";

char lbl_80162CC0[12] = 
    "Sissignore.\000";

char lbl_80162CCC[13] = 
    "Non fallire.\000";

char lbl_80162CD9[3] = 
    "\000\000\000";

char lbl_80162CDC[16] = 
    "Non fallir\362!\000\000\000\000";

char lbl_80162CEC[28] = 
    "Ehi! Stava parlando con me!\000";

char lbl_80162D08[44] = 
    "Ah! \310 finita! \310 finita! Siamo spacciati!\000\000\000\000";

char lbl_80162D34[36] = 
    "Ormai questo pianeta \350 spacciato!\000\000\000";

char lbl_80162D58[24] = 
    "\310 la fine, amico mio!\000\000\000";

char lbl_80162D70[12] = 
    "D\354 addio!\000\000\000";

char lbl_80162D7C[32] = 
    "Sar\362 sincero con te, Scooter.\000\000\000";

char lbl_80162D9C[36] = 
    "Purtroppo, una banda di fuorilegge,\000";

char lbl_80162DC0[17] = 
    " gli Oinka-Tron,\000";

char lbl_80162DD1[3] = 
    "\000\000\000";

char lbl_80162DD4[39] = 
    "stanno per invadere il nostro pianeta!\000";

char lbl_80162DFB[1] = 
    "\000";

char lbl_80162DFC[16] = 
    "Cosa\? Invasori\?\000";

char lbl_80162E0C[31] = 
    "Gli Oinka-Tron stanno cercando\000";

char lbl_80162E2B[1] = 
    "\000";

char lbl_80162E2C[13] = 
    "di parlarci!\000";

char lbl_80162E39[3] = 
    "\000\000\000";

char lbl_80162E3C[37] = 
    "Ebbene, hai preparato quella piccola\000";

char lbl_80162E61[3] = 
    "\000\000\000";

char lbl_80162E64[27] = 
    "cosa che ti avevo chiesto\?\000";

char lbl_80162E7F[1] = 
    "\000";

char lbl_80162E80[36] = 
    "Apri bene le orecchie e non pensare\000";

char lbl_80162EA4[37] = 
    "neppure di ignorare il sottoscritto,\000";

char lbl_80162EC9[3] = 
    "\000\000\000";

char lbl_80162ECC[27] = 
    "l'onorevole Capitan Oinka,\000";

char lbl_80162EE7[1] = 
    "\000";

char lbl_80162EE8[27] = 
    "re del pianeta Oinka-Tron.\000";

char lbl_80162F03[1] = 
    "\000";

char lbl_80162F04[28] = 
    "E attento, se mi deluderai,\000";

char lbl_80162F20[24] = 
    "ecco cosa succeder\340.\000\000\000\000";

char lbl_80162F38[40] = 
    "Ora, se non vuoi che il tuo bel pianeta\000";

char lbl_80162F60[21] = 
    "venga fatto a pezzi,\000";

char lbl_80162F75[3] = 
    "\000\000\000";

char lbl_80162F78[28] = 
    "ti conviene procurarti ci\362\000\000";

char lbl_80162F94[24] = 
    "che sai al pi\371 presto.\000\000";

char lbl_80162FAC[40] = 
    "\310 orribile! Orribile! Cosa posso fare\?\000\000";

char lbl_80162FD4[27] = 
    "Direi che siamo spacciati!\000";

char lbl_80162FEF[1] = 
    "\000";

char lbl_80162FF0[40] = 
    "Uh... Non capisco. Cos'\350 questa cosa\000\000\000\000";

char lbl_80163018[34] = 
    "speciale che Capitan Oinka vuole\?\000";

char lbl_8016303A[2] = 
    "\000\000";

char lbl_8016303C[25] = 
    "Eh\? Una PlayBox Advance\?\000";

char lbl_80163055[3] = 
    "\000\000\000";

char lbl_80163058[28] = 
    "No. A lui interessano tutte\000";

char lbl_80163074[25] = 
    "le guide strategiche del\000";

char lbl_8016308D[3] = 
    "\000\000\000";

char lbl_80163090[30] = 
    "videogioco Mega-Zapper-Men 2.\000";

char lbl_801630AE[2] = 
    "\000\000";

char lbl_801630B0[32] = 
    "Cosa\? E sono pronti a invaderci\000";

char lbl_801630D0[20] = 
    "per cos\354 poco\?!\?\000\000\000\000";

char lbl_801630E4[11] = 
    "Scooter...\000";

char lbl_801630EF[1] = 
    "\000";

char lbl_801630F0[41] = 
    "tu sei il miglior giocatore del pianeta.\000";

char lbl_80163119[3] = 
    "\000\000\000";

char lbl_8016311C[31] = 
    "Ti prego, scopri come si vince\000";

char lbl_8016313B[1] = 
    "\000";

char lbl_8016313C[14] = 
    "a quel gioco,\000";

char lbl_8016314A[2] = 
    "\000\000";

char lbl_8016314C[36] = 
    "cos\354 potremo dare a Capitan Oinka\000\000\000";

char lbl_80163170[22] = 
    "una guida strategica.\000";

char lbl_80163186[2] = 
    "\000\000";

char lbl_80163188[19] = 
    "Beh, non saprei...\000";

char lbl_8016319B[1] = 
    "\000";

char lbl_8016319C[36] = 
    "Mega-Zapper-Men 2 \350 un gioco molto,\000";

char lbl_801631C0[17] = 
    "molto difficile.\000";

char lbl_801631D1[3] = 
    "\000\000\000";

char lbl_801631D4[40] = 
    "Ho gi\340 provato molte volte a vincere,\000\000\000";

char lbl_801631FC[33] = 
    "Noooo! Non darmi questa notizia!\000";

char lbl_8016321D[3] = 
    "\000\000\000";

char lbl_80163220[28] = 
    "Non preoccuparti, Maest\340!\000\000\000";

char lbl_8016323C[19] = 
    "Ho un'ottima idea.\000";

char lbl_8016324F[1] = 
    "\000";

char lbl_80163250[39] = 
    "Se ricordo bene, Sparky e Whoosh hanno\000";

char lbl_80163277[1] = 
    "\000";

char lbl_80163278[37] = 
    "una collezione di guide strategiche.\000";

char lbl_8016329D[3] = 
    "\000\000\000";

char lbl_801632A0[35] = 
    "Abbiamo tutte le guide strategiche\000";

char lbl_801632C3[1] = 
    "\000";

char lbl_801632C4[37] = 
    "di Mega-Zapper-Men 2! Vuoi comprare\?\000";

char lbl_801632E9[3] = 
    "\000\000\000";

char lbl_801632EC[31] = 
    "Non preoccuparti, ci penso io.\000";

char lbl_8016330B[1] = 
    "\000";

char lbl_8016330C[40] = 
    "Vado subito e procuro ci\362 che serve!\000\000\000\000";

char lbl_80163334[28] = 
    "Contiamo su di te, Scooter!\000";

char lbl_80163350[20] = 
    "Picwick! Vieni qui!\000";

char lbl_80163364[17] = 
    "Oh, mi dispiace!\000";

char lbl_80163375[3] = 
    "\000\000\000";

char lbl_80163378[41] = 
    "Bene! Si torna all'allenamento intensivo\000";

char lbl_801633A1[3] = 
    "\000\000\000";

char lbl_801633A4[12] = 
    "a Ranolf...\000";

char lbl_801633B0[32] = 
    "Sar\340 difficile battere Sparky.\000\000";

char lbl_801633D0[9] = 
    "Andiamo!\000";

char lbl_801633D9[3] = 
    "\000\000\000";

char lbl_801633DC[26] = 
    "Accidenti! Abbiamo perso!\000";

char lbl_801633F6[2] = 
    "\000\000";

char lbl_801633F8[20] = 
    "Ce l'abbiamo fatta!\000";

char lbl_8016340C[21] = 
    "Uhm... Chiedo scusa.\000";

char lbl_80163421[3] = 
    "\000\000\000";

char lbl_80163424[42] = 
    "Mi serve una copia della guida strategica\000";

char lbl_8016344E[2] = 
    "\000\000";

char lbl_80163450[22] = 
    "di Mega-Zapper-Men 2.\000";

char lbl_80163466[2] = 
    "\000\000";

char lbl_80163468[22] = 
    "Puoi vendermi la tua\?\000";

char lbl_8016347E[2] = 
    "\000\000";

char lbl_80163480[26] = 
    "Cosa\? La guida strategica\000";

char lbl_8016349A[2] = 
    "\000\000";

char lbl_8016349C[23] = 
    "di quel vecchio gioco\?\000";

char lbl_801634B3[1] = 
    "\000";

char lbl_801634B4[23] = 
    "Beh, ne avevamo una...\000";

char lbl_801634CB[1] = 
    "\000";

char lbl_801634CC[21] = 
    "ma ci siamo stancati\000";

char lbl_801634E1[3] = 
    "\000\000\000";

char lbl_801634E4[25] = 
    "e l'abbiamo buttata via.\000";

char lbl_801634FD[3] = 
    "\000\000\000";

char lbl_80163500[14] = 
    "Cosa\? Oh, no!\000";

char lbl_8016350E[2] = 
    "\000\000";

char lbl_80163510[19] = 
    "E ora come faccio\?\000";

char lbl_80163523[1] = 
    "\000";

char lbl_80163524[30] = 
    "Non sei riuscito a procurarmi\000";

char lbl_80163542[2] = 
    "\000\000";

char lbl_80163544[21] = 
    "la guida strategica\?\000";

char lbl_80163559[3] = 
    "\000\000\000";

char lbl_8016355C[32] = 
    "La mia pazienza si \350 esaurita.\000\000";

char lbl_8016357C[34] = 
    "Ora tocca alla vendetta di Oinka!\000";

char lbl_8016359E[2] = 
    "\000\000";

char lbl_801635A0[15] = 
    "Ce l'ho fatta!\000";

char lbl_801635AF[1] = 
    "\000";

char lbl_801635B0[29] = 
    "Ho superato tutti i livelli\?\000";

char lbl_801635CD[3] = 
    "\000\000\000";

char lbl_801635D0[29] = 
    "Ehi, Scooter, ce l'ho fatta!\000";

char lbl_801635ED[3] = 
    "\000\000\000";

char lbl_801635F0[30] = 
    "Ho vinto a Mega-Zapper-Men 2!\000";

char lbl_8016360E[2] = 
    "\000\000";

char lbl_80163610[9] = 
    "Davvero\?\000";

char lbl_80163619[3] = 
    "\000\000\000";

char lbl_8016361C[24] = 
    "S\354! \310 stato divertente.\000";

char lbl_80163634[16] = 
    "Wow! \310 vero!\000\000\000\000";

char lbl_80163644[30] = 
    "Hai superato tutti i livelli!\000";

char lbl_80163662[2] = 
    "\000\000";

char lbl_80163664[28] = 
    "Fantastico! Ce l'hai fatta!\000";

char lbl_80163680[41] = 
    "Ci hai salvato, Picwick, ci hai salvato!\000";

char lbl_801636A9[3] = 
    "\000\000\000";

char lbl_801636AC[17] = 
    "Torniamo a casa.\000";

char lbl_801636BD[3] = 
    "\000\000\000";

char lbl_801636C0[10] = 
    "Perfetto!\000";

char lbl_801636CA[2] = 
    "\000\000";

char lbl_801636CC[20] = 
    "Bah! Chiss\340 perch\351\000\000";

char lbl_801636E0[32] = 
    "hanno fatto tutto quel can can.\000";

char lbl_80163700[20] = 
    "A chi servono pi\371\000\000\000";

char lbl_80163714[30] = 
    "le vecchie guide strategiche\?\000";

char lbl_80163732[2] = 
    "\000\000";

char lbl_80163734[35] = 
    "Quel tipo a forma di cestino forse\000";

char lbl_80163757[1] = 
    "\000";

char lbl_80163758[22] = 
    "gioca meglio di me...\000";

char lbl_8016376E[2] = 
    "\000\000";

char lbl_80163770[27] = 
    "Cosa\? Sei uscito di senno\?\000";

char lbl_8016378B[1] = 
    "\000";

char lbl_8016378C[20] = 
    "Gioca meglio di te\?\000";

char lbl_801637A0[17] = 
    "Chiudi il becco!\000";

char lbl_801637B1[3] = 
    "\000\000\000";

char lbl_801637B4[27] = 
    "Oh, sono un vero disastro!\000";

char lbl_801637CF[1] = 
    "\000";

char lbl_801637D0[13] = 
    "L'oggetto...\000";

char lbl_801637DD[3] = 
    "\000\000\000";

char lbl_801637E0[13] = 
    "Mi spiace...\000";

char lbl_801637ED[3] = 
    "\000\000\000";

char lbl_801637F0[21] = 
    "sono ancora scarico.\000";

char lbl_80163805[3] = 
    "\000\000\000";

char lbl_80163808[34] = 
    "La mia molla... puoi ricaricarla\?\000";

char lbl_8016382A[2] = 
    "\000\000";

char lbl_8016382C[36] = 
    "L'oggetto speciale \350... Un momento!\000";

char lbl_80163850[40] = 
    "L'hai caricata troppo ancora una volta!\000";

char lbl_80163878[28] = 
    "Credo che finir\362... Aaaaah!\000";

char lbl_80163894[28] = 
    "Credevi che avrei imparato.\000";

char lbl_801638B0[24] = 
    "\200%\220`\200%\220\340\200%\221|\200%\222\014\200%\222\224\200%\223\024";
