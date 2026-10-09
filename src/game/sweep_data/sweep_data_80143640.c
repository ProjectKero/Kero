/* Storage for .rodata 0x80143640-0x80144580: strings and small constants
 * whose owning units are not identified yet, in retail's order. The
 * alignment gaps between them are written out as zero-filled <name>Pad
 * arrays. NonMatching: the definitions are not const, so they compile into
 * .data. */

#include <dolphin/types.h>
#include "musyx/musyx.h"
#include <dolphin/mtx.h>
#include "game/FadeColors.h"
#include "game/ChampionLevel.h"
#include "game/GashaponStateRodata.h"
#include "game/VsSetupStateRodata.h"

#pragma force_active on


char kRibbitKingSaveMagic2[11] = /* a 3rd copy of the same "RibbitKing" literal-pool string as
                                   * game/sweep_data/sweep_data_80143640.c's own kRibbitKingSaveMagic
                                   * (0x8014C8D8) and kStrRibbitKing2 (0x8014C88C) - see game/
                                   * UpdateCardBootLoad.c's own real usage. */
    "RibbitKing\000";

char kRibbitKingSaveMagic2Pad[5] = 
    "\000\000\000\000\000";

Color4f kFadeColorBlackOpaque = {0.0f, 0.0f, 0.0f, 1.0f};

Color4f kFadeColorBlackTransparent = {0.0f, 0.0f, 0.0f, 0.0f};

char kStrCapapult[9] = 
    "capapult\000";

char kStrCapapultPad[7] = 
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

char kStrShopDbPad[2] = 
    "\000\000";

char kStrGashpongDb[14] = 
    "gashpong%s.db\000";

char kStrGashpongDbPad[2] = 
    "\000\000";

char kStrVssetDb[9] = 
    "vsset.db\000";

char kStrVssetDbPad[3] = 
    "\000\000\000";

char kStrBocapDb[11] = 
    "bocap%s.db\000";

char kStrBocapDbPad[1] = 
    "\000";

char kStrGreen1Db[10] = 
    "green1.db\000";

char kStrGreen1DbPad[2] = 
    "\000\000";

char kStrGreen2Db[10] = 
    "green2.db\000";

char kStrGreen2DbPad[2] = 
    "\000\000";

char kStrGreen3Db[10] = 
    "green3.db\000";

char kStrGreen3DbPad[2] = 
    "\000\000";

char kStrGreen4Db[10] = 
    "green4.db\000";

char kStrGreen4DbPad[2] = 
    "\000\000";

char kStrFire1Db[9] = 
    "fire1.db\000";

char kStrFire1DbPad[3] = 
    "\000\000\000";

char kStrFire2Db[9] = 
    "fire2.db\000";

char kStrFire2DbPad[3] = 
    "\000\000\000";

char kStrFire3Db[9] = 
    "fire3.db\000";

char kStrFire3DbPad[3] = 
    "\000\000\000";

char kStrFire4Db[9] = 
    "fire4.db\000";

char kStrFire4DbPad[3] = 
    "\000\000\000";

char kStrCity1Db[9] = 
    "city1.db\000";

char kStrCity1DbPad[3] = 
    "\000\000\000";

char kStrCity5Db[9] = 
    "city5.db\000";

char kStrCity5DbPad[3] = 
    "\000\000\000";

char kStrCity3Db[9] = 
    "city3.db\000";

char kStrCity3DbPad[3] = 
    "\000\000\000";

char kStrCity4Db[9] = 
    "city4.db\000";

char kStrCity4DbPad[3] = 
    "\000\000\000";

char kStrSpace1Db[10] = 
    "space1.db\000";

char kStrSpace1DbPad[2] = 
    "\000\000";

char kStrSpace2Db[10] = 
    "space2.db\000";

char kStrSpace2DbPad[2] = 
    "\000\000";

char kStrSpace3Db[10] = 
    "space3.db\000";

char kStrSpace3DbPad[2] = 
    "\000\000";

char kStrSpace4Db[10] = 
    "space4.db\000";

char kStrSpace4DbPad[2] = 
    "\000\000";

char kStrTutorialDb[14] = 
    "tutorial%s.db\000";

char kStrTutorialDbPad[2] = 
    "\000\000";

char kStrAwardDb[9] = 
    "award.db\000";

char kStrAwardDbPad[3] = 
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

char kStrEndingDbPad[2] = 
    "\000\000";

char kStrEnding2Db[11] = 
    "ending2.db\000";

char kStrEnding2DbPad[1] = 
    "\000";

char kStrRkGreenDb[14] = 
    "rk_green%s.db\000";

char kStrRkGreenDbPad[2] = 
    "\000\000";

char kStrRkFireDb[13] = 
    "rk_fire%s.db\000";

char kStrRkFireDbPad[3] = 
    "\000\000\000";

char kStrRkCityDb[13] = 
    "rk_city%s.db\000";

char kStrRkCityDbPad[3] = 
    "\000\000\000";

char kStrRkIceDb[12] = 
    "rk_ice%s.db\000";

char kStrRkSpaceDb[14] = 
    "rk_space%s.db\000";

char kStrRkSpaceDbPad[2] = 
    "\000\000";

char kStrRmGreenDb[14] = 
    "rm_green%s.db\000";

char kStrRmGreenDbPad[2] = 
    "\000\000";

char kStrRmFireDb[13] = 
    "rm_fire%s.db\000";

char kStrRmFireDbPad[3] = 
    "\000\000\000";

char kStrRmCityDb[13] = 
    "rm_city%s.db\000";

char kStrRmCityDbPad[3] = 
    "\000\000\000";

char kStrRmIceDb[12] = 
    "rm_ice%s.db\000";

char kStrRmSpaceDb[14] = 
    "rm_space%s.db\000";

char kStrRmSpaceDbPad[2] = 
    "\000\000";

char kStrModeselDb[13] = 
    "modesel%s.db\000";

char kStrModeselDbPad[3] = 
    "\000\000\000";

char kStrVsset2Db[12] = 
    "vsset2%s.db\000";

char kStrCommtexCat[14] = 
    "commtex%s.cat\000";

char kStrCommtexCatPad[2] = 
    "\000\000";

char kStrGametexCat[14] = 
    "gametex%s.cat\000";

char kStrGametexCatPad[2] = 
    "\000\000";

char kStrTitleCat[12] = 
    "title%s.cat\000";

char kStrModeselCat[12] = 
    "modesel.cat\000";

char kStrMapselCat[13] = 
    "mapsel%s.cat\000";

char kStrMapselCatPad[3] = 
    "\000\000\000";

char kStrAwardtexCat[15] = 
    "awardtex%s.cat\000";

char kStrAwardtexCatPad[1] = 
    "\000";

char kStrLoadtexCat[14] = 
    "loadtex%s.cat\000";

char kStrLoadtexCatPad[2] = 
    "\000\000";

char kStrSavetexCat[12] = 
    "savetex.cat\000";

char kStrGIntroCat[14] = 
    "g_intro%s.cat\000";

char kStrGIntroCatPad[2] = 
    "\000\000";

char kStrFIntroCat[14] = 
    "f_intro%s.cat\000";

char kStrFIntroCatPad[2] = 
    "\000\000";

char kStrCIntroCat[14] = 
    "c_intro%s.cat\000";

char kStrCIntroCatPad[2] = 
    "\000\000";

char kStrIIntroCat[14] = 
    "i_intro%s.cat\000";

char kStrIIntroCatPad[2] = 
    "\000\000";

char kStrSIntroCat[14] = 
    "s_intro%s.cat\000";

char kStrSIntroCatPad[2] = 
    "\000\000";

char kStrNIntroCat[14] = 
    "n_intro%s.cat\000";

char kStrNIntroCatPad[2] = 
    "\000\000";

char kStrGCintroCat[15] = 
    "g_cintro%s.cat\000";

char kStrGCintroCatPad[1] = 
    "\000";

char kStrFCintroCat[15] = 
    "f_cintro%s.cat\000";

char kStrFCintroCatPad[1] = 
    "\000";

char kStrCCintroCat[15] = 
    "c_cintro%s.cat\000";

char kStrCCintroCatPad[1] = 
    "\000";

char kStrICintroCat[15] = 
    "i_cintro%s.cat\000";

char kStrICintroCatPad[1] = 
    "\000";

char kStrSCintroCat[15] = 
    "s_cintro%s.cat\000";

char kStrSCintroCatPad[1] = 
    "\000";

char kStrSPuriMsf[11] = 
    "s_puri.msf\000";

char kStrSPuriMsfPad[1] = 
    "\000";

char kStrSBaskMsf[11] = 
    "s_bask.msf\000";

char kStrSBaskMsfPad[1] = 
    "\000";

char kStrSNulpMsf[11] = 
    "s_nulp.msf\000";

char kStrSNulpMsfPad[1] = 
    "\000";

char kStrPongMsf[9] = 
    "pong.msf\000";

char kStrPongMsfPad[3] = 
    "\000\000\000";

char kStrItemsMsf[10] = 
    "items.msf\000";

char kStrItemsMsfPad[2] = 
    "\000\000";

char kStrSBwbaMsf[11] = 
    "s_bwba.msf\000";

char kStrSBwbaMsfPad[1] = 
    "\000";

char kStrGPuriMsf[11] = 
    "g_puri.msf\000";

char kStrGPuriMsfPad[1] = 
    "\000";

char kStrGBaskMsf[11] = 
    "g_bask.msf\000";

char kStrGBaskMsfPad[1] = 
    "\000";

char kStrGNulpMsf[11] = 
    "g_nulp.msf\000";

char kStrGNulpMsfPad[1] = 
    "\000";

char kStrGPan1Msf[11] = 
    "g_pan1.msf\000";

char kStrGPan1MsfPad[1] = 
    "\000";

char kStrGPan2Msf[11] = 
    "g_pan2.msf\000";

char kStrGPan2MsfPad[1] = 
    "\000";

char kStrGHim1Msf[11] = 
    "g_him1.msf\000";

char kStrGHim1MsfPad[1] = 
    "\000";

char kStrGHim2Msf[11] = 
    "g_him2.msf\000";

char kStrGHim2MsfPad[1] = 
    "\000";

char kStrGIwa1Msf[11] = 
    "g_iwa1.msf\000";

char kStrGIwa1MsfPad[1] = 
    "\000";

char kStrGIwa2Msf[11] = 
    "g_iwa2.msf\000";

char kStrGIwa2MsfPad[1] = 
    "\000";

char kStrGTan1Msf[11] = 
    "g_tan1.msf\000";

char kStrGTan1MsfPad[1] = 
    "\000";

char kStrGTanyMsf[11] = 
    "g_tany.msf\000";

char kStrGTanyMsfPad[1] = 
    "\000";

char kStrGPen1Msf[11] = 
    "g_pen1.msf\000";

char kStrGPen1MsfPad[1] = 
    "\000";

char kStrGPen2Msf[11] = 
    "g_pen2.msf\000";

char kStrGPen2MsfPad[1] = 
    "\000";

char kStrGTam1Msf[11] = 
    "g_tam1.msf\000";

char kStrGTam1MsfPad[1] = 
    "\000";

char kStrGTam2Msf[11] = 
    "g_tam2.msf\000";

char kStrGTam2MsfPad[1] = 
    "\000";

char kStrGAdm1Msf[11] = 
    "g_adm1.msf\000";

char kStrGAdm1MsfPad[1] = 
    "\000";

char kStrGAdm2Msf[11] = 
    "g_adm2.msf\000";

char kStrGAdm2MsfPad[1] = 
    "\000";

char kStrGBossMsf[11] = 
    "g_boss.msf\000";

char kStrGBossMsfPad[1] = 
    "\000";

char kStrGKingMsf[11] = 
    "g_king.msf\000";

char kStrGKingMsfPad[1] = 
    "\000";

char kStrGBoocMsf[11] = 
    "g_booc.msf\000";

char kStrGBoocMsfPad[1] = 
    "\000";

char kStrGTanbMsf[11] = 
    "g_tanb.msf\000";

char kStrGTanbMsfPad[1] = 
    "\000";

char kStrGTanrMsf[11] = 
    "g_tanr.msf\000";

char kStrGTanrMsfPad[1] = 
    "\000";

char kStrGPochMsf[11] = 
    "g_poch.msf\000";

char kStrGPochMsfPad[1] = 
    "\000";

char kStrAPuriMsf[11] = 
    "a_puri.msf\000";

char kStrAPuriMsfPad[1] = 
    "\000";

char kStrABaskMsf[11] = 
    "a_bask.msf\000";

char kStrABaskMsfPad[1] = 
    "\000";

char kStrANulpMsf[11] = 
    "a_nulp.msf\000";

char kStrANulpMsfPad[1] = 
    "\000";

char kStrAPan1Msf[11] = 
    "a_pan1.msf\000";

char kStrAPan1MsfPad[1] = 
    "\000";

char kStrAPan2Msf[11] = 
    "a_pan2.msf\000";

char kStrAPan2MsfPad[1] = 
    "\000";

char kStrAHim1Msf[11] = 
    "a_him1.msf\000";

char kStrAHim1MsfPad[1] = 
    "\000";

char kStrAHim2Msf[11] = 
    "a_him2.msf\000";

char kStrAHim2MsfPad[1] = 
    "\000";

char kStrAIwa1Msf[11] = 
    "a_iwa1.msf\000";

char kStrAIwa1MsfPad[1] = 
    "\000";

char kStrAIwa2Msf[11] = 
    "a_iwa2.msf\000";

char kStrAIwa2MsfPad[1] = 
    "\000";

char kStrATan1Msf[11] = 
    "a_tan1.msf\000";

char kStrATan1MsfPad[1] = 
    "\000";

char kStrATanyMsf[11] = 
    "a_tany.msf\000";

char kStrATanyMsfPad[1] = 
    "\000";

char kStrAPen1Msf[11] = 
    "a_pen1.msf\000";

char kStrAPen1MsfPad[1] = 
    "\000";

char kStrAPen2Msf[11] = 
    "a_pen2.msf\000";

char kStrAPen2MsfPad[1] = 
    "\000";

char kStrATam1Msf[11] = 
    "a_tam1.msf\000";

char kStrATam1MsfPad[1] = 
    "\000";

char kStrATam2Msf[11] = 
    "a_tam2.msf\000";

char kStrATam2MsfPad[1] = 
    "\000";

char kStrAAdm1Msf[11] = 
    "a_adm1.msf\000";

char kStrAAdm1MsfPad[1] = 
    "\000";

char kStrAAdm2Msf[11] = 
    "a_adm2.msf\000";

char kStrAAdm2MsfPad[1] = 
    "\000";

char kStrABossMsf[11] = 
    "a_boss.msf\000";

char kStrABossMsfPad[1] = 
    "\000";

char kStrAKingMsf[11] = 
    "a_king.msf\000";

char kStrAKingMsfPad[1] = 
    "\000";

char kStrABoocMsf[11] = 
    "a_booc.msf\000";

char kStrABoocMsfPad[1] = 
    "\000";

char kStrATanbMsf[11] = 
    "a_tanb.msf\000";

char kStrATanbMsfPad[1] = 
    "\000";

char kStrATanrMsf[11] = 
    "a_tanr.msf\000";

char kStrATanrMsfPad[1] = 
    "\000";

char kStrAPochMsf[11] = 
    "a_poch.msf\000";

char kStrAPochMsfPad[1] = 
    "\000";

char kStrFPuriMsf[11] = 
    "f_puri.msf\000";

char kStrFPuriMsfPad[1] = 
    "\000";

char kStrFBaskMsf[11] = 
    "f_bask.msf\000";

char kStrFBaskMsfPad[1] = 
    "\000";

char kStrFRefeMsf[11] = 
    "f_refe.msf\000";

char kStrFRefeMsfPad[1] = 
    "\000";

char kStrFPandMsf[11] = 
    "f_pand.msf\000";

char kStrFPandMsfPad[1] = 
    "\000";

char kStrFHimeMsf[11] = 
    "f_hime.msf\000";

char kStrFHimeMsfPad[1] = 
    "\000";

char kStrFIwaoMsf[11] = 
    "f_iwao.msf\000";

char kStrFIwaoMsfPad[1] = 
    "\000";

char kStrFTaneMsf[11] = 
    "f_tane.msf\000";

char kStrFTaneMsfPad[1] = 
    "\000";

char kStrFPenrMsf[11] = 
    "f_penr.msf\000";

char kStrFPenrMsfPad[1] = 
    "\000";

char kStrFPochMsf[11] = 
    "f_poch.msf\000";

char kStrFPochMsfPad[1] = 
    "\000";

char kStrFAdamMsf[11] = 
    "f_adam.msf\000";

char kStrFAdamMsfPad[1] = 
    "\000";

char kStrFBossMsf[11] = 
    "f_boss.msf\000";

char kStrFBossMsfPad[1] = 
    "\000";

char kStrFSuprMsf[11] = 
    "f_supr.msf\000";

char kStrFSuprMsfPad[1] = 
    "\000";

char kStrFKusaMsf[11] = 
    "f_kusa.msf\000";

char kStrFKusaMsfPad[1] = 
    "\000";

char kStrFKingMsf[11] = 
    "f_king.msf\000";

char kStrFKingMsfPad[1] = 
    "\000";

char kStrFBoocMsf[11] = 
    "f_booc.msf\000";

char kStrFBoocMsfPad[1] = 
    "\000";

char kStrPuteraMsf[11] = 
    "putera.msf\000";

char kStrPuteraMsfPad[1] = 
    "\000";

char kStrSansyoMsf[11] = 
    "sansyo.msf\000";

char kStrSansyoMsfPad[1] = 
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

char kStrKujiraMsfPad[1] = 
    "\000";

char kStrGmAlienMsf[13] = 
    "gm_alien.msf\000";

char kStrGmAlienMsfPad[3] = 
    "\000\000\000";

char kStrGmAlien[9] = 
    "gm_alien\000";

char kStrGmAlienPad[3] = 
    "\000\000\000";

char kStrGSpiderMsf[13] = 
    "g_spider.msf\000";

char kStrGSpiderMsfPad[3] = 
    "\000\000\000";

char kStrGSpider[9] = 
    "g_spider\000";

char kStrGSpiderPad[3] = 
    "\000\000\000";

char kStrFSnakeMsf[12] = 
    "f_snake.msf\000";

char kStrISnakeMsf[12] = 
    "i_snake.msf\000";

char kStrISpiderMsf[13] = 
    "i_spider.msf\000";

char kStrISpiderMsfPad[3] = 
    "\000\000\000";

char kStrISpider[9] = 
    "i_spider\000";

char kStrISpiderPad[3] = 
    "\000\000\000";

char kStrSSnakeMsf[12] = 
    "s_snake.msf\000";

char kStrSSpiderMsf[13] = 
    "s_spider.msf\000";

char kStrSSpiderMsfPad[3] = 
    "\000\000\000";

char kStrSSpider[9] = 
    "s_spider\000";

char kStrSSpiderPad[3] = 
    "\000\000\000";

char kStrCatapultMsf[13] = 
    "catapult.msf\000";

char kStrCatapultMsfPad[3] = 
    "\000\000\000";

char kStrGashpongMsf[13] = 
    "gashpong.msf\000";

char kStrGashpongMsfPad[3] = 
    "\000\000\000";

char kStrHandMsf[9] = 
    "hand.msf\000";

char kStrHandMsfPad[3] = 
    "\000\000\000";

char kStrSongsPack[11] = 
    "songs.pack\000";

char kStrSongsPackPad[1] = 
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

char kStrButinOnly1AdpPad[3] = 
    "\000\000\000";

char kStrButinOnly2Adp[17] = 
    "butin_only_2.adp\000";

char kStrButinOnly2AdpPad[3] = 
    "\000\000\000";

char kStrJyujyuAOnlyAdp[18] = 
    "jyujyu_a_only.adp\000";

char kStrJyujyuAOnlyAdpPad[2] = 
    "\000\000";

char kStrJyujyuBOnlyAdp[18] = 
    "jyujyu_b_only.adp\000";

char kStrJyujyuBOnlyAdpPad[2] = 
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

char kStrPtb01AdpPad[1] = 
    "\000";

char kStrPtb05Adp[11] = 
    "ptb-05.adp\000";

char kStrPtb05AdpPad[1] = 
    "\000";

char kStrPtb06Adp[11] = 
    "ptb-06.adp\000";

char kStrPtb06AdpPad[1] = 
    "\000";

char kStrTalkAdp[9] = 
    "talk.adp\000";

char kStrTalkAdpPad[3] = 
    "\000\000\000";

char kStrTnb01Adp[11] = 
    "tnb-01.adp\000";

char kStrTnb01AdpPad[1] = 
    "\000";

char kStrBasuketUfo01Adp[19] = 
    "basuket-ufo-01.adp\000";

char kStrBasuketUfo01AdpPad[1] = 
    "\000";

char kStrBasuketUfo02Adp[19] = 
    "basuket-ufo-02.adp\000";

char kStrBasuketUfo02AdpPad[1] = 
    "\000";

char kStrBasuketUfo03Adp[19] = 
    "basuket-ufo-03.adp\000";

char kStrBasuketUfo03AdpPad[1] = 
    "\000";

char kStrBasuketUfo04Adp[19] = 
    "basuket-ufo-04.adp\000";

char kStrBasuketUfo04AdpPad[1] = 
    "\000";

char kStrBasuketUfo05Adp[19] = 
    "basuket-ufo-05.adp\000";

char kStrBasuketUfo05AdpPad[1] = 
    "\000";

char kStrNurupon10Adp[15] = 
    "nurupon-10.adp\000";

char kStrNurupon10AdpPad[1] = 
    "\000";

char kStrNurupon11Adp[15] = 
    "nurupon-11.adp\000";

char kStrNurupon11AdpPad[1] = 
    "\000";

char kStrNurupon12Adp[15] = 
    "nurupon-12.adp\000";

char kStrNurupon12AdpPad[1] = 
    "\000";

char kStrNurupon17Adp[15] = 
    "nurupon-17.adp\000";

char kStrNurupon17AdpPad[1] = 
    "\000";

char kStrNurupon222Adp[16] = 
    "nurupon-222.adp\000";

char kStrNurupon242Adp[16] = 
    "nurupon-242.adp\000";

char kStrDhb04Adp[11] = 
    "dhb-04.adp\000";

char kStrDhb04AdpPad[1] = 
    "\000";

char kStrGzk01Adp[11] = 
    "gzk_01.adp\000";

char kStrGzk01AdpPad[1] = 
    "\000";

char kStrPrb01Adp[11] = 
    "prb-01.adp\000";

char kStrPrb01AdpPad[1] = 
    "\000";

char kStr01paTalkAdp[14] = 
    "01pa_talk.adp\000";

char kStr01paTalkAdpPad[2] = 
    "\000\000";

char kStr02hiTalkAdp[14] = 
    "02hi_talk.adp\000";

char kStr02hiTalkAdpPad[2] = 
    "\000\000";

char kStr07ob1TalkAdp[15] = 
    "07ob1_talk.adp\000";

char kStr07ob1TalkAdpPad[1] = 
    "\000";

char kStr19BoTalkAdp[15] = 
    "19_bo_talk.adp\000";

char kStr19BoTalkAdpPad[1] = 
    "\000";

char kStrOuc0101Adp[14] = 
    "ouc_01_01.adp\000";

char kStrOuc0101AdpPad[2] = 
    "\000\000";

char kStrOuc0102Adp[14] = 
    "ouc_01_02.adp\000";

char kStrOuc0102AdpPad[2] = 
    "\000\000";

char kStrOuc0103Adp[14] = 
    "ouc_01_03.adp\000";

char kStrOuc0103AdpPad[2] = 
    "\000\000";

char kStrOuc0104Adp[14] = 
    "ouc_01_04.adp\000";

char kStrOuc0104AdpPad[2] = 
    "\000\000";

char kStrOuc0201Adp[14] = 
    "ouc_02_01.adp\000";

char kStrOuc0201AdpPad[2] = 
    "\000\000";

char kStrOuc0202Adp[14] = 
    "ouc_02_02.adp\000";

char kStrOuc0202AdpPad[2] = 
    "\000\000";

char kStrOuc0203Adp[14] = 
    "ouc_02_03.adp\000";

char kStrOuc0203AdpPad[2] = 
    "\000\000";

char kStrOuc0204Adp[14] = 
    "ouc_02_04.adp\000";

char kStrOuc0204AdpPad[2] = 
    "\000\000";

char kStrOuc0205Adp[14] = 
    "ouc_02_05.adp\000";

char kStrOuc0205AdpPad[2] = 
    "\000\000";

char kStrOuc0206Adp[14] = 
    "ouc_02_06.adp\000";

char kStrOuc0206AdpPad[2] = 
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

char kStrMovie30ThpPad[3] = 
    "\000\000\000";

char kStrMovie31Thp[13] = 
    "movie/31.thp\000";

char kStrMovie31ThpPad[3] = 
    "\000\000\000";

char kStrMovie32Thp[13] = 
    "movie/32.thp\000";

char kStrMovie32ThpPad[3] = 
    "\000\000\000";

char kStrMovie33Thp[13] = 
    "movie/33.thp\000";

char kStrMovie33ThpPad[3] = 
    "\000\000\000";

char kStrMovie34Thp[13] = 
    "movie/34.thp\000";

char kStrMovie34ThpPad[3] = 
    "\000\000\000";

char kStrMovie35Thp[13] = 
    "movie/35.thp\000";

char kStrMovie35ThpPad[3] = 
    "\000\000\000";

char kStrMovie36EnThp[16] = 
    "movie/36_en.thp\000";

char kStrMovie37EnThp[16] = 
    "movie/37_en.thp\000";

char kStrMovieKerodp1Thp[18] = 
    "movie/kerodp1.thp\000";

char kStrMovieKerodp1ThpPad[2] = 
    "\000\000";

char kStrMovieKerodp7Thp[18] = 
    "movie/kerodp7.thp\000";

char kStrMovieKerodp7ThpPad[2] = 
    "\000\000";

char kStrDemo0Cat[10] = 
    "demo0.cat\000";

char kStrDemo0CatPad[2] = 
    "\000\000";

char kStrDemo1Cat[10] = 
    "demo1.cat\000";

char kStrDemo1CatPad[2] = 
    "\000\000";

char kStrDemo2Cat[10] = 
    "demo2.cat\000";

char kStrDemo2CatPad[2] = 
    "\000\000";

char kStrDemo3Cat[10] = 
    "demo3.cat\000";

char kStrDemo3CatPad[2] = 
    "\000\000";

char kStrDemo4Cat[10] = 
    "demo4.cat\000";

char kStrDemo4CatPad[2] = 
    "\000\000";

char kStrDemo5Cat[10] = 
    "demo5.cat\000";

char kStrDemo5CatPad[2] = 
    "\000\000";

char kStrDemo6Cat[10] = 
    "demo6.cat\000";

char kStrDemo6CatPad[2] = 
    "\000\000";

char kStrDemo7Cat[10] = 
    "demo7.cat\000";

char kStrDemo7CatPad[2] = 
    "\000\000";

char kStrDemo8Cat[10] = 
    "demo8.cat\000";

char kStrDemo8CatPad[2] = 
    "\000\000";

char kStrDemo9Cat[10] = 
    "demo9.cat\000";

char kStrDemo9CatPad[2] = 
    "\000\000";

char kStrDemo10Cat[11] = 
    "demo10.cat\000";

char kStrDemo10CatPad[1] = 
    "\000";

char kStrDemo11Cat[11] = 
    "demo11.cat\000";

char kStrDemo11CatPad[1] = 
    "\000";

char kStrDemo12Cat[11] = 
    "demo12.cat\000";

char kStrDemo12CatPad[1] = 
    "\000";

char kStrDemo13Cat[11] = 
    "demo13.cat\000";

char kStrDemo13CatPad[1] = 
    "\000";

char kStrDemo14Cat[11] = 
    "demo14.cat\000";

char kStrDemo14CatPad[1] = 
    "\000";

char kStrDemo15Cat[11] = 
    "demo15.cat\000";

char kStrDemo15CatPad[1] = 
    "\000";

char kStrDemo16Cat[11] = 
    "demo16.cat\000";

char kStrDemo16CatPad[1] = 
    "\000";

char kStrDemo17Cat[11] = 
    "demo17.cat\000";

char kStrDemo17CatPad[1] = 
    "\000";

char kStrDemo18Cat[11] = 
    "demo18.cat\000";

char kStrDemo18CatPad[1] = 
    "\000";

char kStrDemo19Cat[11] = 
    "demo19.cat\000";

char kStrDemo19CatPad[1] = 
    "\000";

char kStrDemo20Cat[11] = 
    "demo20.cat\000";

char kStrDemo20CatPad[1] = 
    "\000";

char kStrDemo21Cat[11] = 
    "demo21.cat\000";

char kStrDemo21CatPad[1] = 
    "\000";

char kStrDemo22Cat[11] = 
    "demo22.cat\000";

char kStrDemo22CatPad[5] = 
    "\000\000\000\000\000";

Vec kOpPlaySfxAtActorBOrigin = {0.0f, 0.0f, 0.0f};

Vec kOpPlaySfxAtActorAOrigin = {0.0f, 0.0f, 0.0f};
