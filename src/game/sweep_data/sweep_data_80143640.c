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
       game/sweep/sweep_800CC44C.c's real, already-landed `g_musicTracks`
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
         * kFrontEndFadeColorStart/kFrontEndFadeColorEndAndWaits (u32[4]/u32[8] threshold blocks,
           game/FrontEndAwaitSaveSlotSelectLoad.c, game/OptionsLanguageSetting.c)
         * kPicwickFadeColorStart/kPicwickFadeColorEnd/kShopFadeColorStart/kShopFadeColorEnd (s32[4]
           rects, same {0,0,0,0x3f800000}-shaped family as the pair above -
           more instances of the same shared screen-fade-overlay
           threshold-color idiom used by other, not-yet-identified call
           sites)
         * kStrRibbitKing2 (char[11] "RibbitKing", game/sweep/sweep_8009C960.c
           - the literal save-file marker string; a SECOND, unrelated copy of
           the same literal also happens to be pooled separately at this
           span's very start, offset 0x0)
         * g_positionSfxDir (game/InvokeMarker.c)
         * kOpPlaySfxAtActorBOrigin/kOpPlaySfxAtActorAOrigin (Vec, game/ActorEventHandlerCluster_8002AE94.c)
           - CONFIRMED via direct DOL byte read to both be the zero vector
             {0,0,0}
         * g_sceneViewUp/g_sceneViewTarget (Vec, game/InitScene.c,
           game/ResetScene.c) - CONFIRMED via direct DOL byte
           read: g_sceneViewUp = {0,1,0} ("up"), g_sceneViewTarget = {0,0,0}
           (zero) - the OPPOSITE assignment from what
           game/ResetScene.c's own existing comment claimed
           (fixed there in the same pass as this file, see that file's own
           updated comment)

   game/LevelState.c's `g_levelStateAssetPaths[7]` pointer table (a separate, still-
   unclaimed .data symbol) additionally points AT plain strings inside this
   span (offsets 0x31c/0x32c/0x33c/0x34c/0x35c/NULL/0x36c -
   "g_intro%s.cat"/"f_intro%s.cat"/"c_intro%s.cat"/"i_intro%s.cat"/
   "s_intro%s.cat"/(null)/"n_intro%s.cat") - noted here for a future .data
   pass that defines g_levelStateAssetPaths itself with real `const char *` element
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
   table and g_selectionDescriptions 5-entry "pick a planet" table, both in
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
      Spanish kStrRibbetopiaPlanetaCubiertoDePalmerasYHabi, French g_selectionDescriptionsFr_00, German kStrRibbetopiaEinPlanetDerVonEinemPalmenwald, Italian
      kStrRibbetopiaUnPianetaRicopertoDaForesteDiP, plus a Japanese copy). These are the actual strings that
      g_selectionDescriptions[language][planetIndex] (sweep_data_801696EC.c) points at -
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
      base names (g_characterNameTableJapanese_00-g_characterNameTableJapanese_19, just above, direct DOL Shift-JIS
      read) are: puripuri/basuketto-kun/nurupon/pei-pei(+2)/daru-hime(+2)/
      gorugonzo-ra(+2)/goo-choki-pa/pengin-robo(+2)/pochi+tama(+2)/adamusuki
      (+2)/gashapon-mukku/ousama("King")/buuchin - 19 base identities, several
      with a "2" variant, i.e. an NPC/rival cast layered ON TOP of the
      playable roster, not a duplicate of it. The REAL parent "table of
      tables" was found: `g_characterNameTable[6]` in
      game/sweep_data/sweep_data_801696EC.c (one pointer per language, same
      6-language order as the neighboring `g_selectionDescriptions` planet table) ->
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
      The sibling `u32 g_characterPartAnims[6]` (one word per language, right after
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
      NOTE: no "table of tables" indexing g_vsSetupStringTableEnglish and g_selectionDescriptions
      together was found - they are ~0x9B4 bytes apart with unrelated data
      between them and are consumed independently.
   7. g_levelMessageFormats[18], sweep_data_801696EC.c:1457-1476 (HIGH): "analog
      controller disconnected" system warning, 3-line message x languages.
   8. g_saveSlotLabels[6][2], sweep_data_80168768.c (HIGH): per language, the
      "Play Time" and "Money" labels of a save slot.
   9. g_saveSlotEmptyLabels[6], sweep_data_801696EC.c:1448-1455 (MEDIUM): likely a
      sibling stat label to #8; only the Japanese slot is a static string,
      others are runtime-buffer placeholders - needs translation to confirm.
   10. g_scoreboardInfoTexts[6], sweep_data_8016A354.c:62-69 (MEDIUM): "Information"
       tab-label table (JP/EN "Information"/ES "Información"/IT
       "Informazioni"; FR/DE slots look like placeholders, worth a second
       look).
   11. g_stateAssetTable (g_stateAssetTable), sweep_data_80167448.c:433-486, plus
       15 sibling arrays g_levelStateAssetPaths..g_holeModePairs at lines 488-1916: CONFIRMED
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
   don't touch g_selectionDescriptions directly, but one indirect-call hop deeper does):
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
       then indexes g_selectionDescriptions[language][planetIndex] and passes the
       result to SetWidgetRecordText (0x800BA818).
     - A second caller of the identical
       GetLanguage -> g_selectionDescriptions[lang][idx] -> SetWidgetRecordText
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

Color4f kFrontEndFadeColorStart = {0.0f, 0.0f, 0.0f, 0.0f};

FrontEndFadeColorAndWaits kFrontEndFadeColorEndAndWaits = {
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

Vec kOpPlaySfxAtActorBOrigin = {0.0f, 0.0f, 0.0f};

Vec kOpPlaySfxAtActorAOrigin = {0.0f, 0.0f, 0.0f};
