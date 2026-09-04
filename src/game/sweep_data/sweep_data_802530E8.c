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

#include <dolphin/types.h>
#include <dolphin/gx.h>

extern u8 lbl_8029F48C[];
extern u8 lbl_80159360[];
extern u8 lbl_80159378[];
extern u8 lbl_80159384[];
extern u8 lbl_80159390[];
extern u8 lbl_8015939C[];
extern u8 lbl_8029F420[];
extern u8 lbl_8029F4A4[];
extern u8 lbl_801593A8[];
extern u8 lbl_8029F4AC[];
extern u8 lbl_801593CC[];
extern u8 lbl_801593F0[];
extern u8 lbl_801593FC[];
extern u8 lbl_8029F4B4[];
extern u8 lbl_80159418[];
extern u8 lbl_80159434[];
extern u8 lbl_80159440[];
extern u8 lbl_80159450[];
extern u8 lbl_8029F4BC[];
extern u8 lbl_8015946C[];
extern u8 lbl_8029F45C[];
extern u8 lbl_80159480[];
extern u8 lbl_80159494[];
extern u8 lbl_801594AC[];
extern u8 lbl_801594C4[];
extern u8 lbl_801594E0[];
extern u8 lbl_801594FC[];
extern u8 lbl_80159514[];
extern u8 lbl_80159524[];
extern u8 lbl_80159538[];
extern u8 lbl_8015954C[];
extern u8 lbl_8029F4C4[];
extern u8 lbl_80159568[];
extern u8 lbl_80159580[];
extern u8 lbl_80159598[];
extern u8 lbl_8029F478[];
extern u8 lbl_801595A4[];
extern u8 lbl_801595C4[];
extern u8 lbl_801595D4[];
extern u8 lbl_801595F0[];
extern u8 lbl_80159600[];
extern u8 lbl_8015960C[];
extern u8 lbl_80159628[];
extern u8 lbl_80159638[];
extern u8 lbl_8015965C[];
extern u8 lbl_8015967C[];
extern u8 lbl_80159688[];
extern u8 lbl_801596A8[];
extern u8 lbl_801596C8[];
extern u8 lbl_801596E8[];
extern u8 lbl_80159708[];
extern u8 lbl_8015971C[];
extern u8 lbl_80159738[];
extern u8 lbl_80159760[];
extern u8 lbl_8015977C[];
extern u8 lbl_8015979C[];
extern u8 lbl_8029F47C[];
extern u8 lbl_801597C4[];
extern u8 lbl_801597D8[];
extern u8 lbl_8029F4CC[];
extern u8 lbl_801597F8[];
extern u8 lbl_80159804[];
extern u8 lbl_80159824[];
extern u8 lbl_80159844[];
extern u8 lbl_80159860[];
extern u8 lbl_80159878[];
extern u8 lbl_801598A0[];
extern u8 lbl_801598B0[];
extern u8 lbl_801598D0[];
extern u8 lbl_801598EC[];
extern u8 lbl_8015990C[];
extern u8 lbl_8015992C[];
extern u8 lbl_80159938[];
extern u8 lbl_8015995C[];
extern u8 lbl_80159974[];
extern u8 lbl_8015998C[];
extern u8 lbl_8015999C[];
extern u8 lbl_8029F444[];
extern u8 lbl_801599B8[];
extern u8 lbl_801599CC[];
extern u8 lbl_801599EC[];
extern u8 lbl_801599F8[];
extern u8 lbl_8029F4D4[];
extern u8 lbl_80159A14[];
extern u8 lbl_80159A34[];
extern u8 lbl_80159A44[];
extern u8 lbl_80159A60[];
extern u8 lbl_80159A80[];
extern u8 lbl_80159A9C[];
extern u8 lbl_80159AAC[];
extern u8 lbl_80159ACC[];
extern u8 lbl_80159AF0[];
extern u8 lbl_80159B10[];
extern u8 lbl_80159B28[];
extern u8 lbl_80159B40[];
extern u8 lbl_80159B54[];
extern u8 lbl_80159B70[];
extern u8 lbl_80159B88[];
extern u8 lbl_80159B9C[];
extern u8 lbl_80159BB8[];
extern u8 lbl_80159BD4[];
extern u8 lbl_80159BF0[];
extern u8 lbl_80159C08[];
extern u8 lbl_80159C14[];
extern u8 lbl_80159C24[];
extern u8 lbl_80159C34[];
extern u8 lbl_80159C40[];
extern u8 lbl_80159C64[];
extern u8 lbl_80159C80[];
extern u8 lbl_8029F4DC[];
extern u8 lbl_80159CA4[];
extern u8 lbl_80159CC0[];
extern u8 lbl_80159CD4[];
extern u8 lbl_80159CF4[];
extern u8 lbl_8029F4E4[];
extern u8 lbl_80159D10[];
extern u8 lbl_8029F4EC[];
extern u8 lbl_80159D24[];
extern u8 lbl_80159D48[];
extern u8 lbl_80159D70[];
extern u8 lbl_80159D98[];
extern u8 lbl_80159DB4[];
extern u8 lbl_80159DD0[];
extern u8 lbl_80159DF4[];
extern u8 lbl_80159E0C[];
extern u8 lbl_80159E28[];
extern u8 lbl_80159E3C[];
extern u8 lbl_80159E4C[];
extern u8 lbl_80159E64[];
extern u8 lbl_80159E70[];
extern u8 lbl_8029F4F4[];
extern u8 lbl_8029F454[];
extern u8 lbl_80159E80[];
extern u8 lbl_80159EA4[];
extern u8 lbl_80159EC0[];
extern u8 lbl_80159EDC[];
extern u8 lbl_80159EF0[];
extern u8 lbl_80159F04[];
extern u8 lbl_80159F20[];
extern u8 lbl_80159F3C[];
extern u8 lbl_80159F50[];
extern u8 lbl_80159F74[];
extern u8 lbl_80159F88[];
extern u8 lbl_80159F94[];
extern u8 lbl_80159FB4[];
extern u8 lbl_80159FD0[];
extern u8 lbl_80159FF4[];
extern u8 lbl_8015A01C[];
extern u8 lbl_8015A044[];
extern u8 lbl_8015A06C[];
extern u8 lbl_8015A080[];
extern u8 lbl_8015A0A0[];
extern u8 lbl_8015A0B8[];
extern u8 lbl_8015A0DC[];
extern u8 lbl_8015A104[];
extern u8 lbl_8015A12C[];
extern u8 lbl_8015A148[];
extern u8 lbl_8015A15C[];
extern u8 lbl_8015A180[];
extern u8 lbl_8015A1A4[];
extern u8 lbl_8015A1B0[];
extern u8 lbl_8015A1D8[];
extern u8 lbl_8015A1FC[];
extern u8 lbl_8015A218[];
extern u8 lbl_8015A240[];
extern u8 lbl_8015A25C[];
extern u8 lbl_8015A280[];
extern u8 lbl_8015A298[];
extern u8 lbl_8015A2AC[];
extern u8 lbl_8015A2D0[];
extern u8 lbl_8015A2E8[];
extern u8 lbl_8015A30C[];
extern u8 lbl_8015A31C[];
extern u8 lbl_8015A328[];
extern u8 lbl_8015A33C[];
extern u8 lbl_8015A348[];
extern u8 lbl_8015A36C[];
extern u8 lbl_8015A380[];
extern u8 lbl_801581A0[];
extern u8 lbl_801581C0[];
extern u8 lbl_8015A39C[];
extern u8 lbl_8015A3BC[];
extern u8 lbl_8015A3D0[];
extern u8 lbl_8015A3E8[];
extern u8 lbl_80158240[];
extern u8 lbl_8015A40C[];
extern u8 lbl_8015A424[];
extern u8 lbl_8015A438[];
extern u8 lbl_8015A444[];
extern u8 lbl_8015A45C[];
extern u8 lbl_8015A47C[];
extern u8 lbl_8015A49C[];
extern u8 lbl_8015A4C0[];
extern u8 lbl_8015A4D4[];
extern u8 lbl_8015A4F8[];
extern u8 lbl_8015A510[];
extern u8 lbl_8015A51C[];
extern u8 lbl_8015A540[];
extern u8 lbl_8015A560[];
extern u8 lbl_8015A578[];
extern u8 lbl_8015A598[];
extern u8 lbl_8015A5B4[];
extern u8 lbl_8015A5D4[];
extern u8 lbl_8015A5E4[];
extern u8 lbl_8015A5F0[];
extern u8 lbl_8015A614[];
extern u8 lbl_8015A63C[];
extern u8 lbl_8015A660[];
extern u8 lbl_8015A680[];
extern u8 lbl_8015A6A4[];
extern u8 lbl_8015A6CC[];
extern u8 lbl_8015A6F4[];
extern u8 lbl_8029F4FC[];
extern u8 lbl_8015A71C[];
extern u8 lbl_8015A738[];
extern u8 lbl_8015A75C[];
extern u8 lbl_8015A784[];
extern u8 lbl_8015A7AC[];
extern u8 lbl_8029F504[];
extern u8 lbl_8015A7D4[];
extern u8 lbl_8015A7FC[];
extern u8 lbl_8015A808[];
extern u8 lbl_8015A82C[];
extern u8 lbl_8015A838[];
extern u8 lbl_8015A858[];
extern u8 lbl_8015A87C[];
extern u8 lbl_8029F50C[];
extern u8 lbl_8015A88C[];
extern u8 lbl_8015A8AC[];
extern u8 lbl_8015A8BC[];
extern u8 lbl_8015A8DC[];
extern u8 lbl_8015A8F8[];
extern u8 lbl_8015A914[];
extern u8 lbl_8015A934[];
extern u8 lbl_8015A95C[];
extern u8 lbl_8015A984[];
extern u8 lbl_8015A9B0[];
extern u8 lbl_8015A9D8[];
extern u8 lbl_8015A9F8[];
extern u8 lbl_8015AA18[];
extern u8 lbl_8015AA24[];
extern u8 lbl_8015AA34[];
extern u8 lbl_8015AA50[];
extern u8 lbl_8029F514[];
extern u8 lbl_8015AA64[];
extern u8 lbl_8015AA7C[];
extern u8 lbl_8015AAA8[];
extern u8 lbl_8015AAB4[];
extern u8 lbl_8015AAD8[];
extern u8 lbl_8015AAE8[];
extern u8 lbl_8015AB00[];
extern u8 lbl_8015AB14[];
extern u8 lbl_8015AB24[];
extern u8 lbl_8015AB4C[];
extern u8 lbl_8015AB64[];
extern u8 lbl_8015AB80[];
extern u8 lbl_8015ABA0[];
extern u8 lbl_8015ABB8[];
extern u8 lbl_8015ABD8[];
extern u8 lbl_8015ABF8[];
extern u8 lbl_8015AC04[];
extern u8 lbl_8015AC18[];
extern u8 lbl_8029F51C[];
extern u8 lbl_8015AC30[];
extern u8 lbl_8015AC50[];
extern u8 lbl_8015AC64[];
extern u8 lbl_8015AC84[];
extern u8 lbl_8015ACA8[];
extern u8 lbl_8015ACB8[];
extern u8 lbl_8029F3F0[];
extern u8 lbl_8015ACD8[];
extern u8 lbl_8015AD00[];
extern u8 lbl_8015AD18[];
extern u8 lbl_8015AD24[];
extern u8 lbl_8015AD3C[];
extern u8 lbl_8015AD50[];
extern u8 lbl_8015AD70[];
extern u8 lbl_8015AD8C[];
extern u8 lbl_8015ADA8[];
extern u8 lbl_8029F524[];
extern u8 lbl_8015ADB8[];
extern u8 lbl_8015ADC4[];
extern u8 lbl_8015ADE8[];
extern u8 lbl_8015AE0C[];
extern u8 lbl_8015AE30[];
extern u8 lbl_8015AE40[];
extern u8 lbl_8015AE5C[];
extern u8 lbl_8015AE6C[];
extern u8 lbl_8015AE78[];
extern u8 lbl_8015AE94[];
extern u8 lbl_8015AEA4[];
extern u8 lbl_8015AEB4[];
extern u8 lbl_8015AED0[];
extern u8 lbl_8015AEEC[];
extern u8 lbl_8015AF00[];
extern u8 lbl_8015AF20[];
extern u8 lbl_8015AF44[];
extern u8 lbl_8015AF64[];
extern u8 lbl_8015AF78[];
extern u8 lbl_8015AF8C[];
extern u8 lbl_8015AFA8[];
extern u8 lbl_8015AFB4[];
extern u8 lbl_8015AFD0[];
extern u8 lbl_8015AFE4[];
extern u8 lbl_8015B000[];
extern u8 lbl_8015B00C[];
extern u8 lbl_8015B028[];
extern u8 lbl_8015B040[];
extern u8 lbl_8015B060[];
extern u8 lbl_8015B080[];
extern u8 lbl_8015B08C[];
extern u8 lbl_8015B09C[];
extern u8 lbl_801582B4[];
extern u8 lbl_8015B0AC[];
extern u8 lbl_8015B0CC[];
extern u8 lbl_8015B0D8[];
extern u8 lbl_8029F52C[];
extern u8 lbl_8015B0FC[];
extern u8 lbl_8015B11C[];
extern u8 lbl_8015B134[];
extern u8 lbl_8015B150[];
extern u8 lbl_8015B168[];
extern u8 lbl_8015B174[];
extern u8 lbl_8015B180[];
extern u8 lbl_8015B19C[];
extern u8 lbl_8015B1B8[];
extern u8 lbl_8015B1D8[];
extern u8 lbl_8015B1E4[];
extern u8 lbl_8015B208[];
extern u8 lbl_8015B22C[];
extern u8 lbl_8015B24C[];
extern u8 lbl_8015B26C[];
extern u8 lbl_8015B278[];
extern u8 lbl_8015B298[];
extern u8 lbl_8015B2B4[];
extern u8 lbl_8015B2D0[];
extern u8 lbl_8015B2F0[];
extern u8 lbl_8015B304[];
extern u8 lbl_8015B324[];
extern u8 lbl_8015B348[];
extern u8 lbl_8015B368[];
extern u8 lbl_8015B374[];
extern u8 lbl_8015B38C[];
extern u8 lbl_8015B3B4[];
extern u8 lbl_8015B3D0[];
extern u8 lbl_8015B3E4[];
extern u8 lbl_8015B3FC[];
extern u8 lbl_8015B420[];
extern u8 lbl_8015B430[];
extern u8 lbl_8015B44C[];
extern u8 lbl_8015B474[];
extern u8 lbl_8015B488[];
extern u8 lbl_8015B4A0[];
extern u8 lbl_8015B4B0[];
extern u8 lbl_8015B4DC[];
extern u8 lbl_8015B4EC[];
extern u8 lbl_8015B4F8[];
extern u8 lbl_8015B51C[];
extern u8 lbl_8015B528[];
extern u8 lbl_8015B548[];
extern u8 lbl_8015B554[];
extern u8 lbl_8015B560[];
extern u8 lbl_8015B578[];
extern u8 lbl_8015B594[];
extern u8 lbl_8015B5B8[];
extern u8 lbl_8015B5C8[];
extern u8 lbl_8015B5EC[];
extern u8 lbl_8015B5F8[];
extern u8 lbl_8015B608[];
extern u8 lbl_8015B630[];
extern u8 lbl_8015B64C[];
extern u8 lbl_8015B658[];
extern u8 lbl_8015B670[];
extern u8 lbl_8015B68C[];
extern u8 lbl_8015B69C[];
extern u8 lbl_8015B6A8[];
extern u8 lbl_8015B6BC[];
extern u8 lbl_8015B6D0[];
extern u8 lbl_8015B6EC[];
extern u8 lbl_8015B708[];
extern u8 lbl_8015B71C[];
extern u8 lbl_8015B728[];
extern u8 lbl_8015B748[];
extern u8 lbl_8029F534[];
extern u8 lbl_8015B764[];
extern u8 lbl_8015B770[];
extern u8 lbl_8015B790[];
extern u8 lbl_8015B7B0[];
extern u8 lbl_8029F53C[];
extern u8 lbl_8015B7D0[];
extern u8 lbl_8015B7F0[];
extern u8 lbl_8015B808[];
extern u8 lbl_8015B814[];
extern u8 lbl_8015B820[];
extern u8 lbl_8015B830[];
extern u8 lbl_8015B848[];
extern u8 lbl_8015B874[];
extern u8 lbl_8015B890[];
extern u8 lbl_8015B8A8[];
extern u8 lbl_8015B8D0[];
extern u8 lbl_8015B8DC[];
extern u8 lbl_8015B8F8[];
extern u8 lbl_8029F544[];
extern u8 lbl_8015B920[];
extern u8 lbl_8015B944[];
extern u8 lbl_8015B968[];
extern u8 lbl_8015B984[];
extern u8 lbl_8015B99C[];
extern u8 lbl_8015B9B8[];
extern u8 lbl_8015B9D8[];
extern u8 lbl_8015BA00[];
extern u8 lbl_8015BA2C[];
extern u8 lbl_8015BA44[];
extern u8 lbl_8015BA54[];
extern u8 lbl_8015BA60[];
extern u8 lbl_8015BA74[];
extern u8 lbl_8015BA94[];
extern u8 lbl_8015BAA0[];
extern u8 lbl_8015BAC0[];
extern u8 lbl_8015BAD4[];
extern u8 lbl_8015BAEC[];
extern u8 lbl_8015BB0C[];
extern u8 lbl_8015BB30[];
extern u8 lbl_8015BB40[];
extern u8 lbl_8015BB64[];
extern u8 lbl_8015BB74[];
extern u8 lbl_8015BB84[];
extern u8 lbl_8015BB9C[];
extern u8 lbl_8015BBB8[];
extern u8 lbl_8015BBDC[];
extern u8 lbl_8029F54C[];
extern u8 lbl_8015BBF4[];
extern u8 lbl_8015BC10[];
extern u8 lbl_8015BC1C[];
extern u8 lbl_8015BC40[];
extern u8 lbl_8015BC58[];
extern u8 lbl_8015BC6C[];
extern u8 lbl_8015BC84[];
extern u8 lbl_8015BCA0[];
extern u8 lbl_8015BCBC[];
extern u8 lbl_8015BCCC[];
extern u8 lbl_8015BCDC[];
extern u8 lbl_8015BCF0[];
extern u8 lbl_8015BD14[];
extern u8 lbl_8015BD20[];
extern u8 lbl_8015BD48[];
extern u8 lbl_8015BD74[];
extern u8 lbl_8015BDA0[];
extern u8 lbl_8015BDB8[];
extern u8 lbl_8015BDDC[];
extern u8 lbl_8015BDF4[];
extern u8 lbl_8015BE10[];
extern u8 lbl_8015BE2C[];
extern u8 lbl_8015BE38[];
extern u8 lbl_8015BE44[];
extern u8 lbl_8029F554[];
extern u8 lbl_8015BE68[];
extern u8 lbl_8015BE80[];
extern u8 lbl_8015BE94[];
extern u8 lbl_8029F55C[];
extern u8 lbl_8015BEB0[];
extern u8 lbl_8015BECC[];
extern u8 lbl_8015BEE4[];
extern u8 lbl_8015BEF4[];
extern u8 lbl_8015BF0C[];
extern u8 lbl_8015BF24[];
extern u8 lbl_8015BF38[];
extern u8 lbl_8015BF50[];
extern u8 lbl_8029F564[];
extern u8 lbl_8015BF64[];
extern u8 lbl_8015BF80[];
extern u8 lbl_8015BFA4[];
extern u8 lbl_8015BFB4[];
extern u8 lbl_8015BFC4[];
extern u8 lbl_8015BFE8[];
extern u8 lbl_8015BFFC[];
extern u8 lbl_8015C018[];
extern u8 lbl_8015C028[];
extern u8 lbl_8015C040[];
extern u8 lbl_8015C068[];
extern u8 lbl_8015C08C[];
extern u8 lbl_8015C0A8[];
extern u8 lbl_8015C0BC[];
extern u8 lbl_8015C0DC[];
extern u8 lbl_8015C0F8[];
extern u8 lbl_8015C114[];
extern u8 lbl_8015C12C[];
extern u8 lbl_8015C144[];
extern u8 lbl_8015C154[];
extern u8 lbl_8015C170[];
extern u8 lbl_8015C188[];
extern u8 lbl_8015C19C[];
extern u8 lbl_8015C1A8[];
extern u8 lbl_8015C1C4[];
extern u8 lbl_8015C1E0[];
extern u8 lbl_8015C1EC[];
extern u8 lbl_8015C20C[];
extern u8 lbl_8015C22C[];
extern u8 lbl_8015C23C[];
extern u8 lbl_8015C250[];
extern u8 lbl_8015C268[];
extern u8 lbl_8015C28C[];
extern u8 lbl_8015C298[];
extern u8 lbl_8015C2A4[];
extern u8 lbl_8015C2CC[];
extern u8 lbl_8015C2F4[];
extern u8 lbl_8015C310[];
extern u8 lbl_8015C32C[];
extern u8 lbl_8015C344[];
extern u8 lbl_8015C35C[];
extern u8 lbl_8015C378[];
extern u8 lbl_8015C388[];
extern u8 lbl_8015C3B4[];
extern u8 lbl_8015C3D0[];
extern u8 lbl_8015C3F4[];
extern u8 lbl_8015C414[];
extern u8 lbl_8015C434[];
extern u8 lbl_8015C448[];
extern u8 lbl_8015C464[];
extern u8 lbl_8015C48C[];
extern u8 lbl_8015C4A4[];
extern u8 lbl_8015C4C8[];
extern u8 lbl_8015C4E8[];
extern u8 lbl_8015C500[];
extern u8 lbl_8015C518[];
extern u8 lbl_8015C53C[];
extern u8 lbl_8015C558[];
extern u8 lbl_8015C570[];
extern u8 lbl_8015C590[];
extern u8 lbl_8015C5A0[];
extern u8 lbl_8015C5C4[];
extern u8 lbl_8029F56C[];
extern u8 lbl_8015C5E4[];
extern u8 lbl_8015C5F8[];
extern u8 lbl_8015C614[];
extern u8 lbl_8015C620[];
extern u8 lbl_8029F574[];
extern u8 lbl_8015C644[];
extern u8 lbl_8015C66C[];
extern u8 lbl_8015C68C[];
extern u8 lbl_8015C6B0[];
extern u8 lbl_8015C6CC[];
extern u8 lbl_8015C6EC[];
extern u8 lbl_8015C700[];
extern u8 lbl_8015C71C[];
extern u8 lbl_8015C740[];
extern u8 lbl_8015C750[];
extern u8 lbl_8029F57C[];
extern u8 lbl_8015C770[];
extern u8 lbl_8015C794[];
extern u8 lbl_8015C7B4[];
extern u8 lbl_8015C7C8[];
extern u8 lbl_8015C7E0[];
extern u8 lbl_8015C7FC[];
extern u8 lbl_8015C818[];
extern u8 lbl_8015C82C[];
extern u8 lbl_8015C850[];
extern u8 lbl_8015C85C[];
extern u8 lbl_8015C87C[];
extern u8 lbl_8015C8A4[];
extern u8 lbl_8015C8B0[];
extern u8 lbl_8015C8CC[];
extern u8 lbl_8015C8DC[];
extern u8 lbl_8015C8F4[];
extern u8 lbl_8015C910[];
extern u8 lbl_8015C938[];
extern u8 lbl_8015C954[];
extern u8 lbl_8015C978[];
extern u8 lbl_8015C98C[];
extern u8 lbl_8015C9A4[];
extern u8 lbl_8015C9BC[];
extern u8 lbl_8015C9CC[];
extern u8 lbl_8015C9EC[];
extern u8 lbl_8015CA00[];
extern u8 lbl_8015CA18[];
extern u8 lbl_8015CA40[];
extern u8 lbl_8015CA6C[];
extern u8 lbl_8029F584[];
extern u8 lbl_8015CA90[];
extern u8 lbl_8015CAA0[];
extern u8 lbl_8015CAB4[];
extern u8 lbl_8015CAD8[];
extern u8 lbl_8015CAF8[];
extern u8 lbl_8029F58C[];
extern u8 lbl_8015CB1C[];
extern u8 lbl_8015CB40[];
extern u8 lbl_8015CB50[];
extern u8 lbl_8015CB7C[];
extern u8 lbl_8015CB90[];
extern u8 lbl_8029F594[];
extern u8 lbl_8015CBB0[];
extern u8 lbl_8015CBD4[];
extern u8 lbl_8015CC00[];
extern u8 lbl_8015CC1C[];
extern u8 lbl_8015CC38[];
extern u8 lbl_8015CC58[];
extern u8 lbl_8015CC84[];
extern u8 lbl_8015CCA8[];
extern u8 lbl_8015CCC0[];
extern u8 lbl_8015CCD8[];
extern u8 lbl_8015CCE4[];
extern u8 lbl_8015CCF4[];
extern u8 lbl_8015CD14[];
extern u8 lbl_8015CD34[];
extern u8 lbl_8015CD50[];
extern u8 lbl_8015CD70[];
extern u8 lbl_8015CD8C[];
extern u8 lbl_8015CDA0[];
extern u8 lbl_8015CDBC[];
extern u8 lbl_8015CDDC[];
extern u8 lbl_8015CDEC[];
extern u8 lbl_8015CE14[];
extern u8 lbl_8015CE28[];
extern u8 lbl_8015CE38[];
extern u8 lbl_8015CE64[];
extern u8 lbl_8015CE88[];
extern u8 lbl_8015CE94[];
extern u8 lbl_8015CEB8[];
extern u8 lbl_8015CEE8[];
extern u8 lbl_8015CF0C[];
extern u8 lbl_8015CF20[];
extern u8 lbl_8015CF40[];
extern u8 lbl_8015CF54[];
extern u8 lbl_8015CF7C[];
extern u8 lbl_8015CFA4[];
extern u8 lbl_8015CFC8[];
extern u8 lbl_8015CFDC[];
extern u8 lbl_8015CFF0[];
extern u8 lbl_8015D010[];
extern u8 lbl_8015D038[];
extern u8 lbl_8015D050[];
extern u8 lbl_8015D06C[];
extern u8 lbl_8015D094[];
extern u8 lbl_8015D0C0[];
extern u8 lbl_8015D0DC[];
extern u8 lbl_8015D0F8[];
extern u8 lbl_8015D10C[];
extern u8 lbl_8015D134[];
extern u8 lbl_8015D148[];
extern u8 lbl_8015D160[];
extern u8 lbl_8015D180[];
extern u8 lbl_8015D19C[];
extern u8 lbl_8015D1B4[];
extern u8 lbl_8015D1C0[];
extern u8 lbl_8015D1D0[];
extern u8 lbl_8015D1E0[];
extern u8 lbl_8015D200[];
extern u8 lbl_8015D210[];
extern u8 lbl_8015D230[];
extern u8 lbl_8015D254[];
extern u8 lbl_8015D270[];
extern u8 lbl_8015D290[];
extern u8 lbl_8015D2A4[];
extern u8 lbl_8015D2C8[];
extern u8 lbl_8015D2E4[];
extern u8 lbl_8015D2F8[];
extern u8 lbl_801588D4[];
extern u8 lbl_8015D31C[];
extern u8 lbl_8015D334[];
extern u8 lbl_8015D348[];
extern u8 lbl_8015D360[];
extern u8 lbl_8015D370[];
extern u8 lbl_8015D38C[];
extern u8 lbl_8015D3A8[];
extern u8 lbl_8015D3BC[];
extern u8 lbl_8015D3E4[];
extern u8 lbl_8015D404[];
extern u8 lbl_8015D414[];
extern u8 lbl_8015D43C[];
extern u8 lbl_8015D45C[];
extern u8 lbl_8015D47C[];
extern u8 lbl_8015D498[];
extern u8 lbl_8015D4B4[];
extern u8 lbl_8015D4CC[];
extern u8 lbl_8015D4F0[];
extern u8 lbl_8015D50C[];
extern u8 lbl_8015D530[];
extern u8 lbl_8015D550[];
extern u8 lbl_8015D574[];
extern u8 lbl_8015D590[];
extern u8 lbl_8015D5B8[];
extern u8 lbl_8015D5E0[];
extern u8 lbl_8015D5EC[];
extern u8 lbl_8015D604[];
extern u8 lbl_8015D624[];
extern u8 lbl_8015D64C[];
extern u8 lbl_8015D668[];
extern u8 lbl_8015D674[];
extern u8 lbl_8015D69C[];
extern u8 lbl_8015D6B8[];
extern u8 lbl_8015D6D8[];
extern u8 lbl_8015D6E8[];
extern u8 lbl_8015D70C[];
extern u8 lbl_8015D72C[];
extern u8 lbl_8015D750[];
extern u8 lbl_8015D764[];
extern u8 lbl_8015D780[];
extern u8 lbl_8015D798[];
extern u8 lbl_8015D7BC[];
extern u8 lbl_8015D7D8[];
extern u8 lbl_8015D7FC[];
extern u8 lbl_8015D820[];
extern u8 lbl_8015D84C[];
extern u8 lbl_8015D874[];
extern u8 lbl_8015D898[];
extern u8 lbl_8015D8C0[];
extern u8 lbl_8015D8DC[];
extern u8 lbl_8015D8F4[];
extern u8 lbl_8029F59C[];
extern u8 lbl_8015D910[];
extern u8 lbl_8015D934[];
extern u8 lbl_8015D948[];
extern u8 lbl_8015D95C[];
extern u8 lbl_8015D96C[];
extern u8 lbl_8015D990[];
extern u8 lbl_8015D9B4[];
extern u8 lbl_8015D9C0[];
extern u8 lbl_8015D9D8[];
extern u8 lbl_8015D9E8[];
extern u8 lbl_8015D9F8[];
extern u8 lbl_8015DA20[];
extern u8 lbl_8015DA44[];
extern u8 lbl_8015DA68[];
extern u8 lbl_8015DA90[];
extern u8 lbl_8015DAB0[];
extern u8 lbl_8015DAD4[];
extern u8 lbl_8015DAE8[];
extern u8 lbl_8015DAFC[];
extern u8 lbl_8015DB18[];
extern u8 lbl_8015DB28[];
extern u8 lbl_8015DB48[];
extern u8 lbl_8015DB60[];
extern u8 lbl_8015DB78[];
extern u8 lbl_8015DB98[];
extern u8 lbl_8015DBA8[];
extern u8 lbl_8015DBC8[];
extern u8 lbl_8015DBE0[];
extern u8 lbl_8015DBFC[];
extern u8 lbl_8015DC14[];
extern u8 lbl_8015DC20[];
extern u8 lbl_8015DC40[];
extern u8 lbl_8015DC58[];
extern u8 lbl_8015DC78[];
extern u8 lbl_8015DC94[];
extern u8 lbl_8015DCB0[];
extern u8 lbl_8015DCD4[];
extern u8 lbl_8015DCFC[];
extern u8 lbl_8015DD20[];
extern u8 lbl_8015DD38[];
extern u8 lbl_8015DD50[];
extern u8 lbl_8015DD70[];
extern u8 lbl_8015DD8C[];
extern u8 lbl_8015DDA8[];
extern u8 lbl_8015DDB4[];
extern u8 lbl_8015DDD8[];
extern u8 lbl_8015DDFC[];
extern u8 lbl_8015DE14[];
extern u8 lbl_8015DE28[];
extern u8 lbl_8015DE48[];
extern u8 lbl_8015DE5C[];
extern u8 lbl_8015DE80[];
extern u8 lbl_8015DE94[];
extern u8 lbl_8015DEAC[];
extern u8 lbl_8029F5A4[];
extern u8 lbl_8015DEC8[];
extern u8 lbl_8015DEEC[];
extern u8 lbl_8015DF0C[];
extern u8 lbl_8015DF2C[];
extern u8 lbl_8015DF3C[];
extern u8 lbl_8015DF50[];
extern u8 lbl_8015DF64[];
extern u8 lbl_8015DF7C[];
extern u8 lbl_8015DF9C[];
extern u8 lbl_8015DFA8[];
extern u8 lbl_8015DFB4[];
extern u8 lbl_8015DFC8[];
extern u8 lbl_8015DFE8[];
extern u8 lbl_8029F5AC[];
extern u8 lbl_8015E000[];
extern u8 lbl_8015E014[];
extern u8 lbl_8029F5B4[];
extern u8 lbl_8015E028[];
extern u8 lbl_8015E044[];
extern u8 lbl_8015E064[];
extern u8 lbl_8015E07C[];
extern u8 lbl_8015E0A4[];
extern u8 lbl_8015E0B0[];
extern u8 lbl_8015E0D4[];
extern u8 lbl_8015E0F4[];
extern u8 lbl_8015E104[];
extern u8 lbl_8015E110[];
extern u8 lbl_8015E128[];
extern u8 lbl_8015E148[];
extern u8 lbl_8015E168[];
extern u8 lbl_8015E180[];
extern u8 lbl_8015E190[];
extern u8 lbl_8015E1AC[];
extern u8 lbl_8015E1C8[];
extern u8 lbl_8015E1E0[];
extern u8 lbl_8015E1F8[];
extern u8 lbl_8015E210[];
extern u8 lbl_8015E21C[];
extern u8 lbl_8015E23C[];
extern u8 lbl_8015E25C[];
extern u8 lbl_8015E27C[];
extern u8 lbl_8015E298[];
extern u8 lbl_8029F5B8[];
extern u8 lbl_8015E2B4[];
extern u8 lbl_8015E2CC[];
extern u8 lbl_8015E2E4[];
extern u8 lbl_8015E2F8[];
extern u8 lbl_8015E308[];
extern u8 lbl_8015E320[];
extern u8 lbl_8015E330[];
extern u8 lbl_8015E34C[];
extern u8 lbl_8015E358[];
extern u8 lbl_8015E374[];
extern u8 lbl_8015E384[];
extern u8 lbl_8015E3A0[];
extern u8 lbl_8015E3B0[];
extern u8 lbl_8015E3CC[];
extern u8 lbl_8015E3F0[];
extern u8 lbl_8029F5C0[];
extern u8 lbl_8015E404[];
extern u8 lbl_8015E41C[];
extern u8 lbl_8015E428[];
extern u8 lbl_8015E440[];
extern u8 lbl_8015E45C[];
extern u8 lbl_8015E46C[];
extern u8 lbl_8015E47C[];
extern u8 lbl_8015E48C[];
extern u8 lbl_8015E4A0[];
extern u8 lbl_8015E4BC[];
extern u8 lbl_8015E4D8[];
extern u8 lbl_8015E4E4[];
extern u8 lbl_8015E4F4[];
extern u8 lbl_8015E510[];
extern u8 lbl_8015E528[];
extern u8 lbl_8015E53C[];
extern u8 lbl_8015E550[];
extern u8 lbl_8015E55C[];
extern u8 lbl_8015E574[];
extern u8 lbl_8015E584[];
extern u8 lbl_8015E59C[];
extern u8 lbl_8015E5AC[];
extern u8 lbl_8015E5C4[];
extern u8 lbl_8015E5D4[];
extern u8 lbl_8015E5F0[];
extern u8 lbl_8015E60C[];
extern u8 lbl_8015E624[];
extern u8 lbl_8029F5C8[];
extern u8 lbl_8015E638[];
extern u8 lbl_8015E658[];
extern u8 lbl_8029F5D0[];
extern u8 lbl_8015E674[];
extern u8 lbl_8015E694[];
extern u8 lbl_8015E6A4[];
extern u8 lbl_8015E6C8[];
extern u8 lbl_8015E6DC[];
extern u8 lbl_8015E6E8[];
extern u8 lbl_8015E6F8[];
extern u8 lbl_8015E708[];
extern u8 lbl_8015E71C[];
extern u8 lbl_8015E73C[];
extern u8 lbl_8015E75C[];
extern u8 lbl_8015E774[];
extern u8 lbl_8015E790[];
extern u8 lbl_8015E7B0[];
extern u8 lbl_8015E7C8[];
extern u8 lbl_8015E7E4[];
extern u8 lbl_8015E804[];
extern u8 lbl_8029F5D8[];
extern u8 lbl_8015E810[];
extern u8 lbl_8015E82C[];
extern u8 lbl_8015E850[];
extern u8 lbl_8015E874[];
extern u8 lbl_8015E894[];
extern u8 lbl_8015E8A8[];
extern u8 lbl_8015E8C4[];
extern u8 lbl_8015E8D8[];
extern u8 lbl_8015E8F0[];
extern u8 lbl_8015E904[];
extern u8 lbl_8015E910[];
extern u8 lbl_8015E924[];
extern u8 lbl_8015E940[];
extern u8 lbl_8015E950[];
extern u8 lbl_8015E96C[];
extern u8 lbl_8015E980[];
extern u8 lbl_8015E998[];
extern u8 lbl_8015E9B4[];
extern u8 lbl_8015E9D0[];
extern u8 lbl_8015E9E4[];
extern u8 lbl_8015EA00[];
extern u8 lbl_8015EA14[];
extern u8 lbl_8015EA24[];
extern u8 lbl_8015EA3C[];
extern u8 lbl_8015EA48[];
extern u8 lbl_8029F5E0[];
extern u8 lbl_8015EA60[];
extern u8 lbl_8029F5E8[];
extern u8 lbl_8015EA7C[];
extern u8 lbl_8029F5F0[];
extern u8 lbl_8015EA90[];
extern u8 lbl_8015EAB0[];
extern u8 lbl_8029F5F4[];
extern u8 lbl_8015EAC4[];
extern u8 lbl_8015EAD0[];
extern u8 lbl_8015EAEC[];
extern u8 lbl_8015EB08[];
extern u8 lbl_8015EB18[];
extern u8 lbl_8015EB2C[];
extern u8 lbl_8015EB44[];
extern u8 lbl_8015EB58[];
extern u8 lbl_8015EB74[];
extern u8 lbl_8015EB80[];
extern u8 lbl_8015EB90[];
extern u8 lbl_8015EBA8[];
extern u8 lbl_8015EBBC[];
extern u8 lbl_8015EBD4[];
extern u8 lbl_8015EC00[];
extern u8 lbl_8015EC28[];
extern u8 lbl_8015EC40[];
extern u8 lbl_8015EC64[];
extern u8 lbl_8015EC80[];
extern u8 lbl_8015EC8C[];
extern u8 lbl_8029F5FC[];
extern u8 lbl_8015ECAC[];
extern u8 lbl_8015ECB8[];
extern u8 lbl_8029F600[];
extern u8 lbl_8015ECD0[];
extern u8 lbl_8015ECE4[];
extern u8 lbl_8015ECF4[];
extern u8 lbl_8015ED10[];
extern u8 lbl_8015ED20[];
extern u8 lbl_8015ED38[];
extern u8 lbl_8015ED54[];
extern u8 lbl_8015ED70[];
extern u8 lbl_8015ED7C[];
extern u8 lbl_8015ED98[];
extern u8 lbl_8015EDB4[];
extern u8 lbl_8015EDC8[];
extern u8 lbl_8015EDD8[];
extern u8 lbl_8015EDEC[];
extern u8 lbl_8015EE0C[];
extern u8 lbl_8015EE34[];
extern u8 lbl_8015EE48[];
extern u8 lbl_8015EE58[];
extern u8 lbl_8015EE7C[];
extern u8 lbl_8015EE94[];
extern u8 lbl_8015EEB0[];
extern u8 lbl_8015EEC0[];
extern u8 lbl_8015EECC[];
extern u8 lbl_8015EEF0[];
extern u8 lbl_8015EF18[];
extern u8 lbl_8015EF30[];
extern u8 lbl_8015EF4C[];
extern u8 lbl_8015EF68[];
extern u8 lbl_8015EF90[];
extern u8 lbl_8015EFB8[];
extern u8 lbl_8015EFCC[];
extern u8 lbl_8015EFE4[];
extern u8 lbl_8015EFF4[];
extern u8 lbl_8015F000[];
extern u8 lbl_8015F010[];
extern u8 lbl_8015F028[];
extern u8 lbl_8015F044[];
extern u8 lbl_8015F054[];
extern u8 lbl_8015F078[];
extern u8 lbl_8029F608[];
extern u8 lbl_8015F098[];
extern u8 lbl_8015F0BC[];
extern u8 lbl_8015F0E0[];
extern u8 lbl_8015F0F0[];
extern u8 lbl_8015F0FC[];
extern u8 lbl_8015F120[];
extern u8 lbl_8015F140[];
extern u8 lbl_8015F150[];
extern u8 lbl_8015F15C[];
extern u8 lbl_8015F17C[];
extern u8 lbl_8015F1A0[];
extern u8 lbl_8029F610[];
extern u8 lbl_8015F1BC[];
extern u8 lbl_8015F1CC[];
extern u8 lbl_8015F1EC[];
extern u8 lbl_8015F204[];
extern u8 lbl_8015F21C[];
extern u8 lbl_8015F234[];
extern u8 lbl_8015F250[];
extern u8 lbl_8015F270[];
extern u8 lbl_8015F27C[];
extern u8 lbl_8015F294[];
extern u8 lbl_8015F2B0[];
extern u8 lbl_8015F2D0[];
extern u8 lbl_8015F2E0[];
extern u8 lbl_8015F2F8[];
extern u8 lbl_8015F30C[];
extern u8 lbl_8015F324[];
extern u8 lbl_8015F340[];
extern u8 lbl_8015F35C[];
extern u8 lbl_8015F380[];
extern u8 lbl_8015F3A0[];
extern u8 lbl_8015F3B4[];
extern u8 lbl_8015F3CC[];
extern u8 lbl_8015F3E8[];
extern u8 lbl_8015F404[];
extern u8 lbl_8015F418[];
extern u8 lbl_8015F42C[];
extern u8 lbl_8015F448[];
extern u8 lbl_8015F45C[];
extern u8 lbl_8015F470[];
extern u8 lbl_8015F480[];
extern u8 lbl_8015F49C[];
extern u8 lbl_8015F4A8[];
extern u8 lbl_8015F4C4[];
extern u8 lbl_8015F4DC[];
extern u8 lbl_8015F4F4[];
extern u8 lbl_8015F514[];
extern u8 lbl_8015F534[];
extern u8 lbl_8015F54C[];
extern u8 lbl_8015F564[];
extern u8 lbl_8015F580[];
extern u8 lbl_8015F598[];
extern u8 lbl_8015F5B8[];
extern u8 lbl_8015F5C8[];
extern u8 lbl_8015F5E8[];
extern u8 lbl_8015F5FC[];
extern u8 lbl_8015F61C[];
extern u8 lbl_8015F630[];
extern u8 lbl_8015F640[];
extern u8 lbl_8015F658[];
extern u8 lbl_8015F66C[];
extern u8 lbl_8015F684[];
extern u8 lbl_8029F618[];
extern u8 lbl_8015F69C[];
extern u8 lbl_8015F6C0[];
extern u8 lbl_8015F6E0[];
extern u8 lbl_8015F700[];
extern u8 lbl_8015F710[];
extern u8 lbl_8015F720[];
extern u8 lbl_8015F73C[];
extern u8 lbl_8015F760[];
extern u8 lbl_8015F77C[];
extern u8 lbl_8015F79C[];
extern u8 lbl_8015F7CC[];
extern u8 lbl_8015F7E0[];
extern u8 lbl_8015F7FC[];
extern u8 lbl_8015F818[];
extern u8 lbl_8015F834[];
extern u8 lbl_8015F844[];
extern u8 lbl_8015F864[];
extern u8 lbl_8015F884[];
extern u8 lbl_8015F8A4[];
extern u8 lbl_8015F8CC[];
extern u8 lbl_8015F8E0[];
extern u8 lbl_8015F8EC[];
extern u8 lbl_8015F8FC[];
extern u8 lbl_8015F91C[];
extern u8 lbl_8015F93C[];
extern u8 lbl_8015F95C[];
extern u8 lbl_8015F978[];
extern u8 lbl_8015F984[];
extern u8 lbl_8015F994[];
extern u8 lbl_8015F9B8[];
extern u8 lbl_8015F9D0[];
extern u8 lbl_8015F9E0[];
extern u8 lbl_8015FA04[];
extern u8 lbl_8015FA20[];
extern u8 lbl_8015FA3C[];
extern u8 lbl_8015FA60[];
extern u8 lbl_8015FA7C[];
extern u8 lbl_8015FA8C[];
extern u8 lbl_8015FAB4[];
extern u8 lbl_8015FAD0[];
extern u8 lbl_8015FAE8[];
extern u8 lbl_8015FAF4[];
extern u8 lbl_8015FB08[];
extern u8 lbl_8015FB24[];
extern u8 lbl_8015FB48[];
extern u8 lbl_8015FB64[];
extern u8 lbl_8015FB7C[];
extern u8 lbl_8015FB94[];
extern u8 lbl_8015FBA8[];
extern u8 lbl_8015FBB8[];
extern u8 lbl_8015FBD0[];
extern u8 lbl_8015FBE8[];
extern u8 lbl_8015FBF8[];
extern u8 lbl_8015FC20[];
extern u8 lbl_8015FC3C[];
extern u8 lbl_8015FC48[];
extern u8 lbl_8015FC6C[];
extern u8 lbl_8015FC90[];
extern u8 lbl_8015FCBC[];
extern u8 lbl_8015FCE8[];
extern u8 lbl_8015FD10[];
extern u8 lbl_8015FD28[];
extern u8 lbl_8015FD44[];
extern u8 lbl_8015FD5C[];
extern u8 lbl_8015FD80[];
extern u8 lbl_8015FDB0[];
extern u8 lbl_8015FDC8[];
extern u8 lbl_8015FDF0[];
extern u8 lbl_8015FE08[];
extern u8 lbl_8015FE30[];
extern u8 lbl_8015FE48[];
extern u8 lbl_8015FE6C[];
extern u8 lbl_8015FE8C[];
extern u8 lbl_8015FEB4[];
extern u8 lbl_8015FED4[];
extern u8 lbl_8015FEF4[];
extern u8 lbl_8015FF18[];
extern u8 lbl_8015FF34[];
extern u8 lbl_8015FF48[];
extern u8 lbl_8015FF64[];
extern u8 lbl_8015FF84[];
extern u8 lbl_8015FF9C[];
extern u8 lbl_8029F61C[];
extern u8 lbl_8015FFBC[];
extern u8 lbl_8015FFD0[];
extern u8 lbl_8015FFE0[];
extern u8 lbl_8015FFFC[];
extern u8 lbl_80160010[];
extern u8 lbl_80160030[];
extern u8 lbl_8016003C[];
extern u8 lbl_8016005C[];
extern u8 lbl_80160084[];
extern u8 lbl_80160094[];
extern u8 lbl_801600C0[];
extern u8 lbl_801600E0[];
extern u8 lbl_801600F0[];
extern u8 lbl_80160108[];
extern u8 lbl_8016011C[];
extern u8 lbl_80160138[];
extern u8 lbl_80160148[];
extern u8 lbl_80160170[];
extern u8 lbl_8016019C[];
extern u8 lbl_801601BC[];
extern u8 lbl_801601E4[];
extern u8 lbl_801601F8[];
extern u8 lbl_80160220[];
extern u8 lbl_80160240[];
extern u8 lbl_80160264[];
extern u8 lbl_80160278[];
extern u8 lbl_801602A0[];
extern u8 lbl_801602C0[];
extern u8 lbl_801602D8[];
extern u8 lbl_801602F8[];
extern u8 lbl_8016031C[];
extern u8 lbl_80160344[];
extern u8 lbl_8016035C[];
extern u8 lbl_80160384[];
extern u8 lbl_80160390[];
extern u8 lbl_801603B0[];
extern u8 lbl_801603D8[];
extern u8 lbl_801603F0[];
extern u8 lbl_80160414[];
extern u8 lbl_80160434[];
extern u8 lbl_80160450[];
extern u8 lbl_80160470[];
extern u8 lbl_80160490[];
extern u8 lbl_801604B8[];
extern u8 lbl_801604D0[];
extern u8 lbl_801604F4[];
extern u8 lbl_80160508[];
extern u8 lbl_80160524[];
extern u8 lbl_80160540[];
extern u8 lbl_8029F624[];
extern u8 lbl_80160564[];
extern u8 lbl_80160584[];
extern u8 lbl_80160598[];
extern u8 lbl_801605C0[];
extern u8 lbl_801605E0[];
extern u8 lbl_801605F8[];
extern u8 lbl_80160610[];
extern u8 lbl_8016062C[];
extern u8 lbl_8016064C[];
extern u8 lbl_8016066C[];
extern u8 lbl_8016068C[];
extern u8 lbl_8029F62C[];
extern u8 lbl_801606AC[];
extern u8 lbl_801606CC[];
extern u8 lbl_801606E0[];
extern u8 lbl_801606F4[];
extern u8 lbl_8016070C[];
extern u8 lbl_80160724[];
extern u8 lbl_8016073C[];
extern u8 lbl_80160750[];
extern u8 lbl_8016075C[];
extern u8 lbl_8016077C[];
extern u8 lbl_80160794[];
extern u8 lbl_801607A8[];
extern u8 lbl_801607C8[];
extern u8 lbl_801607F0[];
extern u8 lbl_80160808[];
extern u8 lbl_80160824[];
extern u8 lbl_80160834[];
extern u8 lbl_80160840[];
extern u8 lbl_80160868[];
extern u8 lbl_8016088C[];
extern u8 lbl_801608AC[];
extern u8 lbl_801608BC[];
extern u8 lbl_801608D4[];
extern u8 lbl_801608F0[];
extern u8 lbl_80160918[];
extern u8 lbl_80160934[];
extern u8 lbl_80160958[];
extern u8 lbl_80160964[];
extern u8 lbl_80160980[];
extern u8 lbl_801609A4[];
extern u8 lbl_8029F634[];
extern u8 lbl_801609D0[];
extern u8 lbl_801609E8[];
extern u8 lbl_80160A00[];
extern u8 lbl_80160A20[];
extern u8 lbl_80160A4C[];
extern u8 lbl_80160A64[];
extern u8 lbl_80160A70[];
extern u8 lbl_80160A88[];
extern u8 lbl_80160AA0[];
extern u8 lbl_80160AC4[];
extern u8 lbl_80160AE4[];
extern u8 lbl_80160B0C[];
extern u8 lbl_80160B2C[];
extern u8 lbl_80160B40[];
extern u8 lbl_80160B60[];
extern u8 lbl_80160B74[];
extern u8 lbl_80160B84[];
extern u8 lbl_80160BA0[];
extern u8 lbl_80160BB0[];
extern u8 lbl_80160BCC[];
extern u8 lbl_80160BF4[];
extern u8 lbl_80160C20[];
extern u8 lbl_80160C44[];
extern u8 lbl_80160C6C[];
extern u8 lbl_80160C7C[];
extern u8 lbl_80160C98[];
extern u8 lbl_80160CB4[];
extern u8 lbl_80160CD0[];
extern u8 lbl_80160CF0[];
extern u8 lbl_80160D08[];
extern u8 lbl_80160D20[];
extern u8 lbl_80160D34[];
extern u8 lbl_80160D50[];
extern u8 lbl_80160D70[];
extern u8 lbl_80160D7C[];
extern u8 lbl_80160D98[];
extern u8 lbl_80160DB8[];
extern u8 lbl_8029F63C[];
extern u8 lbl_80160DDC[];
extern u8 lbl_8029F644[];
extern u8 lbl_80160E00[];
extern u8 lbl_80160E1C[];
extern u8 lbl_80160E34[];
extern u8 lbl_80160E4C[];
extern u8 lbl_8029F648[];
extern u8 lbl_80160E60[];
extern u8 lbl_80160E7C[];
extern u8 lbl_80160E88[];
extern u8 lbl_8029F650[];
extern u8 lbl_80160EA8[];
extern u8 lbl_80160EC0[];
extern u8 lbl_80160ED0[];
extern u8 lbl_80160EF0[];
extern u8 lbl_80160F08[];
extern u8 lbl_80160F1C[];
extern u8 lbl_80160F30[];
extern u8 lbl_80160F4C[];
extern u8 lbl_80160F68[];
extern u8 lbl_80160F78[];
extern u8 lbl_80160F9C[];
extern u8 lbl_80160FB8[];
extern u8 lbl_80160FD4[];
extern u8 lbl_80160FE8[];
extern u8 lbl_80160FFC[];
extern u8 lbl_8016101C[];
extern u8 lbl_8029F658[];
extern u8 lbl_8016102C[];
extern u8 lbl_80161044[];
extern u8 lbl_8029F660[];
extern u8 lbl_80161058[];
extern u8 lbl_8016107C[];
extern u8 lbl_8016108C[];
extern u8 lbl_801610AC[];
extern u8 lbl_801610BC[];
extern u8 lbl_801610DC[];
extern u8 lbl_801610F4[];
extern u8 lbl_80161110[];
extern u8 lbl_80161128[];
extern u8 lbl_80161138[];
extern u8 lbl_80161158[];
extern u8 lbl_80161174[];
extern u8 lbl_80161188[];
extern u8 lbl_8029F668[];
extern u8 lbl_80161194[];
extern u8 lbl_8029F670[];
extern u8 lbl_801611B4[];
extern u8 lbl_801611C4[];
extern u8 lbl_801611E0[];
extern u8 lbl_801611F8[];
extern u8 lbl_80161210[];
extern u8 lbl_8016122C[];
extern u8 lbl_80161238[];
extern u8 lbl_80161260[];
extern u8 lbl_80161284[];
extern u8 lbl_80161290[];
extern u8 lbl_801612B8[];
extern u8 lbl_801612CC[];
extern u8 lbl_801612D8[];
extern u8 lbl_801612F8[];
extern u8 lbl_80161308[];
extern u8 lbl_8016131C[];
extern u8 lbl_8016132C[];
extern u8 lbl_80161348[];
extern u8 lbl_8016135C[];
extern u8 lbl_8029F42C[];
extern u8 lbl_80161374[];
extern u8 lbl_80161384[];
extern u8 lbl_8016139C[];
extern u8 lbl_801613B4[];
extern u8 lbl_8029F678[];
extern u8 lbl_801613C4[];
extern u8 lbl_801613E0[];
extern u8 lbl_801613FC[];
extern u8 lbl_80161408[];
extern u8 lbl_80161428[];
extern u8 lbl_80161434[];
extern u8 lbl_80161454[];
extern u8 lbl_80161464[];
extern u8 lbl_8029F680[];
extern u8 lbl_8016147C[];
extern u8 lbl_80161488[];
extern u8 lbl_8016149C[];
extern u8 lbl_801614AC[];
extern u8 lbl_801614CC[];
extern u8 lbl_801614DC[];
extern u8 lbl_801614F8[];
extern u8 lbl_8029F688[];
extern u8 lbl_80161518[];
extern u8 lbl_8016153C[];
extern u8 lbl_80161548[];
extern u8 lbl_8029F68C[];
extern u8 lbl_80161568[];
extern u8 lbl_80161580[];
extern u8 lbl_8016158C[];
extern u8 lbl_801615A4[];
extern u8 lbl_801615BC[];
extern u8 lbl_801615E4[];
extern u8 lbl_801615F8[];
extern u8 lbl_80161620[];
extern u8 lbl_8016163C[];
extern u8 lbl_80161650[];
extern u8 lbl_80161660[];
extern u8 lbl_8016166C[];
extern u8 lbl_80161680[];
extern u8 lbl_8029F694[];
extern u8 lbl_8016169C[];
extern u8 lbl_801616B4[];
extern u8 lbl_801616C4[];
extern u8 lbl_801616D4[];
extern u8 lbl_801616F0[];
extern u8 lbl_80161708[];
extern u8 lbl_8029F69C[];
extern u8 lbl_8016171C[];
extern u8 lbl_80161738[];
extern u8 lbl_8016174C[];
extern u8 lbl_80161764[];
extern u8 lbl_80161778[];
extern u8 lbl_80161790[];
extern u8 lbl_8029F6A4[];
extern u8 lbl_801617AC[];
extern u8 lbl_8029F6AC[];
extern u8 lbl_801617C8[];
extern u8 lbl_801617EC[];
extern u8 lbl_801617F8[];
extern u8 lbl_80161808[];
extern u8 lbl_80161814[];
extern u8 lbl_80161830[];
extern u8 lbl_80161848[];
extern u8 lbl_8016185C[];
extern u8 lbl_8016186C[];
extern u8 lbl_8016187C[];
extern u8 lbl_80161890[];
extern u8 lbl_8016189C[];
extern u8 lbl_801618A8[];
extern u8 lbl_801618C4[];
extern u8 lbl_801618DC[];
extern u8 lbl_801618F8[];
extern u8 lbl_80161904[];
extern u8 lbl_8016191C[];
extern u8 lbl_80161930[];
extern u8 lbl_80161958[];
extern u8 lbl_80161970[];
extern u8 lbl_80161988[];
extern u8 lbl_801619A8[];
extern u8 lbl_801619B8[];
extern u8 lbl_801619CC[];
extern u8 lbl_801619E0[];
extern u8 lbl_80161A04[];
extern u8 lbl_8029F6B4[];
extern u8 lbl_80161A10[];
extern u8 lbl_8029F6BC[];
extern u8 lbl_80161A30[];
extern u8 lbl_80161A44[];
extern u8 lbl_80161A58[];
extern u8 lbl_80161A70[];
extern u8 lbl_80161A84[];
extern u8 lbl_80161AA4[];
extern u8 lbl_80161AB4[];
extern u8 lbl_80161ACC[];
extern u8 lbl_80161AD8[];
extern u8 lbl_80161AEC[];
extern u8 lbl_80161B04[];
extern u8 lbl_80161B24[];
extern u8 lbl_8029F6C4[];
extern u8 lbl_80161B38[];
extern u8 lbl_80161B5C[];
extern u8 lbl_8029F6CC[];
extern u8 lbl_80161B7C[];
extern u8 lbl_80161B8C[];
extern u8 lbl_80161BA0[];
extern u8 lbl_80161BC4[];
extern u8 lbl_8029F6D0[];
extern u8 lbl_80161BD4[];
extern u8 lbl_80161BF4[];
extern u8 lbl_80161C04[];
extern u8 lbl_80161C2C[];
extern u8 lbl_80161C54[];
extern u8 lbl_80161C6C[];
extern u8 lbl_80161C8C[];
extern u8 lbl_80161CA4[];
extern u8 lbl_80161CBC[];
extern u8 lbl_80161CDC[];
extern u8 lbl_80161CF4[];
extern u8 lbl_8029F6D8[];
extern u8 lbl_80161D0C[];
extern u8 lbl_80161D18[];
extern u8 lbl_80161D24[];
extern u8 lbl_80161D3C[];
extern u8 lbl_80161D54[];
extern u8 lbl_8029F6E0[];
extern u8 lbl_80161D64[];
extern u8 lbl_80161D78[];
extern u8 lbl_80161D88[];
extern u8 lbl_80161DAC[];
extern u8 lbl_80161DC8[];
extern u8 lbl_80161DD4[];
extern u8 lbl_80161DE0[];
extern u8 lbl_80161DFC[];
extern u8 lbl_80161E0C[];
extern u8 lbl_80161E24[];
extern u8 lbl_80161E34[];
extern u8 lbl_80161E44[];
extern u8 lbl_8029F6E8[];
extern u8 lbl_80161E60[];
extern u8 lbl_80161E7C[];
extern u8 lbl_80161E94[];
extern u8 lbl_80161EA0[];
extern u8 lbl_80161EC0[];
extern u8 lbl_80161ED8[];
extern u8 lbl_80161EEC[];
extern u8 lbl_80161F04[];
extern u8 lbl_80161F14[];
extern u8 lbl_80161F2C[];
extern u8 lbl_80161F44[];
extern u8 lbl_80161F54[];
extern u8 lbl_80161F60[];
extern u8 lbl_80161F84[];
extern u8 lbl_80161F9C[];
extern u8 lbl_80161FB8[];
extern u8 lbl_8029F6F0[];
extern u8 lbl_80161FD8[];
extern u8 lbl_80162000[];
extern u8 lbl_8029F6F8[];
extern u8 lbl_80162010[];
extern u8 lbl_80162034[];
extern u8 lbl_80162044[];
extern u8 lbl_80162064[];
extern u8 lbl_8016208C[];
extern u8 lbl_801620B4[];
extern u8 lbl_801620CC[];
extern u8 lbl_801620E8[];
extern u8 lbl_80162108[];
extern u8 lbl_80162128[];
extern u8 lbl_80162140[];
extern u8 lbl_80162158[];
extern u8 lbl_80162174[];
extern u8 lbl_80162194[];
extern u8 lbl_801621B8[];
extern u8 lbl_801621CC[];
extern u8 lbl_801621EC[];
extern u8 lbl_801621F8[];
extern u8 lbl_80162214[];
extern u8 lbl_80162228[];
extern u8 lbl_80162248[];
extern u8 lbl_80162270[];
extern u8 lbl_80162290[];
extern u8 lbl_801622A4[];
extern u8 lbl_801622C4[];
extern u8 lbl_801622E8[];
extern u8 lbl_80162300[];
extern u8 lbl_8016231C[];
extern u8 lbl_8016233C[];
extern u8 lbl_80162358[];
extern u8 lbl_8016237C[];
extern u8 lbl_80162390[];
extern u8 lbl_801623A0[];
extern u8 lbl_8029F700[];
extern u8 lbl_801623B8[];
extern u8 lbl_801623D0[];
extern u8 lbl_801623E8[];
extern u8 lbl_80162404[];
extern u8 lbl_80162424[];
extern u8 lbl_80162444[];
extern u8 lbl_8016245C[];
extern u8 lbl_80162470[];
extern u8 lbl_80162494[];
extern u8 lbl_801624A4[];
extern u8 lbl_801624C0[];
extern u8 lbl_801624DC[];
extern u8 lbl_801624F8[];
extern u8 lbl_80162518[];
extern u8 lbl_8016252C[];
extern u8 lbl_80162540[];
extern u8 lbl_80162554[];
extern u8 lbl_8016256C[];
extern u8 lbl_80162590[];
extern u8 lbl_801625AC[];
extern u8 lbl_801625D0[];
extern u8 lbl_801625EC[];
extern u8 lbl_80162608[];
extern u8 lbl_80162614[];
extern u8 lbl_80162624[];
extern u8 lbl_80162638[];
extern u8 lbl_80162654[];
extern u8 lbl_80162678[];
extern u8 lbl_80162694[];
extern u8 lbl_801626B4[];
extern u8 lbl_801626C8[];
extern u8 lbl_801626E0[];
extern u8 lbl_8029F704[];
extern u8 lbl_80162700[];
extern u8 lbl_80162714[];
extern u8 lbl_80162724[];
extern u8 lbl_8016274C[];
extern u8 lbl_80162764[];
extern u8 lbl_80162788[];
extern u8 lbl_801627A0[];
extern u8 lbl_801627C0[];
extern u8 lbl_801627E0[];
extern u8 lbl_801627FC[];
extern u8 lbl_8029F70C[];
extern u8 lbl_80162824[];
extern u8 lbl_80162830[];
extern u8 lbl_8029F714[];
extern u8 lbl_8016283C[];
extern u8 lbl_80162854[];
extern u8 lbl_80162860[];
extern u8 lbl_8016287C[];
extern u8 lbl_80162898[];
extern u8 lbl_801628A4[];
extern u8 lbl_801628B4[];
extern u8 lbl_801628C8[];
extern u8 lbl_801628E4[];
extern u8 lbl_801628F4[];
extern u8 lbl_80162910[];
extern u8 lbl_80162924[];
extern u8 lbl_80162930[];
extern u8 lbl_80162950[];
extern u8 lbl_80162968[];
extern u8 lbl_80162988[];
extern u8 lbl_801629B4[];
extern u8 lbl_801629D4[];
extern u8 lbl_801629FC[];
extern u8 lbl_80162A0C[];
extern u8 lbl_80162A2C[];
extern u8 lbl_80162A54[];
extern u8 lbl_80162A7C[];
extern u8 lbl_80162AA0[];
extern u8 lbl_80162AB4[];
extern u8 lbl_80162ADC[];
extern u8 lbl_80162AF0[];
extern u8 lbl_80162B14[];
extern u8 lbl_8029F71C[];
extern u8 lbl_80162B3C[];
extern u8 lbl_8029F724[];
extern u8 lbl_80162B64[];
extern u8 lbl_80162B8C[];
extern u8 lbl_80162BB4[];
extern u8 lbl_80162BD8[];
extern u8 lbl_80162BF8[];
extern u8 lbl_80162C18[];
extern u8 lbl_80162C38[];
extern u8 lbl_80162C48[];
extern u8 lbl_80162C68[];
extern u8 lbl_80162C90[];
extern u8 lbl_80162CAC[];
extern u8 lbl_80162CC0[];
extern u8 lbl_80162CCC[];
extern u8 lbl_80162CDC[];
extern u8 lbl_80162CEC[];
extern u8 lbl_80162D08[];
extern u8 lbl_80162D34[];
extern u8 lbl_80162D58[];
extern u8 lbl_80162D70[];
extern u8 lbl_80162D7C[];
extern u8 lbl_80162D9C[];
extern u8 lbl_80162DC0[];
extern u8 lbl_80162DD4[];
extern u8 lbl_80162DFC[];
extern u8 lbl_80162E0C[];
extern u8 lbl_80162E2C[];
extern u8 lbl_80162E3C[];
extern u8 lbl_80162E64[];
extern u8 lbl_80162E80[];
extern u8 lbl_80162EA4[];
extern u8 lbl_80162ECC[];
extern u8 lbl_80162EE8[];
extern u8 lbl_80162F04[];
extern u8 lbl_80162F20[];
extern u8 lbl_80162F38[];
extern u8 lbl_80162F60[];
extern u8 lbl_80162F78[];
extern u8 lbl_80162F94[];
extern u8 lbl_80162FAC[];
extern u8 lbl_80162FD4[];
extern u8 lbl_80162FF0[];
extern u8 lbl_80163018[];
extern u8 lbl_8029F72C[];
extern u8 lbl_8016303C[];
extern u8 lbl_80163058[];
extern u8 lbl_80163074[];
extern u8 lbl_80163090[];
extern u8 lbl_801630B0[];
extern u8 lbl_801630D0[];
extern u8 lbl_801630E4[];
extern u8 lbl_801630F0[];
extern u8 lbl_8016311C[];
extern u8 lbl_8016313C[];
extern u8 lbl_8016314C[];
extern u8 lbl_80163170[];
extern u8 lbl_80163188[];
extern u8 lbl_8029F734[];
extern u8 lbl_8016319C[];
extern u8 lbl_801631C0[];
extern u8 lbl_801631D4[];
extern u8 lbl_8029F73C[];
extern u8 lbl_801631FC[];
extern u8 lbl_80163220[];
extern u8 lbl_8016323C[];
extern u8 lbl_80163250[];
extern u8 lbl_80163278[];
extern u8 lbl_801632A0[];
extern u8 lbl_801632C4[];
extern u8 lbl_801632EC[];
extern u8 lbl_8016330C[];
extern u8 lbl_80163334[];
extern u8 lbl_80163350[];
extern u8 lbl_80163364[];
extern u8 lbl_80163378[];
extern u8 lbl_801633A4[];
extern u8 lbl_801633B0[];
extern u8 lbl_801633D0[];
extern u8 lbl_801633DC[];
extern u8 lbl_801633F8[];
extern u8 lbl_8016340C[];
extern u8 lbl_80163424[];
extern u8 lbl_80163450[];
extern u8 lbl_80163468[];
extern u8 lbl_80163480[];
extern u8 lbl_8016349C[];
extern u8 lbl_801634B4[];
extern u8 lbl_801634CC[];
extern u8 lbl_801634E4[];
extern u8 lbl_80163500[];
extern u8 lbl_80163510[];
extern u8 lbl_80163524[];
extern u8 lbl_80163544[];
extern u8 lbl_8016355C[];
extern u8 lbl_8016357C[];
extern u8 lbl_801635A0[];
extern u8 lbl_801635B0[];
extern u8 lbl_801635D0[];
extern u8 lbl_801635F0[];
extern u8 lbl_80163610[];
extern u8 lbl_8016361C[];
extern u8 lbl_80163634[];
extern u8 lbl_80163644[];
extern u8 lbl_80163664[];
extern u8 lbl_80163680[];
extern u8 lbl_801636AC[];
extern u8 lbl_801636C0[];
extern u8 lbl_801636CC[];
extern u8 lbl_801636E0[];
extern u8 lbl_80163700[];
extern u8 lbl_80163714[];
extern u8 lbl_80163734[];
extern u8 lbl_80163758[];
extern u8 lbl_80163770[];
extern u8 lbl_8016378C[];
extern u8 lbl_801637A0[];
extern u8 lbl_801637B4[];
extern u8 lbl_801637D0[];
extern u8 lbl_801637E0[];
extern u8 lbl_801637F0[];
extern u8 lbl_80163808[];
extern u8 lbl_8016382C[];
extern u8 lbl_80163850[];
extern u8 lbl_80163878[];
extern u8 lbl_80163894[];
extern u8 lbl_80252860[];
extern u8 lbl_80252B6C[];
extern u8 lbl_80252AA0[];
extern u8 lbl_80252D7C[];
extern u8 lbl_80252DF4[];
extern u8 lbl_80252FB0[];
extern u8 lbl_80253028[];
extern u8 lbl_80252E78[];
extern u8 lbl_80252F20[];

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    u8 b7[8];
    void* p8;
    u8 b9[8];
    void* p10;
    u8 b11[8];
    void* p12;
    u8 b13[8];
    void* p14;
    void* p15;
} lbl_802530E8 = {
    {0x01,0x45,0x01,0x5E},
    (void*)((u8*)lbl_8029F48C),
    {0x00,0x00,0x00,0x00,0x01,0x81,0x01,0xA2},
    (void*)((u8*)lbl_80159360),
    {0x00,0x00,0x00,0x00,0x01,0xA5,0x01,0xCD},
    (void*)((u8*)lbl_80159378),
    {0x00,0x00,0x00,0x00,0x01,0xEF,0x02,0x0C},
    (void*)((u8*)lbl_80159384),
    {0x00,0x00,0x00,0x00,0x02,0x5C,0x02,0x80},
    (void*)((u8*)lbl_80159390),
    {0x00,0x00,0x00,0x00,0x02,0x93,0x02,0xAF},
    (void*)((u8*)lbl_8015939C),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    u8 b7[8];
    void* p8;
    u8 b9[8];
    void* p10;
    u8 b11[8];
    void* p12;
    void* p13;
} lbl_8025313C = {
    {0x01,0x46,0x01,0x63},
    (void*)((u8*)lbl_8029F4A4),
    {0x00,0x00,0x00,0x00,0x01,0x82,0x01,0xAA},
    (void*)((u8*)lbl_80159360),
    {0x00,0x00,0x00,0x00,0x01,0xC8,0x02,0x11},
    (void*)((u8*)lbl_801593A8),
    {0x00,0x00,0x00,0x00,0x02,0x3A,0x02,0x5B},
    (void*)((u8*)lbl_8029F4AC),
    {0x00,0x00,0x00,0x00,0x02,0x68,0x02,0xC0},
    (void*)((u8*)lbl_801593CC),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    void* p5;
    u8 b6[4];
    void* p7;
    u8 b8[8];
    void* p9;
    u8 b10[8];
    void* p11;
    u8 b12[8];
    void* p13;
    void* p14;
    u8 b15[4];
    void* p16;
    u8 b17[8];
    void* p18;
    void* p19;
} lbl_80253184 = {
    {0x02,0x26,0x02,0x47},
    (void*)((u8*)lbl_801593F0),
    {0x00,0x00,0x00,0x00,0x02,0x50,0x02,0x91},
    (void*)((u8*)lbl_801593FC),
    (void*)((u8*)lbl_8029F4B4),
    {0x02,0xB6,0x02,0xE8},
    (void*)((u8*)lbl_80159418),
    {0x00,0x00,0x00,0x00,0x02,0xFC,0x03,0x21},
    (void*)((u8*)lbl_80159434),
    {0x00,0x00,0x00,0x00,0x03,0x64,0x03,0x8A},
    (void*)((u8*)lbl_80159440),
    {0x00,0x00,0x00,0x00,0x03,0x8E,0x03,0xB3},
    (void*)((u8*)lbl_80159450),
    (void*)((u8*)lbl_8029F4BC),
    {0x03,0xC0,0x03,0xE4},
    (void*)((u8*)lbl_8015946C),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    void* p7;
    u8 b8[4];
    void* p9;
    u8 b10[8];
    void* p11;
    u8 b12[8];
    void* p13;
    u8 b14[8];
    void* p15;
    u8 b16[8];
    void* p17;
    void* p18;
    u8 b19[4];
    void* p20;
    u8 b21[8];
    void* p22;
    void* p23;
    u8 b24[4];
    void* p25;
    u8 b26[8];
    void* p27;
    void* p28;
    u8 b29[4];
    void* p30;
    void* p31;
} lbl_802531E4 = {
    {0x01,0x59,0x01,0x73},
    (void*)((u8*)lbl_8029F45C),
    {0x00,0x00,0x00,0x00,0x02,0x34,0x02,0x62},
    (void*)((u8*)lbl_80159480),
    {0x00,0x00,0x00,0x00,0x02,0x76,0x02,0xD0},
    (void*)((u8*)lbl_80159494),
    (void*)((u8*)lbl_801594AC),
    {0x02,0xEC,0x03,0x24},
    (void*)((u8*)lbl_801594C4),
    {0x00,0x00,0x00,0x00,0x03,0x2D,0x03,0x57},
    (void*)((u8*)lbl_801594E0),
    {0x00,0x00,0x00,0x00,0x03,0x6A,0x03,0xAD},
    (void*)((u8*)lbl_801594FC),
    {0x00,0x00,0x00,0x00,0x03,0xE3,0x04,0x08},
    (void*)((u8*)lbl_8029F45C),
    {0x00,0x00,0x00,0x00,0x04,0x13,0x04,0x6A},
    (void*)((u8*)lbl_80159514),
    (void*)((u8*)lbl_80159524),
    {0x04,0x78,0x04,0xCD},
    (void*)((u8*)lbl_80159538),
    {0x00,0x00,0x00,0x00,0x05,0x15,0x05,0x61},
    (void*)((u8*)lbl_8015954C),
    (void*)((u8*)lbl_8029F4C4),
    {0x05,0x67,0x05,0x97},
    (void*)((u8*)lbl_80159568),
    {0x00,0x00,0x00,0x00,0x05,0xA1,0x05,0xD3},
    (void*)((u8*)lbl_80159580),
    (void*)((u8*)lbl_80159598),
    {0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    u8 b7[8];
    void* p8;
    u8 b9[8];
    void* p10;
    u8 b11[8];
    void* p12;
    u8 b13[8];
    void* p14;
    u8 b15[8];
    void* p16;
    u8 b17[8];
    void* p18;
    u8 b19[8];
    void* p20;
    void* p21;
    u8 b22[4];
    void* p23;
    void* p24;
    u8 b25[4];
    void* p26;
    u8 b27[8];
    void* p28;
    void* p29;
    u8 b30[4];
    void* p31;
    u8 b32[8];
    void* p33;
    void* p34;
    u8 b35[4];
    void* p36;
    u8 b37[8];
    void* p38;
    u8 b39[8];
    void* p40;
    u8 b41[8];
    void* p42;
    u8 b43[8];
    void* p44;
    void* p45;
    u8 b46[4];
    void* p47;
    void* p48;
} lbl_80253280 = {
    {0x01,0x4A,0x01,0x63},
    (void*)((u8*)lbl_8029F478),
    {0x00,0x00,0x00,0x00,0x01,0x9B,0x01,0xE0},
    (void*)((u8*)lbl_801595A4),
    {0x00,0x00,0x00,0x00,0x01,0xEC,0x02,0x15},
    (void*)((u8*)lbl_801595C4),
    {0x00,0x00,0x00,0x00,0x02,0x1F,0x02,0x59},
    (void*)((u8*)lbl_801595D4),
    {0x00,0x00,0x00,0x00,0x02,0x7F,0x02,0xA2},
    (void*)((u8*)lbl_801595F0),
    {0x00,0x00,0x00,0x00,0x02,0xA4,0x02,0xBE},
    (void*)((u8*)lbl_80159600),
    {0x00,0x00,0x00,0x00,0x02,0xC6,0x02,0xFA},
    (void*)((u8*)lbl_8015960C),
    {0x00,0x00,0x00,0x00,0x03,0x00,0x03,0x32},
    (void*)((u8*)lbl_80159628),
    {0x00,0x00,0x00,0x00,0x03,0x3C,0x03,0x7B},
    (void*)((u8*)lbl_80159638),
    {0x00,0x00,0x00,0x00,0x03,0x7F,0x03,0xB1},
    (void*)((u8*)lbl_8015965C),
    (void*)((u8*)lbl_8015967C),
    {0x03,0xBC,0x04,0x25},
    (void*)((u8*)lbl_80159688),
    (void*)((u8*)lbl_801596A8),
    {0x04,0x2A,0x04,0x54},
    (void*)((u8*)lbl_801596C8),
    {0x00,0x00,0x00,0x00,0x04,0x6A,0x04,0xB0},
    (void*)((u8*)lbl_801596E8),
    (void*)((u8*)lbl_80159708),
    {0x04,0xB9,0x05,0x0A},
    (void*)((u8*)lbl_8015971C),
    {0x00,0x00,0x00,0x00,0x05,0x23,0x05,0x75},
    (void*)((u8*)lbl_80159738),
    (void*)((u8*)lbl_80159760),
    {0x05,0x79,0x05,0xA5},
    (void*)((u8*)lbl_8015977C),
    {0x00,0x00,0x00,0x00,0x05,0xC4,0x06,0x12},
    (void*)((u8*)lbl_8015979C),
    {0x00,0x00,0x00,0x00,0x06,0x15,0x06,0x2E},
    (void*)((u8*)lbl_8029F47C),
    {0x00,0x00,0x00,0x00,0x06,0xBB,0x06,0xF0},
    (void*)((u8*)lbl_801597C4),
    {0x00,0x00,0x00,0x00,0x07,0x0E,0x07,0x53},
    (void*)((u8*)lbl_801597D8),
    (void*)((u8*)lbl_8029F4CC),
    {0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    void* p7;
    u8 b8[4];
    void* p9;
    u8 b10[8];
    void* p11;
    void* p12;
    u8 b13[4];
    void* p14;
    void* p15;
    u8 b16[4];
    void* p17;
    u8 b18[8];
    void* p19;
    void* p20;
    u8 b21[4];
    void* p22;
    void* p23;
    u8 b24[4];
    void* p25;
    u8 b26[8];
    void* p27;
    u8 b28[8];
    void* p29;
    u8 b30[8];
    void* p31;
    void* p32;
} lbl_8025337C = {
    {0x01,0x56,0x01,0x75},
    (void*)((u8*)lbl_801597F8),
    {0x00,0x00,0x00,0x00,0x01,0x7D,0x01,0xC4},
    (void*)((u8*)lbl_80159804),
    {0x00,0x00,0x00,0x00,0x01,0xD4,0x02,0x2D},
    (void*)((u8*)lbl_80159824),
    (void*)((u8*)lbl_80159844),
    {0x02,0x32,0x02,0x66},
    (void*)((u8*)lbl_80159860),
    {0x00,0x00,0x00,0x00,0x02,0x6A,0x02,0xB3},
    (void*)((u8*)lbl_80159878),
    (void*)((u8*)lbl_801598A0),
    {0x02,0xC4,0x03,0x2C},
    (void*)((u8*)lbl_801598B0),
    (void*)((u8*)lbl_801598D0),
    {0x03,0x30,0x03,0x5D},
    (void*)((u8*)lbl_801598EC),
    {0x00,0x00,0x00,0x00,0x03,0x60,0x03,0xB3},
    (void*)((u8*)lbl_8015990C),
    (void*)((u8*)lbl_8015992C),
    {0x04,0x19,0x04,0x50},
    (void*)((u8*)lbl_80159938),
    (void*)((u8*)lbl_8015995C),
    {0x04,0x5F,0x04,0x77},
    (void*)((u8*)lbl_8029F47C),
    {0x00,0x00,0x00,0x00,0x04,0xEB,0x05,0x12},
    (void*)((u8*)lbl_80159974),
    {0x00,0x00,0x00,0x00,0x05,0x1E,0x05,0x41},
    (void*)((u8*)lbl_8015998C),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    u8 b7[8];
    void* p8;
    u8 b9[8];
    void* p10;
    void* p11;
    u8 b12[4];
    void* p13;
    void* p14;
} lbl_80253418 = {
    {0x01,0x35,0x01,0x53},
    (void*)((u8*)lbl_8029F47C),
    {0x00,0x00,0x00,0x00,0x02,0x52,0x02,0x8B},
    (void*)((u8*)lbl_8015999C),
    {0x00,0x00,0x00,0x00,0x02,0xEA,0x03,0x01},
    (void*)((u8*)lbl_8029F444),
    {0x00,0x00,0x00,0x00,0x03,0x6F,0x03,0xAC},
    (void*)((u8*)lbl_801599B8),
    {0x00,0x00,0x00,0x00,0x05,0x43,0x05,0x8A},
    (void*)((u8*)lbl_801599CC),
    (void*)((u8*)lbl_801599EC),
    {0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    void* p5;
    u8 b6[4];
    void* p7;
    void* p8;
    u8 b9[4];
    void* p10;
    u8 b11[8];
    void* p12;
    u8 b13[8];
    void* p14;
    void* p15;
} lbl_80253460 = {
    {0x01,0x35,0x01,0x50},
    (void*)((u8*)lbl_8029F47C),
    {0x00,0x00,0x00,0x00,0x01,0xE0,0x02,0x1C},
    (void*)((u8*)lbl_801599F8),
    (void*)((u8*)lbl_8029F4D4),
    {0x02,0x1C,0x02,0x89},
    (void*)((u8*)lbl_80159A14),
    (void*)((u8*)lbl_80159A34),
    {0x02,0xD0,0x02,0xF8},
    (void*)((u8*)lbl_80159A44),
    {0x00,0x00,0x00,0x00,0x04,0xFC,0x05,0x3C},
    (void*)((u8*)lbl_80159A60),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    void* p3;
    u8 b4[4];
    void* p5;
    u8 b6[8];
    void* p7;
    void* p8;
    u8 b9[4];
    void* p10;
    void* p11;
    u8 b12[4];
    void* p13;
    u8 b14[8];
    void* p15;
    u8 b16[8];
    void* p17;
    void* p18;
    u8 b19[4];
    void* p20;
    u8 b21[8];
    void* p22;
    void* p23;
    u8 b24[4];
    void* p25;
    u8 b26[8];
    void* p27;
    u8 b28[8];
    void* p29;
    u8 b30[8];
    void* p31;
    u8 b32[8];
    void* p33;
    u8 b34[8];
    void* p35;
    u8 b36[8];
    void* p37;
    void* p38;
    u8 b39[4];
    void* p40;
    void* p41;
    u8 b42[4];
    void* p43;
    u8 b44[8];
    void* p45;
    u8 b46[8];
    void* p47;
    void* p48;
    u8 b49[4];
    void* p50;
    u8 b51[8];
    void* p52;
    u8 b53[8];
    void* p54;
    u8 b55[8];
    void* p56;
    void* p57;
    u8 b58[4];
    void* p59;
    void* p60;
    u8 b61[4];
    void* p62;
    u8 b63[8];
    void* p64;
    void* p65;
    u8 b66[4];
    void* p67;
    void* p68;
    u8 b69[4];
    void* p70;
    u8 b71[8];
    void* p72;
    u8 b73[8];
    void* p74;
    u8 b75[8];
    void* p76;
    u8 b77[8];
    void* p78;
    u8 b79[8];
    void* p80;
    void* p81;
} lbl_802534A8 = {
    {0x00,0x46,0x00,0x98},
    (void*)((u8*)lbl_80159A80),
    (void*)((u8*)lbl_80159A9C),
    {0x00,0xAF,0x00,0xF3},
    (void*)((u8*)lbl_80159AAC),
    {0x00,0x00,0x00,0x00,0x01,0x02,0x01,0x79},
    (void*)((u8*)lbl_80159ACC),
    (void*)((u8*)lbl_80159AF0),
    {0x01,0x9A,0x02,0x08},
    (void*)((u8*)lbl_80159B10),
    (void*)((u8*)lbl_80159B28),
    {0x02,0x2D,0x02,0x5C},
    (void*)((u8*)lbl_80159B40),
    {0x00,0x00,0x00,0x00,0x02,0x5F,0x02,0x91},
    (void*)((u8*)lbl_80159B54),
    {0x00,0x00,0x00,0x00,0x02,0xA7,0x02,0xE3},
    (void*)((u8*)lbl_80159B70),
    (void*)((u8*)lbl_80159B88),
    {0x02,0xEC,0x03,0x1C},
    (void*)((u8*)lbl_80159B9C),
    {0x00,0x00,0x00,0x00,0x03,0x34,0x03,0xA1},
    (void*)((u8*)lbl_80159BB8),
    (void*)((u8*)lbl_80159BD4),
    {0x03,0xA8,0x03,0xCE},
    (void*)((u8*)lbl_80159BF0),
    {0x00,0x00,0x00,0x00,0x03,0xEA,0x04,0x21},
    (void*)((u8*)lbl_80159C08),
    {0x00,0x00,0x00,0x00,0x04,0x2D,0x04,0x4F},
    (void*)((u8*)lbl_80159C14),
    {0x00,0x00,0x00,0x00,0x04,0x53,0x04,0x68},
    (void*)((u8*)lbl_8029F48C),
    {0x00,0x00,0x00,0x00,0x04,0x74,0x04,0xA5},
    (void*)((u8*)lbl_80159C24),
    {0x00,0x00,0x00,0x00,0x05,0xB2,0x05,0xD3},
    (void*)((u8*)lbl_80159C34),
    {0x00,0x00,0x00,0x00,0x05,0xE8,0x06,0x39},
    (void*)((u8*)lbl_80159C40),
    (void*)((u8*)lbl_80159C64),
    {0x06,0x45,0x06,0x85},
    (void*)((u8*)lbl_80159C80),
    (void*)((u8*)lbl_8029F4DC),
    {0x06,0x8B,0x06,0xB5},
    (void*)((u8*)lbl_80159CA4),
    {0x00,0x00,0x00,0x00,0x07,0x11,0x07,0x35},
    (void*)((u8*)lbl_80159CC0),
    {0x00,0x00,0x00,0x00,0x07,0x41,0x07,0x92},
    (void*)((u8*)lbl_80159CD4),
    (void*)((u8*)lbl_80159CF4),
    {0x07,0xC3,0x07,0xDA},
    (void*)((u8*)lbl_8029F4E4),
    {0x00,0x00,0x00,0x00,0x08,0x43,0x08,0x76},
    (void*)((u8*)lbl_80159D10),
    {0x00,0x00,0x00,0x00,0x08,0x8B,0x08,0xBA},
    (void*)((u8*)lbl_8029F4EC),
    {0x00,0x00,0x00,0x00,0x08,0xCE,0x09,0x15},
    (void*)((u8*)lbl_80159D24),
    (void*)((u8*)lbl_80159D48),
    {0x09,0x1D,0x09,0xB3},
    (void*)((u8*)lbl_80159D70),
    (void*)((u8*)lbl_80159D98),
    {0x09,0xB4,0x09,0xE6},
    (void*)((u8*)lbl_80159DB4),
    {0x00,0x00,0x00,0x00,0x09,0xF6,0x0A,0x51},
    (void*)((u8*)lbl_80159DD0),
    (void*)((u8*)lbl_80159DF4),
    {0x0A,0x5D,0x0A,0xC0},
    (void*)((u8*)lbl_80159E0C),
    (void*)((u8*)lbl_80159E28),
    {0x0A,0xC8,0x0A,0xE8},
    (void*)((u8*)lbl_80159E3C),
    {0x00,0x00,0x00,0x00,0x0B,0x14,0x0B,0x3A},
    (void*)((u8*)lbl_80159E4C),
    {0x00,0x00,0x00,0x00,0x0B,0x5B,0x0B,0x7A},
    (void*)((u8*)lbl_80159E64),
    {0x00,0x00,0x00,0x00,0x0B,0x92,0x0B,0xB5},
    (void*)((u8*)lbl_80159E70),
    {0x00,0x00,0x00,0x00,0x0B,0xBE,0x0B,0xD9},
    (void*)((u8*)lbl_8029F48C),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    u8 b7[8];
    void* p8;
    u8 b9[8];
    void* p10;
    u8 b11[8];
    void* p12;
    u8 b13[8];
    void* p14;
    u8 b15[8];
    void* p16;
    void* p17;
    u8 b18[4];
    void* p19;
    u8 b20[8];
    void* p21;
    void* p22;
    u8 b23[4];
    void* p24;
    u8 b25[8];
    void* p26;
    void* p27;
    u8 b28[4];
    void* p29;
    u8 b30[8];
    void* p31;
    void* p32;
    u8 b33[4];
    void* p34;
    void* p35;
    u8 b36[4];
    void* p37;
    void* p38;
    u8 b39[4];
    void* p40;
    void* p41;
    u8 b42[4];
    void* p43;
    void* p44;
    u8 b45[4];
    void* p46;
    u8 b47[8];
    void* p48;
    void* p49;
    u8 b50[4];
    void* p51;
    u8 b52[8];
    void* p53;
    u8 b54[8];
    void* p55;
    void* p56;
    u8 b57[4];
    void* p58;
    u8 b59[8];
    void* p60;
    u8 b61[8];
    void* p62;
    void* p63;
    u8 b64[4];
    void* p65;
    u8 b66[8];
    void* p67;
    void* p68;
    u8 b69[4];
    void* p70;
    void* p71;
    u8 b72[4];
    void* p73;
    u8 b74[8];
    void* p75;
    u8 b76[8];
    void* p77;
    u8 b78[8];
    void* p79;
    u8 b80[8];
    void* p81;
    void* p82;
} lbl_80253640 = {
    {0x00,0x3A,0x00,0x52},
    (void*)((u8*)lbl_8029F4F4),
    {0x00,0x00,0x00,0x00,0x00,0x6F,0x00,0x97},
    (void*)((u8*)lbl_8029F454),
    {0x00,0x00,0x00,0x00,0x00,0xC6,0x01,0x21},
    (void*)((u8*)lbl_80159E80),
    {0x00,0x00,0x00,0x00,0x01,0x2F,0x01,0x62},
    (void*)((u8*)lbl_80159EA4),
    {0x00,0x00,0x00,0x00,0x01,0x84,0x01,0xD7},
    (void*)((u8*)lbl_80159EC0),
    {0x00,0x00,0x00,0x00,0x01,0xFB,0x02,0x28},
    (void*)((u8*)lbl_80159EDC),
    {0x00,0x00,0x00,0x00,0x02,0x31,0x02,0x57},
    (void*)((u8*)lbl_80159EF0),
    {0x00,0x00,0x00,0x00,0x02,0x73,0x02,0xE4},
    (void*)((u8*)lbl_80159F04),
    (void*)((u8*)lbl_80159F20),
    {0x02,0xEC,0x03,0x15},
    (void*)((u8*)lbl_80159F3C),
    {0x00,0x00,0x00,0x00,0x03,0x25,0x03,0x75},
    (void*)((u8*)lbl_80159F50),
    (void*)((u8*)lbl_80159F74),
    {0x03,0xA3,0x03,0xCD},
    (void*)((u8*)lbl_80159F88),
    {0x00,0x00,0x00,0x00,0x03,0xDB,0x04,0x45},
    (void*)((u8*)lbl_80159F94),
    (void*)((u8*)lbl_80159FB4),
    {0x04,0x77,0x04,0xBC},
    (void*)((u8*)lbl_80159FD0),
    {0x00,0x00,0x00,0x00,0x04,0xC9,0x05,0x40},
    (void*)((u8*)lbl_80159FF4),
    (void*)((u8*)lbl_8015A01C),
    {0x05,0x46,0x05,0xBB},
    (void*)((u8*)lbl_8015A044),
    (void*)((u8*)lbl_8015A06C),
    {0x05,0xBF,0x06,0x29},
    (void*)((u8*)lbl_8015A080),
    (void*)((u8*)lbl_8015A0A0),
    {0x06,0x2E,0x06,0xA4},
    (void*)((u8*)lbl_8015A0B8),
    (void*)((u8*)lbl_8015A0DC),
    {0x06,0xAA,0x07,0x27},
    (void*)((u8*)lbl_8015A104),
    (void*)((u8*)lbl_8015A12C),
    {0x07,0x33,0x07,0x58},
    (void*)((u8*)lbl_8015A148),
    {0x00,0x00,0x00,0x00,0x07,0x5D,0x07,0xCF},
    (void*)((u8*)lbl_8015A15C),
    (void*)((u8*)lbl_8015A180),
    {0x08,0x56,0x08,0x76},
    (void*)((u8*)lbl_8015A1A4),
    {0x00,0x00,0x00,0x00,0x08,0x7D,0x08,0xBC},
    (void*)((u8*)lbl_8015A1B0),
    {0x00,0x00,0x00,0x00,0x08,0xE8,0x09,0x7D},
    (void*)((u8*)lbl_8015A1D8),
    (void*)((u8*)lbl_8015A1FC),
    {0x09,0x97,0x0A,0x02},
    (void*)((u8*)lbl_8015A218),
    {0x00,0x00,0x00,0x00,0x0A,0x25,0x0A,0x5A},
    (void*)((u8*)lbl_8015A240),
    {0x00,0x00,0x00,0x00,0x0A,0x5F,0x0A,0xE2},
    (void*)((u8*)lbl_8015A25C),
    (void*)((u8*)lbl_8015A280),
    {0x0A,0xEE,0x0B,0x18},
    (void*)((u8*)lbl_8015A298),
    {0x00,0x00,0x00,0x00,0x0B,0x1C,0x0B,0x66},
    (void*)((u8*)lbl_8015A2AC),
    (void*)((u8*)lbl_8015A2D0),
    {0x0B,0x6F,0x0B,0xE0},
    (void*)((u8*)lbl_8015A2E8),
    (void*)((u8*)lbl_8015A30C),
    {0x0B,0xE5,0x0C,0x06},
    (void*)((u8*)lbl_8015A31C),
    {0x00,0x00,0x00,0x00,0x0C,0x15,0x0C,0x36},
    (void*)((u8*)lbl_8015A328),
    {0x00,0x00,0x00,0x00,0x0C,0x3C,0x0C,0x7C},
    (void*)((u8*)lbl_8015A33C),
    {0x00,0x00,0x00,0x00,0x0C,0x85,0x0C,0xB9},
    (void*)((u8*)lbl_8015A348),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    void* p7;
    u8 b8[4];
    void* p9;
    void* p10;
    u8 b11[4];
    void* p12;
    u8 b13[8];
    void* p14;
    void* p15;
    u8 b16[4];
    void* p17;
    void* p18;
    u8 b19[4];
    void* p20;
    u8 b21[8];
    void* p22;
    u8 b23[8];
    void* p24;
    void* p25;
    u8 b26[4];
    void* p27;
    u8 b28[8];
    void* p29;
    u8 b30[8];
    void* p31;
    void* p32;
    u8 b33[4];
    void* p34;
    void* p35;
    u8 b36[4];
    void* p37;
    void* p38;
    u8 b39[4];
    void* p40;
    void* p41;
    u8 b42[4];
    void* p43;
    void* p44;
    u8 b45[4];
    void* p46;
    u8 b47[8];
    void* p48;
    void* p49;
    u8 b50[4];
    void* p51;
    void* p52;
    u8 b53[4];
    void* p54;
    void* p55;
    u8 b56[4];
    void* p57;
    void* p58;
    u8 b59[4];
    void* p60;
    u8 b61[8];
    void* p62;
    u8 b63[8];
    void* p64;
    void* p65;
    u8 b66[4];
    void* p67;
    u8 b68[8];
    void* p69;
    void* p70;
    u8 b71[4];
    void* p72;
    void* p73;
    u8 b74[4];
    void* p75;
    void* p76;
    u8 b77[4];
    void* p78;
    void* p79;
    u8 b80[4];
    void* p81;
    u8 b82[8];
    void* p83;
    u8 b84[8];
    void* p85;
    void* p86;
    u8 b87[4];
    void* p88;
    u8 b89[8];
    void* p90;
    u8 b91[8];
    void* p92;
    void* p93;
    u8 b94[4];
    void* p95;
    void* p96;
    u8 b97[4];
    void* p98;
    void* p99;
    u8 b100[4];
    void* p101;
    u8 b102[8];
    void* p103;
    void* p104;
    u8 b105[4];
    void* p106;
    u8 b107[8];
    void* p108;
    u8 b109[8];
    void* p110;
    u8 b111[8];
    void* p112;
    u8 b113[8];
    void* p114;
    u8 b115[8];
    void* p116;
    void* p117;
    u8 b118[4];
    void* p119;
    u8 b120[8];
    void* p121;
    u8 b122[8];
    void* p123;
    void* p124;
} lbl_802537D8 = {
    {0x01,0x42,0x01,0x77},
    (void*)((u8*)lbl_8015A36C),
    {0x00,0x00,0x00,0x00,0x01,0x86,0x01,0xB0},
    (void*)((u8*)lbl_8015A380),
    {0x00,0x00,0x00,0x00,0x01,0xC7,0x01,0xF4},
    (void*)((u8*)lbl_801581A0),
    (void*)((u8*)lbl_801581C0),
    {0x01,0xFA,0x02,0x58},
    (void*)((u8*)lbl_8015A39C),
    (void*)((u8*)lbl_8015A3BC),
    {0x02,0x6F,0x02,0xAD},
    (void*)((u8*)lbl_8015A3D0),
    {0x00,0x00,0x00,0x00,0x02,0xBE,0x03,0x39},
    (void*)((u8*)lbl_8015A3E8),
    (void*)((u8*)lbl_80158240),
    {0x03,0x3D,0x03,0x6A},
    (void*)((u8*)lbl_8015A40C),
    (void*)((u8*)lbl_8015A424),
    {0x03,0x70,0x03,0x98},
    (void*)((u8*)lbl_8015A438),
    {0x00,0x00,0x00,0x00,0x03,0xA5,0x03,0xCD},
    (void*)((u8*)lbl_8015A444),
    {0x00,0x00,0x00,0x00,0x03,0xE0,0x04,0x37},
    (void*)((u8*)lbl_8015A45C),
    (void*)((u8*)lbl_8015A47C),
    {0x04,0x3A,0x04,0x60},
    (void*)((u8*)lbl_8015A49C),
    {0x00,0x00,0x00,0x00,0x04,0x74,0x04,0x9C},
    (void*)((u8*)lbl_8015A4C0),
    {0x00,0x00,0x00,0x00,0x04,0xD2,0x05,0x18},
    (void*)((u8*)lbl_8015A4D4),
    (void*)((u8*)lbl_8015A4F8),
    {0x05,0x55,0x05,0xC3},
    (void*)((u8*)lbl_8015A510),
    (void*)((u8*)lbl_8015A51C),
    {0x05,0xC9,0x06,0x20},
    (void*)((u8*)lbl_8015A540),
    (void*)((u8*)lbl_8015A560),
    {0x06,0x23,0x06,0x74},
    (void*)((u8*)lbl_8015A578),
    (void*)((u8*)lbl_8015A598),
    {0x06,0x80,0x06,0xE3},
    (void*)((u8*)lbl_8015A5B4),
    (void*)((u8*)lbl_8015A5D4),
    {0x08,0xC1,0x08,0xE9},
    (void*)((u8*)lbl_8015A5E4),
    {0x00,0x00,0x00,0x00,0x08,0xEE,0x09,0x7A},
    (void*)((u8*)lbl_8015A5F0),
    (void*)((u8*)lbl_8015A614),
    {0x09,0x7E,0x09,0xF6},
    (void*)((u8*)lbl_8015A63C),
    (void*)((u8*)lbl_8015A660),
    {0x0A,0x46,0x0A,0xD3},
    (void*)((u8*)lbl_8015A680),
    (void*)((u8*)lbl_8015A6A4),
    {0x0A,0xEB,0x0B,0x5E},
    (void*)((u8*)lbl_8015A6CC),
    (void*)((u8*)lbl_8015A6F4),
    {0x0B,0x75,0x0B,0x98},
    (void*)((u8*)lbl_8029F4FC),
    {0x00,0x00,0x00,0x00,0x0B,0xBF,0x0B,0xE1},
    (void*)((u8*)lbl_8015A71C),
    {0x00,0x00,0x00,0x00,0x0B,0xE6,0x0C,0x5E},
    (void*)((u8*)lbl_8015A738),
    (void*)((u8*)lbl_8015A75C),
    {0x0C,0x5E,0x0C,0xA6},
    (void*)((u8*)lbl_8015A784),
    {0x00,0x00,0x00,0x00,0x0C,0xB3,0x0D,0x15},
    (void*)((u8*)lbl_8015A7AC),
    (void*)((u8*)lbl_8029F504),
    {0x0D,0x30,0x0D,0x93},
    (void*)((u8*)lbl_8015A7D4),
    (void*)((u8*)lbl_8015A7FC),
    {0x0D,0xA0,0x0D,0xE2},
    (void*)((u8*)lbl_8015A808),
    (void*)((u8*)lbl_8015A82C),
    {0x0D,0xE7,0x0E,0x30},
    (void*)((u8*)lbl_8015A838),
    (void*)((u8*)lbl_8015A858),
    {0x0E,0x3A,0x0E,0x55},
    (void*)((u8*)lbl_8015A87C),
    {0x00,0x00,0x00,0x00,0x0E,0x55,0x0E,0x6E},
    (void*)((u8*)lbl_8029F50C),
    {0x00,0x00,0x00,0x00,0x0E,0x71,0x0E,0xC0},
    (void*)((u8*)lbl_8015A88C),
    (void*)((u8*)lbl_8015A8AC),
    {0x0E,0xD5,0x0F,0x1D},
    (void*)((u8*)lbl_8015A8BC),
    {0x00,0x00,0x00,0x00,0x0F,0x31,0x0F,0x90},
    (void*)((u8*)lbl_8015A8DC),
    {0x00,0x00,0x00,0x00,0x0F,0x93,0x0F,0xF4},
    (void*)((u8*)lbl_8015A8F8),
    (void*)((u8*)lbl_8015A914),
    {0x0F,0xFD,0x10,0x6C},
    (void*)((u8*)lbl_8015A934),
    (void*)((u8*)lbl_8015A95C),
    {0x10,0x6F,0x10,0xFE},
    (void*)((u8*)lbl_8015A984),
    (void*)((u8*)lbl_8015A9B0),
    {0x11,0x03,0x11,0x31},
    (void*)((u8*)lbl_8015A9D8),
    {0x00,0x00,0x00,0x00,0x11,0x37,0x11,0x72},
    (void*)((u8*)lbl_8015A9F8),
    (void*)((u8*)lbl_8015AA18),
    {0x11,0x78,0x11,0x90},
    (void*)((u8*)lbl_8015AA24),
    {0x00,0x00,0x00,0x00,0x11,0x94,0x11,0xC4},
    (void*)((u8*)lbl_8015AA34),
    {0x00,0x00,0x00,0x00,0x11,0xDC,0x12,0x02},
    (void*)((u8*)lbl_8015AA50),
    {0x00,0x00,0x00,0x00,0x12,0x19,0x12,0x36},
    (void*)((u8*)lbl_8029F514),
    {0x00,0x00,0x00,0x00,0x12,0x43,0x12,0x81},
    (void*)((u8*)lbl_8015AA64),
    {0x00,0x00,0x00,0x00,0x13,0x30,0x13,0x76},
    (void*)((u8*)lbl_8015AA7C),
    (void*)((u8*)lbl_8015AAA8),
    {0x13,0x7A,0x13,0xD3},
    (void*)((u8*)lbl_8015AAB4),
    {0x00,0x00,0x00,0x00,0x13,0xE1,0x14,0x00},
    (void*)((u8*)lbl_8015AAD8),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    u8 b7[8];
    void* p8;
    void* p9;
    u8 b10[4];
    void* p11;
    u8 b12[8];
    void* p13;
    void* p14;
    u8 b15[4];
    void* p16;
    u8 b17[8];
    void* p18;
    void* p19;
    u8 b20[4];
    void* p21;
    u8 b22[8];
    void* p23;
    u8 b24[8];
    void* p25;
    u8 b26[8];
    void* p27;
    void* p28;
    u8 b29[4];
    void* p30;
    void* p31;
    u8 b32[4];
    void* p33;
    void* p34;
    u8 b35[4];
    void* p36;
    u8 b37[8];
    void* p38;
    void* p39;
    u8 b40[4];
    void* p41;
    u8 b42[8];
    void* p43;
    u8 b44[8];
    void* p45;
    void* p46;
    u8 b47[4];
    void* p48;
    void* p49;
    u8 b50[4];
    void* p51;
    u8 b52[8];
    void* p53;
    u8 b54[8];
    void* p55;
    void* p56;
    u8 b57[4];
    void* p58;
    void* p59;
    u8 b60[4];
    void* p61;
    void* p62;
    u8 b63[4];
    void* p64;
    void* p65;
    u8 b66[4];
    void* p67;
    u8 b68[8];
    void* p69;
    void* p70;
} lbl_80253A24 = {
    {0x00,0x21,0x00,0x46},
    (void*)((u8*)lbl_8015AAE8),
    {0x00,0x00,0x00,0x00,0x00,0x56,0x00,0x7A},
    (void*)((u8*)lbl_8015AB00),
    {0x00,0x00,0x00,0x00,0x00,0xA8,0x00,0xEA},
    (void*)((u8*)lbl_8015AB14),
    {0x00,0x00,0x00,0x00,0x00,0xF9,0x01,0x65},
    (void*)((u8*)lbl_8015AB24),
    (void*)((u8*)lbl_8015AB4C),
    {0x01,0x6F,0x01,0x9C},
    (void*)((u8*)lbl_8015AB64),
    {0x00,0x00,0x00,0x00,0x01,0xA9,0x01,0xFB},
    (void*)((u8*)lbl_8015AB80),
    (void*)((u8*)lbl_8015ABA0),
    {0x02,0x0D,0x02,0x58},
    (void*)((u8*)lbl_8015ABB8),
    {0x00,0x00,0x00,0x00,0x02,0x65,0x02,0xA9},
    (void*)((u8*)lbl_8015ABD8),
    (void*)((u8*)lbl_8015ABF8),
    {0x02,0xAF,0x02,0xF4},
    (void*)((u8*)lbl_8015AC04),
    {0x00,0x00,0x00,0x00,0x03,0x12,0x03,0x3C},
    (void*)((u8*)lbl_8015AC18),
    {0x00,0x00,0x00,0x00,0x03,0x8D,0x03,0xB2},
    (void*)((u8*)lbl_8029F51C),
    {0x00,0x00,0x00,0x00,0x03,0xB9,0x04,0x13},
    (void*)((u8*)lbl_8015AC30),
    (void*)((u8*)lbl_8015AC50),
    {0x04,0x1C,0x04,0x81},
    (void*)((u8*)lbl_8015AC64),
    (void*)((u8*)lbl_8015AC84),
    {0x04,0xE6,0x05,0x1E},
    (void*)((u8*)lbl_8015ACA8),
    (void*)((u8*)lbl_8015ACB8),
    {0x05,0x23,0x05,0x3F},
    (void*)((u8*)lbl_8029F3F0),
    {0x00,0x00,0x00,0x00,0x05,0x49,0x05,0xB2},
    (void*)((u8*)lbl_8015ACD8),
    (void*)((u8*)lbl_8015AD00),
    {0x05,0xCB,0x05,0xE7},
    (void*)((u8*)lbl_8015AD18),
    {0x00,0x00,0x00,0x00,0x05,0xEF,0x06,0x15},
    (void*)((u8*)lbl_8015AD24),
    {0x00,0x00,0x00,0x00,0x06,0x38,0x06,0x94},
    (void*)((u8*)lbl_8015AD3C),
    (void*)((u8*)lbl_8015AD50),
    {0x06,0xBC,0x07,0x1F},
    (void*)((u8*)lbl_8015AD70),
    (void*)((u8*)lbl_8015AD8C),
    {0x07,0x3C,0x07,0x61},
    (void*)((u8*)lbl_8015ADA8),
    {0x00,0x00,0x00,0x00,0x07,0x64,0x07,0x7C},
    (void*)((u8*)lbl_8029F524),
    {0x00,0x00,0x00,0x00,0x08,0xF0,0x09,0x2E},
    (void*)((u8*)lbl_8015ADB8),
    (void*)((u8*)lbl_8015ADC4),
    {0x09,0x3E,0x09,0x7F},
    (void*)((u8*)lbl_8015ADE8),
    (void*)((u8*)lbl_8015AC50),
    {0x09,0x8E,0x0A,0x06},
    (void*)((u8*)lbl_8015AE0C),
    (void*)((u8*)lbl_8015AE30),
    {0x0A,0x30,0x0A,0xC2},
    (void*)((u8*)lbl_8015AE40),
    (void*)((u8*)lbl_8015AE5C),
    {0x0A,0xD7,0x0A,0xF8},
    (void*)((u8*)lbl_8015AE6C),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    void* p7;
    u8 b8[4];
    void* p9;
    u8 b10[8];
    void* p11;
    void* p12;
    u8 b13[4];
    void* p14;
    void* p15;
    u8 b16[4];
    void* p17;
    u8 b18[8];
    void* p19;
    void* p20;
} lbl_80253B74 = {
    {0x00,0x46,0x00,0x86},
    (void*)((u8*)lbl_8015AE78),
    {0x00,0x00,0x00,0x00,0x00,0x99,0x00,0xBA},
    (void*)((u8*)lbl_8015AE94),
    {0x00,0x00,0x00,0x00,0x01,0x12,0x01,0x57},
    (void*)((u8*)lbl_8015AEA4),
    (void*)((u8*)lbl_8015AEB4),
    {0x01,0x71,0x01,0xC0},
    (void*)((u8*)lbl_80159418),
    {0x00,0x00,0x00,0x00,0x02,0x40,0x02,0x81},
    (void*)((u8*)lbl_8015AED0),
    (void*)((u8*)lbl_8015AEEC),
    {0x02,0x84,0x02,0xE8},
    (void*)((u8*)lbl_8015AF00),
    (void*)((u8*)lbl_8015AF20),
    {0x03,0x1B,0x03,0x48},
    (void*)((u8*)lbl_8015AF44),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    void* p7;
    u8 b8[4];
    void* p9;
    void* p10;
    u8 b11[4];
    void* p12;
    void* p13;
    u8 b14[4];
    void* p15;
    void* p16;
    u8 b17[4];
    void* p18;
    u8 b19[8];
    void* p20;
    u8 b21[8];
    void* p22;
    u8 b23[8];
    void* p24;
    u8 b25[8];
    void* p26;
    void* p27;
    u8 b28[4];
    void* p29;
    u8 b30[8];
    void* p31;
    u8 b32[8];
    void* p33;
    u8 b34[8];
    void* p35;
    u8 b36[8];
    void* p37;
    void* p38;
    u8 b39[4];
    void* p40;
    void* p41;
    u8 b42[4];
    void* p43;
    u8 b44[8];
    void* p45;
    void* p46;
    u8 b47[4];
    void* p48;
    void* p49;
    u8 b50[4];
    void* p51;
    u8 b52[8];
    void* p53;
    u8 b54[8];
    void* p55;
    void* p56;
    u8 b57[4];
    void* p58;
    void* p59;
    u8 b60[4];
    void* p61;
    u8 b62[8];
    void* p63;
    u8 b64[8];
    void* p65;
    void* p66;
    u8 b67[4];
    void* p68;
    void* p69;
    u8 b70[4];
    void* p71;
    void* p72;
    u8 b73[4];
    void* p74;
    void* p75;
    u8 b76[4];
    void* p77;
    void* p78;
    u8 b79[4];
    void* p80;
    void* p81;
    u8 b82[4];
    void* p83;
    u8 b84[8];
    void* p85;
    u8 b86[8];
    void* p87;
    u8 b88[8];
    void* p89;
    u8 b90[8];
    void* p91;
    void* p92;
    u8 b93[4];
    void* p94;
    u8 b95[8];
    void* p96;
    u8 b97[8];
    void* p98;
    void* p99;
    u8 b100[4];
    void* p101;
    u8 b102[8];
    void* p103;
    u8 b104[8];
    void* p105;
    u8 b106[8];
    void* p107;
    u8 b108[8];
    void* p109;
    void* p110;
    u8 b111[4];
    void* p112;
    void* p113;
} lbl_80253BD4 = {
    {0x01,0x39,0x01,0x74},
    (void*)((u8*)lbl_8015AF64),
    {0x00,0x00,0x00,0x00,0x01,0x7F,0x01,0xB3},
    (void*)((u8*)lbl_8015AF78),
    {0x00,0x00,0x00,0x00,0x01,0xBD,0x01,0xEF},
    (void*)((u8*)lbl_8015AF8C),
    (void*)((u8*)lbl_8015AFA8),
    {0x01,0xF5,0x02,0x58},
    (void*)((u8*)lbl_8015AFB4),
    (void*)((u8*)lbl_8015AFD0),
    {0x02,0x6D,0x02,0xAA},
    (void*)((u8*)lbl_8015AFE4),
    (void*)((u8*)lbl_8015B000),
    {0x02,0xB9,0x03,0x13},
    (void*)((u8*)lbl_8015B00C),
    (void*)((u8*)lbl_8015B028),
    {0x03,0x16,0x03,0x4D},
    (void*)((u8*)lbl_8015B040),
    {0x00,0x00,0x00,0x00,0x03,0x51,0x03,0x74},
    (void*)((u8*)lbl_8015B060),
    {0x00,0x00,0x00,0x00,0x03,0x76,0x03,0x90},
    (void*)((u8*)lbl_8015B080),
    {0x00,0x00,0x00,0x00,0x03,0xA3,0x03,0xCB},
    (void*)((u8*)lbl_8015B08C),
    {0x00,0x00,0x00,0x00,0x03,0xE2,0x04,0x1F},
    (void*)((u8*)lbl_8015B09C),
    (void*)((u8*)lbl_801582B4),
    {0x04,0x25,0x04,0x71},
    (void*)((u8*)lbl_8015B0AC),
    {0x00,0x00,0x00,0x00,0x04,0x7C,0x04,0x8F},
    (void*)((u8*)lbl_8015B0CC),
    {0x00,0x00,0x00,0x00,0x04,0x94,0x04,0xE5},
    (void*)((u8*)lbl_8015B0D8),
    {0x00,0x00,0x00,0x00,0x05,0x21,0x05,0x3A},
    (void*)((u8*)lbl_8029F52C),
    {0x00,0x00,0x00,0x00,0x05,0x4B,0x05,0x98},
    (void*)((u8*)lbl_8015B0FC),
    (void*)((u8*)lbl_8015B11C),
    {0x05,0xA9,0x06,0x15},
    (void*)((u8*)lbl_8015B134),
    (void*)((u8*)lbl_8015B150),
    {0x06,0x39,0x06,0x4B},
    (void*)((u8*)lbl_8015B168),
    {0x00,0x00,0x00,0x00,0x06,0x4E,0x06,0x89},
    (void*)((u8*)lbl_8015B174),
    (void*)((u8*)lbl_8015B180),
    {0x07,0x3B,0x07,0x95},
    (void*)((u8*)lbl_8015B19C),
    (void*)((u8*)lbl_8015B1B8),
    {0x07,0x9C,0x07,0xB3},
    (void*)((u8*)lbl_8015B1D8),
    {0x00,0x00,0x00,0x00,0x07,0xC5,0x08,0x03},
    (void*)((u8*)lbl_8015B1E4),
    {0x00,0x00,0x00,0x00,0x08,0x5E,0x08,0xBA},
    (void*)((u8*)lbl_8015B208),
    (void*)((u8*)lbl_8015B22C),
    {0x08,0xC8,0x09,0x09},
    (void*)((u8*)lbl_8015B24C),
    (void*)((u8*)lbl_8015B26C),
    {0x09,0x11,0x09,0x5A},
    (void*)((u8*)lbl_8015B278),
    {0x00,0x00,0x00,0x00,0x09,0x6D,0x09,0xA2},
    (void*)((u8*)lbl_8015B298),
    {0x00,0x00,0x00,0x00,0x09,0xA5,0x09,0xD8},
    (void*)((u8*)lbl_8015B2B4),
    (void*)((u8*)lbl_8015B26C),
    {0x09,0xDD,0x0A,0x28},
    (void*)((u8*)lbl_8015B2D0),
    (void*)((u8*)lbl_8015B2F0),
    {0x0A,0x3F,0x0A,0x91},
    (void*)((u8*)lbl_8015B304),
    (void*)((u8*)lbl_8015B324),
    {0x0A,0xB1,0x0B,0x1D},
    (void*)((u8*)lbl_8015B348),
    (void*)((u8*)lbl_8015B368),
    {0x0B,0x1D,0x0B,0x3F},
    (void*)((u8*)lbl_8015B374),
    (void*)((u8*)lbl_8015B38C),
    {0x0B,0xEC,0x0C,0x40},
    (void*)((u8*)lbl_8015B3B4),
    (void*)((u8*)lbl_8015B3D0),
    {0x0C,0x4C,0x0C,0x85},
    (void*)((u8*)lbl_8015B3E4),
    {0x00,0x00,0x00,0x00,0x0C,0xB7,0x0D,0x02},
    (void*)((u8*)lbl_8015B3FC),
    {0x00,0x00,0x00,0x00,0x0D,0x14,0x0D,0x38},
    (void*)((u8*)lbl_8015B420),
    {0x00,0x00,0x00,0x00,0x0D,0x4E,0x0D,0x98},
    (void*)((u8*)lbl_8015B430),
    {0x00,0x00,0x00,0x00,0x0D,0xA1,0x0D,0xFA},
    (void*)((u8*)lbl_8015B44C),
    (void*)((u8*)lbl_8015B474),
    {0x0E,0x08,0x0E,0x4D},
    (void*)((u8*)lbl_8015B488),
    {0x00,0x00,0x00,0x00,0x0E,0x60,0x0E,0x81},
    (void*)((u8*)lbl_8015B4A0),
    {0x00,0x00,0x00,0x00,0x0E,0x86,0x0E,0xFB},
    (void*)((u8*)lbl_8015B4B0),
    (void*)((u8*)lbl_8015B3D0),
    {0x0E,0xFF,0x0F,0x23},
    (void*)((u8*)lbl_8015B4DC),
    {0x00,0x00,0x00,0x00,0x0F,0x3A,0x0F,0x50},
    (void*)((u8*)lbl_8015B4EC),
    {0x00,0x00,0x00,0x00,0x10,0xDB,0x11,0x29},
    (void*)((u8*)lbl_8015B4F8),
    {0x00,0x00,0x00,0x00,0x11,0x62,0x11,0xEF},
    (void*)((u8*)lbl_8015B51C),
    {0x00,0x00,0x00,0x00,0x11,0xF7,0x12,0x32},
    (void*)((u8*)lbl_8015B528),
    (void*)((u8*)lbl_8015B548),
    {0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    u8 b7[8];
    void* p8;
    void* p9;
    u8 b10[4];
    void* p11;
    void* p12;
    u8 b13[4];
    void* p14;
    u8 b15[8];
    void* p16;
    u8 b17[8];
    void* p18;
    void* p19;
    u8 b20[4];
    void* p21;
    u8 b22[8];
    void* p23;
    u8 b24[8];
    void* p25;
    u8 b26[8];
    void* p27;
    u8 b28[8];
    void* p29;
    u8 b30[8];
    void* p31;
    u8 b32[8];
    void* p33;
    void* p34;
    u8 b35[4];
    void* p36;
    void* p37;
} lbl_80253DFC = {
    {0x00,0x2C,0x00,0x51},
    (void*)((u8*)lbl_8015B554),
    {0x00,0x00,0x00,0x00,0x00,0x58,0x00,0x8D},
    (void*)((u8*)lbl_8015B560),
    {0x00,0x00,0x00,0x00,0x00,0x94,0x00,0xF0},
    (void*)((u8*)lbl_8015B578),
    {0x00,0x00,0x00,0x00,0x00,0xF9,0x01,0x3D},
    (void*)((u8*)lbl_8015B594),
    (void*)((u8*)lbl_8015B5B8),
    {0x01,0x50,0x01,0xA0},
    (void*)((u8*)lbl_8015B5C8),
    (void*)((u8*)lbl_8015B5EC),
    {0x01,0xA4,0x01,0xC5},
    (void*)((u8*)lbl_8015B5F8),
    {0x00,0x00,0x00,0x00,0x01,0xCB,0x01,0xFD},
    (void*)((u8*)lbl_8015B608),
    {0x00,0x00,0x00,0x00,0x02,0x07,0x02,0x28},
    (void*)((u8*)lbl_8015B630),
    (void*)((u8*)lbl_8015B64C),
    {0x02,0x32,0x02,0x4A},
    (void*)((u8*)lbl_8015B658),
    {0x00,0x00,0x00,0x00,0x02,0x5C,0x02,0xA6},
    (void*)((u8*)lbl_8015B670),
    {0x00,0x00,0x00,0x00,0x02,0xAA,0x02,0xCF},
    (void*)((u8*)lbl_8015B68C),
    {0x00,0x00,0x00,0x00,0x02,0xCF,0x02,0xEA},
    (void*)((u8*)lbl_8015B69C),
    {0x00,0x00,0x00,0x00,0x02,0xEE,0x03,0x18},
    (void*)((u8*)lbl_8015B6A8),
    {0x00,0x00,0x00,0x00,0x03,0x28,0x03,0x46},
    (void*)((u8*)lbl_8015B6BC),
    {0x00,0x00,0x00,0x00,0x03,0x51,0x03,0x85},
    (void*)((u8*)lbl_8015B6D0),
    (void*)((u8*)lbl_8015B6EC),
    {0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    void* p7;
    u8 b8[4];
    void* p9;
    void* p10;
    u8 b11[4];
    void* p12;
    void* p13;
    u8 b14[4];
    void* p15;
    u8 b16[8];
    void* p17;
    u8 b18[8];
    void* p19;
    u8 b20[8];
    void* p21;
    void* p22;
    u8 b23[4];
    void* p24;
    u8 b25[8];
    void* p26;
    u8 b27[8];
    void* p28;
    u8 b29[8];
    void* p30;
    u8 b31[8];
    void* p32;
    u8 b33[8];
    void* p34;
    u8 b35[8];
    void* p36;
    void* p37;
    u8 b38[4];
    void* p39;
    void* p40;
    u8 b41[4];
    void* p42;
    u8 b43[8];
    void* p44;
    u8 b45[8];
    void* p46;
    u8 b47[8];
    void* p48;
    u8 b49[8];
    void* p50;
    void* p51;
    u8 b52[4];
    void* p53;
    void* p54;
    u8 b55[4];
    void* p56;
    void* p57;
    u8 b58[4];
    void* p59;
    u8 b60[8];
    void* p61;
    u8 b62[8];
    void* p63;
    u8 b64[8];
    void* p65;
    u8 b66[8];
    void* p67;
    u8 b68[8];
    void* p69;
    u8 b70[8];
    void* p71;
    u8 b72[8];
    void* p73;
    u8 b74[8];
    void* p75;
    void* p76;
    u8 b77[4];
    void* p78;
    u8 b79[8];
    void* p80;
    u8 b81[8];
    void* p82;
    u8 b83[8];
    void* p84;
    u8 b85[8];
    void* p86;
    u8 b87[8];
    void* p88;
    u8 b89[8];
    void* p90;
    u8 b91[8];
    void* p92;
    void* p93;
} lbl_80253EBC = {
    {0x00,0x23,0x00,0x5A},
    (void*)((u8*)lbl_8015B708),
    {0x00,0x00,0x00,0x00,0x00,0x62,0x00,0x7F},
    (void*)((u8*)lbl_8015B71C),
    {0x00,0x00,0x00,0x00,0x00,0x84,0x00,0xD8},
    (void*)((u8*)lbl_8015B728),
    (void*)((u8*)lbl_8015B748),
    {0x00,0xE8,0x01,0x0C},
    (void*)((u8*)lbl_8029F534),
    (void*)((u8*)lbl_8015B764),
    {0x01,0x25,0x01,0x8F},
    (void*)((u8*)lbl_8015B770),
    (void*)((u8*)lbl_8015B790),
    {0x01,0x93,0x01,0xB1},
    (void*)((u8*)lbl_8029F534),
    {0x00,0x00,0x00,0x00,0x01,0xD0,0x02,0x14},
    (void*)((u8*)lbl_8015B7B0),
    {0x00,0x00,0x00,0x00,0x02,0x1F,0x02,0x45},
    (void*)((u8*)lbl_8029F53C),
    {0x00,0x00,0x00,0x00,0x02,0x50,0x02,0xB2},
    (void*)((u8*)lbl_8015B7D0),
    (void*)((u8*)lbl_8015B7F0),
    {0x02,0xD2,0x02,0xFC},
    (void*)((u8*)lbl_8015B808),
    {0x00,0x00,0x00,0x00,0x03,0x02,0x03,0x22},
    (void*)((u8*)lbl_8015B814),
    {0x00,0x00,0x00,0x00,0x03,0x9F,0x03,0xCC},
    (void*)((u8*)lbl_8015B820),
    {0x00,0x00,0x00,0x00,0x04,0x4E,0x04,0x86},
    (void*)((u8*)lbl_8015B830),
    {0x00,0x00,0x00,0x00,0x04,0x95,0x05,0x04},
    (void*)((u8*)lbl_8015B848),
    {0x00,0x00,0x00,0x00,0x05,0x13,0x05,0x34},
    (void*)((u8*)lbl_8015B874),
    {0x00,0x00,0x00,0x00,0x05,0x46,0x05,0xB6},
    (void*)((u8*)lbl_8015B890),
    (void*)((u8*)lbl_8015B8A8),
    {0x06,0x15,0x06,0x5F},
    (void*)((u8*)lbl_8015B8D0),
    (void*)((u8*)lbl_8015B8DC),
    {0x07,0xCC,0x08,0x08},
    (void*)((u8*)lbl_8015B8F8),
    {0x00,0x00,0x00,0x00,0x08,0x1F,0x08,0x39},
    (void*)((u8*)lbl_8029F544),
    {0x00,0x00,0x00,0x00,0x08,0x4F,0x08,0x85},
    (void*)((u8*)lbl_8015B920),
    {0x00,0x00,0x00,0x00,0x08,0x9C,0x08,0xD5},
    (void*)((u8*)lbl_8015B944),
    {0x00,0x00,0x00,0x00,0x08,0xE0,0x09,0x1E},
    (void*)((u8*)lbl_8015B968),
    (void*)((u8*)lbl_8015B984),
    {0x09,0x1E,0x09,0x69},
    (void*)((u8*)lbl_8015B99C),
    (void*)((u8*)lbl_8015B9B8),
    {0x09,0x85,0x09,0xF3},
    (void*)((u8*)lbl_8015B9D8),
    (void*)((u8*)lbl_8015BA00),
    {0x0A,0x00,0x0A,0x38},
    (void*)((u8*)lbl_8015BA2C),
    {0x00,0x00,0x00,0x00,0x0A,0x3E,0x0A,0x70},
    (void*)((u8*)lbl_8015BA44),
    {0x00,0x00,0x00,0x00,0x0A,0xA5,0x0A,0xCA},
    (void*)((u8*)lbl_8015BA54),
    {0x00,0x00,0x00,0x00,0x0A,0xF1,0x0B,0x1B},
    (void*)((u8*)lbl_8015BA60),
    {0x00,0x00,0x00,0x00,0x0B,0x22,0x0B,0x4F},
    (void*)((u8*)lbl_8015BA74),
    {0x00,0x00,0x00,0x00,0x0B,0x82,0x0B,0x9D},
    (void*)((u8*)lbl_8015BA94),
    {0x00,0x00,0x00,0x00,0x0B,0xAF,0x0B,0xD4},
    (void*)((u8*)lbl_8015BAA0),
    {0x00,0x00,0x00,0x00,0x0B,0xDC,0x0B,0xFE},
    (void*)((u8*)lbl_8015BAC0),
    {0x00,0x00,0x00,0x00,0x0C,0x0D,0x0C,0x42},
    (void*)((u8*)lbl_8015BAD4),
    (void*)((u8*)lbl_8015BAEC),
    {0x0C,0x48,0x0C,0x76},
    (void*)((u8*)lbl_8015BB0C),
    {0x00,0x00,0x00,0x00,0x0C,0x8A,0x0C,0xAC},
    (void*)((u8*)lbl_8015BB30),
    {0x00,0x00,0x00,0x00,0x0D,0x11,0x0D,0x4C},
    (void*)((u8*)lbl_8015BB40),
    {0x00,0x00,0x00,0x00,0x0D,0x50,0x0D,0x91},
    (void*)((u8*)lbl_8015BB64),
    {0x00,0x00,0x00,0x00,0x0D,0x99,0x0D,0xD1},
    (void*)((u8*)lbl_8015BB74),
    {0x00,0x00,0x00,0x00,0x0D,0xE6,0x0E,0x16},
    (void*)((u8*)lbl_8015BB84),
    {0x00,0x00,0x00,0x00,0x0E,0x32,0x0E,0x63},
    (void*)((u8*)lbl_8015BB9C),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    u8 b7[8];
    void* p8;
    u8 b9[8];
    void* p10;
    u8 b11[8];
    void* p12;
    u8 b13[8];
    void* p14;
    void* p15;
} lbl_802540A8 = {
    {0x01,0xC8,0x01,0xF7},
    (void*)((u8*)lbl_8015BBB8),
    {0x00,0x00,0x00,0x00,0x02,0x3F,0x02,0x90},
    (void*)((u8*)lbl_8015BBDC),
    {0x00,0x00,0x00,0x00,0x02,0xB0,0x02,0xCA},
    (void*)((u8*)lbl_8029F54C),
    {0x00,0x00,0x00,0x00,0x02,0xE8,0x03,0x1B},
    (void*)((u8*)lbl_8015BBF4),
    {0x00,0x00,0x00,0x00,0x03,0x53,0x03,0x70},
    (void*)((u8*)lbl_8029F53C),
    {0x00,0x00,0x00,0x00,0x03,0x99,0x03,0xCC},
    (void*)((u8*)lbl_8015BC10),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    u8 b7[8];
    void* p8;
    u8 b9[8];
    void* p10;
    u8 b11[8];
    void* p12;
    u8 b13[8];
    void* p14;
    u8 b15[8];
    void* p16;
    u8 b17[8];
    void* p18;
    void* p19;
} lbl_802540FC = {
    {0x01,0xA3,0x01,0xF7},
    (void*)((u8*)lbl_8015BC1C),
    {0x00,0x00,0x00,0x00,0x02,0x70,0x02,0xA5},
    (void*)((u8*)lbl_8015BC40),
    {0x00,0x00,0x00,0x00,0x02,0xB4,0x02,0xD1},
    (void*)((u8*)lbl_8015BC58),
    {0x00,0x00,0x00,0x00,0x02,0xE1,0x03,0x08},
    (void*)((u8*)lbl_8015BC6C),
    {0x00,0x00,0x00,0x00,0x04,0x07,0x04,0x26},
    (void*)((u8*)lbl_8015BC84),
    {0x00,0x00,0x00,0x00,0x04,0x4A,0x04,0x77},
    (void*)((u8*)lbl_8015BCA0),
    {0x00,0x00,0x00,0x00,0x04,0x87,0x04,0xA6},
    (void*)((u8*)lbl_8015BCBC),
    {0x00,0x00,0x00,0x00,0x04,0xCF,0x04,0xED},
    (void*)((u8*)lbl_8015BCCC),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    void* p5;
    u8 b6[4];
    void* p7;
    u8 b8[8];
    void* p9;
    void* p10;
    u8 b11[4];
    void* p12;
    u8 b13[8];
    void* p14;
    u8 b15[8];
    void* p16;
    u8 b17[8];
    void* p18;
    u8 b19[8];
    void* p20;
    u8 b21[8];
    void* p22;
    u8 b23[8];
    void* p24;
    void* p25;
    u8 b26[4];
    void* p27;
    void* p28;
} lbl_80254168 = {
    {0x01,0x89,0x01,0xBD},
    (void*)((u8*)lbl_8015BCDC),
    {0x00,0x00,0x00,0x00,0x02,0x85,0x02,0xC2},
    (void*)((u8*)lbl_8015BCF0),
    (void*)((u8*)lbl_8015BD14),
    {0x02,0xDD,0x03,0x11},
    (void*)((u8*)lbl_8015BD20),
    {0x00,0x00,0x00,0x00,0x03,0x1B,0x03,0x90},
    (void*)((u8*)lbl_8015BD48),
    (void*)((u8*)lbl_8015BD74),
    {0x03,0xA3,0x03,0xD3},
    (void*)((u8*)lbl_8015BDA0),
    {0x00,0x00,0x00,0x00,0x03,0xE4,0x04,0x1B},
    (void*)((u8*)lbl_8015BDB8),
    {0x00,0x00,0x00,0x00,0x04,0x1B,0x04,0x43},
    (void*)((u8*)lbl_8015BDDC),
    {0x00,0x00,0x00,0x00,0x04,0x58,0x04,0x8B},
    (void*)((u8*)lbl_8015BDF4),
    {0x00,0x00,0x00,0x00,0x04,0x8F,0x04,0xC6},
    (void*)((u8*)lbl_8015BE10),
    {0x00,0x00,0x00,0x00,0x04,0xF6,0x05,0x38},
    (void*)((u8*)lbl_8015BE2C),
    {0x00,0x00,0x00,0x00,0x05,0x87,0x05,0xD0},
    (void*)((u8*)lbl_8015BE38),
    (void*)((u8*)lbl_8015BE44),
    {0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    void* p7;
    u8 b8[4];
    void* p9;
    u8 b10[8];
    void* p11;
    u8 b12[8];
    void* p13;
    u8 b14[8];
    void* p15;
    void* p16;
    u8 b17[4];
    void* p18;
    u8 b19[8];
    void* p20;
    u8 b21[8];
    void* p22;
    void* p23;
    u8 b24[4];
    void* p25;
    void* p26;
} lbl_802541F8 = {
    {0x01,0x43,0x01,0x62},
    (void*)((u8*)lbl_8029F554),
    {0x00,0x00,0x00,0x00,0x01,0x9B,0x01,0xCB},
    (void*)((u8*)lbl_8015BE68),
    {0x00,0x00,0x00,0x00,0x02,0x13,0x02,0x59},
    (void*)((u8*)lbl_8015BE80),
    (void*)((u8*)lbl_8015BE94),
    {0x02,0x67,0x02,0xA4},
    (void*)((u8*)lbl_8029F55C),
    {0x00,0x00,0x00,0x00,0x02,0xAF,0x02,0xE5},
    (void*)((u8*)lbl_8015BEB0),
    {0x00,0x00,0x00,0x00,0x03,0x00,0x03,0x45},
    (void*)((u8*)lbl_8015BB30),
    {0x00,0x00,0x00,0x00,0x03,0x4C,0x03,0x9D},
    (void*)((u8*)lbl_8015BECC),
    (void*)((u8*)lbl_8015BEE4),
    {0x03,0xBC,0x03,0xE1},
    (void*)((u8*)lbl_8015BEF4),
    {0x00,0x00,0x00,0x00,0x04,0x1F,0x04,0x45},
    (void*)((u8*)lbl_8015BF0C),
    {0x00,0x00,0x00,0x00,0x04,0x48,0x04,0x88},
    (void*)((u8*)lbl_8015BF24),
    (void*)((u8*)lbl_8015BF38),
    {0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    u8 b7[8];
    void* p8;
    u8 b9[8];
    void* p10;
    u8 b11[8];
    void* p12;
    u8 b13[8];
    void* p14;
    u8 b15[8];
    void* p16;
    void* p17;
} lbl_8025427C = {
    {0x01,0x68,0x01,0xA0},
    (void*)((u8*)lbl_8015BF50),
    {0x00,0x00,0x00,0x00,0x01,0xB3,0x01,0xCF},
    (void*)((u8*)lbl_8029F564),
    {0x00,0x00,0x00,0x00,0x01,0xD8,0x02,0x1D},
    (void*)((u8*)lbl_8015BF64),
    {0x00,0x00,0x00,0x00,0x02,0x39,0x02,0x73},
    (void*)((u8*)lbl_8015BF80),
    {0x00,0x00,0x00,0x00,0x02,0xBE,0x02,0xF8},
    (void*)((u8*)lbl_8015BFA4),
    {0x00,0x00,0x00,0x00,0x03,0x4A,0x03,0x8A},
    (void*)((u8*)lbl_8015BFB4),
    {0x00,0x00,0x00,0x00,0x04,0x54,0x04,0x84},
    (void*)((u8*)lbl_8015BFC4),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    void* p5;
    u8 b6[4];
    void* p7;
    u8 b8[8];
    void* p9;
    u8 b10[8];
    void* p11;
    u8 b12[8];
    void* p13;
    void* p14;
    u8 b15[4];
    void* p16;
    void* p17;
    u8 b18[4];
    void* p19;
    void* p20;
    u8 b21[4];
    void* p22;
    u8 b23[8];
    void* p24;
    u8 b25[8];
    void* p26;
    u8 b27[8];
    void* p28;
    u8 b29[8];
    void* p30;
    void* p31;
} lbl_802542DC = {
    {0x01,0x74,0x01,0x99},
    (void*)((u8*)lbl_8015BFE8),
    {0x00,0x00,0x00,0x00,0x01,0xAB,0x01,0xEF},
    (void*)((u8*)lbl_8015BFFC),
    (void*)((u8*)lbl_8015C018),
    {0x01,0xF9,0x02,0x10},
    (void*)((u8*)lbl_8015B0CC),
    {0x00,0x00,0x00,0x00,0x02,0x21,0x02,0x3C},
    (void*)((u8*)lbl_8015C028),
    {0x00,0x00,0x00,0x00,0x02,0x57,0x02,0x90},
    (void*)((u8*)lbl_8015C040),
    {0x00,0x00,0x00,0x00,0x02,0x90,0x02,0xED},
    (void*)((u8*)lbl_8015C068),
    (void*)((u8*)lbl_8015C08C),
    {0x02,0xF0,0x03,0x5C},
    (void*)((u8*)lbl_8015C0A8),
    (void*)((u8*)lbl_8015C0BC),
    {0x03,0x65,0x03,0xBA},
    (void*)((u8*)lbl_8015C0DC),
    (void*)((u8*)lbl_8015C0F8),
    {0x03,0xCE,0x04,0x0C},
    (void*)((u8*)lbl_8015C114),
    {0x00,0x00,0x00,0x00,0x04,0x17,0x04,0x39},
    (void*)((u8*)lbl_8015C12C),
    {0x00,0x00,0x00,0x00,0x04,0x9B,0x04,0xBB},
    (void*)((u8*)lbl_8015C144),
    {0x00,0x00,0x00,0x00,0x04,0xBE,0x04,0xE6},
    (void*)((u8*)lbl_8015C154),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    u8 b7[8];
    void* p8;
    u8 b9[8];
    void* p10;
    void* p11;
} lbl_80254378 = {
    {0x01,0x81,0x01,0xA2},
    (void*)((u8*)lbl_8015BCDC),
    {0x00,0x00,0x00,0x00,0x01,0xA5,0x01,0xCD},
    (void*)((u8*)lbl_8015C170),
    {0x00,0x00,0x00,0x00,0x02,0x5C,0x02,0x80},
    (void*)((u8*)lbl_8015C188),
    {0x00,0x00,0x00,0x00,0x02,0x93,0x02,0xAF},
    (void*)((u8*)lbl_8015C19C),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    u8 b7[8];
    void* p8;
    void* p9;
} lbl_802543B4 = {
    {0x01,0x82,0x01,0xAA},
    (void*)((u8*)lbl_8015BCDC),
    {0x00,0x00,0x00,0x00,0x01,0xC8,0x02,0x11},
    (void*)((u8*)lbl_8015C1A8),
    {0x00,0x00,0x00,0x00,0x02,0x68,0x02,0xC0},
    (void*)((u8*)lbl_8015C1C4),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    u8 b7[8];
    void* p8;
    u8 b9[8];
    void* p10;
    u8 b11[8];
    void* p12;
    u8 b13[8];
    void* p14;
    u8 b15[8];
    void* p16;
    void* p17;
} lbl_802543E4 = {
    {0x02,0x26,0x02,0x47},
    (void*)((u8*)lbl_8015C1E0),
    {0x00,0x00,0x00,0x00,0x02,0x50,0x02,0x91},
    (void*)((u8*)lbl_8015C1EC),
    {0x00,0x00,0x00,0x00,0x02,0xB6,0x02,0xE8},
    (void*)((u8*)lbl_8015C20C),
    {0x00,0x00,0x00,0x00,0x02,0xFC,0x03,0x21},
    (void*)((u8*)lbl_8015C22C),
    {0x00,0x00,0x00,0x00,0x03,0x64,0x03,0x8A},
    (void*)((u8*)lbl_8015C23C),
    {0x00,0x00,0x00,0x00,0x03,0x8E,0x03,0xB3},
    (void*)((u8*)lbl_8015C250),
    {0x00,0x00,0x00,0x00,0x03,0xC0,0x03,0xE4},
    (void*)((u8*)lbl_8015C268),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    void* p5;
    u8 b6[4];
    void* p7;
    u8 b8[8];
    void* p9;
    u8 b10[8];
    void* p11;
    u8 b12[8];
    void* p13;
    void* p14;
    u8 b15[4];
    void* p16;
    u8 b17[8];
    void* p18;
    void* p19;
    u8 b20[4];
    void* p21;
    u8 b22[8];
    void* p23;
    u8 b24[8];
    void* p25;
    void* p26;
} lbl_80254444 = {
    {0x02,0x34,0x02,0x62},
    (void*)((u8*)lbl_8015C28C),
    {0x00,0x00,0x00,0x00,0x02,0x76,0x02,0xD0},
    (void*)((u8*)lbl_8015C298),
    (void*)((u8*)lbl_8015C2A4),
    {0x02,0xEC,0x03,0x24},
    (void*)((u8*)lbl_8015C2CC),
    {0x00,0x00,0x00,0x00,0x03,0x2D,0x03,0x57},
    (void*)((u8*)lbl_8015C2F4),
    {0x00,0x00,0x00,0x00,0x03,0x6A,0x03,0xAD},
    (void*)((u8*)lbl_8015C310),
    {0x00,0x00,0x00,0x00,0x04,0x13,0x04,0x6A},
    (void*)((u8*)lbl_8015C32C),
    (void*)((u8*)lbl_8015C344),
    {0x04,0x78,0x04,0xCD},
    (void*)((u8*)lbl_8015C35C),
    {0x00,0x00,0x00,0x00,0x05,0x15,0x05,0x61},
    (void*)((u8*)lbl_8015C378),
    (void*)((u8*)lbl_8015C388),
    {0x05,0x67,0x05,0x97},
    (void*)((u8*)lbl_8015C3B4),
    {0x00,0x00,0x00,0x00,0x05,0xA1,0x05,0xD3},
    (void*)((u8*)lbl_8015C3D0),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    u8 b7[8];
    void* p8;
    void* p9;
    u8 b10[4];
    void* p11;
    u8 b12[8];
    void* p13;
    void* p14;
    u8 b15[4];
    void* p16;
    void* p17;
    u8 b18[4];
    void* p19;
    u8 b20[8];
    void* p21;
    void* p22;
    u8 b23[4];
    void* p24;
    u8 b25[8];
    void* p26;
    void* p27;
    u8 b28[4];
    void* p29;
    u8 b30[8];
    void* p31;
    u8 b32[8];
    void* p33;
    u8 b34[8];
    void* p35;
    void* p36;
    u8 b37[4];
    void* p38;
    void* p39;
} lbl_802544C8 = {
    {0x01,0x9B,0x01,0xE0},
    (void*)((u8*)lbl_8015C3F4),
    {0x00,0x00,0x00,0x00,0x01,0xEC,0x02,0x15},
    (void*)((u8*)lbl_8015C32C),
    {0x00,0x00,0x00,0x00,0x02,0x1F,0x02,0x59},
    (void*)((u8*)lbl_8015C414),
    {0x00,0x00,0x00,0x00,0x02,0xC6,0x02,0xFA},
    (void*)((u8*)lbl_8015C434),
    (void*)((u8*)lbl_8015C448),
    {0x03,0x3C,0x03,0x7B},
    (void*)((u8*)lbl_8015C464),
    {0x00,0x00,0x00,0x00,0x03,0x7F,0x03,0xB1},
    (void*)((u8*)lbl_8015C48C),
    (void*)((u8*)lbl_8015C4A4),
    {0x03,0xBC,0x04,0x25},
    (void*)((u8*)lbl_8015C4C8),
    (void*)((u8*)lbl_8015C4E8),
    {0x04,0x2A,0x04,0x54},
    (void*)((u8*)lbl_8015C500),
    {0x00,0x00,0x00,0x00,0x04,0x6A,0x04,0xB0},
    (void*)((u8*)lbl_8015C518),
    (void*)((u8*)lbl_8015C53C),
    {0x04,0xB9,0x05,0x0A},
    (void*)((u8*)lbl_8015C558),
    {0x00,0x00,0x00,0x00,0x05,0x23,0x05,0x75},
    (void*)((u8*)lbl_8015C570),
    (void*)((u8*)lbl_8015C590),
    {0x05,0x79,0x05,0xA5},
    (void*)((u8*)lbl_8015C5A0),
    {0x00,0x00,0x00,0x00,0x05,0xC4,0x06,0x12},
    (void*)((u8*)lbl_8015C5C4),
    {0x00,0x00,0x00,0x00,0x06,0xBB,0x06,0xF0},
    (void*)((u8*)lbl_8029F56C),
    {0x00,0x00,0x00,0x00,0x07,0x0E,0x07,0x53},
    (void*)((u8*)lbl_8015C5E4),
    (void*)((u8*)lbl_8015C5F8),
    {0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    void* p5;
    u8 b6[4];
    void* p7;
    void* p8;
    u8 b9[4];
    void* p10;
    u8 b11[8];
    void* p12;
    void* p13;
    u8 b14[4];
    void* p15;
    void* p16;
    u8 b17[4];
    void* p18;
    u8 b19[8];
    void* p20;
    void* p21;
    u8 b22[4];
    void* p23;
    void* p24;
    u8 b25[4];
    void* p26;
    u8 b27[8];
    void* p28;
    u8 b29[8];
    void* p30;
    void* p31;
} lbl_80254588 = {
    {0x01,0x56,0x01,0x75},
    (void*)((u8*)lbl_8015C614),
    {0x00,0x00,0x00,0x00,0x01,0x7D,0x01,0xC4},
    (void*)((u8*)lbl_8015C620),
    (void*)((u8*)lbl_8029F574),
    {0x01,0xD4,0x02,0x2D},
    (void*)((u8*)lbl_8015C644),
    (void*)((u8*)lbl_8015C66C),
    {0x02,0x32,0x02,0x66},
    (void*)((u8*)lbl_8015C68C),
    {0x00,0x00,0x00,0x00,0x02,0x6A,0x02,0xB3},
    (void*)((u8*)lbl_8015C6B0),
    (void*)((u8*)lbl_8015C6CC),
    {0x02,0xC4,0x03,0x2C},
    (void*)((u8*)lbl_8015C6EC),
    (void*)((u8*)lbl_8015C700),
    {0x03,0x30,0x03,0x5D},
    (void*)((u8*)lbl_8015C71C),
    {0x00,0x00,0x00,0x00,0x03,0x60,0x03,0xB3},
    (void*)((u8*)lbl_8015C740),
    (void*)((u8*)lbl_8015C750),
    {0x04,0x19,0x04,0x50},
    (void*)((u8*)lbl_8029F57C),
    (void*)((u8*)lbl_8015C770),
    {0x04,0xEB,0x05,0x12},
    (void*)((u8*)lbl_8015C794),
    {0x00,0x00,0x00,0x00,0x05,0x1E,0x05,0x41},
    (void*)((u8*)lbl_8015C7B4),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    void* p7;
    u8 b8[4];
    void* p9;
    void* p10;
} lbl_80254618 = {
    {0x02,0x52,0x02,0x8B},
    (void*)((u8*)lbl_8015C7C8),
    {0x00,0x00,0x00,0x00,0x03,0x6F,0x03,0xAC},
    (void*)((u8*)lbl_8015C7E0),
    {0x00,0x00,0x00,0x00,0x05,0x43,0x05,0x8A},
    (void*)((u8*)lbl_8015C7FC),
    (void*)((u8*)lbl_8015C818),
    {0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    void* p3;
    u8 b4[4];
    void* p5;
    void* p6;
    u8 b7[4];
    void* p8;
    u8 b9[8];
    void* p10;
    void* p11;
    u8 b12[4];
    void* p13;
    void* p14;
} lbl_80254648 = {
    {0x01,0xE0,0x02,0x1C},
    (void*)((u8*)lbl_8015C82C),
    (void*)((u8*)lbl_8015C850),
    {0x02,0x1C,0x02,0x89},
    (void*)((u8*)lbl_8015C85C),
    (void*)((u8*)lbl_8015C87C),
    {0x02,0xD0,0x02,0xF8},
    (void*)((u8*)lbl_8015C8A4),
    {0x00,0x00,0x00,0x00,0x04,0xFC,0x05,0x3C},
    (void*)((u8*)lbl_8015C8B0),
    (void*)((u8*)lbl_8015C8CC),
    {0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    void* p3;
    u8 b4[4];
    void* p5;
    u8 b6[8];
    void* p7;
    void* p8;
    u8 b9[4];
    void* p10;
    void* p11;
    u8 b12[4];
    void* p13;
    u8 b14[8];
    void* p15;
    u8 b16[8];
    void* p17;
    void* p18;
    u8 b19[4];
    void* p20;
    u8 b21[8];
    void* p22;
    void* p23;
    u8 b24[4];
    void* p25;
    u8 b26[8];
    void* p27;
    u8 b28[8];
    void* p29;
    u8 b30[8];
    void* p31;
    u8 b32[8];
    void* p33;
    void* p34;
    u8 b35[4];
    void* p36;
    void* p37;
    u8 b38[4];
    void* p39;
    u8 b40[8];
    void* p41;
    u8 b42[8];
    void* p43;
    void* p44;
    u8 b45[4];
    void* p46;
    u8 b47[8];
    void* p48;
    u8 b49[8];
    void* p50;
    void* p51;
    u8 b52[4];
    void* p53;
    void* p54;
    u8 b55[4];
    void* p56;
    u8 b57[8];
    void* p58;
    void* p59;
    u8 b60[4];
    void* p61;
    void* p62;
    u8 b63[4];
    void* p64;
    u8 b65[8];
    void* p66;
    u8 b67[8];
    void* p68;
    u8 b69[8];
    void* p70;
    void* p71;
} lbl_80254684 = {
    {0x00,0x46,0x00,0x98},
    (void*)((u8*)lbl_8015C8DC),
    (void*)((u8*)lbl_8015C8F4),
    {0x00,0xAF,0x00,0xF3},
    (void*)((u8*)lbl_8015C910),
    {0x00,0x00,0x00,0x00,0x01,0x02,0x01,0x79},
    (void*)((u8*)lbl_8015C938),
    (void*)((u8*)lbl_8015C954),
    {0x01,0x9A,0x02,0x08},
    (void*)((u8*)lbl_8015C978),
    (void*)((u8*)lbl_8015C98C),
    {0x02,0x2D,0x02,0x5C},
    (void*)((u8*)lbl_8015C9A4),
    {0x00,0x00,0x00,0x00,0x02,0x5F,0x02,0x91},
    (void*)((u8*)lbl_8015C9BC),
    {0x00,0x00,0x00,0x00,0x02,0xA7,0x02,0xE3},
    (void*)((u8*)lbl_8015C9CC),
    (void*)((u8*)lbl_8015C9EC),
    {0x02,0xEC,0x03,0x1C},
    (void*)((u8*)lbl_8015CA00),
    {0x00,0x00,0x00,0x00,0x03,0x34,0x03,0xA1},
    (void*)((u8*)lbl_8015CA18),
    (void*)((u8*)lbl_8015CA40),
    {0x03,0xA8,0x03,0xCE},
    (void*)((u8*)lbl_8015CA6C),
    {0x00,0x00,0x00,0x00,0x03,0xEA,0x04,0x21},
    (void*)((u8*)lbl_8029F584),
    {0x00,0x00,0x00,0x00,0x04,0x2D,0x04,0x4F},
    (void*)((u8*)lbl_8015CA90),
    {0x00,0x00,0x00,0x00,0x04,0x74,0x04,0xA5},
    (void*)((u8*)lbl_8015CAA0),
    {0x00,0x00,0x00,0x00,0x05,0xE8,0x06,0x39},
    (void*)((u8*)lbl_8015CAB4),
    (void*)((u8*)lbl_8015CAD8),
    {0x06,0x45,0x06,0x85},
    (void*)((u8*)lbl_8015CAF8),
    (void*)((u8*)lbl_8029F58C),
    {0x06,0x8B,0x06,0xB5},
    (void*)((u8*)lbl_8015CB1C),
    {0x00,0x00,0x00,0x00,0x07,0x11,0x07,0x35},
    (void*)((u8*)lbl_8015CB40),
    {0x00,0x00,0x00,0x00,0x07,0x41,0x07,0x92},
    (void*)((u8*)lbl_8015CB50),
    (void*)((u8*)lbl_8015CB7C),
    {0x08,0x43,0x08,0x76},
    (void*)((u8*)lbl_8015CB90),
    {0x00,0x00,0x00,0x00,0x08,0x8B,0x08,0xBA},
    (void*)((u8*)lbl_8029F594),
    {0x00,0x00,0x00,0x00,0x08,0xCE,0x09,0x15},
    (void*)((u8*)lbl_8015CBB0),
    (void*)((u8*)lbl_8015CBD4),
    {0x09,0x1D,0x09,0xB3},
    (void*)((u8*)lbl_8015CC00),
    (void*)((u8*)lbl_8015CC1C),
    {0x09,0xB4,0x09,0xE6},
    (void*)((u8*)lbl_8015CC38),
    {0x00,0x00,0x00,0x00,0x09,0xF6,0x0A,0x51},
    (void*)((u8*)lbl_8015CC58),
    (void*)((u8*)lbl_8015CC84),
    {0x0A,0x5D,0x0A,0xC0},
    (void*)((u8*)lbl_8015CCA8),
    (void*)((u8*)lbl_8015CCC0),
    {0x0A,0xC8,0x0A,0xE8},
    (void*)((u8*)lbl_8015CCD8),
    {0x00,0x00,0x00,0x00,0x0B,0x14,0x0B,0x3A},
    (void*)((u8*)lbl_8015CCE4),
    {0x00,0x00,0x00,0x00,0x0B,0x92,0x0B,0xB5},
    (void*)((u8*)lbl_8015CCF4),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    u8 b7[8];
    void* p8;
    u8 b9[8];
    void* p10;
    u8 b11[8];
    void* p12;
    void* p13;
    u8 b14[4];
    void* p15;
    u8 b16[8];
    void* p17;
    void* p18;
    u8 b19[4];
    void* p20;
    u8 b21[8];
    void* p22;
    void* p23;
    u8 b24[4];
    void* p25;
    void* p26;
    u8 b27[4];
    void* p28;
    void* p29;
    u8 b30[4];
    void* p31;
    void* p32;
    u8 b33[4];
    void* p34;
    void* p35;
    u8 b36[4];
    void* p37;
    void* p38;
    u8 b39[4];
    void* p40;
    void* p41;
    u8 b42[4];
    void* p43;
    u8 b44[8];
    void* p45;
    void* p46;
    u8 b47[4];
    void* p48;
    u8 b49[8];
    void* p50;
    void* p51;
    u8 b52[4];
    void* p53;
    u8 b54[8];
    void* p55;
    void* p56;
    u8 b57[4];
    void* p58;
    u8 b59[8];
    void* p60;
    u8 b61[8];
    void* p62;
    void* p63;
    u8 b64[4];
    void* p65;
    u8 b66[8];
    void* p67;
    void* p68;
    u8 b69[4];
    void* p70;
    void* p71;
    u8 b72[4];
    void* p73;
    u8 b74[8];
    void* p75;
    u8 b76[8];
    void* p77;
    u8 b78[8];
    void* p79;
    u8 b80[8];
    void* p81;
    void* p82;
} lbl_802547E0 = {
    {0x00,0xC6,0x01,0x21},
    (void*)((u8*)lbl_8015CD14),
    {0x00,0x00,0x00,0x00,0x01,0x2F,0x01,0x62},
    (void*)((u8*)lbl_8015CD34),
    {0x00,0x00,0x00,0x00,0x01,0x84,0x01,0xD7},
    (void*)((u8*)lbl_8015CD50),
    {0x00,0x00,0x00,0x00,0x01,0xFB,0x02,0x28},
    (void*)((u8*)lbl_8015CD70),
    {0x00,0x00,0x00,0x00,0x02,0x31,0x02,0x57},
    (void*)((u8*)lbl_8015CD8C),
    {0x00,0x00,0x00,0x00,0x02,0x73,0x02,0xE4},
    (void*)((u8*)lbl_8015CDA0),
    (void*)((u8*)lbl_8015CDBC),
    {0x02,0xEC,0x03,0x15},
    (void*)((u8*)lbl_8015CDDC),
    {0x00,0x00,0x00,0x00,0x03,0x25,0x03,0x75},
    (void*)((u8*)lbl_8015CDEC),
    (void*)((u8*)lbl_8015CE14),
    {0x03,0xA3,0x03,0xCD},
    (void*)((u8*)lbl_8015B0CC),
    {0x00,0x00,0x00,0x00,0x03,0xDB,0x04,0x45},
    (void*)((u8*)lbl_8015CE28),
    (void*)((u8*)lbl_8015CE38),
    {0x04,0x77,0x04,0xBC},
    (void*)((u8*)lbl_8015CE64),
    (void*)((u8*)lbl_8015CE88),
    {0x04,0xC9,0x05,0x40},
    (void*)((u8*)lbl_8015CE94),
    (void*)((u8*)lbl_8015CEB8),
    {0x05,0x46,0x05,0xBB},
    (void*)((u8*)lbl_8015CEE8),
    (void*)((u8*)lbl_8015CF0C),
    {0x05,0xBF,0x06,0x29},
    (void*)((u8*)lbl_8015CF20),
    (void*)((u8*)lbl_8015CF40),
    {0x06,0x2E,0x06,0xA4},
    (void*)((u8*)lbl_8015CF54),
    (void*)((u8*)lbl_8015CF7C),
    {0x06,0xAA,0x07,0x27},
    (void*)((u8*)lbl_8015CFA4),
    (void*)((u8*)lbl_8015CFC8),
    {0x07,0x33,0x07,0x58},
    (void*)((u8*)lbl_8015CFDC),
    {0x00,0x00,0x00,0x00,0x07,0x5D,0x07,0xCF},
    (void*)((u8*)lbl_8015CFF0),
    (void*)((u8*)lbl_8015D010),
    {0x08,0x56,0x08,0x76},
    (void*)((u8*)lbl_8029F554),
    {0x00,0x00,0x00,0x00,0x08,0x7D,0x08,0xBC},
    (void*)((u8*)lbl_8015D038),
    (void*)((u8*)lbl_8015D050),
    {0x08,0xD9,0x08,0xFC},
    (void*)((u8*)lbl_8015B080),
    {0x00,0x00,0x00,0x00,0x08,0xFF,0x09,0x94},
    (void*)((u8*)lbl_8015D06C),
    (void*)((u8*)lbl_8015D094),
    {0x09,0x97,0x0A,0x02},
    (void*)((u8*)lbl_8015D0C0),
    {0x00,0x00,0x00,0x00,0x0A,0x25,0x0A,0x5A},
    (void*)((u8*)lbl_8015D0DC),
    {0x00,0x00,0x00,0x00,0x0A,0x5F,0x0A,0xE2},
    (void*)((u8*)lbl_8015D0F8),
    (void*)((u8*)lbl_8015D10C),
    {0x0A,0xEE,0x0B,0x18},
    (void*)((u8*)lbl_8015D134),
    {0x00,0x00,0x00,0x00,0x0B,0x1C,0x0B,0x66},
    (void*)((u8*)lbl_8015D148),
    (void*)((u8*)lbl_8015D160),
    {0x0B,0x6F,0x0B,0xE0},
    (void*)((u8*)lbl_8015D180),
    (void*)((u8*)lbl_8015D19C),
    {0x0B,0xE5,0x0C,0x06},
    (void*)((u8*)lbl_8015D1B4),
    {0x00,0x00,0x00,0x00,0x0C,0x15,0x0C,0x36},
    (void*)((u8*)lbl_8015D1C0),
    {0x00,0x00,0x00,0x00,0x0C,0x3C,0x0C,0x7C},
    (void*)((u8*)lbl_8015D1D0),
    {0x00,0x00,0x00,0x00,0x0C,0x85,0x0C,0xB9},
    (void*)((u8*)lbl_8015D1E0),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    u8 b7[8];
    void* p8;
    void* p9;
    u8 b10[4];
    void* p11;
    u8 b12[8];
    void* p13;
    void* p14;
    u8 b15[4];
    void* p16;
    void* p17;
    u8 b18[4];
    void* p19;
    u8 b20[8];
    void* p21;
    void* p22;
    u8 b23[4];
    void* p24;
    void* p25;
    u8 b26[4];
    void* p27;
    void* p28;
    u8 b29[4];
    void* p30;
    u8 b31[8];
    void* p32;
    void* p33;
    u8 b34[4];
    void* p35;
    void* p36;
    u8 b37[4];
    void* p38;
    void* p39;
    u8 b40[4];
    void* p41;
    void* p42;
    u8 b43[4];
    void* p44;
    void* p45;
    u8 b46[4];
    void* p47;
    u8 b48[8];
    void* p49;
    void* p50;
    u8 b51[4];
    void* p52;
    void* p53;
    u8 b54[4];
    void* p55;
    void* p56;
    u8 b57[4];
    void* p58;
    void* p59;
    u8 b60[4];
    void* p61;
    u8 b62[8];
    void* p63;
    u8 b64[8];
    void* p65;
    void* p66;
    u8 b67[4];
    void* p68;
    u8 b69[8];
    void* p70;
    void* p71;
    u8 b72[4];
    void* p73;
    void* p74;
    u8 b75[4];
    void* p76;
    void* p77;
    u8 b78[4];
    void* p79;
    void* p80;
    u8 b81[4];
    void* p82;
    u8 b83[8];
    void* p84;
    u8 b85[8];
    void* p86;
    void* p87;
    u8 b88[4];
    void* p89;
    u8 b90[8];
    void* p91;
    u8 b92[8];
    void* p93;
    void* p94;
    u8 b95[4];
    void* p96;
    void* p97;
    u8 b98[4];
    void* p99;
    void* p100;
    u8 b101[4];
    void* p102;
    u8 b103[8];
    void* p104;
    void* p105;
    u8 b106[4];
    void* p107;
    u8 b108[8];
    void* p109;
    u8 b110[8];
    void* p111;
    u8 b112[8];
    void* p113;
    u8 b114[8];
    void* p115;
    void* p116;
    u8 b117[4];
    void* p118;
    u8 b119[8];
    void* p120;
    u8 b121[8];
    void* p122;
    void* p123;
} lbl_8025496C = {
    {0x01,0x42,0x01,0x77},
    (void*)((u8*)lbl_8015D200),
    {0x00,0x00,0x00,0x00,0x01,0x86,0x01,0xB0},
    (void*)((u8*)lbl_8015D210),
    {0x00,0x00,0x00,0x00,0x01,0xC7,0x01,0xF4},
    (void*)((u8*)lbl_8015D230),
    {0x00,0x00,0x00,0x00,0x01,0xFA,0x02,0x58},
    (void*)((u8*)lbl_8015D254),
    (void*)((u8*)lbl_8015D270),
    {0x02,0x6F,0x02,0xAD},
    (void*)((u8*)lbl_8015D290),
    {0x00,0x00,0x00,0x00,0x02,0xBE,0x03,0x39},
    (void*)((u8*)lbl_8015D2A4),
    (void*)((u8*)lbl_8015B040),
    {0x03,0x3D,0x03,0x6A},
    (void*)((u8*)lbl_8015D2C8),
    (void*)((u8*)lbl_8015D2E4),
    {0x03,0x70,0x03,0x98},
    (void*)((u8*)lbl_8015B080),
    {0x00,0x00,0x00,0x00,0x03,0xA5,0x03,0xCD},
    (void*)((u8*)lbl_8015D2F8),
    (void*)((u8*)lbl_801588D4),
    {0x03,0xE0,0x04,0x37},
    (void*)((u8*)lbl_8015D31C),
    (void*)((u8*)lbl_8015D334),
    {0x04,0x3A,0x04,0x60},
    (void*)((u8*)lbl_8015D348),
    (void*)((u8*)lbl_8015D360),
    {0x04,0x74,0x04,0x9C},
    (void*)((u8*)lbl_8015D370),
    {0x00,0x00,0x00,0x00,0x04,0xD2,0x05,0x18},
    (void*)((u8*)lbl_8015D38C),
    (void*)((u8*)lbl_8015D3A8),
    {0x05,0x55,0x05,0xC3},
    (void*)((u8*)lbl_8015D3BC),
    (void*)((u8*)lbl_8015D3E4),
    {0x05,0xC9,0x06,0x20},
    (void*)((u8*)lbl_8015D404),
    (void*)((u8*)lbl_8015D414),
    {0x06,0x23,0x06,0x74},
    (void*)((u8*)lbl_8015D43C),
    (void*)((u8*)lbl_8015D45C),
    {0x06,0x80,0x06,0xE3},
    (void*)((u8*)lbl_8015D47C),
    (void*)((u8*)lbl_8015D498),
    {0x08,0xC1,0x08,0xE9},
    (void*)((u8*)lbl_8015D4B4),
    {0x00,0x00,0x00,0x00,0x08,0xEE,0x09,0x7A},
    (void*)((u8*)lbl_8015D4CC),
    (void*)((u8*)lbl_8015D4F0),
    {0x09,0x7E,0x09,0xF6},
    (void*)((u8*)lbl_8015D50C),
    (void*)((u8*)lbl_8015D530),
    {0x0A,0x46,0x0A,0xD3},
    (void*)((u8*)lbl_8015D550),
    (void*)((u8*)lbl_8015D574),
    {0x0A,0xEB,0x0B,0x5E},
    (void*)((u8*)lbl_8015D590),
    (void*)((u8*)lbl_8015D5B8),
    {0x0B,0x75,0x0B,0x98},
    (void*)((u8*)lbl_8015D5E0),
    {0x00,0x00,0x00,0x00,0x0B,0xBF,0x0B,0xE1},
    (void*)((u8*)lbl_8015D5EC),
    {0x00,0x00,0x00,0x00,0x0B,0xE6,0x0C,0x5E},
    (void*)((u8*)lbl_8015D604),
    (void*)((u8*)lbl_8015D624),
    {0x0C,0x5E,0x0C,0xA6},
    (void*)((u8*)lbl_8015D64C),
    {0x00,0x00,0x00,0x00,0x0C,0xB3,0x0D,0x15},
    (void*)((u8*)lbl_8015D668),
    (void*)((u8*)lbl_8015D674),
    {0x0D,0x30,0x0D,0x93},
    (void*)((u8*)lbl_8015D69C),
    (void*)((u8*)lbl_8015D6B8),
    {0x0D,0xA0,0x0D,0xE2},
    (void*)((u8*)lbl_8015D6D8),
    (void*)((u8*)lbl_8015D6E8),
    {0x0D,0xE7,0x0E,0x30},
    (void*)((u8*)lbl_8015D70C),
    (void*)((u8*)lbl_8015D72C),
    {0x0E,0x3A,0x0E,0x55},
    (void*)((u8*)lbl_8015D750),
    {0x00,0x00,0x00,0x00,0x0E,0x55,0x0E,0x6E},
    (void*)((u8*)lbl_8015B0CC),
    {0x00,0x00,0x00,0x00,0x0E,0x71,0x0E,0xC0},
    (void*)((u8*)lbl_8015D764),
    (void*)((u8*)lbl_8015D780),
    {0x0E,0xD5,0x0F,0x1D},
    (void*)((u8*)lbl_8015D798),
    {0x00,0x00,0x00,0x00,0x0F,0x31,0x0F,0x90},
    (void*)((u8*)lbl_8015D7BC),
    {0x00,0x00,0x00,0x00,0x0F,0x93,0x0F,0xF4},
    (void*)((u8*)lbl_8015D7D8),
    (void*)((u8*)lbl_8015D7FC),
    {0x0F,0xFD,0x10,0x6C},
    (void*)((u8*)lbl_8015D820),
    (void*)((u8*)lbl_8015D84C),
    {0x10,0x6F,0x10,0xFE},
    (void*)((u8*)lbl_8015D874),
    (void*)((u8*)lbl_8015D898),
    {0x11,0x03,0x11,0x31},
    (void*)((u8*)lbl_8015D8C0),
    {0x00,0x00,0x00,0x00,0x11,0x37,0x11,0x72},
    (void*)((u8*)lbl_8015D8DC),
    (void*)((u8*)lbl_8015D8F4),
    {0x11,0x78,0x11,0x90},
    (void*)((u8*)lbl_8029F59C),
    {0x00,0x00,0x00,0x00,0x11,0x94,0x11,0xC4},
    (void*)((u8*)lbl_8015D910),
    {0x00,0x00,0x00,0x00,0x11,0xDC,0x12,0x02},
    (void*)((u8*)lbl_8015D934),
    {0x00,0x00,0x00,0x00,0x12,0x43,0x12,0x81},
    (void*)((u8*)lbl_8015D948),
    {0x00,0x00,0x00,0x00,0x13,0x30,0x13,0x76},
    (void*)((u8*)lbl_8015D95C),
    (void*)((u8*)lbl_8015D96C),
    {0x13,0x7A,0x13,0xD3},
    (void*)((u8*)lbl_8015D990),
    {0x00,0x00,0x00,0x00,0x13,0xE1,0x14,0x00},
    (void*)((u8*)lbl_8015D9B4),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    u8 b7[8];
    void* p8;
    void* p9;
    u8 b10[4];
    void* p11;
    u8 b12[8];
    void* p13;
    void* p14;
    u8 b15[4];
    void* p16;
    u8 b17[8];
    void* p18;
    void* p19;
    u8 b20[4];
    void* p21;
    u8 b22[8];
    void* p23;
    u8 b24[8];
    void* p25;
    u8 b26[8];
    void* p27;
    void* p28;
    u8 b29[4];
    void* p30;
    void* p31;
    u8 b32[4];
    void* p33;
    void* p34;
    u8 b35[4];
    void* p36;
    u8 b37[8];
    void* p38;
    void* p39;
    u8 b40[4];
    void* p41;
    u8 b42[8];
    void* p43;
    u8 b44[8];
    void* p45;
    void* p46;
    u8 b47[4];
    void* p48;
    void* p49;
    u8 b50[4];
    void* p51;
    u8 b52[8];
    void* p53;
    u8 b54[8];
    void* p55;
    u8 b56[8];
    void* p57;
    void* p58;
    u8 b59[4];
    void* p60;
    void* p61;
    u8 b62[4];
    void* p63;
    void* p64;
    u8 b65[4];
    void* p66;
    u8 b67[8];
    void* p68;
    void* p69;
} lbl_80254BAC = {
    {0x00,0x21,0x00,0x46},
    (void*)((u8*)lbl_8015D9C0),
    {0x00,0x00,0x00,0x00,0x00,0x56,0x00,0x7A},
    (void*)((u8*)lbl_8015D9D8),
    {0x00,0x00,0x00,0x00,0x00,0xA8,0x00,0xEA},
    (void*)((u8*)lbl_8015D9E8),
    {0x00,0x00,0x00,0x00,0x00,0xF9,0x01,0x65},
    (void*)((u8*)lbl_8015D9F8),
    (void*)((u8*)lbl_8015DA20),
    {0x01,0x6F,0x01,0x9C},
    (void*)((u8*)lbl_8015DA44),
    {0x00,0x00,0x00,0x00,0x01,0xA9,0x01,0xFB},
    (void*)((u8*)lbl_8029F57C),
    (void*)((u8*)lbl_8015DA68),
    {0x02,0x0D,0x02,0x58},
    (void*)((u8*)lbl_8015DA90),
    {0x00,0x00,0x00,0x00,0x02,0x65,0x02,0xA9},
    (void*)((u8*)lbl_8015DAB0),
    (void*)((u8*)lbl_8015DAD4),
    {0x02,0xAF,0x02,0xF4},
    (void*)((u8*)lbl_8015DAE8),
    {0x00,0x00,0x00,0x00,0x03,0x12,0x03,0x3C},
    (void*)((u8*)lbl_8015DAFC),
    {0x00,0x00,0x00,0x00,0x03,0x8D,0x03,0xB2},
    (void*)((u8*)lbl_8015DB18),
    {0x00,0x00,0x00,0x00,0x03,0xB9,0x04,0x13},
    (void*)((u8*)lbl_8015DB28),
    (void*)((u8*)lbl_8015DB48),
    {0x04,0x1C,0x04,0x81},
    (void*)((u8*)lbl_8015DB60),
    (void*)((u8*)lbl_8015DB78),
    {0x04,0xE6,0x05,0x1E},
    (void*)((u8*)lbl_8015DB98),
    (void*)((u8*)lbl_8015DBA8),
    {0x05,0x23,0x05,0x3F},
    (void*)((u8*)lbl_8029F57C),
    {0x00,0x00,0x00,0x00,0x05,0x49,0x05,0xB2},
    (void*)((u8*)lbl_8015DBC8),
    (void*)((u8*)lbl_8015DBE0),
    {0x05,0xCB,0x05,0xE7},
    (void*)((u8*)lbl_8015D668),
    {0x00,0x00,0x00,0x00,0x05,0xEF,0x06,0x15},
    (void*)((u8*)lbl_8015DBFC),
    {0x00,0x00,0x00,0x00,0x06,0x38,0x06,0x94},
    (void*)((u8*)lbl_8015DC14),
    (void*)((u8*)lbl_8015DC20),
    {0x06,0xBC,0x07,0x1F},
    (void*)((u8*)lbl_8015DC40),
    (void*)((u8*)lbl_8015DC58),
    {0x07,0x3C,0x07,0x61},
    (void*)((u8*)lbl_8015DC78),
    {0x00,0x00,0x00,0x00,0x07,0x64,0x07,0x7C},
    (void*)((u8*)lbl_8015B4EC),
    {0x00,0x00,0x00,0x00,0x08,0xF0,0x09,0x2E},
    (void*)((u8*)lbl_8015DC94),
    {0x00,0x00,0x00,0x00,0x09,0x3E,0x09,0x7F},
    (void*)((u8*)lbl_8015DCB0),
    (void*)((u8*)lbl_8015DCD4),
    {0x09,0x8E,0x0A,0x06},
    (void*)((u8*)lbl_8015DCFC),
    (void*)((u8*)lbl_8015DD20),
    {0x0A,0x30,0x0A,0xC2},
    (void*)((u8*)lbl_8015DD38),
    (void*)((u8*)lbl_8015DD50),
    {0x0A,0xD7,0x0A,0xF8},
    (void*)((u8*)lbl_8015DD70),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    u8 b7[8];
    void* p8;
    u8 b9[8];
    void* p10;
    void* p11;
    u8 b12[4];
    void* p13;
    void* p14;
    u8 b15[4];
    void* p16;
    u8 b17[8];
    void* p18;
    void* p19;
} lbl_80254CFC = {
    {0x00,0x46,0x00,0x86},
    (void*)((u8*)lbl_8015DD8C),
    {0x00,0x00,0x00,0x00,0x00,0x99,0x00,0xBA},
    (void*)((u8*)lbl_8015DDA8),
    {0x00,0x00,0x00,0x00,0x01,0x12,0x01,0x57},
    (void*)((u8*)lbl_8015DDB4),
    {0x00,0x00,0x00,0x00,0x01,0x71,0x01,0xC0},
    (void*)((u8*)lbl_8015DDD8),
    {0x00,0x00,0x00,0x00,0x02,0x40,0x02,0x81},
    (void*)((u8*)lbl_8015DDFC),
    (void*)((u8*)lbl_8015DE14),
    {0x02,0x84,0x02,0xE8},
    (void*)((u8*)lbl_8015DE28),
    (void*)((u8*)lbl_8015DE48),
    {0x03,0x1B,0x03,0x48},
    (void*)((u8*)lbl_8015DE5C),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    void* p7;
    u8 b8[4];
    void* p9;
    void* p10;
    u8 b11[4];
    void* p12;
    u8 b13[8];
    void* p14;
    void* p15;
    u8 b16[4];
    void* p17;
    void* p18;
    u8 b19[4];
    void* p20;
    void* p21;
    u8 b22[4];
    void* p23;
    u8 b24[8];
    void* p25;
    u8 b26[8];
    void* p27;
    u8 b28[8];
    void* p29;
    u8 b30[8];
    void* p31;
    u8 b32[8];
    void* p33;
    void* p34;
    u8 b35[4];
    void* p36;
    u8 b37[8];
    void* p38;
    void* p39;
    u8 b40[4];
    void* p41;
    void* p42;
    u8 b43[4];
    void* p44;
    u8 b45[8];
    void* p46;
    u8 b47[8];
    void* p48;
    void* p49;
    u8 b50[4];
    void* p51;
    u8 b52[8];
    void* p53;
    u8 b54[8];
    void* p55;
    void* p56;
    u8 b57[4];
    void* p58;
    void* p59;
    u8 b60[4];
    void* p61;
    u8 b62[8];
    void* p63;
    u8 b64[8];
    void* p65;
    void* p66;
    u8 b67[4];
    void* p68;
    void* p69;
    u8 b70[4];
    void* p71;
    void* p72;
    u8 b73[4];
    void* p74;
    u8 b75[8];
    void* p76;
    void* p77;
    u8 b78[4];
    void* p79;
    u8 b80[8];
    void* p81;
    void* p82;
    u8 b83[4];
    void* p84;
    u8 b85[8];
    void* p86;
    void* p87;
    u8 b88[4];
    void* p89;
    u8 b90[8];
    void* p91;
    void* p92;
    u8 b93[4];
    void* p94;
    void* p95;
    u8 b96[4];
    void* p97;
    u8 b98[8];
    void* p99;
    u8 b100[8];
    void* p101;
    void* p102;
    u8 b103[4];
    void* p104;
    u8 b105[8];
    void* p106;
    u8 b107[8];
    void* p108;
    u8 b109[8];
    void* p110;
    u8 b111[8];
    void* p112;
    void* p113;
    u8 b114[4];
    void* p115;
    void* p116;
} lbl_80254D5C = {
    {0x01,0x39,0x01,0x74},
    (void*)((u8*)lbl_8015DE80),
    {0x00,0x00,0x00,0x00,0x01,0x7F,0x01,0xB3},
    (void*)((u8*)lbl_8015DE94),
    {0x00,0x00,0x00,0x00,0x01,0xBD,0x01,0xEF},
    (void*)((u8*)lbl_8015DEAC),
    (void*)((u8*)lbl_8029F5A4),
    {0x01,0xF5,0x02,0x58},
    (void*)((u8*)lbl_8015DEC8),
    (void*)((u8*)lbl_8015DEEC),
    {0x02,0x6D,0x02,0xAA},
    (void*)((u8*)lbl_8015DF0C),
    {0x00,0x00,0x00,0x00,0x02,0xB9,0x03,0x13},
    (void*)((u8*)lbl_8015DF2C),
    (void*)((u8*)lbl_8015DF3C),
    {0x03,0x16,0x03,0x4D},
    (void*)((u8*)lbl_8015DF50),
    (void*)((u8*)lbl_8015DF64),
    {0x03,0x51,0x03,0x74},
    (void*)((u8*)lbl_8015DF7C),
    (void*)((u8*)lbl_8015DF9C),
    {0x03,0x76,0x03,0x90},
    (void*)((u8*)lbl_8015DFA8),
    {0x00,0x00,0x00,0x00,0x03,0xA3,0x03,0xCB},
    (void*)((u8*)lbl_8015DFB4),
    {0x00,0x00,0x00,0x00,0x03,0xE2,0x04,0x1F},
    (void*)((u8*)lbl_8015DFC8),
    {0x00,0x00,0x00,0x00,0x04,0x25,0x04,0x71},
    (void*)((u8*)lbl_8015DFE8),
    {0x00,0x00,0x00,0x00,0x04,0x7C,0x04,0x8F},
    (void*)((u8*)lbl_8029F5AC),
    {0x00,0x00,0x00,0x00,0x04,0x94,0x04,0xE5},
    (void*)((u8*)lbl_8015E000),
    (void*)((u8*)lbl_8015E014),
    {0x05,0x21,0x05,0x3A},
    (void*)((u8*)lbl_8029F5B4),
    {0x00,0x00,0x00,0x00,0x05,0x4B,0x05,0x98},
    (void*)((u8*)lbl_8015E028),
    (void*)((u8*)lbl_8015E044),
    {0x05,0xA9,0x06,0x15},
    (void*)((u8*)lbl_8015E064),
    (void*)((u8*)lbl_8015E07C),
    {0x06,0x39,0x06,0x4B},
    (void*)((u8*)lbl_8015E0A4),
    {0x00,0x00,0x00,0x00,0x06,0x4E,0x06,0x89},
    (void*)((u8*)lbl_8015E0B0),
    {0x00,0x00,0x00,0x00,0x07,0x3B,0x07,0x95},
    (void*)((u8*)lbl_8015E0D4),
    (void*)((u8*)lbl_8015E0F4),
    {0x07,0x9C,0x07,0xB3},
    (void*)((u8*)lbl_8015E104),
    {0x00,0x00,0x00,0x00,0x07,0xC5,0x08,0x03},
    (void*)((u8*)lbl_8015E110),
    {0x00,0x00,0x00,0x00,0x08,0x5E,0x08,0xBA},
    (void*)((u8*)lbl_8015E128),
    (void*)((u8*)lbl_8015E148),
    {0x08,0xC8,0x09,0x09},
    (void*)((u8*)lbl_8015E168),
    (void*)((u8*)lbl_8015E180),
    {0x09,0x11,0x09,0x5A},
    (void*)((u8*)lbl_8015E190),
    {0x00,0x00,0x00,0x00,0x09,0x6D,0x09,0xA2},
    (void*)((u8*)lbl_8015E1AC),
    {0x00,0x00,0x00,0x00,0x09,0xA5,0x09,0xD8},
    (void*)((u8*)lbl_8015E1C8),
    (void*)((u8*)lbl_8015E1E0),
    {0x09,0xDD,0x0A,0x28},
    (void*)((u8*)lbl_8015E1F8),
    (void*)((u8*)lbl_8015E210),
    {0x0A,0x3F,0x0A,0x91},
    (void*)((u8*)lbl_8015E21C),
    (void*)((u8*)lbl_8015E23C),
    {0x0A,0xB1,0x0B,0x1D},
    (void*)((u8*)lbl_8015E25C),
    {0x00,0x00,0x00,0x00,0x0B,0x1D,0x0B,0x3F},
    (void*)((u8*)lbl_8015E27C),
    (void*)((u8*)lbl_8015E298),
    {0x0B,0x47,0x0B,0x5C},
    (void*)((u8*)lbl_8029F5B8),
    {0x00,0x00,0x00,0x00,0x0B,0xEC,0x0C,0x40},
    (void*)((u8*)lbl_8015E2B4),
    (void*)((u8*)lbl_8015E2CC),
    {0x0C,0x4C,0x0C,0x85},
    (void*)((u8*)lbl_8015E2E4),
    {0x00,0x00,0x00,0x00,0x0C,0xB7,0x0D,0x02},
    (void*)((u8*)lbl_8015E2F8),
    (void*)((u8*)lbl_8015E308),
    {0x0D,0x14,0x0D,0x38},
    (void*)((u8*)lbl_8015E320),
    {0x00,0x00,0x00,0x00,0x0D,0x4E,0x0D,0x98},
    (void*)((u8*)lbl_8015E330),
    (void*)((u8*)lbl_8015E34C),
    {0x0D,0xA1,0x0D,0xFA},
    (void*)((u8*)lbl_8015E358),
    (void*)((u8*)lbl_8015E374),
    {0x0E,0x08,0x0E,0x4D},
    (void*)((u8*)lbl_8015E384),
    {0x00,0x00,0x00,0x00,0x0E,0x60,0x0E,0x81},
    (void*)((u8*)lbl_8015E3A0),
    {0x00,0x00,0x00,0x00,0x0E,0x86,0x0E,0xFB},
    (void*)((u8*)lbl_8015E3B0),
    (void*)((u8*)lbl_8015E3CC),
    {0x0E,0xFF,0x0F,0x23},
    (void*)((u8*)lbl_8015E3F0),
    {0x00,0x00,0x00,0x00,0x0F,0x3A,0x0F,0x50},
    (void*)((u8*)lbl_8029F5C0),
    {0x00,0x00,0x00,0x00,0x10,0xDB,0x11,0x29},
    (void*)((u8*)lbl_8015E404),
    {0x00,0x00,0x00,0x00,0x11,0xD4,0x11,0xEF},
    (void*)((u8*)lbl_8015E41C),
    {0x00,0x00,0x00,0x00,0x11,0xF7,0x12,0x32},
    (void*)((u8*)lbl_8015E428),
    (void*)((u8*)lbl_8015E440),
    {0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    void* p5;
    u8 b6[4];
    void* p7;
    void* p8;
    u8 b9[4];
    void* p10;
    u8 b11[8];
    void* p12;
    void* p13;
    u8 b14[4];
    void* p15;
    u8 b16[8];
    void* p17;
    u8 b18[8];
    void* p19;
    u8 b20[8];
    void* p21;
    u8 b22[8];
    void* p23;
    void* p24;
    u8 b25[4];
    void* p26;
    u8 b27[8];
    void* p28;
    u8 b29[8];
    void* p30;
    u8 b31[8];
    void* p32;
    u8 b33[8];
    void* p34;
    void* p35;
    u8 b36[4];
    void* p37;
    void* p38;
} lbl_80254F90 = {
    {0x00,0x2C,0x00,0x51},
    (void*)((u8*)lbl_8015E41C),
    {0x00,0x00,0x00,0x00,0x00,0x58,0x00,0x8D},
    (void*)((u8*)lbl_8015E45C),
    (void*)((u8*)lbl_8015E46C),
    {0x00,0x94,0x00,0xF0},
    (void*)((u8*)lbl_8015E47C),
    (void*)((u8*)lbl_8015E48C),
    {0x00,0xF9,0x01,0x3D},
    (void*)((u8*)lbl_8015E4A0),
    {0x00,0x00,0x00,0x00,0x01,0x50,0x01,0xA0},
    (void*)((u8*)lbl_8015E4BC),
    (void*)((u8*)lbl_8015E4D8),
    {0x01,0xA4,0x01,0xC5},
    (void*)((u8*)lbl_8015E4E4),
    {0x00,0x00,0x00,0x00,0x01,0xCB,0x01,0xFD},
    (void*)((u8*)lbl_8015E4F4),
    {0x00,0x00,0x00,0x00,0x02,0x07,0x02,0x28},
    (void*)((u8*)lbl_8015E510),
    {0x00,0x00,0x00,0x00,0x02,0x32,0x02,0x4A},
    (void*)((u8*)lbl_8015E528),
    {0x00,0x00,0x00,0x00,0x02,0x5C,0x02,0xA6},
    (void*)((u8*)lbl_8015E53C),
    (void*)((u8*)lbl_8015E550),
    {0x02,0xAA,0x02,0xCF},
    (void*)((u8*)lbl_8015E55C),
    {0x00,0x00,0x00,0x00,0x02,0xCF,0x02,0xEA},
    (void*)((u8*)lbl_8015E574),
    {0x00,0x00,0x00,0x00,0x02,0xEE,0x03,0x18},
    (void*)((u8*)lbl_8015E584),
    {0x00,0x00,0x00,0x00,0x03,0x28,0x03,0x46},
    (void*)((u8*)lbl_8015E59C),
    {0x00,0x00,0x00,0x00,0x03,0x51,0x03,0x85},
    (void*)((u8*)lbl_8015E5AC),
    (void*)((u8*)lbl_8015E5C4),
    {0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    void* p7;
    u8 b8[4];
    void* p9;
    void* p10;
    u8 b11[4];
    void* p12;
    void* p13;
    u8 b14[4];
    void* p15;
    u8 b16[8];
    void* p17;
    u8 b18[8];
    void* p19;
    u8 b20[8];
    void* p21;
    void* p22;
    u8 b23[4];
    void* p24;
    u8 b25[8];
    void* p26;
    u8 b27[8];
    void* p28;
    u8 b29[8];
    void* p30;
    u8 b31[8];
    void* p32;
    void* p33;
    u8 b34[4];
    void* p35;
    u8 b36[8];
    void* p37;
    void* p38;
    u8 b39[4];
    void* p40;
    void* p41;
    u8 b42[4];
    void* p43;
    void* p44;
    u8 b45[4];
    void* p46;
    u8 b47[8];
    void* p48;
    u8 b49[8];
    void* p50;
    u8 b51[8];
    void* p52;
    u8 b53[8];
    void* p54;
    void* p55;
    u8 b56[4];
    void* p57;
    void* p58;
    u8 b59[4];
    void* p60;
    u8 b61[8];
    void* p62;
    u8 b63[8];
    void* p64;
    u8 b65[8];
    void* p66;
    u8 b67[8];
    void* p68;
    u8 b69[8];
    void* p70;
    u8 b71[8];
    void* p72;
    u8 b73[8];
    void* p74;
    u8 b75[8];
    void* p76;
    void* p77;
    u8 b78[4];
    void* p79;
    u8 b80[8];
    void* p81;
    u8 b82[8];
    void* p83;
    void* p84;
    u8 b85[4];
    void* p86;
    u8 b87[8];
    void* p88;
    u8 b89[8];
    void* p90;
    u8 b91[8];
    void* p92;
    u8 b93[8];
    void* p94;
    void* p95;
} lbl_80255050 = {
    {0x00,0x23,0x00,0x5A},
    (void*)((u8*)lbl_8015E5D4),
    {0x00,0x00,0x00,0x00,0x00,0x62,0x00,0x7F},
    (void*)((u8*)lbl_8015B71C),
    {0x00,0x00,0x00,0x00,0x00,0x84,0x00,0xD8},
    (void*)((u8*)lbl_8015E5F0),
    (void*)((u8*)lbl_8015E60C),
    {0x00,0xE8,0x01,0x0C},
    (void*)((u8*)lbl_8015E624),
    (void*)((u8*)lbl_8029F5C8),
    {0x01,0x25,0x01,0x8F},
    (void*)((u8*)lbl_8015E638),
    (void*)((u8*)lbl_8015E658),
    {0x01,0x93,0x01,0xB1},
    (void*)((u8*)lbl_8029F5D0),
    {0x00,0x00,0x00,0x00,0x01,0xD0,0x02,0x14},
    (void*)((u8*)lbl_8015E674),
    {0x00,0x00,0x00,0x00,0x02,0x1F,0x02,0x45},
    (void*)((u8*)lbl_8015E694),
    {0x00,0x00,0x00,0x00,0x02,0x50,0x02,0xB2},
    (void*)((u8*)lbl_8015E6A4),
    (void*)((u8*)lbl_8015E6C8),
    {0x02,0xD2,0x02,0xFC},
    (void*)((u8*)lbl_8015E6DC),
    {0x00,0x00,0x00,0x00,0x03,0x02,0x03,0x22},
    (void*)((u8*)lbl_8015E6E8),
    {0x00,0x00,0x00,0x00,0x03,0x9F,0x03,0xCC},
    (void*)((u8*)lbl_8015E6F8),
    {0x00,0x00,0x00,0x00,0x04,0x4E,0x04,0x86},
    (void*)((u8*)lbl_8015E708),
    {0x00,0x00,0x00,0x00,0x04,0x95,0x05,0x04},
    (void*)((u8*)lbl_8015E71C),
    (void*)((u8*)lbl_8015E73C),
    {0x05,0x13,0x05,0x34},
    (void*)((u8*)lbl_8015E75C),
    {0x00,0x00,0x00,0x00,0x05,0x46,0x05,0xB6},
    (void*)((u8*)lbl_8015E774),
    (void*)((u8*)lbl_8015E790),
    {0x06,0x15,0x06,0x5F},
    (void*)((u8*)lbl_8015E7B0),
    (void*)((u8*)lbl_8015E7C8),
    {0x07,0xCC,0x08,0x08},
    (void*)((u8*)lbl_8015E7E4),
    (void*)((u8*)lbl_8015E804),
    {0x08,0x1F,0x08,0x39},
    (void*)((u8*)lbl_8029F5D8),
    {0x00,0x00,0x00,0x00,0x08,0x4F,0x08,0x85},
    (void*)((u8*)lbl_8015E810),
    {0x00,0x00,0x00,0x00,0x08,0x9C,0x08,0xD5},
    (void*)((u8*)lbl_8015E82C),
    {0x00,0x00,0x00,0x00,0x08,0xE0,0x09,0x1E},
    (void*)((u8*)lbl_8015E850),
    {0x00,0x00,0x00,0x00,0x09,0x1E,0x09,0x69},
    (void*)((u8*)lbl_8015E874),
    (void*)((u8*)lbl_8015E894),
    {0x09,0x85,0x09,0xF3},
    (void*)((u8*)lbl_8015E8A8),
    (void*)((u8*)lbl_8015E8C4),
    {0x0A,0x00,0x0A,0x38},
    (void*)((u8*)lbl_8015E8D8),
    {0x00,0x00,0x00,0x00,0x0A,0x3E,0x0A,0x70},
    (void*)((u8*)lbl_8015E8F0),
    {0x00,0x00,0x00,0x00,0x0A,0xA5,0x0A,0xCA},
    (void*)((u8*)lbl_8015E904),
    {0x00,0x00,0x00,0x00,0x0A,0xF1,0x0B,0x1B},
    (void*)((u8*)lbl_8015E910),
    {0x00,0x00,0x00,0x00,0x0B,0x22,0x0B,0x4F},
    (void*)((u8*)lbl_8015E924),
    {0x00,0x00,0x00,0x00,0x0B,0x82,0x0B,0x9D},
    (void*)((u8*)lbl_8015E940),
    {0x00,0x00,0x00,0x00,0x0B,0xAF,0x0B,0xD4},
    (void*)((u8*)lbl_8015E950),
    {0x00,0x00,0x00,0x00,0x0B,0xDC,0x0B,0xFE},
    (void*)((u8*)lbl_8015E96C),
    {0x00,0x00,0x00,0x00,0x0C,0x0D,0x0C,0x42},
    (void*)((u8*)lbl_8015E980),
    (void*)((u8*)lbl_8015E998),
    {0x0C,0x48,0x0C,0x76},
    (void*)((u8*)lbl_8015E9B4),
    {0x00,0x00,0x00,0x00,0x0C,0x8A,0x0C,0xAC},
    (void*)((u8*)lbl_8015E9D0),
    {0x00,0x00,0x00,0x00,0x0D,0x11,0x0D,0x4C},
    (void*)((u8*)lbl_8015E9E4),
    (void*)((u8*)lbl_8015EA00),
    {0x0D,0x50,0x0D,0x91},
    (void*)((u8*)lbl_8015EA14),
    {0x00,0x00,0x00,0x00,0x0D,0x99,0x0D,0xD1},
    (void*)((u8*)lbl_8015EA24),
    {0x00,0x00,0x00,0x00,0x0D,0xE6,0x0E,0x16},
    (void*)((u8*)lbl_8015EA3C),
    {0x00,0x00,0x00,0x00,0x0E,0x32,0x0E,0x63},
    (void*)((u8*)lbl_8015EA48),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    u8 b7[8];
    void* p8;
    u8 b9[8];
    void* p10;
    u8 b11[8];
    void* p12;
    u8 b13[8];
    void* p14;
    u8 b15[8];
    void* p16;
    u8 b17[8];
    void* p18;
    u8 b19[8];
    void* p20;
    void* p21;
} lbl_8025523C = {
    {0x01,0x39,0x01,0x4D},
    (void*)((u8*)lbl_8029F45C),
    {0x00,0x00,0x00,0x00,0x01,0x9B,0x01,0xB1},
    (void*)((u8*)lbl_8029F5E0),
    {0x00,0x00,0x00,0x00,0x01,0xC8,0x01,0xF7},
    (void*)((u8*)lbl_8015EA60),
    {0x00,0x00,0x00,0x00,0x02,0x17,0x02,0x28},
    (void*)((u8*)lbl_8029F5E8),
    {0x00,0x00,0x00,0x00,0x02,0x3F,0x02,0x90},
    (void*)((u8*)lbl_8015EA7C),
    {0x00,0x00,0x00,0x00,0x02,0xB0,0x02,0xCA},
    (void*)((u8*)lbl_8029F5F0),
    {0x00,0x00,0x00,0x00,0x02,0xE8,0x03,0x1B},
    (void*)((u8*)lbl_8015EA90),
    {0x00,0x00,0x00,0x00,0x03,0x53,0x03,0x70},
    (void*)((u8*)lbl_8015EAB0),
    {0x00,0x00,0x00,0x00,0x03,0x99,0x03,0xCC},
    (void*)((u8*)lbl_8029F5F4),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    void* p3;
    u8 b4[4];
    void* p5;
    u8 b6[8];
    void* p7;
    u8 b8[8];
    void* p9;
    u8 b10[8];
    void* p11;
    u8 b12[8];
    void* p13;
    u8 b14[8];
    void* p15;
    u8 b16[8];
    void* p17;
    u8 b18[8];
    void* p19;
    void* p20;
} lbl_802552B4 = {
    {0x01,0xA3,0x01,0xF7},
    (void*)((u8*)lbl_8015EAC4),
    (void*)((u8*)lbl_8015EAD0),
    {0x02,0x70,0x02,0xA5},
    (void*)((u8*)lbl_8015EAEC),
    {0x00,0x00,0x00,0x00,0x02,0xB4,0x02,0xD1},
    (void*)((u8*)lbl_8015EB08),
    {0x00,0x00,0x00,0x00,0x02,0xE1,0x03,0x08},
    (void*)((u8*)lbl_8015EB18),
    {0x00,0x00,0x00,0x00,0x04,0x07,0x04,0x26},
    (void*)((u8*)lbl_8015EB2C),
    {0x00,0x00,0x00,0x00,0x04,0x4A,0x04,0x77},
    (void*)((u8*)lbl_8015EB44),
    {0x00,0x00,0x00,0x00,0x04,0x87,0x04,0xA6},
    (void*)((u8*)lbl_8015EB58),
    {0x00,0x00,0x00,0x00,0x04,0xCF,0x04,0xED},
    (void*)((u8*)lbl_8015EB74),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    void* p5;
    u8 b6[4];
    void* p7;
    u8 b8[8];
    void* p9;
    void* p10;
    u8 b11[4];
    void* p12;
    u8 b13[8];
    void* p14;
    u8 b15[8];
    void* p16;
    u8 b17[8];
    void* p18;
    u8 b19[8];
    void* p20;
    u8 b21[8];
    void* p22;
    u8 b23[8];
    void* p24;
    void* p25;
    u8 b26[4];
    void* p27;
    void* p28;
} lbl_80255320 = {
    {0x01,0x89,0x01,0xBD},
    (void*)((u8*)lbl_8015EB80),
    {0x00,0x00,0x00,0x00,0x02,0x85,0x02,0xC2},
    (void*)((u8*)lbl_8015EB90),
    (void*)((u8*)lbl_8015EBA8),
    {0x02,0xDD,0x03,0x11},
    (void*)((u8*)lbl_8015EBBC),
    {0x00,0x00,0x00,0x00,0x03,0x1B,0x03,0x90},
    (void*)((u8*)lbl_8015EBD4),
    (void*)((u8*)lbl_8015EC00),
    {0x03,0xA3,0x03,0xD3},
    (void*)((u8*)lbl_8015EC28),
    {0x00,0x00,0x00,0x00,0x03,0xE4,0x04,0x1B},
    (void*)((u8*)lbl_8015EC40),
    {0x00,0x00,0x00,0x00,0x04,0x1B,0x04,0x43},
    (void*)((u8*)lbl_8015EC64),
    {0x00,0x00,0x00,0x00,0x04,0x58,0x04,0x8B},
    (void*)((u8*)lbl_8015EC80),
    {0x00,0x00,0x00,0x00,0x04,0x8F,0x04,0xC6},
    (void*)((u8*)lbl_8015EC8C),
    {0x00,0x00,0x00,0x00,0x04,0xF6,0x05,0x38},
    (void*)((u8*)lbl_8029F5FC),
    {0x00,0x00,0x00,0x00,0x05,0x87,0x05,0xD0},
    (void*)((u8*)lbl_8015ECAC),
    (void*)((u8*)lbl_8015ECB8),
    {0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    void* p7;
    u8 b8[4];
    void* p9;
    u8 b10[8];
    void* p11;
    u8 b12[8];
    void* p13;
    u8 b14[8];
    void* p15;
    void* p16;
    u8 b17[4];
    void* p18;
    u8 b19[8];
    void* p20;
    u8 b21[8];
    void* p22;
    void* p23;
    u8 b24[4];
    void* p25;
    void* p26;
} lbl_802553B0 = {
    {0x01,0x43,0x01,0x62},
    (void*)((u8*)lbl_8029F600),
    {0x00,0x00,0x00,0x00,0x01,0x9B,0x01,0xCB},
    (void*)((u8*)lbl_8015ECD0),
    {0x00,0x00,0x00,0x00,0x02,0x13,0x02,0x59},
    (void*)((u8*)lbl_8015ECE4),
    (void*)((u8*)lbl_8015ECF4),
    {0x02,0x67,0x02,0xA4},
    (void*)((u8*)lbl_8015ED10),
    {0x00,0x00,0x00,0x00,0x02,0xAF,0x02,0xE5},
    (void*)((u8*)lbl_8015ED20),
    {0x00,0x00,0x00,0x00,0x03,0x00,0x03,0x45},
    (void*)((u8*)lbl_8015ED38),
    {0x00,0x00,0x00,0x00,0x03,0x4C,0x03,0x9D},
    (void*)((u8*)lbl_8015ED54),
    (void*)((u8*)lbl_8015ED70),
    {0x03,0xBC,0x03,0xE1},
    (void*)((u8*)lbl_8015ED7C),
    {0x00,0x00,0x00,0x00,0x04,0x1F,0x04,0x45},
    (void*)((u8*)lbl_8015ED98),
    {0x00,0x00,0x00,0x00,0x04,0x48,0x04,0x88},
    (void*)((u8*)lbl_8015EDB4),
    (void*)((u8*)lbl_8015EDC8),
    {0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    u8 b7[8];
    void* p8;
    u8 b9[8];
    void* p10;
    u8 b11[8];
    void* p12;
    u8 b13[8];
    void* p14;
    void* p15;
} lbl_80255434 = {
    {0x01,0x68,0x01,0xA0},
    (void*)((u8*)lbl_8015EDD8),
    {0x00,0x00,0x00,0x00,0x01,0xD8,0x02,0x1D},
    (void*)((u8*)lbl_8015EDEC),
    {0x00,0x00,0x00,0x00,0x02,0x39,0x02,0x73},
    (void*)((u8*)lbl_8015EE0C),
    {0x00,0x00,0x00,0x00,0x02,0xBE,0x02,0xF8},
    (void*)((u8*)lbl_8015EE34),
    {0x00,0x00,0x00,0x00,0x03,0x4A,0x03,0x8A},
    (void*)((u8*)lbl_8015EE48),
    {0x00,0x00,0x00,0x00,0x04,0x54,0x04,0x84},
    (void*)((u8*)lbl_8015EE58),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    void* p5;
    u8 b6[4];
    void* p7;
    u8 b8[8];
    void* p9;
    u8 b10[8];
    void* p11;
    u8 b12[8];
    void* p13;
    void* p14;
    u8 b15[4];
    void* p16;
    void* p17;
    u8 b18[4];
    void* p19;
    void* p20;
    u8 b21[4];
    void* p22;
    u8 b23[8];
    void* p24;
    u8 b25[8];
    void* p26;
    u8 b27[8];
    void* p28;
    u8 b29[8];
    void* p30;
    void* p31;
} lbl_80255488 = {
    {0x01,0x74,0x01,0x99},
    (void*)((u8*)lbl_8015EE7C),
    {0x00,0x00,0x00,0x00,0x01,0xAB,0x01,0xEF},
    (void*)((u8*)lbl_8015EE94),
    (void*)((u8*)lbl_8015EEB0),
    {0x01,0xF9,0x02,0x10},
    (void*)((u8*)lbl_8029F5AC),
    {0x00,0x00,0x00,0x00,0x02,0x21,0x02,0x3C},
    (void*)((u8*)lbl_8015EEC0),
    {0x00,0x00,0x00,0x00,0x02,0x57,0x02,0x90},
    (void*)((u8*)lbl_8015EECC),
    {0x00,0x00,0x00,0x00,0x02,0x90,0x02,0xED},
    (void*)((u8*)lbl_8015EEF0),
    (void*)((u8*)lbl_8015EF18),
    {0x02,0xF0,0x03,0x5C},
    (void*)((u8*)lbl_8015EF30),
    (void*)((u8*)lbl_8015EF4C),
    {0x03,0x65,0x03,0xBA},
    (void*)((u8*)lbl_8015EF68),
    (void*)((u8*)lbl_8015EF90),
    {0x03,0xCE,0x04,0x0C},
    (void*)((u8*)lbl_8015EFB8),
    {0x00,0x00,0x00,0x00,0x04,0x17,0x04,0x39},
    (void*)((u8*)lbl_8015EFCC),
    {0x00,0x00,0x00,0x00,0x04,0x9B,0x04,0xBB},
    (void*)((u8*)lbl_8015EFE4),
    {0x00,0x00,0x00,0x00,0x04,0xBE,0x04,0xE6},
    (void*)((u8*)lbl_8015EFF4),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    u8 b7[8];
    void* p8;
    u8 b9[8];
    void* p10;
    void* p11;
} lbl_80255524 = {
    {0x01,0x81,0x01,0xA2},
    (void*)((u8*)lbl_8015F000),
    {0x00,0x00,0x00,0x00,0x01,0xA5,0x01,0xCD},
    (void*)((u8*)lbl_8015F010),
    {0x00,0x00,0x00,0x00,0x02,0x5C,0x02,0x80},
    (void*)((u8*)lbl_8015F028),
    {0x00,0x00,0x00,0x00,0x02,0x93,0x02,0xAF},
    (void*)((u8*)lbl_8015F044),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    u8 b7[8];
    void* p8;
    void* p9;
} lbl_80255560 = {
    {0x01,0x82,0x01,0xAA},
    (void*)((u8*)lbl_8015F000),
    {0x00,0x00,0x00,0x00,0x01,0xC8,0x02,0x11},
    (void*)((u8*)lbl_8015F054),
    {0x00,0x00,0x00,0x00,0x02,0x68,0x02,0xC0},
    (void*)((u8*)lbl_8015F078),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    u8 b7[8];
    void* p8;
    u8 b9[8];
    void* p10;
    u8 b11[8];
    void* p12;
    u8 b13[8];
    void* p14;
    u8 b15[8];
    void* p16;
    void* p17;
} lbl_80255590 = {
    {0x02,0x26,0x02,0x47},
    (void*)((u8*)lbl_8029F608),
    {0x00,0x00,0x00,0x00,0x02,0x50,0x02,0x91},
    (void*)((u8*)lbl_8015F098),
    {0x00,0x00,0x00,0x00,0x02,0xB6,0x02,0xE8},
    (void*)((u8*)lbl_8015F0BC),
    {0x00,0x00,0x00,0x00,0x02,0xFC,0x03,0x21},
    (void*)((u8*)lbl_8015F0E0),
    {0x00,0x00,0x00,0x00,0x03,0x64,0x03,0x8A},
    (void*)((u8*)lbl_8015F0F0),
    {0x00,0x00,0x00,0x00,0x03,0x8E,0x03,0xB3},
    (void*)((u8*)lbl_8015F0FC),
    {0x00,0x00,0x00,0x00,0x03,0xC0,0x03,0xE4},
    (void*)((u8*)lbl_8015F120),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    void* p5;
    u8 b6[4];
    void* p7;
    u8 b8[8];
    void* p9;
    u8 b10[8];
    void* p11;
    u8 b12[8];
    void* p13;
    void* p14;
    u8 b15[4];
    void* p16;
    u8 b17[8];
    void* p18;
    void* p19;
    u8 b20[4];
    void* p21;
    u8 b22[8];
    void* p23;
    u8 b24[8];
    void* p25;
    void* p26;
} lbl_802555F0 = {
    {0x02,0x34,0x02,0x62},
    (void*)((u8*)lbl_8015F140),
    {0x00,0x00,0x00,0x00,0x02,0x76,0x02,0xD0},
    (void*)((u8*)lbl_8015F150),
    (void*)((u8*)lbl_8015F15C),
    {0x02,0xEC,0x03,0x24},
    (void*)((u8*)lbl_8015F17C),
    {0x00,0x00,0x00,0x00,0x03,0x2D,0x03,0x57},
    (void*)((u8*)lbl_8015F1A0),
    {0x00,0x00,0x00,0x00,0x03,0x6A,0x03,0xAD},
    (void*)((u8*)lbl_8029F610),
    {0x00,0x00,0x00,0x00,0x04,0x13,0x04,0x6A},
    (void*)((u8*)lbl_8015F1BC),
    (void*)((u8*)lbl_8015F1CC),
    {0x04,0x78,0x04,0xCD},
    (void*)((u8*)lbl_8015F1EC),
    {0x00,0x00,0x00,0x00,0x05,0x15,0x05,0x61},
    (void*)((u8*)lbl_8015F204),
    (void*)((u8*)lbl_8015F21C),
    {0x05,0x67,0x05,0x97},
    (void*)((u8*)lbl_8015F234),
    {0x00,0x00,0x00,0x00,0x05,0xA1,0x05,0xD3},
    (void*)((u8*)lbl_8015F250),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    void* p3;
    u8 b4[4];
    void* p5;
    u8 b6[8];
    void* p7;
    u8 b8[8];
    void* p9;
    u8 b10[8];
    void* p11;
    void* p12;
    u8 b13[4];
    void* p14;
    void* p15;
    u8 b16[4];
    void* p17;
    void* p18;
    u8 b19[4];
    void* p20;
    u8 b21[8];
    void* p22;
    void* p23;
    u8 b24[4];
    void* p25;
    u8 b26[8];
    void* p27;
    void* p28;
    u8 b29[4];
    void* p30;
    void* p31;
    u8 b32[4];
    void* p33;
    void* p34;
    u8 b35[4];
    void* p36;
    u8 b37[8];
    void* p38;
    void* p39;
    u8 b40[4];
    void* p41;
    void* p42;
} lbl_80255674 = {
    {0x01,0x9B,0x01,0xE0},
    (void*)((u8*)lbl_8015F270),
    (void*)((u8*)lbl_8015F27C),
    {0x01,0xEC,0x02,0x15},
    (void*)((u8*)lbl_8015F1BC),
    {0x00,0x00,0x00,0x00,0x02,0x1F,0x02,0x59},
    (void*)((u8*)lbl_8015F294),
    {0x00,0x00,0x00,0x00,0x02,0xC6,0x02,0xFA},
    (void*)((u8*)lbl_8015F2B0),
    {0x00,0x00,0x00,0x00,0x03,0x3C,0x03,0x7B},
    (void*)((u8*)lbl_8015F2D0),
    (void*)((u8*)lbl_8015F2E0),
    {0x03,0x7F,0x03,0xB1},
    (void*)((u8*)lbl_8015F2F8),
    (void*)((u8*)lbl_8015F30C),
    {0x03,0xBC,0x04,0x25},
    (void*)((u8*)lbl_8015F324),
    (void*)((u8*)lbl_8015F340),
    {0x04,0x2A,0x04,0x54},
    (void*)((u8*)lbl_8015F35C),
    {0x00,0x00,0x00,0x00,0x04,0x6A,0x04,0xB0},
    (void*)((u8*)lbl_8015F380),
    (void*)((u8*)lbl_8015F3A0),
    {0x04,0xB9,0x05,0x0A},
    (void*)((u8*)lbl_8015F3B4),
    {0x00,0x00,0x00,0x00,0x05,0x23,0x05,0x75},
    (void*)((u8*)lbl_8015F3CC),
    (void*)((u8*)lbl_8015F3E8),
    {0x05,0x79,0x05,0xA5},
    (void*)((u8*)lbl_8015F404),
    (void*)((u8*)lbl_8015F418),
    {0x05,0xC4,0x06,0x12},
    (void*)((u8*)lbl_8015F42C),
    (void*)((u8*)lbl_8015F448),
    {0x06,0xBB,0x06,0xF0},
    (void*)((u8*)lbl_8015F45C),
    {0x00,0x00,0x00,0x00,0x07,0x0E,0x07,0x53},
    (void*)((u8*)lbl_8015F470),
    (void*)((u8*)lbl_8015F480),
    {0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    void* p5;
    u8 b6[4];
    void* p7;
    void* p8;
    u8 b9[4];
    void* p10;
    u8 b11[8];
    void* p12;
    void* p13;
    u8 b14[4];
    void* p15;
    void* p16;
    u8 b17[4];
    void* p18;
    u8 b19[8];
    void* p20;
    void* p21;
    u8 b22[4];
    void* p23;
    void* p24;
    u8 b25[4];
    void* p26;
    u8 b27[8];
    void* p28;
    u8 b29[8];
    void* p30;
    void* p31;
} lbl_80255734 = {
    {0x01,0x56,0x01,0x75},
    (void*)((u8*)lbl_8015F49C),
    {0x00,0x00,0x00,0x00,0x01,0x7D,0x01,0xC4},
    (void*)((u8*)lbl_8015F4A8),
    (void*)((u8*)lbl_8015F4C4),
    {0x01,0xD4,0x02,0x2D},
    (void*)((u8*)lbl_8015F4DC),
    (void*)((u8*)lbl_8015F4F4),
    {0x02,0x32,0x02,0x66},
    (void*)((u8*)lbl_8015F514),
    {0x00,0x00,0x00,0x00,0x02,0x6A,0x02,0xB3},
    (void*)((u8*)lbl_8015F534),
    (void*)((u8*)lbl_8015F54C),
    {0x02,0xC4,0x03,0x2C},
    (void*)((u8*)lbl_8015F564),
    (void*)((u8*)lbl_8015F580),
    {0x03,0x30,0x03,0x5D},
    (void*)((u8*)lbl_8015F598),
    {0x00,0x00,0x00,0x00,0x03,0x60,0x03,0xB3},
    (void*)((u8*)lbl_8015F5B8),
    (void*)((u8*)lbl_8015F5C8),
    {0x04,0x19,0x04,0x50},
    (void*)((u8*)lbl_8015F5E8),
    (void*)((u8*)lbl_8015F5FC),
    {0x04,0xEB,0x05,0x12},
    (void*)((u8*)lbl_8015F61C),
    {0x00,0x00,0x00,0x00,0x05,0x1E,0x05,0x41},
    (void*)((u8*)lbl_8015F630),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    void* p7;
    u8 b8[4];
    void* p9;
    void* p10;
} lbl_802557C4 = {
    {0x02,0x52,0x02,0x8B},
    (void*)((u8*)lbl_8015F640),
    {0x00,0x00,0x00,0x00,0x03,0x6F,0x03,0xAC},
    (void*)((u8*)lbl_8015F658),
    {0x00,0x00,0x00,0x00,0x05,0x43,0x05,0x8A},
    (void*)((u8*)lbl_8015F66C),
    (void*)((u8*)lbl_8015F684),
    {0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    void* p7;
    u8 b8[4];
    void* p9;
    u8 b10[8];
    void* p11;
    void* p12;
    u8 b13[4];
    void* p14;
    void* p15;
} lbl_802557F4 = {
    {0x01,0x35,0x01,0x50},
    (void*)((u8*)lbl_8029F618),
    {0x00,0x00,0x00,0x00,0x01,0xE0,0x02,0x1C},
    (void*)((u8*)lbl_8015F69C),
    {0x00,0x00,0x00,0x00,0x02,0x1C,0x02,0x89},
    (void*)((u8*)lbl_8015F6C0),
    (void*)((u8*)lbl_8015F6E0),
    {0x02,0xD0,0x02,0xF8},
    (void*)((u8*)lbl_8015F700),
    {0x00,0x00,0x00,0x00,0x04,0xFC,0x05,0x3C},
    (void*)((u8*)lbl_8015F710),
    (void*)((u8*)lbl_8015F720),
    {0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    void* p3;
    u8 b4[4];
    void* p5;
    u8 b6[8];
    void* p7;
    void* p8;
    u8 b9[4];
    void* p10;
    void* p11;
    u8 b12[4];
    void* p13;
    u8 b14[8];
    void* p15;
    u8 b16[8];
    void* p17;
    void* p18;
    u8 b19[4];
    void* p20;
    u8 b21[8];
    void* p22;
    void* p23;
    u8 b24[4];
    void* p25;
    u8 b26[8];
    void* p27;
    u8 b28[8];
    void* p29;
    u8 b30[8];
    void* p31;
    u8 b32[8];
    void* p33;
    void* p34;
    u8 b35[4];
    void* p36;
    u8 b37[8];
    void* p38;
    u8 b39[8];
    void* p40;
    u8 b41[8];
    void* p42;
    void* p43;
    u8 b44[4];
    void* p45;
    u8 b46[8];
    void* p47;
    u8 b48[8];
    void* p49;
    void* p50;
    u8 b51[4];
    void* p52;
    void* p53;
    u8 b54[4];
    void* p55;
    u8 b56[8];
    void* p57;
    void* p58;
    u8 b59[4];
    void* p60;
    void* p61;
    u8 b62[4];
    void* p63;
    u8 b64[8];
    void* p65;
    u8 b66[8];
    void* p67;
    u8 b68[8];
    void* p69;
    void* p70;
} lbl_8025583C = {
    {0x00,0x46,0x00,0x98},
    (void*)((u8*)lbl_8015F710),
    (void*)((u8*)lbl_8015F73C),
    {0x00,0xAF,0x00,0xF3},
    (void*)((u8*)lbl_8015F760),
    {0x00,0x00,0x00,0x00,0x01,0x02,0x01,0x79},
    (void*)((u8*)lbl_8015F77C),
    (void*)((u8*)lbl_8015F79C),
    {0x01,0x9A,0x02,0x08},
    (void*)((u8*)lbl_8015F7CC),
    (void*)((u8*)lbl_8015F7E0),
    {0x02,0x2D,0x02,0x5C},
    (void*)((u8*)lbl_8015F7FC),
    {0x00,0x00,0x00,0x00,0x02,0x5F,0x02,0x91},
    (void*)((u8*)lbl_8015F818),
    {0x00,0x00,0x00,0x00,0x02,0xA7,0x02,0xE3},
    (void*)((u8*)lbl_8015F834),
    (void*)((u8*)lbl_8015F844),
    {0x02,0xEC,0x03,0x1C},
    (void*)((u8*)lbl_8015F864),
    {0x00,0x00,0x00,0x00,0x03,0x34,0x03,0xA1},
    (void*)((u8*)lbl_8015F884),
    (void*)((u8*)lbl_8015F8A4),
    {0x03,0xA8,0x03,0xCE},
    (void*)((u8*)lbl_8015F8CC),
    {0x00,0x00,0x00,0x00,0x03,0xEA,0x04,0x21},
    (void*)((u8*)lbl_8015F8E0),
    {0x00,0x00,0x00,0x00,0x04,0x2D,0x04,0x4F},
    (void*)((u8*)lbl_8015F8EC),
    {0x00,0x00,0x00,0x00,0x04,0x74,0x04,0xA5},
    (void*)((u8*)lbl_8015E6DC),
    {0x00,0x00,0x00,0x00,0x05,0xE8,0x06,0x39},
    (void*)((u8*)lbl_8015F8FC),
    (void*)((u8*)lbl_8015F91C),
    {0x06,0x45,0x06,0x85},
    (void*)((u8*)lbl_8015F93C),
    {0x00,0x00,0x00,0x00,0x06,0x8B,0x06,0xB5},
    (void*)((u8*)lbl_8015F95C),
    {0x00,0x00,0x00,0x00,0x07,0x11,0x07,0x35},
    (void*)((u8*)lbl_8015F978),
    {0x00,0x00,0x00,0x00,0x07,0x41,0x07,0x92},
    (void*)((u8*)lbl_8015F984),
    (void*)((u8*)lbl_8015F994),
    {0x08,0x43,0x08,0x76},
    (void*)((u8*)lbl_8015F9B8),
    {0x00,0x00,0x00,0x00,0x08,0x8B,0x08,0xBA},
    (void*)((u8*)lbl_8015F9D0),
    {0x00,0x00,0x00,0x00,0x08,0xCE,0x09,0x15},
    (void*)((u8*)lbl_8015F9E0),
    (void*)((u8*)lbl_8015FA04),
    {0x09,0x1D,0x09,0xB3},
    (void*)((u8*)lbl_8015FA20),
    (void*)((u8*)lbl_8015FA3C),
    {0x09,0xB4,0x09,0xE6},
    (void*)((u8*)lbl_8015FA60),
    {0x00,0x00,0x00,0x00,0x09,0xF6,0x0A,0x51},
    (void*)((u8*)lbl_8015FA7C),
    (void*)((u8*)lbl_8015FA8C),
    {0x0A,0x5D,0x0A,0xC0},
    (void*)((u8*)lbl_8015FAB4),
    (void*)((u8*)lbl_8015FAD0),
    {0x0A,0xC8,0x0A,0xE8},
    (void*)((u8*)lbl_8015FAE8),
    {0x00,0x00,0x00,0x00,0x0B,0x14,0x0B,0x3A},
    (void*)((u8*)lbl_8015FAF4),
    {0x00,0x00,0x00,0x00,0x0B,0x92,0x0B,0xB5},
    (void*)((u8*)lbl_8015FB08),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    void* p7;
    u8 b8[4];
    void* p9;
    u8 b10[8];
    void* p11;
    u8 b12[8];
    void* p13;
    void* p14;
    u8 b15[4];
    void* p16;
    u8 b17[8];
    void* p18;
    void* p19;
    u8 b20[4];
    void* p21;
    u8 b22[8];
    void* p23;
    void* p24;
    u8 b25[4];
    void* p26;
    u8 b27[8];
    void* p28;
    void* p29;
    u8 b30[4];
    void* p31;
    void* p32;
    u8 b33[4];
    void* p34;
    void* p35;
    u8 b36[4];
    void* p37;
    void* p38;
    u8 b39[4];
    void* p40;
    void* p41;
    u8 b42[4];
    void* p43;
    u8 b44[8];
    void* p45;
    void* p46;
    u8 b47[4];
    void* p48;
    u8 b49[8];
    void* p50;
    u8 b51[8];
    void* p52;
    void* p53;
    u8 b54[4];
    void* p55;
    u8 b56[8];
    void* p57;
    u8 b58[8];
    void* p59;
    void* p60;
    u8 b61[4];
    void* p62;
    u8 b63[8];
    void* p64;
    void* p65;
    u8 b66[4];
    void* p67;
    void* p68;
    u8 b69[4];
    void* p70;
    u8 b71[8];
    void* p72;
    u8 b73[8];
    void* p74;
    u8 b75[8];
    void* p76;
    u8 b77[8];
    void* p78;
    void* p79;
} lbl_80255998 = {
    {0x00,0xC6,0x01,0x21},
    (void*)((u8*)lbl_8015FB24),
    {0x00,0x00,0x00,0x00,0x01,0x2F,0x01,0x62},
    (void*)((u8*)lbl_8015FB48),
    {0x00,0x00,0x00,0x00,0x01,0x84,0x01,0xD7},
    (void*)((u8*)lbl_8015FB64),
    (void*)((u8*)lbl_8015FB7C),
    {0x01,0xFB,0x02,0x28},
    (void*)((u8*)lbl_8015FB94),
    {0x00,0x00,0x00,0x00,0x02,0x31,0x02,0x57},
    (void*)((u8*)lbl_8015FBA8),
    {0x00,0x00,0x00,0x00,0x02,0x73,0x02,0xE4},
    (void*)((u8*)lbl_8015FBB8),
    (void*)((u8*)lbl_8015FBD0),
    {0x02,0xEC,0x03,0x15},
    (void*)((u8*)lbl_8015FBE8),
    {0x00,0x00,0x00,0x00,0x03,0x25,0x03,0x75},
    (void*)((u8*)lbl_8015FBF8),
    (void*)((u8*)lbl_8015FC20),
    {0x03,0xA3,0x03,0xCD},
    (void*)((u8*)lbl_8029F5AC),
    {0x00,0x00,0x00,0x00,0x03,0xDB,0x04,0x45},
    (void*)((u8*)lbl_8015FC3C),
    (void*)((u8*)lbl_8015FC48),
    {0x04,0x77,0x04,0xBC},
    (void*)((u8*)lbl_8015FC6C),
    {0x00,0x00,0x00,0x00,0x04,0xC9,0x05,0x40},
    (void*)((u8*)lbl_8015FC90),
    (void*)((u8*)lbl_8015FCBC),
    {0x05,0x46,0x05,0xBB},
    (void*)((u8*)lbl_8015FCE8),
    (void*)((u8*)lbl_8015FD10),
    {0x05,0xBF,0x06,0x29},
    (void*)((u8*)lbl_8015FD28),
    (void*)((u8*)lbl_8015FD44),
    {0x06,0x2E,0x06,0xA4},
    (void*)((u8*)lbl_8015FD5C),
    (void*)((u8*)lbl_8015FD80),
    {0x06,0xAA,0x07,0x27},
    (void*)((u8*)lbl_8015FDB0),
    (void*)((u8*)lbl_8015FDC8),
    {0x07,0x33,0x07,0x58},
    (void*)((u8*)lbl_8015FDF0),
    {0x00,0x00,0x00,0x00,0x07,0x5D,0x07,0xCF},
    (void*)((u8*)lbl_8015FE08),
    (void*)((u8*)lbl_8015FE30),
    {0x08,0x56,0x08,0x76},
    (void*)((u8*)lbl_8029F600),
    {0x00,0x00,0x00,0x00,0x08,0x7D,0x08,0xBC},
    (void*)((u8*)lbl_8015FE48),
    {0x00,0x00,0x00,0x00,0x08,0xE8,0x09,0x7D},
    (void*)((u8*)lbl_8015FE6C),
    (void*)((u8*)lbl_8015FE8C),
    {0x09,0x97,0x0A,0x02},
    (void*)((u8*)lbl_8015FEB4),
    {0x00,0x00,0x00,0x00,0x0A,0x25,0x0A,0x5A},
    (void*)((u8*)lbl_8015FED4),
    {0x00,0x00,0x00,0x00,0x0A,0x5F,0x0A,0xE2},
    (void*)((u8*)lbl_8015FEF4),
    (void*)((u8*)lbl_8015FF18),
    {0x0A,0xEE,0x0B,0x18},
    (void*)((u8*)lbl_8015FF34),
    {0x00,0x00,0x00,0x00,0x0B,0x1C,0x0B,0x66},
    (void*)((u8*)lbl_8015FF48),
    (void*)((u8*)lbl_8015FF64),
    {0x0B,0x6F,0x0B,0xE0},
    (void*)((u8*)lbl_8015FF84),
    (void*)((u8*)lbl_8015FF9C),
    {0x0B,0xE5,0x0C,0x06},
    (void*)((u8*)lbl_8029F61C),
    {0x00,0x00,0x00,0x00,0x0C,0x15,0x0C,0x36},
    (void*)((u8*)lbl_8015FFBC),
    {0x00,0x00,0x00,0x00,0x0C,0x3C,0x0C,0x7C},
    (void*)((u8*)lbl_8015FFD0),
    {0x00,0x00,0x00,0x00,0x0C,0x85,0x0C,0xB9},
    (void*)((u8*)lbl_8015FFE0),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    void* p5;
    u8 b6[4];
    void* p7;
    u8 b8[8];
    void* p9;
    void* p10;
    u8 b11[4];
    void* p12;
    u8 b13[8];
    void* p14;
    u8 b15[8];
    void* p16;
    void* p17;
    u8 b18[4];
    void* p19;
    void* p20;
    u8 b21[4];
    void* p22;
    u8 b23[8];
    void* p24;
    u8 b25[8];
    void* p26;
    void* p27;
    u8 b28[4];
    void* p29;
    u8 b30[8];
    void* p31;
    u8 b32[8];
    void* p33;
    u8 b34[8];
    void* p35;
    void* p36;
    u8 b37[4];
    void* p38;
    void* p39;
    u8 b40[4];
    void* p41;
    void* p42;
    u8 b43[4];
    void* p44;
    void* p45;
    u8 b46[4];
    void* p47;
    u8 b48[8];
    void* p49;
    void* p50;
    u8 b51[4];
    void* p52;
    void* p53;
    u8 b54[4];
    void* p55;
    void* p56;
    u8 b57[4];
    void* p58;
    void* p59;
    u8 b60[4];
    void* p61;
    u8 b62[8];
    void* p63;
    u8 b64[8];
    void* p65;
    void* p66;
    u8 b67[4];
    void* p68;
    u8 b69[8];
    void* p70;
    void* p71;
    u8 b72[4];
    void* p73;
    void* p74;
    u8 b75[4];
    void* p76;
    u8 b77[8];
    void* p78;
    void* p79;
    u8 b80[4];
    void* p81;
    u8 b82[8];
    void* p83;
    u8 b84[8];
    void* p85;
    void* p86;
    u8 b87[4];
    void* p88;
    void* p89;
    u8 b90[4];
    void* p91;
    u8 b92[8];
    void* p93;
    void* p94;
    u8 b95[4];
    void* p96;
    void* p97;
    u8 b98[4];
    void* p99;
    void* p100;
    u8 b101[4];
    void* p102;
    void* p103;
    u8 b104[4];
    void* p105;
    u8 b106[8];
    void* p107;
    u8 b108[8];
    void* p109;
    u8 b110[8];
    void* p111;
    u8 b112[8];
    void* p113;
    u8 b114[8];
    void* p115;
    u8 b116[8];
    void* p117;
    void* p118;
    u8 b119[4];
    void* p120;
    void* p121;
    u8 b122[4];
    void* p123;
    u8 b124[8];
    void* p125;
    void* p126;
} lbl_80255B18 = {
    {0x01,0x42,0x01,0x77},
    (void*)((u8*)lbl_8015FFFC),
    {0x00,0x00,0x00,0x00,0x01,0x86,0x01,0xB0},
    (void*)((u8*)lbl_80160010),
    (void*)((u8*)lbl_80160030),
    {0x01,0xC7,0x01,0xF4},
    (void*)((u8*)lbl_8016003C),
    {0x00,0x00,0x00,0x00,0x01,0xFA,0x02,0x58},
    (void*)((u8*)lbl_8015DEC8),
    (void*)((u8*)lbl_8015DEEC),
    {0x02,0x6F,0x02,0xAD},
    (void*)((u8*)lbl_8015DF0C),
    {0x00,0x00,0x00,0x00,0x02,0xBE,0x02,0xFA},
    (void*)((u8*)lbl_8016005C),
    {0x00,0x00,0x00,0x00,0x02,0xFD,0x03,0x39},
    (void*)((u8*)lbl_80160084),
    (void*)((u8*)lbl_80160094),
    {0x03,0x3D,0x03,0x6A},
    (void*)((u8*)lbl_801600C0),
    (void*)((u8*)lbl_801600E0),
    {0x03,0x70,0x03,0x98},
    (void*)((u8*)lbl_8015DFA8),
    {0x00,0x00,0x00,0x00,0x03,0xA5,0x03,0xCD},
    (void*)((u8*)lbl_8015DFB4),
    {0x00,0x00,0x00,0x00,0x03,0xE0,0x04,0x37},
    (void*)((u8*)lbl_801600F0),
    (void*)((u8*)lbl_80160108),
    {0x04,0x3A,0x04,0x60},
    (void*)((u8*)lbl_8016011C),
    {0x00,0x00,0x00,0x00,0x04,0x74,0x04,0x9C},
    (void*)((u8*)lbl_80160138),
    {0x00,0x00,0x00,0x00,0x04,0xD2,0x05,0x18},
    (void*)((u8*)lbl_80160148),
    {0x00,0x00,0x00,0x00,0x05,0x55,0x05,0xC3},
    (void*)((u8*)lbl_80160170),
    (void*)((u8*)lbl_8016019C),
    {0x05,0xC9,0x06,0x20},
    (void*)((u8*)lbl_801601BC),
    (void*)((u8*)lbl_801601E4),
    {0x06,0x23,0x06,0x74},
    (void*)((u8*)lbl_801601F8),
    (void*)((u8*)lbl_80160220),
    {0x06,0x80,0x06,0xE3},
    (void*)((u8*)lbl_80160240),
    (void*)((u8*)lbl_80160264),
    {0x08,0xC1,0x08,0xE9},
    (void*)((u8*)lbl_8015FAE8),
    {0x00,0x00,0x00,0x00,0x08,0xEE,0x09,0x7A},
    (void*)((u8*)lbl_80160278),
    (void*)((u8*)lbl_801602A0),
    {0x09,0x7E,0x09,0xF6},
    (void*)((u8*)lbl_801602C0),
    (void*)((u8*)lbl_801602D8),
    {0x0A,0x46,0x0A,0xD3},
    (void*)((u8*)lbl_801602F8),
    (void*)((u8*)lbl_8016031C),
    {0x0A,0xEB,0x0B,0x5E},
    (void*)((u8*)lbl_80160344),
    (void*)((u8*)lbl_8016035C),
    {0x0B,0x75,0x0B,0x98},
    (void*)((u8*)lbl_80160384),
    {0x00,0x00,0x00,0x00,0x0B,0xBF,0x0B,0xE1},
    (void*)((u8*)lbl_80160390),
    {0x00,0x00,0x00,0x00,0x0B,0xE6,0x0C,0x5E},
    (void*)((u8*)lbl_801603B0),
    (void*)((u8*)lbl_801603D8),
    {0x0C,0x5E,0x0C,0xA6},
    (void*)((u8*)lbl_801603F0),
    {0x00,0x00,0x00,0x00,0x0C,0xB3,0x0D,0x15},
    (void*)((u8*)lbl_80160414),
    (void*)((u8*)lbl_80160434),
    {0x0D,0x30,0x0D,0x93},
    (void*)((u8*)lbl_80160450),
    (void*)((u8*)lbl_80160470),
    {0x0D,0xA0,0x0D,0xE2},
    (void*)((u8*)lbl_80160490),
    {0x00,0x00,0x00,0x00,0x0D,0xE7,0x0E,0x30},
    (void*)((u8*)lbl_801604B8),
    (void*)((u8*)lbl_801604D0),
    {0x0E,0x3A,0x0E,0x55},
    (void*)((u8*)lbl_801604F4),
    {0x00,0x00,0x00,0x00,0x0E,0x55,0x0E,0x6E},
    (void*)((u8*)lbl_8029F5AC),
    {0x00,0x00,0x00,0x00,0x0E,0x71,0x0E,0xC0},
    (void*)((u8*)lbl_80160508),
    (void*)((u8*)lbl_80160524),
    {0x0E,0xD5,0x0F,0x1D},
    (void*)((u8*)lbl_80160540),
    (void*)((u8*)lbl_8029F624),
    {0x0F,0x31,0x0F,0x90},
    (void*)((u8*)lbl_80160564),
    {0x00,0x00,0x00,0x00,0x0F,0x93,0x0F,0xF4},
    (void*)((u8*)lbl_80160584),
    (void*)((u8*)lbl_80160598),
    {0x0F,0xF7,0x10,0x37},
    (void*)((u8*)lbl_801605C0),
    (void*)((u8*)lbl_801605E0),
    {0x10,0x38,0x10,0x6C},
    (void*)((u8*)lbl_801605F8),
    (void*)((u8*)lbl_80160610),
    {0x10,0x6F,0x10,0xFE},
    (void*)((u8*)lbl_8016062C),
    (void*)((u8*)lbl_8016064C),
    {0x11,0x03,0x11,0x31},
    (void*)((u8*)lbl_8016066C),
    {0x00,0x00,0x00,0x00,0x11,0x37,0x11,0x72},
    (void*)((u8*)lbl_8016068C),
    {0x00,0x00,0x00,0x00,0x11,0x78,0x11,0x90},
    (void*)((u8*)lbl_8029F62C),
    {0x00,0x00,0x00,0x00,0x11,0x94,0x11,0xC4},
    (void*)((u8*)lbl_801606AC),
    {0x00,0x00,0x00,0x00,0x11,0xDC,0x12,0x02},
    (void*)((u8*)lbl_801606CC),
    {0x00,0x00,0x00,0x00,0x12,0x43,0x12,0x81},
    (void*)((u8*)lbl_801606E0),
    {0x00,0x00,0x00,0x00,0x13,0x30,0x13,0x76},
    (void*)((u8*)lbl_801606F4),
    (void*)((u8*)lbl_8016070C),
    {0x13,0x7A,0x13,0xD3},
    (void*)((u8*)lbl_80160724),
    (void*)((u8*)lbl_8016073C),
    {0x13,0xE1,0x14,0x00},
    (void*)((u8*)lbl_80160750),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    u8 b7[8];
    void* p8;
    void* p9;
    u8 b10[4];
    void* p11;
    u8 b12[8];
    void* p13;
    void* p14;
    u8 b15[4];
    void* p16;
    void* p17;
    u8 b18[4];
    void* p19;
    void* p20;
    u8 b21[4];
    void* p22;
    u8 b23[8];
    void* p24;
    u8 b25[8];
    void* p26;
    u8 b27[8];
    void* p28;
    void* p29;
    u8 b30[4];
    void* p31;
    void* p32;
    u8 b33[4];
    void* p34;
    void* p35;
    u8 b36[4];
    void* p37;
    u8 b38[8];
    void* p39;
    void* p40;
    u8 b41[4];
    void* p42;
    u8 b43[8];
    void* p44;
    u8 b45[8];
    void* p46;
    void* p47;
    u8 b48[4];
    void* p49;
    void* p50;
    u8 b51[4];
    void* p52;
    u8 b53[8];
    void* p54;
    u8 b55[8];
    void* p56;
    u8 b57[8];
    void* p58;
    void* p59;
    u8 b60[4];
    void* p61;
    void* p62;
    u8 b63[4];
    void* p64;
    u8 b65[8];
    void* p66;
    u8 b67[8];
    void* p68;
    void* p69;
} lbl_80255D70 = {
    {0x00,0x21,0x00,0x46},
    (void*)((u8*)lbl_8016075C),
    {0x00,0x00,0x00,0x00,0x00,0x56,0x00,0x7A},
    (void*)((u8*)lbl_8016077C),
    {0x00,0x00,0x00,0x00,0x00,0xA8,0x00,0xEA},
    (void*)((u8*)lbl_80160794),
    {0x00,0x00,0x00,0x00,0x00,0xF9,0x01,0x65},
    (void*)((u8*)lbl_801607A8),
    (void*)((u8*)lbl_801607C8),
    {0x01,0x6F,0x01,0x9C},
    (void*)((u8*)lbl_801607F0),
    {0x00,0x00,0x00,0x00,0x01,0xA9,0x01,0xFB},
    (void*)((u8*)lbl_80160808),
    (void*)((u8*)lbl_80160824),
    {0x02,0x0D,0x02,0x58},
    (void*)((u8*)lbl_80160834),
    (void*)((u8*)lbl_80160840),
    {0x02,0x65,0x02,0xA9},
    (void*)((u8*)lbl_80160868),
    (void*)((u8*)lbl_8016088C),
    {0x02,0xAF,0x02,0xF4},
    (void*)((u8*)lbl_801608AC),
    {0x00,0x00,0x00,0x00,0x03,0x12,0x03,0x3C},
    (void*)((u8*)lbl_801608BC),
    {0x00,0x00,0x00,0x00,0x03,0x8D,0x03,0xB2},
    (void*)((u8*)lbl_8029F5AC),
    {0x00,0x00,0x00,0x00,0x03,0xB9,0x04,0x13},
    (void*)((u8*)lbl_801608D4),
    (void*)((u8*)lbl_801608F0),
    {0x04,0x1C,0x04,0x81},
    (void*)((u8*)lbl_80160918),
    (void*)((u8*)lbl_80160934),
    {0x04,0xE6,0x05,0x1E},
    (void*)((u8*)lbl_80160958),
    (void*)((u8*)lbl_80160964),
    {0x05,0x23,0x05,0x3F},
    (void*)((u8*)lbl_8029F5AC),
    {0x00,0x00,0x00,0x00,0x05,0x49,0x05,0xB2},
    (void*)((u8*)lbl_80160980),
    (void*)((u8*)lbl_801609A4),
    {0x05,0xCB,0x05,0xE7},
    (void*)((u8*)lbl_8029F634),
    {0x00,0x00,0x00,0x00,0x05,0xEF,0x06,0x15},
    (void*)((u8*)lbl_801609D0),
    {0x00,0x00,0x00,0x00,0x06,0x38,0x06,0x94},
    (void*)((u8*)lbl_801609E8),
    (void*)((u8*)lbl_80160964),
    {0x06,0xBC,0x07,0x1F},
    (void*)((u8*)lbl_80160A00),
    (void*)((u8*)lbl_80160A20),
    {0x07,0x3C,0x07,0x61},
    (void*)((u8*)lbl_80160A4C),
    {0x00,0x00,0x00,0x00,0x07,0x64,0x07,0x7C},
    (void*)((u8*)lbl_80160A64),
    {0x00,0x00,0x00,0x00,0x08,0xF0,0x09,0x2E},
    (void*)((u8*)lbl_80160A70),
    {0x00,0x00,0x00,0x00,0x09,0x3E,0x09,0x7F},
    (void*)((u8*)lbl_80160A88),
    (void*)((u8*)lbl_80160AA0),
    {0x09,0x8E,0x0A,0x06},
    (void*)((u8*)lbl_80160AC4),
    (void*)((u8*)lbl_80160AE4),
    {0x0A,0x30,0x0A,0xC2},
    (void*)((u8*)lbl_80160B0C),
    {0x00,0x00,0x00,0x00,0x0A,0xD7,0x0A,0xF8},
    (void*)((u8*)lbl_80160B2C),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    void* p7;
    u8 b8[4];
    void* p9;
    void* p10;
    u8 b11[4];
    void* p12;
    u8 b13[8];
    void* p14;
    void* p15;
    u8 b16[4];
    void* p17;
    u8 b18[8];
    void* p19;
    void* p20;
} lbl_80255EC0 = {
    {0x00,0x46,0x00,0x86},
    (void*)((u8*)lbl_80160B40),
    {0x00,0x00,0x00,0x00,0x00,0x99,0x00,0xBA},
    (void*)((u8*)lbl_80160B60),
    {0x00,0x00,0x00,0x00,0x01,0x12,0x01,0x57},
    (void*)((u8*)lbl_80160B74),
    (void*)((u8*)lbl_80160B84),
    {0x01,0x71,0x01,0xC0},
    (void*)((u8*)lbl_80160BA0),
    (void*)((u8*)lbl_80160BB0),
    {0x02,0x40,0x02,0x81},
    (void*)((u8*)lbl_80160BCC),
    {0x00,0x00,0x00,0x00,0x02,0x84,0x02,0xE8},
    (void*)((u8*)lbl_80160BF4),
    (void*)((u8*)lbl_80160C20),
    {0x03,0x1B,0x03,0x48},
    (void*)((u8*)lbl_80160C44),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    u8 b7[8];
    void* p8;
    void* p9;
    u8 b10[4];
    void* p11;
    u8 b12[8];
    void* p13;
    void* p14;
    u8 b15[4];
    void* p16;
    u8 b17[8];
    void* p18;
    u8 b19[8];
    void* p20;
    u8 b21[8];
    void* p22;
    u8 b23[8];
    void* p24;
    u8 b25[8];
    void* p26;
    u8 b27[8];
    void* p28;
    u8 b29[8];
    void* p30;
    u8 b31[8];
    void* p32;
    u8 b33[8];
    void* p34;
    void* p35;
    u8 b36[4];
    void* p37;
    void* p38;
    u8 b39[4];
    void* p40;
    u8 b41[8];
    void* p42;
    u8 b43[8];
    void* p44;
    void* p45;
    u8 b46[4];
    void* p47;
    u8 b48[8];
    void* p49;
    u8 b50[8];
    void* p51;
    void* p52;
    u8 b53[4];
    void* p54;
    void* p55;
    u8 b56[4];
    void* p57;
    u8 b58[8];
    void* p59;
    u8 b60[8];
    void* p61;
    void* p62;
    u8 b63[4];
    void* p64;
    u8 b65[8];
    void* p66;
    void* p67;
    u8 b68[4];
    void* p69;
    void* p70;
    u8 b71[4];
    void* p72;
    void* p73;
    u8 b74[4];
    void* p75;
    u8 b76[8];
    void* p77;
    void* p78;
    u8 b79[4];
    void* p80;
    void* p81;
    u8 b82[4];
    void* p83;
    void* p84;
    u8 b85[4];
    void* p86;
    u8 b87[8];
    void* p88;
    u8 b89[8];
    void* p90;
    void* p91;
    u8 b92[4];
    void* p93;
    u8 b94[8];
    void* p95;
    u8 b96[8];
    void* p97;
    void* p98;
    u8 b99[4];
    void* p100;
    u8 b101[8];
    void* p102;
    u8 b103[8];
    void* p104;
    void* p105;
    u8 b106[4];
    void* p107;
    u8 b108[8];
    void* p109;
    u8 b110[8];
    void* p111;
    void* p112;
    u8 b113[4];
    void* p114;
    void* p115;
} lbl_80255F20 = {
    {0x01,0x39,0x01,0x74},
    (void*)((u8*)lbl_80160C6C),
    {0x00,0x00,0x00,0x00,0x01,0x7F,0x01,0xB3},
    (void*)((u8*)lbl_80160C7C),
    {0x00,0x00,0x00,0x00,0x01,0xBD,0x01,0xEF},
    (void*)((u8*)lbl_80160C98),
    {0x00,0x00,0x00,0x00,0x01,0xF5,0x02,0x58},
    (void*)((u8*)lbl_80160CB4),
    (void*)((u8*)lbl_80160CD0),
    {0x02,0x6D,0x02,0xAA},
    (void*)((u8*)lbl_80160CF0),
    {0x00,0x00,0x00,0x00,0x02,0xB9,0x03,0x13},
    (void*)((u8*)lbl_80160D08),
    (void*)((u8*)lbl_80160D20),
    {0x03,0x16,0x03,0x4D},
    (void*)((u8*)lbl_80160D34),
    {0x00,0x00,0x00,0x00,0x03,0x51,0x03,0x74},
    (void*)((u8*)lbl_80160D50),
    {0x00,0x00,0x00,0x00,0x03,0x76,0x03,0x90},
    (void*)((u8*)lbl_80160D70),
    {0x00,0x00,0x00,0x00,0x03,0xA3,0x03,0xCB},
    (void*)((u8*)lbl_80160D7C),
    {0x00,0x00,0x00,0x00,0x03,0xE2,0x04,0x1F},
    (void*)((u8*)lbl_80160D98),
    {0x00,0x00,0x00,0x00,0x04,0x25,0x04,0x71},
    (void*)((u8*)lbl_80160DB8),
    {0x00,0x00,0x00,0x00,0x04,0x7C,0x04,0x8F},
    (void*)((u8*)lbl_8029F63C),
    {0x00,0x00,0x00,0x00,0x04,0x94,0x04,0xE5},
    (void*)((u8*)lbl_80160DDC),
    {0x00,0x00,0x00,0x00,0x05,0x21,0x05,0x3A},
    (void*)((u8*)lbl_8029F644),
    {0x00,0x00,0x00,0x00,0x05,0x4B,0x05,0x98},
    (void*)((u8*)lbl_80160E00),
    (void*)((u8*)lbl_80160E1C),
    {0x05,0xA9,0x06,0x15},
    (void*)((u8*)lbl_80160E34),
    (void*)((u8*)lbl_80160E4C),
    {0x06,0x39,0x06,0x4B},
    (void*)((u8*)lbl_8029F648),
    {0x00,0x00,0x00,0x00,0x06,0x4E,0x06,0x89},
    (void*)((u8*)lbl_80160E60),
    {0x00,0x00,0x00,0x00,0x07,0x3B,0x07,0x95},
    (void*)((u8*)lbl_80160E7C),
    (void*)((u8*)lbl_80160E88),
    {0x07,0x9C,0x07,0xB3},
    (void*)((u8*)lbl_8029F650),
    {0x00,0x00,0x00,0x00,0x07,0xC5,0x08,0x03},
    (void*)((u8*)lbl_80160EA8),
    {0x00,0x00,0x00,0x00,0x08,0x5E,0x08,0xBA},
    (void*)((u8*)lbl_80160EC0),
    (void*)((u8*)lbl_80160ED0),
    {0x08,0xC8,0x09,0x09},
    (void*)((u8*)lbl_80160EF0),
    (void*)((u8*)lbl_80160F08),
    {0x09,0x11,0x09,0x5A},
    (void*)((u8*)lbl_80160F1C),
    {0x00,0x00,0x00,0x00,0x09,0x6D,0x09,0xA2},
    (void*)((u8*)lbl_80160F30),
    {0x00,0x00,0x00,0x00,0x09,0xA5,0x09,0xD8},
    (void*)((u8*)lbl_80160F4C),
    (void*)((u8*)lbl_80160F68),
    {0x09,0xDD,0x0A,0x28},
    (void*)((u8*)lbl_80160F78),
    {0x00,0x00,0x00,0x00,0x0A,0x3F,0x0A,0x91},
    (void*)((u8*)lbl_80160F9C),
    (void*)((u8*)lbl_80160FB8),
    {0x0A,0xB1,0x0B,0x1D},
    (void*)((u8*)lbl_80160FD4),
    (void*)((u8*)lbl_80160FE8),
    {0x0B,0x1D,0x0B,0x3F},
    (void*)((u8*)lbl_80160FFC),
    (void*)((u8*)lbl_8016101C),
    {0x0B,0x47,0x0B,0x5C},
    (void*)((u8*)lbl_8029F658),
    {0x00,0x00,0x00,0x00,0x0B,0xEC,0x0C,0x40},
    (void*)((u8*)lbl_8016102C),
    (void*)((u8*)lbl_80161044),
    {0x0C,0x4C,0x0C,0x85},
    (void*)((u8*)lbl_8029F660),
    (void*)((u8*)lbl_80161058),
    {0x0C,0xB7,0x0D,0x02},
    (void*)((u8*)lbl_8016107C),
    (void*)((u8*)lbl_8016108C),
    {0x0D,0x14,0x0D,0x38},
    (void*)((u8*)lbl_801610AC),
    {0x00,0x00,0x00,0x00,0x0D,0x4E,0x0D,0x98},
    (void*)((u8*)lbl_801610BC),
    {0x00,0x00,0x00,0x00,0x0D,0xA1,0x0D,0xFA},
    (void*)((u8*)lbl_801610DC),
    (void*)((u8*)lbl_801610F4),
    {0x0E,0x08,0x0E,0x4D},
    (void*)((u8*)lbl_80161110),
    {0x00,0x00,0x00,0x00,0x0E,0x60,0x0E,0x81},
    (void*)((u8*)lbl_80161128),
    {0x00,0x00,0x00,0x00,0x0E,0x86,0x0E,0xFB},
    (void*)((u8*)lbl_80161138),
    (void*)((u8*)lbl_80161158),
    {0x0E,0xFF,0x0F,0x23},
    (void*)((u8*)lbl_80161174),
    {0x00,0x00,0x00,0x00,0x0F,0x3A,0x0F,0x50},
    (void*)((u8*)lbl_80161188),
    {0x00,0x00,0x00,0x00,0x10,0xDB,0x11,0x29},
    (void*)((u8*)lbl_8029F668),
    (void*)((u8*)lbl_80161194),
    {0x11,0x62,0x11,0x80},
    (void*)((u8*)lbl_8029F670),
    {0x00,0x00,0x00,0x00,0x11,0xD4,0x11,0xEF},
    (void*)((u8*)lbl_801611B4),
    {0x00,0x00,0x00,0x00,0x11,0xF7,0x12,0x32},
    (void*)((u8*)lbl_801611C4),
    (void*)((u8*)lbl_801611E0),
    {0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    u8 b7[8];
    void* p8;
    void* p9;
    u8 b10[4];
    void* p11;
    u8 b12[8];
    void* p13;
    u8 b14[8];
    void* p15;
    u8 b16[8];
    void* p17;
    u8 b18[8];
    void* p19;
    u8 b20[8];
    void* p21;
    u8 b22[8];
    void* p23;
    u8 b24[8];
    void* p25;
    u8 b26[8];
    void* p27;
    u8 b28[8];
    void* p29;
    u8 b30[8];
    void* p31;
    void* p32;
    u8 b33[4];
    void* p34;
    u8 b35[8];
    void* p36;
    void* p37;
} lbl_80256160 = {
    {0x00,0x2C,0x00,0x51},
    (void*)((u8*)lbl_801611B4),
    {0x00,0x00,0x00,0x00,0x00,0x58,0x00,0x8D},
    (void*)((u8*)lbl_801611F8),
    {0x00,0x00,0x00,0x00,0x00,0x94,0x00,0xF0},
    (void*)((u8*)lbl_80161210),
    {0x00,0x00,0x00,0x00,0x00,0xF9,0x01,0x3D},
    (void*)((u8*)lbl_8016122C),
    (void*)((u8*)lbl_80161238),
    {0x01,0x50,0x01,0xA0},
    (void*)((u8*)lbl_80161260),
    {0x00,0x00,0x00,0x00,0x01,0xA4,0x01,0xC5},
    (void*)((u8*)lbl_80161284),
    {0x00,0x00,0x00,0x00,0x01,0xCB,0x01,0xFD},
    (void*)((u8*)lbl_80161290),
    {0x00,0x00,0x00,0x00,0x02,0x07,0x02,0x28},
    (void*)((u8*)lbl_801612B8),
    {0x00,0x00,0x00,0x00,0x02,0x32,0x02,0x4A},
    (void*)((u8*)lbl_801612CC),
    {0x00,0x00,0x00,0x00,0x02,0x5C,0x02,0xA6},
    (void*)((u8*)lbl_801612D8),
    {0x00,0x00,0x00,0x00,0x02,0xAA,0x02,0xCF},
    (void*)((u8*)lbl_801612F8),
    {0x00,0x00,0x00,0x00,0x02,0xCF,0x02,0xEA},
    (void*)((u8*)lbl_80161308),
    {0x00,0x00,0x00,0x00,0x02,0xEE,0x03,0x18},
    (void*)((u8*)lbl_8016131C),
    {0x00,0x00,0x00,0x00,0x03,0x28,0x03,0x46},
    (void*)((u8*)lbl_8016132C),
    {0x00,0x00,0x00,0x00,0x03,0x51,0x03,0x85},
    (void*)((u8*)lbl_80161348),
    (void*)((u8*)lbl_8016135C),
    {0x03,0x8D,0x03,0xA3},
    (void*)((u8*)lbl_8029F42C),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    void* p7;
    u8 b8[4];
    void* p9;
    void* p10;
    u8 b11[4];
    void* p12;
    void* p13;
    u8 b14[4];
    void* p15;
    u8 b16[8];
    void* p17;
    u8 b18[8];
    void* p19;
    u8 b20[8];
    void* p21;
    void* p22;
    u8 b23[4];
    void* p24;
    u8 b25[8];
    void* p26;
    u8 b27[8];
    void* p28;
    u8 b29[8];
    void* p30;
    u8 b31[8];
    void* p32;
    void* p33;
    u8 b34[4];
    void* p35;
    u8 b36[8];
    void* p37;
    void* p38;
    u8 b39[4];
    void* p40;
    void* p41;
    u8 b42[4];
    void* p43;
    u8 b44[8];
    void* p45;
    u8 b46[8];
    void* p47;
    u8 b48[8];
    void* p49;
    u8 b50[8];
    void* p51;
    u8 b52[8];
    void* p53;
    void* p54;
    u8 b55[4];
    void* p56;
    u8 b57[8];
    void* p58;
    void* p59;
    u8 b60[4];
    void* p61;
    u8 b62[8];
    void* p63;
    u8 b64[8];
    void* p65;
    u8 b66[8];
    void* p67;
    u8 b68[8];
    void* p69;
    u8 b70[8];
    void* p71;
    u8 b72[8];
    void* p73;
    u8 b74[8];
    void* p75;
    u8 b76[8];
    void* p77;
    u8 b78[8];
    void* p79;
    void* p80;
    u8 b81[4];
    void* p82;
    u8 b83[8];
    void* p84;
    u8 b85[8];
    void* p86;
    u8 b87[8];
    void* p88;
    u8 b89[8];
    void* p90;
    u8 b91[8];
    void* p92;
    u8 b93[8];
    void* p94;
    u8 b95[8];
    void* p96;
    u8 b97[8];
    void* p98;
    void* p99;
} lbl_8025622C = {
    {0x00,0x23,0x00,0x5A},
    (void*)((u8*)lbl_80161374),
    {0x00,0x00,0x00,0x00,0x00,0x62,0x00,0x7F},
    (void*)((u8*)lbl_8015B71C),
    {0x00,0x00,0x00,0x00,0x00,0x84,0x00,0xD8},
    (void*)((u8*)lbl_80161384),
    (void*)((u8*)lbl_8016139C),
    {0x00,0xE8,0x01,0x0C},
    (void*)((u8*)lbl_801613B4),
    (void*)((u8*)lbl_8029F678),
    {0x01,0x25,0x01,0x8F},
    (void*)((u8*)lbl_801613C4),
    (void*)((u8*)lbl_801613E0),
    {0x01,0x93,0x01,0xB1},
    (void*)((u8*)lbl_801613FC),
    {0x00,0x00,0x00,0x00,0x01,0xD0,0x02,0x14},
    (void*)((u8*)lbl_80161408),
    {0x00,0x00,0x00,0x00,0x02,0x1F,0x02,0x45},
    (void*)((u8*)lbl_80161428),
    {0x00,0x00,0x00,0x00,0x02,0x50,0x02,0xB2},
    (void*)((u8*)lbl_80161434),
    (void*)((u8*)lbl_80161454),
    {0x02,0xD2,0x02,0xFC},
    (void*)((u8*)lbl_80161464),
    {0x00,0x00,0x00,0x00,0x03,0x02,0x03,0x22},
    (void*)((u8*)lbl_8029F680),
    {0x00,0x00,0x00,0x00,0x03,0x9F,0x03,0xCC},
    (void*)((u8*)lbl_8016147C),
    {0x00,0x00,0x00,0x00,0x04,0x4E,0x04,0x86},
    (void*)((u8*)lbl_80161488),
    {0x00,0x00,0x00,0x00,0x04,0x95,0x05,0x04},
    (void*)((u8*)lbl_8016149C),
    (void*)((u8*)lbl_801614AC),
    {0x05,0x13,0x05,0x34},
    (void*)((u8*)lbl_801614CC),
    {0x00,0x00,0x00,0x00,0x05,0x46,0x05,0xB6},
    (void*)((u8*)lbl_801614DC),
    (void*)((u8*)lbl_801614F8),
    {0x06,0x15,0x06,0x5F},
    (void*)((u8*)lbl_8029F688),
    (void*)((u8*)lbl_80161518),
    {0x06,0x69,0x06,0xFD},
    (void*)((u8*)lbl_8016153C),
    {0x00,0x00,0x00,0x00,0x07,0xCC,0x08,0x08},
    (void*)((u8*)lbl_80161548),
    {0x00,0x00,0x00,0x00,0x08,0x1F,0x08,0x39},
    (void*)((u8*)lbl_8029F68C),
    {0x00,0x00,0x00,0x00,0x08,0x4F,0x08,0x85},
    (void*)((u8*)lbl_80161568),
    {0x00,0x00,0x00,0x00,0x08,0x9C,0x08,0xD5},
    (void*)((u8*)lbl_80161580),
    {0x00,0x00,0x00,0x00,0x08,0xE0,0x09,0x1E},
    (void*)((u8*)lbl_8016158C),
    (void*)((u8*)lbl_801615A4),
    {0x09,0x1E,0x09,0x69},
    (void*)((u8*)lbl_801615BC),
    {0x00,0x00,0x00,0x00,0x09,0x85,0x09,0xF3},
    (void*)((u8*)lbl_801615E4),
    (void*)((u8*)lbl_801615F8),
    {0x0A,0x00,0x0A,0x38},
    (void*)((u8*)lbl_80161620),
    {0x00,0x00,0x00,0x00,0x0A,0x3E,0x0A,0x70},
    (void*)((u8*)lbl_8016163C),
    {0x00,0x00,0x00,0x00,0x0A,0xA5,0x0A,0xCA},
    (void*)((u8*)lbl_80161650),
    {0x00,0x00,0x00,0x00,0x0A,0xD0,0x0A,0xEE},
    (void*)((u8*)lbl_80161660),
    {0x00,0x00,0x00,0x00,0x0A,0xF1,0x0B,0x1B},
    (void*)((u8*)lbl_8016166C),
    {0x00,0x00,0x00,0x00,0x0B,0x22,0x0B,0x4F},
    (void*)((u8*)lbl_80161680),
    {0x00,0x00,0x00,0x00,0x0B,0x82,0x0B,0x9D},
    (void*)((u8*)lbl_8029F694),
    {0x00,0x00,0x00,0x00,0x0B,0xAF,0x0B,0xD4},
    (void*)((u8*)lbl_8016169C),
    {0x00,0x00,0x00,0x00,0x0B,0xDC,0x0B,0xFE},
    (void*)((u8*)lbl_801616B4),
    {0x00,0x00,0x00,0x00,0x0C,0x0D,0x0C,0x42},
    (void*)((u8*)lbl_801616C4),
    (void*)((u8*)lbl_801616D4),
    {0x0C,0x48,0x0C,0x76},
    (void*)((u8*)lbl_801616F0),
    {0x00,0x00,0x00,0x00,0x0C,0x8A,0x0C,0xAC},
    (void*)((u8*)lbl_80161708),
    {0x00,0x00,0x00,0x00,0x0C,0xB2,0x0C,0xDF},
    (void*)((u8*)lbl_8029F69C),
    {0x00,0x00,0x00,0x00,0x0D,0x11,0x0D,0x4C},
    (void*)((u8*)lbl_8016171C),
    {0x00,0x00,0x00,0x00,0x0D,0x50,0x0D,0x91},
    (void*)((u8*)lbl_80161738),
    {0x00,0x00,0x00,0x00,0x0D,0x99,0x0D,0xD1},
    (void*)((u8*)lbl_8016174C),
    {0x00,0x00,0x00,0x00,0x0D,0xE6,0x0E,0x16},
    (void*)((u8*)lbl_80161764),
    {0x00,0x00,0x00,0x00,0x0E,0x32,0x0E,0x63},
    (void*)((u8*)lbl_80161778),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    u8 b7[8];
    void* p8;
    u8 b9[8];
    void* p10;
    u8 b11[8];
    void* p12;
    u8 b13[8];
    void* p14;
    u8 b15[8];
    void* p16;
    u8 b17[8];
    void* p18;
    u8 b19[8];
    void* p20;
    void* p21;
} lbl_8025643C = {
    {0x01,0x39,0x01,0x4D},
    (void*)((u8*)lbl_8029F45C),
    {0x00,0x00,0x00,0x00,0x01,0x9B,0x01,0xB1},
    (void*)((u8*)lbl_8029F618),
    {0x00,0x00,0x00,0x00,0x01,0xC8,0x01,0xF7},
    (void*)((u8*)lbl_80161790),
    {0x00,0x00,0x00,0x00,0x02,0x17,0x02,0x28},
    (void*)((u8*)lbl_8029F6A4),
    {0x00,0x00,0x00,0x00,0x02,0x3F,0x02,0x90},
    (void*)((u8*)lbl_801617AC),
    {0x00,0x00,0x00,0x00,0x02,0xB0,0x02,0xCA},
    (void*)((u8*)lbl_8029F6AC),
    {0x00,0x00,0x00,0x00,0x02,0xE8,0x03,0x1B},
    (void*)((u8*)lbl_801617C8),
    {0x00,0x00,0x00,0x00,0x03,0x53,0x03,0x70},
    (void*)((u8*)lbl_801617EC),
    {0x00,0x00,0x00,0x00,0x03,0x99,0x03,0xCC},
    (void*)((u8*)lbl_801617F8),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    void* p5;
    u8 b6[4];
    void* p7;
    u8 b8[8];
    void* p9;
    u8 b10[8];
    void* p11;
    u8 b12[8];
    void* p13;
    u8 b14[8];
    void* p15;
    u8 b16[8];
    void* p17;
    u8 b18[8];
    void* p19;
    u8 b20[8];
    void* p21;
    u8 b22[8];
    void* p23;
    void* p24;
} lbl_802564B4 = {
    {0x01,0x3D,0x01,0x54},
    (void*)((u8*)lbl_8029F45C),
    {0x00,0x00,0x00,0x00,0x01,0xA3,0x01,0xF7},
    (void*)((u8*)lbl_80161808),
    (void*)((u8*)lbl_80161814),
    {0x02,0x70,0x02,0xA5},
    (void*)((u8*)lbl_80161830),
    {0x00,0x00,0x00,0x00,0x02,0xB4,0x02,0xD1},
    (void*)((u8*)lbl_80161848),
    {0x00,0x00,0x00,0x00,0x02,0xE1,0x03,0x08},
    (void*)((u8*)lbl_8016185C),
    {0x00,0x00,0x00,0x00,0x03,0xC8,0x03,0xDE},
    (void*)((u8*)lbl_8029F688),
    {0x00,0x00,0x00,0x00,0x04,0x07,0x04,0x26},
    (void*)((u8*)lbl_8016186C),
    {0x00,0x00,0x00,0x00,0x04,0x4A,0x04,0x77},
    (void*)((u8*)lbl_8016187C),
    {0x00,0x00,0x00,0x00,0x04,0x87,0x04,0xA6},
    (void*)((u8*)lbl_80161890),
    {0x00,0x00,0x00,0x00,0x04,0xCF,0x04,0xED},
    (void*)((u8*)lbl_8016189C),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    u8 b7[8];
    void* p8;
    void* p9;
    u8 b10[4];
    void* p11;
    void* p12;
    u8 b13[4];
    void* p14;
    void* p15;
    u8 b16[4];
    void* p17;
    u8 b18[8];
    void* p19;
    void* p20;
    u8 b21[4];
    void* p22;
    u8 b23[8];
    void* p24;
    u8 b25[8];
    void* p26;
    u8 b27[8];
    void* p28;
    u8 b29[8];
    void* p30;
    void* p31;
    u8 b32[4];
    void* p33;
    void* p34;
} lbl_80256538 = {
    {0x01,0x89,0x01,0xBD},
    (void*)((u8*)lbl_801618A8),
    {0x00,0x00,0x00,0x00,0x01,0xDE,0x01,0xFE},
    (void*)((u8*)lbl_801618C4),
    {0x00,0x00,0x00,0x00,0x02,0x20,0x02,0x39},
    (void*)((u8*)lbl_8029F618),
    {0x00,0x00,0x00,0x00,0x02,0x85,0x02,0xC2},
    (void*)((u8*)lbl_801618DC),
    (void*)((u8*)lbl_801618F8),
    {0x02,0xDD,0x03,0x11},
    (void*)((u8*)lbl_80161904),
    (void*)((u8*)lbl_8016191C),
    {0x03,0x1B,0x03,0x90},
    (void*)((u8*)lbl_80161930),
    (void*)((u8*)lbl_80161958),
    {0x03,0xA3,0x03,0xD3},
    (void*)((u8*)lbl_80161970),
    {0x00,0x00,0x00,0x00,0x03,0xE4,0x04,0x1B},
    (void*)((u8*)lbl_80161988),
    (void*)((u8*)lbl_801619A8),
    {0x04,0x1B,0x04,0x43},
    (void*)((u8*)lbl_801619B8),
    {0x00,0x00,0x00,0x00,0x04,0x58,0x04,0x8B},
    (void*)((u8*)lbl_801619CC),
    {0x00,0x00,0x00,0x00,0x04,0x8F,0x04,0xC6},
    (void*)((u8*)lbl_801619E0),
    {0x00,0x00,0x00,0x00,0x04,0xF6,0x05,0x38},
    (void*)((u8*)lbl_80161A04),
    {0x00,0x00,0x00,0x00,0x05,0x87,0x05,0xD0},
    (void*)((u8*)lbl_8029F6B4),
    (void*)((u8*)lbl_80161A10),
    {0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    u8 b7[8];
    void* p8;
    void* p9;
    u8 b10[4];
    void* p11;
    u8 b12[8];
    void* p13;
    u8 b14[8];
    void* p15;
    u8 b16[8];
    void* p17;
    void* p18;
    u8 b19[4];
    void* p20;
    u8 b21[8];
    void* p22;
    u8 b23[8];
    void* p24;
    u8 b25[8];
    void* p26;
    void* p27;
} lbl_802565E0 = {
    {0x01,0x43,0x01,0x62},
    (void*)((u8*)lbl_8029F6BC),
    {0x00,0x00,0x00,0x00,0x01,0x7B,0x01,0x98},
    (void*)((u8*)lbl_801618C4),
    {0x00,0x00,0x00,0x00,0x01,0x9B,0x01,0xCB},
    (void*)((u8*)lbl_80161A30),
    {0x00,0x00,0x00,0x00,0x02,0x13,0x02,0x59},
    (void*)((u8*)lbl_80161A44),
    (void*)((u8*)lbl_80161A58),
    {0x02,0x67,0x02,0xA4},
    (void*)((u8*)lbl_80161A70),
    {0x00,0x00,0x00,0x00,0x02,0xAF,0x02,0xE5},
    (void*)((u8*)lbl_80161A84),
    {0x00,0x00,0x00,0x00,0x03,0x00,0x03,0x45},
    (void*)((u8*)lbl_80161AA4),
    {0x00,0x00,0x00,0x00,0x03,0x4C,0x03,0x9D},
    (void*)((u8*)lbl_80161AB4),
    (void*)((u8*)lbl_80161ACC),
    {0x03,0xBC,0x03,0xE1},
    (void*)((u8*)lbl_80161AD8),
    {0x00,0x00,0x00,0x00,0x04,0x1F,0x04,0x45},
    (void*)((u8*)lbl_80161AEC),
    {0x00,0x00,0x00,0x00,0x04,0x48,0x04,0x88},
    (void*)((u8*)lbl_80161B04),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    u8 b7[8];
    void* p8;
    u8 b9[8];
    void* p10;
    u8 b11[8];
    void* p12;
    u8 b13[8];
    void* p14;
    u8 b15[8];
    void* p16;
    u8 b17[8];
    void* p18;
    u8 b19[8];
    void* p20;
    void* p21;
} lbl_80256670 = {
    {0x01,0x36,0x01,0x4F},
    (void*)((u8*)lbl_8029F45C),
    {0x00,0x00,0x00,0x00,0x01,0x68,0x01,0xA0},
    (void*)((u8*)lbl_80161B24),
    {0x00,0x00,0x00,0x00,0x01,0xB3,0x01,0xCF},
    (void*)((u8*)lbl_8029F6C4),
    {0x00,0x00,0x00,0x00,0x01,0xD8,0x02,0x1D},
    (void*)((u8*)lbl_80161B38),
    {0x00,0x00,0x00,0x00,0x02,0x39,0x02,0x73},
    (void*)((u8*)lbl_80161B5C),
    {0x00,0x00,0x00,0x00,0x02,0x95,0x02,0xAD},
    (void*)((u8*)lbl_8029F6CC),
    {0x00,0x00,0x00,0x00,0x02,0xBE,0x02,0xF8},
    (void*)((u8*)lbl_80161B7C),
    {0x00,0x00,0x00,0x00,0x03,0x4A,0x03,0x8A},
    (void*)((u8*)lbl_80161B8C),
    {0x00,0x00,0x00,0x00,0x04,0x54,0x04,0x84},
    (void*)((u8*)lbl_80161BA0),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    void* p7;
    u8 b8[4];
    void* p9;
    u8 b10[8];
    void* p11;
    u8 b12[8];
    void* p13;
    u8 b14[8];
    void* p15;
    u8 b16[8];
    void* p17;
    void* p18;
    u8 b19[4];
    void* p20;
    void* p21;
    u8 b22[4];
    void* p23;
    void* p24;
    u8 b25[4];
    void* p26;
    u8 b27[8];
    void* p28;
    u8 b29[8];
    void* p30;
    void* p31;
    u8 b32[4];
    void* p33;
    u8 b34[8];
    void* p35;
    u8 b36[8];
    void* p37;
    void* p38;
} lbl_802566E8 = {
    {0x01,0x39,0x01,0x51},
    (void*)((u8*)lbl_8029F45C),
    {0x00,0x00,0x00,0x00,0x01,0x74,0x01,0x99},
    (void*)((u8*)lbl_80161BC4),
    {0x00,0x00,0x00,0x00,0x01,0xAB,0x01,0xEF},
    (void*)((u8*)lbl_8029F6D0),
    (void*)((u8*)lbl_80161BD4),
    {0x01,0xF9,0x02,0x10},
    (void*)((u8*)lbl_8029F63C),
    {0x00,0x00,0x00,0x00,0x02,0x21,0x02,0x3C},
    (void*)((u8*)lbl_80161BF4),
    {0x00,0x00,0x00,0x00,0x02,0x3F,0x02,0x54},
    (void*)((u8*)lbl_8029F6CC),
    {0x00,0x00,0x00,0x00,0x02,0x57,0x02,0x90},
    (void*)((u8*)lbl_80161C04),
    {0x00,0x00,0x00,0x00,0x02,0x90,0x02,0xED},
    (void*)((u8*)lbl_80161C2C),
    (void*)((u8*)lbl_80161C54),
    {0x02,0xF0,0x03,0x5C},
    (void*)((u8*)lbl_80161C6C),
    (void*)((u8*)lbl_80161C8C),
    {0x03,0x65,0x03,0xBA},
    (void*)((u8*)lbl_80161CA4),
    (void*)((u8*)lbl_80161CBC),
    {0x03,0xCE,0x04,0x0C},
    (void*)((u8*)lbl_80161CDC),
    {0x00,0x00,0x00,0x00,0x04,0x17,0x04,0x39},
    (void*)((u8*)lbl_80161CF4),
    {0x00,0x00,0x00,0x00,0x04,0x51,0x04,0x70},
    (void*)((u8*)lbl_8029F6D8),
    (void*)((u8*)lbl_80161D0C),
    {0x04,0x9B,0x04,0xBB},
    (void*)((u8*)lbl_80161D18),
    {0x00,0x00,0x00,0x00,0x04,0xBE,0x04,0xE6},
    (void*)((u8*)lbl_80161D24),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    u8 b7[8];
    void* p8;
    u8 b9[8];
    void* p10;
    u8 b11[8];
    void* p12;
    u8 b13[8];
    void* p14;
    void* p15;
} lbl_802567A8 = {
    {0x01,0x45,0x01,0x5E},
    (void*)((u8*)lbl_8029F6CC),
    {0x00,0x00,0x00,0x00,0x01,0x81,0x01,0xA2},
    (void*)((u8*)lbl_80161D3C),
    {0x00,0x00,0x00,0x00,0x01,0xA5,0x01,0xCD},
    (void*)((u8*)lbl_80161D54),
    {0x00,0x00,0x00,0x00,0x01,0xEF,0x02,0x0C},
    (void*)((u8*)lbl_8029F6E0),
    {0x00,0x00,0x00,0x00,0x02,0x5C,0x02,0x80},
    (void*)((u8*)lbl_80161D64),
    {0x00,0x00,0x00,0x00,0x02,0x93,0x02,0xAF},
    (void*)((u8*)lbl_80161D78),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    u8 b7[8];
    void* p8;
    u8 b9[8];
    void* p10;
    u8 b11[8];
    void* p12;
    void* p13;
} lbl_802567FC = {
    {0x01,0x46,0x01,0x63},
    (void*)((u8*)lbl_8029F6E0),
    {0x00,0x00,0x00,0x00,0x01,0x82,0x01,0xAA},
    (void*)((u8*)lbl_80161D3C),
    {0x00,0x00,0x00,0x00,0x01,0xC8,0x02,0x11},
    (void*)((u8*)lbl_80161D88),
    {0x00,0x00,0x00,0x00,0x02,0x3A,0x02,0x5B},
    (void*)((u8*)lbl_8029F660),
    {0x00,0x00,0x00,0x00,0x02,0x68,0x02,0xC0},
    (void*)((u8*)lbl_80161DAC),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    void* p5;
    u8 b6[4];
    void* p7;
    void* p8;
    u8 b9[4];
    void* p10;
    u8 b11[8];
    void* p12;
    u8 b13[8];
    void* p14;
    u8 b15[8];
    void* p16;
    void* p17;
    u8 b18[4];
    void* p19;
    void* p20;
} lbl_80256844 = {
    {0x02,0x26,0x02,0x47},
    (void*)((u8*)lbl_80161DC8),
    {0x00,0x00,0x00,0x00,0x02,0x50,0x02,0x91},
    (void*)((u8*)lbl_80161DD4),
    (void*)((u8*)lbl_80161DE0),
    {0x02,0xB6,0x02,0xE8},
    (void*)((u8*)lbl_80161DFC),
    (void*)((u8*)lbl_80161E0C),
    {0x02,0xFC,0x03,0x21},
    (void*)((u8*)lbl_80161E24),
    {0x00,0x00,0x00,0x00,0x03,0x64,0x03,0x8A},
    (void*)((u8*)lbl_80161E34),
    {0x00,0x00,0x00,0x00,0x03,0x8E,0x03,0xB3},
    (void*)((u8*)lbl_80161E44),
    {0x00,0x00,0x00,0x00,0x03,0xC0,0x03,0xE4},
    (void*)((u8*)lbl_8029F6E8),
    (void*)((u8*)lbl_80161E60),
    {0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    void* p7;
    u8 b8[4];
    void* p9;
    u8 b10[8];
    void* p11;
    u8 b12[8];
    void* p13;
    u8 b14[8];
    void* p15;
    u8 b16[8];
    void* p17;
    void* p18;
    u8 b19[4];
    void* p20;
    void* p21;
    u8 b22[4];
    void* p23;
    void* p24;
    u8 b25[4];
    void* p26;
    u8 b27[8];
    void* p28;
    u8 b29[8];
    void* p30;
    void* p31;
} lbl_802568A4 = {
    {0x01,0x59,0x01,0x73},
    (void*)((u8*)lbl_8029F45C),
    {0x00,0x00,0x00,0x00,0x02,0x34,0x02,0x62},
    (void*)((u8*)lbl_80161E7C),
    {0x00,0x00,0x00,0x00,0x02,0x76,0x02,0xD0},
    (void*)((u8*)lbl_80161E94),
    (void*)((u8*)lbl_80161EA0),
    {0x02,0xEC,0x03,0x24},
    (void*)((u8*)lbl_80161EC0),
    {0x00,0x00,0x00,0x00,0x03,0x2D,0x03,0x57},
    (void*)((u8*)lbl_80161ED8),
    {0x00,0x00,0x00,0x00,0x03,0x6A,0x03,0xAD},
    (void*)((u8*)lbl_80161EEC),
    {0x00,0x00,0x00,0x00,0x03,0xE3,0x04,0x08},
    (void*)((u8*)lbl_8029F45C),
    {0x00,0x00,0x00,0x00,0x04,0x13,0x04,0x6A},
    (void*)((u8*)lbl_80161F04),
    (void*)((u8*)lbl_80161F14),
    {0x04,0x78,0x04,0xCD},
    (void*)((u8*)lbl_80161F2C),
    (void*)((u8*)lbl_80161F44),
    {0x05,0x15,0x05,0x61},
    (void*)((u8*)lbl_80161F54),
    (void*)((u8*)lbl_80161F60),
    {0x05,0x67,0x05,0x97},
    (void*)((u8*)lbl_80161F84),
    {0x00,0x00,0x00,0x00,0x05,0xA1,0x05,0xD3},
    (void*)((u8*)lbl_80161F9C),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    u8 b7[8];
    void* p8;
    u8 b9[8];
    void* p10;
    u8 b11[8];
    void* p12;
    u8 b13[8];
    void* p14;
    u8 b15[8];
    void* p16;
    u8 b17[8];
    void* p18;
    u8 b19[8];
    void* p20;
    u8 b21[8];
    void* p22;
    void* p23;
    u8 b24[4];
    void* p25;
    u8 b26[8];
    void* p27;
    void* p28;
    u8 b29[4];
    void* p30;
    u8 b31[8];
    void* p32;
    void* p33;
    u8 b34[4];
    void* p35;
    u8 b36[8];
    void* p37;
    u8 b38[8];
    void* p39;
    u8 b40[8];
    void* p41;
    u8 b42[8];
    void* p43;
    u8 b44[8];
    void* p45;
    void* p46;
} lbl_80256940 = {
    {0x01,0x4A,0x01,0x63},
    (void*)((u8*)lbl_8029F45C),
    {0x00,0x00,0x00,0x00,0x01,0x9B,0x01,0xE0},
    (void*)((u8*)lbl_80161FB8),
    {0x00,0x00,0x00,0x00,0x01,0xEC,0x02,0x15},
    (void*)((u8*)lbl_8029F6F0),
    {0x00,0x00,0x00,0x00,0x02,0x1F,0x02,0x59},
    (void*)((u8*)lbl_80161FD8),
    {0x00,0x00,0x00,0x00,0x02,0x7F,0x02,0xA2},
    (void*)((u8*)lbl_80162000),
    {0x00,0x00,0x00,0x00,0x02,0xA4,0x02,0xBE},
    (void*)((u8*)lbl_8029F6F8),
    {0x00,0x00,0x00,0x00,0x02,0xC6,0x02,0xFA},
    (void*)((u8*)lbl_80162010),
    {0x00,0x00,0x00,0x00,0x03,0x00,0x03,0x32},
    (void*)((u8*)lbl_80162034),
    {0x00,0x00,0x00,0x00,0x03,0x3C,0x03,0x7B},
    (void*)((u8*)lbl_80162044),
    {0x00,0x00,0x00,0x00,0x03,0x7F,0x03,0xB1},
    (void*)((u8*)lbl_80162064),
    {0x00,0x00,0x00,0x00,0x03,0xBC,0x04,0x25},
    (void*)((u8*)lbl_8016208C),
    (void*)((u8*)lbl_801620B4),
    {0x04,0x2A,0x04,0x54},
    (void*)((u8*)lbl_801620CC),
    {0x00,0x00,0x00,0x00,0x04,0x6A,0x04,0xB0},
    (void*)((u8*)lbl_801620E8),
    (void*)((u8*)lbl_80162108),
    {0x04,0xB9,0x05,0x0A},
    (void*)((u8*)lbl_80162128),
    {0x00,0x00,0x00,0x00,0x05,0x23,0x05,0x75},
    (void*)((u8*)lbl_80162140),
    (void*)((u8*)lbl_80162158),
    {0x05,0x79,0x05,0xA5},
    (void*)((u8*)lbl_80162174),
    {0x00,0x00,0x00,0x00,0x05,0xC4,0x06,0x12},
    (void*)((u8*)lbl_80162194),
    {0x00,0x00,0x00,0x00,0x06,0x15,0x06,0x2E},
    (void*)((u8*)lbl_8029F618),
    {0x00,0x00,0x00,0x00,0x06,0xBB,0x06,0xF0},
    (void*)((u8*)lbl_801621B8),
    {0x00,0x00,0x00,0x00,0x07,0x0E,0x07,0x53},
    (void*)((u8*)lbl_801621CC),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    void* p5;
    u8 b6[4];
    void* p7;
    void* p8;
    u8 b9[4];
    void* p10;
    u8 b11[8];
    void* p12;
    void* p13;
    u8 b14[4];
    void* p15;
    void* p16;
    u8 b17[4];
    void* p18;
    u8 b19[8];
    void* p20;
    u8 b21[8];
    void* p22;
    void* p23;
    u8 b24[4];
    void* p25;
    u8 b26[8];
    void* p27;
    u8 b28[8];
    void* p29;
    u8 b30[8];
    void* p31;
    void* p32;
} lbl_80256A3C = {
    {0x01,0x56,0x01,0x75},
    (void*)((u8*)lbl_801621EC),
    {0x00,0x00,0x00,0x00,0x01,0x7D,0x01,0xC4},
    (void*)((u8*)lbl_801621F8),
    (void*)((u8*)lbl_80162214),
    {0x01,0xD4,0x02,0x2D},
    (void*)((u8*)lbl_80162228),
    (void*)((u8*)lbl_80162248),
    {0x02,0x32,0x02,0x66},
    (void*)((u8*)lbl_80162270),
    {0x00,0x00,0x00,0x00,0x02,0x6A,0x02,0xB3},
    (void*)((u8*)lbl_80162290),
    (void*)((u8*)lbl_801622A4),
    {0x02,0xC4,0x03,0x2C},
    (void*)((u8*)lbl_801622C4),
    (void*)((u8*)lbl_801622E8),
    {0x03,0x30,0x03,0x5D},
    (void*)((u8*)lbl_80162300),
    {0x00,0x00,0x00,0x00,0x03,0x60,0x03,0xB3},
    (void*)((u8*)lbl_8016231C),
    {0x00,0x00,0x00,0x00,0x04,0x19,0x04,0x50},
    (void*)((u8*)lbl_8016233C),
    (void*)((u8*)lbl_80162358),
    {0x04,0x5F,0x04,0x77},
    (void*)((u8*)lbl_8029F618),
    {0x00,0x00,0x00,0x00,0x04,0xEB,0x05,0x12},
    (void*)((u8*)lbl_8016237C),
    {0x00,0x00,0x00,0x00,0x05,0x1E,0x05,0x41},
    (void*)((u8*)lbl_80162390),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    u8 b7[8];
    void* p8;
    u8 b9[8];
    void* p10;
    void* p11;
    u8 b12[4];
    void* p13;
    void* p14;
} lbl_80256AD8 = {
    {0x01,0x35,0x01,0x53},
    (void*)((u8*)lbl_8029F618),
    {0x00,0x00,0x00,0x00,0x02,0x52,0x02,0x8B},
    (void*)((u8*)lbl_801623A0),
    {0x00,0x00,0x00,0x00,0x02,0xEA,0x03,0x01},
    (void*)((u8*)lbl_8029F700),
    {0x00,0x00,0x00,0x00,0x03,0x6F,0x03,0xAC},
    (void*)((u8*)lbl_801623B8),
    {0x00,0x00,0x00,0x00,0x05,0x43,0x05,0x8A},
    (void*)((u8*)lbl_801623D0),
    (void*)((u8*)lbl_801623E8),
    {0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    void* p7;
    u8 b8[4];
    void* p9;
    u8 b10[8];
    void* p11;
    u8 b12[8];
    void* p13;
    void* p14;
} lbl_80256B20 = {
    {0x01,0x35,0x01,0x50},
    (void*)((u8*)lbl_8029F618),
    {0x00,0x00,0x00,0x00,0x01,0xE0,0x02,0x1C},
    (void*)((u8*)lbl_80162404),
    {0x00,0x00,0x00,0x00,0x02,0x1C,0x02,0x89},
    (void*)((u8*)lbl_80162424),
    (void*)((u8*)lbl_80162444),
    {0x02,0xD0,0x02,0xF8},
    (void*)((u8*)lbl_8016245C),
    {0x00,0x00,0x00,0x00,0x04,0xFC,0x05,0x3C},
    (void*)((u8*)lbl_80162470),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    void* p3;
    u8 b4[4];
    void* p5;
    u8 b6[8];
    void* p7;
    void* p8;
    u8 b9[4];
    void* p10;
    void* p11;
    u8 b12[4];
    void* p13;
    u8 b14[8];
    void* p15;
    u8 b16[8];
    void* p17;
    u8 b18[8];
    void* p19;
    u8 b20[8];
    void* p21;
    void* p22;
    u8 b23[4];
    void* p24;
    u8 b25[8];
    void* p26;
    u8 b27[8];
    void* p28;
    u8 b29[8];
    void* p30;
    u8 b31[8];
    void* p32;
    u8 b33[8];
    void* p34;
    u8 b35[8];
    void* p36;
    void* p37;
    u8 b38[4];
    void* p39;
    u8 b40[8];
    void* p41;
    u8 b42[8];
    void* p43;
    u8 b44[8];
    void* p45;
    void* p46;
    u8 b47[4];
    void* p48;
    u8 b49[8];
    void* p50;
    u8 b51[8];
    void* p52;
    u8 b53[8];
    void* p54;
    void* p55;
    u8 b56[4];
    void* p57;
    void* p58;
    u8 b59[4];
    void* p60;
    u8 b61[8];
    void* p62;
    void* p63;
    u8 b64[4];
    void* p65;
    u8 b66[8];
    void* p67;
    u8 b68[8];
    void* p69;
    u8 b70[8];
    void* p71;
    u8 b72[8];
    void* p73;
    u8 b74[8];
    void* p75;
    u8 b76[8];
    void* p77;
    void* p78;
} lbl_80256B68 = {
    {0x00,0x46,0x00,0x98},
    (void*)((u8*)lbl_80162494),
    (void*)((u8*)lbl_801624A4),
    {0x00,0xAF,0x00,0xF3},
    (void*)((u8*)lbl_801624C0),
    {0x00,0x00,0x00,0x00,0x01,0x02,0x01,0x79},
    (void*)((u8*)lbl_801624DC),
    (void*)((u8*)lbl_801624F8),
    {0x01,0x9A,0x02,0x08},
    (void*)((u8*)lbl_80162518),
    (void*)((u8*)lbl_8016252C),
    {0x02,0x2D,0x02,0x5C},
    (void*)((u8*)lbl_80162540),
    {0x00,0x00,0x00,0x00,0x02,0x5F,0x02,0x91},
    (void*)((u8*)lbl_80162554),
    {0x00,0x00,0x00,0x00,0x02,0xA7,0x02,0xE3},
    (void*)((u8*)lbl_8016256C),
    {0x00,0x00,0x00,0x00,0x02,0xEC,0x03,0x1C},
    (void*)((u8*)lbl_80162590),
    {0x00,0x00,0x00,0x00,0x03,0x34,0x03,0xA1},
    (void*)((u8*)lbl_801625AC),
    (void*)((u8*)lbl_801625D0),
    {0x03,0xA8,0x03,0xCE},
    (void*)((u8*)lbl_801625EC),
    {0x00,0x00,0x00,0x00,0x03,0xEA,0x04,0x21},
    (void*)((u8*)lbl_80162608),
    {0x00,0x00,0x00,0x00,0x04,0x2D,0x04,0x4F},
    (void*)((u8*)lbl_80162614),
    {0x00,0x00,0x00,0x00,0x04,0x53,0x04,0x68},
    (void*)((u8*)lbl_8029F6CC),
    {0x00,0x00,0x00,0x00,0x04,0x74,0x04,0xA5},
    (void*)((u8*)lbl_80162624),
    {0x00,0x00,0x00,0x00,0x05,0xB2,0x05,0xD3},
    (void*)((u8*)lbl_8029F688),
    {0x00,0x00,0x00,0x00,0x05,0xE8,0x06,0x39},
    (void*)((u8*)lbl_80162638),
    (void*)((u8*)lbl_80162654),
    {0x06,0x45,0x06,0x85},
    (void*)((u8*)lbl_80162678),
    {0x00,0x00,0x00,0x00,0x06,0x8B,0x06,0xB5},
    (void*)((u8*)lbl_80162694),
    {0x00,0x00,0x00,0x00,0x07,0x11,0x07,0x35},
    (void*)((u8*)lbl_801626B4),
    {0x00,0x00,0x00,0x00,0x07,0x41,0x07,0x92},
    (void*)((u8*)lbl_801626C8),
    (void*)((u8*)lbl_801626E0),
    {0x07,0xC3,0x07,0xDA},
    (void*)((u8*)lbl_8029F704),
    {0x00,0x00,0x00,0x00,0x08,0x43,0x08,0x76},
    (void*)((u8*)lbl_80162700),
    {0x00,0x00,0x00,0x00,0x08,0x8B,0x08,0xBA},
    (void*)((u8*)lbl_80162714),
    {0x00,0x00,0x00,0x00,0x08,0xCE,0x09,0x15},
    (void*)((u8*)lbl_80162724),
    (void*)((u8*)lbl_8016274C),
    {0x09,0x1D,0x09,0xB3},
    (void*)((u8*)lbl_80162764),
    (void*)((u8*)lbl_80162788),
    {0x09,0xB4,0x09,0xE6},
    (void*)((u8*)lbl_801627A0),
    {0x00,0x00,0x00,0x00,0x09,0xF6,0x0A,0x51},
    (void*)((u8*)lbl_801627C0),
    (void*)((u8*)lbl_801627E0),
    {0x0A,0x5D,0x0A,0xC0},
    (void*)((u8*)lbl_801627FC),
    {0x00,0x00,0x00,0x00,0x0A,0xC8,0x0A,0xE8},
    (void*)((u8*)lbl_8029F70C),
    {0x00,0x00,0x00,0x00,0x0B,0x14,0x0B,0x3A},
    (void*)((u8*)lbl_80162824),
    {0x00,0x00,0x00,0x00,0x0B,0x5B,0x0B,0x7A},
    (void*)((u8*)lbl_8029F6E0),
    {0x00,0x00,0x00,0x00,0x0B,0x92,0x0B,0xB5},
    (void*)((u8*)lbl_80162830),
    {0x00,0x00,0x00,0x00,0x0B,0xBE,0x0B,0xD9},
    (void*)((u8*)lbl_8029F6CC),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    void* p7;
    u8 b8[4];
    void* p9;
    u8 b10[8];
    void* p11;
    u8 b12[8];
    void* p13;
    u8 b14[8];
    void* p15;
    u8 b16[8];
    void* p17;
    void* p18;
    u8 b19[4];
    void* p20;
    u8 b21[8];
    void* p22;
    void* p23;
    u8 b24[4];
    void* p25;
    u8 b26[8];
    void* p27;
    void* p28;
    u8 b29[4];
    void* p30;
    u8 b31[8];
    void* p32;
    void* p33;
    u8 b34[4];
    void* p35;
    void* p36;
    u8 b37[4];
    void* p38;
    void* p39;
    u8 b40[4];
    void* p41;
    void* p42;
    u8 b43[4];
    void* p44;
    void* p45;
    u8 b46[4];
    void* p47;
    u8 b48[8];
    void* p49;
    void* p50;
    u8 b51[4];
    void* p52;
    u8 b53[8];
    void* p54;
    u8 b55[8];
    void* p56;
    u8 b57[8];
    void* p58;
    void* p59;
    u8 b60[4];
    void* p61;
    u8 b62[8];
    void* p63;
    u8 b64[8];
    void* p65;
    void* p66;
    u8 b67[4];
    void* p68;
    u8 b69[8];
    void* p70;
    void* p71;
    u8 b72[4];
    void* p73;
    void* p74;
    u8 b75[4];
    void* p76;
    u8 b77[8];
    void* p78;
    u8 b79[8];
    void* p80;
    u8 b81[8];
    void* p82;
    u8 b83[8];
    void* p84;
    void* p85;
} lbl_80256D00 = {
    {0x00,0x3A,0x00,0x52},
    (void*)((u8*)lbl_8029F670),
    {0x00,0x00,0x00,0x00,0x00,0x6F,0x00,0x97},
    (void*)((u8*)lbl_8029F714),
    {0x00,0x00,0x00,0x00,0x00,0xC6,0x01,0x21},
    (void*)((u8*)lbl_8016283C),
    (void*)((u8*)lbl_80162854),
    {0x01,0x2F,0x01,0x62},
    (void*)((u8*)lbl_80162860),
    {0x00,0x00,0x00,0x00,0x01,0x84,0x01,0xD7},
    (void*)((u8*)lbl_8016287C),
    {0x00,0x00,0x00,0x00,0x01,0xFB,0x02,0x28},
    (void*)((u8*)lbl_80162898),
    {0x00,0x00,0x00,0x00,0x02,0x31,0x02,0x57},
    (void*)((u8*)lbl_801628A4),
    {0x00,0x00,0x00,0x00,0x02,0x73,0x02,0xE4},
    (void*)((u8*)lbl_801628B4),
    (void*)((u8*)lbl_801628C8),
    {0x02,0xEC,0x03,0x15},
    (void*)((u8*)lbl_801628E4),
    {0x00,0x00,0x00,0x00,0x03,0x25,0x03,0x75},
    (void*)((u8*)lbl_801628F4),
    (void*)((u8*)lbl_80162910),
    {0x03,0xA3,0x03,0xCD},
    (void*)((u8*)lbl_80162924),
    {0x00,0x00,0x00,0x00,0x03,0xDB,0x04,0x45},
    (void*)((u8*)lbl_80162930),
    (void*)((u8*)lbl_80162950),
    {0x04,0x77,0x04,0xBC},
    (void*)((u8*)lbl_80162968),
    {0x00,0x00,0x00,0x00,0x04,0xC9,0x05,0x40},
    (void*)((u8*)lbl_80162988),
    (void*)((u8*)lbl_801629B4),
    {0x05,0x46,0x05,0xBB},
    (void*)((u8*)lbl_801629D4),
    (void*)((u8*)lbl_801629FC),
    {0x05,0xBF,0x06,0x29},
    (void*)((u8*)lbl_80162A0C),
    (void*)((u8*)lbl_80162A2C),
    {0x06,0x2E,0x06,0xA4},
    (void*)((u8*)lbl_80162A54),
    (void*)((u8*)lbl_80162A7C),
    {0x06,0xAA,0x07,0x27},
    (void*)((u8*)lbl_80162AA0),
    (void*)((u8*)lbl_80162AB4),
    {0x07,0x33,0x07,0x58},
    (void*)((u8*)lbl_80162ADC),
    {0x00,0x00,0x00,0x00,0x07,0x5D,0x07,0xCF},
    (void*)((u8*)lbl_80162AF0),
    (void*)((u8*)lbl_80162B14),
    {0x08,0x56,0x08,0x76},
    (void*)((u8*)lbl_8029F71C),
    {0x00,0x00,0x00,0x00,0x08,0x7D,0x08,0xBC},
    (void*)((u8*)lbl_80162B3C),
    {0x00,0x00,0x00,0x00,0x08,0xD9,0x08,0xFC},
    (void*)((u8*)lbl_8029F724),
    {0x00,0x00,0x00,0x00,0x08,0xFF,0x09,0x94},
    (void*)((u8*)lbl_80162B64),
    (void*)((u8*)lbl_80162B8C),
    {0x09,0x97,0x0A,0x02},
    (void*)((u8*)lbl_80162BB4),
    {0x00,0x00,0x00,0x00,0x0A,0x25,0x0A,0x5A},
    (void*)((u8*)lbl_80162BD8),
    {0x00,0x00,0x00,0x00,0x0A,0x5F,0x0A,0xE2},
    (void*)((u8*)lbl_80162BF8),
    (void*)((u8*)lbl_80162C18),
    {0x0A,0xEE,0x0B,0x18},
    (void*)((u8*)lbl_80162C38),
    {0x00,0x00,0x00,0x00,0x0B,0x1C,0x0B,0x66},
    (void*)((u8*)lbl_80162C48),
    (void*)((u8*)lbl_80162C68),
    {0x0B,0x6F,0x0B,0xE0},
    (void*)((u8*)lbl_80162C90),
    (void*)((u8*)lbl_80162CAC),
    {0x0B,0xE5,0x0C,0x06},
    (void*)((u8*)lbl_80162CC0),
    {0x00,0x00,0x00,0x00,0x0C,0x15,0x0C,0x36},
    (void*)((u8*)lbl_80162CCC),
    {0x00,0x00,0x00,0x00,0x0C,0x3C,0x0C,0x7C},
    (void*)((u8*)lbl_80162CDC),
    {0x00,0x00,0x00,0x00,0x0C,0x85,0x0C,0xB9},
    (void*)((u8*)lbl_80162CEC),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    u8 b7[8];
    void* p8;
    void* p9;
    u8 b10[4];
    void* p11;
    u8 b12[8];
    void* p13;
    void* p14;
    u8 b15[4];
    void* p16;
    void* p17;
    u8 b18[4];
    void* p19;
    u8 b20[8];
    void* p21;
    u8 b22[8];
    void* p23;
    void* p24;
    u8 b25[4];
    void* p26;
    u8 b27[8];
    void* p28;
    u8 b29[8];
    void* p30;
    void* p31;
    u8 b32[4];
    void* p33;
    void* p34;
    u8 b35[4];
    void* p36;
    void* p37;
    u8 b38[4];
    void* p39;
    void* p40;
    u8 b41[4];
    void* p42;
    void* p43;
    u8 b44[4];
    void* p45;
    u8 b46[8];
    void* p47;
    void* p48;
    u8 b49[4];
    void* p50;
    void* p51;
    u8 b52[4];
    void* p53;
    void* p54;
    u8 b55[4];
    void* p56;
    void* p57;
    u8 b58[4];
    void* p59;
    u8 b60[8];
    void* p61;
    u8 b62[8];
    void* p63;
    void* p64;
    u8 b65[4];
    void* p66;
    u8 b67[8];
    void* p68;
    void* p69;
    u8 b70[4];
    void* p71;
    void* p72;
    u8 b73[4];
    void* p74;
    void* p75;
    u8 b76[4];
    void* p77;
    void* p78;
    u8 b79[4];
    void* p80;
    u8 b81[8];
    void* p82;
    u8 b83[8];
    void* p84;
    void* p85;
    u8 b86[4];
    void* p87;
    void* p88;
    u8 b89[4];
    void* p90;
    u8 b91[8];
    void* p92;
    void* p93;
    u8 b94[4];
    void* p95;
    void* p96;
    u8 b97[4];
    void* p98;
    void* p99;
    u8 b100[4];
    void* p101;
    u8 b102[8];
    void* p103;
    u8 b104[8];
    void* p105;
    u8 b106[8];
    void* p107;
    u8 b108[8];
    void* p109;
    u8 b110[8];
    void* p111;
    u8 b112[8];
    void* p113;
    u8 b114[8];
    void* p115;
    void* p116;
    u8 b117[4];
    void* p118;
    u8 b119[8];
    void* p120;
    u8 b121[8];
    void* p122;
    void* p123;
} lbl_80256EA4 = {
    {0x01,0x42,0x01,0x77},
    (void*)((u8*)lbl_80160C6C),
    {0x00,0x00,0x00,0x00,0x01,0x86,0x01,0xB0},
    (void*)((u8*)lbl_80160C7C),
    {0x00,0x00,0x00,0x00,0x01,0xC7,0x01,0xF4},
    (void*)((u8*)lbl_80160C98),
    {0x00,0x00,0x00,0x00,0x01,0xFA,0x02,0x58},
    (void*)((u8*)lbl_80160CB4),
    (void*)((u8*)lbl_80160CD0),
    {0x02,0x6F,0x02,0xAD},
    (void*)((u8*)lbl_80160CF0),
    {0x00,0x00,0x00,0x00,0x02,0xBE,0x03,0x39},
    (void*)((u8*)lbl_80162D08),
    (void*)((u8*)lbl_80162D34),
    {0x03,0x3D,0x03,0x6A},
    (void*)((u8*)lbl_80162D58),
    (void*)((u8*)lbl_80162D70),
    {0x03,0x70,0x03,0x98},
    (void*)((u8*)lbl_80160D70),
    {0x00,0x00,0x00,0x00,0x03,0xA5,0x03,0xCD},
    (void*)((u8*)lbl_80162D7C),
    {0x00,0x00,0x00,0x00,0x03,0xE0,0x04,0x37},
    (void*)((u8*)lbl_80162D9C),
    (void*)((u8*)lbl_80162DC0),
    {0x04,0x3A,0x04,0x60},
    (void*)((u8*)lbl_80162DD4),
    {0x00,0x00,0x00,0x00,0x04,0x74,0x04,0x9C},
    (void*)((u8*)lbl_80162DFC),
    {0x00,0x00,0x00,0x00,0x04,0xD2,0x05,0x18},
    (void*)((u8*)lbl_80162E0C),
    (void*)((u8*)lbl_80162E2C),
    {0x05,0x55,0x05,0xC3},
    (void*)((u8*)lbl_80162E3C),
    (void*)((u8*)lbl_80162E64),
    {0x05,0xC9,0x06,0x20},
    (void*)((u8*)lbl_80162E80),
    (void*)((u8*)lbl_80162EA4),
    {0x06,0x23,0x06,0x74},
    (void*)((u8*)lbl_80162ECC),
    (void*)((u8*)lbl_80162EE8),
    {0x06,0x80,0x06,0xE3},
    (void*)((u8*)lbl_80162F04),
    (void*)((u8*)lbl_80162F20),
    {0x08,0xC1,0x08,0xE9},
    (void*)((u8*)lbl_8029F70C),
    {0x00,0x00,0x00,0x00,0x08,0xEE,0x09,0x7A},
    (void*)((u8*)lbl_80162F38),
    (void*)((u8*)lbl_80162F60),
    {0x09,0x7E,0x09,0xF6},
    (void*)((u8*)lbl_80162F78),
    (void*)((u8*)lbl_80162F94),
    {0x0A,0x46,0x0A,0xD3},
    (void*)((u8*)lbl_80162FAC),
    (void*)((u8*)lbl_80162FD4),
    {0x0A,0xEB,0x0B,0x5E},
    (void*)((u8*)lbl_80162FF0),
    (void*)((u8*)lbl_80163018),
    {0x0B,0x75,0x0B,0x98},
    (void*)((u8*)lbl_8029F72C),
    {0x00,0x00,0x00,0x00,0x0B,0xBF,0x0B,0xE1},
    (void*)((u8*)lbl_8016303C),
    {0x00,0x00,0x00,0x00,0x0B,0xE6,0x0C,0x5E},
    (void*)((u8*)lbl_80163058),
    (void*)((u8*)lbl_80163074),
    {0x0C,0x5E,0x0C,0xA6},
    (void*)((u8*)lbl_80163090),
    {0x00,0x00,0x00,0x00,0x0C,0xB3,0x0D,0x15},
    (void*)((u8*)lbl_801630B0),
    (void*)((u8*)lbl_801630D0),
    {0x0D,0x30,0x0D,0x93},
    (void*)((u8*)lbl_801630E4),
    (void*)((u8*)lbl_801630F0),
    {0x0D,0xA0,0x0D,0xE2},
    (void*)((u8*)lbl_8016311C),
    (void*)((u8*)lbl_8016313C),
    {0x0D,0xE7,0x0E,0x30},
    (void*)((u8*)lbl_8016314C),
    (void*)((u8*)lbl_80163170),
    {0x0E,0x3A,0x0E,0x55},
    (void*)((u8*)lbl_80163188),
    {0x00,0x00,0x00,0x00,0x0E,0x55,0x0E,0x6E},
    (void*)((u8*)lbl_8029F734),
    {0x00,0x00,0x00,0x00,0x0E,0x71,0x0E,0xC0},
    (void*)((u8*)lbl_8016319C),
    (void*)((u8*)lbl_801631C0),
    {0x0E,0xD5,0x0F,0x1D},
    (void*)((u8*)lbl_801631D4),
    (void*)((u8*)lbl_8029F73C),
    {0x0F,0x31,0x0F,0x90},
    (void*)((u8*)lbl_801631FC),
    {0x00,0x00,0x00,0x00,0x0F,0x93,0x0F,0xF4},
    (void*)((u8*)lbl_80163220),
    (void*)((u8*)lbl_8016323C),
    {0x0F,0xFD,0x10,0x6C},
    (void*)((u8*)lbl_80163250),
    (void*)((u8*)lbl_80163278),
    {0x10,0x6F,0x10,0xFE},
    (void*)((u8*)lbl_801632A0),
    (void*)((u8*)lbl_801632C4),
    {0x11,0x03,0x11,0x31},
    (void*)((u8*)lbl_801632EC),
    {0x00,0x00,0x00,0x00,0x11,0x37,0x11,0x72},
    (void*)((u8*)lbl_8016330C),
    {0x00,0x00,0x00,0x00,0x11,0x78,0x11,0x90},
    (void*)((u8*)lbl_80161660),
    {0x00,0x00,0x00,0x00,0x11,0x94,0x11,0xC4},
    (void*)((u8*)lbl_80163334),
    {0x00,0x00,0x00,0x00,0x11,0xDC,0x12,0x02},
    (void*)((u8*)lbl_80163350),
    {0x00,0x00,0x00,0x00,0x12,0x19,0x12,0x36},
    (void*)((u8*)lbl_8029F688),
    {0x00,0x00,0x00,0x00,0x12,0x43,0x12,0x81},
    (void*)((u8*)lbl_80163364),
    {0x00,0x00,0x00,0x00,0x13,0x30,0x13,0x76},
    (void*)((u8*)lbl_80163378),
    (void*)((u8*)lbl_801633A4),
    {0x13,0x7A,0x13,0xD3},
    (void*)((u8*)lbl_801633B0),
    {0x00,0x00,0x00,0x00,0x13,0xE1,0x14,0x00},
    (void*)((u8*)lbl_801633D0),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    u8 b7[8];
    void* p8;
    void* p9;
    u8 b10[4];
    void* p11;
    u8 b12[8];
    void* p13;
    void* p14;
    u8 b15[4];
    void* p16;
    u8 b17[8];
    void* p18;
    void* p19;
    u8 b20[4];
    void* p21;
    u8 b22[8];
    void* p23;
    u8 b24[8];
    void* p25;
    u8 b26[8];
    void* p27;
    void* p28;
    u8 b29[4];
    void* p30;
    void* p31;
    u8 b32[4];
    void* p33;
    void* p34;
    u8 b35[4];
    void* p36;
    u8 b37[8];
    void* p38;
    void* p39;
    u8 b40[4];
    void* p41;
    u8 b42[8];
    void* p43;
    u8 b44[8];
    void* p45;
    void* p46;
    u8 b47[4];
    void* p48;
    void* p49;
    u8 b50[4];
    void* p51;
    u8 b52[8];
    void* p53;
    u8 b54[8];
    void* p55;
    void* p56;
    u8 b57[4];
    void* p58;
    void* p59;
    u8 b60[4];
    void* p61;
    void* p62;
    u8 b63[4];
    void* p64;
    void* p65;
    u8 b66[4];
    void* p67;
    u8 b68[8];
    void* p69;
    void* p70;
} lbl_802570F0 = {
    {0x00,0x21,0x00,0x46},
    (void*)((u8*)lbl_801633DC),
    {0x00,0x00,0x00,0x00,0x00,0x56,0x00,0x7A},
    (void*)((u8*)lbl_801633F8),
    {0x00,0x00,0x00,0x00,0x00,0xA8,0x00,0xEA},
    (void*)((u8*)lbl_8016340C),
    {0x00,0x00,0x00,0x00,0x00,0xF9,0x01,0x65},
    (void*)((u8*)lbl_80163424),
    (void*)((u8*)lbl_80163450),
    {0x01,0x6F,0x01,0x9C},
    (void*)((u8*)lbl_80163468),
    {0x00,0x00,0x00,0x00,0x01,0xA9,0x01,0xFB},
    (void*)((u8*)lbl_80163480),
    (void*)((u8*)lbl_8016349C),
    {0x02,0x0D,0x02,0x58},
    (void*)((u8*)lbl_801634B4),
    {0x00,0x00,0x00,0x00,0x02,0x65,0x02,0xA9},
    (void*)((u8*)lbl_801634CC),
    (void*)((u8*)lbl_801634E4),
    {0x02,0xAF,0x02,0xF4},
    (void*)((u8*)lbl_80163500),
    {0x00,0x00,0x00,0x00,0x03,0x12,0x03,0x3C},
    (void*)((u8*)lbl_80163510),
    {0x00,0x00,0x00,0x00,0x03,0x8D,0x03,0xB2},
    (void*)((u8*)lbl_8029F63C),
    {0x00,0x00,0x00,0x00,0x03,0xB9,0x04,0x13},
    (void*)((u8*)lbl_80163524),
    (void*)((u8*)lbl_80163544),
    {0x04,0x1C,0x04,0x81},
    (void*)((u8*)lbl_8016355C),
    (void*)((u8*)lbl_8016357C),
    {0x04,0xE6,0x05,0x1E},
    (void*)((u8*)lbl_801635A0),
    (void*)((u8*)lbl_801635B0),
    {0x05,0x23,0x05,0x3F},
    (void*)((u8*)lbl_8029F63C),
    {0x00,0x00,0x00,0x00,0x05,0x49,0x05,0xB2},
    (void*)((u8*)lbl_801635D0),
    (void*)((u8*)lbl_801635F0),
    {0x05,0xCB,0x05,0xE7},
    (void*)((u8*)lbl_80163610),
    {0x00,0x00,0x00,0x00,0x05,0xEF,0x06,0x15},
    (void*)((u8*)lbl_8016361C),
    {0x00,0x00,0x00,0x00,0x06,0x38,0x06,0x94},
    (void*)((u8*)lbl_80163634),
    (void*)((u8*)lbl_80163644),
    {0x06,0xBC,0x07,0x1F},
    (void*)((u8*)lbl_80163664),
    (void*)((u8*)lbl_80163680),
    {0x07,0x3C,0x07,0x61},
    (void*)((u8*)lbl_801636AC),
    {0x00,0x00,0x00,0x00,0x07,0x64,0x07,0x7C},
    (void*)((u8*)lbl_801636C0),
    {0x00,0x00,0x00,0x00,0x08,0xF0,0x09,0x2E},
    (void*)((u8*)lbl_801636CC),
    (void*)((u8*)lbl_801636E0),
    {0x09,0x3E,0x09,0x7F},
    (void*)((u8*)lbl_80163700),
    (void*)((u8*)lbl_80163714),
    {0x09,0x8E,0x0A,0x06},
    (void*)((u8*)lbl_80163734),
    (void*)((u8*)lbl_80163758),
    {0x0A,0x30,0x0A,0xC2},
    (void*)((u8*)lbl_80163770),
    (void*)((u8*)lbl_8016378C),
    {0x0A,0xD7,0x0A,0xF8},
    (void*)((u8*)lbl_801637A0),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    u8 b3[8];
    void* p4;
    u8 b5[8];
    void* p6;
    void* p7;
    u8 b8[4];
    void* p9;
    u8 b10[8];
    void* p11;
    u8 b12[8];
    void* p13;
    void* p14;
    u8 b15[4];
    void* p16;
    u8 b17[8];
    void* p18;
    void* p19;
} lbl_80257240 = {
    {0x00,0x46,0x00,0x86},
    (void*)((u8*)lbl_801637B4),
    {0x00,0x00,0x00,0x00,0x00,0x99,0x00,0xBA},
    (void*)((u8*)lbl_801637D0),
    {0x00,0x00,0x00,0x00,0x01,0x12,0x01,0x57},
    (void*)((u8*)lbl_801637E0),
    (void*)((u8*)lbl_801637F0),
    {0x01,0x71,0x01,0xC0},
    (void*)((u8*)lbl_80163808),
    {0x00,0x00,0x00,0x00,0x02,0x40,0x02,0x81},
    (void*)((u8*)lbl_8016382C),
    {0x00,0x00,0x00,0x00,0x02,0x84,0x02,0xE8},
    (void*)((u8*)lbl_80163850),
    (void*)((u8*)lbl_80163878),
    {0x03,0x1B,0x03,0x48},
    (void*)((u8*)lbl_80163894),
    {0x00,0x00,0x00,0x00,0x27,0x0F,0x27,0x0F},
    (void*)((u8*)lbl_8029F420),
    (void*)((u8*)lbl_8029F420)
};

struct {
    u8 b1[4];
    void* p2;
    void* p3;
    void* p4;
    void* p5;
    u8 b6[4];
    void* p7;
    void* p8;
    void* p9;
    void* p10;
    u8 b11[4];
    void* p12;
    void* p13;
    void* p14;
    void* p15;
    u8 b16[4];
    void* p17;
    void* p18;
    void* p19;
    void* p20;
    u8 b21[4];
    void* p22;
    void* p23;
    void* p24;
    void* p25;
    u8 b26[4];
    void* p27;
    void* p28;
    void* p29;
    void* p30;
    u8 b31[4];
    void* p32;
    void* p33;
    void* p34;
    void* p35;
    u8 b36[4];
    void* p37;
    void* p38;
    void* p39;
    void* p40;
    u8 b41[4];
    void* p42;
    void* p43;
    void* p44;
    void* p45;
    u8 b46[4];
    void* p47;
    void* p48;
    void* p49;
    void* p50;
    u8 b51[4];
    void* p52;
    void* p53;
    void* p54;
    void* p55;
    u8 b56[4];
    void* p57;
    void* p58;
    void* p59;
    void* p60;
    u8 b61[4];
    void* p62;
    void* p63;
    void* p64;
    void* p65;
    u8 b66[4];
    void* p67;
    void* p68;
    void* p69;
    void* p70;
    u8 b71[4];
    void* p72;
    void* p73;
    void* p74;
    void* p75;
    u8 b76[4];
    void* p77;
    void* p78;
    void* p79;
    void* p80;
    u8 b81[4];
    void* p82;
    void* p83;
    void* p84;
    void* p85;
    u8 b86[4];
    void* p87;
    void* p88;
    void* p89;
    void* p90;
    u8 b91[4];
    void* p92;
    void* p93;
    void* p94;
    void* p95;
    u8 b96[4];
    void* p97;
    void* p98;
    void* p99;
    void* p100;
    u8 b101[4];
    void* p102;
    void* p103;
    void* p104;
    void* p105;
    u8 b106[4];
    void* p107;
    void* p108;
    void* p109;
    void* p110;
    u8 b111[200];
} lbl_802572A0 = {
    {0x00,0x00,0x00,0x00},
    (void*)((u8*)lbl_80252860),
    (void*)((u8*)&lbl_80253BD4),
    (void*)((u8*)&lbl_80254D5C),
    (void*)((u8*)&lbl_80255F20),
    {0x00,0x00,0x00,0x00},
    (void*)((u8*)lbl_80252B6C),
    (void*)((u8*)&lbl_80253EBC),
    (void*)((u8*)&lbl_80255050),
    (void*)((u8*)&lbl_8025622C),
    {0x00,0x00,0x00,0x00},
    (void*)((u8*)lbl_80252AA0),
    (void*)((u8*)&lbl_80253DFC),
    (void*)((u8*)&lbl_80254F90),
    (void*)((u8*)&lbl_80256160),
    {0x00,0x00,0x00,0x00},
    (void*)((u8*)lbl_80252D7C),
    (void*)((u8*)&lbl_802540A8),
    (void*)((u8*)&lbl_8025523C),
    (void*)((u8*)&lbl_8025643C),
    {0x00,0x00,0x00,0x00},
    (void*)((u8*)lbl_80252DF4),
    (void*)((u8*)&lbl_802540FC),
    (void*)((u8*)&lbl_802552B4),
    (void*)((u8*)&lbl_802564B4),
    {0x00,0x00,0x00,0x00},
    (void*)((u8*)lbl_80252FB0),
    (void*)((u8*)&lbl_8025427C),
    (void*)((u8*)&lbl_80255434),
    (void*)((u8*)&lbl_80256670),
    {0x00,0x00,0x00,0x00},
    (void*)((u8*)lbl_80253028),
    (void*)((u8*)&lbl_802542DC),
    (void*)((u8*)&lbl_80255488),
    (void*)((u8*)&lbl_802566E8),
    {0x00,0x00,0x00,0x00},
    (void*)((u8*)&lbl_802530E8),
    (void*)((u8*)&lbl_80254378),
    (void*)((u8*)&lbl_80255524),
    (void*)((u8*)&lbl_802567A8),
    {0x00,0x00,0x00,0x00},
    (void*)((u8*)&lbl_8025313C),
    (void*)((u8*)&lbl_802543B4),
    (void*)((u8*)&lbl_80255560),
    (void*)((u8*)&lbl_802567FC),
    {0x00,0x00,0x00,0x00},
    (void*)((u8*)lbl_80252E78),
    (void*)((u8*)&lbl_80254168),
    (void*)((u8*)&lbl_80255320),
    (void*)((u8*)&lbl_80256538),
    {0x00,0x00,0x00,0x00},
    (void*)((u8*)lbl_80252F20),
    (void*)((u8*)&lbl_802541F8),
    (void*)((u8*)&lbl_802553B0),
    (void*)((u8*)&lbl_802565E0),
    {0x00,0x00,0x00,0x00},
    (void*)((u8*)&lbl_80253184),
    (void*)((u8*)&lbl_802543E4),
    (void*)((u8*)&lbl_80255590),
    (void*)((u8*)&lbl_80256844),
    {0x00,0x00,0x00,0x00},
    (void*)((u8*)&lbl_802531E4),
    (void*)((u8*)&lbl_80254444),
    (void*)((u8*)&lbl_802555F0),
    (void*)((u8*)&lbl_802568A4),
    {0x00,0x00,0x00,0x00},
    (void*)((u8*)&lbl_80253280),
    (void*)((u8*)&lbl_802544C8),
    (void*)((u8*)&lbl_80255674),
    (void*)((u8*)&lbl_80256940),
    {0x00,0x00,0x00,0x00},
    (void*)((u8*)&lbl_8025337C),
    (void*)((u8*)&lbl_80254588),
    (void*)((u8*)&lbl_80255734),
    (void*)((u8*)&lbl_80256A3C),
    {0x00,0x00,0x00,0x00},
    (void*)((u8*)&lbl_80253418),
    (void*)((u8*)&lbl_80254618),
    (void*)((u8*)&lbl_802557C4),
    (void*)((u8*)&lbl_80256AD8),
    {0x00,0x00,0x00,0x00},
    (void*)((u8*)&lbl_80253460),
    (void*)((u8*)&lbl_80254648),
    (void*)((u8*)&lbl_802557F4),
    (void*)((u8*)&lbl_80256B20),
    {0x00,0x00,0x00,0x00},
    (void*)((u8*)&lbl_802534A8),
    (void*)((u8*)&lbl_80254684),
    (void*)((u8*)&lbl_8025583C),
    (void*)((u8*)&lbl_80256B68),
    {0x00,0x00,0x00,0x00},
    (void*)((u8*)&lbl_802537D8),
    (void*)((u8*)&lbl_8025496C),
    (void*)((u8*)&lbl_80255B18),
    (void*)((u8*)&lbl_80256EA4),
    {0x00,0x00,0x00,0x00},
    (void*)((u8*)&lbl_80253A24),
    (void*)((u8*)&lbl_80254BAC),
    (void*)((u8*)&lbl_80255D70),
    (void*)((u8*)&lbl_802570F0),
    {0x00,0x00,0x00,0x00},
    (void*)((u8*)&lbl_80253640),
    (void*)((u8*)&lbl_802547E0),
    (void*)((u8*)&lbl_80255998),
    (void*)((u8*)&lbl_80256D00),
    {0x00,0x00,0x00,0x00},
    (void*)((u8*)&lbl_80253B74),
    (void*)((u8*)&lbl_80254CFC),
    (void*)((u8*)&lbl_80255EC0),
    (void*)((u8*)&lbl_80257240),
    {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}
};
