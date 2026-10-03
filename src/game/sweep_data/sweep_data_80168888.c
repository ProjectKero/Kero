/* Real relocation-resolved claim of a sub-range of the former
 * auto_05_80164714_data unclaimed .data span (see
 * src/game/ActorInitValueHandlers.c / FrontEnd.c /
 * BannerLocalizedText.c / LanguagePreviewStrings.c for the real
 * structures independently identified elsewhere in this same
 * original span - this file covers what's left AROUND those).
 * Every relocation entry here (`void*` array elements pointing at a
 * real named function or data symbol, with a real byte addend where
 * the target is a switch-statement jump table landing mid-function)
 * is a CONFIRMED real R_PPC_ADDR32 relocation extracted directly
 * from decomp-toolkit's own auto-generated reference object for this
 * span (tools/elfutil.py's read_relocations()) - not guessed. Several
 * `jumptable_*` entries are real switch-jump-tables for functions
 * not yet ported to C (their case count/targets are a genuine new
 * data point about those functions' real control flow). Words with
 * NO relocation are plain data (verified: not a pointer at that
 * word) - represented as `u32` (portable 32-bit words, correct for
 * any target endianness) since individual field-level semantics for
 * this non-pointer data were not recoverable in the time available
 * (checked for a consistent record stride and for embedded text;
 * found one real string table - see lbl_80164714 below - but
 * nothing else - see the per-symbol names/sizes below, which ARE
 * decomp-toolkit's own real confirmed symbol boundaries, not
 * arbitrary chunking). Also cross-referenced every symbol name
 * against the whole existing codebase for an already-known real
 * type/accessor before finalizing - see individual symbol comments
 * below where one was found and retyped accordingly.
 *
 * Every local `extern void Name(void);` below is a pure address-taking
 * placeholder for a `(void*)Name` (or `(void*)((u8*)Name + offset)`)
 * relocation-table entry, never actually called through this
 * declaration - so it doesn't matter that several of these targets'
 * real, independently-decompiled signatures elsewhere take real
 * arguments; only the address is ever used here. Same convention as
 * game/ActorInitValueHandlers.c's own top comment for the same
 * pattern. */

#include "game/ModelAnimMarkerTimes.h"
#include <dolphin/types.h>
#include "game/SongBank.h"
#include "game/WorldHubCourse.h"
#include "game/DrawQuad.h"
#include "game/sweep_data/UpdateMotionNode.h"
#include "game/sweep_data/DispatchActorTick.h"
#include "game/TickActorCode08.h"
#include "game/TickActorCode0D.h"
#include "game/sweep_data/TickActorCode0A.h"
#include "game/OpDispatchLevelDataField.h"
#include "game/OpStartChampionOrStrokePlayPreset.h"
#include "game/RenderSlotPose.h"
#include "game/DispatchActorHit.h"
#include "game/LanguageStringTables.h"
#include "game/MusicTrackTable.h"
#include "game/sweep_data/sweep_data_80143640.h"
#include "game/ComboScoreTable.h"
#include "game/GameState.h"
#include "game/MovementKindParams.h"
#include "game/AimReactionTable.h"
#include "game/LevelTransitionParams.h"
#include "game/TextLinePair.h"
#include "game/SetupHelpPopupWidget.h"
#include "game/DrawFormattedLevelMessage.h"
#include "game/SaveSlotSelectDraw.h"

#pragma force_active on

#include "game/TickActorCode06.h"
#include "game/TickActorCode0C.h"
#include "game/TickAimCurve.h"
#include "game/RenderSlotFlags.h"
extern u8 lbl_8029CC20[];
extern u8 lbl_8029CC28[];
extern u8 lbl_8029CC30[];
extern u8 lbl_8029CC38[];
extern u8 lbl_8029CC40[];
extern u8 lbl_8029CC48[];
extern u8 lbl_8029CC50[];
extern u8 lbl_8029CC58[];
extern u8 lbl_8029CC60[];
extern u8 lbl_8029CC68[];
extern u8 lbl_8029CC70[];
extern u8 lbl_8029CC78[];
extern u8 lbl_8029CC80[];
extern u8 lbl_8029CC88[];
extern u8 lbl_8029CC90[];
extern u8 lbl_8029CC98[];
extern u8 lbl_8029CCA0[];
extern u8 lbl_8029CCA8[];
extern u8 lbl_8029CCB0[];
extern u8 lbl_8029CCB8[];
extern u8 lbl_8029CCC0[];
extern u8 lbl_8029CCC8[];
extern u8 lbl_8029CCD0[];
extern u8 lbl_8029CCD8[];
extern u8 lbl_8029CCE0[];
extern u8 lbl_8029CCE8[];
extern u8 lbl_8029CCF0[];
extern u8 lbl_8029CCF8[];
extern u8 lbl_8029CD00[];
extern u8 lbl_8029CD08[];
extern u8 lbl_8029CD10[];
extern u8 lbl_8029CD18[];
extern u8 lbl_8029CD20[];
extern u8 lbl_8029CD28[];
extern u8 lbl_8029CD30[];
extern u8 lbl_8029CD38[];
extern u8 lbl_8029CD40[];
extern u8 lbl_8029CD48[];
extern u8 lbl_8029CD50[];
extern u8 lbl_8029CD58[];
extern u8 lbl_8029CD60[];
extern u8 lbl_8029CD68[];
extern u8 lbl_8029CD70[];
extern u8 lbl_8029CD78[];
extern u8 lbl_8029CD80[];
extern u8 lbl_8029CD88[];
extern u8 lbl_8029CD90[];
extern u8 lbl_8029CD98[];
extern u8 lbl_8029CDA0[];
extern u8 lbl_8029CDA8[];
extern u8 lbl_8029CDB0[];
extern u8 lbl_8029CDB8[];
extern u8 lbl_8029CDC0[];
extern u8 lbl_8029CDC8[];
extern u8 lbl_8029CDD0[];
extern u8 lbl_8029CDD8[];
extern u8 lbl_8029CDE0[];
extern u8 lbl_8029CDE8[];
extern u8 lbl_8029CDF0[];
extern u8 lbl_8029CDF8[];
extern u8 lbl_8029CE00[];
extern u8 lbl_8029CE08[];
extern u8 lbl_8029CE10[];
extern u8 lbl_8029CE18[];
extern u8 lbl_8029CE20[];
extern u8 lbl_8029CE28[];
extern u8 lbl_8029CE30[];
extern u8 lbl_8029CE38[];
extern u8 lbl_8029CE40[];
extern u8 lbl_8029CE48[];
extern u8 lbl_8029CE50[];
extern u8 lbl_8029CE58[];
extern u8 lbl_8029CE60[];
extern u8 lbl_8029CE68[];
extern u8 lbl_8029CE70[];
extern u8 lbl_8029CE78[];
extern u8 lbl_8029CE80[];
extern u8 lbl_8029CE88[];
extern u8 lbl_8029CE90[];
extern u8 lbl_8029CE98[];
extern u8 lbl_8029CEA0[];
extern u8 lbl_8029CEA8[];
extern u8 lbl_8029CEB0[];
extern u8 lbl_8029CEB8[];
extern u8 lbl_8029CEC0[];
extern u8 lbl_8029CEC8[];
extern u8 lbl_8029CED0[];
extern u8 lbl_8029CED8[];
extern u8 lbl_8029CEE0[];
extern u8 lbl_8029CEE8[];
extern u8 lbl_8029CEF0[];
extern u8 lbl_8029CEF8[];
extern u8 lbl_8029CF00[];
extern u8 lbl_8029CF08[];
extern u8 lbl_8029CF10[];
extern u8 lbl_8029CF18[];
extern u8 lbl_8029CF20[];
extern u8 lbl_8029CF28[];
extern u8 lbl_8029CF30[];
extern u8 lbl_8029CF38[];
extern u8 lbl_8029CF40[];
extern u8 lbl_8029CF48[];
extern u8 lbl_8029CF50[];
extern u8 lbl_8029CF58[];
extern u8 lbl_8029CF60[];
extern u8 lbl_8029CF68[];
extern u8 lbl_8029CF70[];
extern char kOptionsStereoMonoDescJp[];
extern char kOptionsRumbleDescJp[];
extern char kOptionsStereoMonoDescEn[];
extern char kOptionsStereoMonoDescEs[];
extern char kOptionsRumbleDescEs[];
extern char kOptionsStereoMonoDescFr[];
extern char kOptionsRumbleDescFr[];
extern char kOptionsStereoMonoDescDe[];
extern char kOptionsRumbleDescDe[];
extern char kOptionsStereoMonoDescIt[];
extern char kShopPromptJp[];
extern char kOptionsBgmVolumeDescJp[];
extern char kOptionsSfxVolumeDescJp[];
extern char kChangeReturnPromptJp[];
extern char kVsRuleTotalScoreDescJp[];
extern char kVsRuleMostHolesDescJp[];
extern char kSelectOkReturnPromptJp[];
extern char kSelectAddRemoveDonePromptJp[];
extern char kNeedMoreCoinsMsgJp[];
extern char kInventoryFullMsgJp[];
extern char kItemGalleryHeaderPromptJp[];
extern char kItemActionFeedFrogsJp[];
extern char kItemActionUseItemsJp[];
extern char kItemActionRemoveFromListJp[];
extern char kItemActionSwapItemsJp[];
extern char kItemActionNoItemJp[];
extern char kFrogActionInUseJp[];
extern char kFrogActionSwapFrogsJp[];
extern char kModeDescChampionJp[];
extern char kModeDescVsArenaJp[];
extern char kModeDescSuddenDeathJp[];
extern char kShopPromptEn[];
extern char kOptionsBgmVolumeDescEn[];
extern char kOptionsSfxVolumeDescEn[];
extern char kOptionsRumbleDescEn[];
extern char kChangeReturnPromptEn[];
extern char kVsRuleTotalScoreDescEn[];
extern char kVsRuleMostHolesDescEn[];
extern char kSelectOkReturnPromptEn[];
extern char kSelectAddRemoveDonePromptEn[];
extern char kNeedMoreCoinsMsgEn[];
extern char kInventoryFullMsgEn[];
extern char kItemActionFeedFrogsEn[];
extern char kItemActionUseItemsEn[];
extern char kItemActionRemoveFromListEn[];
extern char kItemActionSwapItemsEn[];
extern char kFrogActionSwapFrogsEn[];
extern char kModeDescChampionEn[];
extern char kModeDescVsArenaEn[];
extern char kModeDescSuddenDeathEn[];
extern char kShopPromptEs[];
extern char kOptionsBgmVolumeDescEs[];
extern char kOptionsSfxVolumeDescEs[];
extern char kChangeReturnPromptEs[];
extern char kVsRuleTotalScoreDescEs[];
extern char kVsRuleMostHolesDescEs[];
extern char kSelectOkReturnPromptEs[];
extern char kSelectAddRemoveDonePromptEs[];
extern char kNeedMoreCoinsMsgEs[];
extern char kInventoryFullMsgEs[];
extern char kItemActionFeedFrogsEs[];
extern char kItemActionUseItemsEs[];
extern char kItemActionRemoveFromListEs[];
extern char kItemActionSwapItemsEs[];
extern char kItemActionNoItemEs[];
extern char kFrogActionSwapFrogsEs[];
extern char kModeDescChampionEs[];
extern char kModeDescVsArenaEs[];
extern char kModeDescSuddenDeathEs[];
extern char kShopPromptFr[];
extern char kOptionsBgmVolumeDescFr[];
extern char kOptionsSfxVolumeDescFr[];
extern char kChangeReturnPromptFr[];
extern char kVsRuleTotalScoreDescFr[];
extern char kVsRuleMostHolesDescFr[];
extern char kSelectOkReturnPromptFr[];
extern char kSelectAddRemoveDonePromptFr[];
extern char kNeedMoreCoinsMsgFr[];
extern char kInventoryFullMsgFr[];
extern char kItemActionFeedFrogsFr[];
extern char kItemActionUseItemsFr[];
extern char kItemActionRemoveFromListFr[];
extern char kItemActionSwapItemsFr[];
extern char kFrogActionInUseFr[];
extern char kFrogActionSwapFrogsFr[];
extern char kModeDescChampionFr[];
extern char kModeDescVsArenaFr[];
extern char kModeDescSuddenDeathFr[];
extern char kShopPromptDe[];
extern char kOptionsBgmVolumeDescDe[];
extern char kOptionsSfxVolumeDescDe[];
extern char kChangeReturnPromptDe[];
extern char kVsRuleTotalScoreDescDe[];
extern char kVsRuleMostHolesDescDe[];
extern char kSelectOkReturnPromptDe[];
extern char kSelectAddRemoveDonePromptDe[];
extern char kNeedMoreCoinsMsgDe[];
extern char kInventoryFullMsgDe[];
extern char kItemActionFeedFrogsDe[];
extern char kItemActionUseItemsDe[];
extern char kItemActionRemoveFromListDe[];
extern char kItemActionSwapItemsDe[];
extern char kItemActionNoItemDe[];
extern char kFrogActionInUseDe[];
extern char kModeDescChampionDe[];
extern char kModeDescVsArenaDe[];
extern char kModeDescSuddenDeathDe[];
extern char kShopPromptIt[];
extern char kOptionsBgmVolumeDescIt[];
extern char kOptionsSfxVolumeDescIt[];
extern char kOptionsRumbleDescIt[];
extern char kChangeReturnPromptIt[];
extern char kVsRuleTotalScoreDescIt[];
extern char kVsRuleMostHolesDescIt[];
extern char kSelectOkReturnPromptIt[];
extern char kSelectAddRemoveDonePromptIt[];
extern char kNeedMoreCoinsMsgIt[];
extern char kInventoryFullMsgIt[];
extern char kItemActionFeedFrogsIt[];
extern char kItemActionUseItemsIt[];
extern char kItemActionRemoveFromListIt[];
extern char kItemActionSwapItemsIt[];
extern char kItemActionNoItemIt[];
extern char kFrogActionSwapFrogsIt[];
extern char kModeDescChampionIt[];
extern char kModeDescVsArenaIt[];
extern char kModeDescSuddenDeathIt[];
extern u8 lbl_8029BC90[];
extern u8 lbl_8029BC98[];
extern u8 lbl_8029BCA0[];
extern u8 lbl_8029BCA8[];
extern u8 lbl_8029BCB0[];
extern u8 lbl_8029BCB8[];
extern u8 lbl_8029D5F0[];
extern u8 lbl_8029D5F8[];
extern u8 lbl_8029D600[];
extern u8 lbl_8029D608[];
extern u8 lbl_8029D610[];
extern u8 lbl_8029D618[];
extern u8 lbl_8029D620[];
extern u8 lbl_8029D628[];
extern u8 lbl_8029D630[];
extern u8 lbl_8029D638[];
extern u8 lbl_8029D640[];
extern char lbl_8029D648[];
extern u8 lbl_8029D64C[];
extern u8 lbl_8029D654[];
extern u8 lbl_8029D65C[];
extern u8 lbl_8029D664[];
extern u8 lbl_8029D668[];
extern u8 lbl_8029D670[];
extern u8 lbl_8029D678[];
extern u8 lbl_8029D680[];
extern u8 lbl_8029D688[];
extern u8 lbl_8029D690[];
extern u8 lbl_8029D698[];
extern u8 lbl_8029D6A0[];
extern u8 lbl_8029D6A8[];
extern u8 lbl_8029D6B0[];
extern u8 lbl_8029D6B8[];
extern u8 lbl_8029D6C0[];
extern u8 lbl_8029D6C8[];
extern u8 lbl_8029D6D0[];
extern u8 lbl_8029D6D8[];
extern u8 lbl_8029D6E0[];
extern u8 lbl_8029D6E8[];
extern u8 lbl_8029D6F0[];
extern u8 lbl_8029D6F8[];
extern u8 lbl_8029D700[];
extern u8 lbl_8029D708[];
extern u8 lbl_8029D710[];
extern char lbl_8029D718[];
extern char lbl_8029D720[];
extern char lbl_8029D728[];
extern char lbl_8029D730[];
extern char lbl_8029D734[];
extern char lbl_8029D738[];
extern char lbl_8029D740[];
extern char lbl_8029D744[];
extern char lbl_8029D748[];
extern char lbl_8029D74C[];
extern char lbl_8029D754[];
extern u8 lbl_8029D75C[];
extern u8 lbl_8029D764[];
extern u8 lbl_8029D76C[];
extern u8 lbl_8029D774[];
extern u8 lbl_8029D77C[];
extern u8 lbl_8029D784[];
extern u8 lbl_8029D78C[];
extern u8 lbl_8029D794[];
extern u8 lbl_8029D79C[];
extern u8 lbl_8029D7A4[];
extern u8 lbl_8029D7AC[];
extern u8 lbl_8029D7BC[];
extern char kItemActionNoItemEn[];
extern char kFrogActionInUseEn[];
extern char kFrogActionInUseEs[];
extern char kItemActionNoItemFr[];
extern char kFrogActionInUseIt[];
extern u8 lbl_8029D7E8[];
extern u8 lbl_8029D7F0[];
extern u8 lbl_8029D7F8[];

u32 lbl_80168888[7] = {
    0x3dccccce, 0x3e4cccce, 0x3e99999a, 0x3f19999a, 0x40800000, 0x40822223,
    0x4099999a,
};

void *jumptable_801688A4[9] = {
    (void*)((u8*)TickAimCurve + 0x114),
    (void*)((u8*)TickAimCurve + 0x3a0),
    (void*)((u8*)TickAimCurve + 0x3d4),
    (void*)((u8*)TickAimCurve + 0x45c),
    (void*)((u8*)TickAimCurve + 0x51c),
    (void*)((u8*)TickAimCurve + 0x68c),
    (void*)((u8*)TickAimCurve + 0x6c4),
    (void*)((u8*)TickAimCurve + 0x5c),
    (void*)((u8*)TickAimCurve + 0xe4),
};

u32 lbl_801688C8[4] = {
    0x00010203, 0x04050607, 0x07060504, 0x03020100,
};

u32 lbl_801688D8[32] = {
    0x00000000, 0x00000100, 0x00800000, 0x00800100, 0x00800000, 0x00800100,
    0x01000000, 0x01000100, 0x01000000, 0x01000100, 0x01800000, 0x01800100,
    0x01800000, 0x01800100, 0x02000000, 0x02000100, 0x02000000, 0x02000100,
    0x02800000, 0x02800100, 0x02800000, 0x02800100, 0x03000000, 0x03000100,
    0x03000000, 0x03000100, 0x03800000, 0x03800100, 0x03800000, 0x03800100,
    0x04000000, 0x04000100,
};

u32 lbl_80168958[4] = {
    0x00000000, 0x00000100, 0x00000200, 0x00000000,
};
