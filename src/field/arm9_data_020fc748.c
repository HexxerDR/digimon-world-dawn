/* ARM9, data only: the characters on the maps and their graphics.
 * PROVEN to be one file: the lists in the order of the maps, then the table of the lists and the table of the graphics give the ROM's
 * order of all 265 lists (the compiler's sort is unstable, so the order inside one size depends on every object of the file); without
 * one of the two tables, or with one of them in front, it does not. Which of the two tables stood last is not decided.
 *   .rodata 0x020FC748-0x02100A28   the lists by size, then the graphics
 *   .data   0x0211D54C-0x0211D970   the table of the lists
 * Needs -ipa file (one sort over both sections). Numbers generated from the ROM. */
#include "types.h"
#include "shared/globals_b.h"

#define ALIGNED __attribute__((aligned(4)))

/* One list for each map: { character (row of 020FEDD8), x, y, three numbers for 02062B9C, 02066F3C and 02066DCC, last argument of
 * 02060560 }, at the end a row of ones. That a and b are the place is LIKELY (02060560 gets them). */
static const MapSpawn D_020FCAC8[1] ALIGNED = {     /* map 0 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC7A8[1] ALIGNED = {     /* map 1 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FDE64[3] ALIGNED = {     /* map 2 */
    { 664, 656, 160, 0, 64, 3, 44 },
    { 664, 552, 108, 0, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC888[1] ALIGNED = {     /* map 3 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FE224[4] ALIGNED = {     /* map 4 */
    { 662, 80, 256, 0, 64, 3, 43 },
    { 664, 576, 130, 0, 64, 3, 44 },
    { 664, 672, 178, 0, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC9C8[1] ALIGNED = {     /* map 5 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FE25C[4] ALIGNED = {     /* map 6 */
    { 666, 584, 168, 0, 64, 3, 43 },
    { 664, 464, 48, 0, 64, 3, 44 },
    { 664, 752, 192, 0, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC788[1] ALIGNED = {     /* map 7 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC9D8[1] ALIGNED = {     /* map 8 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC8C8[1] ALIGNED = {     /* map 9 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FE668[6] ALIGNED = {     /* map 10 */
    { 662, 592, 184, 0, 64, 3, 43 },
    { 671, 304, 200, 0, 68, 3, 44 },
    { 671, 336, 200, 1, 68, 3, 44 },
    { 669, 296, 168, 0, 68, 3, 44 },
    { 669, 360, 168, 1, 68, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD994[3] ALIGNED = {     /* map 11 */
    { 668, 328, 172, 0, 64, 3, 43 },
    { 668, 56, 276, 1, 64, 3, 43 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FE914[8] ALIGNED = {     /* map 12 */
    { 731, 40, 96, 0, 64, 3, 45 },
    { 731, 88, 248, 0, 64, 3, 45 },
    { 730, 104, 320, 0, 64, 3, 44 },
    { 730, 264, 48, 0, 64, 3, 44 },
    { 730, 328, 128, 0, 64, 3, 44 },
    { 731, 664, 88, 0, 64, 3, 45 },
    { 731, 712, 320, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FE984[8] ALIGNED = {     /* map 13 */
    { 737, 40, 100, 0, 64, 3, 45 },
    { 737, 88, 252, 0, 64, 3, 45 },
    { 736, 104, 324, 0, 64, 3, 44 },
    { 736, 264, 52, 0, 64, 3, 44 },
    { 736, 328, 132, 0, 64, 3, 44 },
    { 737, 664, 92, 0, 64, 3, 45 },
    { 737, 712, 324, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FE6BC[7] ALIGNED = {     /* map 14 */
    { 731, 128, 140, 0, 64, 3, 45 },
    { 730, 256, 204, 0, 64, 3, 44 },
    { 731, 320, 60, 0, 64, 3, 45 },
    { 730, 416, 108, 0, 64, 3, 44 },
    { 731, 576, 188, 0, 64, 3, 45 },
    { 730, 672, 236, 0, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FE720[7] ALIGNED = {     /* map 15 */
    { 737, 128, 144, 0, 64, 3, 45 },
    { 736, 256, 208, 0, 64, 3, 44 },
    { 737, 320, 64, 0, 64, 3, 45 },
    { 736, 416, 112, 0, 64, 3, 44 },
    { 737, 576, 192, 0, 64, 3, 45 },
    { 736, 672, 240, 0, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FDF14[4] ALIGNED = {     /* map 16 */
    { 672, 440, 256, 0, 68, 3, 43 },
    { 672, 136, 256, 1, 68, 3, 43 },
    { 662, 128, 48, 1, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FE4C4[6] ALIGNED = {     /* map 17 */
    { 730, 288, 156, 0, 64, 3, 44 },
    { 731, 432, 148, 0, 64, 3, 45 },
    { 730, 496, 52, 0, 64, 3, 44 },
    { 731, 624, 244, 0, 64, 3, 45 },
    { 731, 720, 100, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FE518[6] ALIGNED = {     /* map 18 */
    { 736, 288, 160, 0, 64, 3, 44 },
    { 737, 432, 152, 0, 64, 3, 45 },
    { 736, 496, 56, 0, 64, 3, 44 },
    { 737, 624, 248, 0, 64, 3, 45 },
    { 737, 720, 104, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD758[3] ALIGNED = {     /* map 19 */
    { 674, 624, 72, 0, 64, 3, 43 },
    { 662, 52, 286, 0, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FE9F4[8] ALIGNED = {     /* map 20 */
    { 674, 528, 112, 1, 64, 3, 43 },
    { 730, 352, 188, 0, 64, 3, 44 },
    { 730, 432, 100, 0, 64, 3, 44 },
    { 730, 544, 284, 0, 64, 3, 44 },
    { 730, 720, 244, 0, 64, 3, 44 },
    { 731, 80, 164, 0, 64, 3, 44 },
    { 731, 256, 140, 0, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FEA64[8] ALIGNED = {     /* map 21 */
    { 674, 528, 112, 1, 64, 3, 43 },
    { 736, 352, 192, 0, 64, 3, 44 },
    { 736, 432, 104, 0, 64, 3, 44 },
    { 736, 544, 288, 0, 64, 3, 44 },
    { 736, 720, 248, 0, 64, 3, 44 },
    { 737, 80, 168, 0, 64, 3, 44 },
    { 737, 256, 144, 0, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCE40[2] ALIGNED = {     /* map 22 */
    { 662, 184, 56, 1, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC998[1] ALIGNED = {     /* map 23 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCBD8[2] ALIGNED = {     /* map 24 */
    { 670, 608, 196, 0, 64, 3, 43 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC758[1] ALIGNED = {     /* map 25 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FDF4C[4] ALIGNED = {     /* map 26 */
    { 663, 80, 256, 0, 64, 3, 43 },
    { 665, 576, 130, 0, 64, 3, 44 },
    { 665, 672, 178, 0, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCA98[1] ALIGNED = {     /* map 27 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FDF84[4] ALIGNED = {     /* map 28 */
    { 667, 584, 168, 0, 64, 3, 43 },
    { 665, 464, 48, 0, 64, 3, 44 },
    { 665, 752, 192, 0, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC828[1] ALIGNED = {     /* map 29 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC768[1] ALIGNED = {     /* map 30 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC798[1] ALIGNED = {     /* map 31 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FE56C[6] ALIGNED = {     /* map 32 */
    { 662, 592, 184, 0, 64, 3, 43 },
    { 671, 304, 200, 0, 68, 3, 44 },
    { 671, 336, 200, 2, 68, 3, 44 },
    { 669, 296, 168, 0, 68, 3, 44 },
    { 669, 360, 168, 1, 68, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD808[3] ALIGNED = {     /* map 33 */
    { 668, 328, 172, 0, 64, 3, 43 },
    { 668, 56, 276, 1, 64, 3, 43 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FEAD4[8] ALIGNED = {     /* map 34 */
    { 733, 40, 80, 0, 64, 3, 45 },
    { 733, 88, 232, 0, 64, 3, 45 },
    { 732, 104, 304, 0, 64, 3, 44 },
    { 732, 264, 32, 0, 64, 3, 44 },
    { 732, 328, 112, 0, 64, 3, 44 },
    { 733, 664, 72, 0, 64, 3, 45 },
    { 733, 712, 304, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FEB44[8] ALIGNED = {     /* map 35 */
    { 737, 40, 84, 0, 64, 3, 45 },
    { 737, 88, 236, 0, 64, 3, 45 },
    { 736, 104, 308, 0, 64, 3, 44 },
    { 736, 264, 36, 0, 64, 3, 44 },
    { 736, 328, 116, 0, 64, 3, 44 },
    { 737, 664, 76, 0, 64, 3, 45 },
    { 737, 712, 310, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FE784[7] ALIGNED = {     /* map 36 */
    { 733, 320, 60, 0, 64, 3, 45 },
    { 733, 416, 108, 0, 64, 3, 45 },
    { 733, 624, 180, 0, 64, 3, 45 },
    { 733, 704, 220, 0, 64, 3, 45 },
    { 732, 432, 244, 0, 64, 3, 44 },
    { 732, 560, 308, 0, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FE7E8[7] ALIGNED = {     /* map 37 */
    { 737, 320, 64, 0, 64, 3, 45 },
    { 737, 416, 112, 0, 64, 3, 45 },
    { 737, 624, 184, 0, 64, 3, 45 },
    { 737, 704, 224, 0, 64, 3, 45 },
    { 736, 432, 248, 0, 64, 3, 44 },
    { 736, 560, 312, 0, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FDFBC[4] ALIGNED = {     /* map 38 */
    { 673, 440, 256, 0, 68, 3, 43 },
    { 673, 136, 256, 1, 68, 3, 43 },
    { 663, 128, 48, 1, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FE5C0[6] ALIGNED = {     /* map 39 */
    { 732, 288, 156, 0, 64, 3, 44 },
    { 733, 432, 148, 0, 64, 3, 45 },
    { 732, 496, 52, 0, 64, 3, 44 },
    { 733, 624, 244, 0, 64, 3, 45 },
    { 733, 720, 100, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FE614[6] ALIGNED = {     /* map 40 */
    { 736, 288, 160, 0, 64, 3, 44 },
    { 737, 432, 152, 0, 64, 3, 45 },
    { 736, 496, 56, 0, 64, 3, 44 },
    { 737, 624, 248, 0, 64, 3, 45 },
    { 737, 720, 104, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD860[3] ALIGNED = {     /* map 41 */
    { 675, 624, 72, 0, 64, 3, 43 },
    { 663, 52, 286, 0, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FEBB4[8] ALIGNED = {     /* map 42 */
    { 674, 528, 112, 1, 64, 3, 43 },
    { 732, 352, 188, 0, 64, 3, 44 },
    { 732, 432, 100, 0, 64, 3, 44 },
    { 732, 544, 284, 0, 64, 3, 44 },
    { 732, 720, 244, 0, 64, 3, 44 },
    { 733, 80, 164, 0, 64, 3, 44 },
    { 733, 256, 140, 0, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FEC24[8] ALIGNED = {     /* map 43 */
    { 674, 528, 112, 1, 64, 3, 43 },
    { 736, 352, 192, 0, 64, 3, 44 },
    { 736, 432, 104, 0, 64, 3, 44 },
    { 736, 544, 288, 0, 64, 3, 44 },
    { 736, 720, 248, 0, 64, 3, 44 },
    { 737, 80, 168, 0, 64, 3, 44 },
    { 737, 256, 144, 0, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCBBC[2] ALIGNED = {     /* map 44 */
    { 663, 184, 56, 1, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FE84C[7] ALIGNED = {     /* map 45 */
    { 730, 48, 124, 0, 64, 3, 45 },
    { 730, 112, 156, 0, 64, 3, 45 },
    { 731, 144, 44, 0, 64, 3, 44 },
    { 732, 624, 348, 0, 64, 3, 43 },
    { 733, 656, 236, 0, 64, 3, 42 },
    { 733, 720, 268, 0, 64, 3, 42 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FED04[15] ALIGNED = {     /* map 46 */
    { 736, 48, 128, 0, 64, 3, 44 },
    { 736, 112, 160, 0, 64, 3, 44 },
    { 737, 144, 48, 0, 64, 3, 45 },
    { 736, 624, 352, 0, 64, 3, 44 },
    { 737, 656, 240, 0, 64, 3, 45 },
    { 737, 720, 272, 0, 64, 3, 45 },
    { 745, 288, 160, 0, 64, 3, 43 },
    { 745, 336, 184, 0, 64, 3, 43 },
    { 745, 384, 208, 0, 64, 3, 43 },
    { 745, 432, 232, 0, 64, 3, 43 },
    { 729, 104, 272, 0, 68, 3, 42 },
    { 729, 272, 108, 0, 68, 3, 42 },
    { 729, 480, 266, 0, 68, 3, 42 },
    { 729, 664, 112, 0, 68, 3, 42 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD658[2] ALIGNED = {     /* map 47 */
    { 724, 704, 264, 0, 68, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FE2CC[5] ALIGNED = {     /* map 48 */
    { 731, 136, 88, 0, 64, 3, 44 },
    { 730, 72, 120, 0, 64, 3, 44 },
    { 733, 632, 336, 0, 64, 3, 43 },
    { 732, 568, 368, 0, 64, 3, 43 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCFE4[2] ALIGNED = {     /* map 49 */
    { 724, 544, 72, 0, 68, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCD28[2] ALIGNED = {     /* map 50 */
    { 724, 544, 72, 0, 68, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC948[1] ALIGNED = {     /* map 51 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FDFF4[4] ALIGNED = {     /* map 52 */
    { 724, 136, 88, 0, 68, 3, 44 },
    { 724, 600, 64, 0, 68, 3, 44 },
    { 724, 584, 312, 0, 68, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD460[2] ALIGNED = {     /* map 53 */
    { 678, 136, 28, 0, 64, 3, 43 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD508[2] ALIGNED = {     /* map 54 */
    { 679, 256, 184, 0, 64, 3, 43 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCD60[2] ALIGNED = {     /* map 55 */
    { 679, 256, 184, 0, 64, 3, 43 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD32C[2] ALIGNED = {     /* map 56 */
    { 679, 256, 184, 0, 64, 3, 43 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FEC94[8] ALIGNED = {     /* map 57 */
    { 679, 256, 184, 0, 64, 3, 43 },
    { 681, 88, 288, 0, 64, 3, 45 },
    { 681, 208, 24, 0, 64, 3, 45 },
    { 681, 288, 56, 0, 64, 3, 45 },
    { 681, 352, 168, 0, 64, 3, 45 },
    { 681, 432, 8, 0, 64, 3, 45 },
    { 681, 448, 280, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD3D4[2] ALIGNED = {     /* map 58 */
    { 680, 256, 184, 0, 64, 3, 43 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD524[2] ALIGNED = {     /* map 59 */
    { 680, 256, 184, 0, 64, 3, 43 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD6E4[2] ALIGNED = {     /* map 60 */
    { 680, 256, 184, 0, 64, 3, 43 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FE8B0[7] ALIGNED = {     /* map 61 */
    { 680, 256, 184, 0, 64, 3, 43 },
    { 682, 16, 296, 0, 64, 3, 45 },
    { 682, 48, 184, 0, 64, 3, 45 },
    { 682, 56, 32, 0, 64, 3, 45 },
    { 682, 256, 24, 0, 64, 3, 45 },
    { 682, 496, 168, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD134[2] ALIGNED = {     /* map 62 */
    { 679, 256, 184, 0, 64, 3, 43 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD1A4[2] ALIGNED = {     /* map 63 */
    { 679, 256, 184, 0, 64, 3, 43 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD214[2] ALIGNED = {     /* map 64 */
    { 679, 256, 184, 0, 64, 3, 43 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD310[2] ALIGNED = {     /* map 65 */
    { 679, 256, 184, 0, 64, 3, 43 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FE02C[4] ALIGNED = {     /* map 66 */
    { 680, 256, 184, 0, 64, 3, 43 },
    { 682, 16, 304, 0, 64, 3, 45 },
    { 682, 32, 168, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCDEC[2] ALIGNED = {     /* map 67 */
    { 680, 256, 184, 0, 64, 3, 43 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCF58[2] ALIGNED = {     /* map 68 */
    { 680, 256, 184, 0, 64, 3, 43 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FE064[4] ALIGNED = {     /* map 69 */
    { 680, 256, 184, 0, 64, 3, 43 },
    { 682, 16, 224, 0, 64, 3, 45 },
    { 682, 480, 152, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCEB0[2] ALIGNED = {     /* map 70 */
    { 746, 260, 78, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FDA18[3] ALIGNED = {     /* map 71 */
    { 746, 312, 132, 0, 64, 3, 45 },
    { 746, 216, 212, 0, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FDA44[3] ALIGNED = {     /* map 72 */
    { 746, 416, 120, 0, 64, 3, 45 },
    { 746, 208, 208, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC748[1] ALIGNED = {     /* map 73 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCE08[2] ALIGNED = {     /* map 74 */
    { 746, 312, 84, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCE5C[2] ALIGNED = {     /* map 75 */
    { 746, 432, 212, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC898[1] ALIGNED = {     /* map 76 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC778[1] ALIGNED = {     /* map 77 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FDA9C[3] ALIGNED = {     /* map 78 */
    { 746, 536, 184, 0, 64, 3, 45 },
    { 746, 344, 280, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCD0C[2] ALIGNED = {     /* map 79 */
    { 746, 304, 88, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCF74[2] ALIGNED = {     /* map 80 */
    { 746, 368, 208, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC7D8[1] ALIGNED = {     /* map 81 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCF90[2] ALIGNED = {     /* map 82 */
    { 746, 560, 128, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCFC8[2] ALIGNED = {     /* map 83 */
    { 746, 376, 280, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FDAF4[3] ALIGNED = {     /* map 84 */
    { 746, 88, 176, 0, 64, 3, 45 },
    { 746, 472, 304, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC7E8[1] ALIGNED = {     /* map 85 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC8B8[1] ALIGNED = {     /* map 86 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD054[2] ALIGNED = {     /* map 87 */
    { 750, 32, 192, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD0A8[2] ALIGNED = {     /* map 88 */
    { 750, 80, 254, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD0C4[2] ALIGNED = {     /* map 89 */
    { 750, 536, 88, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FDB20[3] ALIGNED = {     /* map 90 */
    { 683, 552, 152, 1, 60, 3, 43 },
    { 750, 720, 140, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FDB4C[3] ALIGNED = {     /* map 91 */
    { 683, 256, 128, 0, 60, 3, 43 },
    { 750, 208, 88, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCCF0[2] ALIGNED = {     /* map 92 */
    { 750, 96, 188, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FDB78[3] ALIGNED = {     /* map 93 */
    { 683, 424, 160, 1, 60, 3, 43 },
    { 750, 176, 84, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCB58[1] ALIGNED = {     /* map 94 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FDBA4[3] ALIGNED = {     /* map 95 */
    { 749, 224, 228, 0, 64, 3, 45 },
    { 749, 680, 236, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD6AC[2] ALIGNED = {     /* map 96 */
    { 749, 432, 216, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD690[2] ALIGNED = {     /* map 97 */
    { 749, 352, 168, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FDBD0[3] ALIGNED = {     /* map 98 */
    { 749, 224, 84, 0, 64, 3, 45 },
    { 749, 336, 220, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FDBFC[3] ALIGNED = {     /* map 99 */
    { 749, 456, 120, 0, 64, 3, 45 },
    { 749, 392, 216, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FDC28[3] ALIGNED = {     /* map 100 */
    { 749, 248, 268, 0, 64, 3, 45 },
    { 749, 88, 206, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD620[2] ALIGNED = {     /* map 101 */
    { 749, 272, 292, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC818[1] ALIGNED = {     /* map 102 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD24C[2] ALIGNED = {     /* map 103 */
    { 747, 480, 212, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD5CC[2] ALIGNED = {     /* map 104 */
    { 747, 448, 162, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC838[1] ALIGNED = {     /* map 105 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD2A0[2] ALIGNED = {     /* map 106 */
    { 747, 280, 328, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD2BC[2] ALIGNED = {     /* map 107 */
    { 747, 400, 232, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FDC80[3] ALIGNED = {     /* map 108 */
    { 747, 576, 260, 0, 64, 3, 45 },
    { 747, 320, 124, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCB08[1] ALIGNED = {     /* map 109 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC968[1] ALIGNED = {     /* map 110 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FDCAC[3] ALIGNED = {     /* map 111 */
    { 750, 168, 114, 0, 64, 3, 45 },
    { 750, 328, 240, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD4EC[2] ALIGNED = {     /* map 112 */
    { 750, 392, 80, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD4D0[2] ALIGNED = {     /* map 113 */
    { 750, 128, 102, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FDCD8[3] ALIGNED = {     /* map 114 */
    { 750, 184, 240, 0, 64, 3, 45 },
    { 750, 584, 98, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FDD04[3] ALIGNED = {     /* map 115 */
    { 750, 328, 74, 0, 64, 3, 45 },
    { 750, 448, 176, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD3F0[2] ALIGNED = {     /* map 116 */
    { 750, 416, 238, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD40C[2] ALIGNED = {     /* map 117 */
    { 750, 128, 164, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FDD30[3] ALIGNED = {     /* map 118 */
    { 750, 304, 316, 0, 64, 3, 45 },
    { 750, 432, 142, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD444[2] ALIGNED = {     /* map 119 */
    { 750, 544, 84, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD47C[2] ALIGNED = {     /* map 120 */
    { 750, 376, 192, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC988[1] ALIGNED = {     /* map 121 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FE10C[4] ALIGNED = {     /* map 122 */
    { 746, 32, 236, 0, 64, 3, 45 },
    { 746, 96, 28, 0, 64, 3, 45 },
    { 746, 448, 76, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FE144[4] ALIGNED = {     /* map 123 */
    { 746, 224, 356, 0, 64, 3, 45 },
    { 746, 464, 332, 0, 64, 3, 45 },
    { 746, 528, 60, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FE1B4[4] ALIGNED = {     /* map 124 */
    { 746, 88, 328, 0, 64, 3, 45 },
    { 746, 696, 336, 0, 64, 3, 45 },
    { 746, 568, 72, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FDDB4[3] ALIGNED = {     /* map 125 */
    { 746, 56, 192, 0, 64, 3, 45 },
    { 746, 464, 332, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FDDE0[3] ALIGNED = {     /* map 126 */
    { 746, 32, 132, 0, 64, 3, 45 },
    { 746, 704, 324, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD578[2] ALIGNED = {     /* map 127 */
    { 746, 600, 320, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FE1EC[4] ALIGNED = {     /* map 128 */
    { 746, 56, 344, 0, 64, 3, 45 },
    { 746, 72, 56, 0, 64, 3, 45 },
    { 746, 696, 48, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FE3A4[5] ALIGNED = {     /* map 129 */
    { 746, 192, 212, 0, 64, 3, 45 },
    { 746, 320, 148, 0, 64, 3, 45 },
    { 746, 32, 132, 0, 64, 3, 45 },
    { 746, 160, 68, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC9A8[1] ALIGNED = {     /* map 130 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCAB8[1] ALIGNED = {     /* map 131 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCAA8[1] ALIGNED = {     /* map 132 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC9B8[1] ALIGNED = {     /* map 133 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC868[1] ALIGNED = {     /* map 134 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC8F8[1] ALIGNED = {     /* map 135 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCB48[1] ALIGNED = {     /* map 136 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC8E8[1] ALIGNED = {     /* map 137 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC8D8[1] ALIGNED = {     /* map 138 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC7B8[1] ALIGNED = {     /* map 139 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCB28[1] ALIGNED = {     /* map 140 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCB68[2] ALIGNED = {     /* map 141 */
    { 750, 344, 198, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD72C[3] ALIGNED = {     /* map 142 */
    { 750, 310, 228, 0, 64, 3, 45 },
    { 750, 720, 188, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCC9C[2] ALIGNED = {     /* map 143 */
    { 750, 400, 196, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD784[3] ALIGNED = {     /* map 144 */
    { 750, 376, 472, 0, 64, 3, 45 },
    { 750, 216, 376, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD150[2] ALIGNED = {     /* map 145 */
    { 750, 232, 174, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC858[1] ALIGNED = {     /* map 146 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD7B0[3] ALIGNED = {     /* map 147 */
    { 750, 552, 64, 0, 64, 3, 45 },
    { 750, 504, 296, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD7DC[3] ALIGNED = {     /* map 148 */
    { 750, 56, 240, 0, 64, 3, 45 },
    { 750, 226, 69, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCC2C[2] ALIGNED = {     /* map 149 */
    { 750, 288, 210, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCB38[1] ALIGNED = {     /* map 150 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCAE8[1] ALIGNED = {     /* map 151 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD834[3] ALIGNED = {     /* map 152 */
    { 750, 328, 232, 0, 64, 3, 45 },
    { 750, 600, 192, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD070[2] ALIGNED = {     /* map 153 */
    { 750, 400, 212, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCFAC[2] ALIGNED = {     /* map 154 */
    { 750, 400, 188, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCB84[2] ALIGNED = {     /* map 155 */
    { 750, 520, 128, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCC80[2] ALIGNED = {     /* map 156 */
    { 750, 392, 344, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD8B8[3] ALIGNED = {     /* map 157 */
    { 750, 128, 182, 0, 64, 3, 45 },
    { 750, 344, 234, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD910[3] ALIGNED = {     /* map 158 */
    { 750, 184, 160, 0, 64, 3, 45 },
    { 750, 504, 260, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCD44[2] ALIGNED = {     /* map 159 */
    { 750, 296, 76, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD93C[3] ALIGNED = {     /* map 160 */
    { 750, 432, 354, 0, 64, 3, 45 },
    { 750, 496, 163, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC978[1] ALIGNED = {     /* map 161 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC908[1] ALIGNED = {     /* map 162 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCD98[2] ALIGNED = {     /* map 163 */
    { 750, 376, 304, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD9C0[3] ALIGNED = {     /* map 164 */
    { 750, 186, 160, 0, 64, 3, 45 },
    { 750, 704, 314, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD9EC[3] ALIGNED = {     /* map 165 */
    { 750, 64, 196, 0, 64, 3, 45 },
    { 750, 560, 52, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCF04[2] ALIGNED = {     /* map 166 */
    { 750, 616, 24, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCEE8[2] ALIGNED = {     /* map 167 */
    { 750, 656, 124, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCA38[1] ALIGNED = {     /* map 168 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FE09C[4] ALIGNED = {     /* map 169 */
    { 750, 464, 28, 0, 64, 3, 45 },
    { 750, 448, 244, 0, 64, 3, 45 },
    { 750, 704, 308, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC928[1] ALIGNED = {     /* map 170 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FDA70[3] ALIGNED = {     /* map 171 */
    { 750, 368, 148, 0, 64, 3, 45 },
    { 750, 496, 212, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCA48[1] ALIGNED = {     /* map 172 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCA58[1] ALIGNED = {     /* map 173 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCA18[1] ALIGNED = {     /* map 174 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCA08[1] ALIGNED = {     /* map 175 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC9F8[1] ALIGNED = {     /* map 176 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCA68[1] ALIGNED = {     /* map 177 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC878[1] ALIGNED = {     /* map 178 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC9E8[1] ALIGNED = {     /* map 179 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCA28[1] ALIGNED = {     /* map 180 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC938[1] ALIGNED = {     /* map 181 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD1C0[2] ALIGNED = {     /* map 182 */
    { 748, 176, 140, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD1DC[2] ALIGNED = {     /* map 183 */
    { 748, 176, 200, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD63C[2] ALIGNED = {     /* map 184 */
    { 748, 384, 192, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD268[2] ALIGNED = {     /* map 185 */
    { 748, 256, 256, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD284[2] ALIGNED = {     /* map 186 */
    { 748, 608, 76, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD2D8[2] ALIGNED = {     /* map 187 */
    { 748, 304, 296, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD55C[2] ALIGNED = {     /* map 188 */
    { 748, 288, 208, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD348[2] ALIGNED = {     /* map 189 */
    { 748, 144, 136, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD380[2] ALIGNED = {     /* map 190 */
    { 748, 464, 240, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD3B8[2] ALIGNED = {     /* map 191 */
    { 748, 240, 328, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD428[2] ALIGNED = {     /* map 192 */
    { 748, 480, 326, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC848[1] ALIGNED = {     /* map 193 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC808[1] ALIGNED = {     /* map 194 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FE17C[4] ALIGNED = {     /* map 195 */
    { 747, 576, 76, 0, 64, 3, 45 },
    { 766, 208, 136, 0, 68, 3, 44 },
    { 766, 256, 256, 0, 68, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FE314[5] ALIGNED = {     /* map 196 */
    { 747, 176, 172, 0, 64, 3, 45 },
    { 766, 192, 216, 0, 68, 3, 44 },
    { 766, 336, 96, 0, 68, 3, 44 },
    { 766, 528, 160, 0, 68, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FE35C[5] ALIGNED = {     /* map 197 */
    { 747, 336, 76, 0, 64, 3, 45 },
    { 766, 240, 224, 0, 68, 3, 44 },
    { 766, 416, 136, 0, 68, 3, 44 },
    { 766, 432, 272, 0, 68, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FE3EC[5] ALIGNED = {     /* map 198 */
    { 747, 432, 84, 0, 64, 3, 45 },
    { 766, 128, 160, 0, 68, 3, 44 },
    { 766, 240, 264, 0, 68, 3, 44 },
    { 766, 528, 232, 0, 68, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FE434[5] ALIGNED = {     /* map 199 */
    { 747, 224, 68, 0, 64, 3, 45 },
    { 766, 192, 264, 0, 68, 3, 44 },
    { 766, 288, 104, 0, 68, 3, 44 },
    { 766, 528, 112, 0, 68, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FE47C[5] ALIGNED = {     /* map 200 */
    { 747, 224, 76, 0, 64, 3, 45 },
    { 766, 192, 144, 0, 68, 3, 44 },
    { 766, 432, 232, 0, 68, 3, 44 },
    { 766, 496, 120, 0, 68, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FDE90[3] ALIGNED = {     /* map 201 */
    { 766, 208, 264, 0, 68, 3, 44 },
    { 766, 576, 288, 0, 68, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FE294[4] ALIGNED = {     /* map 202 */
    { 747, 320, 44, 0, 64, 3, 45 },
    { 766, 224, 96, 0, 68, 3, 44 },
    { 766, 304, 248, 0, 68, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FDEBC[3] ALIGNED = {     /* map 203 */
    { 747, 448, 92, 0, 64, 3, 45 },
    { 766, 176, 216, 0, 68, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC8A8[1] ALIGNED = {     /* map 204 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCBA0[2] ALIGNED = {     /* map 205 */
    { 750, 704, 372, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCC10[2] ALIGNED = {     /* map 206 */
    { 750, 128, 212, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCBF4[2] ALIGNED = {     /* map 207 */
    { 750, 416, 88, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD0FC[2] ALIGNED = {     /* map 208 */
    { 750, 576, 56, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD4B4[2] ALIGNED = {     /* map 209 */
    { 750, 192, 56, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD08C[2] ALIGNED = {     /* map 210 */
    { 750, 672, 216, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCCD4[2] ALIGNED = {     /* map 211 */
    { 750, 720, 240, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCE94[2] ALIGNED = {     /* map 212 */
    { 750, 336, 348, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD594[2] ALIGNED = {     /* map 213 */
    { 750, 64, 308, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD6C8[2] ALIGNED = {     /* map 214 */
    { 750, 80, 76, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCD7C[2] ALIGNED = {     /* map 215 */
    { 750, 528, 144, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCF3C[2] ALIGNED = {     /* map 216 */
    { 749, 488, 328, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCA88[1] ALIGNED = {     /* map 217 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCE24[2] ALIGNED = {     /* map 218 */
    { 750, 80, 236, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCE78[2] ALIGNED = {     /* map 219 */
    { 750, 448, 194, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCF20[2] ALIGNED = {     /* map 220 */
    { 750, 608, 180, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD000[2] ALIGNED = {     /* map 221 */
    { 750, 192, 140, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD038[2] ALIGNED = {     /* map 222 */
    { 750, 216, 236, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD0E0[2] ALIGNED = {     /* map 223 */
    { 750, 264, 228, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD188[2] ALIGNED = {     /* map 224 */
    { 750, 128, 148, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD674[2] ALIGNED = {     /* map 225 */
    { 750, 176, 260, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD230[2] ALIGNED = {     /* map 226 */
    { 750, 400, 84, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FDC54[3] ALIGNED = {     /* map 227 */
    { 750, 128, 148, 0, 64, 3, 45 },
    { 750, 352, 166, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD364[2] ALIGNED = {     /* map 228 */
    { 750, 544, 68, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD39C[2] ALIGNED = {     /* map 229 */
    { 750, 272, 252, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FDD5C[3] ALIGNED = {     /* map 230 */
    { 750, 96, 92, 0, 64, 3, 45 },
    { 750, 384, 268, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCAD8[1] ALIGNED = {     /* map 231 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD540[2] ALIGNED = {     /* map 232 */
    { 746, 448, 292, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FDE38[3] ALIGNED = {     /* map 233 */
    { 746, 72, 272, 0, 64, 3, 45 },
    { 746, 168, 160, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD5B0[2] ALIGNED = {     /* map 234 */
    { 746, 368, 100, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FDEE8[3] ALIGNED = {     /* map 235 */
    { 746, 288, 266, 0, 64, 3, 45 },
    { 746, 512, 252, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD700[3] ALIGNED = {     /* map 236 */
    { 746, 320, 244, 0, 64, 3, 45 },
    { 746, 464, 348, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCC64[2] ALIGNED = {     /* map 237 */
    { 746, 632, 156, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCC48[2] ALIGNED = {     /* map 238 */
    { 746, 544, 76, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCCB8[2] ALIGNED = {     /* map 239 */
    { 746, 448, 156, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD01C[2] ALIGNED = {     /* map 240 */
    { 748, 280, 200, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCDB4[2] ALIGNED = {     /* map 241 */
    { 748, 384, 60, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCDD0[2] ALIGNED = {     /* map 242 */
    { 748, 512, 68, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCECC[2] ALIGNED = {     /* map 243 */
    { 748, 48, 204, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FDAC8[3] ALIGNED = {     /* map 244 */
    { 749, 216, 244, 0, 64, 3, 45 },
    { 749, 392, 304, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD118[2] ALIGNED = {     /* map 245 */
    { 749, 328, 116, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD1F8[2] ALIGNED = {     /* map 246 */
    { 749, 624, 200, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD2F4[2] ALIGNED = {     /* map 247 */
    { 749, 352, 316, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCAF8[1] ALIGNED = {     /* map 248 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD498[2] ALIGNED = {     /* map 249 */
    { 748, 352, 242, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FDE0C[3] ALIGNED = {     /* map 250 */
    { 748, 240, 124, 0, 64, 3, 45 },
    { 748, 416, 324, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD604[2] ALIGNED = {     /* map 251 */
    { 748, 336, 156, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD16C[2] ALIGNED = {     /* map 252 */
    { 749, 480, 276, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD88C[3] ALIGNED = {     /* map 253 */
    { 748, 240, 180, 0, 64, 3, 45 },
    { 748, 272, 356, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD8E4[3] ALIGNED = {     /* map 254 */
    { 748, 184, 136, 0, 64, 3, 45 },
    { 748, 520, 176, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCA78[1] ALIGNED = {     /* map 255 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC7C8[1] ALIGNED = {     /* map 256 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FE0D4[4] ALIGNED = {     /* map 257 */
    { 747, 314, 230, 0, 64, 3, 45 },
    { 749, 208, 124, 0, 64, 3, 44 },
    { 749, 544, 242, 0, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FDD88[3] ALIGNED = {     /* map 258 */
    { 749, 256, 300, 0, 64, 3, 45 },
    { 749, 612, 182, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD5E8[2] ALIGNED = {     /* map 259 */
    { 749, 432, 332, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FCB18[1] ALIGNED = {     /* map 260 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FD968[3] ALIGNED = {     /* map 261 */
    { 747, 528, 348, 0, 64, 3, 45 },
    { 749, 304, 204, 0, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC958[1] ALIGNED = {     /* map 262 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC7F8[1] ALIGNED = {     /* map 263 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn D_020FC918[1] ALIGNED = {     /* map 264 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};

/* 0x0211D54C: the list of each map, read by ov00 02200808 and 022009DC */
const MapSpawn *D_0211D54C[265] = {
    D_020FCAC8, D_020FC7A8, D_020FDE64, D_020FC888, D_020FE224, D_020FC9C8, D_020FE25C, D_020FC788, D_020FC9D8, D_020FC8C8,
    D_020FE668, D_020FD994, D_020FE914, D_020FE984, D_020FE6BC, D_020FE720, D_020FDF14, D_020FE4C4, D_020FE518, D_020FD758,
    D_020FE9F4, D_020FEA64, D_020FCE40, D_020FC998, D_020FCBD8, D_020FC758, D_020FDF4C, D_020FCA98, D_020FDF84, D_020FC828,
    D_020FC768, D_020FC798, D_020FE56C, D_020FD808, D_020FEAD4, D_020FEB44, D_020FE784, D_020FE7E8, D_020FDFBC, D_020FE5C0,
    D_020FE614, D_020FD860, D_020FEBB4, D_020FEC24, D_020FCBBC, D_020FE84C, D_020FED04, D_020FD658, D_020FE2CC, D_020FCFE4,
    D_020FCD28, D_020FC948, D_020FDFF4, D_020FD460, D_020FD508, D_020FCD60, D_020FD32C, D_020FEC94, D_020FD3D4, D_020FD524,
    D_020FD6E4, D_020FE8B0, D_020FD134, D_020FD1A4, D_020FD214, D_020FD310, D_020FE02C, D_020FCDEC, D_020FCF58, D_020FE064,
    D_020FCEB0, D_020FDA18, D_020FDA44, D_020FC748, D_020FCE08, D_020FCE5C, D_020FC898, D_020FC778, D_020FDA9C, D_020FCD0C,
    D_020FCF74, D_020FC7D8, D_020FCF90, D_020FCFC8, D_020FDAF4, D_020FC7E8, D_020FC8B8, D_020FD054, D_020FD0A8, D_020FD0C4,
    D_020FDB20, D_020FDB4C, D_020FCCF0, D_020FDB78, D_020FCB58, D_020FDBA4, D_020FD6AC, D_020FD690, D_020FDBD0, D_020FDBFC,
    D_020FDC28, D_020FD620, D_020FC818, D_020FD24C, D_020FD5CC, D_020FC838, D_020FD2A0, D_020FD2BC, D_020FDC80, D_020FCB08,
    D_020FC968, D_020FDCAC, D_020FD4EC, D_020FD4D0, D_020FDCD8, D_020FDD04, D_020FD3F0, D_020FD40C, D_020FDD30, D_020FD444,
    D_020FD47C, D_020FC988, D_020FE10C, D_020FE144, D_020FE1B4, D_020FDDB4, D_020FDDE0, D_020FD578, D_020FE1EC, D_020FE3A4,
    D_020FC9A8, D_020FCAB8, D_020FCAA8, D_020FC9B8, D_020FC868, D_020FC8F8, D_020FCB48, D_020FC8E8, D_020FC8D8, D_020FC7B8,
    D_020FCB28, D_020FCB68, D_020FD72C, D_020FCC9C, D_020FD784, D_020FD150, D_020FC858, D_020FD7B0, D_020FD7DC, D_020FCC2C,
    D_020FCB38, D_020FCAE8, D_020FD834, D_020FD070, D_020FCFAC, D_020FCB84, D_020FCC80, D_020FD8B8, D_020FD910, D_020FCD44,
    D_020FD93C, D_020FC978, D_020FC908, D_020FCD98, D_020FD9C0, D_020FD9EC, D_020FCF04, D_020FCEE8, D_020FCA38, D_020FE09C,
    D_020FC928, D_020FDA70, D_020FCA48, D_020FCA58, D_020FCA18, D_020FCA08, D_020FC9F8, D_020FCA68, D_020FC878, D_020FC9E8,
    D_020FCA28, D_020FC938, D_020FD1C0, D_020FD1DC, D_020FD63C, D_020FD268, D_020FD284, D_020FD2D8, D_020FD55C, D_020FD348,
    D_020FD380, D_020FD3B8, D_020FD428, D_020FC848, D_020FC808, D_020FE17C, D_020FE314, D_020FE35C, D_020FE3EC, D_020FE434,
    D_020FE47C, D_020FDE90, D_020FE294, D_020FDEBC, D_020FC8A8, D_020FCBA0, D_020FCC10, D_020FCBF4, D_020FD0FC, D_020FD4B4,
    D_020FD08C, D_020FCCD4, D_020FCE94, D_020FD594, D_020FD6C8, D_020FCD7C, D_020FCF3C, D_020FCA88, D_020FCE24, D_020FCE78,
    D_020FCF20, D_020FD000, D_020FD038, D_020FD0E0, D_020FD188, D_020FD674, D_020FD230, D_020FDC54, D_020FD364, D_020FD39C,
    D_020FDD5C, D_020FCAD8, D_020FD540, D_020FDE38, D_020FD5B0, D_020FDEE8, D_020FD700, D_020FCC64, D_020FCC48, D_020FCCB8,
    D_020FD01C, D_020FCDB4, D_020FCDD0, D_020FCECC, D_020FDAC8, D_020FD118, D_020FD1F8, D_020FD2F4, D_020FCAF8, D_020FD498,
    D_020FDE0C, D_020FD604, D_020FD16C, D_020FD88C, D_020FD8E4, D_020FCA78, D_020FC7C8, D_020FE0D4, D_020FDD88, D_020FD5E8,
    D_020FCB18, D_020FD968, D_020FC958, D_020FC7F8, D_020FC918,
};

/* 0x020FEDD8: graphics of each character: image, frames, the number of the row, mask (0xffff = none). The users reach each column through
 * an address of its own (D_020FEDDA, DC, DE in globals_b.h). */
const Row8 D_020FEDD8[906] = {
    { 0, 0, 0, 65535 },
    { 1, 1, 1, 65535 },
    { 2, 2, 2, 65535 },
    { 3, 3, 3, 65535 },
    { 4, 4, 4, 65535 },
    { 5, 5, 5, 65535 },
    { 6, 6, 6, 65535 },
    { 7, 7, 7, 65535 },
    { 8, 8, 8, 65535 },
    { 9, 9, 9, 65535 },
    { 10, 10, 10, 65535 },
    { 11, 11, 11, 65535 },
    { 12, 12, 12, 65535 },
    { 13, 13, 13, 65535 },
    { 14, 14, 14, 65535 },
    { 15, 15, 15, 65535 },
    { 16, 16, 16, 65535 },
    { 17, 17, 17, 65535 },
    { 18, 18, 18, 65535 },
    { 19, 19, 19, 65535 },
    { 20, 20, 20, 65535 },
    { 21, 21, 21, 65535 },
    { 22, 22, 22, 65535 },
    { 23, 23, 23, 65535 },
    { 24, 24, 24, 65535 },
    { 25, 25, 25, 65535 },
    { 26, 26, 26, 65535 },
    { 27, 27, 27, 65535 },
    { 28, 28, 28, 65535 },
    { 29, 29, 29, 65535 },
    { 30, 30, 30, 65535 },
    { 31, 31, 31, 65535 },
    { 32, 32, 32, 65535 },
    { 33, 33, 33, 65535 },
    { 34, 34, 34, 65535 },
    { 35, 35, 35, 65535 },
    { 36, 36, 36, 65535 },
    { 37, 37, 37, 65535 },
    { 38, 38, 38, 65535 },
    { 39, 39, 39, 65535 },
    { 40, 40, 40, 65535 },
    { 41, 41, 41, 65535 },
    { 42, 42, 42, 65535 },
    { 43, 43, 43, 65535 },
    { 44, 44, 44, 65535 },
    { 45, 45, 45, 65535 },
    { 46, 46, 46, 65535 },
    { 47, 47, 47, 65535 },
    { 48, 48, 48, 65535 },
    { 49, 49, 49, 65535 },
    { 50, 50, 50, 65535 },
    { 51, 51, 51, 65535 },
    { 52, 52, 52, 65535 },
    { 53, 53, 53, 65535 },
    { 54, 54, 54, 65535 },
    { 55, 55, 55, 65535 },
    { 56, 56, 56, 65535 },
    { 57, 57, 57, 65535 },
    { 58, 58, 58, 65535 },
    { 59, 59, 59, 65535 },
    { 60, 60, 60, 65535 },
    { 61, 61, 61, 65535 },
    { 62, 62, 62, 65535 },
    { 63, 63, 63, 65535 },
    { 64, 64, 64, 65535 },
    { 65, 65, 65, 65535 },
    { 66, 66, 66, 65535 },
    { 67, 67, 67, 65535 },
    { 68, 68, 68, 65535 },
    { 69, 69, 69, 65535 },
    { 70, 70, 70, 65535 },
    { 71, 71, 71, 65535 },
    { 72, 72, 72, 65535 },
    { 73, 73, 73, 65535 },
    { 74, 74, 74, 65535 },
    { 75, 75, 75, 65535 },
    { 76, 76, 76, 65535 },
    { 77, 77, 77, 65535 },
    { 78, 78, 78, 65535 },
    { 79, 79, 79, 65535 },
    { 80, 80, 80, 65535 },
    { 81, 81, 81, 65535 },
    { 82, 82, 82, 65535 },
    { 83, 83, 83, 65535 },
    { 84, 84, 84, 65535 },
    { 85, 85, 85, 65535 },
    { 86, 86, 86, 65535 },
    { 87, 87, 87, 65535 },
    { 88, 88, 88, 65535 },
    { 89, 89, 89, 65535 },
    { 90, 90, 90, 65535 },
    { 91, 91, 91, 65535 },
    { 92, 92, 92, 65535 },
    { 93, 93, 93, 65535 },
    { 94, 94, 94, 65535 },
    { 95, 95, 95, 65535 },
    { 96, 96, 96, 65535 },
    { 97, 97, 97, 65535 },
    { 98, 98, 98, 65535 },
    { 99, 99, 99, 65535 },
    { 100, 100, 100, 65535 },
    { 101, 101, 101, 65535 },
    { 102, 102, 102, 65535 },
    { 103, 103, 103, 65535 },
    { 104, 104, 104, 65535 },
    { 105, 105, 105, 65535 },
    { 106, 106, 106, 65535 },
    { 107, 107, 107, 65535 },
    { 108, 108, 108, 65535 },
    { 109, 109, 109, 65535 },
    { 110, 110, 110, 65535 },
    { 111, 111, 111, 65535 },
    { 112, 112, 112, 65535 },
    { 113, 113, 113, 65535 },
    { 114, 114, 114, 65535 },
    { 115, 115, 115, 65535 },
    { 116, 116, 116, 65535 },
    { 117, 117, 117, 65535 },
    { 118, 118, 118, 65535 },
    { 119, 119, 119, 65535 },
    { 120, 120, 120, 65535 },
    { 121, 121, 121, 65535 },
    { 122, 122, 122, 65535 },
    { 123, 123, 123, 65535 },
    { 124, 124, 124, 65535 },
    { 125, 125, 125, 65535 },
    { 126, 126, 126, 65535 },
    { 127, 127, 127, 65535 },
    { 128, 128, 128, 65535 },
    { 129, 129, 129, 65535 },
    { 130, 130, 130, 65535 },
    { 131, 131, 131, 65535 },
    { 132, 132, 132, 65535 },
    { 133, 133, 133, 65535 },
    { 134, 134, 134, 65535 },
    { 135, 135, 135, 65535 },
    { 136, 136, 136, 65535 },
    { 137, 137, 137, 65535 },
    { 138, 138, 138, 65535 },
    { 139, 139, 139, 65535 },
    { 140, 140, 140, 65535 },
    { 141, 141, 141, 65535 },
    { 142, 142, 142, 65535 },
    { 143, 143, 143, 65535 },
    { 144, 144, 144, 65535 },
    { 145, 145, 145, 65535 },
    { 146, 146, 146, 65535 },
    { 147, 147, 147, 65535 },
    { 148, 148, 148, 65535 },
    { 149, 149, 149, 65535 },
    { 150, 150, 150, 65535 },
    { 151, 151, 151, 65535 },
    { 152, 152, 152, 65535 },
    { 153, 153, 153, 65535 },
    { 154, 154, 154, 65535 },
    { 155, 155, 155, 65535 },
    { 156, 156, 156, 65535 },
    { 157, 157, 157, 65535 },
    { 158, 158, 158, 65535 },
    { 159, 159, 159, 65535 },
    { 160, 160, 160, 65535 },
    { 161, 161, 161, 65535 },
    { 162, 162, 162, 65535 },
    { 163, 163, 163, 65535 },
    { 164, 164, 164, 65535 },
    { 165, 165, 165, 65535 },
    { 166, 166, 166, 65535 },
    { 167, 167, 167, 65535 },
    { 168, 168, 168, 65535 },
    { 169, 169, 169, 65535 },
    { 170, 170, 170, 65535 },
    { 171, 171, 171, 65535 },
    { 172, 172, 172, 65535 },
    { 173, 173, 173, 65535 },
    { 174, 174, 174, 65535 },
    { 175, 175, 175, 65535 },
    { 176, 176, 176, 65535 },
    { 177, 177, 177, 65535 },
    { 178, 178, 178, 65535 },
    { 179, 179, 179, 65535 },
    { 180, 180, 180, 65535 },
    { 181, 181, 181, 65535 },
    { 182, 182, 182, 65535 },
    { 183, 183, 183, 65535 },
    { 184, 184, 184, 65535 },
    { 185, 185, 185, 65535 },
    { 186, 186, 186, 65535 },
    { 187, 187, 187, 65535 },
    { 188, 188, 188, 65535 },
    { 189, 189, 189, 65535 },
    { 190, 190, 190, 65535 },
    { 191, 191, 191, 65535 },
    { 192, 192, 192, 65535 },
    { 193, 193, 193, 65535 },
    { 194, 194, 194, 65535 },
    { 195, 195, 195, 65535 },
    { 196, 196, 196, 65535 },
    { 197, 197, 197, 65535 },
    { 198, 198, 198, 65535 },
    { 199, 199, 199, 65535 },
    { 200, 200, 200, 65535 },
    { 201, 201, 201, 65535 },
    { 202, 202, 202, 65535 },
    { 203, 203, 203, 65535 },
    { 204, 204, 204, 65535 },
    { 205, 205, 205, 65535 },
    { 206, 206, 206, 65535 },
    { 207, 207, 207, 65535 },
    { 208, 208, 208, 65535 },
    { 209, 209, 209, 65535 },
    { 210, 210, 210, 65535 },
    { 211, 211, 211, 65535 },
    { 212, 212, 212, 65535 },
    { 213, 213, 213, 65535 },
    { 214, 214, 214, 65535 },
    { 215, 215, 215, 65535 },
    { 216, 216, 216, 65535 },
    { 217, 217, 217, 65535 },
    { 218, 218, 218, 65535 },
    { 219, 219, 219, 65535 },
    { 220, 220, 220, 65535 },
    { 221, 221, 221, 65535 },
    { 222, 222, 222, 65535 },
    { 223, 223, 223, 65535 },
    { 224, 224, 224, 65535 },
    { 225, 225, 225, 65535 },
    { 226, 226, 226, 65535 },
    { 227, 227, 227, 65535 },
    { 228, 228, 228, 65535 },
    { 229, 229, 229, 65535 },
    { 230, 230, 230, 65535 },
    { 231, 231, 231, 65535 },
    { 232, 232, 232, 65535 },
    { 233, 233, 233, 65535 },
    { 234, 234, 234, 65535 },
    { 235, 235, 235, 65535 },
    { 236, 236, 236, 65535 },
    { 237, 237, 237, 65535 },
    { 238, 238, 238, 65535 },
    { 239, 239, 239, 65535 },
    { 240, 240, 240, 65535 },
    { 241, 241, 241, 65535 },
    { 242, 242, 242, 65535 },
    { 243, 243, 243, 65535 },
    { 244, 244, 244, 65535 },
    { 245, 245, 245, 65535 },
    { 246, 246, 246, 65535 },
    { 247, 247, 247, 65535 },
    { 248, 248, 248, 65535 },
    { 249, 249, 249, 65535 },
    { 250, 250, 250, 65535 },
    { 251, 251, 251, 65535 },
    { 252, 252, 252, 65535 },
    { 253, 253, 253, 65535 },
    { 254, 254, 254, 65535 },
    { 255, 255, 255, 65535 },
    { 256, 256, 256, 65535 },
    { 257, 257, 257, 65535 },
    { 258, 258, 258, 65535 },
    { 259, 259, 259, 65535 },
    { 260, 260, 260, 65535 },
    { 261, 261, 261, 65535 },
    { 262, 262, 262, 65535 },
    { 263, 263, 263, 65535 },
    { 264, 264, 264, 65535 },
    { 265, 265, 265, 65535 },
    { 266, 266, 266, 65535 },
    { 267, 267, 267, 65535 },
    { 268, 268, 268, 65535 },
    { 269, 269, 269, 65535 },
    { 270, 270, 270, 65535 },
    { 271, 271, 271, 65535 },
    { 272, 272, 272, 65535 },
    { 273, 273, 273, 65535 },
    { 274, 274, 274, 65535 },
    { 275, 275, 275, 65535 },
    { 276, 276, 276, 65535 },
    { 277, 277, 277, 65535 },
    { 278, 278, 278, 65535 },
    { 279, 279, 279, 65535 },
    { 280, 280, 280, 65535 },
    { 281, 281, 281, 65535 },
    { 282, 282, 282, 65535 },
    { 283, 283, 283, 65535 },
    { 284, 284, 284, 65535 },
    { 285, 285, 285, 65535 },
    { 286, 286, 286, 65535 },
    { 287, 287, 287, 65535 },
    { 288, 288, 288, 65535 },
    { 289, 289, 289, 65535 },
    { 290, 290, 290, 65535 },
    { 291, 291, 291, 65535 },
    { 292, 292, 292, 65535 },
    { 293, 293, 293, 65535 },
    { 294, 294, 294, 65535 },
    { 295, 295, 295, 65535 },
    { 296, 296, 296, 65535 },
    { 297, 297, 297, 65535 },
    { 298, 298, 298, 65535 },
    { 299, 299, 299, 65535 },
    { 300, 300, 300, 65535 },
    { 301, 301, 301, 65535 },
    { 302, 302, 302, 65535 },
    { 303, 303, 303, 65535 },
    { 304, 304, 304, 65535 },
    { 305, 305, 305, 65535 },
    { 306, 306, 306, 65535 },
    { 307, 307, 307, 65535 },
    { 308, 308, 308, 65535 },
    { 309, 309, 309, 65535 },
    { 310, 310, 310, 65535 },
    { 311, 311, 311, 65535 },
    { 312, 312, 312, 65535 },
    { 313, 313, 313, 65535 },
    { 314, 314, 314, 65535 },
    { 315, 315, 315, 65535 },
    { 316, 316, 316, 65535 },
    { 317, 317, 317, 65535 },
    { 318, 318, 318, 65535 },
    { 319, 319, 319, 65535 },
    { 320, 320, 320, 65535 },
    { 321, 321, 321, 65535 },
    { 322, 322, 322, 65535 },
    { 323, 323, 323, 65535 },
    { 324, 324, 324, 65535 },
    { 325, 325, 325, 65535 },
    { 326, 326, 326, 65535 },
    { 327, 327, 327, 65535 },
    { 328, 328, 328, 65535 },
    { 329, 329, 329, 65535 },
    { 330, 330, 330, 65535 },
    { 331, 331, 331, 65535 },
    { 332, 332, 332, 65535 },
    { 333, 333, 333, 65535 },
    { 334, 334, 334, 65535 },
    { 335, 335, 335, 65535 },
    { 336, 336, 336, 65535 },
    { 337, 337, 337, 65535 },
    { 338, 338, 338, 65535 },
    { 339, 339, 339, 65535 },
    { 340, 340, 340, 65535 },
    { 341, 341, 341, 65535 },
    { 342, 342, 342, 65535 },
    { 343, 343, 343, 65535 },
    { 344, 344, 344, 65535 },
    { 345, 345, 345, 65535 },
    { 346, 346, 346, 65535 },
    { 347, 347, 347, 65535 },
    { 348, 348, 348, 65535 },
    { 349, 349, 349, 65535 },
    { 350, 350, 350, 65535 },
    { 351, 351, 351, 65535 },
    { 352, 352, 352, 65535 },
    { 353, 353, 353, 65535 },
    { 354, 354, 354, 65535 },
    { 355, 355, 355, 65535 },
    { 356, 356, 356, 65535 },
    { 357, 357, 357, 65535 },
    { 358, 358, 358, 65535 },
    { 359, 359, 359, 65535 },
    { 360, 360, 360, 65535 },
    { 361, 361, 361, 65535 },
    { 362, 362, 362, 65535 },
    { 363, 363, 363, 65535 },
    { 364, 364, 364, 65535 },
    { 365, 365, 365, 65535 },
    { 366, 366, 366, 65535 },
    { 367, 367, 367, 65535 },
    { 368, 368, 368, 65535 },
    { 369, 369, 369, 65535 },
    { 370, 370, 370, 65535 },
    { 371, 371, 371, 65535 },
    { 372, 372, 372, 65535 },
    { 373, 373, 373, 65535 },
    { 374, 374, 374, 65535 },
    { 375, 375, 375, 65535 },
    { 376, 376, 376, 65535 },
    { 377, 377, 377, 65535 },
    { 378, 378, 378, 65535 },
    { 379, 379, 379, 65535 },
    { 380, 380, 380, 65535 },
    { 381, 381, 381, 65535 },
    { 382, 382, 382, 65535 },
    { 383, 383, 383, 65535 },
    { 384, 384, 384, 65535 },
    { 385, 385, 385, 65535 },
    { 386, 386, 386, 65535 },
    { 387, 387, 387, 65535 },
    { 388, 388, 388, 65535 },
    { 389, 389, 389, 65535 },
    { 390, 390, 390, 65535 },
    { 391, 391, 391, 65535 },
    { 392, 392, 392, 65535 },
    { 393, 393, 393, 65535 },
    { 394, 394, 394, 65535 },
    { 395, 395, 395, 65535 },
    { 396, 396, 396, 65535 },
    { 397, 397, 397, 65535 },
    { 398, 398, 398, 65535 },
    { 399, 399, 399, 65535 },
    { 400, 400, 400, 65535 },
    { 401, 401, 401, 65535 },
    { 402, 402, 402, 65535 },
    { 403, 403, 403, 65535 },
    { 404, 404, 404, 65535 },
    { 405, 405, 405, 65535 },
    { 406, 406, 406, 65535 },
    { 407, 407, 407, 65535 },
    { 408, 408, 408, 65535 },
    { 409, 409, 409, 65535 },
    { 410, 410, 410, 65535 },
    { 411, 411, 411, 65535 },
    { 412, 412, 412, 65535 },
    { 413, 413, 413, 65535 },
    { 414, 414, 414, 65535 },
    { 415, 415, 415, 65535 },
    { 416, 416, 416, 65535 },
    { 417, 417, 417, 65535 },
    { 418, 418, 418, 65535 },
    { 419, 419, 419, 65535 },
    { 420, 420, 420, 65535 },
    { 421, 421, 421, 65535 },
    { 422, 422, 422, 65535 },
    { 423, 423, 423, 65535 },
    { 424, 424, 424, 65535 },
    { 425, 425, 425, 65535 },
    { 426, 426, 426, 65535 },
    { 427, 427, 427, 65535 },
    { 428, 428, 428, 65535 },
    { 429, 429, 429, 65535 },
    { 430, 430, 430, 65535 },
    { 431, 431, 431, 65535 },
    { 432, 432, 432, 65535 },
    { 433, 433, 433, 65535 },
    { 434, 434, 434, 65535 },
    { 435, 435, 435, 65535 },
    { 436, 436, 436, 65535 },
    { 437, 437, 437, 65535 },
    { 438, 438, 438, 65535 },
    { 439, 439, 439, 65535 },
    { 440, 440, 440, 65535 },
    { 441, 441, 441, 65535 },
    { 442, 442, 442, 65535 },
    { 443, 443, 443, 65535 },
    { 444, 444, 444, 65535 },
    { 445, 445, 445, 65535 },
    { 446, 446, 446, 65535 },
    { 447, 447, 447, 65535 },
    { 448, 448, 448, 65535 },
    { 449, 449, 449, 65535 },
    { 450, 450, 450, 65535 },
    { 451, 451, 451, 65535 },
    { 452, 452, 452, 65535 },
    { 453, 453, 453, 65535 },
    { 454, 454, 454, 65535 },
    { 455, 455, 455, 65535 },
    { 456, 456, 456, 65535 },
    { 457, 457, 457, 65535 },
    { 458, 458, 458, 65535 },
    { 459, 459, 459, 65535 },
    { 460, 460, 460, 65535 },
    { 461, 461, 461, 65535 },
    { 462, 462, 462, 65535 },
    { 463, 463, 463, 65535 },
    { 464, 464, 464, 65535 },
    { 465, 465, 465, 65535 },
    { 466, 466, 466, 65535 },
    { 467, 467, 467, 65535 },
    { 468, 468, 468, 65535 },
    { 469, 469, 469, 65535 },
    { 470, 470, 470, 65535 },
    { 471, 471, 471, 65535 },
    { 472, 472, 472, 65535 },
    { 473, 473, 473, 65535 },
    { 474, 474, 474, 65535 },
    { 475, 475, 475, 65535 },
    { 476, 476, 476, 65535 },
    { 477, 477, 477, 65535 },
    { 478, 478, 478, 65535 },
    { 479, 479, 479, 65535 },
    { 480, 480, 480, 65535 },
    { 481, 481, 481, 65535 },
    { 482, 482, 482, 65535 },
    { 483, 483, 483, 65535 },
    { 484, 484, 484, 65535 },
    { 485, 485, 485, 65535 },
    { 486, 486, 486, 65535 },
    { 487, 487, 487, 65535 },
    { 488, 488, 488, 65535 },
    { 489, 489, 489, 65535 },
    { 490, 490, 490, 65535 },
    { 491, 491, 491, 65535 },
    { 492, 492, 492, 65535 },
    { 493, 493, 493, 65535 },
    { 494, 494, 494, 65535 },
    { 495, 495, 495, 65535 },
    { 496, 496, 496, 65535 },
    { 497, 497, 497, 65535 },
    { 498, 498, 498, 65535 },
    { 499, 499, 499, 65535 },
    { 500, 500, 500, 65535 },
    { 501, 501, 501, 65535 },
    { 502, 502, 502, 65535 },
    { 503, 503, 503, 65535 },
    { 504, 504, 504, 65535 },
    { 505, 505, 505, 65535 },
    { 506, 506, 506, 65535 },
    { 507, 507, 507, 65535 },
    { 508, 508, 508, 65535 },
    { 509, 509, 509, 65535 },
    { 510, 510, 510, 65535 },
    { 511, 511, 511, 65535 },
    { 512, 512, 512, 65535 },
    { 513, 513, 513, 65535 },
    { 514, 514, 514, 65535 },
    { 515, 515, 515, 65535 },
    { 516, 516, 516, 65535 },
    { 517, 517, 517, 65535 },
    { 518, 518, 518, 65535 },
    { 519, 519, 519, 65535 },
    { 520, 520, 520, 65535 },
    { 521, 521, 521, 65535 },
    { 522, 522, 522, 65535 },
    { 523, 523, 523, 65535 },
    { 524, 524, 524, 65535 },
    { 525, 525, 525, 65535 },
    { 526, 526, 526, 65535 },
    { 527, 527, 527, 65535 },
    { 528, 528, 528, 65535 },
    { 529, 529, 529, 65535 },
    { 530, 530, 530, 65535 },
    { 531, 531, 531, 65535 },
    { 532, 532, 532, 65535 },
    { 533, 533, 533, 65535 },
    { 534, 534, 534, 65535 },
    { 535, 535, 535, 65535 },
    { 536, 536, 536, 65535 },
    { 537, 537, 537, 65535 },
    { 538, 538, 538, 65535 },
    { 539, 539, 539, 65535 },
    { 540, 540, 540, 65535 },
    { 541, 541, 541, 65535 },
    { 542, 542, 542, 65535 },
    { 543, 543, 543, 65535 },
    { 544, 544, 544, 65535 },
    { 545, 545, 545, 65535 },
    { 546, 546, 546, 65535 },
    { 547, 547, 547, 65535 },
    { 548, 548, 548, 65535 },
    { 549, 549, 549, 65535 },
    { 550, 550, 550, 65535 },
    { 551, 551, 551, 65535 },
    { 552, 552, 552, 65535 },
    { 553, 553, 553, 65535 },
    { 554, 554, 554, 65535 },
    { 555, 555, 555, 65535 },
    { 556, 556, 556, 65535 },
    { 557, 557, 557, 65535 },
    { 558, 558, 558, 65535 },
    { 559, 559, 559, 65535 },
    { 560, 560, 560, 65535 },
    { 561, 561, 561, 65535 },
    { 562, 562, 562, 65535 },
    { 563, 563, 563, 65535 },
    { 564, 564, 564, 65535 },
    { 565, 565, 565, 65535 },
    { 566, 566, 566, 65535 },
    { 567, 567, 567, 65535 },
    { 568, 568, 568, 65535 },
    { 569, 569, 569, 65535 },
    { 570, 570, 570, 65535 },
    { 571, 571, 571, 65535 },
    { 572, 572, 572, 65535 },
    { 573, 573, 573, 65535 },
    { 574, 574, 574, 65535 },
    { 575, 575, 575, 65535 },
    { 576, 576, 576, 65535 },
    { 577, 577, 577, 65535 },
    { 578, 578, 578, 65535 },
    { 579, 579, 579, 65535 },
    { 580, 580, 580, 65535 },
    { 581, 581, 581, 65535 },
    { 582, 582, 582, 65535 },
    { 583, 583, 583, 65535 },
    { 584, 584, 584, 65535 },
    { 585, 585, 585, 65535 },
    { 586, 586, 586, 65535 },
    { 587, 587, 587, 65535 },
    { 588, 588, 588, 65535 },
    { 589, 589, 589, 65535 },
    { 590, 590, 590, 65535 },
    { 591, 591, 591, 65535 },
    { 592, 592, 592, 65535 },
    { 593, 593, 593, 65535 },
    { 594, 594, 594, 65535 },
    { 595, 595, 595, 65535 },
    { 596, 596, 596, 65535 },
    { 597, 597, 597, 65535 },
    { 598, 598, 598, 65535 },
    { 599, 599, 599, 65535 },
    { 600, 600, 600, 65535 },
    { 601, 601, 601, 65535 },
    { 602, 602, 602, 65535 },
    { 603, 603, 603, 65535 },
    { 604, 604, 604, 65535 },
    { 605, 605, 605, 65535 },
    { 606, 606, 606, 65535 },
    { 607, 607, 607, 65535 },
    { 608, 608, 608, 65535 },
    { 609, 609, 609, 65535 },
    { 610, 610, 610, 65535 },
    { 611, 611, 611, 65535 },
    { 612, 612, 612, 65535 },
    { 613, 613, 613, 65535 },
    { 614, 614, 614, 65535 },
    { 615, 615, 615, 65535 },
    { 616, 616, 616, 65535 },
    { 617, 617, 617, 65535 },
    { 618, 618, 618, 65535 },
    { 619, 619, 619, 65535 },
    { 620, 620, 620, 65535 },
    { 621, 621, 621, 65535 },
    { 622, 622, 622, 65535 },
    { 623, 623, 623, 65535 },
    { 624, 624, 624, 65535 },
    { 625, 625, 625, 65535 },
    { 626, 626, 626, 65535 },
    { 627, 627, 627, 65535 },
    { 628, 628, 628, 65535 },
    { 629, 629, 629, 65535 },
    { 630, 630, 630, 65535 },
    { 631, 631, 631, 65535 },
    { 632, 632, 632, 65535 },
    { 633, 633, 633, 65535 },
    { 634, 634, 634, 65535 },
    { 635, 635, 635, 65535 },
    { 636, 636, 636, 65535 },
    { 637, 637, 637, 65535 },
    { 638, 638, 638, 65535 },
    { 639, 639, 639, 65535 },
    { 640, 640, 640, 65535 },
    { 641, 641, 641, 65535 },
    { 642, 642, 642, 65535 },
    { 643, 643, 643, 65535 },
    { 644, 644, 644, 65535 },
    { 645, 645, 645, 65535 },
    { 646, 646, 646, 65535 },
    { 647, 647, 647, 65535 },
    { 648, 648, 648, 65535 },
    { 649, 649, 649, 65535 },
    { 650, 650, 650, 65535 },
    { 651, 651, 651, 65535 },
    { 652, 652, 652, 65535 },
    { 653, 653, 653, 65535 },
    { 654, 654, 654, 65535 },
    { 655, 655, 655, 65535 },
    { 656, 656, 656, 65535 },
    { 657, 657, 657, 65535 },
    { 658, 658, 658, 65535 },
    { 659, 659, 659, 65535 },
    { 660, 660, 660, 65535 },
    { 661, 661, 661, 65535 },
    { 662, 662, 662, 65535 },
    { 662, 662, 663, 65535 },
    { 663, 663, 664, 65535 },
    { 663, 663, 665, 65535 },
    { 664, 664, 666, 65535 },
    { 664, 664, 667, 65535 },
    { 665, 665, 668, 65535 },
    { 666, 666, 669, 65535 },
    { 667, 667, 670, 65535 },
    { 668, 668, 671, 65535 },
    { 669, 669, 672, 65535 },
    { 669, 669, 673, 65535 },
    { 670, 670, 674, 65535 },
    { 670, 670, 675, 65535 },
    { 671, 671, 676, 65535 },
    { 671, 671, 677, 65535 },
    { 672, 672, 678, 65535 },
    { 673, 673, 679, 65535 },
    { 673, 673, 680, 65535 },
    { 674, 674, 681, 65535 },
    { 675, 675, 682, 65535 },
    { 676, 676, 683, 65535 },
    { 677, 677, 684, 65535 },
    { 678, 678, 685, 678 },
    { 679, 679, 686, 65535 },
    { 680, 680, 687, 680 },
    { 681, 681, 688, 681 },
    { 682, 682, 689, 65535 },
    { 683, 683, 690, 65535 },
    { 683, 683, 691, 65535 },
    { 684, 684, 692, 65535 },
    { 685, 685, 693, 65535 },
    { 686, 686, 694, 65535 },
    { 687, 687, 695, 65535 },
    { 687, 687, 696, 65535 },
    { 687, 687, 697, 65535 },
    { 688, 688, 698, 65535 },
    { 688, 688, 699, 65535 },
    { 688, 688, 700, 65535 },
    { 689, 689, 701, 65535 },
    { 690, 690, 702, 65535 },
    { 691, 691, 703, 65535 },
    { 692, 692, 704, 65535 },
    { 693, 693, 705, 65535 },
    { 694, 694, 706, 65535 },
    { 695, 695, 707, 65535 },
    { 696, 696, 708, 65535 },
    { 697, 697, 709, 65535 },
    { 698, 698, 710, 65535 },
    { 699, 699, 711, 65535 },
    { 700, 700, 712, 65535 },
    { 701, 701, 713, 65535 },
    { 702, 702, 714, 65535 },
    { 703, 703, 715, 65535 },
    { 704, 704, 716, 65535 },
    { 705, 705, 717, 65535 },
    { 706, 706, 718, 65535 },
    { 707, 707, 719, 65535 },
    { 708, 708, 720, 65535 },
    { 709, 709, 721, 65535 },
    { 710, 710, 722, 65535 },
    { 711, 711, 723, 65535 },
    { 712, 712, 724, 65535 },
    { 713, 713, 725, 65535 },
    { 714, 714, 726, 65535 },
    { 715, 715, 727, 65535 },
    { 716, 716, 728, 65535 },
    { 717, 717, 729, 65535 },
    { 718, 718, 730, 65535 },
    { 719, 719, 731, 65535 },
    { 720, 720, 732, 65535 },
    { 721, 721, 733, 65535 },
    { 722, 722, 734, 65535 },
    { 723, 723, 735, 65535 },
    { 724, 724, 736, 65535 },
    { 725, 725, 737, 65535 },
    { 726, 726, 738, 65535 },
    { 727, 727, 739, 65535 },
    { 728, 728, 740, 65535 },
    { 729, 729, 741, 65535 },
    { 730, 730, 742, 65535 },
    { 731, 731, 743, 65535 },
    { 732, 732, 744, 732 },
    { 733, 733, 745, 733 },
    { 734, 734, 746, 65535 },
    { 735, 735, 747, 65535 },
    { 736, 736, 748, 65535 },
    { 737, 737, 749, 65535 },
    { 738, 738, 750, 65535 },
    { 739, 739, 751, 739 },
    { 740, 740, 752, 740 },
    { 741, 741, 753, 65535 },
    { 742, 742, 754, 65535 },
    { 743, 743, 755, 743 },
    { 744, 744, 756, 744 },
    { 745, 745, 757, 745 },
    { 746, 746, 758, 65535 },
    { 747, 747, 759, 65535 },
    { 748, 748, 760, 748 },
    { 748, 748, 761, 748 },
    { 748, 748, 762, 748 },
    { 749, 749, 763, 749 },
    { 749, 749, 764, 749 },
    { 750, 750, 765, 65535 },
    { 751, 751, 766, 65535 },
    { 752, 752, 767, 65535 },
    { 753, 753, 768, 65535 },
    { 754, 754, 769, 754 },
    { 754, 754, 770, 754 },
    { 755, 755, 771, 65535 },
    { 756, 756, 772, 756 },
    { 757, 757, 773, 757 },
    { 758, 758, 774, 758 },
    { 759, 759, 775, 759 },
    { 760, 760, 776, 760 },
    { 761, 761, 777, 761 },
    { 762, 762, 778, 762 },
    { 763, 763, 779, 763 },
    { 764, 764, 780, 65535 },
    { 765, 765, 781, 765 },
    { 766, 766, 782, 766 },
    { 767, 767, 783, 767 },
    { 768, 768, 784, 768 },
    { 769, 769, 785, 769 },
    { 770, 770, 786, 65535 },
    { 771, 771, 787, 771 },
    { 772, 772, 788, 772 },
    { 773, 773, 789, 773 },
    { 774, 774, 790, 65535 },
    { 775, 775, 791, 775 },
    { 776, 776, 792, 776 },
    { 777, 777, 793, 65535 },
    { 778, 778, 794, 778 },
    { 779, 779, 795, 65535 },
    { 780, 780, 796, 780 },
    { 781, 781, 797, 781 },
    { 782, 782, 798, 65535 },
    { 783, 783, 799, 783 },
    { 784, 784, 800, 65535 },
    { 785, 785, 801, 785 },
    { 786, 786, 802, 786 },
    { 787, 787, 803, 787 },
    { 788, 788, 804, 65535 },
    { 789, 789, 805, 789 },
    { 790, 790, 806, 790 },
    { 791, 791, 807, 65535 },
    { 792, 792, 808, 792 },
    { 793, 793, 809, 65535 },
    { 794, 794, 810, 794 },
    { 795, 795, 811, 795 },
    { 796, 796, 812, 65535 },
    { 797, 797, 813, 797 },
    { 798, 798, 814, 65535 },
    { 799, 799, 815, 799 },
    { 800, 800, 816, 800 },
    { 801, 801, 817, 801 },
    { 802, 802, 818, 65535 },
    { 803, 803, 819, 803 },
    { 804, 804, 820, 804 },
    { 805, 805, 821, 805 },
    { 806, 806, 822, 806 },
    { 807, 807, 823, 65535 },
    { 808, 808, 824, 65535 },
    { 809, 809, 825, 809 },
    { 810, 810, 826, 810 },
    { 811, 811, 827, 811 },
    { 812, 812, 828, 812 },
    { 813, 813, 829, 65535 },
    { 814, 814, 830, 814 },
    { 815, 815, 831, 815 },
    { 816, 816, 832, 816 },
    { 817, 817, 833, 817 },
    { 818, 818, 834, 818 },
    { 819, 819, 835, 819 },
    { 820, 820, 836, 820 },
    { 821, 821, 837, 65535 },
    { 822, 822, 838, 65535 },
    { 823, 823, 839, 823 },
    { 824, 824, 840, 824 },
    { 825, 825, 841, 825 },
    { 826, 826, 842, 65535 },
    { 827, 827, 843, 827 },
    { 828, 828, 844, 828 },
    { 829, 829, 845, 829 },
    { 830, 830, 846, 830 },
    { 831, 831, 847, 831 },
    { 832, 832, 848, 832 },
    { 833, 833, 849, 833 },
    { 834, 834, 850, 65535 },
    { 835, 835, 851, 835 },
    { 836, 836, 852, 65535 },
    { 837, 837, 853, 837 },
    { 838, 838, 854, 838 },
    { 839, 839, 855, 65535 },
    { 840, 840, 856, 65535 },
    { 841, 841, 857, 841 },
    { 842, 842, 858, 842 },
    { 843, 843, 859, 843 },
    { 844, 844, 860, 844 },
    { 845, 845, 861, 845 },
    { 846, 846, 862, 846 },
    { 847, 847, 863, 847 },
    { 848, 848, 864, 848 },
    { 849, 849, 865, 849 },
    { 850, 850, 866, 850 },
    { 851, 851, 867, 851 },
    { 852, 852, 868, 65535 },
    { 853, 853, 869, 853 },
    { 854, 854, 870, 854 },
    { 855, 855, 871, 855 },
    { 856, 856, 872, 65535 },
    { 857, 857, 873, 857 },
    { 858, 858, 874, 858 },
    { 859, 859, 875, 859 },
    { 860, 860, 876, 860 },
    { 861, 861, 877, 861 },
    { 862, 862, 878, 862 },
    { 863, 863, 879, 863 },
    { 864, 864, 880, 864 },
    { 865, 865, 881, 865 },
    { 866, 866, 882, 65535 },
    { 867, 867, 883, 65535 },
    { 868, 868, 884, 868 },
    { 869, 869, 885, 869 },
    { 870, 870, 886, 870 },
    { 871, 871, 887, 871 },
    { 872, 872, 888, 872 },
    { 873, 873, 889, 873 },
    { 874, 874, 890, 874 },
    { 875, 875, 891, 65535 },
    { 876, 876, 892, 876 },
    { 877, 877, 893, 877 },
    { 878, 878, 894, 878 },
    { 879, 879, 895, 65535 },
    { 880, 880, 896, 880 },
    { 881, 881, 897, 65535 },
    { 882, 882, 898, 65535 },
    { 883, 883, 899, 65535 },
    { 884, 884, 900, 65535 },
    { 885, 885, 901, 65535 },
    { 886, 886, 902, 65535 },
    { 887, 887, 903, 65535 },
    { 888, 888, 904, 65535 },
    { 889, 889, 905, 65535 },
};
