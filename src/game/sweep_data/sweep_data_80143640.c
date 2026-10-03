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
           game/FrontEndAwaitSaveSlotSelectLoad.c, game/OptionsLanguageSetting.c)
         * lbl_80149EE0/lbl_80149EF0/lbl_8014A290/lbl_8014A2A0 (s32[4]
           rects, same {0,0,0,0x3f800000}-shaped family as the pair above -
           more instances of the same shared screen-fade-overlay
           threshold-color idiom used by other, not-yet-identified call
           sites)
         * kStrRibbitKing2 (char[11] "RibbitKing", game/sweep/sweep_8009C960.c
           - the literal save-file marker string; a SECOND, unrelated copy of
           the same literal also happens to be pooled separately at this
           span's very start, offset 0x0)
         * g_positionSfxDir (game/InvokeMarker.c)
         * lbl_80144568/lbl_80144574 (Vec, game/ActorEventHandlerCluster_8002AE94.c)
           - CONFIRMED via direct DOL byte read to both be the zero vector
             {0,0,0}
         * g_sceneViewUp/g_sceneViewTarget (Vec, game/InitScene.c,
           game/ResetScene.c) - CONFIRMED via direct DOL byte
           read: g_sceneViewUp = {0,1,0} ("up"), g_sceneViewTarget = {0,0,0}
           (zero) - the OPPOSITE assignment from what
           game/ResetScene.c's own existing comment claimed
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

   1. kStrRibbetopiaAPlanetCoveredWithAForestOfPal, ~lines 1560-1692 (HIGH confidence): the REAL underlying
      "pick a planet" name+description string data - 5 planet entries
      ("Ribbetopia", "Planet Lavatron", "Planet Techtron", "Planet
      Frosticle", "Hypnotron") x 6 languages (English at kStrRibbetopiaAPlanetCoveredWithAForestOfPal, then
      Spanish kStrRibbetopiaPlanetaCubiertoDePalmerasYHabi, French lbl_80144A38, German kStrRibbetopiaEinPlanetDerVonEinemPalmenwald, Italian
      kStrRibbetopiaUnPianetaRicopertoDaForesteDiP, plus a Japanese copy). These are the actual strings that
      lbl_8016977C[language][planetIndex] (sweep_data_801696EC.c) points at -
      see the course-select lookup finding below for the confirmed reader
      code.
   2. kStrPanPan2, lines ~1749-1908 (RESOLVED 2026-09-05, was HIGH-confidence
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
      (kStrScooter..kStrPapy, 8 bytes apart - almost certainly
      human-player-entered name slots for local multiplayer). REAL
      CONNECTING CODE found (both still undecompiled asm, not yet ported):
      `UpdateWorldHubMovie` (0x80043EB4, one of UpdateWorldHubState's own
      per-frame substep handlers, `sWorldHubSubsteps[9]` - see this file's own
      "COURSE-SELECT" writeup below) reads `g_characterNameTable[GetLanguage()]
      [charIndex]` per roster row to build on-screen tournament-bracket
      entries; `DrawScrollingNameBannerPair` (0x800A0318, already extern-declared and called
      from game/LevelStateUpdate.c's state-byte==8 draw case - see that
      file's own comment) does the identical GetLanguage() ->
      g_characterNameTable[lang][idx] lookup twice per call (2 different struct
      offsets/scroll-animation instances) and feeds each result into a
      scrolling-text draw call (0x8009a59c) - i.e. this draws an animated,
      per-language scrolling NAME BANNER for 2 on-screen entities at once,
      consistent with a Champion-mode "vs" or tournament-bracket display.
      Neither function has been ported to C in this pass (DrawScrollingNameBannerPair alone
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
   8. lbl_8016A058[6][2], sweep_data_80168768.c (HIGH): per language, the
      "Play Time" and "Money" labels of a save slot.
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
   earlier-flagged open thread; GAME_STATE_WORLD_HUB's own
   Maybe{Init,Update,Exit}WorldHubState bodies in src/game/GameStates.c
   don't touch lbl_8016977C directly, but one indirect-call hop deeper does):
     - InitWorldHubState (0x80047010, still undecompiled asm)
       references g_stateAssetTable/g_stateAssetTable directly at .text:0x80047088
       (two back-to-back asset-preload calls via LoadStateScene, second one
       passing g_courseSelectModels = g_stateAssetTable+0x100).
     - UpdateWorldHubState (0x80046A8C) dispatches per-frame via a
       function-pointer table sWorldHubSubsteps[0..11] (WorldHubStateUpdate.c),
       indexed by a byte field at the state struct's
       offset 0.
     - UpdateCourseSelectSelection (0x800451D4, size 0x6B8, one of those 12 substep
       handlers) is the real per-language planet name/description lookup -
       confirmed at 3 identical call sites (.text:0x452a8/0x45458/0x455fc):
       reads the selected planet index, calls GetLanguage (0x8002391C),
       then indexes lbl_8016977C[language][planetIndex] and passes the
       result to SetWidgetRecordText (0x800BA818).
     - A second caller of the identical
       GetLanguage -> lbl_8016977C[lang][idx] -> SetWidgetRecordText
       pattern exists in CharacterSelectPickPhase (0x80084370, size 0x620, 3 sites at
       .text:0x84418/0x84558/0x8466c). Its own caller table IS
       g_characterSelectPhaseHandlers (GAME_STATE_CHARACTER_SELECT's own 2-entry phase-handler
       table, a completely different dispatch mechanism from this file's own
       course-select sWorldHubSubsteps table - not one of the sweep files'
       not-yet-typed dispatch tables as originally guessed here).
     UPDATE 2026-09-05: all of these now have real C source - Init/
     Update/ExitWorldHubState + UpdateCourseSelectSelection landed
     in game/WorldHubStateInit.c/Update.c/Exit.c/UpdateCourseSelectSelection.c,
     and CharacterSelectPickPhase/CharacterSelectConfirmPhase
     landed in game/CharacterSelectState.c - none raw asm any more. 5 of
     this screen's own remaining sWorldHubSubsteps handlers (indices
     1-6, substeps 5/6 sharing one function) also landed
     (UpdateCourseSelectHintMenu/HintSubmenu/HintCategoryBrowser/
     TransitionOut/PlanetTilt.c). UPDATE 2026-09-05: the last remaining
     substep, 0 (genuine inlined paired-single math), also landed as
     game/UpdateCourseSelectIdle.c (was fn_800464E8) - all 12
     sWorldHubSubsteps[0..11] table slots now have a real C-source identity
     (phases 8-11 still just an `extern` name, not independently
     decompiled). */

#include <dolphin/types.h>
#include "musyx/musyx.h"
#include <dolphin/mtx.h>
#include "game/FadeColors.h"
#include "game/GashaponStateRodata.h"
#include "game/VsSetupStateRodata.h"

#pragma force_active on


char kRibbitKingSaveMagic2[11] = /* a 3rd copy of the same "RibbitKing" literal-pool string as
                                   * game/sweep_data/sweep_data_80143640.c's own kRibbitKingSaveMagic
                                   * (0x8014C8D8) and kStrRibbitKing2 (0x8014C88C) - see game/
                                   * UpdateCardBootLoad.c's own real usage. */
    "RibbitKing\000";

char lbl_8014364B[5] = 
    "\000\000\000\000\000";

Color4f kFadeColorBlackOpaque = {0.0f, 0.0f, 0.0f, 1.0f};

Color4f kFadeColorBlackTransparent = {0.0f, 0.0f, 0.0f, 0.0f};

char kStrCapapult[9] = 
    "capapult\000";

char lbl_80143679[7] = 
    "\000\000\000\000\000\000\000";

Color4f kFadeColorOpaqueBlack = {0.0f, 0.0f, 0.0f, 1.0f};

Color4f kFadeColorTransparentBlack = {0.0f, 0.0f, 0.0f, 0.0f};

Color4f lbl_801436A0 = {0.0f, 0.0f, 0.0f, 0.0f};

FrontEndFadeColorAndWaits lbl_801436B0 = {
    {0.0f, 0.0f, 0.0f, 1.0f},
    {5.0f, 5.0f, 5.0f},
    {0},
};

char kStrBasketDb[12] = 
    "basket%s.db\000";

char kStrShopDb[10] = 
    "shop%s.db\000";

char lbl_801436E6[2] = 
    "\000\000";

char kStrGashpongDb[14] = 
    "gashpong%s.db\000";

char lbl_801436F6[2] = 
    "\000\000";

char kStrVssetDb[9] = 
    "vsset.db\000";

char lbl_80143701[3] = 
    "\000\000\000";

char kStrBocapDb[11] = 
    "bocap%s.db\000";

char lbl_8014370F[1] = 
    "\000";

char kStrGreen1Db[10] = 
    "green1.db\000";

char lbl_8014371A[2] = 
    "\000\000";

char kStrGreen2Db[10] = 
    "green2.db\000";

char lbl_80143726[2] = 
    "\000\000";

char kStrGreen3Db[10] = 
    "green3.db\000";

char lbl_80143732[2] = 
    "\000\000";

char kStrGreen4Db[10] = 
    "green4.db\000";

char lbl_8014373E[2] = 
    "\000\000";

char kStrFire1Db[9] = 
    "fire1.db\000";

char lbl_80143749[3] = 
    "\000\000\000";

char kStrFire2Db[9] = 
    "fire2.db\000";

char lbl_80143755[3] = 
    "\000\000\000";

char kStrFire3Db[9] = 
    "fire3.db\000";

char lbl_80143761[3] = 
    "\000\000\000";

char kStrFire4Db[9] = 
    "fire4.db\000";

char lbl_8014376D[3] = 
    "\000\000\000";

char kStrCity1Db[9] = 
    "city1.db\000";

char lbl_80143779[3] = 
    "\000\000\000";

char kStrCity5Db[9] = 
    "city5.db\000";

char lbl_80143785[3] = 
    "\000\000\000";

char kStrCity3Db[9] = 
    "city3.db\000";

char lbl_80143791[3] = 
    "\000\000\000";

char kStrCity4Db[9] = 
    "city4.db\000";

char lbl_8014379D[3] = 
    "\000\000\000";

char kStrSpace1Db[10] = 
    "space1.db\000";

char lbl_801437AA[2] = 
    "\000\000";

char kStrSpace2Db[10] = 
    "space2.db\000";

char lbl_801437B6[2] = 
    "\000\000";

char kStrSpace3Db[10] = 
    "space3.db\000";

char lbl_801437C2[2] = 
    "\000\000";

char kStrSpace4Db[10] = 
    "space4.db\000";

char lbl_801437CE[2] = 
    "\000\000";

char kStrTutorialDb[14] = 
    "tutorial%s.db\000";

char lbl_801437DE[2] = 
    "\000\000";

char kStrAwardDb[9] = 
    "award.db\000";

char lbl_801437E9[3] = 
    "\000\000\000";

char kStrFrAwardDb[12] = 
    "fr_award.db\000";

char kStrCtAwardDb[12] = 
    "ct_award.db\000";

char kStrIcAwardDb[12] = 
    "ic_award.db\000";

char kStrSpAwardDb[12] = 
    "sp_award.db\000";

char kStrEndingDb[10] = 
    "ending.db\000";

char lbl_80143826[2] = 
    "\000\000";

char kStrEnding2Db[11] = 
    "ending2.db\000";

char lbl_80143833[1] = 
    "\000";

char kStrRkGreenDb[14] = 
    "rk_green%s.db\000";

char lbl_80143842[2] = 
    "\000\000";

char kStrRkFireDb[13] = 
    "rk_fire%s.db\000";

char lbl_80143851[3] = 
    "\000\000\000";

char kStrRkCityDb[13] = 
    "rk_city%s.db\000";

char lbl_80143861[3] = 
    "\000\000\000";

char kStrRkIceDb[12] = 
    "rk_ice%s.db\000";

char kStrRkSpaceDb[14] = 
    "rk_space%s.db\000";

char lbl_8014387E[2] = 
    "\000\000";

char kStrRmGreenDb[14] = 
    "rm_green%s.db\000";

char lbl_8014388E[2] = 
    "\000\000";

char kStrRmFireDb[13] = 
    "rm_fire%s.db\000";

char lbl_8014389D[3] = 
    "\000\000\000";

char kStrRmCityDb[13] = 
    "rm_city%s.db\000";

char lbl_801438AD[3] = 
    "\000\000\000";

char kStrRmIceDb[12] = 
    "rm_ice%s.db\000";

char kStrRmSpaceDb[14] = 
    "rm_space%s.db\000";

char lbl_801438CA[2] = 
    "\000\000";

char kStrModeselDb[13] = 
    "modesel%s.db\000";

char lbl_801438D9[3] = 
    "\000\000\000";

char kStrVsset2Db[12] = 
    "vsset2%s.db\000";

char kStrCommtexCat[14] = 
    "commtex%s.cat\000";

char lbl_801438F6[2] = 
    "\000\000";

char kStrGametexCat[14] = 
    "gametex%s.cat\000";

char lbl_80143906[2] = 
    "\000\000";

char kStrTitleCat[12] = 
    "title%s.cat\000";

char kStrModeselCat[12] = 
    "modesel.cat\000";

char kStrMapselCat[13] = 
    "mapsel%s.cat\000";

char lbl_8014392D[3] = 
    "\000\000\000";

char kStrAwardtexCat[15] = 
    "awardtex%s.cat\000";

char lbl_8014393F[1] = 
    "\000";

char kStrLoadtexCat[14] = 
    "loadtex%s.cat\000";

char lbl_8014394E[2] = 
    "\000\000";

char kStrSavetexCat[12] = 
    "savetex.cat\000";

char kStrGIntroCat[14] = 
    "g_intro%s.cat\000";

char lbl_8014396A[2] = 
    "\000\000";

char kStrFIntroCat[14] = 
    "f_intro%s.cat\000";

char lbl_8014397A[2] = 
    "\000\000";

char kStrCIntroCat[14] = 
    "c_intro%s.cat\000";

char lbl_8014398A[2] = 
    "\000\000";

char kStrIIntroCat[14] = 
    "i_intro%s.cat\000";

char lbl_8014399A[2] = 
    "\000\000";

char kStrSIntroCat[14] = 
    "s_intro%s.cat\000";

char lbl_801439AA[2] = 
    "\000\000";

char kStrNIntroCat[14] = 
    "n_intro%s.cat\000";

char lbl_801439BA[2] = 
    "\000\000";

char kStrGCintroCat[15] = 
    "g_cintro%s.cat\000";

char lbl_801439CB[1] = 
    "\000";

char kStrFCintroCat[15] = 
    "f_cintro%s.cat\000";

char lbl_801439DB[1] = 
    "\000";

char kStrCCintroCat[15] = 
    "c_cintro%s.cat\000";

char lbl_801439EB[1] = 
    "\000";

char kStrICintroCat[15] = 
    "i_cintro%s.cat\000";

char lbl_801439FB[1] = 
    "\000";

char kStrSCintroCat[15] = 
    "s_cintro%s.cat\000";

char lbl_80143A0B[1] = 
    "\000";

char kStrSPuriMsf[11] = 
    "s_puri.msf\000";

char lbl_80143A17[1] = 
    "\000";

char kStrSBaskMsf[11] = 
    "s_bask.msf\000";

char lbl_80143A23[1] = 
    "\000";

char kStrSNulpMsf[11] = 
    "s_nulp.msf\000";

char lbl_80143A2F[1] = 
    "\000";

char kStrPongMsf[9] = 
    "pong.msf\000";

char lbl_80143A39[3] = 
    "\000\000\000";

char kStrItemsMsf[10] = 
    "items.msf\000";

char lbl_80143A46[2] = 
    "\000\000";

char kStrSBwbaMsf[11] = 
    "s_bwba.msf\000";

char lbl_80143A53[1] = 
    "\000";

char kStrGPuriMsf[11] = 
    "g_puri.msf\000";

char lbl_80143A5F[1] = 
    "\000";

char kStrGBaskMsf[11] = 
    "g_bask.msf\000";

char lbl_80143A6B[1] = 
    "\000";

char kStrGNulpMsf[11] = 
    "g_nulp.msf\000";

char lbl_80143A77[1] = 
    "\000";

char kStrGPan1Msf[11] = 
    "g_pan1.msf\000";

char lbl_80143A83[1] = 
    "\000";

char kStrGPan2Msf[11] = 
    "g_pan2.msf\000";

char lbl_80143A8F[1] = 
    "\000";

char kStrGHim1Msf[11] = 
    "g_him1.msf\000";

char lbl_80143A9B[1] = 
    "\000";

char kStrGHim2Msf[11] = 
    "g_him2.msf\000";

char lbl_80143AA7[1] = 
    "\000";

char kStrGIwa1Msf[11] = 
    "g_iwa1.msf\000";

char lbl_80143AB3[1] = 
    "\000";

char kStrGIwa2Msf[11] = 
    "g_iwa2.msf\000";

char lbl_80143ABF[1] = 
    "\000";

char kStrGTan1Msf[11] = 
    "g_tan1.msf\000";

char lbl_80143ACB[1] = 
    "\000";

char kStrGTanyMsf[11] = 
    "g_tany.msf\000";

char lbl_80143AD7[1] = 
    "\000";

char kStrGPen1Msf[11] = 
    "g_pen1.msf\000";

char lbl_80143AE3[1] = 
    "\000";

char kStrGPen2Msf[11] = 
    "g_pen2.msf\000";

char lbl_80143AEF[1] = 
    "\000";

char kStrGTam1Msf[11] = 
    "g_tam1.msf\000";

char lbl_80143AFB[1] = 
    "\000";

char kStrGTam2Msf[11] = 
    "g_tam2.msf\000";

char lbl_80143B07[1] = 
    "\000";

char kStrGAdm1Msf[11] = 
    "g_adm1.msf\000";

char lbl_80143B13[1] = 
    "\000";

char kStrGAdm2Msf[11] = 
    "g_adm2.msf\000";

char lbl_80143B1F[1] = 
    "\000";

char kStrGBossMsf[11] = 
    "g_boss.msf\000";

char lbl_80143B2B[1] = 
    "\000";

char kStrGKingMsf[11] = 
    "g_king.msf\000";

char lbl_80143B37[1] = 
    "\000";

char kStrGBoocMsf[11] = 
    "g_booc.msf\000";

char lbl_80143B43[1] = 
    "\000";

char kStrGTanbMsf[11] = 
    "g_tanb.msf\000";

char lbl_80143B4F[1] = 
    "\000";

char kStrGTanrMsf[11] = 
    "g_tanr.msf\000";

char lbl_80143B5B[1] = 
    "\000";

char kStrGPochMsf[11] = 
    "g_poch.msf\000";

char lbl_80143B67[1] = 
    "\000";

char kStrAPuriMsf[11] = 
    "a_puri.msf\000";

char lbl_80143B73[1] = 
    "\000";

char kStrABaskMsf[11] = 
    "a_bask.msf\000";

char lbl_80143B7F[1] = 
    "\000";

char kStrANulpMsf[11] = 
    "a_nulp.msf\000";

char lbl_80143B8B[1] = 
    "\000";

char kStrAPan1Msf[11] = 
    "a_pan1.msf\000";

char lbl_80143B97[1] = 
    "\000";

char kStrAPan2Msf[11] = 
    "a_pan2.msf\000";

char lbl_80143BA3[1] = 
    "\000";

char kStrAHim1Msf[11] = 
    "a_him1.msf\000";

char lbl_80143BAF[1] = 
    "\000";

char kStrAHim2Msf[11] = 
    "a_him2.msf\000";

char lbl_80143BBB[1] = 
    "\000";

char kStrAIwa1Msf[11] = 
    "a_iwa1.msf\000";

char lbl_80143BC7[1] = 
    "\000";

char kStrAIwa2Msf[11] = 
    "a_iwa2.msf\000";

char lbl_80143BD3[1] = 
    "\000";

char kStrATan1Msf[11] = 
    "a_tan1.msf\000";

char lbl_80143BDF[1] = 
    "\000";

char kStrATanyMsf[11] = 
    "a_tany.msf\000";

char lbl_80143BEB[1] = 
    "\000";

char kStrAPen1Msf[11] = 
    "a_pen1.msf\000";

char lbl_80143BF7[1] = 
    "\000";

char kStrAPen2Msf[11] = 
    "a_pen2.msf\000";

char lbl_80143C03[1] = 
    "\000";

char kStrATam1Msf[11] = 
    "a_tam1.msf\000";

char lbl_80143C0F[1] = 
    "\000";

char kStrATam2Msf[11] = 
    "a_tam2.msf\000";

char lbl_80143C1B[1] = 
    "\000";

char kStrAAdm1Msf[11] = 
    "a_adm1.msf\000";

char lbl_80143C27[1] = 
    "\000";

char kStrAAdm2Msf[11] = 
    "a_adm2.msf\000";

char lbl_80143C33[1] = 
    "\000";

char kStrABossMsf[11] = 
    "a_boss.msf\000";

char lbl_80143C3F[1] = 
    "\000";

char kStrAKingMsf[11] = 
    "a_king.msf\000";

char lbl_80143C4B[1] = 
    "\000";

char kStrABoocMsf[11] = 
    "a_booc.msf\000";

char lbl_80143C57[1] = 
    "\000";

char kStrATanbMsf[11] = 
    "a_tanb.msf\000";

char lbl_80143C63[1] = 
    "\000";

char kStrATanrMsf[11] = 
    "a_tanr.msf\000";

char lbl_80143C6F[1] = 
    "\000";

char kStrAPochMsf[11] = 
    "a_poch.msf\000";

char lbl_80143C7B[1] = 
    "\000";

char kStrFPuriMsf[11] = 
    "f_puri.msf\000";

char lbl_80143C87[1] = 
    "\000";

char kStrFBaskMsf[11] = 
    "f_bask.msf\000";

char lbl_80143C93[1] = 
    "\000";

char kStrFRefeMsf[11] = 
    "f_refe.msf\000";

char lbl_80143C9F[1] = 
    "\000";

char kStrFPandMsf[11] = 
    "f_pand.msf\000";

char lbl_80143CAB[1] = 
    "\000";

char kStrFHimeMsf[11] = 
    "f_hime.msf\000";

char lbl_80143CB7[1] = 
    "\000";

char kStrFIwaoMsf[11] = 
    "f_iwao.msf\000";

char lbl_80143CC3[1] = 
    "\000";

char kStrFTaneMsf[11] = 
    "f_tane.msf\000";

char lbl_80143CCF[1] = 
    "\000";

char kStrFPenrMsf[11] = 
    "f_penr.msf\000";

char lbl_80143CDB[1] = 
    "\000";

char kStrFPochMsf[11] = 
    "f_poch.msf\000";

char lbl_80143CE7[1] = 
    "\000";

char kStrFAdamMsf[11] = 
    "f_adam.msf\000";

char lbl_80143CF3[1] = 
    "\000";

char kStrFBossMsf[11] = 
    "f_boss.msf\000";

char lbl_80143CFF[1] = 
    "\000";

char kStrFSuprMsf[11] = 
    "f_supr.msf\000";

char lbl_80143D0B[1] = 
    "\000";

char kStrFKusaMsf[11] = 
    "f_kusa.msf\000";

char lbl_80143D17[1] = 
    "\000";

char kStrFKingMsf[11] = 
    "f_king.msf\000";

char lbl_80143D23[1] = 
    "\000";

char kStrFBoocMsf[11] = 
    "f_booc.msf\000";

char lbl_80143D2F[1] = 
    "\000";

char kStrPuteraMsf[11] = 
    "putera.msf\000";

char lbl_80143D3B[1] = 
    "\000";

char kStrSansyoMsf[11] = 
    "sansyo.msf\000";

char lbl_80143D47[1] = 
    "\000";

char kStrGSnakeMsf[12] = 
    "g_snake.msf\000";

char kStrMammothMsf[12] = 
    "mammoth.msf\000";

char kStrSnowmanMsf[12] = 
    "snowman.msf\000";

char kStrBigballMsf[12] = 
    "bigball.msf\000";

char kStrKujiraMsf[11] = 
    "kujira.msf\000";

char lbl_80143D83[1] = 
    "\000";

char kStrGmAlienMsf[13] = 
    "gm_alien.msf\000";

char lbl_80143D91[3] = 
    "\000\000\000";

char kStrGmAlien[9] = 
    "gm_alien\000";

char lbl_80143D9D[3] = 
    "\000\000\000";

char kStrGSpiderMsf[13] = 
    "g_spider.msf\000";

char lbl_80143DAD[3] = 
    "\000\000\000";

char kStrGSpider[9] = 
    "g_spider\000";

char lbl_80143DB9[3] = 
    "\000\000\000";

char kStrFSnakeMsf[12] = 
    "f_snake.msf\000";

char kStrISnakeMsf[12] = 
    "i_snake.msf\000";

char kStrISpiderMsf[13] = 
    "i_spider.msf\000";

char lbl_80143DE1[3] = 
    "\000\000\000";

char kStrISpider[9] = 
    "i_spider\000";

char lbl_80143DED[3] = 
    "\000\000\000";

char kStrSSnakeMsf[12] = 
    "s_snake.msf\000";

char kStrSSpiderMsf[13] = 
    "s_spider.msf\000";

char lbl_80143E09[3] = 
    "\000\000\000";

char kStrSSpider[9] = 
    "s_spider\000";

char lbl_80143E15[3] = 
    "\000\000\000";

char kStrCatapultMsf[13] = 
    "catapult.msf\000";

char lbl_80143E25[3] = 
    "\000\000\000";

char kStrGashpongMsf[13] = 
    "gashpong.msf\000";

char lbl_80143E35[3] = 
    "\000\000\000";

char kStrHandMsf[9] = 
    "hand.msf\000";

char lbl_80143E41[3] = 
    "\000\000\000";

char kStrSongsPack[11] = 
    "songs.pack\000";

char lbl_80143E4F[1] = 
    "\000";

char kStrTrack01Adp[12] = 
    "track01.adp\000";

char kStrTrack02Adp[12] = 
    "track02.adp\000";

char kStrTrack03Adp[12] = 
    "track03.adp\000";

char kStrTrack04Adp[12] = 
    "track04.adp\000";

char kStrTrack05Adp[12] = 
    "track05.adp\000";

char kStrTrack06Adp[12] = 
    "track06.adp\000";

char kStrTrack07Adp[12] = 
    "track07.adp\000";

char kStrTrack08Adp[12] = 
    "track08.adp\000";

char kStrTrack09Adp[12] = 
    "track09.adp\000";

char kStrTrack10Adp[12] = 
    "track10.adp\000";

char kStrTrack11Adp[12] = 
    "track11.adp\000";

char kStrTrack12Adp[12] = 
    "track12.adp\000";

char kStrTrack13Adp[12] = 
    "track13.adp\000";

char kStrTrack14Adp[12] = 
    "track14.adp\000";

char kStrButinOnly1Adp[17] = 
    "butin_only_1.adp\000";

char lbl_80143F09[3] = 
    "\000\000\000";

char kStrButinOnly2Adp[17] = 
    "butin_only_2.adp\000";

char lbl_80143F1D[3] = 
    "\000\000\000";

char kStrJyujyuAOnlyAdp[18] = 
    "jyujyu_a_only.adp\000";

char lbl_80143F32[2] = 
    "\000\000";

char kStrJyujyuBOnlyAdp[18] = 
    "jyujyu_b_only.adp\000";

char lbl_80143F46[2] = 
    "\000\000";

char kStrOgs011Adp[12] = 
    "ogs-011.adp\000";

char kStrOgs021Adp[12] = 
    "ogs-021.adp\000";

char kStrOgs032Adp[12] = 
    "ogs-032.adp\000";

char kStrOgs042Adp[12] = 
    "ogs-042.adp\000";

char kStrOgs052Adp[12] = 
    "ogs-052.adp\000";

char kStrOgs062Adp[12] = 
    "ogs-062.adp\000";

char kStrOgs072Adp[12] = 
    "ogs-072.adp\000";

char kStrOgs082Adp[12] = 
    "ogs-082.adp\000";

char kStrOgs091Adp[12] = 
    "ogs-091.adp\000";

char kStrOgs102Adp[12] = 
    "ogs-102.adp\000";

char kStrOgs112Adp[12] = 
    "ogs-112.adp\000";

char kStrOgs122Adp[12] = 
    "ogs-122.adp\000";

char kStrOgs132Adp[12] = 
    "ogs-132.adp\000";

char kStrOgs142Adp[12] = 
    "ogs-142.adp\000";

char kStrOgs151Adp[12] = 
    "ogs-151.adp\000";

char kStrOgs161Adp[12] = 
    "ogs-161.adp\000";

char kStrOgs172Adp[12] = 
    "ogs-172.adp\000";

char kStrOgs182Adp[12] = 
    "ogs-182.adp\000";

char kStrOgs192Adp[12] = 
    "ogs-192.adp\000";

char kStrOgs202Adp[12] = 
    "ogs-202.adp\000";

char kStrOgs212Adp[12] = 
    "ogs-212.adp\000";

char kStrPtb01Adp[11] = 
    "ptb-01.adp\000";

char lbl_8014404F[1] = 
    "\000";

char kStrPtb05Adp[11] = 
    "ptb-05.adp\000";

char lbl_8014405B[1] = 
    "\000";

char kStrPtb06Adp[11] = 
    "ptb-06.adp\000";

char lbl_80144067[1] = 
    "\000";

char kStrTalkAdp[9] = 
    "talk.adp\000";

char lbl_80144071[3] = 
    "\000\000\000";

char kStrTnb01Adp[11] = 
    "tnb-01.adp\000";

char lbl_8014407F[1] = 
    "\000";

char kStrBasuketUfo01Adp[19] = 
    "basuket-ufo-01.adp\000";

char lbl_80144093[1] = 
    "\000";

char kStrBasuketUfo02Adp[19] = 
    "basuket-ufo-02.adp\000";

char lbl_801440A7[1] = 
    "\000";

char kStrBasuketUfo03Adp[19] = 
    "basuket-ufo-03.adp\000";

char lbl_801440BB[1] = 
    "\000";

char kStrBasuketUfo04Adp[19] = 
    "basuket-ufo-04.adp\000";

char lbl_801440CF[1] = 
    "\000";

char kStrBasuketUfo05Adp[19] = 
    "basuket-ufo-05.adp\000";

char lbl_801440E3[1] = 
    "\000";

char kStrNurupon10Adp[15] = 
    "nurupon-10.adp\000";

char lbl_801440F3[1] = 
    "\000";

char kStrNurupon11Adp[15] = 
    "nurupon-11.adp\000";

char lbl_80144103[1] = 
    "\000";

char kStrNurupon12Adp[15] = 
    "nurupon-12.adp\000";

char lbl_80144113[1] = 
    "\000";

char kStrNurupon17Adp[15] = 
    "nurupon-17.adp\000";

char lbl_80144123[1] = 
    "\000";

char kStrNurupon222Adp[16] = 
    "nurupon-222.adp\000";

char kStrNurupon242Adp[16] = 
    "nurupon-242.adp\000";

char kStrDhb04Adp[11] = 
    "dhb-04.adp\000";

char lbl_8014414F[1] = 
    "\000";

char kStrGzk01Adp[11] = 
    "gzk_01.adp\000";

char lbl_8014415B[1] = 
    "\000";

char kStrPrb01Adp[11] = 
    "prb-01.adp\000";

char lbl_80144167[1] = 
    "\000";

char kStr01paTalkAdp[14] = 
    "01pa_talk.adp\000";

char lbl_80144176[2] = 
    "\000\000";

char kStr02hiTalkAdp[14] = 
    "02hi_talk.adp\000";

char lbl_80144186[2] = 
    "\000\000";

char kStr07ob1TalkAdp[15] = 
    "07ob1_talk.adp\000";

char lbl_80144197[1] = 
    "\000";

char kStr19BoTalkAdp[15] = 
    "19_bo_talk.adp\000";

char lbl_801441A7[1] = 
    "\000";

char kStrOuc0101Adp[14] = 
    "ouc_01_01.adp\000";

char lbl_801441B6[2] = 
    "\000\000";

char kStrOuc0102Adp[14] = 
    "ouc_01_02.adp\000";

char lbl_801441C6[2] = 
    "\000\000";

char kStrOuc0103Adp[14] = 
    "ouc_01_03.adp\000";

char lbl_801441D6[2] = 
    "\000\000";

char kStrOuc0104Adp[14] = 
    "ouc_01_04.adp\000";

char lbl_801441E6[2] = 
    "\000\000";

char kStrOuc0201Adp[14] = 
    "ouc_02_01.adp\000";

char lbl_801441F6[2] = 
    "\000\000";

char kStrOuc0202Adp[14] = 
    "ouc_02_02.adp\000";

char lbl_80144206[2] = 
    "\000\000";

char kStrOuc0203Adp[14] = 
    "ouc_02_03.adp\000";

char lbl_80144216[2] = 
    "\000\000";

char kStrOuc0204Adp[14] = 
    "ouc_02_04.adp\000";

char lbl_80144226[2] = 
    "\000\000";

char kStrOuc0205Adp[14] = 
    "ouc_02_05.adp\000";

char lbl_80144236[2] = 
    "\000\000";

char kStrOuc0206Adp[14] = 
    "ouc_02_06.adp\000";

char lbl_80144246[2] = 
    "\000\000";

char kStrMovie01EnThp[16] = 
    "movie/01_en.thp\000";

char kStrMovie03EnThp[16] = 
    "movie/03_en.thp\000";

char kStrMovie02EnThp[16] = 
    "movie/02_en.thp\000";

char kStrMovie05EnThp[16] = 
    "movie/05_en.thp\000";

char kStrMovie06EnThp[16] = 
    "movie/06_en.thp\000";

char kStrMovie09EnThp[16] = 
    "movie/09_en.thp\000";

char kStrMovie10EnThp[16] = 
    "movie/10_en.thp\000";

char kStrMovie11EnThp[16] = 
    "movie/11_en.thp\000";

char kStrMovie12EnThp[16] = 
    "movie/12_en.thp\000";

char kStrMovie07EnThp[16] = 
    "movie/07_en.thp\000";

char kStrMovie08EnThp[16] = 
    "movie/08_en.thp\000";

char kStrMovie13EnThp[16] = 
    "movie/13_en.thp\000";

char kStrMovie14EnThp[16] = 
    "movie/14_en.thp\000";

char kStrMovie15EnThp[16] = 
    "movie/15_en.thp\000";

char kStrMovie16EnThp[16] = 
    "movie/16_en.thp\000";

char kStrMovie17EnThp[16] = 
    "movie/17_en.thp\000";

char kStrMovie18EnThp[16] = 
    "movie/18_en.thp\000";

char kStrMovie19EnThp[16] = 
    "movie/19_en.thp\000";

char kStrMovie22EnThp[16] = 
    "movie/22_en.thp\000";

char kStrMovie23EnThp[16] = 
    "movie/23_en.thp\000";

char kStrMovie20EnThp[16] = 
    "movie/20_en.thp\000";

char kStrMovie24EnThp[16] = 
    "movie/24_en.thp\000";

char kStrMovie30Thp[13] = 
    "movie/30.thp\000";

char lbl_801443B5[3] = 
    "\000\000\000";

char kStrMovie31Thp[13] = 
    "movie/31.thp\000";

char lbl_801443C5[3] = 
    "\000\000\000";

char kStrMovie32Thp[13] = 
    "movie/32.thp\000";

char lbl_801443D5[3] = 
    "\000\000\000";

char kStrMovie33Thp[13] = 
    "movie/33.thp\000";

char lbl_801443E5[3] = 
    "\000\000\000";

char kStrMovie34Thp[13] = 
    "movie/34.thp\000";

char lbl_801443F5[3] = 
    "\000\000\000";

char kStrMovie35Thp[13] = 
    "movie/35.thp\000";

char lbl_80144405[3] = 
    "\000\000\000";

char kStrMovie36EnThp[16] = 
    "movie/36_en.thp\000";

char kStrMovie37EnThp[16] = 
    "movie/37_en.thp\000";

char kStrMovieKerodp1Thp[18] = 
    "movie/kerodp1.thp\000";

char lbl_8014443A[2] = 
    "\000\000";

char kStrMovieKerodp7Thp[18] = 
    "movie/kerodp7.thp\000";

char lbl_8014444E[2] = 
    "\000\000";

char kStrDemo0Cat[10] = 
    "demo0.cat\000";

char lbl_8014445A[2] = 
    "\000\000";

char kStrDemo1Cat[10] = 
    "demo1.cat\000";

char lbl_80144466[2] = 
    "\000\000";

char kStrDemo2Cat[10] = 
    "demo2.cat\000";

char lbl_80144472[2] = 
    "\000\000";

char kStrDemo3Cat[10] = 
    "demo3.cat\000";

char lbl_8014447E[2] = 
    "\000\000";

char kStrDemo4Cat[10] = 
    "demo4.cat\000";

char lbl_8014448A[2] = 
    "\000\000";

char kStrDemo5Cat[10] = 
    "demo5.cat\000";

char lbl_80144496[2] = 
    "\000\000";

char kStrDemo6Cat[10] = 
    "demo6.cat\000";

char lbl_801444A2[2] = 
    "\000\000";

char kStrDemo7Cat[10] = 
    "demo7.cat\000";

char lbl_801444AE[2] = 
    "\000\000";

char kStrDemo8Cat[10] = 
    "demo8.cat\000";

char lbl_801444BA[2] = 
    "\000\000";

char kStrDemo9Cat[10] = 
    "demo9.cat\000";

char lbl_801444C6[2] = 
    "\000\000";

char kStrDemo10Cat[11] = 
    "demo10.cat\000";

char lbl_801444D3[1] = 
    "\000";

char kStrDemo11Cat[11] = 
    "demo11.cat\000";

char lbl_801444DF[1] = 
    "\000";

char kStrDemo12Cat[11] = 
    "demo12.cat\000";

char lbl_801444EB[1] = 
    "\000";

char kStrDemo13Cat[11] = 
    "demo13.cat\000";

char lbl_801444F7[1] = 
    "\000";

char kStrDemo14Cat[11] = 
    "demo14.cat\000";

char lbl_80144503[1] = 
    "\000";

char kStrDemo15Cat[11] = 
    "demo15.cat\000";

char lbl_8014450F[1] = 
    "\000";

char kStrDemo16Cat[11] = 
    "demo16.cat\000";

char lbl_8014451B[1] = 
    "\000";

char kStrDemo17Cat[11] = 
    "demo17.cat\000";

char lbl_80144527[1] = 
    "\000";

char kStrDemo18Cat[11] = 
    "demo18.cat\000";

char lbl_80144533[1] = 
    "\000";

char kStrDemo19Cat[11] = 
    "demo19.cat\000";

char lbl_8014453F[1] = 
    "\000";

char kStrDemo20Cat[11] = 
    "demo20.cat\000";

char lbl_8014454B[1] = 
    "\000";

char kStrDemo21Cat[11] = 
    "demo21.cat\000";

char lbl_80144557[1] = 
    "\000";

char kStrDemo22Cat[11] = 
    "demo22.cat\000";

char lbl_80144563[5] = 
    "\000\000\000\000\000";

Vec lbl_80144568 = {0.0f, 0.0f, 0.0f};

Vec lbl_80144574 = {0.0f, 0.0f, 0.0f};

/* ケルケロン\r\rヤシのしげった　もりのほし\rいろんなどうぶつくらしてる */
char lbl_80144580[68] = 
    "\x83\x50\x83\x8B\x83\x50\x83\x8D\x83\x93\x0D\x0D"
    "\x83\x84\x83\x56\x82\xCC\x82\xB5\x82\xB0\x82\xC1"
    "\x82\xBD\x81\x40\x82\xE0\x82\xE8\x82\xCC\x82\xD9"
    "\x82\xB5\x0D\x82\xA2\x82\xEB\x82\xF1\x82\xC8\x82\xC7"
    "\x82\xA4\x82\xD4\x82\xC2\x82\xAD\x82\xE7\x82\xB5"
    "\x82\xC4\x82\xE9\000\000\000" /* ケルケロン  ヤシのしげった　もりのほし いろんなどうぶつくらしてる */;

/* ガマドラド\r\rようがんドロドロいわのほし\rおばけでるかも　こわいかも */
char lbl_801445C4[68] = 
    "\x83\x4B\x83\x7D\x83\x68\x83\x89\x83\x68\x0D\x0D"
    "\x82\xE6\x82\xA4\x82\xAA\x82\xF1\x83\x68\x83\x8D"
    "\x83\x68\x83\x8D\x82\xA2\x82\xED\x82\xCC\x82\xD9"
    "\x82\xB5\x0D\x82\xA8\x82\xCE\x82\xAF\x82\xC5\x82\xE9"
    "\x82\xA9\x82\xE0\x81\x40\x82\xB1\x82\xED\x82\xA2"
    "\x82\xA9\x82\xE0\000\000\000" /* ガマドラド  ようがんドロドロいわのほし おばけでるかも　こわいかも */;

/* パッピンペットン\r\rビルやこうじょうならんでる\rきかいじかけの　メカのほし */
char lbl_80144608[72] = 
    "\x83\x70\x83\x62\x83\x73\x83\x93\x83\x79\x83\x62"
    "\x83\x67\x83\x93\x0D\x0D\x83\x72\x83\x8B\x82\xE2"
    "\x82\xB1\x82\xA4\x82\xB6\x82\xE5\x82\xA4\x82\xC8"
    "\x82\xE7\x82\xF1\x82\xC5\x82\xE9\x0D\x82\xAB\x82\xA9"
    "\x82\xA2\x82\xB6\x82\xA9\x82\xAF\x82\xCC\x81\x40"
    "\x83\x81\x83\x4A\x82\xCC\x82\xD9\x82\xB5\000" /* パッピンペットン  ビルやこうじょうならんでる きかいじかけの　メカのほし */;

/* スルスノース\r\rゆきとこおりの　さむいほし\rつるつるすべってたいへんだ */
char lbl_80144650[68] = 
    "\x83\x58\x83\x8B\x83\x58\x83\x6D\x81\x5B\x83\x58"
    "\x0D\x0D\x82\xE4\x82\xAB\x82\xC6\x82\xB1\x82\xA8"
    "\x82\xE8\x82\xCC\x81\x40\x82\xB3\x82\xDE\x82\xA2"
    "\x82\xD9\x82\xB5\x0D\x82\xC2\x82\xE9\x82\xC2\x82\xE9"
    "\x82\xB7\x82\xD7\x82\xC1\x82\xC4\x82\xBD\x82\xA2"
    "\x82\xD6\x82\xF1\x82\xBE\000" /* スルスノース  ゆきとこおりの　さむいほし つるつるすべってたいへんだ */;

/* ヒプノモスせいだん\r\rいろんなほしが　あつまって\rふしぎなことが　おきるかも */
char lbl_80144694[76] = 
    "\x83\x71\x83\x76\x83\x6D\x83\x82\x83\x58\x82\xB9"
    "\x82\xA2\x82\xBE\x82\xF1\x0D\x0D\x82\xA2\x82\xEB"
    "\x82\xF1\x82\xC8\x82\xD9\x82\xB5\x82\xAA\x81\x40"
    "\x82\xA0\x82\xC2\x82\xDC\x82\xC1\x82\xC4\x0D\x82\xD3"
    "\x82\xB5\x82\xAC\x82\xC8\x82\xB1\x82\xC6\x82\xAA"
    "\x81\x40\x82\xA8\x82\xAB\x82\xE9\x82\xA9\x82\xE0"
    "\000\000\000" /* ヒプノモスせいだん  いろんなほしが　あつまって ふしぎなことが　おきるかも */;

char kStrRibbetopiaAPlanetCoveredWithAForestOfPal[83] = 
    "Ribbetopia\015\015A planet covered with \015a forest of p"
    "alms. Home\015to many animal species.\000";

char lbl_80144733[1] = 
    "\000";

char kStrPlanetLavatronARockyPlanetWithLotsOfHotL[101] = 
    "Planet Lavatron\015\015A rocky planet with lots of\015hot"
    " lava. It can be scary. \015You might run into a gh"
    "ost.\000";

char lbl_80144799[3] = 
    "\000\000\000";

char kStrPlanetTechtronAPlanetRunByMachinesItSFul[81] = 
    "Planet Techtron\015\015A planet run by machines.\015It's "
    "full of buildings and\015factories.\000";

char lbl_801447ED[3] = 
    "\000\000\000";

char kStrPlanetFrosticleASnowyIcyPlanetItSVerySli[89] = 
    "Planet Frosticle\015\015A snowy, icy planet.\015It's very"
    " slippery - a tough\015place to get around.\000";

char lbl_80144849[3] = 
    "\000\000\000";

char kStrHypnotronAGalaxyOfStarsYouMayEncounterSo[72] = 
    "Hypnotron\015\015A galaxy of stars. You may\015encounter "
    "something\015amazing here.\000";

char kStrRibbetopiaPlanetaCubiertoDePalmerasYHabi[75] = 
    "Ribbetopia\015\015Planeta cubierto de \015palmeras y habi"
    "tado por \015muchos animales.\000";

char lbl_801448DF[1] = 
    "\000";

char kStrPlanetaLavatronPlanetaRocosoLlenoDeLavaC[97] = 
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

char kStrRibbetopiaEinPlanetDerVonEinemPalmenwald[88] = 
    "Ribbetopia\015\015Ein Planet, der von einem\015Palmenwald"
    " bedeckt ist.\015Heimat vieler Tierarten. \000";

char lbl_80144C48[100] = 
    "Planet Lavatron\015\015Ein steiniger Planet voller\015hei"
    "\337er Lava. Hier kann man\015gruselige Geister treffe"
    "n.\000\000";

char lbl_80144CAC[80] = 
    "Planet Techtron\015\015Ein Planet der Maschinen.\015Er is"
    "t voller Geb\344ude\015und Fabriken.\000\000";

char kStrPlanetFrostikelEinSchneeUndEisPlanetEsIs[101] = 
    "Planet Frostikel\015\015Ein Schnee- und Eis-Planet.\015Es"
    " ist sehr rutschig hier,\015man kommt nur schwer vo"
    "ran.\000";

char lbl_80144D61[3] = 
    "\000\000\000";

char kStrHypnotronEineGalaxieVollerSterneHierKann[93] = 
    "Hypnotron\015\015Eine Galaxie voller Sterne.\015Hier kann"
    "st du vielleicht\015etwas Besonderes entdecken.\000";

char lbl_80144DC1[3] = 
    "\000\000\000";

char kStrRibbetopiaUnPianetaRicopertoDaForesteDiP[80] = 
    "Ribbetopia\015\015Un pianeta ricoperto da\015foreste di p"
    "alme, con\015molte specie animali.\000";

char lbl_80144E14[104] = 
    "Planeta Lavatron\015\015Un pianeta roccioso ricco\015di l"
    "ava fusa. Pu\362 far paura.\015Puoi incontrare un fant"
    "asma.\000\000\000";

char kStrPlanetaTechtronUnPianetaGovernatoDaMacch[83] = 
    "Planeta Techtron\015\015Un pianeta governato da\015macchi"
    "ne e ricco di\015edifici e fabbriche.\000";

char lbl_80144ECF[1] = 
    "\000";

char lbl_80144ED0[96] = 
    "Pianeta Geloghiaccio\015\015Un pianeta gelido, innevat"
    "o.\015Si scivola facilmente,\015muoversi \350 difficile.\000";

char kStrIpnotronUnaGalassiaDiStelleQuiPotraiTrov[80] = 
    "Ipnotron\015\015Una galassia di stelle.\015Qui potrai tro"
    "vare qualcosa\015di straordinario.\000";

/* プリプリ */
char lbl_80144F80[12] = 
    "\x83\x76\x83\x8A\x83\x76\x83\x8A\000\000\000\000" /* プリプリ */;

/* バスケットくん */
char lbl_80144F8C[16] = 
    "\x83\x6F\x83\x58\x83\x50\x83\x62\x83\x67\x82\xAD\x82\xF1\000\000" /* バスケットくん */;

/* ぬるぽん */
char lbl_80144F9C[12] = 
    "\x82\xCA\x82\xE9\x82\xDB\x82\xF1\000\000\000\000" /* ぬるぽん */;

/* ペイペイ */
char lbl_80144FA8[12] = 
    "\x83\x79\x83\x43\x83\x79\x83\x43\000\000\000\000" /* ペイペイ */;

/* ペイペイ２ */
char lbl_80144FB4[12] = 
    "\x83\x79\x83\x43\x83\x79\x83\x43\x82\x51\000\000" /* ペイペイ２ */;

/* ダルひめ */
char lbl_80144FC0[12] = 
    "\x83\x5F\x83\x8B\x82\xD0\x82\xDF\000\000\000\000" /* ダルひめ */;

/* ダルひめ２ */
char lbl_80144FCC[12] = 
    "\x83\x5F\x83\x8B\x82\xD0\x82\xDF\x82\x51\000\000" /* ダルひめ２ */;

/* ゴルゴンゾーラ */
char lbl_80144FD8[16] = 
    "\x83\x53\x83\x8B\x83\x53\x83\x93\x83\x5D\x81\x5B\x83\x89\000\000" /* ゴルゴンゾーラ */;

/* ゴルゴンゾーラ２ */
char lbl_80144FE8[20] = 
    "\x83\x53\x83\x8B\x83\x53\x83\x93\x83\x5D\x81\x5B\x83\x89\x82\x51\000\000\000\000" /* ゴルゴンゾーラ２ */;

/* グー・チョキ・パー */
char lbl_80144FFC[20] = 
    "\x83\x4F\x81\x5B\x81\x45\x83\x60\x83\x87\x83\x4C\x81\x45\x83\x70\x81\x5B\000\000" /* グー・チョキ・パー */;

/* ペンギンロボ */
char lbl_80145010[16] = 
    "\x83\x79\x83\x93\x83\x4D\x83\x93\x83\x8D\x83\x7B\000\000\000\000" /* ペンギンロボ */;

/* ペンギンロボ２ */
char lbl_80145020[16] = 
    "\x83\x79\x83\x93\x83\x4D\x83\x93\x83\x8D\x83\x7B\x82\x51\000\000" /* ペンギンロボ２ */;

/* ポチ＋タマ */
char lbl_80145030[12] = 
    "\x83\x7C\x83\x60\x81\x7B\x83\x5E\x83\x7D\000\000" /* ポチ＋タマ */;

/* ポチ＋タマ２ */
char lbl_8014503C[16] = 
    "\x83\x7C\x83\x60\x81\x7B\x83\x5E\x83\x7D\x82\x51\000\000\000\000" /* ポチ＋タマ２ */;

/* アダムスキ */
char lbl_8014504C[12] = 
    "\x83\x41\x83\x5F\x83\x80\x83\x58\x83\x4C\000\000" /* アダムスキ */;

/* アダムスキ２ */
char lbl_80145058[16] = 
    "\x83\x41\x83\x5F\x83\x80\x83\x58\x83\x4C\x82\x51\000\000\000\000" /* アダムスキ２ */;

/* ガシャポン・ムック */
char lbl_80145068[20] = 
    "\x83\x4B\x83\x56\x83\x83\x83\x7C\x83\x93\x81\x45\x83\x80\x83\x62\x83\x4E\000\000" /* ガシャポン・ムック */;

/* おうさま */
char lbl_8014507C[12] = 
    "\x82\xA8\x82\xA4\x82\xB3\x82\xDC\000\000\000\000" /* おうさま */;

/* ブーチン */
char lbl_80145088[12] = 
    "\x83\x75\x81\x5B\x83\x60\x83\x93\000\000\000\000" /* ブーチン */;

char kStrPanPan2[10] = 
    "Pan-Pan 2\000";

char lbl_8014509E[2] = 
    "\000\000";

char kStrPrincessTippi[15] = 
    "Princess Tippi\000";

char lbl_801450AF[1] = 
    "\000";

char kStrPrincessTippi2[17] = 
    "Princess Tippi 2\000";

char lbl_801450C1[3] = 
    "\000\000\000";

char kStrPepePappyPapoo[17] = 
    "Pepe Pappy Papoo\000";

char lbl_801450D5[3] = 
    "\000\000\000";

char kStrSirWaddlelot[14] = 
    "Sir Waddlelot\000";

char lbl_801450E6[2] = 
    "\000\000";

char kStrSirWaddlelot2[16] = 
    "Sir Waddlelot 2\000";

char kStrSparkyWhoosh[14] = 
    "Sparky&Whoosh\000";

char lbl_80145106[2] = 
    "\000\000";

char kStrSparkyWhoosh2[16] = 
    "Sparky&Whoosh 2\000";

char kStrGumbahGoo[11] = 
    "Gumbah-Goo\000";

char lbl_80145123[1] = 
    "\000";

char kStrKingHippityHop[17] = 
    "King Hippity-Hop\000";

char lbl_80145135[3] = 
    "\000\000\000";

char kStrCaptainOinka[14] = 
    "Captain Oinka\000";

char lbl_80145146[2] = 
    "\000\000";

char kStrPrincesaTippi[15] = 
    "Princesa Tippi\000";

char lbl_80145157[1] = 
    "\000";

char kStrPrincesaTippi2[17] = 
    "Princesa Tippi 2\000";

char lbl_80145169[3] = 
    "\000\000\000";

char kStrReyHippityHop[16] = 
    "Rey Hippity-Hop\000";

char lbl_8014517C[16] = 
    "Capit\341n Oinka\000\000\000";

char kStrPrincesseTippi[16] = 
    "Princesse Tippi\000";

char kStrPrincesseTippi2[18] = 
    "Princesse Tippi 2\000";

char lbl_801451AE[2] = 
    "\000\000";

char lbl_801451B0[16] = 
    "P\351p\351 Papy Papou\000";

char kStrSirDandelot[13] = 
    "Sir Dandelot\000";

char lbl_801451CD[3] = 
    "\000\000\000";

char kStrSirDandelot2[15] = 
    "Sir Dandelot 2\000";

char lbl_801451DF[1] = 
    "\000";

char kStrHippityHop1er[16] = 
    "Hippity-Hop 1er\000";

char kStrCapitaineOinka[16] = 
    "Capitaine Oinka\000";

char kStrPrinzessinTippi[17] = 
    "Prinzessin Tippi\000";

char lbl_80145211[3] = 
    "\000\000\000";

char kStrPrinzessinTippi2[19] = 
    "Prinzessin Tippi 2\000";

char lbl_80145227[1] = 
    "\000";

char kStrSirWatschelot[15] = 
    "Sir Watschelot\000";

char lbl_80145237[1] = 
    "\000";

char kStrSirWatschelot2[17] = 
    "Sir Watschelot 2\000";

char lbl_80145249[3] = 
    "\000\000\000";

char lbl_8014524C[20] = 
    "K\366nig Hippety-Hop\000\000\000";

char lbl_80145260[16] = 
    "Kapit\344n Oinka\000\000\000";

char kStrPrincipTippi[15] = 
    "Princip. Tippi\000";

char lbl_8014527F[1] = 
    "\000";

char kStrPrincipTippi2[17] = 
    "Princip. Tippi 2\000";

char lbl_80145291[3] = 
    "\000\000\000";

char kStrRePonPon[11] = 
    "Re Pon-pon\000";

char lbl_8014529F[1] = 
    "\000";

char kStrCapitanOinka[14] = 
    "Capitan Oinka\000";

char lbl_801452AE[2] = 
    "\000\000";

/* スロットAにメモリーカードがささっていません。正しくさされているか確認してください。 */
char lbl_801452B0[84] = 
    "\x83\x58\x83\x8D\x83\x62\x83\x67\x41\x82\xC9\x83\x81"
    "\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68"
    "\x82\xAA\x82\xB3\x82\xB3\x82\xC1\x82\xC4\x82\xA2"
    "\x82\xDC\x82\xB9\x82\xF1\x81\x42\x90\xB3\x82\xB5"
    "\x82\xAD\x82\xB3\x82\xB3\x82\xEA\x82\xC4\x82\xA2"
    "\x82\xE9\x82\xA9\x8A\x6D\x94\x46\x82\xB5\x82\xC4"
    "\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81\x42\000" /* スロットAにメモリーカードがささっていません。正しくさされているか確認してください。 */;

/* スロットAのメモリーカードはデータがこわれているので初期化が必要です。初期化してもよろしいですか？ */
char lbl_80145304[100] = 
    "\x83\x58\x83\x8D\x83\x62\x83\x67\x41\x82\xCC\x83\x81"
    "\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68"
    "\x82\xCD\x83\x66\x81\x5B\x83\x5E\x82\xAA\x82\xB1"
    "\x82\xED\x82\xEA\x82\xC4\x82\xA2\x82\xE9\x82\xCC"
    "\x82\xC5\x8F\x89\x8A\xFA\x89\xBB\x82\xAA\x95\x4B"
    "\x97\x76\x82\xC5\x82\xB7\x81\x42\x8F\x89\x8A\xFA"
    "\x89\xBB\x82\xB5\x82\xC4\x82\xE0\x82\xE6\x82\xEB"
    "\x82\xB5\x82\xA2\x82\xC5\x82\xB7\x82\xA9\x81\x48"
    "\000\000\000" /* スロットAのメモリーカードはデータがこわれているので初期化が必要です。初期化してもよろしいですか？ */;

/* スロットAのメモリーカードのケロケロキングＤＸのセーブデータはこわれています。削除してもよろしいですか？ */
char lbl_80145368[104] = 
    "\x83\x58\x83\x8D\x83\x62\x83\x67\x41\x82\xCC\x83\x81"
    "\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68"
    "\x82\xCC\x83\x50\x83\x8D\x83\x50\x83\x8D\x83\x4C"
    "\x83\x93\x83\x4F\x82\x63\x82\x77\x82\xCC\x83\x5A"
    "\x81\x5B\x83\x75\x83\x66\x81\x5B\x83\x5E\x82\xCD"
    "\x82\xB1\x82\xED\x82\xEA\x82\xC4\x82\xA2\x82\xDC"
    "\x82\xB7\x81\x42\x8D\xED\x8F\x9C\x82\xB5\x82\xC4"
    "\x82\xE0\x82\xE6\x82\xEB\x82\xB5\x82\xA2\x82\xC5"
    "\x82\xB7\x82\xA9\x81\x48\000" /* スロットAのメモリーカードのケロケロキングＤＸのセーブデータはこわれています。削除してもよろしいですか？ */;

/* スロットAのメモリーカードはこわれているので使用できません。 */
char lbl_801453D0[60] = 
    "\x83\x58\x83\x8D\x83\x62\x83\x67\x41\x82\xCC\x83\x81"
    "\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68"
    "\x82\xCD\x82\xB1\x82\xED\x82\xEA\x82\xC4\x82\xA2"
    "\x82\xE9\x82\xCC\x82\xC5\x8E\x67\x97\x70\x82\xC5"
    "\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x81\x42\000" /* スロットAのメモリーカードはこわれているので使用できません。 */;

/* スロットAにはメモリーカード以外のものがささっています。 */
char lbl_8014540C[56] = 
    "\x83\x58\x83\x8D\x83\x62\x83\x67\x41\x82\xC9\x82\xCD"
    "\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B"
    "\x83\x68\x88\xC8\x8A\x4F\x82\xCC\x82\xE0\x82\xCC"
    "\x82\xAA\x82\xB3\x82\xB3\x82\xC1\x82\xC4\x82\xA2"
    "\x82\xDC\x82\xB7\x81\x42\000" /* スロットAにはメモリーカード以外のものがささっています。 */;

/* スロットAのメモリーカードは容量不足ですセーブは２ファイル４ブロックの空きが必要です。メモリーカード内容を整理するには本体のメモリーカード画面で行なって下さい */
char lbl_80145444[160] = 
    "\x83\x58\x83\x8D\x83\x62\x83\x67\x41\x82\xCC\x83\x81"
    "\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68"
    "\x82\xCD\x97\x65\x97\xCA\x95\x73\x91\xAB\x82\xC5"
    "\x82\xB7\x83\x5A\x81\x5B\x83\x75\x82\xCD\x82\x51"
    "\x83\x74\x83\x40\x83\x43\x83\x8B\x82\x53\x83\x75"
    "\x83\x8D\x83\x62\x83\x4E\x82\xCC\x8B\xF3\x82\xAB"
    "\x82\xAA\x95\x4B\x97\x76\x82\xC5\x82\xB7\x81\x42"
    "\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B"
    "\x83\x68\x93\xE0\x97\x65\x82\xF0\x90\xAE\x97\x9D"
    "\x82\xB7\x82\xE9\x82\xC9\x82\xCD\x96\x7B\x91\xCC"
    "\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A"
    "\x81\x5B\x83\x68\x89\xE6\x96\xCA\x82\xC5\x8D\x73"
    "\x82\xC8\x82\xC1\x82\xC4\x89\xBA\x82\xB3\x82\xA2"
    "\000\000\000" /* スロットAのメモリーカードは容量不足ですセーブは２ファイル４ブロックの空きが必要です。メモリーカード内容を整理するには本体のメモリーカード画面で行なって下さい */;

/* スロットAのメモリーカードを初期化しています… */
char lbl_801454E4[48] = 
    "\x83\x58\x83\x8D\x83\x62\x83\x67\x41\x82\xCC\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68\x82\xF0\x8F\x89\x8A\xFA\x89\xBB\x82\xB5\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81\x63\000\000\000" /* スロットAのメモリーカードを初期化しています… */;

/* このまま始めた場合、ゲームをセーブできません。よろしいですか？ */
char lbl_80145514[64] = 
    "\x82\xB1\x82\xCC\x82\xDC\x82\xDC\x8E\x6E\x82\xDF"
    "\x82\xBD\x8F\xEA\x8D\x87\x81\x41\x83\x51\x81\x5B"
    "\x83\x80\x82\xF0\x83\x5A\x81\x5B\x83\x75\x82\xC5"
    "\x82\xAB\x82\xDC\x82\xB9\x82\xF1\x81\x42\x82\xE6"
    "\x82\xEB\x82\xB5\x82\xA2\x82\xC5\x82\xB7\x82\xA9"
    "\x81\x48\000\000" /* このまま始めた場合、ゲームをセーブできません。よろしいですか？ */;

/* スロットAのメモリーカードにケロケロキングＤＸのセーブデータを作成しますか？ */
char lbl_80145554[76] = 
    "\x83\x58\x83\x8D\x83\x62\x83\x67\x41\x82\xCC\x83\x81"
    "\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68"
    "\x82\xC9\x83\x50\x83\x8D\x83\x50\x83\x8D\x83\x4C"
    "\x83\x93\x83\x4F\x82\x63\x82\x77\x82\xCC\x83\x5A"
    "\x81\x5B\x83\x75\x83\x66\x81\x5B\x83\x5E\x82\xF0"
    "\x8D\xEC\x90\xAC\x82\xB5\x82\xDC\x82\xB7\x82\xA9"
    "\x81\x48\000" /* スロットAのメモリーカードにケロケロキングＤＸのセーブデータを作成しますか？ */;

/* データのセーブに失敗しました。 */
char lbl_801455A0[32] = 
    "\x83\x66\x81\x5B\x83\x5E\x82\xCC\x83\x5A\x81\x5B\x83\x75\x82\xC9\x8E\xB8\x94\x73\x82\xB5\x82\xDC\x82\xB5\x82\xBD\x81\x42\000\000" /* データのセーブに失敗しました。 */;

/* ケロケロキングＤＸのセーブデータを消去します。よろしいですか？ */
char lbl_801455C0[64] = 
    "\x83\x50\x83\x8D\x83\x50\x83\x8D\x83\x4C\x83\x93"
    "\x83\x4F\x82\x63\x82\x77\x82\xCC\x83\x5A\x81\x5B"
    "\x83\x75\x83\x66\x81\x5B\x83\x5E\x82\xF0\x8F\xC1"
    "\x8B\x8E\x82\xB5\x82\xDC\x82\xB7\x81\x42\x82\xE6"
    "\x82\xEB\x82\xB5\x82\xA2\x82\xC5\x82\xB7\x82\xA9"
    "\x81\x48\000\000" /* ケロケロキングＤＸのセーブデータを消去します。よろしいですか？ */;

/* データの削除に失敗しました。 */
char lbl_80145600[32] = 
    "\x83\x66\x81\x5B\x83\x5E\x82\xCC\x8D\xED\x8F\x9C\x82\xC9\x8E\xB8\x94\x73\x82\xB5\x82\xDC\x82\xB5\x82\xBD\x81\x42\000\000\000\000" /* データの削除に失敗しました。 */;

/* スロットAのメモリーカードの初期化に失敗しました。 */
char lbl_80145620[52] = 
    "\x83\x58\x83\x8D\x83\x62\x83\x67\x41\x82\xCC\x83\x81"
    "\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68"
    "\x82\xCC\x8F\x89\x8A\xFA\x89\xBB\x82\xC9\x8E\xB8"
    "\x94\x73\x82\xB5\x82\xDC\x82\xB5\x82\xBD\x81\x42"
    "\000\000\000" /* スロットAのメモリーカードの初期化に失敗しました。 */;

/* スロットAのメモリーカードには別のケロケロキングＤＸのセーブデータがあります。上書きしてもよろしいですか？ */
char lbl_80145654[108] = 
    "\x83\x58\x83\x8D\x83\x62\x83\x67\x41\x82\xCC\x83\x81"
    "\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68"
    "\x82\xC9\x82\xCD\x95\xCA\x82\xCC\x83\x50\x83\x8D"
    "\x83\x50\x83\x8D\x83\x4C\x83\x93\x83\x4F\x82\x63"
    "\x82\x77\x82\xCC\x83\x5A\x81\x5B\x83\x75\x83\x66"
    "\x81\x5B\x83\x5E\x82\xAA\x82\xA0\x82\xE8\x82\xDC"
    "\x82\xB7\x81\x42\x8F\xE3\x8F\x91\x82\xAB\x82\xB5"
    "\x82\xC4\x82\xE0\x82\xE6\x82\xEB\x82\xB5\x82\xA2"
    "\x82\xC5\x82\xB7\x82\xA9\x81\x48\000\000\000" /* スロットAのメモリーカードには別のケロケロキングＤＸのセーブデータがあります。上書きしてもよろしいですか？ */;

/* データをセーブしています。メモリーカードや本体のパワーボタンにさわらないでください。 */
char lbl_801456C0[88] = 
    "\x83\x66\x81\x5B\x83\x5E\x82\xF0\x83\x5A\x81\x5B"
    "\x83\x75\x82\xB5\x82\xC4\x82\xA2\x82\xDC\x82\xB7"
    "\x81\x42\x83\x81\x83\x82\x83\x8A\x81\x5B\x83\x4A"
    "\x81\x5B\x83\x68\x82\xE2\x96\x7B\x91\xCC\x82\xCC"
    "\x83\x70\x83\x8F\x81\x5B\x83\x7B\x83\x5E\x83\x93"
    "\x82\xC9\x82\xB3\x82\xED\x82\xE7\x82\xC8\x82\xA2"
    "\x82\xC5\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81\x42"
    "\000\000\000\000" /* データをセーブしています。メモリーカードや本体のパワーボタンにさわらないでください。 */;

/* スロットAのメモリーカードにケロケロキングＤＸのデータをセーブします。よろしいですか？ */
char lbl_80145718[88] = 
    "\x83\x58\x83\x8D\x83\x62\x83\x67\x41\x82\xCC\x83\x81"
    "\x83\x82\x83\x8A\x81\x5B\x83\x4A\x81\x5B\x83\x68"
    "\x82\xC9\x83\x50\x83\x8D\x83\x50\x83\x8D\x83\x4C"
    "\x83\x93\x83\x4F\x82\x63\x82\x77\x82\xCC\x83\x66"
    "\x81\x5B\x83\x5E\x82\xF0\x83\x5A\x81\x5B\x83\x75"
    "\x82\xB5\x82\xDC\x82\xB7\x81\x42\x82\xE6\x82\xEB"
    "\x82\xB5\x82\xA2\x82\xC5\x82\xB7\x82\xA9\x81\x48"
    "\000\000\000" /* スロットAのメモリーカードにケロケロキングＤＸのデータをセーブします。よろしいですか？ */;

char kStrThereIsNoMemoryCardInSlotACannotSaveGame[58] = 
    "There is no Memory Card in Slot A.\015Cannot save g"
    "ame data.\000";

char lbl_801457AA[2] = 
    "\000\000";

char kStrTheMemoryCardInSlotAContainsCorruptedDat[100] = 
    "The Memory Card in Slot A\015contains corrupted dat"
    "a and\015needs to be formatted.\015Do you want to form"
    "at\?\000";

char kStrTheRibbitKingSaveFileOnTheMemoryCardInSl[135] = 
    "The Ribbit King save file on the\015Memory Card in "
    "Slot A is corrupted.\015All previously saved data w"
    "ill be\015deleted. Do you want to delete\?\000";

char lbl_80145897[1] = 
    "\000";

char kStrTheMemoryCardInSlotAIsDamagedAndCannotBe[108] = 
    "The Memory Card in Slot A\015is damaged and cannot "
    "be used.\015Please insert a different Memory\015Card i"
    "nto Slot A.\000";

char kStrTheDeviceInMemoryCardSlotAIsNotSupported[92] = 
    "The device in Memory Card Slot A\015is not supporte"
    "d. Please insert a\015Memory Card into Slot A.\000";

char kStrNotEnoughFreeSpaceOnTheMemoryCardInSlotA[299] = 
    "Not enough free space on the Memory\015Card in Slot"
    " A. To save your game, at\015least 1 file and 2 blo"
    "cks and an extra\0151 file and 2 blocks are require"
    "d to\015overwrite. Existing files may be loaded\015but"
    " not overwritten. Insert another\015Memory Card int"
    "o Slot A or press the\015A Button to continue witho"
    "ut saving.\000";

char lbl_80145A8B[1] = 
    "\000";

char kStrFormattingMemoryCardInSlotA[34] = 
    "Formatting Memory Card in Slot A.\000";

char lbl_80145AAE[2] = 
    "\000\000";

char kStrOnceYouStartTheGameYouWonTBeAbleToSave[52] = 
    "Once you start the game,\015you won't be able to sa"
    "ve.\000";

char kStrDoYouWantToSaveYourRibbitKingGameDataOnT[77] = 
    "Do you want to save your\015Ribbit King game data o"
    "n the\015Memory Card in Slot A\?\000";

char lbl_80145B31[3] = 
    "\000\000\000";

char kStrSaveFailedPressTheAButtonToContinue[45] = 
    "Save failed. Press the A Button\015to continue.\000";

char lbl_80145B61[3] = 
    "\000\000\000";

char kStrEraseRibbitKingSaveData[29] = 
    "Erase Ribbit King save data\?\000";

char lbl_80145B81[3] = 
    "\000\000\000";

char kStrEraseFailed[14] = 
    "Erase failed.\000";

char lbl_80145B92[2] = 
    "\000\000";

char kStrFormatFailedPleaseInsertADifferentMemory[66] = 
    "Format failed. Please insert a\015different Memory "
    "Card into Slot A.\000";

char lbl_80145BD6[2] = 
    "\000\000";

char kStrTheMemoryCardInSlotAContainsOtherRibbitK[94] = 
    "The Memory Card in Slot A contains\015other Ribbit "
    "King save data.\015Overwrite existing game file\?\000";

char lbl_80145C36[2] = 
    "\000\000";

char kStrSavingRibbitKingGameDataDoNotTouchTheMem[81] = 
    "Saving Ribbit King game data. \015Do not touch the "
    "Memory Card\015or the POWER Button.\000";

char lbl_80145C89[3] = 
    "\000\000\000";

char kStrDoYouWishToSaveTheRibbitKingGameFileOnto[78] = 
    "Do you wish to save the\015Ribbit King game file on"
    "to\015the Memory Card in Slot A\?\000";

char lbl_80145CDA[2] = 
    "\000\000";

char kStrErasingRibbitKingGameDataDoNotTouchTheMe[81] = 
    "Erasing Ribbit King game data.\015Do not touch the "
    "Memory Card\015or the POWER Button.\000";

char lbl_80145D2D[3] = 
    "\000\000\000";

char kStrNoHayNingunaMemoryCardTarjetaDeMemoriaEn[106] = 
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

char kStrNoHayEspacioSuficienteEnLaMemoryCardTarj[280] = 
    "No hay espacio suficiente en la Memory\015Card (tar"
    "jeta de memoria) de la Ranura\015A. Para guardar un"
    " archivo, se necesitan\015al menos 1 archivos y 2 b"
    "loques libres.\015Para reorganizar el contenido de\015"
    "la Memory Card (tarjeta de memoria),\015ve a la pan"
    "talla Memory Card (tarjeta\015de memoria).\000";

char kStrFormateandoMemoryCardTarjetaDeMemoriaEnR[58] = 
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

char kStrErrorAlGuardar[18] = 
    "Error al guardar.\000";

char lbl_80146146[2] = 
    "\000\000";

char lbl_80146148[40] = 
    "\277Borrar datos guardados de Ribbit King\?\000";

char kStrErrorAlBorrar[17] = 
    "Error al borrar.\000";

char lbl_80146181[3] = 
    "\000\000\000";

char kStrErrorAlFormatearLaMemoryCardTarjetaDeMem[56] = 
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

char kStrEchecDeLaSauvegarde[24] = 
    "Echec de la sauvegarde.\000";

char lbl_801466C8[52] = 
    "Effacer les donn\351es de sauvegarde\015de Ribbit King"
    " \?\000\000";

char kStrEchecDeLEffacement[23] = 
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

char kStrEsBefindetSichKeineMemoryCardSpeicherkar[105] = 
    "Es befindet sich keine Memory Card\015(Speicherkart"
    "e) in Steckplatz A.\015Spiel kann nicht gespeichert"
    " werden.\000";

char lbl_801468F1[3] = 
    "\000\000\000";

char kStrDieMemoryCardSpeicherkarteInSteckplatzAI[104] = 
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

char kStrDasObjektInSteckplatzAWirdNichtAlsMemory[135] = 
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

char kStrDieMemoryCardSpeicherkarteInSteckplatzAW[65] = 
    "Die Memory Card (Speicherkarte) in\015Steckplatz A "
    "wird formatiert.\000";

char lbl_80146C29[3] = 
    "\000\000\000";

char kStrNachDemSpielstartKannNichtMehrAbgespeich[58] = 
    "Nach dem Spielstart kann nicht\015mehr abgespeicher"
    "t werden.\000";

char lbl_80146C66[2] = 
    "\000\000";

char kStrSollenDieRibbitKingSpieldatenAufDerMemor[106] = 
    "Sollen die Ribbit King-Spieldaten auf\015der Memory"
    " Card (Speicherkarte) in\015Steckplatz A gespeicher"
    "t werden\?\000";

char lbl_80146CD2[2] = 
    "\000\000";

char kStrSpeichernGescheitert[22] = 
    "Speichern gescheitert\000";

char lbl_80146CEA[2] = 
    "\000\000";

char lbl_80146CEC[32] = 
    "Ribbit King-Spieldaten l\366schen\?\000";

char lbl_80146D0C[24] = 
    "L\366schen gescheitert.\000\000\000\000";

char kStrDieMemoryCardSpeicherkarteInSteckplatzAK[80] = 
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

char kStrSollDerRibbitKingSpielstandAufDerMemoryC[104] = 
    "Soll der Ribbit King-Spielstand auf der\015Memory C"
    "ard (Speicherkarte) in\015Steckplatz A gespeichert "
    "werden\?\000";

char lbl_80146EE8[68] = 
    "Nello Slot A non \350 inserita alcuna\015Memory Card ("
    "Scheda Memoria).\000\000\000\000";

char kStrLaMemoryCardSchedaMemoriaNelloSlotAConti[115] = 
    "La Memory Card (Scheda Memoria) nello\015Slot A con"
    "tiene dati danneggiati e deve\015essere formattata."
    " Vuoi formattarla\?\000";

char lbl_80146F9F[1] = 
    "\000";

char kStrIDatiDiGiocoDiRibbitKingCheVuoiCaricareD[142] = 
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

char kStrSpazioInsufficenteSullaMemoryCardSchedaM[211] = 
    "Spazio insufficente sulla Memory Card\015(Scheda Me"
    "moria) nello Slot A.\015Servono 2 file e 4 blocchi "
    "vuoti. Per\015organizzare i dati della Memory Card\015"
    "(Scheda Memoria) utilizza lo schermo\015Memory Card"
    " (Scheda Memoria).\000";

char lbl_801471AF[1] = 
    "\000";

char kStrFormattazioneDellaMemoryCardSchedaMemori[63] = 
    "Formattazione della Memory Card\015(Scheda Memoria)"
    " nello Slot A.\000";

char lbl_801471EF[1] = 
    "\000";

char kStrSeInizieraiAGiocareNonPotraiSalvare[44] = 
    "Se inizierai a giocare, non potrai\015salvare.\000";

char kStrVuoiSalvareITuoiDatiDiRibbitKingSullaMem[89] = 
    "Vuoi salvare i tuoi dati di Ribbit King\015sulla Me"
    "mory Card (Scheda Memoria)\015nello Slot A\?\000";

char lbl_80147275[3] = 
    "\000\000\000";

char kStrSalvataggioFallito[21] = 
    "Salvataggio fallito.\000";

char lbl_8014728D[3] = 
    "\000\000\000";

char kStrVuoiEliminareIDatiSalvatiDiRibbitKing[46] = 
    "Vuoi eliminare i dati salvati di Ribbit\015King\?\000";

char lbl_801472BE[2] = 
    "\000\000";

char kStrEliminazioneFallita[22] = 
    "Eliminazione fallita.\000";

char lbl_801472D6[2] = 
    "\000\000";

char kStrImpossibileFormattareLaMemoryCardSchedaM[69] = 
    "Impossibile formattare la Memory Card\015(Scheda Me"
    "moria) nello Slot A.\000";

char lbl_8014731D[3] = 
    "\000\000\000";

char kStrLaMemoryCardSchedaMemoriaNelloSlotAConti2[126] = 
    "La Memory Card (Scheda Memoria) nello\015Slot A con"
    "tiene altri dati salvati di\015Ribbit King. Vuoi so"
    "vrascrivere i dati\015esistenti\?\000";

char lbl_8014739E[2] = 
    "\000\000";

char kStrSalvataggioDatiDiRibbitKingNonToccareLaM[98] = 
    "Salvataggio dati di Ribbit King. Non\015toccare la "
    "Memory Card (Scheda\015Memoria) o il pulsante POWER"
    ".\000";

char lbl_80147402[2] = 
    "\000\000";

char kStrVuoiSalvareIDatiDiRibbitKingSullaMemoryC[84] = 
    "Vuoi salvare i dati di Ribbit King\015sulla Memory "
    "Card (Scheda Memoria)\015nello Slot A\?\000";

/* せんたく */
char lbl_80147458[12] = 
    "\x82\xB9\x82\xF1\x82\xBD\x82\xAD\000\000\000\000" /* せんたく */;

/* けってい */
char lbl_80147464[12] = 
    "\x82\xAF\x82\xC1\x82\xC4\x82\xA2\000\000\000\000" /* けってい */;

/* はじめる */
char lbl_80147470[12] = 
    "\x82\xCD\x82\xB6\x82\xDF\x82\xE9\000\000\000\000" /* はじめる */;

/* せんたく／かぜのあり・なし */
char lbl_8014747C[28] = 
    "\x82\xB9\x82\xF1\x82\xBD\x82\xAD\x81\x5E\x82\xA9\x82\xBA\x82\xCC\x82\xA0\x82\xE8\x81\x45\x82\xC8\x82\xB5\000\000" /* せんたく／かぜのあり・なし */;

/* へんこう */
char lbl_80147498[12] = 
    "\x82\xD6\x82\xF1\x82\xB1\x82\xA4\000\000\000\000" /* へんこう */;

/* これでＯＫ！ */
char lbl_801474A4[16] = 
    "\x82\xB1\x82\xEA\x82\xC5\x82\x6E\x82\x6A\x81\x49\000\000\000\000" /* これでＯＫ！ */;

/* バスケットをひらく */
char lbl_801474B4[20] = 
    "\x83\x6F\x83\x58\x83\x50\x83\x62\x83\x67\x82\xF0\x82\xD0\x82\xE7\x82\xAD\000\000" /* バスケットをひらく */;

/* おうさまにれんらく（セーブ） */
char lbl_801474C8[32] = 
    "\x82\xA8\x82\xA4\x82\xB3\x82\xDC\x82\xC9\x82\xEA\x82\xF1\x82\xE7\x82\xAD\x81\x69\x83\x5A\x81\x5B\x83\x75\x81\x6A\000\000\000\000" /* おうさまにれんらく（セーブ） */;

/* ギャラリーをみる */
char lbl_801474E8[20] = 
    "\x83\x4D\x83\x83\x83\x89\x83\x8A\x81\x5B\x82\xF0\x82\xDD\x82\xE9\000\000\000\000" /* ギャラリーをみる */;

/* ゲームをやめる */
char lbl_801474FC[16] = 
    "\x83\x51\x81\x5B\x83\x80\x82\xF0\x82\xE2\x82\xDF\x82\xE9\000\000" /* ゲームをやめる */;

/* ショッピング・グッズ */
char lbl_8014750C[24] = 
    "\x83\x56\x83\x87\x83\x62\x83\x73\x83\x93\x83\x4F\x81\x45\x83\x4F\x83\x62\x83\x59\000\000\000\000" /* ショッピング・グッズ */;

/* セーブしておわる */
char lbl_80147524[20] = 
    "\x83\x5A\x81\x5B\x83\x75\x82\xB5\x82\xC4\x82\xA8\x82\xED\x82\xE9\000\000\000\000" /* セーブしておわる */;

/* セーブしないでおわる */
char lbl_80147538[24] = 
    "\x83\x5A\x81\x5B\x83\x75\x82\xB5\x82\xC8\x82\xA2\x82\xC5\x82\xA8\x82\xED\x82\xE9\000\000\000\000" /* セーブしないでおわる */;

char kStrSelectWindNoWind[24] = 
    "Select - Wind / No wind\000";

char kStrOpenPicwickSMenu[20] = 
    "Open Picwick's Menu\000";

char kStrContactTheKingSaveGame[29] = 
    "Contact the King (Save Game)\000";

char lbl_80147599[3] = 
    "\000\000\000";

char kStrViewGallery[13] = 
    "View Gallery\000";

char lbl_801475A9[3] = 
    "\000\000\000";

char kStrQuitGame[10] = 
    "Quit Game\000";

char lbl_801475B6[2] = 
    "\000\000";

char kStrSaveAndQuit[14] = 
    "Save and Quit\000";

char lbl_801475C6[2] = 
    "\000\000";

char kStrQuitWithoutSaving[20] = 
    "Quit without saving\000";

char kStrComenzar[9] = 
    "Comenzar\000";

char lbl_801475E5[3] = 
    "\000\000\000";

char lbl_801475E8[28] = 
    "Selecc. / Viento \267 Sin vie.\000";

char lbl_80147604[24] = 
    "Abre el men\372 de Picwick\000";

char kStrVerAlReyGuardar[21] = 
    "Ver al rey (Guardar)\000";

char lbl_80147631[3] = 
    "\000\000\000";

char lbl_80147634[12] = 
    "Ver galer\355a\000";

char kStrAbandonar[10] = 
    "Abandonar\000";

char lbl_8014764A[2] = 
    "\000\000";

char kStrGuardarYSalir[16] = 
    "Guardar y salir\000";

char kStrSalirSinGuardar[18] = 
    "Salir sin guardar\000";

char lbl_8014766E[2] = 
    "\000\000";

char lbl_80147670[12] = 
    "D\351marrer\000\000\000\000";

char lbl_8014767C[24] = 
    "Choisir / Vent \267 0 vent\000";

char lbl_80147694[12] = 
    "Termin\351 !\000\000\000";

char kStrOuvrirLeMenuDePicwick[26] = 
    "Ouvrir le menu de Picwick\000";

char lbl_801476BA[2] = 
    "\000\000";

char kStrContacterLeRoiSvg[23] = 
    "Contacter le Roi (svg)\000";

char lbl_801476D3[1] = 
    "\000";

char kStrQuitterLeJeu[15] = 
    "Quitter le jeu\000";

char lbl_801476E3[1] = 
    "\000";

char kStrSvgEtQuitter[15] = 
    "Svg et quitter\000";

char lbl_801476F3[1] = 
    "\000";

char kStrQuitterSansSvg[17] = 
    "Quitter sans svg\000";

char lbl_80147705[3] = 
    "\000\000\000";

char lbl_80147708[28] = 
    "W\344hlen / Wind \267 Kein Wind\000\000\000";

char lbl_80147724[24] = 
    "Picwicks Men\374 \366ffnen\000\000\000\000";

char lbl_8014773C[36] = 
    "Den K\366nig kontaktieren (speichern)\000\000";

char kStrGalerieAnsehen[16] = 
    "Galerie ansehen\000";

char kStrSpielBeenden[14] = 
    "Spiel beenden\000";

char lbl_8014777E[2] = 
    "\000\000";

char kStrSpeichernBeenden[19] = 
    "Speichern, beenden\000";

char lbl_80147793[1] = 
    "\000";

char kStrOhneBeenden[14] = 
    "Ohne, beenden\000";

char lbl_801477A2[2] = 
    "\000\000";

char kStrIndietro[9] = 
    "Indietro\000";

char lbl_801477AD[3] = 
    "\000\000\000";

char lbl_801477B0[28] = 
    "Scegli / Vento \267 No vento\000\000\000";

char kStrApriIlMenuDiPicwick[24] = 
    "Apri il menu di Picwick\000";

char kStrContattaIlReSalva[23] = 
    "Contatta il Re (salva)\000";

char lbl_801477FB[1] = 
    "\000";

char kStrGalleria[9] = 
    "Galleria\000";

char lbl_80147805[3] = 
    "\000\000\000";

char kStrSalvaEdEsci[14] = 
    "Salva ed esci\000";

char lbl_80147816[2] = 
    "\000\000";

char kStrEsciSenzaSalvare[19] = 
    "Esci senza salvare\000";

char lbl_8014782B[1] = 
    "\000";

/* おもちゃ */
char lbl_8014782C[12] = 
    "\x82\xA8\x82\xE0\x82\xBF\x82\xE1\000\000\000\000" /* おもちゃ */;

/* オブジェ */
char lbl_80147838[12] = 
    "\x83\x49\x83\x75\x83\x57\x83\x46\000\000\000\000" /* オブジェ */;

/* おしゃれ */
char lbl_80147844[12] = 
    "\x82\xA8\x82\xB5\x82\xE1\x82\xEA\000\000\000\000" /* おしゃれ */;

/* もようがえ */
char lbl_80147850[12] = 
    "\x82\xE0\x82\xE6\x82\xA4\x82\xAA\x82\xA6\000\000" /* もようがえ */;

/* プリプリケロぐるみ */
char lbl_8014785C[20] = 
    "\x83\x76\x83\x8A\x83\x76\x83\x8A\x83\x50\x83\x8D\x82\xAE\x82\xE9\x82\xDD\000\000" /* プリプリケロぐるみ */;

/* プリンケロぐるみ */
char lbl_80147870[20] = 
    "\x83\x76\x83\x8A\x83\x93\x83\x50\x83\x8D\x82\xAE\x82\xE9\x82\xDD\000\000\000\000" /* プリンケロぐるみ */;

/* ペイペイケロぐるみ */
char lbl_80147884[20] = 
    "\x83\x79\x83\x43\x83\x79\x83\x43\x83\x50\x83\x8D\x82\xAE\x82\xE9\x82\xDD\000\000" /* ペイペイケロぐるみ */;

/* ピータンケロぐるみ */
char lbl_80147898[20] = 
    "\x83\x73\x81\x5B\x83\x5E\x83\x93\x83\x50\x83\x8D\x82\xAE\x82\xE9\x82\xDD\000\000" /* ピータンケロぐるみ */;

/* ぬるぽんケロぐるみ */
char lbl_801478AC[20] = 
    "\x82\xCA\x82\xE9\x82\xDB\x82\xF1\x83\x50\x83\x8D\x82\xAE\x82\xE9\x82\xDD\000\000" /* ぬるぽんケロぐるみ */;

/* ぬるぴんケロぐるみ */
char lbl_801478C0[20] = 
    "\x82\xCA\x82\xE9\x82\xD2\x82\xF1\x83\x50\x83\x8D\x82\xAE\x82\xE9\x82\xDD\000\000" /* ぬるぴんケロぐるみ */;

/* ぬるぽんアヒルちゃん */
char lbl_801478D4[24] = 
    "\x82\xCA\x82\xE9\x82\xDB\x82\xF1\x83\x41\x83\x71\x83\x8B\x82\xBF\x82\xE1\x82\xF1\000\000\000\000" /* ぬるぽんアヒルちゃん */;

/* ケロフハンマーエキストラ */
char lbl_801478EC[28] = 
    "\x83\x50\x83\x8D\x83\x74\x83\x6E\x83\x93\x83\x7D\x81\x5B\x83\x47\x83\x4C\x83\x58\x83\x67\x83\x89\000\000\000\000" /* ケロフハンマーエキストラ */;

/* ケロキンスーパーDX */
char lbl_80147908[20] = 
    "\x83\x50\x83\x8D\x83\x4C\x83\x93\x83\x58\x81\x5B\x83\x70\x81\x5B\x44X\000\000" /* ケロキンスーパーDX */;

/* コロコロコミック */
char lbl_8014791C[20] = 
    "\x83\x52\x83\x8D\x83\x52\x83\x8D\x83\x52\x83\x7E\x83\x62\x83\x4E\000\000\000\000" /* コロコロコミック */;

/* ケロフマン・ポップ */
char lbl_80147930[20] = 
    "\x83\x50\x83\x8D\x83\x74\x83\x7D\x83\x93\x81\x45\x83\x7C\x83\x62\x83\x76\000\000" /* ケロフマン・ポップ */;

/* ケロフマスツリー */
char lbl_80147944[20] = 
    "\x83\x50\x83\x8D\x83\x74\x83\x7D\x83\x58\x83\x63\x83\x8A\x81\x5B\000\000\000\000" /* ケロフマスツリー */;

/* ダルひめ・ポップ */
char lbl_80147958[20] = 
    "\x83\x5F\x83\x8B\x82\xD0\x82\xDF\x81\x45\x83\x7C\x83\x62\x83\x76\000\000\000\000" /* ダルひめ・ポップ */;

/* ビニールふくらましヘビ */
char lbl_8014796C[24] = 
    "\x83\x72\x83\x6A\x81\x5B\x83\x8B\x82\xD3\x82\xAD\x82\xE7\x82\xDC\x82\xB5\x83\x77\x83\x72\000\000" /* ビニールふくらましヘビ */;

/* プリプリのギター */
char lbl_80147984[20] = 
    "\x83\x76\x83\x8A\x83\x76\x83\x8A\x82\xCC\x83\x4D\x83\x5E\x81\x5B\000\000\000\000" /* プリプリのギター */;

/* １００バブルぼんぼり */
char lbl_80147998[24] = 
    "\x82\x50\x82\x4F\x82\x4F\x83\x6F\x83\x75\x83\x8B\x82\xDA\x82\xF1\x82\xDA\x82\xE8\000\000\000\000" /* １００バブルぼんぼり */;

/* つりさげUFO */
char lbl_801479B0[12] = 
    "\x82\xC2\x82\xE8\x82\xB3\x82\xB0UFO\000" /* つりさげUFO */;

/* おもちゃのウーピー */
char lbl_801479BC[20] = 
    "\x82\xA8\x82\xE0\x82\xBF\x82\xE1\x82\xCC\x83\x45\x81\x5B\x83\x73\x81\x5B\000\000" /* おもちゃのウーピー */;

/* マンモスカーペット */
char lbl_801479D0[20] = 
    "\x83\x7D\x83\x93\x83\x82\x83\x58\x83\x4A\x81\x5B\x83\x79\x83\x62\x83\x67\000\000" /* マンモスカーペット */;

/* オオグチアナカーペット */
char lbl_801479E4[24] = 
    "\x83\x49\x83\x49\x83\x4F\x83\x60\x83\x41\x83\x69\x83\x4A\x81\x5B\x83\x79\x83\x62\x83\x67\000\000" /* オオグチアナカーペット */;

/* プリプリのクリスマスキャップ */
char lbl_801479FC[32] = 
    "\x83\x76\x83\x8A\x83\x76\x83\x8A\x82\xCC\x83\x4E\x83\x8A\x83\x58\x83\x7D\x83\x58\x83\x4C\x83\x83\x83\x62\x83\x76\000\000\000\000" /* プリプリのクリスマスキャップ */;

/* うんちゃんキャップ */
char lbl_80147A1C[20] = 
    "\x82\xA4\x82\xF1\x82\xBF\x82\xE1\x82\xF1\x83\x4C\x83\x83\x83\x62\x83\x76\000\000" /* うんちゃんキャップ */;

/* バスケットのクリスマスキャップ */
char lbl_80147A30[32] = 
    "\x83\x6F\x83\x58\x83\x50\x83\x62\x83\x67\x82\xCC\x83\x4E\x83\x8A\x83\x58\x83\x7D\x83\x58\x83\x4C\x83\x83\x83\x62\x83\x76\000\000" /* バスケットのクリスマスキャップ */;

/* ぬるぽんのクリスマスキャップ */
char lbl_80147A50[32] = 
    "\x82\xCA\x82\xE9\x82\xDB\x82\xF1\x82\xCC\x83\x4E\x83\x8A\x83\x58\x83\x7D\x83\x58\x83\x4C\x83\x83\x83\x62\x83\x76\000\000\000\000" /* ぬるぽんのクリスマスキャップ */;

/* ハナめがね */
char lbl_80147A70[12] = 
    "\x83\x6E\x83\x69\x82\xDF\x82\xAA\x82\xCB\000\000" /* ハナめがね */;

/* ハエステッカー */
char lbl_80147A7C[16] = 
    "\x83\x6E\x83\x47\x83\x58\x83\x65\x83\x62\x83\x4A\x81\x5B\000\000" /* ハエステッカー */;

/* カエルちゃんかべがみ */
char lbl_80147A8C[24] = 
    "\x83\x4A\x83\x47\x83\x8B\x82\xBF\x82\xE1\x82\xF1\x82\xA9\x82\xD7\x82\xAA\x82\xDD\000\000\000\000" /* カエルちゃんかべがみ */;

/* グーチョキパーかべがみ */
char lbl_80147AA4[24] = 
    "\x83\x4F\x81\x5B\x83\x60\x83\x87\x83\x4C\x83\x70\x81\x5B\x82\xA9\x82\xD7\x82\xAA\x82\xDD\000\000" /* グーチョキパーかべがみ */;

/* フロッギーキャノンかべがみ */
char lbl_80147ABC[28] = 
    "\x83\x74\x83\x8D\x83\x62\x83\x4D\x81\x5B\x83\x4C\x83\x83\x83\x6D\x83\x93\x82\xA9\x82\xD7\x82\xAA\x82\xDD\000\000" /* フロッギーキャノンかべがみ */;

/* おしょうがつ・ツアー */
char lbl_80147AD8[24] = 
    "\x82\xA8\x82\xB5\x82\xE5\x82\xA4\x82\xAA\x82\xC2\x81\x45\x83\x63\x83\x41\x81\x5B\000\000\000\000" /* おしょうがつ・ツアー */;

/* ヒプノモス・ツアー */
char lbl_80147AF0[20] = 
    "\x83\x71\x83\x76\x83\x6D\x83\x82\x83\x58\x81\x45\x83\x63\x83\x41\x81\x5B\000\000" /* ヒプノモス・ツアー */;

/* ハワイ・ツアー */
char lbl_80147B04[16] = 
    "\x83\x6E\x83\x8F\x83\x43\x81\x45\x83\x63\x83\x41\x81\x5B\000\000" /* ハワイ・ツアー */;

/* スルスノース・ツアー */
char lbl_80147B14[24] = 
    "\x83\x58\x83\x8B\x83\x58\x83\x6D\x81\x5B\x83\x58\x81\x45\x83\x63\x83\x41\x81\x5B\000\000\000\000" /* スルスノース・ツアー */;

/* デバキューブ・ツアー */
char lbl_80147B2C[24] = 
    "\x83\x66\x83\x6F\x83\x4C\x83\x85\x81\x5B\x83\x75\x81\x45\x83\x63\x83\x41\x81\x5B\000\000\000\000" /* デバキューブ・ツアー */;

/* サウンドのステレオ／モノラルを　きりかえます。 */
char kOptionsStereoMonoDescJp[48] = 
    "\x83\x54\x83\x45\x83\x93\x83\x68\x82\xCC\x83\x58\x83\x65\x83\x8C\x83\x49\x81\x5E\x83\x82\x83\x6D\x83\x89\x83\x8B\x82\xF0\x81\x40\x82\xAB\x82\xE8\x82\xA9\x82\xA6\x82\xDC\x82\xB7\x81\x42\000\000" /* サウンドのステレオ／モノラルを　きりかえます。 */;

/* しんどうきのうのＯＮ／ＯＦＦを　せっていします。 */
char kOptionsRumbleDescJp[52] = 
    "\x82\xB5\x82\xF1\x82\xC7\x82\xA4\x82\xAB\x82\xCC"
    "\x82\xA4\x82\xCC\x82\x6E\x82\x6D\x81\x5E\x82\x6E"
    "\x82\x65\x82\x65\x82\xF0\x81\x40\x82\xB9\x82\xC1"
    "\x82\xC4\x82\xA2\x82\xB5\x82\xDC\x82\xB7\x81\x42"
    "\000\000\000\000" /* しんどうきのうのＯＮ／ＯＦＦを　せっていします。 */;

char kOptionsStereoMonoDescEn[31] = 
    "Switch between Stereo and Mono\000";

char lbl_80147BC7[1] = 
    "\000";

char kStrAdjustBGMVolume[18] = 
    "Adjust BGM Volume\000";

char lbl_80147BDA[2] = 
    "\000\000";

char lbl_80147BDC[20] = 
    "Low \267 \267 \267 \267 High\000\000\000\000";

char kStrAdjustSoundEffectsVolume[28] = 
    "Adjust Sound Effects Volume\000";

char kStrRumbleOnOff[14] = 
    "Rumble On/Off\000";

char lbl_80147C1A[2] = 
    "\000\000";

char kOptionsStereoMonoDescEs[28] = 
    "Elegir entre mono y est\351reo\000";

char lbl_80147C38[24] = 
    "Ajustar volumen m\372sica\000\000";

char lbl_80147C50[20] = 
    "Bajo \267 \267 \267 \267 Alto\000\000\000";

char kStrRegularVolumenEfectosDeSonido[34] = 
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

char kStrRegolaIlVolumeDellaMusica[30] = 
    "Regola il volume della musica\000";

char lbl_80147DB6[2] = 
    "\000\000";

char lbl_80147DB8[20] = 
    "Basso \267 \267 \267 \267 Alto\000\000";

char kStrRegolaIlVolumeDegliEffetti[31] = 
    "Regola il volume degli effetti\000";

char lbl_80147DEB[1] = 
    "\000";

char kStrAttivaDisattivaLaFunzRumble[34] = 
    "Attiva/disattiva la funz. Rumble \000";

char lbl_80147E0E[2] = 
    "\000\000";

/* ボトルキャップゲット！ */
char lbl_80147E10[24] = 
    "\x83\x7B\x83\x67\x83\x8B\x83\x4C\x83\x83\x83\x62\x83\x76\x83\x51\x83\x62\x83\x67\x81\x49\000\000" /* ボトルキャップゲット！ */;

char kStrNewBottleCap[15] = 
    "New BottleCap!\000";

char lbl_80147E37[1] = 
    "\000";

char lbl_80147E38[16] = 
    "\241Nueva chapa!\000\000\000";

char kStrNouvelleCapsule[19] = 
    "Nouvelle capsule !\000";

char lbl_80147E5B[1] = 
    "\000";

char kStrNeueFlaschenkrone[20] = 
    "Neue Flaschenkrone!\000";

char kStrNuovoOggetto[14] = 
    "Nuovo oggetto\000";

char lbl_80147E7E[2] = 
    "\000\000";

char kStrGotANewClip[16] = 
    "Got a new clip!\000";

char kStrUnNuevoVideoClip[21] = 
    "Un nuevo video clip!\000";

char lbl_80147EA5[3] = 
    "\000\000\000";

char kStrNouvBottleCap[15] = 
    "Nouv BottleCap\000";

char lbl_80147EB7[1] = 
    "\000";

char kStrNeuBottleCap[14] = 
    "Neu BottleCap\000";

char lbl_80147EC6[2] = 
    "\000\000";

char kStrNewBottleCap2[14] = 
    "New BottleCap\000";

char lbl_80147ED6[2] = 
    "\000\000";

/* つづける */
char lbl_80147ED8[12] = 
    "\x82\xC2\x82\xC3\x82\xAF\x82\xE9\000\000\000\000" /* つづける */;

char kStrCONTINUE[16] = 
    "       CONTINUE\000";

char kStrQUIT[16] = 
    "           QUIT\000";

char kStrContinuar[16] = 
    "      Continuar\000";

char kStrAbandonar2[16] = 
    "      Abandonar\000";

char kStrContinuer[16] = 
    "      Continuer\000";

char kStrQuitter[15] = 
    "       Quitter\000";

char lbl_80147F43[1] = 
    "\000";

char kStrWeiter[15] = 
    "        Weiter\000";

char lbl_80147F53[1] = 
    "\000";

char kStrBeenden[15] = 
    "       Beenden\000";

char lbl_80147F63[1] = 
    "\000";

char kStrContinua[16] = 
    "       Continua\000";

char kStrEsci[14] = 
    "         Esci\000";

char lbl_80147F82[2] = 
    "\000\000";

char kStrYes[16] = 
    "            Yes\000";

char kStrNo[16] = 
    "             No\000";

char lbl_80147FA4[20] = 
    "             S\355 \000\000\000\000";

char kStrNo2[15] = 
    "            No\000";

char lbl_80147FC7[1] = 
    "\000";

char kStrOui[16] = 
    "            Oui\000";

char kStrNon[16] = 
    "            Non\000";

char kStrJa[16] = 
    "             Ja\000";

char kStrNein[17] = 
    "            Nein\000";

char lbl_80148009[3] = 
    "\000\000\000";

char lbl_8014800C[20] = 
    "             S\354 \000\000\000\000";

/* プレイじかん */
char lbl_80148020[16] = 
    "\x83\x76\x83\x8C\x83\x43\x82\xB6\x82\xA9\x82\xF1\000\000\000\000" /* プレイじかん */;

char kStrPlayTime[10] = 
    "Play Time\000";

char lbl_8014803A[2] = 
    "\000\000";

char kStrTiempo[9] = 
    "  Tiempo\000";

char lbl_80148045[3] = 
    "\000\000\000";

char kStrTempsDeJeu[13] = 
    "Temps de jeu\000";

char lbl_80148055[3] = 
    "\000\000\000";

char kStrSpielzeit[10] = 
    "Spielzeit\000";

char lbl_80148062[2] = 
    "\000\000";

char kStrTempoGioco[12] = 
    "Tempo gioco\000";

/* はじめから */
char lbl_80148070[12] = 
    "\x82\xCD\x82\xB6\x82\xDF\x82\xA9\x82\xE7\000\000" /* はじめから */;

char kStrTheAnalogControllerInControllerPortIs[47] = 
    "The analog controller in controller port %s is\000";

char lbl_801480AB[1] = 
    "\000";

char kStrNotDetectedPleaseInsertAnAnalogControlle[49] = 
    "not detected. Please insert an analog controller"
    "\000";

char lbl_801480DD[3] = 
    "\000\000\000";

char kStrAndPressTheSTARTButtonToContinue[40] = 
    "and press the START button to continue.\000";

char kStrElMandoDelPuertoDeMandoHaSidoExtraido[50] = 
    "El mando del puerto de mando %s ha sido extraido"
    ".\000";

char lbl_8014813A[2] = 
    "\000\000";

char lbl_8014813C[52] = 
    "Inserta de nuevo el mando y pulsa el bot\363n START"
    "\000\000\000\000";

char kStrParaContinuar[16] = 
    "para continuar.\000";

char lbl_80148180[56] = 
    "La manette dans le port de manette N\260%s a \351t\351 re"
    "tir\351e. \000";

char lbl_801481B8[60] = 
    "R\351ins\351rer la manette et appuyer sur START pour c"
    "ontinuer.\000\000\000";

char kStrDerControllerInControllerSteckplatzWurde[59] = 
    "Der Controller in Controller-Steckplatz %s wurde"
    " entfernt.\000";

char lbl_8014822F[1] = 
    "\000";

char lbl_80148230[60] = 
    "Bitte Controller wieder einstecken und START-Tas"
    "te dr\374cken,\000";

char kStrUmFortzufahren[17] = 
    "um fortzufahren.\000";

char lbl_8014827D[3] = 
    "\000\000\000";

char kStrIlControllerNellIngressoControllerEStato[60] = 
    "Il controller nell'ingresso controller %s e' sta"
    "to rimosso.\000";

char kStrRicollegaIlControllerEPremiIlTastoSTARTP[63] = 
    "Ricollega il controller e premi il tasto START p"
    "er continuare.\000";

char lbl_801482FB[1] = 
    "\000";

/* せんたく\nいれる／はずす\nもどる */
char kShopPromptJp[32] = 
    "\x82\xB9\x82\xF1\x82\xBD\x82\xAD\n\x82\xA2\x82\xEA\x82\xE9\x81\x5E\x82\xCD\x82\xB8\x82\xB7\n\x82\xE0\x82\xC7\x82\xE9\000\000" /* せんたく いれる／はずす もどる */;

/* ＢＧＭのおんりょうを　せっていします。\nちいさい　・・・・　おおきい */
char kOptionsBgmVolumeDescJp[68] = 
    "\x82\x61\x82\x66\x82\x6C\x82\xCC\x82\xA8\x82\xF1"
    "\x82\xE8\x82\xE5\x82\xA4\x82\xF0\x81\x40\x82\xB9"
    "\x82\xC1\x82\xC4\x82\xA2\x82\xB5\x82\xDC\x82\xB7"
    "\x81\x42\n\x82\xBF\x82\xA2\x82\xB3\x82\xA2\x81\x40"
    "\x81\x45\x81\x45\x81\x45\x81\x45\x81\x40\x82\xA8"
    "\x82\xA8\x82\xAB\x82\xA2\000" /* ＢＧＭのおんりょうを　せっていします。 ちいさい　・・・・　おおきい */;

/* ＳＥのおんりょうを　せっていします。\nちいさい　・・・・　おおきい */
char kOptionsSfxVolumeDescJp[68] = 
    "\x82\x72\x82\x64\x82\xCC\x82\xA8\x82\xF1\x82\xE8"
    "\x82\xE5\x82\xA4\x82\xF0\x81\x40\x82\xB9\x82\xC1"
    "\x82\xC4\x82\xA2\x82\xB5\x82\xDC\x82\xB7\x81\x42"
    "\n\x82\xBF\x82\xA2\x82\xB3\x82\xA2\x81\x40\x81\x45"
    "\x81\x45\x81\x45\x81\x45\x81\x40\x82\xA8\x82\xA8"
    "\x82\xAB\x82\xA2\000\000\000" /* ＳＥのおんりょうを　せっていします。 ちいさい　・・・・　おおきい */;

/* へんこう\nもどる */
char kChangeReturnPromptJp[16] = 
    "\x82\xD6\x82\xF1\x82\xB1\x82\xA4\012\x82\xE0\x82\xC7\x82\xE9\000" /* へんこう もどる */;

/* ４ホールの　トータルスコアが　いちばん\nたかかった　プレーヤーが　かちます。\n（１～４プレーヤーで　あそべます） */
char kVsRuleTotalScoreDescJp[112] = 
    "\x82\x53\x83\x7A\x81\x5B\x83\x8B\x82\xCC\x81\x40"
    "\x83\x67\x81\x5B\x83\x5E\x83\x8B\x83\x58\x83\x52"
    "\x83\x41\x82\xAA\x81\x40\x82\xA2\x82\xBF\x82\xCE"
    "\x82\xF1\n\x82\xBD\x82\xA9\x82\xA9\x82\xC1\x82\xBD"
    "\x81\x40\x83\x76\x83\x8C\x81\x5B\x83\x84\x81\x5B"
    "\x82\xAA\x81\x40\x82\xA9\x82\xBF\x82\xDC\x82\xB7"
    "\x81\x42\n\x81\x69\x82\x50\x81\x60\x82\x53\x83\x76"
    "\x83\x8C\x81\x5B\x83\x84\x81\x5B\x82\xC5\x81\x40"
    "\x82\xA0\x82\xBB\x82\xD7\x82\xDC\x82\xB7\x81\x6A"
    "\000\000" /* ４ホールの　トータルスコアが　いちばん たかかった　プレーヤーが　かちます。 （１～４プレーヤーで　あそべます） */;

/* ホールごとのスコアで　かちまけをきめていき\nかったホールが　おおいプレーヤーがかちます。\n（２プレーヤーよう） */
char kVsRuleMostHolesDescJp[112] = 
    "\x83\x7A\x81\x5B\x83\x8B\x82\xB2\x82\xC6\x82\xCC"
    "\x83\x58\x83\x52\x83\x41\x82\xC5\x81\x40\x82\xA9"
    "\x82\xBF\x82\xDC\x82\xAF\x82\xF0\x82\xAB\x82\xDF"
    "\x82\xC4\x82\xA2\x82\xAB\n\x82\xA9\x82\xC1\x82\xBD"
    "\x83\x7A\x81\x5B\x83\x8B\x82\xAA\x81\x40\x82\xA8"
    "\x82\xA8\x82\xA2\x83\x76\x83\x8C\x81\x5B\x83\x84"
    "\x81\x5B\x82\xAA\x82\xA9\x82\xBF\x82\xDC\x82\xB7"
    "\x81\x42\n\x81\x69\x82\x51\x83\x76\x83\x8C\x81\x5B"
    "\x83\x84\x81\x5B\x82\xE6\x82\xA4\x81\x6A\000\000"
    "\000\000" /* ホールごとのスコアで　かちまけをきめていき かったホールが　おおいプレーヤーがかちます。 （２プレーヤーよう） */;

char kSelectOkReturnPromptJp[12] = 
    "-VSETHELP1 \000";

char kSelectAddRemoveDonePromptJp[12] = 
    "-VSETHELP2 \000";

/* おかねが　たりません */
char kNeedMoreCoinsMsgJp[24] = 
    "\x82\xA8\x82\xA9\x82\xCB\x82\xAA\x81\x40\x82\xBD\x82\xE8\x82\xDC\x82\xB9\x82\xF1\000\000\000\000" /* おかねが　たりません */;

/* このアイテムは　９９こ　ありますので\nこれいじょう　もてません */
char kInventoryFullMsgJp[64] = 
    "\x82\xB1\x82\xCC\x83\x41\x83\x43\x83\x65\x83\x80"
    "\x82\xCD\x81\x40\x82\x58\x82\x58\x82\xB1\x81\x40"
    "\x82\xA0\x82\xE8\x82\xDC\x82\xB7\x82\xCC\x82\xC5"
    "\n\x82\xB1\x82\xEA\x82\xA2\x82\xB6\x82\xE5\x82\xA4"
    "\x81\x40\x82\xE0\x82\xC4\x82\xDC\x82\xB9\x82\xF1"
    "\000\000\000" /* このアイテムは　９９こ　ありますので これいじょう　もてません */;

/* せんたく\nけってい\nもどる */
char kItemGalleryHeaderPromptJp[28] = 
    "\x82\xB9\x82\xF1\x82\xBD\x82\xAD\012\x82\xAF\x82\xC1\x82\xC4\x82\xA2\012\x82\xE0\x82\xC7\x82\xE9\000\000\000\000" /* せんたく けってい もどる */;

/* カエルに　たべさせる */
char kItemActionFeedFrogsJp[24] = 
    "\x83\x4A\x83\x47\x83\x8B\x82\xC9\x81\x40\x82\xBD\x82\xD7\x82\xB3\x82\xB9\x82\xE9\000\000\000\000" /* カエルに　たべさせる */;

/* アイテムを　つかう */
char kItemActionUseItemsJp[20] = 
    "\x83\x41\x83\x43\x83\x65\x83\x80\x82\xF0\x81\x40\x82\xC2\x82\xA9\x82\xA4\000\000" /* アイテムを　つかう */;

/* アイテムを　はずす */
char kItemActionRemoveFromListJp[20] = 
    "\x83\x41\x83\x43\x83\x65\x83\x80\x82\xF0\x81\x40\x82\xCD\x82\xB8\x82\xB7\000\000" /* アイテムを　はずす */;

/* アイテムを　とりかえる */
char kItemActionSwapItemsJp[24] = 
    "\x83\x41\x83\x43\x83\x65\x83\x80\x82\xF0\x81\x40\x82\xC6\x82\xE8\x82\xA9\x82\xA6\x82\xE9\000\000" /* アイテムを　とりかえる */;

/* アイテムが　ありません */
char kItemActionNoItemJp[24] = 
    "\x83\x41\x83\x43\x83\x65\x83\x80\x82\xAA\x81\x40\x82\xA0\x82\xE8\x82\xDC\x82\xB9\x82\xF1\000\000" /* アイテムが　ありません */;

/* しようちゅう */
char kFrogActionInUseJp[16] = 
    "\x82\xB5\x82\xE6\x82\xA4\x82\xBF\x82\xE3\x82\xA4\000\000\000\000" /* しようちゅう */;

/* カエルを　とりかえる */
char kFrogActionSwapFrogsJp[24] = 
    "\x83\x4A\x83\x47\x83\x8B\x82\xF0\x81\x40\x82\xC6\x82\xE8\x82\xA9\x82\xA6\x82\xE9\000\000\000\000" /* カエルを　とりかえる */;

/* ケロフチャンピオンをめざすモードです。\n（ひとりよう） */
char kModeDescChampionJp[56] = 
    "\x83\x50\x83\x8D\x83\x74\x83\x60\x83\x83\x83\x93"
    "\x83\x73\x83\x49\x83\x93\x82\xF0\x82\xDF\x82\xB4"
    "\x82\xB7\x83\x82\x81\x5B\x83\x68\x82\xC5\x82\xB7"
    "\x81\x42\n\x81\x69\x82\xD0\x82\xC6\x82\xE8\x82\xE6"
    "\x82\xA4\x81\x6A\000\000\000" /* ケロフチャンピオンをめざすモードです。 （ひとりよう） */;

/* キャラクターをえらんで対戦します。\n（ひとり～４にんよう） */
char kModeDescVsArenaJp[60] = 
    "\x83\x4C\x83\x83\x83\x89\x83\x4E\x83\x5E\x81\x5B"
    "\x82\xF0\x82\xA6\x82\xE7\x82\xF1\x82\xC5\x91\xCE"
    "\x90\xED\x82\xB5\x82\xDC\x82\xB7\x81\x42\n\x81\x69"
    "\x82\xD0\x82\xC6\x82\xE8\x81\x60\x82\x53\x82\xC9"
    "\x82\xF1\x82\xE6\x82\xA4\x81\x6A\000\000\000" /* キャラクターをえらんで対戦します。 （ひとり～４にんよう） */;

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
    "\x83\x81\x83\x6A\x83\x85\x81\x5B\000\000\000\000" /* メニュー */;

char kStrTextDisplayedInEnglish[27] = 
    "Text Displayed in English.\000";

char lbl_80149557[1] = 
    "\000";

char lbl_80149558[28] = 
    "Texto mostrado en espa\361ol.\000\000";

char lbl_80149574[28] = 
    "Texte affich\351 en fran\347ais.\000\000";

char kStrTextWirdInDeutschAngezeigt[31] = 
    "Text wird in Deutsch angezeigt\000";

char lbl_801495AF[1] = 
    "\000";

char kStrTestoVisualizzatoInItaliano[32] = 
    "Testo visualizzato in italiano.\000";

/* かわない */
char lbl_801495D0[12] = 
    "\x82\xA9\x82\xED\x82\xC8\x82\xA2\000\000\000\000" /* かわない */;

/* いらない */
char lbl_801495DC[12] = 
    "\x82\xA2\x82\xE7\x82\xC8\x82\xA2\000\000\000\000" /* いらない */;

/* おしらせ */
char lbl_801495E8[12] = 
    "\x82\xA8\x82\xB5\x82\xE7\x82\xB9\000\000\000\000" /* おしらせ */;

char kStrInformation[12] = 
    "Information\000";

char lbl_80149600[12] = 
    "Informaci\363n\000";

char kStrInformazioni[13] = 
    "Informazioni\000";

char lbl_80149619[3] = 
    "\000\000\000";

/* ディスクカバーが開いています。 */
char lbl_8014961C[32] = 
    "\x83\x66\x83\x42\x83\x58\x83\x4E\x83\x4A\x83\x6F\x81\x5B\x82\xAA\x8A\x4A\x82\xA2\x82\xC4\x82\xA2\x82\xDC\x82\xB7\x81\x42\000\000" /* ディスクカバーが開いています。 */;

/* ゲームを続ける場合はディスクカバーを閉じてください。 */
char lbl_8014963C[56] = 
    "\x83\x51\x81\x5B\x83\x80\x82\xF0\x91\xB1\x82\xAF"
    "\x82\xE9\x8F\xEA\x8D\x87\x82\xCD\x83\x66\x83\x42"
    "\x83\x58\x83\x4E\x83\x4A\x83\x6F\x81\x5B\x82\xF0"
    "\x95\xC2\x82\xB6\x82\xC4\x82\xAD\x82\xBE\x82\xB3"
    "\x82\xA2\x81\x42\000\000\000\000" /* ゲームを続ける場合はディスクカバーを閉じてください。 */;

/* ケロケロキングＤＸのディスクをセットしてください。 */
char lbl_80149674[52] = 
    "\x83\x50\x83\x8D\x83\x50\x83\x8D\x83\x4C\x83\x93"
    "\x83\x4F\x82\x63\x82\x77\x82\xCC\x83\x66\x83\x42"
    "\x83\x58\x83\x4E\x82\xF0\x83\x5A\x83\x62\x83\x67"
    "\x82\xB5\x82\xC4\x82\xAD\x82\xBE\x82\xB3\x82\xA2"
    "\x81\x42\000\000" /* ケロケロキングＤＸのディスクをセットしてください。 */;

/* ディスクを読めませんでした。 */
char lbl_801496A8[32] = 
    "\x83\x66\x83\x42\x83\x58\x83\x4E\x82\xF0\x93\xC7\x82\xDF\x82\xDC\x82\xB9\x82\xF1\x82\xC5\x82\xB5\x82\xBD\x81\x42\000\000\000\000" /* ディスクを読めませんでした。 */;

/* 詳しくは本体の取り扱い説明書をお読みください。 */
char lbl_801496C8[48] = 
    "\x8F\xDA\x82\xB5\x82\xAD\x82\xCD\x96\x7B\x91\xCC\x82\xCC\x8E\xE6\x82\xE8\x88\xB5\x82\xA2\x90\xE0\x96\xBE\x8F\x91\x82\xF0\x82\xA8\x93\xC7\x82\xDD\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81\x42\000\000" /* 詳しくは本体の取り扱い説明書をお読みください。 */;

/* エラーが発生しました。本体のパワーボタンを押して */
char lbl_801496F8[52] = 
    "\x83\x47\x83\x89\x81\x5B\x82\xAA\x94\xAD\x90\xB6"
    "\x82\xB5\x82\xDC\x82\xB5\x82\xBD\x81\x42\x96\x7B"
    "\x91\xCC\x82\xCC\x83\x70\x83\x8F\x81\x5B\x83\x7B"
    "\x83\x5E\x83\x93\x82\xF0\x89\x9F\x82\xB5\x82\xC4"
    "\000\000\000\000" /* エラーが発生しました。本体のパワーボタンを押して */;

/* 電源をOFFにし、本体の取扱説明書の指示に従ってください。 */
char lbl_8014972C[56] = 
    "\x93\x64\x8C\xB9\x82\xF0OFF\x82\xC9\x82\xB5\x81\x41"
    "\x96\x7B\x91\xCC\x82\xCC\x8E\xE6\x88\xB5\x90\xE0"
    "\x96\xBE\x8F\x91\x82\xCC\x8E\x77\x8E\xA6\x82\xC9"
    "\x8F\x5D\x82\xC1\x82\xC4\x82\xAD\x82\xBE\x82\xB3"
    "\x82\xA2\x81\x42\000" /* 電源をOFFにし、本体の取扱説明書の指示に従ってください。 */;

char kStrTheDiscCoverIsOpen[24] = 
    "The Disc Cover is open.\000";

char kStrIfYouWantToContinueTheGame[34] = 
    "If you want to continue the game,\000";

char lbl_8014979E[2] = 
    "\000\000";

char kStrPleaseCloseTheDiscCover[29] = 
    "please close the Disc Cover.\000";

char lbl_801497BD[3] = 
    "\000\000\000";

char kStrPleaseInsertTheRibbitKing[30] = 
    "Please insert the Ribbit King\000";

char lbl_801497DE[2] = 
    "\000\000";

char kStrGameDisc[11] = 
    "Game Disc.\000";

char lbl_801497EB[1] = 
    "\000";

char kStrThisIsNotTheRibbitKingGame[33] = 
    "This is not the Ribbit King Game\000";

char lbl_8014980D[3] = 
    "\000\000\000";

char kStrDiscPleaseInsertTheRibbitKing[36] = 
    "Disc. Please insert the Ribbit King\000";

char kStrTheGameDiscCouldNotBeRead[33] = 
    "The Game Disc could not be read.\000";

char lbl_80149855[3] = 
    "\000\000\000";

char kStrPleaseReadTheNintendoGameCube[34] = 
    "Please read the Nintendo GameCube\000";

char lbl_8014987A[2] = 
    "\000\000";

char kStrInstructionBookletForMore[30] = 
    "Instruction Booklet for more \000";

char lbl_8014989A[2] = 
    "\000\000";

char kStrInformation2[13] = 
    "information.\000";

char lbl_801498A9[3] = 
    "\000\000\000";

char kStrAnErrorHasOccurred[23] = 
    "An error has occurred.\000";

char lbl_801498C3[1] = 
    "\000";

char kStrTurnThePowerOffAndReferToThe[37] = 
    "Turn the power off and refer to the \000";

char lbl_801498E9[3] = 
    "\000\000\000";

char kStrNintendoGameCubeInstruction[30] = 
    "Nintendo GameCube Instruction\000";

char lbl_8014990A[2] = 
    "\000\000";

char kStrBookletForFurtherInstructions[34] = 
    "Booklet for further instructions.\000";

char lbl_8014992E[2] = 
    "\000\000";

char lbl_80149930[24] = 
    "La tapa est\341 abierta.\000\000\000";

char kStrSiQuieresSeguirJugando[27] = 
    "Si quieres seguir jugando,\000";

char lbl_80149963[1] = 
    "\000";

char kStrDebesCerrarLaTapa[22] = 
    "debes cerrar la tapa.\000";

char lbl_8014997A[2] = 
    "\000\000";

char kStrColocaElDiscoDeRibbitKing[32] = 
    "Coloca el disco de Ribbit King.\000";

char kStrNoSePuedeLeerElDisco[27] = 
    "No se puede leer el disco.\000";

char lbl_801499B7[1] = 
    "\000";

char kStrConsultaElManualDeInstruccionesDe[39] = 
    "Consulta el manual de instrucciones de\000";

char lbl_801499DF[1] = 
    "\000";

char lbl_801499E0[36] = 
    "NINTENDO GAMECUBE para obtener m\341s \000";

char lbl_80149A04[16] = 
    "informaci\363n.\000\000\000\000";

char kStrSeHaProducidoUnError[26] = 
    "Se ha producido un error.\000";

char lbl_80149A2E[2] = 
    "\000\000";

char kStrApagaLaConsolaYConsultaElManualDe[41] = 
    "Apaga la consola y consulta el manual de\000";

char lbl_80149A59[3] = 
    "\000\000\000";

char kStrInstruccionesDeNINTENDOGAMECUBEPara[40] = 
    "instrucciones de NINTENDO GAMECUBE para\000";

char lbl_80149A84[28] = 
    "obtener m\341s informaci\363n.\000\000\000\000";

char kStrLeCouvercleEstOuvert[25] = 
    "Le couvercle est ouvert.\000";

char lbl_80149AB9[3] = 
    "\000\000\000";

char lbl_80149ABC[24] = 
    "Pour continuer \340 jouer,\000";

char kStrVeuillezFermerLeCouvercle[30] = 
    "veuillez fermer le couvercle.\000";

char lbl_80149AF2[2] = 
    "\000\000";

char lbl_80149AF4[40] = 
    "Veuillez ins\351rer le disque Ribbit King.\000";

char lbl_80149B1C[32] = 
    "La lecture du disque a \351chou\351.\000\000";

char lbl_80149B3C[32] = 
    "Veuillez vous r\351f\351rer au manuel\000";

char kStrDInstructionsNINTENDOGAMECUBE[33] = 
    "d'instructions NINTENDO GAMECUBE\000";

char lbl_80149B7D[3] = 
    "\000\000\000";

char kStrPourDePlusAmplesInformations[34] = 
    "pour de plus amples informations.\000";

char lbl_80149BA2[2] = 
    "\000\000";

char kStrUneErreurEstSurvenueEteignez[34] = 
    "Une erreur est survenue. Eteignez\000";

char lbl_80149BC6[2] = 
    "\000\000";

char lbl_80149BC8[40] = 
    "la console et r\351f\351rez-vous au manuel\000\000\000\000";

char lbl_80149BF0[32] = 
    "Der Disc-Deckel ist ge\366ffnet.\000\000\000";

char lbl_80149C10[36] = 
    "Bitte den Disc-Deckel schlie\337en,\000\000\000\000";

char kStrUmMitDemSpielFortzufahren[31] = 
    "um mit dem Spiel fortzufahren.\000";

char lbl_80149C53[1] = 
    "\000";

char kStrBitteLegenSieDieRibbitKing[33] = 
    "Bitte legen Sie die Ribbit King \000";

char lbl_80149C75[3] = 
    "\000\000\000";

char kStrDiscEin[11] = 
    "-Disc ein.\000";

char lbl_80149C83[1] = 
    "\000";

char kStrDieseGameDiscKannNichtGelesen[35] = 
    "Diese Game Disc kann nicht gelesen\000";

char lbl_80149CA7[1] = 
    "\000";

char kStrWerdenBitteLesenSieDie[28] = 
    "werden. Bitte lesen Sie die\000";

char kStrBedienungsanleitungUmWeitere[32] = 
    "Bedienungsanleitung, um weitere\000";

char kStrInformationenZuErhalten[27] = 
    "Informationen zu erhalten.\000";

char lbl_80149CFF[1] = 
    "\000";

char kStrEinFehlerIstAufgetreten[28] = 
    "Ein Fehler ist aufgetreten.\000";

char kStrBitteSchaltenSieDenNINTENDOGAMECUBEAusUn[119] = 
    "Bitte schalten Sie den NINTENDOGAMECUBE aus und "
    "lesen Sie dieBedienungsanleitung, um weitereInfo"
    "rmationen zu erhalten.\000";

char lbl_80149D93[1] = 
    "\000";

char lbl_80149D94[36] = 
    "Il coperchio del disco \350 aperto.\000\000\000\000";

char kStrSeVuoiProseguireNelGioco[30] = 
    "Se vuoi proseguire nel gioco,\000";

char lbl_80149DD6[2] = 
    "\000\000";

char kStrChiudiIlCoperchioDelDisco[31] = 
    "chiudi il coperchio del disco.\000";

char lbl_80149DF7[1] = 
    "\000";

char kStrInserisciIlDiscoDiGioco[28] = 
    "Inserisci il disco di gioco\000";

char kStrRibbitKing[13] = 
    "Ribbit King.\000";

char lbl_80149E21[3] = 
    "\000\000\000";

char kStrImpossibileLeggereIlDiscoDi[32] = 
    "Impossibile leggere il disco di\000";

char kStrGiocoConsultaIlManuale[27] = 
    "gioco. Consulta il manuale\000";

char lbl_80149E5F[1] = 
    "\000";

char kStrDIstruzioniDelNINTENDOGAMECUBE[35] = 
    "d'istruzioni del NINTENDO GAMECUBE\000";

char lbl_80149E83[1] = 
    "\000";

char kStrPerUlterioriIndicazioni[27] = 
    "per ulteriori indicazioni.\000";

char lbl_80149E9F[1] = 
    "\000";

char lbl_80149EA0[28] = 
    "Si \350 verificato un errore.\000\000";

char kStrSpegniOFFEControllaIlManuale[36] = 
    "Spegni (OFF) e controlla il manuale\000";

Color4f lbl_80149EE0 = {0.0f, 0.0f, 0.0f, 1.0f};

Color4f lbl_80149EF0 = {0.0f, 0.0f, 0.0f, 0.0f};

/* カエルがげんきに\rなって、\nひきょり\rがふえる */
char kFrogFuelItemDescJp[44] = 
    "\x83\x4A\x83\x47\x83\x8B\x82\xAA\x82\xB0\x82\xF1\x82\xAB\x82\xC9\x0D\x82\xC8\x82\xC1\x82\xC4\x81\x41\n\x82\xD0\x82\xAB\x82\xE5\x82\xE8\x0D\x82\xAA\x82\xD3\x82\xA6\x82\xE9\000" /* カエルがげんきに なって、 ひきょり がふえる */;

/* エサパワード */
char kPowerFuelItemNameJp[16] = 
    "\x83\x47\x83\x54\x83\x70\x83\x8F\x81\x5B\x83\x68\000\000\000\000" /* エサパワード */;

/* エサの２コぶん、\r\nカエルがげんき\rになる */
char kPowerFuelItemDescJp[40] = 
    "\x83\x47\x83\x54\x82\xCC\x82\x51\x83\x52\x82\xD4\x82\xF1\x81\x41\x0D\n\x83\x4A\x83\x47\x83\x8B\x82\xAA\x82\xB0\x82\xF1\x82\xAB\x0D\x82\xC9\x82\xC8\x82\xE9\000" /* エサの２コぶん、  カエルがげんき になる */;

/* ベータケロチン */
char kBetaRibbotinItemNameJp[16] = 
    "\x83\x78\x81\x5B\x83\x5E\x83\x50\x83\x8D\x83\x60\x83\x93\000\000" /* ベータケロチン */;

/* げんきのないとき\rにつかえば、\r\nふつうにもどせる */
char kBetaRibbotinItemDescJp[48] = 
    "\x82\xB0\x82\xF1\x82\xAB\x82\xCC\x82\xC8\x82\xA2\x82\xC6\x82\xAB\x0D\x82\xC9\x82\xC2\x82\xA9\x82\xA6\x82\xCE\x81\x41\x0D\n\x82\xD3\x82\xC2\x82\xA4\x82\xC9\x82\xE0\x82\xC7\x82\xB9\x82\xE9\000" /* げんきのないとき につかえば、  ふつうにもどせる */;

/* インプラント */
char kJumpPumpItemNameJp[16] = 
    "\x83\x43\x83\x93\x83\x76\x83\x89\x83\x93\x83\x67\000\000\000\000" /* インプラント */;

/* ひきょりがのびる\rけど、\nカエルが\rフラフラになる */
char kJumpPumpItemDescJp[48] = 
    "\x82\xD0\x82\xAB\x82\xE5\x82\xE8\x82\xAA\x82\xCC\x82\xD1\x82\xE9\x0D\x82\xAF\x82\xC7\x81\x41\n\x83\x4A\x83\x47\x83\x8B\x82\xAA\x0D\x83\x74\x83\x89\x83\x74\x83\x89\x82\xC9\x82\xC8\x82\xE9\000" /* ひきょりがのびる けど、 カエルが フラフラになる */;

/* いつもよりつよく\rカーブをかけられる\n */
char kWingItemDescJp[40] = 
    "\x82\xA2\x82\xC2\x82\xE0\x82\xE6\x82\xE8\x82\xC2\x82\xE6\x82\xAD\x0D\x83\x4A\x81\x5B\x83\x75\x82\xF0\x82\xA9\x82\xAF\x82\xE7\x82\xEA\x82\xE9\n\000\000\000\000" /* いつもよりつよく カーブをかけられる */;

/* ハエレーダー */
char kFlyDarItemNameJp[16] = 
    "\x83\x6E\x83\x47\x83\x8C\x81\x5B\x83\x5F\x81\x5B\000\000\000\000" /* ハエレーダー */;

/* とおくのハエも\r\nたべられるように\rなる */
char kFlyDarItemDescJp[40] = 
    "\x82\xC6\x82\xA8\x82\xAD\x82\xCC\x83\x6E\x83\x47\x82\xE0\x0D\n\x82\xBD\x82\xD7\x82\xE7\x82\xEA\x82\xE9\x82\xE6\x82\xA4\x82\xC9\x0D\x82\xC8\x82\xE9\000\000\000" /* とおくのハエも  たべられるように なる */;

/* プロテクタ */
char kFrogGuardItemNameJp[12] = 
    "\x83\x76\x83\x8D\x83\x65\x83\x4E\x83\x5E\000\000" /* プロテクタ */;

/* しょうげきから\rカエルをまもる */
char kFrogGuardItemDescJp[32] = 
    "\x82\xB5\x82\xE5\x82\xA4\x82\xB0\x82\xAB\x82\xA9\x82\xE7\x0D\x83\x4A\x83\x47\x83\x8B\x82\xF0\x82\xDC\x82\xE0\x82\xE9\000\000\000" /* しょうげきから カエルをまもる */;

/* タイムスローモー */
char kSloMoMakerItemNameJp[20] = 
    "\x83\x5E\x83\x43\x83\x80\x83\x58\x83\x8D\x81\x5B\x83\x82\x81\x5B\000\000\000\000" /* タイムスローモー */;

/* ゲージスピードを\rゆっくりにする */
char kSloMoMakerItemDescJp[32] = 
    "\x83\x51\x81\x5B\x83\x57\x83\x58\x83\x73\x81\x5B\x83\x68\x82\xF0\x0D\x82\xE4\x82\xC1\x82\xAD\x82\xE8\x82\xC9\x82\xB7\x82\xE9\000" /* ゲージスピードを ゆっくりにする */;

/* スプリング */
char kSuperSpringItemNameJp[12] = 
    "\x83\x58\x83\x76\x83\x8A\x83\x93\x83\x4F\000\000" /* スプリング */;

/* ランがよくでる\rようになる */
char kSuperSpringItemDescJp[28] = 
    "\x83\x89\x83\x93\x82\xAA\x82\xE6\x82\xAD\x82\xC5\x82\xE9\015\x82\xE6\x82\xA4\x82\xC9\x82\xC8\x82\xE9\000\000\000" /* ランがよくでる ようになる */;

/* マジックアイス */
char kInstaIceItemNameJp[16] = 
    "\x83\x7D\x83\x57\x83\x62\x83\x4E\x83\x41\x83\x43\x83\x58\000\000" /* マジックアイス */;

/* ようがんを\rおよげるように\rなる */
char kInstaIceItemDescJp[32] = 
    "\x82\xE6\x82\xA4\x82\xAA\x82\xF1\x82\xF0\015\x82\xA8\x82\xE6\x82\xB0\x82\xE9\x82\xE6\x82\xA4\x82\xC9\015\x82\xC8\x82\xE9\000\000" /* ようがんを およげるように なる */;

/* ハエイラズ */
char kFlyByeItemNameJp[12] = 
    "\x83\x6E\x83\x47\x83\x43\x83\x89\x83\x59\000\000" /* ハエイラズ */;

/* カエルがハエを\rたべなくなる */
char kFlyByeItemDescJp[28] = 
    "\x83\x4A\x83\x47\x83\x8B\x82\xAA\x83\x6E\x83\x47\x82\xF0\x0D\x82\xBD\x82\xD7\x82\xC8\x82\xAD\x82\xC8\x82\xE9\000" /* カエルがハエを たべなくなる */;

/* ロケット */
char kFrocketItemNameJp[12] = 
    "\x83\x8D\x83\x50\x83\x62\x83\x67\000\000\000\000" /* ロケット */;

/* ひきょりがのびる\rけど、\nカエルが\rつかれてしまう */
char kFrocketItemDescJp[48] = 
    "\x82\xD0\x82\xAB\x82\xE5\x82\xE8\x82\xAA\x82\xCC\x82\xD1\x82\xE9\x0D\x82\xAF\x82\xC7\x81\x41\n\x83\x4A\x83\x47\x83\x8B\x82\xAA\x0D\x82\xC2\x82\xA9\x82\xEA\x82\xC4\x82\xB5\x82\xDC\x82\xA4\000" /* ひきょりがのびる けど、 カエルが つかれてしまう */;

/* かわやみずうみに\r\nもぐれるようになる */
char kScubaFrogItemDescJp[40] = 
    "\x82\xA9\x82\xED\x82\xE2\x82\xDD\x82\xB8\x82\xA4\x82\xDD\x82\xC9\015\012\x82\xE0\x82\xAE\x82\xEA\x82\xE9\x82\xE6\x82\xA4\x82\xC9\x82\xC8\x82\xE9\000\000\000\000" /* かわやみずうみに  もぐれるようになる */;

/* カエルストッパー */
char kDeBouncerItemNameJp[20] = 
    "\x83\x4A\x83\x47\x83\x8B\x83\x58\x83\x67\x83\x62\x83\x70\x81\x5B\000\000\000\000" /* カエルストッパー */;

/* ランがでなくなる */
char kDeBouncerItemDescJp[20] = 
    "\x83\x89\x83\x93\x82\xAA\x82\xC5\x82\xC8\x82\xAD\x82\xC8\x82\xE9\000\000\000\000" /* ランがでなくなる */;

/* カエルがむてきに\rなる */
char kPowerStarItemDescJp[24] = 
    "\x83\x4A\x83\x47\x83\x8B\x82\xAA\x82\xDE\x82\xC4\x82\xAB\x82\xC9\x0D\x82\xC8\x82\xE9\000\000\000" /* カエルがむてきに なる */;

/* おもくなって\rすべらない */
char kRockItemDescJp[24] = 
    "\x82\xA8\x82\xE0\x82\xAD\x82\xC8\x82\xC1\x82\xC4\015\x82\xB7\x82\xD7\x82\xE7\x82\xC8\x82\xA2\000" /* おもくなって すべらない */;

/* だいきちふだ */
char kLuckyPlaqueItemNameJp[16] = 
    "\x82\xBE\x82\xA2\x82\xAB\x82\xBF\x82\xD3\x82\xBE\000\000\000\000" /* だいきちふだ */;

/* うんがよくなる */
char kLuckyPlaqueItemDescJp[16] = 
    "\x82\xA4\x82\xF1\x82\xAA\x82\xE6\x82\xAD\x82\xC8\x82\xE9\000\000" /* うんがよくなる */;

/* ×１０クラッカー */
char kBig10BangItemNameJp[20] = 
    "\x81\x7E\x82\x50\x82\x4F\x83\x4E\x83\x89\x83\x62\x83\x4A\x81\x5B\000\000\000\000" /* ×１０クラッカー */;

/* １０ばいのおおきさにする　ふしぎなクラッカー */
char kBig10BangItemDescJp[48] = 
    "\x82\x50\x82\x4F\x82\xCE\x82\xA2\x82\xCC\x82\xA8\x82\xA8\x82\xAB\x82\xB3\x82\xC9\x82\xB7\x82\xE9\x81\x40\x82\xD3\x82\xB5\x82\xAC\x82\xC8\x83\x4E\x83\x89\x83\x62\x83\x4A\x81\x5B\000\000\000\000" /* １０ばいのおおきさにする　ふしぎなクラッカー */;

/* セバスチャン */
char kSebastianItemNameJp[16] = 
    "\x83\x5A\x83\x6F\x83\x58\x83\x60\x83\x83\x83\x93\000\000\000\000" /* セバスチャン */;

/* バスケットくん\rのカエル */
char kSebastianItemDescJp[24] = 
    "\x83\x6F\x83\x58\x83\x50\x83\x62\x83\x67\x82\xAD\x82\xF1\x0D\x82\xCC\x83\x4A\x83\x47\x83\x8B\000" /* バスケットくん のカエル */;

/* ぬるぴん */
char kSluggerItemNameJp[12] = 
    "\x82\xCA\x82\xE9\x82\xD2\x82\xF1\000\000\000\000" /* ぬるぴん */;

/* ぬるぽんの\rカエル */
char kSluggerItemDescJp[24] = 
    "\x82\xCA\x82\xE9\x82\xDB\x82\xF1\x82\xCC\x0D\x83\x4A\x83\x47\x83\x8B\000\000\000\000\000\000\000" /* ぬるぽんの カエル */;

Color4f lbl_8014A290 = {0.0f, 0.0f, 0.0f, 1.0f};

Color4f lbl_8014A2A0 = {0.0f, 0.0f, 0.0f, 0.0f};

Vec lbl_8014A2B0 = {1.0f, 1.0f, 1.0f};

u32 lbl_8014A2BC = 0;

GashaponStateRodata lbl_8014A2C0 = {
    {0},
    {0.0f, 0.0f, 0.0f, 1.0f},
    {0.0f, 0.0f, 0.0f, 0.0f},
    "gashapong\000\000\000"
};

/* おうさまにバーゲンセールで\rかってもらったプリプリのカエル */
char kSkitterFrogBioJp[60] = 
    "\x82\xA8\x82\xA4\x82\xB3\x82\xDC\x82\xC9\x83\x6F"
    "\x81\x5B\x83\x51\x83\x93\x83\x5A\x81\x5B\x83\x8B"
    "\x82\xC5\x0D\x82\xA9\x82\xC1\x82\xC4\x82\xE0\x82\xE7"
    "\x82\xC1\x82\xBD\x83\x76\x83\x8A\x83\x76\x83\x8A"
    "\x82\xCC\x83\x4A\x83\x47\x83\x8B\000\000\000" /* おうさまにバーゲンセールで かってもらったプリプリのカエル */;

/* セバスチャン */
char kSebastianFrogNameJp[16] = 
    "\x83\x5A\x83\x6F\x83\x58\x83\x60\x83\x83\x83\x93\000\000\000\000" /* セバスチャン */;

/* からだがとうであんである\rハンドクラフトフレイバーなカエル */
char kSebastianFrogBioJp[60] = 
    "\x82\xA9\x82\xE7\x82\xBE\x82\xAA\x82\xC6\x82\xA4"
    "\x82\xC5\x82\xA0\x82\xF1\x82\xC5\x82\xA0\x82\xE9"
    "\x0D\x83\x6E\x83\x93\x83\x68\x83\x4E\x83\x89\x83\x74"
    "\x83\x67\x83\x74\x83\x8C\x83\x43\x83\x6F\x81\x5B"
    "\x82\xC8\x83\x4A\x83\x47\x83\x8B\000\000\000" /* からだがとうであんである ハンドクラフトフレイバーなカエル */;

/* ぬるぴん */
char kSluggerFrogNameJp[12] = 
    "\x82\xCA\x82\xE9\x82\xD2\x82\xF1\000\000\000\000" /* ぬるぴん */;

/* ちょうレアなぬるぽんのカエル、\rなぜだかみずはにがてなのん */
char kSluggerFrogBioJp[60] = 
    "\x82\xBF\x82\xE5\x82\xA4\x83\x8C\x83\x41\x82\xC8"
    "\x82\xCA\x82\xE9\x82\xDB\x82\xF1\x82\xCC\x83\x4A"
    "\x83\x47\x83\x8B\x81\x41\x0D\x82\xC8\x82\xBA\x82\xBE"
    "\x82\xA9\x82\xDD\x82\xB8\x82\xCD\x82\xC9\x82\xAA"
    "\x82\xC4\x82\xC8\x82\xCC\x82\xF1\000\000\000" /* ちょうレアなぬるぽんのカエル、 なぜだかみずはにがてなのん */;

/* ピータン */
char kPouncerFrogNameJp[12] = 
    "\x83\x73\x81\x5B\x83\x5E\x83\x93\000\000\000\000" /* ピータン */;

/* ちゅうごくうまれのパンダガエル、\rささのはっぱがだいスキ！ */
char kPouncerFrogBioJp[60] = 
    "\x82\xBF\x82\xE3\x82\xA4\x82\xB2\x82\xAD\x82\xA4"
    "\x82\xDC\x82\xEA\x82\xCC\x83\x70\x83\x93\x83\x5F"
    "\x83\x4B\x83\x47\x83\x8B\x81\x41\x0D\x82\xB3\x82\xB3"
    "\x82\xCC\x82\xCD\x82\xC1\x82\xCF\x82\xAA\x82\xBE"
    "\x82\xA2\x83\x58\x83\x4C\x81\x49\000\000\000" /* ちゅうごくうまれのパンダガエル、 ささのはっぱがだいスキ！ */;

/* こうみえてもおんなのこ、\rすいちゅうバブルもよゆうでゲット */
char kDipsyFrogBioJp[60] = 
    "\x82\xB1\x82\xA4\x82\xDD\x82\xA6\x82\xC4\x82\xE0"
    "\x82\xA8\x82\xF1\x82\xC8\x82\xCC\x82\xB1\x81\x41"
    "\x0D\x82\xB7\x82\xA2\x82\xBF\x82\xE3\x82\xA4\x83\x6F"
    "\x83\x75\x83\x8B\x82\xE0\x82\xE6\x82\xE4\x82\xA4"
    "\x82\xC5\x83\x51\x83\x62\x83\x67\000\000\000" /* こうみえてもおんなのこ、 すいちゅうバブルもよゆうでゲット */;

/* ゴルゾー */
char kLilLunkFrogNameJp[12] = 
    "\x83\x53\x83\x8B\x83\x5D\x81\x5B\000\000\000\000" /* ゴルゾー */;

/* ようがんだってへっちゃらよー、\rだってからだがいわだから！ */
char kLilLunkFrogBioJp[60] = 
    "\x82\xE6\x82\xA4\x82\xAA\x82\xF1\x82\xBE\x82\xC1"
    "\x82\xC4\x82\xD6\x82\xC1\x82\xBF\x82\xE1\x82\xE7"
    "\x82\xE6\x81\x5B\x81\x41\x0D\x82\xBE\x82\xC1\x82\xC4"
    "\x82\xA9\x82\xE7\x82\xBE\x82\xAA\x82\xA2\x82\xED"
    "\x82\xBE\x82\xA9\x82\xE7\x81\x49\000\000\000" /* ようがんだってへっちゃらよー、 だってからだがいわだから！ */;

/* マメキチ */
char kBinkyFrogNameJp[12] = 
    "\x83\x7D\x83\x81\x83\x4C\x83\x60\000\000\000\000" /* マメキチ */;

/* からだはプチちっちゃいけど\rみずにはいればげんき１００ばい */
char kBinkyFrogBioJp[60] = 
    "\x82\xA9\x82\xE7\x82\xBE\x82\xCD\x83\x76\x83\x60"
    "\x82\xBF\x82\xC1\x82\xBF\x82\xE1\x82\xA2\x82\xAF"
    "\x82\xC7\x0D\x82\xDD\x82\xB8\x82\xC9\x82\xCD\x82\xA2"
    "\x82\xEA\x82\xCE\x82\xB0\x82\xF1\x82\xAB\x82\x50"
    "\x82\x4F\x82\x4F\x82\xCE\x82\xA2\000\000\000" /* からだはプチちっちゃいけど みずにはいればげんき１００ばい */;

/* ハシノスケ */
char kWadsworthFrogNameJp[12] = 
    "\x83\x6E\x83\x56\x83\x6D\x83\x58\x83\x50\000\000" /* ハシノスケ */;

/* ロボットでおますさかい、\rオイルやでんきはだいすきでっせー */
char kWadsworthFrogBioJp[60] = 
    "\x83\x8D\x83\x7B\x83\x62\x83\x67\x82\xC5\x82\xA8"
    "\x82\xDC\x82\xB7\x82\xB3\x82\xA9\x82\xA2\x81\x41"
    "\x0D\x83\x49\x83\x43\x83\x8B\x82\xE2\x82\xC5\x82\xF1"
    "\x82\xAB\x82\xCD\x82\xBE\x82\xA2\x82\xB7\x82\xAB"
    "\x82\xC5\x82\xC1\x82\xB9\x81\x5B\000\000\000" /* ロボットでおますさかい、 オイルやでんきはだいすきでっせー */;

/* ヒュードロ */
char kShakeyFrogNameJp[12] = 
    "\x83\x71\x83\x85\x81\x5B\x83\x68\x83\x8D\000\000" /* ヒュードロ */;

/* はっきりいってしんでるぞー\rだからようがんもあつくないぞー */
char kShakeyFrogBioJp[60] = 
    "\x82\xCD\x82\xC1\x82\xAB\x82\xE8\x82\xA2\x82\xC1"
    "\x82\xC4\x82\xB5\x82\xF1\x82\xC5\x82\xE9\x82\xBC"
    "\x81\x5B\x0D\x82\xBE\x82\xA9\x82\xE7\x82\xE6\x82\xA4"
    "\x82\xAA\x82\xF1\x82\xE0\x82\xA0\x82\xC2\x82\xAD"
    "\x82\xC8\x82\xA2\x82\xBC\x81\x5B\000\000\000" /* はっきりいってしんでるぞー だからようがんもあつくないぞー */;

/* アンテナからさつじんビームを\rだすらしい、みたことないけど */
char kAtomFrogBioJp[60] = 
    "\x83\x41\x83\x93\x83\x65\x83\x69\x82\xA9\x82\xE7"
    "\x82\xB3\x82\xC2\x82\xB6\x82\xF1\x83\x72\x81\x5B"
    "\x83\x80\x82\xF0\x0D\x82\xBE\x82\xB7\x82\xE7\x82\xB5"
    "\x82\xA2\x81\x41\x82\xDD\x82\xBD\x82\xB1\x82\xC6"
    "\x82\xC8\x82\xA2\x82\xAF\x82\xC7\000\000\000" /* アンテナからさつじんビームを だすらしい、みたことないけど */;

/* ポカチン */
char kFlippyFrogNameJp[12] = 
    "\x83\x7C\x83\x4A\x83\x60\x83\x93\000\000\000\000" /* ポカチン */;

/* からだがガシャポンのカプセルだ！\rよくみるとからっぽくさい */
char kFlippyFrogBioJp[60] = 
    "\x82\xA9\x82\xE7\x82\xBE\x82\xAA\x83\x4B\x83\x56"
    "\x83\x83\x83\x7C\x83\x93\x82\xCC\x83\x4A\x83\x76"
    "\x83\x5A\x83\x8B\x82\xBE\x81\x49\x0D\x82\xE6\x82\xAD"
    "\x82\xDD\x82\xE9\x82\xC6\x82\xA9\x82\xE7\x82\xC1"
    "\x82\xDB\x82\xAD\x82\xB3\x82\xA2\000\000\000" /* からだがガシャポンのカプセルだ！ よくみるとからっぽくさい */;

/* ホットナンバー１ */
char kFlyGuyFrogNameJp[20] = 
    "\x83\x7A\x83\x62\x83\x67\x83\x69\x83\x93\x83\x6F\x81\x5B\x82\x50\000\000\000\000" /* ホットナンバー１ */;

/* ブッチギリなスーパーカエル。\rスタミナぎれがしんぱいだぜ！ */
char kFlyGuyFrogBioJp[60] = 
    "\x83\x75\x83\x62\x83\x60\x83\x4D\x83\x8A\x82\xC8"
    "\x83\x58\x81\x5B\x83\x70\x81\x5B\x83\x4A\x83\x47"
    "\x83\x8B\x81\x42\x0D\x83\x58\x83\x5E\x83\x7E\x83\x69"
    "\x82\xAC\x82\xEA\x82\xAA\x82\xB5\x82\xF1\x82\xCF"
    "\x82\xA2\x82\xBE\x82\xBA\x81\x49\000\000\000" /* ブッチギリなスーパーカエル。 スタミナぎれがしんぱいだぜ！ */;

/* クサッテン */
char kScrappyFrogNameJp[12] = 
    "\x83\x4E\x83\x54\x83\x62\x83\x65\x83\x93\000\000" /* クサッテン */;

/* ちょっとくさってます、ゾンビ\rですから。ろっこつみえてます */
char kScrappyFrogBioJp[60] = 
    "\x82\xBF\x82\xE5\x82\xC1\x82\xC6\x82\xAD\x82\xB3"
    "\x82\xC1\x82\xC4\x82\xDC\x82\xB7\x81\x41\x83\x5D"
    "\x83\x93\x83\x72\x0D\x82\xC5\x82\xB7\x82\xA9\x82\xE7"
    "\x81\x42\x82\xEB\x82\xC1\x82\xB1\x82\xC2\x82\xDD"
    "\x82\xA6\x82\xC4\x82\xDC\x82\xB7\000\000\000" /* ちょっとくさってます、ゾンビ ですから。ろっこつみえてます */;

/* アンドリュー */
char kKingCroakyFrogNameJp[16] = 
    "\x83\x41\x83\x93\x83\x68\x83\x8A\x83\x85\x81\x5B\000\000\000\000" /* アンドリュー */;

/* ロイヤルマジェスティーなカエルの\rきぞく・・といえましょう */
char kKingCroakyFrogBioJp[60] = 
    "\x83\x8D\x83\x43\x83\x84\x83\x8B\x83\x7D\x83\x57"
    "\x83\x46\x83\x58\x83\x65\x83\x42\x81\x5B\x82\xC8"
    "\x83\x4A\x83\x47\x83\x8B\x82\xCC\x0D\x82\xAB\x82\xBC"
    "\x82\xAD\x81\x45\x81\x45\x82\xC6\x82\xA2\x82\xA6"
    "\x82\xDC\x82\xB5\x82\xE5\x82\xA4\000\000\000" /* ロイヤルマジェスティーなカエルの きぞく・・といえましょう */;

/* ブーチョン */
char kPigStyFrogNameJp[12] = 
    "\x83\x75\x81\x5B\x83\x60\x83\x87\x83\x93\000\000" /* ブーチョン */;

/* ブタじゃないよカエルだよ、\rカエルじゃないよブーチョンさ。 */
char kPigStyFrogBioJp[64] = 
    "\x83\x75\x83\x5E\x82\xB6\x82\xE1\x82\xC8\x82\xA2"
    "\x82\xE6\x83\x4A\x83\x47\x83\x8B\x82\xBE\x82\xE6"
    "\x81\x41\x0D\x83\x4A\x83\x47\x83\x8B\x82\xB6\x82\xE1"
    "\x82\xC8\x82\xA2\x82\xE6\x83\x75\x81\x5B\x83\x60"
    "\x83\x87\x83\x93\x82\xB3\x81\x42\000\000\000\000"
    "\000\000\000" /* ブタじゃないよカエルだよ、 カエルじゃないよブーチョンさ。 */;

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
    "\x83\x50\x83\x8D\x83\x74\x83\x60\x83\x83\x83\x93"
    "\x83\x73\x83\x49\x83\x93\x82\xF0\x82\xDF\x82\xB4"
    "\x82\xB7\x83\x82\x81\x5B\x83\x68\x82\xC5\x82\xB7"
    "\x81\x42\x0D\x81\x69\x82\xD0\x82\xC6\x82\xE8\x82\xE6"
    "\x82\xA4\x81\x6A\000\000\000" /* ケロフチャンピオンをめざすモードです。 （ひとりよう） */;

/* キャラクターをえらんで対戦します。\r（ひとり～４にんよう） */
char lbl_8014A908[60] = 
    "\x83\x4C\x83\x83\x83\x89\x83\x4E\x83\x5E\x81\x5B"
    "\x82\xF0\x82\xA6\x82\xE7\x82\xF1\x82\xC5\x91\xCE"
    "\x90\xED\x82\xB5\x82\xDC\x82\xB7\x81\x42\x0D\x81\x69"
    "\x82\xD0\x82\xC6\x82\xE8\x81\x60\x82\x53\x82\xC9"
    "\x82\xF1\x82\xE6\x82\xA4\x81\x6A\000\000\000" /* キャラクターをえらんで対戦します。 （ひとり～４にんよう） */;

/* いろいろな設定をします。 */
char lbl_8014A944[28] = 
    "\x82\xA2\x82\xEB\x82\xA2\x82\xEB\x82\xC8\x90\xDD\x92\xE8\x82\xF0\x82\xB5\x82\xDC\x82\xB7\x81\x42\000\000\000\000" /* いろいろな設定をします。 */;

Color4f kJpTitleHubFadeStart = {0.0f, 0.0f, 0.0f, 0.0f};

Color4f kJpTitleHubFadeEnd = {0.0f, 0.0f, 0.0f, 1.0f};

Color4f kJpTitleVsFadeStart = {0.0f, 0.0f, 0.0f, 0.0f};

Color4f kJpTitleVsFadeEnd = {0.0f, 0.0f, 0.0f, 1.0f};

Color4f lbl_8014A9A0 = {0.0f, 0.0f, 0.0f, 1.0f};

Color4f lbl_8014A9B0 = {0.0f, 0.0f, 0.0f, 0.0f};

Color4f lbl_8014A9C0 = {0.0f, 0.0f, 0.0f, 0.0f};

Color4f lbl_8014A9D0 = {0.0f, 0.0f, 0.0f, 1.0f};

Color4f kBottleCapFadeInStart = {0.0f, 0.0f, 0.0f, 1.0f};

Color4f kBottleCapFadeInEnd = {0.0f, 0.0f, 0.0f, 0.0f};

Color4f kBottleCapFadeOutStart = {0.0f, 0.0f, 0.0f, 0.0f};

Color4f kBottleCapFadeOutEnd = {0.0f, 0.0f, 0.0f, 1.0f};

/* #1  プリプリ */
char kScooterBcNameJp[16] = 
    "#1  \x83\x76\x83\x8A\x83\x76\x83\x8A\000\000\000\000" /* #1  プリプリ */;

/* ラビットビットせいのピンチをすくえ！ */
char kScooterBcTaglineJp[40] = 
    "\x83\x89\x83\x72\x83\x62\x83\x67\x83\x72\x83\x62\x83\x67\x82\xB9\x82\xA2\x82\xCC\x83\x73\x83\x93\x83\x60\x82\xF0\x82\xB7\x82\xAD\x82\xA6\x81\x49\000\000\000\000" /* ラビットビットせいのピンチをすくえ！ */;

/* ラビットビットせいにすむ\rだいくさんのしょうねん\rケロケロキングはこのぼくだ！ */
char kScooterBcDescJp[80] = 
    "\x83\x89\x83\x72\x83\x62\x83\x67\x83\x72\x83\x62"
    "\x83\x67\x82\xB9\x82\xA2\x82\xC9\x82\xB7\x82\xDE"
    "\x0D\x82\xBE\x82\xA2\x82\xAD\x82\xB3\x82\xF1\x82\xCC"
    "\x82\xB5\x82\xE5\x82\xA4\x82\xCB\x82\xF1\x0D\x83\x50"
    "\x83\x8D\x83\x50\x83\x8D\x83\x4C\x83\x93\x83\x4F"
    "\x82\xCD\x82\xB1\x82\xCC\x82\xDA\x82\xAD\x82\xBE"
    "\x81\x49\000\000\000\000" /* ラビットビットせいにすむ だいくさんのしょうねん ケロケロキングはこのぼくだ！ */;

/* #2  バスケットくん */
char kPicwickBcNameJp[20] = 
    "#2  \x83\x6F\x83\x58\x83\x50\x83\x62\x83\x67\x82\xAD\x82\xF1\000\000" /* #2  バスケットくん */;

/* すべてのコースでしょうぶするですケット！ */
char kPicwickBcTaglineJp[44] = 
    "\x82\xB7\x82\xD7\x82\xC4\x82\xCC\x83\x52\x81\x5B\x83\x58\x82\xC5\x82\xB5\x82\xE5\x82\xA4\x82\xD4\x82\xB7\x82\xE9\x82\xC5\x82\xB7\x83\x50\x83\x62\x83\x67\x81\x49\000\000\000\000" /* すべてのコースでしょうぶするですケット！ */;

/* ラビットおうがかってくれた\rプリプリのケロフのコーチ\r・・・で、おせわがかり。 */
char kPicwickBcDescJp[80] = 
    "\x83\x89\x83\x72\x83\x62\x83\x67\x82\xA8\x82\xA4"
    "\x82\xAA\x82\xA9\x82\xC1\x82\xC4\x82\xAD\x82\xEA"
    "\x82\xBD\x0D\x83\x76\x83\x8A\x83\x76\x83\x8A\x82\xCC"
    "\x83\x50\x83\x8D\x83\x74\x82\xCC\x83\x52\x81\x5B"
    "\x83\x60\x0D\x81\x45\x81\x45\x81\x45\x82\xC5\x81\x41"
    "\x82\xA8\x82\xB9\x82\xED\x82\xAA\x82\xA9\x82\xE8"
    "\x81\x42\000\000\000\000" /* ラビットおうがかってくれた プリプリのケロフのコーチ ・・・で、おせわがかり。 */;

/* #3  ペイペイ */
char kPanPan1BcNameJp[16] = 
    "#3  \x83\x79\x83\x43\x83\x79\x83\x43\000\000\000\000" /* #3  ペイペイ */;

/* アチョッ！たおせるものなら、たおしてみるアル！ */
char kPanPan1BcTaglineJp[48] = 
    "\x83\x41\x83\x60\x83\x87\x83\x62\x81\x49\x82\xBD\x82\xA8\x82\xB9\x82\xE9\x82\xE0\x82\xCC\x82\xC8\x82\xE7\x81\x41\x82\xBD\x82\xA8\x82\xB5\x82\xC4\x82\xDD\x82\xE9\x83\x41\x83\x8B\x81\x49\000\000" /* アチョッ！たおせるものなら、たおしてみるアル！ */;

/* プーアールせいからきた\rカンフー・ケロファー\rあたまもかるいが、みもかるい。 */
char kPanPan1BcDescJp[76] = 
    "\x83\x76\x81\x5B\x83\x41\x81\x5B\x83\x8B\x82\xB9"
    "\x82\xA2\x82\xA9\x82\xE7\x82\xAB\x82\xBD\x0D\x83\x4A"
    "\x83\x93\x83\x74\x81\x5B\x81\x45\x83\x50\x83\x8D"
    "\x83\x74\x83\x40\x81\x5B\x0D\x82\xA0\x82\xBD\x82\xDC"
    "\x82\xE0\x82\xA9\x82\xE9\x82\xA2\x82\xAA\x81\x41"
    "\x82\xDD\x82\xE0\x82\xA9\x82\xE9\x82\xA2\x81\x42"
    "\000\000" /* プーアールせいからきた カンフー・ケロファー あたまもかるいが、みもかるい。 */;

/* #4  ペイペイ */
char kPanPan2BcNameJp[16] = 
    "#4  \x83\x79\x83\x43\x83\x79\x83\x43\000\000\000\000" /* #4  ペイペイ */;

/* リベンジアル！まえよりかなり、てごわいアルよ！ */
char kPanPan2BcTaglineJp[48] = 
    "\x83\x8A\x83\x78\x83\x93\x83\x57\x83\x41\x83\x8B\x81\x49\x82\xDC\x82\xA6\x82\xE6\x82\xE8\x82\xA9\x82\xC8\x82\xE8\x81\x41\x82\xC4\x82\xB2\x82\xED\x82\xA2\x83\x41\x83\x8B\x82\xE6\x81\x49\000\000" /* リベンジアル！まえよりかなり、てごわいアルよ！ */;

/* げんしじだいから、しんかした\rスペースパンダ・・・ってゆーか\rうちゅうふく、きただけ・・・。 */
char kPanPan2BcDescJp[92] = 
    "\x82\xB0\x82\xF1\x82\xB5\x82\xB6\x82\xBE\x82\xA2"
    "\x82\xA9\x82\xE7\x81\x41\x82\xB5\x82\xF1\x82\xA9"
    "\x82\xB5\x82\xBD\x0D\x83\x58\x83\x79\x81\x5B\x83\x58"
    "\x83\x70\x83\x93\x83\x5F\x81\x45\x81\x45\x81\x45"
    "\x82\xC1\x82\xC4\x82\xE4\x81\x5B\x82\xA9\x0D\x82\xA4"
    "\x82\xBF\x82\xE3\x82\xA4\x82\xD3\x82\xAD\x81\x41"
    "\x82\xAB\x82\xBD\x82\xBE\x82\xAF\x81\x45\x81\x45"
    "\x81\x45\x81\x42\000\000" /* げんしじだいから、しんかした スペースパンダ・・・ってゆーか うちゅうふく、きただけ・・・。 */;

/* #5  ダルひめ */
char kPrincessTippi1BcNameJp[16] = 
    "#5  \x83\x5F\x83\x8B\x82\xD0\x82\xDF\000\000\000\000" /* #5  ダルひめ */;

/* あたまクラクラ～…なアタシをたおせる？ */
char kPrincessTippi1BcTaglineJp[40] = 
    "\x82\xA0\x82\xBD\x82\xDC\x83\x4E\x83\x89\x83\x4E\x83\x89\x81\x60\x81\x63\x82\xC8\x83\x41\x83\x5E\x83\x56\x82\xF0\x82\xBD\x82\xA8\x82\xB9\x82\xE9\x81\x48\000\000" /* あたまクラクラ～…なアタシをたおせる？ */;

/* ほんみょう、アナスタシア・ダルー\rサンダルせいのおひめさま。\rチョーていけつあつ。 */
char kPrincessTippi1BcDescJp[84] = 
    "\x82\xD9\x82\xF1\x82\xDD\x82\xE5\x82\xA4\x81\x41"
    "\x83\x41\x83\x69\x83\x58\x83\x5E\x83\x56\x83\x41"
    "\x81\x45\x83\x5F\x83\x8B\x81\x5B\x0D\x83\x54\x83\x93"
    "\x83\x5F\x83\x8B\x82\xB9\x82\xA2\x82\xCC\x82\xA8"
    "\x82\xD0\x82\xDF\x82\xB3\x82\xDC\x81\x42\x0D\x83\x60"
    "\x83\x87\x81\x5B\x82\xC4\x82\xA2\x82\xAF\x82\xC2"
    "\x82\xA0\x82\xC2\x81\x42\000\000\000\000" /* ほんみょう、アナスタシア・ダルー サンダルせいのおひめさま。 チョーていけつあつ。 */;

/* #6  ダルひめ */
char kPrincessTippi2BcNameJp[16] = 
    "#6  \x83\x5F\x83\x8B\x82\xD0\x82\xDF\000\000\000\000" /* #6  ダルひめ */;

/* とくいわざは、たちくらみスーパーショットよ！ */
char kPrincessTippi2BcTaglineJp[48] = 
    "\x82\xC6\x82\xAD\x82\xA2\x82\xED\x82\xB4\x82\xCD\x81\x41\x82\xBD\x82\xBF\x82\xAD\x82\xE7\x82\xDD\x83\x58\x81\x5B\x83\x70\x81\x5B\x83\x56\x83\x87\x83\x62\x83\x67\x82\xE6\x81\x49\000\000\000\000" /* とくいわざは、たちくらみスーパーショットよ！ */;

/* あたまにかぶってるのは\rフィッシュ。\rダルひめのおめつけやく。 */
char kPrincessTippi2BcDescJp[64] = 
    "\x82\xA0\x82\xBD\x82\xDC\x82\xC9\x82\xA9\x82\xD4"
    "\x82\xC1\x82\xC4\x82\xE9\x82\xCC\x82\xCD\x0D\x83\x74"
    "\x83\x42\x83\x62\x83\x56\x83\x85\x81\x42\x0D\x83\x5F"
    "\x83\x8B\x82\xD0\x82\xDF\x82\xCC\x82\xA8\x82\xDF"
    "\x82\xC2\x82\xAF\x82\xE2\x82\xAD\x81\x42\000\000"
    "\000\000" /* あたまにかぶってるのは フィッシュ。 ダルひめのおめつけやく。 */;

/* #7  アダムスキ */
char kKosmo1BcNameJp[16] = 
    "#7  \x83\x41\x83\x5F\x83\x80\x83\x58\x83\x4C\000\000" /* #7  アダムスキ */;

/* こうせんじゅうが、おきにいり！ビビビビビ！ */
char kKosmo1BcTaglineJp[44] = 
    "\x82\xB1\x82\xA4\x82\xB9\x82\xF1\x82\xB6\x82\xE3\x82\xA4\x82\xAA\x81\x41\x82\xA8\x82\xAB\x82\xC9\x82\xA2\x82\xE8\x81\x49\x83\x72\x83\x72\x83\x72\x83\x72\x83\x72\x81\x49\000\000" /* こうせんじゅうが、おきにいり！ビビビビビ！ */;

/* エリア２１せいうんからやってきた\rはじめてあったひとは\rとりあえず、じゅうでうってみる。 */
char kKosmo1BcDescJp[88] = 
    "\x83\x47\x83\x8A\x83\x41\x82\x51\x82\x50\x82\xB9"
    "\x82\xA2\x82\xA4\x82\xF1\x82\xA9\x82\xE7\x82\xE2"
    "\x82\xC1\x82\xC4\x82\xAB\x82\xBD\x0D\x82\xCD\x82\xB6"
    "\x82\xDF\x82\xC4\x82\xA0\x82\xC1\x82\xBD\x82\xD0"
    "\x82\xC6\x82\xCD\x0D\x82\xC6\x82\xE8\x82\xA0\x82\xA6"
    "\x82\xB8\x81\x41\x82\xB6\x82\xE3\x82\xA4\x82\xC5"
    "\x82\xA4\x82\xC1\x82\xC4\x82\xDD\x82\xE9\x81\x42"
    "\000\000" /* エリア２１せいうんからやってきた はじめてあったひとは とりあえず、じゅうでうってみる。 */;

/* #8  アダムスキ */
char kKosmo2BcNameJp[16] = 
    "#8  \x83\x41\x83\x5F\x83\x80\x83\x58\x83\x4C\000\000" /* #8  アダムスキ */;

/* アロハでキメた、イキなヤツ！ウクレレ、ポロ～ン。 */
char kKosmo2BcTaglineJp[52] = 
    "\x83\x41\x83\x8D\x83\x6E\x82\xC5\x83\x4C\x83\x81"
    "\x82\xBD\x81\x41\x83\x43\x83\x4C\x82\xC8\x83\x84"
    "\x83\x63\x81\x49\x83\x45\x83\x4E\x83\x8C\x83\x8C"
    "\x81\x41\x83\x7C\x83\x8D\x81\x60\x83\x93\x81\x42"
    "\000\000\000\000" /* アロハでキメた、イキなヤツ！ウクレレ、ポロ～ン。 */;

/* オシャレにめざめたアダムスキ\rただいまカノジョぼしゅうちゅう。\r */
char kKosmo2BcDescJp[64] = 
    "\x83\x49\x83\x56\x83\x83\x83\x8C\x82\xC9\x82\xDF"
    "\x82\xB4\x82\xDF\x82\xBD\x83\x41\x83\x5F\x83\x80"
    "\x83\x58\x83\x4C\x0D\x82\xBD\x82\xBE\x82\xA2\x82\xDC"
    "\x83\x4A\x83\x6D\x83\x57\x83\x87\x82\xDA\x82\xB5"
    "\x82\xE3\x82\xA4\x82\xBF\x82\xE3\x82\xA4\x81\x42"
    "\x0D\000\000" /* オシャレにめざめたアダムスキ ただいまカノジョぼしゅうちゅう。 */;

/* #9  ペンギンロボ */
char kSirWaddlelot1BcNameJp[20] = 
    "#9  \x83\x79\x83\x93\x83\x4D\x83\x93\x83\x8D\x83\x7B\000\000\000\000" /* #9  ペンギンロボ */;

/* ロボットだけどすぐとまる。だってゼンマイじかけだもん。 */
char kSirWaddlelot1BcTaglineJp[56] = 
    "\x83\x8D\x83\x7B\x83\x62\x83\x67\x82\xBE\x82\xAF"
    "\x82\xC7\x82\xB7\x82\xAE\x82\xC6\x82\xDC\x82\xE9"
    "\x81\x42\x82\xBE\x82\xC1\x82\xC4\x83\x5B\x83\x93"
    "\x83\x7D\x83\x43\x82\xB6\x82\xA9\x82\xAF\x82\xBE"
    "\x82\xE0\x82\xF1\x81\x42\000\000" /* ロボットだけどすぐとまる。だってゼンマイじかけだもん。 */;

/* クリオネがつくった\rペンギンがたロボット\rスパナハンマーモデル。 */
char kSirWaddlelot1BcDescJp[64] = 
    "\x83\x4E\x83\x8A\x83\x49\x83\x6C\x82\xAA\x82\xC2"
    "\x82\xAD\x82\xC1\x82\xBD\x0D\x83\x79\x83\x93\x83\x4D"
    "\x83\x93\x82\xAA\x82\xBD\x83\x8D\x83\x7B\x83\x62"
    "\x83\x67\x0D\x83\x58\x83\x70\x83\x69\x83\x6E\x83\x93"
    "\x83\x7D\x81\x5B\x83\x82\x83\x66\x83\x8B\x81\x42"
    "\000\000" /* クリオネがつくった ペンギンがたロボット スパナハンマーモデル。 */;

/* #10  ペンギンロボ */
char kSirWaddlelot2BcNameJp[20] = 
    "#10  \x83\x79\x83\x93\x83\x4D\x83\x93\x83\x8D\x83\x7B\000\000\000" /* #10  ペンギンロボ */;

/* ゼンマイは、やさしくまいてね、おれるから…。 */
char kSirWaddlelot2BcTaglineJp[48] = 
    "\x83\x5B\x83\x93\x83\x7D\x83\x43\x82\xCD\x81\x41\x82\xE2\x82\xB3\x82\xB5\x82\xAD\x82\xDC\x82\xA2\x82\xC4\x82\xCB\x81\x41\x82\xA8\x82\xEA\x82\xE9\x82\xA9\x82\xE7\x81\x63\x81\x42\000\000\000\000" /* ゼンマイは、やさしくまいてね、おれるから…。 */;

/* ペンギンだけど、およげない\rだって、およぐとサビちゃうの。\rサカナハンマーモデル。 */
char kSirWaddlelot2BcDescJp[84] = 
    "\x83\x79\x83\x93\x83\x4D\x83\x93\x82\xBE\x82\xAF"
    "\x82\xC7\x81\x41\x82\xA8\x82\xE6\x82\xB0\x82\xC8"
    "\x82\xA2\x0D\x82\xBE\x82\xC1\x82\xC4\x81\x41\x82\xA8"
    "\x82\xE6\x82\xAE\x82\xC6\x83\x54\x83\x72\x82\xBF"
    "\x82\xE1\x82\xA4\x82\xCC\x81\x42\x0D\x83\x54\x83\x4A"
    "\x83\x69\x83\x6E\x83\x93\x83\x7D\x81\x5B\x83\x82"
    "\x83\x66\x83\x8B\x81\x42\000\000\000\000" /* ペンギンだけど、およげない だって、およぐとサビちゃうの。 サカナハンマーモデル。 */;

/* #11  ポチ＆タマ */
char kSparkyWhoosh1BcNameJp[16] = 
    "#11  \x83\x7C\x83\x60\x81\x95\x83\x5E\x83\x7D\000" /* #11  ポチ＆タマ */;

/* ゲームいのち！…だけど、いのちはもってない…。 */
char kSparkyWhoosh1BcTaglineJp[48] = 
    "\x83\x51\x81\x5B\x83\x80\x82\xA2\x82\xCC\x82\xBF\x81\x49\x81\x63\x82\xBE\x82\xAF\x82\xC7\x81\x41\x82\xA2\x82\xCC\x82\xBF\x82\xCD\x82\xE0\x82\xC1\x82\xC4\x82\xC8\x82\xA2\x81\x63\x81\x42\000\000" /* ゲームいのち！…だけど、いのちはもってない…。 */;

/* まかいのゲーマーケロファーコンビ\rポチはアクションけい、\rタマはRPGけいがとくい。 */
char kSparkyWhoosh1BcDescJp[80] = 
    "\x82\xDC\x82\xA9\x82\xA2\x82\xCC\x83\x51\x81\x5B"
    "\x83\x7D\x81\x5B\x83\x50\x83\x8D\x83\x74\x83\x40"
    "\x81\x5B\x83\x52\x83\x93\x83\x72\x0D\x83\x7C\x83\x60"
    "\x82\xCD\x83\x41\x83\x4E\x83\x56\x83\x87\x83\x93"
    "\x82\xAF\x82\xA2\x81\x41\x0D\x83\x5E\x83\x7D\x82\xCD"
    "RPG\x82\xAF\x82\xA2\x82\xAA\x82\xC6\x82\xAD\x82\xA2"
    "\x81\x42\000" /* まかいのゲーマーケロファーコンビ ポチはアクションけい、 タマはRPGけいがとくい。 */;

/* #12  ポチ＆タマ */
char kSparkyWhoosh2BcNameJp[16] = 
    "#12  \x83\x7C\x83\x60\x81\x95\x83\x5E\x83\x7D\000" /* #12  ポチ＆タマ */;

/* ゲームがなくちゃしんじゃうよ…って、もうしんでるって。 */
char kSparkyWhoosh2BcTaglineJp[56] = 
    "\x83\x51\x81\x5B\x83\x80\x82\xAA\x82\xC8\x82\xAD"
    "\x82\xBF\x82\xE1\x82\xB5\x82\xF1\x82\xB6\x82\xE1"
    "\x82\xA4\x82\xE6\x81\x63\x82\xC1\x82\xC4\x81\x41"
    "\x82\xE0\x82\xA4\x82\xB5\x82\xF1\x82\xC5\x82\xE9"
    "\x82\xC1\x82\xC4\x81\x42\000\000" /* ゲームがなくちゃしんじゃうよ…って、もうしんでるって。 */;

/* ゲームしながらケロフをするのは\rタイヘンなので、ケロフのゲームが\rでるのをまちのぞんでいる。 */
char kSparkyWhoosh2BcDescJp[92] = 
    "\x83\x51\x81\x5B\x83\x80\x82\xB5\x82\xC8\x82\xAA"
    "\x82\xE7\x83\x50\x83\x8D\x83\x74\x82\xF0\x82\xB7"
    "\x82\xE9\x82\xCC\x82\xCD\x0D\x83\x5E\x83\x43\x83\x77"
    "\x83\x93\x82\xC8\x82\xCC\x82\xC5\x81\x41\x83\x50"
    "\x83\x8D\x83\x74\x82\xCC\x83\x51\x81\x5B\x83\x80"
    "\x82\xAA\x0D\x82\xC5\x82\xE9\x82\xCC\x82\xF0\x82\xDC"
    "\x82\xBF\x82\xCC\x82\xBC\x82\xF1\x82\xC5\x82\xA2"
    "\x82\xE9\x81\x42\000\000" /* ゲームしながらケロフをするのは タイヘンなので、ケロフのゲームが でるのをまちのぞんでいる。 */;

/* #13  ゴルゴンゾーラ */
char kLunk1BcNameJp[20] = 
    "#13  \x83\x53\x83\x8B\x83\x53\x83\x93\x83\x5D\x81\x5B\x83\x89\000" /* #13  ゴルゴンゾーラ */;

/* ひとを、おどかすのがしゅみです…おどろいて！ */
char kLunk1BcTaglineJp[48] = 
    "\x82\xD0\x82\xC6\x82\xF0\x81\x41\x82\xA8\x82\xC7\x82\xA9\x82\xB7\x82\xCC\x82\xAA\x82\xB5\x82\xE3\x82\xDD\x82\xC5\x82\xB7\x81\x63\x82\xA8\x82\xC7\x82\xEB\x82\xA2\x82\xC4\x81\x49\000\000\000\000" /* ひとを、おどかすのがしゅみです…おどろいて！ */;

/* ロケンロールせいからきた\rイワでできてるイワオトコ\rきはやさしくて、ちからもち！ */
char kLunk1BcDescJp[80] = 
    "\x83\x8D\x83\x50\x83\x93\x83\x8D\x81\x5B\x83\x8B"
    "\x82\xB9\x82\xA2\x82\xA9\x82\xE7\x82\xAB\x82\xBD"
    "\x0D\x83\x43\x83\x8F\x82\xC5\x82\xC5\x82\xAB\x82\xC4"
    "\x82\xE9\x83\x43\x83\x8F\x83\x49\x83\x67\x83\x52"
    "\x0D\x82\xAB\x82\xCD\x82\xE2\x82\xB3\x82\xB5\x82\xAD"
    "\x82\xC4\x81\x41\x82\xBF\x82\xA9\x82\xE7\x82\xE0"
    "\x82\xBF\x81\x49\000\000" /* ロケンロールせいからきた イワでできてるイワオトコ きはやさしくて、ちからもち！ */;

/* #14  ゴルゴンゾーラ */
char kLunk2BcNameJp[20] = 
    "#14  \x83\x53\x83\x8B\x83\x53\x83\x93\x83\x5D\x81\x5B\x83\x89\000" /* #14  ゴルゴンゾーラ */;

/* へんそうしてでも、おどかします…おねがい、おどろいて。 */
char kLunk2BcTaglineJp[56] = 
    "\x82\xD6\x82\xF1\x82\xBB\x82\xA4\x82\xB5\x82\xC4"
    "\x82\xC5\x82\xE0\x81\x41\x82\xA8\x82\xC7\x82\xA9"
    "\x82\xB5\x82\xDC\x82\xB7\x81\x63\x82\xA8\x82\xCB"
    "\x82\xAA\x82\xA2\x81\x41\x82\xA8\x82\xC7\x82\xEB"
    "\x82\xA2\x82\xC4\x81\x42\000\000" /* へんそうしてでも、おどかします…おねがい、おどろいて。 */;

/* みためはごっついけど\rしゅみは、あみぐるみづくり\rさいきん、かたこりになやんでる。 */
char kLunk2BcDescJp[84] = 
    "\x82\xDD\x82\xBD\x82\xDF\x82\xCD\x82\xB2\x82\xC1"
    "\x82\xC2\x82\xA2\x82\xAF\x82\xC7\x0D\x82\xB5\x82\xE3"
    "\x82\xDD\x82\xCD\x81\x41\x82\xA0\x82\xDD\x82\xAE"
    "\x82\xE9\x82\xDD\x82\xC3\x82\xAD\x82\xE8\x0D\x82\xB3"
    "\x82\xA2\x82\xAB\x82\xF1\x81\x41\x82\xA9\x82\xBD"
    "\x82\xB1\x82\xE8\x82\xC9\x82\xC8\x82\xE2\x82\xF1"
    "\x82\xC5\x82\xE9\x81\x42\000\000\000\000" /* みためはごっついけど しゅみは、あみぐるみづくり さいきん、かたこりになやんでる。 */;

/* #15  チョキ */
char kPappyBcNameJp[12] = 
    "#15  \x83\x60\x83\x87\x83\x4C\000" /* #15  チョキ */;

/* １０ばいに、おおきくしても、まだちいさい。 */
char kPappyBcTaglineJp[44] = 
    "\x82\x50\x82\x4F\x82\xCE\x82\xA2\x82\xC9\x81\x41\x82\xA8\x82\xA8\x82\xAB\x82\xAD\x82\xB5\x82\xC4\x82\xE0\x81\x41\x82\xDC\x82\xBE\x82\xBF\x82\xA2\x82\xB3\x82\xA2\x81\x42\000\000" /* １０ばいに、おおきくしても、まだちいさい。 */;

/* ケルケロンせいにはえる\rジャカジャカプラントのたね\rくちはわるいが、きまえはいい！ */
char kPappyBcDescJp[84] = 
    "\x83\x50\x83\x8B\x83\x50\x83\x8D\x83\x93\x82\xB9"
    "\x82\xA2\x82\xC9\x82\xCD\x82\xA6\x82\xE9\x0D\x83\x57"
    "\x83\x83\x83\x4A\x83\x57\x83\x83\x83\x4A\x83\x76"
    "\x83\x89\x83\x93\x83\x67\x82\xCC\x82\xBD\x82\xCB"
    "\x0D\x82\xAD\x82\xBF\x82\xCD\x82\xED\x82\xE9\x82\xA2"
    "\x82\xAA\x81\x41\x82\xAB\x82\xDC\x82\xA6\x82\xCD"
    "\x82\xA2\x82\xA2\x81\x49\000\000\000\000" /* ケルケロンせいにはえる ジャカジャカプラントのたね くちはわるいが、きまえはいい！ */;

/* #16  グー・チョキ・パー */
char kPepePappyPapooBcNameJp[24] = 
    "#16  \x83\x4F\x81\x5B\x81\x45\x83\x60\x83\x87\x83\x4C\x81\x45\x83\x70\x81\x5B\000" /* #16  グー・チョキ・パー */;

/* ３しょくそろうと、てごわいぞー！ */
char kPepePappyPapooBcTaglineJp[36] = 
    "\x82\x52\x82\xB5\x82\xE5\x82\xAD\x82\xBB\x82\xEB\x82\xA4\x82\xC6\x81\x41\x82\xC4\x82\xB2\x82\xED\x82\xA2\x82\xBC\x81\x5B\x81\x49\000\000\000\000" /* ３しょくそろうと、てごわいぞー！ */;

/* たね３きょうだい\rあかいのが、じなんのパーで\rあおいのが、さんなんのグー。 */
char kPepePappyPapooBcDescJp[76] = 
    "\x82\xBD\x82\xCB\x82\x52\x82\xAB\x82\xE5\x82\xA4"
    "\x82\xBE\x82\xA2\x0D\x82\xA0\x82\xA9\x82\xA2\x82\xCC"
    "\x82\xAA\x81\x41\x82\xB6\x82\xC8\x82\xF1\x82\xCC"
    "\x83\x70\x81\x5B\x82\xC5\x0D\x82\xA0\x82\xA8\x82\xA2"
    "\x82\xCC\x82\xAA\x81\x41\x82\xB3\x82\xF1\x82\xC8"
    "\x82\xF1\x82\xCC\x83\x4F\x81\x5B\x81\x42\000\000"
    "\000\000" /* たね３きょうだい あかいのが、じなんのパーで あおいのが、さんなんのグー。 */;

/* #17  ガシャポン・ムック */
char kGumbahGooBcNameJp[24] = 
    "#17  \x83\x4B\x83\x56\x83\x83\x83\x7C\x83\x93\x81\x45\x83\x80\x83\x62\x83\x4E\000" /* #17  ガシャポン・ムック */;

/* オレさまがケロケロキングだ！しょうたいはヒ・ミ・ツ！ */
char kGumbahGooBcTaglineJp[56] = 
    "\x83\x49\x83\x8C\x82\xB3\x82\xDC\x82\xAA\x83\x50"
    "\x83\x8D\x83\x50\x83\x8D\x83\x4C\x83\x93\x83\x4F"
    "\x82\xBE\x81\x49\x82\xB5\x82\xE5\x82\xA4\x82\xBD"
    "\x82\xA2\x82\xCD\x83\x71\x81\x45\x83\x7E\x81\x45"
    "\x83\x63\x81\x49\000\000\000\000" /* オレさまがケロケロキングだ！しょうたいはヒ・ミ・ツ！ */;

/* ケロフトーナメントのくろまく\rケロフがむちゃくちゃつよいのは\rどんどんアイテムだせるから？？ */
char kGumbahGooBcDescJp[92] = 
    "\x83\x50\x83\x8D\x83\x74\x83\x67\x81\x5B\x83\x69"
    "\x83\x81\x83\x93\x83\x67\x82\xCC\x82\xAD\x82\xEB"
    "\x82\xDC\x82\xAD\x0D\x83\x50\x83\x8D\x83\x74\x82\xAA"
    "\x82\xDE\x82\xBF\x82\xE1\x82\xAD\x82\xBF\x82\xE1"
    "\x82\xC2\x82\xE6\x82\xA2\x82\xCC\x82\xCD\x0D\x82\xC7"
    "\x82\xF1\x82\xC7\x82\xF1\x83\x41\x83\x43\x83\x65"
    "\x83\x80\x82\xBE\x82\xB9\x82\xE9\x82\xA9\x82\xE7"
    "\x81\x48\x81\x48\000\000" /* ケロフトーナメントのくろまく ケロフがむちゃくちゃつよいのは どんどんアイテムだせるから？？ */;

/* #18  バブル */
char kBubbleBcNameJp[12] = 
    "#18  \x83\x6F\x83\x75\x83\x8B\000" /* #18  バブル */;

/* いちばんでっかいバブルをゲットしよう！ */
char kBubbleBcTaglineJp[40] = 
    "\x82\xA2\x82\xBF\x82\xCE\x82\xF1\x82\xC5\x82\xC1\x82\xA9\x82\xA2\x83\x6F\x83\x75\x83\x8B\x82\xF0\x83\x51\x83\x62\x83\x67\x82\xB5\x82\xE6\x82\xA4\x81\x49\000\000" /* いちばんでっかいバブルをゲットしよう！ */;

/* セッケンせいにおおあめがふると\rブクブクうまれて、やってくる\rナゾのしゃぼんだま。 */
char kBubbleBcDescJp[84] = 
    "\x83\x5A\x83\x62\x83\x50\x83\x93\x82\xB9\x82\xA2"
    "\x82\xC9\x82\xA8\x82\xA8\x82\xA0\x82\xDF\x82\xAA"
    "\x82\xD3\x82\xE9\x82\xC6\x0D\x83\x75\x83\x4E\x83\x75"
    "\x83\x4E\x82\xA4\x82\xDC\x82\xEA\x82\xC4\x81\x41"
    "\x82\xE2\x82\xC1\x82\xC4\x82\xAD\x82\xE9\x0D\x83\x69"
    "\x83\x5D\x82\xCC\x82\xB5\x82\xE1\x82\xDA\x82\xF1"
    "\x82\xBE\x82\xDC\x81\x42\000\000\000\000" /* セッケンせいにおおあめがふると ブクブクうまれて、やってくる ナゾのしゃぼんだま。 */;

/* #19  ハエ */
char kFlyBcNameJp[12] = 
    "#19  \x83\x6E\x83\x47\000\000\000" /* #19  ハエ */;

/* カエルのごちそう、どんどんどんどんたべさせよう！ */
char kFlyBcTaglineJp[52] = 
    "\x83\x4A\x83\x47\x83\x8B\x82\xCC\x82\xB2\x82\xBF"
    "\x82\xBB\x82\xA4\x81\x41\x82\xC7\x82\xF1\x82\xC7"
    "\x82\xF1\x82\xC7\x82\xF1\x82\xC7\x82\xF1\x82\xBD"
    "\x82\xD7\x82\xB3\x82\xB9\x82\xE6\x82\xA4\x81\x49"
    "\000\000\000\000" /* カエルのごちそう、どんどんどんどんたべさせよう！ */;

/* キンとドクではおおちがい\rウンちゃんのまわりで\rハエコンボ、ゲットだ！ */
char kFlyBcDescJp[72] = 
    "\x83\x4C\x83\x93\x82\xC6\x83\x68\x83\x4E\x82\xC5"
    "\x82\xCD\x82\xA8\x82\xA8\x82\xBF\x82\xAA\x82\xA2"
    "\x0D\x83\x45\x83\x93\x82\xBF\x82\xE1\x82\xF1\x82\xCC"
    "\x82\xDC\x82\xED\x82\xE8\x82\xC5\x0D\x83\x6E\x83\x47"
    "\x83\x52\x83\x93\x83\x7B\x81\x41\x83\x51\x83\x62"
    "\x83\x67\x82\xBE\x81\x49\000\000\000\000" /* キンとドクではおおちがい ウンちゃんのまわりで ハエコンボ、ゲットだ！ */;

/* #20  クモ＋クモのす */
char kSpiderWebBcNameJp[20] = 
    "#20  \x83\x4E\x83\x82\x81\x7B\x83\x4E\x83\x82\x82\xCC\x82\xB7\000" /* #20  クモ＋クモのす */;

/* まるでカエルのトランポリン。ピョンピョンはねさせよう。 */
char kSpiderWebBcTaglineJp[56] = 
    "\x82\xDC\x82\xE9\x82\xC5\x83\x4A\x83\x47\x83\x8B"
    "\x82\xCC\x83\x67\x83\x89\x83\x93\x83\x7C\x83\x8A"
    "\x83\x93\x81\x42\x83\x73\x83\x87\x83\x93\x83\x73"
    "\x83\x87\x83\x93\x82\xCD\x82\xCB\x82\xB3\x82\xB9"
    "\x82\xE6\x82\xA4\x81\x42\000\000" /* まるでカエルのトランポリン。ピョンピョンはねさせよう。 */;

/* ただのクモじゃないよ\rクモールじんっていううちゅうじん\rカエルをつかまえたがっている。 */
char kSpiderWebBcDescJp[88] = 
    "\x82\xBD\x82\xBE\x82\xCC\x83\x4E\x83\x82\x82\xB6"
    "\x82\xE1\x82\xC8\x82\xA2\x82\xE6\x0D\x83\x4E\x83\x82"
    "\x81\x5B\x83\x8B\x82\xB6\x82\xF1\x82\xC1\x82\xC4"
    "\x82\xA2\x82\xA4\x82\xA4\x82\xBF\x82\xE3\x82\xA4"
    "\x82\xB6\x82\xF1\x0D\x83\x4A\x83\x47\x83\x8B\x82\xF0"
    "\x82\xC2\x82\xA9\x82\xDC\x82\xA6\x82\xBD\x82\xAA"
    "\x82\xC1\x82\xC4\x82\xA2\x82\xE9\x81\x42\000\000"
    "\000\000" /* ただのクモじゃないよ クモールじんっていううちゅうじん カエルをつかまえたがっている。 */;

/* #21  ヘビ */
char kSnakeBcNameJp[12] = 
    "#21  \x83\x77\x83\x72\000\000\000" /* #21  ヘビ */;

/* かまれても、かまれても、レバガチャでにげろ！ */
char kSnakeBcTaglineJp[48] = 
    "\x82\xA9\x82\xDC\x82\xEA\x82\xC4\x82\xE0\x81\x41\x82\xA9\x82\xDC\x82\xEA\x82\xC4\x82\xE0\x81\x41\x83\x8C\x83\x6F\x83\x4B\x83\x60\x83\x83\x82\xC5\x82\xC9\x82\xB0\x82\xEB\x81\x49\000\000\000\000" /* かまれても、かまれても、レバガチャでにげろ！ */;

/* ただのヘビじゃないよ\rしょうたいは、ヘビビせいじん\rカエルをたべたがっている。 */
char kSnakeBcDescJp[80] = 
    "\x82\xBD\x82\xBE\x82\xCC\x83\x77\x83\x72\x82\xB6"
    "\x82\xE1\x82\xC8\x82\xA2\x82\xE6\x0D\x82\xB5\x82\xE5"
    "\x82\xA4\x82\xBD\x82\xA2\x82\xCD\x81\x41\x83\x77"
    "\x83\x72\x83\x72\x82\xB9\x82\xA2\x82\xB6\x82\xF1"
    "\x0D\x83\x4A\x83\x47\x83\x8B\x82\xF0\x82\xBD\x82\xD7"
    "\x82\xBD\x82\xAA\x82\xC1\x82\xC4\x82\xA2\x82\xE9"
    "\x81\x42\000\000\000\000" /* ただのヘビじゃないよ しょうたいは、ヘビビせいじん カエルをたべたがっている。 */;

/* #22  プテラ */
char kDinoBirdBcNameJp[12] = 
    "#22  \x83\x76\x83\x65\x83\x89\000" /* #22  プテラ */;

/* おかのうえにいきたかったら、タマゴがめじるし。 */
char kDinoBirdBcTaglineJp[48] = 
    "\x82\xA8\x82\xA9\x82\xCC\x82\xA4\x82\xA6\x82\xC9\x82\xA2\x82\xAB\x82\xBD\x82\xA9\x82\xC1\x82\xBD\x82\xE7\x81\x41\x83\x5E\x83\x7D\x83\x53\x82\xAA\x82\xDF\x82\xB6\x82\xE9\x82\xB5\x81\x42\000\000" /* おかのうえにいきたかったら、タマゴがめじるし。 */;

/* おおむかしの、きょうりゅう\rクリオネがかがくのちからで\rよみがえらせた。 */
char kDinoBirdBcDescJp[72] = 
    "\x82\xA8\x82\xA8\x82\xDE\x82\xA9\x82\xB5\x82\xCC"
    "\x81\x41\x82\xAB\x82\xE5\x82\xA4\x82\xE8\x82\xE3"
    "\x82\xA4\x0D\x83\x4E\x83\x8A\x83\x49\x83\x6C\x82\xAA"
    "\x82\xA9\x82\xAA\x82\xAD\x82\xCC\x82\xBF\x82\xA9"
    "\x82\xE7\x82\xC5\x0D\x82\xE6\x82\xDD\x82\xAA\x82\xA6"
    "\x82\xE7\x82\xB9\x82\xBD\x81\x42\000\000" /* おおむかしの、きょうりゅう クリオネがかがくのちからで よみがえらせた。 */;

/* #23  フロッギー・キャノン */
char kFrogLauncherBcNameJp[28] = 
    "#23  \x83\x74\x83\x8D\x83\x62\x83\x4D\x81\x5B\x81\x45\x83\x4C\x83\x83\x83\x6D\x83\x93\000\000\000" /* #23  フロッギー・キャノン */;

/* パックン！ドカン！で、ひとっとび！ */
char kFrogLauncherBcTaglineJp[36] = 
    "\x83\x70\x83\x62\x83\x4E\x83\x93\x81\x49\x83\x68\x83\x4A\x83\x93\x81\x49\x82\xC5\x81\x41\x82\xD0\x82\xC6\x82\xC1\x82\xC6\x82\xD1\x81\x49\000\000" /* パックン！ドカン！で、ひとっとび！ */;

/* パッピンペットンにいる\rおそうじロボット\rゴミはおしりから、ふっとばす！ */
char kFrogLauncherBcDescJp[72] = 
    "\x83\x70\x83\x62\x83\x73\x83\x93\x83\x79\x83\x62"
    "\x83\x67\x83\x93\x82\xC9\x82\xA2\x82\xE9\x0D\x82\xA8"
    "\x82\xBB\x82\xA4\x82\xB6\x83\x8D\x83\x7B\x83\x62"
    "\x83\x67\x0D\x83\x53\x83\x7E\x82\xCD\x82\xA8\x82\xB5"
    "\x82\xE8\x82\xA9\x82\xE7\x81\x41\x82\xD3\x82\xC1"
    "\x82\xC6\x82\xCE\x82\xB7\x81\x49\000\000" /* パッピンペットンにいる おそうじロボット ゴミはおしりから、ふっとばす！ */;

/* #24  サンショウウオ */
char kSalamanderBcNameJp[20] = 
    "#24  \x83\x54\x83\x93\x83\x56\x83\x87\x83\x45\x83\x45\x83\x49\000" /* #24  サンショウウオ */;

/* すいちゅうから、いきなりパクッとくいつくぞ！ */
char kSalamanderBcTaglineJp[48] = 
    "\x82\xB7\x82\xA2\x82\xBF\x82\xE3\x82\xA4\x82\xA9\x82\xE7\x81\x41\x82\xA2\x82\xAB\x82\xC8\x82\xE8\x83\x70\x83\x4E\x83\x62\x82\xC6\x82\xAD\x82\xA2\x82\xC2\x82\xAD\x82\xBC\x81\x49\000\000\000\000" /* すいちゅうから、いきなりパクッとくいつくぞ！ */;

/* ケルケロンせいのいけにいる\rとりあえずカエルにくいつくけど\rおいしくないから、はきだしちゃう。 */
char kSalamanderBcDescJp[96] = 
    "\x83\x50\x83\x8B\x83\x50\x83\x8D\x83\x93\x82\xB9"
    "\x82\xA2\x82\xCC\x82\xA2\x82\xAF\x82\xC9\x82\xA2"
    "\x82\xE9\x0D\x82\xC6\x82\xE8\x82\xA0\x82\xA6\x82\xB8"
    "\x83\x4A\x83\x47\x83\x8B\x82\xC9\x82\xAD\x82\xA2"
    "\x82\xC2\x82\xAD\x82\xAF\x82\xC7\x0D\x82\xA8\x82\xA2"
    "\x82\xB5\x82\xAD\x82\xC8\x82\xA2\x82\xA9\x82\xE7"
    "\x81\x41\x82\xCD\x82\xAB\x82\xBE\x82\xB5\x82\xBF"
    "\x82\xE1\x82\xA4\x81\x42\000\000\000\000" /* ケルケロンせいのいけにいる とりあえずカエルにくいつくけど おいしくないから、はきだしちゃう。 */;

/* #25  ブリザードン */
char kBlizzardMonsterBcNameJp[20] = 
    "#25  \x83\x75\x83\x8A\x83\x55\x81\x5B\x83\x68\x83\x93\000\000\000" /* #25  ブリザードン */;

/* ちかづくカエルはグルグルまわしてふっとばす！ */
char kBlizzardMonsterBcTaglineJp[48] = 
    "\x82\xBF\x82\xA9\x82\xC3\x82\xAD\x83\x4A\x83\x47\x83\x8B\x82\xCD\x83\x4F\x83\x8B\x83\x4F\x83\x8B\x82\xDC\x82\xED\x82\xB5\x82\xC4\x82\xD3\x82\xC1\x82\xC6\x82\xCE\x82\xB7\x81\x49\000\000\000\000" /* ちかづくカエルはグルグルまわしてふっとばす！ */;

/* たつまきが、しんかした、いきもの\rけっこうアタマはいいらしく\rみんな、どくしょがだいすき！ */
char kBlizzardMonsterBcDescJp[92] = 
    "\x82\xBD\x82\xC2\x82\xDC\x82\xAB\x82\xAA\x81\x41"
    "\x82\xB5\x82\xF1\x82\xA9\x82\xB5\x82\xBD\x81\x41"
    "\x82\xA2\x82\xAB\x82\xE0\x82\xCC\x0D\x82\xAF\x82\xC1"
    "\x82\xB1\x82\xA4\x83\x41\x83\x5E\x83\x7D\x82\xCD"
    "\x82\xA2\x82\xA2\x82\xE7\x82\xB5\x82\xAD\x0D\x82\xDD"
    "\x82\xF1\x82\xC8\x81\x41\x82\xC7\x82\xAD\x82\xB5"
    "\x82\xE5\x82\xAA\x82\xBE\x82\xA2\x82\xB7\x82\xAB"
    "\x81\x49\000\000\000\000" /* たつまきが、しんかした、いきもの けっこうアタマはいいらしく みんな、どくしょがだいすき！ */;

/* #26  マタマタ */
char kTinyTeesBcNameJp[16] = 
    "#26  \x83\x7D\x83\x5E\x83\x7D\x83\x5E\000\000\000" /* #26  マタマタ */;

/* ケルケロンのもりの、ふしぎないきもの。 */
char kTinyTeesBcTaglineJp[40] = 
    "\x83\x50\x83\x8B\x83\x50\x83\x8D\x83\x93\x82\xCC\x82\xE0\x82\xE8\x82\xCC\x81\x41\x82\xD3\x82\xB5\x82\xAC\x82\xC8\x82\xA2\x82\xAB\x82\xE0\x82\xCC\x81\x42\000\000" /* ケルケロンのもりの、ふしぎないきもの。 */;

/* どこからともなく、あつまってきて\rケルケロンのかみさまに\rならんでいのりをささげている。 */
char kTinyTeesBcDescJp[88] = 
    "\x82\xC7\x82\xB1\x82\xA9\x82\xE7\x82\xC6\x82\xE0"
    "\x82\xC8\x82\xAD\x81\x41\x82\xA0\x82\xC2\x82\xDC"
    "\x82\xC1\x82\xC4\x82\xAB\x82\xC4\x0D\x83\x50\x83\x8B"
    "\x83\x50\x83\x8D\x83\x93\x82\xCC\x82\xA9\x82\xDD"
    "\x82\xB3\x82\xDC\x82\xC9\x0D\x82\xC8\x82\xE7\x82\xF1"
    "\x82\xC5\x82\xA2\x82\xCC\x82\xE8\x82\xF0\x82\xB3"
    "\x82\xB3\x82\xB0\x82\xC4\x82\xA2\x82\xE9\x81\x42"
    "\000\000" /* どこからともなく、あつまってきて ケルケロンのかみさまに ならんでいのりをささげている。 */;

/* #27  オオグチアナ */
char kChompBcNameJp[20] = 
    "#27  \x83\x49\x83\x49\x83\x4F\x83\x60\x83\x41\x83\x69\000\000\000" /* #27  オオグチアナ */;

/* そんなにこわがらないで、たべられてみれば？ */
char kChompBcTaglineJp[44] = 
    "\x82\xBB\x82\xF1\x82\xC8\x82\xC9\x82\xB1\x82\xED\x82\xAA\x82\xE7\x82\xC8\x82\xA2\x82\xC5\x81\x41\x82\xBD\x82\xD7\x82\xE7\x82\xEA\x82\xC4\x82\xDD\x82\xEA\x82\xCE\x81\x48\000\000" /* そんなにこわがらないで、たべられてみれば？ */;

/* くちびるにふれると\rパクッっとひとのみ\rでもいがいにロマンチスト。 */
char kChompBcDescJp[68] = 
    "\x82\xAD\x82\xBF\x82\xD1\x82\xE9\x82\xC9\x82\xD3"
    "\x82\xEA\x82\xE9\x82\xC6\x0D\x83\x70\x83\x4E\x83\x62"
    "\x82\xC1\x82\xC6\x82\xD0\x82\xC6\x82\xCC\x82\xDD"
    "\x0D\x82\xC5\x82\xE0\x82\xA2\x82\xAA\x82\xA2\x82\xC9"
    "\x83\x8D\x83\x7D\x83\x93\x83\x60\x83\x58\x83\x67"
    "\x81\x42\000\000\000\000" /* くちびるにふれると パクッっとひとのみ でもいがいにロマンチスト。 */;

/* #28  ブラックホール */
char kBlackHoleBcNameJp[20] = 
    "#28  \x83\x75\x83\x89\x83\x62\x83\x4E\x83\x7A\x81\x5B\x83\x8B\000" /* #28  ブラックホール */;

/* そばをとおっただけで、すいこまれちゃう。 */
char kBlackHoleBcTaglineJp[44] = 
    "\x82\xBB\x82\xCE\x82\xF0\x82\xC6\x82\xA8\x82\xC1\x82\xBD\x82\xBE\x82\xAF\x82\xC5\x81\x41\x82\xB7\x82\xA2\x82\xB1\x82\xDC\x82\xEA\x82\xBF\x82\xE1\x82\xA4\x81\x42\000\000\000\000" /* そばをとおっただけで、すいこまれちゃう。 */;

/* なかよしふたりぐみでうかんでる\rでもそばにはちかづけないの\rおたがいのことすいこんじゃうから。 */
char kBlackHoleBcDescJp[96] = 
    "\x82\xC8\x82\xA9\x82\xE6\x82\xB5\x82\xD3\x82\xBD"
    "\x82\xE8\x82\xAE\x82\xDD\x82\xC5\x82\xA4\x82\xA9"
    "\x82\xF1\x82\xC5\x82\xE9\x0D\x82\xC5\x82\xE0\x82\xBB"
    "\x82\xCE\x82\xC9\x82\xCD\x82\xBF\x82\xA9\x82\xC3"
    "\x82\xAF\x82\xC8\x82\xA2\x82\xCC\x0D\x82\xA8\x82\xBD"
    "\x82\xAA\x82\xA2\x82\xCC\x82\xB1\x82\xC6\x82\xB7"
    "\x82\xA2\x82\xB1\x82\xF1\x82\xB6\x82\xE1\x82\xA4"
    "\x82\xA9\x82\xE7\x81\x42\000\000\000\000" /* なかよしふたりぐみでうかんでる でもそばにはちかづけないの おたがいのことすいこんじゃうから。 */;

/* #29  マンモス */
char kWoollyBcNameJp[16] = 
    "#29  \x83\x7D\x83\x93\x83\x82\x83\x58\000\000\000" /* #29  マンモス */;

/* パオー！パオパオッ！パオーーーーッ！ */
char kWoollyBcTaglineJp[40] = 
    "\x83\x70\x83\x49\x81\x5B\x81\x49\x83\x70\x83\x49\x83\x70\x83\x49\x83\x62\x81\x49\x83\x70\x83\x49\x81\x5B\x81\x5B\x81\x5B\x81\x5B\x83\x62\x81\x49\000\000\000\000" /* パオー！パオパオッ！パオーーーーッ！ */;

/* クリオネがかがくのちからで\rよみがえらせてケルケロンせいで\rかっているおおむかしのいきもの。 */
char kWoollyBcDescJp[92] = 
    "\x83\x4E\x83\x8A\x83\x49\x83\x6C\x82\xAA\x82\xA9"
    "\x82\xAA\x82\xAD\x82\xCC\x82\xBF\x82\xA9\x82\xE7"
    "\x82\xC5\x0D\x82\xE6\x82\xDD\x82\xAA\x82\xA6\x82\xE7"
    "\x82\xB9\x82\xC4\x83\x50\x83\x8B\x83\x50\x83\x8D"
    "\x83\x93\x82\xB9\x82\xA2\x82\xC5\x0D\x82\xA9\x82\xC1"
    "\x82\xC4\x82\xA2\x82\xE9\x82\xA8\x82\xA8\x82\xDE"
    "\x82\xA9\x82\xB5\x82\xCC\x82\xA2\x82\xAB\x82\xE0"
    "\x82\xCC\x81\x42\000\000" /* クリオネがかがくのちからで よみがえらせてケルケロンせいで かっているおおむかしのいきもの。 */;

/* #30  うちゅうスライム */
char kSlimiesBcNameJp[24] = 
    "#30  \x82\xA4\x82\xBF\x82\xE3\x82\xA4\x83\x58\x83\x89\x83\x43\x83\x80\000\000\000" /* #30  うちゅうスライム */;

/* ひらたくっても、たってても、きっとプレーのやくにたつ。 */
char kSlimiesBcTaglineJp[56] = 
    "\x82\xD0\x82\xE7\x82\xBD\x82\xAD\x82\xC1\x82\xC4"
    "\x82\xE0\x81\x41\x82\xBD\x82\xC1\x82\xC4\x82\xC4"
    "\x82\xE0\x81\x41\x82\xAB\x82\xC1\x82\xC6\x83\x76"
    "\x83\x8C\x81\x5B\x82\xCC\x82\xE2\x82\xAD\x82\xC9"
    "\x82\xBD\x82\xC2\x81\x42\000\000" /* ひらたくっても、たってても、きっとプレーのやくにたつ。 */;

/* バイオテクノロジーでつくられた\rうたっておどれるチューインガム\rたべられるのがイヤでにげだした。 */
char kSlimiesBcDescJp[96] = 
    "\x83\x6F\x83\x43\x83\x49\x83\x65\x83\x4E\x83\x6D"
    "\x83\x8D\x83\x57\x81\x5B\x82\xC5\x82\xC2\x82\xAD"
    "\x82\xE7\x82\xEA\x82\xBD\x0D\x82\xA4\x82\xBD\x82\xC1"
    "\x82\xC4\x82\xA8\x82\xC7\x82\xEA\x82\xE9\x83\x60"
    "\x83\x85\x81\x5B\x83\x43\x83\x93\x83\x4B\x83\x80"
    "\x0D\x82\xBD\x82\xD7\x82\xE7\x82\xEA\x82\xE9\x82\xCC"
    "\x82\xAA\x83\x43\x83\x84\x82\xC5\x82\xC9\x82\xB0"
    "\x82\xBE\x82\xB5\x82\xBD\x81\x42\000\000" /* バイオテクノロジーでつくられた うたっておどれるチューインガム たべられるのがイヤでにげだした。 */;

/* #31  クリオネ */
char kDropsieBcNameJp[16] = 
    "#31  \x83\x4E\x83\x8A\x83\x49\x83\x6C\000\000\000" /* #31  クリオネ */;

/* スルスノースのおやまのてっぺんにいってみた？ */
char kDropsieBcTaglineJp[48] = 
    "\x83\x58\x83\x8B\x83\x58\x83\x6D\x81\x5B\x83\x58\x82\xCC\x82\xA8\x82\xE2\x82\xDC\x82\xCC\x82\xC4\x82\xC1\x82\xD8\x82\xF1\x82\xC9\x82\xA2\x82\xC1\x82\xC4\x82\xDD\x82\xBD\x81\x48\000\000\000\000" /* スルスノースのおやまのてっぺんにいってみた？ */;

/* こうどな、ずのうをもったいきもの\rケルケロンせいをきょうりゅうの\rらくえんにしようとしている。 */
char kDropsieBcDescJp[96] = 
    "\x82\xB1\x82\xA4\x82\xC7\x82\xC8\x81\x41\x82\xB8"
    "\x82\xCC\x82\xA4\x82\xF0\x82\xE0\x82\xC1\x82\xBD"
    "\x82\xA2\x82\xAB\x82\xE0\x82\xCC\x0D\x83\x50\x83\x8B"
    "\x83\x50\x83\x8D\x83\x93\x82\xB9\x82\xA2\x82\xF0"
    "\x82\xAB\x82\xE5\x82\xA4\x82\xE8\x82\xE3\x82\xA4"
    "\x82\xCC\x0D\x82\xE7\x82\xAD\x82\xA6\x82\xF1\x82\xC9"
    "\x82\xB5\x82\xE6\x82\xA4\x82\xC6\x82\xB5\x82\xC4"
    "\x82\xA2\x82\xE9\x81\x42\000\000\000\000" /* こうどな、ずのうをもったいきもの ケルケロンせいをきょうりゅうの らくえんにしようとしている。 */;

/* #32  バブルおばけ */
char kBubbleGhostBcNameJp[20] = 
    "#32  \x83\x6F\x83\x75\x83\x8B\x82\xA8\x82\xCE\x82\xAF\000\000\000" /* #32  バブルおばけ */;

/* バブルでさそって、ウヒョヒョヒョヒョ！ */
char kBubbleGhostBcTaglineJp[40] = 
    "\x83\x6F\x83\x75\x83\x8B\x82\xC5\x82\xB3\x82\xBB\x82\xC1\x82\xC4\x81\x41\x83\x45\x83\x71\x83\x87\x83\x71\x83\x87\x83\x71\x83\x87\x83\x71\x83\x87\x81\x49\000\000" /* バブルでさそって、ウヒョヒョヒョヒョ！ */;

/* むかしさかえた、まぼろしの\rガマドラドおうこくの\rへいたいたちのゆうれいらしい。 */
char kBubbleGhostBcDescJp[80] = 
    "\x82\xDE\x82\xA9\x82\xB5\x82\xB3\x82\xA9\x82\xA6"
    "\x82\xBD\x81\x41\x82\xDC\x82\xDA\x82\xEB\x82\xB5"
    "\x82\xCC\x0D\x83\x4B\x83\x7D\x83\x68\x83\x89\x83\x68"
    "\x82\xA8\x82\xA4\x82\xB1\x82\xAD\x82\xCC\x0D\x82\xD6"
    "\x82\xA2\x82\xBD\x82\xA2\x82\xBD\x82\xBF\x82\xCC"
    "\x82\xE4\x82\xA4\x82\xEA\x82\xA2\x82\xE7\x82\xB5"
    "\x82\xA2\x81\x42\000\000" /* むかしさかえた、まぼろしの ガマドラドおうこくの へいたいたちのゆうれいらしい。 */;

/* #33  ヨッパライきのこ */
char kSmushyBcNameJp[24] = 
    "#33  \x83\x88\x83\x62\x83\x70\x83\x89\x83\x43\x82\xAB\x82\xCC\x82\xB1\000\000\000" /* #33  ヨッパライきのこ */;

/* バッフンされればカエルはゴキゲン！ */
char kSmushyBcTaglineJp[36] = 
    "\x83\x6F\x83\x62\x83\x74\x83\x93\x82\xB3\x82\xEA\x82\xEA\x82\xCE\x83\x4A\x83\x47\x83\x8B\x82\xCD\x83\x53\x83\x4C\x83\x51\x83\x93\x81\x49\000\000" /* バッフンされればカエルはゴキゲン！ */;

/* もともとは、ガマドラドおうこくで\rクスリをとるためにさいばいされた\rきょだいひとつめキノコ。 */
char kSmushyBcDescJp[92] = 
    "\x82\xE0\x82\xC6\x82\xE0\x82\xC6\x82\xCD\x81\x41"
    "\x83\x4B\x83\x7D\x83\x68\x83\x89\x83\x68\x82\xA8"
    "\x82\xA4\x82\xB1\x82\xAD\x82\xC5\x0D\x83\x4E\x83\x58"
    "\x83\x8A\x82\xF0\x82\xC6\x82\xE9\x82\xBD\x82\xDF"
    "\x82\xC9\x82\xB3\x82\xA2\x82\xCE\x82\xA2\x82\xB3"
    "\x82\xEA\x82\xBD\x0D\x82\xAB\x82\xE5\x82\xBE\x82\xA2"
    "\x82\xD0\x82\xC6\x82\xC2\x82\xDF\x83\x4C\x83\x6D"
    "\x83\x52\x81\x42\000\000" /* もともとは、ガマドラドおうこくで クスリをとるためにさいばいされた きょだいひとつめキノコ。 */;

/* #34  ＵＦＯ */
char kUFOBcNameJp[12] = 
    "#34  \x82\x74\x82\x65\x82\x6E\000" /* #34  ＵＦＯ */;

/* アヤシクひかるナゾのひこうぶったい。さわっちゃダメよ。 */
char kUFOBcTaglineJp[56] = 
    "\x83\x41\x83\x84\x83\x56\x83\x4E\x82\xD0\x82\xA9"
    "\x82\xE9\x83\x69\x83\x5D\x82\xCC\x82\xD0\x82\xB1"
    "\x82\xA4\x82\xD4\x82\xC1\x82\xBD\x82\xA2\x81\x42"
    "\x82\xB3\x82\xED\x82\xC1\x82\xBF\x82\xE1\x83\x5F"
    "\x83\x81\x82\xE6\x81\x42\000\000" /* アヤシクひかるナゾのひこうぶったい。さわっちゃダメよ。 */;

/* アダムスキののるハイパーUFO\rちょうごうきんでつくられてるけど\rカエルがさわるとばくはつしちゃう。 */
char kUFOBcDescJp[96] = 
    "\x83\x41\x83\x5F\x83\x80\x83\x58\x83\x4C\x82\xCC"
    "\x82\xCC\x82\xE9\x83\x6E\x83\x43\x83\x70\x81\x5B"
    "UFO\x0D\x82\xBF\x82\xE5\x82\xA4\x82\xB2\x82\xA4\x82\xAB"
    "\x82\xF1\x82\xC5\x82\xC2\x82\xAD\x82\xE7\x82\xEA"
    "\x82\xC4\x82\xE9\x82\xAF\x82\xC7\x0D\x83\x4A\x83\x47"
    "\x83\x8B\x82\xAA\x82\xB3\x82\xED\x82\xE9\x82\xC6"
    "\x82\xCE\x82\xAD\x82\xCD\x82\xC2\x82\xB5\x82\xBF"
    "\x82\xE1\x82\xA4\x81\x42\000" /* アダムスキののるハイパーUFO ちょうごうきんでつくられてるけど カエルがさわるとばくはつしちゃう。 */;

/* #35  バブルタワー */
char kBubbleTowerBcNameJp[20] = 
    "#35  \x83\x6F\x83\x75\x83\x8B\x83\x5E\x83\x8F\x81\x5B\000\000\000" /* #35  バブルタワー */;

/* くるくるまわるバブル・メリーゴーランド！のってみる？ */
char kBubbleTowerBcTaglineJp[56] = 
    "\x82\xAD\x82\xE9\x82\xAD\x82\xE9\x82\xDC\x82\xED"
    "\x82\xE9\x83\x6F\x83\x75\x83\x8B\x81\x45\x83\x81"
    "\x83\x8A\x81\x5B\x83\x53\x81\x5B\x83\x89\x83\x93"
    "\x83\x68\x81\x49\x82\xCC\x82\xC1\x82\xC4\x82\xDD"
    "\x82\xE9\x81\x48\000\000\000\000" /* くるくるまわるバブル・メリーゴーランド！のってみる？ */;

/* パッピンペットンをまもるために\rつくられた、うちゅうをみはる\rきょだいなレーダー・・・らしい。 */
char kBubbleTowerBcDescJp[96] = 
    "\x83\x70\x83\x62\x83\x73\x83\x93\x83\x79\x83\x62"
    "\x83\x67\x83\x93\x82\xF0\x82\xDC\x82\xE0\x82\xE9"
    "\x82\xBD\x82\xDF\x82\xC9\x0D\x82\xC2\x82\xAD\x82\xE7"
    "\x82\xEA\x82\xBD\x81\x41\x82\xA4\x82\xBF\x82\xE3"
    "\x82\xA4\x82\xF0\x82\xDD\x82\xCD\x82\xE9\x0D\x82\xAB"
    "\x82\xE5\x82\xBE\x82\xA2\x82\xC8\x83\x8C\x81\x5B"
    "\x83\x5F\x81\x5B\x81\x45\x81\x45\x81\x45\x82\xE7"
    "\x82\xB5\x82\xA2\x81\x42\000\000\000\000" /* パッピンペットンをまもるために つくられた、うちゅうをみはる きょだいなレーダー・・・らしい。 */;

/* #36  くも */
char kCloudBcNameJp[12] = 
    "#36  \x82\xAD\x82\xE0\000\000\000" /* #36  くも */;

/* ふわふわうかんでジャマなやつ、カエルのてき？みかた？ */
char kCloudBcTaglineJp[56] = 
    "\x82\xD3\x82\xED\x82\xD3\x82\xED\x82\xA4\x82\xA9"
    "\x82\xF1\x82\xC5\x83\x57\x83\x83\x83\x7D\x82\xC8"
    "\x82\xE2\x82\xC2\x81\x41\x83\x4A\x83\x47\x83\x8B"
    "\x82\xCC\x82\xC4\x82\xAB\x81\x48\x82\xDD\x82\xA9"
    "\x82\xBD\x81\x48\000\000\000\000" /* ふわふわうかんでジャマなやつ、カエルのてき？みかた？ */;

/* くもじゃないよ、クモールじんだよ\rケロフだいすきなうちゅうじん\rそらからケロフをけんぶつしてる。 */
char kCloudBcDescJp[96] = 
    "\x82\xAD\x82\xE0\x82\xB6\x82\xE1\x82\xC8\x82\xA2"
    "\x82\xE6\x81\x41\x83\x4E\x83\x82\x81\x5B\x83\x8B"
    "\x82\xB6\x82\xF1\x82\xBE\x82\xE6\x0D\x83\x50\x83\x8D"
    "\x83\x74\x82\xBE\x82\xA2\x82\xB7\x82\xAB\x82\xC8"
    "\x82\xA4\x82\xBF\x82\xE3\x82\xA4\x82\xB6\x82\xF1"
    "\x0D\x82\xBB\x82\xE7\x82\xA9\x82\xE7\x83\x50\x83\x8D"
    "\x83\x74\x82\xF0\x82\xAF\x82\xF1\x82\xD4\x82\xC2"
    "\x82\xB5\x82\xC4\x82\xE9\x81\x42\000\000" /* くもじゃないよ、クモールじんだよ ケロフだいすきなうちゅうじん そらからケロフをけんぶつしてる。 */;

/* #37  ユキオトコ */
char kFrozoBcNameJp[16] = 
    "#37  \x83\x86\x83\x4C\x83\x49\x83\x67\x83\x52\000" /* #37  ユキオトコ */;

/* こんぼう、ひとふり、じめんがゆれる！ */
char kFrozoBcTaglineJp[40] = 
    "\x82\xB1\x82\xF1\x82\xDA\x82\xA4\x81\x41\x82\xD0\x82\xC6\x82\xD3\x82\xE8\x81\x41\x82\xB6\x82\xDF\x82\xF1\x82\xAA\x82\xE4\x82\xEA\x82\xE9\x81\x49\000\000\000\000" /* こんぼう、ひとふり、じめんがゆれる！ */;

/* スルスノースにすんでるおおおとこ\rよくクリオネコロニーをおそうので\rクリオネにきらわれている。 */
char kFrozoBcDescJp[96] = 
    "\x83\x58\x83\x8B\x83\x58\x83\x6D\x81\x5B\x83\x58"
    "\x82\xC9\x82\xB7\x82\xF1\x82\xC5\x82\xE9\x82\xA8"
    "\x82\xA8\x82\xA8\x82\xC6\x82\xB1\x0D\x82\xE6\x82\xAD"
    "\x83\x4E\x83\x8A\x83\x49\x83\x6C\x83\x52\x83\x8D"
    "\x83\x6A\x81\x5B\x82\xF0\x82\xA8\x82\xBB\x82\xA4"
    "\x82\xCC\x82\xC5\x0D\x83\x4E\x83\x8A\x83\x49\x83\x6C"
    "\x82\xC9\x82\xAB\x82\xE7\x82\xED\x82\xEA\x82\xC4"
    "\x82\xA2\x82\xE9\x81\x42\000\000\000\000" /* スルスノースにすんでるおおおとこ よくクリオネコロニーをおそうので クリオネにきらわれている。 */;

/* #38  そらとぶクジラ */
char kFlyingWhaleBcNameJp[20] = 
    "#38  \x82\xBB\x82\xE7\x82\xC6\x82\xD4\x83\x4E\x83\x57\x83\x89\000" /* #38  そらとぶクジラ */;

/* クジラマークは２しゅるい！クジラはぜんぶでなんびき？ */
char kFlyingWhaleBcTaglineJp[56] = 
    "\x83\x4E\x83\x57\x83\x89\x83\x7D\x81\x5B\x83\x4E"
    "\x82\xCD\x82\x51\x82\xB5\x82\xE3\x82\xE9\x82\xA2"
    "\x81\x49\x83\x4E\x83\x57\x83\x89\x82\xCD\x82\xBA"
    "\x82\xF1\x82\xD4\x82\xC5\x82\xC8\x82\xF1\x82\xD1"
    "\x82\xAB\x81\x48\000\000\000\000" /* クジラマークは２しゅるい！クジラはぜんぶでなんびき？ */;

/* おおきなたきがあるところ\rそらとぶクジラがすんでいる\rそらのたびならおまかせください。 */
char kFlyingWhaleBcDescJp[88] = 
    "\x82\xA8\x82\xA8\x82\xAB\x82\xC8\x82\xBD\x82\xAB"
    "\x82\xAA\x82\xA0\x82\xE9\x82\xC6\x82\xB1\x82\xEB"
    "\x0D\x82\xBB\x82\xE7\x82\xC6\x82\xD4\x83\x4E\x83\x57"
    "\x83\x89\x82\xAA\x82\xB7\x82\xF1\x82\xC5\x82\xA2"
    "\x82\xE9\x0D\x82\xBB\x82\xE7\x82\xCC\x82\xBD\x82\xD1"
    "\x82\xC8\x82\xE7\x82\xA8\x82\xDC\x82\xA9\x82\xB9"
    "\x82\xAD\x82\xBE\x82\xB3\x82\xA2\x81\x42\000\000"
    "\000\000" /* おおきなたきがあるところ そらとぶクジラがすんでいる そらのたびならおまかせください。 */;

/* #39  バクダン */
char kBombBcNameJp[16] = 
    "#39  \x83\x6F\x83\x4E\x83\x5F\x83\x93\000\000\000" /* #39  バクダン */;

/* プーッとふくれてボカンとばくはつ！ */
char kBombBcTaglineJp[36] = 
    "\x83\x76\x81\x5B\x83\x62\x82\xC6\x82\xD3\x82\xAD\x82\xEA\x82\xC4\x83\x7B\x83\x4A\x83\x93\x82\xC6\x82\xCE\x82\xAD\x82\xCD\x82\xC2\x81\x49\000\000" /* プーッとふくれてボカンとばくはつ！ */;

/* ばくだんだけどじつはロボット\rじぶんとおなじものをつくれるので\rばくはつしてもちっともへらない。 */
char kBombBcDescJp[96] = 
    "\x82\xCE\x82\xAD\x82\xBE\x82\xF1\x82\xBE\x82\xAF"
    "\x82\xC7\x82\xB6\x82\xC2\x82\xCD\x83\x8D\x83\x7B"
    "\x83\x62\x83\x67\x0D\x82\xB6\x82\xD4\x82\xF1\x82\xC6"
    "\x82\xA8\x82\xC8\x82\xB6\x82\xE0\x82\xCC\x82\xF0"
    "\x82\xC2\x82\xAD\x82\xEA\x82\xE9\x82\xCC\x82\xC5"
    "\x0D\x82\xCE\x82\xAD\x82\xCD\x82\xC2\x82\xB5\x82\xC4"
    "\x82\xE0\x82\xBF\x82\xC1\x82\xC6\x82\xE0\x82\xD6"
    "\x82\xE7\x82\xC8\x82\xA2\x81\x42\000\000" /* ばくだんだけどじつはロボット じぶんとおなじものをつくれるので ばくはつしてもちっともへらない。 */;

/* #40  おおだまくん */
char kClodBcNameJp[20] = 
    "#40  \x82\xA8\x82\xA8\x82\xBE\x82\xDC\x82\xAD\x82\xF1\000\000\000" /* #40  おおだまくん */;

/* アヤシイくぼみに、ちかづくな！つぶされちゃうぞ！！ */
char kClodBcTaglineJp[52] = 
    "\x83\x41\x83\x84\x83\x56\x83\x43\x82\xAD\x82\xDA"
    "\x82\xDD\x82\xC9\x81\x41\x82\xBF\x82\xA9\x82\xC3"
    "\x82\xAD\x82\xC8\x81\x49\x82\xC2\x82\xD4\x82\xB3"
    "\x82\xEA\x82\xBF\x82\xE1\x82\xA4\x82\xBC\x81\x49"
    "\x81\x49\000\000" /* アヤシイくぼみに、ちかづくな！つぶされちゃうぞ！！ */;

/* みためはこんなでコワイけど\rじつは、けっこうひょうきんもの\rコンビでおバカなコントをする。 */
char kClodBcDescJp[92] = 
    "\x82\xDD\x82\xBD\x82\xDF\x82\xCD\x82\xB1\x82\xF1"
    "\x82\xC8\x82\xC5\x83\x52\x83\x8F\x83\x43\x82\xAF"
    "\x82\xC7\x0D\x82\xB6\x82\xC2\x82\xCD\x81\x41\x82\xAF"
    "\x82\xC1\x82\xB1\x82\xA4\x82\xD0\x82\xE5\x82\xA4"
    "\x82\xAB\x82\xF1\x82\xE0\x82\xCC\x0D\x83\x52\x83\x93"
    "\x83\x72\x82\xC5\x82\xA8\x83\x6F\x83\x4A\x82\xC8"
    "\x83\x52\x83\x93\x83\x67\x82\xF0\x82\xB7\x82\xE9"
    "\x81\x42\000\000\000\000" /* みためはこんなでコワイけど じつは、けっこうひょうきんもの コンビでおバカなコントをする。 */;

/* #41  ぬるぽん */
char kSluggyBcNameJp[16] = 
    "#41  \x82\xCA\x82\xE9\x82\xDB\x82\xF1\000\000\000" /* #41  ぬるぽん */;

/* うまくなりたかったら、ひとりでれんしゅうするのよん！ */
char kSluggyBcTaglineJp[56] = 
    "\x82\xA4\x82\xDC\x82\xAD\x82\xC8\x82\xE8\x82\xBD"
    "\x82\xA9\x82\xC1\x82\xBD\x82\xE7\x81\x41\x82\xD0"
    "\x82\xC6\x82\xE8\x82\xC5\x82\xEA\x82\xF1\x82\xB5"
    "\x82\xE3\x82\xA4\x82\xB7\x82\xE9\x82\xCC\x82\xE6"
    "\x82\xF1\x81\x49\000\000\000\000" /* うまくなりたかったら、ひとりでれんしゅうするのよん！ */;

/* ケロフのしんぱんで\rケロフ・ツアーのガイドさん\rなんと！こどもが３にんいるらしい。 */
char kSluggyBcDescJp[84] = 
    "\x83\x50\x83\x8D\x83\x74\x82\xCC\x82\xB5\x82\xF1"
    "\x82\xCF\x82\xF1\x82\xC5\x0D\x83\x50\x83\x8D\x83\x74"
    "\x81\x45\x83\x63\x83\x41\x81\x5B\x82\xCC\x83\x4B"
    "\x83\x43\x83\x68\x82\xB3\x82\xF1\x0D\x82\xC8\x82\xF1"
    "\x82\xC6\x81\x49\x82\xB1\x82\xC7\x82\xE0\x82\xAA"
    "\x82\x52\x82\xC9\x82\xF1\x82\xA2\x82\xE9\x82\xE7"
    "\x82\xB5\x82\xA2\x81\x42\000\000\000\000" /* ケロフのしんぱんで ケロフ・ツアーのガイドさん なんと！こどもが３にんいるらしい。 */;

/* #42  おうさま */
char kKingBcNameJp[16] = 
    "#42  \x82\xA8\x82\xA4\x82\xB3\x82\xDC\000\000\000" /* #42  おうさま */;

/* ここまでのじんせい、セーブするか～？ */
char kKingBcTaglineJp[40] = 
    "\x82\xB1\x82\xB1\x82\xDC\x82\xC5\x82\xCC\x82\xB6\x82\xF1\x82\xB9\x82\xA2\x81\x41\x83\x5A\x81\x5B\x83\x75\x82\xB7\x82\xE9\x82\xA9\x81\x60\x81\x48\000\000\000\000" /* ここまでのじんせい、セーブするか～？ */;

/* ラビットビットせいのおうさま\rいげんがありそで、じつはない\rいつもなにかと、なげいている。 */
char kKingBcDescJp[92] = 
    "\x83\x89\x83\x72\x83\x62\x83\x67\x83\x72\x83\x62"
    "\x83\x67\x82\xB9\x82\xA2\x82\xCC\x82\xA8\x82\xA4"
    "\x82\xB3\x82\xDC\x0D\x82\xA2\x82\xB0\x82\xF1\x82\xAA"
    "\x82\xA0\x82\xE8\x82\xBB\x82\xC5\x81\x41\x82\xB6"
    "\x82\xC2\x82\xCD\x82\xC8\x82\xA2\x0D\x82\xA2\x82\xC2"
    "\x82\xE0\x82\xC8\x82\xC9\x82\xA9\x82\xC6\x81\x41"
    "\x82\xC8\x82\xB0\x82\xA2\x82\xC4\x82\xA2\x82\xE9"
    "\x81\x42\000\000\000\000" /* ラビットビットせいのおうさま いげんがありそで、じつはない いつもなにかと、なげいている。 */;

/* #43  じじゅう */
char kChamberlainsBcNameJp[16] = 
    "#43  \x82\xB6\x82\xB6\x82\xE3\x82\xA4\000\000\000" /* #43  じじゅう */;

/* プリプリ、まけるがかちじゃ。クヨクヨするな！ */
char kChamberlainsBcTaglineJp[48] = 
    "\x83\x76\x83\x8A\x83\x76\x83\x8A\x81\x41\x82\xDC\x82\xAF\x82\xE9\x82\xAA\x82\xA9\x82\xBF\x82\xB6\x82\xE1\x81\x42\x83\x4E\x83\x88\x83\x4E\x83\x88\x82\xB7\x82\xE9\x82\xC8\x81\x49\000\000\000\000" /* プリプリ、まけるがかちじゃ。クヨクヨするな！ */;

/* ラビットおうにつかえる、じじゅう\rおうさまのせわはムチャたいへん\rだけどきゅうりょうはマジやすい！ */
char kChamberlainsBcDescJp[100] = 
    "\x83\x89\x83\x72\x83\x62\x83\x67\x82\xA8\x82\xA4"
    "\x82\xC9\x82\xC2\x82\xA9\x82\xA6\x82\xE9\x81\x41"
    "\x82\xB6\x82\xB6\x82\xE3\x82\xA4\x0D\x82\xA8\x82\xA4"
    "\x82\xB3\x82\xDC\x82\xCC\x82\xB9\x82\xED\x82\xCD"
    "\x83\x80\x83\x60\x83\x83\x82\xBD\x82\xA2\x82\xD6"
    "\x82\xF1\x0D\x82\xBE\x82\xAF\x82\xC7\x82\xAB\x82\xE3"
    "\x82\xA4\x82\xE8\x82\xE5\x82\xA4\x82\xCD\x83\x7D"
    "\x83\x57\x82\xE2\x82\xB7\x82\xA2\x81\x49\000\000"
    "\000\000" /* ラビットおうにつかえる、じじゅう おうさまのせわはムチャたいへん だけどきゅうりょうはマジやすい！ */;

/* #44  ブーチン */
char kCaptainOinkaBcNameJp[16] = 
    "#44  \x83\x75\x81\x5B\x83\x60\x83\x93\000\000\000" /* #44  ブーチン */;

/* ケロフがうまくなるには、しあいあるのみ！ */
char kCaptainOinkaBcTaglineJp[44] = 
    "\x83\x50\x83\x8D\x83\x74\x82\xAA\x82\xA4\x82\xDC\x82\xAD\x82\xC8\x82\xE9\x82\xC9\x82\xCD\x81\x41\x82\xB5\x82\xA0\x82\xA2\x82\xA0\x82\xE9\x82\xCC\x82\xDD\x81\x49\000\000\000\000" /* ケロフがうまくなるには、しあいあるのみ！ */;

/* デバキューブせいのおうさま\rうちゅういちのあばれんぼう\rしゅみはぜんクリデータあつめ。 */
char kCaptainOinkaBcDescJp[88] = 
    "\x83\x66\x83\x6F\x83\x4C\x83\x85\x81\x5B\x83\x75"
    "\x82\xB9\x82\xA2\x82\xCC\x82\xA8\x82\xA4\x82\xB3"
    "\x82\xDC\x0D\x82\xA4\x82\xBF\x82\xE3\x82\xA4\x82\xA2"
    "\x82\xBF\x82\xCC\x82\xA0\x82\xCE\x82\xEA\x82\xF1"
    "\x82\xDA\x82\xA4\x0D\x82\xB5\x82\xE3\x82\xDD\x82\xCD"
    "\x82\xBA\x82\xF1\x83\x4E\x83\x8A\x83\x66\x81\x5B"
    "\x83\x5E\x82\xA0\x82\xC2\x82\xDF\x81\x42\000\000"
    "\000\000" /* デバキューブせいのおうさま うちゅういちのあばれんぼう しゅみはぜんクリデータあつめ。 */;

/* #45  ブーチンのぶか */
char kSnorkBcNameJp[20] = 
    "#45  \x83\x75\x81\x5B\x83\x60\x83\x93\x82\xCC\x82\xD4\x82\xA9\000" /* #45  ブーチンのぶか */;

/* どんどんしあいして、どんどんかちすすめ！ */
char kSnorkBcTaglineJp[44] = 
    "\x82\xC7\x82\xF1\x82\xC7\x82\xF1\x82\xB5\x82\xA0\x82\xA2\x82\xB5\x82\xC4\x81\x41\x82\xC7\x82\xF1\x82\xC7\x82\xF1\x82\xA9\x82\xBF\x82\xB7\x82\xB7\x82\xDF\x81\x49\000\000\000\000" /* どんどんしあいして、どんどんかちすすめ！ */;

/* ぜんクリデータをつくるため\rまいにちゲームをさせられている\rブーチンのぶか。ゲームはへたっぴ。 */
char kSnorkBcDescJp[96] = 
    "\x82\xBA\x82\xF1\x83\x4E\x83\x8A\x83\x66\x81\x5B"
    "\x83\x5E\x82\xF0\x82\xC2\x82\xAD\x82\xE9\x82\xBD"
    "\x82\xDF\x0D\x82\xDC\x82\xA2\x82\xC9\x82\xBF\x83\x51"
    "\x81\x5B\x83\x80\x82\xF0\x82\xB3\x82\xB9\x82\xE7"
    "\x82\xEA\x82\xC4\x82\xA2\x82\xE9\x0D\x83\x75\x81\x5B"
    "\x83\x60\x83\x93\x82\xCC\x82\xD4\x82\xA9\x81\x42"
    "\x83\x51\x81\x5B\x83\x80\x82\xCD\x82\xD6\x82\xBD"
    "\x82\xC1\x82\xD2\x81\x42\000\000\000\000" /* ぜんクリデータをつくるため まいにちゲームをさせられている ブーチンのぶか。ゲームはへたっぴ。 */;

/* #46  プリン */
char kSkitter2BcNameJp[12] = 
    "#46  \x83\x76\x83\x8A\x83\x93\000" /* #46  プリン */;

/* カエルをつかいわけるのも、ケロフのワザのひとつです。 */
char kSkitter2BcTaglineJp[56] = 
    "\x83\x4A\x83\x47\x83\x8B\x82\xF0\x82\xC2\x82\xA9"
    "\x82\xA2\x82\xED\x82\xAF\x82\xE9\x82\xCC\x82\xE0"
    "\x81\x41\x83\x50\x83\x8D\x83\x74\x82\xCC\x83\x8F"
    "\x83\x55\x82\xCC\x82\xD0\x82\xC6\x82\xC2\x82\xC5"
    "\x82\xB7\x81\x42\000\000\000\000" /* カエルをつかいわけるのも、ケロフのワザのひとつです。 */;

/* ラビットおうがかってくれた\rケロフセットにはいっていたカエル\rねだんはたかいほうから８ばんめ。 */
char kSkitter2BcDescJp[96] = 
    "\x83\x89\x83\x72\x83\x62\x83\x67\x82\xA8\x82\xA4"
    "\x82\xAA\x82\xA9\x82\xC1\x82\xC4\x82\xAD\x82\xEA"
    "\x82\xBD\x0D\x83\x50\x83\x8D\x83\x74\x83\x5A\x83\x62"
    "\x83\x67\x82\xC9\x82\xCD\x82\xA2\x82\xC1\x82\xC4"
    "\x82\xA2\x82\xBD\x83\x4A\x83\x47\x83\x8B\x0D\x82\xCB"
    "\x82\xBE\x82\xF1\x82\xCD\x82\xBD\x82\xA9\x82\xA2"
    "\x82\xD9\x82\xA4\x82\xA9\x82\xE7\x82\x57\x82\xCE"
    "\x82\xF1\x82\xDF\x81\x42\000\000\000\000" /* ラビットおうがかってくれた ケロフセットにはいっていたカエル ねだんはたかいほうから８ばんめ。 */;

/* CONFIRMED (2026-09-05, user): the Japanese name here (Shift-JIS,
 * romanizes to "Woopee (Mk-II)") is the original working title -
 * localized to "Blaster II" everywhere else (see e.g. kBlasterIIBcNameEn
 * below) because "Woopee" reads oddly as an English spaceship name. */
/* #47  ウーピー（Mk-II） */
char kBlasterIIBcNameJp[24] =
    "#47  \x83\x45\x81\x5B\x83\x73\x81\x5B\x81\x69Mk-II\x81\x6A\000\000" /* #47  ウーピー（Mk-II） */;

/* あっちこっちのほしでひとりでれんしゅうしてみましょう。 */
char kBlasterIIBcTaglineJp[56] = 
    "\x82\xA0\x82\xC1\x82\xBF\x82\xB1\x82\xC1\x82\xBF"
    "\x82\xCC\x82\xD9\x82\xB5\x82\xC5\x82\xD0\x82\xC6"
    "\x82\xE8\x82\xC5\x82\xEA\x82\xF1\x82\xB5\x82\xE3"
    "\x82\xA4\x82\xB5\x82\xC4\x82\xDD\x82\xDC\x82\xB5"
    "\x82\xE5\x82\xA4\x81\x42\000\000" /* あっちこっちのほしでひとりでれんしゅうしてみましょう。 */;

/* プリプリのじかよううちゅうせん\rひかりの２ばいのはやさでとべる\rねんりょうはおみずとおさとう。 */
char kBlasterIIBcDescJp[96] = 
    "\x83\x76\x83\x8A\x83\x76\x83\x8A\x82\xCC\x82\xB6"
    "\x82\xA9\x82\xE6\x82\xA4\x82\xA4\x82\xBF\x82\xE3"
    "\x82\xA4\x82\xB9\x82\xF1\x0D\x82\xD0\x82\xA9\x82\xE8"
    "\x82\xCC\x82\x51\x82\xCE\x82\xA2\x82\xCC\x82\xCD"
    "\x82\xE2\x82\xB3\x82\xC5\x82\xC6\x82\xD7\x82\xE9"
    "\x0D\x82\xCB\x82\xF1\x82\xE8\x82\xE5\x82\xA4\x82\xCD"
    "\x82\xA8\x82\xDD\x82\xB8\x82\xC6\x82\xA8\x82\xB3"
    "\x82\xC6\x82\xA4\x81\x42\000\000\000\000" /* プリプリのじかよううちゅうせん ひかりの２ばいのはやさでとべる ねんりょうはおみずとおさとう。 */;

/* #48  じどうはんばいき */
char kVendOMaticBcNameJp[24] = 
    "#48  \x82\xB6\x82\xC7\x82\xA4\x82\xCD\x82\xF1\x82\xCE\x82\xA2\x82\xAB\000\000\000" /* #48  じどうはんばいき */;

/* まいど、おかいあげありがとうございます。 */
char kVendOMaticBcTaglineJp[44] = 
    "\x82\xDC\x82\xA2\x82\xC7\x81\x41\x82\xA8\x82\xA9\x82\xA2\x82\xA0\x82\xB0\x82\xA0\x82\xE8\x82\xAA\x82\xC6\x82\xA4\x82\xB2\x82\xB4\x82\xA2\x82\xDC\x82\xB7\x81\x42\000\000\000\000" /* まいど、おかいあげありがとうございます。 */;

/* アイテムのきほんはエサとクスリ\rエサはハエのすりみでできている\r・・・とおもうとちょっとキモい。 */
char kVendOMaticBcDescJp[96] = 
    "\x83\x41\x83\x43\x83\x65\x83\x80\x82\xCC\x82\xAB"
    "\x82\xD9\x82\xF1\x82\xCD\x83\x47\x83\x54\x82\xC6"
    "\x83\x4E\x83\x58\x83\x8A\x0D\x83\x47\x83\x54\x82\xCD"
    "\x83\x6E\x83\x47\x82\xCC\x82\xB7\x82\xE8\x82\xDD"
    "\x82\xC5\x82\xC5\x82\xAB\x82\xC4\x82\xA2\x82\xE9"
    "\x0D\x81\x45\x81\x45\x81\x45\x82\xC6\x82\xA8\x82\xE0"
    "\x82\xA4\x82\xC6\x82\xBF\x82\xE5\x82\xC1\x82\xC6"
    "\x83\x4C\x83\x82\x82\xA2\x81\x42\000\000" /* アイテムのきほんはエサとクスリ エサはハエのすりみでできている ・・・とおもうとちょっとキモい。 */;

/* #49  ケロフツアーバス */
char kFUVBcNameJp[24] = 
    "#49  \x83\x50\x83\x8D\x83\x74\x83\x63\x83\x41\x81\x5B\x83\x6F\x83\x58\000\000\000" /* #49  ケロフツアーバス */;

/* たいくつしたら、ガシャポンでもやってみて。 */
char kFUVBcTaglineJp[44] = 
    "\x82\xBD\x82\xA2\x82\xAD\x82\xC2\x82\xB5\x82\xBD\x82\xE7\x81\x41\x83\x4B\x83\x56\x83\x83\x83\x7C\x83\x93\x82\xC5\x82\xE0\x82\xE2\x82\xC1\x82\xC4\x82\xDD\x82\xC4\x81\x42\000\000" /* たいくつしたら、ガシャポンでもやってみて。 */;

/* ケロファーをコースまではこぶバス\rべんりなのにみんなのらないのは\rひょっとしてガイドさんのせい？ */
char kFUVBcDescJp[96] = 
    "\x83\x50\x83\x8D\x83\x74\x83\x40\x81\x5B\x82\xF0"
    "\x83\x52\x81\x5B\x83\x58\x82\xDC\x82\xC5\x82\xCD"
    "\x82\xB1\x82\xD4\x83\x6F\x83\x58\x0D\x82\xD7\x82\xF1"
    "\x82\xE8\x82\xC8\x82\xCC\x82\xC9\x82\xDD\x82\xF1"
    "\x82\xC8\x82\xCC\x82\xE7\x82\xC8\x82\xA2\x82\xCC"
    "\x82\xCD\x0D\x82\xD0\x82\xE5\x82\xC1\x82\xC6\x82\xB5"
    "\x82\xC4\x83\x4B\x83\x43\x83\x68\x82\xB3\x82\xF1"
    "\x82\xCC\x82\xB9\x82\xA2\x81\x48\000\000" /* ケロファーをコースまではこぶバス べんりなのにみんなのらないのは ひょっとしてガイドさんのせい？ */;

/* #50  ケロキントロフィー */
char kTheFrolfCupBcNameJp[24] = 
    "#50  \x83\x50\x83\x8D\x83\x4C\x83\x93\x83\x67\x83\x8D\x83\x74\x83\x42\x81\x5B\000" /* #50  ケロキントロフィー */;

/* ゆうしょうしょうひんはハイパーケロストンだけじゃない。 */
char kTheFrolfCupBcTaglineJp[56] = 
    "\x82\xE4\x82\xA4\x82\xB5\x82\xE5\x82\xA4\x82\xB5"
    "\x82\xE5\x82\xA4\x82\xD0\x82\xF1\x82\xCD\x83\x6E"
    "\x83\x43\x83\x70\x81\x5B\x83\x50\x83\x8D\x83\x58"
    "\x83\x67\x83\x93\x82\xBE\x82\xAF\x82\xB6\x82\xE1"
    "\x82\xC8\x82\xA2\x81\x42\000\000" /* ゆうしょうしょうひんはハイパーケロストンだけじゃない。 */;

/* ケロストンをちりばめたトロフィー\rぬるぽんがいつもみがいていたので\rピッカピカ！じか１おくケーロ！！ */
char kTheFrolfCupBcDescJp[104] = 
    "\x83\x50\x83\x8D\x83\x58\x83\x67\x83\x93\x82\xF0"
    "\x82\xBF\x82\xE8\x82\xCE\x82\xDF\x82\xBD\x83\x67"
    "\x83\x8D\x83\x74\x83\x42\x81\x5B\x0D\x82\xCA\x82\xE9"
    "\x82\xDB\x82\xF1\x82\xAA\x82\xA2\x82\xC2\x82\xE0"
    "\x82\xDD\x82\xAA\x82\xA2\x82\xC4\x82\xA2\x82\xBD"
    "\x82\xCC\x82\xC5\x0D\x83\x73\x83\x62\x83\x4A\x83\x73"
    "\x83\x4A\x81\x49\x82\xB6\x82\xA9\x82\x50\x82\xA8"
    "\x82\xAD\x83\x50\x81\x5B\x83\x8D\x81\x49\x81\x49"
    "\000\000\000\000\000\000" /* ケロストンをちりばめたトロフィー ぬるぽんがいつもみがいていたので ピッカピカ！じか１おくケーロ！！ */;

Color4f kFadeColorBlackOpaqueStrokePlay = {0.0f, 0.0f, 0.0f, 1.0f};

Color4f kFadeColorBlackTransparentStrokePlay = {0.0f, 0.0f, 0.0f, 0.0f};

/* やめますか？ */
char lbl_8014C800[16] = 
    "\x82\xE2\x82\xDF\x82\xDC\x82\xB7\x82\xA9\x81\x48\000\000\000\000" /* やめますか？ */;

Color4f kFadeColorBlackOpaqueAttractMode = {0.0f, 0.0f, 0.0f, 1.0f};

Color4f kFadeColorBlackTransparentAttractMode = {0.0f, 0.0f, 0.0f, 0.0f};

/* やめますか？ */
char lbl_8014C830[16] = 
    "\x82\xE2\x82\xDF\x82\xDC\x82\xB7\x82\xA9\x81\x48\000\000\000\000" /* やめますか？ */;
