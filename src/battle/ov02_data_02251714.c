/* Overlay 2, data only: the file names of the battle backgrounds, one record per battle map (0-75) in each of four tables.
 * Used by 0225079C. A name is <map><kind>.<number>; 0 = the map has no such file. Contents taken from the ROM by
 * a script. .rodata 0x02251714 (records), .data 0x022555D8 (names, tables).
 * No special flags. */
#include "types.h"

/* the two files of one animation */
typedef struct Src0225079C {
    char *a;
    char *b;
} Src0225079C;

/* back picture: tiles, colours, map */
char *const data_ov02_02251870[3] = {"0ap", "0ac", "0as"};
char *const data_ov02_02251E28[3] = {"1ap", "1ac", "1as"};
char *const data_ov02_02251888[3] = {"2ap", "2ac", "2as"};
char *const data_ov02_022518A0[3] = {"3ap", "3ac", "3as"};
char *const data_ov02_022518AC[3] = {"4ap", "4ac", "4as"};
char *const data_ov02_022518C4[3] = {"5ap", "5ac", "5as"};
char *const data_ov02_022518DC[3] = {"6ap", "6ac", "6as"};
char *const data_ov02_02251D38[3] = {"7ap", "7ac", "7as"};
char *const data_ov02_022518F4[3] = {"8ap", "8ac", "8as"};
char *const data_ov02_0225190C[3] = {"9ap", "9ac", "9as"};
char *const data_ov02_02251918[3] = {"10ap", "10ac", "10as"};
char *const data_ov02_02251930[3] = {"11ap", "11ac", "11as"};
char *const data_ov02_02251948[3] = {"12ap", "12ac", "12as"};
char *const data_ov02_02251C84[3] = {"13ap", "13ac", "13as"};
char *const data_ov02_02251960[3] = {"14ap", "14ac", "14as"};
char *const data_ov02_02251978[3] = {"15ap", "15ac", "15as"};
char *const data_ov02_02251984[3] = {"16ap", "16ac", "16as"};
char *const data_ov02_0225199C[3] = {"17ap", "17ac", "17as"};
char *const data_ov02_022519B4[3] = {"18ap", "18ac", "18as"};
char *const data_ov02_022519C0[3] = {"19ap", "19ac", "19as"};
char *const data_ov02_022519D8[3] = {"20ap", "20ac", "20as"};
char *const data_ov02_022519F0[3] = {"21ap", "21ac", "21as"};
char *const data_ov02_022519FC[3] = {"22ap", "22ac", "22as"};
char *const data_ov02_02251A14[3] = {"23ap", "23ac", "23as"};
char *const data_ov02_02251A2C[3] = {"24ap", "24ac", "24as"};
char *const data_ov02_02251A38[3] = {"25ap", "25ac", "25as"};
char *const data_ov02_02251A50[3] = {"26ap", "26ac", "26as"};
char *const data_ov02_02251A68[3] = {"27ap", "27ac", "27as"};
char *const data_ov02_02251A74[3] = {"28ap", "28ac", "28as"};
char *const data_ov02_02251A8C[3] = {"29ap", "29ac", "29as"};
char *const data_ov02_02251AA4[3] = {"30ap", "30ac", "30as"};
char *const data_ov02_02251AB0[3] = {"31ap", "31ac", "31as"};
char *const data_ov02_02251AC8[3] = {"32ap", "32ac", "32as"};
char *const data_ov02_02251AE0[3] = {"33ap", "33ac", "33as"};
char *const data_ov02_02251AEC[3] = {"34ap", "34ac", "34as"};
char *const data_ov02_02251B04[3] = {"35ap", "35ac", "35as"};
char *const data_ov02_02251B1C[3] = {"36ap", "36ac", "36as"};
char *const data_ov02_02251B28[3] = {"37ap", "37ac", "37as"};
char *const data_ov02_02251B40[3] = {"38ap", "38ac", "38as"};
char *const data_ov02_02251B58[3] = {"39ap", "39ac", "39as"};
char *const data_ov02_02251B64[3] = {"40ap", "40ac", "40as"};
char *const data_ov02_02251B7C[3] = {"41ap", "41ac", "41as"};
char *const data_ov02_02251B94[3] = {"42ap", "42ac", "42as"};
char *const data_ov02_02251BA0[3] = {"43ap", "43ac", "43as"};
char *const data_ov02_02251BB8[3] = {"44ap", "44ac", "44as"};
char *const data_ov02_02251BD0[3] = {"45ap", "45ac", "45as"};
char *const data_ov02_02251BDC[3] = {"46ap", "46ac", "46as"};
char *const data_ov02_02251BF4[3] = {"47ap", "47ac", "47as"};
char *const data_ov02_02251C0C[3] = {"48ap", "48ac", "48as"};
char *const data_ov02_02251C18[3] = {"49ap", "49ac", "49as"};
char *const data_ov02_02251C30[3] = {"50ap", "50ac", "50as"};
char *const data_ov02_02251C48[3] = {"51ap", "51ac", "51as"};
char *const data_ov02_02251C54[3] = {"52ap", "52ac", "52as"};
char *const data_ov02_02251C6C[3] = {"53ap", "53ac", "53as"};
char *const data_ov02_02251C78[3] = {"54ap", "54ac", "54as"};
char *const data_ov02_02251C90[3] = {"55ap", "55ac", "55as"};
char *const data_ov02_02251C9C[3] = {"56ap", "56ac", "56as"};
char *const data_ov02_02251CA8[3] = {"57ap", "57ac", "57as"};
char *const data_ov02_02251CB4[3] = {"58ap", "58ac", "58as"};
char *const data_ov02_02251CC0[3] = {"59ap", "59ac", "59as"};
char *const data_ov02_02251CCC[3] = {"60ap", "60ac", "60as"};
char *const data_ov02_02251CD8[3] = {"61ap", "61ac", "61as"};
char *const data_ov02_02251CE4[3] = {"62ap", "62ac", "62as"};
char *const data_ov02_02251CF0[3] = {"63ap", "63ac", "63as"};
char *const data_ov02_02251CFC[3] = {"64ap", "64ac", "64as"};
char *const data_ov02_02251D08[3] = {"65ap", "65ac", "65as"};
char *const data_ov02_02251D14[3] = {"66ap", "66ac", "66as"};
char *const data_ov02_02251D20[3] = {"67ap", "67ac", "67as"};
char *const data_ov02_02251D2C[3] = {"68ap", "68ac", "68as"};
char *const data_ov02_02251D44[3] = {"69ap", "69ac", "69as"};
char *const data_ov02_02251D50[3] = {"70ap", "70ac", "70as"};
char *const data_ov02_02251D5C[3] = {"71ap", "71ac", "71as"};
char *const data_ov02_02251D68[3] = {"72ap", "72ac", "72as"};
char *const data_ov02_02251D74[3] = {"73ap", "73ac", "73as"};
char *const data_ov02_02251D80[3] = {"74ap", "74ac", "74as"};
char *const data_ov02_02251D8C[3] = {"75ap", "75ac", "75as"};
char *const *data_ov02_02256990[76] = {
    data_ov02_02251870, data_ov02_02251E28, data_ov02_02251888, data_ov02_022518A0, data_ov02_022518AC, data_ov02_022518C4,
    data_ov02_022518DC, data_ov02_02251D38, data_ov02_022518F4, data_ov02_0225190C, data_ov02_02251918, data_ov02_02251930,
    data_ov02_02251948, data_ov02_02251C84, data_ov02_02251960, data_ov02_02251978, data_ov02_02251984, data_ov02_0225199C,
    data_ov02_022519B4, data_ov02_022519C0, data_ov02_022519D8, data_ov02_022519F0, data_ov02_022519FC, data_ov02_02251A14,
    data_ov02_02251A2C, data_ov02_02251A38, data_ov02_02251A50, data_ov02_02251A68, data_ov02_02251A74, data_ov02_02251A8C,
    data_ov02_02251AA4, data_ov02_02251AB0, data_ov02_02251AC8, data_ov02_02251AE0, data_ov02_02251AEC, data_ov02_02251B04,
    data_ov02_02251B1C, data_ov02_02251B28, data_ov02_02251B40, data_ov02_02251B58, data_ov02_02251B64, data_ov02_02251B7C,
    data_ov02_02251B94, data_ov02_02251BA0, data_ov02_02251BB8, data_ov02_02251BD0, data_ov02_02251BDC, data_ov02_02251BF4,
    data_ov02_02251C0C, data_ov02_02251C18, data_ov02_02251C30, data_ov02_02251C48, data_ov02_02251C54, data_ov02_02251C6C,
    data_ov02_02251C78, data_ov02_02251C90, data_ov02_02251C9C, data_ov02_02251CA8, data_ov02_02251CB4, data_ov02_02251CC0,
    data_ov02_02251CCC, data_ov02_02251CD8, data_ov02_02251CE4, data_ov02_02251CF0, data_ov02_02251CFC, data_ov02_02251D08,
    data_ov02_02251D14, data_ov02_02251D20, data_ov02_02251D2C, data_ov02_02251D44, data_ov02_02251D50, data_ov02_02251D5C,
    data_ov02_02251D68, data_ov02_02251D74, data_ov02_02251D80, data_ov02_02251D8C,
};

/* second picture: tiles, colours, map */
char *const data_ov02_02251D98[3] = {0, "0bc", "0bs"};
char *const data_ov02_02251DA4[3] = {0, "1bc", "1bs"};
char *const data_ov02_02251DB0[3] = {0, "2bc", "2bs"};
char *const data_ov02_02251DBC[3] = {0, "3bc", "3bs"};
char *const data_ov02_02251DC8[3] = {0, "4bc", "4bs"};
char *const data_ov02_02251DD4[3] = {0, "5bc", "5bs"};
char *const data_ov02_02251DE0[3] = {0, "6bc", "6bs"};
char *const data_ov02_02251DEC[3] = {0, "7bc", "7bs"};
char *const data_ov02_02251DF8[3] = {0, "8bc", "8bs"};
char *const data_ov02_02251E04[3] = {0, "9bc", "9bs"};
char *const data_ov02_02251E10[3] = {0, "10bc", "10bs"};
char *const data_ov02_02251E1C[3] = {0, "11bc", "11bs"};
char *const data_ov02_02251714[3] = {0, "12bc", "12bs"};
char *const data_ov02_02251720[3] = {0, "13bc", "13bs"};
char *const data_ov02_0225172C[3] = {0, "14bc", "14bs"};
char *const data_ov02_02251738[3] = {0, "15bc", "15bs"};
char *const data_ov02_02251744[3] = {0, "16bc", "16bs"};
char *const data_ov02_02251750[3] = {0, "17bc", "17bs"};
char *const data_ov02_0225175C[3] = {0, "18bc", "18bs"};
char *const data_ov02_02251768[3] = {0, "19bc", "19bs"};
char *const data_ov02_02251774[3] = {0, "20bc", "20bs"};
char *const data_ov02_02251780[3] = {0, "21bc", "21bs"};
char *const data_ov02_0225178C[3] = {0, "22bc", "22bs"};
char *const data_ov02_02251798[3] = {0, "23bc", "23bs"};
char *const data_ov02_022517A4[3] = {0, "24bc", "24bs"};
char *const data_ov02_022517B0[3] = {0, "25bc", "25bs"};
char *const data_ov02_022517BC[3] = {0, "26bc", "26bs"};
char *const data_ov02_022517C8[3] = {0, "27bc", "27bs"};
char *const data_ov02_022517D4[3] = {0, "28bc", "28bs"};
char *const data_ov02_022517E0[3] = {0, "29bc", "29bs"};
char *const data_ov02_022517EC[3] = {0, "30bc", "30bs"};
char *const data_ov02_022517F8[3] = {0, "31bc", "31bs"};
char *const data_ov02_02251804[3] = {0, "32bc", "32bs"};
char *const data_ov02_02251810[3] = {0, "33bc", "33bs"};
char *const data_ov02_0225181C[3] = {0, "34bc", "34bs"};
char *const data_ov02_02251828[3] = {0, "35bc", "35bs"};
char *const data_ov02_02251834[3] = {0, "36bc", "36bs"};
char *const data_ov02_02251840[3] = {0, "37bc", "37bs"};
char *const data_ov02_0225184C[3] = {0, "38bc", "38bs"};
char *const data_ov02_02251858[3] = {0, "39bc", "39bs"};
char *const data_ov02_02251864[3] = {0, "40bc", "40bs"};
char *const data_ov02_0225187C[3] = {0, "41bc", "41bs"};
char *const data_ov02_02251894[3] = {0, "42bc", "42bs"};
char *const data_ov02_022518B8[3] = {0, "43bc", "43bs"};
char *const data_ov02_022518D0[3] = {0, "44bc", "44bs"};
char *const data_ov02_022518E8[3] = {0, "45bc", "45bs"};
char *const data_ov02_02251900[3] = {0, "46bc", "46bs"};
char *const data_ov02_02251924[3] = {0, "47bc", "47bs"};
char *const data_ov02_0225193C[3] = {0, "48bc", "48bs"};
char *const data_ov02_02251954[3] = {0, "49bc", "49bs"};
char *const data_ov02_0225196C[3] = {0, "50bc", "50bs"};
char *const data_ov02_02251990[3] = {0, "51bc", "51bs"};
char *const data_ov02_022519A8[3] = {0, "52bc", "52bs"};
char *const data_ov02_022519CC[3] = {0, "53bc", "53bs"};
char *const data_ov02_022519E4[3] = {0, "54bc", "54bs"};
char *const data_ov02_02251A08[3] = {0, "55bc", "55bs"};
char *const data_ov02_02251A20[3] = {0, "56bc", "56bs"};
char *const data_ov02_02251A44[3] = {0, "57bc", "57bs"};
char *const data_ov02_02251A5C[3] = {0, "58bc", "58bs"};
char *const data_ov02_02251A80[3] = {0, "59bc", "59bs"};
char *const data_ov02_02251A98[3] = {0, "60bc", "60bs"};
char *const data_ov02_02251ABC[3] = {0, "61bc", "61bs"};
char *const data_ov02_02251AD4[3] = {0, "62bc", "62bs"};
char *const data_ov02_02251AF8[3] = {0, "63bc", "63bs"};
char *const data_ov02_02251B10[3] = {0, "64bc", "64bs"};
char *const data_ov02_02251B34[3] = {0, "65bc", "65bs"};
char *const data_ov02_02251B4C[3] = {0, "66bc", "66bs"};
char *const data_ov02_02251B70[3] = {0, "67bc", "67bs"};
char *const data_ov02_02251B88[3] = {0, "68bc", "68bs"};
char *const data_ov02_02251BAC[3] = {0, "69bc", "69bs"};
char *const data_ov02_02251BC4[3] = {0, "70bc", "70bs"};
char *const data_ov02_02251BE8[3] = {0, "71bc", "71bs"};
char *const data_ov02_02251C00[3] = {0, "72bc", "72bs"};
char *const data_ov02_02251C24[3] = {0, "73bc", "73bs"};
char *const data_ov02_02251C3C[3] = {0, "74bc", "74bs"};
char *const data_ov02_02251C60[3] = {0, "75bc", "75bs"};
char *const *data_ov02_02256860[76] = {
    data_ov02_02251D98, data_ov02_02251DA4, data_ov02_02251DB0, data_ov02_02251DBC, data_ov02_02251DC8, data_ov02_02251DD4,
    data_ov02_02251DE0, data_ov02_02251DEC, data_ov02_02251DF8, data_ov02_02251E04, data_ov02_02251E10, data_ov02_02251E1C,
    data_ov02_02251714, data_ov02_02251720, data_ov02_0225172C, data_ov02_02251738, data_ov02_02251744, data_ov02_02251750,
    data_ov02_0225175C, data_ov02_02251768, data_ov02_02251774, data_ov02_02251780, data_ov02_0225178C, data_ov02_02251798,
    data_ov02_022517A4, data_ov02_022517B0, data_ov02_022517BC, data_ov02_022517C8, data_ov02_022517D4, data_ov02_022517E0,
    data_ov02_022517EC, data_ov02_022517F8, data_ov02_02251804, data_ov02_02251810, data_ov02_0225181C, data_ov02_02251828,
    data_ov02_02251834, data_ov02_02251840, data_ov02_0225184C, data_ov02_02251858, data_ov02_02251864, data_ov02_0225187C,
    data_ov02_02251894, data_ov02_022518B8, data_ov02_022518D0, data_ov02_022518E8, data_ov02_02251900, data_ov02_02251924,
    data_ov02_0225193C, data_ov02_02251954, data_ov02_0225196C, data_ov02_02251990, data_ov02_022519A8, data_ov02_022519CC,
    data_ov02_022519E4, data_ov02_02251A08, data_ov02_02251A20, data_ov02_02251A44, data_ov02_02251A5C, data_ov02_02251A80,
    data_ov02_02251A98, data_ov02_02251ABC, data_ov02_02251AD4, data_ov02_02251AF8, data_ov02_02251B10, data_ov02_02251B34,
    data_ov02_02251B4C, data_ov02_02251B70, data_ov02_02251B88, data_ov02_02251BAC, data_ov02_02251BC4, data_ov02_02251BE8,
    data_ov02_02251C00, data_ov02_02251C24, data_ov02_02251C3C, data_ov02_02251C60,
};

/* animations of the back picture */
const Src0225079C data_ov02_02253574[8] = {{"0a0n", "0a0c"}};
const Src0225079C data_ov02_022535F4[8] = {{"1a0n", "1a0c"}};
const Src0225079C data_ov02_022536F4[8] = {{"2a0n", "2a0c"}};
const Src0225079C data_ov02_02253774[8] = {{"3a0n", "3a0c"}};
const Src0225079C data_ov02_022537F4[8] = {{"4a0n", "4a0c"}};
const Src0225079C data_ov02_022538F4[8] = {{"5a0n", "5a0c"}};
const Src0225079C data_ov02_022539B4[8] = {{"6a0n", "6a0c"}};
const Src0225079C data_ov02_02253A74[8] = {{"7a0n", "7a0c"}};
const Src0225079C data_ov02_02253AF4[8] = {{"8a0n", "8a0c"}};
const Src0225079C data_ov02_02253B74[8] = {{"9a0n", "9a0c"}};
const Src0225079C data_ov02_02253CB4[8] = {{"10a0n", "10a0c"}};
const Src0225079C data_ov02_02253D34[8] = {{"11a0n", "11a0c"}};
const Src0225079C data_ov02_02253E34[8] = {{"12a0n", "12a0c"}, {"12a1n", "12a1c"}};
const Src0225079C data_ov02_02253F34[8] = {{"13a0n", "13a0c"}, {"13a1n", "13a1c"}};
const Src0225079C data_ov02_02254074[8] = {{"14a0n", "14a0c"}, {"14a1n", "14a1c"}};
const Src0225079C data_ov02_022540F4[8] = {{"15a0n", "15a0c"}};
const Src0225079C data_ov02_022541F4[8] = {{"16a0n", "16a0c"}};
const Src0225079C data_ov02_02254274[8] = {{"17a0n", "17a0c"}};
const Src0225079C data_ov02_022542F4[8] = {{"18a0n", "18a0c"}};
const Src0225079C data_ov02_02251E34[8] = {{"19a0n", "19a0c"}};
const Src0225079C data_ov02_02251EF4[8] = {{"20a0n", "20a0c"}};
const Src0225079C data_ov02_02251FB4[8] = {{"21a0n", "21a0c"}};
const Src0225079C data_ov02_02252034[8] = {{"22a0n", "22a0c"}};
const Src0225079C data_ov02_022520B4[8] = {{"23a0n", "23a0c"}};
const Src0225079C data_ov02_022521F4[8] = {{"24a0n", "24a0c"}};
const Src0225079C data_ov02_02252274[8] = {{"25a0n", "25a0c"}};
const Src0225079C data_ov02_022522F4[8] = {{"26a0n", "26a0c"}};
const Src0225079C data_ov02_022523B4[8] = {{"27a0n", "27a0c"}};
const Src0225079C data_ov02_02252474[8] = {{"28a0n", "28a0c"}};
const Src0225079C data_ov02_022525B4[8] = {{"29a0n", "29a0c"}};
const Src0225079C data_ov02_02252634[8] = {{"30a0n", "30a0c"}};
const Src0225079C data_ov02_022526B4[8] = {{"31a0n", "31a0c"}};
const Src0225079C data_ov02_022527B4[8] = {{"32a0n", "32a0c"}};
const Src0225079C data_ov02_02252834[8] = {{"33a0n", "33a0c"}};
const Src0225079C data_ov02_022528B4[8] = {{"34a0n", "34a0c"}};
const Src0225079C data_ov02_022529B4[8] = {{"35a0n", "35a0c"}};
const Src0225079C data_ov02_02252A74[8] = {{"36a0n", "36a0c"}};
const Src0225079C data_ov02_02252B34[8] = {{"37a0n", "37a0c"}};
const Src0225079C data_ov02_02252BB4[8] = {{"38a0n", "38a0c"}};
const Src0225079C data_ov02_02252C34[8] = {{"39a0n", "39a0c"}};
const Src0225079C data_ov02_02252DB4[8] = {{"40a0n", "40a0c"}};
const Src0225079C data_ov02_02252E34[8] = {{"41a0n", "41a0c"}};
const Src0225079C data_ov02_02252EB4[8] = {{"42a0n", "42a0c"}};
const Src0225079C data_ov02_02252F74[8] = {{"43a0n", "43a0c"}};
const Src0225079C data_ov02_02253034[8] = {{"44a0n", "44a0c"}};
const Src0225079C data_ov02_022531B4[8] = {{"45a0n", "45a0c"}, {"45a1n", "45a1c"}, {"45a2n", "45a2c"}};
const Src0225079C data_ov02_022531F4[8] = {{"46a0n", "46a0c"}};
const Src0225079C data_ov02_022532F4[8] = {{"47a0n", "47a0c"}};
const Src0225079C data_ov02_02253374[8] = {{"48a0n", "48a0c"}};
const Src0225079C data_ov02_022534F4[8] = {{"49a0n", "49a0c"}};
const Src0225079C data_ov02_02253634[8] = {{"50a0n", "50a0c"}};
const Src0225079C data_ov02_022537B4[8] = {{"51a0n", "51a0c"}};
const Src0225079C data_ov02_02253934[8] = {{"52a0n", "52a0c"}};
const Src0225079C data_ov02_02253AB4[8] = {{"53a0n", "53a0c"}};
const Src0225079C data_ov02_02253BB4[8] = {{"54a0n", "54a0c"}};
const Src0225079C data_ov02_02253D74[8] = {{"55a0n", "55a0c"}};
const Src0225079C data_ov02_02253E74[8] = {{"56a0n", "56a0c"}};
const Src0225079C data_ov02_02254034[8] = {{"57a0n", "57a0c"}};
const Src0225079C data_ov02_02254134[8] = {{"58a0n", "58a0c"}};
const Src0225079C data_ov02_022542B4[8] = {{"59a0n", "59a0c"}};
const Src0225079C data_ov02_02251E74[8] = {{"60a0n", "60a0c"}};
const Src0225079C data_ov02_02251FF4[8] = {{"61a0n", "61a0c"}};
const Src0225079C data_ov02_022520F4[8] = {{"62a0n", "62a0c"}};
const Src0225079C data_ov02_022522B4[8] = {{"63a0n", "63a0c"}};
const Src0225079C data_ov02_022523F4[8] = {{"64a0n", "64a0c"}};
const Src0225079C data_ov02_022525F4[8] = {{"65a0n", "65a0c"}};
const Src0225079C data_ov02_022526F4[8] = {{"66a0n", "66a0c"}};
const Src0225079C data_ov02_02252874[8] = {{"67a0n", "67a0c"}};
const Src0225079C data_ov02_022529F4[8] = {{"68a0n", "68a0c"}};
const Src0225079C data_ov02_02252B74[8] = {{"69a0n", "69a0c"}};
const Src0225079C data_ov02_02252C74[8] = {{"70a0n", "70a0c"}};
const Src0225079C data_ov02_02252E74[8] = {{"71a0n", "71a0c"}};
const Src0225079C data_ov02_02252FB4[8] = {{"72a0n", "72a0c"}};
const Src0225079C data_ov02_02253134[8] = {{"73a0n", "73a0c"}};
const Src0225079C data_ov02_02253234[8] = {{"74a0n", "74a0c"}};
const Src0225079C data_ov02_022533B4[8] = {{"75a0n", "75a0c"}};
const Src0225079C *data_ov02_02256730[76] = {
    data_ov02_02253574, data_ov02_022535F4, data_ov02_022536F4, data_ov02_02253774, data_ov02_022537F4, data_ov02_022538F4,
    data_ov02_022539B4, data_ov02_02253A74, data_ov02_02253AF4, data_ov02_02253B74, data_ov02_02253CB4, data_ov02_02253D34,
    data_ov02_02253E34, data_ov02_02253F34, data_ov02_02254074, data_ov02_022540F4, data_ov02_022541F4, data_ov02_02254274,
    data_ov02_022542F4, data_ov02_02251E34, data_ov02_02251EF4, data_ov02_02251FB4, data_ov02_02252034, data_ov02_022520B4,
    data_ov02_022521F4, data_ov02_02252274, data_ov02_022522F4, data_ov02_022523B4, data_ov02_02252474, data_ov02_022525B4,
    data_ov02_02252634, data_ov02_022526B4, data_ov02_022527B4, data_ov02_02252834, data_ov02_022528B4, data_ov02_022529B4,
    data_ov02_02252A74, data_ov02_02252B34, data_ov02_02252BB4, data_ov02_02252C34, data_ov02_02252DB4, data_ov02_02252E34,
    data_ov02_02252EB4, data_ov02_02252F74, data_ov02_02253034, data_ov02_022531B4, data_ov02_022531F4, data_ov02_022532F4,
    data_ov02_02253374, data_ov02_022534F4, data_ov02_02253634, data_ov02_022537B4, data_ov02_02253934, data_ov02_02253AB4,
    data_ov02_02253BB4, data_ov02_02253D74, data_ov02_02253E74, data_ov02_02254034, data_ov02_02254134, data_ov02_022542B4,
    data_ov02_02251E74, data_ov02_02251FF4, data_ov02_022520F4, data_ov02_022522B4, data_ov02_022523F4, data_ov02_022525F4,
    data_ov02_022526F4, data_ov02_02252874, data_ov02_022529F4, data_ov02_02252B74, data_ov02_02252C74, data_ov02_02252E74,
    data_ov02_02252FB4, data_ov02_02253134, data_ov02_02253234, data_ov02_022533B4,
};

/* animations of the second picture */
const Src0225079C data_ov02_02253534[8] = {{0, 0}};
const Src0225079C data_ov02_02253674[8] = {{0, 0}};
const Src0225079C data_ov02_02253734[8] = {{0, 0}};
const Src0225079C data_ov02_02253834[8] = {{0, 0}};
const Src0225079C data_ov02_02253974[8] = {{0, 0}};
const Src0225079C data_ov02_022539F4[8] = {{0, 0}};
const Src0225079C data_ov02_02253B34[8] = {{0, 0}};
const Src0225079C data_ov02_02253BF4[8] = {{0, 0}};
const Src0225079C data_ov02_02253CF4[8] = {{0, 0}};
const Src0225079C data_ov02_02253DB4[8] = {{0, 0}};
const Src0225079C data_ov02_02253EB4[8] = {{0, 0}};
const Src0225079C data_ov02_02253EF4[8] = {{0, 0}};
const Src0225079C data_ov02_022540B4[8] = {{0, 0}};
const Src0225079C data_ov02_02254174[8] = {{0, 0}};
const Src0225079C data_ov02_02254234[8] = {{0, 0}};
const Src0225079C data_ov02_02254334[8] = {{0, 0}};
const Src0225079C data_ov02_02251EB4[8] = {{0, 0}};
const Src0225079C data_ov02_02251F34[8] = {{0, 0}};
const Src0225079C data_ov02_02252074[8] = {{0, 0}};
const Src0225079C data_ov02_02252134[8] = {{0, 0}};
const Src0225079C data_ov02_02252234[8] = {{0, 0}};
const Src0225079C data_ov02_02252334[8] = {{0, 0}};
const Src0225079C data_ov02_02252434[8] = {{0, 0}};
const Src0225079C data_ov02_022524B4[8] = {{0, 0}};
const Src0225079C data_ov02_02252674[8] = {{0, 0}};
const Src0225079C data_ov02_02252734[8] = {{0, 0}};
const Src0225079C data_ov02_022527F4[8] = {{0, 0}};
const Src0225079C data_ov02_022528F4[8] = {{0, 0}};
const Src0225079C data_ov02_02252A34[8] = {{0, 0}};
const Src0225079C data_ov02_02252AB4[8] = {{0, 0}};
const Src0225079C data_ov02_02252BF4[8] = {{0, 0}};
const Src0225079C data_ov02_02252CB4[8] = {{0, 0}};
const Src0225079C data_ov02_02252DF4[8] = {{0, 0}};
const Src0225079C data_ov02_02252EF4[8] = {{0, 0}};
const Src0225079C data_ov02_02252FF4[8] = {{0, 0}};
const Src0225079C data_ov02_02253074[8] = {{0, 0}};
const Src0225079C data_ov02_02253174[8] = {{0, 0}};
const Src0225079C data_ov02_02253274[8] = {{0, 0}};
const Src0225079C data_ov02_02253334[8] = {{0, 0}};
const Src0225079C data_ov02_022533F4[8] = {{0, 0}};
const Src0225079C data_ov02_022535B4[8] = {{0, 0}};
const Src0225079C data_ov02_02253874[8] = {{0, 0}};
const Src0225079C data_ov02_02253A34[8] = {{0, 0}};
const Src0225079C data_ov02_02253C34[8] = {{0, 0}};
const Src0225079C data_ov02_02253DF4[8] = {{0, 0}};
const Src0225079C data_ov02_02253F74[8] = {{0, 0}};
const Src0225079C data_ov02_022541B4[8] = {{0, 0}};
const Src0225079C data_ov02_02254374[8] = {{0, 0}};
const Src0225079C data_ov02_02251F74[8] = {{0, 0}};
const Src0225079C data_ov02_02252174[8] = {{0, 0}};
const Src0225079C data_ov02_02252374[8] = {{0, 0}};
const Src0225079C data_ov02_022524F4[8] = {{0, 0}};
const Src0225079C data_ov02_02252774[8] = {{0, 0}};
const Src0225079C data_ov02_02252934[8] = {{0, 0}};
const Src0225079C data_ov02_02252AF4[8] = {{0, 0}};
const Src0225079C data_ov02_02252CF4[8] = {{0, 0}};
const Src0225079C data_ov02_02252F34[8] = {{0, 0}};
const Src0225079C data_ov02_022530B4[8] = {{0, 0}};
const Src0225079C data_ov02_022532B4[8] = {{0, 0}};
const Src0225079C data_ov02_02253434[8] = {{0, 0}};
const Src0225079C data_ov02_022536B4[8] = {{0, 0}};
const Src0225079C data_ov02_02253C74[8] = {{0, 0}};
const Src0225079C data_ov02_02253FB4[8] = {{0, 0}};
const Src0225079C data_ov02_022543B4[8] = {{0, 0}};
const Src0225079C data_ov02_022521B4[8] = {{0, 0}};
const Src0225079C data_ov02_02252534[8] = {{0, 0}};
const Src0225079C data_ov02_02252974[8] = {{0, 0}};
const Src0225079C data_ov02_02252D34[8] = {{0, 0}};
const Src0225079C data_ov02_022530F4[8] = {{0, 0}};
const Src0225079C data_ov02_02253474[8] = {{0, 0}};
const Src0225079C data_ov02_022538B4[8] = {{0, 0}};
const Src0225079C data_ov02_02253FF4[8] = {{0, 0}};
const Src0225079C data_ov02_02252574[8] = {{0, 0}};
const Src0225079C data_ov02_02252D74[8] = {{0, 0}};
const Src0225079C data_ov02_022534B4[8] = {{0, 0}};
const Src0225079C data_ov02_022543F4[8] = {{0, 0}};
const Src0225079C *data_ov02_02256600[76] = {
    data_ov02_02253534, data_ov02_02253674, data_ov02_02253734, data_ov02_02253834, data_ov02_02253974, data_ov02_022539F4,
    data_ov02_02253B34, data_ov02_02253BF4, data_ov02_02253CF4, data_ov02_02253DB4, data_ov02_02253EB4, data_ov02_02253EF4,
    data_ov02_022540B4, data_ov02_02254174, data_ov02_02254234, data_ov02_02254334, data_ov02_02251EB4, data_ov02_02251F34,
    data_ov02_02252074, data_ov02_02252134, data_ov02_02252234, data_ov02_02252334, data_ov02_02252434, data_ov02_022524B4,
    data_ov02_02252674, data_ov02_02252734, data_ov02_022527F4, data_ov02_022528F4, data_ov02_02252A34, data_ov02_02252AB4,
    data_ov02_02252BF4, data_ov02_02252CB4, data_ov02_02252DF4, data_ov02_02252EF4, data_ov02_02252FF4, data_ov02_02253074,
    data_ov02_02253174, data_ov02_02253274, data_ov02_02253334, data_ov02_022533F4, data_ov02_022535B4, data_ov02_02253874,
    data_ov02_02253A34, data_ov02_02253C34, data_ov02_02253DF4, data_ov02_02253F74, data_ov02_022541B4, data_ov02_02254374,
    data_ov02_02251F74, data_ov02_02252174, data_ov02_02252374, data_ov02_022524F4, data_ov02_02252774, data_ov02_02252934,
    data_ov02_02252AF4, data_ov02_02252CF4, data_ov02_02252F34, data_ov02_022530B4, data_ov02_022532B4, data_ov02_02253434,
    data_ov02_022536B4, data_ov02_02253C74, data_ov02_02253FB4, data_ov02_022543B4, data_ov02_022521B4, data_ov02_02252534,
    data_ov02_02252974, data_ov02_02252D34, data_ov02_022530F4, data_ov02_02253474, data_ov02_022538B4, data_ov02_02253FF4,
    data_ov02_02252574, data_ov02_02252D74, data_ov02_022534B4, data_ov02_022543F4,
};

/* UNDECIDABLE: what these two variables of 4 bytes were. They are NOT in the ROM (nothing reads them, the linker leaves them out), and their
 * names, their type and their purpose are unknown. What shows them: the compiler sorts the objects of a file by size,
 * and the ROM's order comes out only with exactly two more 4-byte objects behind all others (without them 20 of 850 objects are in place).
 * Both files of this kind in Digimon World DS need the same two. */
int unknownA;
int unknownB;
