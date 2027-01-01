/* ov00, data only: the file names of the town and field maps 0-264, and one table of numbers per map.
 * .rodata 0x0220930C, .data 0x0220EF28. Used by maps.c, map_areas.c and collision.c. No special flags.
 * The definitions stand in the same order as in the same file of Digimon World DS (its overlay 0):
 * layer a, layer b, layer c, the other tables, the numbers. All tables go by map number. The files lie in /dat/map/. */
#include "types.h"

/* layer a (background 2): palette, characters, screen of every map */
/* 0x02209FFC */
char *const sMap0LayerA[3] = {"0a.p", "0a.c", "0a.s"};
/* 0x0220A008 */
char *const sMap1LayerA[3] = {"1a.p", "1a.c", "1a.s"};
/* 0x0220A020 */
char *const sMap2LayerA[3] = {"2a.p", "2a.c", "2a.s"};
/* 0x0220A038 */
char *const sMap3LayerA[3] = {"3a.p", "3a.c", "3a.s"};
/* 0x0220A044 */
char *const sMap4LayerA[3] = {"4a.p", "4a.c", "4a.s"};
/* 0x0220A05C */
char *const sMap5LayerA[3] = {"5a.p", "5a.c", "5a.s"};
/* 0x0220A074 */
char *const sMap6LayerA[3] = {"6a.p", "6a.c", "6a.s"};
/* 0x0220A080 */
char *const sMap7LayerA[3] = {"7a.p", "7a.c", "7a.s"};
/* 0x0220A098 */
char *const sMap8LayerA[3] = {"8a.p", "8a.c", "8a.s"};
/* 0x0220A0B0 */
char *const sMap9LayerA[3] = {"9a.p", "9a.c", "9a.s"};
/* 0x0220A0BC */
char *const sMap10LayerA[3] = {"10a.p", "10a.c", "10a.s"};
/* 0x0220A0D4 */
char *const sMap11LayerA[3] = {"11a.p", "11a.c", "11a.s"};
/* 0x0220A0EC */
char *const sMap12LayerA[3] = {"12a.p", "12a.c", "12a.s"};
/* 0x0220A0F8 */
char *const sMap13LayerA[3] = {"13a.p", "13a.c", "13a.s"};
/* 0x0220A110 */
char *const sMap14LayerA[3] = {"14a.p", "14a.c", "14a.s"};
/* 0x0220A128 */
char *const sMap15LayerA[3] = {"15a.p", "15a.c", "15a.s"};
/* 0x0220A134 */
char *const sMap16LayerA[3] = {"16a.p", "16a.c", "16a.s"};
/* 0x0220A14C */
char *const sMap17LayerA[3] = {"17a.p", "17a.c", "17a.s"};
/* 0x0220A164 */
char *const sMap18LayerA[3] = {"18a.p", "18a.c", "18a.s"};
/* 0x0220A170 */
char *const sMap19LayerA[3] = {"19a.p", "19a.c", "19a.s"};
/* 0x0220A188 */
char *const sMap20LayerA[3] = {"20a.p", "20a.c", "20a.s"};
/* 0x0220A1A0 */
char *const sMap21LayerA[3] = {"21a.p", "21a.c", "21a.s"};
/* 0x0220A1AC */
char *const sMap22LayerA[3] = {"22a.p", "22a.c", "22a.s"};
/* 0x0220A1C4 */
char *const sMap23LayerA[3] = {"23a.p", "23a.c", "23a.s"};
/* 0x0220A1DC */
char *const sMap24LayerA[3] = {"24a.p", "24a.c", "24a.s"};
/* 0x0220A1E8 */
char *const sMap25LayerA[3] = {"25a.p", "25a.c", "25a.s"};
/* 0x0220A200 */
char *const sMap26LayerA[3] = {"26a.p", "26a.c", "26a.s"};
/* 0x0220A218 */
char *const sMap27LayerA[3] = {"27a.p", "27a.c", "27a.s"};
/* 0x0220A224 */
char *const sMap28LayerA[3] = {"28a.p", "28a.c", "28a.s"};
/* 0x0220A23C */
char *const sMap29LayerA[3] = {"29a.p", "29a.c", "29a.s"};
/* 0x0220A254 */
char *const sMap30LayerA[3] = {"30a.p", "30a.c", "30a.s"};
/* 0x0220A260 */
char *const sMap31LayerA[3] = {"31a.p", "31a.c", "31a.s"};
/* 0x0220A278 */
char *const sMap32LayerA[3] = {"32a.p", "32a.c", "32a.s"};
/* 0x0220A290 */
char *const sMap33LayerA[3] = {"33a.p", "33a.c", "33a.s"};
/* 0x0220A29C */
char *const sMap34LayerA[3] = {"34a.p", "34a.c", "34a.s"};
/* 0x0220A2B4 */
char *const sMap35LayerA[3] = {"35a.p", "35a.c", "35a.s"};
/* 0x0220A2CC */
char *const sMap36LayerA[3] = {"36a.p", "36a.c", "36a.s"};
/* 0x0220A2D8 */
char *const sMap37LayerA[3] = {"37a.p", "37a.c", "37a.s"};
/* 0x0220A2F0 */
char *const sMap38LayerA[3] = {"38a.p", "38a.c", "38a.s"};
/* 0x0220A308 */
char *const sMap39LayerA[3] = {"39a.p", "39a.c", "39a.s"};
/* 0x0220A314 */
char *const sMap40LayerA[3] = {"40a.p", "40a.c", "40a.s"};
/* 0x0220A32C */
char *const sMap41LayerA[3] = {"41a.p", "41a.c", "41a.s"};
/* 0x0220A344 */
char *const sMap42LayerA[3] = {"42a.p", "42a.c", "42a.s"};
/* 0x0220A350 */
char *const sMap43LayerA[3] = {"43a.p", "43a.c", "43a.s"};
/* 0x0220A368 */
char *const sMap44LayerA[3] = {"44a.p", "44a.c", "44a.s"};
/* 0x0220A380 */
char *const sMap45LayerA[3] = {"45a.p", "45a.c", "45a.s"};
/* 0x0220A38C */
char *const sMap46LayerA[3] = {"46a.p", "46a.c", "46a.s"};
/* 0x0220A3A4 */
char *const sMap47LayerA[3] = {"47a.p", "47a.c", "47a.s"};
/* 0x0220A3BC */
char *const sMap48LayerA[3] = {"48a.p", "48a.c", "48a.s"};
/* 0x0220A3C8 */
char *const sMap49LayerA[3] = {"49a.p", "49a.c", "49a.s"};
/* 0x0220A3E0 */
char *const sMap50LayerA[3] = {"50a.p", "50a.c", "50a.s"};
/* 0x0220A3F8 */
char *const sMap51LayerA[3] = {"51a.p", "51a.c", "51a.s"};
/* 0x0220A404 */
char *const sMap52LayerA[3] = {"52a.p", "52a.c", "52a.s"};
/* 0x0220A41C */
char *const sMap53LayerA[3] = {"53a.p", "53a.c", "53a.s"};
/* 0x0220A434 */
char *const sMap54LayerA[3] = {"54a.p", "54a.c", "54a.s"};
/* 0x0220A440 */
char *const sMap55LayerA[3] = {"55a.p", "55a.c", "55a.s"};
/* 0x0220A458 */
char *const sMap56LayerA[3] = {"56a.p", "56a.c", "56a.s"};
/* 0x0220A470 */
char *const sMap57LayerA[3] = {"57a.p", "57a.c", "57a.s"};
/* 0x0220A47C */
char *const sMap58LayerA[3] = {"58a.p", "58a.c", "58a.s"};
/* 0x0220A494 */
char *const sMap59LayerA[3] = {"59a.p", "59a.c", "59a.s"};
/* 0x0220A4AC */
char *const sMap60LayerA[3] = {"60a.p", "60a.c", "60a.s"};
/* 0x0220A4B8 */
char *const sMap61LayerA[3] = {"61a.p", "61a.c", "61a.s"};
/* 0x0220A4D0 */
char *const sMap62LayerA[3] = {"62a.p", "62a.c", "62a.s"};
/* 0x0220A4E8 */
char *const sMap63LayerA[3] = {"63a.p", "63a.c", "63a.s"};
/* 0x0220A4F4 */
char *const sMap64LayerA[3] = {"64a.p", "64a.c", "64a.s"};
/* 0x0220A50C */
char *const sMap65LayerA[3] = {"65a.p", "65a.c", "65a.s"};
/* 0x0220A524 */
char *const sMap66LayerA[3] = {"66a.p", "66a.c", "66a.s"};
/* 0x0220A530 */
char *const sMap67LayerA[3] = {"67a.p", "67a.c", "67a.s"};
/* 0x0220A548 */
char *const sMap68LayerA[3] = {"68a.p", "68a.c", "68a.s"};
/* 0x0220A560 */
char *const sMap69LayerA[3] = {"69a.p", "69a.c", "69a.s"};
/* 0x0220A56C */
char *const sMap70LayerA[3] = {"70a.p", "70a.c", "70a.s"};
/* 0x0220A584 */
char *const sMap71LayerA[3] = {"71a.p", "71a.c", "71a.s"};
/* 0x0220A59C */
char *const sMap72LayerA[3] = {"72a.p", "72a.c", "72a.s"};
/* 0x0220A5A8 */
char *const sMap73LayerA[3] = {"73a.p", "73a.c", "73a.s"};
/* 0x0220A5C0 */
char *const sMap74LayerA[3] = {"74a.p", "74a.c", "74a.s"};
/* 0x0220A5D8 */
char *const sMap75LayerA[3] = {"75a.p", "75a.c", "75a.s"};
/* 0x0220A5E4 */
char *const sMap76LayerA[3] = {"76a.p", "76a.c", "76a.s"};
/* 0x0220A5FC */
char *const sMap77LayerA[3] = {"77a.p", "77a.c", "77a.s"};
/* 0x0220A614 */
char *const sMap78LayerA[3] = {"78a.p", "78a.c", "78a.s"};
/* 0x0220A620 */
char *const sMap79LayerA[3] = {"79a.p", "79a.c", "79a.s"};
/* 0x0220A638 */
char *const sMap80LayerA[3] = {"80a.p", "80a.c", "80a.s"};
/* 0x0220A650 */
char *const sMap81LayerA[3] = {"81a.p", "81a.c", "81a.s"};
/* 0x0220A65C */
char *const sMap82LayerA[3] = {"82a.p", "82a.c", "82a.s"};
/* 0x0220A674 */
char *const sMap83LayerA[3] = {"83a.p", "83a.c", "83a.s"};
/* 0x0220A68C */
char *const sMap84LayerA[3] = {"84a.p", "84a.c", "84a.s"};
/* 0x0220A698 */
char *const sMap85LayerA[3] = {"85a.p", "85a.c", "85a.s"};
/* 0x0220A6B0 */
char *const sMap86LayerA[3] = {"86a.p", "86a.c", "86a.s"};
/* 0x0220A6C8 */
char *const sMap87LayerA[3] = {"87a.p", "87a.c", "87a.s"};
/* 0x0220A6D4 */
char *const sMap88LayerA[3] = {"88a.p", "88a.c", "88a.s"};
/* 0x0220A6EC */
char *const sMap89LayerA[3] = {"89a.p", "89a.c", "89a.s"};
/* 0x0220A704 */
char *const sMap90LayerA[3] = {"90a.p", "90a.c", "90a.s"};
/* 0x0220A710 */
char *const sMap91LayerA[3] = {"91a.p", "91a.c", "91a.s"};
/* 0x0220A728 */
char *const sMap92LayerA[3] = {"92a.p", "92a.c", "92a.s"};
/* 0x0220A740 */
char *const sMap93LayerA[3] = {"93a.p", "93a.c", "93a.s"};
/* 0x0220A74C */
char *const sMap94LayerA[3] = {"94a.p", "94a.c", "94a.s"};
/* 0x0220A764 */
char *const sMap95LayerA[3] = {"95a.p", "95a.c", "95a.s"};
/* 0x0220A77C */
char *const sMap96LayerA[3] = {"96a.p", "96a.c", "96a.s"};
/* 0x0220A788 */
char *const sMap97LayerA[3] = {"97a.p", "97a.c", "97a.s"};
/* 0x0220A7A0 */
char *const sMap98LayerA[3] = {"98a.p", "98a.c", "98a.s"};
/* 0x0220A7B8 */
char *const sMap99LayerA[3] = {"99a.p", "99a.c", "99a.s"};
/* 0x0220A7C4 */
char *const sMap100LayerA[3] = {"100a.p", "100a.c", "100a.s"};
/* 0x0220A7DC */
char *const sMap101LayerA[3] = {"101a.p", "101a.c", "101a.s"};
/* 0x0220A7F4 */
char *const sMap102LayerA[3] = {"102a.p", "102a.c", "102a.s"};
/* 0x0220A800 */
char *const sMap103LayerA[3] = {"103a.p", "103a.c", "103a.s"};
/* 0x0220A818 */
char *const sMap104LayerA[3] = {"104a.p", "104a.c", "104a.s"};
/* 0x0220A830 */
char *const sMap105LayerA[3] = {"105a.p", "105a.c", "105a.s"};
/* 0x0220A83C */
char *const sMap106LayerA[3] = {"106a.p", "106a.c", "106a.s"};
/* 0x0220A854 */
char *const sMap107LayerA[3] = {"107a.p", "107a.c", "107a.s"};
/* 0x0220A86C */
char *const sMap108LayerA[3] = {"108a.p", "108a.c", "108a.s"};
/* 0x0220A878 */
char *const sMap109LayerA[3] = {"109a.p", "109a.c", "109a.s"};
/* 0x0220A890 */
char *const sMap110LayerA[3] = {"110a.p", "110a.c", "110a.s"};
/* 0x0220A8A8 */
char *const sMap111LayerA[3] = {"111a.p", "111a.c", "111a.s"};
/* 0x0220A8B4 */
char *const sMap112LayerA[3] = {"112a.p", "112a.c", "112a.s"};
/* 0x0220A8CC */
char *const sMap113LayerA[3] = {"113a.p", "113a.c", "113a.s"};
/* 0x0220A8E4 */
char *const sMap114LayerA[3] = {"114a.p", "114a.c", "114a.s"};
/* 0x0220A8F0 */
char *const sMap115LayerA[3] = {"115a.p", "115a.c", "115a.s"};
/* 0x0220A908 */
char *const sMap116LayerA[3] = {"116a.p", "116a.c", "116a.s"};
/* 0x0220A920 */
char *const sMap117LayerA[3] = {"117a.p", "117a.c", "117a.s"};
/* 0x0220A92C */
char *const sMap118LayerA[3] = {"118a.p", "118a.c", "118a.s"};
/* 0x0220A944 */
char *const sMap119LayerA[3] = {"119a.p", "119a.c", "119a.s"};
/* 0x0220A95C */
char *const sMap120LayerA[3] = {"120a.p", "120a.c", "120a.s"};
/* 0x0220A968 */
char *const sMap121LayerA[3] = {"121a.p", "121a.c", "121a.s"};
/* 0x0220A980 */
char *const sMap122LayerA[3] = {"122a.p", "122a.c", "122a.s"};
/* 0x0220A998 */
char *const sMap123LayerA[3] = {"123a.p", "123a.c", "123a.s"};
/* 0x0220A9A4 */
char *const sMap124LayerA[3] = {"124a.p", "124a.c", "124a.s"};
/* 0x0220A9BC */
char *const sMap125LayerA[3] = {"125a.p", "125a.c", "125a.s"};
/* 0x0220A9D4 */
char *const sMap126LayerA[3] = {"126a.p", "126a.c", "126a.s"};
/* 0x0220A9E0 */
char *const sMap127LayerA[3] = {"127a.p", "127a.c", "127a.s"};
/* 0x0220A9F8 */
char *const sMap128LayerA[3] = {"128a.p", "128a.c", "128a.s"};
/* 0x0220AA10 */
char *const sMap129LayerA[3] = {"129a.p", "129a.c", "129a.s"};
/* 0x0220AA1C */
char *const sMap130LayerA[3] = {"130a.p", "130a.c", "130a.s"};
/* 0x0220AA34 */
char *const sMap131LayerA[3] = {"131a.p", "131a.c", "131a.s"};
/* 0x0220AA4C */
char *const sMap132LayerA[3] = {"132a.p", "132a.c", "132a.s"};
/* 0x0220AA58 */
char *const sMap133LayerA[3] = {"133a.p", "133a.c", "133a.s"};
/* 0x0220AA70 */
char *const sMap134LayerA[3] = {"134a.p", "134a.c", "134a.s"};
/* 0x0220AA88 */
char *const sMap135LayerA[3] = {"135a.p", "135a.c", "135a.s"};
/* 0x0220AA94 */
char *const sMap136LayerA[3] = {"136a.p", "136a.c", "136a.s"};
/* 0x0220AAAC */
char *const sMap137LayerA[3] = {"137a.p", "137a.c", "137a.s"};
/* 0x0220AAC4 */
char *const sMap138LayerA[3] = {"138a.p", "138a.c", "138a.s"};
/* 0x0220AAD0 */
char *const sMap139LayerA[3] = {"139a.p", "139a.c", "139a.s"};
/* 0x0220AAE8 */
char *const sMap140LayerA[3] = {"140a.p", "140a.c", "140a.s"};
/* 0x0220AB00 */
char *const sMap141LayerA[3] = {"141a.p", "141a.c", "141a.s"};
/* 0x0220AB0C */
char *const sMap142LayerA[3] = {"142a.p", "142a.c", "142a.s"};
/* 0x0220AB24 */
char *const sMap143LayerA[3] = {"143a.p", "143a.c", "143a.s"};
/* 0x0220AB3C */
char *const sMap144LayerA[3] = {"144a.p", "144a.c", "144a.s"};
/* 0x0220AB48 */
char *const sMap145LayerA[3] = {"145a.p", "145a.c", "145a.s"};
/* 0x0220AB60 */
char *const sMap146LayerA[3] = {"146a.p", "146a.c", "146a.s"};
/* 0x0220AB78 */
char *const sMap147LayerA[3] = {"147a.p", "147a.c", "147a.s"};
/* 0x0220AB84 */
char *const sMap148LayerA[3] = {"148a.p", "148a.c", "148a.s"};
/* 0x0220AB9C */
char *const sMap149LayerA[3] = {"149a.p", "149a.c", "149a.s"};
/* 0x0220ABB4 */
char *const sMap150LayerA[3] = {"150a.p", "150a.c", "150a.s"};
/* 0x0220ABC0 */
char *const sMap151LayerA[3] = {"151a.p", "151a.c", "151a.s"};
/* 0x0220ABD8 */
char *const sMap152LayerA[3] = {"152a.p", "152a.c", "152a.s"};
/* 0x02209318 */
char *const sMap153LayerA[3] = {"153a.p", "153a.c", "153a.s"};
/* 0x02209324 */
char *const sMap154LayerA[3] = {"154a.p", "154a.c", "154a.s"};
/* 0x0220933C */
char *const sMap155LayerA[3] = {"155a.p", "155a.c", "155a.s"};
/* 0x02209354 */
char *const sMap156LayerA[3] = {"156a.p", "156a.c", "156a.s"};
/* 0x02209360 */
char *const sMap157LayerA[3] = {"157a.p", "157a.c", "157a.s"};
/* 0x02209378 */
char *const sMap158LayerA[3] = {"158a.p", "158a.c", "158a.s"};
/* 0x02209390 */
char *const sMap159LayerA[3] = {"159a.p", "159a.c", "159a.s"};
/* 0x0220939C */
char *const sMap160LayerA[3] = {"160a.p", "160a.c", "160a.s"};
/* 0x022093B4 */
char *const sMap161LayerA[3] = {"161a.p", "161a.c", "161a.s"};
/* 0x022093CC */
char *const sMap162LayerA[3] = {"162a.p", "162a.c", "162a.s"};
/* 0x022093D8 */
char *const sMap163LayerA[3] = {"163a.p", "163a.c", "163a.s"};
/* 0x022093F0 */
char *const sMap164LayerA[3] = {"164a.p", "164a.c", "164a.s"};
/* 0x02209408 */
char *const sMap165LayerA[3] = {"165a.p", "165a.c", "165a.s"};
/* 0x02209414 */
char *const sMap166LayerA[3] = {"166a.p", "166a.c", "166a.s"};
/* 0x0220942C */
char *const sMap167LayerA[3] = {"167a.p", "167a.c", "167a.s"};
/* 0x02209444 */
char *const sMap168LayerA[3] = {"168a.p", "168a.c", "168a.s"};
/* 0x02209450 */
char *const sMap169LayerA[3] = {"169a.p", "169a.c", "169a.s"};
/* 0x02209468 */
char *const sMap170LayerA[3] = {"170a.p", "170a.c", "170a.s"};
/* 0x02209480 */
char *const sMap171LayerA[3] = {"171a.p", "171a.c", "171a.s"};
/* 0x0220948C */
char *const sMap172LayerA[3] = {"172a.p", "172a.c", "172a.s"};
/* 0x022094A4 */
char *const sMap173LayerA[3] = {"173a.p", "173a.c", "173a.s"};
/* 0x022094BC */
char *const sMap174LayerA[3] = {"174a.p", "174a.c", "174a.s"};
/* 0x022094C8 */
char *const sMap175LayerA[3] = {"175a.p", "175a.c", "175a.s"};
/* 0x022094E0 */
char *const sMap176LayerA[3] = {"176a.p", "176a.c", "176a.s"};
/* 0x022094F8 */
char *const sMap177LayerA[3] = {"177a.p", "177a.c", "177a.s"};
/* 0x02209504 */
char *const sMap178LayerA[3] = {"178a.p", "178a.c", "178a.s"};
/* 0x0220951C */
char *const sMap179LayerA[3] = {"179a.p", "179a.c", "179a.s"};
/* 0x02209534 */
char *const sMap180LayerA[3] = {"180a.p", "180a.c", "180a.s"};
/* 0x02209540 */
char *const sMap181LayerA[3] = {"181a.p", "181a.c", "181a.s"};
/* 0x02209558 */
char *const sMap182LayerA[3] = {"182a.p", "182a.c", "182a.s"};
/* 0x02209570 */
char *const sMap183LayerA[3] = {"183a.p", "183a.c", "183a.s"};
/* 0x0220957C */
char *const sMap184LayerA[3] = {"184a.p", "184a.c", "184a.s"};
/* 0x02209594 */
char *const sMap185LayerA[3] = {"185a.p", "185a.c", "185a.s"};
/* 0x022095AC */
char *const sMap186LayerA[3] = {"186a.p", "186a.c", "186a.s"};
/* 0x022095B8 */
char *const sMap187LayerA[3] = {"187a.p", "187a.c", "187a.s"};
/* 0x022095D0 */
char *const sMap188LayerA[3] = {"188a.p", "188a.c", "188a.s"};
/* 0x022095E8 */
char *const sMap189LayerA[3] = {"189a.p", "189a.c", "189a.s"};
/* 0x022095F4 */
char *const sMap190LayerA[3] = {"190a.p", "190a.c", "190a.s"};
/* 0x0220960C */
char *const sMap191LayerA[3] = {"191a.p", "191a.c", "191a.s"};
/* 0x02209624 */
char *const sMap192LayerA[3] = {"192a.p", "192a.c", "192a.s"};
/* 0x02209630 */
char *const sMap193LayerA[3] = {"193a.p", "193a.c", "193a.s"};
/* 0x02209648 */
char *const sMap194LayerA[3] = {"194a.p", "194a.c", "194a.s"};
/* 0x02209660 */
char *const sMap195LayerA[3] = {"195a.p", "195a.c", "195a.s"};
/* 0x0220966C */
char *const sMap196LayerA[3] = {"196a.p", "196a.c", "196a.s"};
/* 0x02209684 */
char *const sMap197LayerA[3] = {"197a.p", "197a.c", "197a.s"};
/* 0x0220969C */
char *const sMap198LayerA[3] = {"198a.p", "198a.c", "198a.s"};
/* 0x022096A8 */
char *const sMap199LayerA[3] = {"199a.p", "199a.c", "199a.s"};
/* 0x022096C0 */
char *const sMap200LayerA[3] = {"200a.p", "200a.c", "200a.s"};
/* 0x022096D8 */
char *const sMap201LayerA[3] = {"201a.p", "201a.c", "201a.s"};
/* 0x022096E4 */
char *const sMap202LayerA[3] = {"202a.p", "202a.c", "202a.s"};
/* 0x022096FC */
char *const sMap203LayerA[3] = {"203a.p", "203a.c", "203a.s"};
/* 0x02209714 */
char *const sMap204LayerA[3] = {"204a.p", "204a.c", "204a.s"};
/* 0x02209720 */
char *const sMap205LayerA[3] = {"205a.p", "205a.c", "205a.s"};
/* 0x02209738 */
char *const sMap206LayerA[3] = {"206a.p", "206a.c", "206a.s"};
/* 0x02209750 */
char *const sMap207LayerA[3] = {"207a.p", "207a.c", "207a.s"};
/* 0x0220975C */
char *const sMap208LayerA[3] = {"208a.p", "208a.c", "208a.s"};
/* 0x02209774 */
char *const sMap209LayerA[3] = {"209a.p", "209a.c", "209a.s"};
/* 0x0220978C */
char *const sMap210LayerA[3] = {"210a.p", "210a.c", "210a.s"};
/* 0x02209798 */
char *const sMap211LayerA[3] = {"211a.p", "211a.c", "211a.s"};
/* 0x022097B0 */
char *const sMap212LayerA[3] = {"212a.p", "212a.c", "212a.s"};
/* 0x022097C8 */
char *const sMap213LayerA[3] = {"213a.p", "213a.c", "213a.s"};
/* 0x022097D4 */
char *const sMap214LayerA[3] = {"214a.p", "214a.c", "214a.s"};
/* 0x022097EC */
char *const sMap215LayerA[3] = {"215a.p", "215a.c", "215a.s"};
/* 0x02209804 */
char *const sMap216LayerA[3] = {"216a.p", "216a.c", "216a.s"};
/* 0x02209810 */
char *const sMap217LayerA[3] = {"217a.p", "217a.c", "217a.s"};
/* 0x02209828 */
char *const sMap218LayerA[3] = {"218a.p", "218a.c", "218a.s"};
/* 0x02209840 */
char *const sMap219LayerA[3] = {"219a.p", "219a.c", "219a.s"};
/* 0x0220984C */
char *const sMap220LayerA[3] = {"220a.p", "220a.c", "220a.s"};
/* 0x02209864 */
char *const sMap221LayerA[3] = {"221a.p", "221a.c", "221a.s"};
/* 0x0220987C */
char *const sMap222LayerA[3] = {"222a.p", "222a.c", "222a.s"};
/* 0x02209888 */
char *const sMap223LayerA[3] = {"223a.p", "223a.c", "223a.s"};
/* 0x022098A0 */
char *const sMap224LayerA[3] = {"224a.p", "224a.c", "224a.s"};
/* 0x022098B8 */
char *const sMap225LayerA[3] = {"225a.p", "225a.c", "225a.s"};
/* 0x022098C4 */
char *const sMap226LayerA[3] = {"226a.p", "226a.c", "226a.s"};
/* 0x022098DC */
char *const sMap227LayerA[3] = {"227a.p", "227a.c", "227a.s"};
/* 0x022098F4 */
char *const sMap228LayerA[3] = {"228a.p", "228a.c", "228a.s"};
/* 0x02209900 */
char *const sMap229LayerA[3] = {"229a.p", "229a.c", "229a.s"};
/* 0x02209918 */
char *const sMap230LayerA[3] = {"230a.p", "230a.c", "230a.s"};
/* 0x02209930 */
char *const sMap231LayerA[3] = {"231a.p", "231a.c", "231a.s"};
/* 0x0220993C */
char *const sMap232LayerA[3] = {"232a.p", "232a.c", "232a.s"};
/* 0x02209954 */
char *const sMap233LayerA[3] = {"233a.p", "233a.c", "233a.s"};
/* 0x0220996C */
char *const sMap234LayerA[3] = {"234a.p", "234a.c", "234a.s"};
/* 0x02209978 */
char *const sMap235LayerA[3] = {"235a.p", "235a.c", "235a.s"};
/* 0x02209990 */
char *const sMap236LayerA[3] = {"236a.p", "236a.c", "236a.s"};
/* 0x022099A8 */
char *const sMap237LayerA[3] = {"237a.p", "237a.c", "237a.s"};
/* 0x022099B4 */
char *const sMap238LayerA[3] = {"238a.p", "238a.c", "238a.s"};
/* 0x022099CC */
char *const sMap239LayerA[3] = {"239a.p", "239a.c", "239a.s"};
/* 0x022099E4 */
char *const sMap240LayerA[3] = {"240a.p", "240a.c", "240a.s"};
/* 0x022099F0 */
char *const sMap241LayerA[3] = {"241a.p", "241a.c", "241a.s"};
/* 0x02209A08 */
char *const sMap242LayerA[3] = {"242a.p", "242a.c", "242a.s"};
/* 0x02209A20 */
char *const sMap243LayerA[3] = {"243a.p", "243a.c", "243a.s"};
/* 0x02209A2C */
char *const sMap244LayerA[3] = {"244a.p", "244a.c", "244a.s"};
/* 0x02209A44 */
char *const sMap245LayerA[3] = {"245a.p", "245a.c", "245a.s"};
/* 0x02209A5C */
char *const sMap246LayerA[3] = {"246a.p", "246a.c", "246a.s"};
/* 0x02209A68 */
char *const sMap247LayerA[3] = {"247a.p", "247a.c", "247a.s"};
/* 0x02209A80 */
char *const sMap248LayerA[3] = {"248a.p", "248a.c", "248a.s"};
/* 0x02209A98 */
char *const sMap249LayerA[3] = {"249a.p", "249a.c", "249a.s"};
/* 0x02209AA4 */
char *const sMap250LayerA[3] = {"250a.p", "250a.c", "250a.s"};
/* 0x02209ABC */
char *const sMap251LayerA[3] = {"251a.p", "251a.c", "251a.s"};
/* 0x02209AD4 */
char *const sMap252LayerA[3] = {"252a.p", "252a.c", "252a.s"};
/* 0x02209AE0 */
char *const sMap253LayerA[3] = {"253a.p", "253a.c", "253a.s"};
/* 0x02209AF8 */
char *const sMap254LayerA[3] = {"254a.p", "254a.c", "254a.s"};
/* 0x02209B10 */
char *const sMap255LayerA[3] = {"255a.p", "255a.c", "255a.s"};
/* 0x02209B1C */
char *const sMap256LayerA[3] = {"256a.p", "256a.c", "256a.s"};
/* 0x02209B34 */
char *const sMap257LayerA[3] = {"257a.p", "257a.c", "257a.s"};
/* 0x02209B4C */
char *const sMap258LayerA[3] = {"258a.p", "258a.c", "258a.s"};
/* 0x02209B58 */
char *const sMap259LayerA[3] = {"259a.p", "259a.c", "259a.s"};
/* 0x02209B70 */
char *const sMap260LayerA[3] = {"260a.p", "260a.c", "260a.s"};
/* 0x02209B88 */
char *const sMap261LayerA[3] = {"261a.p", "261a.c", "261a.s"};
/* 0x02209B94 */
char *const sMap262LayerA[3] = {"262a.p", "262a.c", "262a.s"};
/* 0x02209BAC */
char *const sMap263LayerA[3] = {"263a.p", "263a.c", "263a.s"};
/* 0x02209BB8 */
char *const sMap264LayerA[3] = {"264a.p", "264a.c", "264a.s"};
/* 0x0221353C */
char *const *gMapLayerAFiles[265] = {
    sMap0LayerA, sMap1LayerA, sMap2LayerA, sMap3LayerA, sMap4LayerA, sMap5LayerA,
    sMap6LayerA, sMap7LayerA, sMap8LayerA, sMap9LayerA, sMap10LayerA, sMap11LayerA,
    sMap12LayerA, sMap13LayerA, sMap14LayerA, sMap15LayerA, sMap16LayerA, sMap17LayerA,
    sMap18LayerA, sMap19LayerA, sMap20LayerA, sMap21LayerA, sMap22LayerA, sMap23LayerA,
    sMap24LayerA, sMap25LayerA, sMap26LayerA, sMap27LayerA, sMap28LayerA, sMap29LayerA,
    sMap30LayerA, sMap31LayerA, sMap32LayerA, sMap33LayerA, sMap34LayerA, sMap35LayerA,
    sMap36LayerA, sMap37LayerA, sMap38LayerA, sMap39LayerA, sMap40LayerA, sMap41LayerA,
    sMap42LayerA, sMap43LayerA, sMap44LayerA, sMap45LayerA, sMap46LayerA, sMap47LayerA,
    sMap48LayerA, sMap49LayerA, sMap50LayerA, sMap51LayerA, sMap52LayerA, sMap53LayerA,
    sMap54LayerA, sMap55LayerA, sMap56LayerA, sMap57LayerA, sMap58LayerA, sMap59LayerA,
    sMap60LayerA, sMap61LayerA, sMap62LayerA, sMap63LayerA, sMap64LayerA, sMap65LayerA,
    sMap66LayerA, sMap67LayerA, sMap68LayerA, sMap69LayerA, sMap70LayerA, sMap71LayerA,
    sMap72LayerA, sMap73LayerA, sMap74LayerA, sMap75LayerA, sMap76LayerA, sMap77LayerA,
    sMap78LayerA, sMap79LayerA, sMap80LayerA, sMap81LayerA, sMap82LayerA, sMap83LayerA,
    sMap84LayerA, sMap85LayerA, sMap86LayerA, sMap87LayerA, sMap88LayerA, sMap89LayerA,
    sMap90LayerA, sMap91LayerA, sMap92LayerA, sMap93LayerA, sMap94LayerA, sMap95LayerA,
    sMap96LayerA, sMap97LayerA, sMap98LayerA, sMap99LayerA, sMap100LayerA, sMap101LayerA,
    sMap102LayerA, sMap103LayerA, sMap104LayerA, sMap105LayerA, sMap106LayerA, sMap107LayerA,
    sMap108LayerA, sMap109LayerA, sMap110LayerA, sMap111LayerA, sMap112LayerA, sMap113LayerA,
    sMap114LayerA, sMap115LayerA, sMap116LayerA, sMap117LayerA, sMap118LayerA, sMap119LayerA,
    sMap120LayerA, sMap121LayerA, sMap122LayerA, sMap123LayerA, sMap124LayerA, sMap125LayerA,
    sMap126LayerA, sMap127LayerA, sMap128LayerA, sMap129LayerA, sMap130LayerA, sMap131LayerA,
    sMap132LayerA, sMap133LayerA, sMap134LayerA, sMap135LayerA, sMap136LayerA, sMap137LayerA,
    sMap138LayerA, sMap139LayerA, sMap140LayerA, sMap141LayerA, sMap142LayerA, sMap143LayerA,
    sMap144LayerA, sMap145LayerA, sMap146LayerA, sMap147LayerA, sMap148LayerA, sMap149LayerA,
    sMap150LayerA, sMap151LayerA, sMap152LayerA, sMap153LayerA, sMap154LayerA, sMap155LayerA,
    sMap156LayerA, sMap157LayerA, sMap158LayerA, sMap159LayerA, sMap160LayerA, sMap161LayerA,
    sMap162LayerA, sMap163LayerA, sMap164LayerA, sMap165LayerA, sMap166LayerA, sMap167LayerA,
    sMap168LayerA, sMap169LayerA, sMap170LayerA, sMap171LayerA, sMap172LayerA, sMap173LayerA,
    sMap174LayerA, sMap175LayerA, sMap176LayerA, sMap177LayerA, sMap178LayerA, sMap179LayerA,
    sMap180LayerA, sMap181LayerA, sMap182LayerA, sMap183LayerA, sMap184LayerA, sMap185LayerA,
    sMap186LayerA, sMap187LayerA, sMap188LayerA, sMap189LayerA, sMap190LayerA, sMap191LayerA,
    sMap192LayerA, sMap193LayerA, sMap194LayerA, sMap195LayerA, sMap196LayerA, sMap197LayerA,
    sMap198LayerA, sMap199LayerA, sMap200LayerA, sMap201LayerA, sMap202LayerA, sMap203LayerA,
    sMap204LayerA, sMap205LayerA, sMap206LayerA, sMap207LayerA, sMap208LayerA, sMap209LayerA,
    sMap210LayerA, sMap211LayerA, sMap212LayerA, sMap213LayerA, sMap214LayerA, sMap215LayerA,
    sMap216LayerA, sMap217LayerA, sMap218LayerA, sMap219LayerA, sMap220LayerA, sMap221LayerA,
    sMap222LayerA, sMap223LayerA, sMap224LayerA, sMap225LayerA, sMap226LayerA, sMap227LayerA,
    sMap228LayerA, sMap229LayerA, sMap230LayerA, sMap231LayerA, sMap232LayerA, sMap233LayerA,
    sMap234LayerA, sMap235LayerA, sMap236LayerA, sMap237LayerA, sMap238LayerA, sMap239LayerA,
    sMap240LayerA, sMap241LayerA, sMap242LayerA, sMap243LayerA, sMap244LayerA, sMap245LayerA,
    sMap246LayerA, sMap247LayerA, sMap248LayerA, sMap249LayerA, sMap250LayerA, sMap251LayerA,
    sMap252LayerA, sMap253LayerA, sMap254LayerA, sMap255LayerA, sMap256LayerA, sMap257LayerA,
    sMap258LayerA, sMap259LayerA, sMap260LayerA, sMap261LayerA, sMap262LayerA, sMap263LayerA,
    sMap264LayerA,
};

/* layer b (background 3), the same; 0 = no such file */
/* 0x02209BC4 */
char *const sMap0LayerB[3] = {0, "0b.c", "0b.s"};
/* 0x02209BD0 */
char *const sMap1LayerB[3] = {0, "1b.c", "1b.s"};
/* 0x02209BDC */
char *const sMap2LayerB[3] = {0, "2b.c", "2b.s"};
/* 0x02209BE8 */
char *const sMap3LayerB[3] = {0, "3b.c", "3b.s"};
/* 0x02209BF4 */
char *const sMap4LayerB[3] = {0, "4b.c", "4b.s"};
/* 0x02209C00 */
char *const sMap5LayerB[3] = {0, "5b.c", "5b.s"};
/* 0x02209C0C */
char *const sMap6LayerB[3] = {0, "6b.c", "6b.s"};
/* 0x02209C18 */
char *const sMap7LayerB[3] = {0, "7b.c", "7b.s"};
/* 0x02209C24 */
char *const sMap8LayerB[3] = {0, "8b.c", "8b.s"};
/* 0x02209C30 */
char *const sMap9LayerB[3] = {0, "9b.c", "9b.s"};
/* 0x02209C3C */
char *const sMap10LayerB[3] = {0, "10b.c", "10b.s"};
/* 0x02209C48 */
char *const sMap11LayerB[3] = {0, "11b.c", "11b.s"};
/* 0x02209C54 */
char *const sMap12LayerB[3] = {0, "12b.c", "12b.s"};
/* 0x02209C60 */
char *const sMap13LayerB[3] = {0, "13b.c", "13b.s"};
/* 0x02209C6C */
char *const sMap14LayerB[3] = {0, "14b.c", "14b.s"};
/* 0x02209C78 */
char *const sMap15LayerB[3] = {0, "15b.c", "15b.s"};
/* 0x02209C84 */
char *const sMap16LayerB[3] = {0, "16b.c", "16b.s"};
/* 0x02209C90 */
char *const sMap17LayerB[3] = {0, "17b.c", "17b.s"};
/* 0x02209C9C */
char *const sMap18LayerB[3] = {0, "18b.c", "18b.s"};
/* 0x02209CA8 */
char *const sMap19LayerB[3] = {0, "19b.c", "19b.s"};
/* 0x02209CB4 */
char *const sMap20LayerB[3] = {0, "20b.c", "20b.s"};
/* 0x02209CC0 */
char *const sMap21LayerB[3] = {0, "21b.c", "21b.s"};
/* 0x02209CCC */
char *const sMap22LayerB[3] = {0, "22b.c", "22b.s"};
/* 0x02209CD8 */
char *const sMap23LayerB[3] = {0, "23b.c", "23b.s"};
/* 0x02209CE4 */
char *const sMap24LayerB[3] = {0, "24b.c", "24b.s"};
/* 0x02209CF0 */
char *const sMap25LayerB[3] = {0, "25b.c", "25b.s"};
/* 0x02209CFC */
char *const sMap26LayerB[3] = {0, "26b.c", "26b.s"};
/* 0x02209D08 */
char *const sMap27LayerB[3] = {0, "27b.c", "27b.s"};
/* 0x02209D14 */
char *const sMap28LayerB[3] = {0, "28b.c", "28b.s"};
/* 0x02209D20 */
char *const sMap29LayerB[3] = {0, "29b.c", "29b.s"};
/* 0x02209D2C */
char *const sMap30LayerB[3] = {0, "30b.c", "30b.s"};
/* 0x02209D38 */
char *const sMap31LayerB[3] = {0, "31b.c", "31b.s"};
/* 0x02209D44 */
char *const sMap32LayerB[3] = {0, "32b.c", "32b.s"};
/* 0x02209D50 */
char *const sMap33LayerB[3] = {0, "33b.c", "33b.s"};
/* 0x02209D5C */
char *const sMap34LayerB[3] = {0, "34b.c", "34b.s"};
/* 0x02209D68 */
char *const sMap35LayerB[3] = {0, "35b.c", "35b.s"};
/* 0x02209D74 */
char *const sMap36LayerB[3] = {0, "36b.c", "36b.s"};
/* 0x02209D80 */
char *const sMap37LayerB[3] = {0, "37b.c", "37b.s"};
/* 0x02209D8C */
char *const sMap38LayerB[3] = {0, "38b.c", "38b.s"};
/* 0x02209D98 */
char *const sMap39LayerB[3] = {0, "39b.c", "39b.s"};
/* 0x02209DA4 */
char *const sMap40LayerB[3] = {0, "40b.c", "40b.s"};
/* 0x02209DB0 */
char *const sMap41LayerB[3] = {0, "41b.c", "41b.s"};
/* 0x02209DBC */
char *const sMap42LayerB[3] = {0, "42b.c", "42b.s"};
/* 0x02209DC8 */
char *const sMap43LayerB[3] = {0, "43b.c", "43b.s"};
/* 0x02209DD4 */
char *const sMap44LayerB[3] = {0, "44b.c", "44b.s"};
/* 0x02209DE0 */
char *const sMap45LayerB[3] = {0, "45b.c", "45b.s"};
/* 0x02209DEC */
char *const sMap46LayerB[3] = {0, "46b.c", "46b.s"};
/* 0x02209DF8 */
char *const sMap47LayerB[3] = {0, "47b.c", "47b.s"};
/* 0x02209E04 */
char *const sMap48LayerB[3] = {0, "48b.c", "48b.s"};
/* 0x02209E10 */
char *const sMap49LayerB[3] = {0, "49b.c", "49b.s"};
/* 0x02209E1C */
char *const sMap50LayerB[3] = {0, "50b.c", "50b.s"};
/* 0x02209E28 */
char *const sMap51LayerB[3] = {0, "51b.c", "51b.s"};
/* 0x02209E34 */
char *const sMap52LayerB[3] = {0, "52b.c", "52b.s"};
/* 0x02209E40 */
char *const sMap53LayerB[3] = {0, "53b.c", "53b.s"};
/* 0x02209E4C */
char *const sMap54LayerB[3] = {0, "54b.c", "54b.s"};
/* 0x02209E58 */
char *const sMap55LayerB[3] = {0, "55b.c", "55b.s"};
/* 0x02209E64 */
char *const sMap56LayerB[3] = {0, "56b.c", "56b.s"};
/* 0x02209E70 */
char *const sMap57LayerB[3] = {0, "57b.c", "57b.s"};
/* 0x02209E7C */
char *const sMap58LayerB[3] = {0, "58b.c", "58b.s"};
/* 0x02209E88 */
char *const sMap59LayerB[3] = {0, "59b.c", "59b.s"};
/* 0x02209E94 */
char *const sMap60LayerB[3] = {0, "60b.c", "60b.s"};
/* 0x02209EA0 */
char *const sMap61LayerB[3] = {0, "61b.c", "61b.s"};
/* 0x02209EAC */
char *const sMap62LayerB[3] = {0, "62b.c", "62b.s"};
/* 0x02209EB8 */
char *const sMap63LayerB[3] = {0, "63b.c", "63b.s"};
/* 0x02209EC4 */
char *const sMap64LayerB[3] = {0, "64b.c", "64b.s"};
/* 0x02209ED0 */
char *const sMap65LayerB[3] = {0, "65b.c", "65b.s"};
/* 0x02209EDC */
char *const sMap66LayerB[3] = {0, "66b.c", "66b.s"};
/* 0x02209EE8 */
char *const sMap67LayerB[3] = {0, "67b.c", "67b.s"};
/* 0x02209EF4 */
char *const sMap68LayerB[3] = {0, "68b.c", "68b.s"};
/* 0x02209F00 */
char *const sMap69LayerB[3] = {0, "69b.c", "69b.s"};
/* 0x02209F0C */
char *const sMap70LayerB[3] = {0, "70b.c", "70b.s"};
/* 0x02209F18 */
char *const sMap71LayerB[3] = {0, "71b.c", "71b.s"};
/* 0x02209F24 */
char *const sMap72LayerB[3] = {0, "72b.c", "72b.s"};
/* 0x02209F30 */
char *const sMap73LayerB[3] = {0, "73b.c", "73b.s"};
/* 0x02209F3C */
char *const sMap74LayerB[3] = {0, "74b.c", "74b.s"};
/* 0x02209F48 */
char *const sMap75LayerB[3] = {0, "75b.c", "75b.s"};
/* 0x02209F54 */
char *const sMap76LayerB[3] = {0, "76b.c", "76b.s"};
/* 0x02209F60 */
char *const sMap77LayerB[3] = {0, "77b.c", "77b.s"};
/* 0x02209F6C */
char *const sMap78LayerB[3] = {0, "78b.c", "78b.s"};
/* 0x02209F78 */
char *const sMap79LayerB[3] = {0, "79b.c", "79b.s"};
/* 0x02209F84 */
char *const sMap80LayerB[3] = {0, "80b.c", "80b.s"};
/* 0x02209F90 */
char *const sMap81LayerB[3] = {0, "81b.c", "81b.s"};
/* 0x02209F9C */
char *const sMap82LayerB[3] = {0, "82b.c", "82b.s"};
/* 0x02209FA8 */
char *const sMap83LayerB[3] = {0, "83b.c", "83b.s"};
/* 0x02209FB4 */
char *const sMap84LayerB[3] = {0, "84b.c", "84b.s"};
/* 0x02209FC0 */
char *const sMap85LayerB[3] = {0, "85b.c", "85b.s"};
/* 0x02209FCC */
char *const sMap86LayerB[3] = {0, "86b.c", "86b.s"};
/* 0x02209FD8 */
char *const sMap87LayerB[3] = {0, "87b.c", "87b.s"};
/* 0x02209FE4 */
char *const sMap88LayerB[3] = {0, "88b.c", "88b.s"};
/* 0x02209FF0 */
char *const sMap89LayerB[3] = {0, "89b.c", "89b.s"};
/* 0x0220A014 */
char *const sMap90LayerB[3] = {0, "90b.c", "90b.s"};
/* 0x0220A02C */
char *const sMap91LayerB[3] = {0, "91b.c", "91b.s"};
/* 0x0220A050 */
char *const sMap92LayerB[3] = {0, "92b.c", "92b.s"};
/* 0x0220A068 */
char *const sMap93LayerB[3] = {0, "93b.c", "93b.s"};
/* 0x0220A08C */
char *const sMap94LayerB[3] = {0, "94b.c", "94b.s"};
/* 0x0220A0A4 */
char *const sMap95LayerB[3] = {0, "95b.c", "95b.s"};
/* 0x0220A0C8 */
char *const sMap96LayerB[3] = {0, "96b.c", "96b.s"};
/* 0x0220A0E0 */
char *const sMap97LayerB[3] = {0, "97b.c", "97b.s"};
/* 0x0220A104 */
char *const sMap98LayerB[3] = {0, "98b.c", "98b.s"};
/* 0x0220A11C */
char *const sMap99LayerB[3] = {0, "99b.c", "99b.s"};
/* 0x0220A140 */
char *const sMap100LayerB[3] = {0, "100b.c", "100b.s"};
/* 0x0220A158 */
char *const sMap101LayerB[3] = {0, "101b.c", "101b.s"};
/* 0x0220A17C */
char *const sMap102LayerB[3] = {0, "102b.c", "102b.s"};
/* 0x0220A194 */
char *const sMap103LayerB[3] = {0, "103b.c", "103b.s"};
/* 0x0220A1B8 */
char *const sMap104LayerB[3] = {0, "104b.c", "104b.s"};
/* 0x0220A1D0 */
char *const sMap105LayerB[3] = {0, "105b.c", "105b.s"};
/* 0x0220A1F4 */
char *const sMap106LayerB[3] = {0, "106b.c", "106b.s"};
/* 0x0220A20C */
char *const sMap107LayerB[3] = {0, "107b.c", "107b.s"};
/* 0x0220A230 */
char *const sMap108LayerB[3] = {0, "108b.c", "108b.s"};
/* 0x0220A248 */
char *const sMap109LayerB[3] = {0, "109b.c", "109b.s"};
/* 0x0220A26C */
char *const sMap110LayerB[3] = {0, "110b.c", "110b.s"};
/* 0x0220A284 */
char *const sMap111LayerB[3] = {0, "111b.c", "111b.s"};
/* 0x0220A2A8 */
char *const sMap112LayerB[3] = {0, "112b.c", "112b.s"};
/* 0x0220A2C0 */
char *const sMap113LayerB[3] = {0, "113b.c", "113b.s"};
/* 0x0220A2E4 */
char *const sMap114LayerB[3] = {0, "114b.c", "114b.s"};
/* 0x0220A2FC */
char *const sMap115LayerB[3] = {0, "115b.c", "115b.s"};
/* 0x0220A320 */
char *const sMap116LayerB[3] = {0, "116b.c", "116b.s"};
/* 0x0220A338 */
char *const sMap117LayerB[3] = {0, "117b.c", "117b.s"};
/* 0x0220A35C */
char *const sMap118LayerB[3] = {0, "118b.c", "118b.s"};
/* 0x0220A374 */
char *const sMap119LayerB[3] = {0, "119b.c", "119b.s"};
/* 0x0220A398 */
char *const sMap120LayerB[3] = {0, "120b.c", "120b.s"};
/* 0x0220A3B0 */
char *const sMap121LayerB[3] = {0, "121b.c", "121b.s"};
/* 0x0220A3D4 */
char *const sMap122LayerB[3] = {0, "122b.c", "122b.s"};
/* 0x0220A3EC */
char *const sMap123LayerB[3] = {0, "123b.c", "123b.s"};
/* 0x0220A410 */
char *const sMap124LayerB[3] = {0, "124b.c", "124b.s"};
/* 0x0220A428 */
char *const sMap125LayerB[3] = {0, "125b.c", "125b.s"};
/* 0x0220A44C */
char *const sMap126LayerB[3] = {0, "126b.c", "126b.s"};
/* 0x0220A464 */
char *const sMap127LayerB[3] = {0, "127b.c", "127b.s"};
/* 0x0220A488 */
char *const sMap128LayerB[3] = {0, "128b.c", "128b.s"};
/* 0x0220A4A0 */
char *const sMap129LayerB[3] = {0, "129b.c", "129b.s"};
/* 0x0220A4C4 */
char *const sMap130LayerB[3] = {0, "130b.c", "130b.s"};
/* 0x0220A4DC */
char *const sMap131LayerB[3] = {0, "131b.c", "131b.s"};
/* 0x0220A500 */
char *const sMap132LayerB[3] = {0, "132b.c", "132b.s"};
/* 0x0220A518 */
char *const sMap133LayerB[3] = {0, "133b.c", "133b.s"};
/* 0x0220A53C */
char *const sMap134LayerB[3] = {0, "134b.c", "134b.s"};
/* 0x0220A554 */
char *const sMap135LayerB[3] = {0, "135b.c", "135b.s"};
/* 0x0220A578 */
char *const sMap136LayerB[3] = {0, "136b.c", "136b.s"};
/* 0x0220A590 */
char *const sMap137LayerB[3] = {0, "137b.c", "137b.s"};
/* 0x0220A5B4 */
char *const sMap138LayerB[3] = {0, "138b.c", "138b.s"};
/* 0x0220A5CC */
char *const sMap139LayerB[3] = {0, "139b.c", "139b.s"};
/* 0x0220A5F0 */
char *const sMap140LayerB[3] = {0, "140b.c", "140b.s"};
/* 0x0220A608 */
char *const sMap141LayerB[3] = {0, "141b.c", "141b.s"};
/* 0x0220A62C */
char *const sMap142LayerB[3] = {0, "142b.c", "142b.s"};
/* 0x0220A644 */
char *const sMap143LayerB[3] = {0, "143b.c", "143b.s"};
/* 0x0220A668 */
char *const sMap144LayerB[3] = {0, "144b.c", "144b.s"};
/* 0x0220A680 */
char *const sMap145LayerB[3] = {0, "145b.c", "145b.s"};
/* 0x0220A6A4 */
char *const sMap146LayerB[3] = {0, "146b.c", "146b.s"};
/* 0x0220A6BC */
char *const sMap147LayerB[3] = {0, "147b.c", "147b.s"};
/* 0x0220A6E0 */
char *const sMap148LayerB[3] = {0, "148b.c", "148b.s"};
/* 0x0220A6F8 */
char *const sMap149LayerB[3] = {0, "149b.c", "149b.s"};
/* 0x0220A71C */
char *const sMap150LayerB[3] = {0, "150b.c", "150b.s"};
/* 0x0220A734 */
char *const sMap151LayerB[3] = {0, "151b.c", "151b.s"};
/* 0x0220A758 */
char *const sMap152LayerB[3] = {0, "152b.c", "152b.s"};
/* 0x0220A770 */
char *const sMap153LayerB[3] = {0, "153b.c", "153b.s"};
/* 0x0220A794 */
char *const sMap154LayerB[3] = {0, "154b.c", "154b.s"};
/* 0x0220A7AC */
char *const sMap155LayerB[3] = {0, "155b.c", "155b.s"};
/* 0x0220A7D0 */
char *const sMap156LayerB[3] = {0, "156b.c", "156b.s"};
/* 0x0220A7E8 */
char *const sMap157LayerB[3] = {0, "157b.c", "157b.s"};
/* 0x0220A80C */
char *const sMap158LayerB[3] = {0, "158b.c", "158b.s"};
/* 0x0220A824 */
char *const sMap159LayerB[3] = {0, "159b.c", "159b.s"};
/* 0x0220A848 */
char *const sMap160LayerB[3] = {0, "160b.c", "160b.s"};
/* 0x0220A860 */
char *const sMap161LayerB[3] = {0, "161b.c", "161b.s"};
/* 0x0220A884 */
char *const sMap162LayerB[3] = {0, "162b.c", "162b.s"};
/* 0x0220A89C */
char *const sMap163LayerB[3] = {0, "163b.c", "163b.s"};
/* 0x0220A8C0 */
char *const sMap164LayerB[3] = {0, "164b.c", "164b.s"};
/* 0x0220A8D8 */
char *const sMap165LayerB[3] = {0, "165b.c", "165b.s"};
/* 0x0220A8FC */
char *const sMap166LayerB[3] = {0, "166b.c", "166b.s"};
/* 0x0220A914 */
char *const sMap167LayerB[3] = {0, "167b.c", "167b.s"};
/* 0x0220A938 */
char *const sMap168LayerB[3] = {0, "168b.c", "168b.s"};
/* 0x0220A950 */
char *const sMap169LayerB[3] = {0, "169b.c", "169b.s"};
/* 0x0220A974 */
char *const sMap170LayerB[3] = {0, "170b.c", "170b.s"};
/* 0x0220A98C */
char *const sMap171LayerB[3] = {0, "171b.c", "171b.s"};
/* 0x0220A9B0 */
char *const sMap172LayerB[3] = {0, "172b.c", "172b.s"};
/* 0x0220A9C8 */
char *const sMap173LayerB[3] = {0, "173b.c", "173b.s"};
/* 0x0220A9EC */
char *const sMap174LayerB[3] = {0, "174b.c", "174b.s"};
/* 0x0220AA04 */
char *const sMap175LayerB[3] = {0, "175b.c", "175b.s"};
/* 0x0220AA28 */
char *const sMap176LayerB[3] = {0, "176b.c", "176b.s"};
/* 0x0220AA40 */
char *const sMap177LayerB[3] = {0, "177b.c", "177b.s"};
/* 0x0220AA64 */
char *const sMap178LayerB[3] = {0, "178b.c", "178b.s"};
/* 0x0220AA7C */
char *const sMap179LayerB[3] = {0, "179b.c", "179b.s"};
/* 0x0220AAA0 */
char *const sMap180LayerB[3] = {0, "180b.c", "180b.s"};
/* 0x0220AAB8 */
char *const sMap181LayerB[3] = {0, "181b.c", "181b.s"};
/* 0x0220AADC */
char *const sMap182LayerB[3] = {0, "182b.c", "182b.s"};
/* 0x0220AAF4 */
char *const sMap183LayerB[3] = {0, "183b.c", "183b.s"};
/* 0x0220AB18 */
char *const sMap184LayerB[3] = {0, "184b.c", "184b.s"};
/* 0x0220AB30 */
char *const sMap185LayerB[3] = {0, "185b.c", "185b.s"};
/* 0x0220AB54 */
char *const sMap186LayerB[3] = {0, "186b.c", "186b.s"};
/* 0x0220AB6C */
char *const sMap187LayerB[3] = {0, "187b.c", "187b.s"};
/* 0x0220AB90 */
char *const sMap188LayerB[3] = {0, "188b.c", "188b.s"};
/* 0x0220ABA8 */
char *const sMap189LayerB[3] = {0, "189b.c", "189b.s"};
/* 0x0220ABCC */
char *const sMap190LayerB[3] = {0, "190b.c", "190b.s"};
/* 0x0220930C */
char *const sMap191LayerB[3] = {0, "191b.c", "191b.s"};
/* 0x02209330 */
char *const sMap192LayerB[3] = {0, "192b.c", "192b.s"};
/* 0x02209348 */
char *const sMap193LayerB[3] = {0, "193b.c", "193b.s"};
/* 0x0220936C */
char *const sMap194LayerB[3] = {0, "194b.c", "194b.s"};
/* 0x02209384 */
char *const sMap195LayerB[3] = {0, "195b.c", "195b.s"};
/* 0x022093A8 */
char *const sMap196LayerB[3] = {0, "196b.c", "196b.s"};
/* 0x022093C0 */
char *const sMap197LayerB[3] = {0, "197b.c", "197b.s"};
/* 0x022093E4 */
char *const sMap198LayerB[3] = {0, "198b.c", "198b.s"};
/* 0x022093FC */
char *const sMap199LayerB[3] = {0, "199b.c", "199b.s"};
/* 0x02209420 */
char *const sMap200LayerB[3] = {0, "200b.c", "200b.s"};
/* 0x02209438 */
char *const sMap201LayerB[3] = {0, "201b.c", "201b.s"};
/* 0x0220945C */
char *const sMap202LayerB[3] = {0, "202b.c", "202b.s"};
/* 0x02209474 */
char *const sMap203LayerB[3] = {0, "203b.c", "203b.s"};
/* 0x02209498 */
char *const sMap204LayerB[3] = {0, "204b.c", "204b.s"};
/* 0x022094B0 */
char *const sMap205LayerB[3] = {0, "205b.c", "205b.s"};
/* 0x022094D4 */
char *const sMap206LayerB[3] = {0, "206b.c", "206b.s"};
/* 0x022094EC */
char *const sMap207LayerB[3] = {0, "207b.c", "207b.s"};
/* 0x02209510 */
char *const sMap208LayerB[3] = {0, "208b.c", "208b.s"};
/* 0x02209528 */
char *const sMap209LayerB[3] = {0, "209b.c", "209b.s"};
/* 0x0220954C */
char *const sMap210LayerB[3] = {0, "210b.c", "210b.s"};
/* 0x02209564 */
char *const sMap211LayerB[3] = {0, "211b.c", "211b.s"};
/* 0x02209588 */
char *const sMap212LayerB[3] = {0, "212b.c", "212b.s"};
/* 0x022095A0 */
char *const sMap213LayerB[3] = {0, "213b.c", "213b.s"};
/* 0x022095C4 */
char *const sMap214LayerB[3] = {0, "214b.c", "214b.s"};
/* 0x022095DC */
char *const sMap215LayerB[3] = {0, "215b.c", "215b.s"};
/* 0x02209600 */
char *const sMap216LayerB[3] = {0, "216b.c", "216b.s"};
/* 0x02209618 */
char *const sMap217LayerB[3] = {0, "217b.c", "217b.s"};
/* 0x0220963C */
char *const sMap218LayerB[3] = {0, "218b.c", "218b.s"};
/* 0x02209654 */
char *const sMap219LayerB[3] = {0, "219b.c", "219b.s"};
/* 0x02209678 */
char *const sMap220LayerB[3] = {0, "220b.c", "220b.s"};
/* 0x02209690 */
char *const sMap221LayerB[3] = {0, "221b.c", "221b.s"};
/* 0x022096B4 */
char *const sMap222LayerB[3] = {0, "222b.c", "222b.s"};
/* 0x022096CC */
char *const sMap223LayerB[3] = {0, "223b.c", "223b.s"};
/* 0x022096F0 */
char *const sMap224LayerB[3] = {0, "224b.c", "224b.s"};
/* 0x02209708 */
char *const sMap225LayerB[3] = {0, "225b.c", "225b.s"};
/* 0x0220972C */
char *const sMap226LayerB[3] = {0, "226b.c", "226b.s"};
/* 0x02209744 */
char *const sMap227LayerB[3] = {0, "227b.c", "227b.s"};
/* 0x02209768 */
char *const sMap228LayerB[3] = {0, "228b.c", "228b.s"};
/* 0x02209780 */
char *const sMap229LayerB[3] = {0, "229b.c", "229b.s"};
/* 0x022097A4 */
char *const sMap230LayerB[3] = {0, "230b.c", "230b.s"};
/* 0x022097BC */
char *const sMap231LayerB[3] = {0, "231b.c", "231b.s"};
/* 0x022097E0 */
char *const sMap232LayerB[3] = {0, "232b.c", "232b.s"};
/* 0x022097F8 */
char *const sMap233LayerB[3] = {0, "233b.c", "233b.s"};
/* 0x0220981C */
char *const sMap234LayerB[3] = {0, "234b.c", "234b.s"};
/* 0x02209834 */
char *const sMap235LayerB[3] = {0, "235b.c", "235b.s"};
/* 0x02209858 */
char *const sMap236LayerB[3] = {0, "236b.c", "236b.s"};
/* 0x02209870 */
char *const sMap237LayerB[3] = {0, "237b.c", "237b.s"};
/* 0x02209894 */
char *const sMap238LayerB[3] = {0, "238b.c", "238b.s"};
/* 0x022098AC */
char *const sMap239LayerB[3] = {0, "239b.c", "239b.s"};
/* 0x022098D0 */
char *const sMap240LayerB[3] = {0, "240b.c", "240b.s"};
/* 0x022098E8 */
char *const sMap241LayerB[3] = {0, "241b.c", "241b.s"};
/* 0x0220990C */
char *const sMap242LayerB[3] = {0, "242b.c", "242b.s"};
/* 0x02209924 */
char *const sMap243LayerB[3] = {0, "243b.c", "243b.s"};
/* 0x02209948 */
char *const sMap244LayerB[3] = {0, "244b.c", "244b.s"};
/* 0x02209960 */
char *const sMap245LayerB[3] = {0, "245b.c", "245b.s"};
/* 0x02209984 */
char *const sMap246LayerB[3] = {0, "246b.c", "246b.s"};
/* 0x0220999C */
char *const sMap247LayerB[3] = {0, "247b.c", "247b.s"};
/* 0x022099C0 */
char *const sMap248LayerB[3] = {0, "248b.c", "248b.s"};
/* 0x022099D8 */
char *const sMap249LayerB[3] = {0, "249b.c", "249b.s"};
/* 0x022099FC */
char *const sMap250LayerB[3] = {0, "250b.c", "250b.s"};
/* 0x02209A14 */
char *const sMap251LayerB[3] = {0, "251b.c", "251b.s"};
/* 0x02209A38 */
char *const sMap252LayerB[3] = {0, "252b.c", "252b.s"};
/* 0x02209A50 */
char *const sMap253LayerB[3] = {0, "253b.c", "253b.s"};
/* 0x02209A74 */
char *const sMap254LayerB[3] = {0, "254b.c", "254b.s"};
/* 0x02209A8C */
char *const sMap255LayerB[3] = {0, "255b.c", "255b.s"};
/* 0x02209AB0 */
char *const sMap256LayerB[3] = {0, "256b.c", "256b.s"};
/* 0x02209AC8 */
char *const sMap257LayerB[3] = {0, "257b.c", "257b.s"};
/* 0x02209AEC */
char *const sMap258LayerB[3] = {0, "258b.c", "258b.s"};
/* 0x02209B04 */
char *const sMap259LayerB[3] = {0, "259b.c", "259b.s"};
/* 0x02209B28 */
char *const sMap260LayerB[3] = {0, "260b.c", "260b.s"};
/* 0x02209B40 */
char *const sMap261LayerB[3] = {0, "261b.c", "261b.s"};
/* 0x02209B64 */
char *const sMap262LayerB[3] = {0, "262b.c", "262b.s"};
/* 0x02209B7C */
char *const sMap263LayerB[3] = {0, "263b.c", "263b.s"};
/* 0x02209BA0 */
char *const sMap264LayerB[3] = {0, "264b.c", "264b.s"};
/* 0x02213118 */
char *const *gMapLayerBFiles[265] = {
    sMap0LayerB, sMap1LayerB, sMap2LayerB, sMap3LayerB, sMap4LayerB, sMap5LayerB,
    sMap6LayerB, sMap7LayerB, sMap8LayerB, sMap9LayerB, sMap10LayerB, sMap11LayerB,
    sMap12LayerB, sMap13LayerB, sMap14LayerB, sMap15LayerB, sMap16LayerB, sMap17LayerB,
    sMap18LayerB, sMap19LayerB, sMap20LayerB, sMap21LayerB, sMap22LayerB, sMap23LayerB,
    sMap24LayerB, sMap25LayerB, sMap26LayerB, sMap27LayerB, sMap28LayerB, sMap29LayerB,
    sMap30LayerB, sMap31LayerB, sMap32LayerB, sMap33LayerB, sMap34LayerB, sMap35LayerB,
    sMap36LayerB, sMap37LayerB, sMap38LayerB, sMap39LayerB, sMap40LayerB, sMap41LayerB,
    sMap42LayerB, sMap43LayerB, sMap44LayerB, sMap45LayerB, sMap46LayerB, sMap47LayerB,
    sMap48LayerB, sMap49LayerB, sMap50LayerB, sMap51LayerB, sMap52LayerB, sMap53LayerB,
    sMap54LayerB, sMap55LayerB, sMap56LayerB, sMap57LayerB, sMap58LayerB, sMap59LayerB,
    sMap60LayerB, sMap61LayerB, sMap62LayerB, sMap63LayerB, sMap64LayerB, sMap65LayerB,
    sMap66LayerB, sMap67LayerB, sMap68LayerB, sMap69LayerB, sMap70LayerB, sMap71LayerB,
    sMap72LayerB, sMap73LayerB, sMap74LayerB, sMap75LayerB, sMap76LayerB, sMap77LayerB,
    sMap78LayerB, sMap79LayerB, sMap80LayerB, sMap81LayerB, sMap82LayerB, sMap83LayerB,
    sMap84LayerB, sMap85LayerB, sMap86LayerB, sMap87LayerB, sMap88LayerB, sMap89LayerB,
    sMap90LayerB, sMap91LayerB, sMap92LayerB, sMap93LayerB, sMap94LayerB, sMap95LayerB,
    sMap96LayerB, sMap97LayerB, sMap98LayerB, sMap99LayerB, sMap100LayerB, sMap101LayerB,
    sMap102LayerB, sMap103LayerB, sMap104LayerB, sMap105LayerB, sMap106LayerB, sMap107LayerB,
    sMap108LayerB, sMap109LayerB, sMap110LayerB, sMap111LayerB, sMap112LayerB, sMap113LayerB,
    sMap114LayerB, sMap115LayerB, sMap116LayerB, sMap117LayerB, sMap118LayerB, sMap119LayerB,
    sMap120LayerB, sMap121LayerB, sMap122LayerB, sMap123LayerB, sMap124LayerB, sMap125LayerB,
    sMap126LayerB, sMap127LayerB, sMap128LayerB, sMap129LayerB, sMap130LayerB, sMap131LayerB,
    sMap132LayerB, sMap133LayerB, sMap134LayerB, sMap135LayerB, sMap136LayerB, sMap137LayerB,
    sMap138LayerB, sMap139LayerB, sMap140LayerB, sMap141LayerB, sMap142LayerB, sMap143LayerB,
    sMap144LayerB, sMap145LayerB, sMap146LayerB, sMap147LayerB, sMap148LayerB, sMap149LayerB,
    sMap150LayerB, sMap151LayerB, sMap152LayerB, sMap153LayerB, sMap154LayerB, sMap155LayerB,
    sMap156LayerB, sMap157LayerB, sMap158LayerB, sMap159LayerB, sMap160LayerB, sMap161LayerB,
    sMap162LayerB, sMap163LayerB, sMap164LayerB, sMap165LayerB, sMap166LayerB, sMap167LayerB,
    sMap168LayerB, sMap169LayerB, sMap170LayerB, sMap171LayerB, sMap172LayerB, sMap173LayerB,
    sMap174LayerB, sMap175LayerB, sMap176LayerB, sMap177LayerB, sMap178LayerB, sMap179LayerB,
    sMap180LayerB, sMap181LayerB, sMap182LayerB, sMap183LayerB, sMap184LayerB, sMap185LayerB,
    sMap186LayerB, sMap187LayerB, sMap188LayerB, sMap189LayerB, sMap190LayerB, sMap191LayerB,
    sMap192LayerB, sMap193LayerB, sMap194LayerB, sMap195LayerB, sMap196LayerB, sMap197LayerB,
    sMap198LayerB, sMap199LayerB, sMap200LayerB, sMap201LayerB, sMap202LayerB, sMap203LayerB,
    sMap204LayerB, sMap205LayerB, sMap206LayerB, sMap207LayerB, sMap208LayerB, sMap209LayerB,
    sMap210LayerB, sMap211LayerB, sMap212LayerB, sMap213LayerB, sMap214LayerB, sMap215LayerB,
    sMap216LayerB, sMap217LayerB, sMap218LayerB, sMap219LayerB, sMap220LayerB, sMap221LayerB,
    sMap222LayerB, sMap223LayerB, sMap224LayerB, sMap225LayerB, sMap226LayerB, sMap227LayerB,
    sMap228LayerB, sMap229LayerB, sMap230LayerB, sMap231LayerB, sMap232LayerB, sMap233LayerB,
    sMap234LayerB, sMap235LayerB, sMap236LayerB, sMap237LayerB, sMap238LayerB, sMap239LayerB,
    sMap240LayerB, sMap241LayerB, sMap242LayerB, sMap243LayerB, sMap244LayerB, sMap245LayerB,
    sMap246LayerB, sMap247LayerB, sMap248LayerB, sMap249LayerB, sMap250LayerB, sMap251LayerB,
    sMap252LayerB, sMap253LayerB, sMap254LayerB, sMap255LayerB, sMap256LayerB, sMap257LayerB,
    sMap258LayerB, sMap259LayerB, sMap260LayerB, sMap261LayerB, sMap262LayerB, sMap263LayerB,
    sMap264LayerB,
};

/* layer c: no map of this game has one, so every entry is 0.
 * This table is NOT in the ROM: nothing reads it, and the linker leaves out a .bss section that nothing uses.
 * What shows it: the compiler sorts the objects of a file by size, and the ROM's order comes out only with one more
 * object of 1060 bytes (265 pointers) at this place; Digimon World DS has a filled table of layer c here.
 * UNDECIDABLE: the name, the type, and that it was this table; only its size and place are shown. */
char *const *mapLayerC[265] = {0};

/* 0x0220CD04 bit maps of the places where nobody can walk, up to eight files per map; every map has only the first */
char *const gMapCollisionFiles[265][8] = {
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

/* 0x02213960 scroll settings and palette effects (MapConfig) */
char *gMapConfigFiles[265] = {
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

/* 0x02213D84 kinds of ground, for the step effects (MapGround in map_areas.c) */
char *gMapGroundFiles[265] = {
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

/* 0x0220ABE4 step effects: for each of the 16 kinds of ground the sprite that a character leaves there, 65535 = none (Map_LoadSub) */
const u16 gMapStepEffects[265][16] = {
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

/* UNDECIDABLE: what these two variables of 4 bytes were. They are NOT in the ROM (nothing reads them, the linker leaves them out),
 * and their names, their type and their purpose are unknown. What shows them: the compiler sorts the objects of a file by size,
 * and the ROM's order comes out only with exactly two more 4-byte objects behind all others.
 * Both files of this kind in Digimon World DS need the same two. */
int unknownA;
int unknownB;
