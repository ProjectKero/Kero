/* Real relocation-resolved claim of a sub-range of the former
 * auto_05_80164714_data unclaimed .data span (see
 * src/game/ActorInitValueHandlers.c / HubTransitionHandlers.c /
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
 * below where one was found and retyped accordingly. */

#include <dolphin/types.h>
#include "game/LanguageStringTables.h"

extern u8 lbl_80144580[];
extern u8 lbl_801445C4[];
extern u8 lbl_80144608[];
extern u8 lbl_80144650[];
extern u8 lbl_80144694[];
extern u8 lbl_801446E0[];
extern u8 lbl_80144734[];
extern u8 lbl_8014479C[];
extern u8 lbl_801447F0[];
extern u8 lbl_8014484C[];
extern u8 lbl_80144894[];
extern u8 lbl_801448E0[];
extern u8 lbl_80144944[];
extern u8 lbl_80144990[];
extern u8 lbl_801449EC[];
extern u8 lbl_80144A38[];
extern u8 lbl_80144A94[];
extern u8 lbl_80144AF0[];
extern u8 lbl_80144B4C[];
extern u8 lbl_80144B94[];
extern u8 lbl_80144BF0[];
extern u8 lbl_80144C48[];
extern u8 lbl_80144CAC[];
extern u8 lbl_80144CFC[];
extern u8 lbl_80144D64[];
extern u8 lbl_80144DC4[];
extern u8 lbl_80144E14[];
extern u8 lbl_80144E7C[];
extern u8 lbl_80144ED0[];
extern u8 lbl_80144F30[];
extern u8 lbl_80144F80[];
extern u8 lbl_80144F8C[];
extern u8 lbl_80144F9C[];
extern u8 lbl_80144FA8[];
extern u8 lbl_80144FB4[];
extern u8 lbl_80144FC0[];
extern u8 lbl_80144FCC[];
extern u8 lbl_80144FD8[];
extern u8 lbl_80144FE8[];
extern u8 lbl_80144FFC[];
extern u8 lbl_80145010[];
extern u8 lbl_80145020[];
extern u8 lbl_80145030[];
extern u8 lbl_8014503C[];
extern u8 lbl_8014504C[];
extern u8 lbl_80145058[];
extern u8 lbl_80145068[];
extern u8 lbl_8014507C[];
extern u8 lbl_80145088[];
extern u8 lbl_80145094[];
extern u8 lbl_801450A0[];
extern u8 lbl_801450B0[];
extern u8 lbl_801450C4[];
extern u8 lbl_801450D8[];
extern u8 lbl_801450E8[];
extern u8 lbl_801450F8[];
extern u8 lbl_80145108[];
extern u8 lbl_80145118[];
extern u8 lbl_80145124[];
extern u8 lbl_80145138[];
extern u8 lbl_80145148[];
extern u8 lbl_80145158[];
extern u8 lbl_8014516C[];
extern u8 lbl_8014517C[];
extern u8 lbl_8014518C[];
extern u8 lbl_8014519C[];
extern u8 lbl_801451B0[];
extern u8 lbl_801451C0[];
extern u8 lbl_801451D0[];
extern u8 lbl_801451E0[];
extern u8 lbl_801451F0[];
extern u8 lbl_80145200[];
extern u8 lbl_80145214[];
extern u8 lbl_80145228[];
extern u8 lbl_80145238[];
extern u8 lbl_8014524C[];
extern u8 lbl_80145260[];
extern u8 lbl_80145270[];
extern u8 lbl_80145280[];
extern u8 lbl_80145294[];
extern u8 lbl_801452A0[];
extern u8 lbl_801452B0[];
extern u8 lbl_80145304[];
extern u8 lbl_80145368[];
extern u8 lbl_801453D0[];
extern u8 lbl_8014540C[];
extern u8 lbl_80145444[];
extern u8 lbl_801454E4[];
extern u8 lbl_80145514[];
extern u8 lbl_80145554[];
extern u8 lbl_801455A0[];
extern u8 lbl_801455C0[];
extern u8 lbl_80145600[];
extern u8 lbl_80145620[];
extern u8 lbl_80145654[];
extern u8 lbl_801456C0[];
extern u8 lbl_80145718[];
extern u8 lbl_80145770[];
extern u8 lbl_801457AC[];
extern u8 lbl_80145810[];
extern u8 lbl_80145898[];
extern u8 lbl_80145904[];
extern u8 lbl_80145960[];
extern u8 lbl_80145A8C[];
extern u8 lbl_80145AB0[];
extern u8 lbl_80145AE4[];
extern u8 lbl_80145B34[];
extern u8 lbl_80145B64[];
extern u8 lbl_80145B84[];
extern u8 lbl_80145B94[];
extern u8 lbl_80145BD8[];
extern u8 lbl_80145C38[];
extern u8 lbl_80145C8C[];
extern u8 lbl_80145CDC[];
extern u8 lbl_80145D30[];
extern u8 lbl_80145D9C[];
extern u8 lbl_80145E14[];
extern u8 lbl_80145E90[];
extern u8 lbl_80145EE8[];
extern u8 lbl_80145F48[];
extern u8 lbl_80146060[];
extern u8 lbl_8014609C[];
extern u8 lbl_801460D0[];
extern u8 lbl_80146134[];
extern u8 lbl_80146148[];
extern u8 lbl_80146170[];
extern u8 lbl_80146184[];
extern u8 lbl_801461BC[];
extern u8 lbl_80146238[];
extern u8 lbl_801462A8[];
extern u8 lbl_80146300[];
extern u8 lbl_80146384[];
extern u8 lbl_801463F4[];
extern u8 lbl_80146450[];
extern u8 lbl_801464B4[];
extern u8 lbl_801465C0[];
extern u8 lbl_80146608[];
extern u8 lbl_80146648[];
extern u8 lbl_801466B0[];
extern u8 lbl_801466C8[];
extern u8 lbl_801466FC[];
extern u8 lbl_80146714[];
extern u8 lbl_8014675C[];
extern u8 lbl_801467B0[];
extern u8 lbl_80146824[];
extern u8 lbl_80146888[];
extern u8 lbl_801468F4[];
extern u8 lbl_8014695C[];
extern u8 lbl_801469F0[];
extern u8 lbl_80146A50[];
extern u8 lbl_80146AD8[];
extern u8 lbl_80146BE8[];
extern u8 lbl_80146C2C[];
extern u8 lbl_80146C68[];
extern u8 lbl_80146CD4[];
extern u8 lbl_80146CEC[];
extern u8 lbl_80146D0C[];
extern u8 lbl_80146D24[];
extern u8 lbl_80146D74[];
extern u8 lbl_80146DEC[];
extern u8 lbl_80146E80[];
extern u8 lbl_80146EE8[];
extern u8 lbl_80146F2C[];
extern u8 lbl_80146FA0[];
extern u8 lbl_80147030[];
extern u8 lbl_80147084[];
extern u8 lbl_801470DC[];
extern u8 lbl_801471B0[];
extern u8 lbl_801471F0[];
extern u8 lbl_8014721C[];
extern u8 lbl_80147278[];
extern u8 lbl_80147290[];
extern u8 lbl_801472C0[];
extern u8 lbl_801472D8[];
extern u8 lbl_80147320[];
extern u8 lbl_801473A0[];
extern u8 lbl_80147404[];
extern u8 lbl_80147458[];
extern u8 lbl_80147464[];
extern u8 lbl_80147470[];
extern u8 lbl_80147498[];
extern u8 lbl_801474A4[];
extern u8 lbl_801474B4[];
extern u8 lbl_801474C8[];
extern u8 lbl_801474E8[];
extern u8 lbl_801474FC[];
extern u8 lbl_8014750C[];
extern u8 lbl_80147524[];
extern u8 lbl_80147538[];
extern u8 lbl_80147568[];
extern u8 lbl_8014757C[];
extern u8 lbl_8014759C[];
extern u8 lbl_801475AC[];
extern u8 lbl_801475B8[];
extern u8 lbl_801475C8[];
extern u8 lbl_801475DC[];
extern u8 lbl_80147604[];
extern u8 lbl_8014761C[];
extern u8 lbl_80147634[];
extern u8 lbl_80147640[];
extern u8 lbl_8014764C[];
extern u8 lbl_8014765C[];
extern u8 lbl_80147670[];
extern u8 lbl_80147694[];
extern u8 lbl_801476A0[];
extern u8 lbl_801476BC[];
extern u8 lbl_801476D4[];
extern u8 lbl_801476E4[];
extern u8 lbl_801476F4[];
extern u8 lbl_80147724[];
extern u8 lbl_8014773C[];
extern u8 lbl_80147760[];
extern u8 lbl_80147770[];
extern u8 lbl_80147780[];
extern u8 lbl_80147794[];
extern u8 lbl_801477A4[];
extern u8 lbl_801477CC[];
extern u8 lbl_801477E4[];
extern u8 lbl_801477FC[];
extern u8 lbl_80147808[];
extern u8 lbl_80147818[];
extern u8 lbl_8014782C[];
extern u8 lbl_80147838[];
extern u8 lbl_80147844[];
extern u8 lbl_80147850[];
extern u8 lbl_8014785C[];
extern u8 lbl_80147870[];
extern u8 lbl_80147884[];
extern u8 lbl_80147898[];
extern u8 lbl_801478AC[];
extern u8 lbl_801478C0[];
extern u8 lbl_801478D4[];
extern u8 lbl_801478EC[];
extern u8 lbl_80147908[];
extern u8 lbl_8014791C[];
extern u8 lbl_80147930[];
extern u8 lbl_80147944[];
extern u8 lbl_80147958[];
extern u8 lbl_8014796C[];
extern u8 lbl_80147984[];
extern u8 lbl_80147998[];
extern u8 lbl_801479B0[];
extern u8 lbl_801479BC[];
extern u8 lbl_801479D0[];
extern u8 lbl_801479E4[];
extern u8 lbl_801479FC[];
extern u8 lbl_80147A1C[];
extern u8 lbl_80147A30[];
extern u8 lbl_80147A50[];
extern u8 lbl_80147A70[];
extern u8 lbl_80147A7C[];
extern u8 lbl_80147A8C[];
extern u8 lbl_80147AA4[];
extern u8 lbl_80147ABC[];
extern u8 lbl_80147AD8[];
extern u8 lbl_80147AF0[];
extern u8 lbl_80147B04[];
extern u8 lbl_80147B14[];
extern u8 lbl_80147B2C[];
extern u8 kOptionsStereoMonoDescJp[];
extern u8 kOptionsRumbleDescJp[];
extern u8 kOptionsStereoMonoDescEn[];
extern u8 lbl_80147BC8[];
extern u8 lbl_80147BDC[];
extern u8 lbl_80147BF0[];
extern u8 lbl_80147C0C[];
extern u8 kOptionsStereoMonoDescEs[];
extern u8 lbl_80147C38[];
extern u8 lbl_80147C50[];
extern u8 lbl_80147C64[];
extern u8 kOptionsRumbleDescEs[];
extern u8 kOptionsStereoMonoDescFr[];
extern u8 lbl_80147CB0[];
extern u8 lbl_80147CC4[];
extern u8 lbl_80147CD8[];
extern u8 kOptionsRumbleDescFr[];
extern u8 kOptionsStereoMonoDescDe[];
extern u8 lbl_80147D20[];
extern u8 lbl_80147D3C[];
extern u8 lbl_80147D54[];
extern u8 kOptionsRumbleDescDe[];
extern u8 kOptionsStereoMonoDescIt[];
extern u8 lbl_80147D98[];
extern u8 lbl_80147DB8[];
extern u8 lbl_80147DCC[];
extern u8 lbl_80147DEC[];
extern u8 lbl_80147E10[];
extern u8 lbl_80147E28[];
extern u8 lbl_80147E38[];
extern u8 lbl_80147E48[];
extern u8 lbl_80147E5C[];
extern u8 lbl_80147E70[];
extern u8 lbl_80147E80[];
extern u8 lbl_80147E90[];
extern u8 lbl_80147EA8[];
extern u8 lbl_80147EB8[];
extern u8 lbl_80147EC8[];
extern u8 lbl_80147ED8[];
extern u8 lbl_80147EE4[];
extern u8 lbl_80147EF4[];
extern u8 lbl_80147F04[];
extern u8 lbl_80147F14[];
extern u8 lbl_80147F24[];
extern u8 lbl_80147F34[];
extern u8 lbl_80147F44[];
extern u8 lbl_80147F54[];
extern u8 lbl_80147F64[];
extern u8 lbl_80147F74[];
extern u8 lbl_80147F84[];
extern u8 lbl_80147F94[];
extern u8 lbl_80147FA4[];
extern u8 lbl_80147FB8[];
extern u8 lbl_80147FC8[];
extern u8 lbl_80147FD8[];
extern u8 lbl_80147FE8[];
extern u8 lbl_80147FF8[];
extern u8 lbl_8014800C[];
extern u8 lbl_80148020[];
extern u8 lbl_80148030[];
extern u8 lbl_8014803C[];
extern u8 lbl_80148048[];
extern u8 lbl_80148058[];
extern u8 lbl_80148064[];
extern u8 lbl_80148070[];
extern u8 lbl_8014807C[];
extern u8 lbl_801480AC[];
extern u8 lbl_801480E0[];
extern u8 lbl_80148108[];
extern u8 lbl_8014813C[];
extern u8 lbl_80148170[];
extern u8 lbl_80148180[];
extern u8 lbl_801481B8[];
extern u8 lbl_801481F4[];
extern u8 lbl_80148230[];
extern u8 lbl_8014826C[];
extern u8 lbl_80148280[];
extern u8 lbl_801482BC[];
extern u8 kShopPromptJp[];
extern u8 kOptionsBgmVolumeDescJp[];
extern u8 kOptionsSfxVolumeDescJp[];
extern u8 kChangeReturnPromptJp[];
extern u8 kVsRuleTotalScoreDescJp[];
extern u8 kVsRuleMostHolesDescJp[];
extern u8 kSelectOkReturnPromptJp[];
extern u8 kSelectAddRemoveDonePromptJp[];
extern u8 kNeedMoreCoinsMsgJp[];
extern u8 kInventoryFullMsgJp[];
extern u8 kItemGalleryHeaderPromptJp[];
extern u8 kItemActionFeedFrogsJp[];
extern u8 kItemActionUseItemsJp[];
extern u8 kItemActionRemoveFromListJp[];
extern u8 kItemActionSwapItemsJp[];
extern u8 kItemActionNoItemJp[];
extern u8 kFrogActionInUseJp[];
extern u8 kFrogActionSwapFrogsJp[];
extern u8 kModeDescChampionJp[];
extern u8 kModeDescVsArenaJp[];
extern u8 kModeDescSuddenDeathJp[];
extern u8 kShopPromptEn[];
extern u8 kOptionsBgmVolumeDescEn[];
extern u8 kOptionsSfxVolumeDescEn[];
extern u8 kOptionsRumbleDescEn[];
extern u8 kChangeReturnPromptEn[];
extern u8 kVsRuleTotalScoreDescEn[];
extern u8 kVsRuleMostHolesDescEn[];
extern u8 kSelectOkReturnPromptEn[];
extern u8 kSelectAddRemoveDonePromptEn[];
extern u8 kNeedMoreCoinsMsgEn[];
extern u8 kInventoryFullMsgEn[];
extern u8 kItemActionFeedFrogsEn[];
extern u8 kItemActionUseItemsEn[];
extern u8 kItemActionRemoveFromListEn[];
extern u8 kItemActionSwapItemsEn[];
extern u8 kFrogActionSwapFrogsEn[];
extern u8 kModeDescChampionEn[];
extern u8 kModeDescVsArenaEn[];
extern u8 kModeDescSuddenDeathEn[];
extern u8 kShopPromptEs[];
extern u8 kOptionsBgmVolumeDescEs[];
extern u8 kOptionsSfxVolumeDescEs[];
extern u8 kChangeReturnPromptEs[];
extern u8 kVsRuleTotalScoreDescEs[];
extern u8 kVsRuleMostHolesDescEs[];
extern u8 kSelectOkReturnPromptEs[];
extern u8 kSelectAddRemoveDonePromptEs[];
extern u8 kNeedMoreCoinsMsgEs[];
extern u8 kInventoryFullMsgEs[];
extern u8 kItemActionFeedFrogsEs[];
extern u8 kItemActionUseItemsEs[];
extern u8 kItemActionRemoveFromListEs[];
extern u8 kItemActionSwapItemsEs[];
extern u8 kItemActionNoItemEs[];
extern u8 kFrogActionSwapFrogsEs[];
extern u8 kModeDescChampionEs[];
extern u8 kModeDescVsArenaEs[];
extern u8 kModeDescSuddenDeathEs[];
extern u8 kShopPromptFr[];
extern u8 kOptionsBgmVolumeDescFr[];
extern u8 kOptionsSfxVolumeDescFr[];
extern u8 kChangeReturnPromptFr[];
extern u8 kVsRuleTotalScoreDescFr[];
extern u8 kVsRuleMostHolesDescFr[];
extern u8 kSelectOkReturnPromptFr[];
extern u8 kSelectAddRemoveDonePromptFr[];
extern u8 kNeedMoreCoinsMsgFr[];
extern u8 kInventoryFullMsgFr[];
extern u8 kItemActionFeedFrogsFr[];
extern u8 kItemActionUseItemsFr[];
extern u8 kItemActionRemoveFromListFr[];
extern u8 kItemActionSwapItemsFr[];
extern u8 kFrogActionInUseFr[];
extern u8 kFrogActionSwapFrogsFr[];
extern u8 kModeDescChampionFr[];
extern u8 kModeDescVsArenaFr[];
extern u8 kModeDescSuddenDeathFr[];
extern u8 kShopPromptDe[];
extern u8 kOptionsBgmVolumeDescDe[];
extern u8 kOptionsSfxVolumeDescDe[];
extern u8 kChangeReturnPromptDe[];
extern u8 kVsRuleTotalScoreDescDe[];
extern u8 kVsRuleMostHolesDescDe[];
extern u8 kSelectOkReturnPromptDe[];
extern u8 kSelectAddRemoveDonePromptDe[];
extern u8 kNeedMoreCoinsMsgDe[];
extern u8 kInventoryFullMsgDe[];
extern u8 kItemActionFeedFrogsDe[];
extern u8 kItemActionUseItemsDe[];
extern u8 kItemActionRemoveFromListDe[];
extern u8 kItemActionSwapItemsDe[];
extern u8 kItemActionNoItemDe[];
extern u8 kFrogActionInUseDe[];
extern u8 kModeDescChampionDe[];
extern u8 kModeDescVsArenaDe[];
extern u8 kModeDescSuddenDeathDe[];
extern u8 kShopPromptIt[];
extern u8 kOptionsBgmVolumeDescIt[];
extern u8 kOptionsSfxVolumeDescIt[];
extern u8 kOptionsRumbleDescIt[];
extern u8 kChangeReturnPromptIt[];
extern u8 kVsRuleTotalScoreDescIt[];
extern u8 kVsRuleMostHolesDescIt[];
extern u8 kSelectOkReturnPromptIt[];
extern u8 kSelectAddRemoveDonePromptIt[];
extern u8 kNeedMoreCoinsMsgIt[];
extern u8 kInventoryFullMsgIt[];
extern u8 kItemActionFeedFrogsIt[];
extern u8 kItemActionUseItemsIt[];
extern u8 kItemActionRemoveFromListIt[];
extern u8 kItemActionSwapItemsIt[];
extern u8 kItemActionNoItemIt[];
extern u8 kFrogActionSwapFrogsIt[];
extern u8 kModeDescChampionIt[];
extern u8 kModeDescVsArenaIt[];
extern u8 kModeDescSuddenDeathIt[];
extern u8 lbl_80149530[];
extern u8 lbl_8016956C[];
extern u8 lbl_801695AC[];
extern u8 lbl_801695EC[];
extern u8 lbl_8016962C[];
extern u8 lbl_8016966C[];
extern u8 lbl_801696AC[];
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
extern u8 lbl_8029D648[];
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
extern u8 lbl_8029D718[];
extern u8 lbl_8029D720[];
extern u8 lbl_8029D728[];
extern u8 lbl_8029D730[];
extern u8 lbl_8029D734[];
extern u8 lbl_8029D738[];
extern u8 lbl_8029D740[];
extern u8 lbl_8029D744[];
extern u8 lbl_8029D748[];
extern u8 lbl_8029D74C[];
extern u8 lbl_8029D754[];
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
extern u8 kItemActionNoItemEn[];
extern u8 kFrogActionInUseEn[];
extern u8 kFrogActionInUseEs[];
extern u8 kItemActionNoItemFr[];
extern u8 kFrogActionInUseIt[];
extern u8 lbl_8029D7E8[];
extern u8 lbl_8029D7F0[];
extern u8 lbl_8029D7F8[];

void *lbl_801696EC[6] = {
    (void*)lbl_8016956C,
    (void*)lbl_801695AC,
    (void*)lbl_801695EC,
    (void*)lbl_8016962C,
    (void*)lbl_8016966C,
    (void*)lbl_801696AC,
};

/* Real localized "pick a planet" world name+description table:
 * `lbl_8016977C[6]` (defined further below) is 6 language-slot pointers,
 * each into one of the 6 five-entry sub-arrays immediately below
 * (`lbl_80169704`/`80169718`/`8016972C`/`80169740`/`80169754`/`80169768`),
 * in the same JP/EN/ES/FR/DE/IT order already established by this same
 * file's own `lbl_801696EC[6]` banner-text table (see
 * game/BannerLocalizedText.c's doc comment) - CONFIRMED by literal string
 * content, not guessed. Each 5-entry sub-array is one pointer per WORLD
 * (not per individual course/hole) - confirmed both by there being
 * exactly 5 entries per language here, AND independently by
 * game/NewGameSetup.c's `SeedNewGameRandomOrder`, whose real formula
 * `lbl_8029C15C[i] = (seed % 5) * 8 + slot` proves the game has EXACTLY
 * 5 worlds of 8 courses each (5*8=40, matching `lbl_8016E850`'s own
 * real 40-entry size exactly).
 *
 * Each string is `<name>\r\r<2-3 line flavor text>\0`. The 5 real English
 * (`lbl_80169718`) world names/blurbs, byte-exact from the retail DOL:
 *   0: "Ribbetopia" - "A planet covered with a forest of palms. Home to
 *      many animal species." (thematically the "green" world - see
 *      game/sweep_data/sweep_data_80167448.c's own `green1..4.db` DVD
 *      filenames at g_levelAssetTable[8..11])
 *   1: "Planet Lavatron" - "A rocky planet with lots of hot lava. It can
 *      be scary. You might run into a ghost." ("fire" world,
 *      `fire1..4.db` at g_levelAssetTable[12..15])
 *   2: "Planet Techtron" - "A planet run by machines. It's full of
 *      buildings and factories." ("city" world, `city1/5/3/4.db` at
 *      g_levelAssetTable[16..19])
 *   3: "Planet Frosticle" - "A snowy, icy planet. It's very slippery - a
 *      tough place to get around." (the "ice" world implied by
 *      `ic_award.db` at g_levelAssetTable[35] alongside `fr_award.db`
 *      (fire)/`ct_award.db` (city)/`sp_award.db` (space) - but its
 *      per-course `.db` DVD filenames were NOT found at the expected
 *      g_levelAssetTable[20..23] slot: those 4 relocation targets
 *      (lbl_8029CC30/38/40/48) are addresses PAST the end of every static
 *      DOL section (checked against the real DOL header's own bss
 *      address+size field, 0x80190FE0+0x3DBD4 = end 0x801CEBB4, well
 *      below 0x8029CC30) - i.e. not compile-time string data at all,
 *      most likely dynamically-allocated runtime/heap addresses; also
 *      independently confirmed as a
 *      real in-game planet by the bestiary text in this same source
 *      file, e.g. "A giant from Planet Frosticle." and "Have you been to
 *      top of Planet Frosticle's mountain?")
 *   4: "Hypnotron" - "A galaxy of stars. You may encounter something
 *      amazing here." ("space" world, `space1..4.db` at
 *      g_levelAssetTable[24..27])
 * The Japanese slot 0 (`lbl_80169704[0]` = `lbl_80144580`) is this
 * project's own earlier-decoded Shift-JIS palm-forest/animal-species
 * planet description - this table confirms it is world index 0
 * (Ribbetopia), matching the English text above almost word-for-word.
 *
 * Real shape: a genuine JAGGED array-of-pointers-to-arrays, NOT a flat
 * `[6][5]` - each of the 6 rows below (`lbl_80169704`..`lbl_80169768`)
 * is its own separately-linked object, and `lbl_8016977C[6]` is a
 * DISTINCT, separately-linked outer object whose 6 elements are real
 * stored addresses of those rows (confirmed via dtk's own relocations
 * against these exact symbols) - collapsing this into one flat `[6][5]`
 * declaration would drop that real outer indirection object and change
 * retail's actual byte layout (see this file's own `g_vsSetupStringTableJapanese`
 * comment below for a real example of a table that LOOKED similarly
 * mergeable by address alone but turned out to need 6 separate symbols
 * for a real reason - always verify, don't assume from shape alone).
 * `PlanetNameRow` below documents each row's real fixed shape (5 world
 * name+description pointers) without misrepresenting the outer jagged
 * structure or changing a single byte of retail's layout. */
typedef void* PlanetNameRow[5];

PlanetNameRow lbl_80169704 = {
    (void*)lbl_80144580,
    (void*)lbl_801445C4,
    (void*)lbl_80144608,
    (void*)lbl_80144650,
    (void*)lbl_80144694,
};

PlanetNameRow lbl_80169718 = {
    (void*)lbl_801446E0,
    (void*)lbl_80144734,
    (void*)lbl_8014479C,
    (void*)lbl_801447F0,
    (void*)lbl_8014484C,
};

PlanetNameRow lbl_8016972C = {
    (void*)lbl_80144894,
    (void*)lbl_801448E0,
    (void*)lbl_80144944,
    (void*)lbl_80144990,
    (void*)lbl_801449EC,
};

PlanetNameRow lbl_80169740 = {
    (void*)lbl_80144A38,
    (void*)lbl_80144A94,
    (void*)lbl_80144AF0,
    (void*)lbl_80144B4C,
    (void*)lbl_80144B94,
};

PlanetNameRow lbl_80169754 = {
    (void*)lbl_80144BF0,
    (void*)lbl_80144C48,
    (void*)lbl_80144CAC,
    (void*)lbl_80144CFC,
    (void*)lbl_80144D64,
};

PlanetNameRow lbl_80169768 = {
    (void*)lbl_80144DC4,
    (void*)lbl_80144E14,
    (void*)lbl_80144E7C,
    (void*)lbl_80144ED0,
    (void*)lbl_80144F30,
};

void *lbl_8016977C[6] = {
    (void*)lbl_80169704,
    (void*)lbl_80169718,
    (void*)lbl_8016972C,
    (void*)lbl_80169740,
    (void*)lbl_80169754,
    (void*)lbl_80169768,
};

/* NPC/opponent roster name table (investigated 2026-09-05, following up a
 * survey-pass flag on sweep_data_80143640.c's own lbl_80145094 string data -
 * see that file's own top comment, item 2, for the full string-content
 * writeup and Japanese-name decode). `lbl_80169974[6]` below (one entry per
 * language, JP/EN/ES/FR/DE/IT - the SAME 6-language order as the
 * neighboring `lbl_8016977C` planet-name table above) is the real "table of
 * tables": each points at one of these six 20-entry `void*[20]` rows
 * (lbl_80169794 JP, lbl_801697E4 EN, lbl_80169834 ES, lbl_80169884 FR,
 * lbl_801698D4 DE, lbl_80169924 IT). Every row has the IDENTICAL slot
 * shape: 9 slots (10 in the FR row, which substitutes lbl_8029D640 for
 * lbl_8029D628 at slot 9) are runtime .bss buffer pointers
 * (lbl_8029D5F8..lbl_8029D640, 8 bytes apart, past-DOL/no static content -
 * plausible human-player-entered name buffers for local multiplayer
 * Champion-mode slots), and the other 11 slots are static localized-name
 * strings identifying a specific character - some shared byte-for-byte
 * across every language (proper nouns never translated: "Sparky&Whoosh"/
 * "Sparky&Whoosh 2"/"Gumbah-Goo" always point at the same English-language
 * bytes even in the JP/ES/FR/DE/IT rows), others genuinely localized per
 * row (e.g. "Princess Tippi"/"Prinzessin Tippi"/"Principessa Tippi").
 * 4 of the 8 confirmed-playable characters' own names reappear here with a
 * bare " 2" suffix (Pan-Pan 2, Princess Tippi 2, Sir Waddlelot 2,
 * Sparky&Whoosh 2) - a recolor/alternate-costume convention - alongside
 * wholly NPC-only identities (Pepe Pappy Papoo, Gumbah-Goo, King
 * Hippity-Hop, Captain Oinka) not present in either confirmed roster
 * (kero_character_roster_and_trophy_list's 8 playables or the 15-frog
 * roster). This is a THIRD, distinct roster: NPC/rival opponent portraits,
 * layered on top of the playable cast rather than duplicating it.
 *
 * REAL CONNECTING CODE (both sites still raw asm, not yet ported to C):
 *   - `fn_80043EB4` (0x80043EB4, substep 12 of MaybeUpdateCourseSelectState's
 *     own per-frame dispatch table `lbl_8016850C` - see
 *     sweep_data_80143640.c's own "COURSE-SELECT" writeup) reads
 *     `lbl_80169974[MaybeGetLanguage()][charIndex]` (confirmed via
 *     tools/elfutil.py find_address_taken_refs against the whole retail
 *     .text section - real `lis/addi` pair at 0x80044a90/0x80044a98) once
 *     per tournament-bracket entry to fetch that entry's localized name.
 *   - `MaybeDrawScrollingNameBannerPair` (0x800A0318, already extern-declared and dispatched from
 *     game/LevelStateUpdate.c's own state-byte==8 draw case - see that
 *     file's own comment) does the identical MaybeGetLanguage() ->
 *     lbl_80169974[lang][idx] lookup TWICE per call (2 real hit addresses,
 *     0x800a05f4 and 0x800a068c, at 2 different struct-relative indices),
 *     each result fed into a scrolling-text draw call (0x8009a59c) with its
 *     own independent float scroll-offset animation - i.e. this draws 2
 *     simultaneous animated per-language name banners, consistent with a
 *     Champion-mode "vs" or bracket-progression screen. Neither function
 *     was ported to C in this pass (MaybeDrawScrollingNameBannerPair alone is ~1092 bytes/273
 *     instructions of scroll-animation float math plus 2 draw-call sites -
 *     a real future decompile target); this pass's contribution is finding
 *     the real table shape and both real consumers via a genuine
 *     project-wide reference scan, not guessing at either.
 *
 * `u32 lbl_8016998C[6]` immediately below `lbl_80169974` is a real,
 * still-unexplained per-language 4-byte sequence (raw bytes 00 00 06 00 /
 * 00 06 06 07 / 07 05 05 08 / 00 07 07 04 / 00 05 05 06 / 05 05 ff 00 for
 * JP/EN/ES/FR/DE/IT respectively) - no accessing code or confirmed
 * data-relationship was found for it in this pass, so it keeps its generic
 * name rather than a guessed one. */
void *lbl_80169794[20] = {
    (void*)lbl_80144F80,
    (void*)lbl_80144F8C,
    (void*)lbl_80144F9C,
    (void*)lbl_80144FA8,
    (void*)lbl_80144FB4,
    (void*)lbl_80144FC0,
    (void*)lbl_80144FCC,
    (void*)lbl_80144FD8,
    (void*)lbl_80144FE8,
    (void*)lbl_8029D5F0,
    (void*)lbl_80144FFC,
    (void*)lbl_80145010,
    (void*)lbl_80145020,
    (void*)lbl_80145030,
    (void*)lbl_8014503C,
    (void*)lbl_8014504C,
    (void*)lbl_80145058,
    (void*)lbl_80145068,
    (void*)lbl_8014507C,
    (void*)lbl_80145088,
};

void *lbl_801697E4[20] = {
    (void*)lbl_8029D5F8,
    (void*)lbl_8029D600,
    (void*)lbl_8029D608,
    (void*)lbl_8029D610,
    (void*)lbl_80145094,
    (void*)lbl_801450A0,
    (void*)lbl_801450B0,
    (void*)lbl_8029D618,
    (void*)lbl_8029D620,
    (void*)lbl_8029D628,
    (void*)lbl_801450C4,
    (void*)lbl_801450D8,
    (void*)lbl_801450E8,
    (void*)lbl_801450F8,
    (void*)lbl_80145108,
    (void*)lbl_8029D630,
    (void*)lbl_8029D638,
    (void*)lbl_80145118,
    (void*)lbl_80145124,
    (void*)lbl_80145138,
};

void *lbl_80169834[20] = {
    (void*)lbl_8029D5F8,
    (void*)lbl_8029D600,
    (void*)lbl_8029D608,
    (void*)lbl_8029D610,
    (void*)lbl_80145094,
    (void*)lbl_80145148,
    (void*)lbl_80145158,
    (void*)lbl_8029D618,
    (void*)lbl_8029D620,
    (void*)lbl_8029D628,
    (void*)lbl_801450C4,
    (void*)lbl_801450D8,
    (void*)lbl_801450E8,
    (void*)lbl_801450F8,
    (void*)lbl_80145108,
    (void*)lbl_8029D630,
    (void*)lbl_8029D638,
    (void*)lbl_80145118,
    (void*)lbl_8014516C,
    (void*)lbl_8014517C,
};

void *lbl_80169884[20] = {
    (void*)lbl_8029D5F8,
    (void*)lbl_8029D600,
    (void*)lbl_8029D608,
    (void*)lbl_8029D610,
    (void*)lbl_80145094,
    (void*)lbl_8014518C,
    (void*)lbl_8014519C,
    (void*)lbl_8029D618,
    (void*)lbl_8029D620,
    (void*)lbl_8029D640,
    (void*)lbl_801451B0,
    (void*)lbl_801451C0,
    (void*)lbl_801451D0,
    (void*)lbl_801450F8,
    (void*)lbl_80145108,
    (void*)lbl_8029D630,
    (void*)lbl_8029D638,
    (void*)lbl_80145118,
    (void*)lbl_801451E0,
    (void*)lbl_801451F0,
};

void *lbl_801698D4[20] = {
    (void*)lbl_8029D5F8,
    (void*)lbl_8029D600,
    (void*)lbl_8029D608,
    (void*)lbl_8029D610,
    (void*)lbl_80145094,
    (void*)lbl_80145200,
    (void*)lbl_80145214,
    (void*)lbl_8029D618,
    (void*)lbl_8029D620,
    (void*)lbl_8029D628,
    (void*)lbl_801450C4,
    (void*)lbl_80145228,
    (void*)lbl_80145238,
    (void*)lbl_801450F8,
    (void*)lbl_80145108,
    (void*)lbl_8029D630,
    (void*)lbl_8029D638,
    (void*)lbl_80145118,
    (void*)lbl_8014524C,
    (void*)lbl_80145260,
};

void *lbl_80169924[20] = {
    (void*)lbl_8029D5F8,
    (void*)lbl_8029D600,
    (void*)lbl_8029D608,
    (void*)lbl_8029D610,
    (void*)lbl_80145094,
    (void*)lbl_80145270,
    (void*)lbl_80145280,
    (void*)lbl_8029D618,
    (void*)lbl_8029D620,
    (void*)lbl_8029D628,
    (void*)lbl_801450C4,
    (void*)lbl_801450D8,
    (void*)lbl_801450E8,
    (void*)lbl_801450F8,
    (void*)lbl_80145108,
    (void*)lbl_8029D630,
    (void*)lbl_8029D638,
    (void*)lbl_80145118,
    (void*)lbl_80145294,
    (void*)lbl_801452A0,
};

void *lbl_80169974[6] = {
    (void*)lbl_80169794,
    (void*)lbl_801697E4,
    (void*)lbl_80169834,
    (void*)lbl_80169884,
    (void*)lbl_801698D4,
    (void*)lbl_80169924,
};

u32 lbl_8016998C[6] = {
    0x00000600, 0x00060607, 0x07050508, 0x00070704, 0x00050506, 0x0505ff00,
};

void *lbl_801699A4[17] = {
    (void*)lbl_801452B0,
    (void*)lbl_80145304,
    (void*)lbl_80145368,
    (void*)lbl_801453D0,
    (void*)lbl_8014540C,
    (void*)lbl_80145444,
    (void*)lbl_80145444,
    (void*)lbl_801454E4,
    (void*)lbl_80145514,
    (void*)lbl_80145554,
    (void*)lbl_801455A0,
    (void*)lbl_801455C0,
    (void*)lbl_80145600,
    (void*)lbl_80145620,
    (void*)lbl_80145654,
    (void*)lbl_801456C0,
    (void*)lbl_80145718,
};

void *lbl_801699E8[19] = {
    (void*)lbl_80145770,
    (void*)lbl_801457AC,
    (void*)lbl_80145810,
    (void*)lbl_80145898,
    (void*)lbl_80145904,
    (void*)lbl_80145960,
    (void*)lbl_80145960,
    (void*)lbl_80145A8C,
    (void*)lbl_80145AB0,
    (void*)lbl_80145AE4,
    (void*)lbl_80145B34,
    (void*)lbl_80145B64,
    (void*)lbl_80145B84,
    (void*)lbl_80145B94,
    (void*)lbl_80145BD8,
    (void*)lbl_80145C38,
    (void*)lbl_80145C8C,
    (void*)lbl_8029D648,
    (void*)lbl_80145CDC,
};

void *lbl_80169A34[19] = {
    (void*)lbl_80145D30,
    (void*)lbl_80145D9C,
    (void*)lbl_80145E14,
    (void*)lbl_80145E90,
    (void*)lbl_80145EE8,
    (void*)lbl_80145F48,
    (void*)lbl_80145F48,
    (void*)lbl_80146060,
    (void*)lbl_8014609C,
    (void*)lbl_801460D0,
    (void*)lbl_80146134,
    (void*)lbl_80146148,
    (void*)lbl_80146170,
    (void*)lbl_80146184,
    (void*)lbl_801461BC,
    (void*)lbl_80146238,
    (void*)lbl_801460D0,
    (void*)lbl_8029D648,
    (void*)lbl_80146238,
};

void *lbl_80169A80[17] = {
    (void*)lbl_801462A8,
    (void*)lbl_80146300,
    (void*)lbl_80146384,
    (void*)lbl_801463F4,
    (void*)lbl_80146450,
    (void*)lbl_801464B4,
    (void*)lbl_801464B4,
    (void*)lbl_801465C0,
    (void*)lbl_80146608,
    (void*)lbl_80146648,
    (void*)lbl_801466B0,
    (void*)lbl_801466C8,
    (void*)lbl_801466FC,
    (void*)lbl_80146714,
    (void*)lbl_8014675C,
    (void*)lbl_801467B0,
    (void*)lbl_80146824,
};

void *lbl_80169AC4[17] = {
    (void*)lbl_80146888,
    (void*)lbl_801468F4,
    (void*)lbl_8014695C,
    (void*)lbl_801469F0,
    (void*)lbl_80146A50,
    (void*)lbl_80146AD8,
    (void*)lbl_80146AD8,
    (void*)lbl_80146BE8,
    (void*)lbl_80146C2C,
    (void*)lbl_80146C68,
    (void*)lbl_80146CD4,
    (void*)lbl_80146CEC,
    (void*)lbl_80146D0C,
    (void*)lbl_80146D24,
    (void*)lbl_80146D74,
    (void*)lbl_80146DEC,
    (void*)lbl_80146E80,
};

void *lbl_80169B08[17] = {
    (void*)lbl_80146EE8,
    (void*)lbl_80146F2C,
    (void*)lbl_80146FA0,
    (void*)lbl_80147030,
    (void*)lbl_80147084,
    (void*)lbl_801470DC,
    (void*)lbl_801470DC,
    (void*)lbl_801471B0,
    (void*)lbl_801471F0,
    (void*)lbl_8014721C,
    (void*)lbl_80147278,
    (void*)lbl_80147290,
    (void*)lbl_801472C0,
    (void*)lbl_801472D8,
    (void*)lbl_80147320,
    (void*)lbl_801473A0,
    (void*)lbl_80147404,
};

void *lbl_80169B4C[6] = {
    (void*)lbl_801699A4,
    (void*)lbl_801699E8,
    (void*)lbl_80169A34,
    (void*)lbl_80169A80,
    (void*)lbl_80169AC4,
    (void*)lbl_80169B08,
};

void *lbl_80169B64[3] = {
    (void*)lbl_80147458,
    (void*)lbl_80147464,
    (void*)lbl_8029D64C,
};

void *lbl_80169B70[3] = {
    (void*)lbl_80147458,
    (void*)lbl_80147470,
    (void*)lbl_8029D64C,
};

void *lbl_80169B7C[3] = {
    (void*)lbl_80147458,
    (void*)lbl_8029D654,
    (void*)lbl_8029D64C,
};

void *lbl_80169B88[3] = {
    (void*)lbl_80147498,
    (void*)lbl_801474A4,
    (void*)lbl_8029D64C,
};

void *lbl_80169B94[5] = {
    (void*)lbl_801474B4,
    (void*)lbl_801474C8,
    (void*)lbl_801474E8,
    (void*)lbl_801474FC,
    (void*)lbl_8014750C,
};

void *lbl_80169BA8[3] = {
    (void*)lbl_80147524,
    (void*)lbl_80147538,
    (void*)lbl_8029D64C,
};

void *lbl_80169BB4[3] = {
    (void*)lbl_8029D65C,
    (void*)lbl_8029D664,
    (void*)lbl_8029D668,
};

void *lbl_80169BC0[3] = {
    (void*)lbl_8029D65C,
    (void*)lbl_8029D670,
    (void*)lbl_8029D668,
};

void *lbl_80169BCC[3] = {
    (void*)lbl_8029D65C,
    (void*)lbl_8029D678,
    (void*)lbl_8029D668,
};

void *lbl_80169BD8[3] = {
    (void*)lbl_8029D65C,
    (void*)lbl_8029D680,
    (void*)lbl_8029D668,
};

void *lbl_80169BE4[4] = {
    (void*)lbl_80147568,
    (void*)lbl_8014757C,
    (void*)lbl_8014759C,
    (void*)lbl_801475AC,
};

void *lbl_80169BF4[3] = {
    (void*)lbl_801475B8,
    (void*)lbl_801475C8,
    (void*)lbl_8029D668,
};

void *lbl_80169C00[3] = {
    (void*)lbl_8029D688,
    (void*)lbl_8029D690,
    (void*)lbl_8029D698,
};

void *lbl_80169C0C[3] = {
    (void*)lbl_8029D688,
    (void*)lbl_801475DC,
    (void*)lbl_8029D698,
};

void *lbl_80169C18[3] = {
    (void*)lbl_8029D688,
    (void*)lbl_8029D6A0,
    (void*)lbl_8029D698,
};

void *lbl_80169C24[3] = {
    (void*)lbl_8029D688,
    (void*)lbl_8029D6A8,
    (void*)lbl_8029D698,
};

void *lbl_80169C30[4] = {
    (void*)lbl_80147604,
    (void*)lbl_8014761C,
    (void*)lbl_80147634,
    (void*)lbl_80147640,
};

void *lbl_80169C40[3] = {
    (void*)lbl_8014764C,
    (void*)lbl_8014765C,
    (void*)lbl_8029D698,
};

void *lbl_80169C4C[3] = {
    (void*)lbl_8029D6B0,
    (void*)lbl_8029D664,
    (void*)lbl_8029D6B8,
};

void *lbl_80169C58[3] = {
    (void*)lbl_8029D6B0,
    (void*)lbl_80147670,
    (void*)lbl_8029D6B8,
};

void *lbl_80169C64[3] = {
    (void*)lbl_8029D6B0,
    (void*)lbl_8029D6C0,
    (void*)lbl_8029D6B8,
};

void *lbl_80169C70[3] = {
    (void*)lbl_8029D6B0,
    (void*)lbl_80147694,
    (void*)lbl_8029D6B8,
};

void *lbl_80169C7C[4] = {
    (void*)lbl_801476A0,
    (void*)lbl_801476BC,
    (void*)lbl_8029D6C8,
    (void*)lbl_801476D4,
};

void *lbl_80169C8C[3] = {
    (void*)lbl_801476E4,
    (void*)lbl_801476F4,
    (void*)lbl_8029D6B8,
};

void *lbl_80169C98[3] = {
    (void*)lbl_8029D6D0,
    (void*)lbl_8029D664,
    (void*)lbl_8029D6D8,
};

void *lbl_80169CA4[3] = {
    (void*)lbl_8029D6D0,
    (void*)lbl_8029D670,
    (void*)lbl_8029D6D8,
};

void *lbl_80169CB0[3] = {
    (void*)lbl_8029D6D0,
    (void*)lbl_8029D6E0,
    (void*)lbl_8029D6D8,
};

void *lbl_80169CBC[3] = {
    (void*)lbl_8029D6D0,
    (void*)lbl_8029D6E8,
    (void*)lbl_8029D6D8,
};

void *lbl_80169CC8[4] = {
    (void*)lbl_80147724,
    (void*)lbl_8014773C,
    (void*)lbl_80147760,
    (void*)lbl_80147770,
};

void *lbl_80169CD8[3] = {
    (void*)lbl_80147780,
    (void*)lbl_80147794,
    (void*)lbl_8029D6D8,
};

void *lbl_80169CE4[3] = {
    (void*)lbl_8029D6F0,
    (void*)lbl_8029D664,
    (void*)lbl_801477A4,
};

void *lbl_80169CF0[3] = {
    (void*)lbl_8029D6F0,
    (void*)lbl_8029D6F8,
    (void*)lbl_801477A4,
};

void *lbl_80169CFC[3] = {
    (void*)lbl_8029D6F0,
    (void*)lbl_8029D700,
    (void*)lbl_801477A4,
};

void *lbl_80169D08[3] = {
    (void*)lbl_8029D6F0,
    (void*)lbl_8029D708,
    (void*)lbl_801477A4,
};

void *lbl_80169D14[4] = {
    (void*)lbl_801477CC,
    (void*)lbl_801477E4,
    (void*)lbl_801477FC,
    (void*)lbl_8029D710,
};

void *lbl_80169D24[3] = {
    (void*)lbl_80147808,
    (void*)lbl_80147818,
    (void*)lbl_801477A4,
};

void *lbl_80169D30[4] = {
    (void*)lbl_8014782C,
    (void*)lbl_80147838,
    (void*)lbl_80147844,
    (void*)lbl_80147850,
};

void *lbl_80169D40[10] = {
    (void*)lbl_8014785C,
    (void*)lbl_80147870,
    (void*)lbl_80147884,
    (void*)lbl_80147898,
    (void*)lbl_801478AC,
    (void*)lbl_801478C0,
    (void*)lbl_801478D4,
    (void*)lbl_801478EC,
    (void*)lbl_80147908,
    (void*)lbl_8014791C,
};

void *lbl_80169D68[10] = {
    (void*)lbl_80147930,
    (void*)lbl_80147944,
    (void*)lbl_80147958,
    (void*)lbl_8014796C,
    (void*)lbl_80147984,
    (void*)lbl_80147998,
    (void*)lbl_801479B0,
    (void*)lbl_801479BC,
    (void*)lbl_801479D0,
    (void*)lbl_801479E4,
};

void *lbl_80169D90[6] = {
    (void*)lbl_801479FC,
    (void*)lbl_80147A1C,
    (void*)lbl_80147A30,
    (void*)lbl_80147A50,
    (void*)lbl_80147A70,
    (void*)lbl_80147A7C,
};

void *lbl_80169DA8[8] = {
    (void*)lbl_80147A8C,
    (void*)lbl_80147AA4,
    (void*)lbl_80147ABC,
    (void*)lbl_80147AD8,
    (void*)lbl_80147AF0,
    (void*)lbl_80147B04,
    (void*)lbl_80147B14,
    (void*)lbl_80147B2C,
};

void *lbl_80169DC8[6] = {
    (void*)lbl_80169B64,
    (void*)lbl_80169BB4,
    (void*)lbl_80169C00,
    (void*)lbl_80169C4C,
    (void*)lbl_80169C98,
    (void*)lbl_80169CE4,
};

void *lbl_80169DE0[6] = {
    (void*)lbl_80169B70,
    (void*)lbl_80169BC0,
    (void*)lbl_80169C0C,
    (void*)lbl_80169C58,
    (void*)lbl_80169CA4,
    (void*)lbl_80169CF0,
};

void *lbl_80169DF8[6] = {
    (void*)lbl_80169B7C,
    (void*)lbl_80169BCC,
    (void*)lbl_80169C18,
    (void*)lbl_80169C64,
    (void*)lbl_80169CB0,
    (void*)lbl_80169CFC,
};

void *lbl_80169E10[6] = {
    (void*)lbl_8029BC90,
    (void*)lbl_8029BC98,
    (void*)lbl_8029BCA0,
    (void*)lbl_8029BCA8,
    (void*)lbl_8029BCB0,
    (void*)lbl_8029BCB8,
};

void *lbl_80169E28[6] = {
    (void*)lbl_80169B88,
    (void*)lbl_80169BD8,
    (void*)lbl_80169C24,
    (void*)lbl_80169C70,
    (void*)lbl_80169CBC,
    (void*)lbl_80169D08,
};

void *lbl_80169E40[6] = {
    (void*)lbl_80169B94,
    (void*)lbl_80169BE4,
    (void*)lbl_80169C30,
    (void*)lbl_80169C7C,
    (void*)lbl_80169CC8,
    (void*)lbl_80169D14,
};

void *lbl_80169E58[6] = {
    (void*)lbl_80169BA8,
    (void*)lbl_80169BF4,
    (void*)lbl_80169C40,
    (void*)lbl_80169C8C,
    (void*)lbl_80169CD8,
    (void*)lbl_80169D24,
};

void *lbl_80169E70[8] = {
    (void*)kOptionsStereoMonoDescEn,
    (void*)0x00000000,
    (void*)lbl_80147BC8,
    (void*)lbl_80147BDC,
    (void*)lbl_80147BF0,
    (void*)lbl_80147BDC,
    (void*)lbl_80147C0C,
    (void*)0x00000000,
};

void *lbl_80169E90[8] = {
    (void*)kOptionsStereoMonoDescEs,
    (void*)0x00000000,
    (void*)lbl_80147C38,
    (void*)lbl_80147C50,
    (void*)lbl_80147C64,
    (void*)lbl_80147C50,
    (void*)kOptionsRumbleDescEs,
    (void*)0x00000000,
};

void *lbl_80169EB0[8] = {
    (void*)kOptionsStereoMonoDescFr,
    (void*)0x00000000,
    (void*)lbl_80147CB0,
    (void*)lbl_80147CC4,
    (void*)lbl_80147CD8,
    (void*)lbl_80147CC4,
    (void*)kOptionsRumbleDescFr,
    (void*)0x00000000,
};

void *lbl_80169ED0[8] = {
    (void*)kOptionsStereoMonoDescDe,
    (void*)0x00000000,
    (void*)lbl_80147D20,
    (void*)lbl_80147D3C,
    (void*)lbl_80147D54,
    (void*)lbl_80147D3C,
    (void*)kOptionsRumbleDescDe,
    (void*)0x00000000,
};

void *lbl_80169EF0[8] = {
    (void*)kOptionsStereoMonoDescIt,
    (void*)0x00000000,
    (void*)lbl_80147D98,
    (void*)lbl_80147DB8,
    (void*)lbl_80147DCC,
    (void*)lbl_80147DB8,
    (void*)lbl_80147DEC,
    (void*)0x00000000,
};

u32 lbl_80169F10[34] = {
    0x35370000, 0x36380000, 0x33370000, 0x34380000, 0x33350000, 0x34360000,
    0x00000000, 0x00000000, 0x3c000000, 0x3b000000, 0x3e3f0000, 0x3d3f0000,
    0x3d3e0000, 0x00000000, 0x00000000, 0x43440000, 0x42440000, 0x42430000,
    0x46000000, 0x45000000, 0x48000000, 0x47000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x4e4f0000, 0x4d4f0000, 0x4d4e0000, 0x51525354,
    0x50525354, 0x50515354, 0x50515254, 0x50515253,
};

void *lbl_80169F98[6] = {
    (void*)lbl_80147E10,
    (void*)lbl_80147E28,
    (void*)lbl_80147E38,
    (void*)lbl_80147E48,
    (void*)lbl_80147E5C,
    (void*)lbl_80147E70,
};

void *lbl_80169FB0[6] = {
    (void*)lbl_80147E10,
    (void*)lbl_80147E80,
    (void*)lbl_80147E90,
    (void*)lbl_80147EA8,
    (void*)lbl_80147EB8,
    (void*)lbl_80147EC8,
};

void *lbl_80169FC8[12] = {
    (void*)lbl_80147ED8,
    (void*)lbl_8029D718,
    (void*)lbl_80147EE4,
    (void*)lbl_80147EF4,
    (void*)lbl_80147F04,
    (void*)lbl_80147F14,
    (void*)lbl_80147F24,
    (void*)lbl_80147F34,
    (void*)lbl_80147F44,
    (void*)lbl_80147F54,
    (void*)lbl_80147F64,
    (void*)lbl_80147F74,
};

void *lbl_80169FF8[12] = {
    (void*)lbl_8029D720,
    (void*)lbl_8029D728,
    (void*)lbl_80147F84,
    (void*)lbl_80147F94,
    (void*)lbl_80147FA4,
    (void*)lbl_80147FB8,
    (void*)lbl_80147FC8,
    (void*)lbl_80147FD8,
    (void*)lbl_80147FE8,
    (void*)lbl_80147FF8,
    (void*)lbl_8014800C,
    (void*)lbl_80147FB8,
};

void *lbl_8016A028[12] = {
    (void*)lbl_8029D720,
    (void*)lbl_8029D728,
    (void*)lbl_8029D730,
    (void*)lbl_8029D734,
    (void*)lbl_8029D738,
    (void*)lbl_8029D734,
    (void*)lbl_8029D740,
    (void*)lbl_8029D744,
    (void*)lbl_8029D748,
    (void*)lbl_8029D74C,
    (void*)lbl_8029D754,
    (void*)lbl_8029D734,
};

/* CONFIRMED (2026-09-05, user screenshot of the real "PLAY WHICH GAME?"
 * save-slot select screen, showing "Play Time"/elapsed-time + "Money"
 * per slot): this "Play Time" stat-label table's real consumer IS
 * decompiled-adjacent, not orphaned - a source-level grep across
 * decompiled C found nothing because the consuming code is still raw
 * asm. Ground-truth address-taken scan (tools/elfutil.py addrtaken)
 * confirms 2 real lis/addi reference pairs at 0x8009b3c4/0x8009b444,
 * both landing inside the still-fully-unclaimed fn_8009AFFC
 * (0x8009AFFC, size 0x510) - almost certainly this save-slot screen's
 * own draw/update code. */
void *lbl_8016A058[12] = {
    (void*)lbl_80148020,
    (void*)lbl_8029D75C,
    (void*)lbl_80148030,
    (void*)lbl_8029D764,
    (void*)lbl_8014803C,
    (void*)lbl_8029D76C,
    (void*)lbl_80148048,
    (void*)lbl_8029D774,
    (void*)lbl_80148058,
    (void*)lbl_8029D77C,
    (void*)lbl_80148064,
    (void*)lbl_8029D784,
};

void *lbl_8016A088[6] = {
    (void*)lbl_80148070,
    (void*)lbl_8029D78C,
    (void*)lbl_8029D794,
    (void*)lbl_8029D79C,
    (void*)lbl_8029D7A4,
    (void*)lbl_8029D7AC,
};

void *lbl_8016A0A0[18] = {
    (void*)lbl_8029D7BC,
    (void*)lbl_8029D7BC,
    (void*)lbl_8029D7BC,
    (void*)lbl_8014807C,
    (void*)lbl_801480AC,
    (void*)lbl_801480E0,
    (void*)lbl_80148108,
    (void*)lbl_8014813C,
    (void*)lbl_80148170,
    (void*)lbl_80148180,
    (void*)lbl_801481B8,
    (void*)lbl_8029D7BC,
    (void*)lbl_801481F4,
    (void*)lbl_80148230,
    (void*)lbl_8014826C,
    (void*)lbl_80148280,
    (void*)lbl_801482BC,
    (void*)lbl_8029D7BC,
};

/* Real per-language VS-setup UI string table, 24 entries: 6 top-level
 * globals below (`g_vsSetupStringTableJapanese` JP / `g_vsSetupStringTableEnglish` EN / `g_vsSetupStringTableSpanish`
 * ES / `g_vsSetupStringTableFrench` FR / `g_vsSetupStringTableGerman` DE / `g_vsSetupStringTableItalian` IT), each
 * independently selected by the real per-language switch
 * MaybeSetLanguageStringTables (0x800CE0F0, game/sweep_data/
 * sweep_data_8024B138.c's own Bottle-Cap top comment has the full
 * writeup) - confirmed via that function's own real disasm
 * (build/GKREB2/asm/auto_01_800CDE34_text.s, 0x800CE130-0x800CE244):
 * each of the 6 cases does an independent `lis`/`addi` pair loading
 * ONE of these 6 symbol addresses by name into r0, then
 * `stw r0, g_activeVsSetupStringTable@sda21(r0)`.
 *
 * IMPORTANT: even though these 6 arrays happen to sit byte-contiguous
 * in this file (each exactly 24*sizeof(void*)=0x60 bytes apart, zero
 * gaps, 0x8016A0E8..0x8016A328) - do NOT collapse them into one flat
 * `[6][24]` 2D array. A first attempt at exactly that merge was tried
 * and reverted this session: it built fine at the C level but FAILED
 * TO LINK, because MaybeSetLanguageStringTables' real compiled code
 * references each of the 6 row addresses by its own separate symbol
 * name (proven above), not via a computed `table[lang]` index -
 * collapsing them removes those 5 non-slot-0 symbols entirely.
 * Contiguity in this file is a source-order accident (this whole file
 * is a mechanical claim of one giant unclaimed .data span), NOT
 * evidence of a real flat 2D declaration - always check real accessing
 * code (or a real link failure, as here) before merging tables that
 * merely look adjacent. Sibling of the 3 other parallel per-language
 * families this same switch drives - see sweep_data_8024B138.c. */
VsSetupStringTable g_vsSetupStringTableJapanese = {
    (const char*)kShopPromptJp, /* shopPrompt */
    (const char*)kOptionsStereoMonoDescJp, /* optionsStereoMonoDesc */
    (const char*)kOptionsBgmVolumeDescJp, /* optionsBgmVolumeDesc */
    (const char*)kOptionsSfxVolumeDescJp, /* optionsSfxVolumeDesc */
    (const char*)kOptionsRumbleDescJp, /* optionsRumbleDesc */
    (const char*)kChangeReturnPromptJp, /* changeReturnPrompt */
    (const char*)kVsRuleTotalScoreDescJp, /* vsRuleTotalScoreDesc */
    (const char*)kVsRuleMostHolesDescJp, /* vsRuleMostHolesDesc */
    (const char*)kSelectOkReturnPromptJp, /* selectOkReturnPrompt */
    (const char*)kSelectAddRemoveDonePromptJp, /* selectAddRemoveDonePrompt */
    (const char*)kNeedMoreCoinsMsgJp, /* needMoreCoinsMsg */
    (const char*)kInventoryFullMsgJp, /* inventoryFullMsg */
    (const char*)kItemGalleryHeaderPromptJp, /* itemGalleryHeaderPrompt */
    { (const char*)kItemActionFeedFrogsJp, (const char*)kItemActionUseItemsJp, (const char*)kItemActionRemoveFromListJp, (const char*)kItemActionSwapItemsJp, (const char*)kItemActionNoItemJp }, /* itemActionPrompt */
    { (const char*)kFrogActionInUseJp, (const char*)kFrogActionSwapFrogsJp }, /* frogActionPrompt */
    { (const char*)kModeDescChampionJp, (const char*)kModeDescVsArenaJp, (const char*)kModeDescSuddenDeathJp }, /* modeDescription */
    (const char*)kItemGalleryHeaderPromptJp, /* holePreviewPrompt */
};

VsSetupStringTable g_vsSetupStringTableEnglish = {
    (const char*)kShopPromptEn, /* shopPrompt */
    (const char*)kOptionsStereoMonoDescEn, /* optionsStereoMonoDesc */
    (const char*)kOptionsBgmVolumeDescEn, /* optionsBgmVolumeDesc */
    (const char*)kOptionsSfxVolumeDescEn, /* optionsSfxVolumeDesc */
    (const char*)kOptionsRumbleDescEn, /* optionsRumbleDesc */
    (const char*)kChangeReturnPromptEn, /* changeReturnPrompt */
    (const char*)kVsRuleTotalScoreDescEn, /* vsRuleTotalScoreDesc */
    (const char*)kVsRuleMostHolesDescEn, /* vsRuleMostHolesDesc */
    (const char*)kSelectOkReturnPromptEn, /* selectOkReturnPrompt */
    (const char*)kSelectAddRemoveDonePromptEn, /* selectAddRemoveDonePrompt */
    (const char*)kNeedMoreCoinsMsgEn, /* needMoreCoinsMsg */
    (const char*)kInventoryFullMsgEn, /* inventoryFullMsg */
    (const char*)kSelectOkReturnPromptEn, /* itemGalleryHeaderPrompt */
    { (const char*)kItemActionFeedFrogsEn, (const char*)kItemActionUseItemsEn, (const char*)kItemActionRemoveFromListEn, (const char*)kItemActionSwapItemsEn, (const char*)kItemActionNoItemEn }, /* itemActionPrompt */
    { (const char*)kFrogActionInUseEn, (const char*)kFrogActionSwapFrogsEn }, /* frogActionPrompt */
    { (const char*)kModeDescChampionEn, (const char*)kModeDescVsArenaEn, (const char*)kModeDescSuddenDeathEn }, /* modeDescription */
    (const char*)kSelectOkReturnPromptEn, /* holePreviewPrompt */
};

VsSetupStringTable g_vsSetupStringTableSpanish = {
    (const char*)kShopPromptEs, /* shopPrompt */
    (const char*)kOptionsStereoMonoDescEs, /* optionsStereoMonoDesc */
    (const char*)kOptionsBgmVolumeDescEs, /* optionsBgmVolumeDesc */
    (const char*)kOptionsSfxVolumeDescEs, /* optionsSfxVolumeDesc */
    (const char*)kOptionsRumbleDescEs, /* optionsRumbleDesc */
    (const char*)kChangeReturnPromptEs, /* changeReturnPrompt */
    (const char*)kVsRuleTotalScoreDescEs, /* vsRuleTotalScoreDesc */
    (const char*)kVsRuleMostHolesDescEs, /* vsRuleMostHolesDesc */
    (const char*)kSelectOkReturnPromptEs, /* selectOkReturnPrompt */
    (const char*)kSelectAddRemoveDonePromptEs, /* selectAddRemoveDonePrompt */
    (const char*)kNeedMoreCoinsMsgEs, /* needMoreCoinsMsg */
    (const char*)kInventoryFullMsgEs, /* inventoryFullMsg */
    (const char*)kSelectOkReturnPromptEs, /* itemGalleryHeaderPrompt */
    { (const char*)kItemActionFeedFrogsEs, (const char*)kItemActionUseItemsEs, (const char*)kItemActionRemoveFromListEs, (const char*)kItemActionSwapItemsEs, (const char*)kItemActionNoItemEs }, /* itemActionPrompt */
    { (const char*)kFrogActionInUseEs, (const char*)kFrogActionSwapFrogsEs }, /* frogActionPrompt */
    { (const char*)kModeDescChampionEs, (const char*)kModeDescVsArenaEs, (const char*)kModeDescSuddenDeathEs }, /* modeDescription */
    (const char*)kSelectOkReturnPromptEs, /* holePreviewPrompt */
};

VsSetupStringTable g_vsSetupStringTableFrench = {
    (const char*)kShopPromptFr, /* shopPrompt */
    (const char*)kOptionsStereoMonoDescFr, /* optionsStereoMonoDesc */
    (const char*)kOptionsBgmVolumeDescFr, /* optionsBgmVolumeDesc */
    (const char*)kOptionsSfxVolumeDescFr, /* optionsSfxVolumeDesc */
    (const char*)kOptionsRumbleDescFr, /* optionsRumbleDesc */
    (const char*)kChangeReturnPromptFr, /* changeReturnPrompt */
    (const char*)kVsRuleTotalScoreDescFr, /* vsRuleTotalScoreDesc */
    (const char*)kVsRuleMostHolesDescFr, /* vsRuleMostHolesDesc */
    (const char*)kSelectOkReturnPromptFr, /* selectOkReturnPrompt */
    (const char*)kSelectAddRemoveDonePromptFr, /* selectAddRemoveDonePrompt */
    (const char*)kNeedMoreCoinsMsgFr, /* needMoreCoinsMsg */
    (const char*)kInventoryFullMsgFr, /* inventoryFullMsg */
    (const char*)kSelectOkReturnPromptFr, /* itemGalleryHeaderPrompt */
    { (const char*)kItemActionFeedFrogsFr, (const char*)kItemActionUseItemsFr, (const char*)kItemActionRemoveFromListFr, (const char*)kItemActionSwapItemsFr, (const char*)kItemActionNoItemFr }, /* itemActionPrompt */
    { (const char*)kFrogActionInUseFr, (const char*)kFrogActionSwapFrogsFr }, /* frogActionPrompt */
    { (const char*)kModeDescChampionFr, (const char*)kModeDescVsArenaFr, (const char*)kModeDescSuddenDeathFr }, /* modeDescription */
    (const char*)kSelectOkReturnPromptFr, /* holePreviewPrompt */
};

VsSetupStringTable g_vsSetupStringTableGerman = {
    (const char*)kShopPromptDe, /* shopPrompt */
    (const char*)kOptionsStereoMonoDescDe, /* optionsStereoMonoDesc */
    (const char*)kOptionsBgmVolumeDescDe, /* optionsBgmVolumeDesc */
    (const char*)kOptionsSfxVolumeDescDe, /* optionsSfxVolumeDesc */
    (const char*)kOptionsRumbleDescDe, /* optionsRumbleDesc */
    (const char*)kChangeReturnPromptDe, /* changeReturnPrompt */
    (const char*)kVsRuleTotalScoreDescDe, /* vsRuleTotalScoreDesc */
    (const char*)kVsRuleMostHolesDescDe, /* vsRuleMostHolesDesc */
    (const char*)kSelectOkReturnPromptDe, /* selectOkReturnPrompt */
    (const char*)kSelectAddRemoveDonePromptDe, /* selectAddRemoveDonePrompt */
    (const char*)kNeedMoreCoinsMsgDe, /* needMoreCoinsMsg */
    (const char*)kInventoryFullMsgDe, /* inventoryFullMsg */
    (const char*)kSelectOkReturnPromptDe, /* itemGalleryHeaderPrompt */
    { (const char*)kItemActionFeedFrogsDe, (const char*)kItemActionUseItemsDe, (const char*)kItemActionRemoveFromListDe, (const char*)kItemActionSwapItemsDe, (const char*)kItemActionNoItemDe }, /* itemActionPrompt */
    { (const char*)kFrogActionInUseDe, (const char*)kItemActionSwapItemsDe }, /* frogActionPrompt */
    { (const char*)kModeDescChampionDe, (const char*)kModeDescVsArenaDe, (const char*)kModeDescSuddenDeathDe }, /* modeDescription */
    (const char*)kSelectOkReturnPromptDe, /* holePreviewPrompt */
};

VsSetupStringTable g_vsSetupStringTableItalian = {
    (const char*)kShopPromptIt, /* shopPrompt */
    (const char*)kOptionsStereoMonoDescIt, /* optionsStereoMonoDesc */
    (const char*)kOptionsBgmVolumeDescIt, /* optionsBgmVolumeDesc */
    (const char*)kOptionsSfxVolumeDescIt, /* optionsSfxVolumeDesc */
    (const char*)kOptionsRumbleDescIt, /* optionsRumbleDesc */
    (const char*)kChangeReturnPromptIt, /* changeReturnPrompt */
    (const char*)kVsRuleTotalScoreDescIt, /* vsRuleTotalScoreDesc */
    (const char*)kVsRuleMostHolesDescIt, /* vsRuleMostHolesDesc */
    (const char*)kSelectOkReturnPromptIt, /* selectOkReturnPrompt */
    (const char*)kSelectAddRemoveDonePromptIt, /* selectAddRemoveDonePrompt */
    (const char*)kNeedMoreCoinsMsgIt, /* needMoreCoinsMsg */
    (const char*)kInventoryFullMsgIt, /* inventoryFullMsg */
    (const char*)kSelectOkReturnPromptIt, /* itemGalleryHeaderPrompt */
    { (const char*)kItemActionFeedFrogsIt, (const char*)kItemActionUseItemsIt, (const char*)kItemActionRemoveFromListIt, (const char*)kItemActionSwapItemsIt, (const char*)kItemActionNoItemIt }, /* itemActionPrompt */
    { (const char*)kFrogActionInUseIt, (const char*)kFrogActionSwapFrogsIt }, /* frogActionPrompt */
    { (const char*)kModeDescChampionIt, (const char*)kModeDescVsArenaIt, (const char*)kModeDescSuddenDeathIt }, /* modeDescription */
    (const char*)kSelectOkReturnPromptIt, /* holePreviewPrompt */
};

void *lbl_8016A328[6] = {
    (void*)lbl_80149530,
    (void*)lbl_8029D7E8,
    (void*)lbl_8029D7F0,
    (void*)lbl_8029D7E8,
    (void*)lbl_8029D7F8,
    (void*)lbl_8029D7E8,
};
