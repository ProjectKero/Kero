#include <dolphin/types.h>
#include "game/Message.h"

char* g_sysMessageStringTable[6][5][5] = {
    {
        { "\x83""f\x83""B\x83""X\x83""N\x83""J\x83""o\x81""[\x82""\xaa""\x8a""J\x82""\xa2""\x82""\xc4""\x82""\xa2""\x82""\xdc""\x82""\xb7""\x81""B", "\x83""Q\x81""[\x83""\x80""\x82""\xf0""\x91""\xb1""\x82""\xaf""\x82""\xe9""\x8f""\xea""\x8d""\x87""\x82""\xcd""\x83""f\x83""B\x83""X\x83""N\x83""J\x83""o\x81""[\x82""\xf0""\x95""\xc2""\x82""\xb6""\x82""\xc4""\x82""\xad""\x82""\xbe""\x82""\xb3""\x82""\xa2""\x81""B", NULL, NULL, NULL },
        { "\x83""P\x83""\x8d""\x83""P\x83""\x8d""\x83""L\x83""\x93""\x83""O\x82""c\x82""w\x82""\xcc""\x83""f\x83""B\x83""X\x83""N\x82""\xf0""\x83""Z\x83""b\x83""g\x82""\xb5""\x82""\xc4""\x82""\xad""\x82""\xbe""\x82""\xb3""\x82""\xa2""\x81""B", NULL, NULL, NULL, NULL },
        { "\x83""P\x83""\x8d""\x83""P\x83""\x8d""\x83""L\x83""\x93""\x83""O\x82""c\x82""w\x82""\xcc""\x83""f\x83""B\x83""X\x83""N\x82""\xf0""\x83""Z\x83""b\x83""g\x82""\xb5""\x82""\xc4""\x82""\xad""\x82""\xbe""\x82""\xb3""\x82""\xa2""\x81""B", NULL, NULL, NULL, NULL },
        { "\x83""f\x83""B\x83""X\x83""N\x82""\xf0""\x93""\xc7""\x82""\xdf""\x82""\xdc""\x82""\xb9""\x82""\xf1""\x82""\xc5""\x82""\xb5""\x82""\xbd""\x81""B", "\x8f""\xda""\x82""\xb5""\x82""\xad""\x82""\xcd""\x96""{\x91""\xcc""\x82""\xcc""\x8e""\xe6""\x82""\xe8""\x88""\xb5""\x82""\xa2""\x90""\xe0""\x96""\xbe""\x8f""\x91""\x82""\xf0""\x82""\xa8""\x93""\xc7""\x82""\xdd""\x82""\xad""\x82""\xbe""\x82""\xb3""\x82""\xa2""\x81""B", NULL, NULL, NULL },
        { "\x83""G\x83""\x89""\x81""[\x82""\xaa""\x94""\xad""\x90""\xb6""\x82""\xb5""\x82""\xdc""\x82""\xb5""\x82""\xbd""\x81""B\x96""{\x91""\xcc""\x82""\xcc""\x83""p\x83""\x8f""\x81""[\x83""{\x83""^\x83""\x93""\x82""\xf0""\x89""\x9f""\x82""\xb5""\x82""\xc4""", "\x93""d\x8c""\xb9""\x82""\xf0""OFF\x82""\xc9""\x82""\xb5""\x81""A\x96""{\x91""\xcc""\x82""\xcc""\x8e""\xe6""\x88""\xb5""\x90""\xe0""\x96""\xbe""\x8f""\x91""\x82""\xcc""\x8e""w\x8e""\xa6""\x82""\xc9""\x8f""]\x82""\xc1""\x82""\xc4""\x82""\xad""\x82""\xbe""\x82""\xb3""\x82""\xa2""\x81""B", NULL, NULL, NULL },
    },
    {
        { "The Disc Cover is open.", "If you want to continue the game,", "please close the Disc Cover.", NULL, NULL },
        { "Please insert the Ribbit King", "Game Disc.", NULL, NULL, NULL },
        { "This is not the Ribbit King Game", "Disc. Please insert the Ribbit King", "Game Disc.", NULL, NULL },
        { "The Game Disc could not be read.", "Please read the Nintendo GameCube", "Instruction Booklet for more ", "information.", NULL },
        { "An error has occurred.", "Turn the power off and refer to the ", "Nintendo GameCube Instruction", "Booklet for further instructions.", NULL },
    },
    {
        { "La tapa est\xe1"" abierta.", "Si quieres seguir jugando,", "debes cerrar la tapa.", NULL, NULL },
        { "Coloca el disco de Ribbit King.", NULL, NULL, NULL, NULL },
        { "Coloca el disco de Ribbit King.", NULL, NULL, NULL, NULL },
        { "No se puede leer el disco.", "Consulta el manual de instrucciones de", "NINTENDO GAMECUBE para obtener m\xe1""s ", "informaci\xf3""n.", NULL },
        { "Se ha producido un error.", "Apaga la consola y consulta el manual de", "instrucciones de NINTENDO GAMECUBE para", "obtener m\xe1""s informaci\xf3""n.", NULL },
    },
    {
        { "Le couvercle est ouvert.", "Pour continuer \xe0"" jouer,", "veuillez fermer le couvercle.", NULL, NULL },
        { "Veuillez ins\xe9""rer le disque Ribbit King.", NULL, NULL, NULL, NULL },
        { "Veuillez ins\xe9""rer le disque Ribbit King.", NULL, NULL, NULL, NULL },
        { "La lecture du disque a \xe9""chou\xe9"".", "Veuillez vous r\xe9""f\xe9""rer au manuel", "d'instructions NINTENDO GAMECUBE", "pour de plus amples informations.", NULL },
        { "Une erreur est survenue. Eteignez", "la console et r\xe9""f\xe9""rez-vous au manuel", "d'instructions NINTENDO GAMECUBE", "pour de plus amples informations.", NULL },
    },
    {
        { "Der Disc-Deckel ist ge\xf6""ffnet.", "Bitte den Disc-Deckel schlie\xdf""en,", "um mit dem Spiel fortzufahren.", NULL, NULL },
        { "Bitte legen Sie die Ribbit King ", "-Disc ein.", NULL, NULL, NULL },
        { "Bitte legen Sie die Ribbit King ", "-Disc ein.", NULL, NULL, NULL },
        { "Diese Game Disc kann nicht gelesen", "werden. Bitte lesen Sie die", "Bedienungsanleitung, um weitere", "Informationen zu erhalten.", NULL },
        { "Ein Fehler ist aufgetreten.", "Bitte schalten Sie den NINTENDOGAMECUBE aus und lesen Sie dieBedienungsanleitung, um weitereInformationen zu erhalten.", NULL, NULL, NULL },
    },
    {
        { "Il coperchio del disco \xe8"" aperto.", "Se vuoi proseguire nel gioco,", "chiudi il coperchio del disco.", NULL, NULL },
        { "Inserisci il disco di gioco", "Ribbit King.", NULL, NULL, NULL },
        { "Inserisci il disco di gioco", "Ribbit King.", NULL, NULL, NULL },
        { "Impossibile leggere il disco di", "gioco. Consulta il manuale", "d'istruzioni del NINTENDO GAMECUBE", "per ulteriori indicazioni.", NULL },
        { "Si \xe8"" verificato un errore.", "Spegni (OFF) e controlla il manuale", "d'istruzioni del NINTENDO GAMECUBE", "per ulteriori indicazioni.", NULL },
    },
};

/* trailing word at table+0x258 (index 150) is 0x00000000 padding, not part of the [6][5][5] shape */
