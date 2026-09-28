/* Honest mechanical claim, part of a systematic pass over the large
   0x8016A5F8-0x80258A10 unclaimed .data span (see kero project notes for the
   full investigation writeup). Every byte range and size below comes
   directly from decomp-toolkit's own real relocation-based symbol inference
   (dtk emits a genuine error, "ends within symbol 'lbl_ADDR'", when a
   splits.txt boundary tries to cut through one of these - the same
   authoritative signal used to derive every boundary here); every byte
   value is extracted verbatim from the retail DOL (orig/GKREB2/sys/main.dol);
   and every POINTER field below is a REAL cross-reference, confirmed by
   reading the exact relocation entries (target symbol + addend) dtk itself
   generates for this range - not a guessed address. Many of these point at
   already-decompiled, real-named project functions (a genuine, high-
   confidence "this table dispatches to X" finding); others point at
   addresses inside this same still-mostly-unclaimed .data span, or into the
   separately still-unclaimed .rodata/.sdata2 spans (referenced here via a
   plain `extern u8 name[];` - the auto-generated blob object for whichever
   span currently owns that address exports it under this exact name, the
   same mechanism this project's own already-decompiled dolphin/os code
   already relies on for not-yet-claimed cross-references).

   What is NOT yet known for most symbols here is real field-level C
   struct/semantics beyond "this byte range is a symbol, these specific
   words are pointers to X" - each is claimed as an honest struct of opaque
   byte-array spans plus real typed pointer fields, rather than guessed at.
   A future pass should replace these with real named struct types as more
   content is understood - see the parent investigation notes for known
   clues (repeating strides, string/float content spotted during the
   initial survey, the real function names already surfaced here). */

/* FOLLOW-UP PASS (mechanical struct-array conversion): several of the flat,
   individually-numbered `pN`/`bN` field lists below actually turned out to be
   a real repeating record shape - the SAME (pointer, fixed-size byte blob)
   pair occurring 3+ times in a row with an EXACTLY matching blob size each
   time (dtk's own relocation boundaries are what expose the repeat; this
   isn't guessed). Those runs were rewritten from N separately-numbered flat
   fields into a real `struct { void* ptr; u8 data[SIZE]; } entries[N];`
   array - same bytes, same layout (C guarantees identical struct offsets
   whether you write N flat copies of a field sequence or one array of it),
   but now honestly typed as a real repeating array instead of an ad-hoc pile
   of unrelated-looking numbered fields. Any run shorter than 3, or with a
   mismatched blob size partway through, was deliberately left as individual
   fields rather than guessed at - see the parent investigation notes for the
   detection method (exact-size-match streak, verified byte-for-byte via a
   self-consistency check against the original field/value sequence before
   ever touching the file). The blob CONTENTS inside `data[SIZE]` are still
   opaque (real bytes, unconfirmed semantic meaning) except where a specific
   struct's own comment says otherwise - this pass only recovers the ARRAY
   SHAPE, not full field semantics. */

#include <dolphin/types.h>
#include <dolphin/gx.h>
#include "game/AllocActor.h"
#include "game/PadTriggerPopup.h"
#include "game/LanguageStringTables.h"
#include "game/DrawAlternatingQuadStream.h"
#include "game/DrawAlternatingTriStream.h"
#include "game/DrawAscendingQuadStream.h"
#include "game/DrawAscendingTriStream.h"
#include "game/DrawDescendingQuadStream.h"
#include "game/DrawDoubledQuadStream.h"
#include "game/DrawDoubledTriStream.h"
#include "game/DrawQuadrupledQuadStream.h"
#include "game/DrawQuadrupledQuadStream2.h"
#include "game/DrawQuadrupledTriStream.h"
#include "game/DrawQuadrupledTriStream2.h"
#include "game/DrawQuintupledQuadStream.h"
#include "game/DrawQuintupledQuadStream2.h"
#include "game/DrawQuintupledTriStream.h"
#include "game/DrawQuintupledTriStream2.h"
#include "game/DrawSextupledQuadStream.h"
#include "game/DrawSextupledTriStream.h"
#include "game/DrawSparseQuadStream.h"
#include "game/DrawSparseTriStream.h"
#include "game/DrawTripledQuadStream.h"
#include "game/DrawTripledSmallQuadStream.h"
#include "game/DrawTripledSmallQuadStream2.h"
#include "game/DrawTripledTriStream.h"
#include "game/DrawUnrolledDescendingTriStream.h"
#include "game/DrawUnrolledDoubledQuadStream.h"
#include "game/DrawUnrolledDoubledTriStream.h"
#include "game/DrawUnrolledTripledSmallTriStream.h"
#include "game/DrawUnrolledTripledSmallTriStream2.h"
#include "game/ReturnThirdArg.h"
#include "game/ReturnThirdArg10.h"
#include "game/ReturnThirdArg11.h"
#include "game/ReturnThirdArg12.h"
#include "game/ReturnThirdArg13.h"
#include "game/ReturnThirdArg14.h"
#include "game/ReturnThirdArg15.h"
#include "game/ReturnThirdArg16.h"
#include "game/ReturnThirdArg17.h"
#include "game/ReturnThirdArg18.h"
#include "game/ReturnThirdArg19.h"
#include "game/ReturnThirdArg2.h"
#include "game/ReturnThirdArg20.h"
#include "game/ReturnThirdArg21.h"
#include "game/ReturnThirdArg22.h"
#include "game/ReturnThirdArg23.h"
#include "game/ReturnThirdArg24.h"
#include "game/ReturnThirdArg25.h"
#include "game/ReturnThirdArg26.h"
#include "game/ReturnThirdArg27.h"
#include "game/ReturnThirdArg28.h"
#include "game/ReturnThirdArg29.h"
#include "game/ReturnThirdArg3.h"
#include "game/ReturnThirdArg30.h"
#include "game/ReturnThirdArg31.h"
#include "game/ReturnThirdArg32.h"
#include "game/ReturnThirdArg33.h"
#include "game/ReturnThirdArg34.h"
#include "game/ReturnThirdArg35.h"
#include "game/ReturnThirdArg36.h"
#include "game/ReturnThirdArg37.h"
#include "game/ReturnThirdArg38.h"
#include "game/ReturnThirdArg39.h"
#include "game/ReturnThirdArg4.h"
#include "game/ReturnThirdArg40.h"
#include "game/ReturnThirdArg5.h"
#include "game/ReturnThirdArg6.h"
#include "game/ReturnThirdArg7.h"
#include "game/ReturnThirdArg8.h"
#include "game/ReturnThirdArg9.h"
#include "game/Nop_80059F54.h"
#include "game/Nop_80083198.h"
#include "game/Nop_80083CBC.h"
#include "game/Nop_800AAB18.h"
#include "game/Nop_800AB218.h"
#include "game/WidgetRecord.h"
#include "game/Nop_800B9C20.h"
#include "game/Nop_800B9C24.h"
#include "game/Nop_800B9C28.h"
#include "game/Nop_800BE6B8.h"
#include "game/Nop_800BEB88.h"
#include "game/sweep_data/UpdateMusicStreamState.h"
#include "game/sweep_data/fn_80032EF8.h"
#include "game/sweep_data/fn_80037D54.h"
#include "game/sweep_data/fn_8003851C.h"
#include "game/sweep_data/fn_800391DC.h"
#include "game/sweep_data/fn_8003BC88.h"
#include "game/sweep_data/fn_8003C4A0.h"
#include "game/sweep_data/fn_8003CEA4.h"
#include "game/sweep_data/fn_8003DC4C.h"
#include "game/sweep_data/fn_80042B18.h"
#include "game/sweep_data/fn_8004838C.h"
#include "game/sweep_data/fn_8004A6A4.h"
#include "game/sweep_data/fn_8004D2A0.h"
#include "game/sweep_data/fn_8004FA60.h"
#include "game/sweep_data/fn_8004FEB8.h"
#include "game/sweep_data/fn_80050B00.h"
#include "game/sweep_data/fn_80055290.h"
#include "game/sweep_data/fn_800556EC.h"
#include "game/sweep_data/fn_80055D38.h"
#include "game/sweep_data/fn_800561B0.h"
#include "game/sweep_data/fn_800566CC.h"
#include "game/sweep_data/fn_80059F58.h"
#include "game/sweep_data/fn_8005FBEC.h"
#include "game/sweep_data/fn_800619FC.h"
#include "game/sweep_data/fn_80062008.h"
#include "game/sweep_data/fn_800690F0.h"
#include "game/sweep_data/fn_80077818.h"
#include "game/sweep_data/fn_800786C8.h"
#include "game/sweep_data/fn_8007C4D4.h"
#include "game/sweep_data/fn_80082ECC.h"
#include "game/sweep_data/fn_800831D0.h"
#include "game/sweep_data/fn_80083794.h"
#include "game/sweep_data/fn_80083CC0.h"
#include "game/sweep_data/fn_8008F4C8.h"
#include "game/fn_800AA430.h"
#include "game/fn_800AA480.h"
#include "game/fn_800AA4D4.h"
#include "game/fn_800AA528.h"
#include "game/fn_800AA57C.h"
#include "game/fn_800AA5C4.h"
#include "game/fn_800AA610.h"
#include "game/fn_800AA65C.h"
#include "game/sweep_data/fn_800AAB1C.h"
#include "game/sweep_data/fn_800AB21C.h"
#include "game/sweep_data/fn_800AB738.h"
#include "game/CardWorkerThread.h"
#include "game/PoolNodeReleaseHook.h"
#include "game/DrawWidgetGlyphGrid.h"
#include "game/AdvanceMessageTypewriter.h"
#include "game/sweep_data/fn_800BDDA4.h"
#include "game/sweep_data/fn_800BDE9C.h"
#include "game/sweep_data/fn_800BDF60.h"
#include "game/sweep_data/fn_800BDFC0.h"
#include "game/sweep_data/fn_800BE088.h"
#include "game/sweep_data/fn_800BE17C.h"
#include "game/sweep_data/fn_800BE398.h"
#include "game/sweep_data/fn_800BE478.h"
#include "game/sweep_data/fn_800BE6BC.h"
#include "game/DrawScoreboardMessageText.h"
#include "game/fn_800BCF70.h"
#include "game/CurveKey.h"
#include "game/sweep_data/sweep_data_80143640.h"

#pragma force_active on

/* In lbl_8024DD0C and lbl_8024F764, `groupId` is the last key frame of each
   4-key array it points at; single-key arrays have frame 0. */


/* Real element type, not a guess: every one of these 19 externs is defined
   as `CurveKey name[N]` in sibling file sweep_data_802431C4.c
   (which owns the 0x8024A638-0x8024B088 range immediately preceding this
   file), using the exact same record shape confirmed independently in this
   file's own top comment. Declaring the real element type here (instead of
   plain `u8[]`) lets this file's own wrapper-table `ptr0` fields point at
   them with a real `CurveKey*` type instead of `void*`. */
extern CurveKey lbl_8024A638[];
extern CurveKey lbl_8024A664[];
extern CurveKey lbl_8024A714[];
extern CurveKey lbl_8024A874[];
extern CurveKey lbl_8024A7C4[];
extern CurveKey lbl_8024A924[];
extern CurveKey lbl_8024A950[];
extern CurveKey lbl_8024AA00[];
extern CurveKey lbl_8024AB60[];
extern CurveKey lbl_8024AAB0[];
extern CurveKey lbl_8024AC10[];
extern CurveKey lbl_8024AC3C[];
extern CurveKey lbl_8024ACEC[];
extern CurveKey lbl_8024AE4C[];
extern CurveKey lbl_8024AD9C[];
extern CurveKey lbl_8024AEFC[];
extern CurveKey lbl_8024AF28[];
extern CurveKey lbl_8024AFD8[];
extern CurveKey lbl_8024B088[];
extern u8 lbl_8029EFA0[];
extern u8 lbl_8029EFA8[];
extern u8 lbl_8029EFB0[];
extern u8 lbl_8029EFB8[];
extern u8 lbl_8029EFC0[];
extern u8 lbl_8029EFC8[];
extern u8 lbl_8029EFD0[];
extern u8 lbl_8029EFD8[];
extern u8 lbl_8029EFE0[];
extern u8 lbl_8029EFE8[];
extern u8 lbl_8029EFF0[];
extern u8 lbl_8029EFF8[];
extern u8 lbl_8029F000[];
extern u8 lbl_8029F008[];
extern u8 lbl_8029F010[];
extern u8 lbl_8029F014[];
extern u8 lbl_8029F018[];
extern u8 lbl_8029F01C[];
extern u8 lbl_8029F020[];
extern u8 lbl_8029F028[];
extern u8 lbl_8029F030[];
extern u8 lbl_8029F038[];
extern u8 lbl_8029F040[];
extern u8 lbl_8029F048[];
extern u8 lbl_8029F050[];
extern u8 lbl_8029F058[];
extern u8 lbl_8029F060[];
extern u8 lbl_8029F068[];
extern u8 lbl_8029F070[];
extern u8 lbl_8029F078[];
extern u8 lbl_8029F080[];
extern u8 lbl_8029F088[];
extern u8 lbl_8029F090[];
extern u8 lbl_8029F098[];
extern u8 lbl_8029F0A0[];
extern u8 lbl_8029F0A8[];
extern u8 lbl_8029F0B0[];
extern u8 lbl_8029F0B8[];
extern u8 lbl_8029F0C0[];
extern u8 lbl_8029F0C8[];
extern u8 lbl_8029F0D0[];
extern u8 lbl_8029F0D8[];
extern u8 lbl_8029F0E0[];
extern u8 lbl_8029F0E8[];
extern u8 lbl_8029F0F0[];
extern u8 lbl_8029F0F8[];
extern u8 lbl_8029F100[];
extern char kScooterBcNameIt[];
extern char kScooterBcTaglineIt[];
extern char kScooterBcDescIt[];
extern char kPicwickBcNameIt[];
extern char kPicwickBcTaglineIt[];
extern char kPicwickBcDescIt[];
extern char kPanPan1BcNameIt[];
extern char kPanPan1BcTaglineIt[];
extern char kPanPan1BcDescIt[];
extern char kPanPan2BcNameIt[];
extern char kPanPan2BcTaglineIt[];
extern char kPanPan2BcDescIt[];
extern char kPrincessTippi1BcNameIt[];
extern char kPrincessTippi1BcTaglineIt[];
extern char kPrincessTippi1BcDescIt[];
extern char kPrincessTippi2BcNameIt[];
extern char kPrincessTippi2BcTaglineIt[];
extern char kPrincessTippi2BcDescIt[];
extern char kKosmo1BcNameIt[];
extern char kKosmo1BcTaglineIt[];
extern char kKosmo1BcDescIt[];
extern char kKosmo2BcNameIt[];
extern char kKosmo2BcTaglineIt[];
extern char kKosmo2BcDescIt[];
extern char kSirWaddlelot1BcNameIt[];
extern char kSirWaddlelot1BcTaglineIt[];
extern char kSirWaddlelot1BcDescIt[];
extern char kSirWaddlelot2BcNameIt[];
extern char kSirWaddlelot2BcTaglineIt[];
extern char kSirWaddlelot2BcDescIt[];
extern char kSparkyWhoosh1BcNameIt[];
extern char kSparkyWhoosh1BcTaglineIt[];
extern char kSparkyWhoosh1BcDescIt[];
extern char kSparkyWhoosh2BcNameIt[];
extern char kSparkyWhoosh2BcTaglineIt[];
extern char kSparkyWhoosh2BcDescIt[];
extern char kLunk1BcNameIt[];
extern char kLunk1BcTaglineIt[];
extern char kLunk1BcDescIt[];
extern char kLunk2BcNameIt[];
extern char kLunk2BcTaglineIt[];
extern char kLunk2BcDescIt[];
extern char kPappyBcNameIt[];
extern char kPappyBcTaglineIt[];
extern char kPappyBcDescIt[];
extern char kPepePappyPapooBcNameIt[];
extern char kPepePappyPapooBcTaglineIt[];
extern char kPepePappyPapooBcDescIt[];
extern char kGumbahGooBcNameIt[];
extern char kGumbahGooBcTaglineIt[];
extern char kGumbahGooBcDescIt[];
extern char kBubbleBcNameIt[];
extern char kBubbleBcTaglineIt[];
extern char kBubbleBcDescIt[];
extern char kFlyBcNameIt[];
extern char kFlyBcTaglineIt[];
extern char kFlyBcDescIt[];
extern char kSpiderWebBcNameIt[];
extern char kSpiderWebBcTaglineIt[];
extern char kSpiderWebBcDescIt[];
extern char kSnakeBcNameIt[];
extern char kSnakeBcTaglineIt[];
extern char kSnakeBcDescIt[];
extern char kDinoBirdBcNameIt[];
extern char kDinoBirdBcTaglineIt[];
extern char kDinoBirdBcDescIt[];
extern char kFrogLauncherBcNameIt[];
extern char kFrogLauncherBcTaglineIt[];
extern char kFrogLauncherBcDescIt[];
extern char kSalamanderBcNameIt[];
extern char kSalamanderBcTaglineIt[];
extern char kSalamanderBcDescIt[];
extern char kBlizzardMonsterBcNameIt[];
extern char kBlizzardMonsterBcTaglineIt[];
extern char kBlizzardMonsterBcDescIt[];
extern char kTinyTeesBcNameIt[];
extern char kTinyTeesBcTaglineIt[];
extern char kTinyTeesBcDescIt[];
extern char kChompBcNameIt[];
extern char kChompBcTaglineIt[];
extern char kChompBcDescIt[];
extern char kBlackHoleBcNameIt[];
extern char kBlackHoleBcTaglineIt[];
extern char kBlackHoleBcDescIt[];
extern char kWoollyBcNameIt[];
extern char kWoollyBcTaglineIt[];
extern char kWoollyBcDescIt[];
extern char kSlimiesBcNameIt[];
extern char kSlimiesBcTaglineIt[];
extern char kSlimiesBcDescIt[];
extern char kDropsieBcNameIt[];
extern char kDropsieBcTaglineIt[];
extern char kDropsieBcDescIt[];
extern char kBubbleGhostBcNameIt[];
extern char kBubbleGhostBcTaglineIt[];
extern char kBubbleGhostBcDescIt[];
extern char kSmushyBcNameIt[];
extern char kSmushyBcTaglineIt[];
extern char kSmushyBcDescIt[];
extern char kUFOBcNameIt[];
extern char kUFOBcTaglineIt[];
extern char kUFOBcDescIt[];
extern char kBubbleTowerBcNameIt[];
extern char kBubbleTowerBcTaglineIt[];
extern char kBubbleTowerBcDescIt[];
extern char kCloudBcNameIt[];
extern char kCloudBcTaglineIt[];
extern char kCloudBcDescIt[];
extern char kFrozoBcNameIt[];
extern char kFrozoBcTaglineIt[];
extern char kFrozoBcDescIt[];
extern char kFlyingWhaleBcNameIt[];
extern char kFlyingWhaleBcTaglineIt[];
extern char kFlyingWhaleBcDescIt[];
extern char kBombBcNameIt[];
extern char kBombBcTaglineIt[];
extern char kBombBcDescIt[];
extern char kClodBcNameIt[];
extern char kClodBcTaglineIt[];
extern char kClodBcDescIt[];
extern char kSluggyBcNameIt[];
extern char kSluggyBcTaglineIt[];
extern char kSluggyBcDescIt[];
extern char kKingBcNameIt[];
extern char kKingBcTaglineIt[];
extern char kKingBcDescIt[];
extern char kChamberlainsBcNameIt[];
extern char kChamberlainsBcTaglineIt[];
extern char kChamberlainsBcDescIt[];
extern char kCaptainOinkaBcNameIt[];
extern char kCaptainOinkaBcTaglineIt[];
extern char kCaptainOinkaBcDescIt[];
extern char kSnorkBcNameIt[];
extern char kSnorkBcTaglineIt[];
extern char kSnorkBcDescIt[];
extern char kSkitter2BcNameIt[];
extern char kSkitter2BcTaglineIt[];
extern char kSkitter2BcDescIt[];
extern char kBlasterIIBcNameIt[];
extern char kBlasterIIBcTaglineIt[];
extern char kBlasterIIBcDescIt[];
extern char kVendOMaticBcNameIt[];
extern char kVendOMaticBcTaglineIt[];
extern char kVendOMaticBcDescIt[];
extern char kFUVBcNameIt[];
extern char kFUVBcTaglineIt[];
extern char kFUVBcDescIt[];
extern char kTheFrolfCupBcNameIt[];
extern char kTheFrolfCupBcTaglineIt[];
extern char kTheFrolfCupBcDescIt[];
extern char kScooterBcNameDe[];
extern char kScooterBcTaglineDe[];
extern char kScooterBcDescDe[];
extern char kPicwickBcNameDe[];
extern char kPicwickBcTaglineDe[];
extern char kPicwickBcDescDe[];
extern char kPanPan1BcNameDe[];
extern char kPanPan1BcTaglineDe[];
extern char kPanPan1BcDescDe[];
extern char kPanPan2BcNameDe[];
extern char kPanPan2BcTaglineDe[];
extern char kPanPan2BcDescDe[];
extern char kPrincessTippi1BcNameDe[];
extern char kPrincessTippi1BcTaglineDe[];
extern char kPrincessTippi1BcDescDe[];
extern char kPrincessTippi2BcNameDe[];
extern char kPrincessTippi2BcTaglineDe[];
extern char kPrincessTippi2BcDescDe[];
extern char kKosmo1BcNameDe[];
extern char kKosmo1BcTaglineDe[];
extern char kKosmo1BcDescDe[];
extern char kKosmo2BcNameDe[];
extern char kKosmo2BcTaglineDe[];
extern char kKosmo2BcDescDe[];
extern char kSirWaddlelot1BcNameDe[];
extern char kSirWaddlelot1BcTaglineDe[];
extern char kSirWaddlelot1BcDescDe[];
extern char kSirWaddlelot2BcNameDe[];
extern char kSirWaddlelot2BcTaglineDe[];
extern char kSirWaddlelot2BcDescDe[];
extern char kSparkyWhoosh1BcNameDe[];
extern char kSparkyWhoosh1BcTaglineDe[];
extern char kSparkyWhoosh1BcDescDe[];
extern char kSparkyWhoosh2BcNameDe[];
extern char kSparkyWhoosh2BcTaglineDe[];
extern char kSparkyWhoosh2BcDescDe[];
extern char kLunk1BcNameDe[];
extern char kLunk1BcTaglineDe[];
extern char kLunk1BcDescDe[];
extern char kLunk2BcNameDe[];
extern char kLunk2BcTaglineDe[];
extern char kLunk2BcDescDe[];
extern char kPappyBcNameDe[];
extern char kPappyBcTaglineDe[];
extern char kPappyBcDescDe[];
extern char kPepePappyPapooBcNameDe[];
extern char kPepePappyPapooBcTaglineDe[];
extern char kPepePappyPapooBcDescDe[];
extern char kGumbahGooBcNameDe[];
extern char kGumbahGooBcTaglineDe[];
extern char kGumbahGooBcDescDe[];
extern char kBubbleBcNameDe[];
extern char kBubbleBcTaglineDe[];
extern char kBubbleBcDescDe[];
extern char kFlyBcNameDe[];
extern char kFlyBcTaglineDe[];
extern char kFlyBcDescDe[];
extern char kSpiderWebBcNameDe[];
extern char kSpiderWebBcTaglineDe[];
extern char kSpiderWebBcDescDe[];
extern char kSnakeBcNameDe[];
extern char kSnakeBcTaglineDe[];
extern char kSnakeBcDescDe[];
extern char kDinoBirdBcNameDe[];
extern char kDinoBirdBcTaglineDe[];
extern char kDinoBirdBcDescDe[];
extern char kFrogLauncherBcNameDe[];
extern char kFrogLauncherBcTaglineDe[];
extern char kFrogLauncherBcDescDe[];
extern char kSalamanderBcNameDe[];
extern char kSalamanderBcTaglineDe[];
extern char kSalamanderBcDescDe[];
extern char kBlizzardMonsterBcNameDe[];
extern char kBlizzardMonsterBcTaglineDe[];
extern char kBlizzardMonsterBcDescDe[];
extern char kTinyTeesBcNameDe[];
extern char kTinyTeesBcTaglineDe[];
extern char kTinyTeesBcDescDe[];
extern char kChompBcNameDe[];
extern char kChompBcTaglineDe[];
extern char kChompBcDescDe[];
extern char kBlackHoleBcNameDe[];
extern char kBlackHoleBcTaglineDe[];
extern char kBlackHoleBcDescDe[];
extern char kWoollyBcNameDe[];
extern char kWoollyBcTaglineDe[];
extern char kWoollyBcDescDe[];
extern char kSlimiesBcNameDe[];
extern char kSlimiesBcTaglineDe[];
extern char kSlimiesBcDescDe[];
extern char kDropsieBcNameDe[];
extern char kDropsieBcTaglineDe[];
extern char kDropsieBcDescDe[];
extern char kBubbleGhostBcNameDe[];
extern char kBubbleGhostBcTaglineDe[];
extern char kBubbleGhostBcDescDe[];
extern char kSmushyBcNameDe[];
extern char kSmushyBcTaglineDe[];
extern char kSmushyBcDescDe[];
extern char kUFOBcNameDe[];
extern char kUFOBcTaglineDe[];
extern char kUFOBcDescDe[];
extern char kBubbleTowerBcNameDe[];
extern char kBubbleTowerBcTaglineDe[];
extern char kBubbleTowerBcDescDe[];
extern char kCloudBcNameDe[];
extern char kCloudBcTaglineDe[];
extern char kCloudBcDescDe[];
extern char kFrozoBcNameDe[];
extern char kFrozoBcTaglineDe[];
extern char kFrozoBcDescDe[];
extern char kFlyingWhaleBcNameDe[];
extern char kFlyingWhaleBcTaglineDe[];
extern char kFlyingWhaleBcDescDe[];
extern char kBombBcNameDe[];
extern char kBombBcTaglineDe[];
extern char kBombBcDescDe[];
extern char kClodBcNameDe[];
extern char kClodBcTaglineDe[];
extern char kClodBcDescDe[];
extern char kSluggyBcNameDe[];
extern char kSluggyBcTaglineDe[];
extern char kSluggyBcDescDe[];
extern char kKingBcNameDe[];
extern char kKingBcTaglineDe[];
extern char kKingBcDescDe[];
extern char kChamberlainsBcNameDe[];
extern char kChamberlainsBcTaglineDe[];
extern char kChamberlainsBcDescDe[];
extern char kCaptainOinkaBcNameDe[];
extern char kCaptainOinkaBcTaglineDe[];
extern char kCaptainOinkaBcDescDe[];
extern char kSnorkBcNameDe[];
extern char kSnorkBcTaglineDe[];
extern char kSnorkBcDescDe[];
extern char kSkitter2BcNameDe[];
extern char kSkitter2BcTaglineDe[];
extern char kSkitter2BcDescDe[];
extern char kBlasterIIBcNameDe[];
extern char kBlasterIIBcTaglineDe[];
extern char kBlasterIIBcDescDe[];
extern char kVendOMaticBcNameDe[];
extern char kVendOMaticBcTaglineDe[];
extern char kVendOMaticBcDescDe[];
extern char kFUVBcNameDe[];
extern char kFUVBcTaglineDe[];
extern char kFUVBcDescDe[];
extern char kTheFrolfCupBcNameDe[];
extern char kTheFrolfCupBcTaglineDe[];
extern char kTheFrolfCupBcDescDe[];
extern char kScooterBcNameEn[];
extern char kScooterBcTaglineEn[];
extern char kScooterBcDescEn[];
extern char kPicwickBcNameEn[];
extern char kPicwickBcTaglineEn[];
extern char kPicwickBcDescEn[];
extern char kPanPan1BcNameEn[];
extern char kPanPan1BcTaglineEn[];
extern char kPanPan1BcDescEn[];
extern char kPanPan2BcNameEn[];
extern char kPanPan2BcTaglineEn[];
extern char kPanPan2BcDescEn[];
extern char kPrincessTippi1BcNameEn[];
extern char kPrincessTippi1BcTaglineEn[];
extern char kPrincessTippi1BcDescEn[];
extern char kPrincessTippi2BcNameEn[];
extern char kPrincessTippi2BcTaglineEn[];
extern char kPrincessTippi2BcDescEn[];
extern char kKosmo1BcNameEn[];
extern char kKosmo1BcTaglineEn[];
extern char kKosmo1BcDescEn[];
extern char kKosmo2BcNameEn[];
extern char kKosmo2BcTaglineEn[];
extern char kKosmo2BcDescEn[];
extern char kSirWaddlelot1BcNameEn[];
extern char kSirWaddlelot1BcTaglineEn[];
extern char kSirWaddlelot1BcDescEn[];
extern char kSirWaddlelot2BcNameEn[];
extern char kSirWaddlelot2BcTaglineEn[];
extern char kSirWaddlelot2BcDescEn[];
extern char kSparkyWhoosh1BcNameEn[];
extern char kSparkyWhoosh1BcTaglineEn[];
extern char kSparkyWhoosh1BcDescEn[];
extern char kSparkyWhoosh2BcNameEn[];
extern char kSparkyWhoosh2BcTaglineEn[];
extern char kSparkyWhoosh2BcDescEn[];
extern char kLunk1BcNameEn[];
extern char kLunk1BcTaglineEn[];
extern char kLunk1BcDescEn[];
extern char kLunk2BcNameEn[];
extern char kLunk2BcTaglineEn[];
extern char kLunk2BcDescEn[];
extern char kPappyBcNameEn[];
extern char kPappyBcTaglineEn[];
extern char kPappyBcDescEn[];
extern char kPepePappyPapooBcNameEn[];
extern char kPepePappyPapooBcTaglineEn[];
extern char kPepePappyPapooBcDescEn[];
extern char kGumbahGooBcNameEn[];
extern char kGumbahGooBcTaglineEn[];
extern char kGumbahGooBcDescEn[];
extern char kBubbleBcNameEn[];
extern char kBubbleBcTaglineEn[];
extern char kBubbleBcDescEn[];
extern char kFlyBcNameEn[];
extern char kFlyBcTaglineEn[];
extern char kFlyBcDescEn[];
extern char kSpiderWebBcNameEn[];
extern char kSpiderWebBcTaglineEn[];
extern char kSpiderWebBcDescEn[];
extern char kSnakeBcNameEn[];
extern char kSnakeBcTaglineEn[];
extern char kSnakeBcDescEn[];
extern char kDinoBirdBcNameEn[];
extern char kDinoBirdBcTaglineEn[];
extern char kDinoBirdBcDescEn[];
extern char kFrogLauncherBcNameEn[];
extern char kFrogLauncherBcTaglineEn[];
extern char kFrogLauncherBcDescEn[];
extern char kSalamanderBcNameEn[];
extern char kSalamanderBcTaglineEn[];
extern char kSalamanderBcDescEn[];
extern char kBlizzardMonsterBcNameEn[];
extern char kBlizzardMonsterBcTaglineEn[];
extern char kBlizzardMonsterBcDescEn[];
extern char kTinyTeesBcNameEn[];
extern char kTinyTeesBcTaglineEn[];
extern char kTinyTeesBcDescEn[];
extern char kChompBcNameEn[];
extern char kChompBcTaglineEn[];
extern char kChompBcDescEn[];
extern char kBlackHoleBcNameEn[];
extern char kBlackHoleBcTaglineEn[];
extern char kBlackHoleBcDescEn[];
extern char kWoollyBcNameEn[];
extern char kWoollyBcTaglineEn[];
extern char kWoollyBcDescEn[];
extern char kSlimiesBcNameEn[];
extern char kSlimiesBcTaglineEn[];
extern char kSlimiesBcDescEn[];
extern char kDropsieBcNameEn[];
extern char kDropsieBcTaglineEn[];
extern char kDropsieBcDescEn[];
extern char kBubbleGhostBcNameEn[];
extern char kBubbleGhostBcTaglineEn[];
extern char kBubbleGhostBcDescEn[];
extern char kSmushyBcNameEn[];
extern char kSmushyBcTaglineEn[];
extern char kSmushyBcDescEn[];
extern char kUFOBcNameEn[];
extern char kUFOBcTaglineEn[];
extern char kUFOBcDescEn[];
extern char kBubbleTowerBcNameEn[];
extern char kBubbleTowerBcTaglineEn[];
extern char kBubbleTowerBcDescEn[];
extern char kCloudBcNameEn[];
extern char kCloudBcTaglineEn[];
extern char kCloudBcDescEn[];
extern char kFrozoBcNameEn[];
extern char kFrozoBcTaglineEn[];
extern char kFrozoBcDescEn[];
extern char kFlyingWhaleBcNameEn[];
extern char kFlyingWhaleBcTaglineEn[];
extern char kFlyingWhaleBcDescEn[];
extern char kBombBcNameEn[];
extern char kBombBcTaglineEn[];
extern char kBombBcDescEn[];
extern char kClodBcNameEn[];
extern char kClodBcTaglineEn[];
extern char kClodBcDescEn[];
extern char kSluggyBcNameEn[];
extern char kSluggyBcTaglineEn[];
extern char kSluggyBcDescEn[];
extern char kKingBcNameEn[];
extern char kKingBcTaglineEn[];
extern char kKingBcDescEn[];
extern char kChamberlainsBcNameEn[];
extern char kChamberlainsBcTaglineEn[];
extern char kChamberlainsBcDescEn[];
extern char kCaptainOinkaBcNameEn[];
extern char kCaptainOinkaBcTaglineEn[];
extern char kCaptainOinkaBcDescEn[];
extern char kSnorkBcNameEn[];
extern char kSnorkBcTaglineEn[];
extern char kSnorkBcDescEn[];
extern char kSkitter2BcNameEn[];
extern char kSkitter2BcTaglineEn[];
extern char kSkitter2BcDescEn[];
extern char kBlasterIIBcNameEn[];
extern char kBlasterIIBcTaglineEn[];
extern char kBlasterIIBcDescEn[];
extern char kVendOMaticBcNameEn[];
extern char kVendOMaticBcTaglineEn[];
extern char kVendOMaticBcDescEn[];
extern char kFUVBcNameEn[];
extern char kFUVBcTaglineEn[];
extern char kFUVBcDescEn[];
extern char kTheFrolfCupBcNameEn[];
extern char kTheFrolfCupBcTaglineEn[];
extern char kTheFrolfCupBcDescEn[];
extern char kScooterBcNameEs[];
extern char kScooterBcTaglineEs[];
extern char kScooterBcDescEs[];
extern char kPicwickBcNameEs[];
extern char kPicwickBcTaglineEs[];
extern char kPicwickBcDescEs[];
extern char kPanPan1BcNameEs[];
extern char kPanPan1BcTaglineEs[];
extern char kPanPan1BcDescEs[];
extern char kPanPan2BcNameEs[];
extern char kPanPan2BcTaglineEs[];
extern char kPanPan2BcDescEs[];
extern char kPrincessTippi1BcNameEs[];
extern char kPrincessTippi1BcTaglineEs[];
extern char kPrincessTippi1BcDescEs[];
extern char kPrincessTippi2BcNameEs[];
extern char kPrincessTippi2BcTaglineEs[];
extern char kPrincessTippi2BcDescEs[];
extern char kKosmo1BcNameEs[];
extern char kKosmo1BcTaglineEs[];
extern char kKosmo1BcDescEs[];
extern char kKosmo2BcNameEs[];
extern char kKosmo2BcTaglineEs[];
extern char kKosmo2BcDescEs[];
extern char kSirWaddlelot1BcNameEs[];
extern char kSirWaddlelot1BcTaglineEs[];
extern char kSirWaddlelot1BcDescEs[];
extern char kSirWaddlelot2BcNameEs[];
extern char kSirWaddlelot2BcTaglineEs[];
extern char kSirWaddlelot2BcDescEs[];
extern char kSparkyWhoosh1BcNameEs[];
extern char kSparkyWhoosh1BcTaglineEs[];
extern char kSparkyWhoosh1BcDescEs[];
extern char kSparkyWhoosh2BcNameEs[];
extern char kSparkyWhoosh2BcTaglineEs[];
extern char kSparkyWhoosh2BcDescEs[];
extern char kLunk1BcNameEs[];
extern char kLunk1BcTaglineEs[];
extern char kLunk1BcDescEs[];
extern char kLunk2BcNameEs[];
extern char kLunk2BcTaglineEs[];
extern char kLunk2BcDescEs[];
extern char kPappyBcNameEs[];
extern char kPappyBcTaglineEs[];
extern char kPappyBcDescEs[];
extern char kPepePappyPapooBcNameEs[];
extern char kPepePappyPapooBcTaglineEs[];
extern char kPepePappyPapooBcDescEs[];
extern char kGumbahGooBcNameEs[];
extern char kGumbahGooBcTaglineEs[];
extern char kGumbahGooBcDescEs[];
extern char kBubbleBcNameEs[];
extern char kBubbleBcTaglineEs[];
extern char kBubbleBcDescEs[];
extern char kFlyBcNameEs[];
extern char kFlyBcTaglineEs[];
extern char kFlyBcDescEs[];
extern char kSpiderWebBcNameEs[];
extern char kSpiderWebBcTaglineEs[];
extern char kSpiderWebBcDescEs[];
extern char kSnakeBcNameEs[];
extern char kSnakeBcTaglineEs[];
extern char kSnakeBcDescEs[];
extern char kDinoBirdBcNameEs[];
extern char kDinoBirdBcTaglineEs[];
extern char kDinoBirdBcDescEs[];
extern char kFrogLauncherBcNameEs[];
extern char kFrogLauncherBcTaglineEs[];
extern char kFrogLauncherBcDescEs[];
extern char kSalamanderBcNameEs[];
extern char kSalamanderBcTaglineEs[];
extern char kSalamanderBcDescEs[];
extern char kBlizzardMonsterBcNameEs[];
extern char kBlizzardMonsterBcTaglineEs[];
extern char kBlizzardMonsterBcDescEs[];
extern char kTinyTeesBcNameEs[];
extern char kTinyTeesBcTaglineEs[];
extern char kTinyTeesBcDescEs[];
extern char kChompBcNameEs[];
extern char kChompBcTaglineEs[];
extern char kChompBcDescEs[];
extern char kBlackHoleBcNameEs[];
extern char kBlackHoleBcTaglineEs[];
extern char kBlackHoleBcDescEs[];
extern char kWoollyBcNameEs[];
extern char kWoollyBcTaglineEs[];
extern char kWoollyBcDescEs[];
extern char kSlimiesBcNameEs[];
extern char kSlimiesBcTaglineEs[];
extern char kSlimiesBcDescEs[];
extern char kDropsieBcNameEs[];
extern char kDropsieBcTaglineEs[];
extern char kDropsieBcDescEs[];
extern char kBubbleGhostBcNameEs[];
extern char kBubbleGhostBcTaglineEs[];
extern char kBubbleGhostBcDescEs[];
extern char kSmushyBcNameEs[];
extern char kSmushyBcTaglineEs[];
extern char kSmushyBcDescEs[];
extern char kUFOBcNameEs[];
extern char kUFOBcTaglineEs[];
extern char kUFOBcDescEs[];
extern char kBubbleTowerBcNameEs[];
extern char kBubbleTowerBcTaglineEs[];
extern char kBubbleTowerBcDescEs[];
extern char kCloudBcNameEs[];
extern char kCloudBcTaglineEs[];
extern char kCloudBcDescEs[];
extern char kFrozoBcNameEs[];
extern char kFrozoBcTaglineEs[];
extern char kFrozoBcDescEs[];
extern char kFlyingWhaleBcNameEs[];
extern char kFlyingWhaleBcTaglineEs[];
extern char kFlyingWhaleBcDescEs[];
extern char kBombBcNameEs[];
extern char kBombBcTaglineEs[];
extern char kBombBcDescEs[];
extern char kClodBcNameEs[];
extern char kClodBcTaglineEs[];
extern char kClodBcDescEs[];
extern char kSluggyBcNameEs[];
extern char kSluggyBcTaglineEs[];
extern char kSluggyBcDescEs[];
extern char kKingBcNameEs[];
extern char kKingBcTaglineEs[];
extern char kKingBcDescEs[];
extern char kChamberlainsBcNameEs[];
extern char kChamberlainsBcTaglineEs[];
extern char kChamberlainsBcDescEs[];
extern char kCaptainOinkaBcNameEs[];
extern char kCaptainOinkaBcTaglineEs[];
extern char kCaptainOinkaBcDescEs[];
extern char kSnorkBcNameEs[];
extern char kSnorkBcTaglineEs[];
extern char kSnorkBcDescEs[];
extern char kSkitter2BcNameEs[];
extern char kSkitter2BcTaglineEs[];
extern char kSkitter2BcDescEs[];
extern char kBlasterIIBcNameEs[];
extern char kBlasterIIBcTaglineEs[];
extern char kBlasterIIBcDescEs[];
extern char kVendOMaticBcNameEs[];
extern char kVendOMaticBcTaglineEs[];
extern char kVendOMaticBcDescEs[];
extern char kFUVBcNameEs[];
extern char kFUVBcTaglineEs[];
extern char kFUVBcDescEs[];
extern char kTheFrolfCupBcNameEs[];
extern char kTheFrolfCupBcTaglineEs[];
extern char kTheFrolfCupBcDescEs[];
extern char kScooterBcNameFr[];
extern char kScooterBcTaglineFr[];
extern char kScooterBcDescFr[];
extern char kPicwickBcNameFr[];
extern char kPicwickBcTaglineFr[];
extern char kPicwickBcDescFr[];
extern char kPanPan1BcNameFr[];
extern char kPanPan1BcTaglineFr[];
extern char kPanPan1BcDescFr[];
extern char kPanPan2BcNameFr[];
extern char kPanPan2BcTaglineFr[];
extern char kPanPan2BcDescFr[];
extern char kPrincessTippi1BcNameFr[];
extern char kPrincessTippi1BcTaglineFr[];
extern char kPrincessTippi1BcDescFr[];
extern char kPrincessTippi2BcNameFr[];
extern char kPrincessTippi2BcTaglineFr[];
extern char kPrincessTippi2BcDescFr[];
extern char kKosmo1BcNameFr[];
extern char kKosmo1BcTaglineFr[];
extern char kKosmo1BcDescFr[];
extern char kKosmo2BcNameFr[];
extern char kKosmo2BcTaglineFr[];
extern char kKosmo2BcDescFr[];
extern char kSirWaddlelot1BcNameFr[];
extern char kSirWaddlelot1BcTaglineFr[];
extern char kSirWaddlelot1BcDescFr[];
extern char kSirWaddlelot2BcNameFr[];
extern char kSirWaddlelot2BcTaglineFr[];
extern char kSirWaddlelot2BcDescFr[];
extern char kSparkyWhoosh1BcNameFr[];
extern char kSparkyWhoosh1BcTaglineFr[];
extern char kSparkyWhoosh1BcDescFr[];
extern char kSparkyWhoosh2BcNameFr[];
extern char kSparkyWhoosh2BcTaglineFr[];
extern char kSparkyWhoosh2BcDescFr[];
extern char kLunk1BcNameFr[];
extern char kLunk1BcTaglineFr[];
extern char kLunk1BcDescFr[];
extern char kLunk2BcNameFr[];
extern char kLunk2BcTaglineFr[];
extern char kLunk2BcDescFr[];
extern char kPappyBcNameFr[];
extern char kPappyBcTaglineFr[];
extern char kPappyBcDescFr[];
extern char kPepePappyPapooBcNameFr[];
extern char kPepePappyPapooBcTaglineFr[];
extern char kPepePappyPapooBcDescFr[];
extern char kGumbahGooBcNameFr[];
extern char kGumbahGooBcTaglineFr[];
extern char kGumbahGooBcDescFr[];
extern char kBubbleBcNameFr[];
extern char kBubbleBcTaglineFr[];
extern char kBubbleBcDescFr[];
extern char kFlyBcNameFr[];
extern char kFlyBcTaglineFr[];
extern char kFlyBcDescFr[];
extern char kSpiderWebBcNameFr[];
extern char kSpiderWebBcTaglineFr[];
extern char kSpiderWebBcDescFr[];
extern char kSnakeBcNameFr[];
extern char kSnakeBcTaglineFr[];
extern char kSnakeBcDescFr[];
extern char kDinoBirdBcNameFr[];
extern char kDinoBirdBcTaglineFr[];
extern char kDinoBirdBcDescFr[];
extern char kFrogLauncherBcNameFr[];
extern char kFrogLauncherBcTaglineFr[];
extern char kFrogLauncherBcDescFr[];
extern char kSalamanderBcNameFr[];
extern char kSalamanderBcTaglineFr[];
extern char kSalamanderBcDescFr[];
extern char kBlizzardMonsterBcNameFr[];
extern char kBlizzardMonsterBcTaglineFr[];
extern char kBlizzardMonsterBcDescFr[];
extern char kTinyTeesBcNameFr[];
extern char kTinyTeesBcTaglineFr[];
extern char kTinyTeesBcDescFr[];
extern char kChompBcNameFr[];
extern char kChompBcTaglineFr[];
extern char kChompBcDescFr[];
extern char kBlackHoleBcNameFr[];
extern char kBlackHoleBcTaglineFr[];
extern char kBlackHoleBcDescFr[];
extern char kWoollyBcNameFr[];
extern char kWoollyBcTaglineFr[];
extern char kWoollyBcDescFr[];
extern char kSlimiesBcNameFr[];
extern char kSlimiesBcTaglineFr[];
extern char kSlimiesBcDescFr[];
extern char kDropsieBcNameFr[];
extern char kDropsieBcTaglineFr[];
extern char kDropsieBcDescFr[];
extern char kBubbleGhostBcNameFr[];
extern char kBubbleGhostBcTaglineFr[];
extern char kBubbleGhostBcDescFr[];
extern char kSmushyBcNameFr[];
extern char kSmushyBcTaglineFr[];
extern char kSmushyBcDescFr[];
extern char kUFOBcNameFr[];
extern char kUFOBcTaglineFr[];
extern char kUFOBcDescFr[];
extern char kBubbleTowerBcNameFr[];
extern char kBubbleTowerBcTaglineFr[];
extern char kBubbleTowerBcDescFr[];
extern char kCloudBcNameFr[];
extern char kCloudBcTaglineFr[];
extern char kCloudBcDescFr[];
extern char kFrozoBcNameFr[];
extern char kFrozoBcTaglineFr[];
extern char kFrozoBcDescFr[];
extern char kFlyingWhaleBcNameFr[];
extern char kFlyingWhaleBcTaglineFr[];
extern char kFlyingWhaleBcDescFr[];
extern char kBombBcNameFr[];
extern char kBombBcTaglineFr[];
extern char kBombBcDescFr[];
extern char kClodBcNameFr[];
extern char kClodBcTaglineFr[];
extern char kClodBcDescFr[];
extern char kSluggyBcNameFr[];
extern char kSluggyBcTaglineFr[];
extern char kSluggyBcDescFr[];
extern char kKingBcNameFr[];
extern char kKingBcTaglineFr[];
extern char kKingBcDescFr[];
extern char kChamberlainsBcNameFr[];
extern char kChamberlainsBcTaglineFr[];
extern char kChamberlainsBcDescFr[];
extern char kCaptainOinkaBcNameFr[];
extern char kCaptainOinkaBcTaglineFr[];
extern char kCaptainOinkaBcDescFr[];
extern char kSnorkBcNameFr[];
extern char kSnorkBcTaglineFr[];
extern char kSnorkBcDescFr[];
extern char kSkitter2BcNameFr[];
extern char kSkitter2BcTaglineFr[];
extern char kSkitter2BcDescFr[];
extern char kBlasterIIBcNameFr[];
extern char kBlasterIIBcTaglineFr[];
extern char kBlasterIIBcDescFr[];
extern char kVendOMaticBcNameFr[];
extern char kVendOMaticBcTaglineFr[];
extern char kVendOMaticBcDescFr[];
extern char kFUVBcNameFr[];
extern char kFUVBcTaglineFr[];
extern char kFUVBcDescFr[];
extern char kTheFrolfCupBcNameFr[];
extern char kTheFrolfCupBcTaglineFr[];
extern char kTheFrolfCupBcDescFr[];
extern char kFrogFuelItemNameIt[];
extern char kFrogFuelItemDescIt[];
extern char kPowerFuelItemNameIt[];
extern char kPowerFuelItemDescIt[];
extern char kBetaRibbotinItemNameIt[];
extern char kBetaRibbotinItemDescIt[];
extern char kJumpPumpItemNameIt[];
extern char kJumpPumpItemDescIt[];
extern char kWingItemNameIt[];
extern char kWingItemDescIt[];
extern char kFlyDarItemNameIt[];
extern char kFlyDarItemDescIt[];
extern char kFrogGuardItemNameIt[];
extern char kFrogGuardItemDescIt[];
extern char kSloMoMakerItemNameIt[];
extern char kSloMoMakerItemDescIt[];
extern char kSuperSpringItemNameIt[];
extern char kSuperSpringItemDescIt[];
extern char kInstaIceItemNameIt[];
extern char kInstaIceItemDescIt[];
extern char kFlyByeItemNameIt[];
extern char kFlyByeItemDescIt[];
extern char kFrocketItemNameIt[];
extern char kScubaFrogItemNameIt[];
extern char kScubaFrogItemDescIt[];
extern char kDeBouncerItemNameIt[];
extern char kDeBouncerItemDescIt[];
extern char kPowerStarItemNameIt[];
extern char kPowerStarItemDescIt[];
extern char kRockItemNameIt[];
extern char kRockItemDescIt[];
extern char kLuckyPlaqueItemNameIt[];
extern char kLuckyPlaqueItemDescIt[];
extern char kBig10BangItemNameIt[];
extern char kBig10BangItemDescIt[];
extern char kSebastianItemNameIt[];
extern char kSebastianItemDescIt[];
extern char kSluggerItemNameIt[];
extern char kSluggerItemDescIt[];
extern char kFrogFuelItemNameDe[];
extern char kFrogFuelItemDescDe[];
extern char kPowerFuelItemNameDe[];
extern char kPowerFuelItemDescDe[];
extern char kBetaRibbotinItemNameDe[];
extern char kBetaRibbotinItemDescDe[];
extern char kJumpPumpItemNameDe[];
extern char kJumpPumpItemDescDe[];
extern char kWingItemNameDe[];
extern char kWingItemDescDe[];
extern char kFlyDarItemNameDe[];
extern char kFlyDarItemDescDe[];
extern char kFrogGuardItemNameDe[];
extern char kFrogGuardItemDescDe[];
extern char kSloMoMakerItemNameDe[];
extern char kSloMoMakerItemDescDe[];
extern char kSuperSpringItemNameDe[];
extern char kSuperSpringItemDescDe[];
extern char kInstaIceItemNameDe[];
extern char kInstaIceItemDescDe[];
extern char kFlyByeItemNameDe[];
extern char kFlyByeItemDescDe[];
extern char kFrocketItemNameDe[];
extern char kFrocketItemDescDe[];
extern char kScubaFrogItemNameDe[];
extern char kScubaFrogItemDescDe[];
extern char kDeBouncerItemNameDe[];
extern char kDeBouncerItemDescDe[];
extern char kPowerStarItemNameDe[];
extern char kPowerStarItemDescDe[];
extern char kRockItemNameDe[];
extern char kRockItemDescDe[];
extern char kLuckyPlaqueItemNameDe[];
extern char kLuckyPlaqueItemDescDe[];
extern char kBig10BangItemNameDe[];
extern char kBig10BangItemDescDe[];
extern char kSebastianItemNameDe[];
extern char kSebastianItemDescDe[];
extern char kSluggerItemNameDe[];
extern char kSluggerItemDescDe[];
extern char kFrogFuelItemNameEn[];
extern char kFrogFuelItemDescEn[];
extern char kPowerFuelItemNameEn[];
extern char kPowerFuelItemDescEn[];
extern char kBetaRibbotinItemNameEn[];
extern char kBetaRibbotinItemDescEn[];
extern char kJumpPumpItemNameEn[];
extern char kJumpPumpItemDescEn[];
extern char kWingItemNameEn[];
extern char kWingItemDescEn[];
extern char kFlyDarItemNameEn[];
extern char kFlyDarItemDescEn[];
extern char kFrogGuardItemNameEn[];
extern char kFrogGuardItemDescEn[];
extern char kSloMoMakerItemNameEn[];
extern char kSloMoMakerItemDescEn[];
extern char kSuperSpringItemNameEn[];
extern char kSuperSpringItemDescEn[];
extern char kInstaIceItemNameEn[];
extern char kInstaIceItemDescEn[];
extern char kFlyByeItemNameEn[];
extern char kFlyByeItemDescEn[];
extern char kFrocketItemNameEn[];
extern char kFrocketItemDescEn[];
extern char kScubaFrogItemNameEn[];
extern char kScubaFrogItemDescEn[];
extern char kDeBouncerItemNameEn[];
extern char kDeBouncerItemDescEn[];
extern char kPowerStarItemNameEn[];
extern char kPowerStarItemDescEn[];
extern char kRockItemNameEn[];
extern char kRockItemDescEn[];
extern char kLuckyPlaqueItemNameEn[];
extern char kLuckyPlaqueItemDescEn[];
extern char kBig10BangItemNameEn[];
extern char kBig10BangItemDescEn[];
extern char kSebastianItemNameEn[];
extern char kSebastianItemDescEn[];
extern char kSluggerItemNameEn[];
extern char kSluggerItemDescEn[];
extern char kFrogFuelItemNameEs[];
extern char kFrogFuelItemDescEs[];
extern char kPowerFuelItemNameEs[];
extern char kPowerFuelItemDescEs[];
extern char kBetaRibbotinItemNameEs[];
extern char kBetaRibbotinItemDescEs[];
extern char kJumpPumpItemNameEs[];
extern char kJumpPumpItemDescEs[];
extern char kWingItemNameEs[];
extern char kWingItemDescEs[];
extern char kFlyDarItemNameEs[];
extern char kFlyDarItemDescEs[];
extern char kFrogGuardItemNameEs[];
extern char kFrogGuardItemDescEs[];
extern char kSloMoMakerItemNameEs[];
extern char kSloMoMakerItemDescEs[];
extern char kSuperSpringItemNameEs[];
extern char kSuperSpringItemDescEs[];
extern char kInstaIceItemNameEs[];
extern char kInstaIceItemDescEs[];
extern char kFlyByeItemNameEs[];
extern char kFlyByeItemDescEs[];
extern char kFrocketItemNameEs[];
extern char kFrocketItemDescEs[];
extern char kScubaFrogItemNameEs[];
extern char kScubaFrogItemDescEs[];
extern char kDeBouncerItemNameEs[];
extern char kDeBouncerItemDescEs[];
extern char kPowerStarItemNameEs[];
extern char kPowerStarItemDescEs[];
extern char kRockItemNameEs[];
extern char kRockItemDescEs[];
extern char kLuckyPlaqueItemNameEs[];
extern char kLuckyPlaqueItemDescEs[];
extern char kBig10BangItemNameEs[];
extern char kBig10BangItemDescEs[];
extern char kSebastianItemNameEs[];
extern char kSebastianItemDescEs[];
extern char kSluggerItemNameEs[];
extern char kSluggerItemDescEs[];
extern char kFrogFuelItemNameFr[];
extern char kFrogFuelItemDescFr[];
extern char kPowerFuelItemNameFr[];
extern char kPowerFuelItemDescFr[];
extern char kBetaRibbotinItemNameFr[];
extern char kBetaRibbotinItemDescFr[];
extern char kJumpPumpItemNameFr[];
extern char kJumpPumpItemDescFr[];
extern char kWingItemNameFr[];
extern char kWingItemDescFr[];
extern char kFlyDarItemNameFr[];
extern char kFlyDarItemDescFr[];
extern char kFrogGuardItemNameFr[];
extern char kFrogGuardItemDescFr[];
extern char kSloMoMakerItemNameFr[];
extern char kSloMoMakerItemDescFr[];
extern char kSuperSpringItemNameFr[];
extern char kSuperSpringItemDescFr[];
extern char kInstaIceItemNameFr[];
extern char kInstaIceItemDescFr[];
extern char kFlyByeItemNameFr[];
extern char kFlyByeItemDescFr[];
extern char kFrocketItemNameFr[];
extern char kFrocketItemDescFr[];
extern char kScubaFrogItemNameFr[];
extern char kScubaFrogItemDescFr[];
extern char kDeBouncerItemNameFr[];
extern char kDeBouncerItemDescFr[];
extern char kPowerStarItemNameFr[];
extern char kPowerStarItemDescFr[];
extern char kRockItemNameFr[];
extern char kRockItemDescFr[];
extern char kLuckyPlaqueItemNameFr[];
extern char kLuckyPlaqueItemDescFr[];
extern char kBig10BangItemNameFr[];
extern char kBig10BangItemDescFr[];
extern char kSebastianItemNameFr[];
extern char kSebastianItemDescFr[];
extern char kSluggerItemNameFr[];
extern char kSluggerItemDescFr[];
extern char kSkitterFrogNameIt[];
extern char kSkitterFrogBioIt[];
extern char kSebastianFrogNameIt[];
extern char kSebastianFrogBioIt[];
extern char kSluggerFrogNameIt[];
extern char kSluggerFrogBioIt[];
extern char kPouncerFrogNameIt[];
extern char kPouncerFrogBioIt[];
extern char kDipsyFrogNameIt[];
extern char kDipsyFrogBioIt[];
extern char kLilLunkFrogNameIt[];
extern char kLilLunkFrogBioIt[];
extern char kBinkyFrogNameIt[];
extern char kBinkyFrogBioIt[];
extern char kWadsworthFrogNameIt[];
extern char kWadsworthFrogBioIt[];
extern char kShakeyFrogNameIt[];
extern char kShakeyFrogBioIt[];
extern char kAtomFrogNameIt[];
extern char kAtomFrogBioIt[];
extern char kFlippyFrogNameIt[];
extern char kFlippyFrogBioIt[];
extern char kFlyGuyFrogNameIt[];
extern char kFlyGuyFrogBioIt[];
extern char kScrappyFrogNameIt[];
extern char kScrappyFrogBioIt[];
extern char kKingCroakyFrogNameIt[];
extern char kKingCroakyFrogBioIt[];
extern char kPigStyFrogNameIt[];
extern char kPigStyFrogBioIt[];
extern char kSkitterFrogNameDe[];
extern char kSkitterFrogBioDe[];
extern char kSebastianFrogNameDe[];
extern char kSebastianFrogBioDe[];
extern char kSluggerFrogNameDe[];
extern char kSluggerFrogBioDe[];
extern char kPouncerFrogNameDe[];
extern char kPouncerFrogBioDe[];
extern char kDipsyFrogNameDe[];
extern char kDipsyFrogBioDe[];
extern char kLilLunkFrogNameDe[];
extern char kLilLunkFrogBioDe[];
extern char kBinkyFrogNameDe[];
extern char kBinkyFrogBioDe[];
extern char kWadsworthFrogNameDe[];
extern char kWadsworthFrogBioDe[];
extern char kShakeyFrogNameDe[];
extern char kShakeyFrogBioDe[];
extern char kAtomFrogNameDe[];
extern char kAtomFrogBioDe[];
extern char kFlippyFrogNameDe[];
extern char kFlippyFrogBioDe[];
extern char kFlyGuyFrogNameDe[];
extern char kFlyGuyFrogBioDe[];
extern char kScrappyFrogNameDe[];
extern char kScrappyFrogBioDe[];
extern char kKingCroakyFrogNameDe[];
extern char kKingCroakyFrogBioDe[];
extern char kPigStyFrogNameDe[];
extern char kPigStyFrogBioDe[];
extern char kSkitterFrogNameEn[];
extern char kSkitterFrogBioEn[];
extern char kSebastianFrogNameEn[];
extern char kSebastianFrogBioEn[];
extern char kSluggerFrogNameEn[];
extern char kSluggerFrogBioEn[];
extern char kPouncerFrogNameEn[];
extern char kPouncerFrogBioEn[];
extern char kDipsyFrogNameEn[];
extern char kDipsyFrogBioEn[];
extern char kLilLunkFrogNameEn[];
extern char kLilLunkFrogBioEn[];
extern char kBinkyFrogNameEn[];
extern char kBinkyFrogBioEn[];
extern char kWadsworthFrogNameEn[];
extern char kWadsworthFrogBioEn[];
extern char kShakeyFrogNameEn[];
extern char kShakeyFrogBioEn[];
extern char kAtomFrogNameEn[];
extern char kAtomFrogBioEn[];
extern char kFlippyFrogNameEn[];
extern char kFlippyFrogBioEn[];
extern char kFlyGuyFrogNameEn[];
extern char kFlyGuyFrogBioEn[];
extern char kScrappyFrogNameEn[];
extern char kScrappyFrogBioEn[];
extern char kKingCroakyFrogNameEn[];
extern char kKingCroakyFrogBioEn[];
extern char kPigStyFrogNameEn[];
extern char kPigStyFrogBioEn[];
extern char kSkitterFrogNameEs[];
extern char kSkitterFrogBioEs[];
extern char kSebastianFrogNameEs[];
extern char kSebastianFrogBioEs[];
extern char kSluggerFrogNameEs[];
extern char kSluggerFrogBioEs[];
extern char kPouncerFrogNameEs[];
extern char kPouncerFrogBioEs[];
extern char kDipsyFrogNameEs[];
extern char kDipsyFrogBioEs[];
extern char kLilLunkFrogNameEs[];
extern char kLilLunkFrogBioEs[];
extern char kBinkyFrogNameEs[];
extern char kBinkyFrogBioEs[];
extern char kWadsworthFrogNameEs[];
extern char kWadsworthFrogBioEs[];
extern char kShakeyFrogNameEs[];
extern char kShakeyFrogBioEs[];
extern char kAtomFrogNameEs[];
extern char kAtomFrogBioEs[];
extern char kFlippyFrogNameEs[];
extern char kFlippyFrogBioEs[];
extern char kFlyGuyFrogNameEs[];
extern char kFlyGuyFrogBioEs[];
extern char kScrappyFrogNameEs[];
extern char kScrappyFrogBioEs[];
extern char kKingCroakyFrogNameEs[];
extern char kKingCroakyFrogBioEs[];
extern char kPigStyFrogNameEs[];
extern char kPigStyFrogBioEs[];
extern char kSkitterFrogNameFr[];
extern char kSkitterFrogBioFr[];
extern char kSebastianFrogNameFr[];
extern char kSebastianFrogBioFr[];
extern char kSluggerFrogNameFr[];
extern char kSluggerFrogBioFr[];
extern char kPouncerFrogNameFr[];
extern char kPouncerFrogBioFr[];
extern char kDipsyFrogNameFr[];
extern char kDipsyFrogBioFr[];
extern char kLilLunkFrogNameFr[];
extern char kLilLunkFrogBioFr[];
extern char kBinkyFrogNameFr[];
extern char kBinkyFrogBioFr[];
extern char kWadsworthFrogNameFr[];
extern char kWadsworthFrogBioFr[];
extern char kShakeyFrogNameFr[];
extern char kShakeyFrogBioFr[];
extern char kAtomFrogNameFr[];
extern char kAtomFrogBioFr[];
extern char kFlippyFrogNameFr[];
extern char kFlippyFrogBioFr[];
extern char kFlyGuyFrogNameFr[];
extern char kFlyGuyFrogBioFr[];
extern char kScrappyFrogNameFr[];
extern char kScrappyFrogBioFr[];
extern char kKingCroakyFrogNameFr[];
extern char kKingCroakyFrogBioFr[];
extern char kPigStyFrogNameFr[];
extern char kPigStyFrogBioFr[];
extern u8 lbl_8029F3F0[];
extern u8 lbl_8029F3F8[];
extern u8 lbl_8029F400[];
extern u8 lbl_8029F408[];
extern u8 lbl_8029F410[];
extern u8 lbl_8029F418[];
extern u8 lbl_8029F420[];
extern u8 lbl_8029F424[];
extern u8 lbl_8029F42C[];
extern u8 lbl_8029F434[];
extern u8 lbl_8029F43C[];
extern u8 lbl_8029F444[];
extern u8 lbl_8029F44C[];
extern u8 lbl_8029F454[];
extern u8 lbl_8029F45C[];
extern u8 lbl_8029F460[];
extern u8 lbl_8029F468[];
extern u8 lbl_8029F470[];
extern u8 lbl_8029F478[];
extern u8 lbl_8029F47C[];
extern u8 lbl_8029F484[];
extern u8 lbl_8029F48C[];
extern u8 lbl_8029F494[];
extern u8 lbl_8029F49C[];
extern void fn_800A2114(void);
extern void fn_80033380(void);
extern void fn_80033378(void);
extern void fn_800343F8(void);
extern void fn_800343F0(void);
extern void DrawWeightBlendedRenderSlot(void);
#include "game/fn_800AA834.h" /* real 3-arg signature - only ever address-taken here for dispatch-table storage */
#include "game/Nop_800AA830.h"
#include "game/Message.h"
extern void fn_8008C654(void);
extern void SetupHelpPopupWidget(void);
extern void UpdateVsArenaSetupState(void);


/* Physically split out of game/sweep_data/sweep_data_8024B138.c
 * (2026-09-24) so game/ActorTree.c and game/PoolNodeReleaseHook.c
 * could each claim their own jumptable_8024FD40/jumptable_8024FD6C
 * sub-range - see kero_switch_jumptable_ceiling_is_fixable memory
 * for the general recipe. Full preamble (#includes/externs)
 * duplicated verbatim from the original file rather than hand-pruned,
 * since this file has zero 'static' symbols (confirmed) so there's no
 * cross-TU-visibility risk from the duplication. */

u8 gap_05_8024FD98_data[0x8] = {
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
};

u8 lbl_8024FDA0[0x60] = {
    0x3F,0x80,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0xBF,0x80,0x00,0x00,0x00,0x00,0x00,0x00,
    0xBF,0x80,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3F,0x80,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0xBF,0x80,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x3F,0x80,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
};

u8 lbl_8024FE00[0x18] = {
    0x00,0x01,0x01,0x02,0x02,0x03,0x03,0x00,0x04,0x05,0x05,0x06,0x06,0x07,0x07,0x04,
    0x00,0x04,0x01,0x05,0x02,0x06,0x03,0x07,
};

u8 lbl_8024FE18[0x18] = {
    0x03,0x02,0x01,0x00,0x04,0x05,0x06,0x07,0x00,0x01,0x05,0x04,0x01,0x02,0x06,0x05,
    0x02,0x03,0x07,0x06,0x03,0x00,0x04,0x07,
};

u8 lbl_8024FE30[0x40] = {
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0xBF,0x80,0x00,0x00,0x00,0x00,0x00,0x00,
    0xBF,0x80,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3F,0x80,0x00,0x00,0x00,0x00,0x00,0x00,
    0x3F,0x80,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
};

u8 lbl_8024FE70[0x60] = {
    0xBF,0x80,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3F,0x80,0x00,0x00,0x00,0x00,0x00,0x00,
    0x3F,0x80,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0xBF,0x80,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x3F,0x80,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0xBF,0x80,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
};

/* Real dispatch table (all 36 entries point at already-decompiled, real-
   named project functions - not fn_/Nop_ placeholders): the Draw*Tri-
   Stream vertex-format family interleaved with the ReturnThirdArg(2-40)
   forwarder family, by real switch-case index. Declared confidence: HIGH
   that this is a genuine function-pointer dispatch table (not a jump table
   into one function's internal labels, unlike this file's `jumptable_*`-
   named siblings) - every entry is a distinct whole-function address with
   no `+0x..` offset. The two real declared C signatures among the target
   functions are NOT identical: `Draw*TriStream(GXVtxFmt, s32, u8*) ->
   void*` (the vertex-format variants) vs `ReturnThirdArg*(s32, s32,
   void*) -> void*` (the forwarder family) - both are 3 word-sized-argument/
   pointer-returning shapes (GXVtxFmt is an int-sized enum, u8* and void* share
   representation), so they're ABI-compatible for one shared table, but this
   is a genuine signature-mismatch finding, not force-unified: the table's
   own pointer type below uses the plurality shape (s32, s32, void*) rather
   than claiming every entry is truly a GXVtxFmt taker. This table's own
   real index formula is not independently re-derived here (see this file's
   sibling lbl_8024FF60 - the Quad-stream table right after it - for one
   concretely traced indexing example via game/DrawTripledQuadStream.c);
   "Maybe" naming on the table itself reflects that remaining gap, not doubt
   that this is a genuine dispatch table. */
typedef void* (*TriStreamDispatchFn)(s32, s32, void*);

TriStreamDispatchFn lbl_8024FED0[36] = {
    (TriStreamDispatchFn)&DrawUnrolledDoubledTriStream,
    (TriStreamDispatchFn)&DrawUnrolledTripledSmallTriStream2,
    (TriStreamDispatchFn)&DrawQuadrupledTriStream2,
    (TriStreamDispatchFn)&DrawQuintupledTriStream2,
    (TriStreamDispatchFn)&ReturnThirdArg40,
    (TriStreamDispatchFn)&ReturnThirdArg39,
    (TriStreamDispatchFn)&ReturnThirdArg38,
    (TriStreamDispatchFn)&ReturnThirdArg37,
    (TriStreamDispatchFn)&ReturnThirdArg36,
    (TriStreamDispatchFn)&DrawUnrolledTripledSmallTriStream,
    (TriStreamDispatchFn)&DrawQuadrupledTriStream,
    (TriStreamDispatchFn)&DrawQuintupledTriStream,
    (TriStreamDispatchFn)&DrawSextupledTriStream,
    (TriStreamDispatchFn)&ReturnThirdArg30,
    (TriStreamDispatchFn)&ReturnThirdArg29,
    (TriStreamDispatchFn)&ReturnThirdArg28,
    (TriStreamDispatchFn)&ReturnThirdArg27,
    (TriStreamDispatchFn)&ReturnThirdArg26,
    (TriStreamDispatchFn)&DrawUnrolledDoubledTriStream,
    (TriStreamDispatchFn)&DrawUnrolledDescendingTriStream,
    (TriStreamDispatchFn)&DrawDoubledTriStream,
    (TriStreamDispatchFn)&DrawAscendingTriStream,
    (TriStreamDispatchFn)&ReturnThirdArg20,
    (TriStreamDispatchFn)&ReturnThirdArg19,
    (TriStreamDispatchFn)&ReturnThirdArg18,
    (TriStreamDispatchFn)&ReturnThirdArg17,
    (TriStreamDispatchFn)&ReturnThirdArg16,
    (TriStreamDispatchFn)&DrawUnrolledTripledSmallTriStream,
    (TriStreamDispatchFn)&DrawSparseTriStream,
    (TriStreamDispatchFn)&DrawAlternatingTriStream,
    (TriStreamDispatchFn)&DrawTripledTriStream,
    (TriStreamDispatchFn)&ReturnThirdArg10,
    (TriStreamDispatchFn)&ReturnThirdArg9,
    (TriStreamDispatchFn)&ReturnThirdArg8,
    (TriStreamDispatchFn)&ReturnThirdArg7,
    (TriStreamDispatchFn)&ReturnThirdArg6
};

/* Real dispatch table (all 36 entries point at already-decompiled, real-
   named project functions - not fn_/Nop_ placeholders): the Draw*Quad-
   Stream vertex-format family interleaved with the ReturnThirdArg(2-40)
   forwarder family, by real switch-case index. Declared
   confidence: HIGH that this is a genuine function-pointer dispatch table
   (not a jump table into one function's internal labels, unlike this
   file's `jumptable_*`-named siblings) - every entry is a distinct whole-
   function address with no `+0x..` offset. The two real declared C
   signatures among the target functions are NOT identical:
   `Draw*QuadStream(GXVtxFmt, s32, u8*) -> void*` (the vertex-format
   variants) vs `ReturnThirdArg*(s32, s32, void*) -> void*` (the
   forwarder family) - both are 3 word-sized-argument/pointer-returning
   shapes (GXVtxFmt is an int-sized enum, u8* and void* share representation),
   so they're ABI-compatible for one shared table, but this is a genuine
   signature-mismatch finding, not force-unified: the table's own pointer
   type below uses the plurality shape (s32, s32, void*) rather than
   claiming every entry is truly a GXVtxFmt taker. Indexing IS independently
   confirmed for at least one real caller: game/DrawTripledQuadStream.c's own
   top comment traces an as-yet-unnamed function at 0x80059f58 doing
   `lwzx r12, r6, r0` with r6 based on this table's address and
   `r0 = (mulli(r31,9) + r30 + 0x12) << 2` - i.e. a real 2D (r31,r30)-keyed
   index into this exact table, confirmed reachable to this table's own
   DrawTripledQuadStream slot (offset 0x78 = index 30). Other slots'
   real index values are not yet independently re-derived; "Maybe" naming on
   the table itself reflects that remaining gap, not doubt that this is a
   genuine dispatch table. */
typedef void* (*QuadStreamDispatchFn)(s32, s32, void*);

QuadStreamDispatchFn lbl_8024FF60[36] = {
    (QuadStreamDispatchFn)&DrawUnrolledDoubledQuadStream,
    (QuadStreamDispatchFn)&DrawTripledSmallQuadStream2,
    (QuadStreamDispatchFn)&DrawQuadrupledQuadStream2,
    (QuadStreamDispatchFn)&DrawQuintupledQuadStream2,
    (QuadStreamDispatchFn)&ReturnThirdArg35,
    (QuadStreamDispatchFn)&ReturnThirdArg34,
    (QuadStreamDispatchFn)&ReturnThirdArg33,
    (QuadStreamDispatchFn)&ReturnThirdArg32,
    (QuadStreamDispatchFn)&ReturnThirdArg31,
    (QuadStreamDispatchFn)&DrawTripledSmallQuadStream,
    (QuadStreamDispatchFn)&DrawQuadrupledQuadStream,
    (QuadStreamDispatchFn)&DrawQuintupledQuadStream,
    (QuadStreamDispatchFn)&DrawSextupledQuadStream,
    (QuadStreamDispatchFn)&ReturnThirdArg25,
    (QuadStreamDispatchFn)&ReturnThirdArg24,
    (QuadStreamDispatchFn)&ReturnThirdArg23,
    (QuadStreamDispatchFn)&ReturnThirdArg22,
    (QuadStreamDispatchFn)&ReturnThirdArg21,
    (QuadStreamDispatchFn)&DrawUnrolledDoubledQuadStream,
    (QuadStreamDispatchFn)&DrawDescendingQuadStream,
    (QuadStreamDispatchFn)&DrawDoubledQuadStream,
    (QuadStreamDispatchFn)&DrawAscendingQuadStream,
    (QuadStreamDispatchFn)&ReturnThirdArg15,
    (QuadStreamDispatchFn)&ReturnThirdArg14,
    (QuadStreamDispatchFn)&ReturnThirdArg13,
    (QuadStreamDispatchFn)&ReturnThirdArg12,
    (QuadStreamDispatchFn)&ReturnThirdArg11,
    (QuadStreamDispatchFn)&DrawTripledSmallQuadStream,
    (QuadStreamDispatchFn)&DrawSparseQuadStream,
    (QuadStreamDispatchFn)&DrawAlternatingQuadStream,
    (QuadStreamDispatchFn)&DrawTripledQuadStream,
    (QuadStreamDispatchFn)&ReturnThirdArg5,
    (QuadStreamDispatchFn)&ReturnThirdArg4,
    (QuadStreamDispatchFn)&ReturnThirdArg3,
    (QuadStreamDispatchFn)&ReturnThirdArg2,
    (QuadStreamDispatchFn)&ReturnThirdArg
};

/* game/WidgetRecords.c's glyph draw modes and 9-slice box cells. */
WidgetGlyphDrawFn g_widgetGlyphDrawFns[4] = {
    DrawWidgetGlyphGrid,
    Nop_800B9C28,
    Nop_800B9C24,
    Nop_800B9C20,
};

BoxMeshTileUV g_widgetBoxMeshTiles[9] = {
    { 0x0000, 0x0000 }, { 0x0800, 0x0000 }, { 0x1000, 0x0000 },
    { 0x0000, 0x1000 }, { 0x0800, 0x1000 }, { 0x1000, 0x1000 },
    { 0x0000, 0x2000 }, { 0x0800, 0x2000 }, { 0x1000, 0x2000 },
};

struct {
    void* p1;
    void* p2;
    void* p3;
    void* p4;
    void* p5;
    void* p6;
    void* p7;
    void* p8;
    void* p9;
    void* p10;
    void* p11;
    void* p12;
    void* p13;
    void* p14;
    void* p15;
    void* p16;
    void* p17;
    void* p18;
    void* p19;
    void* p20;
    void* p21;
    void* p22;
    void* p23;
    void* p24;
    void* p25;
    void* p26;
    void* p27;
    void* p28;
    void* p29;
    void* p30;
    void* p31;
    void* p32;
    void* p33;
    void* p34;
    void* p35;
} jumptable_80250024 = {
    (void*)((u8*)AdvanceMessageTypewriter + 0x470),
    (void*)((u8*)AdvanceMessageTypewriter + 0x4A4),
    (void*)((u8*)AdvanceMessageTypewriter + 0x4A4),
    (void*)((u8*)AdvanceMessageTypewriter + 0x4A4),
    (void*)((u8*)AdvanceMessageTypewriter + 0x4A4),
    (void*)((u8*)AdvanceMessageTypewriter + 0x4A4),
    (void*)((u8*)AdvanceMessageTypewriter + 0x4A4),
    (void*)((u8*)AdvanceMessageTypewriter + 0x4A4),
    (void*)((u8*)AdvanceMessageTypewriter + 0x4A4),
    (void*)((u8*)AdvanceMessageTypewriter + 0x4A4),
    (void*)((u8*)AdvanceMessageTypewriter + 0x4A4),
    (void*)((u8*)AdvanceMessageTypewriter + 0x4A4),
    (void*)((u8*)AdvanceMessageTypewriter + 0x4A4),
    (void*)((u8*)AdvanceMessageTypewriter + 0x4A4),
    (void*)((u8*)AdvanceMessageTypewriter + 0x4A4),
    (void*)((u8*)AdvanceMessageTypewriter + 0x4A4),
    (void*)((u8*)AdvanceMessageTypewriter + 0x3A0),
    (void*)((u8*)AdvanceMessageTypewriter + 0x310),
    (void*)((u8*)AdvanceMessageTypewriter + 0x4A4),
    (void*)((u8*)AdvanceMessageTypewriter + 0x3E8),
    (void*)((u8*)AdvanceMessageTypewriter + 0x4A4),
    (void*)((u8*)AdvanceMessageTypewriter + 0x4A4),
    (void*)((u8*)AdvanceMessageTypewriter + 0x4A4),
    (void*)((u8*)AdvanceMessageTypewriter + 0x4A4),
    (void*)((u8*)AdvanceMessageTypewriter + 0x4A4),
    (void*)((u8*)AdvanceMessageTypewriter + 0x4A4),
    (void*)((u8*)AdvanceMessageTypewriter + 0x4A4),
    (void*)((u8*)AdvanceMessageTypewriter + 0x4A4),
    (void*)((u8*)AdvanceMessageTypewriter + 0x4A4),
    (void*)((u8*)AdvanceMessageTypewriter + 0x4A4),
    (void*)((u8*)AdvanceMessageTypewriter + 0x4A4),
    (void*)((u8*)AdvanceMessageTypewriter + 0x4A4),
    (void*)((u8*)AdvanceMessageTypewriter + 0x430),
    (void*)((u8*)AdvanceMessageTypewriter + 0x4A4),
    (void*)((u8*)AdvanceMessageTypewriter + 0x358)
};

PadTriggerPopupFrame lbl_802500B0[1] = {
    { 256.0f, 32.0f, 0x0000, 0x3000, 0x4000, 0x4000 },
};

/* Real function-pointer dispatch table, confirmed via a genuine indirect
   call in RunTypeDispatchTableLoop (not yet independently landed/named): a loop
   (0x800BDCE0-0x800BDD04) reads a real `u8 @+0x2F0` "type" byte from an
   object, does `slwi r0,r0,2` (type*4), `lwzx r12, &lbl_802500C0, r0`
   (0x800BDCF0), then `mtctr r12; bctrl` (0x800BDCF4-0x800BDCF8) once per
   loop iteration. The adjacent RunPerPlayerTypeDispatchLoop (immediately following
   function, same 0x7C size, also un-landed) references the same table the
   same way. None of the callee functions are independently landed yet, so
   real per-slot names aren't available - kept generic, though the mix of
   real fn_ implementations and confirmed Nop_ stubs (Nop_800BEB88,
   Nop_800BE6B8) is genuine, not a guess. */
struct {
    void* p1;
    void* p2;
    void* p3;
    void* p4;
    void* p5;
    void* p6;
    void* p7;
    void* p8;
    void* p9;
    void* p10;
    void* p11;
    void* p12;
    void* p13;
    void* p14;
    void* p15;
    void* p16;
    void* p17;
    void* p18;
    void* p19;
} lbl_802500C0 = {
    (void*)((u8*)Nop_800BEB88),
    (void*)((u8*)fn_800BE6BC),
    (void*)((u8*)Nop_800BE6B8),
    (void*)((u8*)fn_800BE478),
    (void*)((u8*)fn_800BE398),
    (void*)((u8*)fn_800BE17C),
    (void*)((u8*)fn_8004838C),
    (void*)((u8*)fn_800BE088),
    (void*)((u8*)fn_800BDFC0),
    (void*)((u8*)fn_800BDF60),
    (void*)((u8*)fn_800BDE9C),
    (void*)((u8*)fn_80082ECC),
    (void*)((u8*)fn_80083CC0),
    (void*)((u8*)Nop_80083CBC),
    (void*)((u8*)fn_800BDDA4),
    (void*)((u8*)fn_80083794),
    (void*)((u8*)Nop_80083198),
    (void*)((u8*)fn_800BE6BC),
    (void*)((u8*)fn_800831D0)
};

struct {
    void* p1;
    void* p2;
    void* p3;
    void* p4;
    void* p5;
    void* p6;
    void* p7;
    void* p8;
} jumptable_8025010C = {
    (void*)((u8*)fn_800BCF70 + 0xBC),
    (void*)((u8*)fn_800BCF70 + 0xBC),
    (void*)((u8*)fn_800BCF70 + 0x19C),
    (void*)((u8*)fn_800BCF70 + 0x25C),
    (void*)((u8*)fn_800BCF70 + 0x324),
    (void*)((u8*)fn_800BCF70 + 0x3CC),
    (void*)((u8*)fn_800BCF70 + 0x474),
    (void*)((u8*)fn_800BCF70 + 0x51C)
};

u8 gap_05_8025012C_data[0x4] = {
    0x00,0x00,0x00,0x00,
};

u8 lbl_80250130[0x108] = {
    0x00,0x00,0x00,0x00,0x00,0xE8,0x00,0x78,0x00,0x00,0x00,0x00,0x00,0xE8,0x00,0x90,
    0x00,0x00,0x00,0x00,0x01,0x50,0x00,0x78,0x00,0x00,0x00,0x00,0x01,0xBD,0x00,0xB4,
    0xFF,0xCE,0x00,0x00,0x01,0x5A,0x00,0x98,0x00,0x00,0x00,0x00,0x01,0x48,0x00,0xB0,
    0x00,0x00,0x00,0x00,0x01,0x88,0x01,0x40,0x00,0x00,0x00,0x00,0x01,0x88,0x01,0x40,
    0x00,0x00,0x00,0x00,0x01,0x88,0x00,0xE0,0x00,0x00,0x00,0x00,0x01,0x88,0x01,0x10,
    0x00,0x00,0x00,0x00,0x01,0x48,0x00,0x58,0x00,0x00,0x00,0x00,0x01,0x48,0x00,0x58,
    0x00,0x00,0x00,0x00,0x00,0x18,0x00,0x18,0x24,0x00,0x00,0x00,0x30,0x00,0x0C,0x00,
    0x00,0x00,0x00,0x00,0x00,0x18,0x00,0x18,0x24,0x00,0x0C,0x00,0x30,0x00,0x18,0x00,
    0x00,0x00,0x00,0x00,0x00,0x18,0x00,0x18,0x24,0x00,0x18,0x00,0x30,0x00,0x24,0x00,
    0x00,0x00,0x00,0x00,0x00,0x18,0x00,0x18,0x24,0x00,0x24,0x00,0x30,0x00,0x30,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0xFF,0xF4,0xFF,0xF0,0x00,0x21,0x00,0x00,0xFF,0xED,
    0xFF,0xEC,0x00,0x0A,0xFF,0xEC,0xFF,0xE8,0x00,0x18,0x00,0x36,0x00,0x48,0x00,0x4E,
    0x00,0x00,0x00,0x00,0x18,0x00,0x18,0x00,0x00,0x18,0x00,0x36,0x00,0x48,0x00,0x4E,
    0x18,0x00,0x00,0x00,0x30,0x00,0x18,0x00,0x00,0x18,0x00,0x36,0x00,0x48,0x00,0x4E,
    0x0C,0x00,0x00,0x00,0x24,0x00,0x18,0x00,0x00,0x4E,0x00,0x3A,0x00,0x5E,0x00,0x4A,
    0x30,0x00,0x00,0x00,0x38,0x00,0x10,0x00,0x00,0x4E,0x00,0x3A,0x00,0x5E,0x00,0x4A,
    0x38,0x00,0x00,0x00,0x40,0x00,0x10,0x00,
};

struct {
    void* p1;
    void* p2;
    void* p3;
    void* p4;
    void* p5;
    void* p6;
    void* p7;
    void* p8;
    void* p9;
    void* p10;
    void* p11;
    void* p12;
} jumptable_80250238 = {
    (void*)((u8*)DrawScoreboardMessageText + 0x5F0),
    (void*)((u8*)DrawScoreboardMessageText + 0x5F0),
    (void*)((u8*)DrawScoreboardMessageText + 0x178),
    (void*)((u8*)DrawScoreboardMessageText + 0x1BC),
    (void*)((u8*)DrawScoreboardMessageText + 0x25C),
    (void*)((u8*)DrawScoreboardMessageText + 0x32C),
    (void*)((u8*)DrawScoreboardMessageText + 0x3D0),
    (void*)((u8*)DrawScoreboardMessageText + 0x3D0),
    (void*)((u8*)DrawScoreboardMessageText + 0x3D0),
    (void*)((u8*)DrawScoreboardMessageText + 0x474),
    (void*)((u8*)DrawScoreboardMessageText + 0x50C),
    (void*)((u8*)DrawScoreboardMessageText + 0x50C)
};

struct {
    void* p1;
    void* p2;
    void* p3;
    void* p4;
    void* p5;
    void* p6;
    void* p7;
    void* p8;
    void* p9;
    void* p10;
    void* p11;
    void* p12;
    void* p13;
    void* p14;
    void* p15;
    void* p16;
    void* p17;
} jumptable_80250268 = {
    (void*)((u8*)SetupHelpPopupWidget + 0x50),
    (void*)((u8*)SetupHelpPopupWidget + 0x7C),
    (void*)((u8*)SetupHelpPopupWidget + 0x94),
    (void*)((u8*)SetupHelpPopupWidget + 0xC0),
    (void*)((u8*)SetupHelpPopupWidget + 0xD8),
    (void*)((u8*)SetupHelpPopupWidget + 0x50),
    (void*)((u8*)SetupHelpPopupWidget + 0x104),
    (void*)((u8*)SetupHelpPopupWidget + 0x11C),
    (void*)((u8*)SetupHelpPopupWidget + 0x17C),
    (void*)((u8*)SetupHelpPopupWidget + 0x1AC),
    (void*)((u8*)SetupHelpPopupWidget + 0x288),
    (void*)((u8*)SetupHelpPopupWidget + 0x31C),
    (void*)((u8*)SetupHelpPopupWidget + 0x3B4),
    (void*)((u8*)SetupHelpPopupWidget + 0x44C),
    (void*)((u8*)SetupHelpPopupWidget + 0x4E4),
    (void*)((u8*)SetupHelpPopupWidget + 0x514),
    (void*)((u8*)SetupHelpPopupWidget + 0x53C)
};

u8 gap_05_802502AC_data[0x4] = {
    0x00,0x00,0x00,0x00,
};

u8 lbl_802502B0[0x50] = {
    0x00,0x01,0x02,0x03,0x03,0x04,0x04,0x05,0x05,0x06,0x06,0x07,0x07,0x08,0x08,0x09,
    0x09,0x0A,0x0D,0x0E,0x01,0x02,0x03,0x05,0x05,0x07,0x07,0x09,0x09,0x0B,0x0B,0x0D,
    0x0D,0x0F,0x0F,0x11,0x11,0x12,0x13,0x00,0x03,0x01,0x01,0x01,0x01,0x01,0x01,0x01,
    0x01,0x01,0x01,0x01,0x01,0x01,0x00,0x01,0x01,0x00,0x00,0x00,0x00,0x01,0x03,0x05,
    0x02,0x04,0x01,0x00,0x03,0x05,0x02,0x04,0x00,0x01,0x07,0x09,0x02,0x04,0x00,0x00,
};

u8 lbl_80250300[0x58] = {
    0x00,0x5E,0x00,0xBA,0x00,0xC4,0x00,0xBA,0x01,0x2A,0x00,0xBA,0x01,0x90,0x00,0xBA,
    0x01,0xF6,0x00,0xBA,0x00,0x5E,0x00,0xE5,0x00,0xC4,0x00,0xE5,0x01,0x2A,0x00,0xE5,
    0x01,0x90,0x00,0xE5,0x01,0xF6,0x00,0xE5,0x00,0x5E,0x01,0x10,0x00,0xC4,0x01,0x10,
    0x01,0x2A,0x01,0x10,0x01,0x90,0x01,0x10,0x01,0xF6,0x01,0x10,0x00,0x5E,0x01,0x3B,
    0x00,0xC4,0x01,0x3B,0x01,0x1B,0x00,0x6A,0x01,0x58,0x00,0x6A,0x01,0x95,0x00,0x6A,
    0x01,0xD2,0x00,0x6A,0x02,0x0F,0x00,0x6A,
};

u8 lbl_80250358[0x390] = {
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x38,0x00,0x00,0x00,0x00,0x10,0x00,0x1C,0x00,
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x08,0x00,0x00,0x1C,0x00,0x10,0x00,0x20,0x00,
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x20,0x00,0x00,0x20,0x00,0x10,0x00,0x30,0x00,
    0x00,0x00,0x00,0x00,0x00,0x08,0x00,0x38,0x10,0x00,0x00,0x00,0x14,0x00,0x1C,0x00,
    0x00,0x00,0x00,0x00,0x00,0x08,0x00,0x08,0x10,0x00,0x1C,0x00,0x14,0x00,0x20,0x00,
    0x00,0x00,0x00,0x00,0x00,0x08,0x00,0x20,0x10,0x00,0x20,0x00,0x14,0x00,0x30,0x00,
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x38,0x14,0x00,0x00,0x00,0x24,0x00,0x1C,0x00,
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x08,0x14,0x00,0x1C,0x00,0x24,0x00,0x20,0x00,
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x20,0x14,0x00,0x20,0x00,0x24,0x00,0x30,0x00,
    0x00,0x00,0x00,0x00,0x00,0x40,0x00,0x20,0x10,0x00,0x30,0x00,0x30,0x00,0x40,0x00,
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x20,0x30,0x00,0x0C,0x00,0x40,0x00,0x1C,0x00,
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x20,0x30,0x00,0x1C,0x00,0x40,0x00,0x2C,0x00,
    0x00,0x00,0x00,0x00,0x00,0x18,0x00,0x18,0x24,0x00,0x00,0x00,0x30,0x00,0x0C,0x00,
    0x00,0x00,0x00,0x00,0x00,0x18,0x00,0x18,0x24,0x00,0x0C,0x00,0x30,0x00,0x18,0x00,
    0x00,0x00,0x00,0x00,0x00,0x18,0x00,0x18,0x24,0x00,0x18,0x00,0x30,0x00,0x24,0x00,
    0x00,0x00,0x00,0x00,0x00,0x18,0x00,0x18,0x24,0x00,0x24,0x00,0x30,0x00,0x30,0x00,
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x18,0x30,0x00,0x00,0x00,0x40,0x00,0x0C,0x00,
    0x00,0x00,0x00,0x00,0x00,0x60,0x00,0x20,0x00,0x00,0x30,0x00,0x30,0x00,0x40,0x00,
    0x00,0x00,0x00,0x00,0x00,0xA0,0x00,0xA0,0x00,0x00,0x00,0x00,0x14,0x00,0x14,0x00,
    0x00,0x00,0x00,0x00,0x00,0xA0,0x00,0xA0,0x14,0x00,0x00,0x00,0x28,0x00,0x14,0x00,
    0x00,0x00,0x00,0x00,0x00,0xA0,0x00,0xA0,0x28,0x00,0x00,0x00,0x3C,0x00,0x14,0x00,
    0x00,0x00,0x00,0x00,0x00,0xA0,0x00,0xA0,0x00,0x00,0x14,0x00,0x14,0x00,0x28,0x00,
    0x00,0x00,0x00,0x00,0x00,0xA0,0x00,0xA0,0x14,0x00,0x14,0x00,0x28,0x00,0x28,0x00,
    0x00,0x00,0x00,0x00,0x00,0xA0,0x00,0xA0,0x28,0x00,0x14,0x00,0x3C,0x00,0x28,0x00,
    0x00,0x00,0x00,0x00,0x00,0xA0,0x00,0xA0,0x00,0x00,0x28,0x00,0x14,0x00,0x3C,0x00,
    0x00,0x00,0x00,0x00,0x00,0xA0,0x00,0xA0,0x14,0x00,0x28,0x00,0x28,0x00,0x3C,0x00,
    0x00,0x00,0x00,0x00,0x00,0xA0,0x00,0xA0,0x28,0x00,0x28,0x00,0x3C,0x00,0x3C,0x00,
    0x00,0x00,0x00,0x00,0x00,0xA0,0x00,0xA0,0x00,0x00,0x00,0x00,0x14,0x00,0x14,0x00,
    0x00,0x00,0x00,0x00,0x00,0xA0,0x00,0xA0,0x14,0x00,0x00,0x00,0x28,0x00,0x14,0x00,
    0x00,0x00,0x00,0x00,0x00,0xA0,0x00,0xA0,0x28,0x00,0x00,0x00,0x3C,0x00,0x14,0x00,
    0x00,0x00,0x00,0x00,0x00,0xA0,0x00,0xA0,0x00,0x00,0x14,0x00,0x14,0x00,0x28,0x00,
    0x00,0x00,0x00,0x00,0x00,0xA0,0x00,0xA0,0x14,0x00,0x14,0x00,0x28,0x00,0x28,0x00,
    0x00,0x00,0x00,0x00,0x00,0xA0,0x00,0xA0,0x28,0x00,0x14,0x00,0x3C,0x00,0x28,0x00,
    0x00,0x00,0x00,0x00,0x00,0xA0,0x00,0xA0,0x00,0x00,0x28,0x00,0x14,0x00,0x3C,0x00,
    0x00,0x00,0x00,0x00,0x00,0xA0,0x00,0xA0,0x14,0x00,0x28,0x00,0x28,0x00,0x3C,0x00,
    0x00,0x00,0x00,0x00,0x00,0xA0,0x00,0xA0,0x28,0x00,0x28,0x00,0x3C,0x00,0x3C,0x00,
    0x00,0x00,0x00,0x00,0x00,0xA0,0x00,0xA0,0x00,0x00,0x00,0x00,0x14,0x00,0x28,0x00,
    0x00,0x00,0x00,0x00,0x00,0xA0,0x00,0xA0,0x14,0x00,0x00,0x00,0x28,0x00,0x28,0x00,
    0x00,0x00,0x00,0x00,0x00,0x40,0x00,0x40,0x28,0x00,0x00,0x00,0x30,0x00,0x10,0x00,
    0x00,0x00,0x00,0x00,0x00,0x40,0x00,0x40,0x30,0x00,0x00,0x00,0x38,0x00,0x10,0x00,
    0x00,0x00,0x00,0x00,0x00,0x40,0x00,0x40,0x38,0x00,0x00,0x00,0x40,0x00,0x10,0x00,
    0x00,0x00,0x00,0x00,0x00,0x40,0x00,0x40,0x28,0x00,0x10,0x00,0x30,0x00,0x20,0x00,
    0x00,0x00,0x00,0x00,0x00,0x40,0x00,0x40,0x30,0x00,0x10,0x00,0x38,0x00,0x20,0x00,
    0x00,0x00,0x00,0x00,0x00,0x40,0x00,0x40,0x38,0x00,0x10,0x00,0x40,0x00,0x20,0x00,
    0x00,0x00,0x00,0x00,0x00,0x40,0x00,0x40,0x00,0x00,0x28,0x00,0x08,0x00,0x38,0x00,
    0x00,0x00,0x00,0x00,0x00,0x40,0x00,0x40,0x08,0x00,0x28,0x00,0x10,0x00,0x38,0x00,
    0x00,0x00,0x00,0x00,0x00,0x40,0x00,0x40,0x10,0x00,0x28,0x00,0x18,0x00,0x38,0x00,
    0x00,0x00,0x00,0x00,0x00,0x40,0x00,0x40,0x18,0x00,0x28,0x00,0x20,0x00,0x38,0x00,
    0x00,0x00,0x00,0x00,0x00,0x40,0x00,0x40,0x20,0x00,0x28,0x00,0x28,0x00,0x38,0x00,
    0x00,0x00,0x00,0x00,0x00,0x40,0x00,0x40,0x38,0x00,0x20,0x00,0x40,0x00,0x30,0x00,
    0x00,0x00,0x00,0x00,0x00,0x40,0x00,0x40,0x28,0x00,0x30,0x00,0x30,0x00,0x40,0x00,
    0x00,0x00,0x00,0x00,0x00,0x40,0x00,0x40,0x28,0x00,0x20,0x00,0x30,0x00,0x30,0x00,
    0x00,0x00,0x00,0x00,0x00,0x40,0x00,0x40,0x30,0x00,0x20,0x00,0x38,0x00,0x30,0x00,
    0x01,0x40,0x00,0x00,0x00,0x00,0x00,0x00,0x01,0x0F,0x01,0x6F,0x00,0x00,0x00,0x00,
    0x00,0xDF,0x01,0x3F,0x01,0x9F,0x00,0x00,0x00,0xAF,0x01,0x0F,0x01,0x6F,0x01,0xCF,
    0x01,0x40,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0xF5,0x01,0x8D,0x00,0x00,0x00,0x00,
    0x00,0xA9,0x01,0x40,0x01,0xD9,0x00,0x00,0x00,0x5D,0x00,0xF5,0x01,0x8D,0x02,0x25,
};

u8 lbl_802506E8[0x2E0] = {
    0x00,0x9F,0x00,0x45,0x01,0xDF,0x00,0x7D,0x13,0x00,0x0A,0x00,0x3B,0x00,0x11,0x00,
    0x00,0x00,0x00,0x00,0x00,0x10,0x00,0x10,0x04,0x00,0x39,0x00,0x06,0x00,0x3B,0x00,
    0x00,0x00,0x00,0x00,0x00,0x10,0x00,0x20,0x04,0x00,0x35,0x00,0x06,0x00,0x39,0x00,
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x20,0x06,0x00,0x35,0x00,0x0A,0x00,0x39,0x00,
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x10,0x06,0x00,0x39,0x00,0x0A,0x00,0x3B,0x00,
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x20,0x06,0x00,0x3B,0x00,0x0A,0x00,0x3F,0x00,
    0x00,0x00,0x00,0x00,0x00,0x10,0x00,0x20,0x04,0x00,0x3B,0x00,0x06,0x00,0x3F,0x00,
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x20,0x00,0x00,0x3B,0x00,0x04,0x00,0x3F,0x00,
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x10,0x00,0x00,0x39,0x00,0x04,0x00,0x3B,0x00,
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x20,0x00,0x00,0x35,0x00,0x04,0x00,0x39,0x00,
    0x00,0x00,0x00,0x00,0x00,0xB0,0x00,0x30,0x13,0x00,0x17,0x00,0x29,0x00,0x1D,0x00,
    0x00,0x00,0x00,0x00,0x00,0xE0,0x00,0x30,0x13,0x00,0x1D,0x00,0x2F,0x00,0x23,0x00,
    0x00,0x00,0x00,0x00,0x00,0xC8,0x00,0x30,0x13,0x00,0x11,0x00,0x2C,0x00,0x17,0x00,
    0x00,0x00,0x00,0x00,0x00,0x70,0x00,0x20,0x13,0x00,0x23,0x00,0x21,0x00,0x27,0x00,
    0x00,0x00,0x00,0x00,0x00,0x70,0x00,0x20,0x21,0x00,0x23,0x00,0x2F,0x00,0x27,0x00,
    0x00,0x00,0x00,0x00,0x00,0x70,0x00,0x20,0x13,0x00,0x27,0x00,0x21,0x00,0x2B,0x00,
    0x00,0x00,0x00,0x00,0x00,0x70,0x00,0x20,0x21,0x00,0x27,0x00,0x2F,0x00,0x2B,0x00,
    0x00,0x00,0x00,0x00,0x00,0x28,0x00,0x30,0x2C,0x00,0x11,0x00,0x31,0x00,0x17,0x00,
    0x00,0x00,0x00,0x00,0x00,0x28,0x00,0x30,0x31,0x00,0x11,0x00,0x36,0x00,0x17,0x00,
    0x00,0x00,0x00,0x00,0x00,0x28,0x00,0x30,0x36,0x00,0x11,0x00,0x3B,0x00,0x17,0x00,
    0x00,0x00,0x00,0x00,0x00,0x28,0x00,0x30,0x3B,0x00,0x11,0x00,0x40,0x00,0x17,0x00,
    0x00,0x00,0x00,0x00,0x00,0x58,0x00,0x48,0x00,0x00,0x2C,0x00,0x0B,0x00,0x35,0x00,
    0x00,0x00,0x00,0x00,0x00,0x58,0x00,0x48,0x0B,0x00,0x2C,0x00,0x16,0x00,0x35,0x00,
    0x00,0x00,0x00,0x00,0x00,0x58,0x00,0x48,0x16,0x00,0x2C,0x00,0x21,0x00,0x35,0x00,
    0x00,0x00,0x00,0x00,0x00,0x58,0x00,0x48,0x21,0x00,0x2C,0x00,0x2C,0x00,0x35,0x00,
    0x00,0x00,0x00,0x00,0x00,0x58,0x00,0x48,0x21,0x00,0x2C,0x00,0x2C,0x00,0x35,0x00,
    0x00,0x00,0x00,0x00,0x00,0x58,0x00,0x48,0x2C,0x00,0x2C,0x00,0x37,0x00,0x35,0x00,
    0x00,0x00,0x00,0x00,0x00,0x58,0x00,0x48,0x0B,0x00,0x2C,0x00,0x16,0x00,0x35,0x00,
    0x00,0x78,0x00,0x46,0x02,0x08,0x00,0x6E,0x00,0x00,0x00,0x00,0x32,0x00,0x05,0x00,
    0x00,0x00,0x00,0x00,0x00,0x38,0x00,0x28,0x32,0x00,0x00,0x00,0x39,0x00,0x05,0x00,
    0x00,0x00,0x00,0x00,0x00,0x38,0x00,0x28,0x39,0x00,0x00,0x00,0x40,0x00,0x05,0x00,
    0x00,0x00,0x00,0x00,0x00,0x38,0x00,0x28,0x2F,0x00,0x27,0x00,0x36,0x00,0x2C,0x00,
    0x00,0x00,0x00,0x00,0x00,0x38,0x00,0x28,0x36,0x00,0x27,0x00,0x3D,0x00,0x2C,0x00,
    0x00,0x00,0x00,0x00,0x00,0x28,0x00,0x18,0x3B,0x00,0x05,0x00,0x40,0x00,0x08,0x00,
    0x00,0x00,0x00,0x00,0x00,0x28,0x00,0x18,0x3B,0x00,0x08,0x00,0x40,0x00,0x0B,0x00,
    0x00,0x54,0x00,0x23,0x02,0x2C,0x00,0x4B,0x00,0x00,0x05,0x00,0x3B,0x00,0x0A,0x00,
    0x00,0x00,0x00,0x00,0x00,0x98,0x01,0x10,0x00,0x00,0x0A,0x00,0x13,0x00,0x2C,0x00,
    0x00,0x00,0x00,0x00,0x00,0x40,0x00,0x40,0x2F,0x00,0x17,0x00,0x37,0x00,0x1F,0x00,
    0x00,0x00,0x00,0x00,0x00,0x40,0x00,0x40,0x37,0x00,0x17,0x00,0x3F,0x00,0x1F,0x00,
    0x00,0x00,0x00,0x00,0x00,0x40,0x00,0x40,0x2F,0x00,0x1F,0x00,0x37,0x00,0x27,0x00,
    0x00,0x00,0x00,0x00,0x00,0x40,0x00,0x40,0x37,0x00,0x1F,0x00,0x3F,0x00,0x27,0x00,
    0x00,0x00,0x00,0x00,0x00,0x40,0x00,0x40,0x37,0x00,0x1F,0x00,0x3F,0x00,0x27,0x00,
    0x00,0x00,0x00,0x00,0x00,0x50,0x00,0x40,0x0A,0x00,0x35,0x00,0x14,0x00,0x3D,0x00,
    0x00,0x00,0x00,0x00,0x00,0x40,0x00,0x40,0x37,0x00,0x17,0x00,0x3F,0x00,0x1F,0x00,
    0x00,0x00,0x00,0x00,0x00,0x18,0x00,0x28,0x29,0x00,0x17,0x00,0x2C,0x00,0x1C,0x00,
    0x00,0x00,0x00,0x00,0x00,0x18,0x00,0x28,0x2C,0x00,0x17,0x00,0x2F,0x00,0x1C,0x00,
};

u8 lbl_802509C8[0x3B0] = {
    0x00,0x00,0x00,0x00,0x00,0x80,0x00,0x40,0x1D,0x00,0x00,0x00,0x2D,0x00,0x08,0x00,
    0x00,0x00,0x00,0x00,0x00,0x60,0x00,0x20,0x15,0x00,0x2D,0x00,0x21,0x00,0x31,0x00,
    0x00,0x00,0x00,0x00,0x00,0xB0,0x00,0x30,0x00,0x00,0x00,0x00,0x16,0x00,0x06,0x00,
    0x00,0x00,0x00,0x00,0x00,0xE0,0x00,0x30,0x00,0x00,0x06,0x00,0x1C,0x00,0x0C,0x00,
    0x00,0x00,0x00,0x00,0x01,0x30,0x00,0x28,0x00,0x00,0x31,0x00,0x26,0x00,0x36,0x00,
    0x00,0x00,0x00,0x00,0x01,0x80,0x00,0x58,0x09,0x00,0x22,0x00,0x39,0x00,0x2D,0x00,
    0x00,0xD0,0x01,0xA5,0x01,0xB0,0x01,0xC5,0x09,0x00,0x1B,0x00,0x25,0x00,0x1F,0x00,
    0x00,0x00,0x00,0x00,0x00,0xC8,0x00,0x38,0x27,0x00,0x2F,0x00,0x40,0x00,0x36,0x00,
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x20,0x09,0x00,0x2D,0x00,0x0D,0x00,0x31,0x00,
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x20,0x0D,0x00,0x2D,0x00,0x11,0x00,0x31,0x00,
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x20,0x11,0x00,0x2D,0x00,0x15,0x00,0x31,0x00,
    0x00,0x00,0x00,0x00,0x00,0x48,0x00,0xF8,0x00,0x00,0x12,0x00,0x09,0x00,0x31,0x00,
    0x00,0x00,0x00,0x00,0x00,0x10,0x00,0x18,0x09,0x00,0x1F,0x00,0x0B,0x00,0x22,0x00,
    0x00,0x00,0x00,0x00,0x00,0x10,0x00,0x18,0x0B,0x00,0x1F,0x00,0x0D,0x00,0x22,0x00,
    0x00,0x00,0x00,0x00,0x00,0x10,0x00,0x18,0x0D,0x00,0x1F,0x00,0x0F,0x00,0x22,0x00,
    0x00,0x00,0x00,0x00,0x00,0x10,0x00,0x18,0x0F,0x00,0x1F,0x00,0x11,0x00,0x22,0x00,
    0x00,0x00,0x00,0x00,0x00,0x10,0x00,0x18,0x11,0x00,0x1F,0x00,0x13,0x00,0x22,0x00,
    0x00,0x00,0x00,0x00,0x00,0x10,0x00,0x18,0x13,0x00,0x1F,0x00,0x15,0x00,0x22,0x00,
    0x00,0x00,0x00,0x00,0x00,0x10,0x00,0x18,0x15,0x00,0x1F,0x00,0x17,0x00,0x22,0x00,
    0x00,0x00,0x00,0x00,0x00,0x10,0x00,0x18,0x17,0x00,0x1F,0x00,0x19,0x00,0x22,0x00,
    0x00,0x00,0x00,0x00,0x00,0x10,0x00,0x18,0x19,0x00,0x1F,0x00,0x1B,0x00,0x22,0x00,
    0x00,0x00,0x00,0x00,0x00,0x10,0x00,0x18,0x1B,0x00,0x1F,0x00,0x1D,0x00,0x22,0x00,
    0x00,0x00,0x00,0x00,0x00,0x30,0x00,0x38,0x3A,0x00,0x22,0x00,0x40,0x00,0x29,0x00,
    0x00,0x00,0x00,0x00,0x00,0xE0,0x00,0x50,0x00,0x00,0x36,0x00,0x1C,0x00,0x40,0x00,
    0x00,0x00,0x00,0x00,0x00,0x08,0x00,0x50,0x09,0x00,0x36,0x00,0x0A,0x00,0x40,0x00,
    0x00,0x00,0x00,0x00,0x00,0x90,0x00,0x50,0x1C,0x00,0x36,0x00,0x2E,0x00,0x40,0x00,
    0x00,0x00,0x00,0x00,0x00,0x90,0x00,0x50,0x2E,0x00,0x36,0x00,0x40,0x00,0x40,0x00,
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x18,0x04,0x00,0x0F,0x00,0x08,0x00,0x12,0x00,
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x18,0x04,0x00,0x0C,0x00,0x08,0x00,0x0F,0x00,
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x18,0x29,0x00,0x16,0x00,0x2D,0x00,0x19,0x00,
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x18,0x00,0x00,0x0C,0x00,0x04,0x00,0x0F,0x00,
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x18,0x29,0x00,0x13,0x00,0x2D,0x00,0x16,0x00,
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x18,0x00,0x00,0x0F,0x00,0x04,0x00,0x12,0x00,
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x18,0x29,0x00,0x19,0x00,0x2D,0x00,0x1C,0x00,
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x18,0x29,0x00,0x19,0x00,0x2D,0x00,0x1C,0x00,
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x18,0x29,0x00,0x1C,0x00,0x2D,0x00,0x1F,0x00,
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x18,0x29,0x00,0x1C,0x00,0x2D,0x00,0x1F,0x00,
    0x00,0x00,0x00,0x00,0x02,0x00,0x00,0xF8,0x00,0x00,0x00,0x00,0x40,0x00,0x3E,0x00,
    0x00,0x00,0x00,0x00,0x00,0x30,0x00,0x30,0x00,0x00,0x00,0x00,0x06,0x00,0x18,0x00,
    0x00,0x00,0x00,0x00,0x00,0x30,0x00,0x30,0x06,0x00,0x00,0x00,0x0C,0x00,0x18,0x00,
    0x00,0x00,0x00,0x00,0x00,0x30,0x00,0x30,0x0C,0x00,0x00,0x00,0x12,0x00,0x18,0x00,
    0x00,0x00,0x00,0x00,0x00,0x30,0x00,0x30,0x12,0x00,0x00,0x00,0x18,0x00,0x18,0x00,
    0x00,0x00,0x00,0x00,0x00,0x30,0x00,0x30,0x18,0x00,0x00,0x00,0x1E,0x00,0x18,0x00,
    0x00,0x00,0x00,0x00,0x00,0x30,0x00,0x30,0x1E,0x00,0x00,0x00,0x24,0x00,0x18,0x00,
    0x00,0x00,0x00,0x00,0x00,0x30,0x00,0x30,0x24,0x00,0x00,0x00,0x2A,0x00,0x18,0x00,
    0x00,0x00,0x00,0x00,0x00,0x30,0x00,0x30,0x2A,0x00,0x00,0x00,0x30,0x00,0x18,0x00,
    0x00,0x00,0x00,0x00,0x00,0x30,0x00,0x30,0x30,0x00,0x00,0x00,0x36,0x00,0x18,0x00,
    0x00,0x00,0x00,0x00,0x00,0x30,0x00,0x30,0x00,0x00,0x18,0x00,0x06,0x00,0x30,0x00,
    0x00,0x00,0x00,0x00,0x00,0x30,0x00,0x30,0x06,0x00,0x18,0x00,0x0C,0x00,0x30,0x00,
    0x00,0x00,0x00,0x00,0x00,0x30,0x00,0x30,0x0C,0x00,0x18,0x00,0x12,0x00,0x30,0x00,
    0x00,0x00,0x00,0x00,0x00,0x30,0x00,0x30,0x12,0x00,0x18,0x00,0x18,0x00,0x30,0x00,
    0x00,0x00,0x00,0x00,0x00,0x30,0x00,0x30,0x18,0x00,0x18,0x00,0x1E,0x00,0x30,0x00,
    0x00,0x00,0x00,0x00,0x00,0x30,0x00,0x30,0x1E,0x00,0x18,0x00,0x24,0x00,0x30,0x00,
    0x00,0x00,0x00,0x00,0x00,0x30,0x00,0x30,0x24,0x00,0x18,0x00,0x2A,0x00,0x30,0x00,
    0x00,0x00,0x00,0x00,0x00,0x30,0x00,0x30,0x2A,0x00,0x18,0x00,0x30,0x00,0x30,0x00,
    0x00,0x00,0x00,0x00,0x00,0x30,0x00,0x30,0x30,0x00,0x18,0x00,0x36,0x00,0x30,0x00,
    0x00,0x00,0x00,0x00,0x00,0x30,0x00,0x30,0x36,0x00,0x00,0x00,0x3C,0x00,0x18,0x00,
    0x00,0x00,0x00,0x00,0x00,0x30,0x00,0x30,0x36,0x00,0x18,0x00,0x3C,0x00,0x30,0x00,
    0x00,0x00,0x00,0x96,0x00,0x00,0x00,0xE6,0x00,0x00,0x01,0x36,0x00,0x00,0x01,0x86,
};

struct {
    void* p1;
    void* p2;
    void* p3;
    void* p4;
    void* p5;
    void* p6;
    void* p7;
    void* p8;
    void* p9;
    void* p10;
    void* p11;
} jumptable_80250D78 = {
    (void*)((u8*)UpdateVsArenaSetupState + 0x2C8),
    (void*)((u8*)UpdateVsArenaSetupState + 0x604),
    (void*)((u8*)UpdateVsArenaSetupState + 0x94C),
    (void*)((u8*)UpdateVsArenaSetupState + 0xD28),
    (void*)((u8*)UpdateVsArenaSetupState + 0xF64),
    (void*)((u8*)UpdateVsArenaSetupState + 0x11B8),
    (void*)((u8*)UpdateVsArenaSetupState + 0x11F8),
    (void*)((u8*)UpdateVsArenaSetupState + 0x11F8),
    (void*)((u8*)UpdateVsArenaSetupState + 0x11F8),
    (void*)((u8*)UpdateVsArenaSetupState + 0x11F8),
    (void*)((u8*)UpdateVsArenaSetupState + 0x2214)
};

u8 gap_05_80250DA4_data[0x4] = {
    0x00,0x00,0x00,0x00,
};

u8 lbl_80250DA8[0xC0] = {
    0x00,0x00,0x00,0x00,0x00,0x80,0x00,0x40,0x21,0x00,0x10,0x00,0x31,0x00,0x20,0x00,
    0x00,0x70,0x00,0x49,0x02,0x10,0x00,0x81,0x00,0x00,0x00,0x00,0x34,0x00,0x0E,0x00,
    0x01,0x13,0x01,0xA4,0x01,0x73,0x01,0xC4,0x34,0x00,0x00,0x00,0x40,0x00,0x08,0x00,
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x50,0x32,0x00,0x0E,0x00,0x36,0x00,0x22,0x00,
    0x00,0x00,0x00,0x00,0x00,0x10,0x00,0x50,0x36,0x00,0x0E,0x00,0x38,0x00,0x22,0x00,
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x50,0x38,0x00,0x0E,0x00,0x3C,0x00,0x22,0x00,
    0x00,0x00,0x00,0x00,0x01,0x00,0x00,0x30,0x00,0x00,0x0E,0x00,0x20,0x00,0x1A,0x00,
    0x00,0x00,0x00,0x00,0x01,0x00,0x00,0x30,0x00,0x00,0x26,0x00,0x20,0x00,0x32,0x00,
    0x00,0x00,0x00,0x00,0x01,0x00,0x00,0x30,0x20,0x00,0x22,0x00,0x40,0x00,0x2E,0x00,
    0x00,0x00,0x00,0x00,0x01,0x00,0x00,0x30,0x00,0x00,0x1A,0x00,0x20,0x00,0x26,0x00,
    0x00,0x00,0x00,0x00,0x01,0x00,0x00,0x30,0x00,0x00,0x32,0x00,0x20,0x00,0x3E,0x00,
    0x00,0x00,0x00,0x00,0x01,0x00,0x00,0x30,0x20,0x00,0x2E,0x00,0x40,0x00,0x3A,0x00,
};

u8 lbl_80250E68[0x120] = {
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x38,0x00,0x00,0x00,0x00,0x10,0x00,0x1C,0x00,
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x08,0x00,0x00,0x1C,0x00,0x10,0x00,0x20,0x00,
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x20,0x00,0x00,0x20,0x00,0x10,0x00,0x30,0x00,
    0x00,0x00,0x00,0x00,0x00,0x08,0x00,0x38,0x10,0x00,0x00,0x00,0x14,0x00,0x1C,0x00,
    0x00,0x00,0x00,0x00,0x00,0x08,0x00,0x08,0x10,0x00,0x1C,0x00,0x14,0x00,0x20,0x00,
    0x00,0x00,0x00,0x00,0x00,0x08,0x00,0x20,0x10,0x00,0x20,0x00,0x14,0x00,0x30,0x00,
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x38,0x14,0x00,0x00,0x00,0x24,0x00,0x1C,0x00,
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x08,0x14,0x00,0x1C,0x00,0x24,0x00,0x20,0x00,
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x20,0x14,0x00,0x20,0x00,0x24,0x00,0x30,0x00,
    0x00,0x00,0x00,0x00,0x00,0x40,0x00,0x20,0x10,0x00,0x30,0x00,0x30,0x00,0x40,0x00,
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x20,0x30,0x00,0x0C,0x00,0x40,0x00,0x1C,0x00,
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x20,0x30,0x00,0x1C,0x00,0x40,0x00,0x2C,0x00,
    0x00,0x00,0x00,0x00,0x00,0x18,0x00,0x18,0x24,0x00,0x00,0x00,0x30,0x00,0x0C,0x00,
    0x00,0x00,0x00,0x00,0x00,0x18,0x00,0x18,0x24,0x00,0x0C,0x00,0x30,0x00,0x18,0x00,
    0x00,0x00,0x00,0x00,0x00,0x18,0x00,0x18,0x24,0x00,0x18,0x00,0x30,0x00,0x24,0x00,
    0x00,0x00,0x00,0x00,0x00,0x18,0x00,0x18,0x24,0x00,0x24,0x00,0x30,0x00,0x30,0x00,
    0x00,0x00,0x00,0x00,0x00,0x20,0x00,0x18,0x30,0x00,0x00,0x00,0x40,0x00,0x0C,0x00,
    0x00,0x00,0x00,0x00,0x00,0x60,0x00,0x20,0x00,0x00,0x30,0x00,0x30,0x00,0x40,0x00,
};

/* Real string-pointer table, confirmed via a genuine indexed read: the
   already-decompiled-elsewhere (still extern-only) UpdateSoundTestState
   (0x800C6888, game/GameStates.c's real GAME_STATE_SOUND_TEST update
   callback) reads a u16 track-select field, rlwinm's it into a *4 byte
   index, and does `lwzx r6, r6, r0` against `lis 0x8025/addi 0xf88` (i.e.
   exactly lbl_80250F88[trackIndex], 0x800C694C-0x800C6960) - the fetched
   pointer is then passed as an argument to a real `bl sprintf`
   (0x800F9F90, confirmed in symbols.txt) right before a text-draw call
   (bl 0x800A5F44 = DrawMultilineText). This is a genuine Sound Test
   menu "track name" string table. Fields retyped const char* (from void*)
   only where dtk's own relocation-based string detector flagged the target
   symbol data:string in symbols.txt - 77 of 78 slots qualify; the
   remaining trailing b78[4] is real padding, not a pointer. */
struct {
    const char* str1;
    const char* str2;
    const char* str3;
    const char* str4;
    const char* str5;
    const char* str6;
    const char* str7;
    const char* str8;
    const char* str9;
    const char* str10;
    const char* str11;
    const char* str12;
    const char* str13;
    const char* str14;
    const char* str15;
    const char* str16;
    const char* str17;
    const char* str18;
    const char* str19;
    const char* str20;
    const char* str21;
    const char* str22;
    const char* str23;
    const char* str24;
    const char* str25;
    const char* str26;
    const char* str27;
    const char* str28;
    const char* str29;
    const char* str30;
    const char* str31;
    const char* str32;
    const char* str33;
    const char* str34;
    const char* str35;
    const char* str36;
    const char* str37;
    const char* str38;
    const char* str39;
    const char* str40;
    const char* str41;
    const char* str42;
    const char* str43;
    const char* str44;
    const char* str45;
    const char* str46;
    const char* str47;
    const char* str48;
    const char* str49;
    const char* str50;
    const char* str51;
    const char* str52;
    const char* str53;
    const char* str54;
    const char* str55;
    const char* str56;
    const char* str57;
    const char* str58;
    const char* str59;
    const char* str60;
    const char* str61;
    const char* str62;
    const char* str63;
    const char* str64;
    const char* str65;
    const char* str66;
    const char* str67;
    const char* str68;
    const char* str69;
    const char* str70;
    const char* str71;
    const char* str72;
    const char* str73;
    const char* str74;
    const char* str75;
    const char* str76;
    const char* str77;
    u8 b78[4];
} lbl_80250F88 = {
    (const char*)lbl_8014CA40,
    (const char*)lbl_8029EFA0,
    (const char*)lbl_8029EFA8,
    (const char*)lbl_8029EFB0,
    (const char*)lbl_8029EFB8,
    (const char*)lbl_8029EFC0,
    (const char*)lbl_8029EFC8,
    (const char*)lbl_8029EFD0,
    (const char*)lbl_8029EFD8,
    (const char*)lbl_8029EFE0,
    (const char*)lbl_8029EFE8,
    (const char*)lbl_8029EFF0,
    (const char*)lbl_8029EFF8,
    (const char*)lbl_8029F000,
    (const char*)lbl_8029F008,
    (const char*)lbl_8014CA50,
    (const char*)lbl_8014CA60,
    (const char*)lbl_8014CA70,
    (const char*)lbl_8014CA80,
    (const char*)lbl_8029F010,
    (const char*)lbl_8029F014,
    (const char*)lbl_8029F018,
    (const char*)lbl_8029F01C,
    (const char*)lbl_8029F020,
    (const char*)lbl_8029F028,
    (const char*)lbl_8029F030,
    (const char*)lbl_8029F038,
    (const char*)lbl_8029F040,
    (const char*)lbl_8029F048,
    (const char*)lbl_8029F050,
    (const char*)lbl_8029F058,
    (const char*)lbl_8029F060,
    (const char*)lbl_8029F068,
    (const char*)lbl_8029F070,
    (const char*)lbl_8029F078,
    (const char*)lbl_8029F080,
    (const char*)lbl_8029F088,
    (const char*)lbl_8029F090,
    (const char*)lbl_8029F098,
    (const char*)lbl_8029F0A0,
    (const char*)lbl_8029F0A8,
    (const char*)lbl_8029F0B0,
    (const char*)lbl_8029F0B8,
    (const char*)lbl_8029F0C0,
    (const char*)lbl_8029F0C8,
    (const char*)lbl_8029F0D0,
    (const char*)lbl_8029F0D8,
    (const char*)lbl_8029F0E0,
    (const char*)lbl_8029F0E8,
    (const char*)lbl_8014CA90,
    (const char*)lbl_8014CAA0,
    (const char*)lbl_8014CAB0,
    (const char*)lbl_8014CAC0,
    (const char*)lbl_8014CAD0,
    (const char*)lbl_8014CAE0,
    (const char*)lbl_8014CAEC,
    (const char*)lbl_8014CAF8,
    (const char*)lbl_8014CB04,
    (const char*)lbl_8014CB10,
    (const char*)lbl_8014CB1C,
    (const char*)lbl_8029F0F0,
    (const char*)lbl_8029F0F8,
    (const char*)lbl_8029F100,
    (const char*)lbl_8014CB28,
    (const char*)lbl_8014CB34,
    (const char*)lbl_8014CB40,
    (const char*)lbl_8014CB4C,
    (const char*)lbl_8014CB58,
    (const char*)lbl_8014CB64,
    (const char*)lbl_8014CB70,
    (const char*)lbl_8014CB7C,
    (const char*)lbl_8014CB88,
    (const char*)lbl_8014CB94,
    (const char*)lbl_8014CBA0,
    (const char*)lbl_8014CBAC,
    (const char*)lbl_8014CBB8,
    (const char*)lbl_8014CBC4,
    {0x00,0x00,0x00,0x00}
};

u8 lbl_802510C0[0x50] = {
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0xBF,0x80,0x00,0x00,0x00,0x00,0x00,0x00,
    0xBF,0x80,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x3F,0x80,0x00,0x00,0x00,0x00,0x00,0x00,
    0x3F,0x80,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
    0x00,0x00,0x00,0x00,0xBF,0x80,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
};
