/* Overlay 1, data only: the file names of the background effects 0-160 in /dat/bgeff. A name is <effect><kind><number>; the kinds are
 * c image, s tile map ("screen"), p palette, d info (size and frames).
 * Used by the functions of background_effects.c.
 * .rodata 0x022000BC (the table), .data 0x02201B74 (names and lists). */
#include "types.h"
#include "shared/graphics.h"

/* images */
/* 0x02201D40 */
const char *sBgEffect0Images[1] = {"0c0"};
/* 0x02201BD4 */
const char *sBgEffect1Images[1] = {"1c0"};
/* 0x02202338 */
const char *sBgEffect2Images[7] = {"2c0", "2c1", "2c2", "2c3", "2c4", "2c5", "2c6"};
/* 0x02201BDC */
const char *sBgEffect3Images[1] = {"3c0"};
/* 0x02201CCC */
const char *sBgEffect4Images[1] = {"4c0"};
/* 0x02201BD8 */
const char *sBgEffect5Images[1] = {"5c0"};
/* 0x02201DBC */
const char *sBgEffect6Images[1] = {"6c0"};
/* 0x02201D34 */
const char *sBgEffect7Images[1] = {"7c0"};
/* 0x02201E38 */
const char *sBgEffect8Images[1] = {"8c0"};
/* 0x02201D88 */
const char *sBgEffect9Images[1] = {"9c0"};
/* 0x02201E1C */
const char *sBgEffect10Images[1] = {"10c0"};
/* 0x02201BCC */
const char *sBgEffect11Images[1] = {"11c0"};
/* 0x02201CC0 */
const char *sBgEffect12Images[1] = {"12c0"};
/* 0x02201CB8 */
const char *sBgEffect13Images[1] = {"13c0"};
/* 0x02201D30 */
const char *sBgEffect14Images[1] = {"14c0"};
/* 0x02201DB8 */
const char *sBgEffect15Images[1] = {"15c0"};
/* 0x02201DB0 */
const char *sBgEffect16Images[1] = {"16c0"};
/* 0x02201E0C */
const char *sBgEffect17Images[1] = {"17c0"};
/* 0x0220208C */
const char *sBgEffect18Images[6] = {"18c0", "18c1", "18c2", "18c3", "18c4", "18c5"};
/* 0x02201C08 */
const char *sBgEffect19Images[1] = {"19c0"};
/* 0x02201DC8 */
const char *sBgEffect20Images[1] = {"20c0"};
/* 0x02202354 */
const char *sBgEffect21Images[7] = {"21c0", "21c1", "21c2", "21c3", "21c4", "21c5", "21c6"};
/* 0x02201E10 */
const char *sBgEffect22Images[1] = {"22c0"};
/* 0x02201C2C */
const char *sBgEffect23Images[1] = {"23c0"};
/* 0x02201C94 */
const char *sBgEffect24Images[1] = {"24c0"};
/* 0x022020A4 */
const char *sBgEffect25Images[6] = {"25c0", "25c1", "25c2", "25c3", "25c4", "25c5"};
/* 0x022020BC */
const char *sBgEffect26Images[6] = {"26c0", "26c1", "26c2", "26c3", "26c4", "26c5"};
/* 0x02201F1C */
const char *sBgEffect27Images[5] = {"27c0", "27c1", "27c2", "27c3", "27c4"};
/* 0x02201C70 */
const char *sBgEffect28Images[1] = {"28c0"};
/* 0x02201CF4 */
const char *sBgEffect29Images[1] = {"29c0"};
/* 0x02201CA0 */
const char *sBgEffect30Images[1] = {"30c0"};
/* 0x02201DD8 */
const char *sBgEffect31Images[1] = {"31c0"};
/* 0x02201D58 */
const char *sBgEffect32Images[1] = {"32c0"};
/* 0x02201D6C */
const char *sBgEffect33Images[1] = {"33c0"};
/* 0x02201D48 */
const char *sBgEffect34Images[1] = {"34c0"};
/* 0x02201BF0 */
const char *sBgEffect35Images[1] = {"35c0"};
/* 0x02201D00 */
const char *sBgEffect36Images[1] = {"36c0"};
/* 0x02201DF8 */
const char *sBgEffect37Images[1] = {"37c0"};
/* 0x02201D84 */
const char *sBgEffect38Images[1] = {"38c0"};
/* 0x02201C9C */
const char *sBgEffect39Images[1] = {"39c0"};
/* 0x02201C98 */
const char *sBgEffect40Images[1] = {"40c0"};
/* 0x02201C5C */
const char *sBgEffect41Images[1] = {"41c0"};
/* 0x02201C38 */
const char *sBgEffect42Images[1] = {"42c0"};
/* 0x02201C8C */
const char *sBgEffect43Images[1] = {"43c0"};
/* 0x02201C78 */
const char *sBgEffect44Images[1] = {"44c0"};
/* 0x02201CD4 */
const char *sBgEffect45Images[1] = {"45c0"};
/* 0x02202370 */
const char *sBgEffect46Images[7] = {"46c0", "46c1", "46c2", "46c3", "46c4", "46c5", "46c6"};
/* 0x02201D3C */
const char *sBgEffect47Images[1] = {"47c0"};
/* 0x02201DE0 */
const char *sBgEffect48Images[1] = {"48c0"};
/* 0x02201C80 */
const char *sBgEffect49Images[1] = {"49c0"};
/* 0x02201DD0 */
const char *sBgEffect50Images[1] = {"50c0"};
/* 0x02201E20 */
const char *sBgEffect51Images[1] = {"51c0"};
/* 0x02201D54 */
const char *sBgEffect52Images[1] = {"52c0"};
/* 0x02201E44 */
const char *sBgEffect53Images[1] = {"53c0"};
/* 0x02201E00 */
const char *sBgEffect54Images[1] = {"54c0"};
/* 0x02201CF8 */
const char *sBgEffect55Images[1] = {"55c0"};
/* 0x02201CA8 */
const char *sBgEffect56Images[1] = {"56c0"};
/* 0x02201D78 */
const char *sBgEffect57Images[1] = {"57c0"};
/* 0x02201BF8 */
const char *sBgEffect58Images[1] = {"58c0"};
/* 0x02201E78 */
const char *sBgEffect59Images[3] = {"59c0", "59c1", "59c2"};
/* 0x02201C7C */
const char *sBgEffect60Images[1] = {"60c0"};
/* 0x022020EC */
const char *sBgEffect61Images[6] = {"61c0", "61c1", "61c2", "61c3", "61c4", "61c5"};
/* 0x02201F30 */
const char *sBgEffect62Images[5] = {"62c0", "62c1", "62c2", "62c3", "62c4"};
/* 0x02202104 */
const char *sBgEffect63Images[6] = {"63c0", "63c1", "63c2", "63c3", "63c4", "63c5"};
/* 0x02201E48 */
const char *sBgEffect64Images[1] = {"64c0"};
/* 0x02201C74 */
const char *sBgEffect65Images[1] = {"65c0"};
/* 0x02201C68 */
const char *sBgEffect66Images[1] = {"66c0"};
/* 0x02201CE0 */
const char *sBgEffect67Images[1] = {"67c0"};
/* 0x02201D38 */
const char *sBgEffect68Images[1] = {"68c0"};
/* 0x02201C6C */
const char *sBgEffect69Images[1] = {"69c0"};
/* 0x02201D68 */
const char *sBgEffect70Images[1] = {"70c0"};
/* 0x02201F44 */
const char *sBgEffect71Images[5] = {"71c0", "71c1", "71c2", "71c3", "71c4"};
/* 0x02201D80 */
const char *sBgEffect72Images[1] = {"72c0"};
/* 0x02201D20 */
const char *sBgEffect73Images[1] = {"73c0"};
/* 0x02201C3C */
const char *sBgEffect74Images[1] = {"74c0"};
/* 0x02201CF0 */
const char *sBgEffect75Images[1] = {"75c0"};
/* 0x02201E64 */
const char *sBgEffect76Images[2] = {"76c0", "76c1"};
/* 0x02201F58 */
const char *sBgEffect77Images[5] = {"77c0", "77c1", "77c2", "77c3", "77c4"};
/* 0x02201E94 */
const char *sBgEffect78Images[4] = {"78c0", "78c1", "78c2", "78c3"};
/* 0x02201C18 */
const char *sBgEffect79Images[1] = {"79c0"};
/* 0x02201CA4 */
const char *sBgEffect80Images[1] = {"80c0"};
/* 0x02201E18 */
const char *sBgEffect81Images[1] = {"81c0"};
/* 0x02201DFC */
const char *sBgEffect82Images[1] = {"82c0"};
/* 0x02201DD4 */
const char *sBgEffect83Images[1] = {"83c0"};
/* 0x02201C90 */
const char *sBgEffect84Images[1] = {"84c0"};
/* 0x02201D94 */
const char *sBgEffect85Images[1] = {"85c0"};
/* 0x02202750 */
const char *sBgEffect86Images[10] = {"86c0", "86c1", "86c2", "86c3", "86c4", "86c5", "86c6", "86c7", "86c8", "86c9"};
/* 0x02201E04 */
const char *sBgEffect87Images[1] = {"87c0"};
/* 0x02203398 */
const char *sBgEffect88Images[15] = {"88c0", "88c1", "88c2", "88c3", "88c4", "88c5", "88c6", "88c7",
    "88c8", "88c9", "88c10", "88c11", "88c12", "88c13", "88c14"};
/* 0x022023A8 */
const char *sBgEffect89Images[7] = {"89c0", "89c1", "89c2", "89c3", "89c4", "89c5", "89c6"};
/* 0x022023C4 */
const char *sBgEffect90Images[7] = {"90c0", "90c1", "90c2", "90c3", "90c4", "90c5", "90c6"};
/* 0x02201E14 */
const char *sBgEffect91Images[1] = {"91c0"};
/* 0x02201C28 */
const char *sBgEffect92Images[1] = {"92c0"};
/* 0x02201D90 */
const char *sBgEffect93Images[1] = {"93c0"};
/* 0x02201BE8 */
const char *sBgEffect94Images[1] = {"94c0"};
/* 0x02202BE8 */
const char *sBgEffect95Images[13] = {"95c0", "95c1", "95c2", "95c3", "95c4", "95c5", "95c6", "95c7",
    "95c8", "95c9", "95c10", "95c11", "95c12"};
/* 0x02201C88 */
const char *sBgEffect96Images[1] = {"96c0"};
/* 0x02201BEC */
const char *sBgEffect97Images[1] = {"97c0"};
/* 0x0220211C */
const char *sBgEffect98Images[6] = {"98c0", "98c1", "98c2", "98c3", "98c4", "98c5"};
/* 0x02202134 */
const char *sBgEffect99Images[6] = {"99c0", "99c1", "99c2", "99c3", "99c4", "99c5"};
/* 0x022023E0 */
const char *sBgEffect100Images[7] = {"100c0", "100c1", "100c2", "100c3", "100c4", "100c5", "100c6"};
/* 0x022023FC */
const char *sBgEffect101Images[7] = {"101c0", "101c1", "101c2", "101c3", "101c4", "101c5", "101c6"};
/* 0x02201C04 */
const char *sBgEffect102Images[1] = {"102c0"};
/* 0x02202418 */
const char *sBgEffect103Images[7] = {"103c0", "103c1", "103c2", "103c3", "103c4", "103c5", "103c6"};
/* 0x02201C14 */
const char *sBgEffect104Images[1] = {"104c0"};
/* 0x02201CD0 */
const char *sBgEffect105Images[1] = {"105c0"};
/* 0x02203410 */
const char *sBgEffect106Images[15] = {"106c0", "106c1", "106c2", "106c3", "106c4", "106c5", "106c6", "106c7",
    "106c8", "106c9", "106c10", "106c11", "106c12", "106c13", "106c14"};
/* 0x0220214C */
const char *sBgEffect107Images[6] = {"107c0", "107c1", "107c2", "107c3", "107c4", "107c5"};
/* 0x0220217C */
const char *sBgEffect108Images[6] = {"108c0", "108c1", "108c2", "108c3", "108c4", "108c5"};
/* 0x02201EA4 */
const char *sBgEffect109Images[5] = {"109c0", "109c1", "109c2", "109c3", "109c4"};
/* 0x02201C34 */
const char *sBgEffect110Images[1] = {"110c0"};
/* 0x02202194 */
const char *sBgEffect111Images[7] = {"111c0", "111c1", "111c2", "111c3", "111c4", "111c5", "111c6"};
/* 0x02201D4C */
const char *sBgEffect112Images[1] = {"112c0"};
/* 0x02201E3C */
const char *sBgEffect113Images[1] = {"113c0"};
/* 0x02202A7C */
const char *sBgEffect114Images[13] = {"114c0", "114c1", "114c2", "114c3", "114c4", "114c5", "114c6", "114c7",
    "114c8", "114c9", "114c10", "114c11", "114c12"};
/* 0x02201F6C */
const char *sBgEffect115Images[6] = {"115c0", "115c1", "115c2", "115c3", "115c4", "115c5"};
/* 0x02202C1C */
const char *sBgEffect116Images[14] = {"116c0", "116c1", "116c2", "116c3", "116c4", "116c5", "116c6", "116c7",
    "116c8", "116c9", "116c10", "116c11", "116c12", "116c13"};
/* 0x02202C54 */
const char *sBgEffect117Images[15] = {"117c0", "117c1", "117c2", "117c3", "117c4", "117c5", "117c6", "117c7",
    "117c8", "117c9", "117c10", "117c11", "117c12", "117c13", "117c14"};
/* 0x02201D44 */
const char *sBgEffect118Images[1] = {"118c0"};
/* 0x02201C64 */
const char *sBgEffect119Images[1] = {"119c0"};
/* 0x02201E30 */
const char *sBgEffect120Images[1] = {"120c0"};
/* 0x02202C90 */
const char *sBgEffect121Images[15] = {"121c0", "121c1", "121c2", "121c3", "121c4", "121c5", "121c6", "121c7",
    "121c8", "121c9", "121c10", "121c11", "121c12", "121c13", "121c14"};
/* 0x02202CCC */
const char *sBgEffect122Images[15] = {"122c0", "122c1", "122c2", "122c3", "122c4", "122c5", "122c6", "122c7",
    "122c8", "122c9", "122c10", "122c11", "122c12", "122c13", "122c14"};
/* 0x02202D08 */
const char *sBgEffect123Images[15] = {"123c0", "123c1", "123c2", "123c3", "123c4", "123c5", "123c6", "123c7",
    "123c8", "123c9", "123c10", "123c11", "123c12", "123c13", "123c14"};
/* 0x02201E6C */
const char *sBgEffect124Images[3] = {"124c0", "124c1", "124c2"};
/* 0x022021B0 */
const char *sBgEffect125Images[7] = {"125c0", "125c1", "125c2", "125c3", "125c4", "125c5", "125c6"};
/* 0x02201D70 */
const char *sBgEffect126Images[1] = {"126c0"};
/* 0x02201D18 */
const char *sBgEffect127Images[1] = {"127c0"};
/* 0x02202434 */
const char *sBgEffect128Images[8] = {"128c0", "128c1", "128c2", "128c3", "128c4", "128c5", "128c6", "128c7"};
/* 0x02201C10 */
const char *sBgEffect129Images[1] = {"129c0"};
/* 0x02201DE4 */
const char *sBgEffect130Images[1] = {"130c0"};
/* 0x02201D7C */
const char *sBgEffect131Images[1] = {"131c0"};
/* 0x02201E54 */
const char *sBgEffect132Images[1] = {"132c0"};
/* 0x02201F9C */
const char *sBgEffect133Images[6] = {"133c0", "133c1", "133c2", "133c3", "133c4", "133c5"};
/* 0x02201EB8 */
const char *sBgEffect134Images[5] = {"134c0", "134c1", "134c2", "134c3", "134c4"};
/* 0x02201FB4 */
const char *sBgEffect135Images[6] = {"135c0", "135c1", "135c2", "135c3", "135c4", "135c5"};
/* 0x02201FCC */
const char *sBgEffect136Images[6] = {"136c0", "136c1", "136c2", "136c3", "136c4", "136c5"};
/* 0x02201C24 */
const char *sBgEffect137Images[1] = {"137c0"};
/* 0x02201D5C */
const char *sBgEffect138Images[1] = {"138c0"};
/* 0x02201CB4 */
const char *sBgEffect139Images[1] = {"139c0"};
/* 0x02201D64 */
const char *sBgEffect140Images[1] = {"140c0"};
/* 0x02201C40 */
const char *sBgEffect141Images[1] = {"141c0"};
/* 0x02201C84 */
const char *sBgEffect142Images[1] = {"142c0"};
/* 0x02201FE4 */
const char *sBgEffect143Images[6] = {"143c0", "143c1", "143c2", "143c3", "143c4", "143c5"};
/* 0x02201ECC */
const char *sBgEffect144Images[5] = {"144c0", "144c1", "144c2", "144c3", "144c4"};
/* 0x02201E2C */
const char *sBgEffect145Images[1] = {"145c0"};
/* 0x02201CAC */
const char *sBgEffect146Images[1] = {"146c0"};
/* 0x02201D10 */
const char *sBgEffect147Images[1] = {"147c0"};
/* 0x022021CC */
const char *sBgEffect148Images[7] = {"148c0", "148c1", "148c2", "148c3", "148c4", "148c5", "148c6"};
/* 0x02201C44 */
const char *sBgEffect149Images[1] = {"149c0"};
/* 0x02201E5C */
const char *sBgEffect150Images[2] = {"150c0", "150c1"};
/* 0x02201EE0 */
const char *sBgEffect151Images[5] = {"151c0", "151c1", "151c2", "151c3", "151c4"};
/* 0x02201E84 */
const char *sBgEffect152Images[4] = {"152c0", "152c1", "152c2", "152c3"};
/* 0x02201C58 */
const char *sBgEffect153Images[1] = {"153c0"};
/* 0x02201D08 */
const char *sBgEffect154Images[1] = {"154c0"};
/* 0x02201DC4 */
const char *sBgEffect155Images[1] = {"155c0"};
/* 0x02201CC8 */
const char *sBgEffect156Images[1] = {"156c0"};
/* 0x02201C00 */
const char *sBgEffect157Images[1] = {"157c0"};
/* 0x02201E28 */
const char *sBgEffect158Images[1] = {"158c0"};
/* 0x02202688 */
const char *sBgEffect159Images[10] = {"159c0", "159c1", "159c2", "159c3", "159c4", "159c5", "159c6", "159c7", "159c8", "159c9"};
/* 0x02201C0C */
const char *sBgEffect160Images[1] = {"160c0"};

/* screens */
/* 0x02203624 */
const char *sBgEffect0Screens[18] = {"0s0", "0s1", "0s2", "0s3", "0s4", "0s5", "0s6", "0s7", "0s8", "0s9",
    "0s10", "0s11", "0s12", "0s13", "0s14", "0s15", "0s16", "0s17"};
/* 0x022027F4 */
const char *sBgEffect1Screens[11] = {"1s0", "1s1", "1s2", "1s3", "1s4", "1s5", "1s6", "1s7", "1s8", "1s9", "1s10"};
/* 0x02201C48 */
const char *sBgEffect2Screens[1] = {"2s0"};
/* 0x022021E8 */
const char *sBgEffect3Screens[7] = {"3s0", "3s1", "3s2", "3s3", "3s4", "3s5", "3s6"};
/* 0x02202AB0 */
const char *sBgEffect4Screens[13] = {"4s0", "4s1", "4s2", "4s3", "4s4", "4s5", "4s6", "4s7", "4s8", "4s9", "4s10", "4s11", "4s12"};
/* 0x02202D80 */
const char *sBgEffect5Screens[15] = {"5s0", "5s1", "5s2", "5s3", "5s4", "5s5", "5s6", "5s7", "5s8", "5s9",
    "5s10", "5s11", "5s12", "5s13", "5s14"};
/* 0x02202454 */
const char *sBgEffect6Screens[8] = {"6s0", "6s1", "6s2", "6s3", "6s4", "6s5", "6s6", "6s7"};
/* 0x0220375C */
const char *sBgEffect7Screens[25] = {"7s0", "7s1", "7s2", "7s3", "7s4", "7s5", "7s6", "7s7", "7s8", "7s9",
    "7s10", "7s11", "7s12", "7s13", "7s14", "7s15", "7s16", "7s17", "7s18", "7s19", "7s20", "7s21", "7s22", "7s23", "7s24"};
/* 0x02202220 */
const char *sBgEffect8Screens[7] = {"8s0", "8s1", "8s2", "8s3", "8s4", "8s5", "8s6"};
/* 0x0220223C */
const char *sBgEffect9Screens[7] = {"9s0", "9s1", "9s2", "9s3", "9s4", "9s5", "9s6"};
/* 0x02202AE4 */
const char *sBgEffect10Screens[13] = {"10s0", "10s1", "10s2", "10s3", "10s4", "10s5", "10s6", "10s7",
    "10s8", "10s9", "10s10", "10s11", "10s12"};
/* 0x02202258 */
const char *sBgEffect11Screens[7] = {"11s0", "11s1", "11s2", "11s3", "11s4", "11s5", "11s6"};
/* 0x02202E34 */
const char *sBgEffect12Screens[15] = {"12s0", "12s1", "12s2", "12s3", "12s4", "12s5", "12s6", "12s7",
    "12s8", "12s9", "12s10", "12s11", "12s12", "12s13", "12s14"};
/* 0x02202538 */
const char *sBgEffect13Screens[9] = {"13s0", "13s1", "13s2", "13s3", "13s4", "13s5", "13s6", "13s7", "13s8"};
/* 0x0220255C */
const char *sBgEffect14Screens[9] = {"14s0", "14s1", "14s2", "14s3", "14s4", "14s5", "14s6", "14s7", "14s8"};
/* 0x02202580 */
const char *sBgEffect15Screens[9] = {"15s0", "15s1", "15s2", "15s3", "15s4", "15s5", "15s6", "15s7", "15s8"};
/* 0x02201FFC */
const char *sBgEffect16Screens[6] = {"16s0", "16s1", "16s2", "16s3", "16s4", "16s5"};
/* 0x02202014 */
const char *sBgEffect17Screens[6] = {"17s0", "17s1", "17s2", "17s3", "17s4", "17s5"};
/* 0x02201BE4 */
const char *sBgEffect18Screens[1] = {"18s0"};
/* 0x02202290 */
const char *sBgEffect19Screens[7] = {"19s0", "19s1", "19s2", "19s3", "19s4", "19s5", "19s6"};
/* 0x0220202C */
const char *sBgEffect20Screens[6] = {"20s0", "20s1", "20s2", "20s3", "20s4", "20s5"};
/* 0x02201D0C */
const char *sBgEffect21Screens[1] = {"21s0"};
/* 0x02202878 */
const char *sBgEffect22Screens[11] = {"22s0", "22s1", "22s2", "22s3", "22s4", "22s5", "22s6", "22s7", "22s8", "22s9", "22s10"};
/* 0x02202474 */
const char *sBgEffect23Screens[8] = {"23s0", "23s1", "23s2", "23s3", "23s4", "23s5", "23s6", "23s7"};
/* 0x02202E70 */
const char *sBgEffect24Screens[15] = {"24s0", "24s1", "24s2", "24s3", "24s4", "24s5", "24s6", "24s7",
    "24s8", "24s9", "24s10", "24s11", "24s12", "24s13", "24s14"};
/* 0x02201C4C */
const char *sBgEffect25Screens[1] = {"25s0"};
/* 0x02201DE8 */
const char *sBgEffect26Screens[1] = {"26s0"};
/* 0x02201DEC */
const char *sBgEffect27Screens[1] = {"27s0"};
/* 0x02202044 */
const char *sBgEffect28Screens[6] = {"28s0", "28s1", "28s2", "28s3", "28s4", "28s5"};
/* 0x022022AC */
const char *sBgEffect29Screens[7] = {"29s0", "29s1", "29s2", "29s3", "29s4", "29s5", "29s6"};
/* 0x022022C8 */
const char *sBgEffect30Screens[7] = {"30s0", "30s1", "30s2", "30s3", "30s4", "30s5", "30s6"};
/* 0x022022E4 */
const char *sBgEffect31Screens[7] = {"31s0", "31s1", "31s2", "31s3", "31s4", "31s5", "31s6"};
/* 0x0220205C */
const char *sBgEffect32Screens[6] = {"32s0", "32s1", "32s2", "32s3", "32s4", "32s5"};
/* 0x02202EAC */
const char *sBgEffect33Screens[15] = {"33s0", "33s1", "33s2", "33s3", "33s4", "33s5", "33s6", "33s7",
    "33s8", "33s9", "33s10", "33s11", "33s12", "33s13", "33s14"};
/* 0x022025C8 */
const char *sBgEffect34Screens[9] = {"34s0", "34s1", "34s2", "34s3", "34s4", "34s5", "34s6", "34s7", "34s8"};
/* 0x02202B18 */
const char *sBgEffect35Screens[13] = {"35s0", "35s1", "35s2", "35s3", "35s4", "35s5", "35s6", "35s7",
    "35s8", "35s9", "35s10", "35s11", "35s12"};
/* 0x02202F24 */
const char *sBgEffect36Screens[15] = {"36s0", "36s1", "36s2", "36s3", "36s4", "36s5", "36s6", "36s7",
    "36s8", "36s9", "36s10", "36s11", "36s12", "36s13", "36s14"};
/* 0x02201BFC */
const char *sBgEffect37Screens[1] = {"37s0"};
/* 0x02202F60 */
const char *sBgEffect38Screens[15] = {"38s0", "38s1", "38s2", "38s3", "38s4", "38s5", "38s6", "38s7",
    "38s8", "38s9", "38s10", "38s11", "38s12", "38s13", "38s14"};
/* 0x02202FD8 */
const char *sBgEffect39Screens[15] = {"39s0", "39s1", "39s2", "39s3", "39s4", "39s5", "39s6", "39s7",
    "39s8", "39s9", "39s10", "39s11", "39s12", "39s13", "39s14"};
/* 0x02203014 */
const char *sBgEffect40Screens[15] = {"40s0", "40s1", "40s2", "40s3", "40s4", "40s5", "40s6", "40s7",
    "40s8", "40s9", "40s10", "40s11", "40s12", "40s13", "40s14"};
/* 0x0220308C */
const char *sBgEffect41Screens[15] = {"41s0", "41s1", "41s2", "41s3", "41s4", "41s5", "41s6", "41s7",
    "41s8", "41s9", "41s10", "41s11", "41s12", "41s13", "41s14"};
/* 0x022030C8 */
const char *sBgEffect42Screens[15] = {"42s0", "42s1", "42s2", "42s3", "42s4", "42s5", "42s6", "42s7",
    "42s8", "42s9", "42s10", "42s11", "42s12", "42s13", "42s14"};
/* 0x02202B4C */
const char *sBgEffect43Screens[13] = {"43s0", "43s1", "43s2", "43s3", "43s4", "43s5", "43s6", "43s7",
    "43s8", "43s9", "43s10", "43s11", "43s12"};
/* 0x02202B80 */
const char *sBgEffect44Screens[13] = {"44s0", "44s1", "44s2", "44s3", "44s4", "44s5", "44s6", "44s7",
    "44s8", "44s9", "44s10", "44s11", "44s12"};
/* 0x02202BB4 */
const char *sBgEffect45Screens[13] = {"45s0", "45s1", "45s2", "45s3", "45s4", "45s5", "45s6", "45s7",
    "45s8", "45s9", "45s10", "45s11", "45s12"};
/* 0x02201E58 */
const char *sBgEffect46Screens[1] = {"46s0"};
/* 0x022028D0 */
const char *sBgEffect47Screens[11] = {"47s0", "47s1", "47s2", "47s3", "47s4", "47s5", "47s6", "47s7", "47s8", "47s9", "47s10"};
/* 0x02201F08 */
const char *sBgEffect48Screens[5] = {"48s0", "48s1", "48s2", "48s3", "48s4"};
/* 0x022028FC */
const char *sBgEffect49Screens[11] = {"49s0", "49s1", "49s2", "49s3", "49s4", "49s5", "49s6", "49s7", "49s8", "49s9", "49s10"};
/* 0x0220366C */
const char *sBgEffect50Screens[18] = {"50s0", "50s1", "50s2", "50s3", "50s4", "50s5", "50s6", "50s7",
    "50s8", "50s9", "50s10", "50s11", "50s12", "50s13", "50s14", "50s15", "50s16", "50s17"};
/* 0x02203550 */
const char *sBgEffect51Screens[17] = {"51s0", "51s1", "51s2", "51s3", "51s4", "51s5", "51s6", "51s7",
    "51s8", "51s9", "51s10", "51s11", "51s12", "51s13", "51s14", "51s15", "51s16"};
/* 0x022024B4 */
const char *sBgEffect52Screens[8] = {"52s0", "52s1", "52s2", "52s3", "52s4", "52s5", "52s6", "52s7"};
/* 0x022024D4 */
const char *sBgEffect53Screens[8] = {"53s0", "53s1", "53s2", "53s3", "53s4", "53s5", "53s6", "53s7"};
/* 0x0220317C */
const char *sBgEffect54Screens[15] = {"54s0", "54s1", "54s2", "54s3", "54s4", "54s5", "54s6", "54s7",
    "54s8", "54s9", "54s10", "54s11", "54s12", "54s13", "54s14"};
/* 0x022031F4 */
const char *sBgEffect55Screens[15] = {"55s0", "55s1", "55s2", "55s3", "55s4", "55s5", "55s6", "55s7",
    "55s8", "55s9", "55s10", "55s11", "55s12", "55s13", "55s14"};
/* 0x02203230 */
const char *sBgEffect56Screens[15] = {"56s0", "56s1", "56s2", "56s3", "56s4", "56s5", "56s6", "56s7",
    "56s8", "56s9", "56s10", "56s11", "56s12", "56s13", "56s14"};
/* 0x022032A8 */
const char *sBgEffect57Screens[15] = {"57s0", "57s1", "57s2", "57s3", "57s4", "57s5", "57s6", "57s7",
    "57s8", "57s9", "57s10", "57s11", "57s12", "57s13", "57s14"};
/* 0x022024F4 */
const char *sBgEffect58Screens[8] = {"58s0", "58s1", "58s2", "58s3", "58s4", "58s5", "58s6", "58s7"};
/* 0x02201C60 */
const char *sBgEffect59Screens[1] = {"59s0"};
/* 0x022020D4 */
const char *sBgEffect60Screens[6] = {"60s0", "60s1", "60s2", "60s3", "60s4", "60s5"};
/* 0x02201CDC */
const char *sBgEffect61Screens[1] = {"61s0"};
/* 0x02201D50 */
const char *sBgEffect62Screens[1] = {"62s0"};
/* 0x02201CD8 */
const char *sBgEffect63Screens[1] = {"63s0"};
/* 0x022032E4 */
const char *sBgEffect64Screens[15] = {"64s0", "64s1", "64s2", "64s3", "64s4", "64s5", "64s6", "64s7",
    "64s8", "64s9", "64s10", "64s11", "64s12", "64s13", "64s14"};
/* 0x02203320 */
const char *sBgEffect65Screens[15] = {"65s0", "65s1", "65s2", "65s3", "65s4", "65s5", "65s6", "65s7",
    "65s8", "65s9", "65s10", "65s11", "65s12", "65s13", "65s14"};
/* 0x02202778 */
const char *sBgEffect66Screens[10] = {"66s0", "66s1", "66s2", "66s3", "66s4", "66s5", "66s6", "66s7", "66s8", "66s9"};
/* 0x0220344C */
const char *sBgEffect67Screens[16] = {"67s0", "67s1", "67s2", "67s3", "67s4", "67s5", "67s6", "67s7",
    "67s8", "67s9", "67s10", "67s11", "67s12", "67s13", "67s14", "67s15"};
/* 0x0220348C */
const char *sBgEffect68Screens[16] = {"68s0", "68s1", "68s2", "68s3", "68s4", "68s5", "68s6", "68s7",
    "68s8", "68s9", "68s10", "68s11", "68s12", "68s13", "68s14", "68s15"};
/* 0x022034CC */
const char *sBgEffect69Screens[16] = {"69s0", "69s1", "69s2", "69s3", "69s4", "69s5", "69s6", "69s7",
    "69s8", "69s9", "69s10", "69s11", "69s12", "69s13", "69s14", "69s15"};
/* 0x02202164 */
const char *sBgEffect70Screens[6] = {"70s0", "70s1", "70s2", "70s3", "70s4", "70s5"};
/* 0x02201BD0 */
const char *sBgEffect71Screens[1] = {"71s0"};
/* 0x02202A48 */
const char *sBgEffect72Screens[13] = {"72s0", "72s1", "72s2", "72s3", "72s4", "72s5", "72s6", "72s7",
    "72s8", "72s9", "72s10", "72s11", "72s12"};
/* 0x02203594 */
const char *sBgEffect73Screens[18] = {"73s0", "73s1", "73s2", "73s3", "73s4", "73s5", "73s6", "73s7",
    "73s8", "73s9", "73s10", "73s11", "73s12", "73s13", "73s14", "73s15", "73s16", "73s17"};
/* 0x022036B4 */
const char *sBgEffect74Screens[20] = {"74s0", "74s1", "74s2", "74s3", "74s4", "74s5", "74s6", "74s7",
    "74s8", "74s9", "74s10", "74s11", "74s12", "74s13", "74s14", "74s15", "74s16", "74s17", "74s18", "74s19"};
/* 0x022027C8 */
const char *sBgEffect75Screens[11] = {"75s0", "75s1", "75s2", "75s3", "75s4", "75s5", "75s6", "75s7", "75s8", "75s9", "75s10"};
/* 0x02201CE4 */
const char *sBgEffect76Screens[1] = {"76s0"};
/* 0x02201DF0 */
const char *sBgEffect77Screens[1] = {"77s0"};
/* 0x02201CE8 */
const char *sBgEffect78Screens[1] = {"78s0"};
/* 0x02201D24 */
const char *sBgEffect79Screens[1] = {"79s0"};
/* 0x02201F84 */
const char *sBgEffect80Screens[6] = {"80s0", "80s1", "80s2", "80s3", "80s4", "80s5"};
/* 0x02202610 */
const char *sBgEffect81Screens[10] = {"81s0", "81s1", "81s2", "81s3", "81s4", "81s5", "81s6", "81s7", "81s8", "81s9"};
/* 0x02202638 */
const char *sBgEffect82Screens[10] = {"82s0", "82s1", "82s2", "82s3", "82s4", "82s5", "82s6", "82s7", "82s8", "82s9"};
/* 0x02202660 */
const char *sBgEffect83Screens[10] = {"83s0", "83s1", "83s2", "83s3", "83s4", "83s5", "83s6", "83s7", "83s8", "83s9"};
/* 0x02202D44 */
const char *sBgEffect84Screens[15] = {"84s0", "84s1", "84s2", "84s3", "84s4", "84s5", "84s6", "84s7",
    "84s8", "84s9", "84s10", "84s11", "84s12", "84s13", "84s14"};
/* 0x02202514 */
const char *sBgEffect85Screens[9] = {"85s0", "85s1", "85s2", "85s3", "85s4", "85s5", "85s6", "85s7", "85s8"};
/* 0x02201DA8 */
const char *sBgEffect86Screens[1] = {"86s0"};
/* 0x022026B0 */
const char *sBgEffect87Screens[10] = {"87s0", "87s1", "87s2", "87s3", "87s4", "87s5", "87s6", "87s7", "87s8", "87s9"};
/* 0x02201C1C */
const char *sBgEffect88Screens[1] = {"88s0"};
/* 0x02201DB4 */
const char *sBgEffect89Screens[1] = {"89s0"};
/* 0x02201DC0 */
const char *sBgEffect90Screens[1] = {"90s0"};
/* 0x02202204 */
const char *sBgEffect91Screens[7] = {"91s0", "91s1", "91s2", "91s3", "91s4", "91s5", "91s6"};
/* 0x02202DBC */
const char *sBgEffect92Screens[15] = {"92s0", "92s1", "92s2", "92s3", "92s4", "92s5", "92s6", "92s7",
    "92s8", "92s9", "92s10", "92s11", "92s12", "92s13", "92s14"};
/* 0x02202DF8 */
const char *sBgEffect93Screens[15] = {"93s0", "93s1", "93s2", "93s3", "93s4", "93s5", "93s6", "93s7",
    "93s8", "93s9", "93s10", "93s11", "93s12", "93s13", "93s14"};
/* 0x02202274 */
const char *sBgEffect94Screens[7] = {"94s0", "94s1", "94s2", "94s3", "94s4", "94s5", "94s6"};
/* 0x02201C20 */
const char *sBgEffect95Screens[1] = {"95s0"};
/* 0x0220284C */
const char *sBgEffect96Screens[11] = {"96s0", "96s1", "96s2", "96s3", "96s4", "96s5", "96s6", "96s7", "96s8", "96s9", "96s10"};
/* 0x022025A4 */
const char *sBgEffect97Screens[9] = {"97s0", "97s1", "97s2", "97s3", "97s4", "97s5", "97s6", "97s7", "97s8"};
/* 0x02201BE0 */
const char *sBgEffect98Screens[1] = {"98s0"};
/* 0x02201CB0 */
const char *sBgEffect99Screens[1] = {"99s0"};
/* 0x02201DA4 */
const char *sBgEffect100Screens[1] = {"100s0"};
/* 0x02201DA0 */
const char *sBgEffect101Screens[1] = {"101s0"};
/* 0x02201EF4 */
const char *sBgEffect102Screens[5] = {"102s0", "102s1", "102s2", "102s3", "102s4"};
/* 0x02201DDC */
const char *sBgEffect103Screens[1] = {"103s0"};
/* 0x02202A18 */
const char *sBgEffect104Screens[12] = {"104s0", "104s1", "104s2", "104s3", "104s4", "104s5", "104s6", "104s7",
    "104s8", "104s9", "104s10", "104s11"};
/* 0x02202494 */
const char *sBgEffect105Screens[8] = {"105s0", "105s1", "105s2", "105s3", "105s4", "105s5", "105s6", "105s7"};
/* 0x02201D9C */
const char *sBgEffect106Screens[1] = {"106s0"};
/* 0x02201CFC */
const char *sBgEffect107Screens[1] = {"107s0"};
/* 0x02201D98 */
const char *sBgEffect108Screens[1] = {"108s0"};
/* 0x02201CBC */
const char *sBgEffect109Screens[1] = {"109s0"};
/* 0x02202074 */
const char *sBgEffect110Screens[6] = {"110s0", "110s1", "110s2", "110s3", "110s4", "110s5"};
/* 0x02201D04 */
const char *sBgEffect111Screens[1] = {"111s0"};
/* 0x02202300 */
const char *sBgEffect112Screens[7] = {"112s0", "112s1", "112s2", "112s3", "112s4", "112s5", "112s6"};
/* 0x0220231C */
const char *sBgEffect113Screens[7] = {"113s0", "113s1", "113s2", "113s3", "113s4", "113s5", "113s6"};
/* 0x02201CC4 */
const char *sBgEffect114Screens[1] = {"114s0"};
/* 0x02201C50 */
const char *sBgEffect115Screens[1] = {"115s0"};
/* 0x02201E24 */
const char *sBgEffect116Screens[1] = {"116s0"};
/* 0x02201D8C */
const char *sBgEffect117Screens[1] = {"117s0"};
/* 0x02202F9C */
const char *sBgEffect118Screens[15] = {"118s0", "118s1", "118s2", "118s3", "118s4", "118s5", "118s6", "118s7",
    "118s8", "118s9", "118s10", "118s11", "118s12", "118s13", "118s14"};
/* 0x02203050 */
const char *sBgEffect119Screens[15] = {"119s0", "119s1", "119s2", "119s3", "119s4", "119s5", "119s6", "119s7",
    "119s8", "119s9", "119s10", "119s11", "119s12", "119s13", "119s14"};
/* 0x02203104 */
const char *sBgEffect120Screens[15] = {"120s0", "120s1", "120s2", "120s3", "120s4", "120s5", "120s6", "120s7",
    "120s8", "120s9", "120s10", "120s11", "120s12", "120s13", "120s14"};
/* 0x02201D28 */
const char *sBgEffect121Screens[1] = {"121s0"};
/* 0x02201CEC */
const char *sBgEffect122Screens[1] = {"122s0"};
/* 0x02201D1C */
const char *sBgEffect123Screens[1] = {"123s0"};
/* 0x02201D14 */
const char *sBgEffect124Screens[1] = {"124s0"};
/* 0x02201D74 */
const char *sBgEffect125Screens[1] = {"125s0"};
/* 0x022028A4 */
const char *sBgEffect126Screens[11] = {"126s0", "126s1", "126s2", "126s3", "126s4", "126s5", "126s6", "126s7", "126s8", "126s9", "126s10"};
/* 0x0220350C */
const char *sBgEffect127Screens[17] = {"127s0", "127s1", "127s2", "127s3", "127s4", "127s5", "127s6", "127s7",
    "127s8", "127s9", "127s10", "127s11", "127s12", "127s13", "127s14", "127s15", "127s16"};
/* 0x02201E50 */
const char *sBgEffect128Screens[1] = {"128s0"};
/* 0x02203140 */
const char *sBgEffect129Screens[15] = {"129s0", "129s1", "129s2", "129s3", "129s4", "129s5", "129s6", "129s7",
    "129s8", "129s9", "129s10", "129s11", "129s12", "129s13", "129s14"};
/* 0x022031B8 */
const char *sBgEffect130Screens[15] = {"130s0", "130s1", "130s2", "130s3", "130s4", "130s5", "130s6", "130s7",
    "130s8", "130s9", "130s10", "130s11", "130s12", "130s13", "130s14"};
/* 0x0220326C */
const char *sBgEffect131Screens[15] = {"131s0", "131s1", "131s2", "131s3", "131s4", "131s5", "131s6", "131s7",
    "131s8", "131s9", "131s10", "131s11", "131s12", "131s13", "131s14"};
/* 0x0220238C */
const char *sBgEffect132Screens[7] = {"132s0", "132s1", "132s2", "132s3", "132s4", "132s5", "132s6"};
/* 0x02201C54 */
const char *sBgEffect133Screens[1] = {"133s0"};
/* 0x02201E40 */
const char *sBgEffect134Screens[1] = {"134s0"};
/* 0x02201BF4 */
const char *sBgEffect135Screens[1] = {"135s0"};
/* 0x02201D60 */
const char *sBgEffect136Screens[1] = {"136s0"};
/* 0x0220335C */
const char *sBgEffect137Screens[15] = {"137s0", "137s1", "137s2", "137s3", "137s4", "137s5", "137s6", "137s7",
    "137s8", "137s9", "137s10", "137s11", "137s12", "137s13", "137s14"};
/* 0x022033D4 */
const char *sBgEffect138Screens[15] = {"138s0", "138s1", "138s2", "138s3", "138s4", "138s5", "138s6", "138s7",
    "138s8", "138s9", "138s10", "138s11", "138s12", "138s13", "138s14"};
/* 0x022027A0 */
const char *sBgEffect139Screens[10] = {"139s0", "139s1", "139s2", "139s3", "139s4", "139s5", "139s6", "139s7", "139s8", "139s9"};
/* 0x02202928 */
const char *sBgEffect140Screens[12] = {"140s0", "140s1", "140s2", "140s3", "140s4", "140s5", "140s6", "140s7",
    "140s8", "140s9", "140s10", "140s11"};
/* 0x02202958 */
const char *sBgEffect141Screens[12] = {"141s0", "141s1", "141s2", "141s3", "141s4", "141s5", "141s6", "141s7",
    "141s8", "141s9", "141s10", "141s11"};
/* 0x02202988 */
const char *sBgEffect142Screens[12] = {"142s0", "142s1", "142s2", "142s3", "142s4", "142s5", "142s6", "142s7",
    "142s8", "142s9", "142s10", "142s11"};
/* 0x02201DF4 */
const char *sBgEffect143Screens[1] = {"143s0"};
/* 0x02201D2C */
const char *sBgEffect144Screens[1] = {"144s0"};
/* 0x022029B8 */
const char *sBgEffect145Screens[12] = {"145s0", "145s1", "145s2", "145s3", "145s4", "145s5", "145s6", "145s7",
    "145s8", "145s9", "145s10", "145s11"};
/* 0x022035DC */
const char *sBgEffect146Screens[18] = {"146s0", "146s1", "146s2", "146s3", "146s4", "146s5", "146s6", "146s7",
    "146s8", "146s9", "146s10", "146s11", "146s12", "146s13", "146s14", "146s15", "146s16", "146s17"};
/* 0x022029E8 */
const char *sBgEffect147Screens[12] = {"147s0", "147s1", "147s2", "147s3", "147s4", "147s5", "147s6", "147s7",
    "147s8", "147s9", "147s10", "147s11"};
/* 0x02201DCC */
const char *sBgEffect148Screens[1] = {"148s0"};
/* 0x02202820 */
const char *sBgEffect149Screens[11] = {"149s0", "149s1", "149s2", "149s3", "149s4", "149s5", "149s6", "149s7", "149s8", "149s9", "149s10"};
/* 0x02201C30 */
const char *sBgEffect150Screens[1] = {"150s0"};
/* 0x02201DAC */
const char *sBgEffect151Screens[1] = {"151s0"};
/* 0x02201E34 */
const char *sBgEffect152Screens[1] = {"152s0"};
/* 0x02201E4C */
const char *sBgEffect153Screens[1] = {"153s0"};
/* 0x022026D8 */
const char *sBgEffect154Screens[10] = {"154s0", "154s1", "154s2", "154s3", "154s4", "154s5", "154s6", "154s7", "154s8", "154s9"};
/* 0x02202700 */
const char *sBgEffect155Screens[10] = {"155s0", "155s1", "155s2", "155s3", "155s4", "155s5", "155s6", "155s7", "155s8", "155s9"};
/* 0x02202728 */
const char *sBgEffect156Screens[10] = {"156s0", "156s1", "156s2", "156s3", "156s4", "156s5", "156s6", "156s7", "156s8", "156s9"};
/* 0x02202EE8 */
const char *sBgEffect157Screens[15] = {"157s0", "157s1", "157s2", "157s3", "157s4", "157s5", "157s6", "157s7",
    "157s8", "157s9", "157s10", "157s11", "157s12", "157s13", "157s14"};
/* 0x022025EC */
const char *sBgEffect158Screens[9] = {"158s0", "158s1", "158s2", "158s3", "158s4", "158s5", "158s6", "158s7", "158s8"};
/* 0x02201E08 */
const char *sBgEffect159Screens[1] = {"159s0"};
/* 0x02203704 */
const char *sBgEffect160Screens[22] = {"160s0", "160s1", "160s2", "160s3", "160s4", "160s5", "160s6", "160s7",
    "160s8", "160s9", "160s10", "160s11", "160s12", "160s13", "160s14", "160s15",
 "160s16", "160s17", "160s18", "160s19", "160s20", "160s21"};

/* 0x022000BC */
const BgEffectFiles gBgEffectFiles[161] = {
    {sBgEffect0Screens, sBgEffect0Images, "0p", "0d"},
    {sBgEffect1Screens, sBgEffect1Images, "1p", "1d"},
    {sBgEffect2Screens, sBgEffect2Images, "2p", "2d"},
    {sBgEffect3Screens, sBgEffect3Images, "3p", "3d"},
    {sBgEffect4Screens, sBgEffect4Images, "4p", "4d"},
    {sBgEffect5Screens, sBgEffect5Images, "5p", "5d"},
    {sBgEffect6Screens, sBgEffect6Images, "6p", "6d"},
    {sBgEffect7Screens, sBgEffect7Images, "7p", "7d"},
    {sBgEffect8Screens, sBgEffect8Images, "8p", "8d"},
    {sBgEffect9Screens, sBgEffect9Images, "9p", "9d"},
    {sBgEffect10Screens, sBgEffect10Images, "10p", "10d"},
    {sBgEffect11Screens, sBgEffect11Images, "11p", "11d"},
    {sBgEffect12Screens, sBgEffect12Images, "12p", "12d"},
    {sBgEffect13Screens, sBgEffect13Images, "13p", "13d"},
    {sBgEffect14Screens, sBgEffect14Images, "14p", "14d"},
    {sBgEffect15Screens, sBgEffect15Images, "15p", "15d"},
    {sBgEffect16Screens, sBgEffect16Images, "16p", "16d"},
    {sBgEffect17Screens, sBgEffect17Images, "17p", "17d"},
    {sBgEffect18Screens, sBgEffect18Images, "18p", "18d"},
    {sBgEffect19Screens, sBgEffect19Images, "19p", "19d"},
    {sBgEffect20Screens, sBgEffect20Images, "20p", "20d"},
    {sBgEffect21Screens, sBgEffect21Images, "21p", "21d"},
    {sBgEffect22Screens, sBgEffect22Images, "22p", "22d"},
    {sBgEffect23Screens, sBgEffect23Images, "23p", "23d"},
    {sBgEffect24Screens, sBgEffect24Images, "24p", "24d"},
    {sBgEffect25Screens, sBgEffect25Images, "25p", "25d"},
    {sBgEffect26Screens, sBgEffect26Images, "26p", "26d"},
    {sBgEffect27Screens, sBgEffect27Images, "27p", "27d"},
    {sBgEffect28Screens, sBgEffect28Images, "28p", "28d"},
    {sBgEffect29Screens, sBgEffect29Images, "29p", "29d"},
    {sBgEffect30Screens, sBgEffect30Images, "30p", "30d"},
    {sBgEffect31Screens, sBgEffect31Images, "31p", "31d"},
    {sBgEffect32Screens, sBgEffect32Images, "32p", "32d"},
    {sBgEffect33Screens, sBgEffect33Images, "33p", "33d"},
    {sBgEffect34Screens, sBgEffect34Images, "34p", "34d"},
    {sBgEffect35Screens, sBgEffect35Images, "35p", "35d"},
    {sBgEffect36Screens, sBgEffect36Images, "36p", "36d"},
    {sBgEffect37Screens, sBgEffect37Images, "37p", "37d"},
    {sBgEffect38Screens, sBgEffect38Images, "38p", "38d"},
    {sBgEffect39Screens, sBgEffect39Images, "39p", "39d"},
    {sBgEffect40Screens, sBgEffect40Images, "40p", "40d"},
    {sBgEffect41Screens, sBgEffect41Images, "41p", "41d"},
    {sBgEffect42Screens, sBgEffect42Images, "42p", "42d"},
    {sBgEffect43Screens, sBgEffect43Images, "43p", "43d"},
    {sBgEffect44Screens, sBgEffect44Images, "44p", "44d"},
    {sBgEffect45Screens, sBgEffect45Images, "45p", "45d"},
    {sBgEffect46Screens, sBgEffect46Images, "46p", "46d"},
    {sBgEffect47Screens, sBgEffect47Images, "47p", "47d"},
    {sBgEffect48Screens, sBgEffect48Images, "48p", "48d"},
    {sBgEffect49Screens, sBgEffect49Images, "49p", "49d"},
    {sBgEffect50Screens, sBgEffect50Images, "50p", "50d"},
    {sBgEffect51Screens, sBgEffect51Images, "51p", "51d"},
    {sBgEffect52Screens, sBgEffect52Images, "52p", "52d"},
    {sBgEffect53Screens, sBgEffect53Images, "53p", "53d"},
    {sBgEffect54Screens, sBgEffect54Images, "54p", "54d"},
    {sBgEffect55Screens, sBgEffect55Images, "55p", "55d"},
    {sBgEffect56Screens, sBgEffect56Images, "56p", "56d"},
    {sBgEffect57Screens, sBgEffect57Images, "57p", "57d"},
    {sBgEffect58Screens, sBgEffect58Images, "58p", "58d"},
    {sBgEffect59Screens, sBgEffect59Images, "59p", "59d"},
    {sBgEffect60Screens, sBgEffect60Images, "60p", "60d"},
    {sBgEffect61Screens, sBgEffect61Images, "61p", "61d"},
    {sBgEffect62Screens, sBgEffect62Images, "62p", "62d"},
    {sBgEffect63Screens, sBgEffect63Images, "63p", "63d"},
    {sBgEffect64Screens, sBgEffect64Images, "64p", "64d"},
    {sBgEffect65Screens, sBgEffect65Images, "65p", "65d"},
    {sBgEffect66Screens, sBgEffect66Images, "66p", "66d"},
    {sBgEffect67Screens, sBgEffect67Images, "67p", "67d"},
    {sBgEffect68Screens, sBgEffect68Images, "68p", "68d"},
    {sBgEffect69Screens, sBgEffect69Images, "69p", "69d"},
    {sBgEffect70Screens, sBgEffect70Images, "70p", "70d"},
    {sBgEffect71Screens, sBgEffect71Images, "71p", "71d"},
    {sBgEffect72Screens, sBgEffect72Images, "72p", "72d"},
    {sBgEffect73Screens, sBgEffect73Images, "73p", "73d"},
    {sBgEffect74Screens, sBgEffect74Images, "74p", "74d"},
    {sBgEffect75Screens, sBgEffect75Images, "75p", "75d"},
    {sBgEffect76Screens, sBgEffect76Images, "76p", "76d"},
    {sBgEffect77Screens, sBgEffect77Images, "77p", "77d"},
    {sBgEffect78Screens, sBgEffect78Images, "78p", "78d"},
    {sBgEffect79Screens, sBgEffect79Images, "79p", "79d"},
    {sBgEffect80Screens, sBgEffect80Images, "80p", "80d"},
    {sBgEffect81Screens, sBgEffect81Images, "81p", "81d"},
    {sBgEffect82Screens, sBgEffect82Images, "82p", "82d"},
    {sBgEffect83Screens, sBgEffect83Images, "83p", "83d"},
    {sBgEffect84Screens, sBgEffect84Images, "84p", "84d"},
    {sBgEffect85Screens, sBgEffect85Images, "85p", "85d"},
    {sBgEffect86Screens, sBgEffect86Images, "86p", "86d"},
    {sBgEffect87Screens, sBgEffect87Images, "87p", "87d"},
    {sBgEffect88Screens, sBgEffect88Images, "88p", "88d"},
    {sBgEffect89Screens, sBgEffect89Images, "89p", "89d"},
    {sBgEffect90Screens, sBgEffect90Images, "90p", "90d"},
    {sBgEffect91Screens, sBgEffect91Images, "91p", "91d"},
    {sBgEffect92Screens, sBgEffect92Images, "92p", "92d"},
    {sBgEffect93Screens, sBgEffect93Images, "93p", "93d"},
    {sBgEffect94Screens, sBgEffect94Images, "94p", "94d"},
    {sBgEffect95Screens, sBgEffect95Images, "95p", "95d"},
    {sBgEffect96Screens, sBgEffect96Images, "96p", "96d"},
    {sBgEffect97Screens, sBgEffect97Images, "97p", "97d"},
    {sBgEffect98Screens, sBgEffect98Images, "98p", "98d"},
    {sBgEffect99Screens, sBgEffect99Images, "99p", "99d"},
    {sBgEffect100Screens, sBgEffect100Images, "100p", "100d"},
    {sBgEffect101Screens, sBgEffect101Images, "101p", "101d"},
    {sBgEffect102Screens, sBgEffect102Images, "102p", "102d"},
    {sBgEffect103Screens, sBgEffect103Images, "103p", "103d"},
    {sBgEffect104Screens, sBgEffect104Images, "104p", "104d"},
    {sBgEffect105Screens, sBgEffect105Images, "105p", "105d"},
    {sBgEffect106Screens, sBgEffect106Images, "106p", "106d"},
    {sBgEffect107Screens, sBgEffect107Images, "107p", "107d"},
    {sBgEffect108Screens, sBgEffect108Images, "108p", "108d"},
    {sBgEffect109Screens, sBgEffect109Images, "109p", "109d"},
    {sBgEffect110Screens, sBgEffect110Images, "110p", "110d"},
    {sBgEffect111Screens, sBgEffect111Images, "111p", "111d"},
    {sBgEffect112Screens, sBgEffect112Images, "112p", "112d"},
    {sBgEffect113Screens, sBgEffect113Images, "113p", "113d"},
    {sBgEffect114Screens, sBgEffect114Images, "114p", "114d"},
    {sBgEffect115Screens, sBgEffect115Images, "115p", "115d"},
    {sBgEffect116Screens, sBgEffect116Images, "116p", "116d"},
    {sBgEffect117Screens, sBgEffect117Images, "117p", "117d"},
    {sBgEffect118Screens, sBgEffect118Images, "118p", "118d"},
    {sBgEffect119Screens, sBgEffect119Images, "119p", "119d"},
    {sBgEffect120Screens, sBgEffect120Images, "120p", "120d"},
    {sBgEffect121Screens, sBgEffect121Images, "121p", "121d"},
    {sBgEffect122Screens, sBgEffect122Images, "122p", "122d"},
    {sBgEffect123Screens, sBgEffect123Images, "123p", "123d"},
    {sBgEffect124Screens, sBgEffect124Images, "124p", "124d"},
    {sBgEffect125Screens, sBgEffect125Images, "125p", "125d"},
    {sBgEffect126Screens, sBgEffect126Images, "126p", "126d"},
    {sBgEffect127Screens, sBgEffect127Images, "127p", "127d"},
    {sBgEffect128Screens, sBgEffect128Images, "128p", "128d"},
    {sBgEffect129Screens, sBgEffect129Images, "129p", "129d"},
    {sBgEffect130Screens, sBgEffect130Images, "130p", "130d"},
    {sBgEffect131Screens, sBgEffect131Images, "131p", "131d"},
    {sBgEffect132Screens, sBgEffect132Images, "132p", "132d"},
    {sBgEffect133Screens, sBgEffect133Images, "133p", "133d"},
    {sBgEffect134Screens, sBgEffect134Images, "134p", "134d"},
    {sBgEffect135Screens, sBgEffect135Images, "135p", "135d"},
    {sBgEffect136Screens, sBgEffect136Images, "136p", "136d"},
    {sBgEffect137Screens, sBgEffect137Images, "137p", "137d"},
    {sBgEffect138Screens, sBgEffect138Images, "138p", "138d"},
    {sBgEffect139Screens, sBgEffect139Images, "139p", "139d"},
    {sBgEffect140Screens, sBgEffect140Images, "140p", "140d"},
    {sBgEffect141Screens, sBgEffect141Images, "141p", "141d"},
    {sBgEffect142Screens, sBgEffect142Images, "142p", "142d"},
    {sBgEffect143Screens, sBgEffect143Images, "143p", "143d"},
    {sBgEffect144Screens, sBgEffect144Images, "144p", "144d"},
    {sBgEffect145Screens, sBgEffect145Images, "145p", "145d"},
    {sBgEffect146Screens, sBgEffect146Images, "146p", "146d"},
    {sBgEffect147Screens, sBgEffect147Images, "147p", "147d"},
    {sBgEffect148Screens, sBgEffect148Images, "148p", "148d"},
    {sBgEffect149Screens, sBgEffect149Images, "149p", "149d"},
    {sBgEffect150Screens, sBgEffect150Images, "150p", "150d"},
    {sBgEffect151Screens, sBgEffect151Images, "151p", "151d"},
    {sBgEffect152Screens, sBgEffect152Images, "152p", "152d"},
    {sBgEffect153Screens, sBgEffect153Images, "153p", "153d"},
    {sBgEffect154Screens, sBgEffect154Images, "154p", "154d"},
    {sBgEffect155Screens, sBgEffect155Images, "155p", "155d"},
    {sBgEffect156Screens, sBgEffect156Images, "156p", "156d"},
    {sBgEffect157Screens, sBgEffect157Images, "157p", "157d"},
    {sBgEffect158Screens, sBgEffect158Images, "158p", "158d"},
    {sBgEffect159Screens, sBgEffect159Images, "159p", "159d"},
    {sBgEffect160Screens, sBgEffect160Images, "160p", "160d"},
};
