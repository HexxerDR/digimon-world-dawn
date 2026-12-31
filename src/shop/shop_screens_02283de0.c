/* Merged source file: ov09 0x02283DE0-0x0228F064, 62 functions, with the file's own
 * variables. Written from src/ov09/func_<ADDR>.c; functions are in ROM order. The four shop screens: items, equipment,
 * farm goods and the Digimon farm.
 *   .text   0x02283DE0-0x0228F064
 *   .rodata 0x0228F064-0x0228F19C   the price and number tables, the start tables of the local arrays
 *   .data   0x02290800-0x02291368   the shops' goods, touch areas, sprite tables
 *   .bss    0x02291380-0x02291508
 * Needs -ipa file: without it the start tables of the local arrays come after all file tables, in the ROM they do not.
 * The definition order of the data is one that gives the ROM's layout ; others would do so too.
 * The two text tables 0x0228F19C and 0x0228F9E0 stand in ov09_data_0228f19c.c.
 * Not decided by the ROM: D_022913B8 as s32[12], and the type of 0x0228C060's id (s32 here, or u8).
 * 0x0228A97C, 0x0228B838 and 0x0228C060 match only in this file. 0x022866FC holds an accepted stand-in, see there. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_args.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_d.h"
#include "shared/arm9_game_e.h"
#include "shared/arm9_game_i.h"
#include "shared/globals.h"
#include "shared/overlay_texts.h"

/* the work area of the four shop screens */
typedef struct {
    u8 pad0[0x1c];
    u8 topPal[0x18];        /* 0x1c */
    u8 subPal[0x18];        /* 0x34 */
    s32 w4c;
    s32 w50;
    u16 opened;             /* 0x54: bit n = window n exists */
    s8 font[0x10];          /* 0x56 */
    u8 window[0x10];        /* 0x66 */
    s8 b76;
    s8 b77;
    u16 h78;                /* state */
    u8 pad7a[2];
    u16 h7c;                /* phase of the open list */
    u16 h7e;                /* row of the buy/sell/leave menu */
    u16 h80;                /* chosen Digimon */
    u16 h82;                /* cursor row */
    u16 h84;                /* row of the Digimon menu */
    u8 pad86[2];
    u16 h88;                /* first visible row */
    u16 h8a;
    u16 h8c;
    u16 h8e;                /* chosen number */
    u16 h90;                /* highest number */
    u16 h92;
    u16 h94;                /* shop */
    u16 h96;
} Shop;

typedef struct {
    u16 kind;               /* 0x00 */
    s32 x;                  /* 0x04 */
    s32 y;                  /* 0x08 */
    s8 font;                /* 0x0c */
    s32 w;                  /* 0x10 */
    s32 h;                  /* 0x14 */
    s32 unk18;              /* 0x18 */
    s32 unk1C;              /* 0x1c */
    u16 unk20;              /* 0x20 */
    u16 unk22;              /* 0x22 */
    u16 unk24;              /* 0x24 */
    u16 tile;               /* 0x26 */
    u16 unk28;              /* 0x28 */
    s32 unk2C;              /* 0x2c */
} WindowParam;

/* record of an item (0x02032D88) */
typedef struct {
    u8 pad0[4];
    s16 h4;                 /* price */
    u8 pad6[0xa];
    u32 b0 : 24;            /* 0x10 */
    u32 b24 : 1;
    u32 b25 : 1;
    u32 b26 : 1;
    u32 b27 : 1;
    u32 b28 : 1;
    u32 b29 : 2;
    u32 b31 : 1;
} ItemRec;

/* record of a piece of equipment (0x02032CCC) */
typedef struct {
    u8 pad0[2];
    u8 level;               /* 0x02 */
    u8 rank;                /* 0x03 */
    u32 w4;                 /* price */
} EquipRec;

/* record of a farm good (0x020CEA54): bytes, copied as a whole */
typedef struct {
    u8 b[12];
} GoodsPrice;

typedef struct {
    u8 pad0[0x84];
    u16 h84;
} Actor;

typedef struct {
    u8 b[4];
} Bytes4;

typedef struct {
    u8 b[12];
} GoodsInfo;

typedef struct {
    s16 x;
    s16 y;
    Bytes4 ids;
} Pos8;

typedef struct {
    u16 v[10];
} Tbl10;

typedef struct {
    u16 v[6];
} Row0228A97C;

typedef struct {
    u16 x0, y0, x1, y1;
} Area;

typedef struct {
    u16 image;
    s16 x;
    s16 y;
    u16 h6;
    u16 h8;
    u16 ha;
    u16 hc;
    u16 he;
} Sprite;

/* The file's own variables and tables. The order is one that gives the ROM's layout (equal sizes: the sort is unstable);
 * others would do so too . Each group of shop lists stands in shop order before its pointer table. */
static u16 D_02291386 = 0;
static Area D_02290C88[8] = {
    {0x48, 0x30, 0xd8, 0x40}, {0x48, 0x40, 0xd8, 0x50}, {0x48, 0x50, 0xd8, 0x60}, {0x48, 0x60, 0xd8, 0x70},
    {0x48, 0x70, 0xd8, 0x80}, {0x48, 0x80, 0xd8, 0x90}, {0x38, 0xa0, 0x60, 0xc0}, {0x10, 0xa0, 0x38, 0xc0},
};
static Area D_02290BC8[8] = {
    {0x48, 0x30, 0xd8, 0x40}, {0x48, 0x40, 0xd8, 0x50}, {0x48, 0x50, 0xd8, 0x60}, {0x48, 0x60, 0xd8, 0x70},
    {0x48, 0x70, 0xd8, 0x80}, {0x48, 0x80, 0xd8, 0x90}, {0x38, 0xa0, 0x60, 0xc0}, {0x10, 0xa0, 0x38, 0xc0},
};

/* the item shops' goods (item ids) */
static u16 D_02290916[] = {0x56, 0x57, 0x58, 0x59, 0x5a, 0x5b, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x6e, 0x71, 0x74, 0x77, 0x7a, 0x84, 0xffff};
static u16 D_022908F0[] = {0x56, 0x57, 0x58, 0x59, 0x5a, 0x5b, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x6e, 0x71, 0x74, 0x77, 0x7a, 0x84, 0xffff};
static u16 D_02290A08[] = {0x59, 0x5a, 0x5b, 0x5c, 0x5d, 0x5e, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6a, 0x6e, 0x71, 0x74, 0x77, 0x7a, 0x7d, 0x80, 0x84, 0xffff};
static u16 D_02290AB0[] = {0x59, 0x5a, 0x5b, 0x5c, 0x5d, 0x5e, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6a, 0x6e, 0x71, 0x74, 0x77, 0x7a, 0x7d, 0x80, 0x84, 0xffff};
static u16 D_02290A5C[] = {0x59, 0x5a, 0x5b, 0x5c, 0x5d, 0x5e, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6a, 0x6f, 0x72, 0x75, 0x78, 0x7b, 0x7e, 0x81, 0x84, 0xffff};
static u16 D_022909B4[] = {0x59, 0x5a, 0x5b, 0x5c, 0x5d, 0x5e, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6a, 0x6f, 0x72, 0x75, 0x78, 0x7b, 0x7e, 0x81, 0x84, 0xffff};
static u16 D_02290A86[] = {0x5c, 0x5d, 0x5e, 0x5f, 0x60, 0x61, 0x68, 0x69, 0x6a, 0x6b, 0x6c, 0x6d, 0x70, 0x73, 0x76, 0x79, 0x7c, 0x7f, 0x82, 0x84, 0xffff};
static u16 D_022909DE[] = {0x5c, 0x5d, 0x5e, 0x5f, 0x60, 0x61, 0x68, 0x69, 0x6a, 0x6b, 0x6c, 0x6d, 0x70, 0x73, 0x76, 0x79, 0x7c, 0x7f, 0x82, 0x84, 0xffff};
static u16 *D_02290890[8] = {
    D_02290916, D_022908F0, D_02290A08, D_02290AB0, D_02290A5C, D_022909B4, D_02290A86, D_022909DE,
};

/* the equipment shops' goods (item ids) */
static u16 D_0229093C[] = {0x8f, 0x90, 0x91, 0x95, 0x97, 0x99, 0x9a, 0xb1, 0xb2, 0xb4, 0xb5, 0xd1, 0xd5, 0xd9, 0xdb, 0xeb, 0xf1, 0xf3, 0xf9, 0xffff};
static u16 D_02290964[] = {0x8f, 0x90, 0x91, 0x96, 0x98, 0x9b, 0x9c, 0xb1, 0xb2, 0xb4, 0xb5, 0xd3, 0xd7, 0xdd, 0xdf, 0xeb, 0xf1, 0xf3, 0xf9, 0xffff};
static u16 D_02290CC8[] = {
    0x90, 0x91, 0x9d, 0xa1, 0xa3, 0xa7, 0x96, 0x98, 0x9b, 0x9c, 0xb1, 0xb2, 0xb4, 0xb5, 0xb6, 0xd3, 0xd7, 0xdd, 0xdf, 0xeb, 0xec,
    0xf1, 0xf3, 0xf5, 0xf7, 0xf9, 0xfb, 0xfd, 0xff, 0x101, 0x103, 0x105, 0xffff,
};
static u16 D_02290D0A[] = {
    0x90, 0x91, 0x9f, 0xa5, 0xa9, 0xab, 0x95, 0x97, 0x99, 0x9a, 0xb1, 0xb2, 0xb4, 0xb5, 0xb6, 0xd1, 0xd5, 0xd9, 0xdb, 0xeb, 0xec,
    0xf1, 0xf3, 0xf5, 0xf7, 0xf9, 0xfb, 0xfd, 0xff, 0x101, 0x103, 0x105, 0xffff,
};
static u16 D_02290D4C[] = {
    0x92, 0x9d, 0xa1, 0xa3, 0xa7, 0x95, 0x97, 0x99, 0x9a, 0xb7, 0xd2, 0xd6, 0xda, 0xdc, 0xb9, 0xbc, 0xbf, 0xc2, 0xec, 0xef, 0xf2,
    0xf4, 0xf6, 0xf8, 0xfa, 0xfb, 0xfd, 0xff, 0x101, 0x103, 0x105, 0x110, 0x113, 0xffff,
};
static u16 D_02290D90[] = {
    0x92, 0x9f, 0xa5, 0xa9, 0xab, 0x96, 0x98, 0x9b, 0x9c, 0xb7, 0xd4, 0xd8, 0xde, 0xe0, 0xc5, 0xc8, 0xcb, 0xce, 0xec, 0xef, 0xf2,
    0xf4, 0xf6, 0xf8, 0xfa, 0xfb, 0xfd, 0xff, 0x101, 0x103, 0x105, 0x110, 0x113, 0xffff,
};
static u16 D_02290DD4[] = {
    0x9e, 0xa2, 0xa4, 0xa8, 0x9f, 0xa5, 0xa9, 0xab, 0xb3, 0xe1, 0xe3, 0xe4, 0xe6, 0xb9, 0xba, 0xbc, 0xbd, 0xbf, 0xc0, 0xc2, 0xc3,
    0xec, 0xef, 0xf2, 0xf4, 0xf6, 0xf8, 0xfa, 0xfc, 0xfe, 0x100, 0x102, 0x104, 0x106, 0x111, 0x114, 0xffff,
};
static u16 D_02290E1E[] = {
    0xa0, 0xa6, 0xaa, 0xac, 0x9d, 0xa1, 0xa3, 0xa7, 0xb3, 0xe2, 0xe5, 0xe7, 0xe8, 0xc5, 0xc6, 0xc8, 0xc9, 0xcb, 0xcc, 0xce, 0xcf,
    0xec, 0xef, 0xf2, 0xf4, 0xf6, 0xf8, 0xfa, 0xfc, 0xfe, 0x100, 0x102, 0x104, 0x106, 0x111, 0x114, 0xffff,
};
static u16 *D_022908B0[8] = {
    D_0229093C, D_02290964, D_02290CC8, D_02290D0A, D_02290D4C, D_02290D90, D_02290DD4, D_02290E1E,
};

static s32 D_022913B8[12] = {0};        /* only [0] and [3] are used */
static u16 D_022913E8[0x30] = {0};      /* the open equipment shop's list */
static u16 D_02291398[0x10] = {0};      /* name typed in */
static const s32 D_0228F158[17] = {0, 4000, 4000, 3200, 4000, 3200, 4000, 4000, 4000, 7000, 6300, 6300, 7000, 6300, 6300, 7000, 7000};
static u16 D_02291384 = 0;
static u16 D_0229138C[6] = {0};         /* the party's actors */
static Sprite D_02291068[19] = {
    {0x16f, 0x38, 0xc0, 0, 0, 0, 1, 0},
    {0x16e, 0x10, 0xc0, 1, 0, 0, 1, 0},
    {0x261, 0x80, 0x60, 2, 0, 0, 1, 0},
    {0x15f, 0x10, 0x38, 3, 0, 0, 1, 0},
    {0x15f, 0x10, 0x38, 3, 0, 0, 1, 0},
    {0x15f, 0x10, 0x38, 3, 0, 0, 1, 0},
    {0x15f, 0x10, 0x38, 3, 0, 0, 1, 0},
    {0xf0, 0x80, 0x60, 2, 0, 0, 1, 1},
    {0x15c, 0xf0, 0x60, 5, 0, 0, 1, 0},
    {0x201, 0x48, 0x30, 4, 0, 0, 1, 0},
    {0x201, 0x48, 0x40, 4, 0, 0, 1, 0},
    {0x201, 0x48, 0x50, 4, 0, 0, 1, 0},
    {0x201, 0x48, 0x60, 4, 0, 0, 1, 0},
    {0x201, 0x48, 0x70, 4, 0, 0, 1, 0},
    {0x201, 0x48, 0x80, 4, 0, 0, 1, 0},
    {0x18b, 0x88, 0x48, 3, 0, 0, 0, 1},
    {0x1f2, 0xb0, 0x38, 4, 0, 0, 0, 1},
    {0x15e, 0x68, 0x52, 6, 0, 0, 0, 0},
    {0x15e, 0x90, 0x52, 6, 0, 0, 0, 0},
};
static const u32 s_price_3fd4[3] = {4000, 6000, 9000};     /* 0x0228F064 */
static const s32 D_0228F0D4[8] = {1, 2, 3, 4, 5, 6, 7, 8};
static Area D_02290800[2] = {{0x68, 0x50, 0x78, 0x60}, {0x90, 0x50, 0xa0, 0x60}};    /* touch areas of the number arrows */
static const s32 D_0228F0B0[4] = {2400, 3600, 5400, 8100};
static u8 D_02291381 = 0;
static Area D_02290C08[8] = {
    {0x48, 0x30, 0xd8, 0x40}, {0x48, 0x40, 0xd8, 0x50}, {0x48, 0x50, 0xd8, 0x60}, {0x48, 0x60, 0xd8, 0x70},
    {0x48, 0x70, 0xd8, 0x80}, {0x48, 0x80, 0xd8, 0x90}, {0x38, 0xa0, 0x60, 0xc0}, {0x10, 0xa0, 0x38, 0xc0},
};
static u8 D_02291383 = 0;
static Area D_02290B04[6] = {
    {0x50, 0x40, 0xb0, 0x50}, {0x50, 0x50, 0xb0, 0x60}, {0x50, 0x60, 0xb0, 0x70}, {0x50, 0x70, 0xb0, 0x80},
    {0x38, 0xa0, 0x60, 0xc0}, {0x10, 0xa0, 0x38, 0xc0},
};
static s32 D_02291388 = 0;

/* the farm shops' goods */
static u16 D_02290870[] = {0, 0x21, 0x24, 0x27, 0x2a, 0x2d, 0x30, 0x33, 0x36, 0x39, 0x3c, 0x3f, 0x42, 0x45, 0x4b, 0xffff};
static u16 D_02290850[] = {0, 0x21, 0x24, 0x27, 0x2a, 0x2d, 0x30, 0x33, 0x36, 0x39, 0x3c, 0x3f, 0x42, 0x45, 0x4b, 0xffff};
static u16 D_02290810[] = {3, 6, 9, 0xc, 0xf, 0x12, 0x15, 0x18, 0x1b, 0x22, 0x25, 0x28, 0x2b, 0x2e, 0x4c, 0xffff};
static u16 D_02290830[] = {3, 6, 9, 0xc, 0xf, 0x12, 0x15, 0x18, 0x1b, 0x22, 0x25, 0x28, 0x2b, 0x2e, 0x4c, 0xffff};
static u16 D_02290ADA[] = {7, 0xa, 0xd, 0x10, 0x13, 0x16, 0x19, 0x1c, 0x1e, 0x2f, 0x31, 0x34, 0x37, 0x3a, 0x3d, 0x40, 0x43, 0x46, 0x48, 0x4d, 0xffff};
static u16 D_02290A32[] = {7, 0xa, 0xd, 0x10, 0x13, 0x16, 0x19, 0x1c, 0x1e, 0x2f, 0x31, 0x34, 0x37, 0x3a, 0x3d, 0x40, 0x43, 0x46, 0x48, 0x4d, 0xffff};
static u16 D_02290B64[] = {
    1, 4, 8, 0xb, 0xe, 0x11, 0x14, 0x17, 0x1a, 0x1d, 0x1f, 0x23, 0x26, 0x29, 0x2c, 0x32, 0x35, 0x38, 0x3b, 0x3e, 0x41, 0x44, 0x47,
    0x49, 0xffff,
};
static u16 D_02290B96[] = {
    1, 4, 8, 0xb, 0xe, 0x11, 0x14, 0x17, 0x1a, 0x1d, 0x1f, 0x23, 0x26, 0x29, 0x2c, 0x32, 0x35, 0x38, 0x3b, 0x3e, 0x41, 0x44, 0x47,
    0x49, 0xffff,
};
static u16 *D_022908D0[8] = {
    D_02290870, D_02290850, D_02290810, D_02290830, D_02290ADA, D_02290A32, D_02290B64, D_02290B96,
};

static const s32 D_0228F0A0[4] = {24000, 24000, 24000, 24000};     /* price of a place on the farm */
static u8 D_02291382 = 0;
static u16 D_022914A8[0x30] = {0};      /* the open farm shop's list */
static const s32 D_0228F118[16] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};
static Area D_02290B34[6] = {
    {0x38, 0x40, 0xc8, 0x50}, {0x38, 0x50, 0xc8, 0x60}, {0x38, 0x60, 0xc8, 0x70}, {0x38, 0x70, 0xc8, 0x80},
    {0x38, 0xa0, 0x60, 0xc0}, {0x10, 0xa0, 0x38, 0xc0},
};
static Area D_02290C48[8] = {
    {0x48, 0x30, 0xd8, 0x40}, {0x48, 0x40, 0xd8, 0x50}, {0x48, 0x50, 0xd8, 0x60}, {0x48, 0x60, 0xd8, 0x70},
    {0x48, 0x70, 0xd8, 0x80}, {0x48, 0x80, 0xd8, 0x90}, {0x38, 0xa0, 0x60, 0xc0}, {0x10, 0xa0, 0x38, 0xc0},
};
static Area D_0229098C[5] = {
    {0x10, 0x28, 0x70, 0x38}, {0x10, 0x38, 0x70, 0x48}, {0x10, 0x48, 0x70, 0x58}, {0x38, 0xa0, 0x60, 0xc0}, {0x10, 0xa0, 0x38, 0xc0},
};
static const s32 D_0228F0F4[9] = {0, 3000, 3000, 3000, 3000, 3000, 3000, 2400, 2400};
static u16 D_02291448[0x30] = {0};      /* the open item shop's list */
static Sprite D_02290E68[15] = {
    {0x16f, 0x38, 0xc0, 0, 0, 0, 1, 0},
    {0x16e, 0x10, 0xc0, 1, 0, 0, 1, 0},
    {0xf0, 0x80, 0x60, 2, 0, 0, 1, 0},
    {0x15f, 0x10, 0x38, 3, 0, 0, 1, 0},
    {0x15f, 0x10, 0x38, 3, 0, 0, 1, 0},
    {0x15f, 0x10, 0x38, 3, 0, 0, 1, 0},
    {0x15f, 0x10, 0x38, 3, 0, 0, 1, 0},
    {0xf0, 0x80, 0x60, 2, 0, 0, 1, 1},
    {0x15c, 0xf0, 0x60, 5, 0, 0, 1, 0},
    {0xf9, 0x48, 0x30, 4, 0, 0, 1, 0},
    {0xf9, 0x48, 0x40, 4, 0, 0, 1, 0},
    {0xf9, 0x48, 0x50, 4, 0, 0, 1, 0},
    {0xf9, 0x48, 0x60, 4, 0, 0, 1, 0},
    {0xf9, 0x48, 0x70, 4, 0, 0, 1, 0},
    {0xf9, 0x48, 0x80, 4, 0, 0, 1, 0},
};
static u8 D_02291380 = 0;               /* free place on the farm */
static Sprite D_02290F58[17] = {
    {0x16f, 0x38, 0xc0, 0, 0, 0, 1, 0},
    {0x16e, 0x10, 0xc0, 1, 0, 0, 1, 0},
    {0x261, 0x80, 0x60, 2, 0, 0, 1, 0},
    {0x15f, 0x10, 0x38, 3, 0, 0, 1, 0},
    {0x15f, 0x10, 0x38, 3, 0, 0, 1, 0},
    {0x15f, 0x10, 0x38, 3, 0, 0, 1, 0},
    {0x15f, 0x10, 0x38, 3, 0, 0, 1, 0},
    {0xf0, 0x80, 0x60, 2, 0, 0, 1, 1},
    {0x15c, 0xf0, 0x60, 5, 0, 0, 1, 0},
    {0x200, 0x48, 0x30, 4, 0, 0, 1, 0},
    {0x200, 0x48, 0x40, 4, 0, 0, 1, 0},
    {0x200, 0x48, 0x50, 4, 0, 0, 1, 0},
    {0x200, 0x48, 0x60, 4, 0, 0, 1, 0},
    {0x200, 0x48, 0x70, 4, 0, 0, 1, 0},
    {0x200, 0x48, 0x80, 4, 0, 0, 1, 0},
    {0x200, 0x88, 0x28, 4, 0, 0, 1, 1},
    {0x94, 0x80, 0xa0, 5, 0, 0, 1, 1},
};
static Sprite D_02291198[29] = {
    {0x16f, 0x38, 0xc0, 0, 0, 0, 1, 0},
    {0x16e, 0x10, 0xc0, 1, 0, 0, 1, 0},
    {0xf0, 0x80, 0x60, 2, 0, 0, 1, 0},
    {0x15f, 0x10, 0x38, 3, 0, 0, 1, 0},
    {0x15f, 0x10, 0x38, 3, 0, 0, 1, 0},
    {0x15f, 0x10, 0x38, 3, 0, 0, 1, 0},
    {0x15f, 0x10, 0x38, 3, 0, 0, 1, 0},
    {0x93, 0x80, 0x28, 3, 0, 0, 1, 1},
    {0x93, 0x80, 0x38, 3, 0, 0, 1, 1},
    {0x93, 0x80, 0x48, 3, 0, 0, 1, 1},
    {0x93, 0x80, 0x58, 3, 0, 0, 1, 1},
    {0x93, 0x80, 0x68, 3, 0, 0, 1, 1},
    {0x93, 0x80, 0x78, 3, 0, 0, 1, 1},
    {0x93, 0x80, 0x88, 3, 0, 0, 1, 1},
    {0x93, 0x80, 0x98, 3, 0, 0, 1, 1},
    {0xfb, 0x48, 0x30, 4, 0, 0, 1, 0},
    {0xfb, 0x48, 0x40, 4, 0, 0, 1, 0},
    {0xfb, 0x48, 0x50, 4, 0, 0, 1, 0},
    {0xfb, 0x48, 0x60, 4, 0, 0, 1, 0},
    {0xfb, 0x48, 0x70, 4, 0, 0, 1, 0},
    {0xfb, 0x48, 0x80, 4, 0, 0, 1, 0},
    {0xf0, 0x80, 0x60, 2, 0, 0, 1, 1},
    {0x15c, 0xf0, 0x60, 5, 0, 0, 1, 0},
    {0xfa, 0x48, 0x30, 4, 0, 0, 1, 0},
    {0xfa, 0x48, 0x40, 4, 0, 0, 1, 0},
    {0xfa, 0x48, 0x50, 4, 0, 0, 1, 0},
    {0xfa, 0x48, 0x60, 4, 0, 0, 1, 0},
    {0xfa, 0x48, 0x70, 4, 0, 0, 1, 0},
    {0xfa, 0x48, 0x80, 4, 0, 0, 1, 0},
};

/* functions of arm9 that only this file uses */
void sub_0202c174(s32, s32, s32, u32);
void sub_0202cf5c(u16 *, u16 *);
u16 *sub_0203d67c(s32);
void sub_02058840(void);
s32 __aeabi_idivmod(s32, s32);

/* the functions of this file that are used before they are defined */
u32 func_ov09_022855B4(void);
u32 func_ov09_022855F4(void);
u8 func_ov09_02288AB8(Shop *o);
u8 func_ov09_02288CDC(Shop *o);
u8 func_ov09_02288EB8(Shop *o);
u8 func_ov09_0228929C(Shop *o);
u8 func_ov09_02289680(Shop *o, s32 p);
void func_ov09_0228A7D0(Shop *o);
void func_ov09_0228A920(Shop *o);
void func_ov09_0228A97C(Shop *o, u8 slot);
void func_ov09_0228B1D0(Shop *o);
void func_ov09_0228B260(Shop *o);
void func_ov09_0228B7DC(Shop *o);
void func_ov09_0228B838(Shop *o, u8 slot, u8 id);
void func_ov09_0228BB80(Shop *o);
void func_ov09_0228BC04(Shop *o, u8 slot);
void func_ov09_0228BFC0(Shop *o);
void func_ov09_0228C060(Shop *o, u8 slot, s32 id);
void func_ov09_0228C4C8(Shop *o);
void func_ov09_0228C54C(Shop *o, u8 slot);
void func_ov09_0228C900(Shop *o);
void func_ov09_0228C9A0(Shop *o, u8 id);
void func_ov09_0228D070(Shop *o);
void func_ov09_0228D130(Shop *o);
void func_ov09_0228D498(Shop *o);
void func_ov09_0228D538(Shop *o);
void func_ov09_0228D870(Shop *o);
void func_ov09_0228E9DC(Shop *o, u32 id);
void func_ov09_0228ECDC(Shop *o);
void func_ov09_0228ED50(Shop *o, u16 id);
void func_ov09_0228EF3C(Shop *o);
void func_ov09_0228EF5C(Shop *o);
void func_ov09_0228F008(Shop *o);

u8 func_ov09_022888A4(Shop *o);
u8 func_ov09_02289A78(Shop *o, s32 p);
s32 func_ov09_02289EF8(u16 id, s32 amt);
u8 func_ov09_02289FFC(u16 id);
void func_ov09_0228A050(Shop *o, s32 text);
void func_ov09_0228A178(Shop *o);
void func_ov09_0228A1D4(Shop *o, s32 mode);
void func_ov09_0228A490(Shop *o);
void func_ov09_0228A4EC(Shop *o, s32 mode);
void func_ov09_0228A714(Shop *o, s32 mode);
void func_ov09_0228D910(Shop *o, s32 mode);
void func_ov09_0228E2C8(Shop *o);
void func_ov09_0228E35C(Shop *o, u16 id);
void func_ov09_0228E530(Shop *o);
void func_ov09_0228E5D0(u8 flag, u8 *arr, u16 row);
void func_ov09_0228E7A8(Shop *o, u32 id);
void func_ov09_0228E980(Shop *o);

void func_ov09_02283DE0(Shop *o)
{
    sub_0202eb88(0xd);
    { volatile u16 *r = (volatile u16 *)REG_POWCNT_ADDR; *r = *r & ~0x8000; }
    sub_02049d94(0, 1, 2, 3);
    sub_02049e24(0, 1, 2, 3);
    sub_0204b62c(0, 0, 0);
    sub_0204b62c(1, 0, 0);
    sub_0204b62c(2, 0, 0);
    sub_0204b62c(3, 0, 0);
    sub_0204b64c(0, 0, 0);
    sub_0204b64c(1, 0, 0);
    sub_0204b64c(2, 0, 0);
    sub_0204b64c(3, 0, 0);
    sub_0207f158((u8 *)o + 0x1c, 0x77, 3, 0xd);
    sub_0207f194((u8 *)o + 0x34, 0x77, 3, 0xe);
    o->w4c = sub_0204d1b0(0xea, 6, 6, 1, 0x2710);
    o->w50 = sub_0204d180(0xda, 6, 6, 1, 0x2710);
    o->b77 = sub_0204ef08(2, -1, 0xf);
    o->b76 = sub_0204edbc(2, -1, 0xf);
    sub_0204e848(0, 1);
    sub_0204e82c(0, 1);
    sub_020cc4c8(D_02291198, 0x1d);
    o->h78 = 0;
    o->opened = 0;
    o->h7e = 0;
}

void func_ov09_02283F84(Shop *o)
{
    sub_020cc730();
    sub_0207ac0c();
    sub_0207ac30();
    sub_0204f2b0(o->b76);
    sub_0204f2bc(o->b77);
    sub_0204d430(o->w50);
    sub_0204d444(o->w4c);
    sub_0207f990(o->subPal);
    sub_0207f990(o->topPal);
    sub_020823d8(sub_0208245c());
}
s32 func_ov09_02283FD4(Shop *o)
{
    u16 tb[6] = {0x6b, 0x1a, 0x69, 0x68, 0x6a, 0xffff};
    s32 st;
    u32 r;
    s32 n;
    u16 k;
    u32 price;
    u32 idx;
    u16 *p1;
    u16 *p2;
    u16 *p3;
    u16 v;
    u16 i;

    st = o->h78;

    if (st == 0) {
        sub_020cc7e0(0, 1);
        sub_020cc7e0(1, 1);
        func_ov09_0228A050(o, 0);
        func_ov09_0228A4EC(o, 0);
        func_ov09_0228A1D4(o, 0);
        o->h7c = 0;
        o->h78 = 1;
        o->h96 = 0x1e;
        goto done;
    }
    if (st == 1) {
        sub_0202e000(0, 0, 2);
        sub_0202e088(0, 0, 2);
        o->h78 = 2;
        goto done;
    }
    if (st == 2) {
        if (o->h96 != 0) {
            o->h96--;
        }
        if (o->h96 != 0) {
            goto done;
        }
        r = func_ov09_022888A4(o);
        if (r == 0) {
            func_ov09_0228A178(o);
            func_ov09_0228A490(o);
            sub_020cc7e0(3, 0);
            sub_020cc7e0(4, 0);
            o->h7c = 0;
            o->h78 = 0x14;
            idx = func_ov09_022855F4();
            if (func_ov09_022855B4() >= 4) {
                o->h78 = 0x1e;
                goto done;
            }
            if (g_021357C8.money < D_0228F0A0[idx]) {
                o->h78 = 0x20;
            }
            goto done;
        }
        if (r == 1) {
            if (func_ov09_022855B4() == 0) {
                o->h78 = 0x22;
                goto done;
            }
            func_ov09_0228A490(o);
            sub_020cc7e0(3, 0);
            sub_020cc7e0(4, 0);
            o->h7c = 0;
            o->h80 = 0;
            o->h78 = 0xa;
            goto done;
        }
        if (r == 2) {
            o->h7c = 0;
            o->h78 = 3;
        }
        goto done;
    }
    if (st == 3) {
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        o->h8a = 0x20;
        o->h78 = 4;
        goto done;
    }
    if (st == 4) {
        v = o->h8a - 1;
        o->h8a = v;
        if (v != 0) {
            goto done;
        }
        func_ov09_0228A714(o, 0);
        func_ov09_0228A490(o);
        func_ov09_0228A178(o);
        return 1;
    }
    if (st == 0xa) {
        func_ov09_0228A7D0(o);
        func_ov09_0228A97C(o, o->h80);
        o->h78 = 0xb;
        goto done;
    }
    if (st == 0xb) {
        r = func_ov09_02288AB8(o);
        if (r < 4) {
            func_ov09_0228A920(o);
            o->h78 = 0xe;
            goto done;
        }
        if (r == 0xfe) {
            func_ov09_0228B1D0(o);
            o->h78 = 0xc;
        }
        goto done;
    }
    if (st == 0xc) {
        func_ov09_0228A920(o);
        o->h78 = 0xd;
        goto done;
    }
    if (st == 0xd) {
        func_ov09_0228A1D4(o, 0);
        func_ov09_0228A050(o, 0);
        o->h78 = 2;
        goto done;
    }
    if (st == 0xe) {
        func_ov09_0228B260(o);
        func_ov09_0228A97C(o, o->h80);
        o->h78 = 0xf;
        goto done;
    }
    if (st == 0xf) {
        r = func_ov09_02288CDC(o);
        if (r == 0) {
            func_ov09_0228B1D0(o);
            func_ov09_0228B7DC(o);
            o->h88 = 0;
            o->h82 = 0;
            o->h78 = 0x3c;
            goto done;
        }
        if (r == 1) {
            func_ov09_0228B1D0(o);
            func_ov09_0228B7DC(o);
            o->h88 = 0;
            o->h82 = 0;
            o->h78 = 0x46;
            goto done;
        }
        if (r == 2) {
            SaveFarm *mon;

            mon = &g_021357C8.farms[o->h80];
            if (sub_020cd5dc(mon) < 8 && sub_020cd310(mon, 0) != 0) {
                o->h78 = 0x28;
            } else {
                o->h78 = 0x2e;
            }
            goto done;
        }
        if (r == 3) {
            SaveFarm *mon;

            mon = &g_021357C8.farms[o->h80];
            if (sub_020cda6c(mon) < 0x20 && sub_020cd310(mon, 1) != 0) {
                o->h78 = 0x32;
            } else {
                o->h78 = 0x38;
            }
            goto done;
        }
        if (r == 0xfe) {
            func_ov09_0228B7DC(o);
            o->h78 = 0xa;
        }
        goto done;
    }
    if (st == 0x14) {
        o->h78 = 0x15;
        idx = func_ov09_022855F4();
        if (idx != 0xff) {
            sub_0203dc1c(0, D_0228F0A0[idx], 6, 8);
            p1 = sub_0203d714(&D_0228F9E0, 0x12);
            p2 = sub_0203d714(&D_0228F9E0, 0xc);
            p3 = sub_0203d714(&D_0228F9E0, 0xd);
            sub_0202d068(3, p1, p2, p3, 0xb, 0xc, 0xf);
        } else {
            o->h78 = 0x1e;
        }
        goto done;
    }
    if (st == 0x15) {
        r = sub_0202de1c();
        if (r == -1) {
            goto done;
        }
        sub_0202cb34();
        if (r == 0) {
            o->h78 = 0x16;
            idx = func_ov09_022855F4();
            sub_020cd184();
            D_02291380 = idx;
            g_021357C8.money -= D_0228F0A0[idx];
            func_ov09_0228A4EC(o, 0);
        } else {
            func_ov09_0228A050(o, 0);
            func_ov09_0228A1D4(o, 0);
            o->h78 = 2;
            func_ov09_0228A4EC(o, 0);
        }
        goto done;
    }
    if (st == 0x16) {
        p1 = sub_0203d714(&D_0228F9E0, 0x14);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        o->h78 = 0x17;
        goto done;
    }
    if (st == 0x17) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        o->h78 = 0x50;
        goto done;
    }
    if (st == 0x1e) {
        p1 = sub_0203d714(&D_0228F9E0, 0x11);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        o->h78 = 0x1f;
        sub_0204bfa4(4);
        goto done;
    }
    if (st == 0x1f) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        sub_020cc7e0(3, 1);
        sub_020cc7e0(4, 1);
        func_ov09_0228A1D4(o, 0);
        o->h78 = 2;
        goto done;
    }
    if (st == 0x20) {
        idx = func_ov09_022855F4();
        if (idx != 0xff) {
            sub_0203dc1c(0, D_0228F0A0[idx], 6, 8);
        }
        p1 = sub_0203d714(&D_0228F9E0, 0x16);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        o->h78 = 0x21;
        sub_0204bfa4(4);
        goto done;
    }
    if (st == 0x21) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        func_ov09_0228A1D4(o, 0);
        o->h78 = 2;
        goto done;
    }
    if (st == 0x22) {
        p1 = sub_0203d714(&D_0228F9E0, 0x15);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        o->h78 = 0x23;
        sub_0204bfa4(4);
        goto done;
    }
    if (st == 0x23) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        sub_020cc7e0(3, 1);
        sub_020cc7e0(4, 1);
        func_ov09_0228A1D4(o, 0);
        o->h78 = 2;
        goto done;
    }
    if (st == 0x28) {
        n = sub_020cd5dc(&g_021357C8.farms[o->h80]);
        if (n < 4 || n > 8) {
            n = 4;
        }
        if (g_021357C8.money > D_0228F0B0[n - 4]) {
            sub_0203dc1c(0, D_0228F0A0[idx], 6, 8);
            p1 = sub_0203d714(&D_0228F9E0, 0x2f);
            p2 = sub_0203d714(&D_0228F9E0, 0x30);
            p3 = sub_0203d714(&D_0228F9E0, 0x31);
            sub_0202d068(3, p1, p2, p3, 0xb, 0xc, 0xf);
            o->h78 = 0x29;
        } else {
            o->h78 = 0x2c;
        }
        goto done;
    }
    if (st == 0x29) {
        r = sub_0202de1c();
        if (r == -1) {
            goto done;
        }
        sub_0202cb34();
        if (r == 0) {
            SaveFarm *mon;

            o->h78 = 0x2a;
            mon = &g_021357C8.farms[o->h80];
            n = sub_020cd5dc(mon);
            if (n < 4 || n > 8) {
                n = 4;
            }
            sub_02033918(-D_0228F0B0[n - 4]);
            sub_020cd38c(mon, 0);
            func_ov09_0228A4EC(o, 0);
        } else {
            o->h78 = 0xe;
        }
        goto done;
    }
    if (st == 0x2a) {
        p1 = sub_0203d714(&D_0228F9E0, 0x36);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        o->h78 = 0x2b;
        goto done;
    }
    if (st == 0x2b) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        o->h78 = 0xe;
        goto done;
    }
    if (st == 0x2c) {
        p1 = sub_0203d714(&D_0228F9E0, 0x13);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        sub_0204bfa4(4);
        o->h78 = 0x2d;
        goto done;
    }
    if (st == 0x2d) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        o->h78 = 0xe;
        goto done;
    }
    if (st == 0x2e) {
        p1 = sub_0203d714(&D_0228F9E0, 0x34);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        o->h78 = 0x2f;
        sub_0204bfa4(4);
        goto done;
    }
    if (st == 0x2f) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        o->h78 = 0xe;
        goto done;
    }
    if (st == 0x32) {
        SaveFarm *mon;

        mon = &g_021357C8.farms[o->h80];
        if (sub_020cd310(mon, 1) == 1) {
            price = 0;
            n = sub_020cda6c(mon);
            if (n == 8) {
                price = s_price_3fd4[0];
            } else if (n == 0x10) {
                price = s_price_3fd4[1];
            } else if (n == 0x18) {
                price = s_price_3fd4[2];
            }
            if (g_021357C8.money > price) {
                sub_0203dc1c(0, D_0228F0A0[idx], 6, 8);
                p1 = sub_0203d714(&D_0228F9E0, 0x32);
                p2 = sub_0203d714(&D_0228F9E0, 0x30);
                p3 = sub_0203d714(&D_0228F9E0, 0x31);
                sub_0202d068(3, p1, p2, p3, 0xb, 0xc, 0xf);
                o->h78 = 0x33;
            } else {
                o->h78 = 0x36;
            }
        }
        goto done;
    }
    if (st == 0x33) {
        r = sub_0202de1c();
        if (r == -1) {
            goto done;
        }
        sub_0202cb34();
        if (r == 0) {
            SaveFarm *mon;

            mon = &g_021357C8.farms[o->h80];
            n = sub_020cda6c(mon);
            if (n == 8) {
                sub_02033918(-s_price_3fd4[0]);
            } else if (n == 0x10) {
                sub_02033918(-s_price_3fd4[1]);
            } else if (n == 0x18) {
                sub_02033918(-s_price_3fd4[2]);
            }
            o->h78 = 0x34;
            sub_020cd38c(mon, 1);
            func_ov09_0228A4EC(o, 0);
        } else {
            o->h78 = 0xe;
        }
        goto done;
    }
    if (st == 0x34) {
        p1 = sub_0203d714(&D_0228F9E0, 0x37);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        o->h78 = 0x35;
        goto done;
    }
    if (st == 0x35) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        o->h78 = 0xe;
        goto done;
    }
    if (st == 0x36) {
        p1 = sub_0203d714(&D_0228F9E0, 0x13);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        o->h78 = 0x37;
        sub_0204bfa4(4);
        goto done;
    }
    if (st == 0x37) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        o->h78 = 0xe;
        goto done;
    }
    if (st == 0x38) {
        p1 = sub_0203d714(&D_0228F9E0, 0x35);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        sub_0204bfa4(4);
        o->h78 = 0x39;
        goto done;
    }
    if (st == 0x39) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        o->h78 = 0xe;
        goto done;
    }
    if (st == 0x3c) {
        func_ov09_0228BC04(o, o->h80);
        func_ov09_0228B838(o, o->h80, D_0228F0D4[o->h82 + o->h88]);
        o->h78 = 0x3d;
        goto done;
    }
    if (st == 0x3d) {
        r = func_ov09_02288EB8(o);
        if (r < 9) {
            if (g_021357C8.money >= D_0228F0F4[D_0228F0D4[r]]) {
                o->h78 = 0x3e;
            } else {
                o->h78 = 0x42;
            }
            goto done;
        }
        if (r == 0xfd) {
            func_ov09_0228BC04(o, o->h80);
            func_ov09_0228B838(o, o->h80, D_0228F0D4[o->h82 + o->h88]);
            goto done;
        }
        if (r == 0xfe) {
            func_ov09_0228BFC0(o);
            func_ov09_0228BB80(o);
            o->h78 = 0xe;
        }
        goto done;
    }
    if (st == 0x3e) {
        sub_0203db84(0, sub_0203decc(D_0228F0D4[o->h82 + o->h88] + 0x11));
        p1 = sub_0203d714(&D_0228F9E0, 0x39);
        p2 = sub_0203d714(&D_0228F9E0, 0xc);
        p3 = sub_0203d714(&D_0228F9E0, 0xd);
        sub_0202d068(3, p1, p2, p3, 0xb, 0xc, 0xf);
        o->h78 = 0x3f;
        goto done;
    }
    if (st == 0x3f) {
        r = sub_0202de1c();
        if (r == -1) {
            goto done;
        }
        sub_0202cb34();
        if (r != 0) {
            o->h78 = 0x3c;
            goto done;
        }
        o->h78 = 0x40;
        g_021357C8.money -= D_0228F0F4[D_0228F0D4[o->h82 + o->h88]];
        sub_020cd41c(&g_021357C8.farms[o->h80], D_0228F0D4[o->h82 + o->h88]);
        func_ov09_0228A4EC(o, 0);
        goto done;
    }
    if (st == 0x40) {
        sub_0203db84(0, sub_0203decc(o->h82 + 0x12 + o->h88));
        p1 = sub_0203d714(&D_0228F9E0, 0x3b);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        o->h78 = 0x41;
        goto done;
    }
    if (st == 0x41) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        o->h78 = 0x3c;
        goto done;
    }
    if (st == 0x42) {
        p1 = sub_0203d714(&D_0228F9E0, 0x13);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        sub_0204bfa4(4);
        o->h78 = 0x43;
        goto done;
    }
    if (st == 0x43) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        o->h78 = 0x3c;
        goto done;
    }
    if (st == 0x46) {
        func_ov09_0228C54C(o, o->h80);
        func_ov09_0228C060(o, o->h80, (u8)D_0228F118[o->h82 + o->h88]);
        o->h78 = 0x47;
        goto done;
    }
    if (st == 0x47) {
        r = func_ov09_0228929C(o);
        if (r < 0x11) {
            if (g_021357C8.money >= D_0228F158[D_0228F118[r]]) {
                o->h78 = 0x48;
            } else {
                o->h78 = 0x4c;
            }
            goto done;
        }
        if (r == 0xfd) {
            func_ov09_0228C54C(o, o->h80);
            func_ov09_0228C060(o, o->h80, (u8)D_0228F118[o->h82 + o->h88]);
            goto done;
        }
        if (r == 0xfe) {
            func_ov09_0228C900(o);
            func_ov09_0228C4C8(o);
            o->h78 = 0xe;
        }
        goto done;
    }
    if (st == 0x48) {
        sub_0203db84(0, sub_0203decc(D_0228F118[o->h82 + o->h88]));
        p1 = sub_0203d714(&D_0228F9E0, 0x3a);
        p2 = sub_0203d714(&D_0228F9E0, 0xc);
        p3 = sub_0203d714(&D_0228F9E0, 0xd);
        sub_0202d068(3, p1, p2, p3, 0xb, 0xc, 0xf);
        o->h78 = 0x49;
        goto done;
    }
    if (st == 0x49) {
        r = sub_0202de1c();
        if (r == -1) {
            goto done;
        }
        sub_0202cb34();
        if (r != 0) {
            o->h78 = 0x46;
            goto done;
        }
        o->h78 = 0x4a;
        g_021357C8.money -= D_0228F158[D_0228F118[o->h82 + o->h88]];
        sub_020cd480(&g_021357C8.farms[o->h80], D_0228F118[o->h82 + o->h88]);
        func_ov09_0228A4EC(o, 0);
        goto done;
    }
    if (st == 0x4a) {
        sub_0203db84(0, sub_0203decc(D_0228F118[o->h82 + o->h88]));
        p1 = sub_0203d714(&D_0228F9E0, 0x3b);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        o->h78 = 0x4b;
        goto done;
    }
    if (st == 0x4b) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        o->h78 = 0x46;
        goto done;
    }
    if (st == 0x4c) {
        p1 = sub_0203d714(&D_0228F9E0, 0x13);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        o->h78 = 0x4d;
        sub_0204bfa4(4);
        goto done;
    }
    if (st == 0x4d) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        o->h78 = 0x46;
        goto done;
    }
    if (st == 0x50) {
        sub_020cc7e0(0, 0);
        sub_020cc7e0(1, 0);
        func_ov09_0228A714(o, 0);
        func_ov09_0228A178(o);
        for (i = 0; i < 0x10; i++) {
            D_02291398[i] = 0xffff;
        }
        sub_02058898(3, 1, 8, D_02291398);
        sub_02058840();
        sub_020588d4(0xa, 0xa);
        sub_020586dc();
        o->h78 = 0x51;
        goto done;
    }
    if (st == 0x51) {
        if (sub_02058700() == 1) {
            o->h78 = 0x52;
        }
        goto done;
    }
    if (st == 0x52) {
        k = (u8)(func_ov09_022855B4() - 1);
        sub_020cd26c(&g_021357C8.farms[k], D_02291398);
        func_ov09_0228A050(o, 0);
        func_ov09_0228A4EC(o, 0);
        sub_020cc7e0(3, 1);
        sub_020cc7e0(4, 1);
        func_ov09_0228A1D4(o, 0);
        o->h78 = 2;
    }

done:
    sub_020cc61c();
    return 0;
}

u32 func_ov09_022855B4(void)
{
    u8 n = 0;
    u8 i;

    for (i = 0; i < 4; i++) {
        if (g_021357C8.farms[i].id != 0) {
            n++;
        }
    }
    return n;
}
u32 func_ov09_022855F4(void)
{
    u8 i;

    for (i = 0; i < 4; i++) {
        if (g_021357C8.farms[i].id == 0) {
            return i;
        }
    }
    return 0xff;
}
void func_ov09_02285630(Shop *o)
{
    u8 i;
    u16 *src;

    if (o->h94 < 2 || o->h94 >= 10) {
        sub_02006fdc();
    }
    src = D_022908D0[o->h94 - 2];
    sub_0201a154(D_022914A8, 0xff, 0x60);
    i = 0;
    for (;;) {
        u16 v = src[i];
        if (v == 0xffff) {
            break;
        }
        D_022914A8[i] = v;
        i = i + 1;
    }
    sub_0202eb88(0xd);
    { volatile u16 *r = (volatile u16 *)REG_POWCNT_ADDR; *r = *r & ~0x8000; }
    sub_02049d94(0, 1, 2, 3);
    sub_02049e24(0, 1, 2, 3);
    sub_0204b62c(0, 0, 0);
    sub_0204b62c(1, 0, 0);
    sub_0204b62c(2, 0, 0);
    sub_0204b62c(3, 0, 0);
    sub_0204b64c(0, 0, 0);
    sub_0204b64c(1, 0, 0);
    sub_0204b64c(2, 0, 0);
    sub_0204b64c(3, 0, 0);
    sub_0207f158((u8 *)o + 0x1c, 0x77, 3, 0xd);
    sub_0207f194((u8 *)o + 0x34, 0x77, 3, 0xe);
    o->w4c = sub_0204d1b0(0xea, 6, 6, 1, 0x2710);
    o->w50 = sub_0204d180(0xda, 6, 6, 1, 0x2710);
    o->b77 = sub_0204ef08(2, -1, 0xf);
    o->b76 = sub_0204edbc(2, -1, 0xf);
    sub_0204e848(0, 1);
    sub_0204e82c(0, 1);
    sub_020cc4c8(D_02290E68, 0xf);
    o->h78 = 0;
    o->opened = 0;
    o->h7e = 0;
}

void func_ov09_02285838(Shop *o)
{
    sub_020cc730();
    sub_0207ac0c();
    sub_0207ac30();
    sub_0204f2b0(o->b76);
    sub_0204f2bc(o->b77);
    sub_0204d430(o->w50);
    sub_0204d444(o->w4c);
    sub_0207f990(o->subPal);
    sub_0207f990(o->topPal);
    sub_020823d8(sub_0208245c());
}

#define BW0(x) (*(u32 *)&(x).b[0])
#define BW4(x) (*(s32 *)&(x).b[4])

s32 func_ov09_02285888(Shop *o)
{
    s32 st;
    s32 r;
    s32 r5;
    s32 cnt;
    s32 i;
    u16 *p1;
    u16 *p2;
    u16 *p3;
    u16 v;
    GoodsPrice b1;
    GoodsPrice b2;
    GoodsPrice b3;
    GoodsPrice b4;
    GoodsPrice b5;
    st = o->h78;

    if (st == 0) {
        sub_020cc7e0(0, 1);
        sub_020cc7e0(1, 1);
        func_ov09_0228A050(o, 0);
        func_ov09_0228A4EC(o, 1);
        func_ov09_0228A1D4(o, 1);
        o->h7c = 0;
        o->h78 = 1;
        o->h96 = 0x1e;
        goto done;
    }
    if (st == 1) {
        sub_0202e000(0, 0, 2);
        sub_0202e088(0, 0, 2);
        o->h78 = 2;
        goto done;
    }
    if (st == 2) {
        if (o->h96 != 0) {
            o->h96--;
        }
        if (o->h96 != 0) {
            goto done;
        }
        r = func_ov09_022888A4(o);
        if (r == 0) {
            cnt = 0;
            for (i = 0; i < 0x32; i++) {
                if (g_021357C8.items[i].id != 0) {
                    cnt++;
                }
            }
            if (cnt == 0x32) {
                o->h78 = 0x1c;
                goto done;
            }
            func_ov09_0228A490(o);
            sub_020cc7e0(3, 0);
            sub_020cc7e0(4, 0);
            o->h7c = 0;
            o->h78 = 0xa;
            o->h88 = 0;
            goto done;
        }
        if (r == 1) {
            cnt = 0;
            for (i = 0; i < 0x32; i++) {
                if (g_021357C8.items[i].id != 0) {
                    cnt++;
                }
            }
            if (cnt == 0) {
                o->h78 = 0x1a;
                goto done;
            }
            func_ov09_0228A490(o);
            sub_020cc7e0(3, 0);
            sub_020cc7e0(4, 0);
            o->h7c = 0;
            o->h78 = 0x14;
            o->h88 = 0;
            goto done;
        }
        if (r == 2) {
            o->h7c = 0;
            o->h78 = 3;
        }
        goto done;
    }
    if (st == 3) {
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        o->h8a = 0x20;
        o->h78 = 4;
        goto done;
    }
    if (st == 4) {
        v = o->h8a - 1;
        o->h8a = v;
        if (v != 0) {
            goto done;
        }
        func_ov09_0228A714(o, 1);
        func_ov09_0228A490(o);
        func_ov09_0228A178(o);
        return 1;
    }
    if (st == 0xa) {
        o->h88 = 0;
        o->h82 = 0;
        func_ov09_0228A050(o, 7);
        func_ov09_0228C9A0(o, D_022914A8[o->h82 + o->h88]);
        func_ov09_0228D130(o);
        o->h78 = 0xb;
        goto done;
    }
    if (st == 0xb) {
        r = func_ov09_02289680(o, 0);
        if ((u32)r < 0x40) {
            b1 = *(GoodsPrice *)sub_020cea54(D_022914A8[o->h82 + o->h88]);
            if (g_021357C8.money >= BW0(b1)) {
                o->h78 = 0xc;
            } else {
                o->h78 = 0x10;
            }
            goto done;
        }
        if (r == 0xfd) {
            func_ov09_0228C9A0(o, D_022914A8[o->h82 + o->h88]);
            func_ov09_0228D130(o);
            goto done;
        }
        if (r == 0xfe) {
            func_ov09_0228D070(o);
            func_ov09_0228D498(o);
            func_ov09_0228A1D4(o, 1);
            func_ov09_0228A050(o, 0);
            o->h7c = 0;
            o->h78 = 2;
        }
        goto done;
    }
    if (st == 0xc) {
        sub_0203db84(0, sub_0203d714(&D_0228F19C, sub_020ce934(D_022914A8[o->h82 + o->h88])));
        b2 = *(GoodsPrice *)sub_020cea54(D_022914A8[o->h82 + o->h88]);
        sub_0203dc1c(1, BW0(b2), 6, 8);
        p1 = sub_0203d714(&D_0228F9E0, 0xb);
        p2 = sub_0203d714(&D_0228F9E0, 0xc);
        p3 = sub_0203d714(&D_0228F9E0, 0xd);
        sub_0202d068(3, p1, p2, p3, 0xb, 0xc, 0xf);
        o->h78 = 0xd;
        goto done;
    }
    if (st == 0xd) {
        r5 = sub_0202de1c();
        if (r5 == -1) {
            goto done;
        }
        sub_0202cb34();
        if (r5 == 0) {
            b3 = *(GoodsPrice *)sub_020cea54(D_022914A8[o->h82 + o->h88]);
            o->h78 = 0xe;
            g_021357C8.money -= BW0(b3);
            sub_020cde3c(D_022914A8[o->h82 + o->h88]);
            func_ov09_0228A4EC(o, 1);
        } else {
            o->h78 = 0xb;
        }
        goto done;
    }
    if (st == 0xe) {
        sub_0203db84(0, sub_0203d714(&D_0228F19C, sub_020ce934(D_022914A8[o->h82 + o->h88])));
        p1 = sub_0203d714(&D_0228F9E0, 0x3b);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        o->h78 = 0xf;
        goto done;
    }
    if (st == 0xf) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        func_ov09_0228D070(o);
        func_ov09_0228D870(o);
        func_ov09_0228A1D4(o, 1);
        func_ov09_0228A050(o, 0);
        o->h7c = 0;
        o->h78 = 2;
        goto done;
    }
    if (st == 0x10) {
        p1 = sub_0203d714(&D_0228F9E0, 0x13);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        o->h78 = 0x11;
        sub_0204bfa4(4);
        goto done;
    }
    if (st == 0x11) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        o->h78 = 0xb;
        goto done;
    }
    if (st == 0x14) {
        o->h88 = 0;
        o->h82 = 0;
        func_ov09_0228A050(o, 8);
        func_ov09_0228C9A0(o, g_021357C8.items[o->h82 + o->h88].kind);
        func_ov09_0228D538(o);
        o->h78 = 0x15;
        goto done;
    }
    if (st == 0x15) {
        r = func_ov09_02289680(o, 1);
        if ((u32)r < 0x40) {
            o->h78 = 0x16;
            goto done;
        }
        if (r == 0xfd) {
            func_ov09_0228C9A0(o, g_021357C8.items[o->h82 + o->h88].kind);
            func_ov09_0228D538(o);
            goto done;
        }
        if (r == 0xfe) {
            func_ov09_0228D070(o);
            func_ov09_0228D870(o);
            func_ov09_0228A1D4(o, 1);
            func_ov09_0228A050(o, 0);
            o->h7c = 0;
            o->h78 = 2;
        }
        goto done;
    }
    if (st == 0x16) {
        sub_0203db84(0, sub_0203d714(&D_0228F19C, sub_020ce934(g_021357C8.items[o->h82 + o->h88].kind)));
        b4 = *(GoodsPrice *)sub_020cea54(g_021357C8.items[o->h82 + o->h88].kind);
        sub_0203dc1c(1, BW4(b4), 6, 8);
        p1 = sub_0203d714(&D_0228F9E0, 0xe);
        p2 = sub_0203d714(&D_0228F9E0, 0xf);
        p3 = sub_0203d714(&D_0228F9E0, 0x10);
        sub_0202d068(3, p1, p2, p3, 0xb, 0xc, 0xf);
        o->h78 = 0x17;
        goto done;
    }
    if (st == 0x17) {
        r5 = sub_0202de1c();
        if (r5 == -1) {
            goto done;
        }
        sub_0202cb34();
        if (r5 == 0) {
            b5 = *(GoodsPrice *)sub_020cea54(g_021357C8.items[o->h82 + o->h88].kind);
            o->h8c = g_021357C8.items[o->h82 + o->h88].kind;
            o->h78 = 0x18;
            sub_02033918(BW4(b5));
            sub_020cdea4(g_021357C8.items[o->h82 + o->h88].id);
            func_ov09_0228A4EC(o, 1);
        } else {
            o->h78 = 0x15;
        }
        goto done;
    }
    if (st == 0x18) {
        sub_0203db84(0, sub_0203d714(&D_0228F19C, sub_020ce934(o->h8c)));
        p1 = sub_0203d714(&D_0228F9E0, 0x3c);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        o->h78 = 0x19;
        goto done;
    }
    if (st == 0x19) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        func_ov09_0228D070(o);
        func_ov09_0228D870(o);
        func_ov09_0228A1D4(o, 1);
        func_ov09_0228A050(o, 0);
        o->h7c = 0;
        o->h78 = 2;
        goto done;
    }
    if (st == 0x1a) {
        sub_0203db84(0, sub_0203d714(&D_0228F19C, sub_020ce934(o->h8c)));
        p1 = sub_0203d714(&D_0228F9E0, 0x3d);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        sub_0204bfa4(4);
        o->h78 = 0x1b;
        goto done;
    }
    if (st == 0x1b) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        func_ov09_0228D070(o);
        func_ov09_0228D870(o);
        func_ov09_0228A1D4(o, 1);
        func_ov09_0228A050(o, 0);
        o->h7c = 0;
        o->h78 = 2;
        goto done;
    }
    if (st == 0x1c) {
        sub_0203db84(0, sub_0203d714(&D_0228F19C, sub_020ce934(o->h8c)));
        p1 = sub_0203d714(&D_0228F9E0, 0x3e);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        sub_0204bfa4(4);
        o->h78 = 0x1d;
        goto done;
    }
    if (st == 0x1d) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        func_ov09_0228D070(o);
        func_ov09_0228D870(o);
        func_ov09_0228A1D4(o, 1);
        func_ov09_0228A050(o, 0);
        o->h7c = 0;
        o->h78 = 2;
    }

done:
    sub_020cc61c();
    return 0;
}

void func_ov09_022864A4(Shop *o)
{
    u8 i;
    u16 *src;

    if (o->h94 < 0x12 || o->h94 >= 0x1a) {
        sub_02006fdc();
    }
    src = D_02290890[o->h94 - 0x12];
    sub_0201a154(D_02291448, 0xff, 0x60);
    i = 0;
    for (;;) {
        u16 v = src[i];
        if (v == 0xffff) {
            break;
        }
        D_02291448[i] = v;
        i = i + 1;
    }
    sub_0202eb88(0xd);
    { volatile u16 *r = (volatile u16 *)REG_POWCNT_ADDR; *r = *r & ~0x8000; }
    sub_02049d94(0, 1, 2, 3);
    sub_02049e24(0, 1, 2, 3);
    sub_0204b62c(0, 0, 0);
    sub_0204b62c(1, 0, 0);
    sub_0204b62c(2, 0, 0);
    sub_0204b62c(3, 0, 0);
    sub_0204b64c(0, 0, 0);
    sub_0204b64c(1, 0, 0);
    sub_0204b64c(2, 0, 0);
    sub_0204b64c(3, 0, 0);
    sub_0207f158((u8 *)o + 0x1c, 0x77, 3, 0xd);
    sub_0207f194((u8 *)o + 0x34, 0x77, 3, 0xe);
    o->w4c = sub_0204d1b0(0xea, 6, 6, 1, 0x2710);
    o->w50 = sub_0204d180(0xda, 6, 6, 1, 0x2710);
    o->b77 = sub_0204ef08(2, -1, 0xf);
    o->b76 = sub_0204edbc(2, -1, 0xf);
    sub_0204e848(0, 1);
    sub_0204e82c(0, 1);
    sub_020cc4c8(D_02291068, 0x13);
    o->h78 = 0;
    o->opened = 0;
    o->h7e = 0;
}

void func_ov09_022866AC(Shop *o)
{
    sub_020cc730();
    sub_0207ac0c();
    sub_0207ac30();
    sub_0204f2b0(o->b76);
    sub_0204f2bc(o->b77);
    sub_0204d430(o->w50);
    sub_0204d444(o->w4c);
    sub_0207f990(o->subPal);
    sub_0207f990(o->topPal);
    sub_020823d8(sub_0208245c());
}

/* Shop buy / sell screen.
 * The `default: ((void)0);` arms in states 0xe and 0x18 are a STAND-IN, accepted by the owner for this function only
 *. The ROM's order shows that a statement without code of its own stood in or next to the "yes" arms, not
 * what it was or exactly where; a debug print that is empty in the release build would look like this.
 * Evidence for and against:  and .
 * Thanks to brorge for help with this function. */
s32 func_ov09_022866FC(Shop *o)
{
    s32 st;
    s32 r;
    u32 ur;
    s32 i;
    s32 cnt;
    u16 *p1;
    s32 v;
    u16 h;
    ItemRec *e;
    st = o->h78;

    if (st == 0) {
        sub_020cc7e0(0, 1);
        sub_020cc7e0(1, 1);
        func_ov09_0228A050(o, 0);
        func_ov09_0228A4EC(o, 2);
        func_ov09_0228A1D4(o, 1);
        o->h7c = 0;
        o->h78 = 1;
        o->h96 = 0x1e;
        goto done;
    }
    if (st == 1) {
        sub_0202e000(0, 0, 2);
        sub_0202e088(0, 0, 2);
        o->h78 = 2;
        goto done;
    }
    if (st == 2) {
        if (o->h96 != 0) {
            o->h96--;
        }
        if (o->h96 != 0) {
            goto done;
        }
        r = func_ov09_022888A4(o);
        if (r == 0) {
            func_ov09_0228A490(o);
            sub_020cc7e0(3, 0);
            sub_020cc7e0(4, 0);
            o->h7c = 0;
            o->h78 = 0xa;
            o->h88 = 0;
            goto done;
        }
        if (r == 1) {
            cnt = 0;
            for (i = 0; i < 0x39; i++) {
                if (g_021357C8.stacks[i].unk0 != 0) {
                    cnt++;
                }
            }
            if (cnt == 0) {
                o->h78 = 0x1b;
                goto done;
            }
            func_ov09_0228A490(o);
            sub_020cc7e0(3, 0);
            sub_020cc7e0(4, 0);
            o->h7c = 0;
            o->h78 = 0x14;
            o->h88 = 0;
            goto done;
        }
        if (r == 2) {
            o->h7c = 0;
            o->h78 = 3;
        }
        goto done;
    }
    if (st == 3) {
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        o->h8a = 0x20;
        o->h78 = 4;
        goto done;
    }
    if (st == 4) {
        h = o->h8a - 1;
        o->h8a = h;
        if (h != 0) {
            goto done;
        }
        func_ov09_0228A714(o, 2);
        func_ov09_0228A490(o);
        func_ov09_0228A178(o);
        return 1;
    }
    if (st == 0xa) {
        o->h88 = 0;
        o->h82 = 0;
        func_ov09_0228A050(o, 1);
        func_ov09_0228D910(o, 0);
        func_ov09_0228E35C(o, D_02291448[o->h82 + o->h88]);
        func_ov09_0228E7A8(o, D_02291448[o->h82 + o->h88]);
        o->h78 = 0xb;
        goto done;
    }
    if (st == 0xb) {
        sub_020cc7e0(0x11, 0);
        sub_020cc7e0(0x12, 0);
        ur = func_ov09_02289A78(o, 0);
        if (ur < 0x40) {
            o->h78 = 0xc;
            for (i = 0; i < 0x39; i++) {
                if (g_021357C8.stacks[i].id == D_02291448[o->h82 + o->h88]) {
                    if (g_021357C8.stacks[i].count >= 0x63) {
                        o->h78 = 0x1e;
                    }
                }
            }
            if (((ItemRec *)sub_02032d88(D_02291448[o->h82 + o->h88]))->h4 > g_021357C8.money) {
                o->h78 = 0x11;
            }
            goto done;
        }
        if (ur == 0xfd) {
            func_ov09_0228E7A8(o, D_02291448[o->h82 + o->h88]);
            func_ov09_0228E35C(o, D_02291448[o->h82 + o->h88]);
            func_ov09_0228D910(o, 0);
            goto done;
        }
        if (ur == 0xfe) {
            func_ov09_0228E980(o);
            func_ov09_0228E530(o);
            func_ov09_0228E2C8(o);
            func_ov09_0228A1D4(o, 1);
            func_ov09_0228A050(o, 0);
            o->h78 = 2;
        }
        goto done;
    }
    if (st == 0xc) {
        u16 num[4];
        u16 msg[8];
        o->h90 = 0x63 - func_ov09_02289FFC(D_02291448[o->h82 + o->h88]);
        e = sub_02032d88(D_02291448[o->h82 + o->h88]);
        if (o->h90 * e->h4 > g_021357C8.money) {
            o->h90 = g_021357C8.money / e->h4;
        }
        sub_0203db5c();
        sub_0203db84(0, sub_0203d528(D_02291448[o->h82 + o->h88]));
        sub_0203d86c(o->h8e, 2, num, 0);
        num[2] = 0xffff;
        sub_0203db84(1, num);
        msg[0] = 0xffff;
        sub_0202c174(0xa5, 7, 8, 4);
        o->h8e = 1;
        o->h78 = 0xd;
        goto done;
    }
    if (st == 0xd) {
        u16 num[4];
        u16 msg[8];
        if (sub_0202cbf8() != 0) {
            goto done;
        }
        sub_020cc7e0(0x11, 0);
        sub_020cc7e0(0x12, 0);
        sub_020cc7b4(0x11, 0);
        sub_020cc7b4(0x12, 1);
        sub_02032d88(D_02291448[o->h82 + o->h88]);
        sub_0203db5c();
        sub_0203db84(0, sub_0203d528(D_02291448[o->h82 + o->h88]));
        sub_0203d86c(o->h8e, 2, num, 0);
        num[2] = 0xffff;
        sub_0203db84(1, num);
        msg[0] = 0xffff;
        sub_0202cf5c(sub_0202e574(0xa5), msg);
        o->h78 = 0xe;
        D_02291381 = 0;
        goto done;
    }
    if (st == 0xe) {
        u16 num[4];
        u16 msg[8];
        u16 n0;
        u8 sel;
        r = sub_0202cbc4();
        switch (r) {
        case 0:
            sub_0202cb34();
            e = sub_02032d88(D_02291448[o->h82 + o->h88]);
            sub_0205ecc8(D_02291448[o->h82 + o->h88], o->h8e);
            sub_02033918(-o->h8e * e->h4);
            sub_0202cc2c(0xa6, -1, 2);
            o->h78 = 0xf;
            sub_020cc7e0(0x11, 0);
            sub_020cc7e0(0x12, 0);
            func_ov09_0228A4EC(o, 2);
            sub_0204bfa4(1);
            break;
        default:
            ((void)0);
            break;
        case 1:
        case 0x270f:
            sub_0202cb34();
            sub_0204bfa4(3);
            o->h78 = 0xb;
            sub_020cc7e0(0x11, 0);
            sub_020cc7e0(0x12, 0);
            break;
        }
        if (sub_02080abc() & 2) {
            sub_0202cb34();
            sub_020cc7e0(0x11, 0);
            sub_020cc7e0(0x12, 0);
            o->h78 = 0xb;
            sub_0204bfa4(3);
        }
        v = sub_02055d70(D_02290800, 2);
        sel = 0xff;
        if ((v >> 8) != 0xff) {
            sel = v >> 8;
            if (sel < 2) {
                o->h7e = sel;
            }
            D_02291383 = 0;
        } else if ((u8)v != 0xff) {
            sel = v;
            if (sel > 2) {
                sel = 0xff;
            }
            D_02291383 = 1;
        }
        n0 = o->h8e;
        if ((sub_02080aec() & 0x10) || (sel == 1 && D_02291382 != D_02291383)) {
            o->h8e++;
            if (o->h90 < o->h8e) {
                o->h8e = o->h90;
            } else {
                sub_0204bfa4(0);
            }
        }
        if ((sub_02080aec() & 0x20) || (sel == 0 && D_02291382 != D_02291383)) {
            if (o->h8e > 1) {
                o->h8e = o->h8e - 1;
                sub_0204bfa4(0);
            }
        }
        if (sub_02080aec() & 0x40) {
            if (o->h8e != o->h90) {
                sub_0204bfa4(0);
            }
            o->h8e += 10;
            if (o->h90 <= o->h8e) {
                o->h8e = o->h90;
            }
        }
        if (sub_02080aec() & 0x80) {
            if (o->h8e != 1) {
                sub_0204bfa4(0);
            }
            if (o->h8e >= 10) {
                o->h8e -= 10;
            } else {
                o->h8e = 1;
            }
        }
        if (D_02291381 < 0x3c) {
            D_02291381++;
        }
        if (o->h8e != n0 || D_02291381 == 5) {
            if (o->h8e > 1) {
                sub_020cc7e0(0x11, 1);
            } else {
                sub_020cc7e0(0x11, 0);
            }
            if (o->h8e < o->h90) {
                sub_020cc7e0(0x12, 1);
            } else {
                sub_020cc7e0(0x12, 0);
            }
            sub_0203db5c();
            sub_0203db84(0, sub_0203d528(D_02291448[o->h82 + o->h88]));
            sub_0203d86c(o->h8e, 2, num, 0);
            num[2] = 0xffff;
            sub_0203db84(1, num);
            e = sub_02032d88(D_02291448[o->h82 + o->h88]);
            sub_0203d86c(o->h8e * e->h4, 6, msg, 0);
            msg[6] = 0x5c;
            msg[7] = 0xffff;
            sub_0202cf5c(sub_0202e574(0xa5), msg);
        }
        D_02291382 = D_02291383;
        goto done;
    }
    if (st == 0xf) {
        sub_020cc7e0(0x11, 0);
        sub_020cc7e0(0x12, 0);
        sub_0203db84(0, sub_0203d528(D_02291448[o->h82 + o->h88]));
        p1 = sub_0203d714(&D_0228F9E0, 0x3b);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        o->h78 = 0x10;
        goto done;
    }
    if (st == 0x10) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        func_ov09_0228E980(o);
        func_ov09_0228E530(o);
        func_ov09_0228E2C8(o);
        func_ov09_0228A1D4(o, 1);
        func_ov09_0228A050(o, 0);
        o->h7e = 0;
        o->h78 = 2;
        goto done;
    }
    if (st == 0x11) {
        p1 = sub_0203d714(&D_0228F9E0, 0x13);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        sub_0204bfa4(4);
        o->h78 = 0x12;
        goto done;
    }
    if (st == 0x12) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        o->h78 = 0xb;
        goto done;
    }
    if (st == 0x14) {
        o->h88 = 0;
        o->h82 = 0;
        func_ov09_0228A050(o, 3);
        func_ov09_0228D910(o, 1);
        func_ov09_0228E35C(o, g_021357C8.stacks[o->h82 + o->h88].id);
        func_ov09_0228E7A8(o, g_021357C8.stacks[o->h82 + o->h88].id);
        o->h78 = 0x15;
        goto done;
    }
    if (st == 0x15) {
        ur = func_ov09_02289A78(o, 1);
        if (ur < 0x80) {
            o->h78 = 0x16;
            goto done;
        }
        if (ur == 0xfd) {
            func_ov09_0228E7A8(o, g_021357C8.stacks[o->h82 + o->h88].id);
            func_ov09_0228E35C(o, g_021357C8.stacks[o->h82 + o->h88].id);
            func_ov09_0228D910(o, 1);
            goto done;
        }
        if (ur == 0xfe) {
            func_ov09_0228E980(o);
            func_ov09_0228E530(o);
            func_ov09_0228E2C8(o);
            func_ov09_0228A1D4(o, 1);
            func_ov09_0228A050(o, 0);
            o->h7c = 0;
            o->h78 = 2;
        }
        goto done;
    }
    if (st == 0x16) {
        u16 num[4];
        u16 msg[8];
        func_ov09_0228A050(o, 4);
        o->h90 = func_ov09_02289FFC(g_021357C8.stacks[o->h82 + o->h88].id);
        sub_02032d88(g_021357C8.stacks[o->h82 + o->h88].id);
        sub_0203db5c();
        sub_0203db84(0, sub_0203d528(g_021357C8.stacks[o->h82 + o->h88].id));
        sub_0203d86c(o->h8e, 2, num, 0);
        num[2] = 0xffff;
        sub_0203db84(1, num);
        msg[0] = 0xffff;
        sub_0202c174(0xa7, 7, 8, 4);
        o->h8e = 1;
        o->h78 = 0x17;
        goto done;
    }
    if (st == 0x17) {
        u16 num[4];
        u16 msg[8];
        if (sub_0202cbf8() != 0) {
            goto done;
        }
        sub_020cc7e0(0x11, 0);
        sub_020cc7e0(0x12, 0);
        sub_020cc7b4(0x11, 0);
        sub_020cc7b4(0x12, 1);
        sub_02032d88(g_021357C8.stacks[o->h82 + o->h88].id);
        sub_0203db5c();
        sub_0203db84(0, sub_0203d528(g_021357C8.stacks[o->h82 + o->h88].id));
        sub_0203d86c(o->h8e, 2, num, 0);
        num[2] = 0xffff;
        sub_0203db84(1, num);
        msg[0] = 0xffff;
        sub_0202cf5c(sub_0202e574(0xa7), msg);
        o->h78 = 0x18;
        D_02291382 = 0;
        D_02291383 = 0;
        D_02291381 = 0;
        goto done;
    }
    if (st == 0x18) {
        u16 num[4];
        u16 msg[8];
        u16 n0;
        u8 sel;
        r = sub_0202cbc4();
        switch (r) {
        case 0:
            sub_0202cb34();
            o->h8c = g_021357C8.stacks[o->h82 + o->h88].id;
            e = sub_02032d88(g_021357C8.stacks[o->h82 + o->h88].id);
            func_ov09_02289EF8(g_021357C8.stacks[o->h82 + o->h88].id, o->h8e);
            sub_02033918(o->h8e * e->h4 / 2);
            sub_0202cc2c(0xa6, -1, 2);
            o->h78 = 0x19;
            sub_020cc7e0(0x11, 0);
            sub_020cc7e0(0x12, 0);
            func_ov09_0228A4EC(o, 2);
            sub_0204bfa4(1);
            break;
        default:
            ((void)0);
            break;
        case 1:
        case 0x270f:
            sub_0202cb34();
            sub_0204bfa4(3);
            o->h78 = 0x15;
            sub_020cc7e0(0x11, 0);
            sub_020cc7e0(0x12, 0);
            break;
        }
        if (sub_02080abc() & 2) {
            sub_0202cb34();
            sub_020cc7e0(0x11, 0);
            sub_020cc7e0(0x12, 0);
            o->h78 = 0x15;
            sub_0204bfa4(3);
        }
        v = sub_02055d70(D_02290800, 2);
        sel = 0xff;
        if ((v >> 8) != 0xff) {
            sel = v >> 8;
            if (sel < 2) {
                o->h7e = sel;
            }
            D_02291383 = 0;
        } else if ((u8)v != 0xff) {
            sel = v;
            if (sel < 2) {
                sel = 0xff;
            }
            D_02291383 = 1;
        }
        n0 = o->h8e;
        if ((sub_02080aec() & 0x10) || (sel == 1 && D_02291382 != D_02291383)) {
            o->h8e++;
            if (o->h90 < o->h8e) {
                o->h8e = o->h90;
            } else {
                sub_0204bfa4(0);
            }
        }
        if ((sub_02080aec() & 0x20) || (sel == 0 && D_02291382 != D_02291383)) {
            if (o->h8e > 1) {
                o->h8e = o->h8e - 1;
                sub_0204bfa4(0);
            }
        }
        if (sub_02080aec() & 0x40) {
            if (o->h8e != o->h90) {
                sub_0204bfa4(0);
            }
            o->h8e += 10;
            if (o->h90 <= o->h8e) {
                o->h8e = o->h90;
            }
        }
        if (sub_02080aec() & 0x80) {
            if (o->h8e != 1) {
                sub_0204bfa4(0);
            }
            if (o->h8e >= 10) {
                o->h8e -= 10;
            } else {
                o->h8e = 1;
            }
        }
        if (D_02291381 < 0x3c) {
            D_02291381++;
        }
        if (o->h8e != n0 || D_02291381 == 5) {
            if (o->h8e > 1) {
                sub_020cc7e0(0x11, 1);
            } else {
                sub_020cc7e0(0x11, 0);
            }
            if (o->h8e < o->h90) {
                sub_020cc7e0(0x12, 1);
            } else {
                sub_020cc7e0(0x12, 0);
            }
            sub_0203db5c();
            sub_0203db84(0, sub_0203d528(g_021357C8.stacks[o->h82 + o->h88].id));
            sub_0203d86c(o->h8e, 2, num, 0);
            num[2] = 0xffff;
            sub_0203db84(1, num);
            e = sub_02032d88(g_021357C8.stacks[o->h82 + o->h88].id);
            sub_0203d86c(o->h8e * e->h4 / 2, 6, msg, 0);
            msg[6] = 0x5c;
            msg[7] = 0xffff;
            sub_0202cf5c(sub_0202e574(0xa7), msg);
        }
        D_02291382 = D_02291383;
        goto done;
    }
    if (st == 0x19) {
        sub_020cc7e0(0x11, 0);
        sub_020cc7e0(0x12, 0);
        sub_0203db84(0, sub_0203d528(o->h8c));
        p1 = sub_0203d714(&D_0228F9E0, 0x3c);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        o->h78 = 0x1a;
        goto done;
    }
    if (st == 0x1a) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        func_ov09_0228E980(o);
        func_ov09_0228E530(o);
        func_ov09_0228E2C8(o);
        func_ov09_0228A1D4(o, 1);
        func_ov09_0228A050(o, 0);
        o->h7c = 0;
        o->h7e = 1;
        o->h78 = 2;
        goto done;
    }
    if (st == 0x1b) {
        p1 = sub_0203d714(&D_0228F9E0, 0x3d);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        sub_0204bfa4(4);
        o->h78 = 0x1c;
        goto done;
    }
    if (st == 0x1c) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        o->h7c = 0;
        o->h78 = 2;
        goto done;
    }
    if (st == 0x1e) {
        p1 = sub_0203d714(&D_0228F9E0, 0x40);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        sub_0204bfa4(4);
        o->h78 = 0x1f;
        goto done;
    }
    if (st == 0x1f) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        o->h78 = 0xb;
    }

done:
    sub_020cc61c();
    return 0;
}

void func_ov09_02287B08(Shop *o)
{
    u8 i;
    u16 *src;

    if (o->h94 < 0xa || o->h94 >= 0x12) {
        sub_02006fdc();
    }
    src = D_022908B0[o->h94 - 0xa];
    sub_0201a154(D_022913E8, 0xff, 0x60);
    i = 0;
    for (;;) {
        u16 v = src[i];
        if (v == 0xffff) {
            break;
        }
        D_022913E8[i] = v;
        i = i + 1;
    }
    sub_0202eb88(0xd);
    { volatile u16 *r = (volatile u16 *)REG_POWCNT_ADDR; *r = *r & ~0x8000; }
    sub_02049d94(0, 1, 2, 3);
    sub_02049e24(0, 1, 2, 3);
    sub_0204b62c(0, 0, 0);
    sub_0204b62c(1, 0, 0);
    sub_0204b62c(2, 0, 0);
    sub_0204b62c(3, 0, 0);
    sub_0204b64c(0, 0, 0);
    sub_0204b64c(1, 0, 0);
    sub_0204b64c(2, 0, 0);
    sub_0204b64c(3, 0, 0);
    sub_0207f158((u8 *)o + 0x1c, 0x77, 3, 0xd);
    sub_0207f194((u8 *)o + 0x34, 0x77, 3, 0xe);
    o->w4c = sub_0204d1b0(0xea, 6, 6, 1, 0x2710);
    o->w50 = sub_0204d180(0xda, 6, 6, 1, 0x2710);
    o->b77 = sub_0204ef08(2, -1, 0xf);
    o->b76 = sub_0204edbc(2, -1, 0xf);
    sub_0204e848(0, 1);
    sub_0204e82c(0, 1);
    sub_020cc4c8(D_02290F58, 0x11);
    o->h78 = 0;
    o->opened = 0;
    o->h7e = 0;
    o->h92 = 0;
    sub_020603f0();
}

void func_ov09_02287D18(Shop *o)
{
    sub_02060524();
    sub_020cc730();
    sub_0207ac0c();
    sub_0207ac30();
    sub_0204f2b0(o->b76);
    sub_0204f2bc(o->b77);
    sub_0204d430(o->w50);
    sub_0204d444(o->w4c);
    sub_0207f990(o->subPal);
    sub_0207f990(o->topPal);
    sub_020823d8(sub_0208245c());
}
s32 func_ov09_02287D6C(Shop *o)
{
    s32 st;
    s32 r;
    s32 r5;
    u16 *t;
    s32 cnt;
    s32 i;
    u16 *p1;
    u16 *p2;
    u16 *p3;
    s32 w;
    u16 v;
    EquipRec *pw;
    st = o->h78;

    if (st == 0) {
        sub_020cc7e0(0, 1);
        sub_020cc7e0(1, 1);
        func_ov09_0228A050(o, 0);
        func_ov09_0228A4EC(o, 3);
        func_ov09_0228A1D4(o, 1);
        o->h7c = 0;
        o->h78 = 1;
        o->h96 = 0x1e;
        goto done;
    }
    if (st == 1) {
        sub_0202e000(0, 0, 2);
        sub_0202e088(0, 0, 2);
        o->h78 = 2;
        goto done;
    }
    if (st == 2) {
        if (o->h96 != 0) {
            o->h96--;
        }
        if (o->h96 != 0) {
            goto done;
        }
        r = func_ov09_022888A4(o);
        if (r == 0) {
            cnt = 0;
            for (i = 0; i < 0x63; i++) {
                if (g_021357C8.bag[i].id != 0) {
                    cnt++;
                }
            }
            if (cnt == 0x63) {
                o->h78 = 0x1c;
                goto done;
            }
            func_ov09_0228A490(o);
            sub_020cc7e0(3, 0);
            sub_020cc7e0(4, 0);
            o->h7c = 0;
            o->h78 = 0xa;
            o->h88 = 0;
            goto done;
        }
        if (r == 1) {
            cnt = 0;
            for (i = 0; i < 0x63; i++) {
                if (g_021357C8.bag[i].id != 0) {
                    cnt++;
                }
            }
            if (cnt == 0) {
                o->h78 = 0x1a;
                goto done;
            }
            func_ov09_0228A490(o);
            sub_020cc7e0(3, 0);
            sub_020cc7e0(4, 0);
            o->h7c = 0;
            o->h78 = 0x14;
            o->h88 = 0;
            goto done;
        }
        if (r == 2) {
            o->h7c = 0;
            o->h78 = 3;
        }
        goto done;
    }
    if (st == 3) {
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        o->h8a = 0x20;
        o->h78 = 4;
        goto done;
    }
    if (st == 4) {
        if (--o->h8a != 0) {
            goto done;
        }
        func_ov09_0228A714(o, 3);
        func_ov09_0228A490(o);
        func_ov09_0228A178(o);
        return 1;
    }
    if (st == 0xa) {
        o->h88 = 0;
        o->h82 = 0;
        func_ov09_0228A050(o, 5);
        func_ov09_0228E9DC(o, D_022913E8[o->h82 + o->h88]);
        func_ov09_0228ED50(o, D_022913E8[o->h82 + o->h88]);
        func_ov09_0228D910(o, 2);
        func_ov09_0228EF5C(o);
        o->h78 = 0xb;
        goto done;
    }
    if (st == 0xb) {
        r = func_ov09_02289A78(o, 2);
        if ((unsigned long)r < 0x40) {
            v = D_022913E8[o->h82 + o->h88];
            pw = sub_02032ccc(v);
            if (g_021357C8.money >= pw->w4) {
                o->h78 = 0xc;
            } else {
                o->h78 = 0x10;
            }
            goto done;
        }
        if (r == 0xfd) {
            func_ov09_0228E9DC(o, D_022913E8[o->h82 + o->h88]);
            func_ov09_0228ED50(o, D_022913E8[o->h82 + o->h88]);
            func_ov09_0228D910(o, 2);
            goto done;
        }
        if (r == 0xfe) {
            func_ov09_0228F008(o);
            func_ov09_0228ECDC(o);
            func_ov09_0228E2C8(o);
            func_ov09_0228EF3C(o);
            func_ov09_0228A1D4(o, 1);
            func_ov09_0228A050(o, 0);
            o->h78 = 2;
        }
        goto done;
    }
    if (st == 0xc) {
        v = D_022913E8[o->h82 + o->h88];
        t = sub_0203d528((s16)v);
        sub_0203db84(0, t);
        v = D_022913E8[o->h82 + o->h88];
        pw = sub_02032ccc(v);
        sub_0203dc1c(1, pw->w4, 6, 8);
        p1 = sub_0203d714(&D_0228F9E0, 0xb);
        p2 = sub_0203d714(&D_0228F9E0, 0xc);
        p3 = sub_0203d714(&D_0228F9E0, 0xd);
        sub_0202d068(3, p1, p2, p3, 0xb, 0xc, 0xf);
        o->h78 = 0xd;
        goto done;
    }
    if (st == 0xd) {
        r5 = sub_0202de1c();
        if (r5 == -1) {
            goto done;
        }
        sub_0202cb34();
        if (r5 != 0) {
            o->h78 = 0xb;
            goto done;
        }
        v = D_022913E8[o->h82 + o->h88];
        pw = sub_02032ccc(v);
        o->h78 = 0xe;
        sub_02033918(-(long)pw->w4);
        v = D_022913E8[o->h82 + o->h88];
        sub_0205f0ac(v);
        func_ov09_0228A4EC(o, 3);
        goto done;
    }
    if (st == 0xe) {
        v = D_022913E8[o->h82 + o->h88];
        t = sub_0203d528((s16)v);
        sub_0203db84(0, t);
        p1 = sub_0203d714(&D_0228F9E0, 0x3b);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        o->h78 = 0xf;
        goto done;
    }
    if (st == 0xf) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        func_ov09_0228F008(o);
        func_ov09_0228ECDC(o);
        func_ov09_0228E2C8(o);
        func_ov09_0228EF3C(o);
        func_ov09_0228A1D4(o, 1);
        func_ov09_0228A050(o, 0);
        o->h78 = 2;
        goto done;
    }
    if (st == 0x10) {
        p1 = sub_0203d714(&D_0228F9E0, 0x13);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        sub_0204bfa4(4);
        o->h78 = 0x11;
        goto done;
    }
    if (st == 0x11) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        o->h78 = 0xb;
        goto done;
    }
    if (st == 0x14) {
        o->h88 = 0;
        o->h82 = 0;
        func_ov09_0228A050(o, 6);
        func_ov09_0228E9DC(o, g_021357C8.bag[o->h82 + o->h88].kind);
        func_ov09_0228D910(o, 3);
        o->h78 = 0x15;
        goto done;
    }
    if (st == 0x15) {
        r = func_ov09_02289A78(o, 3);
        if ((unsigned long)r < 0x63) {
            o->h78 = 0x16;
            goto done;
        }
        if (r == 0xfd) {
            func_ov09_0228E9DC(o, g_021357C8.bag[o->h82 + o->h88].kind);
            func_ov09_0228D910(o, 3);
            goto done;
        }
        if (r == 0xfe) {
            func_ov09_0228ECDC(o);
            func_ov09_0228E2C8(o);
            func_ov09_0228A1D4(o, 1);
            func_ov09_0228A050(o, 0);
            o->h78 = 2;
        }
        goto done;
    }
    if (st == 0x16) {
        t = sub_0203d528((s16)g_021357C8.bag[o->h82 + o->h88].kind);
        sub_0203db84(0, t);
        pw = sub_02032ccc(g_021357C8.bag[o->h82 + o->h88].kind);
        sub_0203dc1c(1, pw->w4 >> 1, 6, 8);
        p1 = sub_0203d714(&D_0228F9E0, 0xe);
        p2 = sub_0203d714(&D_0228F9E0, 0xf);
        p3 = sub_0203d714(&D_0228F9E0, 0x10);
        sub_0202d068(3, p1, p2, p3, 0xb, 0xc, 0xf);
        o->h78 = 0x17;
        goto done;
    }
    if (st == 0x17) {
        r5 = sub_0202de1c();
        if (r5 == -1) {
            goto done;
        }
        sub_0202cb34();
        if (r5 != 0) {
            o->h78 = 0x15;
            goto done;
        }
        pw = sub_02032ccc(g_021357C8.bag[o->h82 + o->h88].kind);
        w = g_021357C8.bag[o->h82 + o->h88].id;
        o->h8c = g_021357C8.bag[o->h82 + o->h88].kind;
        o->h78 = 0x18;
        sub_02033918(pw->w4 >> 1);
        sub_0205f0fc(w);
        func_ov09_0228A4EC(o, 3);
        goto done;
    }
    if (st == 0x18) {
        t = sub_0203d528((s16)o->h8c);
        sub_0203db84(0, t);
        p1 = sub_0203d714(&D_0228F9E0, 0x3c);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        o->h78 = 0x19;
        goto done;
    }
    if (st == 0x19) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        func_ov09_0228ECDC(o);
        func_ov09_0228E2C8(o);
        func_ov09_0228A1D4(o, 1);
        func_ov09_0228A050(o, 0);
        o->h78 = 2;
        goto done;
    }
    if (st == 0x1a) {
        p1 = sub_0203d714(&D_0228F9E0, 0x3d);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        sub_0204bfa4(4);
        o->h78 = 0x1b;
        goto done;
    }
    if (st == 0x1b) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        func_ov09_0228D070(o);
        func_ov09_0228D870(o);
        func_ov09_0228A1D4(o, 1);
        func_ov09_0228A050(o, 0);
        o->h78 = 2;
        o->h7c = 0;
        goto done;
    }
    if (st == 0x1c) {
        p1 = sub_0203d714(&D_0228F9E0, 0x3f);
        sub_0202d068(0, p1, 0, 0, 0xb, 0xc, 0xf);
        sub_0204bfa4(4);
        o->h78 = 0x1d;
        goto done;
    }
    if (st == 0x1d) {
        if (sub_0202de1c() == -1) {
            goto done;
        }
        sub_0202cb34();
        func_ov09_0228D070(o);
        func_ov09_0228D870(o);
        func_ov09_0228A1D4(o, 1);
        func_ov09_0228A050(o, 0);
        o->h78 = 2;
        sub_020cc7e0(3, 1);
        sub_020cc7e0(4, 1);
        sub_020cc7b4(3, 0);
        sub_020cc7b4(4, 2);
        goto done;
    }

done:
    sub_020cc61c();
    return 0;
}

u8 func_ov09_022888A4(Shop *o)
{
    s32 r;
    u8 r5;
    u32 lo;

    if (o->h7c == 0) {
        sub_020cc7e0(3, 1);
        sub_020cc7e0(4, 1);
        sub_020cc7b4(3, 0);
        sub_020cc7b4(4, 2);
        o->h7c = 1;
    } else if (o->h7c == 1) {
        sub_020cc81c(3, 0x10, (s16)(o->h7e * 16 + 0x30));
        sub_020cc81c(4, 0x30, (s16)(o->h7e * 16 + 0x30));
        r = sub_02055d70(D_0229098C, 5);
        r5 = 0xff;
        if ((r >> 8) != 0xff) {
            r5 = (u8)(r >> 8);
            if (r5 <= 2) {
                o->h7e = r5;
                r5 = 3;
            }
        } else {
            lo = r & 0xff;
            if (lo != 0xff) {
                r5 = lo & 0xff;
                if (r5 <= 2) {
                    if (o->h7e != r5) {
                        sub_0204bfa4(0);
                    }
                    o->h7e = r5;
                }
                if (r5 == 4) {
                    r5 = 0xff;
                }
            } else {
                if (sub_02080abc() & 1) {
                    r5 = 3;
                } else {
                    if (sub_02080abc() & 2) {
                        r5 = 4;
                    }
                }
            }
        }
        if (r5 == 3) {
            sub_020cc7b4(3, 1);
            sub_020cc7b4(4, 3);
            sub_020cc81c(3, 0x10, 0xff);
            sub_020cc81c(4, 0x30, 0xff);
            sub_020cc7e0(3, 0);
            sub_020cc7e0(4, 0);
            sub_0204bfa4(1);
            return (u8)o->h7e;
        }
        if (r5 == 4) {
            sub_0204bfa4(3);
            return 2;
        }
        if (sub_02080aec() & 0x40) {
            if (o->h7e == 0) {
                o->h7e = 3;
            }
            o->h7e = o->h7e - 1;
            sub_0204bfa4(0);
        } else if (sub_02080aec() & 0x80) {
            o->h7e = o->h7e + 1;
            if (o->h7e == 3) {
                o->h7e = 0;
            }
            sub_0204bfa4(0);
        }
    }
    return 0xff;
}

u8 func_ov09_02288AB8(Shop *o)
{
    s32 n;
    u8 r5;
    s32 m;
    u8 r8;
    s32 sb;
    s32 r;

    n = func_ov09_022855B4();
    r5 = (u8)o->h80;
    if (o->h7c == 0) {
        sub_020cc7e0(3, 1);
        sub_020cc7e0(4, 1);
        sub_020cc7b4(3, 0);
        sub_020cc7b4(4, 2);
        o->h7c = 1;
    } else if (o->h7c == 1) {
    sub_020cc81c(3, 0x50, (s16)(o->h80 * 16 + 0x40));
    sub_020cc81c(4, 0xb0, (s16)(o->h80 * 16 + 0x40));
    m = func_ov09_022855B4();
    r = sub_02055d70(D_02290B04, 6);
    sb = r >> 8;
    r8 = 0xff;
    if (sb != 0xff) {
        if (!(sub_02080aac() & 0xc0)) {
            r8 = (u8)sb;
            if ((s32)r8 < m) {
                o->h80 = r8;
                r8 = 4;
            }
        }
    } else {
        sb = (u8)r;
        if (sb != 0xff) {
            if (!(sub_02080aac() & 0xc0)) {
                r8 = (u8)sb;
                if ((s32)r8 > m - 1) {
                    r8 = (u8)((u8)m - 1);
                }
                if (r8 < 4) {
                    if (o->h80 != r8) {
                        sub_0204bfa4(0);
                    }
                    o->h80 = r8;
                }
                if (r8 == 5) {
                    r8 = 0xff;
                }
            }
        } else {
            if (sub_02080abc() & 1) {
                r8 = 4;
            } else if (sub_02080abc() & 2) {
                r8 = 5;
            }
        }
    }

    if (r8 == 4) {
        if (r5 == o->h80) {
            sub_0204bfa4(1);
            return (u8)o->h80;
        }
    } else if (r8 == 5) {
        sub_0204bfa4(3);
        return 0xfe;
    } else {
        if (sub_02080aec() & 0x40) {
            if (o->h80 == 0) {
                o->h80 = n;
            }
            o->h80 = o->h80 - 1;
            sub_0204bfa4(0);
        } else if (sub_02080aec() & 0x80) {
            o->h80 = o->h80 + 1;
            if (o->h80 == n) {
                o->h80 = 0;
            }
            sub_0204bfa4(0);
        }
    }

    if (r5 != o->h80) {
        func_ov09_0228A97C(o, (u8)o->h80);
    }
    }
    return 0xff;
}

u8 func_ov09_02288CDC(Shop *o)
{
    s32 r;
    u32 s;
    s32 hi;
    u32 lo;

    if (o->h7c == 0) {
        sub_020cc7e0(3, 1);
        sub_020cc7e0(4, 1);
        sub_020cc7b4(3, 0);
        sub_020cc7b4(4, 2);
        o->h7c = 1;
    } else if (o->h7c == 1) {
        sub_020cc81c(3, 0x38, o->h84 * 16 + 0x40);
        sub_020cc81c(4, 0xc8, o->h84 * 16 + 0x40);
        r = sub_02055d70(D_02290B34, 6);
        hi = r >> 8;
        s = 0xff;
        if (hi != 0xff) {
            if (!(sub_02080aac() & 0xc0)) {
                s = hi & 0xff;
                if (s <= 3) {
                    o->h84 = s;
                    s = 4;
                }
            }
        } else {
            lo = r & 0xff;
            if (lo != 0xff) {
                if (!(sub_02080aac() & 0xc0)) {
                    s = lo & 0xff;
                    if (s < 4) {
                        if (o->h84 != s) {
                            sub_0204bfa4(0);
                        }
                        o->h84 = s;
                    }
                    if (s == 5) {
                        s = 0xff;
                    }
                }
            } else {
                if (sub_02080abc() & 1) {
                    s = 4;
                } else if (sub_02080abc() & 2) {
                    s = 5;
                }
            }
        }
        if (s == 4) {
            sub_0204bfa4(1);
            return (u8)o->h84;
        }
        if (s == 5) {
            sub_0204bfa4(3);
            return 0xfe;
        }
        if (sub_02080aec() & 0x40) {
            if (o->h84 == 0) {
                o->h84 = 4;
            }
            o->h84 = o->h84 - 1;
            sub_0204bfa4(0);
        } else if (sub_02080aec() & 0x80) {
            o->h84 = o->h84 + 1;
            if (o->h84 == 4) {
                o->h84 = 0;
            }
            sub_0204bfa4(0);
        }
    }
    return 0xff;
}
u8 func_ov09_02288EB8(Shop *o)
{
    u8 cnt;
    u8 i;
    u8 m;
    u8 sel;
    s32 r;
    s32 a;
    u32 x;
    u32 y;
    u8 lo;
    u8 s;

    cnt = 0;
    for (i = 0; i < 8; i++) {
        if (D_0228F0D4[i] != 0) {
            cnt = cnt + 1;
        }
    }
    if (cnt > 6) {
        m = cnt - 6;
    } else {
        m = 0;
    }
    sel = o->h82 + o->h88;
    if (o->h7c == 0) {
        sub_020cc7e0(3, 1);
        sub_020cc7e0(4, 1);
        sub_020cc7b4(3, 0);
        sub_020cc7b4(4, 2);
        o->h7c = 1;
    } else if (o->h7c == 1) {
        sub_020cc81c(3, 0x48, (s16)(o->h82 * 16 + 0x30));
        sub_020cc81c(4, 0xd8, (s16)(o->h82 * 16 + 0x30));
        if (sub_0208113c() != 0) {
            x = sub_0208118c();
            y = sub_0208119c();
            if (x > 0xe8 && x <= 0xf8 && y > 0x28 && y <= 0x9c && m != 0) {
                a = __aeabi_idivmod(0x64, m + 1);
                o->h88 = __aeabi_idivmod((u16)(y - 0x28), a);
                if (o->h88 > m) {
                    o->h88 = m;
                }
            }
        }
        r = sub_02055d70(D_02290BC8, 8);
        a = r >> 8;
        s = 0xff;
        if (a != 0xff) {
            if (!(sub_02080aac() & 0xf0)) {
                s = (u8)a;
                if (s <= 5) {
                    o->h82 = s;
                    s = 6;
                }
            }
        } else {
            a = (u8)r;
            if (a != 0xff) {
                if (!(sub_02080aac() & 0xf0)) {
                    s = a;
                    if (s < 6) {
                        if (o->h82 != s) {
                            sub_0204bfa4(0);
                        }
                        o->h82 = s;
                    }
                    if (s == 7) {
                        s = 0xff;
                    }
                }
            } else {
                if (sub_02080abc() & 1) {
                    s = 6;
                } else {
                    if (sub_02080abc() & 2) {
                        s = 7;
                    }
                }
            }
        }
        if (s == 6) {
            if (sel == o->h82 + o->h88) {
                SaveFarm *mon = &g_021357C8.farms[o->h80];
                if (mon->unk2C & (1 << D_0228F0D4[o->h82 + o->h88])) {
                    sub_0204bfa4(4);
                    return 0xff;
                }
                sub_0204bfa4(1);
                return (u8)(o->h82 + o->h88);
            }
        } else if (s == 7) {
            sub_0204bfa4(3);
            return 0xfe;
        } else if (sub_02080aec() & 0x40) {
            if (o->h82 == 0) {
                if (o->h88 == 0) {
                    o->h82 = 6;
                    o->h88 = m;
                } else {
                    o->h88 = o->h88 - 1;
                    o->h82 = 1;
                }
            }
            o->h82 = o->h82 - 1;
            sub_0204bfa4(0);
        } else if (sub_02080aec() & 0x80) {
            o->h82 = o->h82 + 1;
            if (o->h82 == 6) {
                if (o->h88 >= m) {
                    o->h82 = 0;
                    o->h88 = 0;
                } else {
                    o->h88 = o->h88 + 1;
                    o->h82 = 5;
                }
            }
            sub_0204bfa4(0);
        } else if (sub_02080aec() & 0x20) {
            if (o->h88 < 6) {
                if (o->h88 != 0) {
                    o->h88 = 0;
                    sub_0204bfa4(0);
                }
            } else {
                o->h88 = o->h88 - 6;
                sub_0204bfa4(0);
            }
        } else if (sub_02080aec() & 0x10) {
            if (o->h88 < m - 6) {
                o->h88 = o->h88 + 6;
                sub_0204bfa4(0);
            } else if (o->h88 != m) {
                o->h88 = m;
                sub_0204bfa4(0);
            }
        }
        if (sel != o->h82 + o->h88) {
            return 0xfd;
        }
    }
    return 0xff;
}

u8 func_ov09_0228929C(Shop *o)
{
    u8 cnt;
    u8 i;
    u8 m;
    u8 sel;
    s32 r;
    s32 a;
    u32 x;
    u32 y;
    u8 lo;
    u8 s;

    cnt = 0;
    for (i = 0; i < 0x10; i++) {
        if (D_0228F118[i] != 0) {
            cnt = cnt + 1;
        }
    }
    if (cnt > 6) {
        m = cnt - 6;
    } else {
        m = 0;
    }
    sel = o->h82 + o->h88;
    if (o->h7c == 0) {
        sub_020cc7e0(3, 1);
        sub_020cc7e0(4, 1);
        sub_020cc7b4(3, 0);
        sub_020cc7b4(4, 2);
        o->h7c = 1;
    } else if (o->h7c == 1) {
        sub_020cc81c(3, 0x48, (s16)(o->h82 * 16 + 0x30));
        sub_020cc81c(4, 0xd8, (s16)(o->h82 * 16 + 0x30));
        if (sub_0208113c() != 0) {
            x = sub_0208118c();
            y = sub_0208119c();
            if (x > 0xe8 && x <= 0xf8 && y > 0x28 && y <= 0x9c && m != 0) {
                a = __aeabi_idivmod(0x64, m + 1);
                o->h88 = __aeabi_idivmod((u16)(y - 0x28), a);
                if (o->h88 > m) {
                    o->h88 = m;
                }
            }
        }
        r = sub_02055d70(D_02290C08, 8);
        a = r >> 8;
        s = 0xff;
        if (a != 0xff) {
            if (!(sub_02080aac() & 0xf0)) {
                s = (u8)a;
                if (s <= 5) {
                    o->h82 = s;
                    s = 6;
                }
            }
        } else {
            a = (u8)r;
            if (a != 0xff) {
                if (!(sub_02080aac() & 0xf0)) {
                    s = a;
                    if (s < 6) {
                        if (o->h82 != s) {
                            sub_0204bfa4(0);
                        }
                        o->h82 = s;
                    }
                    if (s == 7) {
                        s = 0xff;
                    }
                }
            } else {
                if (sub_02080abc() & 1) {
                    s = 6;
                } else {
                    if (sub_02080abc() & 2) {
                        s = 7;
                    }
                }
            }
        }
        if (s == 6) {
            if (sel == o->h82 + o->h88) {
                SaveFarm *mon = &g_021357C8.farms[o->h80];
                if (mon->unk28 & (1 << D_0228F118[o->h82 + o->h88])) {
                    sub_0204bfa4(4);
                    return 0xff;
                }
                sub_0204bfa4(1);
                return (u8)(o->h82 + o->h88);
            }
        } else if (s == 7) {
            sub_0204bfa4(3);
            return 0xfe;
        } else if (sub_02080aec() & 0x40) {
            if (o->h82 == 0) {
                if (o->h88 == 0) {
                    o->h82 = 6;
                    o->h88 = m;
                } else {
                    o->h88 = o->h88 - 1;
                    o->h82 = 1;
                }
            }
            o->h82 = o->h82 - 1;
            sub_0204bfa4(0);
        } else if (sub_02080aec() & 0x80) {
            o->h82 = o->h82 + 1;
            if (o->h82 == 6) {
                if (o->h88 >= m) {
                    o->h82 = 0;
                    o->h88 = 0;
                } else {
                    o->h88 = o->h88 + 1;
                    o->h82 = 5;
                }
            }
            sub_0204bfa4(0);
        } else if (sub_02080aec() & 0x20) {
            if (o->h88 < 6) {
                if (o->h88 != 0) {
                    o->h88 = 0;
                    sub_0204bfa4(0);
                }
            } else {
                o->h88 = o->h88 - 6;
                sub_0204bfa4(0);
            }
        } else if (sub_02080aec() & 0x10) {
            if (o->h88 < m - 6) {
                o->h88 = o->h88 + 6;
                sub_0204bfa4(0);
            } else if (o->h88 != m) {
                o->h88 = m;
                sub_0204bfa4(0);
            }
        }
        if (sel != o->h82 + o->h88) {
            return 0xfd;
        }
    }
    return 0xff;
}

u8 func_ov09_02289680(Shop *o, s32 p)
{
    u8 cnt;
    u8 n;
    u8 i;
    u8 m;
    u8 sel;
    s32 r;
    s32 a;
    u32 x;
    u32 y;
    u8 lo;
    u8 s;

    cnt = 0;
    if (p == 0) {
        for (i = 0; i < 0x30; i++) {
            if (D_022914A8[i] != 0xffff) {
                cnt = cnt + 1;
            }
        }
    } else {
        for (i = 0; i < 0x32; i++) {
            if (g_021357C8.items[i].id != 0) {
                cnt = cnt + 1;
            }
        }
    }
    if (cnt > 6) {
        m = cnt - 6;
    } else {
        m = 0;
    }
    n = cnt;
    if (cnt > 6) {
        n = 6;
    }
    sel = o->h82 + o->h88;
    if (o->h7c == 0) {
        sub_020cc7e0(3, 1);
        sub_020cc7e0(4, 1);
        sub_020cc7b4(3, 0);
        sub_020cc7b4(4, 2);
        o->h7c = 1;
    } else if (o->h7c == 1) {
        sub_020cc81c(3, 0x48, (s16)(o->h82 * 16 + 0x30));
        sub_020cc81c(4, 0xd8, (s16)(o->h82 * 16 + 0x30));
        if (sub_0208113c() != 0) {
            x = sub_0208118c();
            y = sub_0208119c();
            if (x > 0xe8 && x <= 0xf8 && y > 0x28 && y <= 0x9c && m != 0) {
                a = __aeabi_idivmod(0x64, m + 1);
                o->h88 = __aeabi_idivmod((u16)(y - 0x28), a);
                if (o->h88 > m) {
                    o->h88 = m;
                }
            }
        }
        r = sub_02055d70(D_02290C48, 8);
        a = r >> 8;
        s = 0xff;
        if (a != 0xff) {
            if (!(sub_02080aac() & 0xf0)) {
                s = (u8)a;
                if (s < n) {
                    o->h82 = s;
                    s = 6;
                }
            }
        } else {
            a = (u8)r;
            if (a != 0xff) {
                if (!(sub_02080aac() & 0xf0)) {
                    s = a;
                    if (s < n) {
                        if (o->h82 != s) {
                            sub_0204bfa4(0);
                        }
                        o->h82 = s;
                    }
                    if (s == 7) {
                        s = 0xff;
                    }
                }
            } else {
                if (sub_02080abc() & 1) {
                    s = 6;
                } else {
                    if (sub_02080abc() & 2) {
                        s = 7;
                    }
                }
            }
        }
        if (s == 6) {
            if (sel == o->h82 + o->h88) {
                sub_0204bfa4(1);
                return (u8)(o->h82 + o->h88);
            }
        } else if (s == 7) {
            sub_0204bfa4(3);
            return 0xfe;
        } else if (sub_02080aec() & 0x40) {
            if (o->h82 == 0) {
                if (o->h88 == 0) {
                    o->h82 = n;
                    o->h88 = m;
                } else {
                    o->h88 = o->h88 - 1;
                    o->h82 = 1;
                }
            }
            o->h82 = o->h82 - 1;
            sub_0204bfa4(0);
        } else if (sub_02080aec() & 0x80) {
            o->h82 = o->h82 + 1;
            if (o->h82 == n) {
                if (o->h88 >= m) {
                    o->h82 = 0;
                    o->h88 = 0;
                } else {
                    o->h88 = o->h88 + 1;
                    o->h82 = n - 1;
                }
            }
            sub_0204bfa4(0);
        } else if (sub_02080aec() & 0x20) {
            if (o->h88 < 6) {
                if (o->h88 != 0) {
                    o->h88 = 0;
                    sub_0204bfa4(0);
                }
            } else {
                o->h88 = o->h88 - 6;
                sub_0204bfa4(0);
            }
        } else if (sub_02080aec() & 0x10) {
            if (o->h88 < m - 6) {
                o->h88 = o->h88 + 6;
                sub_0204bfa4(0);
            } else if (o->h88 != m) {
                o->h88 = m;
                sub_0204bfa4(0);
            }
        }
        if (sel != o->h82 + o->h88) {
            return 0xfd;
        }
    }
    return 0xff;
}

u8 func_ov09_02289A78(Shop *o, s32 p)
{
    u8 cnt;
    u8 n;
    u8 i;
    u8 m;
    u8 sel;
    s32 r;
    s32 a;
    u32 x;
    u32 y;
    u8 lo;
    u8 s;

    cnt = 0;
    if (p == 0) {
        for (i = 0; i < 0x30; i++) {
            if (D_02291448[i] != 0xffff) {
                cnt = cnt + 1;
            }
        }
    } else if (p == 1) {
        for (i = 0; i < 0x39; i++) {
            if (g_021357C8.stacks[i].unk0 != 0) {
                cnt = cnt + 1;
            }
        }
    } else if (p == 2) {
        for (i = 0; i < 0x30; i++) {
            if (D_022913E8[i] != 0xffff) {
                cnt = cnt + 1;
            }
        }
    } else if (p == 3) {
        for (i = 0; i < 0x63; i++) {
            if (g_021357C8.bag[i].id != 0) {
                cnt = cnt + 1;
            }
        }
    }    if (cnt > 6) {
        m = cnt - 6;
    } else {
        m = 0;
    }
    n = cnt;
    if (cnt > 6) {
        n = 6;
    }
    sel = o->h82 + o->h88;
    if (o->h7c == 0) {
        sub_020cc7e0(3, 1);
        sub_020cc7e0(4, 1);
        sub_020cc7b4(3, 0);
        sub_020cc7b4(4, 2);
        o->h7c = 1;
    } else if (o->h7c == 1) {
        sub_020cc81c(3, 0x48, (s16)(o->h82 * 16 + 0x30));
        sub_020cc81c(4, 0xd8, (s16)(o->h82 * 16 + 0x30));
        if (sub_0208113c() != 0) {
            x = sub_0208118c();
            y = sub_0208119c();
            if (x > 0xe8 && x <= 0xf8 && y > 0x28 && y <= 0x9c && m != 0) {
                a = __aeabi_idivmod(0x64, m + 1);
                o->h88 = __aeabi_idivmod((u16)(y - 0x28), a);
                if (o->h88 > m) {
                    o->h88 = m;
                }
            }
        }
        r = sub_02055d70(D_02290C88, 8);
        a = r >> 8;
        s = 0xff;
        if (a != 0xff) {
            if (!(sub_02080aac() & 0xf0)) {
                s = (u8)a;
                if (s < n) {
                    o->h82 = s;
                    s = 6;
                }
            }
        } else {
            a = (u8)r;
            if (a != 0xff) {
                if (!(sub_02080aac() & 0xf0)) {
                    s = a;
                    if (s < n) {
                        if (o->h82 != s) {
                            sub_0204bfa4(0);
                        }
                        o->h82 = s;
                    }
                    if (s == 7) {
                        s = 0xff;
                    }
                }
            } else {
                if (sub_02080abc() & 1) {
                    s = 6;
                } else {
                    if (sub_02080abc() & 2) {
                        s = 7;
                    }
                }
            }
        }
        if (s == 6) {
            if (sel == o->h82 + o->h88) {
                sub_0204bfa4(1);
                return (u8)(o->h82 + o->h88);
            }
        } else if (s == 7) {
            sub_0204bfa4(3);
            return 0xfe;
        } else if (sub_02080aec() & 0x40) {
            if (o->h82 == 0) {
                if (o->h88 == 0) {
                    o->h82 = n;
                    o->h88 = m;
                } else {
                    o->h88 = o->h88 - 1;
                    o->h82 = 1;
                }
            }
            o->h82 = o->h82 - 1;
            sub_0204bfa4(0);
        } else if (sub_02080aec() & 0x80) {
            o->h82 = o->h82 + 1;
            if (o->h82 == n) {
                if (o->h88 >= m) {
                    o->h82 = 0;
                    o->h88 = 0;
                } else {
                    o->h88 = o->h88 + 1;
                    o->h82 = n - 1;
                }
            }
            sub_0204bfa4(0);
        } else if (sub_02080aec() & 0x20) {
            if (o->h88 < 6) {
                if (o->h88 != 0) {
                    o->h88 = 0;
                    sub_0204bfa4(0);
                }
            } else {
                o->h88 = o->h88 - 6;
                sub_0204bfa4(0);
            }
        } else if (sub_02080aec() & 0x10) {
            if (o->h88 < m - 6) {
                o->h88 = o->h88 + 6;
                sub_0204bfa4(0);
            } else if (o->h88 != m) {
                o->h88 = m;
                sub_0204bfa4(0);
            }
        }
        if (sel != o->h82 + o->h88) {
            return 0xfd;
        }
    }
    return 0xff;
}

s32 func_ov09_02289EF8(u16 id, s32 amt)
{
    BagStack *t = g_021357C8.stacks;
    u16 i;
    BagStack *p;
    for (i = 0; i < 0x39; i++) {
        if (t[i].unk0 != 0) {
            p = &t[i];
            if (id == p->id) {
                if (p->count < amt) {
                    return -1;
                }
                t[i].count -= amt;
                goto found;
            }
        }
    }
    return -2;
found:
    if (p->count == 0) {
        for (; i < 0x38; i++) {
            __memcpy(&t[i], &t[i + 1], sizeof(BagStack));
        }
        __builtin__clear(&t[0x38].id, sizeof(t[0x38].id));
        __builtin__clear(&t[0x38].unk0, sizeof(t[0x38].unk0));
        __builtin__clear(&t[0x38].count, sizeof(t[0x38].count));
        t[0x38].id = 0xffff;
    }
    return 0;
}

u8 func_ov09_02289FFC(u16 id)
{
    u16 i;

    for (i = 0; i < 0x39; i++) {
        if (id == g_021357C8.stacks[i].id) {
            return g_021357C8.stacks[i].count;
        }
    }
    return 0;
}

void func_ov09_0228A050(Shop *o, s32 text)
{
    WindowParam param;
    u32 k = 0;
    s32 zero = 0;

    if ((o->opened & 1) == 0) {
        o->opened |= 1;
        o->font[k] = sub_0204e95c(0x97, -1, (s8)zero);
        param.kind = 1;
        param.x = 1;
        param.y = 2;
        param.font = o->font[k];
        param.w = 0x32;
        param.h = 0x30;
        param.unk18 = 0xa;
        param.unk1C = 8;
        param.unk22 = 0;
        param.unk20 = 0;
        param.unk24 = 0x30;
        param.tile = 0;
        param.unk28 = 0xffff;
        param.unk2C = 0;
        o->window[k] = sub_0204f510(&param);
    }
    sub_0204fe74(o->window[k], -1, -1, -1, -1, 0xffff);
    sub_02051724(o->window[k], 1, 1, 8, 6, sub_0203d714(&D_0228F9E0, text), 0, 2, 0x80);
}

void func_ov09_0228A178(Shop *o)
{
    if ((o->opened & 1) == 0) {
        return;
    }
    o->opened &= ~1;
    sub_0204fe74(o->window[0], -1, -1, -1, -1, 0xffff);
    sub_0204f384(o->font[0]);
    sub_0204f99c(o->window[0]);
}

void func_ov09_0228A1D4(Shop *p, s32 mode)
{
    WindowParam param;
    u32 k = 7;
    s32 zero = 0;

    if ((p->opened & 0x80) == 0) {
        p->opened |= 0x80;
        p->font[k] = sub_0204e8d4(0xb2, -1, (s8)zero);
        param.kind = 0;
        param.x = 0;
        param.y = 5;
        param.font = p->font[k];
        param.w = 0;
        param.h = 5;
        param.unk18 = 8;
        param.unk1C = 10;
        param.unk22 = 0;
        param.unk20 = 0;
        param.unk24 = 0xffff;
        param.tile = 0xa0;
        param.unk28 = 0xffff;
        param.unk2C = 0;
        p->window[k] = sub_0204f510(&param);
    }
    sub_0204fe74(p->window[k], -1, -1, -1, -1, 0xffff);

    if (mode == 0) {
        sub_02051a04(p->window[k], 2, 1, 5, 2, sub_0203d714(&D_0228F9E0, 0x17), 0xa, 2, 3, 2, 0);
        sub_02051a04(p->window[k], 2, 3, 5, 2, sub_0203d714(&D_0228F9E0, 0x18), 0x1a, 2, 3, 2, 0);
        sub_02051a04(p->window[k], 2, 5, 5, 2, sub_0203d714(&D_0228F9E0, 0x19), 0x2a, 2, 3, 2, 0);
    } else if (mode == 1) {
        sub_02051a04(p->window[k], 2, 1, 5, 2, sub_0203d714(&D_0228F9E0, 0x1a), 0xa, 2, 3, 2, 0);
        sub_02051a04(p->window[k], 2, 3, 5, 2, sub_0203d714(&D_0228F9E0, 0x1b), 0x1a, 2, 3, 2, 0);
        sub_02051a04(p->window[k], 2, 5, 5, 2, sub_0203d714(&D_0228F9E0, 0x19), 0x2a, 2, 3, 2, 0);
    }
}

void func_ov09_0228A490(Shop *o)
{
    if ((o->opened & 0x80) == 0) {
        return;
    }
    o->opened &= ~0x80;
    sub_0204fe74(o->window[7], -1, -1, -1, -1, 0xffff);
    sub_0204f384(o->font[7]);
    sub_0204f99c(o->window[7]);
}

void func_ov09_0228A4EC(Shop *p, s32 mode)
{
    WindowParam param;
    u16 str[10];
    u32 k = 8;
    s32 font = 0;

    if ((p->opened & 0x100) == 0) {
        p->opened |= 0x100;
        p->font[k] = sub_0204e8d4(0xb2, -1, (s8)font);
        param.kind = 0;
        param.x = 0;
        param.y = 0;
        param.font = p->font[k];
        param.w = 0;
        param.h = 0;
        param.unk18 = 0x20;
        param.unk1C = 5;
        param.unk22 = 0;
        param.unk20 = 0;
        param.unk24 = 0xffff;
        param.tile = 0x140;
        param.unk28 = 0xffff;
        param.unk2C = 0;
        p->window[k] = sub_0204f510(&param);
    }
    sub_0204fe74(p->window[k], -1, -1, -1, -1, 0xffff);

    if (mode == 0) {
        sub_020cc7e0(2, 1);
        sub_020cc7b4(2, 6);
    } else if (mode == 1) {
        sub_020cc7e0(2, 1);
        sub_020cc7b4(2, 7);
    } else if (mode == 2) {
        sub_020cc7e0(2, 1);
        sub_020cc7b4(2, 0);
    } else if (mode == 3) {
        sub_020cc7e0(2, 1);
        sub_020cc7b4(2, 1);
    }

    sub_02051a04(p->window[k], 0x12, 2, 6, 2, sub_0203d714(&D_0228F9E0, 0x2b), 0, font + 1, 12, 2, 0);
    sub_0203d86c(g_021357C8.money, 7, str, 0);
    str[7] = 0x5c;
    str[8] = 0xffff;
    sub_02051a04(p->window[k], 0x17, 2, 8, 2, str, 0x57, font + 1, 12, 2, 0);
}

void func_ov09_0228A714(Shop *o, s32 mode)
{
    if ((o->opened & 0x100) == 0) {
        return;
    }
    if (mode == 0) {
        sub_020cc7e0(2, 0);
    } else if (mode == 1) {
        sub_020cc7e0(2, 0);
    } else if (mode == 2) {
        sub_020cc7e0(2, 0);
    } else if (mode == 3) {
        sub_020cc7e0(2, 0);
    }
    o->opened &= ~0x100;
    sub_0204fe74(o->window[8], -1, -1, -1, -1, 0xffff);
    sub_0204f384(o->font[8]);
    sub_0204f99c(o->window[8]);
}

void func_ov09_0228A7D0(Shop *o)
{
    WindowParam param;
    u32 i;
    u32 y;

    if ((o->opened & 0x200) == 0) {
        o->opened |= 0x200;
        o->font[9] = sub_0204e8d4(0xb2, -1, 0);
        param.kind = 0;
        param.x = 5;
        param.y = 7;
        param.font = o->font[9];
        param.w = 5;
        param.h = 0x1d;
        param.unk18 = 0x16;
        param.unk1C = 10;
        param.unk22 = 0;
        param.unk20 = 0;
        param.unk24 = 0xffff;
        param.tile = 0x1b8;
        param.unk28 = 0xffff;
        param.unk2C = 0;
        o->window[9] = sub_0204f510(&param);
    }
    sub_0204fe74(o->window[9], -1, -1, -1, -1, 0xffff);
    for (i = 0; i < 4; i++) {
        if (g_021357C8.farms[i].id != 0) {
            y = i * 2 + 1;
            sub_02051a04(o->window[9], 6, y, 10, 2, sub_0203d67c(g_021357C8.farms[i].id), (u16)y * 0x16 + 6, 0, 3, 2, 0);
        }
    }
}
void func_ov09_0228A920(Shop *o)
{
    if ((o->opened & 0x200) == 0) {
        return;
    }
    o->opened &= ~0x200;
    sub_0204fe74(o->window[9], -1, -1, -1, -1, 0xffff);
    sub_0204f384(o->font[9]);
    sub_0204f99c(o->window[9]);
}

#define DRAW(a2, a3, a4, ptr, yy, a9) \
    sub_02051724(p->window[k], (a2), (a3), (a4), 2, (ptr), (yy), 2, (a9))

void func_ov09_0228A97C(Shop *p, u8 slot)
{
    WindowParam s70;
    u8 a48[0x28];
    Row0228A97C l3c = {{0, 0, 0xb, 0, 0, 0xffff}};
    Row0228A97C a30;
    Row0228A97C a24;
    u16 a14[8];
    SaveFarm *e;
    long k = 1;
    long z = 0;
    u16 y;
    u16 *ret;
    long v;
    long w;

    if (p->opened & 2) {
        sub_0207ad14(D_02291388);
    } else {
        p->opened |= 2;
        p->font[k] = sub_0204e95c(0x97, -1, (s8)z);
        s70.kind = 1;
        s70.x = 0;
        s70.y = 0;
        s70.font = p->font[k];
        s70.w = 0;
        s70.h = 0;
        s70.unk18 = 0x20;
        s70.unk1C = 0x18;
        s70.unk22 = 0;
        s70.unk20 = 0;
        s70.unk24 = 0x118;
        s70.tile = 0;
        s70.unk28 = 0xffff;
        s70.unk2C = 0;
        p->window[k] = sub_0204f510(&s70);
    }
    e = &g_021357C8.farms[p->h80];
    if (e->id != 0) {
        D_02291388 = sub_0207aaa8(sub_020cd588(e) + 0x1a7, 0xc, 0x1c, 4, 0);
        sub_0207d298(D_02291388, 0);
        sub_0207c2bc(D_02291388, 0x10);
    } else {
        D_02291388 = 0;
    }
    sub_0204fe74(p->window[k], -1, -1, -1, -1, 0xffff);

    __memcpy(&a30, &l3c, sizeof(a30));
    a30.v[3] = e->unk23 + 1;
    y = 0;
    a30.v[1] = sub_020cd5f4(e) + 1;
    DRAW(3, 0xd, 6, a30.v, y, 0x80);
    y += 0xc;

    __memcpy(&a24, &l3c, sizeof(a24));
    v = sub_020cda6c(e);
    if (v / 10 != 0) {
        a24.v[3] = v / 10 + 1;
    }
    a24.v[4] = v % 10 + 1;
    w = sub_020cda84(e, g_021357C8.items);
    if (w / 10 != 0) {
        a24.v[0] = w / 10 + 1;
    }
    a24.v[1] = w % 10 + 1;
    DRAW(3, 0x11, 6, a24.v, y, 0x80);
    y += 0xc;

    ret = sub_0203d714(&D_0228F9E0, 0x1c);
    DRAW(0xf, 5, 5, ret, y, 0x80);
    y += 0xa;

    ret = sub_0203d714(&D_0228F9E0, 0x1d);
    DRAW(0xf, 7, 4, ret, y, 0x80);
    y += 8;

    ret = sub_0203d714(&D_0228F9E0, 0x1e);
    DRAW(0xf, 9, 7, ret, y, 0x80);
    y += 0xe;

    ret = sub_0203d714(&D_0228F9E0, 0x1f);
    DRAW(0xf, 0xb, 7, ret, y, 0x80);
    y += 0xe;

    ret = sub_0203d714(&D_0228F9E0, 0x20);
    DRAW(0xf, 0xd, 5, ret, y, 0x80);
    y += 0xa;

    ret = sub_0203d714(&D_0228F9E0, 0x21);
    DRAW(0xf, 0xf, 8, ret, y, 0x80);
    y += 0x10;

    ret = sub_0203d714(&D_0228F9E0, 0x22);
    DRAW(0xf, 0x11, 8, ret, y, 0x80);
    y += 0x10;

    sub_0203dc1c(0, sub_020cd5f4(e), 2, 0);
    ret = sub_0203d714(&D_0228F9E0, 0x25);
    DRAW(0x1a, 5, 3, ret, y, 0x88);
    y += 6;

    sub_0203dc1c(0, sub_020cdad8(e), 2, 0);
    ret = sub_0203d714(&D_0228F9E0, 0x26);
    DRAW(0x1a, 7, 3, ret, y, 0x88);
    y += 6;

    if (sub_020cd5a0(e) == 0) {
        ret = sub_0203d714(&D_0228F9E0, 0x28);
    } else {
        ret = sub_0203d714(&D_0228F9E0, 0x27);
    }
    DRAW(0x1a, 9, 3, ret, y, 0x88);
    y += 6;

    if (sub_020cd468(e) == 0) {
        ret = sub_0203d714(&D_0228F9E0, 0x28);
    } else {
        ret = sub_0203d714(&D_0228F9E0, 0x27);
    }
    DRAW(0x1a, 0xb, 3, ret, y, 0x88);
    y += 6;

    sub_0203d86c(sub_020cdf4c(e, g_021357C8.items), 6, a14, 0);
    a14[6] = 0x5d;
    a14[7] = 0xffff;
    DRAW(0x14, 0xd, 9, a14, y, 0x88);
    y += 0x12;

    sub_0203dc1c(0, sub_020ce180(e, g_021357C8.digimon, g_021357C8.items, a48), 3, 0);
    ret = sub_0203d714(&D_0228F9E0, 0x29);
    DRAW(0x19, 0xf, 4, ret, y, 0x88);
    y += 8;

    sub_0203d86c(sub_020ce3c0(e, g_021357C8.items, a48), 7, a14, 0);
    DRAW(0x15, 0x11, 8, a14, y, 0x88);
    y += 0x10;

    ret = sub_020cd308(e);
    DRAW(1, 1, 9, ret, y, 0x80);
}

void func_ov09_0228B1D0(Shop *o)
{
    if ((o->opened & 2) == 0) {
        return;
    }
    o->opened &= ~2;
    if (g_021357C8.farms[o->h80].id != 0 && D_02291388 != 0) {
        sub_0207ad14(D_02291388);
    }
    sub_0204fe74(o->window[1], -1, -1, -1, -1, 0xffff);
    sub_0204f384(o->font[1]);
    sub_0204f99c(o->window[1]);
}
void func_ov09_0228B260(Shop *p)
{
    WindowParam param;
    u16 str[10];
    s32 ofs;
    u8 *mons;
    u32 k = 10;
    s32 zero = 0;
    s32 rank;

    if ((p->opened & 0x400) == 0) {
        p->opened |= 0x400;
        p->font[k] = sub_0204e8d4(0xb2, -1, (s8)zero);
        param.kind = 0;
        param.x = 5;
        param.y = 7;
        param.font = p->font[k];
        param.w = 5;
        param.h = 0x1d;
        param.unk18 = 0x16;
        param.unk1C = 10;
        param.unk22 = 0;
        param.unk20 = 0;
        param.unk24 = 0xffff;
        param.tile = 0x1b8;
        param.unk28 = 0xffff;
        param.unk2C = 0;
        p->window[k] = sub_0204f510(&param);
    }
    sub_0204fe74(p->window[k], -1, -1, -1, -1, 0xffff);

    sub_02051a04(p->window[k], 2, 1, 10, 2, sub_0203d714(&D_0228F9E0, 0x2c), 0x1a, 0, 3, 2, 0);
    sub_02051a04(p->window[k], 2, 3, 10, 2, sub_0203d714(&D_0228F9E0, 0x2d), 0x46, 0, 3, 2, 0);
    sub_02051a04(p->window[k], 2, 5, 8, 2, sub_0203d714(&D_0228F9E0, 0x2e), 0x72, 0, 3, 2, 0);
    sub_02051a04(p->window[k], 2, 7, 9, 2, sub_0203d714(&D_0228F9E0, 0x38), 0x9e, 0, 3, 2, 0);

    mons = (u8 *)g_021357C8.farms;
    ofs = p->h80 * 0x78;
    if (sub_020cd5dc((SaveFarm *)(mons + ofs)) < 8 && sub_020cd310((SaveFarm *)(mons + ofs), 0) != 0) {
        sub_0203d86c(D_0228F0B0[sub_020cd5dc((SaveFarm *)(mons + ofs)) - 4], 7, str, 0);
        str[7] = 0x5c;
        str[8] = 0xffff;
        sub_02051a04(p->window[k], 12, 5, 8, 2, str, 0x82, 0, 3, 2, 8);
    } else if (sub_020cd5dc((SaveFarm *)(mons + ofs)) == 8) {
        str[0] = 0;
        str[1] = 0;
        str[2] = 0;
        str[3] = 0;
        str[4] = 0;
        str[5] = 0x2c;
        str[6] = 0x20;
        str[7] = 0x37;
        str[8] = 0xffff;
        sub_02051a04(p->window[k], 12, 5, 8, 2, str, 0x82, 0, 3, 2, 8);
    } else {
        str[0] = 0;
        str[1] = 0;
        str[2] = 0;
        str[3] = 0;
        str[4] = 0x18;
        str[5] = 0x18;
        str[6] = 0x18;
        str[7] = 0x18;
        str[8] = 0xffff;
        sub_02051a04(p->window[k], 12, 5, 8, 2, str, 0x82, 0, 3, 2, 8);
    }

    rank = sub_020cda6c((SaveFarm *)(mons + ofs));
    if (rank == 0x20) {
        str[0] = 0;
        str[1] = 0;
        str[2] = 0;
        str[3] = 0;
        str[4] = 0;
        str[5] = 0x2c;
        str[6] = 0x20;
        str[7] = 0x37;
        str[8] = 0xffff;
    } else if (sub_020cd310((SaveFarm *)(mons + ofs), 1) == 0) {
        str[0] = 0;
        str[1] = 0;
        str[2] = 0;
        str[3] = 0;
        str[4] = 0x18;
        str[5] = 0x18;
        str[6] = 0x18;
        str[7] = 0x18;
        str[8] = 0xffff;
    } else if (rank == 8) {
        sub_0203d86c(s_price_3fd4[0], 7, str, 0);
        str[7] = 0x5c;
        str[8] = 0xffff;
    } else if (rank == 0x10) {
        sub_0203d86c(s_price_3fd4[1], 7, str, 0);
        str[7] = 0x5c;
        str[8] = 0xffff;
    } else if (rank == 0x18) {
        sub_0203d86c(s_price_3fd4[2], 7, str, 0);
        str[7] = 0x5c;
        str[8] = 0xffff;
    } else {
        str[0] = 0;
        str[1] = 0;
        str[2] = 0;
        str[3] = 0;
        str[4] = 0x18;
        str[5] = 0x18;
        str[6] = 0x18;
        str[7] = 0x18;
        str[8] = 0xffff;
    }
    sub_02051a04(p->window[k], 12, 7, 8, 2, str, 0xb2, 0, 3, 2, 8);
}

void func_ov09_0228B7DC(Shop *o)
{
    if ((o->opened & 0x400) == 0) {
        return;
    }
    o->opened &= ~0x400;
    sub_0204fe74(o->window[10], -1, -1, -1, -1, 0xffff);
    sub_0204f384(o->font[10]);
    sub_0204f99c(o->window[10]);
}
void func_ov09_0228B838(Shop *p, u8 slot, u8 id)
{
    WindowParam param;
    u16 signs[3][2] = {{0x17, 0xffff}, {0x18, 0xffff}, {0x1f, 0xffff}}; /* plus, minus, plus-minus */
    u32 k = 2;
    u32 i;
    u16 tile;
    s16 value;
    s8 *table;
    s32 zero = 0;

    if ((p->opened & 4) == 0) {
        p->opened |= 4;
        p->font[k] = sub_0204e95c(0x97, -1, (s8)zero);
        param.kind = 1;
        param.x = 0;
        param.y = 0;
        param.font = p->font[k];
        param.w = 0;
        param.h = 0x18;
        param.unk18 = 0x20;
        param.unk1C = 0x15;
        param.unk22 = 0;
        param.unk20 = 0;
        param.unk24 = 0x118;
        param.tile = 0;
        param.unk28 = 0xffff;
        param.unk2C = 0;
        p->window[k] = sub_0204f510(&param);
    }
    sub_0204fe74(p->window[k], -1, -1, -1, -1, 0xffff);

    tile = 0;
    sub_0203db84(0, sub_0203decc(p->h88 + 0x12 + p->h82));
    sub_02051724(p->window[k], 2, 3, 11, 6, sub_0203d714(&D_0228F9E0, 0x4a), tile, 2, 0x80);
    tile += 0x84;
    table = sub_020cd0e8(id);
    for (i = 0; i < 8; i++) {
        sub_020cc7e0(i + 7, 1);
        sub_020cc7b4(i + 7, i);
        sub_02051724(p->window[k], 0x12, i * 2 + 3, 6, 2, sub_0203d714(&D_0228F9E0, i + 0x41), tile, 2, 0x80);
        tile += 12;
        value = table[i];
        if (value > 0) {
            sub_02051724(p->window[k], 0x19, i * 2 + 3, 1, 2, signs[0], tile, 2, 0x80);
        } else if (value == 0) {
            sub_02051724(p->window[k], 0x19, i * 2 + 3, 1, 2, signs[2], tile, 2, 0x80);
        } else {
            sub_02051724(p->window[k], 0x19, i * 2 + 3, 1, 2, signs[1], tile, 2, 0x80);
        }
        tile += 2;
        if (value < 0) {
            value *= -1;
        }
        sub_0203dc1c(0, value, 3, 0);
        sub_02051724(p->window[k], 0x1a, i * 2 + 3, 4, 2, sub_0203d714(&D_0228F9E0, 0x29), tile, 2, 0x88);
        tile += 8;
    }
}

void func_ov09_0228BB80(Shop *o)
{
    u32 i;

    if ((o->opened & 4) == 0) {
        return;
    }
    o->opened &= ~4;
    for (i = 0; i < 8; i++) {
        sub_020cc7e0(i + 7, 0);
    }
    sub_0204fe74(o->window[2], -1, -1, -1, -1, 0xffff);
    sub_0204f384(o->font[2]);
    sub_0204f99c(o->window[2]);
}
void func_ov09_0228BC04(Shop *o, u8 slot)
{
    SaveFarm *mon;
    u32 i;
    u32 price;
    WindowParam param;
    s32 idx;
    u16 tile;
    u32 cnt;
    s32 y;
    u16 *name;
    u16 str[10];

    if (!(o->opened & 0x800)) {
        sub_020cc7e0(0x15, 1);
        sub_020cc7b4(0x15, 3);
        o->opened |= 0x800;
        o->font[11] = sub_0204e8d4(0xb2, -1, 0);
        param.kind = 0;
        param.x = 7;
        param.y = 5;
        param.font = o->font[11];
        param.w = 7;
        param.h = 0xf;
        param.unk18 = 0x18;
        param.unk1C = 0xe;
        param.unk20 = param.unk22 = 0;
        param.unk24 = 0xffff;
        param.tile = 0x150;
        param.unk28 = 0xffff;
        param.unk2C = 0;
        o->window[11] = sub_0204f510(&param);
    }
    sub_0204fe74(o->window[11], -1, -1, -1, -1, 0xffff);
    mon = &g_021357C8.farms[slot];
    tile = 0;
    y = 1;
    for (i = 0; i < 6; y += 2, i++) {
        idx = D_0228F0D4[i + o->h88];
        if (idx != 0) {
            price = D_0228F0F4[idx];
            sub_020cc7e0(i + 0xf, 1);
            if (mon->unk2C & (1 << D_0228F0D4[i + o->h88])) {
                sub_020cc7b4(i + 0xf, 1);
            } else {
                sub_020cc7b4(i + 0xf, 0);
            }
            name = sub_0203decc(D_0228F0D4[i + o->h88] + 0x11);
            if ((mon->unk2C & (1 << D_0228F0D4[i + o->h88])) || price > g_021357C8.money) {
                sub_02051a04(o->window[11], 4, y, 8, 2, name, tile, 0, 3, 2, 0x40);
            } else {
                sub_02051a04(o->window[11], 4, y, 8, 2, name, tile, 0, 3, 2, 0);
            }
            tile += 0x10;
            sub_0203d86c(price, 7, str, 0);
            str[7] = 0x5c;
            str[8] = 0xffff;
            if ((mon->unk2C & (1 << D_0228F0D4[i + o->h88])) || price > g_021357C8.money) {
                sub_02051a04(o->window[11], 0xc, y, 8, 2, str, tile, 0, 3, 2, 0x48);
            } else {
                sub_02051a04(o->window[11], 0xc, y, 8, 2, str, tile, 0, 3, 2, 8);
            }
            tile += 0x10;
        }
    }
    cnt = 0;
    for (i = 0; i < 8; i++) {
        if (D_0228F0D4[i] != 0) {
            cnt++;
        }
    }
    if (cnt > 6) {
        sub_020cc7e0(0x16, 1);
        sub_020cc81c(0x16, 0xe8, (s16)(o->h88 * (0x60 / (cnt - 6)) + 0x28));
    }
}
void func_ov09_0228BFC0(Shop *o)
{
    u32 i;

    if ((o->opened & 0x800) == 0) {
        return;
    }
    sub_020cc7e0(0x16, 0);
    sub_020cc7e0(0x15, 0);
    for (i = 0; i < 6; i++) {
        sub_020cc7e0(i + 0xf, 0);
    }
    o->opened &= ~0x800;
    sub_0204fe74(o->window[11], -1, -1, -1, -1, 0xffff);
    sub_0204f384(o->font[11]);
    sub_0204f99c(o->window[11]);
}
void func_ov09_0228C060(Shop *p, u8 slot, s32 mon)
{
    WindowParam param;
    u16 sign[3][2] = {{0x17, 0xffff}, {0x18, 0xffff}, {0x1f, 0xffff}}; /* plus, minus, plus-minus */
    u32 i;
    u16 tile;
    s32 value;
    s32 total;
    u32 k = 3;
    s32 zero = 0;

    if ((p->opened & 8) == 0) {
        p->opened |= 8;
        p->font[k] = sub_0204e95c(0x97, -1, (s8)zero);
        param.kind = 1;
        param.x = 0;
        param.y = 0;
        param.font = p->font[k];
        param.w = 0;
        param.h = 0x18;
        param.unk18 = 0x20;
        param.unk1C = 0x18;
        param.unk22 = 0;
        param.unk20 = 0;
        param.unk24 = 0x118;
        param.tile = 0;
        param.unk28 = 0xffff;
        param.unk2C = 0;
        p->window[k] = sub_0204f510(&param);
    }
    sub_0204fe74(p->window[k], -1, -1, -1, -1, 0xffff);

    tile = 0;
    sub_0203db84(0, sub_0203decc(mon));
    sub_02051724(p->window[k], 2, 3, 11, 6, sub_0203d714(&D_0228F9E0, 0x4b), tile, 2, 0x80);
    tile += 0x84;
    total = 0;
    for (i = 0; i < 8; i++) {
        sub_020cc7e0(i + 7, 1);
        sub_020cc7b4(i + 7, i);
        sub_02051724(p->window[k], 0x12, i * 2 + 3, 6, 2, sub_0203d714(&D_0228F9E0, i + 0x41), tile, 2, 0x80);
        tile += 12;
        value = sub_020cd0cc(mon, i);
        total += value;
        if (value > 0) {
            sub_02051724(p->window[k], 0x18, i * 2 + 3, 1, 2, sign[0], tile, 2, 0x80);
        } else if (value == 0) {
            sub_02051724(p->window[k], 0x18, i * 2 + 3, 1, 2, sign[2], tile, 2, 0x80);
        } else {
            sub_02051724(p->window[k], 0x18, i * 2 + 3, 1, 2, sign[1], tile, 2, 0x80);
        }
        tile += 2;
        if (value < 0) {
            value *= -1;
        }
        sub_0203dc1c(0, value, 3, 0);
        sub_02051724(p->window[k], 0x19, i * 2 + 3, 6, 2, sub_0203d714(&D_0228F9E0, 0x2a), tile, 2, 0x88);
        tile += 12;
    }

    if (total > 0) {
        sub_02051724(p->window[k], 0x18, 0x15, 1, 2, sign[0], tile, 2, 0x80);
    } else if (total == 0) {
        sub_02051724(p->window[k], 0x18, 0x15, 1, 2, sign[2], tile, 2, 0x80);
    } else {
        sub_02051724(p->window[k], 0x18, 0x15, 1, 2, sign[1], tile, 2, 0x80);
    }
    tile += 2;
    if (total < 0) {
        total *= -1;
    }
    sub_0203dc1c(0, total, 3, 0);
    sub_02051724(p->window[k], 0x19, 0x15, 6, 2, sub_0203d714(&D_0228F9E0, 0x2a), tile, 2, 0x88);
}

void func_ov09_0228C4C8(Shop *o)
{
    u32 i;

    if ((o->opened & 8) == 0) {
        return;
    }
    o->opened &= ~8;
    for (i = 0; i < 8; i++) {
        sub_020cc7e0(i + 7, 0);
    }
    sub_0204fe74(o->window[3], -1, -1, -1, -1, 0xffff);
    sub_0204f384(o->font[3]);
    sub_0204f99c(o->window[3]);
}
void func_ov09_0228C54C(Shop *o, u8 slot)
{
    SaveFarm *mon;
    WindowParam param;
    u16 *name;
    u16 str[10];
    u32 i;
    u32 price;
    u16 tile;
    u32 cnt;
    s32 y;

    if (!(o->opened & 0x1000)) {
        sub_020cc7e0(0x15, 1);
        sub_020cc7b4(0x15, 2);
        o->opened |= 0x1000;
        o->font[12] = sub_0204e8d4(0xb2, -1, 0);
        param.kind = 0;
        param.x = 7;
        param.y = 5;
        param.font = o->font[12];
        param.w = 7;
        param.h = 0xf;
        param.unk18 = 0x18;
        param.unk1C = 0xe;
        param.unk20 = param.unk22 = 0;
        param.unk24 = 0xffff;
        param.tile = 0x150;
        param.unk28 = 0xffff;
        param.unk2C = 0;
        o->window[12] = sub_0204f510(&param);
    }
    sub_0204fe74(o->window[12], -1, -1, -1, -1, 0xffff);
    mon = &g_021357C8.farms[slot];
    tile = 0;
    y = 1;
    for (i = 0; i < 6; y += 2, i++) {
        if (D_0228F118[i + o->h88] != 0) {
            sub_020cc7e0(i + 0x17, 1);
            if (mon->unk28 & (1 << D_0228F118[i + o->h88])) {
                sub_020cc7b4(i + 0x17, 1);
            } else {
                sub_020cc7b4(i + 0x17, 0);
            }
            price = D_0228F158[D_0228F118[i + o->h88]];
            name = sub_0203decc(D_0228F118[i + o->h88]);
            if ((mon->unk28 & (1 << D_0228F118[i + o->h88])) || price > g_021357C8.money) {
                sub_02051a04(o->window[12], 4, y, 8, 2, name, tile, 0, 3, 2, 0x40);
            } else {
                sub_02051a04(o->window[12], 4, y, 8, 2, name, tile, 0, 3, 2, 0);
            }
            tile += 0x10;
            sub_0203d86c(price, 7, str, 0);
            str[7] = 0x5c;
            str[8] = 0xffff;
            if ((mon->unk28 & (1 << D_0228F118[i + o->h88])) || price > g_021357C8.money) {
                sub_02051a04(o->window[12], 0xc, y, 8, 2, str, tile, 0, 3, 2, 0x48);
            } else {
                sub_02051a04(o->window[12], 0xc, y, 8, 2, str, tile, 0, 3, 2, 8);
            }
            tile += 0x10;
        }
    }
    cnt = 0;
    for (i = 0; i < 0x10; i++) {
        if (D_0228F118[i] != 0) {
            cnt++;
        }
    }
    if (cnt > 6) {
        sub_020cc7e0(0x16, 1);
        sub_020cc81c(0x16, 0xe8, (s16)(o->h88 * 0x60 / (cnt - 6) + 0x28));
    }
}
void func_ov09_0228C900(Shop *o)
{
    u32 i;

    if ((o->opened & 0x1000) == 0) {
        return;
    }
    sub_020cc7e0(0x16, 0);
    sub_020cc7e0(0x15, 0);
    for (i = 0; i < 6; i++) {
        sub_020cc7e0(i + 0x17, 0);
    }
    o->opened &= ~0x1000;
    sub_0204fe74(o->window[12], -1, -1, -1, -1, 0xffff);
    sub_0204f384(o->font[12]);
    sub_0204f99c(o->window[12]);
}
void func_ov09_0228C9A0(Shop *o, u8 id)
{
    WindowParam param;
    GoodsInfo info;
    Tbl10 tbl = {{0x32, 0xffff, 0x20, 0xffff, 0x21, 0xffff, 0x22, 0xffff, 0x23, 0xffff}};
    u16 str[10];
    Pos8 pos;
    u32 k = 4;
    s32 zero = 0;
    u16 tile;
    u16 *t;

    __memcpy(&pos.ids, sub_020cea84(id), sizeof(Bytes4));
    if (o->opened & 0x10) {
        sub_02061c88();
        sub_0207ad14(D_022913B8[0]);
        sub_0207ad14(D_022913B8[3]);
    } else {
        o->opened |= 0x10;
        o->font[k] = sub_0204e95c(0x97, -1, (s8)zero);
        param.kind = 1;
        param.x = 0xb;
        param.y = 0;
        param.font = o->font[k];
        param.w = 0x2b;
        param.h = 0;
        param.unk18 = 0x15;
        param.unk1C = 0x13;
        param.unk22 = 0;
        param.unk20 = 0;
        param.unk24 = 0x12c;
        param.tile = 0;
        param.unk28 = 0xffff;
        param.unk2C = 0;
        o->window[k] = sub_0204f510(&param);
        sub_020603f0();
    }
    if (sub_020ceb60(sub_020ce9c4(id)) != -1) {
        D_022913B8[3] = sub_0207aaa8((u16)sub_020ceb60(sub_020ce9c4(id)), 0xe0, 0x9a, 6, 0);
        sub_0207d298(D_022913B8[3], 1);
        sub_0207c2bc(D_022913B8[3], 0x10);
    }
    D_022913B8[0] = sub_0207aaa8(0x25b, 0x80, 0x68, 4, 0);
    sub_0207d298(D_022913B8[0], 1);
    sub_0207c2bc(D_022913B8[0], 0x10);

    sub_020ceab4(id, &pos.x);
    D_02291384 = sub_02060a74(*(u16 *)&pos.ids.b[0], pos.x + 0x78, pos.y + 0x8c, 0);
    ((Actor *)sub_02062370(D_02291384))->h84 = 0;
    if (*(s16 *)&pos.ids.b[2] != -1) {
        sub_020ceab4(id, &pos.x);
        D_02291386 = sub_02060a74(*(u16 *)&pos.ids.b[2], pos.x + 0x78, pos.y + 0x8c, 0);
        ((Actor *)sub_02062370(D_02291386))->h84 = 0;
    }
    sub_0204fe74(o->window[k], -1, -1, -1, -1, 0xffff);

    tile = 0;
    info = *(GoodsInfo *)sub_020ce9f4(id);
    t = sub_0203d714(&D_0228F19C, sub_020ce934(id));
    sub_02051724(o->window[k], 7, 2, 0xa, 2, t, tile, 2, 0x80);
    tile += 0x14;
    t = sub_0203d714(&D_0228F9E0, 0x4c);
    sub_02051724(o->window[k], 8, 6, 6, 2, t, tile, 2, 0x80);
    tile += 0xc;
    t = sub_0203d714(&D_0228F9E0, 0x4d);
    sub_02051724(o->window[k], 8, 8, 6, 2, t, tile, 2, 0x80);
    tile += 0xc;
    t = sub_0203d714(&D_0228F9E0, 0x4e);
    sub_02051724(o->window[k], 8, 0xa, 4, 2, t, tile, 2, 0x80);
    tile += 8;
    t = sub_0203d714(&D_0228F9E0, 0x4f);
    sub_02051724(o->window[k], 8, 0xc, 7, 2, t, tile, 2, 0x80);
    tile += 0xe;
    sub_02051724(o->window[k], 0x11, 6, 2, 2, &tbl.v[sub_020ce994(id) * 2], tile, 2, 0x80);
    tile += 4;
    sub_0203d86c(sub_020ce964(id), 3, str, 0);
    sub_02051724(o->window[k], 0x10, 8, 3, 2, str, tile, 2, 0x80);
    tile += 6;
    t = sub_0203d714(&D_0228F9E0, (*(u16 *)&info.b[0] & 0xff) + 0x53);
    sub_02051724(o->window[k], 0xd, 0xa, 6, 2, t, tile, 2, 0x88);
    tile += 0xc;
    if (*(s16 *)&info.b[10] == -1) {
        switch (sub_020cec20(*(u16 *)&info.b[0])) {
        case 1:
            sub_0203d86c(0x3e7, 4, str, 0);
            sub_02051724(o->window[k], 0xf, 0xc, 4, 2, str, tile, 2, 0x80);
            break;
        case 2:
            sub_0203d86c(0x578, 4, str, 0);
            sub_02051724(o->window[k], 0xf, 0xc, 4, 2, str, tile, 2, 0x80);
            break;
        case 0:
        case 3:
        case 4:
        default:
            str[0] = str[1] = str[2] = str[3] = 0x18;
            str[4] = 0xffff;
            sub_02051724(o->window[k], 0xf, 0xc, 4, 2, str, tile, 2, 0x80);
            break;
        }
    } else {
        sub_0203d86c(*(s16 *)&info.b[10], 4, str, 0);
        sub_02051724(o->window[k], 0xf, 0xc, 4, 2, str, tile, 2, 0x80);
    }
}
void func_ov09_0228D070(Shop *o)
{
    u32 i;

    if ((o->opened & 0x10) == 0) {
        return;
    }
    sub_02061d5c(D_02291386);
    sub_02061d5c(D_02291384);
    sub_0207ad14(D_022913B8[0]);
    sub_0207ad14(D_022913B8[3]);
    sub_02060524();
    o->opened &= ~0x10;
    for (i = 0; i < 8; i++) {
        sub_020cc7e0(i + 7, 0);
    }
    sub_0204fe74(o->window[4], -1, -1, -1, -1, 0xffff);
    sub_0204f384(o->font[4]);
    sub_0204f99c(o->window[4]);
}
void func_ov09_0228D130(Shop *p)
{
    WindowParam param;
    GoodsPrice price;
    u16 str[10];
    u32 k = 13;
    s32 zero = 0;
    u32 i;
    u32 cost;
    u16 tile;
    u16 *name;
    s32 count;

    if ((p->opened & 0x2000) == 0) {
        p->opened |= 0x2000;
        p->font[k] = sub_0204e8d4(0xb2, -1, (s8)zero);
        param.kind = 0;
        param.x = 7;
        param.y = 5;
        param.font = p->font[k];
        param.w = 7;
        param.h = 0xf;
        param.unk18 = 0x18;
        param.unk1C = 0xe;
        param.unk22 = 0;
        param.unk20 = 0;
        param.unk24 = 0xffff;
        param.tile = 0x150;
        param.unk28 = 0xffff;
        param.unk2C = 0;
        p->window[k] = sub_0204f510(&param);
    }
    sub_0204fe74(p->window[k], -1, -1, -1, -1, 0xffff);

    tile = 0;
    for (i = 0; i < 6; i++) {
        if (D_022914A8[i + p->h88] <= 0x56) {
            price = *(GoodsPrice *)sub_020cea54(D_022914A8[i + p->h88]);
            cost = *(u32 *)price.b;
            name = sub_0203d714(&D_0228F19C, sub_020ce934(D_022914A8[i + p->h88]));
            if (cost > g_021357C8.money) {
                sub_02051a04(p->window[k], 4, i * 2 + 1, 9, 2, name, tile, 0, 3, 2, 0x40);
            } else {
                sub_02051a04(p->window[k], 4, i * 2 + 1, 9, 2, name, tile, 0, 3, 2, 0);
            }
            tile += 0x12;
            sub_0203d86c(cost, 7, str, 0);
            str[7] = 0x5c;
            str[8] = 0xffff;
            if (cost > g_021357C8.money) {
                sub_02051a04(p->window[k], 12, i * 2 + 1, 8, 2, str, tile, 0, 3, 2, 0x48);
            } else {
                sub_02051a04(p->window[k], 12, i * 2 + 1, 8, 2, str, tile, 0, 3, 2, 8);
            }
            tile += 0x10;
        }
        sub_020cc7e0(i + 9, 1);
        sub_020cc7b4(i + 9, 0);
    }

    count = 0;
    for (i = 0; i < 0x30; i++) {
        if (D_022914A8[i] != 0xffff) {
            count++;
        }
    }
    if ((u32)count > 6) {
        sub_020cc7e0(8, 1);
        sub_020cc81c(8, 0xe8, p->h88 * 0x60 / (u32)(count - 6) + 0x28);
    }
}

void func_ov09_0228D498(Shop *o)
{
    u32 i;

    if ((o->opened & 0x2000) == 0) {
        return;
    }
    sub_020cc7e0(8, 0);
    sub_020cc7e0(7, 0);
    for (i = 0; i < 6; i++) {
        sub_020cc7e0(i + 9, 0);
    }
    o->opened &= ~0x2000;
    sub_0204fe74(o->window[13], -1, -1, -1, -1, 0xffff);
    sub_0204f384(o->font[13]);
    sub_0204f99c(o->window[13]);
}
void func_ov09_0228D538(Shop *p)
{
    WindowParam param;
    GoodsPrice price;
    u16 str[10];
    u32 k = 13;
    s32 zero = 0;
    u32 i;
    u32 count;
    u16 tile;
    u16 id;

    if ((p->opened & 0x2000) == 0) {
        p->opened |= 0x2000;
        p->font[k] = sub_0204e8d4(0xb2, -1, (s8)zero);
        param.kind = 0;
        param.x = 7;
        param.y = 5;
        param.font = p->font[k];
        param.w = 7;
        param.h = 0xf;
        param.unk18 = 0x18;
        param.unk1C = 0xe;
        param.unk22 = 0;
        param.unk20 = 0;
        param.unk24 = 0xffff;
        param.tile = 0x150;
        param.unk28 = 0xffff;
        param.unk2C = 0;
        p->window[k] = sub_0204f510(&param);
    }
    sub_0204fe74(p->window[k], -1, -1, -1, -1, 0xffff);

    tile = 0;
    count = 0;
    for (i = 0; i < 0x31; i++) {
        if (g_021357C8.items[i].id != 0) {
            count++;
        }
    }
    if (count > 6) {
        count = 6;
    }
    for (i = 0; i < count; i++) {
        id = g_021357C8.items[i + p->h88].kind;
        if (g_021357C8.items[i + p->h88].id != 0) {
            sub_02051a04(p->window[k], 4, i * 2 + 1, 9, 2, sub_0203d714(&D_0228F19C, sub_020ce934(id)), tile, 0, 3, 2, 0);
            tile += 0x12;
            price = *(GoodsPrice *)sub_020cea54(id);
            sub_0203d86c(*(u32 *)&price.b[4], 7, str, 0);
            str[7] = 0x5c;
            str[8] = 0xffff;
            sub_02051a04(p->window[k], 12, i * 2 + 1, 8, 2, str, tile, 0, 3, 2, 8);
            tile += 0x10;
        }
        sub_020cc7e0(i + 9, 1);
        if (sub_020cda0c(g_021357C8.items[i + p->h88].id) == 0) {
            sub_020cc7b4(i + 9, 0);
        } else {
            sub_020cc7b4(i + 9, 1);
        }
    }

    count = 0;
    for (i = 0; i < 0x31; i++) {
        if (g_021357C8.items[i].id != 0) {
            count++;
        }
    }
    if (count > 6) {
        sub_020cc7e0(8, 1);
        sub_020cc81c(8, 0xe8, p->h88 * 0x60 / (count - 6) + 0x28);
    }
}

void func_ov09_0228D870(Shop *o)
{
    u32 i;

    if ((o->opened & 0x2000) == 0) {
        return;
    }
    sub_020cc7e0(8, 0);
    sub_020cc7e0(7, 0);
    for (i = 0; i < 6; i++) {
        sub_020cc7e0(i + 9, 0);
    }
    o->opened &= ~0x2000;
    sub_0204fe74(o->window[13], -1, -1, -1, -1, 0xffff);
    sub_0204f384(o->font[13]);
    sub_0204f99c(o->window[13]);
}
void func_ov09_0228D910(Shop *o, s32 mode)
{
    WindowParam cfg;
    u16 num[10];
    unsigned long i;
    unsigned long val;
    u16 acc;
    u16 *t;
    unsigned long cnt;
    long w;
    unsigned long q;
    u16 v;

    if (!(o->opened & 0x2000)) {
        o->opened |= 0x2000;
        o->font[13] = sub_0204e8d4(0xb2, -1, 0);
        cfg.kind = 0;
        cfg.x = 7;
        cfg.y = 5;
        cfg.font = o->font[13];
        cfg.w = 7;
        cfg.h = 0xf;
        cfg.unk18 = 0x18;
        cfg.unk1C = 0xe;
        cfg.unk22 = 0;
        cfg.unk20 = 0;
        cfg.unk24 = 0xffff;
        cfg.tile = 0x150;
        cfg.unk28 = 0xffff;
        cfg.unk2C = 0;
        o->window[13] = sub_0204f510(&cfg);
    }
    sub_0204fe74(o->window[13], -1, -1, -1, -1, 0xffff);
    acc = 0;

    if (mode == 0) {
        for (i = 0; i < 6; i++) {
            if (D_02291448[i + o->h88] >= 0x8f) {
                continue;
            }
            val = ((ItemRec *)sub_02032d88(D_02291448[i + o->h88]))->h4;
            t = sub_0203d528((s16)D_02291448[i + o->h88]);
            if (val > g_021357C8.money) {
                sub_02051a04(o->window[13], 4, i * 2 + 1, 9, 2, t, acc, 0, 3, 2, 0x40);
            } else {
                sub_02051a04(o->window[13], 4, i * 2 + 1, 9, 2, t, acc, 0, 3, 2, 0);
            }
            acc += 0x12;
            sub_0203d86c(val, 6, num, 0);
            num[6] = 0x5c;
            num[7] = 0xffff;
            if (val > g_021357C8.money) {
                sub_02051a04(o->window[13], 0xc, i * 2 + 1, 7, 2, num, acc, 0, 3, 2, 0x48);
            } else {
                sub_02051a04(o->window[13], 0xc, i * 2 + 1, 7, 2, num, acc, 0, 3, 2, 8);
            }
            acc += 0x10;
            sub_020cc7e0((u16)(i + 9), 1);
        }
        for (cnt = 0, i = 0; i < 0x2f; i++) {
            if (D_02291448[i] != 0xffff) {
                cnt++;
            }
        }
        if (cnt <= 6) {
            return;
        }
        sub_020cc7e0(8, 1);
        q = ((unsigned long)o->h88 * 0x60) / (unsigned long)(cnt - 6);
        sub_020cc81c(8, 0xe8, (s16)(q + 0x28));
        return;
    }

    if (mode == 1) {
        for (i = 0; i < 6; i++) {
            v = g_021357C8.stacks[i + o->h88].id;
            if (v >= 0x8f) {
                continue;
            }
            t = sub_0203d528((s16)v);
            sub_02051a04(o->window[13], 4, i * 2 + 1, 9, 2, t, acc, 0, 3, 2, 0);
            acc += 0x12;
            v = g_021357C8.stacks[i + o->h88].id;
            sub_0203d86c(((ItemRec *)sub_02032d88(v))->h4 / 2, 6, num, 0);
            num[6] = 0x5c;
            num[7] = 0xffff;
            sub_02051a04(o->window[13], 0xc, i * 2 + 1, 7, 2, num, acc, 0, 3, 2, 8);
            acc += 0x10;
            sub_020cc7e0((u16)(i + 9), 1);
        }
        for (cnt = 0, i = 0; i < 0x39; i++) {
            if (g_021357C8.stacks[i].count != 0) {
                cnt++;
            }
        }
        if (cnt <= 6) {
            return;
        }
        q = ((unsigned long)o->h88 * 0x3c0) / ((cnt - 6) * 0xa);
        sub_020cc7e0(8, 1);
        sub_020cc81c(8, 0xe8, (s16)q + 0x28);
        return;
    }

    if (mode == 2) {
        for (i = 0; i < 6; i++) {
            v = D_022913E8[i + o->h88];
            if (v >= 0x320) {
                continue;
            }
            val = ((EquipRec *)sub_02032ccc(v))->w4;
            t = sub_0203d528((s16)D_022913E8[i + o->h88]);
            if (val > g_021357C8.money) {
                sub_02051a04(o->window[13], 4, i * 2 + 1, 9, 2, t, acc, 0, 3, 2, 0x40);
            } else {
                sub_02051a04(o->window[13], 4, i * 2 + 1, 9, 2, t, acc, 0, 3, 2, 0);
            }
            acc += 0x12;
            sub_0203d86c(val, 6, num, 0);
            num[6] = 0x5c;
            num[7] = 0xffff;
            if (val > g_021357C8.money) {
                sub_02051a04(o->window[13], 0xc, i * 2 + 1, 7, 2, num, acc, 0, 3, 2, 0x48);
            } else {
                sub_02051a04(o->window[13], 0xc, i * 2 + 1, 7, 2, num, acc, 0, 3, 2, 8);
            }
            acc += 0x12;
            sub_020cc7e0((u16)(i + 9), 1);
            v = D_022913E8[i + o->h88];
            if (v < 0xb1) {
                sub_020cc7b4((u16)(i + 9), 0);
            } else if (v < 0xeb) {
                sub_020cc7b4((u16)(i + 9), 1);
            } else if (v < 0x121) {
                sub_020cc7b4((u16)(i + 9), 2);
            }
        }
        for (cnt = 0, i = 0; i < 0x30; i++) {
            if (D_022913E8[i] != 0xffff) {
                cnt++;
            }
        }
        if (cnt <= 6) {
            return;
        }
        sub_020cc7e0(8, 1);
        q = ((unsigned long)o->h88 * 0x60) / (unsigned long)(cnt - 6);
        sub_020cc81c(8, 0xe8, (s16)(q + 0x28));
        return;
    }

    if (mode == 3) {
        for (i = 0; i < 6; i++) {
            v = g_021357C8.bag[i + o->h88].kind;
            if (v >= 0x320) {
                continue;
            }
            t = sub_0203d528((s16)v);
            sub_02051a04(o->window[13], 4, i * 2 + 1, 9, 2, t, acc, 0, 3, 2, 0);
            acc += 0x12;
            v = g_021357C8.bag[i + o->h88].kind;
            sub_0203d86c(((EquipRec *)sub_02032ccc(v))->w4 >> 1, 6, num, 0);
            num[6] = 0x5c;
            num[7] = 0xffff;
            sub_02051a04(o->window[13], 0xc, i * 2 + 1, 7, 2, num, acc, 0, 3, 2, 8);
            acc += 0x12;
            sub_020cc7e0((u16)(i + 9), 1);
            w = g_021357C8.bag[i + o->h88].owner;
            if (w != -1 && w != 0) {
                sub_020cc7b4((u16)(i + 9), 3);
                continue;
            }
            v = g_021357C8.bag[i + o->h88].kind;
            if (v < 0xb1) {
                sub_020cc7b4((u16)(i + 9), 0);
            } else if (v < 0xeb) {
                sub_020cc7b4((u16)(i + 9), 1);
            } else {
                sub_020cc7b4((u16)(i + 9), 2);
            }
        }
        for (cnt = 0, i = 0; i < 0x63; i++) {
            if (g_021357C8.bag[i].id != 0) {
                cnt++;
            }
        }
        if (cnt <= 6) {
            return;
        }
        sub_020cc7e0(8, 1);
        q = ((unsigned long)o->h88 * 0x60) / (unsigned long)(cnt - 6);
        sub_020cc81c(8, 0xe8, (s16)(q + 0x28));
        return;
    }
}

void func_ov09_0228E2C8(Shop *o)
{
    u32 i;

    if ((o->opened & 0x2000) == 0) {
        return;
    }
    sub_020cc7e0(8, 0);
    for (i = 0; i < 6; i++) {
        sub_020cc7e0(i + 9, 0);
    }
    o->opened &= ~0x2000;
    sub_0204fe74(o->window[13], -1, -1, -1, -1, 0xffff);
    sub_0204f384(o->font[13]);
    sub_0204f99c(o->window[13]);
}

void func_ov09_0228E35C(Shop *o, u16 id)
{
    WindowParam param;
    u8 bits[5];
    ItemRec *rec = sub_02032d88(id);

    if ((o->opened & 0x20) == 0) {
        o->opened |= 0x20;
        o->font[5] = sub_0204e95c(0x66, -1, 3);
        param.kind = 1;
        param.x = 0x10;
        param.y = 4;
        param.font = o->font[5];
        param.w = 0;
        param.h = 0;
        param.unk18 = 0xf;
        param.unk1C = 0x10;
        param.unk22 = 0;
        param.unk20 = 0;
        param.unk24 = 0x168;
        param.tile = 0;
        param.unk28 = 0xffff;
        param.unk2C = 0;
        o->window[5] = sub_0204f510(&param);
    }
    sub_0204fe74(o->window[5], -1, -1, -1, -1, 0xffff);
    sub_02051724(o->window[5], 1, 1, 10, 2, sub_0203d528(id), 0, 2, 0x80);
    sub_02051724(o->window[5], 1, 5, 13, 8, sub_0203d5d0(id), 0x14, 2, 0x80);
    sub_020cc7e0(15, 1);
    sub_020cc7e0(16, 1);
    bits[0] = rec->b28;
    bits[1] = rec->b27;
    bits[2] = rec->b26;
    bits[3] = rec->b25;
    bits[4] = rec->b24;
    func_ov09_0228E5D0(rec->b31, bits, 4);
}

void func_ov09_0228E530(Shop *o)
{
    u32 i;

    if ((o->opened & 0x20) == 0) {
        return;
    }
    sub_020cc7e0(15, 0);
    sub_020cc7e0(16, 0);
    o->opened &= ~0x20;
    for (i = 0; i < 8; i++) {
        sub_020cc7e0(i + 7, 0);
    }
    sub_0204fe74(o->window[5], -1, -1, -1, -1, 0xffff);
    sub_0204f384(o->font[5]);
    sub_0204f99c(o->window[5]);
}

void func_ov09_0228E5D0(u8 flag, u8 *arr, u16 row)
{
    u16 x;
    u16 i;
    x = (row << 4) + 0x900;
    sub_0204d7f8(x, 0x10);
    if (flag == 0) {
        for (i = 0; i < 5; i++) {
            if (arr[i] != 0) {
                sub_0204ca6c(0x31f, 1, 0x20, sub_0204d82c((s16)(x + 6 + i * 2)));
                sub_0204ca6c(0x31f + 0xe40, 1, 0x20, sub_0204d82c((s16)(x + 7 + i * 2)));
            } else {
                sub_0204ca6c(0x1ce7, 1, 0x20, sub_0204d82c((s16)(x + 6 + i * 2)));
                sub_0204ca6c(0x4e73, 1, 0x20, sub_0204d82c((s16)(x + 7 + i * 2)));
            }
        }
    } else {
        for (i = 0; i < 5; i++) {
            if (arr[i] != 0) {
                sub_0204ca6c(0x7f46, 1, 0x20, sub_0204d82c((s16)(x + 6 + i * 2)));
                sub_0204ca6c(0x7d00, 1, 0x20, sub_0204d82c((s16)(x + 7 + i * 2)));
            } else {
                sub_0204ca6c(0x1ce7, 1, 0x20, sub_0204d82c((s16)(x + 6 + i * 2)));
                sub_0204ca6c(0x4e73, 1, 0x20, sub_0204d82c((s16)(x + 7 + i * 2)));
            }
        }
    }
    sub_0204c214();
}

void func_ov09_0228E7A8(Shop *o, u32 id)
{
    WindowParam param;
    u16 str[10];
    u32 k = 14;
    u32 i;
    s32 zero = 0;
    s32 count;
    u16 tile;

    if ((o->opened & 0x4000) == 0) {
        o->opened |= 0x4000;
        o->font[k] = sub_0204e8d4(0xb2, -1, (s8)zero);
        param.kind = 0;
        param.x = 0x10;
        param.y = 0x13;
        param.font = o->font[k];
        param.w = 0x10;
        param.h = 5;
        param.unk18 = 14;
        param.unk1C = 4;
        param.unk22 = 0;
        param.unk20 = 0;
        param.unk24 = 0xffff;
        param.tile = 0x14;
        param.unk28 = 0xffff;
        param.unk2C = 0;
        o->window[k] = sub_0204f510(&param);
    }
    sub_0204fe74(o->window[k], -1, -1, -1, -1, 0xffff);

    count = 0;
    for (i = 0; i < 0x39; i++) {
        if (id == g_021357C8.stacks[i].id) {
            count = g_021357C8.stacks[i].count;
        }
    }
    tile = 0;
    sub_02051a04(o->window[k], 1, 1, 4, 2, sub_0203d714(&D_0228F9E0, 0x23), tile, 0, 3, 2, 8);
    tile += 8;
    sub_0203d86c(count, 3, str, 0);
    str[3] = 0xffff;
    sub_02051a04(o->window[k], 8, 1, 4, 2, str, tile, 0, 3, 2, 8);
}

void func_ov09_0228E980(Shop *o)
{
    if ((o->opened & 0x4000) == 0) {
        return;
    }
    o->opened &= ~0x4000;
    sub_0204fe74(o->window[14], -1, -1, -1, -1, 0xffff);
    sub_0204f384(o->font[14]);
    sub_0204f99c(o->window[14]);
}

void func_ov09_0228E9DC(Shop *p, u32 id)
{
    WindowParam param;
    u16 str[10];
    u16 *name;
    EquipRec *rec = sub_02032ccc(id);
    u32 k = 5;
    u16 tile;
    s32 font = 3;

    if ((p->opened & 0x20) == 0) {
        p->opened |= 0x20;
        p->font[k] = sub_0204e95c(0x66, -1, (s8)font);
        param.kind = 1;
        param.x = 0x10;
        param.y = 4;
        param.font = p->font[k];
        param.w = 0x10;
        param.h = 0;
        param.unk18 = 0xf;
        param.unk1C = 0x11;
        param.unk22 = 0;
        param.unk20 = 0;
        param.unk24 = 0x180;
        param.tile = 0;
        param.unk28 = 0xffff;
        param.unk2C = 0;
        p->window[k] = sub_0204f510(&param);
    }
    sub_0204fe74(p->window[k], -1, -1, -1, -1, 0xffff);

    tile = 0;
    sub_02051724(p->window[k], 3, 1, 10, 2, sub_0203d528(id), (u16)(tile * 2), 2, 0x80);
    tile += 0x14;
    sub_02051724(p->window[k], 1, 3, 13, 8, sub_0203d5d0(id), (u16)(tile * 2), 2, 0x80);
    tile += 0x68;
    if (rec->rank < 8) {
        name = sub_0203d714(&D_0228F9E0, rec->rank + 0x41);
    } else {
        name = sub_0203d714(&D_0228F9E0, 0x49);
    }
    sub_02051724(p->window[k], 2, 0xe, 6, 2, name, (u16)(tile * 2), 2, 0x80);
    tile += 12;
    sub_0203d86c(rec->level, 2, &str[3], 0);
    str[0] = 0xb;
    str[1] = 0x2b;
    str[2] = 0x35;
    str[5] = 0x1b;
    str[6] = 0xffff;
    sub_02051724(p->window[k], 8, 0xe, 6, 2, str, (u16)(tile * 2), 2, 0x80);

    sub_020cc7e0(15, 1);
    if (id < 0xb1) {
        sub_020cc7b4(15, 0);
    } else if (id < 0xeb) {
        sub_020cc7b4(15, 1);
    } else {
        sub_020cc7b4(15, 2);
    }
    if (rec->rank < 8) {
        sub_020cc7e0(16, 1);
        sub_020cc7b4(16, rec->rank);
    } else {
        sub_020cc7e0(16, 0);
    }
}

void func_ov09_0228ECDC(Shop *o)
{
    if ((o->opened & 0x20) == 0) {
        return;
    }
    o->opened &= ~0x20;
    sub_020cc7e0(15, 0);
    sub_020cc7e0(16, 0);
    sub_0204fe74(o->window[5], -1, -1, -1, -1, 0xffff);
    sub_0204f384(o->font[5]);
    sub_0204f99c(o->window[5]);
}
void func_ov09_0228ED50(Shop *o, u16 id)
{
    u16 i;
    u16 j;
    u16 c;
    DigimonData *q;
    EquipRec *r;
    Actor *e;

    if (o->h92 == 0) {
        j = 0;
        for (i = 0; i < 10; i++) {
            if (g_021357C8.unk260[i] != 0) {
                q = sub_02032ae4(g_021357C8.unk260[i]);
                D_0229138C[j] = sub_02060a74(sub_02030698(q->species), (j / 3) * 8 + 0x14 + (j % 3) * 0x28, (j / 3) * 0x3a + 0x72, j);
                e = sub_02062370(D_0229138C[j]);
                e->h84 = 1;
                sub_02061a00(D_0229138C[j], 0x70);
                sub_02066c44(D_0229138C[j]);
                sub_02062b9c(e, 0);
                j++;
            }
        }
        o->h92 = 1;
    }
    j = 0;
    for (i = 0; i < 10; i++) {
        if (g_021357C8.unk260[i] != 0) {
            q = sub_02032ae4(g_021357C8.unk260[i]);
            r = sub_02032ccc(id);
            c = 0;
            if (r->level <= q->level) {
                c++;
            }
            if (r->rank > 7) {
                c++;
            } else if (r->rank == q->unk1A) {
                c++;
            }
            e = sub_02062370(D_0229138C[j]);
            if (c == 2) {
                sub_02062b9c(e, 0x11);
            } else {
                sub_02062b9c(e, 7);
            }
            j++;
        }
    }
}
void func_ov09_0228EF3C(Shop *o)
{
    if (o->h92 == 0) {
        return;
    }
    o->h92 = 0;
    sub_02061c88();
}
void func_ov09_0228EF5C(Shop *o)
{
    WindowParam param;

    if (o->opened & 0x40) {
        return;
    }
    o->opened |= 0x40;
    o->font[6] = sub_0204e95c(0x66, -1, 3);
    param.kind = 1;
    param.x = 0;
    param.y = 0xd;
    param.font = o->font[6];
    param.w = 0x2f;
    param.h = 8;
    param.unk18 = 0x10;
    param.unk1C = 10;
    param.unk22 = 0;
    param.unk20 = 0;
    param.unk24 = 0x140;
    param.tile = 0;
    param.unk28 = 0xffff;
    param.unk2C = 0;
    o->window[6] = sub_0204f510(&param);
}
void func_ov09_0228F008(Shop *o)
{
    if ((o->opened & 0x40) == 0) {
        return;
    }
    o->opened &= ~0x40;
    sub_0204fe74(o->window[6], -1, -1, -1, -1, 0xffff);
    sub_0204f384(o->font[6]);
    sub_0204f99c(o->window[6]);
}