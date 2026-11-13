/* The game's asset tables: the files each game state, course, model,
 * sound bank, music track, movie and demo loads. */

#include <stddef.h>

#include "game/AssetTables.h"
#include "game/SongBank.h"
#include "musyx/musyx.h"
#include "game/FrogKind.h"

char *g_stateAssetTable[52] = {
    "ship.db",
    "basket%s.db",
    "shop%s.db",
    "gashpong%s.db",
    NULL,
    "vsset.db",
    "bocap%s.db",
    "save.db",
    "green1.db",
    "green2.db",
    "green3.db",
    "green4.db",
    "fire1.db",
    "fire2.db",
    "fire3.db",
    "fire4.db",
    "city1.db",
    "city5.db",
    "city3.db",
    "city4.db",
    "ice1.db",
    "ice2.db",
    "ice3.db",
    "ice4.db",
    "space1.db",
    "space2.db",
    "space3.db",
    "space4.db",
    NULL,
    "tutorial%s.db",
    NULL,
    NULL,
    "award.db",
    "fr_award.db",
    "ct_award.db",
    "ic_award.db",
    "sp_award.db",
    NULL,
    "ending.db",
    "ending2.db",
    "rk_green%s.db",
    "rk_fire%s.db",
    "rk_city%s.db",
    "rk_ice%s.db",
    "rk_space%s.db",
    "rm_green%s.db",
    "rm_fire%s.db",
    "rm_city%s.db",
    "rm_ice%s.db",
    "rm_space%s.db",
    "modesel%s.db",
    "vsset2%s.db",
};

char *g_commTexCatPath = "commtex%s.cat";
char *g_gameTexCatPath = "gametex%s.cat";
char *g_titleCatPath = "title%s.cat";
char *g_modeSelCatPath = "modesel.cat";
char *g_mapSelCatPath = "mapsel%s.cat";
char *g_awardTexCatPath = "awardtex%s.cat";
char *g_loadTexCatPath = "loadtex%s.cat";
char *g_saveTexCatPath = "savetex.cat";

char *g_courseIntroCatPaths[7] = {
    "g_intro%s.cat",
    "f_intro%s.cat",
    "c_intro%s.cat",
    "i_intro%s.cat",
    "s_intro%s.cat",
    NULL,
    "n_intro%s.cat",
};

char *g_planetVariantCatalogPaths[5] = {
    "g_cintro%s.cat",
    "f_cintro%s.cat",
    "c_cintro%s.cat",
    "i_cintro%s.cat",
    "s_cintro%s.cat",
};

ModelAssetWithRadius g_courseSelectModels[6] = {
    {"s_puri.msf", "s_puri", 0.25f},
    {"s_bask.msf", "s_bask", 0.22f},
    {"s_nulp.msf", "s_nulp", 0.35f},
    {"pong.msf", "pong", 0.35f},
    {"items.msf", "items", 0.35f},
    {"s_bwba.msf", "s_bwba", 0.22f},
};

ModelAsset g_courseCharacterModels[23] = {
    {"g_puri.msf", "g_puri"},
    {"g_bask.msf", "g_bask"},
    {"g_nulp.msf", "g_nulp"},
    {"g_pan1.msf", "g_pan1"},
    {"g_pan2.msf", "g_pan2"},
    {"g_him1.msf", "g_him1"},
    {"g_him2.msf", "g_him2"},
    {"g_iwa1.msf", "g_iwa1"},
    {"g_iwa2.msf", "g_iwa2"},
    {"g_tan1.msf", "g_tan1"},
    {"g_tany.msf", "g_tany"},
    {"g_pen1.msf", "g_pen1"},
    {"g_pen2.msf", "g_pen2"},
    {"g_tam1.msf", "g_tam1"},
    {"g_tam2.msf", "g_tam2"},
    {"g_adm1.msf", "g_adm1"},
    {"g_adm2.msf", "g_adm2"},
    {"g_boss.msf", "g_boss"},
    {"g_king.msf", "g_king"},
    {"g_booc.msf", "g_booc"},
    {"g_tanb.msf", "g_tanb"},
    {"g_tanr.msf", "g_tanr"},
    {"g_poch.msf", "g_poch"},
};

ModelAsset g_characterModels[23] = {
    {"a_puri.msf", "a_puri"},
    {"a_bask.msf", "a_bask"},
    {"a_nulp.msf", "a_nulp"},
    {"a_pan1.msf", "a_pan1"},
    {"a_pan2.msf", "a_pan2"},
    {"a_him1.msf", "a_him1"},
    {"a_him2.msf", "a_him2"},
    {"a_iwa1.msf", "a_iwa1"},
    {"a_iwa2.msf", "a_iwa2"},
    {"a_tan1.msf", "a_tan1"},
    {"a_tany.msf", "a_tany"},
    {"a_pen1.msf", "a_pen1"},
    {"a_pen2.msf", "a_pen2"},
    {"a_tam1.msf", "a_tam1"},
    {"a_tam2.msf", "a_tam2"},
    {"a_adm1.msf", "a_adm1"},
    {"a_adm2.msf", "a_adm2"},
    {"a_boss.msf", "a_boss"},
    {"a_king.msf", "a_king"},
    {"a_booc.msf", "a_booc"},
    {"a_tanb.msf", "a_tanb"},
    {"a_tanr.msf", "a_tanr"},
    {"a_poch.msf", "a_poch"},
};

ModelAsset g_playerModelPresets[FROG_KIND_COUNT] = {
    /* FROG_KIND_SKITTER */
    { "f_puri.msf", "f_puri" },
    /* FROG_KIND_SEBASTIAN */
    { "f_bask.msf", "f_bask" },
    /* FROG_KIND_SLUGGER */
    { "f_refe.msf", "f_refe" },
    /* FROG_KIND_POUNCER */
    { "f_pand.msf", "f_pand" },
    /* FROG_KIND_DIPSY */
    { "f_hime.msf", "f_hime" },
    /* FROG_KIND_LIL_LUNK */
    { "f_iwao.msf", "f_iwao" },
    /* FROG_KIND_BINKY */
    { "f_tane.msf", "f_tane" },
    /* FROG_KIND_WADSWORTH */
    { "f_penr.msf", "f_penr" },
    /* FROG_KIND_SHAKEY */
    { "f_poch.msf", "f_poch" },
    /* FROG_KIND_ATOM */
    { "f_adam.msf", "f_adam" },
    /* FROG_KIND_FLIPPY */
    { "f_boss.msf", "f_boss" },
    /* FROG_KIND_FLY_GUY */
    { "f_supr.msf", "f_supr" },
    /* FROG_KIND_SCRAPPY */
    { "f_kusa.msf", "f_kusa" },
    /* FROG_KIND_KING_CROAKY */
    { "f_king.msf", "f_king" },
    /* FROG_KIND_PIG_STY */
    { "f_booc.msf", "f_booc" },
};

ModelAsset g_courseEntityModels[16] = {
    {"putera.msf", "putera"},
    {"sansyo.msf", "sansyo"},
    {"g_snake.msf", "g_snake"},
    {"mammoth.msf", "mammoth"},
    {"snowman.msf", "snowman"},
    {"bigball.msf", "bigball"},
    {"snowman.msf", "snowman"},
    {"kujira.msf", "kujira"},
    {"gm_alien.msf", "gm_alien"},
    {"g_spider.msf", "g_spider"},
    {"f_snake.msf", "f_snake"},
    {"i_snake.msf", "i_snake"},
    {"i_spider.msf", "i_spider"},
    {"sansyo.msf", "sansyo"},
    {"s_snake.msf", "s_snake"},
    {"s_spider.msf", "s_spider"},
};

char *g_catapultMsfPath = "catapult.msf";
char *g_gashpongMsfPath = "gashpong.msf";
char *g_handMsfPath = "hand.msf";
char *g_songsPackPath = "songs.pack";

SfxBankEntry g_sfxBanks[24] = {
    {23, "sys.sfx"},
    {22, "krf.sfx"},
    {21, "grn.sfx"},
    {18, "fir.sfx"},
    {19, "cty.sfx"},
    {17, "ice.sfx"},
    {16, "spc.sfx"},
    {3, "shp.sfx"},
    {15, "vmc.sfx"},
    {14, "vba.sfx"},
    {13, "vpe.sfx"},
    {12, "vhi.sfx"},
    {11, "vta.sfx"},
    {10, "vt3.sfx"},
    {9, "vgo.sfx"},
    {8, "vad.sfx"},
    {7, "vpr.sfx"},
    {6, "vpo.sfx"},
    {5, "vga.sfx"},
    {4, "vnu.sfx"},
    {20, "b00.sfx"},
    {2, "awd.sfx"},
    {1, "vki.sfx"},
    {0, "vbu.sfx"},
};

SongBankSourceEntry g_songBankSources[16] = {
    {0x14, 0x0}, {0x14, 0x1}, {0x14, 0x2}, {0x14, 0x3}, {0x14, 0x4}, {0x14, 0x5},
    {0x14, 0x6}, {0x14, 0x7}, {0x14, 0x8}, {0x14, 0x9}, {0x14, 0xa}, {0x14, 0xb},
    {0x14, 0xc}, {0x14, 0xd}, {0x14, 0xe}, {0x14, 0xf},
};

MusicTrackEntry g_musicTracks[76] = {
    { 3, "track01.adp" },
    { 3, "track02.adp" },
    { 3, "track03.adp" },
    { 3, "track04.adp" },
    { 3, "track05.adp" },
    { 3, "track06.adp" },
    { 3, "track07.adp" },
    { 3, "track08.adp" },
    { 3, "track09.adp" },
    { 3, "track10.adp" },
    { 3, "track11.adp" },
    { 3, "track12.adp" },
    { 3, "track13.adp" },
    { 3, "track14.adp" },
    { 0, "butin_only_1.adp" },
    { 0, "butin_only_2.adp" },
    { 0, "jyujyu_a_only.adp" },
    { 0, "jyujyu_b_only.adp" },
    { 0, "614.adp" },
    { 0, "615.adp" },
    { 0, "616.adp" },
    { 0, "617.adp" },
    { 0, "ogs-011.adp" },
    { 0, "ogs-021.adp" },
    { 0, "ogs-032.adp" },
    { 0, "ogs-042.adp" },
    { 0, "ogs-052.adp" },
    { 0, "ogs-062.adp" },
    { 0, "ogs-072.adp" },
    { 0, "ogs-082.adp" },
    { 0, "ogs-091.adp" },
    { 0, "ogs-102.adp" },
    { 0, "ogs-112.adp" },
    { 0, "ogs-122.adp" },
    { 0, "ogs-132.adp" },
    { 0, "ogs-142.adp" },
    { 0, "ogs-151.adp" },
    { 0, "ogs-161.adp" },
    { 0, "ogs-172.adp" },
    { 0, "ogs-182.adp" },
    { 0, "ogs-192.adp" },
    { 0, "ogs-202.adp" },
    { 0, "ogs-212.adp" },
    { 0, "ptb-01.adp" },
    { 0, "ptb-05.adp" },
    { 0, "ptb-06.adp" },
    { 0, "talk.adp" },
    { 0, "tnb-01.adp" },
    { 0, "basuket-ufo-01.adp" },
    { 0, "basuket-ufo-02.adp" },
    { 0, "basuket-ufo-03.adp" },
    { 0, "basuket-ufo-04.adp" },
    { 0, "basuket-ufo-05.adp" },
    { 0, "nurupon-10.adp" },
    { 0, "nurupon-11.adp" },
    { 0, "nurupon-12.adp" },
    { 0, "nurupon-17.adp" },
    { 0, "nurupon-222.adp" },
    { 0, "nurupon-242.adp" },
    { 0, "dhb-04.adp" },
    { 0, "gzk_01.adp" },
    { 0, "prb-01.adp" },
    { 0, "01pa_talk.adp" },
    { 0, "02hi_talk.adp" },
    { 0, "07ob1_talk.adp" },
    { 0, "19_bo_talk.adp" },
    { 0, "ouc_01_01.adp" },
    { 0, "ouc_01_02.adp" },
    { 0, "ouc_01_03.adp" },
    { 0, "ouc_01_04.adp" },
    { 0, "ouc_02_01.adp" },
    { 0, "ouc_02_02.adp" },
    { 0, "ouc_02_03.adp" },
    { 0, "ouc_02_04.adp" },
    { 0, "ouc_02_05.adp" },
    { 0, "ouc_02_06.adp" },
};

char *g_moviePaths[32] = {
    "movie/01_en.thp",
    "movie/03_en.thp",
    "movie/02_en.thp",
    "movie/05_en.thp",
    "movie/06_en.thp",
    "movie/09_en.thp",
    "movie/10_en.thp",
    "movie/11_en.thp",
    "movie/12_en.thp",
    "movie/07_en.thp",
    "movie/08_en.thp",
    "movie/13_en.thp",
    "movie/14_en.thp",
    "movie/15_en.thp",
    "movie/16_en.thp",
    "movie/17_en.thp",
    "movie/18_en.thp",
    "movie/19_en.thp",
    "movie/22_en.thp",
    "movie/23_en.thp",
    "movie/20_en.thp",
    "movie/24_en.thp",
    "movie/30.thp",
    "movie/31.thp",
    "movie/32.thp",
    "movie/33.thp",
    "movie/34.thp",
    "movie/35.thp",
    "movie/36_en.thp",
    "movie/37_en.thp",
    "movie/kerodp1.thp",
    "movie/kerodp7.thp",
};

char *g_demoCatPaths[24] = {
    "demo0.cat",
    "demo1.cat",
    "demo2.cat",
    "demo3.cat",
    "demo4.cat",
    "demo5.cat",
    "demo6.cat",
    "demo7.cat",
    "demo8.cat",
    "demo9.cat",
    "demo10.cat",
    "demo11.cat",
    "demo12.cat",
    "demo13.cat",
    "demo14.cat",
    "demo15.cat",
    "demo16.cat",
    "demo17.cat",
    "demo18.cat",
    "demo19.cat",
    "demo20.cat",
    "demo21.cat",
    "demo22.cat",
    0,
};

u16 g_scriptButtonMasks[12] = {
    SCRIPT_BUTTON_LEFT, SCRIPT_BUTTON_RIGHT, SCRIPT_BUTTON_DOWN, SCRIPT_BUTTON_UP, SCRIPT_BUTTON_Z, SCRIPT_BUTTON_R,
    SCRIPT_BUTTON_L, SCRIPT_BUTTON_UNUSED_20, SCRIPT_BUTTON_A, SCRIPT_BUTTON_B, SCRIPT_BUTTON_X, SCRIPT_BUTTON_Y,
};
