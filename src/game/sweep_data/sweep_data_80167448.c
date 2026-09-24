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

#include <dolphin/types.h>
#include "game/SongBank.h"
#include "game/sweep_data/fn_8002F8D8.h"
#include "game/sweep_data/fn_8003E518.h"
#include "game/sweep_data/fn_80041CD4.h"
#include "game/sweep_data/fn_80043EB4.h"
#include "game/sweep_data/fn_80044B74.h"
#include "game/sweep_data/fn_80044F3C.h"
#include "game/sweep_data/fn_80047750.h"
#include "game/sweep_data/fn_8004869C.h"
#include "game/sweep_data/fn_8004DB6C.h"
#include "game/OpDispatchLevelDataField.h"
#include "game/OpStartChampionOrStrokePlayPreset.h"
#include "game/fn_800478EC.h"
#include "game/fn_8003E43C.h"
#include "game/LanguageStringTables.h"
#include "game/MusicTrackTable.h"

#pragma force_active on

extern void fn_80035650(void);
extern void InitCtxSubtypeAndAllocExtraData(void);
extern void fn_800451CC(void);
extern void MaybeUpdateCourseSelectSelection(void);
extern void MaybeUpdateCourseSelectPlanetTilt(void);
extern void MaybeUpdateCourseSelectTransitionOut(void);
extern void MaybeUpdateCourseSelectHintCategoryBrowser(void);
extern void MaybeUpdateCourseSelectHintSubmenu(void);
extern void MaybeUpdateCourseSelectHintMenu(void);
extern void MaybeUpdateCourseSelectIdle(void);
extern void fn_8004ADBC(void);
extern void DispatchChampionBallMarker(void);
extern u8 lbl_801436D0[];
extern u8 lbl_801436DC[];
extern u8 lbl_801436E8[];
extern u8 lbl_801436F8[];
extern u8 lbl_80143704[];
extern u8 lbl_80143710[];
extern u8 lbl_8014371C[];
extern u8 lbl_80143728[];
extern u8 lbl_80143734[];
extern u8 lbl_80143740[];
extern u8 lbl_8014374C[];
extern u8 lbl_80143758[];
extern u8 lbl_80143764[];
extern u8 lbl_80143770[];
extern u8 lbl_8014377C[];
extern u8 lbl_80143788[];
extern u8 lbl_80143794[];
extern u8 lbl_801437A0[];
extern u8 lbl_801437AC[];
extern u8 lbl_801437B8[];
extern u8 lbl_801437C4[];
extern u8 lbl_801437D0[];
extern u8 lbl_801437E0[];
extern u8 lbl_801437EC[];
extern u8 lbl_801437F8[];
extern u8 lbl_80143804[];
extern u8 lbl_80143810[];
extern u8 lbl_8014381C[];
extern u8 lbl_80143828[];
extern u8 lbl_80143834[];
extern u8 lbl_80143844[];
extern u8 lbl_80143854[];
extern u8 lbl_80143864[];
extern u8 lbl_80143870[];
extern u8 lbl_80143880[];
extern u8 lbl_80143890[];
extern u8 lbl_801438A0[];
extern u8 lbl_801438B0[];
extern u8 lbl_801438BC[];
extern u8 lbl_801438CC[];
extern u8 lbl_801438DC[];
extern u8 lbl_8014395C[];
extern u8 lbl_8014396C[];
extern u8 lbl_8014397C[];
extern u8 lbl_8014398C[];
extern u8 lbl_8014399C[];
extern u8 lbl_801439AC[];
extern u8 lbl_801439BC[];
extern u8 lbl_801439CC[];
extern u8 lbl_801439DC[];
extern u8 lbl_801439EC[];
extern u8 lbl_801439FC[];
extern u8 lbl_80143A0C[];
extern u8 lbl_80143A18[];
extern u8 lbl_80143A24[];
extern u8 lbl_80143A30[];
extern u8 lbl_80143A3C[];
extern u8 lbl_80143A48[];
extern u8 lbl_80143A54[];
extern u8 lbl_80143A60[];
extern u8 lbl_80143A6C[];
extern u8 lbl_80143A78[];
extern u8 lbl_80143A84[];
extern u8 lbl_80143A90[];
extern u8 lbl_80143A9C[];
extern u8 lbl_80143AA8[];
extern u8 lbl_80143AB4[];
extern u8 lbl_80143AC0[];
extern u8 lbl_80143ACC[];
extern u8 lbl_80143AD8[];
extern u8 lbl_80143AE4[];
extern u8 lbl_80143AF0[];
extern u8 lbl_80143AFC[];
extern u8 lbl_80143B08[];
extern u8 lbl_80143B14[];
extern u8 lbl_80143B20[];
extern u8 lbl_80143B2C[];
extern u8 lbl_80143B38[];
extern u8 lbl_80143B44[];
extern u8 lbl_80143B50[];
extern u8 lbl_80143B5C[];
extern u8 lbl_80143B68[];
extern u8 lbl_80143B74[];
extern u8 lbl_80143B80[];
extern u8 lbl_80143B8C[];
extern u8 lbl_80143B98[];
extern u8 lbl_80143BA4[];
extern u8 lbl_80143BB0[];
extern u8 lbl_80143BBC[];
extern u8 lbl_80143BC8[];
extern u8 lbl_80143BD4[];
extern u8 lbl_80143BE0[];
extern u8 lbl_80143BEC[];
extern u8 lbl_80143BF8[];
extern u8 lbl_80143C04[];
extern u8 lbl_80143C10[];
extern u8 lbl_80143C1C[];
extern u8 lbl_80143C28[];
extern u8 lbl_80143C34[];
extern u8 lbl_80143C40[];
extern u8 lbl_80143C4C[];
extern u8 lbl_80143C58[];
extern u8 lbl_80143C64[];
extern u8 lbl_80143C70[];
extern u8 lbl_80143C7C[];
extern u8 lbl_80143C88[];
extern u8 lbl_80143C94[];
extern u8 lbl_80143CA0[];
extern u8 lbl_80143CAC[];
extern u8 lbl_80143CB8[];
extern u8 lbl_80143CC4[];
extern u8 lbl_80143CD0[];
extern u8 lbl_80143CDC[];
extern u8 lbl_80143CE8[];
extern u8 lbl_80143CF4[];
extern u8 lbl_80143D00[];
extern u8 lbl_80143D0C[];
extern u8 lbl_80143D18[];
extern u8 lbl_80143D24[];
extern u8 lbl_80143D30[];
extern u8 lbl_80143D3C[];
extern u8 lbl_80143D48[];
extern u8 lbl_80143D54[];
extern u8 lbl_80143D60[];
extern u8 lbl_80143D6C[];
extern u8 lbl_80143D78[];
extern u8 lbl_80143D84[];
extern u8 lbl_80143D94[];
extern u8 lbl_80143DA0[];
extern u8 lbl_80143DB0[];
extern u8 lbl_80143DBC[];
extern u8 lbl_80143DC8[];
extern u8 lbl_80143DD4[];
extern u8 lbl_80143DE4[];
extern u8 lbl_80143DF0[];
extern u8 lbl_80143DFC[];
extern u8 lbl_80143E0C[];
extern u8 lbl_80143E50[];
extern u8 lbl_80143E5C[];
extern u8 lbl_80143E68[];
extern u8 lbl_80143E74[];
extern u8 lbl_80143E80[];
extern u8 lbl_80143E8C[];
extern u8 lbl_80143E98[];
extern u8 lbl_80143EA4[];
extern u8 lbl_80143EB0[];
extern u8 lbl_80143EBC[];
extern u8 lbl_80143EC8[];
extern u8 lbl_80143ED4[];
extern u8 lbl_80143EE0[];
extern u8 lbl_80143EEC[];
extern u8 lbl_80143EF8[];
extern u8 lbl_80143F0C[];
extern u8 lbl_80143F20[];
extern u8 lbl_80143F34[];
extern u8 lbl_80143F48[];
extern u8 lbl_80143F54[];
extern u8 lbl_80143F60[];
extern u8 lbl_80143F6C[];
extern u8 lbl_80143F78[];
extern u8 lbl_80143F84[];
extern u8 lbl_80143F90[];
extern u8 lbl_80143F9C[];
extern u8 lbl_80143FA8[];
extern u8 lbl_80143FB4[];
extern u8 lbl_80143FC0[];
extern u8 lbl_80143FCC[];
extern u8 lbl_80143FD8[];
extern u8 lbl_80143FE4[];
extern u8 lbl_80143FF0[];
extern u8 lbl_80143FFC[];
extern u8 lbl_80144008[];
extern u8 lbl_80144014[];
extern u8 lbl_80144020[];
extern u8 lbl_8014402C[];
extern u8 lbl_80144038[];
extern u8 lbl_80144044[];
extern u8 lbl_80144050[];
extern u8 lbl_8014405C[];
extern u8 lbl_80144068[];
extern u8 lbl_80144074[];
extern u8 lbl_80144080[];
extern u8 lbl_80144094[];
extern u8 lbl_801440A8[];
extern u8 lbl_801440BC[];
extern u8 lbl_801440D0[];
extern u8 lbl_801440E4[];
extern u8 lbl_801440F4[];
extern u8 lbl_80144104[];
extern u8 lbl_80144114[];
extern u8 lbl_80144124[];
extern u8 lbl_80144134[];
extern u8 lbl_80144144[];
extern u8 lbl_80144150[];
extern u8 lbl_8014415C[];
extern u8 lbl_80144168[];
extern u8 lbl_80144178[];
extern u8 lbl_80144188[];
extern u8 lbl_80144198[];
extern u8 lbl_801441A8[];
extern u8 lbl_801441B8[];
extern u8 lbl_801441C8[];
extern u8 lbl_801441D8[];
extern u8 lbl_801441E8[];
extern u8 lbl_801441F8[];
extern u8 lbl_80144208[];
extern u8 lbl_80144218[];
extern u8 lbl_80144228[];
extern u8 lbl_80144238[];
extern u8 lbl_80144248[];
extern u8 lbl_80144258[];
extern u8 lbl_80144268[];
extern u8 lbl_80144278[];
extern u8 lbl_80144288[];
extern u8 lbl_80144298[];
extern u8 lbl_801442A8[];
extern u8 lbl_801442B8[];
extern u8 lbl_801442C8[];
extern u8 lbl_801442D8[];
extern u8 lbl_801442E8[];
extern u8 lbl_801442F8[];
extern u8 lbl_80144308[];
extern u8 lbl_80144318[];
extern u8 lbl_80144328[];
extern u8 lbl_80144338[];
extern u8 lbl_80144348[];
extern u8 lbl_80144358[];
extern u8 lbl_80144368[];
extern u8 lbl_80144378[];
extern u8 lbl_80144388[];
extern u8 lbl_80144398[];
extern u8 lbl_801443A8[];
extern u8 lbl_801443B8[];
extern u8 lbl_801443C8[];
extern u8 lbl_801443D8[];
extern u8 lbl_801443E8[];
extern u8 lbl_801443F8[];
extern u8 lbl_80144408[];
extern u8 lbl_80144418[];
extern u8 lbl_80144428[];
extern u8 lbl_8014443C[];
extern u8 lbl_80144450[];
extern u8 lbl_8014445C[];
extern u8 lbl_80144468[];
extern u8 lbl_80144474[];
extern u8 lbl_80144480[];
extern u8 lbl_8014448C[];
extern u8 lbl_80144498[];
extern u8 lbl_801444A4[];
extern u8 lbl_801444B0[];
extern u8 lbl_801444BC[];
extern u8 lbl_801444C8[];
extern u8 lbl_801444D4[];
extern u8 lbl_801444E0[];
extern u8 lbl_801444EC[];
extern u8 lbl_801444F8[];
extern u8 lbl_80144504[];
extern u8 lbl_80144510[];
extern u8 lbl_8014451C[];
extern u8 lbl_80144528[];
extern u8 lbl_80144534[];
extern u8 lbl_80144540[];
extern u8 lbl_8014454C[];
extern u8 lbl_80144558[];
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
extern u8 lbl_8029CF78[];
extern u8 lbl_8029CF80[];
extern u8 lbl_8029CF88[];
extern u8 lbl_8029CF90[];

void *g_stateAssetTable[52] = {
    (void*)lbl_8029CC20,
    (void*)lbl_801436D0,
    (void*)lbl_801436DC,
    (void*)lbl_801436E8,
    (void*)0x00000000,
    (void*)lbl_801436F8,
    (void*)lbl_80143704,
    (void*)lbl_8029CC28,
    (void*)lbl_80143710,
    (void*)lbl_8014371C,
    (void*)lbl_80143728,
    (void*)lbl_80143734,
    (void*)lbl_80143740,
    (void*)lbl_8014374C,
    (void*)lbl_80143758,
    (void*)lbl_80143764,
    (void*)lbl_80143770,
    (void*)lbl_8014377C,
    (void*)lbl_80143788,
    (void*)lbl_80143794,
    (void*)lbl_8029CC30,
    (void*)lbl_8029CC38,
    (void*)lbl_8029CC40,
    (void*)lbl_8029CC48,
    (void*)lbl_801437A0,
    (void*)lbl_801437AC,
    (void*)lbl_801437B8,
    (void*)lbl_801437C4,
    (void*)0x00000000,
    (void*)lbl_801437D0,
    (void*)0x00000000,
    (void*)0x00000000,
    (void*)lbl_801437E0,
    (void*)lbl_801437EC,
    (void*)lbl_801437F8,
    (void*)lbl_80143804,
    (void*)lbl_80143810,
    (void*)0x00000000,
    (void*)lbl_8014381C,
    (void*)lbl_80143828,
    (void*)lbl_80143834,
    (void*)lbl_80143844,
    (void*)lbl_80143854,
    (void*)lbl_80143864,
    (void*)lbl_80143870,
    (void*)lbl_80143880,
    (void*)lbl_80143890,
    (void*)lbl_801438A0,
    (void*)lbl_801438B0,
    (void*)lbl_801438BC,
    (void*)lbl_801438CC,
    (void*)lbl_801438DC,
};

void *lbl_80167518[7] = {
    (void*)lbl_8014395C,
    (void*)lbl_8014396C,
    (void*)lbl_8014397C,
    (void*)lbl_8014398C,
    (void*)lbl_8014399C,
    (void*)0x00000000,
    (void*)lbl_801439AC,
};

void *lbl_80167534[5] = {
    (void*)lbl_801439BC,
    (void*)lbl_801439CC,
    (void*)lbl_801439DC,
    (void*)lbl_801439EC,
    (void*)lbl_801439FC,
};

void *lbl_80167548[18] = {
    (void*)lbl_80143A0C,
    (void*)lbl_8029CC50,
    (void*)0x3e800000,
    (void*)lbl_80143A18,
    (void*)lbl_8029CC58,
    (void*)0x3e6147ae,
    (void*)lbl_80143A24,
    (void*)lbl_8029CC60,
    (void*)0x3eb33333,
    (void*)lbl_80143A30,
    (void*)lbl_8029CC68,
    (void*)0x3eb33333,
    (void*)lbl_80143A3C,
    (void*)lbl_8029CC70,
    (void*)0x3eb33333,
    (void*)lbl_80143A48,
    (void*)lbl_8029CC78,
    (void*)0x3e6147ae,
};

void *lbl_80167590[46] = {
    (void*)lbl_80143A54,
    (void*)lbl_8029CC80,
    (void*)lbl_80143A60,
    (void*)lbl_8029CC88,
    (void*)lbl_80143A6C,
    (void*)lbl_8029CC90,
    (void*)lbl_80143A78,
    (void*)lbl_8029CC98,
    (void*)lbl_80143A84,
    (void*)lbl_8029CCA0,
    (void*)lbl_80143A90,
    (void*)lbl_8029CCA8,
    (void*)lbl_80143A9C,
    (void*)lbl_8029CCB0,
    (void*)lbl_80143AA8,
    (void*)lbl_8029CCB8,
    (void*)lbl_80143AB4,
    (void*)lbl_8029CCC0,
    (void*)lbl_80143AC0,
    (void*)lbl_8029CCC8,
    (void*)lbl_80143ACC,
    (void*)lbl_8029CCD0,
    (void*)lbl_80143AD8,
    (void*)lbl_8029CCD8,
    (void*)lbl_80143AE4,
    (void*)lbl_8029CCE0,
    (void*)lbl_80143AF0,
    (void*)lbl_8029CCE8,
    (void*)lbl_80143AFC,
    (void*)lbl_8029CCF0,
    (void*)lbl_80143B08,
    (void*)lbl_8029CCF8,
    (void*)lbl_80143B14,
    (void*)lbl_8029CD00,
    (void*)lbl_80143B20,
    (void*)lbl_8029CD08,
    (void*)lbl_80143B2C,
    (void*)lbl_8029CD10,
    (void*)lbl_80143B38,
    (void*)lbl_8029CD18,
    (void*)lbl_80143B44,
    (void*)lbl_8029CD20,
    (void*)lbl_80143B50,
    (void*)lbl_8029CD28,
    (void*)lbl_80143B5C,
    (void*)lbl_8029CD30,
};

void *lbl_80167648[46] = {
    (void*)lbl_80143B68,
    (void*)lbl_8029CD38,
    (void*)lbl_80143B74,
    (void*)lbl_8029CD40,
    (void*)lbl_80143B80,
    (void*)lbl_8029CD48,
    (void*)lbl_80143B8C,
    (void*)lbl_8029CD50,
    (void*)lbl_80143B98,
    (void*)lbl_8029CD58,
    (void*)lbl_80143BA4,
    (void*)lbl_8029CD60,
    (void*)lbl_80143BB0,
    (void*)lbl_8029CD68,
    (void*)lbl_80143BBC,
    (void*)lbl_8029CD70,
    (void*)lbl_80143BC8,
    (void*)lbl_8029CD78,
    (void*)lbl_80143BD4,
    (void*)lbl_8029CD80,
    (void*)lbl_80143BE0,
    (void*)lbl_8029CD88,
    (void*)lbl_80143BEC,
    (void*)lbl_8029CD90,
    (void*)lbl_80143BF8,
    (void*)lbl_8029CD98,
    (void*)lbl_80143C04,
    (void*)lbl_8029CDA0,
    (void*)lbl_80143C10,
    (void*)lbl_8029CDA8,
    (void*)lbl_80143C1C,
    (void*)lbl_8029CDB0,
    (void*)lbl_80143C28,
    (void*)lbl_8029CDB8,
    (void*)lbl_80143C34,
    (void*)lbl_8029CDC0,
    (void*)lbl_80143C40,
    (void*)lbl_8029CDC8,
    (void*)lbl_80143C4C,
    (void*)lbl_8029CDD0,
    (void*)lbl_80143C58,
    (void*)lbl_8029CDD8,
    (void*)lbl_80143C64,
    (void*)lbl_8029CDE0,
    (void*)lbl_80143C70,
    (void*)lbl_8029CDE8,
};

void *lbl_80167700[30] = {
    (void*)lbl_80143C7C,
    (void*)lbl_8029CDF0,
    (void*)lbl_80143C88,
    (void*)lbl_8029CDF8,
    (void*)lbl_80143C94,
    (void*)lbl_8029CE00,
    (void*)lbl_80143CA0,
    (void*)lbl_8029CE08,
    (void*)lbl_80143CAC,
    (void*)lbl_8029CE10,
    (void*)lbl_80143CB8,
    (void*)lbl_8029CE18,
    (void*)lbl_80143CC4,
    (void*)lbl_8029CE20,
    (void*)lbl_80143CD0,
    (void*)lbl_8029CE28,
    (void*)lbl_80143CDC,
    (void*)lbl_8029CE30,
    (void*)lbl_80143CE8,
    (void*)lbl_8029CE38,
    (void*)lbl_80143CF4,
    (void*)lbl_8029CE40,
    (void*)lbl_80143D00,
    (void*)lbl_8029CE48,
    (void*)lbl_80143D0C,
    (void*)lbl_8029CE50,
    (void*)lbl_80143D18,
    (void*)lbl_8029CE58,
    (void*)lbl_80143D24,
    (void*)lbl_8029CE60,
};

void *lbl_80167778[32] = {
    (void*)lbl_80143D30,
    (void*)lbl_8029CE68,
    (void*)lbl_80143D3C,
    (void*)lbl_8029CE70,
    (void*)lbl_80143D48,
    (void*)lbl_8029CE78,
    (void*)lbl_80143D54,
    (void*)lbl_8029CE80,
    (void*)lbl_80143D60,
    (void*)lbl_8029CE88,
    (void*)lbl_80143D6C,
    (void*)lbl_8029CE90,
    (void*)lbl_80143D60,
    (void*)lbl_8029CE88,
    (void*)lbl_80143D78,
    (void*)lbl_8029CE98,
    (void*)lbl_80143D84,
    (void*)lbl_80143D94,
    (void*)lbl_80143DA0,
    (void*)lbl_80143DB0,
    (void*)lbl_80143DBC,
    (void*)lbl_8029CEA0,
    (void*)lbl_80143DC8,
    (void*)lbl_8029CEA8,
    (void*)lbl_80143DD4,
    (void*)lbl_80143DE4,
    (void*)lbl_80143D3C,
    (void*)lbl_8029CE70,
    (void*)lbl_80143DF0,
    (void*)lbl_8029CEB0,
    (void*)lbl_80143DFC,
    (void*)lbl_80143E0C,
};

void *lbl_801677F8[48] = {
    (void*)0x00000017,
    (void*)lbl_8029CEB8,
    (void*)0x00000016,
    (void*)lbl_8029CEC0,
    (void*)0x00000015,
    (void*)lbl_8029CEC8,
    (void*)0x00000012,
    (void*)lbl_8029CED0,
    (void*)0x00000013,
    (void*)lbl_8029CED8,
    (void*)0x00000011,
    (void*)lbl_8029CEE0,
    (void*)0x00000010,
    (void*)lbl_8029CEE8,
    (void*)0x00000003,
    (void*)lbl_8029CEF0,
    (void*)0x0000000f,
    (void*)lbl_8029CEF8,
    (void*)0x0000000e,
    (void*)lbl_8029CF00,
    (void*)0x0000000d,
    (void*)lbl_8029CF08,
    (void*)0x0000000c,
    (void*)lbl_8029CF10,
    (void*)0x0000000b,
    (void*)lbl_8029CF18,
    (void*)0x0000000a,
    (void*)lbl_8029CF20,
    (void*)0x00000009,
    (void*)lbl_8029CF28,
    (void*)0x00000008,
    (void*)lbl_8029CF30,
    (void*)0x00000007,
    (void*)lbl_8029CF38,
    (void*)0x00000006,
    (void*)lbl_8029CF40,
    (void*)0x00000005,
    (void*)lbl_8029CF48,
    (void*)0x00000004,
    (void*)lbl_8029CF50,
    (void*)0x00000014,
    (void*)lbl_8029CF58,
    (void*)0x00000002,
    (void*)lbl_8029CF60,
    (void*)0x00000001,
    (void*)lbl_8029CF68,
    (void*)0x00000000,
    (void*)lbl_8029CF70,
};

/* Real SongBankSourceEntry[0x10] (see include/game/SongBank.h /
 * game/LoadSongBank.c: `extern SongBankSourceEntry lbl_801678B8[0x10]`,
 * read as `lbl_801678B8[i].w0`/`.w1`). Retyped here from a generic u32[32]
 * to the real 8-byte-stride struct once the existing extern was found. */
SongBankSourceEntry lbl_801678B8[16] = {
    {0x14, 0x0}, {0x14, 0x1}, {0x14, 0x2}, {0x14, 0x3}, {0x14, 0x4}, {0x14, 0x5},
    {0x14, 0x6}, {0x14, 0x7}, {0x14, 0x8}, {0x14, 0x9}, {0x14, 0xa}, {0x14, 0xb},
    {0x14, 0xc}, {0x14, 0xd}, {0x14, 0xe}, {0x14, 0xf},
};

/* The 76-track music table - see game/MusicTrackTable.h. */
MusicTrackEntry lbl_80167938[76] = {
    { 3, lbl_80143E50 },
    { 3, lbl_80143E5C },
    { 3, lbl_80143E68 },
    { 3, lbl_80143E74 },
    { 3, lbl_80143E80 },
    { 3, lbl_80143E8C },
    { 3, lbl_80143E98 },
    { 3, lbl_80143EA4 },
    { 3, lbl_80143EB0 },
    { 3, lbl_80143EBC },
    { 3, lbl_80143EC8 },
    { 3, lbl_80143ED4 },
    { 3, lbl_80143EE0 },
    { 3, lbl_80143EEC },
    { 0, lbl_80143EF8 },
    { 0, lbl_80143F0C },
    { 0, lbl_80143F20 },
    { 0, lbl_80143F34 },
    { 0, lbl_8029CF78 },
    { 0, lbl_8029CF80 },
    { 0, lbl_8029CF88 },
    { 0, lbl_8029CF90 },
    { 0, lbl_80143F48 },
    { 0, lbl_80143F54 },
    { 0, lbl_80143F60 },
    { 0, lbl_80143F6C },
    { 0, lbl_80143F78 },
    { 0, lbl_80143F84 },
    { 0, lbl_80143F90 },
    { 0, lbl_80143F9C },
    { 0, lbl_80143FA8 },
    { 0, lbl_80143FB4 },
    { 0, lbl_80143FC0 },
    { 0, lbl_80143FCC },
    { 0, lbl_80143FD8 },
    { 0, lbl_80143FE4 },
    { 0, lbl_80143FF0 },
    { 0, lbl_80143FFC },
    { 0, lbl_80144008 },
    { 0, lbl_80144014 },
    { 0, lbl_80144020 },
    { 0, lbl_8014402C },
    { 0, lbl_80144038 },
    { 0, lbl_80144044 },
    { 0, lbl_80144050 },
    { 0, lbl_8014405C },
    { 0, lbl_80144068 },
    { 0, lbl_80144074 },
    { 0, lbl_80144080 },
    { 0, lbl_80144094 },
    { 0, lbl_801440A8 },
    { 0, lbl_801440BC },
    { 0, lbl_801440D0 },
    { 0, lbl_801440E4 },
    { 0, lbl_801440F4 },
    { 0, lbl_80144104 },
    { 0, lbl_80144114 },
    { 0, lbl_80144124 },
    { 0, lbl_80144134 },
    { 0, lbl_80144144 },
    { 0, lbl_80144150 },
    { 0, lbl_8014415C },
    { 0, lbl_80144168 },
    { 0, lbl_80144178 },
    { 0, lbl_80144188 },
    { 0, lbl_80144198 },
    { 0, lbl_801441A8 },
    { 0, lbl_801441B8 },
    { 0, lbl_801441C8 },
    { 0, lbl_801441D8 },
    { 0, lbl_801441E8 },
    { 0, lbl_801441F8 },
    { 0, lbl_80144208 },
    { 0, lbl_80144218 },
    { 0, lbl_80144228 },
    { 0, lbl_80144238 },
};

void *lbl_80167B98[32] = {
    (void*)lbl_80144248,
    (void*)lbl_80144258,
    (void*)lbl_80144268,
    (void*)lbl_80144278,
    (void*)lbl_80144288,
    (void*)lbl_80144298,
    (void*)lbl_801442A8,
    (void*)lbl_801442B8,
    (void*)lbl_801442C8,
    (void*)lbl_801442D8,
    (void*)lbl_801442E8,
    (void*)lbl_801442F8,
    (void*)lbl_80144308,
    (void*)lbl_80144318,
    (void*)lbl_80144328,
    (void*)lbl_80144338,
    (void*)lbl_80144348,
    (void*)lbl_80144358,
    (void*)lbl_80144368,
    (void*)lbl_80144378,
    (void*)lbl_80144388,
    (void*)lbl_80144398,
    (void*)lbl_801443A8,
    (void*)lbl_801443B8,
    (void*)lbl_801443C8,
    (void*)lbl_801443D8,
    (void*)lbl_801443E8,
    (void*)lbl_801443F8,
    (void*)lbl_80144408,
    (void*)lbl_80144418,
    (void*)lbl_80144428,
    (void*)lbl_8014443C,
};

void *lbl_80167C18[24] = {
    (void*)lbl_80144450,
    (void*)lbl_8014445C,
    (void*)lbl_80144468,
    (void*)lbl_80144474,
    (void*)lbl_80144480,
    (void*)lbl_8014448C,
    (void*)lbl_80144498,
    (void*)lbl_801444A4,
    (void*)lbl_801444B0,
    (void*)lbl_801444BC,
    (void*)lbl_801444C8,
    (void*)lbl_801444D4,
    (void*)lbl_801444E0,
    (void*)lbl_801444EC,
    (void*)lbl_801444F8,
    (void*)lbl_80144504,
    (void*)lbl_80144510,
    (void*)lbl_8014451C,
    (void*)lbl_80144528,
    (void*)lbl_80144534,
    (void*)lbl_80144540,
    (void*)lbl_8014454C,
    (void*)lbl_80144558,
    (void*)0x00000000,
};

/* Real u16[12] (see game/ActorEventHandlerCluster_80029A40.c: `extern u16
 * lbl_80167C78[12]`, OR'd against g_padStatus->held). Each entry is a
 * single-bit pad-button mask - retyped here from a generic u32[6] once
 * the existing extern was found. */
u16 lbl_80167C78[12] = {
    0x8000, 0x2000, 0x4000, 0x1000, 0x0200, 0x0008, 0x0004, 0x0020, 0x0040, 0x0010, 0x0080, 0x0800,
};

void *jumptable_80167C90[33] = {
    (void*)((u8*)OpDispatchLevelDataField + 0xd8),
    (void*)((u8*)OpDispatchLevelDataField + 0xb4),
    (void*)((u8*)OpDispatchLevelDataField + 0x238),
    (void*)((u8*)OpDispatchLevelDataField + 0x1b8),
    (void*)((u8*)OpDispatchLevelDataField + 0x78),
    (void*)((u8*)OpDispatchLevelDataField + 0x1fc),
    (void*)((u8*)OpDispatchLevelDataField + 0x1b8),
    (void*)((u8*)OpDispatchLevelDataField + 0x94),
    (void*)((u8*)OpDispatchLevelDataField + 0x208),
    (void*)((u8*)OpDispatchLevelDataField + 0x244),
    (void*)((u8*)OpDispatchLevelDataField + 0x27c),
    (void*)((u8*)OpDispatchLevelDataField + 0x2b8),
    (void*)((u8*)OpDispatchLevelDataField + 0x2d4),
    (void*)((u8*)OpDispatchLevelDataField + 0x30c),
    (void*)((u8*)OpDispatchLevelDataField + 0x344),
    (void*)((u8*)OpDispatchLevelDataField + 0x360),
    (void*)((u8*)OpDispatchLevelDataField + 0x398),
    (void*)((u8*)OpDispatchLevelDataField + 0x3d0),
    (void*)((u8*)OpDispatchLevelDataField + 0x3ec),
    (void*)((u8*)OpDispatchLevelDataField + 0x40c),
    (void*)((u8*)OpDispatchLevelDataField + 0x41c),
    (void*)((u8*)OpDispatchLevelDataField + 0x42c),
    (void*)((u8*)OpDispatchLevelDataField + 0x470),
    (void*)((u8*)OpDispatchLevelDataField + 0x488),
    (void*)((u8*)OpDispatchLevelDataField + 0x52c),
    (void*)((u8*)OpDispatchLevelDataField + 0x538),
    (void*)((u8*)OpDispatchLevelDataField + 0x550),
    (void*)((u8*)OpDispatchLevelDataField + 0x55c),
    (void*)((u8*)OpDispatchLevelDataField + 0x594),
    (void*)((u8*)OpDispatchLevelDataField + 0x5cc),
    (void*)((u8*)OpDispatchLevelDataField + 0x5e8),
    (void*)((u8*)OpDispatchLevelDataField + 0x5f4),
    (void*)((u8*)OpDispatchLevelDataField + 0x608),
};

u32 gap_05_80167D14_data[1] = {
    0x00000000,
};

