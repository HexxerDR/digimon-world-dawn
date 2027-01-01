/* Overlay 2, data only: the file names of the battle backgrounds, one record per battle map (0-75) in each of four tables.
 * Used by BattleBg_LoadFiles, which reads them from the folder /dat/btmap/. A name is <map><kind>.<number>; 0 = the map has no such file.
 * .rodata 0x02251714 (records), .data 0x022555D8 (names, tables).
 * No special flags. */
#include "types.h"
#include "shared/battle.h"

/* back picture: palette, characters (tiles), screen (map) */
/* 0x02251870 */
char *const gBattleBgBackFiles0[3] = {"0ap", "0ac", "0as"};
/* 0x02251E28 */
char *const gBattleBgBackFiles1[3] = {"1ap", "1ac", "1as"};
/* 0x02251888 */
char *const gBattleBgBackFiles2[3] = {"2ap", "2ac", "2as"};
/* 0x022518A0 */
char *const gBattleBgBackFiles3[3] = {"3ap", "3ac", "3as"};
/* 0x022518AC */
char *const gBattleBgBackFiles4[3] = {"4ap", "4ac", "4as"};
/* 0x022518C4 */
char *const gBattleBgBackFiles5[3] = {"5ap", "5ac", "5as"};
/* 0x022518DC */
char *const gBattleBgBackFiles6[3] = {"6ap", "6ac", "6as"};
/* 0x02251D38 */
char *const gBattleBgBackFiles7[3] = {"7ap", "7ac", "7as"};
/* 0x022518F4 */
char *const gBattleBgBackFiles8[3] = {"8ap", "8ac", "8as"};
/* 0x0225190C */
char *const gBattleBgBackFiles9[3] = {"9ap", "9ac", "9as"};
/* 0x02251918 */
char *const gBattleBgBackFiles10[3] = {"10ap", "10ac", "10as"};
/* 0x02251930 */
char *const gBattleBgBackFiles11[3] = {"11ap", "11ac", "11as"};
/* 0x02251948 */
char *const gBattleBgBackFiles12[3] = {"12ap", "12ac", "12as"};
/* 0x02251C84 */
char *const gBattleBgBackFiles13[3] = {"13ap", "13ac", "13as"};
/* 0x02251960 */
char *const gBattleBgBackFiles14[3] = {"14ap", "14ac", "14as"};
/* 0x02251978 */
char *const gBattleBgBackFiles15[3] = {"15ap", "15ac", "15as"};
/* 0x02251984 */
char *const gBattleBgBackFiles16[3] = {"16ap", "16ac", "16as"};
/* 0x0225199C */
char *const gBattleBgBackFiles17[3] = {"17ap", "17ac", "17as"};
/* 0x022519B4 */
char *const gBattleBgBackFiles18[3] = {"18ap", "18ac", "18as"};
/* 0x022519C0 */
char *const gBattleBgBackFiles19[3] = {"19ap", "19ac", "19as"};
/* 0x022519D8 */
char *const gBattleBgBackFiles20[3] = {"20ap", "20ac", "20as"};
/* 0x022519F0 */
char *const gBattleBgBackFiles21[3] = {"21ap", "21ac", "21as"};
/* 0x022519FC */
char *const gBattleBgBackFiles22[3] = {"22ap", "22ac", "22as"};
/* 0x02251A14 */
char *const gBattleBgBackFiles23[3] = {"23ap", "23ac", "23as"};
/* 0x02251A2C */
char *const gBattleBgBackFiles24[3] = {"24ap", "24ac", "24as"};
/* 0x02251A38 */
char *const gBattleBgBackFiles25[3] = {"25ap", "25ac", "25as"};
/* 0x02251A50 */
char *const gBattleBgBackFiles26[3] = {"26ap", "26ac", "26as"};
/* 0x02251A68 */
char *const gBattleBgBackFiles27[3] = {"27ap", "27ac", "27as"};
/* 0x02251A74 */
char *const gBattleBgBackFiles28[3] = {"28ap", "28ac", "28as"};
/* 0x02251A8C */
char *const gBattleBgBackFiles29[3] = {"29ap", "29ac", "29as"};
/* 0x02251AA4 */
char *const gBattleBgBackFiles30[3] = {"30ap", "30ac", "30as"};
/* 0x02251AB0 */
char *const gBattleBgBackFiles31[3] = {"31ap", "31ac", "31as"};
/* 0x02251AC8 */
char *const gBattleBgBackFiles32[3] = {"32ap", "32ac", "32as"};
/* 0x02251AE0 */
char *const gBattleBgBackFiles33[3] = {"33ap", "33ac", "33as"};
/* 0x02251AEC */
char *const gBattleBgBackFiles34[3] = {"34ap", "34ac", "34as"};
/* 0x02251B04 */
char *const gBattleBgBackFiles35[3] = {"35ap", "35ac", "35as"};
/* 0x02251B1C */
char *const gBattleBgBackFiles36[3] = {"36ap", "36ac", "36as"};
/* 0x02251B28 */
char *const gBattleBgBackFiles37[3] = {"37ap", "37ac", "37as"};
/* 0x02251B40 */
char *const gBattleBgBackFiles38[3] = {"38ap", "38ac", "38as"};
/* 0x02251B58 */
char *const gBattleBgBackFiles39[3] = {"39ap", "39ac", "39as"};
/* 0x02251B64 */
char *const gBattleBgBackFiles40[3] = {"40ap", "40ac", "40as"};
/* 0x02251B7C */
char *const gBattleBgBackFiles41[3] = {"41ap", "41ac", "41as"};
/* 0x02251B94 */
char *const gBattleBgBackFiles42[3] = {"42ap", "42ac", "42as"};
/* 0x02251BA0 */
char *const gBattleBgBackFiles43[3] = {"43ap", "43ac", "43as"};
/* 0x02251BB8 */
char *const gBattleBgBackFiles44[3] = {"44ap", "44ac", "44as"};
/* 0x02251BD0 */
char *const gBattleBgBackFiles45[3] = {"45ap", "45ac", "45as"};
/* 0x02251BDC */
char *const gBattleBgBackFiles46[3] = {"46ap", "46ac", "46as"};
/* 0x02251BF4 */
char *const gBattleBgBackFiles47[3] = {"47ap", "47ac", "47as"};
/* 0x02251C0C */
char *const gBattleBgBackFiles48[3] = {"48ap", "48ac", "48as"};
/* 0x02251C18 */
char *const gBattleBgBackFiles49[3] = {"49ap", "49ac", "49as"};
/* 0x02251C30 */
char *const gBattleBgBackFiles50[3] = {"50ap", "50ac", "50as"};
/* 0x02251C48 */
char *const gBattleBgBackFiles51[3] = {"51ap", "51ac", "51as"};
/* 0x02251C54 */
char *const gBattleBgBackFiles52[3] = {"52ap", "52ac", "52as"};
/* 0x02251C6C */
char *const gBattleBgBackFiles53[3] = {"53ap", "53ac", "53as"};
/* 0x02251C78 */
char *const gBattleBgBackFiles54[3] = {"54ap", "54ac", "54as"};
/* 0x02251C90 */
char *const gBattleBgBackFiles55[3] = {"55ap", "55ac", "55as"};
/* 0x02251C9C */
char *const gBattleBgBackFiles56[3] = {"56ap", "56ac", "56as"};
/* 0x02251CA8 */
char *const gBattleBgBackFiles57[3] = {"57ap", "57ac", "57as"};
/* 0x02251CB4 */
char *const gBattleBgBackFiles58[3] = {"58ap", "58ac", "58as"};
/* 0x02251CC0 */
char *const gBattleBgBackFiles59[3] = {"59ap", "59ac", "59as"};
/* 0x02251CCC */
char *const gBattleBgBackFiles60[3] = {"60ap", "60ac", "60as"};
/* 0x02251CD8 */
char *const gBattleBgBackFiles61[3] = {"61ap", "61ac", "61as"};
/* 0x02251CE4 */
char *const gBattleBgBackFiles62[3] = {"62ap", "62ac", "62as"};
/* 0x02251CF0 */
char *const gBattleBgBackFiles63[3] = {"63ap", "63ac", "63as"};
/* 0x02251CFC */
char *const gBattleBgBackFiles64[3] = {"64ap", "64ac", "64as"};
/* 0x02251D08 */
char *const gBattleBgBackFiles65[3] = {"65ap", "65ac", "65as"};
/* 0x02251D14 */
char *const gBattleBgBackFiles66[3] = {"66ap", "66ac", "66as"};
/* 0x02251D20 */
char *const gBattleBgBackFiles67[3] = {"67ap", "67ac", "67as"};
/* 0x02251D2C */
char *const gBattleBgBackFiles68[3] = {"68ap", "68ac", "68as"};
/* 0x02251D44 */
char *const gBattleBgBackFiles69[3] = {"69ap", "69ac", "69as"};
/* 0x02251D50 */
char *const gBattleBgBackFiles70[3] = {"70ap", "70ac", "70as"};
/* 0x02251D5C */
char *const gBattleBgBackFiles71[3] = {"71ap", "71ac", "71as"};
/* 0x02251D68 */
char *const gBattleBgBackFiles72[3] = {"72ap", "72ac", "72as"};
/* 0x02251D74 */
char *const gBattleBgBackFiles73[3] = {"73ap", "73ac", "73as"};
/* 0x02251D80 */
char *const gBattleBgBackFiles74[3] = {"74ap", "74ac", "74as"};
/* 0x02251D8C */
char *const gBattleBgBackFiles75[3] = {"75ap", "75ac", "75as"};
/* 0x02256990 */
char *const *gBattleBgBackFiles[76] = {
    gBattleBgBackFiles0, gBattleBgBackFiles1, gBattleBgBackFiles2, gBattleBgBackFiles3, gBattleBgBackFiles4, gBattleBgBackFiles5,
    gBattleBgBackFiles6, gBattleBgBackFiles7, gBattleBgBackFiles8, gBattleBgBackFiles9, gBattleBgBackFiles10, gBattleBgBackFiles11,
    gBattleBgBackFiles12, gBattleBgBackFiles13, gBattleBgBackFiles14, gBattleBgBackFiles15, gBattleBgBackFiles16, gBattleBgBackFiles17,
    gBattleBgBackFiles18, gBattleBgBackFiles19, gBattleBgBackFiles20, gBattleBgBackFiles21, gBattleBgBackFiles22, gBattleBgBackFiles23,
    gBattleBgBackFiles24, gBattleBgBackFiles25, gBattleBgBackFiles26, gBattleBgBackFiles27, gBattleBgBackFiles28, gBattleBgBackFiles29,
    gBattleBgBackFiles30, gBattleBgBackFiles31, gBattleBgBackFiles32, gBattleBgBackFiles33, gBattleBgBackFiles34, gBattleBgBackFiles35,
    gBattleBgBackFiles36, gBattleBgBackFiles37, gBattleBgBackFiles38, gBattleBgBackFiles39, gBattleBgBackFiles40, gBattleBgBackFiles41,
    gBattleBgBackFiles42, gBattleBgBackFiles43, gBattleBgBackFiles44, gBattleBgBackFiles45, gBattleBgBackFiles46, gBattleBgBackFiles47,
    gBattleBgBackFiles48, gBattleBgBackFiles49, gBattleBgBackFiles50, gBattleBgBackFiles51, gBattleBgBackFiles52, gBattleBgBackFiles53,
    gBattleBgBackFiles54, gBattleBgBackFiles55, gBattleBgBackFiles56, gBattleBgBackFiles57, gBattleBgBackFiles58, gBattleBgBackFiles59,
    gBattleBgBackFiles60, gBattleBgBackFiles61, gBattleBgBackFiles62, gBattleBgBackFiles63, gBattleBgBackFiles64, gBattleBgBackFiles65,
    gBattleBgBackFiles66, gBattleBgBackFiles67, gBattleBgBackFiles68, gBattleBgBackFiles69, gBattleBgBackFiles70, gBattleBgBackFiles71,
    gBattleBgBackFiles72, gBattleBgBackFiles73, gBattleBgBackFiles74, gBattleBgBackFiles75,
};

/* front picture: palette, characters, screen */
/* 0x02251D98 */
char *const gBattleBgFrontFiles0[3] = {0, "0bc", "0bs"};
/* 0x02251DA4 */
char *const gBattleBgFrontFiles1[3] = {0, "1bc", "1bs"};
/* 0x02251DB0 */
char *const gBattleBgFrontFiles2[3] = {0, "2bc", "2bs"};
/* 0x02251DBC */
char *const gBattleBgFrontFiles3[3] = {0, "3bc", "3bs"};
/* 0x02251DC8 */
char *const gBattleBgFrontFiles4[3] = {0, "4bc", "4bs"};
/* 0x02251DD4 */
char *const gBattleBgFrontFiles5[3] = {0, "5bc", "5bs"};
/* 0x02251DE0 */
char *const gBattleBgFrontFiles6[3] = {0, "6bc", "6bs"};
/* 0x02251DEC */
char *const gBattleBgFrontFiles7[3] = {0, "7bc", "7bs"};
/* 0x02251DF8 */
char *const gBattleBgFrontFiles8[3] = {0, "8bc", "8bs"};
/* 0x02251E04 */
char *const gBattleBgFrontFiles9[3] = {0, "9bc", "9bs"};
/* 0x02251E10 */
char *const gBattleBgFrontFiles10[3] = {0, "10bc", "10bs"};
/* 0x02251E1C */
char *const gBattleBgFrontFiles11[3] = {0, "11bc", "11bs"};
/* 0x02251714 */
char *const gBattleBgFrontFiles12[3] = {0, "12bc", "12bs"};
/* 0x02251720 */
char *const gBattleBgFrontFiles13[3] = {0, "13bc", "13bs"};
/* 0x0225172C */
char *const gBattleBgFrontFiles14[3] = {0, "14bc", "14bs"};
/* 0x02251738 */
char *const gBattleBgFrontFiles15[3] = {0, "15bc", "15bs"};
/* 0x02251744 */
char *const gBattleBgFrontFiles16[3] = {0, "16bc", "16bs"};
/* 0x02251750 */
char *const gBattleBgFrontFiles17[3] = {0, "17bc", "17bs"};
/* 0x0225175C */
char *const gBattleBgFrontFiles18[3] = {0, "18bc", "18bs"};
/* 0x02251768 */
char *const gBattleBgFrontFiles19[3] = {0, "19bc", "19bs"};
/* 0x02251774 */
char *const gBattleBgFrontFiles20[3] = {0, "20bc", "20bs"};
/* 0x02251780 */
char *const gBattleBgFrontFiles21[3] = {0, "21bc", "21bs"};
/* 0x0225178C */
char *const gBattleBgFrontFiles22[3] = {0, "22bc", "22bs"};
/* 0x02251798 */
char *const gBattleBgFrontFiles23[3] = {0, "23bc", "23bs"};
/* 0x022517A4 */
char *const gBattleBgFrontFiles24[3] = {0, "24bc", "24bs"};
/* 0x022517B0 */
char *const gBattleBgFrontFiles25[3] = {0, "25bc", "25bs"};
/* 0x022517BC */
char *const gBattleBgFrontFiles26[3] = {0, "26bc", "26bs"};
/* 0x022517C8 */
char *const gBattleBgFrontFiles27[3] = {0, "27bc", "27bs"};
/* 0x022517D4 */
char *const gBattleBgFrontFiles28[3] = {0, "28bc", "28bs"};
/* 0x022517E0 */
char *const gBattleBgFrontFiles29[3] = {0, "29bc", "29bs"};
/* 0x022517EC */
char *const gBattleBgFrontFiles30[3] = {0, "30bc", "30bs"};
/* 0x022517F8 */
char *const gBattleBgFrontFiles31[3] = {0, "31bc", "31bs"};
/* 0x02251804 */
char *const gBattleBgFrontFiles32[3] = {0, "32bc", "32bs"};
/* 0x02251810 */
char *const gBattleBgFrontFiles33[3] = {0, "33bc", "33bs"};
/* 0x0225181C */
char *const gBattleBgFrontFiles34[3] = {0, "34bc", "34bs"};
/* 0x02251828 */
char *const gBattleBgFrontFiles35[3] = {0, "35bc", "35bs"};
/* 0x02251834 */
char *const gBattleBgFrontFiles36[3] = {0, "36bc", "36bs"};
/* 0x02251840 */
char *const gBattleBgFrontFiles37[3] = {0, "37bc", "37bs"};
/* 0x0225184C */
char *const gBattleBgFrontFiles38[3] = {0, "38bc", "38bs"};
/* 0x02251858 */
char *const gBattleBgFrontFiles39[3] = {0, "39bc", "39bs"};
/* 0x02251864 */
char *const gBattleBgFrontFiles40[3] = {0, "40bc", "40bs"};
/* 0x0225187C */
char *const gBattleBgFrontFiles41[3] = {0, "41bc", "41bs"};
/* 0x02251894 */
char *const gBattleBgFrontFiles42[3] = {0, "42bc", "42bs"};
/* 0x022518B8 */
char *const gBattleBgFrontFiles43[3] = {0, "43bc", "43bs"};
/* 0x022518D0 */
char *const gBattleBgFrontFiles44[3] = {0, "44bc", "44bs"};
/* 0x022518E8 */
char *const gBattleBgFrontFiles45[3] = {0, "45bc", "45bs"};
/* 0x02251900 */
char *const gBattleBgFrontFiles46[3] = {0, "46bc", "46bs"};
/* 0x02251924 */
char *const gBattleBgFrontFiles47[3] = {0, "47bc", "47bs"};
/* 0x0225193C */
char *const gBattleBgFrontFiles48[3] = {0, "48bc", "48bs"};
/* 0x02251954 */
char *const gBattleBgFrontFiles49[3] = {0, "49bc", "49bs"};
/* 0x0225196C */
char *const gBattleBgFrontFiles50[3] = {0, "50bc", "50bs"};
/* 0x02251990 */
char *const gBattleBgFrontFiles51[3] = {0, "51bc", "51bs"};
/* 0x022519A8 */
char *const gBattleBgFrontFiles52[3] = {0, "52bc", "52bs"};
/* 0x022519CC */
char *const gBattleBgFrontFiles53[3] = {0, "53bc", "53bs"};
/* 0x022519E4 */
char *const gBattleBgFrontFiles54[3] = {0, "54bc", "54bs"};
/* 0x02251A08 */
char *const gBattleBgFrontFiles55[3] = {0, "55bc", "55bs"};
/* 0x02251A20 */
char *const gBattleBgFrontFiles56[3] = {0, "56bc", "56bs"};
/* 0x02251A44 */
char *const gBattleBgFrontFiles57[3] = {0, "57bc", "57bs"};
/* 0x02251A5C */
char *const gBattleBgFrontFiles58[3] = {0, "58bc", "58bs"};
/* 0x02251A80 */
char *const gBattleBgFrontFiles59[3] = {0, "59bc", "59bs"};
/* 0x02251A98 */
char *const gBattleBgFrontFiles60[3] = {0, "60bc", "60bs"};
/* 0x02251ABC */
char *const gBattleBgFrontFiles61[3] = {0, "61bc", "61bs"};
/* 0x02251AD4 */
char *const gBattleBgFrontFiles62[3] = {0, "62bc", "62bs"};
/* 0x02251AF8 */
char *const gBattleBgFrontFiles63[3] = {0, "63bc", "63bs"};
/* 0x02251B10 */
char *const gBattleBgFrontFiles64[3] = {0, "64bc", "64bs"};
/* 0x02251B34 */
char *const gBattleBgFrontFiles65[3] = {0, "65bc", "65bs"};
/* 0x02251B4C */
char *const gBattleBgFrontFiles66[3] = {0, "66bc", "66bs"};
/* 0x02251B70 */
char *const gBattleBgFrontFiles67[3] = {0, "67bc", "67bs"};
/* 0x02251B88 */
char *const gBattleBgFrontFiles68[3] = {0, "68bc", "68bs"};
/* 0x02251BAC */
char *const gBattleBgFrontFiles69[3] = {0, "69bc", "69bs"};
/* 0x02251BC4 */
char *const gBattleBgFrontFiles70[3] = {0, "70bc", "70bs"};
/* 0x02251BE8 */
char *const gBattleBgFrontFiles71[3] = {0, "71bc", "71bs"};
/* 0x02251C00 */
char *const gBattleBgFrontFiles72[3] = {0, "72bc", "72bs"};
/* 0x02251C24 */
char *const gBattleBgFrontFiles73[3] = {0, "73bc", "73bs"};
/* 0x02251C3C */
char *const gBattleBgFrontFiles74[3] = {0, "74bc", "74bs"};
/* 0x02251C60 */
char *const gBattleBgFrontFiles75[3] = {0, "75bc", "75bs"};
/* 0x02256860 */
char *const *gBattleBgFrontFiles[76] = {
    gBattleBgFrontFiles0, gBattleBgFrontFiles1, gBattleBgFrontFiles2, gBattleBgFrontFiles3, gBattleBgFrontFiles4,
    gBattleBgFrontFiles5, gBattleBgFrontFiles6, gBattleBgFrontFiles7, gBattleBgFrontFiles8, gBattleBgFrontFiles9,
    gBattleBgFrontFiles10, gBattleBgFrontFiles11, gBattleBgFrontFiles12, gBattleBgFrontFiles13, gBattleBgFrontFiles14,
    gBattleBgFrontFiles15, gBattleBgFrontFiles16, gBattleBgFrontFiles17, gBattleBgFrontFiles18, gBattleBgFrontFiles19,
    gBattleBgFrontFiles20, gBattleBgFrontFiles21, gBattleBgFrontFiles22, gBattleBgFrontFiles23, gBattleBgFrontFiles24,
    gBattleBgFrontFiles25, gBattleBgFrontFiles26, gBattleBgFrontFiles27, gBattleBgFrontFiles28, gBattleBgFrontFiles29,
    gBattleBgFrontFiles30, gBattleBgFrontFiles31, gBattleBgFrontFiles32, gBattleBgFrontFiles33, gBattleBgFrontFiles34,
    gBattleBgFrontFiles35, gBattleBgFrontFiles36, gBattleBgFrontFiles37, gBattleBgFrontFiles38, gBattleBgFrontFiles39,
    gBattleBgFrontFiles40, gBattleBgFrontFiles41, gBattleBgFrontFiles42, gBattleBgFrontFiles43, gBattleBgFrontFiles44,
    gBattleBgFrontFiles45, gBattleBgFrontFiles46, gBattleBgFrontFiles47, gBattleBgFrontFiles48, gBattleBgFrontFiles49,
    gBattleBgFrontFiles50, gBattleBgFrontFiles51, gBattleBgFrontFiles52, gBattleBgFrontFiles53, gBattleBgFrontFiles54,
    gBattleBgFrontFiles55, gBattleBgFrontFiles56, gBattleBgFrontFiles57, gBattleBgFrontFiles58, gBattleBgFrontFiles59,
    gBattleBgFrontFiles60, gBattleBgFrontFiles61, gBattleBgFrontFiles62, gBattleBgFrontFiles63, gBattleBgFrontFiles64,
    gBattleBgFrontFiles65, gBattleBgFrontFiles66, gBattleBgFrontFiles67, gBattleBgFrontFiles68, gBattleBgFrontFiles69,
    gBattleBgFrontFiles70, gBattleBgFrontFiles71, gBattleBgFrontFiles72, gBattleBgFrontFiles73, gBattleBgFrontFiles74,
    gBattleBgFrontFiles75,
};

/* animations of the back picture */
/* 0x02253574 */
const BattleBgAnimFiles gBattleBgBackAnims0[8] = {{"0a0n", "0a0c"}};
/* 0x022535F4 */
const BattleBgAnimFiles gBattleBgBackAnims1[8] = {{"1a0n", "1a0c"}};
/* 0x022536F4 */
const BattleBgAnimFiles gBattleBgBackAnims2[8] = {{"2a0n", "2a0c"}};
/* 0x02253774 */
const BattleBgAnimFiles gBattleBgBackAnims3[8] = {{"3a0n", "3a0c"}};
/* 0x022537F4 */
const BattleBgAnimFiles gBattleBgBackAnims4[8] = {{"4a0n", "4a0c"}};
/* 0x022538F4 */
const BattleBgAnimFiles gBattleBgBackAnims5[8] = {{"5a0n", "5a0c"}};
/* 0x022539B4 */
const BattleBgAnimFiles gBattleBgBackAnims6[8] = {{"6a0n", "6a0c"}};
/* 0x02253A74 */
const BattleBgAnimFiles gBattleBgBackAnims7[8] = {{"7a0n", "7a0c"}};
/* 0x02253AF4 */
const BattleBgAnimFiles gBattleBgBackAnims8[8] = {{"8a0n", "8a0c"}};
/* 0x02253B74 */
const BattleBgAnimFiles gBattleBgBackAnims9[8] = {{"9a0n", "9a0c"}};
/* 0x02253CB4 */
const BattleBgAnimFiles gBattleBgBackAnims10[8] = {{"10a0n", "10a0c"}};
/* 0x02253D34 */
const BattleBgAnimFiles gBattleBgBackAnims11[8] = {{"11a0n", "11a0c"}};
/* 0x02253E34 */
const BattleBgAnimFiles gBattleBgBackAnims12[8] = {{"12a0n", "12a0c"}, {"12a1n", "12a1c"}};
/* 0x02253F34 */
const BattleBgAnimFiles gBattleBgBackAnims13[8] = {{"13a0n", "13a0c"}, {"13a1n", "13a1c"}};
/* 0x02254074 */
const BattleBgAnimFiles gBattleBgBackAnims14[8] = {{"14a0n", "14a0c"}, {"14a1n", "14a1c"}};
/* 0x022540F4 */
const BattleBgAnimFiles gBattleBgBackAnims15[8] = {{"15a0n", "15a0c"}};
/* 0x022541F4 */
const BattleBgAnimFiles gBattleBgBackAnims16[8] = {{"16a0n", "16a0c"}};
/* 0x02254274 */
const BattleBgAnimFiles gBattleBgBackAnims17[8] = {{"17a0n", "17a0c"}};
/* 0x022542F4 */
const BattleBgAnimFiles gBattleBgBackAnims18[8] = {{"18a0n", "18a0c"}};
/* 0x02251E34 */
const BattleBgAnimFiles gBattleBgBackAnims19[8] = {{"19a0n", "19a0c"}};
/* 0x02251EF4 */
const BattleBgAnimFiles gBattleBgBackAnims20[8] = {{"20a0n", "20a0c"}};
/* 0x02251FB4 */
const BattleBgAnimFiles gBattleBgBackAnims21[8] = {{"21a0n", "21a0c"}};
/* 0x02252034 */
const BattleBgAnimFiles gBattleBgBackAnims22[8] = {{"22a0n", "22a0c"}};
/* 0x022520B4 */
const BattleBgAnimFiles gBattleBgBackAnims23[8] = {{"23a0n", "23a0c"}};
/* 0x022521F4 */
const BattleBgAnimFiles gBattleBgBackAnims24[8] = {{"24a0n", "24a0c"}};
/* 0x02252274 */
const BattleBgAnimFiles gBattleBgBackAnims25[8] = {{"25a0n", "25a0c"}};
/* 0x022522F4 */
const BattleBgAnimFiles gBattleBgBackAnims26[8] = {{"26a0n", "26a0c"}};
/* 0x022523B4 */
const BattleBgAnimFiles gBattleBgBackAnims27[8] = {{"27a0n", "27a0c"}};
/* 0x02252474 */
const BattleBgAnimFiles gBattleBgBackAnims28[8] = {{"28a0n", "28a0c"}};
/* 0x022525B4 */
const BattleBgAnimFiles gBattleBgBackAnims29[8] = {{"29a0n", "29a0c"}};
/* 0x02252634 */
const BattleBgAnimFiles gBattleBgBackAnims30[8] = {{"30a0n", "30a0c"}};
/* 0x022526B4 */
const BattleBgAnimFiles gBattleBgBackAnims31[8] = {{"31a0n", "31a0c"}};
/* 0x022527B4 */
const BattleBgAnimFiles gBattleBgBackAnims32[8] = {{"32a0n", "32a0c"}};
/* 0x02252834 */
const BattleBgAnimFiles gBattleBgBackAnims33[8] = {{"33a0n", "33a0c"}};
/* 0x022528B4 */
const BattleBgAnimFiles gBattleBgBackAnims34[8] = {{"34a0n", "34a0c"}};
/* 0x022529B4 */
const BattleBgAnimFiles gBattleBgBackAnims35[8] = {{"35a0n", "35a0c"}};
/* 0x02252A74 */
const BattleBgAnimFiles gBattleBgBackAnims36[8] = {{"36a0n", "36a0c"}};
/* 0x02252B34 */
const BattleBgAnimFiles gBattleBgBackAnims37[8] = {{"37a0n", "37a0c"}};
/* 0x02252BB4 */
const BattleBgAnimFiles gBattleBgBackAnims38[8] = {{"38a0n", "38a0c"}};
/* 0x02252C34 */
const BattleBgAnimFiles gBattleBgBackAnims39[8] = {{"39a0n", "39a0c"}};
/* 0x02252DB4 */
const BattleBgAnimFiles gBattleBgBackAnims40[8] = {{"40a0n", "40a0c"}};
/* 0x02252E34 */
const BattleBgAnimFiles gBattleBgBackAnims41[8] = {{"41a0n", "41a0c"}};
/* 0x02252EB4 */
const BattleBgAnimFiles gBattleBgBackAnims42[8] = {{"42a0n", "42a0c"}};
/* 0x02252F74 */
const BattleBgAnimFiles gBattleBgBackAnims43[8] = {{"43a0n", "43a0c"}};
/* 0x02253034 */
const BattleBgAnimFiles gBattleBgBackAnims44[8] = {{"44a0n", "44a0c"}};
/* 0x022531B4 */
const BattleBgAnimFiles gBattleBgBackAnims45[8] = {{"45a0n", "45a0c"}, {"45a1n", "45a1c"}, {"45a2n", "45a2c"}};
/* 0x022531F4 */
const BattleBgAnimFiles gBattleBgBackAnims46[8] = {{"46a0n", "46a0c"}};
/* 0x022532F4 */
const BattleBgAnimFiles gBattleBgBackAnims47[8] = {{"47a0n", "47a0c"}};
/* 0x02253374 */
const BattleBgAnimFiles gBattleBgBackAnims48[8] = {{"48a0n", "48a0c"}};
/* 0x022534F4 */
const BattleBgAnimFiles gBattleBgBackAnims49[8] = {{"49a0n", "49a0c"}};
/* 0x02253634 */
const BattleBgAnimFiles gBattleBgBackAnims50[8] = {{"50a0n", "50a0c"}};
/* 0x022537B4 */
const BattleBgAnimFiles gBattleBgBackAnims51[8] = {{"51a0n", "51a0c"}};
/* 0x02253934 */
const BattleBgAnimFiles gBattleBgBackAnims52[8] = {{"52a0n", "52a0c"}};
/* 0x02253AB4 */
const BattleBgAnimFiles gBattleBgBackAnims53[8] = {{"53a0n", "53a0c"}};
/* 0x02253BB4 */
const BattleBgAnimFiles gBattleBgBackAnims54[8] = {{"54a0n", "54a0c"}};
/* 0x02253D74 */
const BattleBgAnimFiles gBattleBgBackAnims55[8] = {{"55a0n", "55a0c"}};
/* 0x02253E74 */
const BattleBgAnimFiles gBattleBgBackAnims56[8] = {{"56a0n", "56a0c"}};
/* 0x02254034 */
const BattleBgAnimFiles gBattleBgBackAnims57[8] = {{"57a0n", "57a0c"}};
/* 0x02254134 */
const BattleBgAnimFiles gBattleBgBackAnims58[8] = {{"58a0n", "58a0c"}};
/* 0x022542B4 */
const BattleBgAnimFiles gBattleBgBackAnims59[8] = {{"59a0n", "59a0c"}};
/* 0x02251E74 */
const BattleBgAnimFiles gBattleBgBackAnims60[8] = {{"60a0n", "60a0c"}};
/* 0x02251FF4 */
const BattleBgAnimFiles gBattleBgBackAnims61[8] = {{"61a0n", "61a0c"}};
/* 0x022520F4 */
const BattleBgAnimFiles gBattleBgBackAnims62[8] = {{"62a0n", "62a0c"}};
/* 0x022522B4 */
const BattleBgAnimFiles gBattleBgBackAnims63[8] = {{"63a0n", "63a0c"}};
/* 0x022523F4 */
const BattleBgAnimFiles gBattleBgBackAnims64[8] = {{"64a0n", "64a0c"}};
/* 0x022525F4 */
const BattleBgAnimFiles gBattleBgBackAnims65[8] = {{"65a0n", "65a0c"}};
/* 0x022526F4 */
const BattleBgAnimFiles gBattleBgBackAnims66[8] = {{"66a0n", "66a0c"}};
/* 0x02252874 */
const BattleBgAnimFiles gBattleBgBackAnims67[8] = {{"67a0n", "67a0c"}};
/* 0x022529F4 */
const BattleBgAnimFiles gBattleBgBackAnims68[8] = {{"68a0n", "68a0c"}};
/* 0x02252B74 */
const BattleBgAnimFiles gBattleBgBackAnims69[8] = {{"69a0n", "69a0c"}};
/* 0x02252C74 */
const BattleBgAnimFiles gBattleBgBackAnims70[8] = {{"70a0n", "70a0c"}};
/* 0x02252E74 */
const BattleBgAnimFiles gBattleBgBackAnims71[8] = {{"71a0n", "71a0c"}};
/* 0x02252FB4 */
const BattleBgAnimFiles gBattleBgBackAnims72[8] = {{"72a0n", "72a0c"}};
/* 0x02253134 */
const BattleBgAnimFiles gBattleBgBackAnims73[8] = {{"73a0n", "73a0c"}};
/* 0x02253234 */
const BattleBgAnimFiles gBattleBgBackAnims74[8] = {{"74a0n", "74a0c"}};
/* 0x022533B4 */
const BattleBgAnimFiles gBattleBgBackAnims75[8] = {{"75a0n", "75a0c"}};
/* 0x02256730 */
const BattleBgAnimFiles *gBattleBgBackAnims[76] = {
    gBattleBgBackAnims0, gBattleBgBackAnims1, gBattleBgBackAnims2, gBattleBgBackAnims3, gBattleBgBackAnims4, gBattleBgBackAnims5,
    gBattleBgBackAnims6, gBattleBgBackAnims7, gBattleBgBackAnims8, gBattleBgBackAnims9, gBattleBgBackAnims10, gBattleBgBackAnims11,
    gBattleBgBackAnims12, gBattleBgBackAnims13, gBattleBgBackAnims14, gBattleBgBackAnims15, gBattleBgBackAnims16, gBattleBgBackAnims17,
    gBattleBgBackAnims18, gBattleBgBackAnims19, gBattleBgBackAnims20, gBattleBgBackAnims21, gBattleBgBackAnims22, gBattleBgBackAnims23,
    gBattleBgBackAnims24, gBattleBgBackAnims25, gBattleBgBackAnims26, gBattleBgBackAnims27, gBattleBgBackAnims28, gBattleBgBackAnims29,
    gBattleBgBackAnims30, gBattleBgBackAnims31, gBattleBgBackAnims32, gBattleBgBackAnims33, gBattleBgBackAnims34, gBattleBgBackAnims35,
    gBattleBgBackAnims36, gBattleBgBackAnims37, gBattleBgBackAnims38, gBattleBgBackAnims39, gBattleBgBackAnims40, gBattleBgBackAnims41,
    gBattleBgBackAnims42, gBattleBgBackAnims43, gBattleBgBackAnims44, gBattleBgBackAnims45, gBattleBgBackAnims46, gBattleBgBackAnims47,
    gBattleBgBackAnims48, gBattleBgBackAnims49, gBattleBgBackAnims50, gBattleBgBackAnims51, gBattleBgBackAnims52, gBattleBgBackAnims53,
    gBattleBgBackAnims54, gBattleBgBackAnims55, gBattleBgBackAnims56, gBattleBgBackAnims57, gBattleBgBackAnims58, gBattleBgBackAnims59,
    gBattleBgBackAnims60, gBattleBgBackAnims61, gBattleBgBackAnims62, gBattleBgBackAnims63, gBattleBgBackAnims64, gBattleBgBackAnims65,
    gBattleBgBackAnims66, gBattleBgBackAnims67, gBattleBgBackAnims68, gBattleBgBackAnims69, gBattleBgBackAnims70, gBattleBgBackAnims71,
    gBattleBgBackAnims72, gBattleBgBackAnims73, gBattleBgBackAnims74, gBattleBgBackAnims75,
};

/* animations of the front picture */
/* 0x02253534 */
const BattleBgAnimFiles gBattleBgFrontAnims0[8] = {{0, 0}};
/* 0x02253674 */
const BattleBgAnimFiles gBattleBgFrontAnims1[8] = {{0, 0}};
/* 0x02253734 */
const BattleBgAnimFiles gBattleBgFrontAnims2[8] = {{0, 0}};
/* 0x02253834 */
const BattleBgAnimFiles gBattleBgFrontAnims3[8] = {{0, 0}};
/* 0x02253974 */
const BattleBgAnimFiles gBattleBgFrontAnims4[8] = {{0, 0}};
/* 0x022539F4 */
const BattleBgAnimFiles gBattleBgFrontAnims5[8] = {{0, 0}};
/* 0x02253B34 */
const BattleBgAnimFiles gBattleBgFrontAnims6[8] = {{0, 0}};
/* 0x02253BF4 */
const BattleBgAnimFiles gBattleBgFrontAnims7[8] = {{0, 0}};
/* 0x02253CF4 */
const BattleBgAnimFiles gBattleBgFrontAnims8[8] = {{0, 0}};
/* 0x02253DB4 */
const BattleBgAnimFiles gBattleBgFrontAnims9[8] = {{0, 0}};
/* 0x02253EB4 */
const BattleBgAnimFiles gBattleBgFrontAnims10[8] = {{0, 0}};
/* 0x02253EF4 */
const BattleBgAnimFiles gBattleBgFrontAnims11[8] = {{0, 0}};
/* 0x022540B4 */
const BattleBgAnimFiles gBattleBgFrontAnims12[8] = {{0, 0}};
/* 0x02254174 */
const BattleBgAnimFiles gBattleBgFrontAnims13[8] = {{0, 0}};
/* 0x02254234 */
const BattleBgAnimFiles gBattleBgFrontAnims14[8] = {{0, 0}};
/* 0x02254334 */
const BattleBgAnimFiles gBattleBgFrontAnims15[8] = {{0, 0}};
/* 0x02251EB4 */
const BattleBgAnimFiles gBattleBgFrontAnims16[8] = {{0, 0}};
/* 0x02251F34 */
const BattleBgAnimFiles gBattleBgFrontAnims17[8] = {{0, 0}};
/* 0x02252074 */
const BattleBgAnimFiles gBattleBgFrontAnims18[8] = {{0, 0}};
/* 0x02252134 */
const BattleBgAnimFiles gBattleBgFrontAnims19[8] = {{0, 0}};
/* 0x02252234 */
const BattleBgAnimFiles gBattleBgFrontAnims20[8] = {{0, 0}};
/* 0x02252334 */
const BattleBgAnimFiles gBattleBgFrontAnims21[8] = {{0, 0}};
/* 0x02252434 */
const BattleBgAnimFiles gBattleBgFrontAnims22[8] = {{0, 0}};
/* 0x022524B4 */
const BattleBgAnimFiles gBattleBgFrontAnims23[8] = {{0, 0}};
/* 0x02252674 */
const BattleBgAnimFiles gBattleBgFrontAnims24[8] = {{0, 0}};
/* 0x02252734 */
const BattleBgAnimFiles gBattleBgFrontAnims25[8] = {{0, 0}};
/* 0x022527F4 */
const BattleBgAnimFiles gBattleBgFrontAnims26[8] = {{0, 0}};
/* 0x022528F4 */
const BattleBgAnimFiles gBattleBgFrontAnims27[8] = {{0, 0}};
/* 0x02252A34 */
const BattleBgAnimFiles gBattleBgFrontAnims28[8] = {{0, 0}};
/* 0x02252AB4 */
const BattleBgAnimFiles gBattleBgFrontAnims29[8] = {{0, 0}};
/* 0x02252BF4 */
const BattleBgAnimFiles gBattleBgFrontAnims30[8] = {{0, 0}};
/* 0x02252CB4 */
const BattleBgAnimFiles gBattleBgFrontAnims31[8] = {{0, 0}};
/* 0x02252DF4 */
const BattleBgAnimFiles gBattleBgFrontAnims32[8] = {{0, 0}};
/* 0x02252EF4 */
const BattleBgAnimFiles gBattleBgFrontAnims33[8] = {{0, 0}};
/* 0x02252FF4 */
const BattleBgAnimFiles gBattleBgFrontAnims34[8] = {{0, 0}};
/* 0x02253074 */
const BattleBgAnimFiles gBattleBgFrontAnims35[8] = {{0, 0}};
/* 0x02253174 */
const BattleBgAnimFiles gBattleBgFrontAnims36[8] = {{0, 0}};
/* 0x02253274 */
const BattleBgAnimFiles gBattleBgFrontAnims37[8] = {{0, 0}};
/* 0x02253334 */
const BattleBgAnimFiles gBattleBgFrontAnims38[8] = {{0, 0}};
/* 0x022533F4 */
const BattleBgAnimFiles gBattleBgFrontAnims39[8] = {{0, 0}};
/* 0x022535B4 */
const BattleBgAnimFiles gBattleBgFrontAnims40[8] = {{0, 0}};
/* 0x02253874 */
const BattleBgAnimFiles gBattleBgFrontAnims41[8] = {{0, 0}};
/* 0x02253A34 */
const BattleBgAnimFiles gBattleBgFrontAnims42[8] = {{0, 0}};
/* 0x02253C34 */
const BattleBgAnimFiles gBattleBgFrontAnims43[8] = {{0, 0}};
/* 0x02253DF4 */
const BattleBgAnimFiles gBattleBgFrontAnims44[8] = {{0, 0}};
/* 0x02253F74 */
const BattleBgAnimFiles gBattleBgFrontAnims45[8] = {{0, 0}};
/* 0x022541B4 */
const BattleBgAnimFiles gBattleBgFrontAnims46[8] = {{0, 0}};
/* 0x02254374 */
const BattleBgAnimFiles gBattleBgFrontAnims47[8] = {{0, 0}};
/* 0x02251F74 */
const BattleBgAnimFiles gBattleBgFrontAnims48[8] = {{0, 0}};
/* 0x02252174 */
const BattleBgAnimFiles gBattleBgFrontAnims49[8] = {{0, 0}};
/* 0x02252374 */
const BattleBgAnimFiles gBattleBgFrontAnims50[8] = {{0, 0}};
/* 0x022524F4 */
const BattleBgAnimFiles gBattleBgFrontAnims51[8] = {{0, 0}};
/* 0x02252774 */
const BattleBgAnimFiles gBattleBgFrontAnims52[8] = {{0, 0}};
/* 0x02252934 */
const BattleBgAnimFiles gBattleBgFrontAnims53[8] = {{0, 0}};
/* 0x02252AF4 */
const BattleBgAnimFiles gBattleBgFrontAnims54[8] = {{0, 0}};
/* 0x02252CF4 */
const BattleBgAnimFiles gBattleBgFrontAnims55[8] = {{0, 0}};
/* 0x02252F34 */
const BattleBgAnimFiles gBattleBgFrontAnims56[8] = {{0, 0}};
/* 0x022530B4 */
const BattleBgAnimFiles gBattleBgFrontAnims57[8] = {{0, 0}};
/* 0x022532B4 */
const BattleBgAnimFiles gBattleBgFrontAnims58[8] = {{0, 0}};
/* 0x02253434 */
const BattleBgAnimFiles gBattleBgFrontAnims59[8] = {{0, 0}};
/* 0x022536B4 */
const BattleBgAnimFiles gBattleBgFrontAnims60[8] = {{0, 0}};
/* 0x02253C74 */
const BattleBgAnimFiles gBattleBgFrontAnims61[8] = {{0, 0}};
/* 0x02253FB4 */
const BattleBgAnimFiles gBattleBgFrontAnims62[8] = {{0, 0}};
/* 0x022543B4 */
const BattleBgAnimFiles gBattleBgFrontAnims63[8] = {{0, 0}};
/* 0x022521B4 */
const BattleBgAnimFiles gBattleBgFrontAnims64[8] = {{0, 0}};
/* 0x02252534 */
const BattleBgAnimFiles gBattleBgFrontAnims65[8] = {{0, 0}};
/* 0x02252974 */
const BattleBgAnimFiles gBattleBgFrontAnims66[8] = {{0, 0}};
/* 0x02252D34 */
const BattleBgAnimFiles gBattleBgFrontAnims67[8] = {{0, 0}};
/* 0x022530F4 */
const BattleBgAnimFiles gBattleBgFrontAnims68[8] = {{0, 0}};
/* 0x02253474 */
const BattleBgAnimFiles gBattleBgFrontAnims69[8] = {{0, 0}};
/* 0x022538B4 */
const BattleBgAnimFiles gBattleBgFrontAnims70[8] = {{0, 0}};
/* 0x02253FF4 */
const BattleBgAnimFiles gBattleBgFrontAnims71[8] = {{0, 0}};
/* 0x02252574 */
const BattleBgAnimFiles gBattleBgFrontAnims72[8] = {{0, 0}};
/* 0x02252D74 */
const BattleBgAnimFiles gBattleBgFrontAnims73[8] = {{0, 0}};
/* 0x022534B4 */
const BattleBgAnimFiles gBattleBgFrontAnims74[8] = {{0, 0}};
/* 0x022543F4 */
const BattleBgAnimFiles gBattleBgFrontAnims75[8] = {{0, 0}};
/* 0x02256600 */
const BattleBgAnimFiles *gBattleBgFrontAnims[76] = {
    gBattleBgFrontAnims0, gBattleBgFrontAnims1, gBattleBgFrontAnims2, gBattleBgFrontAnims3, gBattleBgFrontAnims4,
    gBattleBgFrontAnims5, gBattleBgFrontAnims6, gBattleBgFrontAnims7, gBattleBgFrontAnims8, gBattleBgFrontAnims9,
    gBattleBgFrontAnims10, gBattleBgFrontAnims11, gBattleBgFrontAnims12, gBattleBgFrontAnims13, gBattleBgFrontAnims14,
    gBattleBgFrontAnims15, gBattleBgFrontAnims16, gBattleBgFrontAnims17, gBattleBgFrontAnims18, gBattleBgFrontAnims19,
    gBattleBgFrontAnims20, gBattleBgFrontAnims21, gBattleBgFrontAnims22, gBattleBgFrontAnims23, gBattleBgFrontAnims24,
    gBattleBgFrontAnims25, gBattleBgFrontAnims26, gBattleBgFrontAnims27, gBattleBgFrontAnims28, gBattleBgFrontAnims29,
    gBattleBgFrontAnims30, gBattleBgFrontAnims31, gBattleBgFrontAnims32, gBattleBgFrontAnims33, gBattleBgFrontAnims34,
    gBattleBgFrontAnims35, gBattleBgFrontAnims36, gBattleBgFrontAnims37, gBattleBgFrontAnims38, gBattleBgFrontAnims39,
    gBattleBgFrontAnims40, gBattleBgFrontAnims41, gBattleBgFrontAnims42, gBattleBgFrontAnims43, gBattleBgFrontAnims44,
    gBattleBgFrontAnims45, gBattleBgFrontAnims46, gBattleBgFrontAnims47, gBattleBgFrontAnims48, gBattleBgFrontAnims49,
    gBattleBgFrontAnims50, gBattleBgFrontAnims51, gBattleBgFrontAnims52, gBattleBgFrontAnims53, gBattleBgFrontAnims54,
    gBattleBgFrontAnims55, gBattleBgFrontAnims56, gBattleBgFrontAnims57, gBattleBgFrontAnims58, gBattleBgFrontAnims59,
    gBattleBgFrontAnims60, gBattleBgFrontAnims61, gBattleBgFrontAnims62, gBattleBgFrontAnims63, gBattleBgFrontAnims64,
    gBattleBgFrontAnims65, gBattleBgFrontAnims66, gBattleBgFrontAnims67, gBattleBgFrontAnims68, gBattleBgFrontAnims69,
    gBattleBgFrontAnims70, gBattleBgFrontAnims71, gBattleBgFrontAnims72, gBattleBgFrontAnims73, gBattleBgFrontAnims74,
    gBattleBgFrontAnims75,
};

/* What these two variables of 4 bytes were cannot be decided. They are NOT in the ROM (nothing reads them, the linker leaves them out),
 * and their names, their type and their purpose are unknown. What shows them: the compiler sorts the objects of a file by size,
 * and the ROM's order comes out only with exactly two more 4-byte objects behind all others (without them 20 of 850 objects are in place).
 * Both files of this kind in Digimon World DS need the same two. */
int unknownA;
int unknownB;
