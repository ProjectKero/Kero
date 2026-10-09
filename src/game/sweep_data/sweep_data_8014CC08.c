#include <dolphin/types.h>
#include "musyx/musyx.h"
#include <dolphin/mtx.h>
#include "game/FadeColors.h"
#include "game/ChampionLevel.h"
#include "game/GashaponStateRodata.h"
#include "game/VsSetupStateRodata.h"

#pragma force_active on

SND_FVECTOR g_positionSfxDir = {0.0f, 0.0f, 0.0f};

SND_FVECTOR g_emitterSfxDir = {0.0f, 0.0f, 0.0f};

SND_FVECTOR g_paraEmitterSfxDir = {0.0f, 0.0f, 0.0f};

u32 kSfxDirectionsPad = 0;

char kScooterBcNameIt[12] = 
    "#1  Scooter\000";

char kScooterBcTaglineIt[44] = 
    "Salva il pianeta Hippitron in difficolt\340!\000\000\000";

char kScooterBcDescIt[70] = 
    "Io, il piccolo carpentiere \015del pianeta Hippitro"
    "n, sono \015Ribbit King!\000";

char kScooterBcDescItPad[2] = 
    "\000\000";

char kPicwickBcNameIt[12] = 
    "#2  Picwick\000";

char kPicwickBcTaglineIt[51] = 
    "Noi giochiamo sempre pulito. E io sono qui per t"
    "e!\000";

char kPicwickBcTaglineItPad[1] = 
    "\000";

char kPicwickBcDescIt[96] = 
    "Sono l'istruttore di Ranolf di \015Scooter! Re Pon-"
    "pon conta su \015di me perch\351 mi occupi di lui.\000\000\000\000";

char kPanPan1BcNameIt[12] = 
    "#3  Pan-Pan\000";

char kPanPan1BcTaglineIt[43] = 
    "Tah! Se pensi di potermi battere, provaci!\000";

char kPanPan1BcTaglineItPad[1] = 
    "\000";

char kPanPan1BcDescIt[93] = 
    "Sono un esperto di Ranolf del \015pianeta Pow-Pow. "
    "Volo come una \015farfalla e pungo come un'ape!\000";

char kPanPan1BcDescItPad[3] = 
    "\000\000\000";

char kPanPan2BcNameIt[12] = 
    "#4  Pan-Pan\000";

char kPanPan2BcTaglineIt[44] = 
    "Ki-yah! Mi vendicher\362! Ora sono pi\371 forte!\000\000";

char kPanPan2BcDescIt[87] = 
    "Sono un super-panda mutante \015dai poteri straordi"
    "nari. Ho \015indossato una tuta spaziale.\000";

char kPanPan2BcDescItPad[1] = 
    "\000";

char kPrincessTippi1BcNameIt[22] = 
    "#5  Principessa Tippi\000";

char kPrincessTippi1BcNameItPad[2] = 
    "\000\000";

char kPrincessTippi1BcTaglineIt[58] = 
    "Credi di poter battere una fanciulla vertiginosa"
    " come me\?\000";

char kPrincessTippi1BcTaglineItPad[2] = 
    "\000\000";

char kPrincessTippi1BcDescIt[90] = 
    "Mi chiamo Anastasia e sono la \015principessa del p"
    "ianeta Tippi \015Toenail. Ho le vertigini...\000";

char kPrincessTippi1BcDescItPad[2] = 
    "\000\000";

char kPrincessTippi2BcNameIt[22] = 
    "#6  Principessa Tippi\000";

char kPrincessTippi2BcNameItPad[2] = 
    "\000\000";

char kPrincessTippi2BcTaglineIt[46] = 
    "Ammira il mio super-tiro \"Vertigine\"! Oooh...\000";

char kPrincessTippi2BcTaglineItPad[2] = 
    "\000\000";

char kPrincessTippi2BcDescIt[56] = 
    "Indossa un cappello da \015pescatore. \310 il suo \015alt"
    "er ego.\000";

char kKosmo1BcNameIt[10] = 
    "#7  Kosmo\000";

char kKosmo1BcNameItPad[2] = 
    "\000\000";

char kKosmo1BcTaglineIt[49] = 
    "Adoro i cannoni a raggi! Rzzzzzz! Prendi questo!"
    "\000";

char kKosmo1BcTaglineItPad[3] = 
    "\000\000\000";

char kKosmo1BcDescIt[88] = 
    "Viene dalla galassia Area 21. \015Quando incontra q"
    "ualcuno, come \015prima cosa spara sempre.\000";

char kKosmo2BcNameIt[10] = 
    "#8  Kosmo\000";

char kKosmo2BcNameItPad[2] = 
    "\000\000";

char kKosmo2BcTaglineIt[60] = 
    "Sono cos\354 bello quando suono l'ukelele in camici"
    "a hawaiana!\000";

char kKosmo2BcDescIt[72] = 
    "Kosmo sta molto attento alla \015moda, perch\351 sta c"
    "ercando \015una ragazza.\000\000\000";

char kSirWaddlelot1BcNameIt[18] = 
    "#9  Sir Waddlelot\000";

char kSirWaddlelot1BcNameItPad[2] = 
    "\000\000";

char kSirWaddlelot1BcTaglineIt[56] = 
    "Sono un robot caricato a molla, cos\354 mi fermo sp"
    "esso.\000\000\000";

char kSirWaddlelot1BcDescIt[67] = 
    "Dropsie ha inventato \015questo speciale martello, "
    "\015il Sir Waddlelot.\000";

char kSirWaddlelot1BcDescItPad[1] = 
    "\000";

char kSirWaddlelot2BcNameIt[19] = 
    "#10  Sir Waddlelot\000";

char kSirWaddlelot2BcNameItPad[1] = 
    "\000";

char kSirWaddlelot2BcTaglineIt[68] = 
    "Carica la mia molla con delicatezza, perch\351 potr"
    "ebbe \012rompersi...\000\000\000";

char kSirWaddlelot2BcDescIt[80] = 
    "\310 un pinguino, ma se nuota si \015arrugginisce. \310 u"
    "n modello \015di pesce martello.\000\000\000";

char kSparkyWhoosh1BcNameIt[21] = 
    "#11  Sparky e Whoosh\000";

char kSparkyWhoosh1BcNameItPad[3] = 
    "\000\000\000";

char kSparkyWhoosh1BcTaglineIt[51] = 
    "I giochi sono la nostra vita! Ma non siamo vivi."
    "..\000";

char kSparkyWhoosh1BcTaglineItPad[1] = 
    "\000";

char kSparkyWhoosh1BcDescIt[109] = 
    "Duo videogiocatori dell' aldila'. \015Sparky e' un "
    "frequentatore delle sale \015giochi. Whoosh e' un a"
    "sso dei GDR.\000";

char kSparkyWhoosh1BcDescItPad[3] = 
    "\000\000\000";

char kSparkyWhoosh2BcNameIt[21] = 
    "#12  Sparky e Whoosh\000";

char kSparkyWhoosh2BcNameItPad[3] = 
    "\000\000\000";

char kSparkyWhoosh2BcTaglineIt[53] = 
    "Non possiamo vivere senza giochi, ma non siamo v"
    "ivi!\000";

char kSparkyWhoosh2BcTaglineItPad[3] = 
    "\000\000\000";

char kSparkyWhoosh2BcDescIt[84] = 
    "\310 difficile giocare a Ranolf \015e ai videogiochi i"
    "nsieme. \015Voglio giocare a Ranolf!\000\000\000";

char kLunk1BcNameIt[10] = 
    "#13  Lunk\000";

char kLunk1BcNameItPad[2] = 
    "\000\000";

char kLunk1BcTaglineIt[53] = 
    "Adoro stupire la gente. Rrrarr! Ti ho stupito, v"
    "ero\?\000";

char kLunk1BcTaglineItPad[3] = 
    "\000\000\000";

char kLunk1BcDescIt[92] = 
    "Questo grosso essere che viene \015dal pianeta Rock"
    "-N-Roll \350 forte \015ma anche molto gentile!\000\000\000\000";

char kLunk2BcNameIt[10] = 
    "#14  Lunk\000";

char kLunk2BcNameItPad[2] = 
    "\000\000";

char kLunk2BcTaglineIt[35] = 
    "Mi travesto anche, pur di stupire.\000";

char kLunk2BcTaglineItPad[1] = 
    "\000";

char kLunk2BcDescIt[89] = 
    "Sembra un duro, ma per hobby \015crea animali gioca"
    "ttolo. Di \015recente, ha male alle spalle.\000";

char kLunk2BcDescItPad[3] = 
    "\000\000\000";

char kPappyBcNameIt[11] = 
    "#15  Pappy\000";

char kPappyBcNameItPad[1] = 
    "\000";

char kPappyBcTaglineIt[52] = 
    "Sono piccolo anche quando sono 10 volte pi\371 gran"
    "de.\000";

char kPappyBcDescIt[88] = 
    "\310 un seme della pianta Yaka-Yaka \015sul pianeta Ri"
    "bbetopia. \310 \015strampalato, ma generoso. \000";

char kPepePappyPapooBcNameIt[25] = 
    "#16  Pepe, Pappy e Papoo\000";

char kPepePappyPapooBcNameItPad[3] = 
    "\000\000\000";

char kPepePappyPapooBcTaglineIt[58] = 
    "Quando ci sono tutti i tre colori, siamo piuttos"
    "to forti.\000";

char kPepePappyPapooBcTaglineItPad[2] = 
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

char kBubbleBcNameItPad[1] = 
    "\000";

char kBubbleBcTaglineIt[32] = 
    "Prendiamo la bolla pi\371 grossa!\000\000";

char kBubbleBcDescIt[75] = 
    "Quando sul pianeta Sapone piove, \015queste misteri"
    "ose bolle \015diventano vive.\000";

char kBubbleBcDescItPad[1] = 
    "\000";

char kFlyBcNameIt[11] = 
    "#19  Mosca\000";

char kFlyBcNameItPad[1] = 
    "\000";

char kFlyBcTaglineIt[48] = 
    "Le rane le adorano. Dagliene molte da mangiare!\000";

char kFlyBcDescIt[91] = 
    "Le mosche velenose e quelle \015d'oro sono diverse."
    " Presso un \015macigno fangoso valgono MOLTO!\000";

char kFlyBcDescItPad[1] = 
    "\000";

char kSpiderWebBcNameIt[23] = 
    "#20  Ragno e Ragnatela\000";

char kSpiderWebBcNameItPad[1] = 
    "\000";

char kSpiderWebBcTaglineIt[32] = 
    "\310 come un trampolino per rane.\000\000";

char kSpiderWebBcDescIt[72] = 
    "Non \350 un ragno normale: \350 un \015ragno alieno! E ad"
    "ora catturare \015le rane.\000";

char kSnakeBcNameIt[14] = 
    "#21  Serpente\000";

char kSnakeBcNameItPad[2] = 
    "\000\000";

char kSnakeBcTaglineIt[47] = 
    "Quando morde, agita la Stick C per sfuggirgli!\000";

char kSnakeBcTaglineItPad[1] = 
    "\000";

char kSnakeBcDescIt[44] = 
    "\310 un serpente alieno, \015mai sazio di rane.\000\000\000";

char kDinoBirdBcNameIt[18] = 
    "#22  Dino-uccello\000";

char kDinoBirdBcNameItPad[2] = 
    "\000\000";

char kDinoBirdBcTaglineIt[52] = 
    "Usa l'uovo come segnaposto quando scali la colli"
    "na.\000";

char kDinoBirdBcDescIt[96] = 
    "\310 un antico dinosauro, riportato \015in vita da Dro"
    "psie grazie a una \015tecnologia avanzatissima.\000\000\000\000";

char kFrogLauncherBcNameIt[17] = 
    "#23  Lancia-rane\000";

char kFrogLauncherBcNameItPad[3] = 
    "\000\000\000";

char kFrogLauncherBcTaglineIt[31] = 
    "Mangia! Lancia! E schizza via!\000";

char kFrogLauncherBcTaglineItPad[1] = 
    "\000";

char kFrogLauncherBcDescIt[76] = 
    "\310 un robot pulitore del pianeta \015Techtron. Espel"
    "le i rifiuti dal \015retro.\000\000\000\000";

char kSalamanderBcNameIt[16] = 
    "#24  Salamandra\000";

char kSalamanderBcTaglineIt[45] = 
    "Emergo dall'acqua all'improvviso e ti mordo!\000";

char kSalamanderBcTaglineItPad[3] = 
    "\000\000\000";

char kSalamanderBcDescIt[90] = 
    "Vive in uno stagno del pianeta \015Ribbetopia. Mord"
    "e le rane, poi \015le sputa. Sono indigeste!\000";

char kSalamanderBcDescItPad[2] = 
    "\000\000";

char kBlizzardMonsterBcNameIt[21] = 
    "#25  Mostro blizzard\000";

char kBlizzardMonsterBcNameItPad[3] = 
    "\000\000\000";

char kBlizzardMonsterBcTaglineIt[56] = 
    "Mi piace far turbinare le rane e scaraventarle l"
    "ontano!\000";

char kBlizzardMonsterBcDescIt[84] = 
    "Creature evolute da un tornado. \015Devono essere i"
    "ntelligenti, \015perch\351 amano leggere!\000";

char kTinyTeesBcNameIt[17] = 
    "#26  Piccoli Tee\000";

char kTinyTeesBcNameItPad[3] = 
    "\000\000\000";

char kTinyTeesBcTaglineIt[60] = 
    "Creature sorprendenti nella foresta del pianeta "
    "Ribbetopia.\000";

char kTinyTeesBcDescIt[82] = 
    "Si riuniscono e compiono un \015rito speciale per r"
    "afforzare il \015pianeta Ribbetopia.\000";

char kTinyTeesBcDescItPad[2] = 
    "\000\000";

char kChompBcNameIt[16] = 
    "#27  Divoratore\000";

char kChompBcTaglineIt[47] = 
    "Non aver paura. Coraggio, lascia che ti mangi!\000";

char kChompBcTaglineItPad[1] = 
    "\000";

char kChompBcDescIt[80] = 
    "Se gli sfiori le labbra, ti \015divora in un boccon"
    "e. Ma in \015fondo \350 un romantico.\000";

char kBlackHoleBcNameIt[15] = 
    "#28  Buco nero\000";

char kBlackHoleBcNameItPad[1] = 
    "\000";

char kBlackHoleBcTaglineIt[30] = 
    "Se ti avvicini, ti risucchia.\000";

char kBlackHoleBcTaglineItPad[2] = 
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

char kSlimiesBcNameItPad[3] = 
    "\000\000\000";

char kSlimiesBcTaglineIt[44] = 
    "Ti sar\340 utile, sia sdraiato sia in piedi.\000\000\000";

char kSlimiesBcDescIt[80] = 
    "Una gomma da masticare che \015canta e balla. \310 fug"
    "gita per \015non essere masticata.\000";

char kDropsieBcNameIt[13] = 
    "#31  Dropsie\000";

char kDropsieBcNameItPad[3] = 
    "\000\000\000";

char kDropsieBcTaglineIt[63] = 
    "Sei mai stato in cima alla montagna del pianeta "
    "\012Geloghiaccio\?\000";

char kDropsieBcTaglineItPad[1] = 
    "\000";

char kDropsieBcDescIt[96] = 
    "Una creatura super-intelligente \015decisa a trasfo"
    "rmare Ribbetopia \015in un paradiso per dinosauri.\000";

char kBubbleGhostBcNameIt[25] = 
    "#32  Spettro delle bolle\000";

char kBubbleGhostBcNameItPad[3] = 
    "\000\000\000";

char kBubbleGhostBcTaglineIt[46] = 
    "Uso le bollicine come esca e poi... eh eh eh!\000";

char kBubbleGhostBcTaglineItPad[2] = 
    "\000\000";

char kBubbleGhostBcDescIt[75] = 
    "Secondo le leggende, sono \015soldati dell'antico e"
    " ricco \015regno di Lavatron.\000";

char kBubbleGhostBcDescItPad[1] = 
    "\000";

char kSmushyBcNameIt[12] = 
    "#33  Smushy\000";

char kSmushyBcTaglineIt[60] = 
    "Le rane si divertono a essere lanciate in alto d"
    "al suo gas!\000";

char kSmushyBcDescIt[90] = 
    "Un gigantesco fungo monocolo \015che cresce su Lava"
    "tron e viene \015usato per produrre farmaci.\000";

char kSmushyBcDescItPad[2] = 
    "\000\000";

char kUFOBcNameIt[9] = 
    "#34  UFO\000";

char kUFOBcNameItPad[3] = 
    "\000\000\000";

char kUFOBcTaglineIt[58] = 
    "Un misterioso e luminoso oggetto volante. Non lo"
    " toccare!\000";

char kUFOBcTaglineItPad[2] = 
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

char kBubbleTowerBcDescItPad[1] = 
    "\000";

char kCloudBcNameIt[12] = 
    "#36  Nuvola\000";

char kCloudBcTaglineIt[45] = 
    "Fluttua e si mette di mezzo. Amica o nemica\?\000";

char kCloudBcTaglineItPad[3] = 
    "\000\000\000";

char kCloudBcDescIt[84] = 
    "Non \350 una nuvola, bens\354 un \015alieno che ama il Ra"
    "nolf e \015segue le partite dall'alto.\000";

char kFrozoBcNameIt[11] = 
    "#37  Frozo\000";

char kFrozoBcNameItPad[1] = 
    "\000";

char kFrozoBcTaglineIt[46] = 
    "Un colpo della sua mazza fa tremare la terra!\000";

char kFrozoBcTaglineItPad[2] = 
    "\000\000";

char kFrozoBcDescIt[96] = 
    "I Dropsie non amano questo \015gigante del pianeta "
    "Geloghiaccio \015perch\351 attacca la loro colonia.\000\000\000";

char kFlyingWhaleBcNameIt[20] = 
    "#38  Balena volante\000";

char kFlyingWhaleBcTaglineIt[59] = 
    "2 tipi di icone di balena! Quante balene ci sono"
    " in tutto\?\000";

char kFlyingWhaleBcTaglineItPad[1] = 
    "\000";

char kFlyingWhaleBcDescIt[88] = 
    "La puoi trovare presso una \015grande cascata. Cont"
    "a su du lei \015se devi spostarti in volo.\000";

char kBombBcNameIt[11] = 
    "#39  Bomba\000";

char kBombBcNameItPad[1] = 
    "\000";

char kBombBcTaglineIt[28] = 
    "Prima compare, poi esplode!\000";

char kBombBcDescIt[80] = 
    "Non \350 solo una bomba, ma anche \015un robot. Si ric"
    "ompone dopo \015essere esplosa.\000\000\000\000";

char kClodBcNameIt[13] = 
    "#40  Macigno\000";

char kClodBcNameItPad[3] = 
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

char kSluggyBcDescItPad[3] = 
    "\000\000\000";

char kKingBcTaglineIt[39] = 
    "Vuoi salvare la storia della tua vita\?\000";

char kKingBcTaglineItPad[1] = 
    "\000";

char kKingBcDescIt[82] = 
    "Il re del pianeta Ribbitron. \015Sembra distinto, m"
    "a si lamenta \015sempre di qualcosa!\000";

char kKingBcDescItPad[2] = 
    "\000\000";

char kChamberlainsBcNameIt[17] = 
    "#43  Ciambellani\000";

char kChamberlainsBcNameItPad[3] = 
    "\000\000\000";

char kChamberlainsBcTaglineIt[60] = 
    "Ricorda: a volte, perdere \350 il modo migliore per"
    " vincere.\000\000\000";

char kChamberlainsBcDescIt[73] = 
    "Sono i servitori del Re \015Pon-pon. Lavorano molto"
    " e \015vengono pagati poco!\000";

char kChamberlainsBcDescItPad[3] = 
    "\000\000\000";

char kCaptainOinkaBcNameIt[19] = 
    "#44  Capitan Oinka\000";

char kCaptainOinkaBcNameItPad[1] = 
    "\000";

char kCaptainOinkaBcTaglineIt[57] = 
    "Resta nel torneo per diventare veramente bravo a"
    " Ranolf!\000";

char kCaptainOinkaBcTaglineItPad[3] = 
    "\000\000\000";

char kCaptainOinkaBcDescIt[93] = 
    "Il duro e potente re del pianeta \015Oinka-Tron. Co"
    "lleziona guide \015strategiche dei videogiochi.\000";

char kCaptainOinkaBcDescItPad[3] = 
    "\000\000\000";

char kSnorkBcNameIt[11] = 
    "#45  Snork\000";

char kSnorkBcNameItPad[1] = 
    "\000";

char kSnorkBcTaglineIt[42] = 
    "Continua a giocare ai giochi e a vincere!\000";

char kSnorkBcTaglineItPad[2] = 
    "\000\000";

char kSnorkBcDescIt[80] = 
    "Non gioca bene, ma lo fa ogni \015giorno per raccog"
    "liere guide \015per Capitan Oinka.\000";

char kSkitter2BcNameIt[13] = 
    "#46  Skitter\000";

char kSkitter2BcNameItPad[3] = 
    "\000\000\000";

char kSkitter2BcTaglineIt[56] = 
    "A Ranolf \350 essenziale saper scegliere la rana gi"
    "usta.\000\000\000";

char kSkitter2BcDescIt[86] = 
    "Faceva parte dell'economico \015Kit di Ranolf compr"
    "ato da quel \015taccagno del Re Pon-pon.\000";

char kSkitter2BcDescItPad[2] = 
    "\000\000";

char kBlasterIIBcNameIt[12] = 
    "#47  Luce 2\000";

char kBlasterIIBcTaglineIt[63] = 
    "Ora raggiungiamo qualche altro pianeta per allen"
    "arci da \012soli.\000";

char kBlasterIIBcTaglineItPad[1] = 
    "\000";

char kBlasterIIBcDescIt[88] = 
    "L'astronave di Scooter. \310 due \015volte pi\371 veloce "
    "della luce e \015consuma acqua e zucchero.\000";

char kVendOMaticBcNameIt[18] = 
    "#48  Distributore\000";

char kVendOMaticBcNameItPad[2] = 
    "\000\000";

char kVendOMaticBcTaglineIt[36] = 
    "\310 sempre bello fare affari con te.\000\000";

char kVendOMaticBcDescIt[85] = 
    "I suoi oggetti sono fatti di \015farmaci ed esche r"
    "ealizzate \015con mosche. Brutto, vero\?\000";

char kVendOMaticBcDescItPad[3] = 
    "\000\000\000";

char kFUVBcNameIt[9] = 
    "#49  VSR\000";

char kFUVBcNameItPad[3] = 
    "\000\000\000";

char kFUVBcTaglineIt[70] = 
    "Se ti annoi, che ne dici di giocare con un veico"
    "lo a forma di \012bolla\?\000";

char kFUVBcTaglineItPad[2] = 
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

char kTheFrolfCupBcDescItPad[2] = 
    "\000\000";

char kScooterBcNameDe[12] = 
    "#1  Scooter\000";

char kScooterBcTaglineDe[38] = 
    "Rette Planet Hippitron aus der Krise!\000";

char kScooterBcTaglineDePad[2] = 
    "\000\000";

char kScooterBcDescDe[85] = 
    "Ich bin der kleine Schreiner \015vom Planeten Hippi"
    "tron - \015und ich bin der Ribbit King!\000";

char kScooterBcDescDePad[3] = 
    "\000\000\000";

char kPicwickBcNameDe[12] = 
    "#2  Picwick\000";

char kPicwickBcTaglineDe[46] = 
    "Wir haben immer fair gespielt. Ich helfe dir!\000";

char kPicwickBcTaglineDePad[2] = 
    "\000\000";

char kPicwickBcDescDe[92] = 
    "Ich bin Scooters Frolf-Trainer! \015K\366nig Hippity-H"
    "op will, dass \015ich mich um Scooter k\374mmere.\000";

char kPanPan1BcNameDe[12] = 
    "#3  Pan-Pan\000";

char kPanPan1BcTaglineDe[53] = 
    "Tahh! Glaubst du wirklich, du kannst mich schlag"
    "en\?!\000";

char kPanPan1BcTaglineDePad[3] = 
    "\000\000\000";

char kPanPan1BcDescDe[81] = 
    "Ich bin Kung Fu Frolf-Experte \015vom Planeten Pow-"
    "Pow. \015Ich steche wie eine Biene!\000";

char kPanPan1BcDescDePad[3] = 
    "\000\000\000";

char kPanPan2BcNameDe[12] = 
    "#4  Pan-Pan\000";

char kPanPan2BcTaglineDe[51] = 
    "Ki-yah! Rache! Ich bin jetzt schwerer zu schlage"
    "n!\000";

char kPanPan2BcTaglineDePad[1] = 
    "\000";

char kPanPan2BcDescDe[88] = 
    "Ich bin ein Mutanten-Panda \015mit Superkr\344ften! Ne"
    "in, ich \015habe blo\337 ein Raumanzug an!\000\000\000\000";

char kPrincessTippi1BcNameDe[21] = 
    "#5  Prinzessin Tippi\000";

char kPrincessTippi1BcNameDePad[3] = 
    "\000\000\000";

char kPrincessTippi1BcTaglineDe[37] = 
    "Du glaubst, du kannst mich schlagen\?\000";

char kPrincessTippi1BcTaglineDePad[3] = 
    "\000\000\000";

char kPrincessTippi1BcDescDe[92] = 
    "Mein echter Name ist Anastasia \015Prinzessin vom P"
    "laneten Tippi. \015Ich f\374hle mich benebelt...\000\000";

char kPrincessTippi2BcNameDe[21] = 
    "#6  Prinzessin Tippi\000";

char kPrincessTippi2BcNameDePad[3] = 
    "\000\000\000";

char kPrincessTippi2BcTaglineDe[51] = 
    "Hier mein schwindelerregender Superschlag! Oooh."
    "..\000";

char kPrincessTippi2BcTaglineDePad[1] = 
    "\000";

char kPrincessTippi2BcDescDe[64] = 
    "Sie hat einen Fischhut \015auf ihrem Kopf. \015Das ist"
    " ihr Alter Ego.\000";

char kKosmo1BcNameDe[10] = 
    "#7  Kosmo\000";

char kKosmo1BcNameDePad[2] = 
    "\000\000";

char kKosmo1BcTaglineDe[46] = 
    "Ich liebe Strahlenkanonen! Rzzzzzz! Nimm das!\000";

char kKosmo1BcTaglineDePad[2] = 
    "\000\000";

char kKosmo1BcDescDe[92] = 
    "Er kommt aus der Galaxie Area \01521. Er verschie\337t"
    " Strahlen, \015wenn er jemand neues trifft.\000\000\000\000";

char kKosmo2BcNameDe[10] = 
    "#8  Kosmo\000";

char kKosmo2BcNameDePad[2] = 
    "\000\000";

char kKosmo2BcTaglineDe[44] = 
    "Mit Ukulele und Aloha-Hemd bin ich so cool!\000";

char kKosmo2BcDescDe[73] = 
    "Kosmos ist immer modisch \015gekleidet, weil er nac"
    "h \015einer Freundin sucht.\000";

char kKosmo2BcDescDePad[3] = 
    "\000\000\000";

char kSirWaddlelot1BcNameDe[19] = 
    "#9  Sir Watschelot\000";

char kSirWaddlelot1BcNameDePad[1] = 
    "\000";

char kSirWaddlelot1BcTaglineDe[52] = 
    "Ich bin ein Aufzieh-Roboter, ich bleibe oft steh"
    "en.\000";

char kSirWaddlelot1BcDescDe[73] = 
    "Dropsie hat diesen speziellen \015Sir Watschelot-Sc"
    "hraub- \015Hammer erfunden.\000";

char kSirWaddlelot1BcDescDePad[3] = 
    "\000\000\000";

char kSirWaddlelot2BcNameDe[20] = 
    "#10  Sir Watschelot\000";

char kSirWaddlelot2BcTaglineDe[52] = 
    "Zieh mich vorsichtig auf, sonst bricht die Feder"
    "...\000";

char kSirWaddlelot2BcDescDe[89] = 
    "Er ist ein Pinguin, aber er \015wird vom Schwimmen "
    "rostig. \015Er ist ein Fisch-Hammer-Modell.\000";

char kSirWaddlelot2BcDescDePad[3] = 
    "\000\000\000";

char kSparkyWhoosh1BcNameDe[21] = 
    "#11  Sparky & Whoosh\000";

char kSparkyWhoosh1BcNameDePad[3] = 
    "\000\000\000";

char kSparkyWhoosh1BcTaglineDe[53] = 
    "Spiele sind unser Leben! Aber wir leben gar nich"
    "t...\000";

char kSparkyWhoosh1BcTaglineDePad[3] = 
    "\000\000\000";

char kSparkyWhoosh1BcDescDe[78] = 
    "Spielefans aus der Unterwelt. \015Sparky mag Action"
    ", und Woosh \015ist ein RPG-Ass.\000";

char kSparkyWhoosh1BcDescDePad[2] = 
    "\000\000";

char kSparkyWhoosh2BcNameDe[21] = 
    "#12  Sparky & Whoosh\000";

char kSparkyWhoosh2BcNameDePad[3] = 
    "\000\000\000";

char kSparkyWhoosh2BcTaglineDe[36] = 
    "Ohne Spiele k\366nnen wir nicht leben!\000";

char kSparkyWhoosh2BcDescDe[91] = 
    "Es ist schwer, Frolf und gleich- \015zeitig am Comp"
    "uter zu spielen. \015Ich freu mich auf Frolf.\000";

char kSparkyWhoosh2BcDescDePad[1] = 
    "\000";

char kLunk1BcNameDe[10] = 
    "#13  Lunk\000";

char kLunk1BcNameDePad[2] = 
    "\000\000";

char kLunk1BcTaglineDe[53] = 
    "Ich liebe Leute zu erschrecken. Rrrarr! ...Erwis"
    "cht!\000";

char kLunk1BcTaglineDePad[3] = 
    "\000\000\000";

char kLunk1BcDescDe[72] = 
    "Der gro\337e Steintyp vom \015Planeten Rock-N-Roll \015is"
    "t stark, aber sanft.\000\000\000\000";

char kLunk2BcNameDe[10] = 
    "#14  Lunk\000";

char kLunk2BcNameDePad[2] = 
    "\000\000";

char kLunk2BcTaglineDe[44] = 
    "Ich mich sogar verkleiden zur \334berraschung.\000";

char kLunk2BcDescDe[96] = 
    "Er sieht hart aus, aber h\344kelt \015Stofftiere als H"
    "obby. Er hat in \015letzter Zeit steife Schultern.\000";

char kPappyBcNameDe[11] = 
    "#15  Pappy\000";

char kPappyBcNameDePad[1] = 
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

char kBubbleBcNameDePad[1] = 
    "\000";

char kBubbleBcTaglineDe[36] = 
    "Lass uns die gr\366\337te Blase kriegen!\000\000";

char kBubbleBcDescDe[83] = 
    "Wenn es auf den Planeten Seife \015regnet, tauchen "
    "diese \015geheimnisvollen Blasen auf.\000";

char kBubbleBcDescDePad[1] = 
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

char kSpiderWebBcNameDePad[2] = 
    "\000\000";

char kSpiderWebBcTaglineDe[34] = 
    "Das ist wie ein Frosch-Trampolin.\000";

char kSpiderWebBcTaglineDePad[2] = 
    "\000\000";

char kSpiderWebBcDescDe[84] = 
    "Keine normale Spinne, sondern \015eine Alien-Spinne"
    "! Sie liebt es, \015Fr\366sche zu fangen.\000";

char kSnakeBcNameDe[14] = 
    "#21  Schlange\000";

char kSnakeBcNameDePad[2] = 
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

char kDinoBirdBcDescDePad[3] = 
    "\000\000\000";

char kFrogLauncherBcNameDe[18] = 
    "#23  Froschwerfer\000";

char kFrogLauncherBcNameDePad[2] = 
    "\000\000";

char kFrogLauncherBcTaglineDe[27] = 
    "Zack! Start! Fliege davon!\000";

char kFrogLauncherBcTaglineDePad[1] = 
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

char kBlizzardMonsterBcNameDePad[3] = 
    "\000\000\000";

char kBlizzardMonsterBcTaglineDe[52] = 
    "Ich wirbele Fr\366sche herum und schleudere sie dav"
    "on!\000";

char kBlizzardMonsterBcDescDe[96] = 
    "Diese Kreaturen haben sich aus \015Tornados entwick"
    "elt. Sie sind \015echt clever und lieben B\374cher!\000\000\000";

char kTinyTeesBcNameDe[15] = 
    "#26  Tiny Tees\000";

char kTinyTeesBcNameDePad[1] = 
    "\000";

char kTinyTeesBcTaglineDe[52] = 
    "Aufregende Kreaturen in Planet Ribbetopias W\344lde"
    "rn.\000";

char kTinyTeesBcDescDe[88] = 
    "Sie versammeln sich f\374r ein \015geheimes Ritual, um"
    " Planet \015Ribbetopia stark zu machen.\000\000\000\000";

char kChompBcNameDe[11] = 
    "#27  Chomp\000";

char kChompBcNameDePad[1] = 
    "\000";

char kChompBcTaglineDe[50] = 
    "Keine Angst. Komm schon - ich will dich aufessen"
    "!\000";

char kChompBcTaglineDePad[2] = 
    "\000\000";

char kChompBcDescDe[96] = 
    "Wenn du seine Lippen ber\374hrst, \015verschluckt er d"
    "ich in einem \015Bissen. Er ist sehr romantisch!\000\000\000";

char kBlackHoleBcNameDe[20] = 
    "#28  Schwarzes Loch\000";

char kBlackHoleBcTaglineDe[43] = 
    "Ich saug dich ein, wenn du zu nahe kommst.\000";

char kBlackHoleBcTaglineDePad[1] = 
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

char kSlimiesBcNameDePad[3] = 
    "\000\000\000";

char kSlimiesBcTaglineDe[46] = 
    "Dieser Typ ist liegend und stehend hilfreich.\000";

char kSlimiesBcTaglineDePad[2] = 
    "\000\000";

char kSlimiesBcDescDe[90] = 
    "Singendes, tanzendes Kaugummi- \015Experiment. Es i"
    "st abgehauen, \015um nicht gekaut zu werden.\000";

char kSlimiesBcDescDePad[2] = 
    "\000\000";

char kDropsieBcNameDe[13] = 
    "#31  Dropsie\000";

char kDropsieBcNameDePad[3] = 
    "\000\000\000";

char kDropsieBcTaglineDe[52] = 
    "Warst du am Gipfel des Berges auf Planet Frostik"
    "el\?\000";

char kDropsieBcDescDe[90] = 
    "Eine superschlaue Kreatur, die \015Ribbetopia in ei"
    "n Dinosaurier- \015Paradies verwandeln will.\000";

char kDropsieBcDescDePad[2] = 
    "\000\000";

char kBubbleGhostBcNameDe[17] = 
    "#32  Blasengeist\000";

char kBubbleGhostBcNameDePad[3] = 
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

char kUFOBcNameDePad[3] = 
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

char kBubbleTowerBcTaglineDePad[1] = 
    "\000";

char kBubbleTowerBcDescDe[96] = 
    "Vielleicht ein Riesenradar, das \015das Universum \374"
    "berwacht und \015auf Planet Technotron aufpasst.\000\000\000";

char kCloudBcNameDe[11] = 
    "#36  Wolke\000";

char kCloudBcNameDePad[1] = 
    "\000";

char kCloudBcTaglineDe[49] = 
    "Es treibt immer im Weg herum. Freund oder Feind\?"
    "\000";

char kCloudBcTaglineDePad[3] = 
    "\000\000\000";

char kCloudBcDescDe[93] = 
    "Es ist keine Wolke - Es ist \015ein Alien, das Frol"
    "f liebt. Er \015beobachtet Frolf von weit oben.\000";

char kCloudBcDescDePad[3] = 
    "\000\000\000";

char kFrozoBcNameDe[11] = 
    "#37  Frozo\000";

char kFrozoBcNameDePad[1] = 
    "\000";

char kFrozoBcTaglineDe[30] = 
    "Ein Schlag und die Erde bebt!\000";

char kFrozoBcTaglineDePad[2] = 
    "\000\000";

char kFrozoBcDescDe[95] = 
    "Ein Gigant aus Frostikel. Dropsie \015kann ihn nich"
    "t leiden, weil \015er immer die Kolonie angreift.\000";

char kFrozoBcDescDePad[1] = 
    "\000";

char kFlyingWhaleBcNameDe[13] = 
    "#38  Flugwal\000";

char kFlyingWhaleBcNameDePad[3] = 
    "\000\000\000";

char kFlyingWhaleBcTaglineDe[52] = 
    "2 Arten von Wal-Symbolen! Wie viele Wale insgesa"
    "mt\?\000";

char kFlyingWhaleBcDescDe[88] = 
    "Du findest ihn beim gro\337en \015Wasserfall. Er kann "
    "dir helfen, \015wenn du fliegen willst.\000\000\000\000";

char kBombBcNameDe[11] = 
    "#39  Bombe\000";

char kBombBcNameDePad[1] = 
    "\000";

char kBombBcTaglineDe[32] = 
    "Erst Qualm, dann die Explosion!\000";

char kBombBcDescDe[95] = 
    "Nicht nur eine Bombe, sondern \015auch ein Roboter."
    " Nach dem Knall \015baut er sich wieder zusammen.\000";

char kBombBcDescDePad[1] = 
    "\000";

char kClodBcNameDe[13] = 
    "#40  Klumpen\000";

char kClodBcNameDePad[3] = 
    "\000\000\000";

char kClodBcTaglineDe[48] = 
    "Pass auf Schlagl\366cher auf! Sonst bist du platt!\000";

char kClodBcDescDe[71] = 
    "Sieht gruselig aus, ist aber \015sehr lustig und ma"
    "cht \015die besten Witze.\000";

char kClodBcDescDePad[1] = 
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

char kChamberlainsBcNameDePad[2] = 
    "\000\000";

char kChamberlainsBcTaglineDe[67] = 
    "Vergiss nicht - Verlieren ist manchmal der beste"
    " Weg zu \012gewinnen.\000";

char kChamberlainsBcTaglineDePad[1] = 
    "\000";

char kChamberlainsBcDescDe[80] = 
    "Das sind K\366nig Hippity-Hops \015Diener. Das ist vie"
    "l Arbeit - \015aber wenig Gehalt!\000\000";

char kCaptainOinkaBcNameDe[20] = 
    "#44  Kapit\344n Oinka\000\000";

char kCaptainOinkaBcTaglineDe[50] = 
    "Im Turnier kannst du richtig gut im Frolf werden"
    "!\000";

char kCaptainOinkaBcTaglineDePad[2] = 
    "\000\000";

char kCaptainOinkaBcDescDe[100] = 
    "Der wilde und harte K\366nig vom \015Planeten Oinka-Tr"
    "on. Er sammelt \015Tipps&Tricks zu Computerspielen."
    "\000\000\000\000";

char kSnorkBcNameDe[11] = 
    "#45  Snork\000";

char kSnorkBcNameDePad[1] = 
    "\000";

char kSnorkBcTaglineDe[26] = 
    "Spiel weiter und gewinne!\000";

char kSnorkBcTaglineDePad[2] = 
    "\000\000";

char kSnorkBcDescDe[92] = 
    "Er ist kein guter Spieler, \015aber er spielt, um T"
    "ipps&Tricks \015f\374r Kapit\344n Oinka zu sammeln.\000\000";

char kSkitter2BcNameDe[13] = 
    "#46  Skitter\000";

char kSkitter2BcNameDePad[3] = 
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

char kBlasterIIBcDescDePad[2] = 
    "\000\000";

char kVendOMaticBcNameDe[18] = 
    "#48  Vend-o-matic\000";

char kVendOMaticBcNameDePad[2] = 
    "\000\000";

char kVendOMaticBcTaglineDe[36] = 
    "Sch\366n, mit dir Gesch\344fte zu machen.\000";

char kVendOMaticBcDescDe[96] = 
    "Die Gegenst\344nde sind aus K\366dern \015und Medizin gem"
    "acht. Die K\366der \015sind aus Fliegen. Eklig, oder\?\000";

char kFUVBcNameDe[9] = 
    "#49  FUV\000";

char kFUVBcNameDePad[3] = 
    "\000\000\000";

char kFUVBcTaglineDe[49] = 
    "Langeweile\? Spiel doch mit der Gumball-Maschine."
    "\000";

char kFUVBcTaglineDePad[3] = 
    "\000\000\000";

char kFUVBcDescDe[94] = 
    "Bringt die Frolf-Spieler zu den \015Bahnen, aber ni"
    "emand benutzt \015es. Vielleicht ist es zu irre\?\000";

char kFUVBcDescDePad[2] = 
    "\000\000";

char kTheFrolfCupBcNameDe[19] = 
    "#50  Der Frolf Cup\000";

char kTheFrolfCupBcNameDePad[1] = 
    "\000";

char kTheFrolfCupBcTaglineDe[45] = 
    "Super-Ribbinit ist nicht der einzige Preis. \000";

char kTheFrolfCupBcTaglineDePad[3] = 
    "\000\000\000";

char kTheFrolfCupBcDescDe[92] = 
    "Eine Ribbinit-Troph\344e, die \015100 Millionen Ribbit"
    "s wert ist. \015Sluggy hat sie poliert.\000\000\000\000\000\000\000\000";

char kScooterBcNameEn[12] = 
    "#1  Scooter\000";

char kScooterBcTaglineEn[39] = 
    "Rescue Planet Hippitron in the crunch!\000";

char kScooterBcTaglineEnPad[1] = 
    "\000";

char kScooterBcDescEn[75] = 
    "I'm the little carpenter\015from Planet Hippitron -"
    "\015and I AM the Ribbit King!\000";

char kScooterBcDescEnPad[1] = 
    "\000";

char kPicwickBcNameEn[12] = 
    "#2  Picwick\000";

char kPicwickBcTaglineEn[46] = 
    "We'll always play fair. I've got you covered!\000";

char kPicwickBcTaglineEnPad[2] = 
    "\000\000";

char kPicwickBcDescEn[82] = 
    "I'm Scooter's Frolf coach!\015King Hippity-Hop reli"
    "es on me\015to take care of Scooter.\000";

char kPicwickBcDescEnPad[2] = 
    "\000\000";

char kPanPan1BcNameEn[12] = 
    "#3  Pan-Pan\000";

char kPanPan1BcTaglineEn[47] = 
    "Tahh! If you think you can beat me - just try!\000";

char kPanPan1BcTaglineEnPad[1] = 
    "\000";

char kPanPan1BcDescEn[95] = 
    "I'm a Kung-Fu Frolf expert from\015Planet Pow-Pow. "
    "I float like a\015butterfly and sting like a bee!\000";

char kPanPan1BcDescEnPad[1] = 
    "\000";

char kPanPan2BcNameEn[12] = 
    "#4  Pan-Pan\000";

char kPanPan2BcTaglineEn[49] = 
    "Ki-yah! Revenge is mine! I'm harder to beat now!"
    "\000";

char kPanPan2BcTaglineEnPad[3] = 
    "\000\000\000";

char kPanPan2BcDescEn[86] = 
    "I'm a mutant super-panda bear\015with amazing power"
    "s... Nah!\015I just put on a space suit.\000";

char kPanPan2BcDescEnPad[2] = 
    "\000\000";

char kPrincessTippi1BcNameEn[19] = 
    "#5  Princess Tippi\000";

char kPrincessTippi1BcNameEnPad[1] = 
    "\000";

char kPrincessTippi1BcTaglineEn[47] = 
    "Do you think you can beat a dizzy gal like me\?\000";

char kPrincessTippi1BcTaglineEnPad[1] = 
    "\000";

char kPrincessTippi1BcDescEn[74] = 
    "My real name's Anastasia,\015princess of Planet Tip"
    "pi\015Toenail. I feel woozy.\000";

char kPrincessTippi1BcDescEnPad[2] = 
    "\000\000";

char kPrincessTippi2BcNameEn[19] = 
    "#6  Princess Tippi\000";

char kPrincessTippi2BcNameEnPad[1] = 
    "\000";

char kPrincessTippi2BcTaglineEn[47] = 
    "Check out my \"Dizzy Missy\" Super Shot! Oooh...\000";

char kPrincessTippi2BcTaglineEnPad[1] = 
    "\000";

char kPrincessTippi2BcDescEn[58] = 
    "She's wearing a\015fish hat on her head.\015It's her a"
    "lter ego.\000";

char kPrincessTippi2BcDescEnPad[2] = 
    "\000\000";

char kKosmo1BcNameEn[10] = 
    "#7  Kosmo\000";

char kKosmo1BcNameEnPad[2] = 
    "\000\000";

char kKosmo1BcTaglineEn[43] = 
    "I just love a ray gun! Rzzzzzz! Take that!\000";

char kKosmo1BcTaglineEnPad[1] = 
    "\000";

char kKosmo1BcDescEn[88] = 
    "He's from the Area 21 Galaxy.\015He always shoots h"
    "is ray gun\015when he first meets someone.\000";

char kKosmo2BcNameEn[10] = 
    "#8  Kosmo\000";

char kKosmo2BcNameEnPad[2] = 
    "\000\000";

char kKosmo2BcTaglineEn[52] = 
    "I'm so cool strumming my ukelele in my Aloha shi"
    "rt!\000";

char kKosmo2BcDescEn[74] = 
    "Kosmo's seriously into fashion\015now because he's "
    "looking\015for a girlfriend.\000";

char kKosmo2BcDescEnPad[2] = 
    "\000\000";

char kSirWaddlelot1BcNameEn[18] = 
    "#9  Sir Waddlelot\000";

char kSirWaddlelot1BcNameEnPad[2] = 
    "\000\000";

char kSirWaddlelot1BcTaglineEn[45] = 
    "I'm a wind-up robot, so I stop moving a lot.\000";

char kSirWaddlelot1BcTaglineEnPad[3] = 
    "\000\000\000";

char kSirWaddlelot1BcDescEn[60] = 
    "Dropsie invented this special\015Sir Waddlelot Span"
    "ner-Hammer.\000";

char kSirWaddlelot2BcNameEn[19] = 
    "#10  Sir Waddlelot\000";

char kSirWaddlelot2BcNameEnPad[1] = 
    "\000";

char kSirWaddlelot2BcTaglineEn[51] = 
    "Please wind my spring gently, or it might break."
    "..\000";

char kSirWaddlelot2BcTaglineEnPad[1] = 
    "\000";

char kSirWaddlelot2BcDescEn[74] = 
    "He's a penguin but he'll\015get rusty if he swims.\015"
    "He's a Fish Hammer model.\000";

char kSirWaddlelot2BcDescEnPad[2] = 
    "\000\000";

char kSparkyWhoosh1BcNameEn[21] = 
    "#11  Sparky & Whoosh\000";

char kSparkyWhoosh1BcNameEnPad[3] = 
    "\000\000\000";

char kSparkyWhoosh1BcTaglineEn[43] = 
    "Games are our life! But we're not alive...\000";

char kSparkyWhoosh1BcTaglineEnPad[1] = 
    "\000";

char kSparkyWhoosh1BcDescEn[96] = 
    "Big-time gamers from the under-\015world. Sparky's "
    "an Action game\015expert and Whoosh is an RPG ace.\000";

char kSparkyWhoosh2BcNameEn[21] = 
    "#12  Sparky & Whoosh\000";

char kSparkyWhoosh2BcNameEnPad[3] = 
    "\000\000\000";

char kSparkyWhoosh2BcTaglineEn[51] = 
    "We can't live without games - but we're not aliv"
    "e!\000";

char kSparkyWhoosh2BcTaglineEnPad[1] = 
    "\000";

char kSparkyWhoosh2BcDescEn[87] = 
    "It's tough playing Frolf and\015videogames at the s"
    "ame time.\015Can't wait for a Frolf game!\000";

char kSparkyWhoosh2BcDescEnPad[1] = 
    "\000";

char kLunk1BcNameEn[10] = 
    "#13  Lunk\000";

char kLunk1BcNameEnPad[2] = 
    "\000\000";

char kLunk1BcTaglineEn[52] = 
    "Me love surprising people. Rrrarr! ...Gotcha, hu"
    "h\?!\000";

char kLunk1BcDescEn[71] = 
    "The big rock dude from\015Planet Rock-N-Roll is\015str"
    "ong but really gentle!\000";

char kLunk1BcDescEnPad[1] = 
    "\000";

char kLunk2BcNameEn[10] = 
    "#14  Lunk\000";

char kLunk2BcNameEnPad[2] = 
    "\000\000";

char kLunk2BcTaglineEn[39] = 
    "Me even make disguise to surprise you.\000";

char kLunk2BcTaglineEnPad[1] = 
    "\000";

char kLunk2BcDescEn[89] = 
    "He looks tough, but he knits\015toy animals for fun"
    ". He's had\015sore, stiff shoulders lately.\000";

char kLunk2BcDescEnPad[3] = 
    "\000\000\000";

char kPappyBcNameEn[11] = 
    "#15  Pappy\000";

char kPappyBcNameEnPad[1] = 
    "\000";

char kPappyBcTaglineEn[46] = 
    "I'm still tiny even when I'm 10 times bigger.\000";

char kPappyBcTaglineEnPad[2] = 
    "\000\000";

char kPappyBcDescEn[92] = 
    "He's a seed from the Yaka-Yaka\015plant on Planet R"
    "ibbetopia.\015He's cranky, but he's generous. \000";

char kPepePappyPapooBcNameEn[25] = 
    "#16  Pepe, Pappy & Papoo\000";

char kPepePappyPapooBcNameEnPad[3] = 
    "\000\000\000";

char kPepePappyPapooBcTaglineEn[48] = 
    "When you have all 3 colors, we're pretty tough.\000";

char kPepePappyPapooBcDescEn[93] = 
    "Three seed brothers - pink seed\015Papoo is the mid"
    "dle kid, and\015blue seed Pepe is the youngest.\000";

char kPepePappyPapooBcDescEnPad[3] = 
    "\000\000\000";

char kGumbahGooBcNameEn[16] = 
    "#17  Gumbah-Goo\000";

char kGumbahGooBcTaglineEn[49] = 
    "I'm the Ribbit King! My true identity is secret!"
    "\000";

char kGumbahGooBcTaglineEnPad[3] = 
    "\000\000\000";

char kGumbahGooBcDescEn[65] = 
    "Is he great at Frolf because\015he can dispense all"
    " kinds of\015items\?\000";

char kGumbahGooBcDescEnPad[3] = 
    "\000\000\000";

char kBubbleBcNameEn[12] = 
    "#18  Bubble\000";

char kBubbleBcTaglineEn[30] = 
    "Let's get the biggest bubble!\000";

char kBubbleBcTaglineEnPad[2] = 
    "\000\000";

char kBubbleBcDescEn[88] = 
    "When it rains on Planet Soap,\015these mysterious b"
    "ubbles\015come to life, one after another.\000";

char kFlyBcNameEn[9] = 
    "#19  Fly\000";

char kFlyBcNameEnPad[3] = 
    "\000\000\000";

char kFlyBcTaglineEn[49] = 
    "Frogs love them. Keep feeding them to the frogs!"
    "\000";

char kFlyBcTaglineEnPad[3] = 
    "\000\000\000";

char kFlyBcDescEn[95] = 
    "Gold and Poison Flies are very\015different. When t"
    "hey fly around\015a dirt clod, you can score BIG!\000";

char kFlyBcDescEnPad[1] = 
    "\000";

char kSpiderWebBcNameEn[18] = 
    "#20  Spider & Web\000";

char kSpiderWebBcNameEnPad[2] = 
    "\000\000";

char kSpiderWebBcTaglineEn[34] = 
    "It's just like a frog trampoline.\000";

char kSpiderWebBcTaglineEnPad[2] = 
    "\000\000";

char kSpiderWebBcDescEn[78] = 
    "He's no ordinary spider -\015he's an alien spider!\015"
    "He just loves to catch frogs.\000";

char kSpiderWebBcDescEnPad[2] = 
    "\000\000";

char kSnakeBcNameEn[11] = 
    "#21  Snake\000";

char kSnakeBcNameEnPad[1] = 
    "\000";

char kSnakeBcTaglineEn[46] = 
    "When he bites, shake the C stick to get away!\000";

char kSnakeBcTaglineEnPad[2] = 
    "\000\000";

char kSnakeBcDescEn[56] = 
    "He's an alien snake who's got\015a big appetite for"
    " frogs.\000";

char kDinoBirdBcNameEn[15] = 
    "#22  Dino-Bird\000";

char kDinoBirdBcNameEnPad[1] = 
    "\000";

char kDinoBirdBcTaglineEn[50] = 
    "Use the egg as a landmark when climbing the hill"
    ".\000";

char kDinoBirdBcTaglineEnPad[2] = 
    "\000\000";

char kDinoBirdBcDescEn[71] = 
    "He's an ancient dinosaur\015Dropsie brought to life"
    "\015with hi-tech science.\000";

char kDinoBirdBcDescEnPad[1] = 
    "\000";

char kFrogLauncherBcNameEn[19] = 
    "#23  Frog Launcher\000";

char kFrogLauncherBcNameEnPad[1] = 
    "\000";

char kFrogLauncherBcTaglineEn[29] = 
    "Chomp! Launch! And fly away!\000";

char kFrogLauncherBcTaglineEnPad[3] = 
    "\000\000\000";

char kFrogLauncherBcDescEn[78] = 
    "He's a cleaning robot on\015Planet Techtron. He blo"
    "ws\015trash out of his rear end.\000";

char kFrogLauncherBcDescEnPad[2] = 
    "\000\000";

char kSalamanderBcNameEn[16] = 
    "#24  Salamander\000";

char kSalamanderBcTaglineEn[47] = 
    "I suddenly come out of the water and bite you!\000";

char kSalamanderBcTaglineEnPad[1] = 
    "\000";

char kSalamanderBcDescEn[89] = 
    "Lives in a pond on Planet\015Ribbetopia. He bites f"
    "rogs but\015spits them out. They taste bad!\000";

char kSalamanderBcDescEnPad[3] = 
    "\000\000\000";

char kBlizzardMonsterBcNameEn[22] = 
    "#25  Blizzard Monster\000";

char kBlizzardMonsterBcNameEnPad[2] = 
    "\000\000";

char kBlizzardMonsterBcTaglineEn[49] = 
    "I like to spin frogs around and fling them away!"
    "\000";

char kBlizzardMonsterBcTaglineEnPad[3] = 
    "\000\000\000";

char kBlizzardMonsterBcDescEn[82] = 
    "Creatures evolved from a tor-\015nado. They must be"
    " smart\015because they love to read!\000";

char kBlizzardMonsterBcDescEnPad[2] = 
    "\000\000";

char kTinyTeesBcNameEn[15] = 
    "#26  Tiny Tees\000";

char kTinyTeesBcNameEnPad[1] = 
    "\000";

char kTinyTeesBcTaglineEn[49] = 
    "Amazing creatures in Planet Ribbetopia's forest."
    "\000";

char kTinyTeesBcTaglineEnPad[3] = 
    "\000\000\000";

char kTinyTeesBcDescEn[85] = 
    "They gather together and do a\015special ritual to "
    "keep Planet\015Ribbetopia going strong.\000";

char kTinyTeesBcDescEnPad[3] = 
    "\000\000\000";

char kChompBcNameEn[11] = 
    "#27  Chomp\000";

char kChompBcNameEnPad[1] = 
    "\000";

char kChompBcTaglineEn[44] = 
    "Don't be scared. Go ahead - let me eat you!\000";

char kChompBcDescEn[83] = 
    "Touch his lips, and he'll\015devour you in one gulp"
    "... \015but he's a romantic at heart.\000";

char kChompBcDescEnPad[1] = 
    "\000";

char kBlackHoleBcNameEn[16] = 
    "#28  Black Hole\000";

char kBlackHoleBcTaglineEn[37] = 
    "It'll suck you in if you go near it.\000";

char kBlackHoleBcTaglineEnPad[3] = 
    "\000\000\000";

char kBlackHoleBcDescEn[87] = 
    "Two friends floating together\015could get sucked i"
    "n if they're\015too close to one another.\000";

char kBlackHoleBcDescEnPad[1] = 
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

char kWoollyBcDescEnPad[2] = 
    "\000\000";

char kSlimiesBcNameEn[13] = 
    "#30  Slimies\000";

char kSlimiesBcNameEnPad[3] = 
    "\000\000\000";

char kSlimiesBcTaglineEn[48] = 
    "This guy is helpful, lying flat or standing up.\000";

char kSlimiesBcDescEn[85] = 
    "Singing, dancing chewing gum\015made in a lab. It r"
    "an away to\015escape getting chewed-up.\000";

char kSlimiesBcDescEnPad[3] = 
    "\000\000\000";

char kDropsieBcNameEn[13] = 
    "#31  Dropsie\000";

char kDropsieBcNameEnPad[3] = 
    "\000\000\000";

char kDropsieBcTaglineEn[53] = 
    "Have you been to top of Planet Frosticle's mount"
    "ain\?\000";

char kDropsieBcTaglineEnPad[3] = 
    "\000\000\000";

char kDropsieBcDescEn[83] = 
    "A super-smart creature trying\015to turn Planet Rib"
    "betopia\015into a dinosaur paradise. \000";

char kDropsieBcDescEnPad[1] = 
    "\000";

char kBubbleGhostBcNameEn[18] = 
    "#32  Bubble Ghost\000";

char kBubbleGhostBcNameEnPad[2] = 
    "\000\000";

char kBubbleGhostBcTaglineEn[50] = 
    "I'll use bubbles as a bait and...  hee, hee, hee"
    "!\000";

char kBubbleGhostBcTaglineEnPad[2] = 
    "\000\000";

char kBubbleGhostBcDescEn[85] = 
    "Legend has it they're ghosts\015of soldiers from th"
    "e ancient \015wealthy Lavatron Kingdom.\000";

char kBubbleGhostBcDescEnPad[3] = 
    "\000\000\000";

char kSmushyBcNameEn[12] = 
    "#33  Smushy\000";

char kSmushyBcTaglineEn[50] = 
    "Frogs get happy when they're blown up by its gas"
    "!\000";

char kSmushyBcTaglineEnPad[2] = 
    "\000\000";

char kSmushyBcDescEn[69] = 
    "Giant one-eyed mushroom\015first grown on Lavatron\015"
    "for making medicine.\000";

char kSmushyBcDescEnPad[3] = 
    "\000\000\000";

char kUFOBcNameEn[9] = 
    "#34  UFO\000";

char kUFOBcNameEnPad[3] = 
    "\000\000\000";

char kUFOBcTaglineEn[50] = 
    "A mysterious, glowing flying object. Don't touch"
    "!\000";

char kUFOBcTaglineEnPad[2] = 
    "\000\000";

char kUFOBcDescEn[92] = 
    "Kosmo's HyperDrive UFO. It's\015made of super metal"
    ", but if a\015frog touches it, it'll blow up .\000";

char kBubbleTowerBcNameEn[18] = 
    "#35  Bubble Tower\000";

char kBubbleTowerBcNameEnPad[2] = 
    "\000\000";

char kBubbleTowerBcTaglineEn[51] = 
    "A spinning bubble carousel. Would you like a rid"
    "e\?\000";

char kBubbleTowerBcTaglineEnPad[1] = 
    "\000";

char kBubbleTowerBcDescEn[84] = 
    "Might be a giant radar that\015watches over the uni"
    "verse\015and protects Planet Techtron.\000";

char kCloudBcNameEn[11] = 
    "#36  Cloud\000";

char kCloudBcNameEnPad[1] = 
    "\000";

char kCloudBcTaglineEn[53] = 
    "It floats around and gets in the way. Friend or "
    "foe\?\000";

char kCloudBcTaglineEnPad[3] = 
    "\000\000\000";

char kCloudBcDescEn[94] = 
    "It's not a cloud - it's really an\015alien who love"
    "s Frolf. He's\015watching Frolf from high above.\000";

char kCloudBcDescEnPad[2] = 
    "\000\000";

char kFrozoBcNameEn[11] = 
    "#37  Frozo\000";

char kFrozoBcNameEnPad[1] = 
    "\000";

char kFrozoBcTaglineEn[45] = 
    "One swing of his club makes the earth shake!\000";

char kFrozoBcTaglineEnPad[3] = 
    "\000\000\000";

char kFrozoBcDescEn[93] = 
    "A giant from Planet Frosticle.\015Dropsies dislike "
    "him because\015he keeps attacking their colony.\000";

char kFrozoBcDescEnPad[3] = 
    "\000\000\000";

char kFlyingWhaleBcNameEn[18] = 
    "#38  Flying Whale\000";

char kFlyingWhaleBcNameEnPad[2] = 
    "\000\000";

char kFlyingWhaleBcTaglineEn[48] = 
    "2 types of whale icons! How many whales in all\?\000";

char kFlyingWhaleBcDescEn[89] = 
    "You can find him living near\015a big waterfall. Co"
    "unt on him\015if you need to travel by air.\000";

char kFlyingWhaleBcDescEnPad[3] = 
    "\000\000\000";

char kBombBcNameEn[10] = 
    "#39  Bomb\000";

char kBombBcNameEnPad[2] = 
    "\000\000";

char kBombBcTaglineEn[41] = 
    "First it puffs up, and then it blows up!\000";

char kBombBcTaglineEnPad[3] = 
    "\000\000\000";

char kBombBcDescEn[82] = 
    "Not only a bomb, but a robot\015too. It puts itself"
    " back\015together after it blows up.\000";

char kBombBcDescEnPad[2] = 
    "\000\000";

char kClodBcNameEn[10] = 
    "#40  Clod\000";

char kClodBcNameEnPad[2] = 
    "\000\000";

char kClodBcTaglineEn[45] = 
    "Look out for pot-holes! You'll get squished!\000";

char kClodBcTaglineEnPad[3] = 
    "\000\000\000";

char kClodBcDescEn[77] = 
    "It looks scary, but it's\015actually very silly and"
    " raps\015like a stand-up comic.\000";

char kClodBcDescEnPad[3] = 
    "\000\000\000";

char kSluggyBcNameEn[12] = 
    "#41  Sluggy\000";

char kSluggyBcTaglineEn[45] = 
    "Practice by yourself to get better at Frolf!\000";

char kSluggyBcTaglineEnPad[3] = 
    "\000\000\000";

char kSluggyBcDescEn[83] = 
    "A very strange Frolf referee\015and tour guide. Bel"
    "ieve\015it or not, he has three kids!\000";

char kSluggyBcDescEnPad[1] = 
    "\000";

char kKingBcNameEn[10] = 
    "#42  King\000";

char kKingBcNameEnPad[2] = 
    "\000\000";

/* CONFIRMED (2026-09-05, user): the King's own bio-card "catchphrase"
 * field, deliberately phrased as a save-game prompt - an in-character
 * joke, since saving the game is done by calling the King on your
 * in-game phone. Still an unusually meta line for a bio card, but not a
 * random non-sequitur once you know that mechanic. */
char kKingBcTaglineEn[46] =
    "Do you want to save the history of your life\?\000";

char kKingBcTaglineEnPad[2] = 
    "\000\000";

char kKingBcDescEn[90] = 
    "King of Planet Hippitron. He\015may look dignified,"
    " but he's\015always whining about something!\000";

char kKingBcDescEnPad[2] = 
    "\000\000";

char kChamberlainsBcNameEn[18] = 
    "#43  Chamberlains\000";

char kChamberlainsBcNameEnPad[2] = 
    "\000\000";

char kChamberlainsBcTaglineEn[52] = 
    "Remember - losing is sometimes the best way to w"
    "in.\000";

char kChamberlainsBcDescEn[82] = 
    "They're King Hippity-Hop's\015attendants. It's a lo"
    "t of work -\015with very little pay!\000";

char kChamberlainsBcDescEnPad[2] = 
    "\000\000";

char kCaptainOinkaBcNameEn[19] = 
    "#44  Captain Oinka\000";

char kCaptainOinkaBcNameEnPad[1] = 
    "\000";

char kCaptainOinkaBcTaglineEn[52] = 
    "Stay in the tournament to get really good at Fro"
    "lf!\000";

char kCaptainOinkaBcDescEn[89] = 
    "The rough, tough King of\015Planet Oinka-Tron. He l"
    "oves to\015collect videogame Hints & Clues.\000";

char kCaptainOinkaBcDescEnPad[3] = 
    "\000\000\000";

char kSnorkBcNameEn[11] = 
    "#45  Snork\000";

char kSnorkBcNameEnPad[1] = 
    "\000";

char kSnorkBcTaglineEn[41] = 
    "Keep playing the games and keep winning!\000";

char kSnorkBcTaglineEnPad[3] = 
    "\000\000\000";

char kSnorkBcDescEn[84] = 
    "He's no good at games but\015plays 'em every day to"
    " get\015Hints & Clues for Capt. Oinka.\000";

char kSkitter2BcNameEn[13] = 
    "#46  Skitter\000";

char kSkitter2BcNameEnPad[3] = 
    "\000\000\000";

char kSkitter2BcTaglineEn[50] = 
    "Choosing the right frog for Frolf is a key skill"
    ".\000";

char kSkitter2BcTaglineEnPad[2] = 
    "\000\000";

char kSkitter2BcDescEn[80] = 
    "He was part of the cheap\015Frolf Kit bought by pen"
    "ny-\015pinching King Hippity-Hop. \000";

char kBlasterIIBcNameEn[16] = 
    "#47  Blaster II\000";

char kBlasterIIBcTaglineEn[51] = 
    "Let's fly to different planets and practice alon"
    "e.\000";

char kBlasterIIBcTaglineEnPad[1] = 
    "\000";

char kBlasterIIBcDescEn[91] = 
    "Scooter's spaceship. It flies\015at twice the speed"
    " of light\015and uses water & sugar for fuel.\000";

char kBlasterIIBcDescEnPad[1] = 
    "\000";

char kVendOMaticBcNameEn[18] = 
    "#48  Vend-o-matic\000";

char kVendOMaticBcNameEnPad[2] = 
    "\000\000";

char kVendOMaticBcTaglineEn[38] = 
    "Always great doing business with you.\000";

char kVendOMaticBcTaglineEnPad[2] = 
    "\000\000";

char kVendOMaticBcDescEn[93] = 
    "Its items are made out of bait\015and medicine. The"
    " bait's made\015from ground flies. Gross, huh\?!\000";

char kVendOMaticBcDescEnPad[3] = 
    "\000\000\000";

char kFUVBcNameEn[9] = 
    "#49  FUV\000";

char kFUVBcNameEnPad[3] = 
    "\000\000\000";

char kFUVBcTaglineEn[51] = 
    "Maybe play with a gumball machine if you're bore"
    "d\?\000";

char kFUVBcTaglineEnPad[1] = 
    "\000";

char kFUVBcDescEn[89] = 
    "It takes Frolf players to the\015courses, but no on"
    "e uses it.\015Maybe the guide is too weird\?\000";

char kFUVBcDescEnPad[3] = 
    "\000\000\000";

char kTheFrolfCupBcNameEn[19] = 
    "#50  The Frolf Cup\000";

char kTheFrolfCupBcNameEnPad[1] = 
    "\000";

char kTheFrolfCupBcTaglineEn[47] = 
    "Super-Ribbinite isn't the only thing you win. \000";

char kTheFrolfCupBcTaglineEnPad[1] = 
    "\000";

char kTheFrolfCupBcDescEn[85] = 
    "A Ribbinite-plated trophy,\015worth 100 million Rib"
    "bits.\015Sluggy polished it to a shine.\000";

char kTheFrolfCupBcDescEnPad[3] = 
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

char kPrincessTippi1BcNameEsPad[1] = 
    "\000";

char kPrincessTippi1BcTaglineEs[44] = 
    "\277Podr\341s con una chica tan guapa como yo\?\000\000\000\000";

char kPrincessTippi1BcDescEs[80] = 
    "Mi verdadero nombre es \015Anastasia, princesa de \015"
    "Tippy Toenail. Ay, qu\351 mareo...\000";

char kPrincessTippi2BcNameEs[19] = 
    "#6  Princesa Tippi\000";

char kPrincessTippi2BcNameEsPad[1] = 
    "\000";

char kPrincessTippi2BcTaglineEs[48] = 
    "\241Mira mi s\372per-disparo \"Chica guapa\"! Oooh..\000\000\000\000";

char kPrincessTippi2BcDescEs[55] = 
    "Lleva un sombrero con \015forma de pez. Es su \015alte"
    "r ego.\000";

char kPrincessTippi2BcDescEsPad[1] = 
    "\000";

char kKosmo1BcNameEs[10] = 
    "#7  Kosmo\000";

char kKosmo1BcNameEsPad[2] = 
    "\000\000";

char kKosmo1BcTaglineEs[52] = 
    "\241Me encantan las pistolas de rayos! \241Rzzz! \241Toma"
    "!\000\000\000";

char kKosmo1BcDescEs[88] = 
    "Viene de la Galaxia \301rea 21. \015Cuando conoce a al"
    "guien, \015dispara su pistola de rayos.\000\000\000\000";

char kKosmo2BcNameEs[10] = 
    "#8  Kosmo\000";

char kKosmo2BcNameEsPad[2] = 
    "\000\000";

char kKosmo2BcTaglineEs[52] = 
    "\241Qu\351 guapo con mi ukelele con mi camisa hawaiana"
    "!\000\000\000";

char kKosmo2BcDescEs[56] = 
    "Kosmo va a la \372ltima \015moda porque anda \015buscando"
    " novia.\000";

char kSirWaddlelot1BcNameEs[18] = 
    "#9  Sir Waddlelot\000";

char kSirWaddlelot1BcNameEsPad[2] = 
    "\000\000";

char kSirWaddlelot1BcTaglineEs[42] = 
    "Funciono a cuerda, por eso me paro tanto.\000";

char kSirWaddlelot1BcTaglineEsPad[2] = 
    "\000\000";

char kSirWaddlelot1BcDescEs[56] = 
    "Dropsie invent\363 este martillo \015especial Sir Wadd"
    "lelot.\000\000";

char kSirWaddlelot2BcNameEs[19] = 
    "#10  Sir Waddlelot\000";

char kSirWaddlelot2BcNameEsPad[1] = 
    "\000";

char kSirWaddlelot2BcTaglineEs[47] = 
    "Dame cuerda con cuidado, que si no me rompo...\000";

char kSirWaddlelot2BcTaglineEsPad[1] = 
    "\000";

char kSirWaddlelot2BcDescEs[72] = 
    "Es un ping\374ino, pero se oxida \015al nadar. Es un m"
    "odelo de \015Pez martillo.\000";

char kSparkyWhoosh1BcNameEs[21] = 
    "#11  Sparky y Whoosh\000";

char kSparkyWhoosh1BcNameEsPad[3] = 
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

char kSparkyWhoosh2BcNameEsPad[3] = 
    "\000\000\000";

char kSparkyWhoosh2BcTaglineEs[52] = 
    "No podemos vivir sin jugar. \241Pero no estamos viv"
    "os!\000";

char kSparkyWhoosh2BcDescEs[96] = 
    "Es muy dif\355cil jugar al Frolf \015 y a los videojue"
    "gos a la vez. \015\241Qu\351 ganas de jugar al Frolf!\000\000\000\000";

char kLunk1BcNameEs[10] = 
    "#13  Lunk\000";

char kLunk1BcNameEsPad[2] = 
    "\000\000";

char kLunk1BcTaglineEs[52] = 
    "Me gustan las sorpresas... \241Rrarr! Te pill\351, \277no"
    "\?\000\000\000";

char kLunk1BcDescEs[84] = 
    "Este gigantesco habitante \015del planeta Rock-N-Ro"
    "ll parece \015duro pero es muy amable.\000";

char kLunk2BcNameEs[10] = 
    "#14  Lunk\000";

char kLunk2BcNameEsPad[2] = 
    "\000\000";

char kLunk2BcTaglineEs[45] = 
    " Yo, incluso, me disfrazo para sorprenderte.\000";

char kLunk2BcTaglineEsPad[3] = 
    "\000\000\000";

char kLunk2BcDescEs[96] = 
    "Parece muy duro, pero su hobby \015es fabricar pelu"
    "ches. Sufre de \015dolor de hombros \372ltimamente.\000\000\000";

char kPappyBcNameEs[11] = 
    "#15  Pappy\000";

char kPappyBcNameEsPad[1] = 
    "\000";

char kPappyBcTaglineEs[52] = 
    "Soy peque\361ito hasta cuando soy 10 veces m\341s gran"
    "de.\000";

char kPappyBcDescEs[86] = 
    "Es una semilla de la planta \015Yaka-Yaka de Ribbat"
    "opia. Es \015un poco raro pero generoso.\000";

char kPappyBcDescEsPad[2] = 
    "\000\000";

char kPepePappyPapooBcNameEs[24] = 
    "#16  Pepe, Pappy, Papoo\000";

char kPepePappyPapooBcTaglineEs[46] = 
    "Cuando tienes los 3 colores, somos muy duros.\000";

char kPepePappyPapooBcTaglineEsPad[2] = 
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

char kBubbleBcNameEsPad[2] = 
    "\000\000";

char kBubbleBcTaglineEs[44] = 
    "\241A ver qui\351n hace la burbuja m\341s grande!\000\000\000\000";

char kBubbleBcDescEs[88] = 
    "Cuando llueve en el Planeta \015Jab\363n, las burbujas"
    " misteriosas \015nacen una detr\341s de otra.\000";

char kFlyBcNameEs[11] = 
    "#19  Mosca\000";

char kFlyBcNameEsPad[1] = 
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

char kSnakeBcNameEsPad[1] = 
    "\000";

char kSnakeBcTaglineEs[45] = 
    "Si te muerde, mueve el Stick C para escapar.\000";

char kSnakeBcTaglineEsPad[3] = 
    "\000\000\000";

char kSnakeBcDescEs[44] = 
    "Serpiente extraterrestre \015que devora ranas.\000";

char kDinoBirdBcNameEs[15] = 
    "#22  Dino-Bird\000";

char kDinoBirdBcNameEsPad[1] = 
    "\000";

char kDinoBirdBcTaglineEs[48] = 
    "Usa el huevo como marca cuando subas la colina.\000";

char kDinoBirdBcDescEs[76] = 
    "Dinosaurio del pasado. Dropsie \015le dio vida en u"
    "n experimento \015cient\355fico.\000\000";

char kFrogLauncherBcNameEs[17] = 
    "#23  Lanzarranas\000";

char kFrogLauncherBcNameEsPad[3] = 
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

char kSalamanderBcDescEsPad[1] = 
    "\000";

char kBlizzardMonsterBcNameEs[23] = 
    "#25  Monstruo Ventisca\000";

char kBlizzardMonsterBcNameEsPad[1] = 
    "\000";

char kBlizzardMonsterBcTaglineEs[36] = 
    "\241Me gusta lanzar a las ranas lejos!\000";

char kBlizzardMonsterBcDescEs[82] = 
    "Criaturas procedentes de un \015tornado. Deben de s"
    "er muy \015listas porque leen mucho.\000";

char kBlizzardMonsterBcDescEsPad[2] = 
    "\000\000";

char kTinyTeesBcNameEs[15] = 
    "#26  Mini-tees\000";

char kTinyTeesBcNameEsPad[1] = 
    "\000";

char kTinyTeesBcTaglineEs[48] = 
    "Criaturas incre\355bles del bosque de Ribbetopia.\000\000";

char kTinyTeesBcDescEs[76] = 
    "Se re\372nen y celebran un \015ritual para preservar l"
    "a \015fuerza de Ribbetopia.\000\000\000\000";

char kChompBcNameEs[11] = 
    "#27  Chomp\000";

char kChompBcNameEsPad[1] = 
    "\000";

char kChompBcTaglineEs[44] = 
    "No tengas miedo. \241Ven que te coma un poco!\000\000";

char kChompBcDescEs[80] = 
    "Toca sus labios y te comer\341 \015de un trago. Pero e"
    "n el fondo \015es un sentimental.\000\000";

char kBlackHoleBcNameEs[19] = 
    "#28  Agujero negro\000";

char kBlackHoleBcNameEsPad[1] = 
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

char kSlimiesBcNameEsPad[3] = 
    "\000\000\000";

char kSlimiesBcTaglineEs[40] = 
    "Te ser\341 de utilidad, tumbado o de pie.\000\000";

char kSlimiesBcDescEs[92] = 
    "Un chicle de laboratorio que \015canta y baila. Se "
    "escap\363 porque \015no quiere que le mastiquen.\000\000";

char kDropsieBcNameEs[13] = 
    "#31  Dropsie\000";

char kDropsieBcNameEsPad[3] = 
    "\000\000\000";

char kDropsieBcTaglineEs[52] = 
    "\277Has subido a la cima de la monta\361a de Frosticle"
    "\?\000\000\000";

char kDropsieBcDescEs[92] = 
    "Criatura s\372per inteligente que \015quiere convertir"
    " Ribbetopia en \015un para\355so de dinosaurios.\000\000";

char kBubbleGhostBcNameEs[22] = 
    "#32  Fantasma burbuja\000";

char kBubbleGhostBcNameEsPad[2] = 
    "\000\000";

char kBubbleGhostBcTaglineEs[38] = 
    "Uso burbujas de cebo y... Je, je, je.\000";

char kBubbleGhostBcTaglineEsPad[2] = 
    "\000\000";

char kBubbleGhostBcDescEs[84] = 
    "Una leyenda dice que son \015espectros o soldados d"
    "el \015viejo y rico reino de Lavatron.\000";

char kSmushyBcNameEs[12] = 
    "#33  Smushy\000";

char kSmushyBcTaglineEs[51] = 
    "Las ranas se alegran cuando se hinchan con su ga"
    "s.\000";

char kSmushyBcTaglineEsPad[1] = 
    "\000";

char kSmushyBcDescEs[76] = 
    "Champi\361\363n gigante de un ojo.\015Fue creado en Lavat"
    "ron con fines \015medicinales.\000";

char kUFOBcNameEs[10] = 
    "#34  OVNI\000";

char kUFOBcNameEsPad[2] = 
    "\000\000";

char kUFOBcTaglineEs[52] = 
    "Misterioso objeto brillante que vuela. \241No toque"
    "s!\000\000";

char kUFOBcDescEs[96] = 
    "El Ovni hiperveloz de Kosmo. \015Est\341 hecho de s\372pe"
    "r metal, pero \015explotar\341 si una rana lo toca.\000\000\000";

char kBubbleTowerBcNameEs[19] = 
    "#35  Torre burbuja\000";

char kBubbleTowerBcNameEsPad[1] = 
    "\000";

char kBubbleTowerBcTaglineEs[44] = 
    "Un carrusel hecho de burbujas. \277Te subes\?\000\000\000";

char kBubbleTowerBcDescEs[84] = 
    "Podr\355a ser un radar gigante que \015vigila el unive"
    "rso y protege \015al planeta Techtron.\000";

char kCloudBcNameEs[10] = 
    "#36  Nube\000";

char kCloudBcNameEsPad[2] = 
    "\000\000";

char kCloudBcTaglineEs[44] = 
    "Anda por ah\355 flotando. \277Es bueno o malo\?\000\000\000\000";

char kCloudBcDescEs[95] = 
    "No es una nube de verdad; es \015un alien al que le"
    " encanta ver \015torneos de Frolf desde el cielo.\000";

char kCloudBcDescEsPad[1] = 
    "\000";

char kFrozoBcNameEs[11] = 
    "#37  Frozo\000";

char kFrozoBcNameEsPad[1] = 
    "\000";

char kFrozoBcTaglineEs[50] = 
    "Hace temblar la tierra con un solo golpe de maza"
    ".\000";

char kFrozoBcTaglineEsPad[2] = 
    "\000\000";

char kFrozoBcDescEs[94] = 
    "Gigante del Planeta Frosticle. \015A Dropsies no le"
    " gusta porque \015ataca su colonia sin descanso.\000";

char kFrozoBcDescEsPad[2] = 
    "\000\000";

char kFlyingWhaleBcNameEs[13] = 
    "#38  Ballena\000";

char kFlyingWhaleBcNameEsPad[3] = 
    "\000\000\000";

char kFlyingWhaleBcTaglineEs[56] = 
    "2 tipos de iconos de ballena. \277Cu\341ntas ballenas "
    "hay\?\000\000\000\000";

char kFlyingWhaleBcDescEs[88] = 
    "Le encontrar\341s cerca de una \015catarata. Cuenta co"
    "n \351l si \015tienes que viajar por aire.\000\000\000\000";

char kBombBcNameEs[11] = 
    "#39  Bomba\000";

char kBombBcNameEsPad[1] = 
    "\000";

char kBombBcTaglineEs[29] = 
    "Se hincha, y luego revienta.\000";

char kBombBcTaglineEsPad[3] = 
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

char kKingBcNameEsPad[3] = 
    "\000\000\000";

char kKingBcTaglineEs[44] = 
    "\277Quieres guardar la historia de tu vida\?\000\000\000\000";

char kKingBcDescEs[88] = 
    "El Rey del planeta Hippitron. \015Ser\341 muy digno, p"
    "ero se pasa \015todo el d\355a quej\341ndose.\000\000\000\000";

char kChamberlainsBcNameEs[17] = 
    "#43  Chambelanes\000";

char kChamberlainsBcNameEsPad[3] = 
    "\000\000\000";

char kChamberlainsBcTaglineEs[50] = 
    "Recuerda que a veces perder es la mejor victoria"
    ".\000";

char kChamberlainsBcTaglineEsPad[2] = 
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

char kCaptainOinkaBcDescEsPad[3] = 
    "\000\000\000";

char kSnorkBcNameEs[11] = 
    "#45  Snork\000";

char kSnorkBcNameEsPad[1] = 
    "\000";

char kSnorkBcTaglineEs[32] = 
    "\241Sigue jugando y sigue ganando!\000";

char kSnorkBcDescEs[88] = 
    "No le gusta jugar pero tiene \015que hacerlo para c"
    "onseguirle \015trucos al Capit\341n Oinka. \000\000\000";

char kSkitter2BcNameEs[13] = 
    "#46  Skitter\000";

char kSkitter2BcNameEsPad[3] = 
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

char kVendOMaticBcNameEsPad[2] = 
    "\000\000";

char kVendOMaticBcTaglineEs[42] = 
    "Siempre haciendo buenos negocios contigo.\000";

char kVendOMaticBcTaglineEsPad[2] = 
    "\000\000";

char kVendOMaticBcDescEs[96] = 
    "Sus objetos hechos de cebo y \015medicinas. El cebo"
    " est\341 hecho de \015moscas muertas. Qu\351 asco, \277no\?\000\000";

char kFUVBcNameEs[9] = 
    "#49  FUV\000";

char kFUVBcNameEsPad[3] = 
    "\000\000\000";

char kFUVBcTaglineEs[56] = 
    "Si te aburres puedes jugar con una m\341quina de ch"
    "icles.\000\000";

char kFUVBcDescEs[92] = 
    "Lleva a los frolfistas a los \015cursos, pero nadie"
    " lo usa. \015\277Ser\341 que el gu\355a es muy raro\?\000\000\000\000";

char kTheFrolfCupBcNameEs[19] = 
    "#50  La copa Frolf\000";

char kTheFrolfCupBcNameEsPad[1] = 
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

char kPanPan1BcTaglineFrPad[3] = 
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

char kPanPan2BcDescFrPad[3] = 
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

char kKosmo1BcNameFrPad[2] = 
    "\000\000";

char kKosmo1BcTaglineFr[52] = 
    "J'adore les pistolets laser ! Ziiip ! Prends \347a "
    "!\000\000\000";

char kKosmo1BcDescFr[92] = 
    "Il vient de la galaxie de la \015zone 21. Il tire t"
    "oujours son \015pistolet pour se pr\351senter.\000\000\000\000";

char kKosmo2BcNameFr[10] = 
    "#8  Kosmo\000";

char kKosmo2BcNameFrPad[2] = 
    "\000\000";

char kKosmo2BcTaglineFr[56] = 
    "Je suis cool avec mon banjo et ma chemise \340 fleu"
    "rs !\000\000\000\000";

char kKosmo2BcDescFr[68] = 
    "Kosmo suit la mode de tr\350s \015pr\350s depuis qu'il ch"
    "erche \015une fianc\351e.\000";

char kSirWaddlelot1BcNameFr[23] = 
    "#9  Chevalier Dandelot\000";

char kSirWaddlelot1BcNameFrPad[1] = 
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

char kSirWaddlelot2BcDescFrPad[3] = 
    "\000\000\000";

char kSparkyWhoosh1BcNameFr[21] = 
    "#11  Sparky & Whoosh\000";

char kSparkyWhoosh1BcNameFrPad[3] = 
    "\000\000\000";

char kSparkyWhoosh1BcTaglineFr[53] = 
    "Les jeux sont notre vie ! Mais on n'est pas en v"
    "ie !\000";

char kSparkyWhoosh1BcTaglineFrPad[3] = 
    "\000\000\000";

char kSparkyWhoosh1BcDescFr[72] = 
    "Ce sont des fans de jeux \015vid\351o qui viennent d'u"
    "n \015monde souterrain.\000\000\000\000";

char kSparkyWhoosh2BcNameFr[21] = 
    "#12  Sparky & Whoosh\000";

char kSparkyWhoosh2BcNameFrPad[3] = 
    "\000\000\000";

char kSparkyWhoosh2BcTaglineFr[56] = 
    "Sans jeux, on meurt, mais on n'est m\352me pas en v"
    "ie !\000\000\000\000";

char kSparkyWhoosh2BcDescFr[96] = 
    "C'est dur de jouer au Grolf et \015aux jeux vid\351o e"
    "n m\352me temps. \015J'ai envie de jouer au Grolf !\000\000\000";

char kLunk1BcNameFr[10] = 
    "#13  Lunk\000";

char kLunk1BcNameFrPad[2] = 
    "\000\000";

char kLunk1BcTaglineFr[53] = 
    "Moi aime faire surprise. Rrarr ! Moi t'ai eu, he"
    "in \?\000";

char kLunk1BcTaglineFrPad[3] = 
    "\000\000\000";

char kLunk1BcDescFr[84] = 
    "Il arrive direct de la plan\350te \015Rock'n'Roll. Il "
    "est fort, mais \015aussi tr\350s gentil !\000";

char kLunk2BcNameFr[10] = 
    "#14  Lunk\000";

char kLunk2BcNameFrPad[2] = 
    "\000\000";

char kLunk2BcTaglineFr[52] = 
    "Moi met des d\351guisements pour faire surprise \340 t"
    "oi.\000";

char kLunk2BcDescFr[75] = 
    "Il a l'air d'un gros dur mais \015comme passe-temps"
    ", il \015tricote des animaux.\000";

char kLunk2BcDescFrPad[1] = 
    "\000";

char kPappyBcNameFr[10] = 
    "#15  Papy\000";

char kPappyBcNameFrPad[2] = 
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

char kPepePappyPapooBcTaglineFrPad[3] = 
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

char kBubbleBcNameFrPad[1] = 
    "\000";

char kBubbleBcTaglineFr[42] = 
    "Il faut trouver la bulle la plus grosse !\000";

char kBubbleBcTaglineFrPad[2] = 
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

char kSpiderWebBcTaglineFrPad[3] = 
    "\000\000\000";

char kSpiderWebBcDescFr[76] = 
    "C'est une araign\351e \015extraterrestre ! Elle adore "
    "\015attraper les grenouilles.\000\000";

char kSnakeBcNameFr[13] = 
    "#21  Serpent\000";

char kSnakeBcNameFrPad[3] = 
    "\000\000\000";

char kSnakeBcTaglineFr[56] = 
    "M\352me s'il te mord, secoue le stick C pour t'enfu"
    "ir !\000\000\000\000";

char kSnakeBcDescFr[80] = 
    "C'est un serpent extraterrestre \015qui a un gros a"
    "pp\351tit pour les \015grenouilles.\000\000\000";

char kDinoBirdBcNameFr[17] = 
    "#22  Dino-oiseau\000";

char kDinoBirdBcNameFrPad[3] = 
    "\000\000\000";

char kDinoBirdBcTaglineFr[56] = 
    "L'\?uf est un point de rep\350re en grimpant la coll"
    "ine.\000\000\000\000";

char kDinoBirdBcDescFr[72] = 
    "C'est un dinosaure que \015Dropsie a ramen\351 \340 la vi"
    "e \015gr\342ce \340 sa science.\000\000";

char kFrogLauncherBcNameFr[23] = 
    "#23  Lance-grenouilles\000";

char kFrogLauncherBcNameFrPad[1] = 
    "\000";

char kFrogLauncherBcTaglineFr[27] = 
    "Chargez ! Lancez ! Volez !\000";

char kFrogLauncherBcTaglineFrPad[1] = 
    "\000";

char kFrogLauncherBcDescFr[92] = 
    "C'est un robot de nettoyage sur \015la plan\350te Tech"
    "tron. Il rejette \015les d\351chets par derri\350re.\000";

char kSalamanderBcNameFr[16] = 
    "#24  Salamandre\000";

char kSalamanderBcTaglineFr[41] = 
    "Je surgis hors de l'eau et je te mords !\000";

char kSalamanderBcTaglineFrPad[3] = 
    "\000\000\000";

char kSalamanderBcDescFr[91] = 
    "Elle vit sur Ribbetopia. Elle \015attrape les greno"
    "uilles mais les \015recrache. C'est pas bon !\000";

char kSalamanderBcDescFrPad[1] = 
    "\000";

char kBlizzardMonsterBcNameFr[22] = 
    "#25  Monstre du froid\000";

char kBlizzardMonsterBcNameFrPad[2] = 
    "\000\000";

char kBlizzardMonsterBcTaglineFr[53] = 
    "J'aime faire tourner les grenouilles et les lanc"
    "er !\000";

char kBlizzardMonsterBcTaglineFrPad[3] = 
    "\000\000\000";

char kBlizzardMonsterBcDescFr[96] = 
    "Cr\351atures sorties d'une tornade. \015Elles doivent "
    "\352tre instruites, \015parce qu'elles adorent lire !\000";

char kTinyTeesBcNameFr[17] = 
    "#26  Petits tees\000";

char kTinyTeesBcNameFrPad[3] = 
    "\000\000\000";

char kTinyTeesBcTaglineFr[52] = 
    "Des cr\351atures incroyables de la plan\350te Ribbetop"
    "ia.\000";

char kTinyTeesBcDescFr[84] = 
    "Ils organisent un rituel sp\351cial \015pour donner de"
    " la force \340 \015la plan\350te Ribbetopia.\000";

char kChompBcNameFr[11] = 
    "#27  Chomp\000";

char kChompBcNameFrPad[1] = 
    "\000";

char kChompBcTaglineFr[43] = 
    "N'aie pas peur, allez, laisse-toi manger !\000";

char kChompBcTaglineFrPad[1] = 
    "\000";

char kChompBcDescFr[96] = 
    "Touche ses l\350vres, et il te \015d\351vorera en une bou"
    "ch\351e. C'est \015quand m\352me un grand romantique.\000\000\000\000";

char kBlackHoleBcNameFr[15] = 
    "#28  Trou noir\000";

char kBlackHoleBcNameFrPad[1] = 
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

char kDropsieBcNameFrPad[3] = 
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

char kSmushyBcTaglineFrPad[3] = 
    "\000\000\000";

char kSmushyBcDescFr[80] = 
    "Champignon cyclope g\351ant, \015cultiv\351 sur Lavatron "
    "pour \015ses vertus m\351dicinales.\000\000\000";

char kUFOBcNameFr[10] = 
    "#34  OVNI\000";

char kUFOBcNameFrPad[2] = 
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

char kCloudBcNameFrPad[1] = 
    "\000";

char kCloudBcTaglineFr[52] = 
    "Il flotte et se met sur ton chemin. Ami ou ennem"
    "i \?\000";

char kCloudBcDescFr[94] = 
    "Ce n'est pas un nuage, c'est un \015extraterrestre "
    "qui adore le \015Grolf. Il le regarde d'en haut.\000";

char kCloudBcDescFrPad[2] = 
    "\000\000";

char kFrozoBcNameFr[11] = 
    "#37  Frozo\000";

char kFrozoBcNameFrPad[1] = 
    "\000";

char kFrozoBcTaglineFr[46] = 
    "Un swing de son club fait trembler la terre !\000";

char kFrozoBcTaglineFrPad[2] = 
    "\000\000";

char kFrozoBcDescFr[79] = 
    "Les Dropsies ne l'aiment pas \015parce qu'il attaqu"
    "e tout le \015temps leur colonie.\000";

char kFrozoBcDescFrPad[1] = 
    "\000";

char kFlyingWhaleBcNameFr[21] = 
    "#38  Baleine volante\000";

char kFlyingWhaleBcNameFrPad[3] = 
    "\000\000\000";

char kFlyingWhaleBcTaglineFr[49] = 
    "2 types d'icones de baleine ! Combien au total \?"
    "\000";

char kFlyingWhaleBcTaglineFrPad[3] = 
    "\000\000\000";

char kFlyingWhaleBcDescFr[92] = 
    "Tu la trouveras pr\350s d'une \015grande chute d'eau. "
    "Compte sur \015elle pour les voyages a\351riens.\000\000";

char kBombBcNameFr[11] = 
    "#39  Bombe\000";

char kBombBcNameFrPad[1] = 
    "\000";

char kBombBcTaglineFr[42] = 
    "D'abord elle fume, ensuite elle explose !\000";

char kBombBcTaglineFrPad[2] = 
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

char kKingBcNameFrPad[3] = 
    "\000\000\000";

char kKingBcTaglineFr[32] = 
    "Veux-tu perp\351tuer ta lign\351e \?\000\000\000";

char kKingBcDescFr[93] = 
    "Le roi de Ribbitron. Il a l'air \015majestueux, mai"
    "s il est toujours \015en train de pleurnicher !\000";

char kKingBcDescFrPad[3] = 
    "\000\000\000";

char kChamberlainsBcNameFr[18] = 
    "#43  Chamberlains\000";

char kChamberlainsBcNameFrPad[2] = 
    "\000\000";

char kChamberlainsBcTaglineFr[48] = 
    "Perdre est parfois le meilleur moyen de gagner.\000";

char kChamberlainsBcDescFr[96] = 
    "Les assistants d'Hippity-Hop \0151er. Cela veut dir"
    "e beaucoup de \015travail et tr\350s peu d'argent !\000\000\000";

char kCaptainOinkaBcNameFr[21] = 
    "#44  Capitaine Oinka\000";

char kCaptainOinkaBcNameFrPad[3] = 
    "\000\000\000";

char kCaptainOinkaBcTaglineFr[51] = 
    "Participe au tournoi pour devenir un as du Grolf"
    " !\000";

char kCaptainOinkaBcTaglineFrPad[1] = 
    "\000";

char kCaptainOinkaBcDescFr[96] = 
    "Le s\351v\350re roi de la plan\350te \015Oinka-Tron. Il coll"
    "ectionne les \015trucs et astuces des jeux vid\351o.\000\000";

char kSnorkBcNameFr[11] = 
    "#45  Snork\000";

char kSnorkBcNameFrPad[1] = 
    "\000";

char kSnorkBcTaglineFr[50] = 
    "Joue le plus possible et gagne le plus possible "
    "!\000";

char kSnorkBcTaglineFrPad[2] = 
    "\000\000";

char kSnorkBcDescFr[96] = 
    "Il est nul aux jeux vid\351o, mais \015doit y jouer to"
    "us les jours pour \015aider le Capitaine Oinka.\000\000\000\000";

char kSkitter2BcNameFr[13] = 
    "#46  Skitter\000";

char kSkitter2BcNameFrPad[3] = 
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

char kVendOMaticBcNameFrPad[1] = 
    "\000";

char kVendOMaticBcTaglineFr[52] = 
    "Toujours un plaisir de faire des affaires avec t"
    "oi.\000";

char kVendOMaticBcDescFr[88] = 
    "Il vend des app\342ts et des \015m\351dicaments. Les app\342"
    "ts sont en \015mouches-de-terre. Berk !\000\000\000\000";

char kFUVBcNameFr[15] = 
    "#49  Grolfette\000";

char kFUVBcNameFrPad[1] = 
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

char kTheFrolfCupBcTaglineFrPad[1] = 
    "\000";

char kTheFrolfCupBcDescFr[72] = 
    "Un troph\351e plaqu\351 Ribbinite, \015d'une valeur de 10"
    "0 millions \015de Ribbits.\000";

char kFrogFuelItemDescIt[44] = 
    "Cura le rane e \015le fa volare \015pi\371 \012lontano.\000";

char kPowerFuelItemNameIt[13] = 
    "Super-ranite\000";

char kPowerFuelItemNameItPad[3] = 
    "\000\000\000";

char kPowerFuelItemDescIt[42] = 
    "Raddoppia \015l'energia data \015dalla \012Ranite.\000";

char kPowerFuelItemDescItPad[2] = 
    "\000\000";

char kBetaRibbotinItemNameIt[16] = 
    "Beta-batrachina\000";

char kBetaRibbotinItemDescIt[44] = 
    "Normalizza \015l'energia delle \015rane \012stanche.\000";

char kJumpPumpItemNameIt[15] = 
    "Pompa da salto\000";

char kJumpPumpItemNameItPad[1] = 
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

char kFlyDarItemDescItPad[2] = 
    "\000\000";

char kFrogGuardItemNameIt[10] = 
    "Para-rane\000";

char kFrogGuardItemNameItPad[2] = 
    "\000\000";

char kFrogGuardItemDescIt[30] = 
    "Protegge le \015rane dagli urti.\000";

char kFrogGuardItemDescItPad[2] = 
    "\000\000";

char kSloMoMakerItemNameIt[13] = 
    "Rallentatore\000";

char kSloMoMakerItemNameItPad[3] = 
    "\000\000\000";

char kSloMoMakerItemDescIt[33] = 
    "Rallenta \015l'indicatore \015di tiro.\000";

char kSloMoMakerItemDescItPad[3] = 
    "\000\000\000";

char kSuperSpringItemNameIt[12] = 
    "Super-molla\000";

char kSuperSpringItemDescIt[35] = 
    "Migliora il \015rimbalzo delle \015rane.\000";

char kSuperSpringItemDescItPad[1] = 
    "\000";

char kInstaIceItemNameIt[16] = 
    "Ghiaccio sprint\000";

char kInstaIceItemDescIt[44] = 
    "Permette alle \015rane di nuotare \015nella lava.\000";

char kFlyByeItemNameIt[10] = 
    "Moscaddio\000";

char kFlyByeItemNameItPad[2] = 
    "\000\000";

char kFlyByeItemDescIt[46] = 
    "Impedisce alle \015rane di mangiare \015le \012mosche.\000";

char kFlyByeItemDescItPad[2] = 
    "\000\000";

char kFrocketItemNameIt[12] = 
    "Ranamissile\000";

char kScubaFrogItemNameIt[9] = 
    "Rana sub\000";

char kScubaFrogItemNameItPad[3] = 
    "\000\000\000";

char kScubaFrogItemDescIt[49] = 
    "Permette alle \015rane di nuotare \015in \012fiumi/laghi."
    "\000";

char kScubaFrogItemDescItPad[3] = 
    "\000\000\000";

char kDeBouncerItemNameIt[13] = 
    "Antirimbalzo\000";

char kDeBouncerItemNameItPad[3] = 
    "\000\000\000";

char kDeBouncerItemDescIt[33] = 
    "Smorza il \015rimbalzo delle \015rane.\000";

char kDeBouncerItemDescItPad[3] = 
    "\000\000\000";

char kPowerStarItemNameIt[13] = 
    "Potenziatore\000";

char kPowerStarItemNameItPad[3] = 
    "\000\000\000";

char kPowerStarItemDescIt[28] = 
    "Rende le rane \015invincibili.\000";

char kRockItemDescIt[51] = 
    "Appesantisce le \015rane in modo che \015non \012scivolin"
    "o.\000";

char kRockItemDescItPad[1] = 
    "\000";

char kLuckyPlaqueItemNameIt[13] = 
    "Portafortuna\000";

char kLuckyPlaqueItemNameItPad[3] = 
    "\000\000\000";

char kLuckyPlaqueItemDescIt[26] = 
    "Rende fortunate \015le rane.\000";

char kLuckyPlaqueItemDescItPad[2] = 
    "\000\000";

char kBig10BangItemNameIt[14] = 
    "Decuplicatore\000";

char kBig10BangItemNameItPad[2] = 
    "\000\000";

char kBig10BangItemDescIt[36] = 
    "Ingrandisce \01510 volte gli \015oggetti.\000";

char kSebastianItemNameIt[10] = 
    "Sebastian\000";

char kSebastianItemNameItPad[2] = 
    "\000\000";

char kSebastianItemDescIt[18] = 
    "Rana \015di Picwick.\000";

char kSebastianItemDescItPad[2] = 
    "\000\000";

char kSluggerItemDescIt[17] = 
    "Rana \015di Sluggy.\000";

char kSluggerItemDescItPad[3] = 
    "\000\000\000";

char kFrogFuelItemNameDe[16] = 
    "Frosch-Treibst.\000";

char kFrogFuelItemDescDe[48] = 
    "Heilt Fr\366sche \015und l\344sst sie \015\012weiter fliegen.\000\000";

char kPowerFuelItemNameDe[17] = 
    "Power-Treibstoff\000";

char kPowerFuelItemNameDePad[3] = 
    "\000\000\000";

char kPowerFuelItemDescDe[48] = 
    "Verdoppelt die \015Energie durch \015\012Frosch-Treibst.\000";

char kBetaRibbotinItemNameDe[14] = 
    "Beta-Ribbotin\000";

char kBetaRibbotinItemNameDePad[2] = 
    "\000\000";

char kBetaRibbotinItemDescDe[44] = 
    "Gibt m\374den \015Fr\366schen norm. \015\012Energie-Level.\000";

char kJumpPumpItemNameDe[12] = 
    "Springpumpe\000";

char kJumpPumpItemDescDe[48] = 
    "L\344sst Fr\366sche \015weiter fliegen, \015schw\344cht \012sie.\000\000";

char kWingItemDescDe[37] = 
    "Macht eine \015Kurve enger \015als normal.\000";

char kWingItemDescDePad[3] = 
    "\000\000\000";

char kFlyDarItemDescDe[48] = 
    "Fr\366sche k\366nnen \015weit entfernte \015Fliegen \012essen.\000";

char kFrogGuardItemNameDe[13] = 
    "Frosch-Wache\000";

char kFrogGuardItemNameDePad[3] = 
    "\000\000\000";

char kFrogGuardItemDescDe[36] = 
    "Sch\374tzt Fr\366sche \015vor dem \015Aufprall.\000";

char kSloMoMakerItemNameDe[16] = 
    "Zeitlupenmacher\000";

char kSloMoMakerItemDescDe[30] = 
    "Verlangsamt das \015Schlagmeter.\000";

char kSloMoMakerItemDescDePad[2] = 
    "\000\000";

char kSuperSpringItemNameDe[12] = 
    "Super-Feder\000";

char kSuperSpringItemDescDe[52] = 
    "L\344sst den Frosch \015nach der Landung \015besser \012h\374pf"
    "en.\000";

char kInstaIceItemNameDe[10] = 
    "Insta-Eis\000";

char kInstaIceItemNameDePad[2] = 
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

char kDeBouncerItemNameDePad[1] = 
    "\000";

char kDeBouncerItemDescDe[48] = 
    "Der Frosch h\374pft \015nach der Landung \015\012weniger.\000\000\000";

char kPowerStarItemNameDe[11] = 
    "Power-Star\000";

char kPowerStarItemNameDePad[1] = 
    "\000";

char kPowerStarItemDescDe[32] = 
    "Macht \015den Frosch \015unbesiegbar.\000";

char kRockItemDescDe[47] = 
    "Der Frosch wird \015schwerer und \015rutscht \012nicht.\000";

char kRockItemDescDePad[1] = 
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

char kSebastianItemNameDePad[2] = 
    "\000\000";

char kSebastianItemDescDe[16] = 
    "Picwicks Frosch\000";

char kSluggerItemDescDe[15] = 
    "Sluggys Frosch\000";

char kSluggerItemDescDePad[5] = 
    "\000\000\000\000\000";

char kFrogFuelItemNameEn[10] = 
    "Frog-Fuel\000";

char kFrogFuelItemNameEnPad[2] = 
    "\000\000";

char kFrogFuelItemDescEn[43] = 
    "Heals frogs \015and makes \012them \015fly farther.\000";

char kFrogFuelItemDescEnPad[1] = 
    "\000";

char kPowerFuelItemNameEn[11] = 
    "Power-Fuel\000";

char kPowerFuelItemNameEnPad[1] = 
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

char kBetaRibbotinItemNameEnPad[2] =
    "\000\000";

char kBetaRibbotinItemDescEn[33] =
    "Returns tired \015frogs \012to normal.\000";

char kBetaRibbotinItemDescEnPad[3] = 
    "\000\000\000";

char kJumpPumpItemNameEn[10] = 
    "Jump-Pump\000";

char kJumpPumpItemNameEnPad[2] = 
    "\000\000";

char kJumpPumpItemDescEn[53] = 
    "Makes frogs fly \015further \012but feel \015tired afterw"
    "ard.\000";

char kJumpPumpItemDescEnPad[3] = 
    "\000\000\000";

char kWingItemDescEn[37] = 
    "Makes a curve \015tighter \012than \015usual.\000";

char kWingItemDescEnPad[3] = 
    "\000\000\000";

char kFlyDarItemDescEn[38] = 
    "Allows frogs \015to eat \015\012a faraway fly.\000";

char kFlyDarItemDescEnPad[2] = 
    "\000\000";

char kFrogGuardItemNameEn[11] = 
    "Frog-Guard\000";

char kFrogGuardItemNameEnPad[1] = 
    "\000";

char kFrogGuardItemDescEn[37] = 
    "Protects frogs \015from \012impact \015shock.\000";

char kFrogGuardItemDescEnPad[3] = 
    "\000\000\000";

char kSloMoMakerItemNameEn[13] = 
    "Slo-Mo Maker\000";

char kSloMoMakerItemNameEnPad[3] = 
    "\000\000\000";

char kSloMoMakerItemDescEn[29] = 
    "Slows down \015the speed gauge.\000";

char kSloMoMakerItemDescEnPad[3] = 
    "\000\000\000";

char kSuperSpringItemNameEn[13] = 
    "Super-Spring\000";

char kSuperSpringItemNameEnPad[3] = 
    "\000\000\000";

char kSuperSpringItemDescEn[42] = 
    "Makes frogs hop \015\012further after \015landing.\000";

char kSuperSpringItemDescEnPad[2] = 
    "\000\000";

char kInstaIceItemNameEn[10] = 
    "Insta-Ice\000";

char kInstaIceItemNameEnPad[2] = 
    "\000\000";

char kInstaIceItemDescEn[31] = 
    "Allows frogs \015to swim in lava.\000";

char kInstaIceItemDescEnPad[1] = 
    "\000";

char kFlyByeItemDescEn[33] = 
    "Keeps frogs \015from eating \015flies.\000";

char kFlyByeItemDescEnPad[3] = 
    "\000\000\000";

char kFrocketItemDescEn[53] = 
    "Makes frogs fly \015further \012but feel \015dizzy afterw"
    "ard.\000";

char kFrocketItemDescEnPad[3] = 
    "\000\000\000";

char kScubaFrogItemNameEn[11] = 
    "Scuba-Frog\000";

char kScubaFrogItemNameEnPad[1] = 
    "\000";

char kScubaFrogItemDescEn[45] = 
    "Allows frogs \015to dive in \015\012rivers and lakes.\000";

char kScubaFrogItemDescEnPad[3] = 
    "\000\000\000";

char kDeBouncerItemNameEn[11] = 
    "De-Bouncer\000";

char kDeBouncerItemNameEnPad[1] = 
    "\000";

char kDeBouncerItemDescEn[39] = 
    "Makes frogs \015hop less \012after \015landing.\000";

char kDeBouncerItemDescEnPad[1] = 
    "\000";

char kPowerStarItemNameEn[11] = 
    "Power-Star\000";

char kPowerStarItemNameEnPad[1] = 
    "\000";

char kPowerStarItemDescEn[25] = 
    "Makes frogs \015invincible.\000";

char kPowerStarItemDescEnPad[3] = 
    "\000\000\000";

char kRockItemDescEn[41] = 
    "Makes frogs \015so heavy \015\012they don't slip.\000";

char kRockItemDescEnPad[3] = 
    "\000\000\000";

char kLuckyPlaqueItemNameEn[13] = 
    "Lucky Plaque\000";

char kLuckyPlaqueItemNameEnPad[3] = 
    "\000\000\000";

char kLuckyPlaqueItemDescEn[22] = 
    "Makes frogs \015luckier.\000";

char kLuckyPlaqueItemDescEnPad[2] = 
    "\000\000";

char kBig10BangItemNameEn[12] = 
    "Big 10 Bang\000";

char kBig10BangItemDescEn[30] = 
    "Makes items \01510 times bigger.\000";

char kBig10BangItemDescEnPad[2] = 
    "\000\000";

char kSebastianItemNameEn[10] = 
    "Sebastian\000";

char kSebastianItemNameEnPad[2] = 
    "\000\000";

char kSebastianItemDescEn[15] = 
    "Picwick's frog\000";

char kSebastianItemDescEnPad[1] = 
    "\000";

char kSluggerItemDescEn[14] = 
    "Sluggy's frog\000";

char kSluggerItemDescEnPad[2] = 
    "\000\000";

char kFrogFuelItemNameEs[10] = 
    "Frog-Fuel\000";

char kFrogFuelItemNameEsPad[2] = 
    "\000\000";

char kFrogFuelItemDescEs[40] = 
    "Cura a las \015ranas y \012saltan \015m\341s lejos.\000";

char kPowerFuelItemDescEs[36] = 
    "Duplica energ\355a \015del \012Frog-Fuel.\000\000\000\000";

char kBetaRibbotinItemNameEs[14] = 
    "Beta-Ribbotin\000";

char kBetaRibbotinItemNameEsPad[2] = 
    "\000\000";

char kBetaRibbotinItemDescEs[48] = 
    "Da a las ranas \015un nivel \012de \015energ\355a normal.\000\000\000";

char kJumpPumpItemNameEs[9] = 
    "Saltador\000";

char kJumpPumpItemNameEsPad[3] = 
    "\000\000\000";

char kJumpPumpItemDescEs[52] = 
    "Las ranas saltan \015m\341s \012pero despu\351s \015se cansan. "
    "\000\000\000\000";

char kWingItemDescEs[28] = 
    "Hace curvas \015m\341s \012cerradas.\000";

char kFlyDarItemDescEs[37] = 
    "Permite cazar \015moscas \012desde \015lejos.\000";

char kFlyDarItemDescEsPad[3] = 
    "\000\000\000";

char kFrogGuardItemNameEs[12] = 
    "Guardarrana\000";

char kFrogGuardItemDescEs[38] = 
    "Protege a las \015ranas de \012los \015golpes.\000";

char kFrogGuardItemDescEsPad[2] = 
    "\000\000";

char kSloMoMakerItemNameEs[16] = 
    "C\341mara lenta\000\000\000\000";

char kSloMoMakerItemDescEs[30] = 
    "Ralentiza la \015barra de \012tiro.\000";

char kSloMoMakerItemDescEsPad[2] = 
    "\000\000";

char kSuperSpringItemNameEs[16] = 
    "S\372per-muelle\000\000\000\000";

char kSuperSpringItemDescEs[40] = 
    "Las ranas saltan \015mejor \012al \015aterrizar.\000";

char kInstaIceItemNameEs[12] = 
    "Insta-hielo\000";

char kInstaIceItemDescEs[38] = 
    "Permite a las \015ranas nadar \012en \015lava.\000";

char kInstaIceItemDescEsPad[2] = 
    "\000\000";

char kFlyByeItemDescEs[36] = 
    "Impide a las \015ranas comer \015\012moscas.\000";

char kFrocketItemDescEs[52] = 
    "Hace que las \015ranas salten \012m\341s \015pero las cansa."
    "\000\000\000\000";

char kScubaFrogItemNameEs[11] = 
    "Scuba-Frog\000";

char kScubaFrogItemNameEsPad[1] = 
    "\000";

char kScubaFrogItemDescEs[48] = 
    "Permite a las \015ranas nadar \012en \015r\355os y lagos.\000\000\000";

char kDeBouncerItemNameEs[10] = 
    "De-rebote\000";

char kDeBouncerItemNameEsPad[2] = 
    "\000\000";

char kDeBouncerItemDescEs[34] = 
    "Las ranas saltan \015menos \012al caer.\000";

char kDeBouncerItemDescEsPad[2] = 
    "\000\000";

char kPowerStarItemNameEs[15] = 
    "Super-estrella\000";

char kPowerStarItemNameEsPad[1] = 
    "\000";

char kPowerStarItemDescEs[32] = 
    "Hace invencibles \015a las \012ranas.\000";

char kRockItemDescEs[35] = 
    "Hace que las \015ranas no \015\012resbalen.\000";

char kRockItemDescEsPad[1] = 
    "\000";

char kLuckyPlaqueItemNameEs[16] = 
    "Placa de suerte\000";

char kLuckyPlaqueItemDescEs[24] = 
    "Da suerte a \015las ranas.\000";

char kBig10BangItemNameEs[13] = 
    "Gran 10 Bang\000";

char kBig10BangItemNameEsPad[3] = 
    "\000\000\000";

char kBig10BangItemDescEs[36] = 
    "Objetos 10 \015veces m\341s \015\012grandes.\000\000\000\000";

char kSebastianItemNameEs[10] = 
    "Sebastian\000";

char kSebastianItemNameEsPad[2] = 
    "\000\000";

char kSebastianItemDescEs[16] = 
    "Rana de Picwick\000";

char kSluggerItemDescEs[15] = 
    "Rana de Sluggy\000";

char kSluggerItemDescEsPad[5] = 
    "\000\000\000\000\000";

char kFrogFuelItemNameFr[10] = 
    "Grenergie\000";

char kFrogFuelItemNameFrPad[2] = 
    "\000\000";

char kFrogFuelItemDescFr[48] = 
    "Gu\351rit les \015grenouilles et \015allonge \012le vol.\000\000\000\000";

char kPowerFuelItemNameFr[16] = 
    "Super-grenergie\000";

char kPowerFuelItemDescFr[22] = 
    "Double \015la grenergie.\000";

char kPowerFuelItemDescFrPad[2] = 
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

char kWingItemDescFrPad[1] = 
    "\000";

char kFlyDarItemNameFr[14] = 
    "Chope-mouches\000";

char kFlyDarItemNameFrPad[2] = 
    "\000\000";

char kFlyDarItemDescFr[44] = 
    "Les mouches \015\351loign\351es sont \015attrapables.\000\000\000";

char kFrogGuardItemNameFr[10] = 
    "Anti-choc\000";

char kFrogGuardItemNameFrPad[2] = 
    "\000\000";

char kFrogGuardItemDescFr[48] = 
    "Prot\350ge les \015grenouilles du \015choc de \012l'impact.\000";

char kSloMoMakerItemNameFr[13] = 
    "Ralentisseur\000";

char kSloMoMakerItemNameFrPad[3] = 
    "\000\000\000";

char kSloMoMakerItemDescFr[36] = 
    "Fait baisser \015la barre \015de vitesse.\000";

char kSuperSpringItemNameFr[11] = 
    "Super-saut\000";

char kSuperSpringItemNameFrPad[1] = 
    "\000";

char kSuperSpringItemDescFr[52] = 
    "La grenouille saute \015mieux apr\350s \015\012l'atterrissag"
    "e.\000\000";

char kInstaIceItemNameFr[10] = 
    "Pare-lave\000";

char kInstaIceItemNameFrPad[2] = 
    "\000\000";

char kInstaIceItemDescFr[41] = 
    "La grenouille \015peut nager \015dans la lave.\000";

char kInstaIceItemDescFrPad[3] = 
    "\000\000\000";

char kFlyByeItemNameFr[14] = 
    "Adieu-mouches\000";

char kFlyByeItemNameFrPad[2] = 
    "\000\000";

char kFlyByeItemDescFr[42] = 
    "La grenouille \015ne mangera pas \015de mouche.\000";

char kFlyByeItemDescFrPad[2] = 
    "\000\000";

char kFrocketItemNameFr[10] = 
    "Groquette\000";

char kFrocketItemNameFrPad[2] = 
    "\000\000";

char kFrocketItemDescFr[52] = 
    "Les grenouilles \015vont loin, mais \015sont \012fatigu\351e"
    "s.\000\000";

char kScubaFrogItemNameFr[16] = 
    "Grenouille-tuba\000";

char kScubaFrogItemDescFr[37] = 
    "Permet \015aux grenouilles \015de plonger.\000";

char kScubaFrogItemDescFrPad[3] = 
    "\000\000\000";

char kDeBouncerItemNameFr[11] = 
    "Dessauteur\000";

char kDeBouncerItemNameFrPad[1] = 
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

char kLuckyPlaqueItemNameFrPad[3] = 
    "\000\000\000";

char kLuckyPlaqueItemDescFr[38] = 
    "Donne \015de la chance \015aux grenouilles.\000";

char kLuckyPlaqueItemDescFrPad[2] = 
    "\000\000";

char kBig10BangItemNameFr[12] = 
    "Big 10 Bang\000";

char kBig10BangItemDescFr[40] = 
    "D\351cuple \015la taille \015des grenouilles.\000\000\000\000";

char kSebastianItemNameFr[12] = 
    "S\351bastien\000\000\000";

char kSebastianItemDescFr[23] = 
    "Grenouille \015de Picwick\000";

char kSebastianItemDescFrPad[1] = 
    "\000";

char kSluggerItemDescFr[22] = 
    "Grenouille \015de Sluggy\000";

char kSluggerItemDescFrPad[6] = 
    "\000\000\000\000\000\000";

char kSkitterFrogBioIt[56] = 
    "La rana di Scooter, acquistata a una \015svendita \012"
    "del Re.\000";

char kSebastianFrogNameIt[10] = 
    "Sebastian\000";

char kSebastianFrogNameItPad[2] = 
    "\000\000";

char kSebastianFrogBioIt[33] = 
    "Una rana di vimini fatta a mano.\000";

char kSebastianFrogBioItPad[3] = 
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

char kLilLunkFrogNameItPad[3] = 
    "\000\000\000";

char kLilLunkFrogBioIt[60] = 
    "Questa rana dalla pelle coriacea pu\362 \015\012resistere"
    " alla lava!\000";

char kBinkyFrogBioIt[52] = 
    "Questa rana \350 piccola, ma in acqua fa \015\012meravigl"
    "ie.\000";

char kWadsworthFrogNameIt[10] = 
    "Wadsworth\000";

char kWadsworthFrogNameItPad[2] = 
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

char kAtomFrogBioItPad[3] = 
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

char kKingCroakyFrogNameItPad[1] = 
    "\000";

char kKingCroakyFrogBioIt[50] = 
    "Il re delle rane. Non \015occorre \012aggiungere altro"
    ".\000";

char kKingCroakyFrogBioItPad[2] = 
    "\000\000";

char kPigStyFrogBioIt[52] = 
    "Non \350 un maiale, non \350 un Oinka, \015\012che cos'\350\?\000\000\000"
    "\000\000\000\000";

char kSkitterFrogBioDe[60] = 
    "Scooters Frosch, den der K\366nig im \015\012Ausverkauf g"
    "ekauft hat.\000";

char kSebastianFrogNameDe[10] = 
    "Sebastian\000";

char kSebastianFrogNameDePad[2] = 
    "\000\000";

char kSebastianFrogBioDe[31] = 
    "Ein handgemachter Korb-Frosch.\000";

char kSebastianFrogBioDePad[1] = 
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

char kLilLunkFrogNameDePad[2] = 
    "\000\000";

char kLilLunkFrogBioDe[64] = 
    "Der Frosch hat dank seiner z\344hen Haut \015kein \012Pro"
    "blem mit Lava!\000\000";

char kBinkyFrogBioDe[56] = 
    "Dieser Frosch ist winzig, aber im Wasser \015\012unsch"
    "lagbar.\000";

char kWadsworthFrogNameDe[10] = 
    "Wadsworth\000";

char kWadsworthFrogNameDePad[2] = 
    "\000\000";

char kWadsworthFrogBioDe[56] = 
    "Dieser mechanische Frosch liebt \326l und \015\012Elektri"
    "zit\344t.\000\000";

char kShakeyFrogBioDe[63] = 
    "Dieser Frosch ist ein Geist, also macht \015Lava \012i"
    "hm nichts aus.\000";

char kShakeyFrogBioDePad[1] = 
    "\000";

char kAtomFrogBioDe[52] = 
    "Seine F\374hler k\366nnen angeblich Strahlen \015\012aussend"
    "en.\000";

char kFlippyFrogBioDe[55] = 
    "Ein Kapsel-Frosch! Hast du was Gutes \015darin \012gef"
    "unden\?\000";

char kFlippyFrogBioDePad[1] = 
    "\000";

char kFlyGuyFrogNameDe[11] = 
    "Fliegentyp\000";

char kFlyGuyFrogNameDePad[1] = 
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

char kPigStyFrogBioDePad[5] = 
    "\000\000\000\000\000";

char kSkitterFrogBioEn[62] = 
    "Scooter's frog purchased during \015a bargain \012sale"
    " by the king.\000";

char kSkitterFrogBioEnPad[2] = 
    "\000\000";

char kSebastianFrogNameEn[10] = 
    "Sebastian\000";

char kSebastianFrogNameEnPad[2] = 
    "\000\000";

char kSebastianFrogBioEn[37] = 
    "A hand-crafted frog \015made of wicker.\000";

char kSebastianFrogBioEnPad[3] = 
    "\000\000\000";

char kSluggerFrogBioEn[44] = 
    "Sluggy's frog hates water \015for some reason.\000";

char kPouncerFrogBioEn[48] = 
    "Born in China, this frog loves \015bamboo \012leaves!\000";

char kDipsyFrogBioEn[61] = 
    "Don't be fooled by this frog. \015She'll swim laps "
    "\012around you!\000";

char kDipsyFrogBioEnPad[3] = 
    "\000\000\000";

char kLilLunkFrogNameEn[10] = 
    "Li'l Lunk\000";

char kLilLunkFrogNameEnPad[2] = 
    "\000\000";

char kLilLunkFrogBioEn[53] = 
    "This frog can handle lava \015with its tough \012exter"
    "ior!\000";

char kLilLunkFrogBioEnPad[3] = 
    "\000\000\000";

char kBinkyFrogBioEn[56] = 
    "This frog is small, but it does \015wonders in the "
    "\012water.\000";

char kWadsworthFrogNameEn[10] = 
    "Wadsworth\000";

char kWadsworthFrogNameEnPad[2] = 
    "\000\000";

char kWadsworthFrogBioEn[50] = 
    "This mechanical frog loves \015oil and \012electricity"
    "!\000";

char kWadsworthFrogBioEnPad[2] = 
    "\000\000";

char kShakeyFrogBioEn[56] = 
    "This frog is a ghost, so lava \015won't affect \012it "
    "at all!\000";

char kAtomFrogBioEn[64] = 
    "His antennas supposedly emit \015beams, but I \012have"
    " yet to see it.\000";

char kFlippyFrogBioEn[45] = 
    "A capsule frog! \015Find anything good inside\?!\000";

char kFlippyFrogBioEnPad[3] = 
    "\000\000\000";

char kFlyGuyFrogBioEn[55] = 
    "A super frog! Better not \015run out of energy \012too"
    " fast!\000";

char kFlyGuyFrogBioEnPad[1] = 
    "\000";

char kScrappyFrogBioEn[57] = 
    "A creepy looking frog... \015not very pleasing \012to "
    "look at.\000";

char kScrappyFrogBioEnPad[3] = 
    "\000\000\000";

char kKingCroakyFrogNameEn[12] = 
    "King Croaky\000";

char kKingCroakyFrogBioEn[31] = 
    "The king of frogs. 'Nuff said.\000";

char kKingCroakyFrogBioEnPad[1] = 
    "\000";

char kPigStyFrogBioEn[49] = 
    "It's not a pig, it's not Oinka... \015What is it\?\?\?"
    "\000";

char kPigStyFrogBioEnPad[3] = 
    "\000\000\000";

char kSkitterFrogBioEs[48] = 
    "Scooter se la compr\363 al \015Rey en unas \012rebajas.\000\000";

char kSebastianFrogNameEs[10] = 
    "Sebastian\000";

char kSebastianFrogNameEsPad[2] = 
    "\000\000";

char kSebastianFrogBioEs[34] = 
    "Una rana de mimbre \015hecha a mano.\000";

char kSebastianFrogBioEsPad[2] = 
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

char kLilLunkFrogNameEsPad[2] = 
    "\000\000";

char kLilLunkFrogBioEs[40] = 
    "Su piel dura soporta \015muy bien la lava.\000";

char kBinkyFrogBioEs[48] = 
    "Ser\341 peque\361a pero hace \015maravillas en el \012agua.\000";

char kWadsworthFrogNameEs[10] = 
    "Wadsworth\000";

char kWadsworthFrogNameEsPad[2] = 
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

char kKingCroakyFrogNameEsPad[1] = 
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

char kLilLunkFrogNameFrPad[1] = 
    "\000";

char kLilLunkFrogBioFr[60] = 
    "La duret\351 de sa peau lui permet de \015\012supporter l"
    "a lave !\000\000\000\000";

char kBinkyFrogBioFr[61] = 
    "Elle est petite, mais elle fait des \015merveilles "
    "\012dans l'eau.\000";

char kBinkyFrogBioFrPad[3] = 
    "\000\000\000";

char kWadsworthFrogNameFr[11] = 
    "Dandelette\000";

char kWadsworthFrogNameFrPad[1] = 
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

char kFlyGuyFrogNameFrPad[3] = 
    "\000\000\000";

char kFlyGuyFrogBioFr[68] = 
    "Une super grenouille ! Attention \340 \012sa \015consomma"
    "tion d'\351nergie !\000\000\000\000";

char kScrappyFrogBioFr[60] = 
    "Une grenouille terrifiante... pas tr\350s jolie \015\340 "
    "\012regarder.\000\000";

char kKingCroakyFrogNameFr[13] = 
    "Croa premier\000";

char kKingCroakyFrogNameFrPad[3] = 
    "\000\000\000";

char kKingCroakyFrogBioFr[38] = 
    "La reine des grenouilles, selon Nuff.\000";

char kKingCroakyFrogBioFrPad[2] = 
    "\000\000";

char kPigStyFrogNameFr[9] = 
    "Pagaille\000";

char kPigStyFrogNameFrPad[3] = 
    "\000\000\000";

char kPigStyFrogBioFr[68] = 
    "Ce n'est pas un cochon, ce n'est \015\012pas Oinka... "
    "C'est quoi, alors \?\000";

char kPigStyFrogBioFrPad[4] = 
    "\000\000\000\000";
