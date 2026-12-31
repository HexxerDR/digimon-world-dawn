/* arm9_020540a4: 84 functions 0x020540A4-0x02056C7C (merged from src\arm9\func_<ADDR>.c). Compiler flag: -str noreuse (the text
 * "/dat/btchr/chrsize.bin" stands in the ROM twice). Not -ipa file: that would sort the three texts in front of the tables.
 * They stood in one file with arm9_020537dc before. Evidence for the cut: from here on every variable is reached
 * from 0x0216C5A8, the start of this file's "= 0" variables; the variables in front of that address are each loaded by their own,
 * and in one file such variables would stand behind the "= 0" ones; the .rodata and .data belong to this part only. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_lib_d.h"
#include "shared/arm9_lib_e.h"
#include "shared/arm9_lib_f.h"
#include "shared/arm9_lib_g.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_d.h"
#include "shared/arm9_game_e.h"
#include "shared/arm9_game_f.h"
#include "shared/arm9_game_g.h"
#include "shared/overlays.h"
#include "shared/ov00.h"
#include "shared/ov02.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/globals_c.h"
#include "shared/globals_d.h"
#include "shared/globals_e.h"
#include "shared/globals_f.h"
#include "shared/globals_g.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/structs_c.h"
#include "shared/structs_e.h"
#include "shared/arm9_args.h"

/* enemy record (02032C38) */
typedef struct EnemyRec {
    u8 unk00[0xa];
    s16 statA;
    s16 statC;
    s16 statE;
    s16 stat10;
    s16 stat12;
    s16 resist[8];      /* 0x14 */
    u8 unk24[2];
    s16 skill[4];       /* 0x26 */
} EnemyRec;

/* skill record (02032E70) */
typedef struct PassiveRec {
    u16 unk0;
    u16 stack;          /* 0x02: 0 = only the largest value counts */
    u8 effect;          /* 0x04 */
    u8 mode;            /* 0x05: 0 = plain value, else percent */
    s16 value;          /* 0x06 */
} PassiveRec;

/* record of 02032D88 */
typedef struct UseRec {
    u8 unk0[0xa];
    u8 kind;            /* 0x0a */
    u8 mode;            /* 0x0b */
    s16 value;          /* 0x0c */
} UseRec;

/* equipment record, 0x48 bytes (02032CCC) */
typedef struct EquipRec {
    u8 unk0[0x16];
    s16 stat16;
    s16 stat18;
    s16 stat1A;
    s16 stat1C;
    s16 resist1E[8];
    s16 resist2E[5];
    s16 stat38;
    s16 stat3A;
    s16 stat3C;
    s16 stat3E;
    s16 stat40;
    s16 stat42;
    s16 stat44;
    u8 unk46[2];
} EquipRec;

typedef struct {
    u16 id;
    u16 pad;
    EquipRec data;
} EquipCache; /* 0x4c */

typedef struct {
    s32 id;
    u16 h4;
    u16 h6;
} Info0216C5D8;

typedef struct {
    u16 id;
    u16 pad;
} T020540C0;
typedef struct { u16 k; u16 v; } Pair54194;
typedef struct {
    s32 key;
    u16 item;
    s32 value;
} Entry0211E8E4;
typedef struct {
    u32 cost;
    s16 id;
    s16 rate;
    s16 h8;
    s16 ha;
    s32 open;
} Cand02054304;
typedef struct {
    u8 kind;
    u8 percent;
    s16 value;
} Effect0205498C;
typedef struct {
    u8 pad0[2];
    s16 cost;
    u8 pad4;
    u8 type;
    Effect0205498C e[2];
} Item0205498C;
typedef struct {
    u16 a, b, c, d;
} Ent;

/* own functions that are used before their definition */
s16 func_arm9_02054DA8(u16 id, s32 b);
void func_arm9_02054854(u8 v);
u8 func_arm9_0205487C(void);
void func_arm9_0205488C(u8 v);
void func_arm9_020548AC(s16 v);
void func_arm9_020548CC(s32 a, s32 b, s32 c, s32 d, s32 e);
void func_arm9_02054914(u8 v);
void func_arm9_02054E8C(s32 mode, s32 id, void *src, s16 *dst);
s32 func_arm9_02054EF0(u8 a, s32 b, s16 *ids);
s32 func_arm9_02055020(s32 a, s32 b, DigimonData *c);
s32 func_arm9_020550E8(s32 a, s32 b, DigimonData *c);
s32 func_arm9_020551B0(s32 a, s32 b, DigimonData *c);
s32 func_arm9_02055278(s32 a, s32 b, DigimonData *c);
s32 func_arm9_02055734(DigimonData *p, s32 *add);
s32 func_arm9_02055810(DigimonData *p, s16 b);
s32 func_arm9_02055E1C(void);
s32 func_arm9_02055E24(s32 a, s32 b);
s32 func_arm9_02055F1C(s32 param_1, s32 param_2);
s32 func_arm9_0205600C(s32 param_1, s32 param_2);
s32 func_arm9_020560FC(s32 param_1, s32 param_2);
s32 func_arm9_020561EC(s32 param_1, s32 param_2);
s32 func_arm9_020562DC(s32 param_1, s32 param_2);
s32 func_arm9_020563CC(s32 param_1, s32 param_2);
s32 func_arm9_020564BC(s32 param_1, s32 param_2);
s32 func_arm9_020565AC(s32 param_1, s32 param_2);
s32 func_arm9_0205669C(s32 a, s32 b);
s32 func_arm9_02056798(s32 a, s32 b);
s32 func_arm9_02056894(s32 a, s32 b, s32 c);
s32 func_arm9_02056994(s32 a, s32 b, s32 c);
EquipRec *func_arm9_02056A94(u16 id);
void func_arm9_02056B1C(void);
s32 func_arm9_02056B50(u32 a, u32 b, u32 c, u32 d);
void func_arm9_02054FA4(void);

/* .data */
u8 g_0211E298[7][12] = {
    { 60, 90, 45, 75, 12, 14, 12, 14, 12, 14, 11, 16 },
    { 75, 85, 55, 65, 14, 20, 12, 15, 10, 14, 14, 13 },
    { 55, 125, 30, 85, 11, 15, 13, 21, 12, 10, 14, 14 },
    { 45, 100, 40, 100, 11, 13, 11, 13, 12, 21, 11, 17 },
    { 50, 90, 40, 75, 10, 12, 10, 15, 12, 18, 12, 22 },
    { 60, 150, 45, 65, 9, 17, 15, 15, 10, 15, 13, 15 },
    { 50, 95, 55, 120, 10, 14, 9, 14, 11, 20, 8, 18 }
};
s32 g_arm9_0211E2EC[17][5] = {
    { 502, 503, 504, -1, -1 },
    { 505, 506, 507, -1, -1 },
    { 508, 509, 510, -1, -1 },
    { 511, 512, 513, -1, -1 },
    { 514, 515, 516, -1, -1 },
    { 518, 519, 520, -1, -1 },
    { 521, 522, 523, -1, -1 },
    { 524, 525, 526, -1, -1 },
    { 527, 528, 529, -1, -1 },
    { 530, 531, 532, -1, -1 },
    { 533, 534, 535, -1, -1 },
    { 536, 537, -1, -1, -1 },
    { 538, 539, -1, -1, -1 },
    { 555, 556, 557, -1, -1 },
    { 558, 559, 560, -1, -1 },
    { 691, 692, 693, -1, -1 },
    { 697, 698, 699, -1, -1 }
};
s32 g_0211E440[3][99] = {
    {
    0, 2, 4, 6, 15, 28, 46, 68, 96, 128, 169,
    201, 256, 297, 335, 366, 429, 466, 517, 559, 646, 696,
    765, 821, 940, 1006, 1099, 1174, 1334, 1421, 1544, 1658, 1853,
    1986, 2212, 2344, 2627, 2779, 3046, 3279, 3584, 3850, 4198, 4462,
    4852, 5103, 5537, 5869, 6353, 6665, 7200, 8337, 8133, 8513, 9159,
    9576, 10284, 10741, 11514, 12013, 12857, 12857, 12949, 13273, 13597, 13920,
    14244, 14568, 14892, 15215, 15539, 15572, 15890, 16207, 16525, 16843, 17161,
    17478, 17796, 17945, 18260, 18224, 18533, 19151, 19768, 20386, 21004, 21622,
    22548, 23475, 24402, 25391, 26614, 27838, 30285, 33956, 37627, 41910, 48028
    },
    {
    0, 2, 5, 7, 20, 38, 61, 90, 125, 166, 215,
    255, 316, 367, 403, 441, 505, 548, 594, 642, 726, 782,
    841, 902, 1011, 1082, 1157, 1235, 1375, 1465, 1559, 1658, 1835,
    1947, 2148, 2276, 2502, 2647, 2901, 3064, 3350, 3533, 3851, 4056,
    4411, 4639, 5034, 5287, 5724, 6005, 6487, 7510, 7327, 7669, 8252,
    8627, 9265, 9676, 10373, 10823, 11583, 11583, 11880, 12177, 12474, 12771,
    13068, 13365, 13662, 13959, 14256, 14553, 14850, 15147, 15444, 15741, 16038,
    16335, 16632, 16929, 17226, 17523, 17820, 18414, 19008, 19602, 20196, 20790,
    21681, 22572, 23463, 24651, 25839, 27027, 29403, 32967, 36531, 40689, 46629
    },
    {
    0, 3, 6, 9, 25, 47, 76, 113, 156, 208, 264,
    313, 382, 444, 480, 525, 590, 641, 683, 739, 820, 883,
    933, 1001, 1102, 1180, 1238, 1297, 1416, 1509, 1575, 1658, 1835,
    1928, 2126, 2230, 2452, 2567, 2814, 2942, 3216, 3321, 3620, 3813,
    4058, 4268, 4631, 4811, 5209, 5464, 5838, 6759, 6595, 6825, 7344,
    7678, 8153, 8515, 9129, 9416, 10077, 10077, 10217, 10472, 10728, 10855,
    11108, 11360, 11476, 11726, 12118, 12370, 12771, 13026, 13282, 13537, 13953,
    14211, 14470, 14728, 15159, 15420, 15860, 16388, 17107, 17642, 18176, 18711,
    19730, 20766, 21821, 23172, 24547, 25946, 28227, 31978, 35800, 40282, 46629
    }
};
Entry0211E8E4 g_arm9_0211E8E4[256] = {
    { 502, 92, 1000 }, { 503, 0xffff, 0 }, { 504, 0xffff, 0 }, { 505, 115, 5000 },
    { 506, 0xffff, 0 }, { 507, 0xffff, 0 }, { 508, 115, 5000 }, { 509, 0xffff, 0 },
    { 510, 0xffff, 0 }, { 511, 0xffff, 0 }, { 512, 0xffff, 0 }, { 513, 0xffff, 0 },
    { 514, 0xffff, 10000 }, { 515, 0xffff, 0 }, { 516, 0xffff, 0 }, { 517, 101, 300 },
    { 518, 125, 1200 }, { 519, 0xffff, 0 }, { 520, 0xffff, 0 }, { 521, 125, 1200 },
    { 522, 0xffff, 0 }, { 523, 0xffff, 0 }, { 524, 107, 1500 }, { 525, 0xffff, 0 },
    { 526, 0xffff, 0 }, { 527, 107, 1500 }, { 528, 0xffff, 0 }, { 529, 0xffff, 0 },
    { 530, 95, 2000 }, { 531, 0xffff, 0 }, { 532, 0xffff, 0 }, { 533, 130, 4000 },
    { 534, 0xffff, 0 }, { 535, 0xffff, 0 }, { 536, 0xffff, 0 }, { 537, 0xffff, 0 },
    { 538, 0xffff, 0 }, { 539, 0xffff, 0 }, { 540, 113, 400 }, { 541, 113, 400 },
    { 542, 0xffff, 0 }, { 543, 0xffff, 0 }, { 544, 0xffff, 0 }, { 545, 0xffff, 0 },
    { 546, 0xffff, 0 }, { 547, 0xffff, 0 }, { 548, 0xffff, 0 }, { 549, 0xffff, 0 },
    { 550, 0xffff, 0 }, { 551, 0xffff, 0 }, { 552, 0xffff, 0 }, { 553, 0xffff, 0 },
    { 554, 0xffff, 0 }, { 555, 92, 1000 }, { 556, 0xffff, 0 }, { 557, 0xffff, 0 },
    { 558, 92, 1000 }, { 559, 0xffff, 0 }, { 560, 0xffff, 0 }, { 561, 0xffff, 0 },
    { 562, 0xffff, 0 }, { 563, 0xffff, 0 }, { 564, 0xffff, 0 }, { 565, 0xffff, 0 },
    { 566, 0xffff, 0 }, { 567, 0xffff, 0 }, { 568, 0xffff, 0 }, { 569, 0xffff, 0 },
    { 570, 0xffff, 0 }, { 571, 127, 3000 }, { 572, 127, 3000 }, { 573, 114, 0 },
    { 574, 114, 0 }, { 575, 127, 0 }, { 576, 130, 0 }, { 577, 109, 0 },
    { 578, 115, 0 }, { 579, 115, 0 }, { 580, 97, 0 }, { 581, 130, 9000 },
    { 582, 114, 0 }, { 583, 114, 0 }, { 584, 127, 0 }, { 585, 130, 0 },
    { 586, 109, 0 }, { 587, 115, 0 }, { 588, 115, 0 }, { 589, 97, 0 },
    { 590, 130, 9000 }, { 591, 0xffff, 100 }, { 592, 0xffff, 200 }, { 593, 0xffff, 100 },
    { 594, 0xffff, 250 }, { 595, 0xffff, 300 }, { 596, 0xffff, 300 }, { 597, 0xffff, 350 },
    { 598, 0xffff, 350 }, { 599, 0xffff, 400 }, { 600, 0xffff, 300 }, { 601, 0xffff, 300 },
    { 602, 0xffff, 300 }, { 603, 0xffff, 100 }, { 604, 0xffff, 150 }, { 605, 0xffff, 100 },
    { 606, 0xffff, 200 }, { 607, 0xffff, 250 }, { 608, 0xffff, 300 }, { 609, 0xffff, 350 },
    { 610, 0xffff, 400 }, { 611, 0xffff, 500 }, { 612, 0xffff, 100 }, { 613, 0xffff, 150 },
    { 614, 0xffff, 200 }, { 615, 0xffff, 250 }, { 616, 0xffff, 300 }, { 617, 0xffff, 350 },
    { 618, 0xffff, 200 }, { 619, 0xffff, 400 }, { 620, 0xffff, 500 }, { 621, 0xffff, 70 },
    { 622, 0xffff, 100 }, { 623, 0xffff, 150 }, { 624, 0xffff, 200 }, { 625, 0xffff, 100 },
    { 626, 0xffff, 250 }, { 627, 0xffff, 250 }, { 628, 0xffff, 300 }, { 629, 0xffff, 350 },
    { 630, 0xffff, 200 }, { 631, 0xffff, 400 }, { 632, 0xffff, 500 }, { 633, 0xffff, 100 },
    { 634, 0xffff, 150 }, { 635, 0xffff, 200 }, { 636, 0xffff, 200 }, { 637, 0xffff, 250 },
    { 638, 0xffff, 300 }, { 639, 0xffff, 300 }, { 640, 0xffff, 350 }, { 641, 0xffff, 350 },
    { 642, 0xffff, 400 }, { 643, 0xffff, 400 }, { 644, 0xffff, 500 }, { 645, 0xffff, 100 },
    { 646, 0xffff, 150 }, { 647, 0xffff, 150 }, { 648, 0xffff, 200 }, { 649, 0xffff, 200 },
    { 650, 0xffff, 250 }, { 651, 0xffff, 250 }, { 652, 0xffff, 300 }, { 653, 0xffff, 350 },
    { 654, 0xffff, 400 }, { 655, 0xffff, 400 }, { 656, 0xffff, 500 }, { 657, 0xffff, 100 },
    { 658, 0xffff, 200 }, { 659, 0xffff, 100 }, { 660, 0xffff, 200 }, { 661, 0xffff, 350 },
    { 662, 0xffff, 300 }, { 663, 0xffff, 100 }, { 664, 0xffff, 350 }, { 665, 0xffff, 250 },
    { 666, 0xffff, 500 }, { 667, 0xffff, 70 }, { 668, 0xffff, 100 }, { 669, 0xffff, 150 },
    { 670, 0xffff, 200 }, { 671, 0xffff, 100 }, { 672, 0xffff, 250 }, { 673, 0xffff, 300 },
    { 674, 0xffff, 350 }, { 675, 0xffff, 400 }, { 676, 0xffff, 300 }, { 677, 0xffff, 300 },
    { 678, 0xffff, 300 }, { 679, 88, 100 }, { 680, 88, 100 }, { 681, 0xffff, 0 },
    { 682, 0xffff, 0 }, { 683, 0xffff, 0 }, { 684, 0xffff, 0 }, { 685, 0xffff, 0 },
    { 686, 0xffff, 0 }, { 687, 91, 200 }, { 688, 91, 200 }, { 689, 89, 150 },
    { 690, 89, 150 }, { 691, 94, 2000 }, { 692, 0xffff, 0 }, { 693, 0xffff, 0 },
    { 694, 0xffff, 100 }, { 695, 0xffff, 350 }, { 696, 0xffff, 500 }, { 697, 130, 4000 },
    { 698, 0xffff, 0 }, { 699, 0xffff, 0 }, { 700, 0xffff, 400 }, { 701, 0xffff, 400 },
    { 702, 0xffff, 400 }, { 703, 0xffff, 400 }, { 704, 0xffff, 400 }, { 705, 0xffff, 400 },
    { 706, 0xffff, 200 }, { 707, 0xffff, 200 }, { 708, 0xffff, 200 }, { 709, 0xffff, 400 },
    { 710, 0xffff, 200 }, { 711, 0xffff, 200 }, { 712, 0xffff, 200 }, { 713, 0xffff, 250 },
    { 714, 0xffff, 250 }, { 715, 0xffff, 250 }, { 716, 0xffff, 250 }, { 717, 0xffff, 350 },
    { 718, 0xffff, 500 }, { 719, 0xffff, 300 }, { 720, 0xffff, 400 }, { 721, 0xffff, 300 },
    { 722, 0xffff, 400 }, { 723, 0xffff, 300 }, { 724, 0xffff, 400 }, { 725, 0xffff, 70 },
    { 726, 0xffff, 0 }, { 727, 0xffff, 0 }, { 728, 0xffff, 0 }, { 729, 0xffff, 0 },
    { 730, 0xffff, 0 }, { 731, 0xffff, 0 }, { 732, 0xffff, 0 }, { 733, 0xffff, 0 },
    { 734, 0xffff, 0 }, { 735, 0xffff, 0 }, { 736, 0xffff, 0 }, { 737, 0xffff, 0 },
    { 738, 0xffff, 0 }, { 739, 0xffff, 0 }, { 740, 0xffff, 0 }, { 741, 0xffff, 0 },
    { 742, 0xffff, 0 }, { 743, 0xffff, 0 }, { 744, 0xffff, 0 }, { 745, 130, 15000 },
    { 746, 0xffff, 125 }, { 747, 0xffff, 125 }, { 748, 0xffff, 300 }, { 749, 0xffff, 400 },
    { 750, 0xffff, 300 }, { 751, 0xffff, 1000 }, { 752, 0xffff, 1000 }, { 753, 0xffff, 1000 },
    { 754, 0xffff, 2000 }, { 755, 0xffff, 2000 }, { 756, 0xffff, 2000 }, { -1, 0xffff, 0 }
};

/* .bss: variables with "= 0" stand in one section, and the functions reach them from its start, 0216C5A8. ov02 loads 0216C5AA and
 * 0216C5C4 by their own addresses, so they are variables of their own, not fields of one struct. The compiler sorts them by size;
 * among equal sizes it does not keep the order of the lines, and only this order of the six bytes gives the ROM's. */
u8 D_0216C5A9 = 0;                  /* counts 0, 1, 2 */
u8 data_0216C5AA = 0;               /* bits */
u8 D_0216C5AB = 0;                  /* bits */
u8 D_0216C5A8 = 0;                  /* 1 = the equipment cache is set up */
u8 D_0216C5AD = 0;                  /* 1 = a line-up was drawn (02054304) */
u8 D_0216C5AC = 0;
s16 D_0216C5AE = 0;
s32 D_0216C5B0[5] = { 0 };
s32 data_ov02_0216C5C4[5] = { 0 };
Info0216C5D8 g_arm9_0216C5D8[0x30] = { 0 };
EquipCache g_0216C758[0x1b] = { 0 };

/* 0x020540A4 */
void func_arm9_020540A4(void)
{
    D_0216C5AD = 0;
    D_0216C5A9 = 0;
    data_0216C5AA = 0;
}

/* 0x020540C0 */
void func_arm9_020540C0(s32 *keys, u32 cnt, s32 *out)
{
    s32 *tb;
    T020540C0 *ids;
    u32 n;
    u32 i;
    u32 j;

    tb = (s32 *)sub_0204a05c(0xc28);
    ids = (T020540C0 *)sub_0204a05c(0xc28);
    sub_0207dcd0("/dat/btchr/btchrsize.bin", tb);
    n = sub_0207dcd0("/dat/btchr/chrsize.bin", ids);
    for (i = 0; i < cnt; i++) {
        if (keys[i] != -1) {
            out[i] = 0;
            for (j = 0; j < (n >> 2); j++) {
                if (ids[j].id == 0xffff) {
                    break;
                }
                if (keys[i] == ids[j].id) {
                    out[i] = tb[j];
                    break;
                }
            }
        } else {
            out[i] = 0;
        }
    }
}

/* 0x02054194 */
u32 func_arm9_02054194(u32 id)
{
    Pair54194 *t = sub_0204a05c(0xc28);
    s32 i;
    sub_0207dcd0("/dat/btchr/chrsize.bin", t);
    for (i = 0; ; i++) {
        u32 k = t[i].k;
        if (k == 0xffff) {
            break;
        }
        if (id == k) {
            return t[i].v;
        }
    }
    return 0xffff;
}

/* 0x020541F8 */
s32 func_arm9_020541F8(s16 param_1, s32 param_2, s16 param_3, s32 param_4) {
    s32 ret;

    if (param_1 == 0xc80 && param_3 == 0xc80) {
        return 1;
    }
    if (param_3 == 0xc80 && param_1 != 0xc80) {
        ret = sub_0202eafc(param_1);
        if (param_2 == ret) {
            return 1;
        }
    } else if (param_1 == 0xc80 && param_3 != 0xc80) {
        ret = sub_0202eafc(param_3);
        if (param_4 == ret) {
            return 1;
        }
    } else {
        ret = sub_0202eafc(param_1);
        if (param_2 == ret) {
            ret = sub_0202eafc(param_3);
            if (param_4 == ret) {
                return 1;
            }
        }
    }
    return 0;
}

/* 0x0205428C */
void func_arm9_0205428C(s32 key, u16 *o1, s32 *o2)
{
    u16 i;
    *o1 = 0xffff;
    *o2 = 0;
    for (i = 0;; i++) {
        s32 k = g_arm9_0211E8E4[i].key;
        if (k == -1) {
            return;
        }
        if (key == k) {
            *o1 = g_arm9_0211E8E4[i].item;
            *o2 = g_arm9_0211E8E4[i].value;
            return;
        }
    }
}

/* 0x02054304 */
/* a, b: set by both callers, not used here */
void func_arm9_02054304(u16 a, s32 b)
{
    u8 okA;
    u8 okB;
    u8 freeA;
    u8 freeB;
    Table0213D5AC *table = &D_0213D5AC;
    Cand02054304 cand[16];
    s32 keys[16];
    s32 costs[16];
    s32 lineup[5];
    s32 picked[5];
    s16 i;
    s32 id;
    s16 cur;
    s16 tries;
    u32 budget;
    u8 numPicked;
    u8 count;
    u16 total;
    s16 filled;
    u8 target;

    D_0216C5AD = 1;
    func_arm9_02054854(0);
    func_arm9_0205488C(func_ov00_02203808());
    func_arm9_020548AC(func_ov00_022037E8());
    __clear(g_arm9_0216C5D8, sizeof(g_arm9_0216C5D8));

    for (i = 0; i < table->count; i++) {
        s16 id = table->entries[i].id;
        s16 h14;
        s16 h16;

        g_arm9_0216C5D8[i].id = id;
        cand[i].id = id;
        cand[i].rate = table->entries[i].rate;
        h14 = table->entries[i].unk14;
        h16 = table->entries[i].unk16;
        cand[i].h8 = h14;
        g_arm9_0216C5D8[i].h4 = h14;
        g_arm9_0216C5D8[i].h6 = h16;
        cand[i].ha = h16;
        cand[i].cost = 0;
        cand[i].open = 0;
        okB = 0;
        okA = 0;
        freeB = 0;
        freeA = 0;
        if (func_arm9_020541F8(table->entries[i].a0.item, table->entries[i].a0.flag,
                         table->entries[i].a1.item, table->entries[i].a1.flag)) {
            okA = 1;
        }
        if (func_arm9_020541F8(table->entries[i].b0.item, table->entries[i].b0.flag,
                         table->entries[i].b1.item, table->entries[i].b1.flag)) {
            okB = 1;
        }
        if (table->entries[i].a0.item == 0xc80 && table->entries[i].a1.item == 0xc80) {
            freeA = 1;
        }
        if (table->entries[i].b0.item == 0xc80 && table->entries[i].b1.item == 0xc80) {
            freeB = 1;
        }
        if (freeA && freeB) {
            cand[i].open = 1;
        }
        if (!freeA && freeB && okA) {
            cand[i].open = 1;
        }
        if (freeA && !freeB && okB) {
            cand[i].open = 1;
        }
        if (!freeA && !freeB && (okA || okB)) {
            cand[i].open = 1;
        }
    }

    for (i = 0; i < table->count; i++) {
        keys[i] = table->entries[i].id;
    }
    func_arm9_020540C0(keys, table->count, costs);
    for (i = 0; i < table->count; i++) {
        cand[i].cost = costs[i];
    }
    count = table->count;

    for (i = 0; i < 5; i++) {
        lineup[i] = -1;
        picked[i] = -1;
    }

    budget = 0x46000;
    cur = sub_02082090(0xff) % count;
    numPicked = 0;
    for (tries = 0; tries < 0x80; tries++) {
        if (sub_02082090(100) < (u8)cand[cur].rate && budget > cand[cur].cost && cand[cur].open) {
            s16 k;
            s32 found = 0;

            for (k = 0; k < 5; k++) {
                if (picked[k] == cand[cur].id) {
                    found = 1;
                }
            }
            if (!found) {
                budget -= cand[cur].cost;
                picked[numPicked++] = cand[cur].id;
            }
        }
        if (numPicked >= 3) {
            break;
        }
        cur++;
        if (count <= cur) {
            cur = 0;
        }
    }

    target = sub_020ce924();
    total = 0;
    filled = 0;
    do {
        s16 slot;

        do {
            id = picked[sub_02082090(0x100) % 5];
        } while (id == -1 || id == 0);
        total += func_arm9_02054194(id);
        if (total > 0x5a0) {
            break;
        }
        for (i = 0; i < 100; i++) {
            slot = sub_02082090(0xff) % 5;
            if (lineup[slot] == -1) {
                break;
            }
        }
        if (i == 100) {
            break;
        }
        lineup[slot] = id;
        filled++;
    } while (filled != target);

    func_arm9_020548CC(lineup[0], lineup[1], lineup[2], lineup[3], lineup[4]);
}

/* 0x02054834 */
void func_arm9_02054834(u8 v)
{
    D_0216C5AD = v;
}

/* 0x02054844 */
u8 func_arm9_02054844(void)
{
    return D_0216C5AD;
}

/* 0x02054854 */
void func_arm9_02054854(u8 v)
{
    D_0216C5AB = v;
}

/* 0x02054864 */
void func_arm9_02054864(u8 param_1)
{
    D_0216C5AB = D_0216C5AB | param_1;
}

/* 0x0205487C */
u8 func_arm9_0205487C(void)
{
    return D_0216C5AB;
}

/* 0x0205488C */
void func_arm9_0205488C(u8 v)
{
    D_0216C5AC = v;
}

/* 0x0205489C */
u8 func_arm9_0205489C(void)
{
    return D_0216C5AC;
}

/* 0x020548AC */
void func_arm9_020548AC(s16 v)
{
    D_0216C5AE = v;
}

/* 0x020548BC */
s16 func_arm9_020548BC(void)
{
    return D_0216C5AE;
}

/* 0x020548CC */
void func_arm9_020548CC(s32 a, s32 b, s32 c, s32 d, s32 e)
{
    D_0216C5B0[0] = a;
    D_0216C5B0[1] = b;
    D_0216C5B0[2] = c;
    D_0216C5B0[3] = d;
    D_0216C5B0[4] = e;
    data_ov02_0216C5C4[0] = a;
    data_ov02_0216C5C4[1] = b;
    data_ov02_0216C5C4[2] = c;
    data_ov02_0216C5C4[3] = d;
    data_ov02_0216C5C4[4] = e;
}

/* 0x02054908 */
void *func_arm9_02054908(void)
{
    return D_0216C5B0;
}

/* 0x02054914 */
void func_arm9_02054914(u8 v)
{
    data_0216C5AA = v;
}

/* 0x02054924 */
u8 func_arm9_02054924(void)
{
    return data_0216C5AA;
}

/* 0x02054934 */
s32 func_arm9_02054934(void)
{
    D_0216C5A9++;
    if (D_0216C5A9 % 3 == 0) {
        D_0216C5A9 = 0;
        return 1;
    }
    return 0;
}

/* 0x0205497C */
u8 func_arm9_0205497C(u16 id)
{
    Item0205498C *p = sub_02032e4c(id);
    return p->type;
}

/* 0x0205498C */
s16 func_arm9_0205498C(u16 id, DigimonData *a, DigimonData *b)
{
    Item0205498C *t;
    s32 i;
    s16 v;

    t = sub_02032e4c(id);
    if (t->type != 2) {
        return -1;
    }
    if (a->mpMax > 0) {
        if (a->mp < t->cost) {
            return -1;
        }
        a->mp -= func_arm9_02054EF0(0x1b, t->cost, a->skill);
    }
    for (i = 0; i < 2; i++) {
        if (t->e[i].kind == 0x10) {
            if (t->e[i].percent == 0) {
                v = t->e[i].value;
            } else {
                v = b->hpMax * t->e[i].value / 100;
            }
            v += func_arm9_02054EF0(0x2c, v, a->skill);
            b->hp += v;
            if (b->hp > 9999) {
                b->hp = 9999;
            }
            return v;
        } else if (t->e[i].kind == 0x11) {
            if (t->e[i].percent == 0) {
                v = t->e[i].value;
            } else {
                v = b->mpMax * t->e[i].value / 100;
            }
            v += func_arm9_02054EF0(0x2c, v, a->skill);
            b->mp += v;
            if (b->mp > 9999) {
                b->mp = 9999;
            }
            return v;
        }
    }
    return -1;
}

/* 0x02054B04 */
s32 func_arm9_02054B04(u16 id, DigimonData *o)
{
    UseRec *k = sub_02032d88(id);

    if (k->kind != 4 && o->hp <= 0) return 0;
    switch (k->kind) {
    case 1:
        o->hp = o->hp + func_arm9_02054DA8(id, o->hpMax);
        if (o->hpMax < o->hp) o->hp = o->hpMax;
        break;
    case 2:
        o->mp = o->mp + func_arm9_02054DA8(id, o->mpMax);
        if (o->mpMax < o->mp) o->mp = o->mpMax;
        break;
    case 3:
        if (o->unk118 != 1) return 0;
        o->unk118 = 0xffff;
        break;
    case 4:
        if (o->hp > 0) return 0;
        o->hp = func_arm9_02054DA8(id, o->hpMax);
        break;
    case 5:
        if (o->unk118 != 3) return 0;
        o->unk118 = 0xffff;
        break;
    case 6:
        if (o->unk118 != 0) return 0;
        o->unk118 = 0xffff;
        break;
    case 7:
        if (o->unk118 != 4) return 0;
        o->unk118 = 0xffff;
        break;
    case 8:
        if (o->unk118 == 0xffff) return 0;
        o->unk118 = 0xffff;
        o->hp = o->hp + func_arm9_02054DA8(id, o->hpMax);
        if (o->hpMax < o->hp) o->hp = o->hpMax;
        break;
    case 9:
        o->unk118 = 0xffff;
        o->hp = o->hp + func_arm9_02054DA8(id, o->hpMax);
        if (o->hpMax < o->hp) o->hp = o->hpMax;
        o->mp = o->mp + func_arm9_02054DA8(id, o->mpMax);
        if (o->mpMax < o->mp) o->mp = o->mpMax;
        break;
    case 0:
    case 10:
    case 11:
    case 12:
        break;
    }
    return 1;
}

/* 0x02054D10 */
s32 func_arm9_02054D10(u16 id)
{
    s32 r;
    switch (((UseRec *)sub_02032d88(id))->kind) {
    case 1:
        r = 1;
        break;
    case 2:
        r = 2;
        break;
    case 4:
        r = 8;
        break;
    case 3:
    case 5:
    case 6:
    case 7:
        r = 4;
        break;
    case 8:
        r = 4;
        break;
    case 9:
        r = 7;
        break;
    case 10:
        r = 0x10;
        break;
    case 11:
        r = 0x20;
        break;
    case 12:
        r = 0x40;
        break;
    }
    return r;
}

/* 0x02054DA8 */
s16 func_arm9_02054DA8(u16 id, s32 b)
{
    UseRec *p = sub_02032d88(id);
    s16 r;
    if (p->mode == 0) {
        r = p->value;
    } else if (p->mode == 1) {
        r = (b * p->value) / 100;
    }
    return r;
}

/* 0x02054DF8 */
u8 func_arm9_02054DF8(u8 id)
{
    PassiveRec *p = sub_02032e70(id);
    return p->effect;
}

/* 0x02054E08 */
s32 func_arm9_02054E08(u8 a, s32 b)
{
    PassiveRec *p;
    s32 x;
    p = sub_02032e70(a);
    if (p->mode == 0) {
        return p->value;
    }
    x = b * p->value;
    return x / 100;
}

/* 0x02054E40 */
void func_arm9_02054E40(s32 a, s32 b, s16 *c)
{
    void *r;
    if (a == 0) {
        r = sub_02032ae4(b);
    } else if (a == 2) {
        r = sub_02053e6c(b);
    }
    /* a == 1: r is not set; 02054E8C does not read it then */
    func_arm9_02054E8C(a, b, r, c);
}

/* 0x02054E8C */
void func_arm9_02054E8C(s32 mode, s32 id, void *src, s16 *dst)
{
    s32 i;
    if (mode != 1) {
        i = 0;
        do {
            dst[i] = ((DigimonData *)src)->skill[i];
            i++;
        } while (i < 4);
        return;
    }
    if (mode == 1) {
        EnemyRec *q = sub_02032c38(id);
        i = 0;
        do {
            dst[i] = q->skill[i];
            i++;
        } while (i < 4);
    }
}

/* 0x02054EF0 */
s32 func_arm9_02054EF0(u8 a, s32 b, s16 *ids)
{
    s32 i;
    s16 mx;
    s32 sum;
    s8 flag;

    flag = 0;
    mx = 0;
    sum = 0;

    for (i = 0; i < 4; i++) {
        PassiveRec *p;
        s32 v;

        if (ids[i] == -1) {
            continue;
        }
        p = sub_02032e70(ids[i]);
        if (p == 0) {
            continue;
        }
        if (p->effect != a) {
            continue;
        }
        v = func_arm9_02054E08(ids[i], b);
        if (p->stack == 0) {
            if (mx < v) {
                mx = v;
            }
            flag = 1;
        } else {
            sum += v;
        }
    }
    if (flag == 1) {
        sum = mx;
    }
    return sum;
}

/* 0x02054FA4 */
void func_arm9_02054FA4(void)
{
    s32 i;
    EquipCache *p;
    i = 0;
    p = g_0216C758;
    do {
        i++;
        p->id = 0xffff;
        p++;
    } while (i < 0x1b);
    D_0216C5A8 = 0;
}

/* 0x02054FDC */
s32 func_arm9_02054FDC(s32 a, s32 b)
{
    DigimonData *c;
    if (a == 0) {
        c = sub_02032ae4(b);
    } else if (a == 2) {
        c = sub_02053e6c(b);
    }
    return func_arm9_02055020(a, b, c);
}

/* 0x02055020 */
s32 func_arm9_02055020(s32 a, s32 b, DigimonData *c)
{
    s16 buf[4];
    s32 r;
    s32 x;
    if (a != 1) {
        x = c->stat[0];
    } else {
        x = ((EnemyRec *)sub_02032c38(b))->statA;
    }
    func_arm9_02054E8C(a, b, c, buf);
    r = func_arm9_02054EF0(1, x, buf);
    if (a != 1 && c->id != 0 && c->id != -1)
        r += func_arm9_02055E24(a, c->id);
    return r;
}

/* 0x020550A4 */
s32 func_arm9_020550A4(s32 a, s32 b)
{
    DigimonData *c;
    if (a == 0) {
        c = sub_02032ae4(b);
    } else if (a == 2) {
        c = sub_02053e6c(b);
    }
    return func_arm9_020550E8(a, b, c);
}

/* 0x020550E8 */
s32 func_arm9_020550E8(s32 a, s32 b, DigimonData *c)
{
    s16 buf[4];
    s32 r;
    s32 x;
    if (a != 1) {
        x = c->stat[1];
    } else {
        x = ((EnemyRec *)sub_02032c38(b))->statC;
    }
    func_arm9_02054E8C(a, b, c, buf);
    r = func_arm9_02054EF0(2, x, buf);
    if (a != 1 && c->id != 0 && c->id != -1)
        r += func_arm9_02055F1C(a, c->id);
    return r;
}

/* 0x0205516C */
s32 func_arm9_0205516C(s32 a, s32 b)
{
    DigimonData *c;
    if (a == 0) {
        c = sub_02032ae4(b);
    } else if (a == 2) {
        c = sub_02053e6c(b);
    }
    return func_arm9_020551B0(a, b, c);
}

/* 0x020551B0 */
s32 func_arm9_020551B0(s32 a, s32 b, DigimonData *c)
{
    s16 buf[4];
    s32 r;
    s32 x;
    if (a != 1) {
        x = c->stat[2];
    } else {
        x = ((EnemyRec *)sub_02032c38(b))->statE;
    }
    func_arm9_02054E8C(a, b, c, buf);
    r = func_arm9_02054EF0(3, x, buf);
    if (a != 1 && c->id != 0 && c->id != -1)
        r += func_arm9_0205600C(a, c->id);
    return r;
}

/* 0x02055234 */
s32 func_arm9_02055234(s32 a, s32 b)
{
    DigimonData *c;
    if (a == 0) {
        c = sub_02032ae4(b);
    } else if (a == 2) {
        c = sub_02053e6c(b);
    }
    return func_arm9_02055278(a, b, c);
}

/* 0x02055278 */
s32 func_arm9_02055278(s32 a, s32 b, DigimonData *c)
{
    s16 buf[4];
    s32 r;
    s32 x;
    if (a != 1) {
        x = c->stat[3];
    } else {
        x = ((EnemyRec *)sub_02032c38(b))->stat10;
    }
    func_arm9_02054E8C(a, b, c, buf);
    r = func_arm9_02054EF0(4, x, buf);
    if (a != 1 && c->id != 0 && c->id != -1)
        r += func_arm9_020560FC(a, c->id);
    return r;
}

/* 0x020552FC */
s32 func_arm9_020552FC(s32 a, s32 b)
{
    s16 buf[4];
    s32 r;
    func_arm9_02054E40(a, b, buf);
    r = func_arm9_02054EF0(0x13, 0, buf);
    if (a != 1) {
        r += func_arm9_020561EC(a, b);
    }
    return r;
}

/* 0x0205534C */
s32 func_arm9_0205534C(s32 a, s32 b)
{
    s16 h;
    DigimonData *p;
    s32 r;
    s16 buf[4];
    if (a == 0) {
        p = sub_02032ae4(b);
        h = p->unk50;
    } else if (a == 1) {
        h = ((EnemyRec *)sub_02032c38(b))->stat12;
    } else {
        p = sub_02053e6c(b);
        h = p->unk50;
    }
    func_arm9_02054E8C(a, b, p, buf);
    r = func_arm9_02054EF0(0x14, h, buf);
    if (a != 1) {
        r += func_arm9_020562DC(a, p->id);
    }
    return r;
}

/* 0x020553E4 */
s32 func_arm9_020553E4(s32 a, s32 b)
{
    s32 r;
    DigimonData *p;
    s16 buf[4];
    if (a == 0) {
        p = sub_02032ae4(b);
    } else if (a == 1) {
        sub_02032c38(b);
    } else {
        p = sub_02053e6c(b);
    }
    func_arm9_02054E8C(a, b, p, buf);
    r = func_arm9_02054EF0(0x15, 0, buf);
    if (a != 1) {
        if (p->unk70 >= 100) {
            r += 5;
        }
        r += func_arm9_020563CC(a, p->id);
    }
    return r;
}

/* 0x0205547C */
s32 func_arm9_0205547C(s32 a, s32 b)
{
    s16 buf[4];
    s32 r;
    func_arm9_02054E40(a, b, buf);
    r = func_arm9_02054EF0(0x16, 0, buf);
    if (a != 1) {
        r += func_arm9_020564BC(a, b);
    }
    return r;
}

/* 0x020554CC */
s32 func_arm9_020554CC(s32 a, s32 b)
{
    s16 buf[4];
    s32 r;
    func_arm9_02054E40(a, b, buf);
    r = func_arm9_02054EF0(0x17, 0, buf);
    if (a != 1) {
        r += func_arm9_020565AC(a, b);
    }
    return r;
}

/* 0x0205551C */
s32 func_arm9_0205551C(s32 a, s32 b)
{
    s16 buf[4];
    s32 r;
    func_arm9_02054E40(a, b, buf);
    r = func_arm9_02054EF0(0x18, 0, buf);
    if (a != 1) {
        r += func_arm9_0205669C(a, b);
    }
    return r;
}

/* 0x0205556C */
s32 func_arm9_0205556C(s32 a, s32 b)
{
    s16 buf[4];
    s32 r;
    func_arm9_02054E40(a, b, buf);
    r = func_arm9_02054EF0(0x19, 0, buf);
    if (a != 1) {
        r += func_arm9_02056798(a, b);
    }
    return r;
}

/* 0x020555BC */
s32 func_arm9_020555BC(s32 a, s32 b, u8 c)
{
    u16 tbl[8] = { 6, 5, 8, 50, 11, 7, 10, 9 };
    s16 buf[4];
    s16 v;
    DigimonData *q;
    s32 sum;

    if (a == 0) {
        q = sub_02032ae4(b);
        v = q->resist[c];
    } else if (a == 1) {
        v = ((EnemyRec *)sub_02032c38(b))->resist[c];
    } else {
        q = sub_02053e6c(b);
        v = q->resist[c];
    }
    func_arm9_02054E8C(a, b, q, buf);
    sum = func_arm9_02054EF0(tbl[c], v, buf);
    sum += func_arm9_02054EF0(0xc, v, buf);
    if (a != 1) {
        sum += func_arm9_02056894(a, q->id, c);
    }
    return sum;
}

/* 0x020556C4 */
s32 func_arm9_020556C4(s32 a, s32 b, u8 c)
{
    s16 buf[4];
    s32 r;
    func_arm9_02054E40(a, b, buf);
    r = func_arm9_02054EF0(c + 0xd, 0, buf);
    r += func_arm9_02054EF0(0x12, 0, buf);
    if (a != 1) {
        r += func_arm9_02056994(a, b, c);
    }
    return r;
}

/* 0x02055734 */
s32 func_arm9_02055734(DigimonData *p, s32 *add)
{
    s32 i;
    s32 done = 0;
    s16 lvl = p->level;
    s32 v;
    s32 total = 0;
    s32 exp = p->unk9C;

    if (exp == 0) {
        done = 1;
    }
    for (i = 0; i < 8; i++) {
        v = add[i];

        total += v;
        p->unk78[i] += v;
        if (p->unk78[i] > 99999) {
            p->unk78[i] = 99999;
        }
        if (done == 0) {
            for (;;) {
                if (exp <= v) {
                    v -= exp;
                    lvl = lvl + 1;
                    sub_0203450c(p->id, lvl);
                    exp = func_arm9_02055810(p, lvl);

                    if (exp == 0) {
                        done = 1;
                        break;
                    }
                } else {
                    exp -= v;
                    break;
                }
            }
        }
    }
    p->unk9C = exp;
    return total;
}

/* 0x020557E8 */
s32 func_arm9_020557E8(s32 p0, s32 *p1)
{
    DigimonData *r = sub_02032ae4(p0);
    return func_arm9_02055734(r, p1);
}

/* 0x02055800 */
u32 func_arm9_02055800(s32 id)
{
    DigimonData *p = sub_02032ae4(id);
    return p->unk9C;
}

/* 0x02055810 */
s32 func_arm9_02055810(DigimonData *p, s16 b)
{
    if (b >= 0x63) {
        return 0;
    }
    if (p->unk52 <= b) {
        return 0;
    }
    return g_0211E440[p->unk1B][b];
}

/* 0x02055848 */
s32 func_arm9_02055848(s32 p0, s16 p1)
{
    DigimonData *r = sub_02032ae4(p0);
    return func_arm9_02055810(r, p1);
}

/* 0x02055860 */
s32 func_arm9_02055860(DigimonData *p, u32 b)
{
    s32 i = p->level;
    u32 v = p->unk9C;
    s32 n = 0;
    if (p->unk52 <= i) {
        return 0;
    }
    while (i < 99) {
        if (b < v) {
            break;
        }
        b -= v;
        n++;
        v = func_arm9_02055810(p, i + 1);
        if (v == 0) {
            break;
        }
        i++;
    }
    return n;
}

/* 0x020558D0 */
s32 func_arm9_020558D0(s32 p0, u32 p1)
{
    DigimonData *r = sub_02032ae4(p0);
    return func_arm9_02055860(r, p1);
}

/* 0x020558E8 */
void func_arm9_020558E8(DigimonData *o, s16 *out)
{
    u8 *e;
    s32 v;

    e = g_0211E298[(s16)o->growth];
    v = (e[1] + sub_02082090(e[0])) / 10;
    v = (s16)v;
    if (v < 0) {
        v = 0;
    }
    out[0] = o->hpMax + v;
    if (out[0] > 0x270f) {
        out[0] = 0x270f;
    }
    e = g_0211E298[o->growth];
    v = (e[3] + sub_02082090(e[2])) / 10;
    v = (s16)v;
    if (v < 0) {
        v = 0;
    }
    out[1] = o->mpMax + v;
    if (out[1] > 0x270f) {
        out[1] = 0x270f;
    }
    e = g_0211E298[o->growth];
    v = (e[5] + sub_02082090(e[4])) / 10;
    v = (s16)v;
    if (v < 0) {
        v = 0;
    }
    out[2] = o->stat[0] + v;
    if (out[2] > 0x3e7) {
        out[2] = 0x3e7;
    }
    e = g_0211E298[o->growth];
    v = (e[7] + sub_02082090(e[6])) / 10;
    v = (s16)v;
    if (v < 0) {
        v = 0;
    }
    out[3] = o->stat[1] + v;
    if (out[3] > 0x3e7) {
        out[3] = 0x3e7;
    }
    e = g_0211E298[o->growth];
    v = (e[9] + sub_02082090(e[8])) / 10;
    v = (s16)v;
    if (v < 0) {
        v = 0;
    }
    out[4] = o->stat[2] + v;
    if (out[4] > 0x3e7) {
        out[4] = 0x3e7;
    }
    e = g_0211E298[o->growth];
    v = (e[0xb] + sub_02082090(e[0xa])) / 10;
    v = (s16)v;
    if (v < 0) {
        v = 0;
    }
    out[5] = o->stat[3] + v;
    if (out[5] > 0x3e7) {
        out[5] = 0x3e7;
    }
}

/* 0x02055B1C */
void func_arm9_02055B1C(s32 id, s16 *out)
{
    s16 g[6];
    DigimonData *o = sub_02032ae4(id);

    func_arm9_020558E8(o, g);
    out[0] += g[0] - o->hpMax;
    out[1] += g[1] - o->mpMax;
    out[2] += g[2] - o->stat[0];
    out[3] += g[3] - o->stat[1];
    out[4] += g[4] - o->stat[2];
    out[5] += g[5] - o->stat[3];
}

/* 0x02055BD0 */
s32 func_arm9_02055BD0(DigimonData *p, s32 *add)
{
    s16 g[6];
    s32 sum = 0;
    s32 i;
    s32 n;

    for (i = 0; i < 8; i++) {
        sum += add[i];
    }
    n = func_arm9_02055860(p, sum);
    func_arm9_02055734(p, add);
    if (n > 0) {
        for (i = 0; i < n; i++) {
            func_arm9_020558E8(p, g);
            p->hp = p->hpMax = g[0];
            p->mp = p->mpMax = g[1];
            p->stat[0] = g[2];
            p->stat[1] = g[3];
            p->stat[2] = g[4];
            p->stat[3] = g[5];
        }
    }
    return n;
}

/* 0x02055C88 */
s32 func_arm9_02055C88(void)
{
    return 0;
}

/* 0x02055C90 */
/* a, b: set by both callers, not used here */
void func_arm9_02055C90(s16 a, s32 b)
{
    sub_020338c4(func_arm9_02055C88());
}

/* 0x02055CA0 */
s32 func_arm9_02055CA0(s32 key)
{
    u32 i;
    s32 j;
    s32 k;
    for (i = 0; i < 0x11; i++) {
        for (j = 0; j < 5; j++) {
            if (key == g_arm9_0211E2EC[i][j]) {
                for (k = 0; k < 5; k++) {
                    if (g_arm9_0211E2EC[i][k] == -1) {
                        return k;
                    }
                }
                return k;
            }
        }
    }
    return -1;
}

/* 0x02055D18 */
s32 func_arm9_02055D18(s32 a)
{
    /* Allowed, only for this table: NOBODY READS IT. .rodata 0x0211830C stands behind the constants of 0x020555BC, so the
     * original had it inside a function behind that one (outside the functions it lands in front). Most likely that function
     * is one the linker dropped. UNDECIDABLE: which function; it stands in this one because its ids are like the rows of 0211E2EC
     * (lo). */
    static const s32 D_0211830C[5] = { -1, 363, 361, 362, -1 };
    u32 i;
    s32 j;
    s32 (*p)[5];
    i = 0;
    p = g_arm9_0211E2EC;
    do {
        j = 0;
        do {
            if (a == (*p)[j]) {
                return g_arm9_0211E2EC[i][0];
            }
            j++;
        } while (j < 5);
        i++;
        p++;
    } while (i < 0x11);
    return a;
}

/* 0x02055D70 */
u16 func_arm9_02055D70(Ent *p, s32 n)
{
    s32 i;
    u16 x = 0xff;
    u16 y = 0xff;

    for (i = 0; i < n; i++) {
        if (sub_0208113c() != 0) {
            if (func_arm9_02056B50(p[i].a, p[i].b, p[i].c, p[i].d) == 1) {
                x = i;
            }
        }
        if (sub_0208117c() != 0) {
            if (func_arm9_02056B50(p[i].a, p[i].b, p[i].c, p[i].d) == 1) {
                sub_02081110();
                y = i;
            }
        }
    }
    return x | (y << 8);
}

/* 0x02055E1C */
s32 func_arm9_02055E1C(void)
{
    return 0;
}

/* 0x02055E24 */
s32 func_arm9_02055E24(s32 a, s32 b)
{
    s32 sum;
    u16 id;
    ItemSlot *t;

    func_arm9_02055E1C();
    sum = 0;
    id = 0xffff;
    if (a == 0) {
        t = sub_0205f190(b, 0);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053ec8(b);
    }
    if (id != 0xffff) sum += func_arm9_02056A94(id)->stat16;
    id = 0xffff;
    if (a == 0) {
        t = sub_0205f190(b, 1);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053f40(b);
    }
    if (id != 0xffff) sum += func_arm9_02056A94(id)->stat16;
    id = 0xffff;
    if (a == 0) {
        t = sub_0205f190(b, 2);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053fb8(b);
    }
    if (id != 0xffff) sum += func_arm9_02056A94(id)->stat16;
    return sum;
}

/* 0x02055F1C */
s32 func_arm9_02055F1C(s32 param_1, s32 param_2)
{
    s32 sum = 0;
    u16 id = 0xffff;
    ItemSlot *t;

    if (param_1 == 0) {
        t = sub_0205f190(param_2, 0);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053ec8(param_2);
    }
    if (id != 0xffff) {
        sum += func_arm9_02056A94(id)->stat18;
    }

    id = 0xffff;
    if (param_1 == 0) {
        t = sub_0205f190(param_2, 1);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053f40(param_2);
    }
    if (id != 0xffff) {
        sum += func_arm9_02056A94(id)->stat18;
    }

    id = 0xffff;
    if (param_1 == 0) {
        t = sub_0205f190(param_2, 2);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053fb8(param_2);
    }
    if (id != 0xffff) {
        sum += func_arm9_02056A94(id)->stat18;
    }

    return sum;
}

/* 0x0205600C */
s32 func_arm9_0205600C(s32 param_1, s32 param_2)
{
    s32 sum = 0;
    u16 id = 0xffff;
    ItemSlot *t;

    if (param_1 == 0) {
        t = sub_0205f190(param_2, 0);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053ec8(param_2);
    }
    if (id != 0xffff) {
        sum += func_arm9_02056A94(id)->stat1A;
    }

    id = 0xffff;
    if (param_1 == 0) {
        t = sub_0205f190(param_2, 1);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053f40(param_2);
    }
    if (id != 0xffff) {
        sum += func_arm9_02056A94(id)->stat1A;
    }

    id = 0xffff;
    if (param_1 == 0) {
        t = sub_0205f190(param_2, 2);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053fb8(param_2);
    }
    if (id != 0xffff) {
        sum += func_arm9_02056A94(id)->stat1A;
    }

    return sum;
}

/* 0x020560FC */
s32 func_arm9_020560FC(s32 param_1, s32 param_2)
{
    s32 sum = 0;
    u16 id = 0xffff;
    ItemSlot *t;

    if (param_1 == 0) {
        t = sub_0205f190(param_2, 0);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053ec8(param_2);
    }
    if (id != 0xffff) {
        sum += func_arm9_02056A94(id)->stat1C;
    }

    id = 0xffff;
    if (param_1 == 0) {
        t = sub_0205f190(param_2, 1);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053f40(param_2);
    }
    if (id != 0xffff) {
        sum += func_arm9_02056A94(id)->stat1C;
    }

    id = 0xffff;
    if (param_1 == 0) {
        t = sub_0205f190(param_2, 2);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053fb8(param_2);
    }
    if (id != 0xffff) {
        sum += func_arm9_02056A94(id)->stat1C;
    }

    return sum;
}

/* 0x020561EC */
s32 func_arm9_020561EC(s32 param_1, s32 param_2)
{
    s32 sum = 0;
    u16 id = 0xffff;
    ItemSlot *t;

    if (param_1 == 0) {
        t = sub_0205f190(param_2, 0);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053ec8(param_2);
    }
    if (id != 0xffff) {
        sum += func_arm9_02056A94(id)->stat38;
    }

    id = 0xffff;
    if (param_1 == 0) {
        t = sub_0205f190(param_2, 1);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053f40(param_2);
    }
    if (id != 0xffff) {
        sum += func_arm9_02056A94(id)->stat38;
    }

    id = 0xffff;
    if (param_1 == 0) {
        t = sub_0205f190(param_2, 2);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053fb8(param_2);
    }
    if (id != 0xffff) {
        sum += func_arm9_02056A94(id)->stat38;
    }

    return sum;
}

/* 0x020562DC */
s32 func_arm9_020562DC(s32 param_1, s32 param_2)
{
    s32 sum = 0;
    u16 id = 0xffff;
    ItemSlot *t;

    if (param_1 == 0) {
        t = sub_0205f190(param_2, 0);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053ec8(param_2);
    }
    if (id != 0xffff) {
        sum += func_arm9_02056A94(id)->stat3A;
    }

    id = 0xffff;
    if (param_1 == 0) {
        t = sub_0205f190(param_2, 1);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053f40(param_2);
    }
    if (id != 0xffff) {
        sum += func_arm9_02056A94(id)->stat3A;
    }

    id = 0xffff;
    if (param_1 == 0) {
        t = sub_0205f190(param_2, 2);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053fb8(param_2);
    }
    if (id != 0xffff) {
        sum += func_arm9_02056A94(id)->stat3A;
    }

    return sum;
}

/* 0x020563CC */
s32 func_arm9_020563CC(s32 param_1, s32 param_2)
{
    s32 sum = 0;
    u16 id = 0xffff;
    ItemSlot *t;

    if (param_1 == 0) {
        t = sub_0205f190(param_2, 0);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053ec8(param_2);
    }
    if (id != 0xffff) {
        sum += func_arm9_02056A94(id)->stat3C;
    }

    id = 0xffff;
    if (param_1 == 0) {
        t = sub_0205f190(param_2, 1);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053f40(param_2);
    }
    if (id != 0xffff) {
        sum += func_arm9_02056A94(id)->stat3C;
    }

    id = 0xffff;
    if (param_1 == 0) {
        t = sub_0205f190(param_2, 2);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053fb8(param_2);
    }
    if (id != 0xffff) {
        sum += func_arm9_02056A94(id)->stat3C;
    }

    return sum;
}

/* 0x020564BC */
s32 func_arm9_020564BC(s32 param_1, s32 param_2)
{
    s32 sum = 0;
    u16 id = 0xffff;
    ItemSlot *t;

    if (param_1 == 0) {
        t = sub_0205f190(param_2, 0);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053ec8(param_2);
    }
    if (id != 0xffff) {
        sum += func_arm9_02056A94(id)->stat3E;
    }

    id = 0xffff;
    if (param_1 == 0) {
        t = sub_0205f190(param_2, 1);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053f40(param_2);
    }
    if (id != 0xffff) {
        sum += func_arm9_02056A94(id)->stat3E;
    }

    id = 0xffff;
    if (param_1 == 0) {
        t = sub_0205f190(param_2, 2);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053fb8(param_2);
    }
    if (id != 0xffff) {
        sum += func_arm9_02056A94(id)->stat3E;
    }

    return sum;
}

/* 0x020565AC */
s32 func_arm9_020565AC(s32 param_1, s32 param_2)
{
    s32 sum = 0;
    u16 id = 0xffff;
    ItemSlot *t;

    if (param_1 == 0) {
        t = sub_0205f190(param_2, 0);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053ec8(param_2);
    }
    if (id != 0xffff) {
        sum += func_arm9_02056A94(id)->stat40;
    }

    id = 0xffff;
    if (param_1 == 0) {
        t = sub_0205f190(param_2, 1);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053f40(param_2);
    }
    if (id != 0xffff) {
        sum += func_arm9_02056A94(id)->stat40;
    }

    id = 0xffff;
    if (param_1 == 0) {
        t = sub_0205f190(param_2, 2);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053fb8(param_2);
    }
    if (id != 0xffff) {
        sum += func_arm9_02056A94(id)->stat40;
    }

    return sum;
}

/* 0x0205669C */
s32 func_arm9_0205669C(s32 a, s32 b)
{
    s32 m;
    u16 id;
    ItemSlot *t;
    s32 v;

    m = 0;
    id = 0xffff;
    if (a == 0) {
        t = sub_0205f190(b, 0);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053ec8(b);
    }
    if (id != 0xffff) {
        v = func_arm9_02056A94(id)->stat42;
        if (v > 0) m = v;
    }
    id = 0xffff;
    if (a == 0) {
        t = sub_0205f190(b, 1);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053f40(b);
    }
    if (id != 0xffff) {
        v = func_arm9_02056A94(id)->stat42;
        if (m < v) m = v;
    }
    id = 0xffff;
    if (a == 0) {
        t = sub_0205f190(b, 2);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053fb8(b);
    }
    if (id != 0xffff) {
        v = func_arm9_02056A94(id)->stat42;
        if (m < v) m = v;
    }
    return m;
}

/* 0x02056798 */
s32 func_arm9_02056798(s32 a, s32 b)
{
    s32 m;
    u16 id;
    ItemSlot *t;
    s32 v;

    m = 0;
    id = 0xffff;
    if (a == 0) {
        t = sub_0205f190(b, 0);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053ec8(b);
    }
    if (id != 0xffff) {
        v = func_arm9_02056A94(id)->stat44;
        if (v > 0) m = v;
    }
    id = 0xffff;
    if (a == 0) {
        t = sub_0205f190(b, 1);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053f40(b);
    }
    if (id != 0xffff) {
        v = func_arm9_02056A94(id)->stat44;
        if (m < v) m = v;
    }
    id = 0xffff;
    if (a == 0) {
        t = sub_0205f190(b, 2);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053fb8(b);
    }
    if (id != 0xffff) {
        v = func_arm9_02056A94(id)->stat44;
        if (m < v) m = v;
    }
    return m;
}

/* 0x02056894 */
s32 func_arm9_02056894(s32 a, s32 b, s32 c)
{
    s32 sum = 0;
    u16 id = 0xffff;
    ItemSlot *t;

    if (a == 0) {
        t = sub_0205f190(b, 0);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053ec8(b);
    }
    if (id != 0xffff) {
        sum += func_arm9_02056A94(id)->resist1E[c];
    }

    id = 0xffff;
    if (a == 0) {
        t = sub_0205f190(b, 1);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053f40(b);
    }
    if (id != 0xffff) {
        sum += func_arm9_02056A94(id)->resist1E[c];
    }

    id = 0xffff;
    if (a == 0) {
        t = sub_0205f190(b, 2);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053fb8(b);
    }
    if (id != 0xffff) {
        sum += func_arm9_02056A94(id)->resist1E[c];
    }
    return sum;
}

/* 0x02056994 */
s32 func_arm9_02056994(s32 a, s32 b, s32 c)
{
    s32 sum = 0;
    u16 id = 0xffff;
    ItemSlot *t;

    if (a == 0) {
        t = sub_0205f190(b, 0);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053ec8(b);
    }
    if (id != 0xffff) {
        sum += func_arm9_02056A94(id)->resist2E[c];
    }

    id = 0xffff;
    if (a == 0) {
        t = sub_0205f190(b, 1);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053f40(b);
    }
    if (id != 0xffff) {
        sum += func_arm9_02056A94(id)->resist2E[c];
    }

    id = 0xffff;
    if (a == 0) {
        t = sub_0205f190(b, 2);
        if (t != 0) id = t->kind;
    } else {
        id = sub_02053fb8(b);
    }
    if (id != 0xffff) {
        sum += func_arm9_02056A94(id)->resist2E[c];
    }
    return sum;
}

/* 0x02056A94 */
EquipRec *func_arm9_02056A94(u16 id)
{
    s32 i;
    EquipCache *p;

    func_arm9_02056B1C();
    p = g_0216C758;
    for (i = 0; i < 0x1b; i++) {
        if (p->id == id) {
            return &p->data;
        }
        p++;
    }
    p = g_0216C758;
    for (i = 0; i < 0x1b; i++) {
        if (p->id == 0xffff) {
            break;
        }
        p++;
    }
    sub_0201a0e8(&p->data, sub_02032ccc(id), sizeof(EquipRec));
    p->id = id;
    return &p->data;
}

/* 0x02056B1C */
void func_arm9_02056B1C(void)
{
    if (D_0216C5A8 != 0) {
        return;
    }
    sub_02049b28(func_arm9_02054FA4);
    D_0216C5A8 = 1;
}

/* 0x02056B50 */
s32 func_arm9_02056B50(u32 a, u32 b, u32 c, u32 d)
{
    u32 u;
    u32 w;
    u = sub_0208118c();
    w = sub_0208119c();
    return a <= u && u <= c && b <= w && w <= d;
}

/* 0x02056B8C */
u32 func_arm9_02056B8C(s32 key)
{
    u16 i;
    for (i = 0; i < 0x30; i++) {
        s32 k = g_arm9_0216C5D8[i].id;
        if (k == 0) break;
        if (key == k) return g_arm9_0216C5D8[i].h4;
    }
    return 0xffff;
}

/* 0x02056BDC */
u32 func_arm9_02056BDC(s32 key)
{
    u16 i;
    for (i = 0; i < 0x30; i++) {
        s32 k = g_arm9_0216C5D8[i].id;
        if (k == 0) break;
        if (key == k) return g_arm9_0216C5D8[i].h6;
    }
    return 0xffff;
}

/* 0x02056C2C */
s32 func_arm9_02056C2C(u8 param_1)
{
    s32 iVar1;

    iVar1 = data_ov02_0216C5C4[param_1];
    if (iVar1 != -1) {
        return func_arm9_02056B8C(iVar1);
    }
    return 0xffff;
}

/* 0x02056C54 */
s32 func_arm9_02056C54(u8 param_1)
{
    s32 iVar1;

    iVar1 = data_ov02_0216C5C4[param_1];
    if (iVar1 != -1) {
        return func_arm9_02056BDC(iVar1);
    }
    return 0xffff;
}
