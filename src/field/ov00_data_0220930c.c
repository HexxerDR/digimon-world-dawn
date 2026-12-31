/* Overlay 0, data only: the file names of the town and field maps 0-264, and one table of numbers per map.
 * Used by the map files 02200578, 02203EE8 and 02204B48. Contents taken from the ROM by a script (work_nt1\gen00.py).
 * .rodata 0x0220930C, .data 0x0220EF28. No special flags.
 * The definitions stand in the same order as in the same file of Digimon World DS (its overlay 0):
 * layer a, layer b, layer c, the other tables, the numbers. */
#include "types.h"

/* layer a: palette, characters, screen of every map */
char *const D_02209FFC[3] = {"0a.p", "0a.c", "0a.s"};
char *const D_0220A008[3] = {"1a.p", "1a.c", "1a.s"};
char *const D_0220A020[3] = {"2a.p", "2a.c", "2a.s"};
char *const D_0220A038[3] = {"3a.p", "3a.c", "3a.s"};
char *const D_0220A044[3] = {"4a.p", "4a.c", "4a.s"};
char *const D_0220A05C[3] = {"5a.p", "5a.c", "5a.s"};
char *const D_0220A074[3] = {"6a.p", "6a.c", "6a.s"};
char *const D_0220A080[3] = {"7a.p", "7a.c", "7a.s"};
char *const D_0220A098[3] = {"8a.p", "8a.c", "8a.s"};
char *const D_0220A0B0[3] = {"9a.p", "9a.c", "9a.s"};
char *const D_0220A0BC[3] = {"10a.p", "10a.c", "10a.s"};
char *const D_0220A0D4[3] = {"11a.p", "11a.c", "11a.s"};
char *const D_0220A0EC[3] = {"12a.p", "12a.c", "12a.s"};
char *const D_0220A0F8[3] = {"13a.p", "13a.c", "13a.s"};
char *const D_0220A110[3] = {"14a.p", "14a.c", "14a.s"};
char *const D_0220A128[3] = {"15a.p", "15a.c", "15a.s"};
char *const D_0220A134[3] = {"16a.p", "16a.c", "16a.s"};
char *const D_0220A14C[3] = {"17a.p", "17a.c", "17a.s"};
char *const D_0220A164[3] = {"18a.p", "18a.c", "18a.s"};
char *const D_0220A170[3] = {"19a.p", "19a.c", "19a.s"};
char *const D_0220A188[3] = {"20a.p", "20a.c", "20a.s"};
char *const D_0220A1A0[3] = {"21a.p", "21a.c", "21a.s"};
char *const D_0220A1AC[3] = {"22a.p", "22a.c", "22a.s"};
char *const D_0220A1C4[3] = {"23a.p", "23a.c", "23a.s"};
char *const D_0220A1DC[3] = {"24a.p", "24a.c", "24a.s"};
char *const D_0220A1E8[3] = {"25a.p", "25a.c", "25a.s"};
char *const D_0220A200[3] = {"26a.p", "26a.c", "26a.s"};
char *const D_0220A218[3] = {"27a.p", "27a.c", "27a.s"};
char *const D_0220A224[3] = {"28a.p", "28a.c", "28a.s"};
char *const D_0220A23C[3] = {"29a.p", "29a.c", "29a.s"};
char *const D_0220A254[3] = {"30a.p", "30a.c", "30a.s"};
char *const D_0220A260[3] = {"31a.p", "31a.c", "31a.s"};
char *const D_0220A278[3] = {"32a.p", "32a.c", "32a.s"};
char *const D_0220A290[3] = {"33a.p", "33a.c", "33a.s"};
char *const D_0220A29C[3] = {"34a.p", "34a.c", "34a.s"};
char *const D_0220A2B4[3] = {"35a.p", "35a.c", "35a.s"};
char *const D_0220A2CC[3] = {"36a.p", "36a.c", "36a.s"};
char *const D_0220A2D8[3] = {"37a.p", "37a.c", "37a.s"};
char *const D_0220A2F0[3] = {"38a.p", "38a.c", "38a.s"};
char *const D_0220A308[3] = {"39a.p", "39a.c", "39a.s"};
char *const D_0220A314[3] = {"40a.p", "40a.c", "40a.s"};
char *const D_0220A32C[3] = {"41a.p", "41a.c", "41a.s"};
char *const D_0220A344[3] = {"42a.p", "42a.c", "42a.s"};
char *const D_0220A350[3] = {"43a.p", "43a.c", "43a.s"};
char *const D_0220A368[3] = {"44a.p", "44a.c", "44a.s"};
char *const D_0220A380[3] = {"45a.p", "45a.c", "45a.s"};
char *const D_0220A38C[3] = {"46a.p", "46a.c", "46a.s"};
char *const D_0220A3A4[3] = {"47a.p", "47a.c", "47a.s"};
char *const D_0220A3BC[3] = {"48a.p", "48a.c", "48a.s"};
char *const D_0220A3C8[3] = {"49a.p", "49a.c", "49a.s"};
char *const D_0220A3E0[3] = {"50a.p", "50a.c", "50a.s"};
char *const D_0220A3F8[3] = {"51a.p", "51a.c", "51a.s"};
char *const D_0220A404[3] = {"52a.p", "52a.c", "52a.s"};
char *const D_0220A41C[3] = {"53a.p", "53a.c", "53a.s"};
char *const D_0220A434[3] = {"54a.p", "54a.c", "54a.s"};
char *const D_0220A440[3] = {"55a.p", "55a.c", "55a.s"};
char *const D_0220A458[3] = {"56a.p", "56a.c", "56a.s"};
char *const D_0220A470[3] = {"57a.p", "57a.c", "57a.s"};
char *const D_0220A47C[3] = {"58a.p", "58a.c", "58a.s"};
char *const D_0220A494[3] = {"59a.p", "59a.c", "59a.s"};
char *const D_0220A4AC[3] = {"60a.p", "60a.c", "60a.s"};
char *const D_0220A4B8[3] = {"61a.p", "61a.c", "61a.s"};
char *const D_0220A4D0[3] = {"62a.p", "62a.c", "62a.s"};
char *const D_0220A4E8[3] = {"63a.p", "63a.c", "63a.s"};
char *const D_0220A4F4[3] = {"64a.p", "64a.c", "64a.s"};
char *const D_0220A50C[3] = {"65a.p", "65a.c", "65a.s"};
char *const D_0220A524[3] = {"66a.p", "66a.c", "66a.s"};
char *const D_0220A530[3] = {"67a.p", "67a.c", "67a.s"};
char *const D_0220A548[3] = {"68a.p", "68a.c", "68a.s"};
char *const D_0220A560[3] = {"69a.p", "69a.c", "69a.s"};
char *const D_0220A56C[3] = {"70a.p", "70a.c", "70a.s"};
char *const D_0220A584[3] = {"71a.p", "71a.c", "71a.s"};
char *const D_0220A59C[3] = {"72a.p", "72a.c", "72a.s"};
char *const D_0220A5A8[3] = {"73a.p", "73a.c", "73a.s"};
char *const D_0220A5C0[3] = {"74a.p", "74a.c", "74a.s"};
char *const D_0220A5D8[3] = {"75a.p", "75a.c", "75a.s"};
char *const D_0220A5E4[3] = {"76a.p", "76a.c", "76a.s"};
char *const D_0220A5FC[3] = {"77a.p", "77a.c", "77a.s"};
char *const D_0220A614[3] = {"78a.p", "78a.c", "78a.s"};
char *const D_0220A620[3] = {"79a.p", "79a.c", "79a.s"};
char *const D_0220A638[3] = {"80a.p", "80a.c", "80a.s"};
char *const D_0220A650[3] = {"81a.p", "81a.c", "81a.s"};
char *const D_0220A65C[3] = {"82a.p", "82a.c", "82a.s"};
char *const D_0220A674[3] = {"83a.p", "83a.c", "83a.s"};
char *const D_0220A68C[3] = {"84a.p", "84a.c", "84a.s"};
char *const D_0220A698[3] = {"85a.p", "85a.c", "85a.s"};
char *const D_0220A6B0[3] = {"86a.p", "86a.c", "86a.s"};
char *const D_0220A6C8[3] = {"87a.p", "87a.c", "87a.s"};
char *const D_0220A6D4[3] = {"88a.p", "88a.c", "88a.s"};
char *const D_0220A6EC[3] = {"89a.p", "89a.c", "89a.s"};
char *const D_0220A704[3] = {"90a.p", "90a.c", "90a.s"};
char *const D_0220A710[3] = {"91a.p", "91a.c", "91a.s"};
char *const D_0220A728[3] = {"92a.p", "92a.c", "92a.s"};
char *const D_0220A740[3] = {"93a.p", "93a.c", "93a.s"};
char *const D_0220A74C[3] = {"94a.p", "94a.c", "94a.s"};
char *const D_0220A764[3] = {"95a.p", "95a.c", "95a.s"};
char *const D_0220A77C[3] = {"96a.p", "96a.c", "96a.s"};
char *const D_0220A788[3] = {"97a.p", "97a.c", "97a.s"};
char *const D_0220A7A0[3] = {"98a.p", "98a.c", "98a.s"};
char *const D_0220A7B8[3] = {"99a.p", "99a.c", "99a.s"};
char *const D_0220A7C4[3] = {"100a.p", "100a.c", "100a.s"};
char *const D_0220A7DC[3] = {"101a.p", "101a.c", "101a.s"};
char *const D_0220A7F4[3] = {"102a.p", "102a.c", "102a.s"};
char *const D_0220A800[3] = {"103a.p", "103a.c", "103a.s"};
char *const D_0220A818[3] = {"104a.p", "104a.c", "104a.s"};
char *const D_0220A830[3] = {"105a.p", "105a.c", "105a.s"};
char *const D_0220A83C[3] = {"106a.p", "106a.c", "106a.s"};
char *const D_0220A854[3] = {"107a.p", "107a.c", "107a.s"};
char *const D_0220A86C[3] = {"108a.p", "108a.c", "108a.s"};
char *const D_0220A878[3] = {"109a.p", "109a.c", "109a.s"};
char *const D_0220A890[3] = {"110a.p", "110a.c", "110a.s"};
char *const D_0220A8A8[3] = {"111a.p", "111a.c", "111a.s"};
char *const D_0220A8B4[3] = {"112a.p", "112a.c", "112a.s"};
char *const D_0220A8CC[3] = {"113a.p", "113a.c", "113a.s"};
char *const D_0220A8E4[3] = {"114a.p", "114a.c", "114a.s"};
char *const D_0220A8F0[3] = {"115a.p", "115a.c", "115a.s"};
char *const D_0220A908[3] = {"116a.p", "116a.c", "116a.s"};
char *const D_0220A920[3] = {"117a.p", "117a.c", "117a.s"};
char *const D_0220A92C[3] = {"118a.p", "118a.c", "118a.s"};
char *const D_0220A944[3] = {"119a.p", "119a.c", "119a.s"};
char *const D_0220A95C[3] = {"120a.p", "120a.c", "120a.s"};
char *const D_0220A968[3] = {"121a.p", "121a.c", "121a.s"};
char *const D_0220A980[3] = {"122a.p", "122a.c", "122a.s"};
char *const D_0220A998[3] = {"123a.p", "123a.c", "123a.s"};
char *const D_0220A9A4[3] = {"124a.p", "124a.c", "124a.s"};
char *const D_0220A9BC[3] = {"125a.p", "125a.c", "125a.s"};
char *const D_0220A9D4[3] = {"126a.p", "126a.c", "126a.s"};
char *const D_0220A9E0[3] = {"127a.p", "127a.c", "127a.s"};
char *const D_0220A9F8[3] = {"128a.p", "128a.c", "128a.s"};
char *const D_0220AA10[3] = {"129a.p", "129a.c", "129a.s"};
char *const D_0220AA1C[3] = {"130a.p", "130a.c", "130a.s"};
char *const D_0220AA34[3] = {"131a.p", "131a.c", "131a.s"};
char *const D_0220AA4C[3] = {"132a.p", "132a.c", "132a.s"};
char *const D_0220AA58[3] = {"133a.p", "133a.c", "133a.s"};
char *const D_0220AA70[3] = {"134a.p", "134a.c", "134a.s"};
char *const D_0220AA88[3] = {"135a.p", "135a.c", "135a.s"};
char *const D_0220AA94[3] = {"136a.p", "136a.c", "136a.s"};
char *const D_0220AAAC[3] = {"137a.p", "137a.c", "137a.s"};
char *const D_0220AAC4[3] = {"138a.p", "138a.c", "138a.s"};
char *const D_0220AAD0[3] = {"139a.p", "139a.c", "139a.s"};
char *const D_0220AAE8[3] = {"140a.p", "140a.c", "140a.s"};
char *const D_0220AB00[3] = {"141a.p", "141a.c", "141a.s"};
char *const D_0220AB0C[3] = {"142a.p", "142a.c", "142a.s"};
char *const D_0220AB24[3] = {"143a.p", "143a.c", "143a.s"};
char *const D_0220AB3C[3] = {"144a.p", "144a.c", "144a.s"};
char *const D_0220AB48[3] = {"145a.p", "145a.c", "145a.s"};
char *const D_0220AB60[3] = {"146a.p", "146a.c", "146a.s"};
char *const D_0220AB78[3] = {"147a.p", "147a.c", "147a.s"};
char *const D_0220AB84[3] = {"148a.p", "148a.c", "148a.s"};
char *const D_0220AB9C[3] = {"149a.p", "149a.c", "149a.s"};
char *const D_0220ABB4[3] = {"150a.p", "150a.c", "150a.s"};
char *const D_0220ABC0[3] = {"151a.p", "151a.c", "151a.s"};
char *const D_0220ABD8[3] = {"152a.p", "152a.c", "152a.s"};
char *const D_02209318[3] = {"153a.p", "153a.c", "153a.s"};
char *const D_02209324[3] = {"154a.p", "154a.c", "154a.s"};
char *const D_0220933C[3] = {"155a.p", "155a.c", "155a.s"};
char *const D_02209354[3] = {"156a.p", "156a.c", "156a.s"};
char *const D_02209360[3] = {"157a.p", "157a.c", "157a.s"};
char *const D_02209378[3] = {"158a.p", "158a.c", "158a.s"};
char *const D_02209390[3] = {"159a.p", "159a.c", "159a.s"};
char *const D_0220939C[3] = {"160a.p", "160a.c", "160a.s"};
char *const D_022093B4[3] = {"161a.p", "161a.c", "161a.s"};
char *const D_022093CC[3] = {"162a.p", "162a.c", "162a.s"};
char *const D_022093D8[3] = {"163a.p", "163a.c", "163a.s"};
char *const D_022093F0[3] = {"164a.p", "164a.c", "164a.s"};
char *const D_02209408[3] = {"165a.p", "165a.c", "165a.s"};
char *const D_02209414[3] = {"166a.p", "166a.c", "166a.s"};
char *const D_0220942C[3] = {"167a.p", "167a.c", "167a.s"};
char *const D_02209444[3] = {"168a.p", "168a.c", "168a.s"};
char *const D_02209450[3] = {"169a.p", "169a.c", "169a.s"};
char *const D_02209468[3] = {"170a.p", "170a.c", "170a.s"};
char *const D_02209480[3] = {"171a.p", "171a.c", "171a.s"};
char *const D_0220948C[3] = {"172a.p", "172a.c", "172a.s"};
char *const D_022094A4[3] = {"173a.p", "173a.c", "173a.s"};
char *const D_022094BC[3] = {"174a.p", "174a.c", "174a.s"};
char *const D_022094C8[3] = {"175a.p", "175a.c", "175a.s"};
char *const D_022094E0[3] = {"176a.p", "176a.c", "176a.s"};
char *const D_022094F8[3] = {"177a.p", "177a.c", "177a.s"};
char *const D_02209504[3] = {"178a.p", "178a.c", "178a.s"};
char *const D_0220951C[3] = {"179a.p", "179a.c", "179a.s"};
char *const D_02209534[3] = {"180a.p", "180a.c", "180a.s"};
char *const D_02209540[3] = {"181a.p", "181a.c", "181a.s"};
char *const D_02209558[3] = {"182a.p", "182a.c", "182a.s"};
char *const D_02209570[3] = {"183a.p", "183a.c", "183a.s"};
char *const D_0220957C[3] = {"184a.p", "184a.c", "184a.s"};
char *const D_02209594[3] = {"185a.p", "185a.c", "185a.s"};
char *const D_022095AC[3] = {"186a.p", "186a.c", "186a.s"};
char *const D_022095B8[3] = {"187a.p", "187a.c", "187a.s"};
char *const D_022095D0[3] = {"188a.p", "188a.c", "188a.s"};
char *const D_022095E8[3] = {"189a.p", "189a.c", "189a.s"};
char *const D_022095F4[3] = {"190a.p", "190a.c", "190a.s"};
char *const D_0220960C[3] = {"191a.p", "191a.c", "191a.s"};
char *const D_02209624[3] = {"192a.p", "192a.c", "192a.s"};
char *const D_02209630[3] = {"193a.p", "193a.c", "193a.s"};
char *const D_02209648[3] = {"194a.p", "194a.c", "194a.s"};
char *const D_02209660[3] = {"195a.p", "195a.c", "195a.s"};
char *const D_0220966C[3] = {"196a.p", "196a.c", "196a.s"};
char *const D_02209684[3] = {"197a.p", "197a.c", "197a.s"};
char *const D_0220969C[3] = {"198a.p", "198a.c", "198a.s"};
char *const D_022096A8[3] = {"199a.p", "199a.c", "199a.s"};
char *const D_022096C0[3] = {"200a.p", "200a.c", "200a.s"};
char *const D_022096D8[3] = {"201a.p", "201a.c", "201a.s"};
char *const D_022096E4[3] = {"202a.p", "202a.c", "202a.s"};
char *const D_022096FC[3] = {"203a.p", "203a.c", "203a.s"};
char *const D_02209714[3] = {"204a.p", "204a.c", "204a.s"};
char *const D_02209720[3] = {"205a.p", "205a.c", "205a.s"};
char *const D_02209738[3] = {"206a.p", "206a.c", "206a.s"};
char *const D_02209750[3] = {"207a.p", "207a.c", "207a.s"};
char *const D_0220975C[3] = {"208a.p", "208a.c", "208a.s"};
char *const D_02209774[3] = {"209a.p", "209a.c", "209a.s"};
char *const D_0220978C[3] = {"210a.p", "210a.c", "210a.s"};
char *const D_02209798[3] = {"211a.p", "211a.c", "211a.s"};
char *const D_022097B0[3] = {"212a.p", "212a.c", "212a.s"};
char *const D_022097C8[3] = {"213a.p", "213a.c", "213a.s"};
char *const D_022097D4[3] = {"214a.p", "214a.c", "214a.s"};
char *const D_022097EC[3] = {"215a.p", "215a.c", "215a.s"};
char *const D_02209804[3] = {"216a.p", "216a.c", "216a.s"};
char *const D_02209810[3] = {"217a.p", "217a.c", "217a.s"};
char *const D_02209828[3] = {"218a.p", "218a.c", "218a.s"};
char *const D_02209840[3] = {"219a.p", "219a.c", "219a.s"};
char *const D_0220984C[3] = {"220a.p", "220a.c", "220a.s"};
char *const D_02209864[3] = {"221a.p", "221a.c", "221a.s"};
char *const D_0220987C[3] = {"222a.p", "222a.c", "222a.s"};
char *const D_02209888[3] = {"223a.p", "223a.c", "223a.s"};
char *const D_022098A0[3] = {"224a.p", "224a.c", "224a.s"};
char *const D_022098B8[3] = {"225a.p", "225a.c", "225a.s"};
char *const D_022098C4[3] = {"226a.p", "226a.c", "226a.s"};
char *const D_022098DC[3] = {"227a.p", "227a.c", "227a.s"};
char *const D_022098F4[3] = {"228a.p", "228a.c", "228a.s"};
char *const D_02209900[3] = {"229a.p", "229a.c", "229a.s"};
char *const D_02209918[3] = {"230a.p", "230a.c", "230a.s"};
char *const D_02209930[3] = {"231a.p", "231a.c", "231a.s"};
char *const D_0220993C[3] = {"232a.p", "232a.c", "232a.s"};
char *const D_02209954[3] = {"233a.p", "233a.c", "233a.s"};
char *const D_0220996C[3] = {"234a.p", "234a.c", "234a.s"};
char *const D_02209978[3] = {"235a.p", "235a.c", "235a.s"};
char *const D_02209990[3] = {"236a.p", "236a.c", "236a.s"};
char *const D_022099A8[3] = {"237a.p", "237a.c", "237a.s"};
char *const D_022099B4[3] = {"238a.p", "238a.c", "238a.s"};
char *const D_022099CC[3] = {"239a.p", "239a.c", "239a.s"};
char *const D_022099E4[3] = {"240a.p", "240a.c", "240a.s"};
char *const D_022099F0[3] = {"241a.p", "241a.c", "241a.s"};
char *const D_02209A08[3] = {"242a.p", "242a.c", "242a.s"};
char *const D_02209A20[3] = {"243a.p", "243a.c", "243a.s"};
char *const D_02209A2C[3] = {"244a.p", "244a.c", "244a.s"};
char *const D_02209A44[3] = {"245a.p", "245a.c", "245a.s"};
char *const D_02209A5C[3] = {"246a.p", "246a.c", "246a.s"};
char *const D_02209A68[3] = {"247a.p", "247a.c", "247a.s"};
char *const D_02209A80[3] = {"248a.p", "248a.c", "248a.s"};
char *const D_02209A98[3] = {"249a.p", "249a.c", "249a.s"};
char *const D_02209AA4[3] = {"250a.p", "250a.c", "250a.s"};
char *const D_02209ABC[3] = {"251a.p", "251a.c", "251a.s"};
char *const D_02209AD4[3] = {"252a.p", "252a.c", "252a.s"};
char *const D_02209AE0[3] = {"253a.p", "253a.c", "253a.s"};
char *const D_02209AF8[3] = {"254a.p", "254a.c", "254a.s"};
char *const D_02209B10[3] = {"255a.p", "255a.c", "255a.s"};
char *const D_02209B1C[3] = {"256a.p", "256a.c", "256a.s"};
char *const D_02209B34[3] = {"257a.p", "257a.c", "257a.s"};
char *const D_02209B4C[3] = {"258a.p", "258a.c", "258a.s"};
char *const D_02209B58[3] = {"259a.p", "259a.c", "259a.s"};
char *const D_02209B70[3] = {"260a.p", "260a.c", "260a.s"};
char *const D_02209B88[3] = {"261a.p", "261a.c", "261a.s"};
char *const D_02209B94[3] = {"262a.p", "262a.c", "262a.s"};
char *const D_02209BAC[3] = {"263a.p", "263a.c", "263a.s"};
char *const D_02209BB8[3] = {"264a.p", "264a.c", "264a.s"};
char *const *D_0221353C[265] = {
    D_02209FFC, D_0220A008, D_0220A020, D_0220A038, D_0220A044, D_0220A05C,
    D_0220A074, D_0220A080, D_0220A098, D_0220A0B0, D_0220A0BC, D_0220A0D4,
    D_0220A0EC, D_0220A0F8, D_0220A110, D_0220A128, D_0220A134, D_0220A14C,
    D_0220A164, D_0220A170, D_0220A188, D_0220A1A0, D_0220A1AC, D_0220A1C4,
    D_0220A1DC, D_0220A1E8, D_0220A200, D_0220A218, D_0220A224, D_0220A23C,
    D_0220A254, D_0220A260, D_0220A278, D_0220A290, D_0220A29C, D_0220A2B4,
    D_0220A2CC, D_0220A2D8, D_0220A2F0, D_0220A308, D_0220A314, D_0220A32C,
    D_0220A344, D_0220A350, D_0220A368, D_0220A380, D_0220A38C, D_0220A3A4,
    D_0220A3BC, D_0220A3C8, D_0220A3E0, D_0220A3F8, D_0220A404, D_0220A41C,
    D_0220A434, D_0220A440, D_0220A458, D_0220A470, D_0220A47C, D_0220A494,
    D_0220A4AC, D_0220A4B8, D_0220A4D0, D_0220A4E8, D_0220A4F4, D_0220A50C,
    D_0220A524, D_0220A530, D_0220A548, D_0220A560, D_0220A56C, D_0220A584,
    D_0220A59C, D_0220A5A8, D_0220A5C0, D_0220A5D8, D_0220A5E4, D_0220A5FC,
    D_0220A614, D_0220A620, D_0220A638, D_0220A650, D_0220A65C, D_0220A674,
    D_0220A68C, D_0220A698, D_0220A6B0, D_0220A6C8, D_0220A6D4, D_0220A6EC,
    D_0220A704, D_0220A710, D_0220A728, D_0220A740, D_0220A74C, D_0220A764,
    D_0220A77C, D_0220A788, D_0220A7A0, D_0220A7B8, D_0220A7C4, D_0220A7DC,
    D_0220A7F4, D_0220A800, D_0220A818, D_0220A830, D_0220A83C, D_0220A854,
    D_0220A86C, D_0220A878, D_0220A890, D_0220A8A8, D_0220A8B4, D_0220A8CC,
    D_0220A8E4, D_0220A8F0, D_0220A908, D_0220A920, D_0220A92C, D_0220A944,
    D_0220A95C, D_0220A968, D_0220A980, D_0220A998, D_0220A9A4, D_0220A9BC,
    D_0220A9D4, D_0220A9E0, D_0220A9F8, D_0220AA10, D_0220AA1C, D_0220AA34,
    D_0220AA4C, D_0220AA58, D_0220AA70, D_0220AA88, D_0220AA94, D_0220AAAC,
    D_0220AAC4, D_0220AAD0, D_0220AAE8, D_0220AB00, D_0220AB0C, D_0220AB24,
    D_0220AB3C, D_0220AB48, D_0220AB60, D_0220AB78, D_0220AB84, D_0220AB9C,
    D_0220ABB4, D_0220ABC0, D_0220ABD8, D_02209318, D_02209324, D_0220933C,
    D_02209354, D_02209360, D_02209378, D_02209390, D_0220939C, D_022093B4,
    D_022093CC, D_022093D8, D_022093F0, D_02209408, D_02209414, D_0220942C,
    D_02209444, D_02209450, D_02209468, D_02209480, D_0220948C, D_022094A4,
    D_022094BC, D_022094C8, D_022094E0, D_022094F8, D_02209504, D_0220951C,
    D_02209534, D_02209540, D_02209558, D_02209570, D_0220957C, D_02209594,
    D_022095AC, D_022095B8, D_022095D0, D_022095E8, D_022095F4, D_0220960C,
    D_02209624, D_02209630, D_02209648, D_02209660, D_0220966C, D_02209684,
    D_0220969C, D_022096A8, D_022096C0, D_022096D8, D_022096E4, D_022096FC,
    D_02209714, D_02209720, D_02209738, D_02209750, D_0220975C, D_02209774,
    D_0220978C, D_02209798, D_022097B0, D_022097C8, D_022097D4, D_022097EC,
    D_02209804, D_02209810, D_02209828, D_02209840, D_0220984C, D_02209864,
    D_0220987C, D_02209888, D_022098A0, D_022098B8, D_022098C4, D_022098DC,
    D_022098F4, D_02209900, D_02209918, D_02209930, D_0220993C, D_02209954,
    D_0220996C, D_02209978, D_02209990, D_022099A8, D_022099B4, D_022099CC,
    D_022099E4, D_022099F0, D_02209A08, D_02209A20, D_02209A2C, D_02209A44,
    D_02209A5C, D_02209A68, D_02209A80, D_02209A98, D_02209AA4, D_02209ABC,
    D_02209AD4, D_02209AE0, D_02209AF8, D_02209B10, D_02209B1C, D_02209B34,
    D_02209B4C, D_02209B58, D_02209B70, D_02209B88, D_02209B94, D_02209BAC,
    D_02209BB8,
};

/* layer b, the same */
char *const D_02209BC4[3] = {0, "0b.c", "0b.s"};
char *const D_02209BD0[3] = {0, "1b.c", "1b.s"};
char *const D_02209BDC[3] = {0, "2b.c", "2b.s"};
char *const D_02209BE8[3] = {0, "3b.c", "3b.s"};
char *const D_02209BF4[3] = {0, "4b.c", "4b.s"};
char *const D_02209C00[3] = {0, "5b.c", "5b.s"};
char *const D_02209C0C[3] = {0, "6b.c", "6b.s"};
char *const D_02209C18[3] = {0, "7b.c", "7b.s"};
char *const D_02209C24[3] = {0, "8b.c", "8b.s"};
char *const D_02209C30[3] = {0, "9b.c", "9b.s"};
char *const D_02209C3C[3] = {0, "10b.c", "10b.s"};
char *const D_02209C48[3] = {0, "11b.c", "11b.s"};
char *const D_02209C54[3] = {0, "12b.c", "12b.s"};
char *const D_02209C60[3] = {0, "13b.c", "13b.s"};
char *const D_02209C6C[3] = {0, "14b.c", "14b.s"};
char *const D_02209C78[3] = {0, "15b.c", "15b.s"};
char *const D_02209C84[3] = {0, "16b.c", "16b.s"};
char *const D_02209C90[3] = {0, "17b.c", "17b.s"};
char *const D_02209C9C[3] = {0, "18b.c", "18b.s"};
char *const D_02209CA8[3] = {0, "19b.c", "19b.s"};
char *const D_02209CB4[3] = {0, "20b.c", "20b.s"};
char *const D_02209CC0[3] = {0, "21b.c", "21b.s"};
char *const D_02209CCC[3] = {0, "22b.c", "22b.s"};
char *const D_02209CD8[3] = {0, "23b.c", "23b.s"};
char *const D_02209CE4[3] = {0, "24b.c", "24b.s"};
char *const D_02209CF0[3] = {0, "25b.c", "25b.s"};
char *const D_02209CFC[3] = {0, "26b.c", "26b.s"};
char *const D_02209D08[3] = {0, "27b.c", "27b.s"};
char *const D_02209D14[3] = {0, "28b.c", "28b.s"};
char *const D_02209D20[3] = {0, "29b.c", "29b.s"};
char *const D_02209D2C[3] = {0, "30b.c", "30b.s"};
char *const D_02209D38[3] = {0, "31b.c", "31b.s"};
char *const D_02209D44[3] = {0, "32b.c", "32b.s"};
char *const D_02209D50[3] = {0, "33b.c", "33b.s"};
char *const D_02209D5C[3] = {0, "34b.c", "34b.s"};
char *const D_02209D68[3] = {0, "35b.c", "35b.s"};
char *const D_02209D74[3] = {0, "36b.c", "36b.s"};
char *const D_02209D80[3] = {0, "37b.c", "37b.s"};
char *const D_02209D8C[3] = {0, "38b.c", "38b.s"};
char *const D_02209D98[3] = {0, "39b.c", "39b.s"};
char *const D_02209DA4[3] = {0, "40b.c", "40b.s"};
char *const D_02209DB0[3] = {0, "41b.c", "41b.s"};
char *const D_02209DBC[3] = {0, "42b.c", "42b.s"};
char *const D_02209DC8[3] = {0, "43b.c", "43b.s"};
char *const D_02209DD4[3] = {0, "44b.c", "44b.s"};
char *const D_02209DE0[3] = {0, "45b.c", "45b.s"};
char *const D_02209DEC[3] = {0, "46b.c", "46b.s"};
char *const D_02209DF8[3] = {0, "47b.c", "47b.s"};
char *const D_02209E04[3] = {0, "48b.c", "48b.s"};
char *const D_02209E10[3] = {0, "49b.c", "49b.s"};
char *const D_02209E1C[3] = {0, "50b.c", "50b.s"};
char *const D_02209E28[3] = {0, "51b.c", "51b.s"};
char *const D_02209E34[3] = {0, "52b.c", "52b.s"};
char *const D_02209E40[3] = {0, "53b.c", "53b.s"};
char *const D_02209E4C[3] = {0, "54b.c", "54b.s"};
char *const D_02209E58[3] = {0, "55b.c", "55b.s"};
char *const D_02209E64[3] = {0, "56b.c", "56b.s"};
char *const D_02209E70[3] = {0, "57b.c", "57b.s"};
char *const D_02209E7C[3] = {0, "58b.c", "58b.s"};
char *const D_02209E88[3] = {0, "59b.c", "59b.s"};
char *const D_02209E94[3] = {0, "60b.c", "60b.s"};
char *const D_02209EA0[3] = {0, "61b.c", "61b.s"};
char *const D_02209EAC[3] = {0, "62b.c", "62b.s"};
char *const D_02209EB8[3] = {0, "63b.c", "63b.s"};
char *const D_02209EC4[3] = {0, "64b.c", "64b.s"};
char *const D_02209ED0[3] = {0, "65b.c", "65b.s"};
char *const D_02209EDC[3] = {0, "66b.c", "66b.s"};
char *const D_02209EE8[3] = {0, "67b.c", "67b.s"};
char *const D_02209EF4[3] = {0, "68b.c", "68b.s"};
char *const D_02209F00[3] = {0, "69b.c", "69b.s"};
char *const D_02209F0C[3] = {0, "70b.c", "70b.s"};
char *const D_02209F18[3] = {0, "71b.c", "71b.s"};
char *const D_02209F24[3] = {0, "72b.c", "72b.s"};
char *const D_02209F30[3] = {0, "73b.c", "73b.s"};
char *const D_02209F3C[3] = {0, "74b.c", "74b.s"};
char *const D_02209F48[3] = {0, "75b.c", "75b.s"};
char *const D_02209F54[3] = {0, "76b.c", "76b.s"};
char *const D_02209F60[3] = {0, "77b.c", "77b.s"};
char *const D_02209F6C[3] = {0, "78b.c", "78b.s"};
char *const D_02209F78[3] = {0, "79b.c", "79b.s"};
char *const D_02209F84[3] = {0, "80b.c", "80b.s"};
char *const D_02209F90[3] = {0, "81b.c", "81b.s"};
char *const D_02209F9C[3] = {0, "82b.c", "82b.s"};
char *const D_02209FA8[3] = {0, "83b.c", "83b.s"};
char *const D_02209FB4[3] = {0, "84b.c", "84b.s"};
char *const D_02209FC0[3] = {0, "85b.c", "85b.s"};
char *const D_02209FCC[3] = {0, "86b.c", "86b.s"};
char *const D_02209FD8[3] = {0, "87b.c", "87b.s"};
char *const D_02209FE4[3] = {0, "88b.c", "88b.s"};
char *const D_02209FF0[3] = {0, "89b.c", "89b.s"};
char *const D_0220A014[3] = {0, "90b.c", "90b.s"};
char *const D_0220A02C[3] = {0, "91b.c", "91b.s"};
char *const D_0220A050[3] = {0, "92b.c", "92b.s"};
char *const D_0220A068[3] = {0, "93b.c", "93b.s"};
char *const D_0220A08C[3] = {0, "94b.c", "94b.s"};
char *const D_0220A0A4[3] = {0, "95b.c", "95b.s"};
char *const D_0220A0C8[3] = {0, "96b.c", "96b.s"};
char *const D_0220A0E0[3] = {0, "97b.c", "97b.s"};
char *const D_0220A104[3] = {0, "98b.c", "98b.s"};
char *const D_0220A11C[3] = {0, "99b.c", "99b.s"};
char *const D_0220A140[3] = {0, "100b.c", "100b.s"};
char *const D_0220A158[3] = {0, "101b.c", "101b.s"};
char *const D_0220A17C[3] = {0, "102b.c", "102b.s"};
char *const D_0220A194[3] = {0, "103b.c", "103b.s"};
char *const D_0220A1B8[3] = {0, "104b.c", "104b.s"};
char *const D_0220A1D0[3] = {0, "105b.c", "105b.s"};
char *const D_0220A1F4[3] = {0, "106b.c", "106b.s"};
char *const D_0220A20C[3] = {0, "107b.c", "107b.s"};
char *const D_0220A230[3] = {0, "108b.c", "108b.s"};
char *const D_0220A248[3] = {0, "109b.c", "109b.s"};
char *const D_0220A26C[3] = {0, "110b.c", "110b.s"};
char *const D_0220A284[3] = {0, "111b.c", "111b.s"};
char *const D_0220A2A8[3] = {0, "112b.c", "112b.s"};
char *const D_0220A2C0[3] = {0, "113b.c", "113b.s"};
char *const D_0220A2E4[3] = {0, "114b.c", "114b.s"};
char *const D_0220A2FC[3] = {0, "115b.c", "115b.s"};
char *const D_0220A320[3] = {0, "116b.c", "116b.s"};
char *const D_0220A338[3] = {0, "117b.c", "117b.s"};
char *const D_0220A35C[3] = {0, "118b.c", "118b.s"};
char *const D_0220A374[3] = {0, "119b.c", "119b.s"};
char *const D_0220A398[3] = {0, "120b.c", "120b.s"};
char *const D_0220A3B0[3] = {0, "121b.c", "121b.s"};
char *const D_0220A3D4[3] = {0, "122b.c", "122b.s"};
char *const D_0220A3EC[3] = {0, "123b.c", "123b.s"};
char *const D_0220A410[3] = {0, "124b.c", "124b.s"};
char *const D_0220A428[3] = {0, "125b.c", "125b.s"};
char *const D_0220A44C[3] = {0, "126b.c", "126b.s"};
char *const D_0220A464[3] = {0, "127b.c", "127b.s"};
char *const D_0220A488[3] = {0, "128b.c", "128b.s"};
char *const D_0220A4A0[3] = {0, "129b.c", "129b.s"};
char *const D_0220A4C4[3] = {0, "130b.c", "130b.s"};
char *const D_0220A4DC[3] = {0, "131b.c", "131b.s"};
char *const D_0220A500[3] = {0, "132b.c", "132b.s"};
char *const D_0220A518[3] = {0, "133b.c", "133b.s"};
char *const D_0220A53C[3] = {0, "134b.c", "134b.s"};
char *const D_0220A554[3] = {0, "135b.c", "135b.s"};
char *const D_0220A578[3] = {0, "136b.c", "136b.s"};
char *const D_0220A590[3] = {0, "137b.c", "137b.s"};
char *const D_0220A5B4[3] = {0, "138b.c", "138b.s"};
char *const D_0220A5CC[3] = {0, "139b.c", "139b.s"};
char *const D_0220A5F0[3] = {0, "140b.c", "140b.s"};
char *const D_0220A608[3] = {0, "141b.c", "141b.s"};
char *const D_0220A62C[3] = {0, "142b.c", "142b.s"};
char *const D_0220A644[3] = {0, "143b.c", "143b.s"};
char *const D_0220A668[3] = {0, "144b.c", "144b.s"};
char *const D_0220A680[3] = {0, "145b.c", "145b.s"};
char *const D_0220A6A4[3] = {0, "146b.c", "146b.s"};
char *const D_0220A6BC[3] = {0, "147b.c", "147b.s"};
char *const D_0220A6E0[3] = {0, "148b.c", "148b.s"};
char *const D_0220A6F8[3] = {0, "149b.c", "149b.s"};
char *const D_0220A71C[3] = {0, "150b.c", "150b.s"};
char *const D_0220A734[3] = {0, "151b.c", "151b.s"};
char *const D_0220A758[3] = {0, "152b.c", "152b.s"};
char *const D_0220A770[3] = {0, "153b.c", "153b.s"};
char *const D_0220A794[3] = {0, "154b.c", "154b.s"};
char *const D_0220A7AC[3] = {0, "155b.c", "155b.s"};
char *const D_0220A7D0[3] = {0, "156b.c", "156b.s"};
char *const D_0220A7E8[3] = {0, "157b.c", "157b.s"};
char *const D_0220A80C[3] = {0, "158b.c", "158b.s"};
char *const D_0220A824[3] = {0, "159b.c", "159b.s"};
char *const D_0220A848[3] = {0, "160b.c", "160b.s"};
char *const D_0220A860[3] = {0, "161b.c", "161b.s"};
char *const D_0220A884[3] = {0, "162b.c", "162b.s"};
char *const D_0220A89C[3] = {0, "163b.c", "163b.s"};
char *const D_0220A8C0[3] = {0, "164b.c", "164b.s"};
char *const D_0220A8D8[3] = {0, "165b.c", "165b.s"};
char *const D_0220A8FC[3] = {0, "166b.c", "166b.s"};
char *const D_0220A914[3] = {0, "167b.c", "167b.s"};
char *const D_0220A938[3] = {0, "168b.c", "168b.s"};
char *const D_0220A950[3] = {0, "169b.c", "169b.s"};
char *const D_0220A974[3] = {0, "170b.c", "170b.s"};
char *const D_0220A98C[3] = {0, "171b.c", "171b.s"};
char *const D_0220A9B0[3] = {0, "172b.c", "172b.s"};
char *const D_0220A9C8[3] = {0, "173b.c", "173b.s"};
char *const D_0220A9EC[3] = {0, "174b.c", "174b.s"};
char *const D_0220AA04[3] = {0, "175b.c", "175b.s"};
char *const D_0220AA28[3] = {0, "176b.c", "176b.s"};
char *const D_0220AA40[3] = {0, "177b.c", "177b.s"};
char *const D_0220AA64[3] = {0, "178b.c", "178b.s"};
char *const D_0220AA7C[3] = {0, "179b.c", "179b.s"};
char *const D_0220AAA0[3] = {0, "180b.c", "180b.s"};
char *const D_0220AAB8[3] = {0, "181b.c", "181b.s"};
char *const D_0220AADC[3] = {0, "182b.c", "182b.s"};
char *const D_0220AAF4[3] = {0, "183b.c", "183b.s"};
char *const D_0220AB18[3] = {0, "184b.c", "184b.s"};
char *const D_0220AB30[3] = {0, "185b.c", "185b.s"};
char *const D_0220AB54[3] = {0, "186b.c", "186b.s"};
char *const D_0220AB6C[3] = {0, "187b.c", "187b.s"};
char *const D_0220AB90[3] = {0, "188b.c", "188b.s"};
char *const D_0220ABA8[3] = {0, "189b.c", "189b.s"};
char *const D_0220ABCC[3] = {0, "190b.c", "190b.s"};
char *const D_0220930C[3] = {0, "191b.c", "191b.s"};
char *const D_02209330[3] = {0, "192b.c", "192b.s"};
char *const D_02209348[3] = {0, "193b.c", "193b.s"};
char *const D_0220936C[3] = {0, "194b.c", "194b.s"};
char *const D_02209384[3] = {0, "195b.c", "195b.s"};
char *const D_022093A8[3] = {0, "196b.c", "196b.s"};
char *const D_022093C0[3] = {0, "197b.c", "197b.s"};
char *const D_022093E4[3] = {0, "198b.c", "198b.s"};
char *const D_022093FC[3] = {0, "199b.c", "199b.s"};
char *const D_02209420[3] = {0, "200b.c", "200b.s"};
char *const D_02209438[3] = {0, "201b.c", "201b.s"};
char *const D_0220945C[3] = {0, "202b.c", "202b.s"};
char *const D_02209474[3] = {0, "203b.c", "203b.s"};
char *const D_02209498[3] = {0, "204b.c", "204b.s"};
char *const D_022094B0[3] = {0, "205b.c", "205b.s"};
char *const D_022094D4[3] = {0, "206b.c", "206b.s"};
char *const D_022094EC[3] = {0, "207b.c", "207b.s"};
char *const D_02209510[3] = {0, "208b.c", "208b.s"};
char *const D_02209528[3] = {0, "209b.c", "209b.s"};
char *const D_0220954C[3] = {0, "210b.c", "210b.s"};
char *const D_02209564[3] = {0, "211b.c", "211b.s"};
char *const D_02209588[3] = {0, "212b.c", "212b.s"};
char *const D_022095A0[3] = {0, "213b.c", "213b.s"};
char *const D_022095C4[3] = {0, "214b.c", "214b.s"};
char *const D_022095DC[3] = {0, "215b.c", "215b.s"};
char *const D_02209600[3] = {0, "216b.c", "216b.s"};
char *const D_02209618[3] = {0, "217b.c", "217b.s"};
char *const D_0220963C[3] = {0, "218b.c", "218b.s"};
char *const D_02209654[3] = {0, "219b.c", "219b.s"};
char *const D_02209678[3] = {0, "220b.c", "220b.s"};
char *const D_02209690[3] = {0, "221b.c", "221b.s"};
char *const D_022096B4[3] = {0, "222b.c", "222b.s"};
char *const D_022096CC[3] = {0, "223b.c", "223b.s"};
char *const D_022096F0[3] = {0, "224b.c", "224b.s"};
char *const D_02209708[3] = {0, "225b.c", "225b.s"};
char *const D_0220972C[3] = {0, "226b.c", "226b.s"};
char *const D_02209744[3] = {0, "227b.c", "227b.s"};
char *const D_02209768[3] = {0, "228b.c", "228b.s"};
char *const D_02209780[3] = {0, "229b.c", "229b.s"};
char *const D_022097A4[3] = {0, "230b.c", "230b.s"};
char *const D_022097BC[3] = {0, "231b.c", "231b.s"};
char *const D_022097E0[3] = {0, "232b.c", "232b.s"};
char *const D_022097F8[3] = {0, "233b.c", "233b.s"};
char *const D_0220981C[3] = {0, "234b.c", "234b.s"};
char *const D_02209834[3] = {0, "235b.c", "235b.s"};
char *const D_02209858[3] = {0, "236b.c", "236b.s"};
char *const D_02209870[3] = {0, "237b.c", "237b.s"};
char *const D_02209894[3] = {0, "238b.c", "238b.s"};
char *const D_022098AC[3] = {0, "239b.c", "239b.s"};
char *const D_022098D0[3] = {0, "240b.c", "240b.s"};
char *const D_022098E8[3] = {0, "241b.c", "241b.s"};
char *const D_0220990C[3] = {0, "242b.c", "242b.s"};
char *const D_02209924[3] = {0, "243b.c", "243b.s"};
char *const D_02209948[3] = {0, "244b.c", "244b.s"};
char *const D_02209960[3] = {0, "245b.c", "245b.s"};
char *const D_02209984[3] = {0, "246b.c", "246b.s"};
char *const D_0220999C[3] = {0, "247b.c", "247b.s"};
char *const D_022099C0[3] = {0, "248b.c", "248b.s"};
char *const D_022099D8[3] = {0, "249b.c", "249b.s"};
char *const D_022099FC[3] = {0, "250b.c", "250b.s"};
char *const D_02209A14[3] = {0, "251b.c", "251b.s"};
char *const D_02209A38[3] = {0, "252b.c", "252b.s"};
char *const D_02209A50[3] = {0, "253b.c", "253b.s"};
char *const D_02209A74[3] = {0, "254b.c", "254b.s"};
char *const D_02209A8C[3] = {0, "255b.c", "255b.s"};
char *const D_02209AB0[3] = {0, "256b.c", "256b.s"};
char *const D_02209AC8[3] = {0, "257b.c", "257b.s"};
char *const D_02209AEC[3] = {0, "258b.c", "258b.s"};
char *const D_02209B04[3] = {0, "259b.c", "259b.s"};
char *const D_02209B28[3] = {0, "260b.c", "260b.s"};
char *const D_02209B40[3] = {0, "261b.c", "261b.s"};
char *const D_02209B64[3] = {0, "262b.c", "262b.s"};
char *const D_02209B7C[3] = {0, "263b.c", "263b.s"};
char *const D_02209BA0[3] = {0, "264b.c", "264b.s"};
char *const *D_02213118[265] = {
    D_02209BC4, D_02209BD0, D_02209BDC, D_02209BE8, D_02209BF4, D_02209C00,
    D_02209C0C, D_02209C18, D_02209C24, D_02209C30, D_02209C3C, D_02209C48,
    D_02209C54, D_02209C60, D_02209C6C, D_02209C78, D_02209C84, D_02209C90,
    D_02209C9C, D_02209CA8, D_02209CB4, D_02209CC0, D_02209CCC, D_02209CD8,
    D_02209CE4, D_02209CF0, D_02209CFC, D_02209D08, D_02209D14, D_02209D20,
    D_02209D2C, D_02209D38, D_02209D44, D_02209D50, D_02209D5C, D_02209D68,
    D_02209D74, D_02209D80, D_02209D8C, D_02209D98, D_02209DA4, D_02209DB0,
    D_02209DBC, D_02209DC8, D_02209DD4, D_02209DE0, D_02209DEC, D_02209DF8,
    D_02209E04, D_02209E10, D_02209E1C, D_02209E28, D_02209E34, D_02209E40,
    D_02209E4C, D_02209E58, D_02209E64, D_02209E70, D_02209E7C, D_02209E88,
    D_02209E94, D_02209EA0, D_02209EAC, D_02209EB8, D_02209EC4, D_02209ED0,
    D_02209EDC, D_02209EE8, D_02209EF4, D_02209F00, D_02209F0C, D_02209F18,
    D_02209F24, D_02209F30, D_02209F3C, D_02209F48, D_02209F54, D_02209F60,
    D_02209F6C, D_02209F78, D_02209F84, D_02209F90, D_02209F9C, D_02209FA8,
    D_02209FB4, D_02209FC0, D_02209FCC, D_02209FD8, D_02209FE4, D_02209FF0,
    D_0220A014, D_0220A02C, D_0220A050, D_0220A068, D_0220A08C, D_0220A0A4,
    D_0220A0C8, D_0220A0E0, D_0220A104, D_0220A11C, D_0220A140, D_0220A158,
    D_0220A17C, D_0220A194, D_0220A1B8, D_0220A1D0, D_0220A1F4, D_0220A20C,
    D_0220A230, D_0220A248, D_0220A26C, D_0220A284, D_0220A2A8, D_0220A2C0,
    D_0220A2E4, D_0220A2FC, D_0220A320, D_0220A338, D_0220A35C, D_0220A374,
    D_0220A398, D_0220A3B0, D_0220A3D4, D_0220A3EC, D_0220A410, D_0220A428,
    D_0220A44C, D_0220A464, D_0220A488, D_0220A4A0, D_0220A4C4, D_0220A4DC,
    D_0220A500, D_0220A518, D_0220A53C, D_0220A554, D_0220A578, D_0220A590,
    D_0220A5B4, D_0220A5CC, D_0220A5F0, D_0220A608, D_0220A62C, D_0220A644,
    D_0220A668, D_0220A680, D_0220A6A4, D_0220A6BC, D_0220A6E0, D_0220A6F8,
    D_0220A71C, D_0220A734, D_0220A758, D_0220A770, D_0220A794, D_0220A7AC,
    D_0220A7D0, D_0220A7E8, D_0220A80C, D_0220A824, D_0220A848, D_0220A860,
    D_0220A884, D_0220A89C, D_0220A8C0, D_0220A8D8, D_0220A8FC, D_0220A914,
    D_0220A938, D_0220A950, D_0220A974, D_0220A98C, D_0220A9B0, D_0220A9C8,
    D_0220A9EC, D_0220AA04, D_0220AA28, D_0220AA40, D_0220AA64, D_0220AA7C,
    D_0220AAA0, D_0220AAB8, D_0220AADC, D_0220AAF4, D_0220AB18, D_0220AB30,
    D_0220AB54, D_0220AB6C, D_0220AB90, D_0220ABA8, D_0220ABCC, D_0220930C,
    D_02209330, D_02209348, D_0220936C, D_02209384, D_022093A8, D_022093C0,
    D_022093E4, D_022093FC, D_02209420, D_02209438, D_0220945C, D_02209474,
    D_02209498, D_022094B0, D_022094D4, D_022094EC, D_02209510, D_02209528,
    D_0220954C, D_02209564, D_02209588, D_022095A0, D_022095C4, D_022095DC,
    D_02209600, D_02209618, D_0220963C, D_02209654, D_02209678, D_02209690,
    D_022096B4, D_022096CC, D_022096F0, D_02209708, D_0220972C, D_02209744,
    D_02209768, D_02209780, D_022097A4, D_022097BC, D_022097E0, D_022097F8,
    D_0220981C, D_02209834, D_02209858, D_02209870, D_02209894, D_022098AC,
    D_022098D0, D_022098E8, D_0220990C, D_02209924, D_02209948, D_02209960,
    D_02209984, D_0220999C, D_022099C0, D_022099D8, D_022099FC, D_02209A14,
    D_02209A38, D_02209A50, D_02209A74, D_02209A8C, D_02209AB0, D_02209AC8,
    D_02209AEC, D_02209B04, D_02209B28, D_02209B40, D_02209B64, D_02209B7C,
    D_02209BA0,
};

/* layer c: no map of this game has one, so every entry is 0.
 * This table is NOT in the ROM: nothing reads it, and the linker leaves out a .bss section that nothing uses.
 * What shows it: the compiler sorts the objects of a file by size, and the ROM's order comes out only with one more
 * object of 1060 bytes (265 pointers) at this place; Digimon World DS has a filled table of layer c here.
 * UNDECIDABLE: the name, the type, and that it was this table; only its size and place are shown. */
char *const *mapLayerC[265] = {0};

/* up to eight files per map */
char *const D_0220CD04[265][8] = {
    {"0.0t", 0, 0, 0, 0, 0, 0, 0},
    {"1.0t", 0, 0, 0, 0, 0, 0, 0},
    {"2.0t", 0, 0, 0, 0, 0, 0, 0},
    {"3.0t", 0, 0, 0, 0, 0, 0, 0},
    {"4.0t", 0, 0, 0, 0, 0, 0, 0},
    {"5.0t", 0, 0, 0, 0, 0, 0, 0},
    {"6.0t", 0, 0, 0, 0, 0, 0, 0},
    {"7.0t", 0, 0, 0, 0, 0, 0, 0},
    {"8.0t", 0, 0, 0, 0, 0, 0, 0},
    {"9.0t", 0, 0, 0, 0, 0, 0, 0},
    {"10.0t", 0, 0, 0, 0, 0, 0, 0},
    {"11.0t", 0, 0, 0, 0, 0, 0, 0},
    {"12.0t", 0, 0, 0, 0, 0, 0, 0},
    {"13.0t", 0, 0, 0, 0, 0, 0, 0},
    {"14.0t", 0, 0, 0, 0, 0, 0, 0},
    {"15.0t", 0, 0, 0, 0, 0, 0, 0},
    {"16.0t", 0, 0, 0, 0, 0, 0, 0},
    {"17.0t", 0, 0, 0, 0, 0, 0, 0},
    {"18.0t", 0, 0, 0, 0, 0, 0, 0},
    {"19.0t", 0, 0, 0, 0, 0, 0, 0},
    {"20.0t", 0, 0, 0, 0, 0, 0, 0},
    {"21.0t", 0, 0, 0, 0, 0, 0, 0},
    {"22.0t", 0, 0, 0, 0, 0, 0, 0},
    {"23.0t", 0, 0, 0, 0, 0, 0, 0},
    {"24.0t", 0, 0, 0, 0, 0, 0, 0},
    {"25.0t", 0, 0, 0, 0, 0, 0, 0},
    {"26.0t", 0, 0, 0, 0, 0, 0, 0},
    {"27.0t", 0, 0, 0, 0, 0, 0, 0},
    {"28.0t", 0, 0, 0, 0, 0, 0, 0},
    {"29.0t", 0, 0, 0, 0, 0, 0, 0},
    {"30.0t", 0, 0, 0, 0, 0, 0, 0},
    {"31.0t", 0, 0, 0, 0, 0, 0, 0},
    {"32.0t", 0, 0, 0, 0, 0, 0, 0},
    {"33.0t", 0, 0, 0, 0, 0, 0, 0},
    {"34.0t", 0, 0, 0, 0, 0, 0, 0},
    {"35.0t", 0, 0, 0, 0, 0, 0, 0},
    {"36.0t", 0, 0, 0, 0, 0, 0, 0},
    {"37.0t", 0, 0, 0, 0, 0, 0, 0},
    {"38.0t", 0, 0, 0, 0, 0, 0, 0},
    {"39.0t", 0, 0, 0, 0, 0, 0, 0},
    {"40.0t", 0, 0, 0, 0, 0, 0, 0},
    {"41.0t", 0, 0, 0, 0, 0, 0, 0},
    {"42.0t", 0, 0, 0, 0, 0, 0, 0},
    {"43.0t", 0, 0, 0, 0, 0, 0, 0},
    {"44.0t", 0, 0, 0, 0, 0, 0, 0},
    {"45.0t", 0, 0, 0, 0, 0, 0, 0},
    {"46.0t", 0, 0, 0, 0, 0, 0, 0},
    {"47.0t", 0, 0, 0, 0, 0, 0, 0},
    {"48.0t", 0, 0, 0, 0, 0, 0, 0},
    {"49.0t", 0, 0, 0, 0, 0, 0, 0},
    {"50.0t", 0, 0, 0, 0, 0, 0, 0},
    {"51.0t", 0, 0, 0, 0, 0, 0, 0},
    {"52.0t", 0, 0, 0, 0, 0, 0, 0},
    {"53.0t", 0, 0, 0, 0, 0, 0, 0},
    {"54.0t", 0, 0, 0, 0, 0, 0, 0},
    {"55.0t", 0, 0, 0, 0, 0, 0, 0},
    {"56.0t", 0, 0, 0, 0, 0, 0, 0},
    {"57.0t", 0, 0, 0, 0, 0, 0, 0},
    {"58.0t", 0, 0, 0, 0, 0, 0, 0},
    {"59.0t", 0, 0, 0, 0, 0, 0, 0},
    {"60.0t", 0, 0, 0, 0, 0, 0, 0},
    {"61.0t", 0, 0, 0, 0, 0, 0, 0},
    {"62.0t", 0, 0, 0, 0, 0, 0, 0},
    {"63.0t", 0, 0, 0, 0, 0, 0, 0},
    {"64.0t", 0, 0, 0, 0, 0, 0, 0},
    {"65.0t", 0, 0, 0, 0, 0, 0, 0},
    {"66.0t", 0, 0, 0, 0, 0, 0, 0},
    {"67.0t", 0, 0, 0, 0, 0, 0, 0},
    {"68.0t", 0, 0, 0, 0, 0, 0, 0},
    {"69.0t", 0, 0, 0, 0, 0, 0, 0},
    {"70.0t", 0, 0, 0, 0, 0, 0, 0},
    {"71.0t", 0, 0, 0, 0, 0, 0, 0},
    {"72.0t", 0, 0, 0, 0, 0, 0, 0},
    {"73.0t", 0, 0, 0, 0, 0, 0, 0},
    {"74.0t", 0, 0, 0, 0, 0, 0, 0},
    {"75.0t", 0, 0, 0, 0, 0, 0, 0},
    {"76.0t", 0, 0, 0, 0, 0, 0, 0},
    {"77.0t", 0, 0, 0, 0, 0, 0, 0},
    {"78.0t", 0, 0, 0, 0, 0, 0, 0},
    {"79.0t", 0, 0, 0, 0, 0, 0, 0},
    {"80.0t", 0, 0, 0, 0, 0, 0, 0},
    {"81.0t", 0, 0, 0, 0, 0, 0, 0},
    {"82.0t", 0, 0, 0, 0, 0, 0, 0},
    {"83.0t", 0, 0, 0, 0, 0, 0, 0},
    {"84.0t", 0, 0, 0, 0, 0, 0, 0},
    {"85.0t", 0, 0, 0, 0, 0, 0, 0},
    {"86.0t", 0, 0, 0, 0, 0, 0, 0},
    {"87.0t", 0, 0, 0, 0, 0, 0, 0},
    {"88.0t", 0, 0, 0, 0, 0, 0, 0},
    {"89.0t", 0, 0, 0, 0, 0, 0, 0},
    {"90.0t", 0, 0, 0, 0, 0, 0, 0},
    {"91.0t", 0, 0, 0, 0, 0, 0, 0},
    {"92.0t", 0, 0, 0, 0, 0, 0, 0},
    {"93.0t", 0, 0, 0, 0, 0, 0, 0},
    {"94.0t", 0, 0, 0, 0, 0, 0, 0},
    {"95.0t", 0, 0, 0, 0, 0, 0, 0},
    {"96.0t", 0, 0, 0, 0, 0, 0, 0},
    {"97.0t", 0, 0, 0, 0, 0, 0, 0},
    {"98.0t", 0, 0, 0, 0, 0, 0, 0},
    {"99.0t", 0, 0, 0, 0, 0, 0, 0},
    {"100.0t", 0, 0, 0, 0, 0, 0, 0},
    {"101.0t", 0, 0, 0, 0, 0, 0, 0},
    {"102.0t", 0, 0, 0, 0, 0, 0, 0},
    {"103.0t", 0, 0, 0, 0, 0, 0, 0},
    {"104.0t", 0, 0, 0, 0, 0, 0, 0},
    {"105.0t", 0, 0, 0, 0, 0, 0, 0},
    {"106.0t", 0, 0, 0, 0, 0, 0, 0},
    {"107.0t", 0, 0, 0, 0, 0, 0, 0},
    {"108.0t", 0, 0, 0, 0, 0, 0, 0},
    {"109.0t", 0, 0, 0, 0, 0, 0, 0},
    {"110.0t", 0, 0, 0, 0, 0, 0, 0},
    {"111.0t", 0, 0, 0, 0, 0, 0, 0},
    {"112.0t", 0, 0, 0, 0, 0, 0, 0},
    {"113.0t", 0, 0, 0, 0, 0, 0, 0},
    {"114.0t", 0, 0, 0, 0, 0, 0, 0},
    {"115.0t", 0, 0, 0, 0, 0, 0, 0},
    {"116.0t", 0, 0, 0, 0, 0, 0, 0},
    {"117.0t", 0, 0, 0, 0, 0, 0, 0},
    {"118.0t", 0, 0, 0, 0, 0, 0, 0},
    {"119.0t", 0, 0, 0, 0, 0, 0, 0},
    {"120.0t", 0, 0, 0, 0, 0, 0, 0},
    {"121.0t", 0, 0, 0, 0, 0, 0, 0},
    {"122.0t", 0, 0, 0, 0, 0, 0, 0},
    {"123.0t", 0, 0, 0, 0, 0, 0, 0},
    {"124.0t", 0, 0, 0, 0, 0, 0, 0},
    {"125.0t", 0, 0, 0, 0, 0, 0, 0},
    {"126.0t", 0, 0, 0, 0, 0, 0, 0},
    {"127.0t", 0, 0, 0, 0, 0, 0, 0},
    {"128.0t", 0, 0, 0, 0, 0, 0, 0},
    {"129.0t", 0, 0, 0, 0, 0, 0, 0},
    {"130.0t", 0, 0, 0, 0, 0, 0, 0},
    {"131.0t", 0, 0, 0, 0, 0, 0, 0},
    {"132.0t", 0, 0, 0, 0, 0, 0, 0},
    {"133.0t", 0, 0, 0, 0, 0, 0, 0},
    {"134.0t", 0, 0, 0, 0, 0, 0, 0},
    {"135.0t", 0, 0, 0, 0, 0, 0, 0},
    {"136.0t", 0, 0, 0, 0, 0, 0, 0},
    {"137.0t", 0, 0, 0, 0, 0, 0, 0},
    {"138.0t", 0, 0, 0, 0, 0, 0, 0},
    {"139.0t", 0, 0, 0, 0, 0, 0, 0},
    {"140.0t", 0, 0, 0, 0, 0, 0, 0},
    {"141.0t", 0, 0, 0, 0, 0, 0, 0},
    {"142.0t", 0, 0, 0, 0, 0, 0, 0},
    {"143.0t", 0, 0, 0, 0, 0, 0, 0},
    {"144.0t", 0, 0, 0, 0, 0, 0, 0},
    {"145.0t", 0, 0, 0, 0, 0, 0, 0},
    {"146.0t", 0, 0, 0, 0, 0, 0, 0},
    {"147.0t", 0, 0, 0, 0, 0, 0, 0},
    {"148.0t", 0, 0, 0, 0, 0, 0, 0},
    {"149.0t", 0, 0, 0, 0, 0, 0, 0},
    {"150.0t", 0, 0, 0, 0, 0, 0, 0},
    {"151.0t", 0, 0, 0, 0, 0, 0, 0},
    {"152.0t", 0, 0, 0, 0, 0, 0, 0},
    {"153.0t", 0, 0, 0, 0, 0, 0, 0},
    {"154.0t", 0, 0, 0, 0, 0, 0, 0},
    {"155.0t", 0, 0, 0, 0, 0, 0, 0},
    {"156.0t", 0, 0, 0, 0, 0, 0, 0},
    {"157.0t", 0, 0, 0, 0, 0, 0, 0},
    {"158.0t", 0, 0, 0, 0, 0, 0, 0},
    {"159.0t", 0, 0, 0, 0, 0, 0, 0},
    {"160.0t", 0, 0, 0, 0, 0, 0, 0},
    {"161.0t", 0, 0, 0, 0, 0, 0, 0},
    {"162.0t", 0, 0, 0, 0, 0, 0, 0},
    {"163.0t", 0, 0, 0, 0, 0, 0, 0},
    {"164.0t", 0, 0, 0, 0, 0, 0, 0},
    {"165.0t", 0, 0, 0, 0, 0, 0, 0},
    {"166.0t", 0, 0, 0, 0, 0, 0, 0},
    {"167.0t", 0, 0, 0, 0, 0, 0, 0},
    {"168.0t", 0, 0, 0, 0, 0, 0, 0},
    {"169.0t", 0, 0, 0, 0, 0, 0, 0},
    {"170.0t", 0, 0, 0, 0, 0, 0, 0},
    {"171.0t", 0, 0, 0, 0, 0, 0, 0},
    {"172.0t", 0, 0, 0, 0, 0, 0, 0},
    {"173.0t", 0, 0, 0, 0, 0, 0, 0},
    {"174.0t", 0, 0, 0, 0, 0, 0, 0},
    {"175.0t", 0, 0, 0, 0, 0, 0, 0},
    {"176.0t", 0, 0, 0, 0, 0, 0, 0},
    {"177.0t", 0, 0, 0, 0, 0, 0, 0},
    {"178.0t", 0, 0, 0, 0, 0, 0, 0},
    {"179.0t", 0, 0, 0, 0, 0, 0, 0},
    {"180.0t", 0, 0, 0, 0, 0, 0, 0},
    {"181.0t", 0, 0, 0, 0, 0, 0, 0},
    {"182.0t", 0, 0, 0, 0, 0, 0, 0},
    {"183.0t", 0, 0, 0, 0, 0, 0, 0},
    {"184.0t", 0, 0, 0, 0, 0, 0, 0},
    {"185.0t", 0, 0, 0, 0, 0, 0, 0},
    {"186.0t", 0, 0, 0, 0, 0, 0, 0},
    {"187.0t", 0, 0, 0, 0, 0, 0, 0},
    {"188.0t", 0, 0, 0, 0, 0, 0, 0},
    {"189.0t", 0, 0, 0, 0, 0, 0, 0},
    {"190.0t", 0, 0, 0, 0, 0, 0, 0},
    {"191.0t", 0, 0, 0, 0, 0, 0, 0},
    {"192.0t", 0, 0, 0, 0, 0, 0, 0},
    {"193.0t", 0, 0, 0, 0, 0, 0, 0},
    {"194.0t", 0, 0, 0, 0, 0, 0, 0},
    {"195.0t", 0, 0, 0, 0, 0, 0, 0},
    {"196.0t", 0, 0, 0, 0, 0, 0, 0},
    {"197.0t", 0, 0, 0, 0, 0, 0, 0},
    {"198.0t", 0, 0, 0, 0, 0, 0, 0},
    {"199.0t", 0, 0, 0, 0, 0, 0, 0},
    {"200.0t", 0, 0, 0, 0, 0, 0, 0},
    {"201.0t", 0, 0, 0, 0, 0, 0, 0},
    {"202.0t", 0, 0, 0, 0, 0, 0, 0},
    {"203.0t", 0, 0, 0, 0, 0, 0, 0},
    {"204.0t", 0, 0, 0, 0, 0, 0, 0},
    {"205.0t", 0, 0, 0, 0, 0, 0, 0},
    {"206.0t", 0, 0, 0, 0, 0, 0, 0},
    {"207.0t", 0, 0, 0, 0, 0, 0, 0},
    {"208.0t", 0, 0, 0, 0, 0, 0, 0},
    {"209.0t", 0, 0, 0, 0, 0, 0, 0},
    {"210.0t", 0, 0, 0, 0, 0, 0, 0},
    {"211.0t", 0, 0, 0, 0, 0, 0, 0},
    {"212.0t", 0, 0, 0, 0, 0, 0, 0},
    {"213.0t", 0, 0, 0, 0, 0, 0, 0},
    {"214.0t", 0, 0, 0, 0, 0, 0, 0},
    {"215.0t", 0, 0, 0, 0, 0, 0, 0},
    {"216.0t", 0, 0, 0, 0, 0, 0, 0},
    {"217.0t", 0, 0, 0, 0, 0, 0, 0},
    {"218.0t", 0, 0, 0, 0, 0, 0, 0},
    {"219.0t", 0, 0, 0, 0, 0, 0, 0},
    {"220.0t", 0, 0, 0, 0, 0, 0, 0},
    {"221.0t", 0, 0, 0, 0, 0, 0, 0},
    {"222.0t", 0, 0, 0, 0, 0, 0, 0},
    {"223.0t", 0, 0, 0, 0, 0, 0, 0},
    {"224.0t", 0, 0, 0, 0, 0, 0, 0},
    {"225.0t", 0, 0, 0, 0, 0, 0, 0},
    {"226.0t", 0, 0, 0, 0, 0, 0, 0},
    {"227.0t", 0, 0, 0, 0, 0, 0, 0},
    {"228.0t", 0, 0, 0, 0, 0, 0, 0},
    {"229.0t", 0, 0, 0, 0, 0, 0, 0},
    {"230.0t", 0, 0, 0, 0, 0, 0, 0},
    {"231.0t", 0, 0, 0, 0, 0, 0, 0},
    {"232.0t", 0, 0, 0, 0, 0, 0, 0},
    {"233.0t", 0, 0, 0, 0, 0, 0, 0},
    {"234.0t", 0, 0, 0, 0, 0, 0, 0},
    {"235.0t", 0, 0, 0, 0, 0, 0, 0},
    {"236.0t", 0, 0, 0, 0, 0, 0, 0},
    {"237.0t", 0, 0, 0, 0, 0, 0, 0},
    {"238.0t", 0, 0, 0, 0, 0, 0, 0},
    {"239.0t", 0, 0, 0, 0, 0, 0, 0},
    {"240.0t", 0, 0, 0, 0, 0, 0, 0},
    {"241.0t", 0, 0, 0, 0, 0, 0, 0},
    {"242.0t", 0, 0, 0, 0, 0, 0, 0},
    {"243.0t", 0, 0, 0, 0, 0, 0, 0},
    {"244.0t", 0, 0, 0, 0, 0, 0, 0},
    {"245.0t", 0, 0, 0, 0, 0, 0, 0},
    {"246.0t", 0, 0, 0, 0, 0, 0, 0},
    {"247.0t", 0, 0, 0, 0, 0, 0, 0},
    {"248.0t", 0, 0, 0, 0, 0, 0, 0},
    {"249.0t", 0, 0, 0, 0, 0, 0, 0},
    {"250.0t", 0, 0, 0, 0, 0, 0, 0},
    {"251.0t", 0, 0, 0, 0, 0, 0, 0},
    {"252.0t", 0, 0, 0, 0, 0, 0, 0},
    {"253.0t", 0, 0, 0, 0, 0, 0, 0},
    {"254.0t", 0, 0, 0, 0, 0, 0, 0},
    {"255.0t", 0, 0, 0, 0, 0, 0, 0},
    {"256.0t", 0, 0, 0, 0, 0, 0, 0},
    {"257.0t", 0, 0, 0, 0, 0, 0, 0},
    {"258.0t", 0, 0, 0, 0, 0, 0, 0},
    {"259.0t", 0, 0, 0, 0, 0, 0, 0},
    {"260.0t", 0, 0, 0, 0, 0, 0, 0},
    {"261.0t", 0, 0, 0, 0, 0, 0, 0},
    {"262.0t", 0, 0, 0, 0, 0, 0, 0},
    {"263.0t", 0, 0, 0, 0, 0, 0, 0},
    {"264.0t", 0, 0, 0, 0, 0, 0, 0},
};

char *D_02213960[265] = {
    "0.d", "1.d", "2.d", "3.d", "4.d", "5.d",
    "6.d", "7.d", "8.d", "9.d", "10.d", "11.d",
    "12.d", "13.d", "14.d", "15.d", "16.d", "17.d",
    "18.d", "19.d", "20.d", "21.d", "22.d", "23.d",
    "24.d", "25.d", "26.d", "27.d", "28.d", "29.d",
    "30.d", "31.d", "32.d", "33.d", "34.d", "35.d",
    "36.d", "37.d", "38.d", "39.d", "40.d", "41.d",
    "42.d", "43.d", "44.d", "45.d", "46.d", "47.d",
    "48.d", "49.d", "50.d", "51.d", "52.d", "53.d",
    "54.d", "55.d", "56.d", "57.d", "58.d", "59.d",
    "60.d", "61.d", "62.d", "63.d", "64.d", "65.d",
    "66.d", "67.d", "68.d", "69.d", "70.d", "71.d",
    "72.d", "73.d", "74.d", "75.d", "76.d", "77.d",
    "78.d", "79.d", "80.d", "81.d", "82.d", "83.d",
    "84.d", "85.d", "86.d", "87.d", "88.d", "89.d",
    "90.d", "91.d", "92.d", "93.d", "94.d", "95.d",
    "96.d", "97.d", "98.d", "99.d", "100.d", "101.d",
    "102.d", "103.d", "104.d", "105.d", "106.d", "107.d",
    "108.d", "109.d", "110.d", "111.d", "112.d", "113.d",
    "114.d", "115.d", "116.d", "117.d", "118.d", "119.d",
    "120.d", "121.d", "122.d", "123.d", "124.d", "125.d",
    "126.d", "127.d", "128.d", "129.d", "130.d", "131.d",
    "132.d", "133.d", "134.d", "135.d", "136.d", "137.d",
    "138.d", "139.d", "140.d", "141.d", "142.d", "143.d",
    "144.d", "145.d", "146.d", "147.d", "148.d", "149.d",
    "150.d", "151.d", "152.d", "153.d", "154.d", "155.d",
    "156.d", "157.d", "158.d", "159.d", "160.d", "161.d",
    "162.d", "163.d", "164.d", "165.d", "166.d", "167.d",
    "168.d", "169.d", "170.d", "171.d", "172.d", "173.d",
    "174.d", "175.d", "176.d", "177.d", "178.d", "179.d",
    "180.d", "181.d", "182.d", "183.d", "184.d", "185.d",
    "186.d", "187.d", "188.d", "189.d", "190.d", "191.d",
    "192.d", "193.d", "194.d", "195.d", "196.d", "197.d",
    "198.d", "199.d", "200.d", "201.d", "202.d", "203.d",
    "204.d", "205.d", "206.d", "207.d", "208.d", "209.d",
    "210.d", "211.d", "212.d", "213.d", "214.d", "215.d",
    "216.d", "217.d", "218.d", "219.d", "220.d", "221.d",
    "222.d", "223.d", "224.d", "225.d", "226.d", "227.d",
    "228.d", "229.d", "230.d", "231.d", "232.d", "233.d",
    "234.d", "235.d", "236.d", "237.d", "238.d", "239.d",
    "240.d", "241.d", "242.d", "243.d", "244.d", "245.d",
    "246.d", "247.d", "248.d", "249.d", "250.d", "251.d",
    "252.d", "253.d", "254.d", "255.d", "256.d", "257.d",
    "258.d", "259.d", "260.d", "261.d", "262.d", "263.d",
    "264.d",
};

char *D_02213D84[265] = {
    "0.a", "1.a", "2.a", "3.a", "4.a", "5.a",
    "6.a", "7.a", "8.a", "9.a", "10.a", "11.a",
    "12.a", "13.a", "14.a", "15.a", "16.a", "17.a",
    "18.a", "19.a", "20.a", "21.a", "22.a", "23.a",
    "24.a", "25.a", "26.a", "27.a", "28.a", "29.a",
    "30.a", "31.a", "32.a", "33.a", "34.a", "35.a",
    "36.a", "37.a", "38.a", "39.a", "40.a", "41.a",
    "42.a", "43.a", "44.a", "45.a", "46.a", "47.a",
    "48.a", "49.a", "50.a", "51.a", "52.a", "53.a",
    "54.a", "55.a", "56.a", "57.a", "58.a", "59.a",
    "60.a", "61.a", "62.a", "63.a", "64.a", "65.a",
    "66.a", "67.a", "68.a", "69.a", "70.a", "71.a",
    "72.a", "73.a", "74.a", "75.a", "76.a", "77.a",
    "78.a", "79.a", "80.a", "81.a", "82.a", "83.a",
    "84.a", "85.a", "86.a", "87.a", "88.a", "89.a",
    "90.a", "91.a", "92.a", "93.a", "94.a", "95.a",
    "96.a", "97.a", "98.a", "99.a", "100.a", "101.a",
    "102.a", "103.a", "104.a", "105.a", "106.a", "107.a",
    "108.a", "109.a", "110.a", "111.a", "112.a", "113.a",
    "114.a", "115.a", "116.a", "117.a", "118.a", "119.a",
    "120.a", "121.a", "122.a", "123.a", "124.a", "125.a",
    "126.a", "127.a", "128.a", "129.a", "130.a", "131.a",
    "132.a", "133.a", "134.a", "135.a", "136.a", "137.a",
    "138.a", "139.a", "140.a", "141.a", "142.a", "143.a",
    "144.a", "145.a", "146.a", "147.a", "148.a", "149.a",
    "150.a", "151.a", "152.a", "153.a", "154.a", "155.a",
    "156.a", "157.a", "158.a", "159.a", "160.a", "161.a",
    "162.a", "163.a", "164.a", "165.a", "166.a", "167.a",
    "168.a", "169.a", "170.a", "171.a", "172.a", "173.a",
    "174.a", "175.a", "176.a", "177.a", "178.a", "179.a",
    "180.a", "181.a", "182.a", "183.a", "184.a", "185.a",
    "186.a", "187.a", "188.a", "189.a", "190.a", "191.a",
    "192.a", "193.a", "194.a", "195.a", "196.a", "197.a",
    "198.a", "199.a", "200.a", "201.a", "202.a", "203.a",
    "204.a", "205.a", "206.a", "207.a", "208.a", "209.a",
    "210.a", "211.a", "212.a", "213.a", "214.a", "215.a",
    "216.a", "217.a", "218.a", "219.a", "220.a", "221.a",
    "222.a", "223.a", "224.a", "225.a", "226.a", "227.a",
    "228.a", "229.a", "230.a", "231.a", "232.a", "233.a",
    "234.a", "235.a", "236.a", "237.a", "238.a", "239.a",
    "240.a", "241.a", "242.a", "243.a", "244.a", "245.a",
    "246.a", "247.a", "248.a", "249.a", "250.a", "251.a",
    "252.a", "253.a", "254.a", "255.a", "256.a", "257.a",
    "258.a", "259.a", "260.a", "261.a", "262.a", "263.a",
    "264.a",
};

/* 16 numbers per map (used by 022009DC) */
const u16 D_0220ABE4[265][16] = {
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
    {65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535, 65535},
};

/* UNDECIDABLE: what these two variables of 4 bytes were. They are NOT in the ROM (nothing reads them, the linker leaves them out), and their
 * names, their type and their purpose are unknown. What shows them: the compiler sorts the objects of a file by size,
 * and the ROM's order comes out only with exactly two more 4-byte objects behind all others.
 * Both files of this kind in Digimon World DS need the same two. */
int unknownA;
int unknownB;
