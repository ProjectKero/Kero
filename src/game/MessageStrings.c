#include <dolphin/types.h>
#include "game/Message.h"

MessageStringTable g_sysMessageStringTable = { {
    {
        /* "ディスクカバーが開いています。" */
        /* "ゲームを続ける場合はディスクカバーを閉じてください。" */
        { "\x83\x66\x83\x42\x83\x58\x83\x4e\x83\x4a\x83\x6f\x81\x5b\x82\xaa\x8a\x4a\x82\xa2\x82\xc4\x82\xa2\x82\xdc\x82\xb7\x81\x42" /* ディスクカバーが開いています。 */,
          "\x83\x51\x81\x5b\x83\x80\x82\xf0\x91\xb1\x82\xaf\x82\xe9\x8f\xea\x8d\x87\x82\xcd\x83\x66\x83\x42\x83\x58\x83\x4e\x83\x4a\x83\x6f\x81\x5b\x82\xf0\x95\xc2\x82\xb6\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2\x81\x42" /* ゲームを続ける場合はディスクカバーを閉じてください。 */,
          NULL, NULL, NULL },
        /* "ケロケロキングＤＸのディスクをセットしてください。" */
        { "\x83\x50\x83\x8d\x83\x50\x83\x8d\x83\x4c\x83\x93\x83\x4f\x82\x63\x82\x77\x82\xcc\x83\x66\x83\x42\x83\x58\x83\x4e\x82\xf0\x83\x5a\x83\x62\x83\x67\x82\xb5\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2\x81\x42",
          NULL, NULL, NULL, NULL },
        /* "ケロケロキングＤＸのディスクをセットしてください。" */
        { "\x83\x50\x83\x8d\x83\x50\x83\x8d\x83\x4c\x83\x93\x83\x4f\x82\x63\x82\x77\x82\xcc\x83\x66\x83\x42\x83\x58\x83\x4e\x82\xf0\x83\x5a\x83\x62\x83\x67\x82\xb5\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2\x81\x42",
          NULL, NULL, NULL, NULL },
        /* "ディスクを読めませんでした。" */
        /* "詳しくは本体の取り扱い説明書をお読みください。" */
        { "\x83\x66\x83\x42\x83\x58\x83\x4e\x82\xf0\x93\xc7\x82\xdf\x82\xdc\x82\xb9\x82\xf1\x82\xc5\x82\xb5\x82\xbd\x81\x42" /* ディスクを読めませんでした。 */,
          "\x8f\xda\x82\xb5\x82\xad\x82\xcd\x96\x7b\x91\xcc\x82\xcc\x8e\xe6\x82\xe8\x88\xb5\x82\xa2\x90\xe0\x96\xbe\x8f\x91\x82\xf0\x82\xa8\x93\xc7\x82\xdd\x82\xad\x82\xbe\x82\xb3\x82\xa2\x81\x42" /* 詳しくは本体の取り扱い説明書をお読みください。 */,
          NULL, NULL, NULL },
        /* "エラーが発生しました。本体のパワーボタンを押して" */
        /* "電源をOFFにし、本体の取扱説明書の指示に従ってください。" */
        { "\x83\x47\x83\x89\x81\x5b\x82\xaa\x94\xad\x90\xb6\x82\xb5\x82\xdc\x82\xb5\x82\xbd\x81\x42\x96\x7b\x91\xcc\x82\xcc\x83\x70\x83\x8f\x81\x5b\x83\x7b\x83\x5e\x83\x93\x82\xf0\x89\x9f\x82\xb5\x82\xc4" /* エラーが発生しました。本体のパワーボタンを押して */,
          "\x93\x64\x8c\xb9\x82\xf0\x4f\x46\x46\x82\xc9\x82\xb5\x81\x41\x96\x7b\x91\xcc\x82\xcc\x8e\xe6\x88\xb5\x90\xe0\x96\xbe\x8f\x91\x82\xcc\x8e\x77\x8e\xa6\x82\xc9\x8f\x5d\x82\xc1\x82\xc4\x82\xad\x82\xbe\x82\xb3\x82\xa2\x81\x42" /* 電源をOFFにし、本体の取扱説明書の指示に従ってください。 */,
          NULL, NULL, NULL },
    },
    {
        { "The Disc Cover is open.", "If you want to continue the game,", "please close the Disc Cover.", NULL, NULL },
        { "Please insert the Ribbit King", "Game Disc.", NULL, NULL, NULL },
        { "This is not the Ribbit King Game", "Disc. Please insert the Ribbit King", "Game Disc.", NULL, NULL },
        { "The Game Disc could not be read.", "Please read the Nintendo GameCube", "Instruction Booklet for more ", "information.", NULL },
        { "An error has occurred.", "Turn the power off and refer to the ", "Nintendo GameCube Instruction", "Booklet for further instructions.", NULL },
    },
    {
        /* "La tapa está abierta." (á = Latin-1 0xe1) */
        { "La tapa est\xe1"" abierta.", "Si quieres seguir jugando,", "debes cerrar la tapa.", NULL, NULL },
        { "Coloca el disco de Ribbit King.", NULL, NULL, NULL, NULL },
        { "Coloca el disco de Ribbit King.", NULL, NULL, NULL, NULL },
        /* "NINTENDO GAMECUBE para obtener más " / "información." (á/í = 0xe1/0xf3) */
        { "No se puede leer el disco.", "Consulta el manual de instrucciones de", "NINTENDO GAMECUBE para obtener m\xe1""s ", "informaci\xf3""n.", NULL },
        /* "obtener más información." (á/í = 0xe1/0xf3) */
        { "Se ha producido un error.", "Apaga la consola y consulta el manual de", "instrucciones de NINTENDO GAMECUBE para", "obtener m\xe1""s informaci\xf3""n.", NULL },
    },
    {
        /* "Pour continuer à jouer," (à = Latin-1 0xe0) */
        { "Le couvercle est ouvert.", "Pour continuer \xe0"" jouer,", "veuillez fermer le couvercle.", NULL, NULL },
        /* "Veuillez insérer le disque Ribbit King." (é = 0xe9) */
        { "Veuillez ins\xe9""rer le disque Ribbit King.", NULL, NULL, NULL, NULL },
        /* "Veuillez insérer le disque Ribbit King." (é = 0xe9) */
        { "Veuillez ins\xe9""rer le disque Ribbit King.", NULL, NULL, NULL, NULL },
        /* "La lecture du disque a échoué." / "Veuillez vous référer au manuel" (é = 0xe9) */
        { "La lecture du disque a \xe9""chou\xe9"".", "Veuillez vous r\xe9""f\xe9""rer au manuel", "d'instructions NINTENDO GAMECUBE", "pour de plus amples informations.", NULL },
        /* "la console et référez-vous au manuel" (é = 0xe9) */
        { "Une erreur est survenue. Eteignez", "la console et r\xe9""f\xe9""rez-vous au manuel", "d'instructions NINTENDO GAMECUBE", "pour de plus amples informations.", NULL },
    },
    {
        /* "Der Disc-Deckel ist geöffnet." / "Bitte den Disc-Deckel schließen," (ö = 0xf6, ß = 0xdf) */
        { "Der Disc-Deckel ist ge\xf6""ffnet.", "Bitte den Disc-Deckel schlie\xdf""en,", "um mit dem Spiel fortzufahren.", NULL, NULL },
        { "Bitte legen Sie die Ribbit King ", "-Disc ein.", NULL, NULL, NULL },
        { "Bitte legen Sie die Ribbit King ", "-Disc ein.", NULL, NULL, NULL },
        { "Diese Game Disc kann nicht gelesen", "werden. Bitte lesen Sie die", "Bedienungsanleitung, um weitere", "Informationen zu erhalten.", NULL },
        { "Ein Fehler ist aufgetreten.", "Bitte schalten Sie den NINTENDOGAMECUBE aus und lesen Sie dieBedienungsanleitung, um weitereInformationen zu erhalten.", NULL, NULL, NULL },
    },
    {
        /* "Il coperchio del disco è aperto." (è = Latin-1 0xe8) */
        { "Il coperchio del disco \xe8"" aperto.", "Se vuoi proseguire nel gioco,", "chiudi il coperchio del disco.", NULL, NULL },
        { "Inserisci il disco di gioco", "Ribbit King.", NULL, NULL, NULL },
        { "Inserisci il disco di gioco", "Ribbit King.", NULL, NULL, NULL },
        { "Impossibile leggere il disco di", "gioco. Consulta il manuale", "d'istruzioni del NINTENDO GAMECUBE", "per ulteriori indicazioni.", NULL },
        /* "Si è verificato un errore." (è = Latin-1 0xe8) */
        { "Si \xe8"" verificato un errore.", "Spegni (OFF) e controlla il manuale", "d'istruzioni del NINTENDO GAMECUBE", "per ulteriori indicazioni.", NULL },
    },
}, /* pad */ 0 };
