/* arm9, data only: the characters on the maps and their graphics.
 *   .rodata 0x020FC748-0x02100A28   the lists by size, then the graphics
 *   .data   0x0211D54C-0x0211D970   the table of the lists
 * Compiler flag: -ipa file (one sort over both sections).
 * It is proven to be one file: the lists in the order of the maps, then the table of the lists and the table of the graphics give the
 * ROM's order of all 265 lists (the compiler's sort is unstable, so the order inside one size depends on every object of the file);
 * without one of the two tables, or with one of them in front, it does not. Which of the two tables stood last is not decided. */
#include "types.h"
#include "shared/characters.h"

/* ---- constants ---- */

enum {
    NO_MASK = 0xffff            /* CharacterFiles: the character has no collision mask */
};

#define ALIGNED __attribute__((aligned(4)))

/* ---- tables ---- */

/* The characters that stand on each map from the start: { kind (row of gCharacterImageIds), x, y, pose, order, mapPriority, palette },
 * at the end a row of ones. Map_LoadMain and Map_LoadSub make them. */
static const MapSpawn sSpawnsMap0[1] ALIGNED = {     /* map 0 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap1[1] ALIGNED = {     /* map 1 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap2[3] ALIGNED = {     /* map 2 */
    { 664, 656, 160, 0, 64, 3, 44 },
    { 664, 552, 108, 0, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap3[1] ALIGNED = {     /* map 3 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap4[4] ALIGNED = {     /* map 4 */
    { 662, 80, 256, 0, 64, 3, 43 },
    { 664, 576, 130, 0, 64, 3, 44 },
    { 664, 672, 178, 0, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap5[1] ALIGNED = {     /* map 5 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap6[4] ALIGNED = {     /* map 6 */
    { 666, 584, 168, 0, 64, 3, 43 },
    { 664, 464, 48, 0, 64, 3, 44 },
    { 664, 752, 192, 0, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap7[1] ALIGNED = {     /* map 7 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap8[1] ALIGNED = {     /* map 8 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap9[1] ALIGNED = {     /* map 9 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap10[6] ALIGNED = {     /* map 10 */
    { 662, 592, 184, 0, 64, 3, 43 },
    { 671, 304, 200, 0, 68, 3, 44 },
    { 671, 336, 200, 1, 68, 3, 44 },
    { 669, 296, 168, 0, 68, 3, 44 },
    { 669, 360, 168, 1, 68, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap11[3] ALIGNED = {     /* map 11 */
    { 668, 328, 172, 0, 64, 3, 43 },
    { 668, 56, 276, 1, 64, 3, 43 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap12[8] ALIGNED = {     /* map 12 */
    { 731, 40, 96, 0, 64, 3, 45 },
    { 731, 88, 248, 0, 64, 3, 45 },
    { 730, 104, 320, 0, 64, 3, 44 },
    { 730, 264, 48, 0, 64, 3, 44 },
    { 730, 328, 128, 0, 64, 3, 44 },
    { 731, 664, 88, 0, 64, 3, 45 },
    { 731, 712, 320, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap13[8] ALIGNED = {     /* map 13 */
    { 737, 40, 100, 0, 64, 3, 45 },
    { 737, 88, 252, 0, 64, 3, 45 },
    { 736, 104, 324, 0, 64, 3, 44 },
    { 736, 264, 52, 0, 64, 3, 44 },
    { 736, 328, 132, 0, 64, 3, 44 },
    { 737, 664, 92, 0, 64, 3, 45 },
    { 737, 712, 324, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap14[7] ALIGNED = {     /* map 14 */
    { 731, 128, 140, 0, 64, 3, 45 },
    { 730, 256, 204, 0, 64, 3, 44 },
    { 731, 320, 60, 0, 64, 3, 45 },
    { 730, 416, 108, 0, 64, 3, 44 },
    { 731, 576, 188, 0, 64, 3, 45 },
    { 730, 672, 236, 0, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap15[7] ALIGNED = {     /* map 15 */
    { 737, 128, 144, 0, 64, 3, 45 },
    { 736, 256, 208, 0, 64, 3, 44 },
    { 737, 320, 64, 0, 64, 3, 45 },
    { 736, 416, 112, 0, 64, 3, 44 },
    { 737, 576, 192, 0, 64, 3, 45 },
    { 736, 672, 240, 0, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap16[4] ALIGNED = {     /* map 16 */
    { 672, 440, 256, 0, 68, 3, 43 },
    { 672, 136, 256, 1, 68, 3, 43 },
    { 662, 128, 48, 1, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap17[6] ALIGNED = {     /* map 17 */
    { 730, 288, 156, 0, 64, 3, 44 },
    { 731, 432, 148, 0, 64, 3, 45 },
    { 730, 496, 52, 0, 64, 3, 44 },
    { 731, 624, 244, 0, 64, 3, 45 },
    { 731, 720, 100, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap18[6] ALIGNED = {     /* map 18 */
    { 736, 288, 160, 0, 64, 3, 44 },
    { 737, 432, 152, 0, 64, 3, 45 },
    { 736, 496, 56, 0, 64, 3, 44 },
    { 737, 624, 248, 0, 64, 3, 45 },
    { 737, 720, 104, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap19[3] ALIGNED = {     /* map 19 */
    { 674, 624, 72, 0, 64, 3, 43 },
    { 662, 52, 286, 0, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap20[8] ALIGNED = {     /* map 20 */
    { 674, 528, 112, 1, 64, 3, 43 },
    { 730, 352, 188, 0, 64, 3, 44 },
    { 730, 432, 100, 0, 64, 3, 44 },
    { 730, 544, 284, 0, 64, 3, 44 },
    { 730, 720, 244, 0, 64, 3, 44 },
    { 731, 80, 164, 0, 64, 3, 44 },
    { 731, 256, 140, 0, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap21[8] ALIGNED = {     /* map 21 */
    { 674, 528, 112, 1, 64, 3, 43 },
    { 736, 352, 192, 0, 64, 3, 44 },
    { 736, 432, 104, 0, 64, 3, 44 },
    { 736, 544, 288, 0, 64, 3, 44 },
    { 736, 720, 248, 0, 64, 3, 44 },
    { 737, 80, 168, 0, 64, 3, 44 },
    { 737, 256, 144, 0, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap22[2] ALIGNED = {     /* map 22 */
    { 662, 184, 56, 1, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap23[1] ALIGNED = {     /* map 23 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap24[2] ALIGNED = {     /* map 24 */
    { 670, 608, 196, 0, 64, 3, 43 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap25[1] ALIGNED = {     /* map 25 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap26[4] ALIGNED = {     /* map 26 */
    { 663, 80, 256, 0, 64, 3, 43 },
    { 665, 576, 130, 0, 64, 3, 44 },
    { 665, 672, 178, 0, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap27[1] ALIGNED = {     /* map 27 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap28[4] ALIGNED = {     /* map 28 */
    { 667, 584, 168, 0, 64, 3, 43 },
    { 665, 464, 48, 0, 64, 3, 44 },
    { 665, 752, 192, 0, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap29[1] ALIGNED = {     /* map 29 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap30[1] ALIGNED = {     /* map 30 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap31[1] ALIGNED = {     /* map 31 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap32[6] ALIGNED = {     /* map 32 */
    { 662, 592, 184, 0, 64, 3, 43 },
    { 671, 304, 200, 0, 68, 3, 44 },
    { 671, 336, 200, 2, 68, 3, 44 },
    { 669, 296, 168, 0, 68, 3, 44 },
    { 669, 360, 168, 1, 68, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap33[3] ALIGNED = {     /* map 33 */
    { 668, 328, 172, 0, 64, 3, 43 },
    { 668, 56, 276, 1, 64, 3, 43 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap34[8] ALIGNED = {     /* map 34 */
    { 733, 40, 80, 0, 64, 3, 45 },
    { 733, 88, 232, 0, 64, 3, 45 },
    { 732, 104, 304, 0, 64, 3, 44 },
    { 732, 264, 32, 0, 64, 3, 44 },
    { 732, 328, 112, 0, 64, 3, 44 },
    { 733, 664, 72, 0, 64, 3, 45 },
    { 733, 712, 304, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap35[8] ALIGNED = {     /* map 35 */
    { 737, 40, 84, 0, 64, 3, 45 },
    { 737, 88, 236, 0, 64, 3, 45 },
    { 736, 104, 308, 0, 64, 3, 44 },
    { 736, 264, 36, 0, 64, 3, 44 },
    { 736, 328, 116, 0, 64, 3, 44 },
    { 737, 664, 76, 0, 64, 3, 45 },
    { 737, 712, 310, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap36[7] ALIGNED = {     /* map 36 */
    { 733, 320, 60, 0, 64, 3, 45 },
    { 733, 416, 108, 0, 64, 3, 45 },
    { 733, 624, 180, 0, 64, 3, 45 },
    { 733, 704, 220, 0, 64, 3, 45 },
    { 732, 432, 244, 0, 64, 3, 44 },
    { 732, 560, 308, 0, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap37[7] ALIGNED = {     /* map 37 */
    { 737, 320, 64, 0, 64, 3, 45 },
    { 737, 416, 112, 0, 64, 3, 45 },
    { 737, 624, 184, 0, 64, 3, 45 },
    { 737, 704, 224, 0, 64, 3, 45 },
    { 736, 432, 248, 0, 64, 3, 44 },
    { 736, 560, 312, 0, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap38[4] ALIGNED = {     /* map 38 */
    { 673, 440, 256, 0, 68, 3, 43 },
    { 673, 136, 256, 1, 68, 3, 43 },
    { 663, 128, 48, 1, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap39[6] ALIGNED = {     /* map 39 */
    { 732, 288, 156, 0, 64, 3, 44 },
    { 733, 432, 148, 0, 64, 3, 45 },
    { 732, 496, 52, 0, 64, 3, 44 },
    { 733, 624, 244, 0, 64, 3, 45 },
    { 733, 720, 100, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap40[6] ALIGNED = {     /* map 40 */
    { 736, 288, 160, 0, 64, 3, 44 },
    { 737, 432, 152, 0, 64, 3, 45 },
    { 736, 496, 56, 0, 64, 3, 44 },
    { 737, 624, 248, 0, 64, 3, 45 },
    { 737, 720, 104, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap41[3] ALIGNED = {     /* map 41 */
    { 675, 624, 72, 0, 64, 3, 43 },
    { 663, 52, 286, 0, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap42[8] ALIGNED = {     /* map 42 */
    { 674, 528, 112, 1, 64, 3, 43 },
    { 732, 352, 188, 0, 64, 3, 44 },
    { 732, 432, 100, 0, 64, 3, 44 },
    { 732, 544, 284, 0, 64, 3, 44 },
    { 732, 720, 244, 0, 64, 3, 44 },
    { 733, 80, 164, 0, 64, 3, 44 },
    { 733, 256, 140, 0, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap43[8] ALIGNED = {     /* map 43 */
    { 674, 528, 112, 1, 64, 3, 43 },
    { 736, 352, 192, 0, 64, 3, 44 },
    { 736, 432, 104, 0, 64, 3, 44 },
    { 736, 544, 288, 0, 64, 3, 44 },
    { 736, 720, 248, 0, 64, 3, 44 },
    { 737, 80, 168, 0, 64, 3, 44 },
    { 737, 256, 144, 0, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap44[2] ALIGNED = {     /* map 44 */
    { 663, 184, 56, 1, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap45[7] ALIGNED = {     /* map 45 */
    { 730, 48, 124, 0, 64, 3, 45 },
    { 730, 112, 156, 0, 64, 3, 45 },
    { 731, 144, 44, 0, 64, 3, 44 },
    { 732, 624, 348, 0, 64, 3, 43 },
    { 733, 656, 236, 0, 64, 3, 42 },
    { 733, 720, 268, 0, 64, 3, 42 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap46[15] ALIGNED = {     /* map 46 */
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
static const MapSpawn sSpawnsMap47[2] ALIGNED = {     /* map 47 */
    { 724, 704, 264, 0, 68, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap48[5] ALIGNED = {     /* map 48 */
    { 731, 136, 88, 0, 64, 3, 44 },
    { 730, 72, 120, 0, 64, 3, 44 },
    { 733, 632, 336, 0, 64, 3, 43 },
    { 732, 568, 368, 0, 64, 3, 43 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap49[2] ALIGNED = {     /* map 49 */
    { 724, 544, 72, 0, 68, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap50[2] ALIGNED = {     /* map 50 */
    { 724, 544, 72, 0, 68, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap51[1] ALIGNED = {     /* map 51 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap52[4] ALIGNED = {     /* map 52 */
    { 724, 136, 88, 0, 68, 3, 44 },
    { 724, 600, 64, 0, 68, 3, 44 },
    { 724, 584, 312, 0, 68, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap53[2] ALIGNED = {     /* map 53 */
    { 678, 136, 28, 0, 64, 3, 43 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap54[2] ALIGNED = {     /* map 54 */
    { 679, 256, 184, 0, 64, 3, 43 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap55[2] ALIGNED = {     /* map 55 */
    { 679, 256, 184, 0, 64, 3, 43 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap56[2] ALIGNED = {     /* map 56 */
    { 679, 256, 184, 0, 64, 3, 43 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap57[8] ALIGNED = {     /* map 57 */
    { 679, 256, 184, 0, 64, 3, 43 },
    { 681, 88, 288, 0, 64, 3, 45 },
    { 681, 208, 24, 0, 64, 3, 45 },
    { 681, 288, 56, 0, 64, 3, 45 },
    { 681, 352, 168, 0, 64, 3, 45 },
    { 681, 432, 8, 0, 64, 3, 45 },
    { 681, 448, 280, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap58[2] ALIGNED = {     /* map 58 */
    { 680, 256, 184, 0, 64, 3, 43 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap59[2] ALIGNED = {     /* map 59 */
    { 680, 256, 184, 0, 64, 3, 43 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap60[2] ALIGNED = {     /* map 60 */
    { 680, 256, 184, 0, 64, 3, 43 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap61[7] ALIGNED = {     /* map 61 */
    { 680, 256, 184, 0, 64, 3, 43 },
    { 682, 16, 296, 0, 64, 3, 45 },
    { 682, 48, 184, 0, 64, 3, 45 },
    { 682, 56, 32, 0, 64, 3, 45 },
    { 682, 256, 24, 0, 64, 3, 45 },
    { 682, 496, 168, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap62[2] ALIGNED = {     /* map 62 */
    { 679, 256, 184, 0, 64, 3, 43 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap63[2] ALIGNED = {     /* map 63 */
    { 679, 256, 184, 0, 64, 3, 43 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap64[2] ALIGNED = {     /* map 64 */
    { 679, 256, 184, 0, 64, 3, 43 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap65[2] ALIGNED = {     /* map 65 */
    { 679, 256, 184, 0, 64, 3, 43 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap66[4] ALIGNED = {     /* map 66 */
    { 680, 256, 184, 0, 64, 3, 43 },
    { 682, 16, 304, 0, 64, 3, 45 },
    { 682, 32, 168, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap67[2] ALIGNED = {     /* map 67 */
    { 680, 256, 184, 0, 64, 3, 43 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap68[2] ALIGNED = {     /* map 68 */
    { 680, 256, 184, 0, 64, 3, 43 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap69[4] ALIGNED = {     /* map 69 */
    { 680, 256, 184, 0, 64, 3, 43 },
    { 682, 16, 224, 0, 64, 3, 45 },
    { 682, 480, 152, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap70[2] ALIGNED = {     /* map 70 */
    { 746, 260, 78, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap71[3] ALIGNED = {     /* map 71 */
    { 746, 312, 132, 0, 64, 3, 45 },
    { 746, 216, 212, 0, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap72[3] ALIGNED = {     /* map 72 */
    { 746, 416, 120, 0, 64, 3, 45 },
    { 746, 208, 208, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap73[1] ALIGNED = {     /* map 73 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap74[2] ALIGNED = {     /* map 74 */
    { 746, 312, 84, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap75[2] ALIGNED = {     /* map 75 */
    { 746, 432, 212, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap76[1] ALIGNED = {     /* map 76 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap77[1] ALIGNED = {     /* map 77 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap78[3] ALIGNED = {     /* map 78 */
    { 746, 536, 184, 0, 64, 3, 45 },
    { 746, 344, 280, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap79[2] ALIGNED = {     /* map 79 */
    { 746, 304, 88, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap80[2] ALIGNED = {     /* map 80 */
    { 746, 368, 208, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap81[1] ALIGNED = {     /* map 81 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap82[2] ALIGNED = {     /* map 82 */
    { 746, 560, 128, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap83[2] ALIGNED = {     /* map 83 */
    { 746, 376, 280, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap84[3] ALIGNED = {     /* map 84 */
    { 746, 88, 176, 0, 64, 3, 45 },
    { 746, 472, 304, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap85[1] ALIGNED = {     /* map 85 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap86[1] ALIGNED = {     /* map 86 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap87[2] ALIGNED = {     /* map 87 */
    { 750, 32, 192, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap88[2] ALIGNED = {     /* map 88 */
    { 750, 80, 254, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap89[2] ALIGNED = {     /* map 89 */
    { 750, 536, 88, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap90[3] ALIGNED = {     /* map 90 */
    { 683, 552, 152, 1, 60, 3, 43 },
    { 750, 720, 140, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap91[3] ALIGNED = {     /* map 91 */
    { 683, 256, 128, 0, 60, 3, 43 },
    { 750, 208, 88, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap92[2] ALIGNED = {     /* map 92 */
    { 750, 96, 188, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap93[3] ALIGNED = {     /* map 93 */
    { 683, 424, 160, 1, 60, 3, 43 },
    { 750, 176, 84, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap94[1] ALIGNED = {     /* map 94 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap95[3] ALIGNED = {     /* map 95 */
    { 749, 224, 228, 0, 64, 3, 45 },
    { 749, 680, 236, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap96[2] ALIGNED = {     /* map 96 */
    { 749, 432, 216, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap97[2] ALIGNED = {     /* map 97 */
    { 749, 352, 168, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap98[3] ALIGNED = {     /* map 98 */
    { 749, 224, 84, 0, 64, 3, 45 },
    { 749, 336, 220, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap99[3] ALIGNED = {     /* map 99 */
    { 749, 456, 120, 0, 64, 3, 45 },
    { 749, 392, 216, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap100[3] ALIGNED = {     /* map 100 */
    { 749, 248, 268, 0, 64, 3, 45 },
    { 749, 88, 206, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap101[2] ALIGNED = {     /* map 101 */
    { 749, 272, 292, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap102[1] ALIGNED = {     /* map 102 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap103[2] ALIGNED = {     /* map 103 */
    { 747, 480, 212, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap104[2] ALIGNED = {     /* map 104 */
    { 747, 448, 162, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap105[1] ALIGNED = {     /* map 105 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap106[2] ALIGNED = {     /* map 106 */
    { 747, 280, 328, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap107[2] ALIGNED = {     /* map 107 */
    { 747, 400, 232, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap108[3] ALIGNED = {     /* map 108 */
    { 747, 576, 260, 0, 64, 3, 45 },
    { 747, 320, 124, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap109[1] ALIGNED = {     /* map 109 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap110[1] ALIGNED = {     /* map 110 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap111[3] ALIGNED = {     /* map 111 */
    { 750, 168, 114, 0, 64, 3, 45 },
    { 750, 328, 240, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap112[2] ALIGNED = {     /* map 112 */
    { 750, 392, 80, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap113[2] ALIGNED = {     /* map 113 */
    { 750, 128, 102, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap114[3] ALIGNED = {     /* map 114 */
    { 750, 184, 240, 0, 64, 3, 45 },
    { 750, 584, 98, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap115[3] ALIGNED = {     /* map 115 */
    { 750, 328, 74, 0, 64, 3, 45 },
    { 750, 448, 176, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap116[2] ALIGNED = {     /* map 116 */
    { 750, 416, 238, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap117[2] ALIGNED = {     /* map 117 */
    { 750, 128, 164, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap118[3] ALIGNED = {     /* map 118 */
    { 750, 304, 316, 0, 64, 3, 45 },
    { 750, 432, 142, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap119[2] ALIGNED = {     /* map 119 */
    { 750, 544, 84, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap120[2] ALIGNED = {     /* map 120 */
    { 750, 376, 192, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap121[1] ALIGNED = {     /* map 121 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap122[4] ALIGNED = {     /* map 122 */
    { 746, 32, 236, 0, 64, 3, 45 },
    { 746, 96, 28, 0, 64, 3, 45 },
    { 746, 448, 76, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap123[4] ALIGNED = {     /* map 123 */
    { 746, 224, 356, 0, 64, 3, 45 },
    { 746, 464, 332, 0, 64, 3, 45 },
    { 746, 528, 60, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap124[4] ALIGNED = {     /* map 124 */
    { 746, 88, 328, 0, 64, 3, 45 },
    { 746, 696, 336, 0, 64, 3, 45 },
    { 746, 568, 72, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap125[3] ALIGNED = {     /* map 125 */
    { 746, 56, 192, 0, 64, 3, 45 },
    { 746, 464, 332, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap126[3] ALIGNED = {     /* map 126 */
    { 746, 32, 132, 0, 64, 3, 45 },
    { 746, 704, 324, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap127[2] ALIGNED = {     /* map 127 */
    { 746, 600, 320, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap128[4] ALIGNED = {     /* map 128 */
    { 746, 56, 344, 0, 64, 3, 45 },
    { 746, 72, 56, 0, 64, 3, 45 },
    { 746, 696, 48, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap129[5] ALIGNED = {     /* map 129 */
    { 746, 192, 212, 0, 64, 3, 45 },
    { 746, 320, 148, 0, 64, 3, 45 },
    { 746, 32, 132, 0, 64, 3, 45 },
    { 746, 160, 68, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap130[1] ALIGNED = {     /* map 130 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap131[1] ALIGNED = {     /* map 131 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap132[1] ALIGNED = {     /* map 132 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap133[1] ALIGNED = {     /* map 133 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap134[1] ALIGNED = {     /* map 134 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap135[1] ALIGNED = {     /* map 135 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap136[1] ALIGNED = {     /* map 136 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap137[1] ALIGNED = {     /* map 137 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap138[1] ALIGNED = {     /* map 138 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap139[1] ALIGNED = {     /* map 139 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap140[1] ALIGNED = {     /* map 140 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap141[2] ALIGNED = {     /* map 141 */
    { 750, 344, 198, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap142[3] ALIGNED = {     /* map 142 */
    { 750, 310, 228, 0, 64, 3, 45 },
    { 750, 720, 188, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap143[2] ALIGNED = {     /* map 143 */
    { 750, 400, 196, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap144[3] ALIGNED = {     /* map 144 */
    { 750, 376, 472, 0, 64, 3, 45 },
    { 750, 216, 376, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap145[2] ALIGNED = {     /* map 145 */
    { 750, 232, 174, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap146[1] ALIGNED = {     /* map 146 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap147[3] ALIGNED = {     /* map 147 */
    { 750, 552, 64, 0, 64, 3, 45 },
    { 750, 504, 296, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap148[3] ALIGNED = {     /* map 148 */
    { 750, 56, 240, 0, 64, 3, 45 },
    { 750, 226, 69, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap149[2] ALIGNED = {     /* map 149 */
    { 750, 288, 210, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap150[1] ALIGNED = {     /* map 150 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap151[1] ALIGNED = {     /* map 151 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap152[3] ALIGNED = {     /* map 152 */
    { 750, 328, 232, 0, 64, 3, 45 },
    { 750, 600, 192, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap153[2] ALIGNED = {     /* map 153 */
    { 750, 400, 212, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap154[2] ALIGNED = {     /* map 154 */
    { 750, 400, 188, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap155[2] ALIGNED = {     /* map 155 */
    { 750, 520, 128, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap156[2] ALIGNED = {     /* map 156 */
    { 750, 392, 344, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap157[3] ALIGNED = {     /* map 157 */
    { 750, 128, 182, 0, 64, 3, 45 },
    { 750, 344, 234, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap158[3] ALIGNED = {     /* map 158 */
    { 750, 184, 160, 0, 64, 3, 45 },
    { 750, 504, 260, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap159[2] ALIGNED = {     /* map 159 */
    { 750, 296, 76, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap160[3] ALIGNED = {     /* map 160 */
    { 750, 432, 354, 0, 64, 3, 45 },
    { 750, 496, 163, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap161[1] ALIGNED = {     /* map 161 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap162[1] ALIGNED = {     /* map 162 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap163[2] ALIGNED = {     /* map 163 */
    { 750, 376, 304, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap164[3] ALIGNED = {     /* map 164 */
    { 750, 186, 160, 0, 64, 3, 45 },
    { 750, 704, 314, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap165[3] ALIGNED = {     /* map 165 */
    { 750, 64, 196, 0, 64, 3, 45 },
    { 750, 560, 52, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap166[2] ALIGNED = {     /* map 166 */
    { 750, 616, 24, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap167[2] ALIGNED = {     /* map 167 */
    { 750, 656, 124, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap168[1] ALIGNED = {     /* map 168 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap169[4] ALIGNED = {     /* map 169 */
    { 750, 464, 28, 0, 64, 3, 45 },
    { 750, 448, 244, 0, 64, 3, 45 },
    { 750, 704, 308, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap170[1] ALIGNED = {     /* map 170 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap171[3] ALIGNED = {     /* map 171 */
    { 750, 368, 148, 0, 64, 3, 45 },
    { 750, 496, 212, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap172[1] ALIGNED = {     /* map 172 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap173[1] ALIGNED = {     /* map 173 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap174[1] ALIGNED = {     /* map 174 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap175[1] ALIGNED = {     /* map 175 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap176[1] ALIGNED = {     /* map 176 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap177[1] ALIGNED = {     /* map 177 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap178[1] ALIGNED = {     /* map 178 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap179[1] ALIGNED = {     /* map 179 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap180[1] ALIGNED = {     /* map 180 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap181[1] ALIGNED = {     /* map 181 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap182[2] ALIGNED = {     /* map 182 */
    { 748, 176, 140, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap183[2] ALIGNED = {     /* map 183 */
    { 748, 176, 200, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap184[2] ALIGNED = {     /* map 184 */
    { 748, 384, 192, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap185[2] ALIGNED = {     /* map 185 */
    { 748, 256, 256, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap186[2] ALIGNED = {     /* map 186 */
    { 748, 608, 76, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap187[2] ALIGNED = {     /* map 187 */
    { 748, 304, 296, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap188[2] ALIGNED = {     /* map 188 */
    { 748, 288, 208, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap189[2] ALIGNED = {     /* map 189 */
    { 748, 144, 136, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap190[2] ALIGNED = {     /* map 190 */
    { 748, 464, 240, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap191[2] ALIGNED = {     /* map 191 */
    { 748, 240, 328, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap192[2] ALIGNED = {     /* map 192 */
    { 748, 480, 326, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap193[1] ALIGNED = {     /* map 193 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap194[1] ALIGNED = {     /* map 194 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap195[4] ALIGNED = {     /* map 195 */
    { 747, 576, 76, 0, 64, 3, 45 },
    { 766, 208, 136, 0, 68, 3, 44 },
    { 766, 256, 256, 0, 68, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap196[5] ALIGNED = {     /* map 196 */
    { 747, 176, 172, 0, 64, 3, 45 },
    { 766, 192, 216, 0, 68, 3, 44 },
    { 766, 336, 96, 0, 68, 3, 44 },
    { 766, 528, 160, 0, 68, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap197[5] ALIGNED = {     /* map 197 */
    { 747, 336, 76, 0, 64, 3, 45 },
    { 766, 240, 224, 0, 68, 3, 44 },
    { 766, 416, 136, 0, 68, 3, 44 },
    { 766, 432, 272, 0, 68, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap198[5] ALIGNED = {     /* map 198 */
    { 747, 432, 84, 0, 64, 3, 45 },
    { 766, 128, 160, 0, 68, 3, 44 },
    { 766, 240, 264, 0, 68, 3, 44 },
    { 766, 528, 232, 0, 68, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap199[5] ALIGNED = {     /* map 199 */
    { 747, 224, 68, 0, 64, 3, 45 },
    { 766, 192, 264, 0, 68, 3, 44 },
    { 766, 288, 104, 0, 68, 3, 44 },
    { 766, 528, 112, 0, 68, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap200[5] ALIGNED = {     /* map 200 */
    { 747, 224, 76, 0, 64, 3, 45 },
    { 766, 192, 144, 0, 68, 3, 44 },
    { 766, 432, 232, 0, 68, 3, 44 },
    { 766, 496, 120, 0, 68, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap201[3] ALIGNED = {     /* map 201 */
    { 766, 208, 264, 0, 68, 3, 44 },
    { 766, 576, 288, 0, 68, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap202[4] ALIGNED = {     /* map 202 */
    { 747, 320, 44, 0, 64, 3, 45 },
    { 766, 224, 96, 0, 68, 3, 44 },
    { 766, 304, 248, 0, 68, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap203[3] ALIGNED = {     /* map 203 */
    { 747, 448, 92, 0, 64, 3, 45 },
    { 766, 176, 216, 0, 68, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap204[1] ALIGNED = {     /* map 204 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap205[2] ALIGNED = {     /* map 205 */
    { 750, 704, 372, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap206[2] ALIGNED = {     /* map 206 */
    { 750, 128, 212, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap207[2] ALIGNED = {     /* map 207 */
    { 750, 416, 88, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap208[2] ALIGNED = {     /* map 208 */
    { 750, 576, 56, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap209[2] ALIGNED = {     /* map 209 */
    { 750, 192, 56, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap210[2] ALIGNED = {     /* map 210 */
    { 750, 672, 216, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap211[2] ALIGNED = {     /* map 211 */
    { 750, 720, 240, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap212[2] ALIGNED = {     /* map 212 */
    { 750, 336, 348, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap213[2] ALIGNED = {     /* map 213 */
    { 750, 64, 308, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap214[2] ALIGNED = {     /* map 214 */
    { 750, 80, 76, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap215[2] ALIGNED = {     /* map 215 */
    { 750, 528, 144, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap216[2] ALIGNED = {     /* map 216 */
    { 749, 488, 328, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap217[1] ALIGNED = {     /* map 217 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap218[2] ALIGNED = {     /* map 218 */
    { 750, 80, 236, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap219[2] ALIGNED = {     /* map 219 */
    { 750, 448, 194, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap220[2] ALIGNED = {     /* map 220 */
    { 750, 608, 180, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap221[2] ALIGNED = {     /* map 221 */
    { 750, 192, 140, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap222[2] ALIGNED = {     /* map 222 */
    { 750, 216, 236, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap223[2] ALIGNED = {     /* map 223 */
    { 750, 264, 228, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap224[2] ALIGNED = {     /* map 224 */
    { 750, 128, 148, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap225[2] ALIGNED = {     /* map 225 */
    { 750, 176, 260, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap226[2] ALIGNED = {     /* map 226 */
    { 750, 400, 84, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap227[3] ALIGNED = {     /* map 227 */
    { 750, 128, 148, 0, 64, 3, 45 },
    { 750, 352, 166, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap228[2] ALIGNED = {     /* map 228 */
    { 750, 544, 68, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap229[2] ALIGNED = {     /* map 229 */
    { 750, 272, 252, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap230[3] ALIGNED = {     /* map 230 */
    { 750, 96, 92, 0, 64, 3, 45 },
    { 750, 384, 268, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap231[1] ALIGNED = {     /* map 231 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap232[2] ALIGNED = {     /* map 232 */
    { 746, 448, 292, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap233[3] ALIGNED = {     /* map 233 */
    { 746, 72, 272, 0, 64, 3, 45 },
    { 746, 168, 160, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap234[2] ALIGNED = {     /* map 234 */
    { 746, 368, 100, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap235[3] ALIGNED = {     /* map 235 */
    { 746, 288, 266, 0, 64, 3, 45 },
    { 746, 512, 252, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap236[3] ALIGNED = {     /* map 236 */
    { 746, 320, 244, 0, 64, 3, 45 },
    { 746, 464, 348, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap237[2] ALIGNED = {     /* map 237 */
    { 746, 632, 156, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap238[2] ALIGNED = {     /* map 238 */
    { 746, 544, 76, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap239[2] ALIGNED = {     /* map 239 */
    { 746, 448, 156, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap240[2] ALIGNED = {     /* map 240 */
    { 748, 280, 200, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap241[2] ALIGNED = {     /* map 241 */
    { 748, 384, 60, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap242[2] ALIGNED = {     /* map 242 */
    { 748, 512, 68, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap243[2] ALIGNED = {     /* map 243 */
    { 748, 48, 204, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap244[3] ALIGNED = {     /* map 244 */
    { 749, 216, 244, 0, 64, 3, 45 },
    { 749, 392, 304, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap245[2] ALIGNED = {     /* map 245 */
    { 749, 328, 116, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap246[2] ALIGNED = {     /* map 246 */
    { 749, 624, 200, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap247[2] ALIGNED = {     /* map 247 */
    { 749, 352, 316, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap248[1] ALIGNED = {     /* map 248 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap249[2] ALIGNED = {     /* map 249 */
    { 748, 352, 242, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap250[3] ALIGNED = {     /* map 250 */
    { 748, 240, 124, 0, 64, 3, 45 },
    { 748, 416, 324, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap251[2] ALIGNED = {     /* map 251 */
    { 748, 336, 156, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap252[2] ALIGNED = {     /* map 252 */
    { 749, 480, 276, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap253[3] ALIGNED = {     /* map 253 */
    { 748, 240, 180, 0, 64, 3, 45 },
    { 748, 272, 356, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap254[3] ALIGNED = {     /* map 254 */
    { 748, 184, 136, 0, 64, 3, 45 },
    { 748, 520, 176, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap255[1] ALIGNED = {     /* map 255 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap256[1] ALIGNED = {     /* map 256 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap257[4] ALIGNED = {     /* map 257 */
    { 747, 314, 230, 0, 64, 3, 45 },
    { 749, 208, 124, 0, 64, 3, 44 },
    { 749, 544, 242, 0, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap258[3] ALIGNED = {     /* map 258 */
    { 749, 256, 300, 0, 64, 3, 45 },
    { 749, 612, 182, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap259[2] ALIGNED = {     /* map 259 */
    { 749, 432, 332, 0, 64, 3, 45 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap260[1] ALIGNED = {     /* map 260 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap261[3] ALIGNED = {     /* map 261 */
    { 747, 528, 348, 0, 64, 3, 45 },
    { 749, 304, 204, 0, 64, 3, 44 },
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap262[1] ALIGNED = {     /* map 262 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap263[1] ALIGNED = {     /* map 263 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};
static const MapSpawn sSpawnsMap264[1] ALIGNED = {     /* map 264 */
    { 0xffff, -1, -1, -1, 0xffff, 0xffff, 0xff },
};

/* 0x0211D54C the list of each map */
const MapSpawn *gMapSpawns[265] = {
    sSpawnsMap0, sSpawnsMap1, sSpawnsMap2, sSpawnsMap3, sSpawnsMap4,
    sSpawnsMap5, sSpawnsMap6, sSpawnsMap7, sSpawnsMap8, sSpawnsMap9,
    sSpawnsMap10, sSpawnsMap11, sSpawnsMap12, sSpawnsMap13, sSpawnsMap14,
    sSpawnsMap15, sSpawnsMap16, sSpawnsMap17, sSpawnsMap18, sSpawnsMap19,
    sSpawnsMap20, sSpawnsMap21, sSpawnsMap22, sSpawnsMap23, sSpawnsMap24,
    sSpawnsMap25, sSpawnsMap26, sSpawnsMap27, sSpawnsMap28, sSpawnsMap29,
    sSpawnsMap30, sSpawnsMap31, sSpawnsMap32, sSpawnsMap33, sSpawnsMap34,
    sSpawnsMap35, sSpawnsMap36, sSpawnsMap37, sSpawnsMap38, sSpawnsMap39,
    sSpawnsMap40, sSpawnsMap41, sSpawnsMap42, sSpawnsMap43, sSpawnsMap44,
    sSpawnsMap45, sSpawnsMap46, sSpawnsMap47, sSpawnsMap48, sSpawnsMap49,
    sSpawnsMap50, sSpawnsMap51, sSpawnsMap52, sSpawnsMap53, sSpawnsMap54,
    sSpawnsMap55, sSpawnsMap56, sSpawnsMap57, sSpawnsMap58, sSpawnsMap59,
    sSpawnsMap60, sSpawnsMap61, sSpawnsMap62, sSpawnsMap63, sSpawnsMap64,
    sSpawnsMap65, sSpawnsMap66, sSpawnsMap67, sSpawnsMap68, sSpawnsMap69,
    sSpawnsMap70, sSpawnsMap71, sSpawnsMap72, sSpawnsMap73, sSpawnsMap74,
    sSpawnsMap75, sSpawnsMap76, sSpawnsMap77, sSpawnsMap78, sSpawnsMap79,
    sSpawnsMap80, sSpawnsMap81, sSpawnsMap82, sSpawnsMap83, sSpawnsMap84,
    sSpawnsMap85, sSpawnsMap86, sSpawnsMap87, sSpawnsMap88, sSpawnsMap89,
    sSpawnsMap90, sSpawnsMap91, sSpawnsMap92, sSpawnsMap93, sSpawnsMap94,
    sSpawnsMap95, sSpawnsMap96, sSpawnsMap97, sSpawnsMap98, sSpawnsMap99,
    sSpawnsMap100, sSpawnsMap101, sSpawnsMap102, sSpawnsMap103, sSpawnsMap104,
    sSpawnsMap105, sSpawnsMap106, sSpawnsMap107, sSpawnsMap108, sSpawnsMap109,
    sSpawnsMap110, sSpawnsMap111, sSpawnsMap112, sSpawnsMap113, sSpawnsMap114,
    sSpawnsMap115, sSpawnsMap116, sSpawnsMap117, sSpawnsMap118, sSpawnsMap119,
    sSpawnsMap120, sSpawnsMap121, sSpawnsMap122, sSpawnsMap123, sSpawnsMap124,
    sSpawnsMap125, sSpawnsMap126, sSpawnsMap127, sSpawnsMap128, sSpawnsMap129,
    sSpawnsMap130, sSpawnsMap131, sSpawnsMap132, sSpawnsMap133, sSpawnsMap134,
    sSpawnsMap135, sSpawnsMap136, sSpawnsMap137, sSpawnsMap138, sSpawnsMap139,
    sSpawnsMap140, sSpawnsMap141, sSpawnsMap142, sSpawnsMap143, sSpawnsMap144,
    sSpawnsMap145, sSpawnsMap146, sSpawnsMap147, sSpawnsMap148, sSpawnsMap149,
    sSpawnsMap150, sSpawnsMap151, sSpawnsMap152, sSpawnsMap153, sSpawnsMap154,
    sSpawnsMap155, sSpawnsMap156, sSpawnsMap157, sSpawnsMap158, sSpawnsMap159,
    sSpawnsMap160, sSpawnsMap161, sSpawnsMap162, sSpawnsMap163, sSpawnsMap164,
    sSpawnsMap165, sSpawnsMap166, sSpawnsMap167, sSpawnsMap168, sSpawnsMap169,
    sSpawnsMap170, sSpawnsMap171, sSpawnsMap172, sSpawnsMap173, sSpawnsMap174,
    sSpawnsMap175, sSpawnsMap176, sSpawnsMap177, sSpawnsMap178, sSpawnsMap179,
    sSpawnsMap180, sSpawnsMap181, sSpawnsMap182, sSpawnsMap183, sSpawnsMap184,
    sSpawnsMap185, sSpawnsMap186, sSpawnsMap187, sSpawnsMap188, sSpawnsMap189,
    sSpawnsMap190, sSpawnsMap191, sSpawnsMap192, sSpawnsMap193, sSpawnsMap194,
    sSpawnsMap195, sSpawnsMap196, sSpawnsMap197, sSpawnsMap198, sSpawnsMap199,
    sSpawnsMap200, sSpawnsMap201, sSpawnsMap202, sSpawnsMap203, sSpawnsMap204,
    sSpawnsMap205, sSpawnsMap206, sSpawnsMap207, sSpawnsMap208, sSpawnsMap209,
    sSpawnsMap210, sSpawnsMap211, sSpawnsMap212, sSpawnsMap213, sSpawnsMap214,
    sSpawnsMap215, sSpawnsMap216, sSpawnsMap217, sSpawnsMap218, sSpawnsMap219,
    sSpawnsMap220, sSpawnsMap221, sSpawnsMap222, sSpawnsMap223, sSpawnsMap224,
    sSpawnsMap225, sSpawnsMap226, sSpawnsMap227, sSpawnsMap228, sSpawnsMap229,
    sSpawnsMap230, sSpawnsMap231, sSpawnsMap232, sSpawnsMap233, sSpawnsMap234,
    sSpawnsMap235, sSpawnsMap236, sSpawnsMap237, sSpawnsMap238, sSpawnsMap239,
    sSpawnsMap240, sSpawnsMap241, sSpawnsMap242, sSpawnsMap243, sSpawnsMap244,
    sSpawnsMap245, sSpawnsMap246, sSpawnsMap247, sSpawnsMap248, sSpawnsMap249,
    sSpawnsMap250, sSpawnsMap251, sSpawnsMap252, sSpawnsMap253, sSpawnsMap254,
    sSpawnsMap255, sSpawnsMap256, sSpawnsMap257, sSpawnsMap258, sSpawnsMap259,
    sSpawnsMap260, sSpawnsMap261, sSpawnsMap262, sSpawnsMap263, sSpawnsMap264,
};

/* 0x020FEDD8 the files of each kind of character: { pictures, animations, colours, collision mask }, numbers in the
 * MCHR_... pack files. The users reach each column through an address of its own (gCharacterAnimIds, gCharacterPaletteIds and
 * gCharacterMaskIds in characters.h). */
const CharacterFiles gCharacterImageIds[906] = {
    { 0, 0, 0, NO_MASK },
    { 1, 1, 1, NO_MASK },
    { 2, 2, 2, NO_MASK },
    { 3, 3, 3, NO_MASK },
    { 4, 4, 4, NO_MASK },
    { 5, 5, 5, NO_MASK },
    { 6, 6, 6, NO_MASK },
    { 7, 7, 7, NO_MASK },
    { 8, 8, 8, NO_MASK },
    { 9, 9, 9, NO_MASK },
    { 10, 10, 10, NO_MASK },
    { 11, 11, 11, NO_MASK },
    { 12, 12, 12, NO_MASK },
    { 13, 13, 13, NO_MASK },
    { 14, 14, 14, NO_MASK },
    { 15, 15, 15, NO_MASK },
    { 16, 16, 16, NO_MASK },
    { 17, 17, 17, NO_MASK },
    { 18, 18, 18, NO_MASK },
    { 19, 19, 19, NO_MASK },
    { 20, 20, 20, NO_MASK },
    { 21, 21, 21, NO_MASK },
    { 22, 22, 22, NO_MASK },
    { 23, 23, 23, NO_MASK },
    { 24, 24, 24, NO_MASK },
    { 25, 25, 25, NO_MASK },
    { 26, 26, 26, NO_MASK },
    { 27, 27, 27, NO_MASK },
    { 28, 28, 28, NO_MASK },
    { 29, 29, 29, NO_MASK },
    { 30, 30, 30, NO_MASK },
    { 31, 31, 31, NO_MASK },
    { 32, 32, 32, NO_MASK },
    { 33, 33, 33, NO_MASK },
    { 34, 34, 34, NO_MASK },
    { 35, 35, 35, NO_MASK },
    { 36, 36, 36, NO_MASK },
    { 37, 37, 37, NO_MASK },
    { 38, 38, 38, NO_MASK },
    { 39, 39, 39, NO_MASK },
    { 40, 40, 40, NO_MASK },
    { 41, 41, 41, NO_MASK },
    { 42, 42, 42, NO_MASK },
    { 43, 43, 43, NO_MASK },
    { 44, 44, 44, NO_MASK },
    { 45, 45, 45, NO_MASK },
    { 46, 46, 46, NO_MASK },
    { 47, 47, 47, NO_MASK },
    { 48, 48, 48, NO_MASK },
    { 49, 49, 49, NO_MASK },
    { 50, 50, 50, NO_MASK },
    { 51, 51, 51, NO_MASK },
    { 52, 52, 52, NO_MASK },
    { 53, 53, 53, NO_MASK },
    { 54, 54, 54, NO_MASK },
    { 55, 55, 55, NO_MASK },
    { 56, 56, 56, NO_MASK },
    { 57, 57, 57, NO_MASK },
    { 58, 58, 58, NO_MASK },
    { 59, 59, 59, NO_MASK },
    { 60, 60, 60, NO_MASK },
    { 61, 61, 61, NO_MASK },
    { 62, 62, 62, NO_MASK },
    { 63, 63, 63, NO_MASK },
    { 64, 64, 64, NO_MASK },
    { 65, 65, 65, NO_MASK },
    { 66, 66, 66, NO_MASK },
    { 67, 67, 67, NO_MASK },
    { 68, 68, 68, NO_MASK },
    { 69, 69, 69, NO_MASK },
    { 70, 70, 70, NO_MASK },
    { 71, 71, 71, NO_MASK },
    { 72, 72, 72, NO_MASK },
    { 73, 73, 73, NO_MASK },
    { 74, 74, 74, NO_MASK },
    { 75, 75, 75, NO_MASK },
    { 76, 76, 76, NO_MASK },
    { 77, 77, 77, NO_MASK },
    { 78, 78, 78, NO_MASK },
    { 79, 79, 79, NO_MASK },
    { 80, 80, 80, NO_MASK },
    { 81, 81, 81, NO_MASK },
    { 82, 82, 82, NO_MASK },
    { 83, 83, 83, NO_MASK },
    { 84, 84, 84, NO_MASK },
    { 85, 85, 85, NO_MASK },
    { 86, 86, 86, NO_MASK },
    { 87, 87, 87, NO_MASK },
    { 88, 88, 88, NO_MASK },
    { 89, 89, 89, NO_MASK },
    { 90, 90, 90, NO_MASK },
    { 91, 91, 91, NO_MASK },
    { 92, 92, 92, NO_MASK },
    { 93, 93, 93, NO_MASK },
    { 94, 94, 94, NO_MASK },
    { 95, 95, 95, NO_MASK },
    { 96, 96, 96, NO_MASK },
    { 97, 97, 97, NO_MASK },
    { 98, 98, 98, NO_MASK },
    { 99, 99, 99, NO_MASK },
    { 100, 100, 100, NO_MASK },
    { 101, 101, 101, NO_MASK },
    { 102, 102, 102, NO_MASK },
    { 103, 103, 103, NO_MASK },
    { 104, 104, 104, NO_MASK },
    { 105, 105, 105, NO_MASK },
    { 106, 106, 106, NO_MASK },
    { 107, 107, 107, NO_MASK },
    { 108, 108, 108, NO_MASK },
    { 109, 109, 109, NO_MASK },
    { 110, 110, 110, NO_MASK },
    { 111, 111, 111, NO_MASK },
    { 112, 112, 112, NO_MASK },
    { 113, 113, 113, NO_MASK },
    { 114, 114, 114, NO_MASK },
    { 115, 115, 115, NO_MASK },
    { 116, 116, 116, NO_MASK },
    { 117, 117, 117, NO_MASK },
    { 118, 118, 118, NO_MASK },
    { 119, 119, 119, NO_MASK },
    { 120, 120, 120, NO_MASK },
    { 121, 121, 121, NO_MASK },
    { 122, 122, 122, NO_MASK },
    { 123, 123, 123, NO_MASK },
    { 124, 124, 124, NO_MASK },
    { 125, 125, 125, NO_MASK },
    { 126, 126, 126, NO_MASK },
    { 127, 127, 127, NO_MASK },
    { 128, 128, 128, NO_MASK },
    { 129, 129, 129, NO_MASK },
    { 130, 130, 130, NO_MASK },
    { 131, 131, 131, NO_MASK },
    { 132, 132, 132, NO_MASK },
    { 133, 133, 133, NO_MASK },
    { 134, 134, 134, NO_MASK },
    { 135, 135, 135, NO_MASK },
    { 136, 136, 136, NO_MASK },
    { 137, 137, 137, NO_MASK },
    { 138, 138, 138, NO_MASK },
    { 139, 139, 139, NO_MASK },
    { 140, 140, 140, NO_MASK },
    { 141, 141, 141, NO_MASK },
    { 142, 142, 142, NO_MASK },
    { 143, 143, 143, NO_MASK },
    { 144, 144, 144, NO_MASK },
    { 145, 145, 145, NO_MASK },
    { 146, 146, 146, NO_MASK },
    { 147, 147, 147, NO_MASK },
    { 148, 148, 148, NO_MASK },
    { 149, 149, 149, NO_MASK },
    { 150, 150, 150, NO_MASK },
    { 151, 151, 151, NO_MASK },
    { 152, 152, 152, NO_MASK },
    { 153, 153, 153, NO_MASK },
    { 154, 154, 154, NO_MASK },
    { 155, 155, 155, NO_MASK },
    { 156, 156, 156, NO_MASK },
    { 157, 157, 157, NO_MASK },
    { 158, 158, 158, NO_MASK },
    { 159, 159, 159, NO_MASK },
    { 160, 160, 160, NO_MASK },
    { 161, 161, 161, NO_MASK },
    { 162, 162, 162, NO_MASK },
    { 163, 163, 163, NO_MASK },
    { 164, 164, 164, NO_MASK },
    { 165, 165, 165, NO_MASK },
    { 166, 166, 166, NO_MASK },
    { 167, 167, 167, NO_MASK },
    { 168, 168, 168, NO_MASK },
    { 169, 169, 169, NO_MASK },
    { 170, 170, 170, NO_MASK },
    { 171, 171, 171, NO_MASK },
    { 172, 172, 172, NO_MASK },
    { 173, 173, 173, NO_MASK },
    { 174, 174, 174, NO_MASK },
    { 175, 175, 175, NO_MASK },
    { 176, 176, 176, NO_MASK },
    { 177, 177, 177, NO_MASK },
    { 178, 178, 178, NO_MASK },
    { 179, 179, 179, NO_MASK },
    { 180, 180, 180, NO_MASK },
    { 181, 181, 181, NO_MASK },
    { 182, 182, 182, NO_MASK },
    { 183, 183, 183, NO_MASK },
    { 184, 184, 184, NO_MASK },
    { 185, 185, 185, NO_MASK },
    { 186, 186, 186, NO_MASK },
    { 187, 187, 187, NO_MASK },
    { 188, 188, 188, NO_MASK },
    { 189, 189, 189, NO_MASK },
    { 190, 190, 190, NO_MASK },
    { 191, 191, 191, NO_MASK },
    { 192, 192, 192, NO_MASK },
    { 193, 193, 193, NO_MASK },
    { 194, 194, 194, NO_MASK },
    { 195, 195, 195, NO_MASK },
    { 196, 196, 196, NO_MASK },
    { 197, 197, 197, NO_MASK },
    { 198, 198, 198, NO_MASK },
    { 199, 199, 199, NO_MASK },
    { 200, 200, 200, NO_MASK },
    { 201, 201, 201, NO_MASK },
    { 202, 202, 202, NO_MASK },
    { 203, 203, 203, NO_MASK },
    { 204, 204, 204, NO_MASK },
    { 205, 205, 205, NO_MASK },
    { 206, 206, 206, NO_MASK },
    { 207, 207, 207, NO_MASK },
    { 208, 208, 208, NO_MASK },
    { 209, 209, 209, NO_MASK },
    { 210, 210, 210, NO_MASK },
    { 211, 211, 211, NO_MASK },
    { 212, 212, 212, NO_MASK },
    { 213, 213, 213, NO_MASK },
    { 214, 214, 214, NO_MASK },
    { 215, 215, 215, NO_MASK },
    { 216, 216, 216, NO_MASK },
    { 217, 217, 217, NO_MASK },
    { 218, 218, 218, NO_MASK },
    { 219, 219, 219, NO_MASK },
    { 220, 220, 220, NO_MASK },
    { 221, 221, 221, NO_MASK },
    { 222, 222, 222, NO_MASK },
    { 223, 223, 223, NO_MASK },
    { 224, 224, 224, NO_MASK },
    { 225, 225, 225, NO_MASK },
    { 226, 226, 226, NO_MASK },
    { 227, 227, 227, NO_MASK },
    { 228, 228, 228, NO_MASK },
    { 229, 229, 229, NO_MASK },
    { 230, 230, 230, NO_MASK },
    { 231, 231, 231, NO_MASK },
    { 232, 232, 232, NO_MASK },
    { 233, 233, 233, NO_MASK },
    { 234, 234, 234, NO_MASK },
    { 235, 235, 235, NO_MASK },
    { 236, 236, 236, NO_MASK },
    { 237, 237, 237, NO_MASK },
    { 238, 238, 238, NO_MASK },
    { 239, 239, 239, NO_MASK },
    { 240, 240, 240, NO_MASK },
    { 241, 241, 241, NO_MASK },
    { 242, 242, 242, NO_MASK },
    { 243, 243, 243, NO_MASK },
    { 244, 244, 244, NO_MASK },
    { 245, 245, 245, NO_MASK },
    { 246, 246, 246, NO_MASK },
    { 247, 247, 247, NO_MASK },
    { 248, 248, 248, NO_MASK },
    { 249, 249, 249, NO_MASK },
    { 250, 250, 250, NO_MASK },
    { 251, 251, 251, NO_MASK },
    { 252, 252, 252, NO_MASK },
    { 253, 253, 253, NO_MASK },
    { 254, 254, 254, NO_MASK },
    { 255, 255, 255, NO_MASK },
    { 256, 256, 256, NO_MASK },
    { 257, 257, 257, NO_MASK },
    { 258, 258, 258, NO_MASK },
    { 259, 259, 259, NO_MASK },
    { 260, 260, 260, NO_MASK },
    { 261, 261, 261, NO_MASK },
    { 262, 262, 262, NO_MASK },
    { 263, 263, 263, NO_MASK },
    { 264, 264, 264, NO_MASK },
    { 265, 265, 265, NO_MASK },
    { 266, 266, 266, NO_MASK },
    { 267, 267, 267, NO_MASK },
    { 268, 268, 268, NO_MASK },
    { 269, 269, 269, NO_MASK },
    { 270, 270, 270, NO_MASK },
    { 271, 271, 271, NO_MASK },
    { 272, 272, 272, NO_MASK },
    { 273, 273, 273, NO_MASK },
    { 274, 274, 274, NO_MASK },
    { 275, 275, 275, NO_MASK },
    { 276, 276, 276, NO_MASK },
    { 277, 277, 277, NO_MASK },
    { 278, 278, 278, NO_MASK },
    { 279, 279, 279, NO_MASK },
    { 280, 280, 280, NO_MASK },
    { 281, 281, 281, NO_MASK },
    { 282, 282, 282, NO_MASK },
    { 283, 283, 283, NO_MASK },
    { 284, 284, 284, NO_MASK },
    { 285, 285, 285, NO_MASK },
    { 286, 286, 286, NO_MASK },
    { 287, 287, 287, NO_MASK },
    { 288, 288, 288, NO_MASK },
    { 289, 289, 289, NO_MASK },
    { 290, 290, 290, NO_MASK },
    { 291, 291, 291, NO_MASK },
    { 292, 292, 292, NO_MASK },
    { 293, 293, 293, NO_MASK },
    { 294, 294, 294, NO_MASK },
    { 295, 295, 295, NO_MASK },
    { 296, 296, 296, NO_MASK },
    { 297, 297, 297, NO_MASK },
    { 298, 298, 298, NO_MASK },
    { 299, 299, 299, NO_MASK },
    { 300, 300, 300, NO_MASK },
    { 301, 301, 301, NO_MASK },
    { 302, 302, 302, NO_MASK },
    { 303, 303, 303, NO_MASK },
    { 304, 304, 304, NO_MASK },
    { 305, 305, 305, NO_MASK },
    { 306, 306, 306, NO_MASK },
    { 307, 307, 307, NO_MASK },
    { 308, 308, 308, NO_MASK },
    { 309, 309, 309, NO_MASK },
    { 310, 310, 310, NO_MASK },
    { 311, 311, 311, NO_MASK },
    { 312, 312, 312, NO_MASK },
    { 313, 313, 313, NO_MASK },
    { 314, 314, 314, NO_MASK },
    { 315, 315, 315, NO_MASK },
    { 316, 316, 316, NO_MASK },
    { 317, 317, 317, NO_MASK },
    { 318, 318, 318, NO_MASK },
    { 319, 319, 319, NO_MASK },
    { 320, 320, 320, NO_MASK },
    { 321, 321, 321, NO_MASK },
    { 322, 322, 322, NO_MASK },
    { 323, 323, 323, NO_MASK },
    { 324, 324, 324, NO_MASK },
    { 325, 325, 325, NO_MASK },
    { 326, 326, 326, NO_MASK },
    { 327, 327, 327, NO_MASK },
    { 328, 328, 328, NO_MASK },
    { 329, 329, 329, NO_MASK },
    { 330, 330, 330, NO_MASK },
    { 331, 331, 331, NO_MASK },
    { 332, 332, 332, NO_MASK },
    { 333, 333, 333, NO_MASK },
    { 334, 334, 334, NO_MASK },
    { 335, 335, 335, NO_MASK },
    { 336, 336, 336, NO_MASK },
    { 337, 337, 337, NO_MASK },
    { 338, 338, 338, NO_MASK },
    { 339, 339, 339, NO_MASK },
    { 340, 340, 340, NO_MASK },
    { 341, 341, 341, NO_MASK },
    { 342, 342, 342, NO_MASK },
    { 343, 343, 343, NO_MASK },
    { 344, 344, 344, NO_MASK },
    { 345, 345, 345, NO_MASK },
    { 346, 346, 346, NO_MASK },
    { 347, 347, 347, NO_MASK },
    { 348, 348, 348, NO_MASK },
    { 349, 349, 349, NO_MASK },
    { 350, 350, 350, NO_MASK },
    { 351, 351, 351, NO_MASK },
    { 352, 352, 352, NO_MASK },
    { 353, 353, 353, NO_MASK },
    { 354, 354, 354, NO_MASK },
    { 355, 355, 355, NO_MASK },
    { 356, 356, 356, NO_MASK },
    { 357, 357, 357, NO_MASK },
    { 358, 358, 358, NO_MASK },
    { 359, 359, 359, NO_MASK },
    { 360, 360, 360, NO_MASK },
    { 361, 361, 361, NO_MASK },
    { 362, 362, 362, NO_MASK },
    { 363, 363, 363, NO_MASK },
    { 364, 364, 364, NO_MASK },
    { 365, 365, 365, NO_MASK },
    { 366, 366, 366, NO_MASK },
    { 367, 367, 367, NO_MASK },
    { 368, 368, 368, NO_MASK },
    { 369, 369, 369, NO_MASK },
    { 370, 370, 370, NO_MASK },
    { 371, 371, 371, NO_MASK },
    { 372, 372, 372, NO_MASK },
    { 373, 373, 373, NO_MASK },
    { 374, 374, 374, NO_MASK },
    { 375, 375, 375, NO_MASK },
    { 376, 376, 376, NO_MASK },
    { 377, 377, 377, NO_MASK },
    { 378, 378, 378, NO_MASK },
    { 379, 379, 379, NO_MASK },
    { 380, 380, 380, NO_MASK },
    { 381, 381, 381, NO_MASK },
    { 382, 382, 382, NO_MASK },
    { 383, 383, 383, NO_MASK },
    { 384, 384, 384, NO_MASK },
    { 385, 385, 385, NO_MASK },
    { 386, 386, 386, NO_MASK },
    { 387, 387, 387, NO_MASK },
    { 388, 388, 388, NO_MASK },
    { 389, 389, 389, NO_MASK },
    { 390, 390, 390, NO_MASK },
    { 391, 391, 391, NO_MASK },
    { 392, 392, 392, NO_MASK },
    { 393, 393, 393, NO_MASK },
    { 394, 394, 394, NO_MASK },
    { 395, 395, 395, NO_MASK },
    { 396, 396, 396, NO_MASK },
    { 397, 397, 397, NO_MASK },
    { 398, 398, 398, NO_MASK },
    { 399, 399, 399, NO_MASK },
    { 400, 400, 400, NO_MASK },
    { 401, 401, 401, NO_MASK },
    { 402, 402, 402, NO_MASK },
    { 403, 403, 403, NO_MASK },
    { 404, 404, 404, NO_MASK },
    { 405, 405, 405, NO_MASK },
    { 406, 406, 406, NO_MASK },
    { 407, 407, 407, NO_MASK },
    { 408, 408, 408, NO_MASK },
    { 409, 409, 409, NO_MASK },
    { 410, 410, 410, NO_MASK },
    { 411, 411, 411, NO_MASK },
    { 412, 412, 412, NO_MASK },
    { 413, 413, 413, NO_MASK },
    { 414, 414, 414, NO_MASK },
    { 415, 415, 415, NO_MASK },
    { 416, 416, 416, NO_MASK },
    { 417, 417, 417, NO_MASK },
    { 418, 418, 418, NO_MASK },
    { 419, 419, 419, NO_MASK },
    { 420, 420, 420, NO_MASK },
    { 421, 421, 421, NO_MASK },
    { 422, 422, 422, NO_MASK },
    { 423, 423, 423, NO_MASK },
    { 424, 424, 424, NO_MASK },
    { 425, 425, 425, NO_MASK },
    { 426, 426, 426, NO_MASK },
    { 427, 427, 427, NO_MASK },
    { 428, 428, 428, NO_MASK },
    { 429, 429, 429, NO_MASK },
    { 430, 430, 430, NO_MASK },
    { 431, 431, 431, NO_MASK },
    { 432, 432, 432, NO_MASK },
    { 433, 433, 433, NO_MASK },
    { 434, 434, 434, NO_MASK },
    { 435, 435, 435, NO_MASK },
    { 436, 436, 436, NO_MASK },
    { 437, 437, 437, NO_MASK },
    { 438, 438, 438, NO_MASK },
    { 439, 439, 439, NO_MASK },
    { 440, 440, 440, NO_MASK },
    { 441, 441, 441, NO_MASK },
    { 442, 442, 442, NO_MASK },
    { 443, 443, 443, NO_MASK },
    { 444, 444, 444, NO_MASK },
    { 445, 445, 445, NO_MASK },
    { 446, 446, 446, NO_MASK },
    { 447, 447, 447, NO_MASK },
    { 448, 448, 448, NO_MASK },
    { 449, 449, 449, NO_MASK },
    { 450, 450, 450, NO_MASK },
    { 451, 451, 451, NO_MASK },
    { 452, 452, 452, NO_MASK },
    { 453, 453, 453, NO_MASK },
    { 454, 454, 454, NO_MASK },
    { 455, 455, 455, NO_MASK },
    { 456, 456, 456, NO_MASK },
    { 457, 457, 457, NO_MASK },
    { 458, 458, 458, NO_MASK },
    { 459, 459, 459, NO_MASK },
    { 460, 460, 460, NO_MASK },
    { 461, 461, 461, NO_MASK },
    { 462, 462, 462, NO_MASK },
    { 463, 463, 463, NO_MASK },
    { 464, 464, 464, NO_MASK },
    { 465, 465, 465, NO_MASK },
    { 466, 466, 466, NO_MASK },
    { 467, 467, 467, NO_MASK },
    { 468, 468, 468, NO_MASK },
    { 469, 469, 469, NO_MASK },
    { 470, 470, 470, NO_MASK },
    { 471, 471, 471, NO_MASK },
    { 472, 472, 472, NO_MASK },
    { 473, 473, 473, NO_MASK },
    { 474, 474, 474, NO_MASK },
    { 475, 475, 475, NO_MASK },
    { 476, 476, 476, NO_MASK },
    { 477, 477, 477, NO_MASK },
    { 478, 478, 478, NO_MASK },
    { 479, 479, 479, NO_MASK },
    { 480, 480, 480, NO_MASK },
    { 481, 481, 481, NO_MASK },
    { 482, 482, 482, NO_MASK },
    { 483, 483, 483, NO_MASK },
    { 484, 484, 484, NO_MASK },
    { 485, 485, 485, NO_MASK },
    { 486, 486, 486, NO_MASK },
    { 487, 487, 487, NO_MASK },
    { 488, 488, 488, NO_MASK },
    { 489, 489, 489, NO_MASK },
    { 490, 490, 490, NO_MASK },
    { 491, 491, 491, NO_MASK },
    { 492, 492, 492, NO_MASK },
    { 493, 493, 493, NO_MASK },
    { 494, 494, 494, NO_MASK },
    { 495, 495, 495, NO_MASK },
    { 496, 496, 496, NO_MASK },
    { 497, 497, 497, NO_MASK },
    { 498, 498, 498, NO_MASK },
    { 499, 499, 499, NO_MASK },
    { 500, 500, 500, NO_MASK },
    { 501, 501, 501, NO_MASK },
    { 502, 502, 502, NO_MASK },
    { 503, 503, 503, NO_MASK },
    { 504, 504, 504, NO_MASK },
    { 505, 505, 505, NO_MASK },
    { 506, 506, 506, NO_MASK },
    { 507, 507, 507, NO_MASK },
    { 508, 508, 508, NO_MASK },
    { 509, 509, 509, NO_MASK },
    { 510, 510, 510, NO_MASK },
    { 511, 511, 511, NO_MASK },
    { 512, 512, 512, NO_MASK },
    { 513, 513, 513, NO_MASK },
    { 514, 514, 514, NO_MASK },
    { 515, 515, 515, NO_MASK },
    { 516, 516, 516, NO_MASK },
    { 517, 517, 517, NO_MASK },
    { 518, 518, 518, NO_MASK },
    { 519, 519, 519, NO_MASK },
    { 520, 520, 520, NO_MASK },
    { 521, 521, 521, NO_MASK },
    { 522, 522, 522, NO_MASK },
    { 523, 523, 523, NO_MASK },
    { 524, 524, 524, NO_MASK },
    { 525, 525, 525, NO_MASK },
    { 526, 526, 526, NO_MASK },
    { 527, 527, 527, NO_MASK },
    { 528, 528, 528, NO_MASK },
    { 529, 529, 529, NO_MASK },
    { 530, 530, 530, NO_MASK },
    { 531, 531, 531, NO_MASK },
    { 532, 532, 532, NO_MASK },
    { 533, 533, 533, NO_MASK },
    { 534, 534, 534, NO_MASK },
    { 535, 535, 535, NO_MASK },
    { 536, 536, 536, NO_MASK },
    { 537, 537, 537, NO_MASK },
    { 538, 538, 538, NO_MASK },
    { 539, 539, 539, NO_MASK },
    { 540, 540, 540, NO_MASK },
    { 541, 541, 541, NO_MASK },
    { 542, 542, 542, NO_MASK },
    { 543, 543, 543, NO_MASK },
    { 544, 544, 544, NO_MASK },
    { 545, 545, 545, NO_MASK },
    { 546, 546, 546, NO_MASK },
    { 547, 547, 547, NO_MASK },
    { 548, 548, 548, NO_MASK },
    { 549, 549, 549, NO_MASK },
    { 550, 550, 550, NO_MASK },
    { 551, 551, 551, NO_MASK },
    { 552, 552, 552, NO_MASK },
    { 553, 553, 553, NO_MASK },
    { 554, 554, 554, NO_MASK },
    { 555, 555, 555, NO_MASK },
    { 556, 556, 556, NO_MASK },
    { 557, 557, 557, NO_MASK },
    { 558, 558, 558, NO_MASK },
    { 559, 559, 559, NO_MASK },
    { 560, 560, 560, NO_MASK },
    { 561, 561, 561, NO_MASK },
    { 562, 562, 562, NO_MASK },
    { 563, 563, 563, NO_MASK },
    { 564, 564, 564, NO_MASK },
    { 565, 565, 565, NO_MASK },
    { 566, 566, 566, NO_MASK },
    { 567, 567, 567, NO_MASK },
    { 568, 568, 568, NO_MASK },
    { 569, 569, 569, NO_MASK },
    { 570, 570, 570, NO_MASK },
    { 571, 571, 571, NO_MASK },
    { 572, 572, 572, NO_MASK },
    { 573, 573, 573, NO_MASK },
    { 574, 574, 574, NO_MASK },
    { 575, 575, 575, NO_MASK },
    { 576, 576, 576, NO_MASK },
    { 577, 577, 577, NO_MASK },
    { 578, 578, 578, NO_MASK },
    { 579, 579, 579, NO_MASK },
    { 580, 580, 580, NO_MASK },
    { 581, 581, 581, NO_MASK },
    { 582, 582, 582, NO_MASK },
    { 583, 583, 583, NO_MASK },
    { 584, 584, 584, NO_MASK },
    { 585, 585, 585, NO_MASK },
    { 586, 586, 586, NO_MASK },
    { 587, 587, 587, NO_MASK },
    { 588, 588, 588, NO_MASK },
    { 589, 589, 589, NO_MASK },
    { 590, 590, 590, NO_MASK },
    { 591, 591, 591, NO_MASK },
    { 592, 592, 592, NO_MASK },
    { 593, 593, 593, NO_MASK },
    { 594, 594, 594, NO_MASK },
    { 595, 595, 595, NO_MASK },
    { 596, 596, 596, NO_MASK },
    { 597, 597, 597, NO_MASK },
    { 598, 598, 598, NO_MASK },
    { 599, 599, 599, NO_MASK },
    { 600, 600, 600, NO_MASK },
    { 601, 601, 601, NO_MASK },
    { 602, 602, 602, NO_MASK },
    { 603, 603, 603, NO_MASK },
    { 604, 604, 604, NO_MASK },
    { 605, 605, 605, NO_MASK },
    { 606, 606, 606, NO_MASK },
    { 607, 607, 607, NO_MASK },
    { 608, 608, 608, NO_MASK },
    { 609, 609, 609, NO_MASK },
    { 610, 610, 610, NO_MASK },
    { 611, 611, 611, NO_MASK },
    { 612, 612, 612, NO_MASK },
    { 613, 613, 613, NO_MASK },
    { 614, 614, 614, NO_MASK },
    { 615, 615, 615, NO_MASK },
    { 616, 616, 616, NO_MASK },
    { 617, 617, 617, NO_MASK },
    { 618, 618, 618, NO_MASK },
    { 619, 619, 619, NO_MASK },
    { 620, 620, 620, NO_MASK },
    { 621, 621, 621, NO_MASK },
    { 622, 622, 622, NO_MASK },
    { 623, 623, 623, NO_MASK },
    { 624, 624, 624, NO_MASK },
    { 625, 625, 625, NO_MASK },
    { 626, 626, 626, NO_MASK },
    { 627, 627, 627, NO_MASK },
    { 628, 628, 628, NO_MASK },
    { 629, 629, 629, NO_MASK },
    { 630, 630, 630, NO_MASK },
    { 631, 631, 631, NO_MASK },
    { 632, 632, 632, NO_MASK },
    { 633, 633, 633, NO_MASK },
    { 634, 634, 634, NO_MASK },
    { 635, 635, 635, NO_MASK },
    { 636, 636, 636, NO_MASK },
    { 637, 637, 637, NO_MASK },
    { 638, 638, 638, NO_MASK },
    { 639, 639, 639, NO_MASK },
    { 640, 640, 640, NO_MASK },
    { 641, 641, 641, NO_MASK },
    { 642, 642, 642, NO_MASK },
    { 643, 643, 643, NO_MASK },
    { 644, 644, 644, NO_MASK },
    { 645, 645, 645, NO_MASK },
    { 646, 646, 646, NO_MASK },
    { 647, 647, 647, NO_MASK },
    { 648, 648, 648, NO_MASK },
    { 649, 649, 649, NO_MASK },
    { 650, 650, 650, NO_MASK },
    { 651, 651, 651, NO_MASK },
    { 652, 652, 652, NO_MASK },
    { 653, 653, 653, NO_MASK },
    { 654, 654, 654, NO_MASK },
    { 655, 655, 655, NO_MASK },
    { 656, 656, 656, NO_MASK },
    { 657, 657, 657, NO_MASK },
    { 658, 658, 658, NO_MASK },
    { 659, 659, 659, NO_MASK },
    { 660, 660, 660, NO_MASK },
    { 661, 661, 661, NO_MASK },
    { 662, 662, 662, NO_MASK },
    { 662, 662, 663, NO_MASK },
    { 663, 663, 664, NO_MASK },
    { 663, 663, 665, NO_MASK },
    { 664, 664, 666, NO_MASK },
    { 664, 664, 667, NO_MASK },
    { 665, 665, 668, NO_MASK },
    { 666, 666, 669, NO_MASK },
    { 667, 667, 670, NO_MASK },
    { 668, 668, 671, NO_MASK },
    { 669, 669, 672, NO_MASK },
    { 669, 669, 673, NO_MASK },
    { 670, 670, 674, NO_MASK },
    { 670, 670, 675, NO_MASK },
    { 671, 671, 676, NO_MASK },
    { 671, 671, 677, NO_MASK },
    { 672, 672, 678, NO_MASK },
    { 673, 673, 679, NO_MASK },
    { 673, 673, 680, NO_MASK },
    { 674, 674, 681, NO_MASK },
    { 675, 675, 682, NO_MASK },
    { 676, 676, 683, NO_MASK },
    { 677, 677, 684, NO_MASK },
    { 678, 678, 685, 678 },
    { 679, 679, 686, NO_MASK },
    { 680, 680, 687, 680 },
    { 681, 681, 688, 681 },
    { 682, 682, 689, NO_MASK },
    { 683, 683, 690, NO_MASK },
    { 683, 683, 691, NO_MASK },
    { 684, 684, 692, NO_MASK },
    { 685, 685, 693, NO_MASK },
    { 686, 686, 694, NO_MASK },
    { 687, 687, 695, NO_MASK },
    { 687, 687, 696, NO_MASK },
    { 687, 687, 697, NO_MASK },
    { 688, 688, 698, NO_MASK },
    { 688, 688, 699, NO_MASK },
    { 688, 688, 700, NO_MASK },
    { 689, 689, 701, NO_MASK },
    { 690, 690, 702, NO_MASK },
    { 691, 691, 703, NO_MASK },
    { 692, 692, 704, NO_MASK },
    { 693, 693, 705, NO_MASK },
    { 694, 694, 706, NO_MASK },
    { 695, 695, 707, NO_MASK },
    { 696, 696, 708, NO_MASK },
    { 697, 697, 709, NO_MASK },
    { 698, 698, 710, NO_MASK },
    { 699, 699, 711, NO_MASK },
    { 700, 700, 712, NO_MASK },
    { 701, 701, 713, NO_MASK },
    { 702, 702, 714, NO_MASK },
    { 703, 703, 715, NO_MASK },
    { 704, 704, 716, NO_MASK },
    { 705, 705, 717, NO_MASK },
    { 706, 706, 718, NO_MASK },
    { 707, 707, 719, NO_MASK },
    { 708, 708, 720, NO_MASK },
    { 709, 709, 721, NO_MASK },
    { 710, 710, 722, NO_MASK },
    { 711, 711, 723, NO_MASK },
    { 712, 712, 724, NO_MASK },
    { 713, 713, 725, NO_MASK },
    { 714, 714, 726, NO_MASK },
    { 715, 715, 727, NO_MASK },
    { 716, 716, 728, NO_MASK },
    { 717, 717, 729, NO_MASK },
    { 718, 718, 730, NO_MASK },
    { 719, 719, 731, NO_MASK },
    { 720, 720, 732, NO_MASK },
    { 721, 721, 733, NO_MASK },
    { 722, 722, 734, NO_MASK },
    { 723, 723, 735, NO_MASK },
    { 724, 724, 736, NO_MASK },
    { 725, 725, 737, NO_MASK },
    { 726, 726, 738, NO_MASK },
    { 727, 727, 739, NO_MASK },
    { 728, 728, 740, NO_MASK },
    { 729, 729, 741, NO_MASK },
    { 730, 730, 742, NO_MASK },
    { 731, 731, 743, NO_MASK },
    { 732, 732, 744, 732 },
    { 733, 733, 745, 733 },
    { 734, 734, 746, NO_MASK },
    { 735, 735, 747, NO_MASK },
    { 736, 736, 748, NO_MASK },
    { 737, 737, 749, NO_MASK },
    { 738, 738, 750, NO_MASK },
    { 739, 739, 751, 739 },
    { 740, 740, 752, 740 },
    { 741, 741, 753, NO_MASK },
    { 742, 742, 754, NO_MASK },
    { 743, 743, 755, 743 },
    { 744, 744, 756, 744 },
    { 745, 745, 757, 745 },
    { 746, 746, 758, NO_MASK },
    { 747, 747, 759, NO_MASK },
    { 748, 748, 760, 748 },
    { 748, 748, 761, 748 },
    { 748, 748, 762, 748 },
    { 749, 749, 763, 749 },
    { 749, 749, 764, 749 },
    { 750, 750, 765, NO_MASK },
    { 751, 751, 766, NO_MASK },
    { 752, 752, 767, NO_MASK },
    { 753, 753, 768, NO_MASK },
    { 754, 754, 769, 754 },
    { 754, 754, 770, 754 },
    { 755, 755, 771, NO_MASK },
    { 756, 756, 772, 756 },
    { 757, 757, 773, 757 },
    { 758, 758, 774, 758 },
    { 759, 759, 775, 759 },
    { 760, 760, 776, 760 },
    { 761, 761, 777, 761 },
    { 762, 762, 778, 762 },
    { 763, 763, 779, 763 },
    { 764, 764, 780, NO_MASK },
    { 765, 765, 781, 765 },
    { 766, 766, 782, 766 },
    { 767, 767, 783, 767 },
    { 768, 768, 784, 768 },
    { 769, 769, 785, 769 },
    { 770, 770, 786, NO_MASK },
    { 771, 771, 787, 771 },
    { 772, 772, 788, 772 },
    { 773, 773, 789, 773 },
    { 774, 774, 790, NO_MASK },
    { 775, 775, 791, 775 },
    { 776, 776, 792, 776 },
    { 777, 777, 793, NO_MASK },
    { 778, 778, 794, 778 },
    { 779, 779, 795, NO_MASK },
    { 780, 780, 796, 780 },
    { 781, 781, 797, 781 },
    { 782, 782, 798, NO_MASK },
    { 783, 783, 799, 783 },
    { 784, 784, 800, NO_MASK },
    { 785, 785, 801, 785 },
    { 786, 786, 802, 786 },
    { 787, 787, 803, 787 },
    { 788, 788, 804, NO_MASK },
    { 789, 789, 805, 789 },
    { 790, 790, 806, 790 },
    { 791, 791, 807, NO_MASK },
    { 792, 792, 808, 792 },
    { 793, 793, 809, NO_MASK },
    { 794, 794, 810, 794 },
    { 795, 795, 811, 795 },
    { 796, 796, 812, NO_MASK },
    { 797, 797, 813, 797 },
    { 798, 798, 814, NO_MASK },
    { 799, 799, 815, 799 },
    { 800, 800, 816, 800 },
    { 801, 801, 817, 801 },
    { 802, 802, 818, NO_MASK },
    { 803, 803, 819, 803 },
    { 804, 804, 820, 804 },
    { 805, 805, 821, 805 },
    { 806, 806, 822, 806 },
    { 807, 807, 823, NO_MASK },
    { 808, 808, 824, NO_MASK },
    { 809, 809, 825, 809 },
    { 810, 810, 826, 810 },
    { 811, 811, 827, 811 },
    { 812, 812, 828, 812 },
    { 813, 813, 829, NO_MASK },
    { 814, 814, 830, 814 },
    { 815, 815, 831, 815 },
    { 816, 816, 832, 816 },
    { 817, 817, 833, 817 },
    { 818, 818, 834, 818 },
    { 819, 819, 835, 819 },
    { 820, 820, 836, 820 },
    { 821, 821, 837, NO_MASK },
    { 822, 822, 838, NO_MASK },
    { 823, 823, 839, 823 },
    { 824, 824, 840, 824 },
    { 825, 825, 841, 825 },
    { 826, 826, 842, NO_MASK },
    { 827, 827, 843, 827 },
    { 828, 828, 844, 828 },
    { 829, 829, 845, 829 },
    { 830, 830, 846, 830 },
    { 831, 831, 847, 831 },
    { 832, 832, 848, 832 },
    { 833, 833, 849, 833 },
    { 834, 834, 850, NO_MASK },
    { 835, 835, 851, 835 },
    { 836, 836, 852, NO_MASK },
    { 837, 837, 853, 837 },
    { 838, 838, 854, 838 },
    { 839, 839, 855, NO_MASK },
    { 840, 840, 856, NO_MASK },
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
    { 852, 852, 868, NO_MASK },
    { 853, 853, 869, 853 },
    { 854, 854, 870, 854 },
    { 855, 855, 871, 855 },
    { 856, 856, 872, NO_MASK },
    { 857, 857, 873, 857 },
    { 858, 858, 874, 858 },
    { 859, 859, 875, 859 },
    { 860, 860, 876, 860 },
    { 861, 861, 877, 861 },
    { 862, 862, 878, 862 },
    { 863, 863, 879, 863 },
    { 864, 864, 880, 864 },
    { 865, 865, 881, 865 },
    { 866, 866, 882, NO_MASK },
    { 867, 867, 883, NO_MASK },
    { 868, 868, 884, 868 },
    { 869, 869, 885, 869 },
    { 870, 870, 886, 870 },
    { 871, 871, 887, 871 },
    { 872, 872, 888, 872 },
    { 873, 873, 889, 873 },
    { 874, 874, 890, 874 },
    { 875, 875, 891, NO_MASK },
    { 876, 876, 892, 876 },
    { 877, 877, 893, 877 },
    { 878, 878, 894, 878 },
    { 879, 879, 895, NO_MASK },
    { 880, 880, 896, 880 },
    { 881, 881, 897, NO_MASK },
    { 882, 882, 898, NO_MASK },
    { 883, 883, 899, NO_MASK },
    { 884, 884, 900, NO_MASK },
    { 885, 885, 901, NO_MASK },
    { 886, 886, 902, NO_MASK },
    { 887, 887, 903, NO_MASK },
    { 888, 888, 904, NO_MASK },
    { 889, 889, 905, NO_MASK },
};
